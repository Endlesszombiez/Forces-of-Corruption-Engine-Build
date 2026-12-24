#include "game/application/demo_timer.hpp"
#include "game/leaf/leaf_hf/leaf_api_hf.hpp"
#include "game/ui/menu_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/application/runtime.hpp"
// Leaf group hf: small original routines called from one or two places each.
// Original names are unknown for all of them; the names describe what each
// routine does. Routines that could not be reproduced exactly are listed in
// the group report, not written here.

#include "core/hook.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"

// Recovered routines in other leaf groups that this group calls directly.
namespace leaf_f {
struct IntWordRecord;
IntWordRecord* Init_Int_Word_Record(IntWordRecord* self, std::int32_t value, std::uint16_t flag);  // 0x140202370
}  // namespace leaf_f

namespace leaf {
void Set_Connection_Settings(void* object, const void* settings);  // 0x14006e030
}  // namespace leaf

void Shutdown_Guarded_Globals();  // 0x1400595a0 (leaf_aw.cpp)

namespace {

// ---- 0x1400235f0 ------------------------------------------------------------
// Original name unknown. Timed throttle: returns without doing anything unless
// the object is enabled, a global counter is nonzero, two global flags allow
// it, and both the time since the stamp at +8 and the time since the tick at
// +4 exceed their limits. The limits come from a table indexed by the int32 at
// +0 (default 0x78 when the index is past the table count). The threshold
// passed to the tail target is 0x1f40 or 0x4e20 depending on a global byte.
struct Timed_Throttle_Hf {
    std::int32_t Index_0;
    std::uint32_t Tick_4;
    std::uint32_t Stamp_8;
    std::uint8_t Enabled_c;
};
static_assert(offsetof(Timed_Throttle_Hf, Index_0) == 0x0);
static_assert(offsetof(Timed_Throttle_Hf, Tick_4) == 0x4);
static_assert(offsetof(Timed_Throttle_Hf, Stamp_8) == 0x8);
static_assert(offsetof(Timed_Throttle_Hf, Enabled_c) == 0xc);

void Timed_Throttle_Check(void* self, std::uint32_t now) {
    auto* t = static_cast<Timed_Throttle_Hf*>(self);
    if (t->Enabled_c == 0) {
        return;
    }
    if (*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>() == 0) {
        return;
    }
    if (*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() != 0) {
        return;
    }
    if (engine::application::Current().Active == 0) {
        return;
    }
    // cmove: 0x4e20 when the byte is zero, otherwise 0x1f40.
    const std::uint32_t threshold =
        (engine::ui::Main_Menu_Active() == 0) ? 0x4e20u : 0x1f40u;
    if (static_cast<std::uint32_t>(now - t->Stamp_8) <= threshold) {
        return;
    }
    std::uint32_t limit_ms = 0x78;
    const std::int32_t index = t->Index_0;
    if (index < *engine::config::Game_Constants_Field<std::int32_t,0x117e0>()) {
        const std::int32_t* table = *engine::config::Game_Constants_Field<const std::int32_t*,0x117d8>();
        limit_ms = static_cast<std::uint32_t>(table[index]);
    }
    // imul eax, ecx, 0x3e8 is a 32-bit product, compared unsigned.
    const std::uint32_t allowed = limit_ms * 1000u;
    if (static_cast<std::uint32_t>(now - t->Tick_4) <= allowed) {
        return;
    }
    // Tail call: rcx = this (0x140022f10 never reads the rdx threshold).
    leaf::Advance_Demo_Map_AAP(self);
}
REIMPL_REPLACE(0x1400235f0, Timed_Throttle_Check);

// ---- 0x14002b6c0 ------------------------------------------------------------
// Original name unknown. When the global byte at 0x140a60db1 is set, copies a
// 36-byte block of globals (0x140a621e8 to 0x140a622b8), then calls
// 0x140025770 for an object and forwards it with the copied block to
// 0x14006e030.
void Copy_Config_Block_And_Forward() {
    if (*reimpl::at<std::uint8_t>(0x140a60db1) == 0) {
        return;
    }
    std::memcpy(reimpl::at<void>(0x140a622b8), reimpl::at<void>(0x140a621e8), 0x24);
    void* object = static_cast<void*>(engine::steam::Get_Lobby());
    leaf::Set_Connection_Settings(object, reimpl::at<void>(0x140a622b8));
}
REIMPL_REPLACE(0x14002b6c0, Copy_Config_Block_And_Forward);

// ---- 0x14002ffb0 ------------------------------------------------------------
// Original name unknown. Calls 0x1402cd0c0 on the global at 0x140b27a10. If it
// returns exactly 1, tail-calls 0x14003f220 with this. Otherwise converts the
// int32 pair at +0xdc and +0xe0 to floats and passes them to 0x14003f330.
struct Int_Pair_Owner_Hf {
    std::uint8_t Pad_0[0xdc];
    std::int32_t Int_dc;
    std::int32_t Int_e0;
};
static_assert(offsetof(Int_Pair_Owner_Hf, Int_dc) == 0xdc);
static_assert(offsetof(Int_Pair_Owner_Hf, Int_e0) == 0xe0);

void Dispatch_Or_Pass_Int_Pair(void* self) {
    const std::uint8_t flag = static_cast<std::uint8_t>(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()));
    if (flag == 1) {
        leaf::Clear_Targeting_Reticles_PA(self);
        return;
    }
    auto* owner = static_cast<Int_Pair_Owner_Hf*>(self);
    float pair[2];
    pair[0] = static_cast<float>(owner->Int_dc);
    pair[1] = static_cast<float>(owner->Int_e0);
    leaf::Update_Targeting_Overlays_PR(self, pair);
}
REIMPL_REPLACE(0x14002ffb0, Dispatch_Or_Pass_Int_Pair);

