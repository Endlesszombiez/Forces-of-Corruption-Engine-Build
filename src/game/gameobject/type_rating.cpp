#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/modes/manager.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
namespace {
struct Scale_Record { std::uint8_t Pad[0x67]; std::uint8_t Enabled; };
static_assert(offsetof(Scale_Record, Enabled) == 0x67);
struct Scaled_Type {
    std::uint8_t Pad[0x958]; void** Primary; std::int32_t Primary_Count;
    std::uint8_t Pad964[0x14]; void** Secondary; std::int32_t Secondary_Count;
    std::uint8_t Pad984[0x46c]; float Value;
    std::uint8_t Paddf4[0x1050]; std::int32_t Numerator;
};
static_assert(offsetof(Scaled_Type, Primary) == 0x958);
static_assert(offsetof(Scaled_Type, Primary_Count) == 0x960);
static_assert(offsetof(Scaled_Type, Secondary) == 0x978);
static_assert(offsetof(Scaled_Type, Secondary_Count) == 0x980);
static_assert(offsetof(Scaled_Type, Value) == 0xdf0);
static_assert(offsetof(Scaled_Type, Numerator) == 0x1e44);
}
namespace leaf {
float Get_Type_Scaled_Value_MC(void* self) {
    auto* type = static_cast<Scaled_Type*>(self);
    auto* mode = game::Active_Game_Mode();
    std::int32_t kind = mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    if (!kind) return type->Value;
    std::int32_t count = type->Primary_Count;
    void** records = type->Primary;
    if (count <= 0) { count = type->Secondary_Count; if (count <= 0) return type->Value; records = type->Secondary; }
    if (!static_cast<Scale_Record*>(records[1])->Enabled) return type->Value;
    float ratio = static_cast<float>(type->Numerator) / static_cast<float>(count);
    // COMISS/JA and MINSS select the second operand for NaN/equality.
    float factor = 0.0f;
    if (!(0.0f > ratio)) factor = 1.0f < ratio ? 1.0f : ratio; // 1.0 at 0x1407ffaf8
    return factor * type->Value;
}
REIMPL_REPLACE(0x140370e60, leaf::Get_Type_Scaled_Value_MC);
}
