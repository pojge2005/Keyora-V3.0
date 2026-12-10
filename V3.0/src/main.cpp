#include <Arduino.h>
#include "config.h"

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    Serial.println();
    Serial.println(PROJECT_NAME " V" PROJECT_VERSION);
    Serial.println("Firmware scaffold started");
}

void loop() {
    // Application modules will be initialized here as they are implemented.
}
