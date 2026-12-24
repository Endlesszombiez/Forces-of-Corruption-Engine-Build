#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/video/playback.hpp"
#include "game/gameobject/definition_scale.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/config/production.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
// Leaf group k: small original routines whose owning classes are unknown.
// Each struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown; each function is
// named by what it does.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"

// Recovered in leaf_a (string_hash.cpp, 0x14011f9c0); the first argument is unused.
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string* name);

namespace {

// Global values are read at run time: the game writes them (they live in
// .data/.bss, not in the image's constants).
inline std::int32_t Global_Int32(std::uintptr_t va) {
    return *reimpl::at<std::int32_t>(va);
}

inline float Global_Float(std::uintptr_t va) {
    return *reimpl::at<float>(va);
}

// ---- 0x1402ac9c0 ----------------------------------------------------------
// Element lookup in a singly linked list with a one-entry cache: the list
// remembers its current node (+0x78) and that node's index (+0x70). Index+1
// advances from the cached node, the cached index is reused as is, and any
// other index restarts at the head (+0x48). Returns the node's +0x18 pointer
// minus 0x18, or null when the index is out of range or that pointer is null.
struct CachedListNode {
    std::uint8_t Pad0[0x8];
    CachedListNode* Next_08;
    std::uint8_t Pad10[0x8];
    std::uintptr_t Element_18;
};
static_assert(offsetof(CachedListNode, Next_08) == 0x8);
static_assert(offsetof(CachedListNode, Element_18) == 0x18);

struct CachedList {
    std::uint8_t Pad0[0x48];
    CachedListNode* Head_48;
    std::uint8_t Pad50[0x18];
    std::int32_t Count_68;
    std::uint8_t Pad6c[0x4];
    std::int32_t Index_70;
    std::uint8_t Pad74[0x4];
    CachedListNode* Current_78;
};
static_assert(offsetof(CachedList, Head_48) == 0x48);
static_assert(offsetof(CachedList, Count_68) == 0x68);
static_assert(offsetof(CachedList, Index_70) == 0x70);
static_assert(offsetof(CachedList, Current_78) == 0x78);

void* Cached_List_Element_At(void* self, std::int32_t index) {
    auto* list = static_cast<CachedList*>(self);
    if (index < 0 || index >= list->Count_68) {
        return nullptr;
    }
    // 32-bit lea: the increment wraps.
    const auto next_index = static_cast<std::int32_t>(static_cast<std::uint32_t>(list->Index_70) + 1u);
    if (index == next_index) {
        list->Index_70 = next_index;
        list->Current_78 = list->Current_78->Next_08;
    } else if (index != list->Index_70) {
        list->Current_78 = list->Head_48;
        list->Index_70 = 0;
        for (std::int32_t i = 0; i < index; ++i) {
            list->Current_78 = list->Current_78->Next_08;
            list->Index_70 = i + 1;
        }
    }
    const std::uintptr_t element = list->Current_78->Element_18;
    if (element == 0) {
        return nullptr;
    }
    return reinterpret_cast<void*>(element - 0x18);
}
REIMPL_REPLACE(0x1402ac9c0, Cached_List_Element_At);

// ---- 0x1402cbb80 ----------------------------------------------------------
// Resets a state block (original name unknown). When the global byte at
// 0x140a28c30 is set, calls 0x14044cb60 or 0x14044b6f0 (with 0.5f) on the
// global at 0x140a28c10, chosen by the byte at +0x98 of the manager at
// 0x140b15418. Then, when the dword at +0x37c is 4, sets two globals to 1 and
// 5; calls 0x14049b5c0 on the block; and clears its fields. The -1 at +0x380
// is compared after that call and stored only when it differs.
struct StateManager {
    std::uint8_t Pad0[0x98];
    std::uint8_t Flag_98;
};
static_assert(offsetof(StateManager, Flag_98) == 0x98);

struct StateBlock {
    std::uint8_t Pad0[0x348];
    std::uint8_t Byte_348;
    std::uint8_t Pad349[0x1];
    std::uint16_t Word_34a;
    std::uint8_t Pad34c[0x2];
    std::uint8_t Byte_34e;
    std::uint8_t Bytes_34f[0x2];  // unaligned 16-bit field, zeroed as two bytes
    std::uint8_t Pad351[0x3];
    std::int32_t Dword_354;
    std::uint64_t Qword_358;
    std::uint64_t Qword_360;
    std::uint8_t Pad368[0x14];
    std::int32_t Dword_37c;
    std::int32_t Dword_380;
    std::uint8_t Pad384[0x4];
    std::uint64_t Qword_388;
};
static_assert(offsetof(StateBlock, Byte_348) == 0x348);
static_assert(offsetof(StateBlock, Word_34a) == 0x34a);
static_assert(offsetof(StateBlock, Byte_34e) == 0x34e);
static_assert(offsetof(StateBlock, Bytes_34f) == 0x34f);
static_assert(offsetof(StateBlock, Dword_354) == 0x354);
static_assert(offsetof(StateBlock, Qword_358) == 0x358);
static_assert(offsetof(StateBlock, Qword_360) == 0x360);
static_assert(offsetof(StateBlock, Dword_37c) == 0x37c);
static_assert(offsetof(StateBlock, Dword_380) == 0x380);
static_assert(offsetof(StateBlock, Qword_388) == 0x388);

void Reset_State_Block(void* self) {
    auto* block = static_cast<StateBlock*>(self);
    if (*engine::ui::Modal_Field<std::uint8_t,0x20>() != 0) {
        void* global = engine::ui::Modal_State();
        auto* manager = *engine::modes::Manager_Field<StateManager*,0x38>();
        if (manager->Flag_98 == 0) {
            leaf::Restart_Modal_Rectangles_PA(global);
        } else {
            leaf::Timer_Apply_Pending_Scaled_Value(global, 0.5f);  // 0x1408007c0
        }
    }
    if (block->Dword_37c == 4) {
        *audio::Primary_Sound_Manager_Field<std::uint8_t,0x80>() = 1;
        *audio::Primary_Sound_Manager_Field<std::int32_t,0x84>() = 5;
    }
    leaf::End_Cinematic_Mode(block);

    block->Word_34a = 0;
    block->Byte_348 = 0;
    block->Dword_37c = 0;
    block->Dword_354 = 0;
    block->Qword_388 = 0;
    block->Qword_358 = 0;
    block->Qword_360 = 0;
    block->Bytes_34f[0] = 0;
    block->Bytes_34f[1] = 0;
    block->Byte_34e = 1;
    if (block->Dword_380 != -1) {
        block->Dword_380 = -1;
    }
}
REIMPL_REPLACE(0x1402cbb80, Reset_State_Block);

// ---- 0x1402d1fb0 and 0x140320d20 -------------------------------------------
// Element of a pointer vector (begin/end pointers at +0x50/+0x58 for
// 0x1402d1fb0, at +0x48/+0x50 for 0x140320d20). The index is taken as an
// unsigned 32-bit value and compared unsigned with the element count; out of
// range gives null.
struct PointerVectorAt48 {
    std::uint8_t Pad0[0x48];
    void** Begin_48;
    void** End_50;
};
static_assert(offsetof(PointerVectorAt48, Begin_48) == 0x48);
static_assert(offsetof(PointerVectorAt48, End_50) == 0x50);

void* Pointer_Vector_48_Element(void* self, std::int32_t index) {
    auto* owner = static_cast<PointerVectorAt48*>(self);
    return foundation::Pointer_Vector_Element_Or_Null(owner->Begin_48, owner->End_50, index);
}
REIMPL_REPLACE(0x140320d20, Pointer_Vector_48_Element);

// ---- 0x1403207c0 ----------------------------------------------------------
// Clears two dword globals and one qword global (original name unknown).
// Leaves rax at zero as the original does; no caller relies on it (void).
void Clear_Three_Globals_A171F0() {
    *reinterpret_cast<std::int32_t*>(&audio::SFX_Conversation_Phase()) = 0;
    *audio::SFX_Conversation_Field<std::int32_t,0x0>() = 0;
    *audio::SFX_Conversation_Field<std::uint64_t,0x8>() = 0;
}
REIMPL_REPLACE(0x1403207c0, Clear_Three_Globals_A171F0);

// ---- 0x140322780 ----------------------------------------------------------
// Calls 0x140321830 on the global object at 0x140b2b300 with flag 1, then
// clears three globals (original name unknown).
void Clear_Global_Block_B2B300() {
    leaf::Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(), std::uint8_t{1});
    *reinterpret_cast<std::int32_t*>(&audio::Speech_Conversation_Phase()) = 0;
    *audio::Speech_Conversation_Field<std::int32_t,0x0>() = 0;
    *audio::Speech_Conversation_Field<std::uint64_t,0x8>() = 0;
}
REIMPL_REPLACE(0x140322780, Clear_Global_Block_B2B300);