// Field layout shared by the leaf_hf routines that touch the large object
// (0x8e4 bytes). Packed because the dword at 0xe6 is unaligned. Offsets are
// checked below.
#pragma pack(push, 1)
struct Hf_Object {
    std::uint8_t Pad_0[0x68];
    std::uint64_t Qword_68;
    std::uint8_t Pad_70[0x8];
    std::uint64_t Qword_78;
    std::uint8_t Pad_80[0x50];
    std::uint64_t Qword_d0;
    std::uint8_t Pad_d8[0xe];
    std::uint32_t Dword_e6;
    std::uint16_t Word_ea;
    std::uint8_t Pad_ec[0x2];
    std::uint16_t Word_ee;
    std::uint32_t Dword_f0;
    std::uint8_t Pad_f4[0x8];
    std::uint8_t Byte_fc;
    std::uint8_t Pad_fd[0x3];
    std::uint32_t Dword_100;
    std::uint32_t Dword_104;
    std::uint64_t Qword_108;
    std::uint16_t Word_110;
    std::uint8_t Pad_112[0x2];
    std::uint32_t Dword_114;
    std::uint64_t Qword_118;
    std::uint8_t Pad_120[0x8];
    std::uint64_t Qword_128;
    std::uint8_t Pad_130[0x6f0];
    std::uint64_t Qword_820;
    std::uint8_t Pad_828[0x48];
    void* Record_Array_870;
    std::int32_t Record_Count_878;
    std::uint8_t Pad_87c[0xc];
    std::uint64_t Qword_888;
    void* Ptr_890;
    std::uint8_t Pad_898[0x48];
    std::uint32_t Dword_8e0;
};
#pragma pack(pop)
static_assert(offsetof(Hf_Object, Qword_68) == 0x68);
static_assert(offsetof(Hf_Object, Qword_78) == 0x78);
static_assert(offsetof(Hf_Object, Qword_d0) == 0xd0);
static_assert(offsetof(Hf_Object, Dword_e6) == 0xe6);
static_assert(offsetof(Hf_Object, Word_ea) == 0xea);
static_assert(offsetof(Hf_Object, Word_ee) == 0xee);
static_assert(offsetof(Hf_Object, Dword_f0) == 0xf0);
static_assert(offsetof(Hf_Object, Byte_fc) == 0xfc);
static_assert(offsetof(Hf_Object, Dword_100) == 0x100);
static_assert(offsetof(Hf_Object, Dword_104) == 0x104);
static_assert(offsetof(Hf_Object, Qword_108) == 0x108);
static_assert(offsetof(Hf_Object, Word_110) == 0x110);
static_assert(offsetof(Hf_Object, Dword_114) == 0x114);
static_assert(offsetof(Hf_Object, Qword_118) == 0x118);
static_assert(offsetof(Hf_Object, Qword_128) == 0x128);
static_assert(offsetof(Hf_Object, Qword_820) == 0x820);
static_assert(offsetof(Hf_Object, Record_Array_870) == 0x870);
static_assert(offsetof(Hf_Object, Record_Count_878) == 0x878);
static_assert(offsetof(Hf_Object, Qword_888) == 0x888);
static_assert(offsetof(Hf_Object, Ptr_890) == 0x890);
static_assert(offsetof(Hf_Object, Dword_8e0) == 0x8e0);

