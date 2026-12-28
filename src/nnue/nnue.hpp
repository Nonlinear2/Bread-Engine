#pragma once

#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <cstdint>
#include <stdio.h>
#include <chess.hpp>
#include <immintrin.h>
#include "constants.hpp"
#include "nnue_misc.hpp"
#include "benchmark_fens.hpp"
#include "nnue_features.hpp"

using namespace NNUE_UTILS;
using namespace chess;


namespace NNUE {

/*****************
Feature transformer
******************/

// 2*input_size -> 2*acc_size 

// weights are flattened 2d array, to be contiguous in memory.
// weights are stored in row major
extern int16_t ft_weights[FT_WEIGHTS_SIZE];
extern int16_t ft_bias[FT_BIAS_SIZE];

/******
Layer 1
*******/

// 2*acc_size -> 1

extern int8_t l1_weights[BUCKETED_L1_WEIGHTS_SIZE];
extern int32_t l1_bias[BUCKETED_L1_BIAS_SIZE];

void run_L1_sparse(uint8_t* input, int32_t* output, int bucket);

/******
Layer 2
*******/

extern int16_t l2_weights[BUCKETED_L2_WEIGHTS_SIZE];
extern int32_t l2_bias[BUCKETED_L2_BIAS_SIZE];

extern int16_t nnz_lookup[256][8];

bool model_loaded();

int32_t run_L2(int32_t* input, int bucket);

void compute_accumulator(Accumulator& new_acc, const Features active_features);

void update_accumulator(Accumulator& prev_acc, Accumulator& new_acc, const ModifiedFeatures& m_features);
void update_accumulator(Accumulator& prev_acc, Accumulator& new_acc,
        const Features& added_features,
        const Features& removed_features);

int run(Accumulators& accumulators, Color stm, int piece_count, bool trace = false);

} // namespace NNUE