// ---- 0x140331c40 ----------------------------------------------------------
// Tree lookup (original name unknown). The key comes from 0x140200ad0 applied
// to the second argument; the tree lives at this+8 and its header node
// pointer is at this+0x10. 0x14011f9c0 and 0x14011f570 do the search; the
// found node's +8 link is followed, falling back to the header. Returns the
// qword at node+0x30, or zero when the header is reached.
struct TreeHeadOwner {
    std::uint8_t Pad0[0x8];
    std::uint8_t Tree_08[0x8];  // address (this+8) passed to the tree helpers
    std::uintptr_t Header_10;
};
static_assert(offsetof(TreeHeadOwner, Tree_08) == 0x8);
static_assert(offsetof(TreeHeadOwner, Header_10) == 0x10);

std::uint64_t Tree_Find_Value_Or_Zero(void* self, const void* key_source) {
    auto* owner = static_cast<TreeHeadOwner*>(self);
    const auto key = reinterpret_cast<std::uintptr_t>(leaf::Uppercase_Thread_String_UB(key_source));
    const auto hash = static_cast<std::uintptr_t>(
        Name_Hash_Schrage(reinterpret_cast<std::uintptr_t>(owner->Tree_08), reinterpret_cast<const std::string*>(key)));
    std::uint8_t out[16];
    const auto* found = static_cast<std::uintptr_t*>(leaf::Find_String_Hash_Position_KO(static_cast<void*>(owner->Tree_08), out, reinterpret_cast<const void*>(key), hash));
    std::uintptr_t node = found[1];
    if (node == 0) {
        node = owner->Header_10;
    }
    if (node == owner->Header_10) {
        return 0;
    }
    return *reinterpret_cast<std::uint64_t*>(node + 0x30);
}
REIMPL_REPLACE(0x140331c40, Tree_Find_Value_Or_Zero);

