// ----------------- Histogram.h -----------------
#ifndef HISTOGRAM_H
#define HISTOGRAM_H

#include "HistogramBase.h"
#include <array>
#include <stdexcept>

namespace Hist {

/**
 * @class Histogram
 * @brief Kerää lukumääriä EInteger-arvoille ja tarjoaa moodin, minimin ja maksimin.
 *
 * @details
 *  - Tyhjä aineisto: getMode(), getMinValue() ja getMaxValue() heittävät std::runtime_error.
 *  - Moodi ei yksikäsitteinen (useita arvoja samalla maksimiesiintymismäärällä): getMode() heittää std::logic_error.
 */
class Histogram final : public HistogramBase {
public:
  /// Luo Histogramin ja alustaa oman Logger-instanssin HistogramBase-luokalle.
  Histogram();

  /// Luo Histogramin käyttäen ulkopuolelta annettua Logger-osoitinta.
  explicit Histogram(std::unique_ptr<Logger> logger);

  /// Lisää yhden havaintoon EInteger-tyyppiä.
  void add(EInteger value) override;

  /// Palauttaa yksikäsitteisen moodin. Heittää std::runtime_error, jos tyhjä. Heittää std::logic_error, jos moodi ei ole yksikäsitteinen.
  EInteger getMode() const override;

  /// Pienin arvo aineistossa. Heittää std::runtime_error, jos tyhjä.
  EInteger getMinValue() const override;

  /// Suurin arvo aineistossa. Heittää std::runtime_error, jos tyhjä.
  EInteger getMaxValue() const override;

private:
  static constexpr int kMinEnum = static_cast<int>(EInteger::Zero);
  static constexpr int kMaxEnum = static_cast<int>(EInteger::Four);
  static constexpr std::size_t kBucketCount = static_cast<std::size_t>(kMaxEnum - kMinEnum + 1);

  std::array<std::size_t, kBucketCount> counts_{};
  bool has_data_{false};
  EInteger current_min_{EInteger::Four};
  EInteger current_max_{EInteger::Zero};

  static std::size_t indexOf(EInteger v) {
    return static_cast<std::size_t>(static_cast<int>(v) - kMinEnum);
  }
};

} // namespace Hist

#endif // HISTOGRAM_H
