#include "nnue_board.hpp"

UNACTIVE_TUNEABLE(mat_base, int, 9188, 0, 30000, 1630, 0.002);
UNACTIVE_TUNEABLE(k_scale, int, 364, 0, 10000, 72, 0.002);
UNACTIVE_TUNEABLE(b_scale, int, 248, 0, 10000, 72, 0.002);
UNACTIVE_TUNEABLE(r_scale, int, 614, 0, 10000, 150, 0.002);
UNACTIVE_TUNEABLE(q_scale, int, 803, 0, 10000, 300, 0.002);

AllBitboards::AllBitboards(){
    for (int color = 0; color < 2; ++color)
        for (int pt = 0; pt < NUM_PIECETYPES; ++pt)
            bb[color][pt] = Bitboard(0);
}

AllBitboards::AllBitboards(const NnueBoard& pos) {
    for (int color = 0; color < 2; color++)
        for (int pt = 0; pt < NUM_PIECETYPES; pt++)
            bb[color][pt] = pos.pieces(
                PieceType(static_cast<PieceType::underlying>(pt)),
                static_cast<Color>(color)
            );
}

NnueBoard::NnueBoard(){
    accumulators_stack.push_empty();
    synchronize();
};

void NnueBoard::synchronize(){
    Accumulators& new_accs = accumulators_stack.top();
    auto features = get_features();
    NNUE::compute_accumulator(new_accs[WHITE], features.first);
    NNUE::compute_accumulator(new_accs[BLACK], features.second);
    accumulators_stack.clear_top_update();

    recompute_pawn_key();
    recompute_minor_major_keys();
    recompute_nonpawn_keys();

    AllBitboards empty_pos = AllBitboards(); // empty position;
    Accumulator empty_acc;
    NNUE::compute_accumulator(empty_acc, {}); // accumulators for an empty position;
    for (int bucket = 0; bucket < NUM_INPUT_BUCKETS; bucket++)
        for (int color = 0; color < 2; color++)
            for (int mirrored = 0; mirrored < 2; mirrored++)
                finny_table[bucket][color][mirrored] = FinnyEntry(empty_pos, empty_acc);
}

bool NnueBoard::legal(Move move){
    Piece piece = at(move.from());
    if (piece.color() != sideToMove())
        return false;

    Movelist legal;
    movegen::legalmoves(legal, *this, 1 << piece.type());

    return std::find(legal.begin(), legal.end(), move) != legal.end();
}

bool NnueBoard::is_stalemate(){
    Movelist movelist;
    movegen::legalmoves(movelist, *this);
    return movelist.empty();
}

void NnueBoard::update_state(Move move, TranspositionTable& tt){
    Color stm = sideToMove();

    if (accumulators_stack.top_update_is_refresh(Color::WHITE))
        refresh_acc(Color::WHITE);

    if (accumulators_stack.top_update_is_refresh(Color::BLACK))
        refresh_acc(Color::BLACK);

    bool king_move = at(move.from()).type() == PieceType::KING;

    bool crosses_middle = king_move &&
        ((move.from().file() < File::FILE_E) != (move.to().file() < File::FILE_E));

    bool simple_bucket_change = king_move &&
        (input_bucket(move.from(), sideToMove()) != input_bucket(move.to(), sideToMove()));

    bool bucket_change = (king_move && (move.typeOf() == Move::CASTLING || crosses_middle || simple_bucket_change));

    bool stm_refresh = accumulators_stack.top_update_is_refresh(stm) || bucket_change;
    bool nstm_refresh = accumulators_stack.top_update_is_refresh(~stm);

    accumulators_stack.push_empty();

    compute_top_update(move, stm, stm_refresh);
    compute_top_update(move, ~stm, nstm_refresh);

    makeMove(move);

    __builtin_prefetch(tt.get_entry(hash()));
}

void NnueBoard::restore_state(Move move){
    unmakeMove(move);

    // last layer accumulators will never be used with this implementation.
    accumulators_stack.pop();
}