// ---- 0x14034be00 ----------------------------------------------------------
// The owner's std::string vector at +0x80 -> +0x58/+0x60 (32-byte elements).
// Returns the c_str() of the element at the index, or null when the index is
// out of range or the string is empty.
struct StringSpan {
    std::uint8_t Pad0[0x58];
    std::string* Begin_58;
    std::string* End_60;
};
static_assert(offsetof(StringSpan, Begin_58) == 0x58);
static_assert(offsetof(StringSpan, End_60) == 0x60);
static_assert(sizeof(std::string) == 0x20);

struct StringSpanOwner {
    std::uint8_t Pad0[0x80];
    StringSpan* Span_80;
};
static_assert(offsetof(StringSpanOwner, Span_80) == 0x80);

const char* Nonempty_String_At(void* self, std::int32_t index) {
    auto* owner = static_cast<StringSpanOwner*>(self);
    StringSpan* span = owner->Span_80;
    if (span == nullptr) {
        return nullptr;
    }
    const auto count = (reinterpret_cast<std::intptr_t>(span->End_60) - reinterpret_cast<std::intptr_t>(span->Begin_58)) >> 5;
    // Index is zero-extended and compared unsigned: negative values fail.
    const auto position = static_cast<std::uint64_t>(static_cast<std::uint32_t>(index));
    if (position >= static_cast<std::uint64_t>(count)) {
        return nullptr;
    }
    std::string* item = span->Begin_58 + position;
    if (item->size() == 0) {
        return nullptr;
    }
    // c_str() is the inline buffer below 16 characters of capacity, the heap
    // pointer otherwise: the same choice the original makes.
    return item->c_str();
}
REIMPL_REPLACE(0x14034be00, Nonempty_String_At);

// ---- 0x140371230 ----------------------------------------------------------
// Asks the object's vtable slot 2 for a child with id 6. A non-null child goes
// to 0x140400370 (child, self, obj), which returns a float. Otherwise returns
// the uint32 at +0x890 of self, converted to float, times the global at
// 0x140b15920 (original name unknown).
struct Value890Owner {
    std::uint8_t Pad0[0x890];
    std::uint32_t Value_890;
};
static_assert(offsetof(Value890Owner, Value_890) == 0x890);

float Slot2_Child_Or_Scaled_890(void* self, void* obj) {
    auto* owner = static_cast<Value890Owner*>(self);
    if (obj != nullptr) {
        using SlotFn = void* (*)(void*, std::int32_t);
        void** vtable = *static_cast<void***>(obj);
        void* child = reinterpret_cast<SlotFn>(vtable[2])(obj, 6);
        if (child != nullptr) {
            return static_cast<float>(leaf::Compute_Production_Price_UC(child, self, obj));
        }
    }
    return static_cast<float>(owner->Value_890) * engine::config::Current_Production_Configuration().Speed_Factor;
}
REIMPL_REPLACE(0x140371230, Slot2_Child_Or_Scaled_890);

