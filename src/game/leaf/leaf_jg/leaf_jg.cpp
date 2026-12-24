#include "game/ui/named_metadata.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/render/render_statistics.hpp"
// Leaf group jg: unrecovered routines whose instructions match a recovered
// sibling. Each one below differs from its sibling only in displacements, call
// targets or the tail-jump target; the differences are written out here. See
// REPORT.txt for the list and for the routines that were skipped.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "leaf_api_jg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_abu/leaf_api_abu.hpp"

namespace {

// ---- 0x14002bee0: kick players of one category (singleton variant) ----------
// Calls the lazily created singleton (0x140025770) and tail-jumps to
// 0x1400718f0 with (singleton, category). The sibling tail-jumps to 0x140070720.
void Kick_Players_Of_Category_On_Singleton_718f0(std::int32_t category) {
    void* lobby = static_cast<void*>(engine::steam::Get_Lobby());
    leaf::Remove_Lobby_Player_UU(lobby, category);
}

// ---- 0x14006de30: Call_Empty_Text_Mode_2 with mode 3 ----------------------------
// Calls 0x140078040(self, 3, 0, "") with an empty std::string (SSO, capacity 15)
// as the last argument. The string never needs deallocation.
struct Empty_Game_String_JG {
    std::uint8_t Buffer_0[16];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(sizeof(Empty_Game_String_JG) == 0x20);

void Call_Empty_Text_Mode_3(void* self) {
    Empty_Game_String_JG text{};
    text.Capacity_18 = 0xf;
    leaf::Send_Steam_Chat_UU(self, std::int32_t{3}, std::uint64_t{0}, &text);
}

// ---- 0x14013d4e0: bump the float at +4 of the current 48-byte slot --------------
// The slot table is at 0x140a6e750 (index at 0x140a6e740). The original adds 1.0
// to the float at slot + 4 (the address 0x140a6e754 + index * 48 is the same as
// the sibling's B field) and tail-jumps to 0x14017fc70 with the four argument
// registers unchanged.
struct Slot48_JG {
    float A_0;
    float B_4;
    std::uint8_t Pad8[40];
};
static_assert(sizeof(Slot48_JG) == 48);
static_assert(offsetof(Slot48_JG, B_4) == 4);

Slot48_JG& Current_Slot_JG() {
    const std::int32_t index = *engine::graphics::Statistics_Field<std::int32_t,0>();
    return engine::graphics::Statistics_Field<Slot48_JG,16>()[index];
}

std::uint8_t Bump_Slot_B_Then_Tail_14017fc70(std::uint64_t p1, std::uint64_t p2, std::uint64_t p3,
                                             std::uint64_t p4) {
    Current_Slot_JG().B_4 += 1.0f;
    return static_cast<std::uint8_t>(leaf::Draw_Current_Buffer_TU(p1, p2, p3, p4));
}

// ---- 0x1401b5cf0: render terrain blends (other effect set and blend array) ----
// Same as Render_Terrain_Blends_CT (0x1401b5c10) except that the effect object is
// at Effects + 0xf8, the blend array at +0x88 with count at +0x90, and each entry
// is passed to 0x1401b9770 (not 0x1401b9430).
struct TerrainEffectSet_JG {
    std::uint8_t Gap0[0xf8];
    void* BlendEffect;
};
static_assert(offsetof(TerrainEffectSet_JG, BlendEffect) == 0xf8);

struct TerrainBlends_JG {
    std::uint8_t Gap0[8];
    TerrainEffectSet_JG* Effects;
    std::uint8_t Gap10[4];
    std::uint32_t Stride;
    std::uint32_t Format;
    std::uint8_t Gap1c[4];
    void* Buffer;
    std::uint8_t Gap28[0x28];
    float Offset[2];
    float Scale[2];
    std::uint8_t Gap60[0x28];
    void** Blends;
    std::int32_t Count;
};
static_assert(offsetof(TerrainBlends_JG, Stride) == 0x14);
static_assert(offsetof(TerrainBlends_JG, Format) == 0x18);
static_assert(offsetof(TerrainBlends_JG, Buffer) == 0x20);
static_assert(offsetof(TerrainBlends_JG, Offset) == 0x50);
static_assert(offsetof(TerrainBlends_JG, Scale) == 0x58);
static_assert(offsetof(TerrainBlends_JG, Blends) == 0x88);
static_assert(offsetof(TerrainBlends_JG, Count) == 0x90);

struct BlendStats_JG {
    float Count;
    std::uint8_t Gap4[0x2c];
};
static_assert(sizeof(BlendStats_JG) == 0x30);

void Render_Terrain_Blends_Variant_1401b9770(void* self) {
    auto* owner = static_cast<TerrainBlends_JG*>(self);
    leaf::Set_Stream_Source_MS(std::uint32_t{0}, owner->Buffer, std::uint32_t{0}, owner->Stride);
    leaf::Set_Global_FVF_RX(owner->Format);
    leaf::Set_Effect_Value_RX(owner->Effects->BlendEffect, reimpl::at<const char>(0x14084df80),
                       owner->Offset, std::uint32_t{8});
    leaf::Set_Effect_Value_RX(owner->Effects->BlendEffect, reimpl::at<const char>(0x14084df90),
                       owner->Scale, std::uint32_t{8});
    std::int32_t count = owner->Count;
    std::int32_t index = 0;
    std::uint64_t offset = 0;
    if (count > 0) {
        do {
            leaf::Draw_Terrain_Blend_SI(owner, owner->Blends[offset >> 3]);
            count = owner->Count;
            offset += 8;
            ++index;
        } while (index < count);
    }
    auto& stats = engine::graphics::Statistics_Field<BlendStats_JG,56>()[*engine::graphics::Statistics_Field<std::int32_t,0>()];
    stats.Count = static_cast<float>(count) + stats.Count;
}

// ---- 0x14018a4c0: release a global string-array buffer (global at Global) ----
// Same as Free_Global_Buffer_F0 (0x14013e700) for the global at 0x140a12a08:
// the block pointer at Global, the count at Global + 8 and the flags at
// Global + 0xc.
template <std::uintptr_t Global>
void Free_Global_Buffer_At() {
    void* block = *reimpl::at<void*>(Global);
    if (block == nullptr) {
        return;
    }
    if ((*reimpl::at<std::uint32_t>(Global + 0xc) & 0x80000000u) == 0) {
        static_cast<void*>(leaf::Delete_Strings_KO(block, std::uint32_t{3}));
    } else {
        using GetProcessHeapFn = void* (*)();
        using HeapFreeFn = std::int32_t (*)(void*, std::uint32_t, void*);
        void* heap = (*reimpl::at<GetProcessHeapFn>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<HeapFreeFn>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, block);
    }
    *reimpl::at<std::uint32_t>(Global + 0xc) &= 0x80000000u;
    *reimpl::at<void*>(Global) = nullptr;
    *reimpl::at<std::uint32_t>(Global + 8) = 0;
}

// ---- 0x140347b20: dispatch through slot 16 of the object in table[index] -------
// Same as Dispatch_Table72_Slot15 (0x140347bf0) with slot 0x80 instead of 0x78.
// The table holds 72-byte records at 0x140a174e8; a null object returns the table
// address that the original leaves in rax.
struct Table72Record_JG {
    void* Object_0;
    std::uint8_t Pad8[64];
};
static_assert(sizeof(Table72Record_JG) == 72);

std::uint64_t Dispatch_Table72_Slot16(std::int32_t index, std::uint64_t rdx, std::uint64_t r8,
                                      std::uint64_t r9) {
    using Method = std::uint64_t (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t);
    auto* table = &engine::ui::Named_Metadata()[0].Binding;
    void* object = engine::ui::Named_Binding(index);
    if (object == nullptr) {
        return reinterpret_cast<std::uint64_t>(table);
    }
    return (*static_cast<Method**>(object))[16](object, rdx, r8, r9);
}

// ---- 0x1403a04a0: forward to the child at +0x100 (target 0x14037ce30) ---------
// Same as Forward_To_Child_100_Plus8 (0x1403a04d0) with a different tail target.
// The original returns `first` (rax) on the early exits and the callee's rax
// otherwise, so the result is declared as an integer of the full register width.
struct Owner_100_JG {
    std::uint8_t Pad0[0x100];
    void* Object_100;
};
static_assert(offsetof(Owner_100_JG, Object_100) == 0x100);

std::uintptr_t Forward_To_Child_100_Plus8_Via_14037ce30(void* first, void* self) {
    auto* owner = static_cast<Owner_100_JG*>(self);
    if (owner == nullptr || owner->Object_100 == nullptr) {
        return reinterpret_cast<std::uintptr_t>(first);
    }
    return static_cast<std::uintptr_t>(leaf::Query_Events_UP(static_cast<std::uint8_t*>(owner->Object_100) + 8,
                                        first));
}

// ---- 0x1403a6b30: notify the child when the flag at Holder+0x38 is set ------------
// Same as Notify_Child_If_Flag_38 (0x1403912c0) but the child is passed to
// 0x1403c1f90 (child, self, value) instead of 0x1403c1ce0.
struct FlagHolder_JG {
    std::uint8_t Pad0[0x38];
    std::uint8_t Flag_38;
};
static_assert(offsetof(FlagHolder_JG, Flag_38) == 0x38);

struct FlagChildOwner_JG {
    std::uint8_t Pad0[0xb0];
    FlagHolder_JG* Holder_b0;
};
static_assert(offsetof(FlagChildOwner_JG, Holder_b0) == 0xb0);

void Notify_Child_If_Flag_38_Via_1403c1f90(void* self, std::int32_t value) {
    auto* owner = static_cast<FlagChildOwner_JG*>(self);
    if (owner->Holder_b0 == nullptr || owner->Holder_b0->Flag_38 == 0) {
        return;
    }
    // Virtual slot 2 (vtable + 0x10) of self with argument 2.
    using ChildMethod = void* (*)(void*, std::int32_t);
    void* child = (*static_cast<ChildMethod**>(self))[2](self, std::int32_t{2});
    if (child != nullptr) {
        leaf::Create_Object_Ground_Displays_ABU(child, self, value);
    }
}

// ---- 0x1403a7b30: fade call with the inverse ratio (target 0x1402654f0) ----------
// Same as Call_Fade_With_Inverse_Ratio (0x1403a7af0). The original passes the
// caller's xmm1 unchanged and the computed ratio in xmm2 to 0x1402654f0; the
// caller's flag is in r8b and is not read by the callee.
struct Fade_Owner_JG {
    std::uint8_t Pad0[0x2a0];
    void* Object_2a0;
    std::uint8_t Pad2a8[0x3a0 - 0x2a8];
    std::uint8_t Flags_3a0;
};
static_assert(offsetof(Fade_Owner_JG, Object_2a0) == 0x2a0);
static_assert(offsetof(Fade_Owner_JG, Flags_3a0) == 0x3a0);

void Fade_With_Inverse_Ratio_Via_1402654f0(void* self, float level, std::uint8_t flag) {
    auto* owner = static_cast<Fade_Owner_JG*>(self);
    if ((owner->Flags_3a0 & 8) != 0 && flag == 0) {
        return;
    }
    void* object = owner->Object_2a0;
    if (object == nullptr) {
        return;
    }
    const float numerator =
        static_cast<float>(static_cast<std::int64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()));
    const float denominator = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    leaf::Set_Animation_Frame_Float_ML(object, level, numerator / denominator);
}

// ---- 0x1403a8120: forward a float to the object at +0x2a0 (target 0x140265930) --
// The callee reads its float argument from xmm1, so the float is passed on as the
// second argument.
struct Owner_2a0_JG {
    std::uint8_t Pad0[0x2a0];
    void* Object_2a0;
};
static_assert(offsetof(Owner_2a0_JG, Object_2a0) == 0x2a0);

void Forward_Float_To_Object_2a0(void* self, float value) {
    auto* owner = static_cast<Owner_2a0_JG*>(self);
    if (owner->Object_2a0 == nullptr) {
        return;
    }
    if (value > 0.0f) tiny::Set_Float_Field<0x104>(owner->Object_2a0, value);
}

}  // namespace

