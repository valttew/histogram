// ----------------- Histogram.h -----------------
#ifndef HISTOGRAM_H
#define HISTOGRAM_H

#include "HistogramBase.h"
#include <array>
#include <stdexcept>

namespace Hist {

/**
 * @class Histogram
 * @brief Collects counts for EInteger values and provides the mode, minimum, and maximum.
 *
 * @details
 *  - Empty dataset: getMode(), getMinValue(), and getMaxValue() throw std::runtime_error.
 *  - Non-unique mode (multiple values share the same maximum frequency): getMode() throws std::logic_error.
 */
class Histogram final : public HistogramBase {
public:
  /// Creates a Histogram and initializes its own Logger instance for the HistogramBase class.
  Histogram();

  /// Creates a Histogram using an externally provided Logger pointer.
  explicit Histogram(std::unique_ptr<Logger> logger);

  /// Adds a single observation of type EInteger.
  void add(EInteger value) override;

  /// Returns the unique mode. Throws std::runtime_error if empty. Throws std::logic_error if the mode is not unique.
  EInteger getMode() const override;

  /// Smallest value in the dataset. Throws std::runtime_error if empty.
  EInteger getMinValue() const override;

  /// Largest value in the dataset. Throws std::runtime_error if empty.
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