// ---- 0x140372440 ----------------------------------------------------------
// Original name unknown. Returns the float at +0x3a0 times a factor. The
// factor is 1.0f when the byte at +1 of the sub-object at +0x790 has bit 0
// set. Otherwise it starts at 1.0f and is set from the manager's slot 0xe0
// result (mode 2, 1 or 0 use three globals; other values keep 1.0f), then
// multiplied by the global at 0x140a28568. With no manager the mode is the
// dword at 0x140b153fc.
struct ModeSub {
    std::uint8_t Pad0[0x1];
    std::uint8_t Flags_1;
};
static_assert(offsetof(ModeSub, Flags_1) == 0x1);

struct ModeOwner {
    std::uint8_t Pad0[0x3a0];
    float Value_3a0;
    std::uint8_t Pad3a4[0x790 - 0x3a4];
    ModeSub* Sub_790;
};
static_assert(offsetof(ModeOwner, Value_3a0) == 0x3a0);
static_assert(offsetof(ModeOwner, Sub_790) == 0x790);

float Scaled_Field_3A0_By_Mode(void* self) {
    auto* owner = static_cast<ModeOwner*>(self);
    float factor = 1.0f;  // 0x1407ffaf8, read-only constant
    if ((owner->Sub_790->Flags_1 & 1) == 0) {
        void* manager = *engine::modes::Manager_Field<void*,0x38>();
        std::int32_t mode;
        if (manager != nullptr) {
            using ModeFn = std::int32_t (*)(void*);
            void** vtable = *static_cast<void***>(manager);
            mode = reinterpret_cast<ModeFn>(vtable[0xe0 / 8])(manager);
        } else {
            mode = (*engine::modes::Manager_Field<std::int32_t,0x1c>());
        }
        if (mode == 2) {
            factor = (*engine::config::Game_Constants_Field<float,0x15c0>());
        } else if (mode == 1) {
            factor = (*engine::config::Game_Constants_Field<float,0x15c4>());
        } else if (mode == 0) {
            factor = (*engine::config::Game_Constants_Field<float,0x15bc>());
        }
        factor *= engine::gameobject::Definition_Scale();
    }
    return factor * owner->Value_3a0;
}
REIMPL_REPLACE(0x140372440, Scaled_Field_3A0_By_Mode);

// ---- 0x1403733c0 ----------------------------------------------------------
// Returns an int32 chosen from self and an object (original name unknown):
// self+0x7c8 when the object is null or has no sub-object at +0xb8; else
// self+0x7cc when that sub-object's byte at +0x2c8 is 1; else the sub-object's
// dword at +0x228.
struct SubFlagBlock {
    std::uint8_t Pad0[0x228];
    std::int32_t Value_228;
    std::uint8_t Pad22c[0x2c8 - 0x22c];
    std::uint8_t Flag_2c8;
};
static_assert(offsetof(SubFlagBlock, Value_228) == 0x228);
static_assert(offsetof(SubFlagBlock, Flag_2c8) == 0x2c8);

struct SubFlagObject {
    std::uint8_t Pad0[0xb8];
    SubFlagBlock* Sub_b8;
};
static_assert(offsetof(SubFlagObject, Sub_b8) == 0xb8);

struct SubFlagOwner {
    std::uint8_t Pad0[0x7c8];
    std::int32_t Value_7c8;
    std::int32_t Value_7cc;
};
static_assert(offsetof(SubFlagOwner, Value_7c8) == 0x7c8);
static_assert(offsetof(SubFlagOwner, Value_7cc) == 0x7cc);

std::int32_t Int_From_Owner_Or_Object_Sub(void* self, void* obj) {
    auto* owner = static_cast<SubFlagOwner*>(self);
    if (obj == nullptr) {
        return owner->Value_7c8;
    }
    SubFlagBlock* sub = static_cast<SubFlagObject*>(obj)->Sub_b8;
    if (sub == nullptr) {
        return owner->Value_7c8;
    }
    if (sub->Flag_2c8 == 1) {
        return owner->Value_7cc;
    }
    return sub->Value_228;
}
REIMPL_REPLACE(0x1403733c0, Int_From_Owner_Or_Object_Sub);