int NnueBoard::evaluate(bool trace){
    apply_lazy_updates();

    const int nnue = NNUE::run(accumulators_stack.top(), sideToMove(), occ().count(), trace);
    const int material_scale = mat_base
        + k_scale * pieces(PieceType::KNIGHT).count() 
        + b_scale * pieces(PieceType::BISHOP).count()
        + r_scale * pieces(PieceType::ROOK).count()
        + q_scale * pieces(PieceType::QUEEN).count();

    if (trace){
        std::cout << "NNUE output: " << nnue << std::endl;
        std::cout << "Material scale: " << material_scale << std::endl;
    }

    return std::clamp(nnue * material_scale / 16384, -BEST_VALUE, BEST_VALUE);
}

void NnueBoard::refresh_acc(Color color){

    int bucket = input_bucket(kingSq(color), color);
    int mirrored = kingSq(color).file() >= File::FILE_E;

    auto& entry = finny_table[bucket][color][mirrored];

    auto modified = get_modified_features(color, entry.pos, *this);

    NNUE::update_accumulator(entry.acc, accumulators_stack.top()[color], modified.first, modified.second);
    accumulators_stack.clear_top_update(color);

    entry.pos = AllBitboards(*this);
    entry.acc = accumulators_stack.top()[color];
}

Features NnueBoard::get_features(Color persp){
    return ::get_features(*this, persp);
}

std::pair<Features, Features> NnueBoard::get_features(){
    return ::get_features(*this);
}

// this function must be called before pushing the move
void NnueBoard::compute_top_update(Move move, Color persp, bool refresh){
    assert(move != Move::NO_MOVE);
    assert(legal(move));

    if (refresh){
        accumulators_stack.top_update()[persp] = ModifiedFeatures::refresh();
        return;
    }

    if (move.typeOf() == Move::CASTLING){
        assert(at<PieceType>(move.from()) == PieceType::KING);
        assert(at<PieceType>(move.to()) == PieceType::ROOK);

        const bool king_side = move.to() > move.from();

        Square rook_from = move.to();
        Square king_from = move.from();

        Square rook_to = Square::castling_rook_square(king_side, sideToMove());
        Square king_to = Square::castling_king_square(king_side, sideToMove());

        int added_king = feature(persp, sideToMove(), PieceType::KING, king_to, kingSq(persp));

        int removed_king = feature(persp, sideToMove(), PieceType::KING, king_from, kingSq(persp));

        int added_rook = feature(persp, sideToMove(), PieceType::ROOK, rook_to, kingSq(persp));

        int removed_rook = feature(persp, sideToMove(), PieceType::ROOK, rook_from, kingSq(persp));

        accumulators_stack.top_update()[persp] = ModifiedFeatures(added_king, added_rook, removed_king, removed_rook);
        return;
    }

    assert(move.typeOf() != Move::CASTLING);

    PieceType piece_type = at<PieceType>(move.from());
    assert(piece_type != PieceType::NONE);

    int added = feature(persp, sideToMove(),
        move.typeOf() == Move::PROMOTION ? move.promotionType() : piece_type,
        move.to(), kingSq(persp));

    int removed = feature(persp, sideToMove(), piece_type, move.from(), kingSq(persp));

    if (move.typeOf() == Move::ENPASSANT){
        int captured = feature(persp, ~sideToMove(), PieceType::PAWN, move.to().ep_square(), kingSq(persp));
        accumulators_stack.top_update()[persp] = ModifiedFeatures(added, removed, captured);
        return;
    }
    if (at(move.to()) != Piece::NONE){
        int captured = feature(persp, at(move.to()), move.to(), kingSq(persp));
        accumulators_stack.top_update()[persp] = ModifiedFeatures(added, removed, captured);
        return;
    }

    accumulators_stack.top_update()[persp] = ModifiedFeatures(added, removed);
    return;
}

