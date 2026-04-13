#define LED_PIN       9
#define BIT_PERIOD    10
#define START_PULSE   500
#define GAP_TIME      50
#define INTER_FRAME   2000
#define IMG_SIZE      64    // ← change this (max 64 on Mega)

#include "image_data.h"

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.begin(9600);
  delay(1000);
  Serial.print("=== LiFi Transmitter Ready === Size: ");
  Serial.print(IMG_SIZE); Serial.print("x"); Serial.println(IMG_SIZE);
  Serial.println("Starting in 2s...");
  delay(2000);
}

void sendBit(uint8_t bit) {
  digitalWrite(LED_PIN, bit ? HIGH : LOW);
  delay(BIT_PERIOD);
}

void sendFrame() {
  // Start pulse
  digitalWrite(LED_PIN, HIGH);
  delay(START_PULSE);
  digitalWrite(LED_PIN, LOW);
  delay(GAP_TIME);

  // Send IMG_SIZE as 16-bit header so receiver knows resolution
  uint16_t size = IMG_SIZE;
  for (int bit = 15; bit >= 0; bit--) {
    sendBit((size >> bit) & 1);
  }

  // Send pixels row by row, MSB first
  for (int row = 0; row < IMG_SIZE; row++) {
    for (int col = 0; col < IMG_SIZE; col++) {
      uint8_t pixel = image[row][col];
      for (int bit = 7; bit >= 0; bit--) {
        sendBit((pixel >> bit) & 1);
      }
    }
  }

  digitalWrite(LED_PIN, LOW);
  Serial.println("Frame sent.");
}

void loop() {
  sendFrame();
  delay(INTER_FRAME);
}