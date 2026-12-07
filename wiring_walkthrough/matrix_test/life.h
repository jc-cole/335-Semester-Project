#pragma once

#include <stdint.h>

constexpr int LIFE_SIZE = 64;
using LifeGrid = uint8_t[LIFE_SIZE][LIFE_SIZE];

// Wrap the edges: a cell at the right edge is adjacent to the left edge.
inline void nextGeneration(const LifeGrid &current, LifeGrid &next) {
  for (int y = 0; y < LIFE_SIZE; ++y) {
    for (int x = 0; x < LIFE_SIZE; ++x) {
      int neighbors = 0;
      for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
          if (dx == 0 && dy == 0) continue;
          const int ny = (y + dy + LIFE_SIZE) % LIFE_SIZE;
          const int nx = (x + dx + LIFE_SIZE) % LIFE_SIZE;
          neighbors += current[ny][nx];
        }
      }
      next[y][x] = (neighbors == 3 || (current[y][x] && neighbors == 2));
    }
  }
}