// ---- 0x140373490 ----------------------------------------------------------
// Returns true when the owner's qword at +0x808 shares a bit with the object's
// qword mask at +0x1648; otherwise returns whether 0x1404c4e00 (on the owner's
// sub-object at +0x810) returns 1. A null object gives false.
struct MaskObject {
    std::uint8_t Pad0[0x1648];
    std::uint64_t Mask_1648;
};
static_assert(offsetof(MaskObject, Mask_1648) == 0x1648);

struct MaskOwner {
    std::uint8_t Pad0[0x808];
    std::uint64_t Flags_808;
    std::uint8_t Sub_810[0x8];  // address (this+0x810) passed to 0x1404c4e00
};
static_assert(offsetof(MaskOwner, Flags_808) == 0x808);
static_assert(offsetof(MaskOwner, Sub_810) == 0x810);

bool Flags_Mask_Test_Or_Call_810(void* self, void* obj) {
    if (obj == nullptr) {
        return false;
    }
    auto* owner = static_cast<MaskOwner*>(self);
    const std::uint64_t mask = static_cast<MaskObject*>(obj)->Mask_1648;
    if ((owner->Flags_808 & mask) != 0) {
        return true;
    }
    // The original passes obj (rdx) through as the key.
    return leaf::Pair_List_Contains_Key(static_cast<void*>(owner->Sub_810), obj);
}
REIMPL_REPLACE(0x140373490, Flags_Mask_Test_Or_Call_810);

// ---- 0x140373630 (leaf) ---------------------------------------------------
// Returns the float at +0x4e8 of self, divided by the count at +0x20 of the
// object's sub-object (+0x158) when that count is at least 1. A null object or
// sub-object, or a count below 1, gives the field unchanged.
struct PerCountOwner {
    std::uint8_t Pad0[0x4e8];
    float Value_4e8;
};
static_assert(offsetof(PerCountOwner, Value_4e8) == 0x4e8);

struct PerCountSub {
    std::uint8_t Pad0[0x20];
    std::int32_t Count_20;
};
static_assert(offsetof(PerCountSub, Count_20) == 0x20);

struct PerCountObject {
    std::uint8_t Pad0[0x158];
    PerCountSub* Sub_158;
};
static_assert(offsetof(PerCountObject, Sub_158) == 0x158);

}  // namespace

namespace leaf {

float Float_4E8_Per_Count_158(void* self, void* obj) {
    auto* owner = static_cast<PerCountOwner*>(self);
    if (obj != nullptr) {
        PerCountSub* sub = static_cast<PerCountObject*>(obj)->Sub_158;
        if (sub != nullptr) {
            const std::int32_t count = sub->Count_20;
            if (count >= 1) {
                return owner->Value_4e8 / static_cast<float>(count);
            }
        }
    }
    return owner->Value_4e8;
}

}  // namespace leaf
REIMPL_REPLACE(0x140373630, leaf::Float_4E8_Per_Count_158);

namespace {

// ---- 0x1403742c0 (leaf) ---------------------------------------------------
// Copies entry index of a 12-byte int32 triple table (+0x9a0, count at
// +0x9a8) into out and returns out. A negative or out-of-range index writes
// zeros instead.
struct Int32Triple {
    std::int32_t A;
    std::int32_t B;
    std::int32_t C;
};
static_assert(sizeof(Int32Triple) == 12);

struct TripleTableOwner {
    std::uint8_t Pad0[0x9a0];
    Int32Triple* Table_9a0;
    std::int32_t Count_9a8;
};
static_assert(offsetof(TripleTableOwner, Table_9a0) == 0x9a0);
static_assert(offsetof(TripleTableOwner, Count_9a8) == 0x9a8);

}  // namespace

namespace leaf {

void* Int_Triple_Table_Get(void* self, void* out, std::int32_t index) {
    auto* owner = static_cast<TripleTableOwner*>(self);
    auto* result = static_cast<Int32Triple*>(out);
    if (index >= 0 && index < owner->Count_9a8) {
        *result = owner->Table_9a0[index];
    } else {
        result->A = 0;
        result->B = 0;
        result->C = 0;
    }
    return out;
}
REIMPL_REPLACE(0x1403742c0, leaf::Int_Triple_Table_Get);

}  // namespace leaf

