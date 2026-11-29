#pragma once

#include <stdint.h>

#include <array>

// 4x4 Bayer matrix for ordered dithering
inline constexpr uint8_t bayer4x4[4][4] = {
    {0, 8, 2, 10},
    {12, 4, 14, 6},
    {3, 11, 1, 9},
    {15, 7, 13, 5},
};

// Index by gray + bayer * 5, which is 40 above the adjusted gray.
// Clamping adjusted gray to 0..255 cannot cross any of the three thresholds.
inline constexpr auto bayer4x4Levels = [] {
  std::array<uint8_t, 256 + 15 * 5> levels{};
  for (int i = 0; i < static_cast<int>(levels.size()); ++i) {
    const int adjusted = i - 40;
    levels[i] = (adjusted >= 64) + (adjusted >= 128) + (adjusted >= 192);
  }
  return levels;
}();

inline uint8_t applyBayerDither4Level(uint8_t gray, int x, int y) {
  return bayer4x4Levels[gray + bayer4x4[y & 3][x & 3] * 5];
}
