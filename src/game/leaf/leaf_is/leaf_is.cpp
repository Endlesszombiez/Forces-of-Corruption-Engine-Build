#include "game/lua/script/debugger_state.hpp"
#include "game/render/primitive_technique_gate.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/texture_rect.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/effect_cache.hpp"
// Leaf group is: ready-retry recoveries (see src/game/leaf/READY_ROUND.txt).

#include "game/foundation/byte_compare.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"

// Defined in leaf_a/float4.cpp at global scope (sets four floats to 1.0).
float* Float4_Set_One(float* out);

namespace {

// 0x140145720. Original name unknown. Zeroes an 0x80-byte object and returns it.
struct Cleared_Object_80 {
    std::uint64_t Qword_00;
    std::uint32_t Dword_08;
    std::uint8_t Pad_0c[4];
    std::uint64_t Qword_10;
    std::uint64_t Qword_18;
    std::uint64_t Qword_20;
    std::uint64_t Qword_28;
    std::uint64_t Qword_30;
    std::uint64_t Qword_38;
    std::uint64_t Qword_40;
    std::uint64_t Qword_48;
    std::uint64_t Qword_50;
    std::uint64_t Qword_58;
    std::uint64_t Qword_60;
    std::uint64_t Qword_68;
    std::uint64_t Qword_70;
    std::uint32_t Dword_78;
    std::uint8_t Pad_7c[4];
};
static_assert(sizeof(Cleared_Object_80) == 0x80);
static_assert(offsetof(Cleared_Object_80, Dword_08) == 0x8);
static_assert(offsetof(Cleared_Object_80, Qword_70) == 0x70);
static_assert(offsetof(Cleared_Object_80, Dword_78) == 0x78);

void* Clear_Object_80(void* self) {
    auto* object = static_cast<Cleared_Object_80*>(self);
    object->Qword_00 = 0;
    object->Dword_08 = 0;
    object->Qword_10 = 0;
    object->Qword_18 = 0;
    object->Qword_20 = 0;
    object->Qword_28 = 0;
    object->Qword_30 = 0;
    object->Qword_38 = 0;
    object->Qword_40 = 0;
    object->Qword_48 = 0;
    object->Qword_50 = 0;
    object->Qword_58 = 0;
    object->Qword_60 = 0;
    object->Qword_68 = 0;
    object->Qword_70 = 0;
    object->Dword_78 = 0;
    return self;
}
REIMPL_REPLACE(0x140145720, Clear_Object_80);

// 0x14018aaf0. Original name unknown. Walks the global intrusive list headed by
// the sentinel at 0x140a12a28 (next pointer at +8 of the sentinel). For each
// node the original calls 0x1401af050, the empty routine (tiny::Do_Nothing),
// with the node's value pointer minus 0x10; the walk does nothing else.
struct Global_List_Node {
    std::uint8_t Pad_00[8];
    Global_List_Node* Next_08;
    std::uint8_t Pad_10[8];
    void* Value_18;
};
static_assert(offsetof(Global_List_Node, Next_08) == 0x8);
static_assert(offsetof(Global_List_Node, Value_18) == 0x18);

void Walk_Global_List_Noop_Element(void) {
    auto* sentinel = reinterpret_cast<Global_List_Node*>(&engine::graphics::Effect_Cache_Registry().Sentinel);
    for (auto* node = sentinel->Next_08; node != sentinel; node = node->Next_08) {
        // Empty element routine 0x1401af050: no effect, so nothing is called.
    }
}
REIMPL_REPLACE(0x14018aaf0, Walk_Global_List_Noop_Element);

// 0x1401b55c0. Constructor of ValShaderInstance (RTTI); two vtables (primary at
// +0, secondary base at +0x10). Copies a dword pair and a qword from the
// source descriptor at +0x20, +0x24 and +0x28.
struct Val_Source_Desc {
    std::uint8_t Pad_00[0x20];
    std::int32_t Dword_20;
    std::int32_t Dword_24;
    std::uint64_t Qword_28;
};
static_assert(offsetof(Val_Source_Desc, Qword_28) == 0x28);

struct Val_Shader_Instance {
    void* VTable_00;
    std::int32_t Dword_08;
    std::uint8_t Pad_0c[4];
    void* VTable_10;
    std::uint64_t Qword_18;
    std::int32_t Dword_20;
    std::int32_t Dword_24;
    std::uint64_t Qword_28;
};
static_assert(offsetof(Val_Shader_Instance, VTable_10) == 0x10);
static_assert(offsetof(Val_Shader_Instance, Qword_18) == 0x18);
static_assert(offsetof(Val_Shader_Instance, Dword_20) == 0x20);
static_assert(offsetof(Val_Shader_Instance, Qword_28) == 0x28);
static_assert(sizeof(Val_Shader_Instance) == 0x30);


// 0x14020ac80. Original name unknown. Owner of an intrusive membership list: the
// sentinel is at +8 and the first node at +0x10; each node's object is at +0x18.
// When the list is empty it returns null and writes nothing. Otherwise it
// detaches the first object (0x14020abe0 with this and the object), stores the
// detach result through `out`, and returns the object.
struct Membership_Owner {
    std::uint8_t Pad_00[8];
    void* Sentinel_08;
    void* First_10;
};
static_assert(offsetof(Membership_Owner, Sentinel_08) == 0x8);
static_assert(offsetof(Membership_Owner, First_10) == 0x10);

struct Membership_Node {
    std::uint8_t Pad_00[0x18];
    void* Object_18;
};
static_assert(offsetof(Membership_Node, Object_18) == 0x18);


// 0x140238b80. Original name unknown. Frees an owner whose first word points to
// a head node of 0x80 bytes. The chain of nodes behind the head is released
// with Destroy_Node_Chain (leaf_v), the head is made self-linked, the owner's
// count word at +8 is cleared, the head is released once more through the same
// routine, and the head is freed with the sized operator delete (0x80).
struct Node_List_Head {
    Node_List_Head* Next_00;
    Node_List_Head* Prev_08;
    void* Child_10;
    std::uint8_t Pad_18[0x68];
};
static_assert(sizeof(Node_List_Head) == 0x80);

struct Node_List_Owner {
    Node_List_Head* Head_00;
    std::uint64_t Count_08;
};
static_assert(offsetof(Node_List_Owner, Count_08) == 0x8);



// 0x14023bb70. Original name unknown. Initializes twelve 0x10-byte quantizer
// slots at the object's start (0x140241890 on each), then calls
// Initialize_Quantized_Field_Bits on the object with 0x20 bits. Returns the object.
struct Quantizer_Slot {
    std::uint8_t Bytes[0x10];
};
static_assert(sizeof(Quantizer_Slot) == 0x10);

void* Init_Twelve_Quantizers(void* self) {
    auto* slots = static_cast<Quantizer_Slot*>(self);
    for (int index = 0; index < 12; ++index) {
        leaf::Initialize_Float_Quantizer(&slots[index]);
    }
    leaf::Initialize_Quantized_Field_Bits_Entry(self, 0x20);
    return self;
}
REIMPL_REPLACE(0x14023bb70, Init_Twelve_Quantizers);

// 0x140182a60. Original name unknown. Kind 0xb: true when the object at the
// global 0x140a6fe38 has its pointer at +0x70 set and the string at +0x78
// (returned by 0x1401aeed0) compares unequal to the text at 0x14081afb0 under
// _stricmp. Kind 0xc: true when the global at 0x140a6fd08 has +0x70 set.
// Any other kind returns false.
struct Pointer_Pair_70 {
    std::uint8_t Pad_00[0x70];
    std::uint64_t Ptr_70;
    void* Ptr_78;
};
static_assert(offsetof(Pointer_Pair_70, Ptr_70) == 0x70);
static_assert(offsetof(Pointer_Pair_70, Ptr_78) == 0x78);

bool Check_Global_Kind(std::int32_t kind) {
    if (kind == 0xb) {
        auto* object = *engine::graphics::Primitive_Effect_Field<Pointer_Pair_70*,engine::graphics::Primitive_Effect::Particle_Bump_Alpha>();
        if (object->Ptr_70 == 0) {
            return false;
        }
        void* name = leaf::Get_Ptr_78_If_70_Set_Entry(object);
        return foundation::Compare_Case_Insensitive(static_cast<const char*>(name), "t0") != 0;
    }
    if (kind == 0xc) {
        auto* object = *engine::graphics::Primitive_Effect_Field<Pointer_Pair_70*,engine::graphics::Primitive_Effect::Decal_Bump_Alpha>();
        return object->Ptr_70 != 0;
    }
    return false;
}
REIMPL_REPLACE(0x140182a60, Check_Global_Kind);

// 0x140251740. Original name unknown. Selects table entry `index` of the table
// at the global 0x140b09e78 (entries are 0x40 bytes; a non-null qword at +0 of
// the entry is required). -1 selects unconditionally. Sets the selection to
// index, the global at 0x140b09e74 to 2 and the flag byte at 0x140b09e71 to 0.
struct Select_Entry {
    void* Ptr_00;
    std::uint8_t Pad_08[0x38];
};
static_assert(sizeof(Select_Entry) == 0x40);

struct Select_Table {
    std::uint8_t Pad_00[0x40];
    Select_Entry* Begin_40;
    Select_Entry* End_48;
};
static_assert(offsetof(Select_Table, Begin_40) == 0x40);
static_assert(offsetof(Select_Table, End_48) == 0x48);

void Select_Table_Entry(std::int32_t index) {
    auto* table = *engine::lua::Debugger_Field<Select_Table*,0x140b09e78>();
    if (table == nullptr) {
        return;
    }
    if (index != -1) {
        if (index < 0) {
            return;
        }
        auto count = static_cast<std::int32_t>(table->End_48 - table->Begin_40);
        if (index >= count) {
            return;
        }
        if (table->Begin_40[index].Ptr_00 == nullptr) {
            return;
        }
    }
    *engine::lua::Debugger_Field<std::int32_t,0x140a15834>() = index;
    *engine::lua::Debugger_Field<std::int32_t,0x140b09e74>() = 2;
    *engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>() = 0;
}
REIMPL_REPLACE(0x140251740, Select_Table_Entry);

// 0x14025b330. Constructor of DrawTextClass (RTTI). Runs the DrawPrimitive base
// constructor, initializes the record at +0x50, sets the vtables (primary at +0,
// secondary base at +0x40), clears the dword at +0x48, sets two float4 blocks at
// +0xa0 and +0xb0 to 1.0 and clears the qword at +0xc0.
struct Draw_Text_Object {
    void* VTable_00;
    std::uint8_t Pad_08[0x38];
    void* VTable_40;
    std::uint32_t Dword_48;
    std::uint8_t Pad_4c[4];
    std::uint8_t Record_50[0x50];
    float Float4_A0[4];
    float Float4_B0[4];
    std::uint64_t Qword_C0;
};
static_assert(offsetof(Draw_Text_Object, VTable_40) == 0x40);
static_assert(offsetof(Draw_Text_Object, Record_50) == 0x50);
static_assert(offsetof(Draw_Text_Object, Float4_A0) == 0xa0);
static_assert(offsetof(Draw_Text_Object, Float4_B0) == 0xb0);
static_assert(offsetof(Draw_Text_Object, Qword_C0) == 0xc0);
static_assert(sizeof(Draw_Text_Object) == 0xc8);

void* Construct_DrawTextClass(void* self) {
    return engine::graphics::Construct_Draw_Text(self);
}
REIMPL_REPLACE(0x14025b330, Construct_DrawTextClass);

// 0x140260490. Constructor of TextureRectClass (RTTI). Runs the DrawPrimitive base
// constructor, sets the vtables (primary at +0, secondary base at +0x40), a
// string-like header at +0x50 (buffer qword, size 0 at +0x60, capacity 0xf at
// +0x68) and the fields below. The qword stored at +0x84 is the float 1.0 (low
// dword) and a zero high dword at +0x88; +0x8c is 1.0.
struct Texture_Rect_Object {
    void* VTable_00;
    std::uint8_t Pad_08[0x38];
    void* VTable_40;
    std::uint32_t Dword_48;
    std::uint8_t Pad_4c[4];
    std::uint64_t Buffer_50;
    std::uint8_t Pad_58[8];
    std::uint64_t Size_60;
    std::uint64_t Capacity_68;
    std::uint8_t Flag_70;
    std::uint8_t Pad_71[7];
    std::uint64_t Qword_78;
    std::uint32_t Dword_80;
    float Float_84;
    std::uint32_t Dword_88;
    float Float_8c;
};
static_assert(offsetof(Texture_Rect_Object, VTable_40) == 0x40);
static_assert(offsetof(Texture_Rect_Object, Buffer_50) == 0x50);
static_assert(offsetof(Texture_Rect_Object, Size_60) == 0x60);
static_assert(offsetof(Texture_Rect_Object, Capacity_68) == 0x68);
static_assert(offsetof(Texture_Rect_Object, Flag_70) == 0x70);
static_assert(offsetof(Texture_Rect_Object, Qword_78) == 0x78);
static_assert(offsetof(Texture_Rect_Object, Dword_80) == 0x80);
static_assert(offsetof(Texture_Rect_Object, Float_84) == 0x84);
static_assert(offsetof(Texture_Rect_Object, Dword_88) == 0x88);
static_assert(offsetof(Texture_Rect_Object, Float_8c) == 0x8c);
static_assert(sizeof(Texture_Rect_Object) == 0x90);


// 0x140261870. Original name unknown. Reads two float pairs from the sub-object
// at +0x40 (x and y at +0x74 and +0x78 for the first, +0x7c and +0x80 for the
// second) and forwards them with the three byte arguments to 0x14013d030.
struct Float_Pair_Sub {
    std::uint8_t Pad_00[0x74];
    float F_74;
    float F_78;
    float F_7c;
    float F_80;
};
static_assert(offsetof(Float_Pair_Sub, F_74) == 0x74);
static_assert(offsetof(Float_Pair_Sub, F_80) == 0x80);

struct Float_Pair_Owner {
    std::uint8_t Pad_00[0x40];
    Float_Pair_Sub* Sub_40;
};
static_assert(offsetof(Float_Pair_Owner, Sub_40) == 0x40);

void Forward_Float_Pairs(void* self, std::uint8_t flags, std::uint8_t bit1, std::uint8_t bit2) {
    auto* owner = static_cast<Float_Pair_Owner*>(self);
    Float_Pair_Sub* sub = owner->Sub_40;
    float first[2] = {sub->F_74, sub->F_78};
    float second[2] = {sub->F_7c, sub->F_80};
    leaf::Forward_Flags_Tail_Entry(flags, bit1, bit2, first, second);
}
REIMPL_REPLACE(0x140261870, Forward_Float_Pairs);

// 0x140267a70. Original name unknown. Accumulates two SH samples into one
// 27-float coefficient block at +0x94: zero it, add the scaled vector at +0x10
// to it, then accumulate the direction/color pair at (+0x7c, +0x34, weight +0x20)
// and the pair at (+0x88, +0x40, weight +0x24).
struct SH_Probe_Sample {
    std::uint8_t Pad_00[0x10];
    float Vec_10[3];
    std::uint8_t Pad_1c[4];
    float Weight_20;
    float Weight_24;
    std::uint8_t Pad_28[0xc];
    float Color_34[3];
    float Color_40[3];
    std::uint8_t Pad_4c[0x30];
    float Dir_7c[3];
    float Dir_88[3];
    float Coeffs_94[27];
};
static_assert(offsetof(SH_Probe_Sample, Vec_10) == 0x10);
static_assert(offsetof(SH_Probe_Sample, Weight_20) == 0x20);
static_assert(offsetof(SH_Probe_Sample, Weight_24) == 0x24);
static_assert(offsetof(SH_Probe_Sample, Color_34) == 0x34);
static_assert(offsetof(SH_Probe_Sample, Color_40) == 0x40);
static_assert(offsetof(SH_Probe_Sample, Dir_7c) == 0x7c);
static_assert(offsetof(SH_Probe_Sample, Dir_88) == 0x88);
static_assert(offsetof(SH_Probe_Sample, Coeffs_94) == 0x94);
static_assert(sizeof(SH_Probe_Sample) == 0x100);


// 0x14027ce30. Original name unknown. Reads two signed bytes from the object
// (+0x48 and +0x49) and updates eight unnamed globals. The first byte a is
// stored at 0x140b0a328 (the old value there is read first). When a > old, the
// global 0x140b0a320 (b0) yields sum = b0 + old and diff = b0 - old; the
// quantity t = diff + a is stored, and unless 0x140b0a32c was zero beforehand,
// the dividend t + 2*b is reduced to a multiple of b (dividend - dividend % b)
// and stored at 0x140b0a350. When a <= old, only 0x140b0a32c is set to b.
struct Interval_Input {
    std::uint8_t Pad_00[0x48];
    std::int8_t A_48;
    std::int8_t B_49;
};
static_assert(offsetof(Interval_Input, A_48) == 0x48);
static_assert(offsetof(Interval_Input, B_49) == 0x49);

void Update_Interval_Globals(void* self) {
 engine::simulation::Apply_Frame_Sync(self);
}
REIMPL_REPLACE(0x14027ce30, Update_Interval_Globals);

// 0x1402d8cf0. Original name unknown. Equality of two game std::string objects:
// false when the sizes differ, otherwise memcmp over the bytes (0x14076c5d0).
bool Game_Strings_Equal(const game_stl::String* left, const game_stl::String* right) {
    if (left->Size != right->Size) {
        return false;
    }
    return foundation::Compare_Byte_Spans( left->c_str(), right->c_str(), left->Size) == 0;
}
REIMPL_REPLACE(0x1402d8cf0, Game_Strings_Equal);

}  // namespace

