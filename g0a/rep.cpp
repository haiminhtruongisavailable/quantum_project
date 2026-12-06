#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>

// True when the measured rate is within three binomial standard errors of the formula.
bool within_3se(double meas, double form, int shots) {
    const double se = std::sqrt(meas * (1.0 - meas) / static_cast<double>(shots));
    return std::abs(meas - form) < 3.0 * se;
}

// One code length: each shot starts at logical 0, flips every copy with probability p,
// and a majority of 1s is a logical error.
int logical_errors(int n, int shots, std::bernoulli_distribution& bit_flip, std::mt19937_64& rng) {
    const int majority = n / 2 + 1;
    int errors = 0;
    for (int shot = 0; shot < shots; ++shot) {
        int ones = 0;
        for (int copy = 0; copy < n; ++copy) {
            if (bit_flip(rng)) {
                ++ones;
            }
        }
        if (ones >= majority) {
            ++errors;
        }
    }
    return errors;
}

int main() {
    // Fixed shot count, seed, and physical error rates.
    constexpr int N = 1000000;
    const double ps[] = {0.01, 0.05, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.9};
    std::mt19937_64 rng(12345);

    std::cout << "p meas3 form3 meas5 form5 ok3 ok5\n";

    for (double p : ps) {
        std::bernoulli_distribution bit_flip(p);

        // Measured logical error rates for the 3-bit and 5-bit repetition codes.
        const double meas3 = static_cast<double>(logical_errors(3, N, bit_flip, rng)) / N;
        const double meas5 = static_cast<double>(logical_errors(5, N, bit_flip, rng)) / N;

        // Closed forms: P(at least 2 of 3) and P(at least 3 of 5).
        const double q = 1.0 - p;
        const double p2 = p * p;
        const double p3 = p2 * p;
        const double p4 = p3 * p;
        const double p5 = p4 * p;
        const double form3 = 3.0 * p2 - 2.0 * p3;
        const double form5 = 10.0 * p3 * q * q + 5.0 * p4 * q + p5;

        const int ok3 = within_3se(meas3, form3, N) ? 1 : 0;
        const int ok5 = within_3se(meas5, form5, N) ? 1 : 0;

        std::cout << std::fixed << std::setprecision(2) << p << ' '
                  << std::setprecision(8) << meas3 << ' ' << form3 << ' '
                  << meas5 << ' ' << form5 << ' '
                  << ok3 << ' ' << ok5 << '\n';
    }
    return 0;
}
