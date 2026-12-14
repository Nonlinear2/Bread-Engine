#pragma once

#include <assert.h>
#include <cstdint>
#include <cmath>
#include <array>

/*************
NNUE constants
*************/

constexpr int NUM_INPUT_BUCKETS = 8;
constexpr int INPUT_BUCKETS[64] = {
    0, 1, 2, 3,  3, 2, 1, 0,
    4, 4, 5, 5,  5, 5, 4, 4,
    6, 6, 6, 6,  6, 6, 6, 6,
    6, 6, 6, 6,  6, 6, 6, 6,
    7, 7, 7, 7,  7, 7, 7, 7,
    7, 7, 7, 7,  7, 7, 7, 7,
    7, 7, 7, 7,  7, 7, 7, 7,
    7, 7, 7, 7,  7, 7, 7, 7,
};

constexpr int NUM_OUTPUT_BUCKETS = 8;

constexpr int INPUT_SIZE = 768 * NUM_INPUT_BUCKETS;
constexpr int ACC_SIZE = 1536;

constexpr int L1_INPUT_SIZE = ACC_SIZE;
constexpr int L1_OUTPUT_SIZE = 16;

constexpr int L2_INPUT_SIZE = L1_OUTPUT_SIZE * 2; // * 2 comes from dual activation
constexpr int L2_OUTPUT_SIZE = 1;


constexpr int L0_WEIGHTS_SIZE = INPUT_SIZE * ACC_SIZE;
constexpr int L0_BIAS_SIZE = ACC_SIZE;

constexpr int L1_WEIGHTS_SIZE = L1_INPUT_SIZE * L1_OUTPUT_SIZE;
constexpr int L1_BIAS_SIZE = L1_OUTPUT_SIZE;

constexpr int L2_WEIGHTS_SIZE = L2_INPUT_SIZE * L2_OUTPUT_SIZE;
constexpr int L2_BIAS_SIZE = L2_OUTPUT_SIZE;

constexpr int BUCKETED_L1_WEIGHTS_SIZE = NUM_OUTPUT_BUCKETS * L1_WEIGHTS_SIZE;
constexpr int BUCKETED_L1_BIAS_SIZE = NUM_OUTPUT_BUCKETS * L1_BIAS_SIZE;

constexpr int BUCKETED_L2_WEIGHTS_SIZE = NUM_OUTPUT_BUCKETS * L2_WEIGHTS_SIZE;
constexpr int BUCKETED_L2_BIAS_SIZE = NUM_OUTPUT_BUCKETS * L2_BIAS_SIZE;

using Accumulator = std::array<int16_t, ACC_SIZE>;
using Accumulators = std::array<Accumulator, 2>;
using ClampedAccumulators = std::array<std::array<int8_t, ACC_SIZE>, 2>;

