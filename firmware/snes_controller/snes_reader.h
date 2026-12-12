// SPDX-License-Identifier: MIT
// Copyright (c) 2026 otitbridge
// Adapted from readController() in snes-controller-m5stick-s3,
// commit 21b7ba91c6428b25d7b7ab116052443a9aced965. See LICENSE.
#pragma once

#include <stdint.h>

namespace SnesReader {

struct Sample {
  uint16_t raw;      // Serial DATA levels, first sample in bit 0; 1 = HIGH.
  uint16_t pressed;  // Active LOW decoded into the lower 12 button bits.
};

// IO supplies clock(bool), latch(bool), dataHigh(), waitUs(unsigned).
// Keep USB interrupts enabled throughout. Delays are requested minima;
// interrupt service may lengthen the actual waveform.
template <typename IO>
Sample readFrame(IO& io) {
  io.clock(true);
  io.latch(true);
  io.waitUs(12);
  io.latch(false);
  io.waitUs(6);
  uint16_t raw = 0;
#ifdef UIAP_FAMICOM_1P
  constexpr uint8_t frameBits = 8;
#else
  constexpr uint8_t frameBits = 16;
#endif
  for (uint8_t bit = 0; bit < frameBits; ++bit) {
    if (io.dataHigh()) raw |= static_cast<uint16_t>(1U << bit);
    io.clock(false);
    io.waitUs(6);
    io.clock(true);
    io.waitUs(6);
  }
#ifdef UIAP_FAMICOM_1P
  // Famicom sends A, B, SELECT, START, then directions.
  // Normalize to the existing SFC button flags used by USB and the updater.
  const uint16_t pressed = (~raw) & 0xFFu;
  return {raw, static_cast<uint16_t>((pressed & 0xFCu) |
                                    ((pressed & 1u) << 8) |
                                    ((pressed & 2u) >> 1))};
#else
  return {raw, static_cast<uint16_t>((~raw) & 0x0FFFU)};
#endif
}

// Arduino adapter; available only in explicit SFC diagnostic/keyboard builds.
void begin();
Sample read();

}  // namespace SnesReader