// ---- 0x140030f10 ------------------------------------------------------------
// Original name unknown. Clears the object's fields. The pointer at +0x890 is
// released through 0x140391310 (flag 1) before it is cleared.
void Reset_Object_Fields(void* self) {
    auto* o = static_cast<Hf_Object*>(self);
    o->Qword_68 = 0;
    o->Qword_78 = 0;
    o->Qword_d0 = 0;
    o->Qword_128 = 0;
    if (o->Ptr_890 != nullptr) {
        leaf::Destroy_Object_ZI(o->Ptr_890, static_cast<std::uint8_t>(1));
    }
    o->Ptr_890 = nullptr;
    o->Qword_888 = 0;
    o->Qword_820 = 0;
    o->Dword_e6 = 0;
    o->Word_ee = 0;
    o->Dword_f0 = 0;
    o->Byte_fc = 0;
    // The original stores one qword of zero at +0x100; two dword stores are
    // the same bytes.
    o->Dword_100 = 0;
    o->Dword_104 = 0;
    o->Qword_108 = 0;
    o->Word_110 = 0;
    o->Dword_114 = 0;
    o->Qword_118 = 0;
    o->Word_ea = 0;
    o->Dword_8e0 = 0;
}
REIMPL_REPLACE(0x140030f10, Reset_Object_Fields);

// ---- 0x140038930 ------------------------------------------------------------
// Original name unknown. Calls 0x14003e8b0 and 0x140041680 on this, then
// releases the pointer at +0x890 (flag 1) and clears it when it was set.
void Release_Pointer_890_After_Two_Calls(void* self) {
    leaf::Clear_Waypoint_References_UP(self, 0, 0, 0);
    static_cast<std::uint64_t>(leaf::Flush_Resource_References_PB(self));
    auto* o = static_cast<Hf_Object*>(self);
    if (o->Ptr_890 != nullptr) {
        leaf::Destroy_Object_ZI(o->Ptr_890, static_cast<std::uint8_t>(1));
        o->Ptr_890 = nullptr;
    }
}
REIMPL_REPLACE(0x140038930, Release_Pointer_890_After_Two_Calls);

// ---- 0x1400390d0 ------------------------------------------------------------
// Original name unknown. Unless the global object at 0x140b15418 has its byte
// at +0x2d1 equal to 1, stores the two dwords at src into +0x100/+0x104, sets
// +0xfc to 1 and clears the qword at +0x108.
struct Global_Flag_Object_Hf {
    std::uint8_t Pad_0[0x2d1];
    std::uint8_t Flag_2d1;
};
static_assert(offsetof(Global_Flag_Object_Hf, Flag_2d1) == 0x2d1);

