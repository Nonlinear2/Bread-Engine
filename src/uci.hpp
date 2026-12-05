#pragma once

#include <string>
#include <vector>
#include <deque>
#include <iostream>
#include <thread>
#include "tune.hpp"
#include "core.hpp"
#include "benchmark.hpp"
#include "searcher.hpp"

class UCIAgent {
    public:
    UCIAgent();

    NnueBoard pos;
    TranspositionTable tt;
    WorkerPool workers;

    bool process_uci_command(std::string command);

    private:
    int num_moves_out_of_book = 0;

    SearchLimit cached_time_limit;
    
    void process_setoption(std::vector<std::string> command);
    
    void process_position(std::vector<std::string> command);

    void process_go(std::vector<std::string> command);

    void process_bench(std::vector<std::string> command);

    void process_eval(std::vector<std::string> command);

    SearchLimit get_time_limit_from_go_command(std::vector<std::string> command);
};