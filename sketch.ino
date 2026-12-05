#include <Arduino_RouterBridge.h>

const int dacPins[4] = {2, 3, 4, 5}; // D2 = LSB, D5 = MSB
const uint8_t sineLUT[32] = {
  8, 9, 11, 12, 13, 14, 15, 15,
  15, 15, 15, 14, 13, 12, 11, 9,
  8, 6, 4, 3, 2, 1, 0, 0,
  0, 0, 0, 1, 2, 3, 4, 6
};

const int PROBE_PIN = A0;
const int NUM_SAMPLES = 100;
int lutIndex = 0;

void writeDAC(uint8_t val) {
  for (int bit = 0; bit < 4; bit++) {
    digitalWrite(dacPins[bit], (val >> bit) & 0x01);
  }
}

void setup() {
  pinMode(PROBE_PIN, INPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(dacPins[i], OUTPUT);
  }
  analogReadResolution(12); // 12-bit ADC (0 to 4095 for 0V to 3.3V)

  Bridge.begin();
  Bridge.provide("capture_frame", capture_frame);
}

String capture_frame() {
  String frame = "";
  frame.reserve(NUM_SAMPLES * 5);

  for (int i = 0; i < NUM_SAMPLES; i++) {
    writeDAC(sineLUT[lutIndex]);
    lutIndex = (lutIndex + 1) % 32;

    int raw = analogRead(PROBE_PIN);
    frame += String(raw);
    if (i < NUM_SAMPLES - 1) {
      frame += ",";
    }
    delayMicroseconds(200); // ~5 kSa/s effective burst sampling rate
  }
  return frame;
}

void loop() {
  // Handled asynchronously via Bridge RPC calls from Python
}
