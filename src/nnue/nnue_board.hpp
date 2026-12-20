#pragma once 

#include <stack>

#include "chess.hpp"
#include "tbprobe.hpp"
#include "piece_square_tables.hpp"
#include "transposition_table.hpp"
#include "nnue.hpp"
#include "misc.hpp"
#include "constants.hpp"
#include "tune.hpp"
#include "nnue_features.hpp"

class NnueBoard;

class AllBitboards {
    public:
    Bitboard bb[2][6];

    AllBitboards();
    AllBitboards(const NnueBoard& pos);
};

struct FinnyEntry {
    AllBitboards pos;
    Accumulator acc;
};

struct StackEntry {
    Accumulators accs;
    BothModifiedFeatures update;
};

class NnueBoard: public Board {
    public:

    NnueBoard();

    void synchronize();

    bool legal(Move move);
    bool is_stalemate();

    void update_state(Move move, TranspositionTable& tt);

    void restore_state(Move move);

    void refresh_acc(Color color);

    void apply_lazy_updates();
    void apply_lazy_updates(Color color);

    int evaluate(bool trace = false);

    std::pair<Features, Features> get_features();
    Features get_features(Color persp);

    class AccumulatorsStack {
        public:
        AccumulatorsStack();
        Accumulators& push_empty();
        Accumulators& top();
        BothModifiedFeatures& top_update();
        bool top_update_is_refresh(Color color);
        void clear_top_update(Color color);
        void clear_top_update();
        void pop();

        private:
        // vectors to be stored on the heap. stack and queued updates are decoupled for contiguous storage of updates.
        std::vector<Accumulators> stack = std::vector<Accumulators>(MAX_PLY + 1);
        std::vector<BothModifiedFeatures> queued_updates = std::vector<BothModifiedFeatures>(MAX_PLY + 1);
        int idx;

        friend class NnueBoard;
    };

    AccumulatorsStack accumulators_stack;

    private:

    // accessed by [bucket][stm][mirrored]
    std::array<std::array<std::array<FinnyEntry, 2>, 2>, NUM_INPUT_BUCKETS> finny_table;

    void compute_top_update(Move move, Color persp, bool refresh);
    std::pair<Features,Features> get_modified_features(
        Color stm, const AllBitboards& prev_pos, const NnueBoard& new_pos);
};