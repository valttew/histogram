// ----------------- Histogram.cpp -----------------
#include "Histogram.h"
#include "Log.h" // for Logger
#include <algorithm> // std::max

namespace Hist {

Histogram::Histogram()
  : HistogramBase(std::make_unique<Logger>()) {}

Histogram::Histogram(std::unique_ptr<Logger> logger)
  : HistogramBase(std::move(logger)) {}

void Histogram::add(EInteger value) {
  const int iv = static_cast<int>(value);
  if (iv < kMinEnum || iv > kMaxEnum) {
    // Defensive: should never happen with the given enum, but keep a guard.
    throw std::out_of_range("Histogram::add: EInteger value out of supported range");
  }

  counts_[indexOf(value)] += 1;

  if (!has_data_) {
    has_data_ = true;
    current_min_ = value;
    current_max_ = value;
  } else {
    if (static_cast<int>(value) < static_cast<int>(current_min_)) {
      current_min_ = value;
    }
    if (static_cast<int>(value) > static_cast<int>(current_max_)) {
      current_max_ = value;
    }
  }
}

EInteger Histogram::getMode() const {
  if (!has_data_) {
    throw std::runtime_error("Histogram::getMode: dataset is empty");
  }

  // Find max count and detect uniqueness.
  std::size_t max_count = 0;
  int max_value_int = kMinEnum;
  bool unique = true;

  for (int v = kMinEnum; v <= kMaxEnum; ++v) {
    std::size_t c = counts_[static_cast<std::size_t>(v - kMinEnum)];
    if (c > max_count) {
      max_count = c;
      max_value_int = v;
      unique = true;
    } else if (c == max_count && c != 0) {
      // A tie with the current maximum.
      unique = false;
    }
  }

  if (max_count == 0) {
    // Should not occur if has_data_ is true, but guard anyway.
    throw std::runtime_error("Histogram::getMode: no observations");
  }

  if (!unique) {
    throw std::logic_error("Histogram::getMode: mode is not unique");
  }

  return static_cast<EInteger>(max_value_int);
}

EInteger Histogram::getMinValue() const {
  if (!has_data_) {
    throw std::runtime_error("Histogram::getMinValue: dataset is empty");
  }
  return current_min_;
}

EInteger Histogram::getMaxValue() const {
  if (!has_data_) {
    throw std::runtime_error("Histogram::getMaxValue: dataset is empty");
  }
  return current_max_;
}

} // namespace Hist
