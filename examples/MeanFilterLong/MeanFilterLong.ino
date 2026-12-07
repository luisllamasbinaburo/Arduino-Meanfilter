#include <MeanFilterLib.h>
// Use long so the accumulator holds five 10-bit ADC samples on an AVR.
MeanFilter<long> filter(5);
const int samples[] = {100, 103, 98, 102, 101, 200, 202, 198, 201, 199};
void setup() {
  Serial.begin(115200);
}
void loop() {
  static size_t index = 0;
  const int raw = samples[index];
  const long filtered = filter.AddValue(raw);
  Serial.print(raw);
  Serial.print('\t');
  Serial.println(filtered);
  index = (index + 1) % (sizeof(samples) / sizeof(samples[0]));
  delay(100);
}