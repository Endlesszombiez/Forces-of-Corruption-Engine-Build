#include "game/behaviors/simple_g/surface_fx_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"

SurfaceFXBehaviorClass::SurfaceFXBehaviorClass() {
    // Factory order: the triple at +0x40 and the flag at +0x58 are zeroed.
    Unknown40 = nullptr;
    Unknown48 = nullptr;
    Unknown50 = nullptr;
    Unknown58 = false;
}

void* SurfaceFXBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140645010, SurfaceFXBehaviorClass, Get_Behavior_Interface);

const char* SurfaceFXBehaviorClass::Get_Name() {
    return "SurfaceFXBehaviorClass";
}
REIMPL_METHOD(0x140645000, SurfaceFXBehaviorClass, Get_Name);

// 0x140645270. Destroys each non-null element of the array between +0x40
// (begin) and +0x48 (end). Elements are 0x30-byte objects: 0x1405efe00 runs
// first, then 0x1405ee110, then the sized delete 0x140769c94 (size 0x30). None
// of the three is recovered. Both bounds are re-read on every step, as the
// original does. Afterwards the range is emptied (end = begin) and the flag at
// +0x58 is cleared, also when the range was already empty.
void SurfaceFXBehaviorClass::Unknown_Slot_15() {
    auto count_now = [this]() -> std::ptrdiff_t {
        return (static_cast<std::uint8_t*>(Unknown48) - static_cast<std::uint8_t*>(Unknown40)) >> 3;
    };
    if (count_now() != 0) {
        std::ptrdiff_t index = 0;
        do {
            auto** elements = static_cast<void**>(Unknown40);
            if (elements[index] != nullptr) {
                leaf::Release_Handle_29(elements[index]);
                elements = static_cast<void**>(Unknown40);
                void* element = elements[index];
                if (element != nullptr) {
                    leaf::Clear_Surface_Reference_Pair_OQ(element);
                    reimpl::call<void>(0x140769c94, element, std::uint64_t{0x30});
                }
            }
            ++index;
        } while (index < count_now());
    }
    Unknown58 = false;
    Unknown48 = Unknown40;
}
REIMPL_METHOD(0x140645270, SurfaceFXBehaviorClass, Unknown_Slot_15);

namespace behaviors {
BehaviorClass* Create_SurfaceFX_Behavior() {
    return new SurfaceFXBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140644f40, behaviors::Create_SurfaceFX_Behavior);
