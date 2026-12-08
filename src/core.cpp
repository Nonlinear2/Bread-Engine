#include "core.hpp"
#include "searcher.hpp"

UNACTIVE_TUNEABLE(opp_1, int, 77, 0, 10000, 25, 0.002);
UNACTIVE_TUNEABLE(rbon_1, int, 103, 0, 10000, 20, 0.002);
UNACTIVE_TUNEABLE(rbon_2, int, 99, 0, 10000, 16, 0.002);
UNACTIVE_TUNEABLE(rbon_3, int, 729, 0, 10000, 160, 0.002);
UNACTIVE_TUNEABLE(rbon_4, int, 167, 0, 10000, 36, 0.002);
UNACTIVE_TUNEABLE(r_1, int, 198, 0, 10000, 35, 0.002);
UNACTIVE_TUNEABLE(r_2, int, 342, 0, 10000, 57, 0.002);
UNACTIVE_TUNEABLE(rfp_1, int, 99, 0, 10000, 23, 0.002);
UNACTIVE_TUNEABLE(rfp_2, int, 18, 0, 10000, 7, 0.002);
UNACTIVE_TUNEABLE(rfp_3, int, 36, 0, 10000, 7, 0.002);
UNACTIVE_TUNEABLE(rfp_4, int, 74, -100, 10000, 14, 0.002);
UNACTIVE_TUNEABLE(rfp_5, int, 31, 0, 10000, 6, 0.002);
UNACTIVE_TUNEABLE(rfp_6, int, 393, 0, 10000, 68, 0.002);
UNACTIVE_TUNEABLE(nmp_1, int, 128, -50, 10000, 21, 0.002);
UNACTIVE_TUNEABLE(nmp_2, int, 30, -300, 10000, 5, 0.002);
UNACTIVE_TUNEABLE(nmp_3, int, 125, 0, 10000, 22, 0.002);
UNACTIVE_TUNEABLE(sprob_1, int, 507, 0, 10000, 90, 0.002);
UNACTIVE_TUNEABLE(lmp_1, int, 121, 0, 1000, 17, 0.002);
UNACTIVE_TUNEABLE(lmp_2, int, 201, 0, 1000, 40, 0.002);
UNACTIVE_TUNEABLE(lmp_3, int, 79, 0, 1000, 15, 0.002);
UNACTIVE_TUNEABLE(lmp_4, int, 114, 0, 1000, 32, 0.002);
UNACTIVE_TUNEABLE(lmp_5, int, 46, 0, 1000, 12, 0.002);
UNACTIVE_TUNEABLE(lmp_6, int, 129, 0, 1000, 30, 0.002);
UNACTIVE_TUNEABLE(see_1, int, 54, 0, 1000, 11, 0.002);
UNACTIVE_TUNEABLE(see_2, int, 12, 0, 100, 0.5, 0.002);
UNACTIVE_TUNEABLE(see_3, int, 46, 0, 1000, 8, 0.002);
UNACTIVE_TUNEABLE(see_4, int, 10, 0, 100, 0.5, 0.002);
UNACTIVE_TUNEABLE(se_1, int, 8, 0, 100, 0.5, 0.002);
UNACTIVE_TUNEABLE(se_2, int, 2, 0, 100, 0.5, 0.002);
UNACTIVE_TUNEABLE(lmr_1, int, 11, 0, 23, 0.5, 0.002);
UNACTIVE_TUNEABLE(cont_1, int, 1623, 0, 10000, 260, 0.002);
UNACTIVE_TUNEABLE(cont_2, int, 1805, 0, 10000, 248, 0.002);
UNACTIVE_TUNEABLE(cont_3, int, 78, 0, 1500, 14, 0.002);
UNACTIVE_TUNEABLE(cont_4, int, 145, 0, 1500, 23, 0.002);
UNACTIVE_TUNEABLE(cont_5, int, 54, 0, 1500, 8, 0.002);
UNACTIVE_TUNEABLE(cont_6, int, 22, 0, 1500, 5, 0.002);
UNACTIVE_TUNEABLE(cont_7, int, 342, 0, 3000, 67, 0.002);
UNACTIVE_TUNEABLE(qs_fp_1, int, 2684, 0, 3000, 424, 0.002);
UNACTIVE_TUNEABLE(qs_see_1, int, 271, 0, 1000, 54, 0.002);
UNACTIVE_TUNEABLE(qs_p_1, int, 2169, 0, 5000, 303, 0.002);
UNACTIVE_TUNEABLE(cthis_1, int, 4364, 0, 30000, 1077, 0.002);
UNACTIVE_TUNEABLE(cthis_2, int, 1159, 0, 3000, 194, 0.002);
UNACTIVE_TUNEABLE(qs_p_idx, int, 7, 0, 20, 0.5, 0.002);
UNACTIVE_TUNEABLE(asp_1, int, 25, 0, 5000, 7, 0.002);
UNACTIVE_TUNEABLE(asp_2, int, 65, 0, 5000, 82, 0.002);
// TUNEABLE(red_1, int, 982, 0, 10000, 175, 0.002);
// TUNEABLE(red_2, int, 1264, 0, 10000, 195, 0.002);
// TUNEABLE(red_3, int, 2146, 0, 10000, 370, 0.002);
// TUNEABLE(red_4, int, 773, 0, 10000, 156, 0.002);
// TUNEABLE(red_5, int, 2747, 0, 10000, 504, 0.002);
// TUNEABLE(red_6, int, 807, 0, 10000, 136, 0.002);
// TUNEABLE(red_7, int, 599, 0, 10000, 130, 0.002);
UNACTIVE_TUNEABLE(red_8, int, 171, 0, 10000, 41, 0.002);
UNACTIVE_TUNEABLE(ext_1, int, 21, 0, 10000, 4, 0.002);
UNACTIVE_TUNEABLE(ext_2, int, 125, 0, 10000, 24, 0.002);
UNACTIVE_TUNEABLE(ext_3, int, 17, 0, 10000, 3, 0.002);
UNACTIVE_TUNEABLE(red_th_1, int, 2598, 0, 10000, 381, 0.002);
UNACTIVE_TUNEABLE(red_th_2, int, 1421, 0, 10000, 233, 0.002);
UNACTIVE_TUNEABLE(corr_1, int, 464, 0, 10000, 67, 0.002);
UNACTIVE_TUNEABLE(corr_2, int, 282, 0, 10000, 53, 0.002);
UNACTIVE_TUNEABLE(corr_3, int, 264, 0, 10000, 46, 0.002);
UNACTIVE_TUNEABLE(corr_4, int, 156, 0, 10000, 35, 0.002);
UNACTIVE_TUNEABLE(corr_5, int, 249, 0, 10000, 48, 0.002);
UNACTIVE_TUNEABLE(corr_6, int, 870, 0, 10000, 120, 0.002);
UNACTIVE_TUNEABLE(de_1, int, 57, 0, 10000, 11, 0.002);

