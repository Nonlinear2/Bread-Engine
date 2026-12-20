#include "nnue_features.hpp"

bool ModifiedFeatures::has_features() const {
    return type != NONE && type != REFRESH;
}

bool ModifiedFeatures::is_refresh() const {
    return type == REFRESH;
}

void ModifiedFeatures::clear(){
    *this = ModifiedFeatures::none();
}

int input_bucket(Square sq, Color color){
    return INPUT_BUCKETS[sq.index() ^ (color ? 56 : 0)];
}

int feature(Color persp, Color c, PieceType pt, Square sq, Square king_sq){
    int flip = persp ? 56 : 0; // mirror vertically by flipping bits 6, 5 and 4
    int mirror = king_sq.file() >= File::FILE_E ? 7 : 0; // mirror horizontally by flipping last 3 bits

    return 768 * INPUT_BUCKETS[king_sq.index() ^ flip]
         + 384 * (c ^ persp)
         + 64 * pt
         + (sq.index() ^ flip ^ mirror);
}

int feature(Color persp, Piece p, Square sq, Square king_sq){
    int flip = persp ? 56 : 0; // mirror vertically by flipping bits 6, 5 and 4
    int mirror = king_sq.file() >= File::FILE_E ? 7 : 0; // mirror horizontally by flipping last 3 bits

    return 768 * INPUT_BUCKETS[king_sq.index() ^ flip]
         + 384 * (p.color() ^ persp)
         + 64 * p.type()
         + (sq.index() ^ flip ^ mirror);
}

Features get_features(Board& board, Color persp){
    Bitboard occupied = board.occ();

    Features active_features = Features(occupied.count());

    Square king_sq = board.kingSq(persp);

    int idx = 0;
    while (occupied){
        Square sq = occupied.pop();

        active_features[idx] = feature(persp, board.at(sq), sq, king_sq);

        idx++;
    }

    return active_features;
}

std::pair<Features, Features> get_features(Board& board){
    return std::make_pair(get_features(board, Color::WHITE), get_features(board, Color::BLACK));
}