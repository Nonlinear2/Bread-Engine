#include "benchmark.hpp"

namespace Benchmark {

int64_t sum(std::vector<int> values){
    int64_t total = 0;
    for (int v: values)
        total += v;

    return total;
}

// returns indices that would sort x in descending order of value.
template <typename T, std::size_t N>
std::vector<int> rank_by_value(const std::array<T, N>& x) {
    std::vector<int> indices(x.size());
    for (int i = 0; i < indices.size(); i++)
        indices[i] = i;

    std::stable_sort(indices.begin(), indices.end(),
        [&x](int a, int b) {
            return x[a] > x[b];
        });

    return indices;
}

void benchmark_nn(){
    std::cout << "============================== \n";
    std::cout << "evaluation function benchmark: \n";

    NnueBoard board = NnueBoard();

    auto start = high_resolution_clock::now();
    for (int i = 0; i < 10'000'000; i++)
        board.evaluate();

    int mean = 1000*duration_cast<microseconds>(high_resolution_clock::now() - start).count()/10'000'000;
    std::cout << "time taken: " << mean << " nanoseconds per call\n";
    std::cout << "============================== \n";
}

void benchmark_engine(Engine& engine, int depth){
    engine.tt.clear();
    engine.clear_state();

    std::vector<int> times;
    std::vector<int> nodes;
    
    time_point<high_resolution_clock> start_time;
    int count = 1;
    for (auto fen: BenchmarkData::bench_fens){
        std::cout << "position " << count++ << " / " << BenchmarkData::bench_fens.size() << ": " << fen << std::endl;

        start_time = high_resolution_clock::now();

        engine.pos.setFen(fen);
        engine.iterative_deepening(SearchLimit(LimitType::Depth, depth));

        times.push_back(duration_cast<milliseconds>(high_resolution_clock::now() - start_time).count());
        nodes.push_back(engine.nodes);

        std::cout << std::endl;
    }

    engine.tt.info();
    std::cout << "=================================" << std::endl;
    std::cout << "total nodes: " << sum(nodes) << std::endl;
    std::cout << "average nodes: " << sum(nodes) / BenchmarkData::bench_fens.size() << std::endl;
    std::cout << "total time: " << sum(times) << " ms" << std::endl;
    std::cout << "average nodes per second: " << 1000 * sum(nodes) / sum(times) << std::endl;
    std::cout << "=================================" << std::endl;

    engine.pos.setFen(constants::STARTPOS);
}

void benchmark_ft_activation(){
    std::cout << "============================== \n";
    std::cout << "accumulator activations benchmark: \n";


    std::cout << "============================== \n";
    std::cout << "weight permutation: \n";

    std::cout << "============================== \n";
}

} // namespace Benchmark