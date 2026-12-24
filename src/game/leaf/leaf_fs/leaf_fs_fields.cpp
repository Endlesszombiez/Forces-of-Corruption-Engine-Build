#include "game/render/terrain_frame.hpp"
#include "game/render/display_enumeration.hpp"
// Leaf group fs: field accessors, a small counter, a table lookup and a flag
// read. Original names are unknown for every routine; the names describe what
// each one does. Each struct declares only the fields the routine touches, at
// the offsets the original uses.

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace leaf_fs {
namespace {

// Object fields used by 0x140136590, 0x1401365c0 and 0x140136600.
struct Scalar_Triple_Owner {
    std::uint8_t pad_0[0x108];
    float scalar_108;
    std::uint32_t triple_10c[3];  // dwords at 0x10c, 0x110, 0x114
    std::uint32_t triple_118[3];  // dwords at 0x118, 0x11c, 0x120
};
static_assert(offsetof(Scalar_Triple_Owner, scalar_108) == 0x108);
static_assert(offsetof(Scalar_Triple_Owner, triple_10c) == 0x10c);
static_assert(offsetof(Scalar_Triple_Owner, triple_118) == 0x118);
static_assert(sizeof(Scalar_Triple_Owner) == 0x124);

// Object field used by 0x140137870.
struct Counter_Owner {
    std::uint8_t pad_0[0x60];
    std::uint32_t counter_60;
};
static_assert(offsetof(Counter_Owner, counter_60) == 0x60);

// Object field used by 0x14013e8e0.
struct Table_Owner {
    std::uint8_t pad_0[0x88];
    const std::uint32_t* table_88;
};
static_assert(offsetof(Table_Owner, table_88) == 0x88);

// Object field used by 0x14013e9b0.
struct Flag_Object {
    std::uint8_t pad_0[0x18];
    std::uint8_t flags_18;
};
static_assert(offsetof(Flag_Object, flags_18) == 0x18);

// ---- 0x140136590 ----------------------------------------------------------
// Original name unknown. Stores the float passed in xmm1 at +0x108, then copies
// the three dwords at triple into +0x10c. rdx is not used.
void Set_Scalar_108_And_Triple_10C(Scalar_Triple_Owner* self, float value, const std::uint32_t* triple) {
    self->scalar_108 = value;
    std::memcpy(self->triple_10c, triple, sizeof(self->triple_10c));
}

// ---- 0x1401365c0 ----------------------------------------------------------
// Original name unknown. Reverse of 0x140136590: copies the dword at +0x108 to
// scalar_out and the dwords at +0x10c..+0x114 to triple_out. Either out pointer
// may be null, and each is checked on its own. The copies are raw dwords, so
// the float is never converted.
void Get_Scalar_108_And_Triple_10C(const Scalar_Triple_Owner* self,void* scale,void* rotation){engine::graphics::Read_Terrain_Model_Scale_Rotation(self,scale,rotation);}

// ---- 0x140136600 ----------------------------------------------------------
// Original name unknown. Copies the three dwords at +0x118 to out when out is
// not null.
void Get_Triple_118(const Scalar_Triple_Owner* self,void* out){engine::graphics::Read_Terrain_Model_Translation(self,out);}

// ---- 0x140137870 ----------------------------------------------------------
// Original name unknown. Advances a 7-bit counter at +0x60 (wraps at 128) and
// returns the new value: the function ends with eax still holding it.
std::uint32_t Advance_Counter_Mod_128(Counter_Owner* self) {
    self->counter_60 = (self->counter_60 + 1u) & 0x7fu;
    return self->counter_60;
}

// ---- 0x14013e8e0 ----------------------------------------------------------
// Original name unknown. Returns table[index] (a dword) from the table pointer
// at +0x88, with a signed 32-bit index. A null object returns 0.
std::uint32_t Lookup_Table_Entry_88(const Table_Owner* self, std::int32_t index) {
    if (self == nullptr) {
        return 0;
    }
    return self->table_88[index];
}

// ---- 0x14013e9b0 ----------------------------------------------------------
// Original name unknown. Calls 0x1401771b0 (lea rax, global; ret: it returns the
// address of the fixed global 0x140a6d490 and reads no argument), then returns
// bit 0 of the byte at +0x18 of that object. A null object returns false.
bool Read_Flag_Bit0_Of_Fixed_Object() {
    const auto* object = reinterpret_cast<const Flag_Object*>(engine::graphics::Device_Info_Field<void,0x0>());
    if (object == nullptr) {
        return false;
    }
    return (object->flags_18 & 1u) != 0;
}

}  // namespace
}  // namespace leaf_fs

REIMPL_REPLACE(0x140136590, leaf_fs::Set_Scalar_108_And_Triple_10C);
REIMPL_REPLACE(0x1401365c0, leaf_fs::Get_Scalar_108_And_Triple_10C);
REIMPL_REPLACE(0x140136600, leaf_fs::Get_Triple_118);
REIMPL_REPLACE(0x140137870, leaf_fs::Advance_Counter_Mod_128);
REIMPL_REPLACE(0x14013e9b0, leaf_fs::Read_Flag_Bit0_Of_Fixed_Object);

namespace leaf_fs {
namespace {
// 0x14013e940 (added in review; callee now exported). Original name unknown.
// Copies entry `index` of the owner's two 12-byte tables into `out_a` (r8,
// passed through) through 0x1401885d0; the second output is null. Nothing
// happens for a null owner.
void Copy_First_Int3_Entry(std::int32_t index, void* owner, void* out_a) {
    if (owner == nullptr) {
        return;
    }
    leaf::Copy_Int3_Pair_Entries(owner, index, out_a, nullptr);
}
}  // namespace
}  // namespace leaf_fs

REIMPL_REPLACE(0x14013e940, leaf_fs::Copy_First_Int3_Entry);

namespace leaf { void Copy_First_Int3_Entry(std::int32_t index, void* owner, void* out) { leaf_fs::Copy_First_Int3_Entry(index, owner, out); } }  // 0x14013e940
