#include "od_drop_deadline.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>

int main() {
    OdDropDeadline drop;
    const uint32_t start = UINT32_MAX - 100u;
    assert(drop.poll(1, start) == OdDropDeadline::Retry);
    assert(drop.poll(1, start + 999u) == OdDropDeadline::Wait);
    assert(drop.poll(1, start + 44000u) == OdDropDeadline::Retry);
    assert(drop.poll(1, start + 45000u) == OdDropDeadline::Expired);
    assert(drop.poll(1, start + 45001u) == OdDropDeadline::Wait);
    assert(drop.poll(2, start + 45002u) == OdDropDeadline::Retry);
    drop = {};
    assert(drop.poll(2, start + 95000u) == OdDropDeadline::Retry);
}
