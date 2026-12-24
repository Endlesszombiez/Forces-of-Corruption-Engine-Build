#include "game/ui/checkbox.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
// Leaf group em: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original method
// names are unknown, so each function is named <Class>_<What it does>.
// Calls to recovered functions go to their recovered entry points; calls to
// unrecovered original code use reimpl::call with the argument registers as
// they are at that call.
#include "game/players/registry_access.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"

namespace leaf_em {

// Global render-list manager pointer loaded by the GUIGadgetCheckbox code.
inline void* Gadget_Manager() {
    return engine::ui::Primary_UI_Scene<void*>();
}

// ---- ForeverBlockStatus -------------------------------------------------------

// 0x140699090: ForeverBlockStatus slot 14. Original name unknown.
// Begins a chunk on the writer (chunk id 0), runs the check 0x1407d9020 on
// (this, rdx argument, writer), then ends the chunk. All three calls always run
// (no short circuit), and the result is the AND of the three bool results.
bool ForeverBlockStatus_Chunk_Scoped_Check(void* self, void* arg, void* writer) {
    auto* chunk = static_cast<ChunkWriterClass*>(writer);
    const bool began = chunk->Begin_Chunk(0);
    const bool checked = static_cast<bool>(leaf::Write_Chunk_With_Callback(self, arg, writer));
    const bool ended = chunk->End_Chunk();
    return began && checked && ended;
}
REIMPL_REPLACE(0x140699090, leaf_em::ForeverBlockStatus_Chunk_Scoped_Check);

// ---- GUIGadgetCheckboxClass -----------------------------------------------------

struct GUIGadgetCheckboxFields {
    std::uint8_t Pad_00[0x79];
    std::uint8_t Byte_79;
    std::uint8_t Pad_7a[0xa0 - 0x7a];
    // Child objects whose addresses are passed to the render-list helpers.
    // Only their addresses are used here; their sizes are not declared.
    std::uint8_t Sub_a0_Start;
    std::uint8_t Pad_a1[0x130 - 0xa1];
    std::uint8_t Sub_130_Start;
};
static_assert(offsetof(GUIGadgetCheckboxFields, Byte_79) == 0x79);
static_assert(offsetof(GUIGadgetCheckboxFields, Sub_a0_Start) == 0xa0);
static_assert(offsetof(GUIGadgetCheckboxFields, Sub_130_Start) == 0x130);

// 0x1401f1080: GUIGadgetCheckboxClass slot 10. Original name unknown.
// Stores the byte flag at +0x79. Only when the flag changes does it touch the
// render lists: off to on adds both sub-objects (+0xa0, +0x130) to the global
// manager, on to off removes them, in that order. Storing an equal value does
// nothing else.
void GUIGadgetCheckboxClass_Set_Flag_79(void* self,std::uint8_t value){engine::ui::Set_Checkbox_Visible(self,value);}
REIMPL_REPLACE(0x1401f1080, leaf_em::GUIGadgetCheckboxClass_Set_Flag_79);

// ---- IconComponentClass ---------------------------------------------------------

struct IconComponentFields {
    std::uint8_t Pad_00[0x178];
    float Scale_178;
    std::uint8_t Pad_17c[0x188 - 0x17c];
    leaf_f::CachedPairOwner* Cache_188;
};
static_assert(offsetof(IconComponentFields, Scale_178) == 0x178);
static_assert(offsetof(IconComponentFields, Cache_188) == 0x188);

// 0x14034bf90: IconComponentClass slot 86. Original name unknown.
// Writes a 2-float pair to out (rdx). With no cache object at +0x188 both
// floats are zero. Otherwise out[1] = cached value 0x1c of that object times
// the float scale at +0x178, and out[0] = cached value 0x18 times the scale.
// Returns out in both cases.
float* IconComponentClass_Get_Scaled_Vec2_From_Cache(void* self, float* out) {
    auto* f = static_cast<IconComponentFields*>(self);
    leaf_f::CachedPairOwner* cache = f->Cache_188;
    if (cache == nullptr) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        return out;
    }
    out[1] = static_cast<float>(leaf_f::Get_Cached_Value_1C(cache)) * f->Scale_178;
    out[0] = static_cast<float>(leaf_f::Get_Cached_Value_18(cache)) * f->Scale_178;
    return out;
}
REIMPL_REPLACE(0x14034bf90, leaf_em::IconComponentClass_Get_Scaled_Vec2_From_Cache);
extern "C" void* Owned_Component_Method_14034bf90() noexcept { return reinterpret_cast<void*>(&leaf_em::IconComponentClass_Get_Scaled_Vec2_From_Cache); }