constexpr std::array<int, LMR_TABLE_SIZE> get_lmr_table(){
    return {
        164, -865, -1492, -2103, -17, -856, -1321, -2251, 90, -1035, -1221, -2307, 2136, 1289, 702, -112, 100, 
        -1131, -1255, -2095, -135, -1084, -1166, -2380, 791, -101, -384, -1461, 2996, 2074, 1665, 814, 2839, 1829, 
        1453, 486, 2984, 1682, 1534, 362, 2744, 1751, 1760, 669, 5077, 3903, 3698, 2577, 2665, 1819, 1695, 573, 2663, 
        1657, 1389, 548, 3491, 2366, 2134, 1084, 5602, 4651, 4304, 3319, 146, -1041, -1419, -2156, 24, -892, -1139, 
        -2314, 68, -804, -1450, -2217, 2110, 1047, 807, -189, -53, -1099, -1250, -2305, 82, -1008, -1376, -2256, 773, 
        -238, -636, -1509, 2935, 2065, 1819, 922, 2794, 1807, 1425, 648, 2830, 1924, 1506, 530, 2717, 1888, 1672, 586, 
        4803, 3926, 3512, 2412, 2912, 1761, 1204, 482, 2832, 1781, 1309, 657, 3565, 2581, 2164, 1219, 5578, 4904, 4144, 
        3417, -150, -1085, -1281, -2450, -67, -931, -1351, -2183, -40, -721, -1179, -2232, 2268, 959, 905, 69, -97, -894, 
        -1178, -2256, 55, -826, -1213, -2245, 779, -2, -631, -1494, 3031, 1994, 1628, 560, 2768, 1930, 1571, 472, 2644, 
        1899, 1389, 389, 2745, 1827, 1347, 606, 4852, 3964, 3597, 2574, 2877, 1699, 1553, 360, 2835, 1825, 1374, 396, 3676, 
        2454, 2410, 1315, 5666, 4538, 4419, 3400, 909, -194, -367, -1454, 921, -33, -360, -1305, 642, -14, -395, -1415, 3025, 
        2032, 1694, 717, 716, 26, -563, -1561, 699, -215, -445, -1310, 1831, 672, 170, -805, 3888, 2633, 2578, 1472, 3609, 
        2669, 2347, 1354, 3674, 2720, 2235, 1417, 3678, 2459, 2329, 1224, 5562, 4896, 4579, 3599, 3315, 2520, 2363, 1302, 
        3691, 2675, 2257, 1355, 4324, 3370, 3192, 2199, 6409, 5461, 5294, 4256, 104, -895, -1251, -2295, -104, -1055, -1262, 
        -2164, -118, -1179, -1279, -2236, 2033, 1025, 954, -10, -111, -1096, -1180, -2345, -45, -934, -1128, -2125, 724, -480, 
        -570, -1634, 2858, 1697, 1522, 411, 2677, 1715, 1458, 382, 2793, 1659, 1592, 439, 2842, 1949, 1375, 626, 4888, 3932, 3750, 
        2661, 2679, 1942, 1578, 525, 2836, 1711, 1435, 487, 3698, 2737, 2379, 1440, 5704, 4684, 4371, 3430, 119, -1126, -1216, -2456, 
        90, -895, -1260, -2105, 67, -934, -1259, -2171, 2274, 1257, 626, 62, -104, -743, -1281, -2245, 170, -1252, -1315, -2287, 688, 
        -172, -600, -1519, 2902, 1880, 1894, 548, 2826, 1664, 1465, 553, 2799, 1596, 1631, 511, 2821, 1519, 1578, 542, 4932, 3805, 3640, 
        2584, 2817, 1580, 1411, 575, 2761, 1922, 1325, 597, 3459, 2342, 2282, 1240, 5733, 4849, 4194, 3495, 88, -946, -1137, -2395, 143, 
        -955, -1205, -2159, 111, -1008, -1351, -2269, 2193, 1121, 1020, 87, -97, -905, -1379, -2283, -236, -1134, -1245, -2232, 859, -77, 
        -634, -1308, 3255, 2104, 1457, 991, 2746, 1857, 1596, 443, 2467, 1884, 1358, 562, 2717, 1782, 1430, 260, 4612, 3864, 3650, 2934, 2750, 
        1889, 1647, 791, 2630, 1651, 1490, 618, 3531, 2624, 2103, 1323, 5893, 4661, 4383, 3337, 832, -102, -461, -1389, 825, -283, -443, -1493, 
        1039, -1, -510, -1309, 3049, 1991, 1964, 781, 973, -343, -438, -1619, 674, -159, -523, -1414, 1328, 664, 604, -472, 3812, 2618, 2482, 1411, 
        3599, 2578, 2110, 1256, 3509, 2622, 2215, 1334, 3579, 2368, 2207, 1305, 5762, 4720, 4549, 3473, 3433, 2553, 2430, 1265, 3627, 2634, 2227, 
        1139, 4364, 3468, 2935, 2112, 6451, 5604, 5105, 4176, 9, -1223, -1100, -2061, 149, -773, -1190, -2233, 141, -780, -1327, -2400, 2300, 1209, 
        766, 99, 74, -990, -1231, -2312, -123, -1060, -1172, -2350, 813, -23, -627, -1383, 2937, 1935, 1690, 593, 2660, 1704, 1387, 565, 2641, 1573, 
        1473, 343, 2835, 1742, 1424, 513, 4880, 4014, 3685, 2632, 2671, 1944, 1375, 282, 3033, 1693, 1555, 618, 3662, 2734, 2437, 1312, 5748, 4876, 
        4160, 3451, 172, -987, -1416, -2331, -42, -725, -1293, -2244, 18, -974, -1352, -2338, 2118, 1283, 579, -103, -16, -1018, -1166, -2200, 24, 
        -797, -1025, -2224, 715, 34, -401, -1227, 2983, 1989, 1922, 896, 2748, 1765, 1453, 409, 2794, 1972, 1548, 455, 2867, 1718, 1500, 544, 4944, 
        3720, 3587, 2516, 2494, 1835, 1176, 487, 2613, 1639, 1471, 491, 3442, 2432, 2131, 1153, 5640, 4692, 4450, 3243, -193, -947, -1505, -2161, 134, 
        -1136, -1111, -2201, -164, -963, -1477, -2168, 2021, 1141, 1028, -47, 51, -1039, -1292, -2332, -223, -1043, -1283, -2130, 766, -369, -484, -1622, 
        2936, 1928, 1567, 690, 2952, 1697, 1650, 548, 2499, 1804, 1520, 665, 2582, 1905, 1536, 531, 4887, 3812, 3555, 2647, 2887, 1787, 1534, 427, 2639, 
        1820, 1482, 691, 3599, 2617, 2219, 1292, 5581, 4627, 4415, 3337, 730, -341, -495, -1618, 842, -327, -551, -1326, 729, -343, -506, -1501, 2891, 
        2045, 1617, 544, 795, -345, -308, -1536, 703, -363, -565, -1299, 1565, 594, 196, -659, 3819, 2543, 2715, 1343, 3525, 2799, 2129, 1196, 3318, 
        2454, 2258, 1283, 3466, 2475, 2217, 1228, 5746, 4589, 4490, 3262, 3432, 2506, 2239, 1118, 3579, 2741, 2315, 1347, 4245, 3414, 3016, 2087, 6419, 
        5485, 5023, 4180, 716, -344, -361, -1642, 675, -345, -519, -1654, 492, -238, -432, -1497, 2918, 1841, 1542, 450, 671, -554, -719, -1663, 481, 
        -335, -727, -1706, 1544, 143, 191, -922, 3673, 2509, 2136, 937, 3342, 2459, 1873, 1042, 3193, 2397, 2238, 1051, 3182, 2312, 2127, 1186, 5432, 
        4603, 4294, 3188, 3268, 2423, 2272, 1087, 3137, 2463, 2058, 983, 4203, 3239, 3066, 1994, 6280, 5349, 5009, 4007, 734, -359, -860, -1553, 651, 
        -347, -447, -1548, 386, -468, -507, -1499, 2809, 1813, 1415, 602, 688, -300, -620, -1484, 587, -367, -732, -1558, 1333, 546, 18, -892, 3467, 
        2583, 2303, 1247, 3190, 2296, 2058, 1077, 3592, 2469, 2049, 979, 3203, 2441, 2039, 984, 5447, 4864, 4139, 3185, 3328, 2395, 2041, 1275, 3409, 
        2423, 2082, 1144, 4225, 3084, 2851, 1850, 6411, 5217, 5105, 3907, 504, -278, -516, -1464, 659, -286, -647, -1501, 726, -376, -285, -1675, 2763, 
        1756, 1305, 393, 703, -358, -632, -1661, 757, -450, -716, -1579, 1484, 380, 283, -987, 3561, 2698, 2149, 1347, 3377, 2311, 2104, 1055, 3569, 2427, 
        2334, 1015, 3333, 2598, 2055, 1253, 5466, 4505, 3986, 3172, 3300, 2250, 2061, 1062, 3267, 2252, 2046, 1181, 4231, 3105, 2757, 2028, 6285, 5257, 4865, 
        3944, 1294, 262, 199, -806, 1464, 481, 192, -648, 1476, 378, 230, -687, 3393, 2552, 2359, 1252, 1482, 435, 216, -915, 1408, 294, 247, -626, 2187, 1086, 
        1098, -58, 4389, 3497, 3017, 2213, 4265, 3258, 2732, 1895, 4297, 3252, 2947, 1607, 3972, 3161, 2900, 1987, 6290, 5363, 5162, 4159, 4094, 2964, 2857, 
        1902, 4007, 2990, 3036, 1986, 4907, 4028, 3638, 2737, 7183, 5898, 5894, 4546
    };
}

