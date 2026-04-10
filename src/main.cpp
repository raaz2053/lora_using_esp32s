#include <Arduino.h>
#include <math.h>

// Pin definition
#define THERMISTOR_PIN 36  // GPIO36 (ADC1_CH0)

// Constants
const float VCC = 3.3;
const int ADC_MAX = 4095;
int threshold = 45;

// Voltage divider resistor
const float R_FIXED = 100000.0;  // 100kΩ

// Thermistor parameters (adjust based on your datasheet)
const float R0 = 20000.0;   // 20kΩ at 25°C
const float T0_K = 298.15;    // 25°C in Kelvin
const float BETA = 3950.0;  // Typical value

float readTemperature() {
    int adcValue = analogRead(THERMISTOR_PIN);

    // Convert ADC to voltage
    float Vout = (adcValue / (float)ADC_MAX) * VCC;

    // Avoid division by zero
    if (Vout <= 0.01) return -100;

    // Calculate thermistor resistance
float R_thermistor = R_FIXED * (Vout / (VCC - Vout));
    // Beta equation
    float tempK = 1.0 / ((1.0 / T0_K) + (1.0 / BETA) * log(R_thermistor / R0));
    float tempC = tempK - 273.15;

    return tempC;
}

void chaser() {
   digitalWrite(13,HIGH);
  delay(100);
  digitalWrite(13,LOW);
  delay(100);
    digitalWrite(12,HIGH);
  delay(100);
  digitalWrite(12,LOW);
  delay(100);
    digitalWrite(14,HIGH);
  delay(100);
  digitalWrite(14,LOW);
  delay(100);
    digitalWrite(27,HIGH);
  delay(100);
  digitalWrite(27,LOW);
  delay(100);
}

void stop_chaser() {
   digitalWrite(13,LOW);
  digitalWrite(12,LOW);
  digitalWrite(14,LOW);
  digitalWrite(27,LOW);
}

void setOnlyOneHigh(int pin) {
    int pins[] = {13, 12, 14, 27};

    for (int i = 0; i < 4; i++) {
        digitalWrite(pins[i], LOW);
    }

    if (pin != -1) {
        digitalWrite(pin, HIGH);
    }
}

void setup() {
  // Serial to Computer
Serial.begin(115200);
pinMode(13,OUTPUT);
pinMode(12,OUTPUT);
pinMode(14,OUTPUT);
pinMode(27,OUTPUT);
analogReadResolution(12);  // ESP32 ADC resolution
chaser();
delay(500);
stop_chaser();
chaser();
delay(500);
stop_chaser();
chaser();
delay(500);
stop_chaser();  
}

void loop() {
    float temperature = readTemperature();

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");
  if (temperature > threshold && temperature <= threshold + 5) {
      setOnlyOneHigh(13);
  }
  else if (temperature > threshold + 5 && temperature <= threshold + 8) {
      setOnlyOneHigh(12);
  }
  else if (temperature > threshold + 8 && temperature <= threshold + 12) {
      setOnlyOneHigh(14);
  }
  else if (temperature > threshold + 12) {
      setOnlyOneHigh(27);
  }
  else {
      setOnlyOneHigh(-1); // all OFF
  }
    delay(100);
}