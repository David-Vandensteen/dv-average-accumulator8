#include <Arduino.h>
#include <dv_average_accumulator8.h>

static DV_AverageAccumulator8 average;

void assertEqualU8(const char* label, uint8_t expected, uint8_t actual) {
  Serial.print(label);
  Serial.print(" -> expected=");
  Serial.print(expected);
  Serial.print(", actual=");
  Serial.print(actual);
  Serial.print(" : ");
  Serial.println(expected == actual ? "PASS" : "FAIL");
}

void assertEqualUL(const char* label, unsigned long expected, unsigned long actual) {
  Serial.print(label);
  Serial.print(" -> expected=");
  Serial.print(expected);
  Serial.print(", actual=");
  Serial.print(actual);
  Serial.print(" : ");
  Serial.println(expected == actual ? "PASS" : "FAIL");
}

void runScenario(const char* name, const uint8_t* values, uint8_t size, uint8_t expectedAverage) {
  average.reset();

  Serial.println();
  Serial.print("Scenario: ");
  Serial.println(name);

  for (uint8_t i = 0; i < size; ++i) {
    average.add(values[i]);
    Serial.print("  add(");
    Serial.print(values[i]);
    Serial.print(") -> avg=");
    Serial.print(average.getValue());
    Serial.print(", count=");
    Serial.println(average.getCount());
  }

  assertEqualU8("  Final average", expectedAverage, average.getValue());
  assertEqualUL("  Final count", size, average.getCount());
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  Serial.println("Starting dv_average_accumulator8 tests...");
}

void loop() {
  static bool done = false;
  if (done) {
    delay(1000);
    return;
  }

  const uint8_t scenarioA[] = {10, 20};
  runScenario("Two values", scenarioA, 2, 15);

  const uint8_t scenarioB[] = {10, 20, 30, 40};
  runScenario("Increasing values", scenarioB, 4, 25);

  const uint8_t scenarioC[] = {255, 255, 255};
  runScenario("Max values", scenarioC, 3, 255);

  const uint8_t scenarioD[] = {0, 255};
  runScenario("Min and max", scenarioD, 2, 127);

  done = true;
  Serial.println();
  Serial.println("All scenarios executed.");

  while (true) {
    delay(1000);
  }
}