# Mean Filter

A small Arduino C++ library for smoothing samples with a moving arithmetic mean.

![Mean Filter banner](docs/images/banner.svg)

[![CI](https://github.com/luisllamasbinaburo/Arduino-Meanfilter/actions/workflows/ci.yml/badge.svg)](https://github.com/luisllamasbinaburo/Arduino-Meanfilter/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)

A circular buffer remembers the last N samples. Each update removes the oldest
sample from a running sum and adds the new one, so processing time stays constant
as the window grows. Use it for noisy sensor readings when a short response delay
is acceptable.

- **Constant update cost:** O(1) processing and O(N) sample storage.
- **Numeric templates:** integer, float and double samples.
- **Partial-window startup:** average only the samples received so far.
- **Independent copies:** each filter owns and releases its buffer.
- **Native C++ support:** the header has no Arduino dependency.

## Contents

- [Quick start](#quick-start)
- [Installation](#installation)
- [How it works](#how-it-works)
- [Choosing a window and type](#choosing-a-window-and-type)
- [API reference](#api-reference)
- [Examples and platforms](#examples-and-platforms)
- [Tests and reproducible plots](#tests-and-reproducible-plots)
- [License](#license)

## Quick start

An Arduino Uno and USB cable are enough; no sensor or external wiring is needed.
Upload the complete sketch below and open Serial Monitor at **115200 baud**:

```cpp
#include <MeanFilterLib.h>

MeanFilter<long> filter(5);

void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.println(filter.AddValue(100L));
  delay(20);
}
```

The output is 100 from the first sample. This is the [Minimal example](examples/Minimal/Minimal.ino).
For a changing signal, open Serial Plotter with either supplied data example.

## Installation

In Arduino IDE, search for **MeanFilterLib** in Library Manager. Alternatively,
download this repository as a ZIP and select
**Sketch > Include Library > Add .ZIP Library**.

For PlatformIO, add the repository to your existing project's configuration:

```ini
lib_deps =
    https://github.com/luisllamasbinaburo/Arduino-Meanfilter.git
```

Include `MeanFilterLib.h`. No external libraries are required.
The repository version is **1.0.1**; a release tag is needed for registry updates.

## How it works

![Raw input and filtered result](docs/images/signal-response.svg)

This plot is generated from the production header with a five-sample
`MeanFilter<double>`. The input contains deterministic noise and a level change.
The [CSV data](docs/images/signal-response.csv) is included.

For a window of three and samples 3, 9, 6, 12, the outputs are 3, 6, 6, 9.
The fourth value replaces 3, so the final average is (9 + 6 + 12) / 3.
No zero padding is added during startup.

```text
remove oldest sample when the window is full
add new sample to sum and overwrite its circular-buffer slot
advance the slot index
return sum / number of stored samples
```

`GetFiltered()` returns zero before the first sample.
A zero-sized window is normalized to one, so it behaves as a pass-through filter.
An integer result truncates toward zero: (-9 + -4) / 2 returns -6.

## Choosing a window and type

| Choice | Effect |
| --- | --- |
| Larger N | More smoothing, more RAM and slower response to changes |
| N = 1 | Each result equals the new sample |
| `long` for 10-bit ADC input | More room for the running sum than AVR `int` |
| `float` / `double` | Fractional results; finite precision can accumulate drift |

**The accumulator has type T.** Select a type that can hold the sum of an entire
window, including intermediate subtraction/addition results. On an AVR,
a window of 100 samples at 1023 needs a sum of 102300, which does not fit a
16-bit `int`; use `MeanFilter<long>`. Unsigned types require nonnegative samples.

The sample buffer uses `N * sizeof(T)` bytes plus allocator overhead and filter
state. It is allocated once at construction and freed at destruction.
For N = 5, a typical AVR `long` buffer uses 20 bytes, a `float` buffer 20 bytes,
and an AVR `int` buffer 10 bytes. Object/pointer sizes vary by board.
Copy construction and assignment allocate another independent buffer and cost O(N).

Avoid constructing large filters on small boards. If allocation returns null,
`AddValue` and `GetFiltered` return zero; failed copy assignment keeps the existing
destination unchanged. There is no separate allocation-status method.
A moving mean reduces random noise but spreads isolated spikes across the window;
a median filter is often more suitable for isolated outliers.

## API reference

| Member | Behavior |
| --- | --- |
| `MeanFilter<T>(size_t windowSize)` | Allocate a window; zero is normalized to one |
| `T AddValue(const T value)` | Add one sample and return the updated mean |
| `T GetFiltered()` | Read the current mean without adding a sample; zero when empty |
| Copy constructor / assignment | Copy sample history into an independent buffer |
| Destructor | Release the owned buffer |

The original constructor and method names are preserved. There is no resize or
reset method; create a new filter when a fresh history is needed.

## Examples and platforms

| Sketch | Purpose | Extra hardware |
| --- | --- | --- |
| [Minimal](examples/Minimal/Minimal.ino) | Complete constant-input sketch | None |
| [MeanFilterLong](examples/MeanFilterLong/MeanFilterLong.ino) | Repeatable integer signal for Serial Plotter | None |
| [MeanFilterFloat](examples/MeanFilterFloat/MeanFilterFloat.ino) | Fractional samples for Serial Plotter | None |

The library is architecture-independent C++11. CI compiles all examples for
Arduino Uno (AVR), NodeMCU 1.0 (ESP8266) and generic ESP32 Dev Module.
The native suite runs without hardware; successful compilation does not establish
physical-board runtime testing.

## Tests and reproducible plots

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Regression tests cover local initialization, empty reads, zero/one-sized windows,
negative integers, fractional samples, large counts with small sample types,
buffer wraps, large values and independent copies. Linux CI also enables address
and undefined-behavior sanitizers.

The [native simulator](tools/simulator/README.md) processes the actual header and
exports the SVG and CSV shown above. Regenerate from the repository root:

```sh
./build/tools/simulator/mean_filter_simulator docs/images
```

For Visual Studio builds use
`build/tools/simulator/Release/mean_filter_simulator.exe docs/images`.

## License

[Apache License 2.0](LICENSE). Created by [Luis Llamas](https://www.luisllamas.es).
See the [original article](https://www.luisllamas.es/libreria-arduino-mean-filter/).