namespace {

// ---- 0x1403743f0 ----------------------------------------------------------
// Returns the dword at +0x9f8 of self when the global call 0x14028afb0 (on
// 0x140b153e0) is not 1 and that dword is positive; otherwise the dword at
// +0x9fc (original name unknown).
struct PairOwner9f8 {
    std::uint8_t Pad0[0x9f8];
    std::int32_t Value_9f8;
    std::int32_t Value_9fc;
};
static_assert(offsetof(PairOwner9f8, Value_9f8) == 0x9f8);
static_assert(offsetof(PairOwner9f8, Value_9fc) == 0x9fc);

std::int32_t Int32_9F8_Or_9FC(void* self) {
    auto* owner = static_cast<PairOwner9f8*>(self);
    const std::uint8_t flag = static_cast<std::uint8_t>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()));
    if (flag != 1 && owner->Value_9f8 > 0) {
        return owner->Value_9f8;
    }
    return owner->Value_9fc;
}
REIMPL_REPLACE(0x1403743f0, Int32_9F8_Or_9FC);

// ---- 0x14037bd50 ----------------------------------------------------------
// Finds the entry with Id_38 equal to id in the pointer vector at
// holder+0x18 -> +0x1a98/+0x1aa0 (null entries are skipped). Id zero gives
// null (original name unknown).
struct IdEntry {
    std::uint8_t Pad0[0x38];
    std::int32_t Id_38;
};
static_assert(offsetof(IdEntry, Id_38) == 0x38);

struct IdEntryList {
    std::uint8_t Pad0[0x1a98];
    IdEntry** Begin_1a98;
    IdEntry** End_1aa0;
};
static_assert(offsetof(IdEntryList, Begin_1a98) == 0x1a98);
static_assert(offsetof(IdEntryList, End_1aa0) == 0x1aa0);

struct IdEntryHolder {
    std::uint8_t Pad0[0x18];
    IdEntryList* List_18;
};
static_assert(offsetof(IdEntryHolder, List_18) == 0x18);

void* Find_Entry_By_Id_38(void* self, std::int32_t id) {
    if (id == 0) {
        return nullptr;
    }
    IdEntryList* list = static_cast<IdEntryHolder*>(self)->List_18;
    for (IdEntry** it = list->Begin_1a98; it != list->End_1aa0; ++it) {
        IdEntry* entry = *it;
        if (entry != nullptr && entry->Id_38 == id) {
            return entry;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14037bd50, Find_Entry_By_Id_38);

// ---- 0x140380ad0 and 0x140380b70 (leaf) -----------------------------------
// Ratio test: a field at +0x108 (0x140380ad0) or +0x100 (0x140380b70) is
// subtracted from the global dword at 0x140b0a320 (32-bit wrap); the result,
// as float, is divided by the global dword at 0x140b0a340 (as float). A
// negative field gives false. Otherwise returns limit > ratio, with the limit
// the float global at 0x140b27020 (0x140380ad0) or 0x140b27018 (0x140380b70).
struct RatioOwner {
    std::uint8_t Pad0[0x100];
    std::int32_t Value_100;
    std::uint8_t Pad104[0x4];
    std::int32_t Value_108;
};
static_assert(offsetof(RatioOwner, Value_100) == 0x100);
static_assert(offsetof(RatioOwner, Value_108) == 0x108);

bool Ratio_Field_Below_Limit(std::int32_t field, std::uintptr_t limit_va) {
    if (field < 0) {
        return false;
    }
    const auto diff = static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0>()) -
                                                static_cast<std::uint32_t>(field));
    const float ratio = static_cast<float>(diff) / static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    return *engine::config::Game_Constants_Offset<float>(limit_va) > ratio;
}

}  // namespace

namespace leaf {

bool Ratio_108_Below_Limit(void* self) {
    return Ratio_Field_Below_Limit(static_cast<RatioOwner*>(self)->Value_108, 0x11820);
}
REIMPL_REPLACE(0x140380ad0, leaf::Ratio_108_Below_Limit);

bool Ratio_100_Below_Limit(void* self) {
    return Ratio_Field_Below_Limit(static_cast<RatioOwner*>(self)->Value_100, 0x11818);
}
REIMPL_REPLACE(0x140380b70, leaf::Ratio_100_Below_Limit);

}  // namespace leaf

