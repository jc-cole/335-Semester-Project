#include <Adafruit_GFX.h> // Enables Arduino's dependency discovery.
#include "src/protomatter/Adafruit_Protomatter.h"
#include "life.h"
#include "exhibit.h"

// Signal order: R1, G1, B1, R2, G2, B2. Address order: A, B, C, D, E.
uint8_t rgbPins[] = {2, 3, 4, 5, 6, 10};
uint8_t addressPins[] = {A0, A1, A2, A3, A6};
Adafruit_Protomatter matrix(64, 3, 1, rgbPins, 5, addressPins,
                            12, 7, 8, true); // Swap complete display frames.

constexpr int GENERATIONS_PER_RUN = 300;
LifeGrid gridA = {};
LifeGrid gridB = {};
LifeGrid *currentGrid = &gridA;
LifeGrid *nextGrid = &gridB;
bool visitorSeed = false;
bool paused = false;
unsigned int speedIndex = 1;
const unsigned long speeds[] = {350, 150, 70};
int generation = 0;
unsigned long lastGeneration = 0;
uint8_t cellAge[64][64] = {};
uint8_t editorCanvas[512] = {};
bool idleActive = false;
int idleScene = 0;
uint32_t lastActivity = 0, idleSceneStarted = 0;
const uint32_t idleDurations[] = {3000, 12000, 3000, 16000, 3000, 16000, 16000};

void resetAges() {
  for (int y = 0; y < LIFE_SIZE; ++y)
    for (int x = 0; x < LIFE_SIZE; ++x)
      cellAge[y][x] = (*currentGrid)[y][x] ? 1 : 0;
}

void restoreEditor() {
  for (int y = 0; y < LIFE_SIZE; ++y)
    for (int x = 0; x < LIFE_SIZE; ++x)
      (*currentGrid)[y][x] = (editorCanvas[y * 8 + x / 8] >> (7 - x % 8)) & 1;
  resetAges();
  visitorSeed = true;
  paused = true;
  generation = 0;
  drawLife();
}

void noteActivity() {
  lastActivity = millis();
  if (idleActive) {
    idleActive = false;
    restoreEditor();
    lastGeneration = millis();
  }
}

