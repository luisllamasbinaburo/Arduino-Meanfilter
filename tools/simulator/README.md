# Reproducible signal plot

The native executable feeds a deterministic noisy step into the production
`MeanFilterLib.h` with a five-sample `double` window. It exports SVG and CSV;
it does not emulate a board or physical sensor.

Run from the repository root:

```sh
cmake -S . -B build
cmake --build build --config Release
./build/tools/simulator/mean_filter_simulator docs/images
```

With a Visual Studio generator, use
`build/tools/simulator/Release/mean_filter_simulator.exe docs/images`.