namespace {

// ---- 0x140385a70 ----------------------------------------------------------
// Takes v from 0x140385ae0(self) (float). Returns 0 when v is not above 0.
// Otherwise stores min(field at +0x28, v) back to +0x28 and returns
// min(1.0f, that value / v), or 0 when the ratio is below 0 (original name
// unknown).
struct ClampOwner {
    std::uint8_t Pad0[0x28];
    float Value_28;
};
static_assert(offsetof(ClampOwner, Value_28) == 0x28);

float Clamp_Field_28_By_Value(void* self) {
    auto* owner = static_cast<ClampOwner*>(self);
    const float value = static_cast<float>(leaf::Get_Modified_Mode_Value_RI(self));
    if (0.0f >= value) {
        return 0.0f;
    }
    // minss: dest < src ? dest : src (operands in the order of the instruction)
    const float field = owner->Value_28;
    const float clamped = (field < value) ? field : value;
    owner->Value_28 = clamped;
    const float ratio = clamped / value;
    if (0.0f > ratio) {
        return 0.0f;
    }
    const float one = 1.0f;  // 0x1407ffaf8, read-only constant
    return (one < ratio) ? one : ratio;
}
REIMPL_REPLACE(0x140385a70, Clamp_Field_28_By_Value);

// ---- 0x140397450 ----------------------------------------------------------
// Returns the int32 at +0x2f4 of the sub-object at +0xb8, or -1 when that
// sub-object is null (original name unknown).
struct Int2F4Block {
    std::uint8_t Pad0[0x2f4];
    std::int32_t Value_2f4;
};
static_assert(offsetof(Int2F4Block, Value_2f4) == 0x2f4);

struct Int2F4Owner {
    std::uint8_t Pad0[0xb8];
    Int2F4Block* Sub_b8;
};
static_assert(offsetof(Int2F4Owner, Sub_b8) == 0xb8);

std::int32_t Int32_2F4_Of_Sub_B8_Or_Minus1(void* self) {
    Int2F4Block* sub = static_cast<Int2F4Owner*>(self)->Sub_b8;
    if (sub == nullptr) {
        return -1;
    }
    return sub->Value_2f4;
}
REIMPL_REPLACE(0x140397450, Int32_2F4_Of_Sub_B8_Or_Minus1);

// ---- 0x1403976f0 ----------------------------------------------------------
// Original name unknown. Returns 0 when the byte at +0x342 is 0xff, or when
// the sub-object at +0xf0 or the object at +0x298 is null. Otherwise takes
// v = 0x1403725f0(object, self); returns 0 when v is not above 0. Else the
// result is min(1.0f, max(0, ratio)) with ratio = clamp(v, 0, limit) / v and
// limit the float at +0xfc of the +0xf0 sub-object.
struct ClampChildSub {
    std::uint8_t Pad0[0xfc];
    float Limit_fc;
};
static_assert(offsetof(ClampChildSub, Limit_fc) == 0xfc);

struct ClampChildOwner {
    std::uint8_t Pad0[0xf0];
    ClampChildSub* Sub_f0;
    std::uint8_t Pad_f8[0x298 - 0xf8];
    void* Obj_298;
    std::uint8_t Pad_2a0[0x342 - 0x2a0];
    std::uint8_t Flag_342;
};
static_assert(offsetof(ClampChildOwner, Sub_f0) == 0xf0);
static_assert(offsetof(ClampChildOwner, Obj_298) == 0x298);
static_assert(offsetof(ClampChildOwner, Flag_342) == 0x342);

float Clamped_Ratio_Of_Child_Value(void* self) {
    auto* owner = static_cast<ClampChildOwner*>(self);
    if (owner->Flag_342 == 0xff) {
        return 0.0f;
    }
    ClampChildSub* sub = owner->Sub_f0;
    if (sub == nullptr) {
        return 0.0f;
    }
    const float limit = sub->Limit_fc;  // read before the call, as the original does
    if (owner->Obj_298 == nullptr) {
        return 0.0f;
    }
    const float value = static_cast<float>(leaf::Modified_Player_Value_RH(owner->Obj_298, self));
    if (0.0f >= value) {
        return 0.0f;
    }
    // minss/maxss semantics: dest op src ? dest : src, with dest first.
    const float low = (value < limit) ? value : limit;
    const float floored = (0.0f > low) ? 0.0f : low;
    const float ratio = floored / value;
    const float capped = (0.0f > ratio) ? 0.0f : ratio;
    const float one = 1.0f;  // 0x1407ffaf8, read-only constant
    return (one < capped) ? one : capped;
}
REIMPL_REPLACE(0x1403976f0, Clamped_Ratio_Of_Child_Value);

// ---- 0x14039a4e0 ----------------------------------------------------------
// Original name unknown. Picks an id from self (+0x58 when the byte at +0x335
// is 0xff; otherwise +0x74 or +0x6c of the sub-object at +0xb8, by the low byte
// of the last argument), looks it up with 0x140294bc0 in the global list at
// 0x140a16fd0, and returns 0x1402824f0(obj, found). Null obj or found gives
// false.


}  // namespace

// Untyped entry point for other groups (leaf_api.hpp).
std::int32_t leaf::Int_From_Owner_Or_Object_Sub(void* self, void* obj) {
    return ::Int_From_Owner_Or_Object_Sub(self, obj);
}

