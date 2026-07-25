#include <Arduino.h>
#include <dv_average_accumulator8.h>

DV_AverageAccumulator8::DV_AverageAccumulator8()
  : _value(0),
    _count(0) {}

uint8_t DV_AverageAccumulator8::getValue() {
  return (uint8_t)(_value >> 8);
}

unsigned long DV_AverageAccumulator8::getCount() {
  return _count;
}

uint8_t DV_AverageAccumulator8::add(uint8_t input) {
  const uint16_t inputQ8 = ((uint16_t)input) << 8;
  _count++;

  if (_count == 0) {
    _value = inputQ8;
    _count = 1;
    return getValue();
  }

  if (_count == 1) {
    _value = inputQ8;
    return getValue();
  }

  const int32_t delta = (int32_t)inputQ8 - (int32_t)_value;
  _value = (uint16_t)((int32_t)_value + (delta / (int32_t)_count));

  return getValue();
}

void DV_AverageAccumulator8::reset() {
  _value = 0;
  _count = 0;
}