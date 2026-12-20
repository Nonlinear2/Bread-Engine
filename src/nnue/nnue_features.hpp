#pragma once

#include "constants.hpp"
#include "chess.hpp"

using namespace chess;

struct Features {
    int size;
    int features[32];

    Features() = default;
    Features(int size): size(size) {}

    int* begin() { return features; }
    int* end() { return features + size; }

    const int* begin() const { return features; }
    const int* end() const { return features + size; }

    int& operator[](int index){
        return features[index];
    }
};

struct ModifiedFeatures {
    int added_1;
    int added_2;
    int removed_1;
    int removed_2;

    enum {
        NONE, NORMAL, CAPTURE, CASTLING, REFRESH
    } type;

    ModifiedFeatures():
        added_1(-1),
        added_2(-1),
        removed_1(-1),
        removed_2(-1),
        type(NONE) {};

    static ModifiedFeatures none() {
        return ModifiedFeatures();
    }

    static ModifiedFeatures refresh(){
        ModifiedFeatures features = ModifiedFeatures();
        features.type = REFRESH;
        return features;
    }

    ModifiedFeatures(int added, int removed):
        added_1(added),
        removed_1(removed),
        type(NORMAL) {};

    ModifiedFeatures(int added, int removed, int captured):
        added_1(added),
        removed_1(removed),
        removed_2(captured),
        type(CAPTURE) {};

    ModifiedFeatures(int added, int added_2, int removed, int removed_2):
        added_1(added),
        added_2(added_2),
        removed_1(removed),
        removed_2(removed_2),
        type(CASTLING) {};

    bool has_features() const;
    bool is_refresh() const;
    void clear();

};

using BothModifiedFeatures = std::array<ModifiedFeatures, 2>;


int input_bucket(Square sq, Color color);

int feature(Color persp, Color c, PieceType pt, Square sq, Square king_sq);

int feature(Color persp, Piece p, Square sq, Square king_sq);

Features get_features(Board& board, Color persp);

std::pair<Features, Features> get_features(Board& board);