// ----------------- HistogramBase.cpp -----------------
#include "HistogramBase.h"
#include "Log.h"
#include <memory>

namespace Hist {

// Store the given logger
HistogramBase::HistogramBase(std::unique_ptr<Logger> logger)
  : m_log(std::move(logger)) {}

// Copy-ctor: we don't know Logger's internals, so just create a fresh one.
// (If Logger is copyable and you want to copy state, replace with
//   m_log = std::make_unique<Logger>(*other.m_log); )
HistogramBase::HistogramBase(const HistogramBase& /*other*/)
  : m_log(std::make_unique<Logger>()) {}

// Move-ctor and dtor can be defaulted
HistogramBase::HistogramBase(HistogramBase&&) = default;
HistogramBase::~HistogramBase() = default;

} // namespace Hist
