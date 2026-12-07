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
}

void loop() {
  static int generation = 0;
  drawLife();
  delay(GENERATION_MS);
  nextGeneration(*currentGrid, *nextGrid);
  LifeGrid *previous = currentGrid;
  currentGrid = nextGrid;
  nextGrid = previous;
  if (++generation >= GENERATIONS_PER_RUN) {
    seedLife();
    generation = 0;
  }
}