namespace leaf {
float Slot2_Child_Or_Scaled_890(void* self, void* obj) { return ::Slot2_Child_Or_Scaled_890(self, obj); }
}

namespace leaf {
float Clamp_Field_28_By_Value(void* self) { return ::Clamp_Field_28_By_Value(self); }
}

namespace leaf {
bool Flags_Mask_Test_Or_Call_810(void* self, void* object) { return ::Flags_Mask_Test_Or_Call_810(self, object); }
}

namespace leaf {

}
namespace leaf {
std::uint64_t Tree_Find_Value_Or_Zero(void* self, const void* key_source) { return ::Tree_Find_Value_Or_Zero(self, key_source); }
}

namespace leaf { std::int32_t Int32_2F4_Of_Sub_B8_Or_Minus1(void* self) { return ::Int32_2F4_Of_Sub_B8_Or_Minus1(self); } }  // 0x140397450

namespace leaf { void* Find_Entry_By_Id_38(void* self, std::int32_t id) { return ::Find_Entry_By_Id_38(self, id); } }  // 0x14037bd50

namespace leaf { void Reset_State_Block(void* self) { ::Reset_State_Block(self); } }  // 0x1402cbb80

// ---- 0x140105190 (added in review; two callees in this file) ---------------
// Closes the story dialog (original name unknown). Only while the flag at
// 0x140a622e0 is set: releases the transition object at 0x140a622f0
// (0x140271a10), calls 0x14044f130 with the string at 0x140b306dd when the
// pointer at 0x140b30690 is set, disables the entry whose id is held at
// 0x140a121f0 in the list at 0x140a78510 (deferred) and resets the id to -1,
// calls 0x140321830 on 0x140b2b300 with flag 1, clears the two global blocks,
// posts "close_story_dialog" (0x1408181c8) to the tutorial events at
// [0x140b15418]+0xa0 and clears the flag.
struct StoryTutorialOwner {
    std::uint8_t Unknown00[0xa0];
    std::uint8_t Events_A0[1];
};
static_assert(offsetof(StoryTutorialOwner, Events_A0) == 0xa0);

void Close_Story_Dialog() {
    std::uint8_t& open = *reimpl::at<std::uint8_t>(0x140a622e0);
    if (open == 0) {
        return;
    }
    void* transition = *reimpl::at<void*>(0x140a622f0);
    if (transition != nullptr) {
        leaf::Clear_Preview_Scene_PC(transition);
    }
    if (*engine::video::Field<void*,0x140b30690>() != nullptr) {
        leaf::Stop_Movie_Rendering_RN();  // 0x14044f130 ignores rcx
    }
    std::int32_t& entry_id = *reimpl::at<std::int32_t>(0x140a121f0);
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), entry_id, std::uint8_t{1});
    entry_id = -1;
    leaf::Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(), std::uint8_t{1});
    Clear_Global_Block_B2B300();
    Clear_Three_Globals_A171F0();
    auto* tutorial = *engine::modes::Manager_Field<StoryTutorialOwner*,0x38>();
    leaf::Post_Generic_Story_Trigger_UR(tutorial->Events_A0, reimpl::at<const char>(0x1408181c8));
    open = 0;
}
REIMPL_REPLACE(0x140105190, Close_Story_Dialog);
namespace leaf { float Clamped_Ratio_Of_Child_Value_Entry(void* self) { return Clamped_Ratio_Of_Child_Value(self); } }  // 0x1403976f0
namespace leaf { std::int32_t Int32_9F8_Or_9FC_Entry(void* self) { return ::Int32_9F8_Or_9FC(self); } }  // 0x1403743f0
namespace leaf { void* Cached_List_Element_At_Entry(void* self, std::int32_t index) { return ::Cached_List_Element_At(self, index); } }  // 0x1402ac9c0
namespace leaf { void* Pointer_Vector_48_Element_LK_Entry(void* self, std::int32_t index) { return ::Pointer_Vector_48_Element(self, index); } }  // 0x140320d20

namespace audio {void Cancel_SFX_Conversation(void*){Clear_Three_Globals_A171F0();}}

namespace audio {
void Reset_Speech_Conversation(){::Clear_Global_Block_B2B300();}
}

namespace leaf {
float Scaled_Field_3A0_By_Mode(void* self) { return ::Scaled_Field_3A0_By_Mode(self); }
}

const char* engine::ui::Component_String_At(void* component,std::int32_t index){return ::Nonempty_String_At(component,index);}
