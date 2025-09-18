#ifndef MONTECARLO_HPP
#define MONTECARLO_HPP

#include <cstdint>

/// Estimate π using Monte Carlo with N samples and T threads.
/// If threads == 0, uses hardware_concurrency.
double estimate_pi(std::uint64_t samples, unsigned threads = 0);

// A tiny helper showing raw-pointer parameters (for pedagogy).
// Returns true if the (x, y) point lies in the unit circle.
bool in_unit_circle_ptr(const double* x, const double* y) noexcept;

#endif // MONTECARLO_HPP
