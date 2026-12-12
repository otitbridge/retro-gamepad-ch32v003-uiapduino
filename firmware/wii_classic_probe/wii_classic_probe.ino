// SPDX-License-Identifier: MIT
#include <Arduino.h>
#include <Wire.h>
#include <uiapusb.h>

constexpr uint8_t address = 0x52;
bool ready = false;

bool writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool readRegister(uint8_t reg, uint8_t data[6]) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  if (Wire.endTransmission() != 0) return false;
  delay(1);
  if (Wire.requestFrom(address, uint8_t(6)) != 6) return false;
  for (unsigned i = 0; i < 6; ++i) data[i] = Wire.read();
  return true;
}

bool initializeClassic() {
  uint8_t id[6];
  if (!writeRegister(0xf0, 0x55)) return false;
  delay(2);
  if (!writeRegister(0xfb, 0)) return false;
  delay(2);
  return readRegister(0xfa, id) && id[2] == 0xa4 && id[3] == 0x20 &&
         id[4] == 1 && id[5] == 1;
}

#ifdef UIAP_UPDATE_CRC32
#include "gamepad_update.h"

static void checkStartupUpdate() {
  const uint32_t start = millis();
  uint8_t data[6];
  // A and B clear bits 4 and 6 in byte 5. Plus clears bit 2 in byte 4.
  while (readRegister(0, data) && (data[4] & 0xfe) == 0xfa && data[5] == 0xaf) {
    if (millis() - start >= 1000) {
      GamepadUpdater::enterIfInstalled();
      return;
    }
    delay(10);
  }
}
#endif

void setup() {
  Wire.begin();
  Wire.setClock(100000);
#ifdef UIAP_UPDATE_CRC32
  // Allow the extension to power up before sampling the startup chord.
  delay(30);
  for (unsigned attempts = 0; attempts < 3 && !ready; ++attempts) {
    ready = initializeClassic();
    if (!ready) delay(20);
  }
  if (ready) checkStartupUpdate();
#endif
  uiapusb_begin();
}

void loop() {
  uint8_t data[6];
  uint8_t report[8] = {0, 0, 8, 128, 128, 128, 128, 0};
  if (!ready) ready = initializeClassic();
  if (ready) ready = readRegister(0, data);
  if (ready) {
    const uint8_t lo = ~data[4], hi = ~data[5]; // Active-low Classic format 1
    // HID bits 0..7: Y, A, B, X, L, R, ZL, ZR.
    report[0] = bitRead(hi,5) | (bitRead(hi,4) << 1) | (bitRead(hi,6) << 2) |
                (bitRead(hi,3) << 3) | (bitRead(lo,5) << 4) | (bitRead(lo,1) << 5) |
                (bitRead(hi,7) << 6) | (bitRead(hi,2) << 7);
#ifdef UIAP_WII_SELECT_TRIAL
    constexpr unsigned minusBitInHighByte = 0; // USB button bit 8
#else
    constexpr unsigned minusBitInHighByte = 3; // Right-stick click, USB button bit 11
#endif
    report[1] = (bitRead(lo,4) << minusBitInHighByte) | (bitRead(lo,2) << 1);
#ifdef UIAP_WII_HOME_TRIAL
    report[1] |= bitRead(lo,3); // USB button bit 8: Apple PowerA profile Button Home
#endif
    const int x = int(bitRead(lo,7)) - int(bitRead(hi,1));
    const int y = int(bitRead(lo,6)) - int(bitRead(hi,0));
    const uint8_t hats[3][3] = {{7,0,1},{6,8,2},{5,4,3}};
    report[2] = hats[y+1][x+1];
    report[3] = (data[0] & 63) << 2;
    report[4] = 252 - ((data[1] & 63) << 2);
    uint8_t rx = ((data[0] >> 6) << 3) | ((data[1] >> 6) << 1) | (data[2] >> 7);
    report[5] = rx << 3;
    report[6] = 248 - ((data[2] & 31) << 3);
    report[7] = 1 | (bitRead(lo,3) << 1); // Valid sample and physical HOME, without an OS shortcut
#if defined(UIAP_WII_TRIGGER_PROBE) || defined(UIAP_WII_TRIGGER_HID)
    const uint8_t leftTrigger = ((data[2] >> 5) & 3) << 3 | (data[3] >> 5);
    const uint8_t rightTrigger = data[3] & 31;
#ifdef UIAP_WII_TRIGGER_HID
    report[7] = (leftTrigger >> 1) | ((rightTrigger >> 1) << 4);
#else
    // Diagnostic depths use the reserved byte and the Hat padding.
    report[7] |= (leftTrigger << 2) | ((rightTrigger & 1) << 7);
    report[2] |= (rightTrigger >> 1) << 4;
#endif
#endif
  }
  uiapgamepad_set_report(report);
  delay(ready ? 10 : 250);
}
