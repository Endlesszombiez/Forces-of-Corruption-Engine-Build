#include "game/ai/player_restore.hpp"
#include <cassert>
#include <thread>

int main() {
    using engine::ai::Player_Restore;
    Player_Restore outer,inner;
    int plan=0,unknown=0,shared=0,first=0,second=0,unit=0;
    assert(!Player_Restore::Reserve_Evaluator(&first));
    {
        Player_Restore::Scope capture(outer);
        Player_Restore::Loading_System(&first);
        Player_Restore::Loading_System(&second);
        Player_Restore::Borrow_Global(&shared);
        Player_Restore::Loading_Plan(&plan);
        assert(!outer.Drained());
        auto** slot=Player_Restore::Reserve_Evaluator(&first);
        // Reentry and growth must preserve the pending factory result.
        for (unsigned i=0;i<5000;++i) Player_Restore::Reserve_Evaluator(&first);
        *slot=&unit;
        {
            Player_Restore::Scope nested(inner);
            assert(!Player_Restore::Pending(&first));
            assert(!Player_Restore::Retire_Plan(&plan));
            assert(!Player_Restore::Borrowed(&shared));
            Player_Restore::Loading_System(&second);
            assert(Player_Restore::Retire_System(&second,[](void*){assert(false);}));
            assert(inner.Drained());
        }
        std::thread other([&] {
            assert(!Player_Restore::Pending(&first));
            assert(!Player_Restore::Retire_Plan(&plan));
        });
        other.join();
        assert(Player_Restore::Pending(&second));
        assert(!Player_Restore::Retire_Plan(&unknown));
        assert(Player_Restore::Retire_Plan(&plan));
        assert(!Player_Restore::Retire_Plan(&plan));
    }
    assert(!Player_Restore::Pending(&first));
    {
        Player_Restore::Scope discard(outer);
        int calls=0;
        auto destroy=[&](void* p) {
            assert(p==&unit && !Player_Restore::Pending(&first));
            assert(Player_Restore::Borrowed(&shared) && !Player_Restore::Borrowed(p));
            assert(!Player_Restore::Retire_System(&first,[](void*){assert(false);}));
            ++calls;
        };
        assert(Player_Restore::Retire_System(&first,destroy));
        assert(!Player_Restore::Retire_System(&first,destroy));
        assert(Player_Restore::Retire_System(&second,destroy));
        assert(calls==1 && outer.Drained());
    }
    assert(!Player_Restore::Borrowed(&shared));
    // Dropping successful-load bookkeeping leaves live objects alone.
    {
        Player_Restore normal;
        Player_Restore::Scope capture(normal);
        *Player_Restore::Reserve_Evaluator(&first)=&unit;
        Player_Restore::Loading_Plan(&plan);
    }
    assert(!Player_Restore::Pending(&first));
    assert(!Player_Restore::Retire_Plan(&plan));
}
