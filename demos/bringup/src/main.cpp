#include<Arduino.h>

const int WIND_PIN = 27;
const float MS_PER_HZ = 0.667;   // calibration factor – adjust for your sensor

volatile unsigned long pulses = 0;
volatile unsigned long lastPulseUs = 0;

void IRAM_ATTR onPulse() {
  unsigned long now = micros();
  if (now - lastPulseUs > 3000) {   // 3 ms debounce (fine up to ~300 Hz)
    pulses++;
    lastPulseUs = now;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(WIND_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(WIND_PIN), onPulse, RISING);
  Serial.println("Anemometer ready");
}

void loop() {
  static unsigned long lastReport = 0;
  if (millis() - lastReport >= 1000) {
    lastReport = millis();

    noInterrupts();
    unsigned long p = pulses;
    pulses = 0;
    interrupts();

    float ms  = p * MS_PER_HZ;
    float kmh = ms * 3.6;
    Serial.printf("Pulses: %lu  Wind: %.2f m/s  (%.1f km/h)\n", p, ms, kmh);
  }
}