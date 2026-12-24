#include "game/render/display_enumeration.hpp"
// Leaf group gd: small field accessors, a reference-count style increment, a
// pointer table lookup and one forwarder. Original names are unknown for every
// routine; the names describe what each one does.

#include "core/hook.hpp"
#include "game/leaf/leaf_gd/leaf_api_gd.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf_gd {
namespace {

// Object field used by 0x140022b00.
struct Field_08_Owner {
    std::uint8_t Pad_0[8];
    void* Field_08;
};
static_assert(offsetof(Field_08_Owner, Field_08) == 0x08);

// ---- 0x140022b00 ----------------------------------------------------------
// Original name unknown. Returns the pointer at +8 when it is set. Otherwise
// returns the address of the global at 0x1407ff808 (the address itself, not its
// contents; the original uses lea and cmovne).
void* Get_Field_08_Or_Default_1407ff808(void* self) {
    auto* object = static_cast<Field_08_Owner*>(self);
    if (object->Field_08 != nullptr) {
        return object->Field_08;
    }
    return reimpl::at<void>(0x1407ff808);
}

// ---- 0x14013f280 ----------------------------------------------------------
// Original name unknown. Reads the dword at +0x42c of the object that the global
// accessor 0x1401771c0 (tiny::Global_Address<0x140a6d5c0>) returns. Returns 0 when
// that pointer is null. The sibling 0x14013f2b0 reads +0x428 of the same object
// (leaf::Get_Graphics_Vendor_Id).
std::uint32_t Get_Dword_42C_Of_Global_Object() {
    auto* object = static_cast<std::uint8_t*>(engine::graphics::Device_Info_Field<void,0x130>());
    if (object == nullptr) {
        return 0;
    }
    return *reinterpret_cast<std::uint32_t*>(object + 0x42c);
}

// ---- 0x1401b1580 ----------------------------------------------------------
// Original name unknown. Returns the C string of the game std::string at +0x48
// (size at +0x58, capacity at +0x60): the inline buffer when capacity < 16, else
// the heap pointer. The sibling 0x14019f3f0 is the same getter at +0x10.
const char* Get_Game_String_C_Str_48(void* self) {
    return reinterpret_cast<statics::GameString*>(static_cast<std::uint8_t*>(self) + 0x48)->c_str();
}

// ---- 0x1401b5290 ----------------------------------------------------------
// Original name unknown. Increments the dword at +8 and returns the new value.
// The same code as RefCountClass::AddRef (0x1401f92b0), which uses this layout.
std::uint32_t Increment_Dword_At_8(void* self) {
    auto* counter = reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(self) + 8);
    *counter = *counter + 1;
    return *counter;
}

// ---- 0x140135f90 ----------------------------------------------------------
// The instructions are identical to 0x140135b10, which is leaf::Get_Terrain_
// Palette_Vector (leaf_bm). The routine is forwarded to that implementation.
void Get_Terrain_Palette_Vector_Copy(void* self, std::int32_t x, std::int32_t y, void* out) {
    leaf::Get_Terrain_Palette_Vector(self, x, y, out);
}

}  // namespace
}  // namespace leaf_gd

namespace leaf {

// ---- 0x1401984a0 ----------------------------------------------------------
// Original name unknown. Returns entry `index` (sign-extended int32) of the table
// of 64-bit pointers at 0x140a70560. The sibling 0x1400a6de0 reads 0x140a11458.
// Exported for leaf_ct (rendering_ct.cpp calls 0x1401984a0).


}  // namespace leaf

REIMPL_REPLACE(0x140022b00, leaf_gd::Get_Field_08_Or_Default_1407ff808);
REIMPL_REPLACE(0x14013f280, leaf_gd::Get_Dword_42C_Of_Global_Object);
REIMPL_REPLACE(0x1401b1580, leaf_gd::Get_Game_String_C_Str_48);
REIMPL_REPLACE(0x1401b5290, leaf_gd::Increment_Dword_At_8);
REIMPL_REPLACE(0x140135f90, leaf_gd::Get_Terrain_Palette_Vector_Copy);
