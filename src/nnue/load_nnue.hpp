#pragma once

#include <array>
#include "constants.hpp"
#include "nnue.hpp"

using FtPermutation = std::array<int, ACC_SIZE / 2>;

namespace NNUE {

bool model_loaded();

FtPermutation identity_permutation();
FtPermutation compute_weight_permutation();

void allocate_nnue_weights();
void load_model(const FtPermutation FT_PERMUTATION);
void init_nonzero_lookup_table();

void init();

} // namespace NNUE