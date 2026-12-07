#include <MeanFilterLib.h>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <vector>
#define CHECK(x) do { if (!(x)) { std::cerr << "Failed line " << __LINE__ << ": " #x "\n"; std::exit(1); } } while (0)
int main() {
  MeanFilter<long> local(3);
  CHECK(local.GetFiltered() == 0);
  CHECK(local.AddValue(3) == 3);
  CHECK(local.AddValue(9) == 6);
  CHECK(local.AddValue(6) == 6);
  CHECK(local.AddValue(12) == 9);
  MeanFilter<int> negative(2);
  CHECK(negative.AddValue(-9) == -9);
  CHECK(negative.AddValue(-4) == -6);
  CHECK(negative.AddValue(8) == 2);
  MeanFilter<int> zero(0);
  CHECK(zero.GetFiltered() == 0);
  CHECK(zero.AddValue(7) == 7);
  CHECK(zero.AddValue(-3) == -3);
  MeanFilter<std::int32_t> large(1);
  CHECK(large.AddValue(2000000000) == 2000000000);
  CHECK(large.AddValue(2000000000) == 2000000000);
  MeanFilter<std::uint8_t> narrow(300);
  for (int i = 0; i < 400; ++i) CHECK(narrow.AddValue(0) == 0);
  CHECK(narrow.AddValue(200) == 0);
  MeanFilter<float> fractional(2);
  CHECK(std::fabs(fractional.AddValue(1.25f) - 1.25f) < 0.00001f);
  CHECK(std::fabs(fractional.AddValue(2.5f) - 1.875f) < 0.00001f);
  MeanFilter<long> copied(local);
  CHECK(copied.AddValue(30) == 16);
  CHECK(local.GetFiltered() == 9);
  MeanFilter<long> assigned(1);
  assigned = local;
  CHECK(assigned.GetFiltered() == 9);
  CHECK(assigned.AddValue(0) == 6);
  CHECK(local.GetFiltered() == 9);
  assigned = assigned;
  CHECK(assigned.GetFiltered() == 6);
  // Compare many wraps and changing signs with a direct window average.
  MeanFilter<long> rolling(7);
  std::vector<long> history;
  for (long i = 0; i < 500; ++i) {
    long value = (i * 37 % 101) - 50;
    history.push_back(value);
    long sum = 0;
    size_t start = history.size() > 7 ? history.size() - 7 : 0;
    for (size_t j = start; j < history.size(); ++j) sum += history[j];
    CHECK(rolling.AddValue(value) == sum / static_cast<long>(history.size() - start));
  }
  std::cout << "MeanFilter regression checks passed\n";
}