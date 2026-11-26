#include "cadical.hpp"
#include "contract.hpp"
#include "internal.hpp"
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <vector>

// This file provides helper methods to make CaDiCaL usable as a cuber with localsearch
/*------------------------------------------------------------------------*/


namespace CaDiCaL {
    int Solver::saved_phase(int lit) {
        REQUIRE_VALID_LIT(lit);
        int ilit = external->internal_lit(lit);
        int idx = std::abs(ilit); // gets saved to the trail with abs
        char phase = internal->phases.saved[idx];
        return phase;
    }

    int Solver::localsearch_flips(int lit) {
        REQUIRE_VALID_LIT(lit);
        int idx = std::abs(lit);
        return external->localsearch_flips[idx];
    }

    std::vector<int> Solver::localsearch_most_flipped(int k) {
        std::vector<int> most_flips;
        for (auto var : external->vars) {
            if (var < static_cast<int>(external->localsearch_flips.size()) && external->localsearch_flips[var]) {
                most_flips.push_back(var);
                std::printf("c var %d has %d flips\n", var, external->localsearch_flips[var]);
            }
        }
        k = std::min(k, static_cast<int>(most_flips.size()));
        std::partial_sort(most_flips.begin(), most_flips.begin() + k, most_flips.end(), [&] (int a, int b) { return external->localsearch_flips[a] > external->localsearch_flips[b]; });
        most_flips.resize(k); // cutoff the useless entries
        return most_flips;
    }
}