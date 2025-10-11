// ------------- RandomEintegerGenerator.h --------------
#ifndef RANDOM_EINTEGER_GENERATOR_H
#define RANDOM_EINTEGER_GENERATOR_H

#include "HistogramBase.h"
#include <random>

namespace Hist {

/**
 * @class RandomEintegerGenerator
 * @brief Yksinkertainen satunnaisarvojen tuottaja EInteger-tyypille testikäyttöön.
 *
 * @details
 *  - Satunnaisuuden laatu ei ole kriittinen: käytössä on mt19937 + yhtenäinen jakauma [Zero, Four].
 */
class RandomEintegerGenerator final : public RandomEintegerGeneratorBase {
public:
  RandomEintegerGenerator();
  explicit RandomEintegerGenerator(std::uint32_t seed);

  /// Palauttaa pseudo-satunnaisen EInteger-arvon väliltä [Zero, Four].
  EInteger operator()() override;

private:
  std::mt19937 rng_;
  std::uniform_int_distribution<int> dist_; // inclusive range [0,4]
};

} // namespace Hist

#endif // RANDOM_EINTEGER_GENERATOR_H
