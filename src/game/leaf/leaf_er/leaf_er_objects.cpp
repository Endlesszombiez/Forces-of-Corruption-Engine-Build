#include "game/ui/tooltip.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/text/font_manager.hpp"
// Leaf group er: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <new>
#include <xmmintrin.h>

#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_er/leaf_api_er.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"

namespace leaf_er {
namespace {

// ---- 0x1403a8820 -----------------------------------------------------------
// Original name unknown. Sets dword +0x18 of the GUI data pack held at +0x1b0 of
// the owner. A zero value only clears an existing pack. A nonzero value creates
// the pack first when there is none: a 0x38-byte allocation built by the
// GUIDataPackClass constructor (0x140564ed0). A failed allocation stores null and
// then writes through it, as the original does.
struct PackOwner {
    std::uint8_t Unknown00[0x1b0];
    GUIDataPackClass* Pack_1B0;
};
static_assert(offsetof(PackOwner, Pack_1B0) == 0x1b0);

void Set_Pack_Field_18(void* owner_void, std::int32_t value) {
    auto* owner = static_cast<PackOwner*>(owner_void);
    if (value == 0) {
        if (owner->Pack_1B0 != nullptr) {
            owner->Pack_1B0->Field_18 = 0;
        }
        return;
    }
    if (owner->Pack_1B0 == nullptr) {
        void* raw = reimpl::call<void*>(0x140769c58, std::size_t{0x38});
        owner->Pack_1B0 = (raw != nullptr) ? new (raw) GUIDataPackClass() : nullptr;
    }
    owner->Pack_1B0->Field_18 = value;
}

// ---- 0x1403ac210 -----------------------------------------------------------
// Original name unknown. Clears the byte at +0x5c of the ticket that
// collision::Collision_Last_Ticket returns for the object at +0xa8 of the owner,
// then does the same for the object at +0x2b0, unless that object's byte at +0x348
// is 0xff or it has no object at +0xa8. The lookup is made twice per object and
// the write goes through the second result, as in the original.
struct TicketLinked {
    std::uint8_t Unknown00[0xa8];
    void* Object_A8;
    std::uint8_t Unknown_B0[0x348 - 0xb0];
    std::uint8_t Flag_348;
};
static_assert(offsetof(TicketLinked, Object_A8) == 0xa8);
static_assert(offsetof(TicketLinked, Flag_348) == 0x348);

struct TicketOwner {
    std::uint8_t Unknown00[0xa8];
    void* Object_A8;
    std::uint8_t Unknown_B0[0x2b0 - 0xb0];
    TicketLinked* Linked_2B0;
};
static_assert(offsetof(TicketOwner, Object_A8) == 0xa8);
static_assert(offsetof(TicketOwner, Linked_2B0) == 0x2b0);

struct Ticket {
    std::uint8_t Unknown00[0x5c];
    std::uint8_t Flag_5C;
};
static_assert(offsetof(Ticket, Flag_5C) == 0x5c);

void Clear_Ticket_Flag(void* object) {
    if (collision::Collision_Last_Ticket(object) != nullptr) {
        static_cast<Ticket*>(collision::Collision_Last_Ticket(object))->Flag_5C = 0;
    }
}

void Clear_Ticket_Flags(void* owner_void) {
    auto* owner = static_cast<TicketOwner*>(owner_void);
    if (owner->Object_A8 != nullptr) {
        Clear_Ticket_Flag(owner->Object_A8);
    }
    TicketLinked* linked = owner->Linked_2B0;
    if (linked != nullptr && linked->Flag_348 != 0xff && linked->Object_A8 != nullptr) {
        Clear_Ticket_Flag(linked->Object_A8);
    }
}

// ---- 0x1403ae420 -----------------------------------------------------------
// Original name unknown. Stores a three-dword vector, a float and an int into the
// record at +0x48 of the owner. The float is stored as its bits (it arrives in
// xmm2); the vector is copied as raw dwords.
struct Record48Owner {
    std::uint8_t Unknown00[0x48];
    std::uint32_t Dword_48;
    std::uint32_t Dword_4C;
    std::uint32_t Dword_50;
    std::uint32_t Dword_54;
    std::uint32_t Dword_58;
    std::uint32_t Dword_5C;
    std::uint32_t Dword_60;
    std::uint32_t Dword_64;
};
static_assert(offsetof(Record48Owner, Dword_48) == 0x48);
static_assert(offsetof(Record48Owner, Dword_50) == 0x50);
static_assert(offsetof(Record48Owner, Dword_54) == 0x54);
static_assert(offsetof(Record48Owner, Dword_58) == 0x58);
static_assert(offsetof(Record48Owner, Dword_60) == 0x60);
static_assert(offsetof(Record48Owner, Dword_64) == 0x64);

void Store_Vector3_Float_Int(void* owner_void, const std::uint32_t* vector, float value,
                             std::int32_t number) {
    auto* owner = static_cast<Record48Owner*>(owner_void);
    owner->Dword_48 = vector[0];
    owner->Dword_4C = vector[1];
    owner->Dword_50 = vector[2];
    owner->Dword_54 = std::bit_cast<std::uint32_t>(value);
    owner->Dword_58 = static_cast<std::uint32_t>(number);
}

// ---- 0x1403ae8b0 -----------------------------------------------------------
// Original name unknown. Copies two three-dword vectors and one dword into the
// record at +0x48 of the owner (the first vector to +0x48, the second to +0x54,
// the dword to +0x60).
void Store_Two_Vector3_Dword(void* owner_void, const std::uint32_t* first,
                             const std::uint32_t* second, std::uint32_t value) {
    auto* owner = static_cast<Record48Owner*>(owner_void);
    owner->Dword_48 = first[0];
    owner->Dword_4C = first[1];
    owner->Dword_50 = first[2];
    owner->Dword_54 = second[0];
    owner->Dword_58 = second[1];
    owner->Dword_5C = second[2];
    owner->Dword_60 = value;
}

// ---- 0x1403aedc0 -----------------------------------------------------------
// Original name unknown. Like 0x1403ae8b0, but the fourth argument is a float
// (xmm3) stored at +0x60 as its bits, and the fifth argument (on the stack) is
// stored at +0x64.
void Store_Two_Vector3_Float_Dword(void* owner_void, const std::uint32_t* first,
                                   const std::uint32_t* second, float value,
                                   std::uint32_t last) {
    auto* owner = static_cast<Record48Owner*>(owner_void);
    owner->Dword_48 = first[0];
    owner->Dword_4C = first[1];
    owner->Dword_50 = first[2];
    owner->Dword_54 = second[0];
    owner->Dword_58 = second[1];
    owner->Dword_5C = second[2];
    owner->Dword_60 = std::bit_cast<std::uint32_t>(value);
    owner->Dword_64 = last;
}

// ---- 0x1403b1a60 -----------------------------------------------------------
// Original name unknown. Creates two handles through 0x140260cc0 from the
// globals at 0x140b0a130 (object), 0x140b15c70 / 0x140b15c98 (addresses) and the
// ints at 0x140b15c90 / 0x140b15cb8. Each call passes three zero bytes and the float
// 1.0 (from .rdata 0x1407ffaf8) as its last argument. The handles go to +0xc0 and
// +0xc8 of the owner.
struct HandleOwner {
    std::uint8_t Unknown00[0xc0];
    void* Handle_C0;
    void* Handle_C8;
};
static_assert(offsetof(HandleOwner, Handle_C0) == 0xc0);
static_assert(offsetof(HandleOwner, Handle_C8) == 0xc8);

void Init_Two_Handles(void* owner_void) {engine::ui::Initialize_Tooltip_Fonts(owner_void);}

// ---- 0x1403bbd00 -----------------------------------------------------------
// Original name unknown. Looks up two objects by the ids at +0x1d0 and +0x1d4 in
// the registry at +0x18 (collision::Find_Object_By_Id). For each object with a
// flag owner at +0x2a0, leaf::Set_Flag_Pair gets that owner and the inverted flag.
struct IdOwner {
    std::uint8_t Unknown00[0x18];
    void* Registry_18;
    std::uint8_t Unknown_20[0x1d0 - 0x20];
    std::uint32_t Id_1D0;
    std::uint32_t Id_1D4;
};
static_assert(offsetof(IdOwner, Registry_18) == 0x18);
static_assert(offsetof(IdOwner, Id_1D0) == 0x1d0);
static_assert(offsetof(IdOwner, Id_1D4) == 0x1d4);

struct FlagOwnerHolder {
    std::uint8_t Unknown00[0x2a0];
    void* Flag_Owner_2A0;
};
static_assert(offsetof(FlagOwnerHolder, Flag_Owner_2A0) == 0x2a0);

void Set_Flag_Pairs_By_Id(void* owner_void, std::uint8_t flag) {
    auto* owner = static_cast<IdOwner*>(owner_void);
    const std::uint8_t inverted = static_cast<std::uint8_t>(flag ^ 1);
    void* found = collision::Find_Object_By_Id(owner->Registry_18, owner->Id_1D0);
    if (found != nullptr && static_cast<FlagOwnerHolder*>(found)->Flag_Owner_2A0 != nullptr) {
        leaf::Set_Flag_Pair(static_cast<FlagOwnerHolder*>(found)->Flag_Owner_2A0, inverted);
    }
    found = collision::Find_Object_By_Id(owner->Registry_18, owner->Id_1D4);
    if (found != nullptr && static_cast<FlagOwnerHolder*>(found)->Flag_Owner_2A0 != nullptr) {
        leaf::Set_Flag_Pair(static_cast<FlagOwnerHolder*>(found)->Flag_Owner_2A0, inverted);
    }
}

// ---- 0x1403bd7b0 -----------------------------------------------------------
// Original name unknown. Asks slot 28 (vtable +0xe0) of the object at the global
// 0x140b15418 for an int. Returns 0x1403bd840 of the seven arguments when that
// int is 1, and 0x1403bded0 of the same arguments otherwise. Both return a 64-bit
// value that this function returns unchanged. The last three arguments are bytes
// passed on the stack.
std::uint64_t Dispatch_By_Global_Mode(void* a, void* b, std::uint8_t c, std::uint8_t d,
                                      std::uint8_t e, std::uint8_t f, std::uint8_t g) {
    void* global = *engine::modes::Manager_Field<void*,0x38>();
    void** vtable = *static_cast<void***>(global);
    const auto slot28 = reinterpret_cast<std::int32_t (*)(void*)>(vtable[28]);
    if (slot28(global) == 1) {
        return static_cast<std::uint64_t>(leaf::Apply_Formation_ZQ(a, b, c, d, e, f, g));
    }
    return static_cast<std::uint64_t>(leaf::Place_Objects_On_Grid_WQ(a, b, c, d, e, f, g));
}

// ---- 0x1403bfb10 -----------------------------------------------------------
// Original name unknown. Replaces the pointer vector at +0xe8 of the owner with
// the one returned by 0x1403bee10 (which takes the entry rdx as well). When the
// flag byte is zero, each element is passed to gameobject::Set_Light_Effect_State
// with state 0. The count is read from the vector on each pass.
struct PointerVector {
    void** Begin;
    void** End;
    void** Capacity;
};
static_assert(offsetof(PointerVector, End) == 0x8);

struct PointerVectorOwner {
    std::uint8_t Unknown00[0xe8];
    PointerVector* Vector_E8;
};
static_assert(offsetof(PointerVectorOwner, Vector_E8) == 0xe8);

void Set_Light_State_For_Vector(void* owner_void, std::uintptr_t rdx_value, std::uint8_t flag) {
    auto* owner = static_cast<PointerVectorOwner*>(owner_void);
    owner->Vector_E8 = static_cast<PointerVector*>(
        static_cast<void*>(leaf::Get_Key_Vector_UB(owner_void, rdx_value)));
    for (std::int32_t index = 0;
         index < static_cast<std::int32_t>(owner->Vector_E8->End - owner->Vector_E8->Begin);
         ++index) {
        if (flag == 0) {
            gameobject::Set_Light_Effect_State(
                static_cast<GameObjectClass*>(owner->Vector_E8->Begin[index]), 0);
        }
    }
}

// Native header movement3c17d0 now lives in foundation/nested_pointer_vectors.cpp.
// ---- 0x1403c26c0 -----------------------------------------------------------
// Original name unknown. Scales the three floats at the second argument (when it
// is not null) by 1 + (g - 1) * scale, where g is the float global at 0x140b169ec
// (read at run time) and scale is the float at +0x44 of the owner.
struct ScaleOwner {
    std::uint8_t Unknown00[0x44];
    float Scale_44;
};
static_assert(offsetof(ScaleOwner, Scale_44) == 0x44);

#pragma float_control(precise,on,push)
#pragma float_control(except,on)
__declspec(noinline) void Scale_Three_Floats(void* owner_void, float* values) {
    if (values == nullptr) {
        return;
    }
    auto* owner = static_cast<ScaleOwner*>(owner_void);
    const __m128 one = _mm_set_ss(1.0f);
    __m128 factor = _mm_sub_ss(_mm_load_ss(engine::config::Game_Constants_Field<float,0x11ec>()),one);
    factor = _mm_mul_ss(factor,_mm_load_ss(&owner->Scale_44));
    factor = _mm_add_ss(factor,one);
    const __m128 first = _mm_mul_ss(factor,_mm_load_ss(values));
    const __m128 second = _mm_mul_ss(factor,_mm_load_ss(values+1));
    const __m128 third = _mm_mul_ss(factor,_mm_load_ss(values+2));
    _mm_store_ss(values,first);
    _mm_store_ss(values+1,second);
    _mm_store_ss(values+2,third);
}
#pragma float_control(pop)

// ---- 0x1403c3510 -----------------------------------------------------------
// Original name unknown. When the byte at +0x48 of the owner is set, builds a
// two-float pair from the arguments (scaled by 1000 and by the float global at
// 0x140b159c4) and passes it to 0x1403c3210 with the owner. Returns true when it
// did so. The original's pair is (scale * (x * 1000), -(y * 1000) * scale), with
// the multiplications in that order.
struct FlagOwner48 {
    std::uint8_t Unknown00[0x48];
    std::uint8_t Flag_48;
};
static_assert(offsetof(FlagOwner48, Flag_48) == 0x48);

bool Call_With_Scaled_Pair(void* owner_void, float x, float y) {
    auto* owner = static_cast<FlagOwner48*>(owner_void);
    if (owner->Flag_48 == 0) {
        return false;
    }
    const float scale = *engine::config::Game_Constants_Field<float,0x1c4>();
    float pair[2];
    pair[0] = scale * (x * 1000.0f);
    pair[1] = (-(y * 1000.0f)) * scale;
    reimpl::call<void>(0x1403c3210, owner_void, pair);
    return true;
}

// ---- 0x1403c3bb0 -----------------------------------------------------------
// Original name unknown. When the pointer at +0x18 is set, calls 0x1403c3bf0 with
// the owner and the entry edx (only when the int at +0x44 is 1 or 2), then
// 0x1403c3590 with the owner.
struct ModeOwner {
    std::uint8_t Unknown00[0x18];
    void* Object_18;
    std::uint8_t Unknown_20[0x44 - 0x20];
    std::int32_t Mode_44;
};
static_assert(offsetof(ModeOwner, Object_18) == 0x18);
static_assert(offsetof(ModeOwner, Mode_44) == 0x44);

void Refresh_When_Mode_1_Or_2(void* owner_void, std::int32_t entry_edx) {
    auto* owner = static_cast<ModeOwner*>(owner_void);
    if (owner->Object_18 == nullptr) {
        return;
    }
    if (static_cast<std::uint32_t>(owner->Mode_44) - 1u < 2u) {
        leaf::Update_Zoom_Transition_UZ(owner_void, entry_edx);
    }
    leaf::Update_Camera_Transform_LS(owner_void);
}

// ---- 0x1403caab0 -----------------------------------------------------------
// Original name unknown. Copies the dword at +0x212c to +0x2180 and the dword at
// +0x2130 to +0x2184, then sets the word at +0x2188 to 1.
struct CopyOwner {
    std::uint8_t Unknown00[0x212c];
    std::uint32_t Dword_212C;
    std::uint32_t Dword_2130;
    std::uint8_t Unknown_2134[0x2180 - 0x2134];
    std::uint32_t Dword_2180;
    std::uint32_t Dword_2184;
    std::uint16_t Word_2188;
};
static_assert(offsetof(CopyOwner, Dword_212C) == 0x212c);
static_assert(offsetof(CopyOwner, Dword_2180) == 0x2180);
static_assert(offsetof(CopyOwner, Word_2188) == 0x2188);

// eax holds the +0x2130 dword at the ret (a caller tail-jumps here).
std::uint32_t Copy_Dword_Pair_And_Set_Word(void* owner_void) {
    auto* owner = static_cast<CopyOwner*>(owner_void);
    owner->Dword_2180 = owner->Dword_212C;
    const std::uint32_t second = static_cast<std::uint32_t>(owner->Dword_2130);
    owner->Dword_2184 = owner->Dword_2130;
    owner->Word_2188 = 1;
    return second;
}

}  // namespace

void Scale_Three_Floats_Entry(void* owner, float* values) {
    Scale_Three_Floats(owner,values);
}

}  // namespace leaf_er