constexpr int FT_PERMUTATION[ACC_SIZE / 2] = {
    124, 697, 317, 381, 761, 468, 745, 730, 563, 88, 488, 503, 265, 87, 194, 16, 516, 343, 560, 245, 360, 107, 171, 688, 286, 236, 252, 682, 72, 662, 501, 378, 492, 437, 486, 422, 264, 222, 606, 369, 677, 421, 91, 129, 351, 639, 514, 700, 430, 8, 18, 531, 754, 595, 216, 7, 751, 627, 214, 323, 316, 342, 37, 683, 221, 115, 289, 731, 207, 670, 292, 400, 739, 155, 612, 522, 311, 407, 278, 223, 432, 26, 248, 423, 723, 428, 681, 3, 33, 512, 379, 580, 391, 243, 630, 206, 533, 744, 108, 727, 148, 263, 561, 5, 708, 420, 593, 347, 160, 262, 284, 238, 602, 334, 75, 138, 651, 636, 219, 106, 446, 502, 691, 157, 167, 570, 116, 276, 485, 470, 312, 567, 395, 620, 220, 715, 49, 386, 14, 557, 596, 32, 462, 96, 133, 702, 515, 740, 34, 228, 597, 749, 11, 376, 336, 494, 375, 346, 231, 442, 711, 144, 664, 50, 603, 714, 112, 409, 209, 382, 497, 535, 599, 71, 523, 192, 226, 656, 613, 495, 109, 288, 143, 306, 487, 587, 573, 758, 505, 519, 466, 759, 384, 471, 260, 68, 146, 724, 74, 735, 225, 328, 536, 559, 327, 465, 324, 191, 48, 239, 337, 348, 610, 253, 590, 51, 151, 35, 459, 9, 102, 10, 712, 302, 588, 101, 388, 38, 321, 650, 130, 329, 397, 528, 401, 660, 389, 633, 367, 258, 363, 490, 657, 131, 83, 472, 585, 616, 541, 117, 156, 187, 241, 22, 498, 393, 579, 635, 646, 122, 403, 415, 551, 296, 180, 93, 95, 764, 622, 30, 310, 460, 484, 405, 548, 270, 64, 710, 113, 299, 706, 480, 396, 246, 1, 169, 757, 687, 496, 412, 121, 195, 217, 705, 76, 20, 277, 173, 752, 436, 721, 404, 235, 689, 524, 80, 177, 571, 506, 364, 534, 320, 181, 373, 215, 287, 249, 184, 598, 479, 746, 110, 362, 137, 254, 100, 615, 314, 452, 368, 643, 680, 186, 372, 493, 229, 447, 145, 473, 704, 335, 196, 119, 308, 641, 19, 608, 318, 24, 520, 747, 213, 619, 518, 743, 537, 629, 556, 4, 212, 59, 358, 331, 345, 210, 244, 271, 655, 185, 300, 722, 564, 165, 525, 719, 147, 354, 298, 692, 211, 162, 631, 469, 398, 120, 293, 250, 36, 504, 12, 136, 454, 418, 517, 201, 453, 394, 601, 188, 604, 283, 230, 233, 728, 741, 174, 268, 538, 675, 738, 591, 463, 54, 686, 644, 166, 653, 632, 285, 359, 47, 765, 297, 583, 425, 440, 521, 111, 350, 703, 105, 736, 673, 609, 684, 200, 645, 84, 256, 634, 267, 408, 361, 190, 542, 197, 357, 666, 669, 27, 435, 695, 654, 419, 127, 305, 303, 410, 142, 584, 411, 340, 475, 429, 104, 6, 272, 203, 193, 753, 709, 558, 441, 614, 390, 344, 750, 28, 257, 92, 456, 508, 399, 15, 158, 443, 553, 685, 699, 589, 576, 118, 626, 333, 338, 628, 90, 261, 549, 729, 204, 380, 637, 477, 510, 618, 414, 577, 295, 427, 371, 60, 82, 349, 725, 690, 189, 55, 224, 330, 290, 77, 658, 717, 218, 694, 605, 458, 544, 89, 647, 339, 132, 464, 232, 322, 448, 355, 385, 21, 61, 227, 240, 199, 554, 481, 103, 179, 760, 652, 168, 507, 135, 720, 86, 319, 353, 406, 439, 737, 208, 53, 640, 491, 733, 125, 274, 455, 592, 461, 150, 141, 766, 668, 366, 259, 65, 23, 607, 565, 625, 17, 678, 698, 748, 550, 623, 45, 611, 718, 509, 242, 114, 572, 674, 97, 374, 99, 44, 451, 438, 56, 341, 153, 377, 79, 582, 123, 679, 500, 478, 332, 178, 732, 402, 417, 255, 251, 2, 170, 85, 304, 279, 433, 164, 767, 183, 672, 467, 434, 161, 511, 449, 352, 134, 57, 568, 387, 247, 176, 139, 291, 25, 58, 126, 659, 40, 69, 555, 159, 756, 370, 575, 482, 140, 663, 543, 566, 275, 713, 499, 545, 696, 552, 309, 237, 282, 128, 742, 175, 755, 383, 163, 547, 149, 0, 273, 762, 539, 530, 266, 581, 63, 269, 66, 98, 649, 426, 726, 707, 154, 280, 152, 676, 416, 529, 586, 81, 546, 202, 457, 667, 315, 716, 513, 413, 532, 234, 281, 574, 540, 621, 365, 624, 526, 527, 42, 41, 94, 294, 70, 31, 600, 763, 569, 326, 39, 62, 665, 392, 182, 43, 693, 578, 474, 198, 205, 424, 476, 431, 671, 562, 78, 29, 594, 734, 444, 67, 450, 489, 356, 445, 701, 301, 73, 648, 13, 325, 483, 307, 617, 661, 638, 172, 642, 46, 313, 52
};

/****************
history constants
****************/