// ---- JetPackLocomotorBehaviorClass ---------------------------------------------

struct JetPackChildFields {
    std::uint8_t Pad_00[0x48];
    std::int32_t Type_48;  // 0x13 is a special case that is copied instead
};
static_assert(offsetof(JetPackChildFields, Type_48) == 0x48);

struct JetPackOwnerFields {
    std::uint8_t Pad_00[0x78];
    float Position_78[3];  // read as a point by Direction_To_Euler_BV
    std::uint32_t Dword_84;
    std::uint32_t Dword_88;
    std::uint32_t Dword_8c;
    std::uint8_t Pad_90[0xa8 - 0x90];
    JetPackChildFields* Child_a8;
};
static_assert(offsetof(JetPackOwnerFields, Position_78) == 0x78);
static_assert(offsetof(JetPackOwnerFields, Dword_84) == 0x84);
static_assert(offsetof(JetPackOwnerFields, Dword_8c) == 0x8c);
static_assert(offsetof(JetPackOwnerFields, Child_a8) == 0xa8);

struct JetPackFields {
    std::uint8_t Pad_00[0x28];
    JetPackOwnerFields* Owner_28;
};
static_assert(offsetof(JetPackFields, Owner_28) == 0x28);

// 0x140640c60: JetPackLocomotorBehaviorClass slot 73. Original name unknown.
// `target` (r8) is not read here: it is passed through untouched to
// Direction_To_Euler_BV, which reads it as the second point. When the owner's
// child at +0xa8 is missing or has type 0x13, the three dwords at owner+0x84
// are copied to out instead. Returns out.
void* JetPackLocomotorBehaviorClass_Get_Owner_Direction_Or_Copy(void* self, void* out, const void* target) {
    JetPackOwnerFields* owner = static_cast<JetPackFields*>(self)->Owner_28;
    const JetPackChildFields* child = owner->Child_a8;
    if (child != nullptr && child->Type_48 != 0x13) {
        leaf::Direction_To_Euler_BV(out, owner->Position_78, target);
        return out;
    }
    auto* words = static_cast<std::uint32_t*>(out);
    words[0] = owner->Dword_84;
    words[1] = owner->Dword_88;
    words[2] = owner->Dword_8c;
    return out;
}
REIMPL_REPLACE(0x140640c60, leaf_em::JetPackLocomotorBehaviorClass_Get_Owner_Direction_Or_Copy);

// ---- TextureRectClass -----------------------------------------------------------

struct TextureRectFields {
    std::uint8_t Pad_00[0x08];  // vtable pointer
    std::uint8_t Bytes_08[0x10];  // copied as a 16-byte block
    std::uint32_t Dword_18;
    std::uint32_t Dword_1c;
    std::uint32_t Dword_20;
    std::uint32_t Dword_24;
    std::uint32_t Dword_28;
    std::uint32_t Dword_2c;
    std::uint8_t Byte_30;
    std::uint8_t Pad_31[0x38 - 0x31];
    void* Ptr_38;  // list owner; a non-null value is registered with Add_Child_To_Vector<0x10>
};
static_assert(offsetof(TextureRectFields, Bytes_08) == 0x08);
static_assert(offsetof(TextureRectFields, Dword_18) == 0x18);
static_assert(offsetof(TextureRectFields, Dword_2c) == 0x2c);
static_assert(offsetof(TextureRectFields, Byte_30) == 0x30);
static_assert(offsetof(TextureRectFields, Ptr_38) == 0x38);

