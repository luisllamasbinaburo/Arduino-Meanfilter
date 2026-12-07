# Changelog

## 1.0.1

- Initialize the running sum for local as well as global filters.
- Return zero for empty reads and normalize a zero window to one.
- Release buffers and copy sample history independently.
- Preserve size_t window sizes and signed integer division.
- Remove the outgoing sample before adding the incoming sample.
- Add concise examples, native regression tests, reproducible signal plots,
  three-core compilation CI, English documentation and PlatformIO metadata.