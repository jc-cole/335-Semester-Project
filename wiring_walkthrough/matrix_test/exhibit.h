#pragma once
#include "life.h"
#include <string.h>

constexpr uint32_t IDLE_AFTER_MS = 120000;
constexpr uint8_t MAX_CELL_AGE = 9;

inline bool idleDue(uint32_t now, uint32_t lastActivity) {
  return uint32_t(now - lastActivity) >= IDLE_AFTER_MS;
}

// Nine visible age steps. New cells are green; long-lived cells become white.
inline uint8_t whiteForAge(uint8_t age) {
  if (age < 1) return 0;
  if (age > MAX_CELL_AGE) age = MAX_CELL_AGE;
  return (age - 1) * 24;
}

inline void clearLife(LifeGrid &grid) { memset(grid, 0, sizeof(grid)); }

inline void seedIdleTitle(LifeGrid &grid) {
  clearLife(grid);
  // 5x7 pixel lettering, enlarged twofold. These cells become the Life seed.
  const uint8_t glyphs[4][7] = {
    {16,16,16,16,16,16,31}, {31,4,4,4,4,4,31},
    {31,16,16,30,16,16,16}, {31,16,16,30,16,16,31}
  };
  for (int letter = 0; letter < 4; ++letter)
    for (int row = 0; row < 7; ++row)
      for (int col = 0; col < 5; ++col)
        if (glyphs[letter][row] & (1 << (4 - col)))
          for (int dy = 0; dy < 2; ++dy)
            for (int dx = 0; dx < 2; ++dx)
              grid[25 + row * 2 + dy][9 + letter * 12 + col * 2 + dx] = 1;
}

inline void seedIdlePattern(LifeGrid &grid, int pattern) {
  clearLife(grid);
  if (pattern == 0) {
    // Gosper glider gun, based on LifeWiki's published RLE.
    static const uint8_t gun[][2] = {
      {24,0},{22,1},{24,1},{12,2},{13,2},{20,2},{21,2},{34,2},{35,2},
      {11,3},{15,3},{20,3},{21,3},{34,3},{35,3},{0,4},{1,4},{10,4},
      {16,4},{20,4},{21,4},{0,5},{1,5},{10,5},{14,5},{16,5},{17,5},
      {22,5},{24,5},{10,6},{16,6},{24,6},{11,7},{15,7},{12,8},{13,8}
    };
    for (size_t i = 0; i < sizeof(gun) / sizeof(gun[0]); ++i)
      grid[8 + gun[i][1]][14 + gun[i][0]] = 1;
  } else if (pattern == 1) {
    grid[30][31] = grid[30][32] = grid[31][30] = grid[31][31] = grid[32][31] = 1;
  } else {
    grid[30][29] = grid[31][31] = grid[32][28] = grid[32][29] = 1;
    grid[32][32] = grid[32][33] = grid[32][34] = 1;
  }
}
