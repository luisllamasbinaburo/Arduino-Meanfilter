/* Copyright (c) 2017 Luis Llamas. Licensed under Apache-2.0. */
#ifndef MEAN_FILTER_LIB_H
#define MEAN_FILTER_LIB_H
#include <stddef.h>
#include <new>

// T must hold the sum of all samples in the window, not just one sample.
template <typename T>
class MeanFilter {
public:
  MeanFilter(size_t windowSize)
      : _items(0), _windowSize(windowSize ? windowSize : 1),
        _count(0), _next(0), _sum(T()) {
    _items = new (std::nothrow) T[_windowSize]();
  }
  ~MeanFilter() { delete[] _items; }

  MeanFilter(const MeanFilter& other)
      : _items(new (std::nothrow) T[other._windowSize]()),
        _windowSize(other._windowSize), _count(0), _next(0), _sum(T()) {
    if (_items && other._items) {
      for (size_t i = 0; i < _windowSize; ++i) _items[i] = other._items[i];
      _count = other._count;
      _next = other._next;
      _sum = other._sum;
    }
  }
  MeanFilter& operator=(const MeanFilter& other) {
    if (this != &other) {
      MeanFilter replacement(other);
      if (replacement._items) swap(replacement);
    }
    return *this;
  }
  T AddValue(const T value) {
    if (!_items) return T();
    // Remove first: a temporary N+1-sample sum could overflow unnecessarily.
    if (_count == _windowSize) _sum -= _items[_next];
    else ++_count;
    _sum += value;
    _items[_next] = value;
    if (++_next == _windowSize) _next = 0;
    return GetFiltered();
  }
  T GetFiltered() {
    // A signed divisor preserves negative integer results.
    return _count ? static_cast<T>(_sum / static_cast<ptrdiff_t>(_count)) : T();
  }
private:
  T* _items;
  size_t _windowSize;
  size_t _count;
  size_t _next;
  T _sum;
  void swap(MeanFilter& other) {
    T* items = _items; _items = other._items; other._items = items;
    size_t size = _windowSize; _windowSize = other._windowSize; other._windowSize = size;
    size_t count = _count; _count = other._count; other._count = count;
    size_t next = _next; _next = other._next; other._next = next;
    T sum = _sum; _sum = other._sum; other._sum = sum;
  }
};
#endif