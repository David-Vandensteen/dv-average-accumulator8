# dv_average_accumulator8

An Arduino library that computes an incremental average.

`DV_AverageAccumulator8` keeps a running average from `uint8_t` inputs and exposes the current value and the number of samples that have been added.

## Features

- Incremental average for `uint8_t` values
- Returns the current averaged value as `uint8_t`
- Tracks how many samples were added
- Can be reset at any time

## Installation

### Via Arduino Library Manager (recommended)

1. Open the Arduino IDE.
2. Go to **Tools > Manage Libraries...**
3. Search for **dv_average_accumulator8**.
4. Click **Install**.

### Manual

1. Download this repository as a ZIP file.
2. In the Arduino IDE, go to **Sketch > Include Library > Add .ZIP Library...**
3. Select the downloaded ZIP file to install the library.

## Usage

```cpp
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
```

## API

- `DV_AverageAccumulator8()` creates a new accumulator.
- `uint8_t add(uint8_t input)` adds a sample and returns the updated average.
- `uint8_t getValue()` returns the current average.
- `unsigned long getCount()` returns the number of samples added so far.
- `void reset()` clears the accumulator state.

## Notes

The average is updated incrementally, so you do not need to store the full history of samples.
