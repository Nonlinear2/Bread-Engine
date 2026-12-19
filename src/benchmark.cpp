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
    std::cout << "Neural network benchmark: \n";

    constexpr int ITERATIONS = 10'000'000;

    NnueBoard board = NnueBoard();

    Timer timer = Timer();

    for (int i = 0; i < ITERATIONS; i++)
        board.evaluate();

    std::cout << "Average: " << 1'000'000 * timer.elapsed() / ITERATIONS << " nanoseconds per call\n";
    std::cout << "============================== \n";
}

void benchmark(Engine& engine, int depth){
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

} // namespace Benchmark