#pragma once

#include <vector>
#include <iostream>
#include <string>
#include <cmath>
#include <cstdint>
#include <stdio.h>
#include <chess.hpp>
#include <immintrin.h>
#include <fstream>
#include "constants.hpp"
#include "benchmark_fens.hpp"
#include "core.hpp"

namespace NNUE {

void compute_weight_permutation(int* permutation);

}; // namespace NNUE

