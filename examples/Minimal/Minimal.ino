#include <MeanFilterLib.h>
MeanFilter<long> filter(5);
void setup() {
  Serial.begin(115200);
}
void loop() {
  Serial.println(filter.AddValue(100L));
  delay(20);
}