// Wire format: LIFE + 512 row-major packed bytes + little-endian CRC-32.
constexpr size_t PAYLOAD_BYTES = 64 * 64 / 8;
uint8_t incoming[PAYLOAD_BYTES + 4];
size_t incomingLength = 0;
char command[4];
size_t commandLength = 0;
bool receivingGrid = false;
bool receivingDiff = false;
bool editPacket = false;
size_t diffLength = 0;
size_t diffExpected = 0;
uint8_t diffBuffer[1 + 64 * 3 + 4];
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
  if ((receivingGrid || receivingDiff) && millis() - lastByteAt > 2000) {
    receivingGrid = false;
    receivingDiff = false;
    incomingLength = 0;
    commandLength = 0;
    Serial.println("ERROR timeout");
  }
  while (Serial.available()) {
    const uint8_t value = Serial.read();
    lastByteAt = millis();
    if (receivingDiff) {
      diffBuffer[diffLength++] = value;
      if (diffLength == 1) {
        if (value == 0 || value > 64) { receivingDiff = false; Serial.println("ERROR count"); continue; }
        diffExpected = 1 + value * 3 + 4;
      }
      if (diffLength == diffExpected && diffExpected > 0) {
        receivingDiff = false;
        size_t n = diffExpected - 4;
        uint32_t expected = (uint32_t)diffBuffer[n] | ((uint32_t)diffBuffer[n+1] << 8) |
          ((uint32_t)diffBuffer[n+2] << 16) | ((uint32_t)diffBuffer[n+3] << 24);
        bool valid = crc32(diffBuffer, n) == expected;
        for (size_t i = 1; i < n; i += 3)
          if (diffBuffer[i] >= 64 || diffBuffer[i+1] >= 64 || diffBuffer[i+2] > 1) valid = false;
        if (!valid) { Serial.println("ERROR diff"); continue; }
        noteActivity();
        for (size_t i = 1; i < n; i += 3) {
          int x = diffBuffer[i], y = diffBuffer[i+1], alive = diffBuffer[i+2];
          if (alive && !(*currentGrid)[y][x]) cellAge[y][x] = 1;
          if (!alive) cellAge[y][x] = 0;
          (*currentGrid)[y][x] = alive;
          uint8_t mask = 1U << (7 - x % 8);
          if (alive) editorCanvas[y * 8 + x / 8] |= mask;
          else editorCanvas[y * 8 + x / 8] &= ~mask;
        }
        paused = true; visitorSeed = true; drawLife();
        Serial.println("OK");
      }
      continue;
    }
    if (!receivingGrid) {
      command[commandLength++] = (char)value;
      if (commandLength == sizeof(command)) {
        if (memcmp(command, "PING", 4) == 0) {
          Serial.println("READY");
          commandLength = 0;
        } else if (memcmp(command, "TOUC", 4) == 0) {
          noteActivity();
          Serial.println("OK");
          commandLength = 0;
        } else if (memcmp(command, "PAUS", 4) == 0) {
          noteActivity();
          paused = !paused;
          lastGeneration = millis();
          Serial.println("OK");
          commandLength = 0;
        } else if (memcmp(command, "FAST", 4) == 0) {
          noteActivity();
          speedIndex = (speedIndex + 1) % 3;
          Serial.println("OK");
          commandLength = 0;
        } else if (memcmp(command, "DIFF", 4) == 0) {
          receivingDiff = true; diffLength = 0; diffExpected = 0; commandLength = 0;
        } else if (memcmp(command, "LIFE", 4) == 0 || memcmp(command, "EDIT", 4) == 0) {
          editPacket = memcmp(command, "EDIT", 4) == 0;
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
      noteActivity();
      memcpy(editorCanvas, incoming, sizeof(editorCanvas));
      for (int y = 0; y < LIFE_SIZE; ++y)
        for (int x = 0; x < LIFE_SIZE; ++x)
          (*currentGrid)[y][x] = (incoming[y * 8 + x / 8] >> (7 - x % 8)) & 1;
      visitorSeed = true;
      paused = editPacket;
      generation = 0;
      resetAges();
      drawLife();
      lastGeneration = millis();
      Serial.println("OK");
    }
  }
}

void seedLife() {
  for (int y = 0; y < LIFE_SIZE; ++y)
    for (int x = 0; x < LIFE_SIZE; ++x)
      (*currentGrid)[y][x] = random(100) < 30;
}

void drawLife() {
  matrix.fillScreen(0);
  for (int y = 0; y < LIFE_SIZE; ++y)
    for (int x = 0; x < LIFE_SIZE; ++x)
      if ((*currentGrid)[y][x]) {
        uint8_t white = whiteForAge(cellAge[y][x]);
        matrix.drawPixel(x, y, matrix.color565(white, 192, white));
      }
  matrix.show();
}

void idleMessage(const char *first, const char *second, bool bottom) {
  matrix.fillScreen(0);
  matrix.setTextSize(1);
  matrix.setTextWrap(false);
  matrix.setTextColor(matrix.color565(192, 192, 192));
  matrix.setCursor(2, bottom ? 47 : 2);
  matrix.print(first);
  matrix.setCursor(2, bottom ? 56 : 11);
  matrix.print(second);
  matrix.show();
}

void startIdleScene(int scene) {
  idleScene = scene;
  idleSceneStarted = millis();
  lastGeneration = idleSceneStarted;
  if (scene == 0) { seedIdleTitle(*currentGrid); resetAges(); drawLife(); }
  else if (scene == 2) idleMessage("SIMPLE", "RULES...", false);
  else if (scene == 4) idleMessage("COMPLEX", "WORLDS.", true);
  else if (scene >= 3 && scene != 4) {
    seedIdlePattern(*currentGrid, scene == 3 ? 0 : scene == 5 ? 1 : 2);
    resetAges(); drawLife();
  }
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
  Serial.println("Life exhibit ready.");
  seedLife();
  resetAges();
  drawLife();
  lastGeneration = millis();
  lastActivity = millis();
}

void loop() {
  receiveSerial();
  if (receivingGrid || receivingDiff) return;
  if (!idleActive && idleDue(millis(), lastActivity)) {
    idleActive = true;
    startIdleScene(0);
  }
  if (idleActive && millis() - idleSceneStarted >= idleDurations[idleScene])
    startIdleScene((idleScene + 1) % 7);
  if (idleActive && (idleScene == 0 || idleScene == 2 || idleScene == 4)) return;
  if ((!idleActive && paused) || millis() - lastGeneration < (idleActive ? 150 : speeds[speedIndex])) return;
  lastGeneration = millis();
  nextGeneration(*currentGrid, *nextGrid);
  for (int y = 0; y < LIFE_SIZE; ++y)
    for (int x = 0; x < LIFE_SIZE; ++x) {
      if (!(*nextGrid)[y][x]) cellAge[y][x] = 0;
      else if (!(*currentGrid)[y][x]) cellAge[y][x] = 1;
      else if (cellAge[y][x] < MAX_CELL_AGE) ++cellAge[y][x];
    }
  LifeGrid *previous = currentGrid;
  currentGrid = nextGrid;
  nextGrid = previous;
  if (!idleActive && ++generation >= GENERATIONS_PER_RUN && !visitorSeed) {
    seedLife();
    resetAges();
    generation = 0;
  }
  drawLife();
}
