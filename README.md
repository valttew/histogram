# Histogram

This small C++20 project demonstrates a histogram implementation based on `HistogramBase`,
along with a simple random data generator for `EInteger` values.

## Structure

```
src/
 ├─ HistogramBase.h
 ├─ Histogram.h / Histogram.cpp
 ├─ RandomEintegerGenerator.h / RandomEintegerGenerator.cpp
 └─ Log.h
tests/
 └─ UnitTests.cpp
```

## Building

You can compile everything with a single `g++` command:

```bash
g++ -std=c++20 -O2 -Wall -Wextra   src/Histogram.cpp src/RandomEintegerGenerator.cpp tests/UnitTests.cpp   -Isrc -o unit_tests
```

Then run:
```bash
./unit_tests
```

If all tests pass, you'll see:
```
All tests PASSED.
```

## Notes

- `Histogram` automatically creates a `Logger` instance using its default constructor.
- The `RandomEintegerGenerator` provides pseudo-random `EInteger` values in range `[Zero, Four]`.
- The unit tests check:
  - Empty dataset exceptions
  - Mode uniqueness and ties
  - Min/Max tracking
  - Random generator output range
- `namespace Hist` contains all core classes (`Histogram`, `HistogramBase`, `RandomEintegerGenerator`, `EInteger`).
