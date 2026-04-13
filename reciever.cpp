#define OPT101_PIN     A0
#define BIT_PERIOD     10
#define START_PULSE    500
#define GAP_TIME       50
#define FIRST_BIT_WAIT 55
#define MAX_SIZE       64    // max supported resolution

int lightThreshold = 628;
uint8_t receivedImage[MAX_SIZE][MAX_SIZE];

bool isLightHigh() {
  return analogRead(OPT101_PIN) > lightThreshold;
}

bool waitForStartPulse() {
  while (!isLightHigh()) { }
  unsigned long t0 = millis();
  while (isLightHigh()) { }
  unsigned long duration = millis() - t0;
  if (duration >= (START_PULSE - 100)) {
    Serial.print("Start pulse detected (");
    Serial.print(duration);
    Serial.println("ms). Reading data...");
    return true;
  }
  return false;
}

uint8_t sampleBit() {
  return analogRead(OPT101_PIN) > lightThreshold ? 1 : 0;
}

uint16_t readBits(int numBits, unsigned long &bitStart) {
  uint16_t value = 0;
  for (int bit = numBits - 1; bit >= 0; bit--) {
    while (micros() < bitStart) { }
    value |= (sampleBit() << bit);
    bitStart += (BIT_PERIOD * 1000UL);
  }
  return value;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=== LiFi Receiver Ready ===");
  Serial.print("Threshold: "); Serial.println(lightThreshold);
  Serial.println("Listening...");
}

void loop() {
  if (!waitForStartPulse()) return;

  unsigned long bitStart = micros() + (FIRST_BIT_WAIT * 1000UL);

  // Read resolution from 16-bit header
  uint16_t imgSize = readBits(16, bitStart);

  Serial.print("Incoming size: ");
  Serial.print(imgSize); Serial.print("x"); Serial.println(imgSize);

  if (imgSize == 0 || imgSize > MAX_SIZE) {
    Serial.println("Invalid size — aborting.");
    return;
  }

  // Read pixels
  for (int row = 0; row < imgSize; row++) {
    for (int col = 0; col < imgSize; col++) {
      uint8_t pixel = 0;
      for (int bit = 7; bit >= 0; bit--) {
        while (micros() < bitStart) { }
        pixel |= (sampleBit() << bit);
        bitStart += (BIT_PERIOD * 1000UL);
      }
      receivedImage[row][col] = pixel;
    }
  }

  // Stream to Python
  Serial.println("IMAGE_START");
  Serial.println(imgSize);
  for (int row = 0; row < imgSize; row++) {
    for (int col = 0; col < imgSize; col++) {
      Serial.print(receivedImage[row][col]);
      if (col < imgSize - 1) Serial.print(" ");
    }
    Serial.println();
  }
  Serial.println("IMAGE_END");
}