#pragma once
#include <stdint.h>

// STOP must be clear; TIE alone selects a level interrupt with no pending flags.
// A timer edge can fall between programming and readback. Never accept zero.
static inline bool odCountdownArmed(const uint8_t control[2], const uint8_t timer[2],
                                    uint8_t mode, uint8_t ticks) {
    return !(control[0] & 0x20u) && (control[1] & 0x1fu) == 1u &&
           (timer[0] & 0x83u) == mode && timer[1] != 0 &&
           (timer[1] == ticks || timer[1] + 1u == ticks);
}

static inline bool odRestartExpired(uint32_t now, uint32_t requested) {
    return now - requested >= 5000u;
}

static inline bool odAllowInputHold(uint32_t now, uint32_t started) {
    return now - started < 5u * 60u * 1000u;
}

struct OdBatterySession {
    uint32_t owner = 0;
    uint32_t started = 0;

    bool expired(uint32_t word, uint32_t now) {
        if (word != owner) {
            owner = word;
            started = now;
        }
        // Twice the transfer watchdog; repeated commands cannot extend a session forever.
        return word != 0 && now - started >= 30u * 60u * 1000u;
    }
};