void Store_Pair_Unless_Global_Flagged(void* self, const std::uint32_t* src) {
    auto* global = *engine::modes::Manager_Field<Global_Flag_Object_Hf*,0x38>();
    if (global != nullptr && global->Flag_2d1 == 1) {
        return;
    }
    auto* o = static_cast<Hf_Object*>(self);
    o->Byte_fc = 1;
    o->Dword_100 = src[0];
    o->Dword_104 = src[1];
    o->Qword_108 = 0;
}
REIMPL_REPLACE(0x1400390d0, Store_Pair_Unless_Global_Flagged);

// ---- 0x1400393d0 ------------------------------------------------------------
// Original name unknown. Clears the word at +0x110 and dword at +0x114,
// releases and clears the pointer at +0x890 when set, then tail-calls
// 0x140041680 with this.
std::uint64_t Clear_Fields_Release_890_Then_Forward(void* self) {
    auto* o = static_cast<Hf_Object*>(self);
    o->Word_110 = 0;
    o->Dword_114 = 0;
    if (o->Ptr_890 != nullptr) {
        leaf::Destroy_Object_ZI(o->Ptr_890, static_cast<std::uint8_t>(1));
        o->Ptr_890 = nullptr;
    }
    return static_cast<std::uint64_t>(leaf::Flush_Resource_References_PB(self));
}
REIMPL_REPLACE(0x1400393d0, Clear_Fields_Release_890_Then_Forward);

// ---- 0x14003f800 ------------------------------------------------------------
// Original name unknown. Scans the record array at +0x870 (count at +0x878,
// 0x20-byte records whose first qword is an object pointer). For the record
// whose object equals the third argument and whose object has the second
// argument at +0x10, sets dword +0x10 to 0x3c, dword +0x14 to 3 and byte +0x18
// to 1. A null record pointer advances the scan without a match, as in the
// original (the next record then reads from address 0x20).
struct Hf_Keyed_Object_Hf {
    std::uint8_t Pad_0[0x10];
    std::uintptr_t Key_10;
};
static_assert(offsetof(Hf_Keyed_Object_Hf, Key_10) == 0x10);

struct Hf_Record_Entry_Hf {
    void* Object_0;
    std::uint8_t Pad_8[0x8];
    std::uint32_t Value_10;
    std::uint32_t Value_14;
    std::uint8_t Flag_18;
    std::uint8_t Pad_19[0x7];
};
static_assert(sizeof(Hf_Record_Entry_Hf) == 0x20);
static_assert(offsetof(Hf_Record_Entry_Hf, Value_10) == 0x10);
static_assert(offsetof(Hf_Record_Entry_Hf, Flag_18) == 0x18);

void Find_Keyed_Record_Set_Fields(void* self, std::uintptr_t key, void* owner) {
    if (key == 0 || owner == nullptr) {
        return;
    }
    auto* o = static_cast<Hf_Object*>(self);
    const std::int32_t count = o->Record_Count_878;
    if (count <= 0) {
        return;
    }
    std::uintptr_t cursor = reinterpret_cast<std::uintptr_t>(o->Record_Array_870);
    for (std::int32_t i = 0; i < count; ++i, cursor += 0x20) {
        if (cursor == 0) {
            continue;
        }
        auto* rec = reinterpret_cast<Hf_Record_Entry_Hf*>(cursor);
        if (rec->Object_0 != owner) {
            continue;
        }
        auto* object = static_cast<Hf_Keyed_Object_Hf*>(rec->Object_0);
        if (object->Key_10 != key) {
            continue;
        }
        rec->Value_10 = 0x3c;
        rec->Value_14 = 3;
        rec->Flag_18 = 1;
        return;
    }
}
REIMPL_REPLACE(0x14003f800, Find_Keyed_Record_Set_Fields);

