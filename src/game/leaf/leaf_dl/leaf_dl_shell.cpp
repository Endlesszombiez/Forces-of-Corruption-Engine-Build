#include "game/ui/command_bar_runtime.hpp"
// ShellComponentClass virtual methods (original names unknown except the
// class). Layouts are in leaf_dl.hpp.
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_dl/leaf_dl.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"

namespace leaf_dl {

namespace {

// Vtable slot 15 of ShellComponentClass: (this, flag).
using Slot15Fn = void (*)(void* self, std::uint8_t flag);
// Vtable slot 25 of ShellComponentClass: (this, rdx, r8), both pointers.
using Slot25Fn = void (*)(void* self, void* rdx, void* r8);

}  // namespace

// Slot 16. Replaces bit 2 of the flags at +0xc0 with (flag << 2). When the
// flag is exactly 1 the method tail-jumps to the object's slot 15 with the
// same flag.
void ShellComponentClass_Set_Flag_C0_Bit2(ShellComponentClass* self, std::uint8_t flag) {
    self->Flags_0c0 = static_cast<std::uint8_t>((self->Flags_0c0 & 0xfb) | static_cast<std::uint8_t>(flag << 2));
    if (flag == 1) {
        Virtual_Slot<Slot15Fn>(self, 15)(self, flag);
    }
}
REIMPL_REPLACE(0x14034b8b0, leaf_dl::ShellComponentClass_Set_Flag_C0_Bit2);
extern "C" void* Owned_Component_Method_14034b8b0() noexcept { return reinterpret_cast<void*>(&leaf_dl::ShellComponentClass_Set_Flag_C0_Bit2); }

// Slot 36. Replaces bit 4 of the flags at +0xc0 with (flag << 4). When the
// flag is zero it also stores the float (xmm3, 4th argument) at +0xac and the
// dword (5th stack argument) at +0xb4. The second argument (rdx) is unused.
void ShellComponentClass_Set_Flag_C0_Bit4(ShellComponentClass* self, std::uintptr_t, std::uint8_t flag,
                                          float value, std::uint32_t dword_5) {
    self->Flags_0c0 = static_cast<std::uint8_t>((self->Flags_0c0 & 0xef) | static_cast<std::uint8_t>(flag << 4));
    if (flag == 0) {
        self->Float_0ac = value;
        self->Dword_0b4 = static_cast<std::int32_t>(dword_5);
    }
}
REIMPL_REPLACE(0x14034bc30, leaf_dl::ShellComponentClass_Set_Flag_C0_Bit4);
extern "C" void* Owned_Component_Method_14034bc30() noexcept { return reinterpret_cast<void*>(&leaf_dl::ShellComponentClass_Set_Flag_C0_Bit4); }

// Slot 15. Stores the flag at +0xd0 and updates the object at +0xc8 when the
// object exists and the flag changes: Set_Flag_Pair(object, flag), then
// Set_Flag_Bit7(object, flag ^ 1), then bit 1 of +0xc0 becomes (flag * 2).
void ShellComponentClass_Set_Flag_D0(ShellComponentClass* self, std::uint8_t flag) {
    if (self->Object_0c8 == nullptr || self->Flag_0d0 == flag) return;
    self->Flag_0d0 = flag;
    leaf::Set_Flag_Pair(self->Object_0c8, flag);
    leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(self->Object_0c8), static_cast<std::uint8_t>(flag ^ 1));
    self->Flags_0c0 = static_cast<std::uint8_t>(self->Flags_0c0 & 0xfd);
    self->Flags_0c0 = static_cast<std::uint8_t>(self->Flags_0c0 | static_cast<std::uint8_t>(flag * 2));
}
REIMPL_REPLACE(0x14034cdb0, leaf_dl::ShellComponentClass_Set_Flag_D0);
extern "C" void* Owned_Component_Method_14034cdb0() noexcept { return reinterpret_cast<void*>(&leaf_dl::ShellComponentClass_Set_Flag_D0); }

// Slot 12. Does nothing without the object at +0xc8. Otherwise calls
// 0x140265280 (object, xmm1 as the float argument, r8b = 0), then, unless the
// owner's byte at +0x3e3 has bit 6 set (or there is no owner), calls the
// object's slot 25 with the two address constants 0x140b28f7c and
// 0x140b28f88 (the tail jump of the original).
void ShellComponentClass_Refresh_Object(ShellComponentClass* self, float value) {
    void* object = self->Object_0c8;
    if (object == nullptr) return;
    leaf::Update_Model_Animations_RS(object, value, std::uint8_t{0});
    const ComponentOwner* owner = self->Owner_080;
    if (owner != nullptr && (owner->Flags_3e3 & 0x40) != 0) return;
    Virtual_Slot<Slot25Fn>(self, 25)(self, engine::ui::Command_Bar_Field<float,0x101c>(), engine::ui::Command_Bar_Field<float,0x1028>());
}
REIMPL_REPLACE(0x14034fd20, leaf_dl::ShellComponentClass_Refresh_Object);
extern "C" void* Owned_Component_Method_14034fd20() noexcept { return reinterpret_cast<void*>(&leaf_dl::ShellComponentClass_Refresh_Object); }

// Slot 96. Sets the dword at +0xc4 of the model that game::Get_Hierarchy_Model
// (0x1402648b0) returns for the object at +0xc8. Does nothing without the
// object. The original does not check the result, so a null result faults
// there as well.
void ShellComponentClass_Set_Child_Dword_C4(ShellComponentClass* self, std::uint32_t value) {
    void* object = self->Object_0c8;
    if (object == nullptr) return;
    auto* child = static_cast<ChildWithC4*>(game::Get_Hierarchy_Model(object));
    child->Dword_c4 = value;
}
REIMPL_REPLACE(0x140350e90, leaf_dl::ShellComponentClass_Set_Child_Dword_C4);
extern "C" void* Owned_Component_Method_140350e90() noexcept { return reinterpret_cast<void*>(&leaf_dl::ShellComponentClass_Set_Child_Dword_C4); }

}  // namespace leaf_dl