TUNEABLE_ARRAY(lmr_table, LMR_TABLE_SIZE, get_lmr_table,
               -8000, 15000, 300, 0.002)

int nnue_evaluate(NnueBoard& pos){
    return pos.evaluate();
}

SearchLimit get_time_limit(float time_left, int num_moves_out_of_book, int num_moves_until_time_control=0, int increment=0){
    float soft_target = num_moves_until_time_control == 0
        ? time_left / 20
        : time_left / (num_moves_until_time_control+5);

    float hard_target = 3*soft_target / 2; // this must be less than time_left

    return SearchLimit(
        LimitType::Time,
        static_cast<int>(soft_target + 0.9F*increment),
        static_cast<int>(hard_target + 0.9F*increment)
    );
}

Engine::Engine(bool is_main_thread, TranspositionTable& tt, WorkerPool& worker_pool)
    : is_main_thread(is_main_thread),
      tt(tt),
      worker_pool(worker_pool) {};

int Engine::get_corrhist(Color color){
    return (corr_1 * pawn_corrhist.get(color, pos.get_pawn_key()) 
           + corr_2 * minor_corrhist.get(color, pos.get_minor_key())
           + corr_3 * major_corrhist.get(color, pos.get_major_key())
           + corr_4 * nonpawn_corrhist[color].get(color, pos.get_nonpawn_key(color))
           + corr_5 * nonpawn_corrhist[color].get(~color, pos.get_nonpawn_key(~color))
        ) / 32768;
}

bool Engine::update_interrupt_flag(){
    SearchLimit curr_limit = limit.load();
    switch (curr_limit.type){
        case LimitType::Time:
            if (timer.elapsed() >= curr_limit.soft_value 
                || timer.elapsed() >= curr_limit.value)
                interrupt_flag = true;
            break;
        case LimitType::Nodes:
            if (nodes >= curr_limit.value)
                interrupt_flag = true;
            break;
        default:
            break;
    }
    return interrupt_flag;
}

void Engine::clear_state(){
    capt_history.clear();
    history.clear();
    pawn_corrhist.clear();
    minor_corrhist.clear();
    major_corrhist.clear();
    nonpawn_corrhist[0].clear();
    nonpawn_corrhist[1].clear();
    cont_history.clear();
    cont_history2.clear();
    killer_moves.clear();
}

void Engine::save_state(std::string file){
    std::ofstream ofs(file, std::ios::binary | std::ios::out);
    if (!ofs) {
        std::cout << "Could not open file for writing." << std::endl;
        return;
    }

    tt.save_to_stream(ofs);
    capt_history.save_to_stream(ofs);
    history.save_to_stream(ofs);
    pawn_corrhist.save_to_stream(ofs);
    minor_corrhist.save_to_stream(ofs);
    major_corrhist.save_to_stream(ofs);
    nonpawn_corrhist[0].save_to_stream(ofs);
    nonpawn_corrhist[1].save_to_stream(ofs);
    cont_history.save_to_stream(ofs);
    cont_history2.save_to_stream(ofs);
    killer_moves.save_to_stream(ofs);

    ofs.close();
}

