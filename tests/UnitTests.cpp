// ----------------- tests/UnitTests.cpp -----------------
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <limits>

#include "../Histogram.h"
#include "../RandomEintegerGenerator.h"
#include "../HistogramBase.h"
#include "../Log.h" // assumes Logger with default ctor exists (as per assignment)

using namespace Hist;

static int g_failures = 0;

#define EXPECT_TRUE(cond) do { \
  if (!(cond)) { \
    std::cerr << "[FAIL] " << __FUNCTION__ << ":" << __LINE__ \
              << " EXPECT_TRUE(" #cond ") failed\n"; \
    ++g_failures; \
  } else { \
    /* std::cout << "[PASS] " #cond "\n"; */ \
  } \
} while(0)

#define EXPECT_EQ(a,b) do { \
  auto _va = (a); \
  auto _vb = (b); \
  if (!((_va) == (_vb))) { \
    std::cerr << "[FAIL] " << __FUNCTION__ << ":" << __LINE__ \
              << " EXPECT_EQ(" #a ", " #b ") failed: " << _va << " != " << _vb << "\n"; \
    ++g_failures; \
  } \
} while(0)

#define EXPECT_THROW(statement, exception_type) do { \
  bool _thrown = false; \
  try { statement; } \
  catch (const exception_type&) { _thrown = true; } \
  catch (...) { \
    std::cerr << "[FAIL] " << __FUNCTION__ << ":" << __LINE__ \
              << " EXPECT_THROW(" #statement ", " #exception_type ") wrong exception type\n"; \
    ++g_failures; \
    break; \
  } \
  if (!_thrown) { \
    std::cerr << "[FAIL] " << __FUNCTION__ << ":" << __LINE__ \
              << " EXPECT_THROW(" #statement ", " #exception_type ") no exception thrown\n"; \
    ++g_failures; \
  } \
} while(0)

void Test_EmptyDataset_Throws() {
  Histogram h; // uses default-constructed Logger via make_unique<Logger>()
  EXPECT_THROW(h.getMode(), std::runtime_error);
  EXPECT_THROW(h.getMinValue(), std::runtime_error);
  EXPECT_THROW(h.getMaxValue(), std::runtime_error);
}

void Test_AddAndMinMax() {
  Histogram h;
  h.add(EInteger::Three);
  EXPECT_EQ(static_cast<int>(h.getMinValue()), static_cast<int>(EInteger::Three));
  EXPECT_EQ(static_cast<int>(h.getMaxValue()), static_cast<int>(EInteger::Three));

  h.add(EInteger::Zero);
  EXPECT_EQ(static_cast<int>(h.getMinValue()), static_cast<int>(EInteger::Zero));
  EXPECT_EQ(static_cast<int>(h.getMaxValue()), static_cast<int>(EInteger::Three));

  h.add(EInteger::Four);
  EXPECT_EQ(static_cast<int>(h.getMinValue()), static_cast<int>(EInteger::Zero));
  EXPECT_EQ(static_cast<int>(h.getMaxValue()), static_cast<int>(EInteger::Four));
}

void Test_Mode_Unique() {
  Histogram h;
  // Counts: Zero:2, One:1, Two:0, Three:0, Four:0 -> mode = Zero
  h.add(EInteger::Zero);
  h.add(EInteger::One);
  h.add(EInteger::Zero);

  EXPECT_EQ(static_cast<int>(h.getMode()), static_cast<int>(EInteger::Zero));

  // Make One the unique mode: add One once more (Zero:2, One:2) -> tie (should throw)
  h.add(EInteger::One);
  EXPECT_THROW(h.getMode(), std::logic_error);

  // Break tie in favor of Four
  h.add(EInteger::Four);
  h.add(EInteger::Four); // Four:2, Zero:2, One:2 -> still tie among three -> throws
  EXPECT_THROW(h.getMode(), std::logic_error);

  // Make Four the unique mode
  h.add(EInteger::Four); // Four:3
  EXPECT_EQ(static_cast<int>(h.getMode()), static_cast<int>(EInteger::Four));
}

void Test_AddAllValues_MinMaxBounds() {
  Histogram h;
  h.add(EInteger::Zero);
  h.add(EInteger::One);
  h.add(EInteger::Two);
  h.add(EInteger::Three);
  h.add(EInteger::Four);

  EXPECT_EQ(static_cast<int>(h.getMinValue()), static_cast<int>(EInteger::Zero));
  EXPECT_EQ(static_cast<int>(h.getMaxValue()), static_cast<int>(EInteger::Four));
}

void Test_CustomLoggerCtor() {
  // Demonstrates passing an externally created Logger (default-constructible) to HistogramBase
  auto logger = std::make_unique<Logger>();
  Histogram h(std::move(logger));
  h.add(EInteger::Two);
  EXPECT_EQ(static_cast<int>(h.getMinValue()), static_cast<int>(EInteger::Two));
  EXPECT_EQ(static_cast<int>(h.getMaxValue()), static_cast<int>(EInteger::Two));
}

void Test_RandomEintegerGenerator_Range() {
  // Weak test: values are within [Zero, Four] and we eventually see more than one distinct value.
  RandomEintegerGenerator gen(123456u); // seeded for determinism
  const int kIters = 1000;
  bool seen[5] = {false,false,false,false,false};
  for (int i = 0; i < kIters; ++i) {
    EInteger v = gen();
    int iv = static_cast<int>(v);
    EXPECT_TRUE(iv >= static_cast<int>(EInteger::Zero));
    EXPECT_TRUE(iv <= static_cast<int>(EInteger::Four));
    if (iv >= 0 && iv <= 4) seen[iv] = true;
  }
  int distinct = 0;
  for (bool s : seen) if (s) ++distinct;
  EXPECT_TRUE(distinct >= 2); // shouldn't be degenerate
}

int main() {
  std::cout << "Running Histogram & RandomEintegerGenerator unit tests...\n";

  Test_EmptyDataset_Throws();
  Test_AddAndMinMax();
  Test_Mode_Unique();
  Test_AddAllValues_MinMaxBounds();
  Test_CustomLoggerCtor();
  Test_RandomEintegerGenerator_Range();

  if (g_failures == 0) {
    std::cout << "All tests PASSED.\n";
    return 0;
  } else {
    std::cerr << g_failures << " test(s) FAILED.\n";
    return 1;
  }
}
