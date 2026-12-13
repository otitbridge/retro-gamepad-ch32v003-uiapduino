// SPDX-License-Identifier: MIT
#if defined(UIAP_UPDATE_CRC32) && defined(UIAP_N64_GAMEPAD)
#include <Arduino.h>
#include "joybus.h"
#include "gamepad_update.h"

namespace {
bool startupChordHeld() {
    delay(80); // Let the Joybus controller initialize at power-on.
    const uint32_t start = millis();
    uint32_t first = 0, last = 0;
    while (millis() - start < 1500) {
        const uint32_t now = millis();
#ifdef UIAP_GAMECUBE_GAMEPAD
        uint8_t raw[8];
        const bool valid = joybusPollGameCube(raw) == JoybusOk &&
                           !(raw[0] & 0xc0u) && (raw[1] & 0x80u);
        const bool held = valid && (raw[0] & 0x1fu) == 0x13u &&
                          (raw[1] & 0x7fu) == 0;
#else
        uint8_t raw[4];
        const bool valid = joybusPoll(raw) == JoybusOk;
        const bool held = valid && raw[0] == 0xd0 && !(raw[1] & 0x3fu);
#endif
        if (valid) {
            // Require A, B and START alone; ignore analog axes and status bits.
            if (!held) return false;
            if (!first || now - last > 32) first = now;
            last = now;
            if (now - first >= 1000) return true;
        } else if (!first && now - start >= 250) {
            return false;
        }
        delay(4);
    }
    return false;
}

}

void joybusCheckUsbUpdate() {
    if (startupChordHeld()) GamepadUpdater::enterIfInstalled();
}
#endif