void Engine::load_state(std::string file){
    std::ifstream ifs(file, std::ios::binary | std::ios::in);
    if (!ifs) {
        std::cout << "Could not open file for reading." << std::endl;
        return;
    }

    tt.load_from_stream(ifs);
    capt_history.load_from_stream(ifs);
    history.load_from_stream(ifs);
    pawn_corrhist.load_from_stream(ifs);
    minor_corrhist.load_from_stream(ifs);
    major_corrhist.load_from_stream(ifs);
    nonpawn_corrhist[0].load_from_stream(ifs);
    nonpawn_corrhist[1].load_from_stream(ifs);
    cont_history.load_from_stream(ifs);
    cont_history2.load_from_stream(ifs);
    killer_moves.load_from_stream(ifs);

    ifs.close();
}

std::pair<std::string, std::string> Engine::get_pv_pmove(){
    std::string pv = "";
    std::string ponder_move = "";

    Board pv_visitor = pos;

    for (int i = 0; i < root_depth; i++){
        bool is_hit;
        TTData transposition = tt.probe(is_hit, pv_visitor.hash(), false);
        if (transposition.move == Move::NO_MOVE || pv_visitor.isRepetition(2)
            || pv_visitor.isHalfMoveDraw() || pv_visitor.isInsufficientMaterial())
            break;

        if (i == 1)
            ponder_move = uci::moveToUci(transposition.move);

        pv += " " + uci::moveToUci(transposition.move);
        pv_visitor.makeMove(transposition.move);
    }
    return std::pair(pv, ponder_move);
}

Move Engine::iterative_deepening(SearchLimit limit_){
    assert(is_nonsense || nonsense_stage == Nonsense::STANDARD);

    if (is_nonsense){
        srand((unsigned int)time(NULL));
        if (pos.fullMoveNumber() < 3){
            Move move = Nonsense::play_bongcloud(pos);
            if (move != Move::NO_MOVE)
                return move;
        }
    }

    if (nonsense_stage >= Nonsense::PROMOTE && limit_.type == LimitType::Time)
        limit = SearchLimit(LimitType::Time, std::min(limit_.value, 200)); // move quickly
    else
        limit = limit_;

    timer.reset();

    std::string ponder_move = "";

    Move best_move = Move::NO_MOVE;
    engine_color = pos.sideToMove();

    killer_moves.clear();

    nodes = 0;
    tb_hits = 0;
    seldepth = 0;
    root_depth = 0;

    root_moves.clear();

    // initialize stack
    for (int i = 0; i < MAX_PLY + STACK_PADDING_SIZE; i++)
        stack[i] = Stack();

    bool root_tb_hit = tablebase_loaded && TB::probe_root_dtz(pos, best_move, root_moves, is_nonsense);
    if (root_tb_hit && !(is_nonsense && best_move.score() == TB_VALUE && !Nonsense::only_knight_bishop(pos))){
        if (is_main_thread){
            std::cout << "info depth 0 seldepth 0";
            std::cout << " score cp " << best_move.score();
            std::cout << " nodes 0 nps 0";
            std::cout << " tbhits 0";
            std::cout << " time " << timer.elapsed();
            std::cout << " hashfull " << tt.hashfull();
            std::cout << " pv " << uci::moveToUci(best_move) << std::endl;
            std::cout << "bestmove " << uci::moveToUci(best_move) << std::endl;
        }
        return best_move;
    };

    switch (nonsense_stage){
        case Nonsense::TAKE_PIECES:
            if (!Nonsense::enough_material_for_nonsense(pos)){
                nonsense_stage = Nonsense::STANDARD;
                break;
            }

            if (root_tb_hit || pos.them(engine_color).count() == 1){
                tt.clear();
                clear_state();
                evaluate = Nonsense::evaluate;
                nonsense_stage = Nonsense::PROMOTE;
            }
            break;

        case Nonsense::PROMOTE:
            if (!Nonsense::enough_material_for_nonsense(pos)){
                nonsense_stage = Nonsense::STANDARD;
                break;
            }

            if (Nonsense::only_knight_bishop(pos)){
                tt.clear();
                clear_state();
                evaluate = nnue_evaluate;
                nonsense_stage = Nonsense::CHECKMATE;
            }
            break;

        default:
            break;
    }
    int best_move_changes = 0;
    while (true){
        root_depth++;

        int asp_alpha;
        int asp_beta;
        if (root_depth <= 6){
            asp_alpha = -INFINITE_VALUE;
            asp_beta = INFINITE_VALUE;
        } else {
            int margin = asp_1 + asp_2 * std::abs(best_move.score()) / 1024;
            asp_alpha = std::clamp(best_move.score() - margin, -INFINITE_VALUE, INFINITE_VALUE);
            asp_beta = std::clamp(best_move.score() + margin, -INFINITE_VALUE, INFINITE_VALUE);
        }

        while (true){
            negamax<true>(root_depth, asp_alpha, asp_beta, root_ss, false);

            if (best_move != Move::NO_MOVE && best_move != root_moves[0])
                best_move_changes++;

            if (is_valid(root_moves[0].score()))
                best_move = root_moves[0];

            assert(is_valid(best_move.score()));

            if (interrupt_flag)
                break;

            if (best_move.score() <= asp_alpha){
                asp_alpha -= asp_beta - asp_alpha;

                auto curr_limit = limit.load();
                if (curr_limit.type == LimitType::Time){
                    curr_limit.value = 6 * curr_limit.value / 5;
                    limit.store(curr_limit);
                }
            }
            else if (best_move.score() >= asp_beta)
                asp_beta += asp_beta - asp_alpha;
            else
                break;

            asp_alpha = std::clamp(asp_alpha, -INFINITE_VALUE, INFINITE_VALUE);
            asp_beta = std::clamp(asp_beta, -INFINITE_VALUE, INFINITE_VALUE);
        }

        if (is_main_thread){
            std::string pv;
            std::pair<std::string, std::string> pv_pmove = get_pv_pmove();
            pv = pv_pmove.first;
            if (pv_pmove.second.size() > 0)
                ponder_move = pv_pmove.second;
    
    
            // do not count interrupted searches in depth
            std::cout << "info depth " << root_depth - interrupt_flag;
            std::cout << " seldepth " << seldepth;
            if (is_mate(best_move.score()))
                std::cout << " score mate " << get_mate_in_moves(best_move.score()); 
            else
                std::cout << " score cp " << best_move.score();
    
            uint64_t total_nodes = worker_pool.total_node_count(); // aggregate across all threads

            std::cout << " nodes " << total_nodes;
            std::cout << " nps " << total_nodes * 1000 / timer.elapsed();
            std::cout << " tbhits " << tb_hits;
            std::cout << " time " << timer.elapsed();
            std::cout << " hashfull " << tt.hashfull();
            std::cout << " pv" << pv << std::endl;
        }

        // should the search really stop if there is a mate for the oponent?
        if (interrupt_flag
            || is_mate(best_move.score())
            || root_depth >= ENGINE_MAX_DEPTH
            || (limit.load().type == LimitType::Depth && root_depth == limit.load().value)
            || (limit.load().type == LimitType::Nodes && nodes >= limit.load().value))
            break;
        
        if (limit.load().type == LimitType::Time){
            if (best_move_changes < 1 && timer.elapsed() > 2*limit.load().value / 3)
                break;
            if (timer.elapsed() > limit.load().hard_value)
                break;
        }
    }

    if (is_nonsense){
        Nonsense::display_info();
        if (nonsense_stage == Nonsense::STANDARD){
            const int queen_value = piece_value[static_cast<int>(PieceType::QUEEN)];
            if (Nonsense::enough_material_for_nonsense(pos)
                && (pos.them(engine_color).count() == 1 
                    || (Nonsense::material_evaluate(pos) > queen_value
                        && best_move.score() > 3 * queen_value / 2)))
            {
                tt.clear();
                clear_state();
                nonsense_stage = Nonsense::TAKE_PIECES;
            }
        }
    }

    if (is_main_thread){
        worker_pool.interrupt();

        std::cout << "bestmove " << uci::moveToUci(best_move);
        if (ponder_move.size() > 0)
            std::cout << " ponder " << ponder_move;
        std::cout << std::endl;
    }

    interrupt_flag = false;
    return best_move;
}

