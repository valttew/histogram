// ------------- RandomEintegerGenerator.cpp --------------
#include "RandomEintegerGenerator.h"

namespace Hist {

RandomEintegerGenerator::RandomEintegerGenerator()
  : rng_(std::random_device{}()), dist_(static_cast<int>(EInteger::Zero),
                                       static_cast<int>(EInteger::Four)) {}

RandomEintegerGenerator::RandomEintegerGenerator(std::uint32_t seed)
  : rng_(seed), dist_(static_cast<int>(EInteger::Zero),
                      static_cast<int>(EInteger::Four)) {}

EInteger RandomEintegerGenerator::operator()() {
  return static_cast<EInteger>(dist_(rng_));
}

} // namespace Hist
