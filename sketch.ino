#include <Arduino_RouterBridge.h>
#include <math.h>

const int dacPins[4] = {2, 3, 4, 5}; // D2 = LSB, D5 = MSB
const uint8_t sineLUT[32] = {
  8, 9, 11, 12, 13, 14, 15, 15,
  15, 15, 15, 14, 13, 12, 11, 9,
  8, 6, 4, 3, 2, 1, 0, 0,
  0, 0, 0, 1, 2, 3, 4, 6
};

const int PROBE_PIN = A0;
const int NUM_SAMPLES = 100;
const float SAMPLE_RATE = 5000.0f; // 200 us per sample

// Live function generator parameters (updated via Bridge)
volatile float targetFreq = 156.25f;
volatile float ampScale = 1.0f; // 0.0 to 1.0 (1.0 = ~3.10 Vpp)
volatile int waveType = 0;      // 0 = Sine, 1 = Triangle, 2 = Square
float phase = 0.0f;

void writeDAC(uint8_t val) {
  for (int bit = 0; bit < 4; bit++) {
    digitalWrite(dacPins[bit], (val >> bit) & 0x01);
  }
}

uint8_t computeSample(float p, int type, float scale) {
  // Normalized waveform value in [-1.0, +1.0]
  float norm = 0.0f;
  int idx = ((int)p) & 31;

  if (type == 0) {
    // Sine from 32-point LUT normalized to [-1, 1]
    norm = ((float)sineLUT[idx] - 7.5f) / 7.5f;
  } else if (type == 1) {
    // Triangle wave
    float t = p / 32.0f; // 0.0 to 1.0
    norm = (t < 0.5f) ? (4.0f * t - 1.0f) : (3.0f - 4.0f * t);
  } else {
    // Square wave
    norm = (idx < 16) ? 1.0f : -1.0f;
  }

  int code = (int)roundf(7.5f + 7.5f * norm * scale);
  if (code < 0) code = 0;
  if (code > 15) code = 15;
  return (uint8_t)code;
}

String set_wave(float freq, float vpp, int type) {
  if (freq < 10.0f) freq = 10.0f;
  if (freq > 500.0f) freq = 500.0f;
  float scale = vpp / 3.10f;
  if (scale < 0.0f) scale = 0.0f;
  if (scale > 1.0f) scale = 1.0f;

  targetFreq = freq;
  ampScale = scale;
  waveType = type;
  return "OK";
}

void setup() {
  pinMode(PROBE_PIN, INPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(dacPins[i], OUTPUT);
  }
  analogReadResolution(12);

  Bridge.begin();
  Bridge.provide("capture_frame", capture_frame);
  Bridge.provide("set_wave", set_wave);
}

String capture_frame() {
  String frame = "";
  frame.reserve(NUM_SAMPLES * 5);

  float phaseStep = (32.0f * targetFreq) / SAMPLE_RATE;
  float localScale = ampScale;
  int localType = waveType;

  for (int i = 0; i < NUM_SAMPLES; i++) {
    writeDAC(computeSample(phase, localType, localScale));
    phase += phaseStep;
    if (phase >= 32.0f) phase -= 32.0f;

    int raw = analogRead(PROBE_PIN);
    frame += String(raw);
    if (i < NUM_SAMPLES - 1) {
      frame += ",";
    }
    delayMicroseconds(200);
  }
  return frame;
}

void loop() {
  // Handled via Bridge RPC calls
}