template<bool pv>
int Engine::negamax(int depth, int alpha, int beta, Stack* ss, bool cutnode){
    assert(alpha < INFINITE_VALUE && beta > -INFINITE_VALUE);
    assert(depth <= ENGINE_MAX_DEPTH);
    assert(alpha < beta);
    assert(pv || (alpha == beta - 1));

    const bool root_node = ss == root_ss;
    assert(!root_node || pos.isGameOver().second == GameResult::NONE);

    const int ply = ss - root_ss;
    assert(ply < MAX_PLY); // avoid stack overflow

    if (interrupt_flag || ((nodes & 2047) == 0 && update_interrupt_flag()))
        return NO_VALUE;
    nodes.fetch_add(1, std::memory_order_relaxed);

    if (ply > seldepth)
        seldepth = ply;

    if (root_node)
        pos.synchronize();

    // a stalemate will be processed after the move generation
    else if (pos.isRepetition(1))
        return 0;

    if (pos.isRepetition(2) || pos.isHalfMoveDraw() || pos.isInsufficientMaterial())
        return 0;

    if (ply >= MAX_PLY - 1)
        return evaluate(pos);

    // transpositions will be checked inside of qsearch
    // if isRepetition(1), qsearch will not consider the danger of draw as it searches captures.
    if (depth <= 0)
        return qsearch<pv>(alpha, beta, 0, ss);

    int uncorrected_static_eval, eval;

    // tablebase probe
    if (!root_node && tablebase_loaded && TB::probe_wdl(pos, eval)){
        tb_hits++;
        if (nonsense_stage == Nonsense::STANDARD
            || nonsense_stage == Nonsense::CHECKMATE
            || eval == 0)
            return eval;
    }

    // mate distance pruning
    if (!root_node){
        alpha = std::max(pos_to_root_mate_value(-MATE_VALUE, ply), alpha);
        beta  = std::min(pos_to_root_mate_value(MATE_VALUE, ply), beta);
        if (alpha >= beta)
            return alpha;
    }

    int max_value = -INFINITE_VALUE;
    Move best_move = Move::NO_MOVE;
    Move move;
    int value;
    Piece prev_piece = (ss - 1)->moved_piece;
    Square prev_to = ((ss - 1)->curr_move == Move::NULL_MOVE || (ss - 1)->curr_move == Move::NO_MOVE)
                     ? Square::NO_SQ : (ss - 1)->curr_move.to();
    Piece prev_piece2 = (ss - 2)->moved_piece;
    Square prev_to2 = ((ss - 2)->curr_move == Move::NULL_MOVE || (ss - 2)->curr_move == Move::NO_MOVE)
                      ? Square::NO_SQ : (ss - 2)->curr_move.to();

    const int initial_alpha = alpha;
    uint64_t zobrist_hash = pos.hash();
    ss->depth = depth;

    SortedMoveGen move_gen = SortedMoveGen<GenType::NORMAL>(
        root_node ? &root_moves : NULL, prev_piece, prev_to, prev_piece2, prev_to2, pos, depth,
        killer_moves, history, cont_history, cont_history2, capt_history
    );

    if (root_node && root_moves.empty()){
        movegen::legalmoves(root_moves, pos);
        assert(!root_moves.empty());

        move_gen.prepare_capture_sort();
        move_gen.prepare_quiet_sort();
        for (int i = 0; i < root_moves.size(); i++)
            move_gen.set_score(root_moves[i]);

        std::stable_sort(root_moves.begin(), root_moves.end(),
            [](const Move a, const Move b){ return a.score() > b.score(); });

        for (Move& m: root_moves)
            m.setScore(NO_VALUE);
    }

    bool is_hit;
    TTData transposition = tt.probe(is_hit, zobrist_hash, pv);
    if (is_mate(transposition.value))
        transposition.value = pos_to_root_mate_value(transposition.value, ply);
    
    chess::Move excluded_move = ss->excluded_move;
    if (!root_node && !pv && transposition.depth > depth - (transposition.value <= beta)
        && excluded_move == Move::NO_MOVE){

        switch (transposition.flag){
            case TFlag::EXACT:
                return transposition.value;
            case TFlag::LOWER_BOUND:
                alpha = std::max(alpha, transposition.value);
                break;
            case TFlag::UPPER_BOUND:
                beta = std::min(beta, transposition.value);
                break;
            default:
                break;
        }
    }

    // we need to do a cutoff check because we updated alpha/beta.
    // no need to store in transposition table as is already there.
    if (beta <= alpha)
        return transposition.value;

    move_gen.set_tt_move(transposition.move);

    uncorrected_static_eval = transposition.static_eval;

    if (uncorrected_static_eval == NO_VALUE)
        uncorrected_static_eval = evaluate(pos);

    ss->static_eval = std::clamp(
        uncorrected_static_eval + get_corrhist(pos.sideToMove()), -BEST_VALUE, BEST_VALUE
    );

    if (!is_valid(transposition.value) || is_decisive(transposition.value))
        eval = ss->static_eval;
    else
        eval = transposition.value;

    bool improving = is_valid(ss->static_eval) && is_valid((ss - 2)->static_eval)
        && ss->static_eval > (ss - 2)->static_eval;

    bool opponent_worsening = is_valid(ss->static_eval) && is_valid((ss - 1)->static_eval)
        && ss->static_eval > -(ss - 1)->static_eval;

    bool tt_capture = transposition.move != Move::NO_MOVE && pos.isCapture(transposition.move);

    bool in_check = pos.inCheck();

    // increase depth if previous reduction was too large
    if ((ss - 1)->reduction >= 3 && !opponent_worsening){
        depth++;
        red_history.apply_bonus(
            red_history.get((ss - 1)->depth, ~pos.sideToMove(), (ss - 1)->curr_move.to()),
            -std::min(((ss - 1)->reduction - 3)*rbon_1 + rbon_2, rbon_3)
        );
    }

    if ((ss - 1)->reduction >= 2 && depth >= 2 
        && is_valid(ss->static_eval) && is_valid((ss - 1)->static_eval)
        && ss->static_eval > opp_1 - (ss - 1)->static_eval){

        depth--;
        red_history.apply_bonus(
            red_history.get((ss - 1)->depth, ~pos.sideToMove(), (ss - 1)->curr_move.to()),
            rbon_4
        );
    }

    depth = std::min(depth, ENGINE_MAX_DEPTH);

    // pruning
    if (!root_node && !pv && !in_check){

        // razoring
        if (eval + r_1*depth*depth + r_2 < alpha)
            return qsearch<false>(alpha, beta, 0, ss); // we update static eval to the better qsearch eval.

        // reverse futility pruning
        if (depth < 9 - 3*is_hit
            && !is_decisive(eval)
            && eval - depth * (rfp_1 - rfp_2*cutnode)
                    - rfp_3
                    + rfp_4 * improving
                    + rfp_5 * opponent_worsening 
                    - rfp_6 * std::abs(uncorrected_static_eval - ss->static_eval) / 1024 >= beta)
            return eval;

        // null move pruning
        // maybe check for zugzwang?
        if (cutnode && (ss - 1)->curr_move != Move::NULL_MOVE && excluded_move == Move::NO_MOVE
            && eval > beta - depth*nmp_1 + nmp_2 && is_regular_eval(beta) && pos.hasNonPawnMaterial(pos.sideToMove())){

            int R = 4 + (eval >= beta) + (eval >= beta + nmp_3) + depth / 3;

            ss->moved_piece = Piece::NONE;
            ss->curr_move = Move::NULL_MOVE;
            ss->curr_move_capture = false;

            pos.makeNullMove();
            __builtin_prefetch(&tt.entries[pos.hash() & (tt.size - 1)]);

            int null_move_value = -negamax<false>(depth - R, -beta, -beta + 1, ss + 1, false);
            pos.unmakeNullMove();

            if (null_move_value >= beta && !is_win(null_move_value))
                return null_move_value;
        }
    }

    // small probcut
    int probcut_beta = beta + sprob_1;
    if (!pv && ss->excluded_move == Move::NO_MOVE
        && is_valid(transposition.value) && !is_decisive(transposition.value) && !is_decisive(beta)
        && (transposition.flag == TFlag::LOWER_BOUND || transposition.flag == TFlag::EXACT)
        && transposition.depth >= depth - 4 && transposition.value >= probcut_beta)
        return probcut_beta;

    while (move_gen.next(move)){
        Piece moved_piece = pos.at(move.from());
        Piece captured_piece = pos.at(move.to());

        bool is_capture = pos.isCapture(move);
        bool gives_check = !(
            move_gen.check_squares[moved_piece.type()] & Bitboard::fromSquare(move.to())
        ).empty(); // only detects direct checks

        if (move == excluded_move)
            continue;

        if (!root_node && is_valid(max_value) && !is_loss(max_value)){

            if (move_gen.index() >= 7 + 2*depth*depth + 3*improving)
                continue;

            if (!is_capture && move_gen.index() >= 7 + depth*depth){
                move_gen.skip_quiets();
                continue;
            }

            if (in_check){
                // no pruning
            } else if (is_capture){

                if (move_gen.index() > 3
                    && depth <= 8
                    && ss->static_eval
                        + lmp_2
                        + lmp_3 * depth
                        + lmp_6 * capt_history.get(moved_piece, move.to(), captured_piece) / 8192 < alpha)
                    continue;

                // SEE pruning
                if (move_gen.index() > 6 + depth / 2
                    && depth < 5 && !SEE::evaluate(pos, move, -see_1 - see_2*depth))
                    continue;
            } else {
                if (!gives_check && move_gen.index() > 3 && depth <= 8 && ss->static_eval + lmp_4 + lmp_5 * depth < alpha)
                    continue;

                // lmp
                if (move_gen.index() > 3 + depth + improving
                    && !is_hit && eval - lmp_1 * !improving < alpha)
                    continue;

                // continuation history pruning
                if (prev_piece != int(Piece::NONE)
                    && prev_to != int(Square::underlying::NO_SQ)
                    && cont_history.get(prev_piece, prev_to, pos.at(move.from()), move.to()) < -cthis_1 - cthis_2*depth)
                    continue;
                
                // SEE pruning
                if (move_gen.index() > 6 &&
                    depth < 5 && !SEE::evaluate(pos, move, alpha - ss->static_eval - see_3 - see_4*depth))
                    continue;
            }
        }

        int new_depth = depth-1;
    
        // singular extensions
        // we need to be careful regarding stack variables as they can get modified by the singular search
        // as it uses the same stack element
        int extension = 0;
        if (!root_node && is_regular_eval(transposition.value)
            && move == transposition.move && excluded_move == Move::NO_MOVE
            && depth >= 5 && (transposition.flag == TFlag::LOWER_BOUND || transposition.flag == TFlag::EXACT)
            && transposition.depth >= depth - 1)
        {
            int singular_beta = transposition.value - se_1 - se_2*depth / 16;

            if (is_regular_eval(singular_beta)){
                auto saved_ss = *ss;
                ss->excluded_move = move;
                value = negamax<false>(new_depth / 2, singular_beta - 1, singular_beta, ss, cutnode);
                *ss = saved_ss;

                if (value < singular_beta)
                    extension = 1 + (!pv && value < singular_beta - de_1);
                else if (value >= beta && !is_decisive(value))
                    return value;
            }
        }

        new_depth += extension;

        ss->moved_piece = moved_piece;
        ss->curr_move = move;
        ss->curr_move_capture = is_capture;
        pos.update_state(move, tt);

        gives_check = pos.inCheck(); // more accurate than the approximation computed before

        new_depth -= depth > 5 && !is_hit; // IIR
        new_depth = std::min(new_depth, ENGINE_MAX_DEPTH);

        uint32_t state = 0;
        state |= gives_check;
        state |= transposition.ttpv << 1;
        state |= (move_gen.index() > 2) << 2;
        state |= (!is_capture) << 3;
        state |= tt_capture << 4;
        state |= (move_gen.index() > lmr_1) << 5;
        state |= cutnode << 6;
        state |= (depth > 5) << 7;
        state |= (depth > 3) << 8;
        state |= (!improving) << 9;
        
        int reduction = lmr_table[state];

        reduction += red_8 * red_history.get(depth, ~pos.sideToMove(), move.to()) / 4096;

        int reduced_depth = std::min(new_depth - reduction / 1024, ENGINE_MAX_DEPTH);

        if (move_gen.index() > 1 && depth >= 2){

            ss->reduction = new_depth - reduced_depth;
            value = -negamax<false>(reduced_depth, -alpha - 1, -alpha, ss + 1, true);
            ss->reduction = 0;

            if (value > alpha && reduced_depth < new_depth){
                new_depth += value > max_value + ext_1 + ext_2 * new_depth / 16;
                new_depth -= value < max_value + ext_3 * new_depth / 16;

                value = -negamax<false>(new_depth, -alpha - 1, -alpha, ss + 1, !cutnode);
                if (!is_capture){
                    move_gen.update_cont_history(prev_piece, prev_to, ss->moved_piece, move.to(), cont_1);
                    move_gen.update_cont_history2(prev_piece2, prev_to2, ss->moved_piece, move.to(), cont_2);
                }

            } else if (value <= alpha && !is_capture){
                move_gen.update_cont_history(prev_piece, prev_to, ss->moved_piece, move.to(), -cont_3);
                move_gen.update_cont_history2(prev_piece2, prev_to2, ss->moved_piece, move.to(), -cont_4);
            }

        } else if (!pv || move_gen.index() > 1){
            value = -negamax<false>(new_depth - (reduction > red_th_1), -alpha - 1, -alpha, ss + 1, !cutnode);
        }

        if (pv && (move_gen.index() == 1 || value > alpha))
            value = -negamax<true>(new_depth - (reduction > red_th_2), -beta, -alpha, ss + 1, false);

        pos.restore_state(move);

        if (interrupt_flag)
            return NO_VALUE;

        if (root_node)
            root_moves[move_gen.index() - 1].setScore(value);

        if (value > max_value){
            assert(is_valid(value));
            max_value = value;
            if (value > alpha)
                best_move = move;
            if (root_node && value > alpha){
                // ! This preserves the order of the array after the current move.
                // ! Rotate invalidates root_moves[move_gen.index() - 1].
                std::rotate(root_moves.begin(), root_moves.begin() + move_gen.index() - 1,
                    root_moves.begin() + move_gen.index());
            }
        }

        alpha = std::max(alpha, value);
        if (beta <= alpha){
            if (is_capture)
                move_gen.update_capture_history(move, depth);
            else
                move_gen.update_history(move, depth);
            killer_moves.add_move(depth, move);
            break;
        }
    }

    if (!is_valid(max_value)){
        assert(!root_node);
        if (move_gen.tt_move == Move::NO_MOVE && move_gen.empty()){
            // If board is in check, it is checkmate
            // if there are no legal moves and it's not check, it is stalemate so eval is 0
            max_value = pos.inCheck() ? pos_to_root_mate_value(-MATE_VALUE, ply) : 0;

            if (nonsense_stage == Nonsense::TAKE_PIECES
                && pos.them(engine_color).count() != 1
                && pos.sideToMove() != engine_color
                && is_loss(max_value))
                max_value = TB_VALUE;

            // if it should be checkmate, but there are not only bishops and knights, then say the position is winning
            if (nonsense_stage == Nonsense::PROMOTE
                && !Nonsense::only_knight_bishop(pos)
                && is_loss(max_value)){
                assert(!Nonsense::is_winning_side(pos));
                max_value = TB_VALUE;
            }

            return max_value;
        }

        // if the move gen is not empty, the only legal move must be the excluded move
        assert(excluded_move != Move::NO_MOVE);
        assert(move_gen.tt_move == excluded_move);
        assert(move_gen.index() == 1);

        // we return a fail low to extend the search by 1
        return alpha;
    }

    if (max_value <= initial_alpha && !(ss - 1)->curr_move_capture){
        move_gen.update_cont_history(
            (ss - 2)->moved_piece, ((ss - 2)->curr_move).to(), prev_piece, prev_to, std::min(depth*cont_5 + cont_6, cont_7));
    }


    if (!in_check && !(best_move != Move::NO_MOVE && pos.isCapture(best_move))
        && (max_value > ss->static_eval) == (best_move != Move::NO_MOVE))
    {
        Color stm = pos.sideToMove();
        int bonus = std::clamp((max_value - ss->static_eval) * depth/6, -corr_6, corr_6);

        pawn_corrhist.apply_bonus(pawn_corrhist.get(stm, pos.get_pawn_key()), bonus);
        minor_corrhist.apply_bonus(minor_corrhist.get(stm, pos.get_minor_key()), bonus);
        major_corrhist.apply_bonus(major_corrhist.get(stm, pos.get_major_key()), bonus);
        nonpawn_corrhist[stm].apply_bonus(nonpawn_corrhist[stm].get(stm, pos.get_nonpawn_key(stm)), bonus);
        nonpawn_corrhist[stm].apply_bonus(nonpawn_corrhist[stm].get(~stm, pos.get_nonpawn_key(~stm)), bonus);
    }

    // early return without storing the eval in the TT
    if (!root_node && pos.halfMoveClock() + depth >= 100)
        return max_value;

    TFlag node_type;
    if (beta <= alpha){ // this means that there was a cutoff
        node_type = TFlag::LOWER_BOUND;
    } else if (max_value <= initial_alpha){
        // this means that the evals were all lower than best option for us
        node_type = TFlag::UPPER_BOUND;
    } else {
        // value is between initial alpha and beta, so search was completed without cutoffs, and is exact
        node_type = TFlag::EXACT;
    }

    assert(is_valid(max_value));

    if (excluded_move == Move::NO_MOVE)
        tt.store(zobrist_hash, to_tt(max_value, ply), uncorrected_static_eval, depth, best_move,
            node_type, pos.fullMoveNumber(), transposition.ttpv);

    return max_value;
}

