#include "game/modes/manager.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
namespace {
struct GlobalSingletonB8 {
    std::uint8_t Pad0[0xb8];
    struct Sub {
        std::uint8_t Pad0[0x2c8];
        std::uint8_t Flag_2c8;
    }* Sub_b8;
};
static_assert(offsetof(GlobalSingletonB8, Sub_b8) == 0xb8);

struct GateOwner {
    std::uint8_t Pad0[0x1e0];
    engine::calculation::ByteCalculation Sub_1e0;
    std::uint8_t PadAfterCalculation[0x2f0 - 0x1e0 - sizeof(engine::calculation::ByteCalculation)];
    std::uint8_t Flag_2f0;
};
static_assert(offsetof(GateOwner, Sub_1e0) == 0x1e0);
static_assert(offsetof(GateOwner, Flag_2f0) == 0x2f0);

bool Singleton_Gate_Check(void* self) {
    auto* owner = static_cast<GateOwner*>(self);
    void* global = engine::modes::Manager_Field<void,0x0>();
    auto* singleton = static_cast<GlobalSingletonB8*>(leaf::Find_Next_Mode_Object_PE(global));
    if (singleton != nullptr && singleton->Sub_b8 != nullptr &&
        singleton->Sub_b8->Flag_2c8 == 1) {
        return false;
    }
    if (!static_cast<bool>(leaf::Is_Unblocked_Tactical_Owner_NA(global))) {
        return true;
    }
    if (!static_cast<bool>(engine::calculation::And_Values(&owner->Sub_1e0))) {
        return false;
    }
    return owner->Flag_2f0 != 0;
}
REIMPL_REPLACE(0x140527620, Singleton_Gate_Check);


}
namespace leaf { bool Singleton_Gate_Check_Entry(void* self) { return ::Singleton_Gate_Check(self); } }  // 0x140527620
