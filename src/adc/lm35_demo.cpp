#include <Arduino.h>
#include "lm35_demo.h"

static const uint8_t LM35_PIN = A5;       // A5 / PF0 / ADC0
static const float ADC_REF_VOLTAGE = 5.0f; // AVcc reference

float lm35ReadCelsius() {
  int raw = analogRead(LM35_PIN);
  float voltage = raw * (ADC_REF_VOLTAGE / 1023.0f);
  return voltage * 100.0f;
}

void lm35DemoSetup() {
  pinMode(LM35_PIN, INPUT);
  Serial.println(F("LM35DZ temperature demo on A5 (PF0 / ADC0)"));
  Serial.println(F("Connect LM35 output to A5, VCC to 5V, GND to GND"));
}

void lm35DemoLoop() {
  int raw = analogRead(LM35_PIN);
  float voltage = raw * (ADC_REF_VOLTAGE / 1023.0f);
  float tempC = voltage * 100.0f;

  Serial.print(F("ADC raw="));
  Serial.print(raw);
  Serial.print(F(", voltage="));
  Serial.print(voltage, 3);
  Serial.print(F("V, temp="));
  Serial.print(tempC, 2);
  Serial.println(F(" C"));

  delay(1000);
}
