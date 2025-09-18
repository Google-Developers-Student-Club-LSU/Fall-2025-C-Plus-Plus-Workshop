#include "montecarlo.hpp"

#include <random>
#include <thread>
#include <vector>
#include <atomic>
#include <algorithm>

bool in_unit_circle_ptr(const double* x, const double* y) noexcept {
    // pointer dereference usage
    return (*x) * (*x) + (*y) * (*y) <= 1.0;
}

double estimate_pi(std::uint64_t samples, unsigned threads) {
    const unsigned T = (threads == 0 ? std::max(1u, std::thread::hardware_concurrency()) : threads);

    // split samples across T threads (roughly even)
    const std::uint64_t base = samples / T;
    const std::uint64_t rem  = samples % T;

    std::atomic<std::uint64_t> total_hits{0};
    std::vector<std::thread> pool;
    pool.reserve(T);

    // one worker = its own RNG + uniform distribution in [-1,1]
    auto worker = [&](unsigned idx, std::uint64_t count) {
        // good-enough seed: thread index + random_device
        std::mt19937_64 rng(std::random_device{}() ^ (static_cast<std::uint64_t>(idx) << 32));
        std::uniform_real_distribution<double> dist(-1.0, 1.0);

        std::uint64_t hits = 0;
        for (std::uint64_t i = 0; i < count; ++i) {
            double x = dist(rng);
            double y = dist(rng);

            // show pointers briefly
            const double* px = &x;
            const double* py = &y;

            if (in_unit_circle_ptr(px, py)) {
                ++hits;
            }
        }
        total_hits.fetch_add(hits, std::memory_order_relaxed);
    };

    for (unsigned i = 0; i < T; ++i) {
        std::uint64_t count = base + (i < rem ? 1 : 0);
        pool.emplace_back(worker, i, count);
    }
    for (auto& th : pool) th.join();

    const double pi = 4.0 * static_cast<double>(total_hits.load(std::memory_order_relaxed))
                        / static_cast<double>(samples);
    return pi;
}