namespace leaf {

void Forward_Float_Pairs_Entry(void* self, std::uint8_t flags, std::uint8_t bit1, std::uint8_t bit2) { ::Forward_Float_Pairs(self,flags,bit1,bit2); }

void* Construct_TextureRectClass(void* self) {
    return engine::graphics::Construct_Texture_Rect(self);
}
REIMPL_REPLACE(0x140260490, leaf::Construct_TextureRectClass);

void Accumulate_Two_SH_Samples(void* self) {
    auto* sample = static_cast<SH_Probe_Sample*>(self);
    leaf::Zero_Object_6c_Entry(sample->Coeffs_94);
    leaf::Vec3_Add_Scaled_Unit_Entry(sample->Coeffs_94, sample->Vec_10);
    leaf::Accumulate_SH_Irradiance_CH(sample->Coeffs_94, sample->Dir_7c, sample->Color_34, sample->Weight_20);
    leaf::Accumulate_SH_Irradiance_CH(sample->Coeffs_94, sample->Dir_88, sample->Color_40, sample->Weight_24);
}
REIMPL_REPLACE(0x140267a70, leaf::Accumulate_Two_SH_Samples);
}  // namespace leaf
namespace leaf { bool Game_Strings_Equal_KT_Entry(const void* a, const void* b) { return ::Game_Strings_Equal(static_cast<const game_stl::String*>(a), static_cast<const game_stl::String*>(b)); } } // 0x1402d8cf0

namespace engine::graphics {
bool Primitive_Technique_Gate(std::int32_t kind){return Check_Global_Kind(kind);}
}