// ---- 0x140045080 ------------------------------------------------------------
// Original name unknown. Two bool queries (0x14020e2b0, 0x14020e290) and the
// global byte at 0x140b29fc0 decide a flag; the global byte at 0x140b29fc4 and
// dword at 0x140b15494 decide between two tail calls to 0x14028d930 on the
// global at 0x140b153e0 (argument 0 or 1).
void Refresh_Global_Object_State() {
    const std::uint8_t first = statics::Is_Key_Down<0x11>() ? 1 : 0;
    const std::uint8_t second = statics::Is_Key_Down<0x12>() ? 1 : 0;
    const bool flag = (first != 0 && second != 0) ||
                      (*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>() != 0);
    if ((second == 0 && *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>() == 0) || flag) {
        leaf::Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(), static_cast<std::int32_t>(0));
        return;
    }
    if (*engine::modes::Manager_Field<std::uint32_t,0xb4>() != 0) {
        return;
    }
    leaf::Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(), static_cast<std::int32_t>(1));
}
REIMPL_REPLACE(0x140045080, Refresh_Global_Object_State);

// ---- 0x140056360 ------------------------------------------------------------
// Original name unknown. Calls 0x140053c10 on this, then reports whether any
// record in the array at +8 (count int32 at +0x10, 0x70-byte records) has a
// name, the wide string at record +8, equal to the 10-character constant at
// 0x140802788 ("[AutoSave]").
struct Wide_String_Hf {
    union {
        const wchar_t* Data_0;
        wchar_t Inline_0[8];
    } Storage;
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(sizeof(Wide_String_Hf) == 0x20);
static_assert(offsetof(Wide_String_Hf, Size_10) == 0x10);
static_assert(offsetof(Wide_String_Hf, Capacity_18) == 0x18);

struct Named_Record_Hf {
    std::uint8_t Pad_0[0x8];
    Wide_String_Hf Name_8;
    std::uint8_t Pad_28[0x70 - 0x28];
};
static_assert(sizeof(Named_Record_Hf) == 0x70);
static_assert(offsetof(Named_Record_Hf, Name_8) == 0x8);

struct Named_Record_List_Hf {
    std::uint8_t Pad_0[0x8];
    Named_Record_Hf* Records_8;
    std::int32_t Count_10;
};
static_assert(offsetof(Named_Record_List_Hf, Records_8) == 0x8);
static_assert(offsetof(Named_Record_List_Hf, Count_10) == 0x10);

bool Any_Record_Named_Constant(void* self) {
    leaf::Enumerate_Save_Metadata_XQ(self);
    auto* list = static_cast<Named_Record_List_Hf*>(self);
    const std::int32_t count = list->Count_10;
    if (count <= 0) {
        return false;
    }
    const wchar_t* constant = L"[AutoSave]";
    for (std::int32_t i = 0; i < count; ++i) {
        const Wide_String_Hf& name = list->Records_8[i].Name_8;
        // Strings with capacity below 8 keep their characters inline.
        const wchar_t* data = (name.Capacity_18 < 8) ? name.Storage.Inline_0 : name.Storage.Data_0;
        if (name.Size_10 != 10) {
            continue;
        }
        bool equal = true;
        for (std::int32_t k = 0; k < 10; ++k) {
            if (data[k] != constant[k]) {
                equal = false;
                break;
            }
        }
        if (equal) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140056360, Any_Record_Named_Constant);

// ---- 0x140067540 ------------------------------------------------------------
// Original name unknown. Runs four optional shutdown routines, each gated by a
// global byte equal to 1. The last one is a tail call.
void Shutdown_Optional_Subsystems() {
    if (*reimpl::at<std::uint8_t>(0x140a61a90) == 1) {
        Shutdown_Guarded_Globals();
    }
    if (*reimpl::at<std::uint8_t>(0x140a625f0) == 1) {
        leaf::Shutdown_Text_ID_Tracking_WU();
    }
    if (*reimpl::at<std::uint8_t>(0x140a62198) == 1) {
        leaf::Close_Speech_State_WK();
    }
    if (*reimpl::at<std::uint8_t>(0x140a62258) == 1) {
        leaf::Close_Speech_Tool_WN();
    }
}
REIMPL_REPLACE(0x140067540, Shutdown_Optional_Subsystems);

// ---- 0x140067d10 ------------------------------------------------------------
// Original name unknown. Element lookup on a linked list with a cached cursor
// (index at +0x38, node at +0x40, head at +0x10). Index cursor+1 advances the
// cursor by one; index equal to the cursor returns the cached node; any other
// index restarts from the head. Returns the qword at node +0x18.
struct Cached_Node_Hf {
    std::uint8_t Pad_0[0x8];
    Cached_Node_Hf* Next_8;
    std::uint8_t Pad_10[0x8];
    std::uint64_t Value_18;
};
static_assert(offsetof(Cached_Node_Hf, Next_8) == 0x8);
static_assert(offsetof(Cached_Node_Hf, Value_18) == 0x18);

struct Cached_List_Hf {
    std::uint8_t Pad_0[0x10];
    Cached_Node_Hf* Head_10;
    std::uint8_t Pad_18[0x20];
    std::int32_t Cursor_Index_38;
    std::uint8_t Pad_3c[0x4];
    Cached_Node_Hf* Cursor_Node_40;
};
static_assert(offsetof(Cached_List_Hf, Head_10) == 0x10);
static_assert(offsetof(Cached_List_Hf, Cursor_Index_38) == 0x38);
static_assert(offsetof(Cached_List_Hf, Cursor_Node_40) == 0x40);

std::uint64_t Cached_List_Value_At(void* self, std::int32_t index) {
    auto* list = static_cast<Cached_List_Hf*>(self);
    const std::int32_t cursor = list->Cursor_Index_38;
    if (index == static_cast<std::int32_t>(static_cast<std::uint32_t>(cursor) + 1u)) {
        Cached_Node_Hf* node = list->Cursor_Node_40;
        list->Cursor_Index_38 = cursor + 1;
        node = node->Next_8;
        list->Cursor_Node_40 = node;
        return node->Value_18;
    }
    if (index == cursor) {
        return list->Cursor_Node_40->Value_18;
    }
    Cached_Node_Hf* node = list->Head_10;
    list->Cursor_Index_38 = 0;
    list->Cursor_Node_40 = node;
    if (index <= 0) {
        return node->Value_18;
    }
    std::int32_t step = 0;
    do {
        node = node->Next_8;
        ++step;
        list->Cursor_Node_40 = node;
        list->Cursor_Index_38 = step;
    } while (step < index);
    return node->Value_18;
}
REIMPL_REPLACE(0x140067d10, Cached_List_Value_At);

// ---- 0x14006bde0 ------------------------------------------------------------
// Original name unknown. Its first argument (rcx) is unused: the original
// overwrites it. Initializes the tagged value at dst through 0x140202370 with
// (0, 0), stores value in its first qword and returns dst.
void* Reset_Tagged_Then_Store_Qword(void* ignored, void* dst, std::uint64_t value) {
    (void)ignored;
    leaf_f::Init_Int_Word_Record(static_cast<leaf_f::IntWordRecord*>(dst), 0, 0);
    *static_cast<std::uint64_t*>(dst) = value;
    return dst;
}
REIMPL_REPLACE(0x14006bde0, Reset_Tagged_Then_Store_Qword);

}  // namespace
namespace leaf { void* Reset_Tagged_Then_Store_Qword_Entry(void* ignored, void* dst, std::uint64_t value) { return ::Reset_Tagged_Then_Store_Qword(ignored, dst, value); } }  // 0x14006bde0

namespace engine::ui {void Update_Targeting_HUD(void* self){::Dispatch_Or_Pass_Int_Pair(self);}}

namespace engine::application {void Check_Demo_Timer(void* self,std::uint32_t now){::Timed_Throttle_Check(self,now);}}

namespace leaf {bool Has_Auto_Save_HF(void* self){return ::Any_Record_Named_Constant(self);}}

namespace leaf {
void Copy_Config_Block_And_Forward_HF_Entry() {
    ::Copy_Config_Block_And_Forward();
}
}  // namespace leaf