std::pair<Features, Features> NnueBoard::get_modified_features(Color color, const AllBitboards& prev_pos, const NnueBoard& new_pos){

    Features added_features;
    Features removed_features;

    int added_idx = 0;
    int removed_idx = 0;

    Square king_sq = new_pos.kingSq(color);

    for (Color pc : {Color::WHITE, Color::BLACK}){
        for (PieceType pt : {
            PieceType::PAWN, PieceType::KNIGHT,
            PieceType::BISHOP, PieceType::ROOK,
            PieceType::QUEEN, PieceType::KING
        }){

            Bitboard new_bb = new_pos.pieces(pt, pc);
            Bitboard added = new_bb & (~prev_pos.bb[pc][pt]);
            Bitboard removed = prev_pos.bb[pc][pt] & (~new_bb);

            while (added){
                added_features[added_idx] = feature(color, pc, pt, added.pop(), king_sq);
                added_idx++;
            }

            while (removed){
                removed_features[removed_idx] = feature(color, pc, pt, removed.pop(), king_sq);
                removed_idx++;
            }
        }
    }
    added_features.size = added_idx;
    removed_features.size = removed_idx;

    return std::make_pair(added_features, removed_features);
}

NnueBoard::AccumulatorsStack::AccumulatorsStack(){
    idx = 0;
}

Accumulators& NnueBoard::AccumulatorsStack::push_empty(){
    assert(idx < MAX_PLY + 1);
    return stack[++idx];
}

Accumulators& NnueBoard::AccumulatorsStack::top(){
    return stack[idx];
}

BothModifiedFeatures& NnueBoard::AccumulatorsStack::top_update(){
    return queued_updates[idx];
}

bool NnueBoard::AccumulatorsStack::top_update_is_refresh(Color color){
    return top_update()[color].type == ModifiedFeatures::REFRESH;
}

void NnueBoard::AccumulatorsStack::clear_top_update(){
    queued_updates[idx][0] = ModifiedFeatures();
    queued_updates[idx][1] = ModifiedFeatures();
}

void NnueBoard::AccumulatorsStack::clear_top_update(Color color){
    top_update()[color].clear();
}

void NnueBoard::AccumulatorsStack::clear_top_update(){
    clear_top_update(Color::WHITE);
    clear_top_update(Color::BLACK);
}

void NnueBoard::AccumulatorsStack::pop(){
    idx--;
}

void NnueBoard::apply_lazy_updates(){
    if (accumulators_stack.top_update_is_refresh(Color::WHITE)){
        refresh_acc(Color::WHITE);
    }

    if (accumulators_stack.top_update_is_refresh(Color::BLACK)){
        refresh_acc(Color::BLACK);
    }

    int i_w = accumulators_stack.idx;
    int i_b = accumulators_stack.idx;
    while (accumulators_stack.queued_updates[i_w][WHITE].has_features())
        i_w--;

    while (accumulators_stack.queued_updates[i_b][BLACK].has_features())
        i_b--;

    int i = std::min(i_w, i_b);

    for (; i < accumulators_stack.idx; i++){
        Accumulators& prev_accs = accumulators_stack.stack[i];
        Accumulators& curr_accs = accumulators_stack.stack[i + 1];
        BothModifiedFeatures& curr_updates = accumulators_stack.queued_updates[i + 1];

        // prefetch weight rows for black while processing white
        __builtin_prefetch(&NNUE::ft_weights[curr_updates[BLACK].added_1 * ACC_SIZE]);
        __builtin_prefetch(&NNUE::ft_weights[curr_updates[BLACK].removed_1 * ACC_SIZE]);

        // white
        if (i >= i_w){
            NNUE::update_accumulator(prev_accs[WHITE], curr_accs[WHITE], curr_updates[WHITE]);
            curr_updates[WHITE] = ModifiedFeatures::none();
        }

        // black
        if (i >= i_b){
            NNUE::update_accumulator(prev_accs[BLACK], curr_accs[BLACK], curr_updates[BLACK]);
            curr_updates[BLACK] = ModifiedFeatures::none();
        }
    }
}