#include "od_battery_guard.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>

int main() {
    uint8_t ctrl[] = {0, 1};
    uint8_t timer[] = {0x83, 60};
    assert(odCountdownArmed(ctrl, timer, 0x83, 60));
    timer[1] = 59;
    assert(odCountdownArmed(ctrl, timer, 0x83, 60));
    assert(!odCountdownArmed(ctrl, timer, 0x82, 60));
    timer[0] = 0x82;
    timer[1] = 120;
    assert(odCountdownArmed(ctrl, timer, 0x82, 120));
    ctrl[0] = 0x20;
    assert(!odCountdownArmed(ctrl, timer, 0x82, 120));
    ctrl[0] = 0;
    ctrl[1] = 5;
    assert(!odCountdownArmed(ctrl, timer, 0x82, 120));
    ctrl[1] = 1;
    timer[1] = 0;
    assert(!odCountdownArmed(ctrl, timer, 0x82, 1));

    const uint32_t start = UINT32_MAX - 100u;
    assert(!odRestartExpired(start + 4999u, start));
    assert(odRestartExpired(start + 5000u, start));
    assert(odAllowInputHold(start + 299999u, start));
    assert(!odAllowInputHold(start + 300000u, start));
    OdBatterySession session;
    assert(!session.expired(1, start));
    assert(!session.expired(1, start + 1799999u));
    assert(session.expired(1, start + 1800000u));
    assert(!session.expired(2, start + 1800001u));
    assert(!session.expired(0, start + 4000000u));
}
