#include <Arduino.h>

// On Lolin32, the onboard LED is typically GPIO 5
// If it doesn't blink, try changing this to 2 or 22
#define LED_PIN 5

void setup() {
  // Initialize Serial communication at 115200 baud
  Serial.begin(115200);
  
  // Set the LED pin as an output
  pinMode(LED_PIN, OUTPUT);
  
  Serial.println("ESP32 LOIN32 Test Started!");
}

void loop() {
  // Turn the LED on
  digitalWrite(LED_PIN, HIGH);
  Serial.println("LED ON");
  delay(100); // Wait for 1 second

  // Turn the LED off
  digitalWrite(LED_PIN, LOW);
  Serial.println("LED OFF");
  delay(100); // Wait for 1 second
}