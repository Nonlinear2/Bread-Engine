#include "transposition_table.hpp"

TranspositionTable::TranspositionTable(): age(0) {
    allocateMB(256);
};

TranspositionTable::~TranspositionTable(){
    delete[] clusters;
};

void TranspositionTable::info(){
    size_t used = 0;
    size_t num_move = 0;
    size_t num_depth_zero = 0;
    size_t num_exact = 0;
    size_t num_upper = 0;
    size_t num_lower = 0;

    for (size_t i = 0; i < num_clusters; i++){
        Cluster cluster = clusters[i];
        for (TEntry& entry: cluster.entries){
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
    }
    int used_percentage = used*100/num_entries;

    std::cout << "=================================" << std::endl;
    std::cout << "transposition table:" << std::endl;
    std::cout << "size " << size_mb << " MB" << std::endl;
    std::cout << "number of entries " << num_entries << std::endl;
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

    // closest power of 2 to 1'000'000 / 32 is 2^15 = 32768
    assert(sizeof(Cluster) == 32);
    constexpr size_t clusters_per_mb = 32768;
    num_clusters = new_size * clusters_per_mb;
    num_entries = 3 * num_clusters;
    size_mb = new_size;

    delete[] clusters;
    clusters = new Cluster[num_clusters];
    clear(num_threads);
}

Cluster* TranspositionTable::index(uint64_t hash){
    return &clusters[
        static_cast<std::uint64_t>((static_cast<unsigned __int128>(hash) * static_cast<unsigned __int128>(num_clusters)) >> 64)
    ];
}

void TranspositionTable::increase_age(){
    age++;
    age %= MAX_AGE;
}

TTData TranspositionTable::probe(bool& is_hit, TEntry*& new_entry, uint64_t zobrist, bool pv){
    assert((num_clusters & (num_clusters - 1)) == 0);

    is_hit = false;

    int worst_value = ENGINE_MAX_DEPTH; // 32 is max tt move number 

    for (TEntry& candidate: index(zobrist)->entries){
        if (candidate.flag() == TFlag::NO_FLAG){
            new_entry = &candidate;
            TTData data = TTData();
            data.ttpv = pv;
            return data;
        }

        if (candidate.zobrist_hash == (uint16_t)zobrist){
            is_hit = true;
            new_entry = &candidate;
            return TTData(new_entry, pv);
        }

        int relative_age = (MAX_AGE + age - candidate.age()) % MAX_AGE;
        int candidate_value = candidate.depth - 4*relative_age;

        if (candidate_value <= worst_value){
            worst_value = candidate_value;
            new_entry = &candidate;
        }
    }
    assert(new_entry != nullptr);

    TTData data = TTData();
    data.ttpv = pv;
    return data;
}

void TranspositionTable::clear(int num_threads){
    age = 0;

    std::vector<std::thread> threads;
    threads.reserve(num_threads);
    for (size_t i = 0; i < num_threads; i++) {
        size_t begin = num_clusters * i / num_threads;
        size_t end = num_clusters * (i + 1) / num_threads;

        threads.emplace_back(std::thread(
             [this, begin, end] { std::fill(clusters + begin, clusters + end, Cluster{}); }
        ));
    }
    for (size_t i = 0; i < num_threads; i++) {
        threads[i].join();
    }
}

int TranspositionTable::hashfull(){
    int used = 0;
    for (int i = 0; i < 1000; i++){
        for (auto& entry: clusters[i].entries)
            used += (entry.zobrist_hash != 0);
    }
    return used / TT_ENTRIES_PER_CLUSTER;
}

void TranspositionTable::save_to_stream(std::ofstream& ofs){
    ofs.write(reinterpret_cast<const char*>(clusters), num_clusters * sizeof(Cluster));
}

void TranspositionTable::load_from_stream(std::ifstream& ifs){
    ifs.read(reinterpret_cast<char*>(clusters), num_clusters * sizeof(Cluster));
}

void TEntry::store(uint64_t zobrist, int value, int static_eval, int depth,
                               Move move, TFlag flag, int age, bool ttpv){

    assert(move != Move::NULL_MOVE);

    // no need to store the side to move, as it is in the zobrist hash.

    // add move if the old entry didn't hold the same position or if the new move is better
    if (this->zobrist_hash != (uint16_t)zobrist || move != Move::NO_MOVE)
        this->move = move.move();

    // we replace the old entry if:
    // - the old entry is empty
    // - the old entry is more than 4 moves older than the recent entry
    // - the new depth is greater than the old depth
    // - the new depth is nonzero and an exact entry
    if ((depth != DEPTH_QSEARCH && flag == TFlag::EXACT)
        || this->zobrist_hash != (uint16_t)zobrist
        || age != this->age()
        || depth > this->depth - 1 - 2*ttpv) // this will be true if the old entry is empty
    {
        this->zobrist_hash = (uint16_t)zobrist;
        this->value = value;
        this->static_eval = static_eval;
        this->depth = depth;
        this->age_tflag_ttpv = (static_cast<uint8_t>(age) << 3) | (static_cast<uint8_t>(flag) << 1) | ttpv;
    };
}