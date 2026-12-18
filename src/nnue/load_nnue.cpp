#include "load_nnue.hpp"

#ifdef _WIN32
    #define INCBIN_SECTION ".rdata, \"dr\""
#else
    #define INCBIN_SECTION ".rodata"
#endif

#define STR2(x) #x
#define STR(x) STR2(x)

// credit: https://gist.github.com/mmozeiko/ed9655cf50341553d282
#define INCBIN(name, file) \
    __asm__( \
        ".section " INCBIN_SECTION "\n" \
        ".global " STR(name) "_start\n" \
        ".balign 32\n" \
        STR(name) "_start:\n" \
        ".incbin \"" file "\"\n" \
        \
        ".global " STR(name) "_end\n" \
        ".balign 1\n" \
        STR(name) "_end:\n" \
        ".byte 0\n" \
    ); \

INCBIN(ft_weights, bread_NNUE_MODEL_PATH "/feature_transformer/weights.bin");
INCBIN(ft_bias, bread_NNUE_MODEL_PATH "/feature_transformer/bias.bin");

INCBIN(l1_weights, bread_NNUE_MODEL_PATH "/layer_1/weights.bin");
INCBIN(l1_bias, bread_NNUE_MODEL_PATH "/layer_1/bias.bin");

INCBIN(l2_weights, bread_NNUE_MODEL_PATH "/layer_2/weights.bin");
INCBIN(l2_bias, bread_NNUE_MODEL_PATH "/layer_2/bias.bin");

extern "C" {
    extern const int16_t ft_weights_start[];
    extern const int16_t ft_bias_start[];

    extern const int8_t l1_weights_start[];
    extern const int32_t l1_bias_start[];

    extern const int16_t l2_weights_start[];
    extern const int32_t l2_bias_start[];
};

namespace NNUE {

bool model_loaded(){
    for (int i = 0; i < FT_BIAS_SIZE; i++)
        if (ft_bias[i] != 0)
            return true;
    return false;
}

FtPermutation identity_permutation(){
    FtPermutation p;
    for (int i = 0; i < p.size(); i++){
        p[i] = i;
    }
    return p;
}

FtPermutation compute_weight_permutation(){
    std::array<int, ACC_SIZE / 2> zero_count = {0};

    Board board = Board();
    Accumulators accumulators = Accumulators();
    uint8_t pairwise_output[ACC_SIZE / 2];

    for (auto fen: BenchmarkData::activation_bench_fens){

        board.setFen(fen);
        Color stm = board.sideToMove();

        auto features = get_features(board);
        NNUE::compute_accumulator(accumulators[(int)Color::WHITE], features.first);
        NNUE::compute_accumulator(accumulators[(int)Color::BLACK], features.second);

        NNUE_UTILS::pairwise_screlu16_to_8(
            &accumulators[stm][0],
            &accumulators[stm][ACC_SIZE / 2],
            pairwise_output, ACC_SIZE / 2
        );

        for (int j = 0; j < ACC_SIZE / 2; j++){
            zero_count[j] += (pairwise_output[j] == 0);
        }
    }

    FtPermutation permutation = identity_permutation();

    // sort permutation in descending order of value
    std::stable_sort(permutation.begin(), permutation.end(),
        [&zero_count](int a, int b){
            return zero_count[a] > zero_count[b];
        }
    );

    return permutation;
};

void load_model(const FtPermutation FT_PERMUTATION){
    // feature transformer
    for (int a = 0; a < INPUT_SIZE; a++){
        for (int j = 0; j < ACC_SIZE / 2; j++){
            ft_weights[a * ACC_SIZE + j] = ft_weights_start[a * ACC_SIZE + FT_PERMUTATION[j]];
            ft_weights[a * ACC_SIZE + ACC_SIZE / 2 + j] = ft_weights_start[a * ACC_SIZE + ACC_SIZE / 2 + FT_PERMUTATION[j]];
        }
    }

    for (int j = 0; j < ACC_SIZE / 2; j++){
        ft_bias[j] = ft_bias_start[FT_PERMUTATION[j]];
        ft_bias[ACC_SIZE / 2 + j] = ft_bias_start[ACC_SIZE / 2 + FT_PERMUTATION[j]];
    }

    // layer 1
    std::vector<int8_t> permuted_l1(BUCKETED_L1_WEIGHTS_SIZE);

    for (int bucket = 0; bucket < NUM_OUTPUT_BUCKETS; bucket++){
        for (int row = 0; row < L1_OUTPUT_SIZE; row++){
            for (int col = 0; col < ACC_SIZE / 2; col++){
                permuted_l1[bucket * L1_WEIGHTS_SIZE + row * L1_INPUT_SIZE + col] =
                    l1_weights_start[bucket * L1_WEIGHTS_SIZE + row * L1_INPUT_SIZE + FT_PERMUTATION[col]];

                permuted_l1[bucket * L1_WEIGHTS_SIZE + row * L1_INPUT_SIZE + ACC_SIZE / 2 + col] =
                    l1_weights_start[bucket * L1_WEIGHTS_SIZE + row * L1_INPUT_SIZE + ACC_SIZE / 2 + FT_PERMUTATION[col]];
            }
        }
    }

    // permute weights
    int idx = 0;
    for (int bucket = 0; bucket < NUM_OUTPUT_BUCKETS; bucket++)
        for (int row_block = 0; row_block < L1_OUTPUT_SIZE; row_block += INT32_PER_REG)
            for (int col_block = 0; col_block < L1_INPUT_SIZE; col_block += 4)
                for (int m = 0; m < INT32_PER_REG; m++)                 // row within block
                    for (int n = 0; n < 4; n++)                         // col within block
                        l1_weights[idx++] = permuted_l1[
                            bucket * L1_WEIGHTS_SIZE
                            + (row_block + m) * L1_INPUT_SIZE
                            + (col_block + n)
                        ];

    for (int i = 0; i < BUCKETED_L1_BIAS_SIZE; i++)
        l1_bias[i] = l1_bias_start[i] >> 1;

    // layer 2
    for (int i = 0; i < BUCKETED_L2_WEIGHTS_SIZE; i++){
        l2_weights[i] = l2_weights_start[i];
    }
    for (int i = 0; i < BUCKETED_L2_BIAS_SIZE; i++){
        l2_bias[i] = l2_bias_start[i];
    }
};

void init(){
    load_model(identity_permutation()); // identity permutation
    FtPermutation permutation = compute_weight_permutation();
    load_model(permutation);

    for (int i = 0; i < 256; i++){
        for (int j = 0; j < 8; j++){
            nnz_lookup[i][j] = 0;
        }
    }

    for (int i = 0; i < 256; i++){
        int j = 0;
        uint8_t bits = i;
        while (bits){
            nnz_lookup[i][j++] = lsb(bits);
            bits &= bits - 1;
        }
    }
};

} // namespace NNUE