constexpr int PAWN_CORRHIST_SIZE = 16384;
constexpr int MINOR_CORRHIST_SIZE = 16384;
constexpr int MAJOR_CORRHIST_SIZE = 16384;
constexpr int NONPAWN_CORRHIST_SIZE = 16384;


/**************
chess constants
**************/

constexpr int NUM_COLORS = 2;
constexpr int NUM_PIECES = 12;
constexpr int NUM_PIECETYPES = 6;
constexpr int NUM_SQUARES = 64;

/****************
general constants
****************/

constexpr int NUM_GENFENS_RANDOM_MOVES = 10;
constexpr int GENFENS_FILTER_DEPTH = 9;
constexpr int GENFENS_MAX_VALUE = 600;

constexpr int TT_MIN_SIZE = 2;
constexpr int TT_MAX_SIZE = 1048576;

constexpr int MAX_PLY = 256;
constexpr int STACK_PADDING_SIZE = 2;

constexpr int BENCHMARK_DEPTH = 12;
constexpr int LONG_BENCHMARK_DEPTH = 18;

constexpr int ENGINE_MAX_DEPTH = 255;

constexpr int DEPTH_UNSEARCHED = -1;
constexpr int DEPTH_QSEARCH = 0;

constexpr int QSEARCH_SOFT_DEPTH_LIMIT = 6;
constexpr int QSEARCH_HARD_DEPTH_LIMIT = 15;

constexpr int LMR_NUM_FEATURES = 10;
constexpr int LMR_TABLE_SIZE = 1 << LMR_NUM_FEATURES;

/*****
scores
*****/

constexpr int BEST_MOVE_SCORE = 100'000;
constexpr int WORST_MOVE_SCORE = -100'000;

constexpr int MAX_MATE_PLY = 200;

constexpr int BEST_VALUE = 32'498;
constexpr int TB_VALUE = 32'499;
constexpr int MATE_VALUE = 32'700;
constexpr int INFINITE_VALUE = 32'701;
constexpr int NO_VALUE = 32'702;

constexpr int SEE_KING_VALUE = 150'000;

// |    value            |          name                    | is_valid  | is_mate   | is_decisive |
// ================================================================================================
// |       ...           |       xxx                        |   crash   | crash     | crash
// |      -32702         | -NO_VALUE                        |   false   | false     | crash
// |      -32701         | -INFINITE_VALUE                  |   false   | false     | crash
// |      -32700         | -MATE_VALUE (mate in 0)          |   true    | true      | true
// | -32699, ..., -32501 |       ...                        |   true    | true      | true
// |      -32500         | -MATE_VALUE+200 (mate in 200)    |   true    | true      | true
// |      -32499         | -TB_VALUE                        |   true    | false     | true

// |      -32498         | -BEST_VALUE                      |   true    | false     | false
// | -32498, ..., 32498  | valid eval range                 |   true    | false     | false
// |       32498         | BEST_VALUE                       |   true    | false     | false

// |       32499         | TB_VALUE                         |   true    | false     | true
// |       32500         | MATE_VALUE-200 (mate in 200)     |   true    | true      | true
// |  32501, ..., 32699  |       ...                        |   true    | true      | true
// |       32700         | MATE_VALUE (mate in 0)           |   true    | true      | true
// |       32701         | INFINITE_VALUE                   |   false   | false     | crash
// |       32702         | NO_VALUE                         |   false   | false     | crash
// |       ...           |       xxx                        |   crash   | crash     | crash

constexpr int is_valid(int value){
    assert(std::abs(value) <= NO_VALUE);
    return std::abs(value) < INFINITE_VALUE;
}

constexpr bool is_mate(int value){
    assert(std::abs(value) <= NO_VALUE);
    return (std::abs(value) >= MATE_VALUE - MAX_MATE_PLY && std::abs(value) <= MATE_VALUE);
}

constexpr bool is_win(int value){
    assert(is_valid(value));
    return value >= TB_VALUE;
}

constexpr bool is_loss(int value){
    assert(is_valid(value));
    return value <= -TB_VALUE;
}

constexpr bool is_decisive(int value){
    return is_win(value) || is_loss(value);
}

constexpr bool is_regular_eval(int value, bool zws_safe = true){
    assert(std::abs(value) <= NO_VALUE);
    return std::abs(value) <= BEST_VALUE - (zws_safe ? 1 : 0);
}