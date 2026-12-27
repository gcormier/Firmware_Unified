#pragma once
#include <stdint.h>

// Track the entire handle/epoch word. Allow more than the maximum 32 s
// supervision timeout and rate-limit retries even when sleep is vetoed.
struct OdDropDeadline {
    enum Action { Wait, Retry, Expired };
    uint32_t instance = 0;
    uint32_t started = 0;
    uint32_t lastTry = 0;

    Action poll(uint32_t word, uint32_t now) {
        if (word != instance) {
            instance = word;
            started = lastTry = now;
            return Retry;
        }
        if (now - lastTry < 1000u) return Wait;
        lastTry = now;
        return now - started >= 45000u ? Expired : Retry;
    }
};