// 0x14026ee20: TextureRectClass slot 1 (copy assignment). Original name unknown.
// Self-assignment returns this unchanged. Otherwise it copies the fields, then
// registers this with the source's list owner at +0x38 when that is non-null.
// Returns this.
void* TextureRectClass_Copy_Assign(void* self, const void* source) {
    return engine::graphics::Assign_Draw_Primitive(self,source);
}
REIMPL_REPLACE(0x14026ee20, leaf_em::TextureRectClass_Copy_Assign);

// ---- ReduceTechnologyPriceAbilityClass ----------------------------------------

struct IndexBlockFields {
    std::uint8_t Pad_00[4];
    std::int32_t Index_04;
};
static_assert(offsetof(IndexBlockFields, Index_04) == 0x04);

// 0x14070c120: ReduceTechnologyPriceAbilityClass slot 31. Original name unknown.
// Returns false when arg (rdx) or the flag (r8, only tested for null) is null,
// or when the index block that 0x1403956c0 returns for arg holds -1. Otherwise
// it looks up the owner with that index in the global at 0x140a16fd0 and
// returns the bool from 0x14070c180(this, arg, owner) (a tail jump in the
// original, so the result is passed straight through).
bool ReduceTechnologyPriceAbilityClass_Apply_Owner_By_Index(void* self, void* arg, void* flag) {
    if (arg == nullptr || flag == nullptr) {
        return false;
    }
    auto* block = static_cast<IndexBlockFields*>(leaf::Get_Cached_Owner_Value_KR(arg));
    const std::int32_t index = block->Index_04;
    if (index == -1) {
        return false;
    }
    void* manager = ::players::Primary_Field<std::uint8_t>();
    void* owner = collision::Find_Owner_By_Index(manager, index);
    return static_cast<bool>(leaf::Remove_Matching_Object_Keys_KN(self, arg, owner));
}
REIMPL_REPLACE(0x14070c120, leaf_em::ReduceTechnologyPriceAbilityClass_Apply_Owner_By_Index);

// 0x14070bdb0: ReduceTechnologyPriceAbilityClass slot 30 (added in review).
// Original name unknown. Returns false unless this's own slot 5 (bool; rdx and
// r8 passed through) accepts the arguments, 0x140397450(arg) is non-zero and
// the index block of arg (0x1403956c0) holds an index other than -1. Then
// looks up the owner with that index and returns 0x14070be20(this, arg, owner)
// (a tail jump; bool).
bool ReduceTechnologyPriceAbilityClass_Apply_If_Accepted(void* self, void* arg, void* other) {
    using Slot5 = bool (*)(void*, void*, void*);
    auto* vtable = *static_cast<Slot5**>(self);
    if (!vtable[5](self, arg, other)) {
        return false;
    }
    if (leaf::Int32_2F4_Of_Sub_B8_Or_Minus1(arg) == 0) {
        return false;
    }
    auto* block = static_cast<IndexBlockFields*>(leaf::Get_Cached_Owner_Value_KR(arg));
    const std::int32_t index = block->Index_04;
    if (index == -1) {
        return false;
    }
    void* manager = ::players::Primary_Field<std::uint8_t>();
    void* owner = collision::Find_Owner_By_Index(manager, index);
    return static_cast<bool>(leaf::Add_Weighted_Object_Key_SP(self, arg, owner));
}
REIMPL_REPLACE(0x14070bdb0, leaf_em::ReduceTechnologyPriceAbilityClass_Apply_If_Accepted);

}  // namespace leaf_em
