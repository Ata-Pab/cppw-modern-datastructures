#include <benchmark/benchmark.h>
#include "mcds/ring_buffer.hpp"
#include <deque>
#include <vector>
#include <random>

using namespace mcds;

constexpr std::size_t buffer_capacity = 1024;

// Utility for random data
static std::vector<int> generate_data(std::size_t n)
{
    std::vector<int> data(n);
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 1000000);
    for (auto &x : data)
        x = dist(rng);
    return data;
}

// Benchmark: push_back + pop_front (simulate streaming)
static void BM_RingBuffer_StreamOps(benchmark::State &state)
{
    auto data = generate_data(state.range(0));
    RingBuffer<int, buffer_capacity> rb;
    for (auto _ : state)
    {
        for (auto v : data)
        {
            if (rb.full())
                rb.pop_front();
            rb.push_back(v);
        }
        benchmark::DoNotOptimize(rb);
    }
}
BENCHMARK(BM_RingBuffer_StreamOps)->Arg(512)->Arg(2048);

// Compare with std::deque (closest analog)
static void BM_StdDeque_StreamOps(benchmark::State &state)
{
    auto data = generate_data(state.range(0));
    std::deque<int> dq;
    for (auto _ : state)
    {
        for (auto v : data)
        {
            if (dq.size() >= buffer_capacity)
                dq.pop_front();
            dq.push_back(v);
        }
        benchmark::DoNotOptimize(dq);
    }
}
BENCHMARK(BM_StdDeque_StreamOps)->Arg(512)->Arg(2048);

// Compare with std::vector (less efficient for pop_front)
static void BM_StdVector_StreamOps(benchmark::State &state)
{
    auto data = generate_data(state.range(0));
    std::vector<int> vec;
    vec.reserve(buffer_capacity);
    for (auto _ : state)
    {
        for (auto v : data)
        {
            if (vec.size() >= buffer_capacity)
                vec.erase(vec.begin());
            vec.push_back(v);
        }
        benchmark::DoNotOptimize(vec);
    }
}
BENCHMARK(BM_StdVector_StreamOps)->Arg(512)->Arg(2048);

BENCHMARK_MAIN();
