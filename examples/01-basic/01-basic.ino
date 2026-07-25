#include <dv_average_accumulator8.h>

static DV_AverageAccumulator8 accumulator;

static uint8_t input = 10;

void setup() {
	Serial.begin(115200);
}

void loop() {
	uint8_t average = accumulator.add(input);

	Serial.print("Added: ");
	Serial.print(input);
	Serial.print(" | Average: ");
	Serial.println(average);

	input += 10;
	delay(1000);
}
