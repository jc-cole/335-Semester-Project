#include <Adafruit_GFX.h> // Enables Arduino's dependency discovery.
#include "src/protomatter/Adafruit_Protomatter.h"
#include "life.h"

// Signal order: R1, G1, B1, R2, G2, B2. Address order: A, B, C, D, E.
uint8_t rgbPins[] = {2, 3, 4, 5, 6, 10};
uint8_t addressPins[] = {A0, A1, A2, A3, A6};
Adafruit_Protomatter matrix(64, 3, 1, rgbPins, 5, addressPins,
                            12, 7, 8, true); // Swap complete display frames.

constexpr unsigned long PATTERN_MS = 2500;
constexpr unsigned long GENERATION_MS = 150;
constexpr int GENERATIONS_PER_RUN = 300;
LifeGrid gridA = {};
LifeGrid gridB = {};
LifeGrid *currentGrid = &gridA;
LifeGrid *nextGrid = &gridB;
bool visitorSeed = false;
int generation = 0;
unsigned long lastGeneration = 0;

// Wire format: LIFE + 512 row-major packed bytes + little-endian CRC-32.
constexpr size_t PAYLOAD_BYTES = 64 * 64 / 8;
uint8_t incoming[PAYLOAD_BYTES + 4];
size_t incomingLength = 0;
char command[4];
size_t commandLength = 0;
bool receivingGrid = false;
unsigned long lastByteAt = 0;

uint32_t crc32(const uint8_t *data, size_t length) {
  uint32_t crc = 0xffffffffUL;
  for (size_t i = 0; i < length; ++i) {
    crc ^= data[i];
    for (int bit = 0; bit < 8; ++bit)
      crc = (crc >> 1) ^ ((crc & 1) ? 0xedb88320UL : 0);
  }
  return crc ^ 0xffffffffUL;
}

void receiveSerial() {
  if (receivingGrid && millis() - lastByteAt > 2000) {
    receivingGrid = false;
    incomingLength = 0;
    commandLength = 0;
    Serial.println("ERROR timeout");
  }
  while (Serial.available()) {
    const uint8_t value = Serial.read();
    lastByteAt = millis();
    if (!receivingGrid) {
      command[commandLength++] = (char)value;
      if (commandLength == sizeof(command)) {
        if (memcmp(command, "PING", 4) == 0) {
          Serial.println("READY");
          commandLength = 0;
        } else if (memcmp(command, "LIFE", 4) == 0) {
          receivingGrid = true;
          incomingLength = 0;
          commandLength = 0;
        } else {
          memmove(command, command + 1, 3);
          commandLength = 3;
        }
      }
      continue;
    }
    incoming[incomingLength++] = value;
    if (incomingLength == sizeof(incoming)) {
      const uint32_t expected = (uint32_t)incoming[512] |
        ((uint32_t)incoming[513] << 8) | ((uint32_t)incoming[514] << 16) |
        ((uint32_t)incoming[515] << 24);
      receivingGrid = false;
      incomingLength = 0;
      if (crc32(incoming, PAYLOAD_BYTES) != expected) {
        Serial.println("ERROR checksum");
        continue;
      }
      for (int y = 0; y < LIFE_SIZE; ++y)
        for (int x = 0; x < LIFE_SIZE; ++x)
          (*currentGrid)[y][x] = (incoming[y * 8 + x / 8] >> (7 - x % 8)) & 1;
      visitorSeed = true;
      generation = 0;
      drawLife();
      lastGeneration = millis();
      Serial.println("OK");
    }
  }
}

void showAndWait() {
  matrix.show();
  delay(PATTERN_MS);
}

void showPanelTests() {
  // Color bars exercise the full width and both halves of the panel.
  const uint16_t colors[] = {
    matrix.color565(255, 0, 0), matrix.color565(0, 255, 0),
    matrix.color565(0, 0, 255), matrix.color565(255, 255, 255)
  };
  for (int i = 0; i < 4; ++i) matrix.fillRect(i * 16, 0, 16, 64, colors[i]);
  showAndWait();

  // Checkerboard and alternating rows make missing or swapped rows visible.
  matrix.fillScreen(0);
  for (int y = 0; y < LIFE_SIZE; ++y)
    for (int x = 0; x < LIFE_SIZE; ++x)
      if ((x + y) % 2 == 0) matrix.drawPixel(x, y, colors[3]);
  showAndWait();

  matrix.fillScreen(0);
  for (int y = 0; y < LIFE_SIZE; y += 2)
    matrix.drawFastHLine(0, y, LIFE_SIZE, colors[1]);
  showAndWait();

  // Outline, diagonals and a center cross reveal geometry and alignment.
  matrix.fillScreen(0);
  matrix.drawRect(0, 0, 64, 64, colors[3]);
  matrix.drawLine(0, 0, 63, 63, colors[0]);
  matrix.drawLine(63, 0, 0, 63, colors[2]);
  matrix.drawFastHLine(0, 32, 64, colors[1]);
  matrix.drawFastVLine(32, 0, 64, colors[1]);
  showAndWait();
}

void seedLife() {
  for (int y = 0; y < LIFE_SIZE; ++y)
    for (int x = 0; x < LIFE_SIZE; ++x)
      (*currentGrid)[y][x] = random(100) < 30;
}

void drawLife() {
  matrix.fillScreen(0);
  const uint16_t alive = matrix.color565(0, 255, 100);
  for (int y = 0; y < LIFE_SIZE; ++y)
    for (int x = 0; x < LIFE_SIZE; ++x)
      if ((*currentGrid)[y][x]) matrix.drawPixel(x, y, alive);
  matrix.show();
}

void setup() {
  Serial.begin(115200);
  ProtomatterStatus status = matrix.begin();
  if (status != PROTOMATTER_OK) {
    while (true) {
      Serial.print("Matrix initialization failed: ");
      Serial.println((int)status);
      delay(1000);
    }
  }
  Serial.println("Showing panel tests, then Game of Life.");
  showPanelTests();
  seedLife();
  drawLife();
  lastGeneration = millis();
}

void loop() {
  receiveSerial();
  if (receivingGrid || millis() - lastGeneration < GENERATION_MS) return;
  lastGeneration = millis();
  nextGeneration(*currentGrid, *nextGrid);
  LifeGrid *previous = currentGrid;
  currentGrid = nextGrid;
  nextGrid = previous;
  if (++generation >= GENERATIONS_PER_RUN && !visitorSeed) {
    seedLife();
    generation = 0;
  }
  drawLife();
}