// ---- registrations ---------------------------------------------------------------

// 0x140141db0: clear the vector at +0x1b0 (same as 0x14001f970 with another offset
// and the array deleter 0x14001eef0). VectorClassLayout is at +0x1b0: vector pointer
// at +0x1b8, capacity at +0x1c0, flags at +0x1c4.
struct Vector_Owner_1b0_JG {
    std::uint8_t Pad0[0x1b0];
    statics::VectorClassLayout Vector_1b0;
};
static_assert(offsetof(Vector_Owner_1b0_JG, Vector_1b0) == 0x1b0);

namespace {
void Clear_Vector_Class_At_1b0(void* self) {
    statics::Clear_Vector_Class<0x14001eef0>(
        &static_cast<Vector_Owner_1b0_JG*>(self)->Vector_1b0);
}
}  // namespace

REIMPL_REPLACE(0x140141db0, Clear_Vector_Class_At_1b0);
REIMPL_REPLACE(0x14002bee0, Kick_Players_Of_Category_On_Singleton_718f0);
REIMPL_REPLACE(0x14006de30, Call_Empty_Text_Mode_3);
REIMPL_REPLACE(0x14013d4e0, leaf::Bump_Slot_B_Then_Tail_14017fc70);
REIMPL_REPLACE(0x1401b5cf0, Render_Terrain_Blends_Variant_1401b9770);
REIMPL_REPLACE(0x140236d10, (statics::Call_Then_Call<0x140236d40, 0x1402377f0>));
REIMPL_REPLACE(0x140347b20, Dispatch_Table72_Slot16);
REIMPL_REPLACE(0x14038f750, (statics::Forward_To_Field<0x2a0, 0x1402640d0>));
REIMPL_REPLACE(0x1403a04a0, leaf::Forward_To_Child_100_Plus8_Via_14037ce30);
REIMPL_REPLACE(0x1403a6b30, Notify_Child_If_Flag_38_Via_1403c1f90);
REIMPL_REPLACE(0x1403a7b30, Fade_With_Inverse_Ratio_Via_1402654f0);
REIMPL_REPLACE(0x1403a8120, Forward_Float_To_Object_2a0);

// Entry points for the callers in other groups that still forward to these
// addresses (the orchestrator rewrites them to these names).
namespace leaf {
std::uint8_t Bump_Slot_B_Then_Tail_14017fc70(std::uint64_t p1, std::uint64_t p2, std::uint64_t p3,
                                             std::uint64_t p4) {
    return ::Bump_Slot_B_Then_Tail_14017fc70(p1, p2, p3, p4);
}
std::uintptr_t Forward_To_Child_100_Plus8_Via_14037ce30(void* first, void* self) {
    return ::Forward_To_Child_100_Plus8_Via_14037ce30(first, self);
}
}  // namespace leaf

namespace leaf {void Notify_Child_If_Flag_38_Via_1403c1f90_Entry(void* self,std::int32_t player){::Notify_Child_If_Flag_38_Via_1403c1f90(self,player);}}
