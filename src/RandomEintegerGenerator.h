// ------------- RandomEintegerGenerator.h --------------
#ifndef RANDOM_EINTEGER_GENERATOR_H
#define RANDOM_EINTEGER_GENERATOR_H

#include "HistogramBase.h"
#include <random>

namespace Hist {

/**
 * @class RandomEintegerGenerator
 * @brief Simple random value generator for the EInteger type.
 *
 * @details
 *  - The quality of randomness is not critical: uses mt19937 + uniform distribution [Zero, Four].
 */
class RandomEintegerGenerator final : public RandomEintegerGeneratorBase {
public:
  RandomEintegerGenerator();
  explicit RandomEintegerGenerator(std::uint32_t seed);

  /// Returns a pseudo-random EInteger value in the range [Zero, Four].
  EInteger operator()() override;

private:
  std::mt19937 rng_;
  std::uniform_int_distribution<int> dist_; // inclusive range [0,4]
};

} // namespace Hist

#endif // RANDOM_EINTEGER_GENERATOR_H
