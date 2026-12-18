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

using FtPermutation = std::array<int, ACC_SIZE / 2>;

namespace NNUE {

/*****************
Feature transformer
******************/

// 2*input_size -> 2*acc_size 

// weights are flattened 2d array, to be contiguous in memory.
// weights are stored in row major
extern int16_t* ft_weights;
extern int16_t* ft_bias;

/******
Layer 1
*******/

// 2*acc_size -> 1

extern int8_t* l1_weights;
extern int32_t* l1_bias;

void run_L1(int8_t* input, int32_t* output, int bucket);

/******
Layer 2
*******/

extern int16_t* l2_weights;
extern int32_t* l2_bias;

int32_t run_L2(int16_t* input, int bucket);

bool model_loaded();

FtPermutation identity_permutation();
FtPermutation compute_weight_permutation();

void allocate_nnue_weights();
void load_model(const int* FT_PERMUTATION);
void init_nonzero_lookup_table();

void init();
void cleanup();

void compute_accumulator(Accumulator& new_acc, const Features active_features);

void update_accumulator(Accumulator& prev_acc, Accumulator& new_acc, const ModifiedFeatures& m_features);
void update_accumulator(Accumulator& prev_acc, Accumulator& new_acc,
        const Features& added_features,
        const Features& removed_features);

int run(Accumulators& accumulators, Color stm, int piece_count, bool trace = false);

} // namespace NNUE