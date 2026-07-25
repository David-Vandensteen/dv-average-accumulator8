#ifndef DV_AVERAGE_ACCUMULATOR8_H
#define DV_AVERAGE_ACCUMULATOR8_H
#include <Arduino.h>

class DV_AverageAccumulator8 {
public:
  explicit DV_AverageAccumulator8();
  uint8_t getValue();
  unsigned long getCount();
  void reset();
  uint8_t add(uint8_t input);

private:
  uint16_t _value;
  unsigned long _count = 0;
};

#endif