template<bool pv>
int Engine::qsearch(int alpha, int beta, int depth, Stack* ss){
    assert(pv || (alpha == beta - 1));
    assert(alpha < INFINITE_VALUE && beta > -INFINITE_VALUE);
    assert(alpha < beta);
    assert(depth >= -QSEARCH_HARD_DEPTH_LIMIT);

    const int ply = ss - root_ss;
    assert(ply < MAX_PLY); // avoid stack overflow


    if (interrupt_flag || ((nodes & 2047) == 0 && update_interrupt_flag()))
        return NO_VALUE;
    nodes.fetch_add(1, std::memory_order_relaxed);

    if (ply > seldepth)
        seldepth = ply;

    int stand_pat = NO_VALUE;
    int uncorrected_static_eval = NO_VALUE;

    // tablebase probe
    if (tablebase_loaded && TB::probe_wdl(pos, stand_pat)){
        tb_hits++;
        if (evaluate != Nonsense::evaluate || stand_pat == 0)
            return stand_pat;
    }

    if (pos.isHalfMoveDraw() || pos.isInsufficientMaterial() || pos.isRepetition(1) || pos.isRepetition(2)) 
        return 0;

    if (ply >= MAX_PLY - 1)
        return evaluate(pos);

    int value;
    Move move;
    Move best_move = Move::NO_MOVE;

    // this is recomputed when qsearch is called the first time. Performance loss is probably low. 
    uint64_t zobrist_hash = pos.hash();

    SortedMoveGen capture_gen = SortedMoveGen<GenType::QSEARCH>(
        (ss - 1)->moved_piece, (ss - 1)->curr_move.to().index(), pos, killer_moves, history, cont_history, capt_history
    );

    bool is_hit;
    TTData transposition = tt.probe(is_hit, zobrist_hash, pv);
    if (is_mate(transposition.value))
        transposition.value = pos_to_root_mate_value(transposition.value, ply);

    if (!pv && is_valid(transposition.value)){
        switch (transposition.flag){
            case TFlag::EXACT:
                return transposition.value;
            case TFlag::LOWER_BOUND:
                alpha = std::max(alpha, transposition.value);
                break;
            case TFlag::UPPER_BOUND:
                beta = std::min(beta, transposition.value);
                break;
            default:
                break;
        }

        if (beta <= alpha)
            return transposition.value;
    }

    bool in_check = pos.inCheck();

    if (!in_check || depth <= -QSEARCH_HARD_DEPTH_LIMIT){
        uncorrected_static_eval = transposition.static_eval;
    
        if (!is_valid(uncorrected_static_eval))
            uncorrected_static_eval = evaluate(pos);

        ss->static_eval = std::clamp(
            uncorrected_static_eval + get_corrhist(pos.sideToMove()), -BEST_VALUE, BEST_VALUE
        );

        stand_pat = ss->static_eval;
        assert(is_regular_eval(stand_pat, false));

        if (is_valid(transposition.value) && !is_decisive(transposition.value)
            && (
                transposition.flag == TFlag::EXACT 
                || (transposition.flag == TFlag::LOWER_BOUND && transposition.value >= stand_pat)
                || (transposition.flag == TFlag::UPPER_BOUND && transposition.value <= stand_pat)
                ))
                stand_pat = transposition.value;
    
        if (stand_pat >= beta){
            if (!is_hit)
                tt.store(zobrist_hash, to_tt(stand_pat, ply), uncorrected_static_eval,
                    DEPTH_QSEARCH, Move::NO_MOVE, TFlag::LOWER_BOUND, pos.fullMoveNumber(), transposition.ttpv);
            return stand_pat;
        }

        alpha = std::max(alpha, stand_pat);

        if (depth <= -QSEARCH_SOFT_DEPTH_LIMIT || depth <= -QSEARCH_HARD_DEPTH_LIMIT)
            return stand_pat;
    }

    capture_gen.set_tt_move(transposition.move);

    int max_value = in_check ? -INFINITE_VALUE : stand_pat;

    Square previous_to_square = ((ss - 1)->curr_move).to();

    while (capture_gen.next(move)){
        Piece moved_piece = pos.at(move.from());
        Piece captured_piece = pos.at(move.to());

        if (!in_check && move.typeOf() != Move::PROMOTION && move.to() != previous_to_square){
            if (capture_gen.index() > 11)
                continue;

            if (stand_pat 
                + piece_value[captured_piece.type()]
                - piece_value[moved_piece.type()]
                + qs_fp_1 < alpha)
                continue;

            // SEE pruning
            if (!SEE::evaluate(pos, move, alpha - stand_pat - qs_see_1))
                continue;

            // move count pruning
            if (capture_gen.index() > qs_p_idx && stand_pat + qs_p_1 < alpha)
                continue;
        }

        ss->moved_piece = moved_piece;
        ss->curr_move = move;
        ss->curr_move_capture = (captured_piece != Piece::NONE);
        pos.update_state(move, tt);
        value = -qsearch<pv>(-beta, -alpha, depth-1, ss + 1);
        pos.restore_state(move);

        if (interrupt_flag)
            return NO_VALUE;

        if (value > max_value){
            assert(is_valid(value));
            max_value = value;
            if (value > alpha)
                best_move = move;
        }

        alpha = std::max(alpha, value);
        if (alpha >= beta)
            break;
    }

    assert(!pos.isInsufficientMaterial());
    if (capture_gen.index() == 0 && (in_check || pos.is_stalemate())){
        if (in_check)
            stand_pat = pos_to_root_mate_value(-MATE_VALUE, ply);
        else
            stand_pat = 0;

        if (nonsense_stage == Nonsense::TAKE_PIECES
            && pos.them(engine_color).count() != 1
            && pos.sideToMove() != engine_color
            && is_loss(stand_pat))
            stand_pat = TB_VALUE;

        // if it should be checkmate, but there are not only bishops and knights, then say the position is winning
        if (nonsense_stage == Nonsense::PROMOTE
            && !Nonsense::only_knight_bishop(pos)
            && is_loss(stand_pat)){
            assert(!Nonsense::is_winning_side(pos));
            stand_pat = TB_VALUE;
        }

        tt.store(zobrist_hash, to_tt(stand_pat, ply), NO_VALUE, DEPTH_QSEARCH,
            Move::NO_MOVE, TFlag::EXACT, pos.fullMoveNumber(), transposition.ttpv);
        return stand_pat;
    }

    // assert(pos.isGameOver().second == GameResult::NONE);
    assert(is_valid(max_value));

    // avoid storing history dependant values
    if (pos.halfMoveClock() + depth + QSEARCH_SOFT_DEPTH_LIMIT >= 100)
        return max_value;

    if (depth == 0 || depth == -1)
        tt.store(zobrist_hash, to_tt(max_value, ply),
            uncorrected_static_eval, DEPTH_QSEARCH, best_move,
            max_value >= beta ? TFlag::LOWER_BOUND : TFlag::UPPER_BOUND,
            pos.fullMoveNumber(), transposition.ttpv);

    return max_value;
}