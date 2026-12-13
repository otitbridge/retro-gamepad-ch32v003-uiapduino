// SPDX-License-Identifier: MIT
#pragma once
#include <stdint.h>

#ifdef UIAP_GAMECUBE_AXIS_TRIAL
static inline uint8_t gameCubeTrialAxis(int offset) {
    // Keep full travel while suppressing up to eight raw counts at center.
    const int deadzone = 8;
    const int limit = 64;
    int magnitude = offset < 0 ? -offset : offset;
    if (magnitude <= deadzone) return 128;
    if (magnitude > limit) magnitude = limit;
    const int span = limit - deadzone;
    const int scale = offset < 0 ? 128 : 127;
    const int step = ((magnitude - deadzone) * scale + span / 2) / span;
    return (uint8_t)(offset < 0 ? 128 - step : 128 + step);
}
#endif

#ifdef UIAP_GAMECUBE_ANALOG_TRIGGER_TRIAL
static inline uint8_t gameCubeTriggerDepth(uint8_t raw) {
    // Released readings were in the 32–47 bucket on the test controller.
    if (raw <= 47) return 0;
    return (uint8_t)(((raw - 47u) * 15u + 104u) / 208u);
}
#endif

static inline void gameCubePowerAReport(const uint8_t raw[8], uint8_t report[8]) {
    // PowerA layout: B/A/Y/X, L/R, then digital L/R triggers.
    report[0] = ((raw[0] & 0x01u) << 1) | ((raw[0] & 0x02u) << 1) |
                ((raw[0] & 0x04u) >> 2) | (raw[0] & 0x08u) |
                ((raw[1] & 0x10u) << 1) | (raw[1] & 0x40u) |
                ((raw[1] & 0x20u) << 2);
    report[1] = (raw[0] & 0x10u) ? 2 : 0;
    const int dx = !!(raw[1] & 2) - !!(raw[1] & 1);
    const int dy = !!(raw[1] & 4) - !!(raw[1] & 8);
    const uint8_t hats[3][3] = {{7, 0, 1}, {6, 8, 2}, {5, 4, 3}};
    report[2] = hats[dy + 1][dx + 1];
#ifdef UIAP_GAMECUBE_AXIS_TRIAL
    report[3] = gameCubeTrialAxis((int)raw[2] - 128);
    report[4] = gameCubeTrialAxis(128 - (int)raw[3]);
    report[5] = gameCubeTrialAxis((int)raw[4] - 128);
    report[6] = gameCubeTrialAxis(128 - (int)raw[5]);
#else
    report[3] = raw[2];
    report[4] = 255 - raw[3];
    report[5] = raw[4];
    report[6] = 255 - raw[5];
#endif
#if defined(UIAP_GAMECUBE_ANALOG_TRIGGER_TRIAL)
    report[0] &= 0x3fu;
    const uint8_t left = (raw[1] & 0x40u) ? 15 : gameCubeTriggerDepth(raw[6]);
    const uint8_t right = (raw[1] & 0x20u) ? 15 : gameCubeTriggerDepth(raw[7]);
    report[7] = left | (right << 4);
#elif defined(UIAP_GAMECUBE_TRIGGER_TRIAL)
    report[7] = (raw[6] >> 4) | (raw[7] & 0xf0u);
#else
    report[7] = 0;
#endif
}
