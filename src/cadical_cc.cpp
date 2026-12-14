#include "cadical.hpp"
#include "contract.hpp"
#include "internal.hpp"
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <unordered_map>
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

    std::vector<std::pair<int, int>> Solver::localsearch_most_flipped_with_counts(int k) {
      std::vector<std::pair<int, int>> most_flips;
      for (auto var : external->vars) {
        if (var < static_cast<int> (external->localsearch_flips.size ()) &&
            external->localsearch_flips[var]) {
          most_flips.emplace_back (var, external->localsearch_flips[var]);
          // std::printf ("c var %d has %d flips\n", var,
          //              external->localsearch_flips[var]);
        }
      }
      k = std::min (k, static_cast<int> (most_flips.size ()));
      std::partial_sort (most_flips.begin (), most_flips.begin () + k,
                         most_flips.end (), [&] (std::pair<int, int> a, std::pair<int, int> b) {
                           return a.second > b.second;
                         });
      most_flips.resize (k); // cutoff the useless entries
      return most_flips;
    }

    std::vector<std::pair<int, int>> Solver::localsearch_most_broken_with_counts (int k) {
      std::vector<std::pair<int, int>> most_broken;
      std::unordered_map<int, int> lit_count;
      for (const auto & clause : internal->localsearch_broken_clauses) {
        for (auto lit : clause) {
            lit_count[std::abs(internal->externalize(lit))]++;
        }
      }

      most_broken.reserve(lit_count.size());
      for (const auto & entry : lit_count) {
        most_broken.emplace_back(entry.first, entry.second);
      }

      k = std::min (k, static_cast<int> (most_broken.size ()));
      std::partial_sort (
          most_broken.begin (), most_broken.begin () + k,
          most_broken.end (),
          [&] (std::pair<int, int> a, std::pair<int, int> b) {
            return a.second > b.second;
      });
      most_broken.resize (k); // cutoff the useless entries
      return most_broken;
    }

    std::vector<std::pair<int, int>> Solver::localsearch_weights(int k) {
        std::vector<std::pair<int, int>> weights;
        for (auto var : external->vars) {
          if (var < static_cast<int> (external->localsearch_weights.size ()) && external->localsearch_weights[var].first > 0) {
            weights.emplace_back (var, external->localsearch_weights[var].first * external->localsearch_weights[var].second);
            // std::printf ("c var %d has %d flips\n", var,
            //              external->localsearch_flips[var]);
          }
        }
        k = std::min (k, static_cast<int> (weights.size ()));
        std::partial_sort (weights.begin (), weights.begin () + k,
                           weights.end (), [&] (std::pair<int, int> a, std::pair<int, int> b) {
                             return a.second > b.second;
                           });
        weights.resize (k); // cutoff the useless entries
        return weights;
    }
}
