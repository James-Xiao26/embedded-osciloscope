#include <Arduino_RouterBridge.h>

const int PROBE_PIN = A0;
const int TEST_SIG_PIN = 3; // Optional 3.3V square-wave test output on D3
const int NUM_SAMPLES = 100;

void setup() {
  pinMode(PROBE_PIN, INPUT);
  pinMode(TEST_SIG_PIN, OUTPUT);
  analogReadResolution(12); // 12-bit ADC (0 to 4095 for 0V to 3.3V)

  Bridge.begin();
  Bridge.provide("capture_frame", capture_frame);
}

// Captures a burst of 100 fast samples and returns them as a CSV string
String capture_frame() {
  String frame = "";
  frame.reserve(NUM_SAMPLES * 5);

  for (int i = 0; i < NUM_SAMPLES; i++) {
    // Toggle D3 halfway through to generate a live test step/square wave
    digitalWrite(TEST_SIG_PIN, (i < NUM_SAMPLES / 2) ? HIGH : LOW);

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
