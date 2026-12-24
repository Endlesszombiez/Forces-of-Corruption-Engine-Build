#include "game/lua/script/debugger_state.hpp"
#include "game/modes/manager.hpp"
#include "game/application/build_version.hpp"
#include "game/render/light_context.hpp"
#include "game/render/render_statistics.hpp"
// Leaf group im: ready-retry recoveries (see src/game/leaf/READY_ROUND.txt).

#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/net/bit_stream.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"

namespace {

// 0x14013d460: 48-byte entries whose first field is a float.
struct Float_Entry_48 {
    float Value_00;
    std::uint8_t Pad_04[0x2c];
};
static_assert(sizeof(Float_Entry_48) == 0x30);

// Object constructed by 0x140207a80: a vtable (DynamicVectorClass<ConnectionClass*>
// RTTI) with an element array at +8, a count and capacity word at +0x10/+0x18,
// and further fields that the constructor zeroes.
struct Connection_Vector_Object {
    void* VTable_00;
    void* Vector_08;
    std::uint64_t Count_10;
    std::uint64_t Capacity_18;
    std::uint64_t Field_20;
    std::uint8_t Flag_28;
    std::uint8_t Pad_29[7];
    std::uint64_t Field_30;
    std::uint16_t Word_38;
};
static_assert(offsetof(Connection_Vector_Object, Vector_08) == 0x8);
static_assert(offsetof(Connection_Vector_Object, Count_10) == 0x10);
static_assert(offsetof(Connection_Vector_Object, Capacity_18) == 0x18);
static_assert(offsetof(Connection_Vector_Object, Field_20) == 0x20);
static_assert(offsetof(Connection_Vector_Object, Flag_28) == 0x28);
static_assert(offsetof(Connection_Vector_Object, Field_30) == 0x30);
static_assert(offsetof(Connection_Vector_Object, Word_38) == 0x38);

// Object constructed by 0x1401ba900 (alLightContext RTTI): vtable and a dword.
struct Light_Context_Header {
    void* VTable_00;
    std::int32_t Dword_08;
};
static_assert(offsetof(Light_Context_Header, Dword_08) == 0x8);

// alD3dTexture base (0x78 bytes, see leaf_q.cpp) with the derived fields the two
// texture constructors write: a second vtable at +0x10, a qword at +0x78 and a
// byte at +0x80 (only the 2D texture clears it).
struct D3d_Texture_Derived {
    void* VTable_00;
    std::uint8_t Base_08[8];
    void* VTable_10;
    std::uint8_t Base_18[0x60];
    std::uint64_t Field_78;
    std::uint8_t Flag_80;
};
static_assert(offsetof(D3d_Texture_Derived, VTable_10) == 0x10);
static_assert(offsetof(D3d_Texture_Derived, Field_78) == 0x78);
static_assert(offsetof(D3d_Texture_Derived, Flag_80) == 0x80);

// 0x140048cb0. std::string::c_str: the heap pointer when the capacity is 16 or
// more, else the address of the inline buffer at +0.
const char* String_C_Str(const game_stl::String* text) { return text->c_str(); }
REIMPL_REPLACE(0x140048cb0, String_C_Str);

// Original name unknown. Stores four code addresses into the 8-byte globals at
// 0x140b155f8, 0x140b15600, 0x140b15608 and 0x140b15610 (0x140084f80 is a
// label inside the function body and is stored as it is).
// Source-owned registration: game/ui/game_callbacks.cpp.

// Original name unknown. Stores three code addresses into the 8-byte globals at
// 0x140b15648, 0x140b15650 and 0x140b15488.
// Source-owned registration: game/ui/game_callbacks.cpp.

// Original name unknown. Stores four code addresses into the 8-byte globals at
// 0x140b15618, 0x140b15620, 0x140b15628 and 0x140b15630 (0x1400a98c0 is a label
// inside the function body).
// Source-owned registration: game/ui/game_callbacks.cpp.

// Original name unknown. Stores three code addresses into the 8-byte globals at
// 0x140b311d8, 0x140b311e0 and 0x140b311e8.
// Source-owned registration: game/ui/game_callbacks.cpp.

// 0x14013d460. Original name unknown. Adds the int argument, as a float, to the
// first float of the 48-byte entry at index [0x140a6e740] of the table at
// 0x140a6e750, then tail-jumps to Store_Vertex_Stream24_Lock(count, first),
// which supplies the return value.


// 0x14021d780. Original name unknown. Runs Init_Version_String_Globals, then
// returns the dword that the pointer stored at 0x140a7e0e8 points to.
std::uint32_t Read_Version_Dword_After_Init() {
    return engine::build::Current().Build();
}
REIMPL_REPLACE(0x14021d780, Read_Version_Dword_After_Init);

// 0x14022fc30. Original name unknown. Copies twelve qwords of the object to the
// slot above each one: +0x10 to +0x18, +0x28 to +0x30, +0x40 to +0x48,
// +0x58 to +0x60, +0x90 to +0x98 and +0xb0 to +0xb8.
struct Snapshot_Object {
    std::uint8_t Pad_00[0x10];
    std::uint64_t Value_10;
    std::uint64_t Copy_18;
    std::uint8_t Pad_20[0x8];
    std::uint64_t Value_28;
    std::uint64_t Copy_30;
    std::uint8_t Pad_38[0x8];
    std::uint64_t Value_40;
    std::uint64_t Copy_48;
    std::uint8_t Pad_50[0x8];
    std::uint64_t Value_58;
    std::uint64_t Copy_60;
    std::uint8_t Pad_68[0x28];
    std::uint64_t Value_90;
    std::uint64_t Copy_98;
    std::uint8_t Pad_a0[0x10];
    std::uint64_t Value_b0;
    std::uint64_t Copy_b8;
};
static_assert(offsetof(Snapshot_Object, Value_10) == 0x10);
static_assert(offsetof(Snapshot_Object, Copy_18) == 0x18);
static_assert(offsetof(Snapshot_Object, Value_28) == 0x28);
static_assert(offsetof(Snapshot_Object, Copy_30) == 0x30);
static_assert(offsetof(Snapshot_Object, Value_40) == 0x40);
static_assert(offsetof(Snapshot_Object, Copy_48) == 0x48);
static_assert(offsetof(Snapshot_Object, Value_58) == 0x58);
static_assert(offsetof(Snapshot_Object, Copy_60) == 0x60);
static_assert(offsetof(Snapshot_Object, Value_90) == 0x90);
static_assert(offsetof(Snapshot_Object, Copy_98) == 0x98);
static_assert(offsetof(Snapshot_Object, Value_b0) == 0xb0);
static_assert(offsetof(Snapshot_Object, Copy_b8) == 0xb8);

void Copy_Snapshot_Fields(void* self) {
    auto* object = static_cast<Snapshot_Object*>(self);
    object->Copy_18 = object->Value_10;
    object->Copy_30 = object->Value_28;
    object->Copy_48 = object->Value_40;
    object->Copy_60 = object->Value_58;
    object->Copy_98 = object->Value_90;
    object->Copy_b8 = object->Value_b0;
}

// 0x140251720. Original name unknown. While the byte at 0x140b09e71 is not 1, the
// dword at 0x140b09e74 is clamped to 1 (the cmovne always leaves 1 in eax) and
// written back.
void Clamp_Dword_To_One_Unless_Flag_Set() {
    if (*engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>() == 1) return;
    std::int32_t value = *engine::lua::Debugger_Field<std::int32_t,0x140b09e74>();
    if (value != 1) value = 1;
    *engine::lua::Debugger_Field<std::int32_t,0x140b09e74>() = value;
}
REIMPL_REPLACE(0x140251720, Clamp_Dword_To_One_Unless_Flag_Set);

// 0x140207a80. Constructor of a DynamicVectorClass<ConnectionClass*> (RTTI name in
// the vtable 0x140851fe0): sets the vtable and zeroes the remaining fields.
// Entry implemented by game/net/connection_manager.cpp.


// 0x1401ba900. Constructor of alLightContext (RTTI): sets the vtable, zeroes the
// dword at +8, then Assign_Light_Context_CT(this, source) copies the source
// context. Returns the object.
void* Construct_Light_Context_From_Source(void* self, const void* source) {return engine::graphics::Construct_Light_Context_Copy(self,source);}

// 0x14018d040. Constructor of alD3dTexture2D (RTTI): the alD3dTexture base body,
// then +0x78 is zeroed, the vtables at +0 and +0x10 are set, and the byte at
// +0x80 is cleared. Returns the object.

// 0x140198de0. Constructor of alD3dTextureCube (RTTI): the alD3dTexture base body,
// then +0x78 is zeroed and the vtables at +0 and +0x10 are set. Returns the object.

// 0x14025e930. Original name unknown. Calls 0x140178490 with pointers to two
// zeroed dwords (first in rcx, second in rdx) and a null third pointer, and
// returns the second dword.
std::int32_t Read_Second_Of_Zeroed_Pair() {
    std::uint32_t first = 0;
    std::uint32_t second = 0;
    leaf::Get_Render_Dimensions_LL(&first, &second, nullptr);
    return static_cast<std::int32_t>(second);
}

// 0x14025e960. Original name unknown. The same call as 0x14025e930 with the
// locals swapped between rcx and rdx; returns the dword passed in rcx.
std::int32_t Read_First_Of_Zeroed_Pair() {
    std::uint32_t first = 0;
    std::uint32_t second = 0;
    leaf::Get_Render_Dimensions_LL(&first, &second, nullptr);
    return static_cast<std::int32_t>(first);
}

// 0x1402164d0. Original name unknown. Opens the named file with the CRT (_fsopen
// with mode "r" and the default share flag, 0x140780080) and closes it again;
// returns true when the open succeeded.
bool Can_Open_File_For_Read(const char* name) {
    void* file = reimpl::call<void*>(0x14078013c, name, reimpl::at<const char>(0x140816dac));
    if (file == nullptr) return false;
    reimpl::call<std::int32_t>(0x14077ff48, file);
    return true;
}
REIMPL_REPLACE(0x1402164d0, Can_Open_File_For_Read);

}  // namespace

// Entry points that other leaf groups call directly by address (reimpl::call).
namespace leaf {



void Copy_Snapshot_Fields(void* self) { ::Copy_Snapshot_Fields(self); }
REIMPL_REPLACE(0x14022fc30, leaf::Copy_Snapshot_Fields);


std::int32_t Read_Second_Of_Zeroed_Pair() { return ::Read_Second_Of_Zeroed_Pair(); }
REIMPL_REPLACE(0x14025e930, leaf::Read_Second_Of_Zeroed_Pair);

std::int32_t Read_First_Of_Zeroed_Pair() { return ::Read_First_Of_Zeroed_Pair(); }
REIMPL_REPLACE(0x14025e960, leaf::Read_First_Of_Zeroed_Pair);

}  // namespace leaf
