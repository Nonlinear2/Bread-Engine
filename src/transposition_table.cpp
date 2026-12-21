#include "transposition_table.hpp"

TranspositionTable::TranspositionTable(){
    allocateMB(256);
};

TranspositionTable::~TranspositionTable(){
    #ifdef _WIN32
        _aligned_free(entries);
    #else
        std::free(entries);
    #endif
};

void TranspositionTable::info(){
    int used = 0;
    int num_move = 0;
    int num_depth_zero = 0;
    int num_exact = 0;
    int num_upper = 0;
    int num_lower = 0;

    for (int i = 0; i < size; i++){
        TEntry entry = entries[i];
        if (entry.zobrist_hash != 0){
            used++;

            num_move += (entry.move != Move::NO_MOVE);

            num_depth_zero += (entry.depth == 0);

            switch (entry.flag()){
                case TFlag::EXACT:
                    num_exact++;
                    break;
                case TFlag::UPPER_BOUND:
                    num_upper++;
                    break;
                case TFlag::LOWER_BOUND:
                    num_lower++;
                    break;
                default:
                    break;
            }
        }
    }
    int used_percentage = used*100/size;

    std::cout << "=================================" << std::endl;
    std::cout << "transposition table:" << std::endl;
    std::cout << "size " << size_mb << " MB" << std::endl;
    std::cout << "number of entries " << size << std::endl;
    std::cout << "used entries " << used << std::endl;
    std::cout << "used percentage " << used_percentage << "%" << std::endl;
    if (used != 0){
        std::cout << "following percentages are relative to used entries." << std::endl;
        std::cout << "depth zero percentage " << (num_depth_zero*100)/used << "%" << std::endl;
        std::cout << "has move percentage " << (num_move*100)/used << "%" << std::endl;
        std::cout << "exact eval percentage " << (num_exact*100)/used << "%" << std::endl;
        std::cout << "lower bound eval percentage " << (num_lower*100)/used << "%" << std::endl;
        std::cout << "upper bound eval percentage " << (num_upper*100)/used << "%" << std::endl;
    }
    std::cout << "=================================" << std::endl;
}

void TranspositionTable::allocateMB(int new_size, int num_threads){
    assert(new_size >= 2);
    assert((new_size & (new_size - 1)) == 0); // make sure the size is a power of 2

    new_size = std::max(new_size, TT_MIN_SIZE);
    new_size = std::min(new_size, TT_MAX_SIZE);

    // closest power of 2 to 1'000'000 / 16 is 2^16 = 65536
    assert(sizeof(TEntry) == 16);
    constexpr size_t entries_in_one_mb = 65536;
    size = new_size * entries_in_one_mb;
    size_mb = new_size;

    int alignement = 2 * 1024 * 1024;
    size_t byte_size = size * sizeof(TEntry);

    #ifdef _WIN32
        _aligned_free(entries);
        entries = static_cast<TEntry*>(_aligned_malloc(byte_size, alignement));
    #else
        std::free(entries);
        entries = static_cast<TEntry*>(std::aligned_alloc(alignement, byte_size));
        madvise(entries, byte_size, MADV_HUGEPAGE);
    #endif

    clear(num_threads);
}

TEntry* TranspositionTable::get_entry(uint64_t zobrist){
    assert((size & (size - 1)) == 0);
    return &entries[zobrist & (size - 1)];
}

void TranspositionTable::store(uint64_t zobrist, int value, int static_eval, int depth,
                               Move move, TFlag flag, int move_number, bool ttpv){

    assert(move != Move::NULL_MOVE);

    // no need to store the side to move, as it is in the zobrist hash.
    TEntry* entry = get_entry(zobrist);

    // we replace the old entry if:
    // - the old entry is empty
    // - the old entry is more than 4 moves older than the recent entry
    // - the new depth is greater than the old depth
    // - the new depth is nonzero and an exact entry
    if (move_number / 2 > entry->move_number() + 2 ||
        depth > entry->depth - 1 - 2*ttpv || // this will be true if the old entry is empty
        (depth != DEPTH_QSEARCH && flag == TFlag::EXACT))
    {
        // add move if the old entry didn't hold the same position or if the new move is better
        if (entry->zobrist_hash != zobrist || move != Move::NO_MOVE)
            entry->move = move.move();

        entry->zobrist_hash = zobrist;
        entry->value = value;
        entry->static_eval = static_eval;
        entry->depth = depth;
        entry->move_num_tflag_ttpv = (static_cast<uint8_t>(move_number / 2) << 3) | (static_cast<uint8_t>(flag) << 1) | ttpv;
    };
}

TTData TranspositionTable::probe(bool& is_hit, uint64_t zobrist, bool pv){
    TEntry* entry = get_entry(zobrist);
    is_hit = (entry->zobrist_hash == zobrist);

    if (is_hit)
        return TTData(entry, pv);
    else
        return TTData();
}

void TranspositionTable::clear(int num_threads){
    std::vector<std::thread> threads;
    threads.reserve(num_threads);
    for (size_t i = 0; i < num_threads; i++) {
        size_t begin = size * i / num_threads;
        size_t end = size * (i + 1) / num_threads;
        threads.emplace_back(std::thread(
            [this, begin, end] { std::fill(entries + begin, entries + end, TEntry{}); }
        ));
    }
    for (size_t i = 0; i < num_threads; i++) {
        threads[i].join();
    }
}

int TranspositionTable::hashfull(){
    int used = 0;
    for (int i = 0; i < 1000; i++){
        used += (entries[i].zobrist_hash != 0);
    }
    return used;
}

void TranspositionTable::save_to_stream(std::ofstream& ofs){
    ofs.write(reinterpret_cast<const char*>(entries), size * sizeof(TEntry));
}

void TranspositionTable::load_from_stream(std::ifstream& ifs){
    ifs.read(reinterpret_cast<char*>(entries), size * sizeof(TEntry));
}