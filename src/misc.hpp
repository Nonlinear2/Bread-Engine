#pragma once

#include <array>
#include <sstream>
#include <fstream>
#include <vector>
#include "constants.hpp"
#include "chess.hpp"

using namespace chess;

constexpr std::array<int, 7> piece_value = {
    150, // pawn
    440, // knight
    450, // bishop
    750, // rook
    1350, // queen
    300, // king
    0, // none
};

struct Stack {
    Move excluded_move = Move::NO_MOVE;
    Move curr_move = Move::NO_MOVE;
    bool curr_move_capture = false;
    Piece moved_piece = Piece::NONE;
    int static_eval = NO_VALUE;
    int reduction = 0;
    int depth = 0;
};

class KillerMoves {
    public:
    uint16_t moves[ENGINE_MAX_DEPTH][3];

    void add_move(int depth, Move move);
    bool in_buffer(int depth, Move move);
    void clear();

    void save_to_stream(std::ofstream& ofs);
    void load_from_stream(std::ifstream& ifs);
};

enum LimitType {
    Time,
    Depth,
    Nodes,
};

class SearchLimit {
    public:
    SearchLimit() {};
    SearchLimit(LimitType type, int value): type(type), value(value), hard_value(value) {};
    SearchLimit(LimitType type, int value, int hard_value): type(type), value(value), hard_value(hard_value) {};

    LimitType type;
    int value;
    int hard_value;
};

int root_to_pos_mate_value(int value, int ply);

int pos_to_root_mate_value(int value, int ply);

int to_tt(int value, int ply);

int get_mate_in_moves(int value);

bool is_number_string(const std::string& s);

std::vector<std::string> split_string(std::string str);