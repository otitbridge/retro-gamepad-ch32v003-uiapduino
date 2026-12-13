// SPDX-License-Identifier: MIT
#ifdef UIAP_N64_GAMEPAD
#include <ch32fun.h>
#include "rv003usb.h"
#include "uiapusb.h"
#include "joybus.h"
#ifdef UIAP_GAMECUBE_GAMEPAD
#include "gamecube_powera.h"
#else
#include "n64_powera.h"
#endif

#if !defined(UIAP_POWERA_INPUT) || FUNCONF_SYSTEM_CORE_CLOCK != 48000000
#error The N64 gamepad requires the 48 MHz PowerA-compatible core.
#endif

#ifdef UIAP_GAMECUBE_DIAGNOSTIC
static uint8_t pre_usb_status;

static uint8_t gameCubeStatus(uint8_t raw[8]) {
    const uint8_t status = joybusPollGameCube(raw);
    if (status) return status;
    if (raw[0] & 0xc0u) return 11;
    if (!(raw[1] & 0x80u)) return 12;
    return JoybusOk;
}

void gameCubeCheckBeforeUsb(void) {
    uint8_t raw[8];
    for (unsigned attempt = 0; attempt < 4; ++attempt)
        if ((pre_usb_status = gameCubeStatus(raw)) == JoybusOk) break;
}
#endif

void n64PublishNeutral(void) {
    const uint8_t neutral[8] = {0, 0, 8, 128, 128, 128, 128, 0};
    uiapgamepad_set_report(neutral);
}

void n64GamepadPoll(void) {
    enum { us = 48, period = 4000 * us, fallback = 6000 * us };
    static uint32_t last_poll;
#ifndef UIAP_GAMECUBE_DIAGNOSTIC
    static uint32_t last_good;
    static int have_input;
#endif
    const volatile struct rv003usb_internal *usb = &rv003usb_internal_data;
    uint32_t frame = usb->last_se0_cyccount;
    uint32_t now = SysTick->CNT;
    uint32_t elapsed = now - last_poll;
    if (elapsed < period) return;
    // Wait for a quiet part of a recent keepalive frame even if EP1 sends NAK.
    // A bounded fallback keeps reading if keepalives stop.
    uint32_t phase = now - frame;
    if (elapsed < fallback && (!frame || phase < 250 * us || phase > 350 * us)) return;
    last_poll = now;

#ifdef UIAP_GAMECUBE_DIAGNOSTIC
    uint8_t raw[8] = {0};
    const uint8_t status = gameCubeStatus(raw);
    uint8_t report[8] = {0, 0, 8, pre_usb_status, status, raw[0], raw[1], 0};
    uiapgamepad_set_report(report);
    return;
#elif defined(UIAP_GAMECUBE_GAMEPAD)
    uint8_t raw[8];
    const int valid = joybusPollGameCube(raw) == JoybusOk &&
                      !(raw[0] & 0xc0u) && (raw[1] & 0x80u);
#else
    uint8_t raw[4];
    const int valid = joybusPoll(raw) == JoybusOk;
#endif
#ifndef UIAP_GAMECUBE_DIAGNOSTIC
    if (valid) {
        uint8_t report[8];
#ifdef UIAP_GAMECUBE_GAMEPAD
        gameCubePowerAReport(raw, report);
#else
        n64PowerAReport(raw, report);
#endif
        uiapgamepad_set_report(report);
        last_good = now;
        have_input = 1;
    } else if (have_input && now - last_good >= 32 * 1000 * us) {
        n64PublishNeutral();
        have_input = 0;
    }
#endif
}
#endif
