#include "montecarlo.hpp"
#include <iostream>
#include <iomanip>
#include <string>

static void usage(const char* prog) {
    std::cerr << "Usage: " << prog << " <samples> [threads]\n"
              << "  samples : total random points (e.g., 1000000)\n"
              << "  threads : optional; 0 or omit = hardware_concurrency\n";
}

int main(int argc, char** argv) {
    if (argc < 2 || argc > 3) {
        usage(argv[0]);
        return 1;
    }

    std::uint64_t samples = 0;
    try {
        samples = std::stoull(argv[1]);
    } catch (...) {
        std::cerr << "samples must be an integer\n";
        return 2;
    }

    unsigned threads = 0;
    if (argc == 3) {
        try {
            threads = static_cast<unsigned>(std::stoul(argv[2]));
        } catch (...) {
            std::cerr << "threads must be an unsigned integer\n";
            return 3;
        }
    }

    const double pi = estimate_pi(samples, threads);
    std::cout << std::fixed << std::setprecision(6)
              << "samples=" << samples
              << " threads=" << (threads ? threads : 0)
              << " -> pi ≈ " << pi << "\n";
    return 0;
}