REIMPL_REPLACE(0x1403a8820, leaf_er::Set_Pack_Field_18);
REIMPL_REPLACE(0x1403ac210, leaf_er::Clear_Ticket_Flags);
REIMPL_REPLACE(0x1403ae420, leaf_er::Store_Vector3_Float_Int);
REIMPL_REPLACE(0x1403ae8b0, leaf_er::Store_Two_Vector3_Dword);
REIMPL_REPLACE(0x1403aedc0, leaf_er::Store_Two_Vector3_Float_Dword);
REIMPL_REPLACE(0x1403b1a60, leaf_er::Init_Two_Handles);
REIMPL_REPLACE(0x1403bbd00, leaf_er::Set_Flag_Pairs_By_Id);
REIMPL_REPLACE(0x1403bd7b0, leaf_er::Dispatch_By_Global_Mode);
REIMPL_REPLACE(0x1403bfb10, leaf_er::Set_Light_State_For_Vector);

REIMPL_REPLACE(0x1403c26c0, leaf_er::Scale_Three_Floats);
REIMPL_REPLACE(0x1403c3510, leaf_er::Call_With_Scaled_Pair);
REIMPL_REPLACE(0x1403c3bb0, leaf_er::Refresh_When_Mode_1_Or_2);
REIMPL_REPLACE(0x1403caab0, leaf_er::Copy_Dword_Pair_And_Set_Word);
