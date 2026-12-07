#include <MeanFilterLib.h>
MeanFilter<float> filter(5);
const float samples[] = {20.1f, 20.6f, 19.8f, 20.3f, 20.0f, 23.0f, 23.2f, 22.8f};
void setup() {
  Serial.begin(115200);
}
void loop() {
  static size_t index = 0;
  const float raw = samples[index];
  Serial.print(raw, 2);
  Serial.print('\t');
  Serial.println(filter.AddValue(raw), 2);
  index = (index + 1) % (sizeof(samples) / sizeof(samples[0]));
  delay(100);
}