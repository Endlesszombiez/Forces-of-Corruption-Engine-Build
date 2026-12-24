#include "game/ui/command_history.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ho/leaf_api_ho.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ui/notifications.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group ho: small original routines with no direct callers. They are
// reached through pointers (callbacks, registrations) or are unused. Original
// names are unknown for all of them; the names describe what each routine does.
// Routines that could not be reproduced exactly are listed in the group report,
// not written here.

#include "core/hook.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"

namespace {

// ---- 0x14004a220 ------------------------------------------------------------
// Original name unknown. Callback: its address is passed to 0x1404913a0 from
// 0x14005d990. Forwards its five arguments unchanged to 0x140049810 with the
// global object at 0x1409cf390 as the first argument, and returns that call's
// rax. The fifth argument is the first stack argument.
void Forward_To_Global_Handler(std::uintptr_t a, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d,
                                        std::uintptr_t e) {
    leaf::Append_Notification_XS(engine::ui::Notifications(engine::ui::Notification_Kind::Status), reinterpret_cast<const void*>(a), reinterpret_cast<const float*>(b),
                                reinterpret_cast<const char*>(c), d, e);
}
REIMPL_REPLACE(0x14004a220, Forward_To_Global_Handler);

// ---- 0x140056450 ------------------------------------------------------------
// Original name unknown. Frees the block at +0x20 (operator delete 0x140769c94
// when it is not null), then clears the count at +0x28 and the pointer at
// +0x20. Returns nothing; the original leaves rax = 0 there, which is not used.
struct Buffer_Holder_56450 {
    std::uint8_t Pad_0[0x20];
    void* Buffer_20;
    std::uint32_t Count_28;
};
static_assert(offsetof(Buffer_Holder_56450, Buffer_20) == 0x20);
static_assert(offsetof(Buffer_Holder_56450, Count_28) == 0x28);

void Free_Buffer_And_Reset(void* self) {
    auto* holder = static_cast<Buffer_Holder_56450*>(self);
    if (holder->Buffer_20 != nullptr) {
        foundation::Deallocate(holder->Buffer_20);
    }
    holder->Count_28 = 0;
    holder->Buffer_20 = nullptr;
}
REIMPL_REPLACE(0x140056450, Free_Buffer_And_Reset);

// ---- Keyed records for the comparators below ---------------------------------
// Only the int32 key at +4 is read by these routines; +0 is not touched.
struct Keyed_Int4_Record {
    std::uint32_t Field_0;
    std::int32_t Key_4;
};
static_assert(offsetof(Keyed_Int4_Record, Key_4) == 0x4);
static_assert(sizeof(Keyed_Int4_Record) == 0x8);

// ---- 0x140057530 ------------------------------------------------------------
// Original name unknown. Three-way compare of the int32 keys at +4, without
// null checks (both pointers are dereferenced). Returns -1 when the first key
// is less, 1 when it is greater, 0 when equal. Callback: its address is loaded
// by 0x1400bdbb0, 0x1400cd970 and 0x1400dd6d0 as a comparator argument.
std::int32_t Compare_Keyed_Int4_Three_Way(const void* a, const void* b) {
    const auto* x = static_cast<const Keyed_Int4_Record*>(a);
    const auto* y = static_cast<const Keyed_Int4_Record*>(b);
    if (x->Key_4 < y->Key_4) {
        return -1;
    }
    return x->Key_4 > y->Key_4 ? 1 : 0;
}
REIMPL_REPLACE(0x140057530, Compare_Keyed_Int4_Three_Way);

// ---- 0x1400d2ed0 and 0x1400f5fd0 --------------------------------------------
// Original names unknown. Two identical copies (the compiler emitted both).
// Null-safe three-way compare of the int32 keys at +4: returns 0 when either
// pointer is null, 1 when the first key is less, -1 when it is greater, 0 when
// equal.
std::int32_t Null_Safe_Key_Compare(const void* a, const void* b) {
    if (a == nullptr || b == nullptr) {
        return 0;
    }
    const auto* x = static_cast<const Keyed_Int4_Record*>(a);
    const auto* y = static_cast<const Keyed_Int4_Record*>(b);
    if (x->Key_4 < y->Key_4) {
        return 1;
    }
    if (x->Key_4 > y->Key_4) {
        return -1;
    }
    return 0;
}

std::int32_t Compare_Keyed_Int4_Null_Safe_A(const void* a, const void* b) {
    return Null_Safe_Key_Compare(a, b);
}
REIMPL_REPLACE(0x1400d2ed0, Compare_Keyed_Int4_Null_Safe_A);

std::int32_t Compare_Keyed_Int4_Null_Safe_B(const void* a, const void* b) {
    return Null_Safe_Key_Compare(a, b);
}
REIMPL_REPLACE(0x1400f5fd0, Compare_Keyed_Int4_Null_Safe_B);

// ---- 0x140061fa0 ------------------------------------------------------------
// Original name unknown. Asks the object at 0x140a78510 through 0x1401c3660
// whether `key` is present with kind 0xc. The output slot starts at zero and the
// fifth argument is 0. Returns true when the call returned 1 (al).
bool Global_Table_Has_Key_Kind_C(std::uint32_t key) {
    std::uint64_t result = 0;
    const auto found = static_cast<std::uint8_t>(leaf::Dispatch_Input_To_List_UA(engine::ui::Primary_GUI_Field<void,0>(), std::uint32_t{0xc}, key,
                                                  reinterpret_cast<const float*>(&result), std::uint32_t{0}));
    return found == 1;
}
REIMPL_REPLACE(0x140061fa0, Global_Table_Has_Key_Kind_C);

// ---- 0x14009db00 ------------------------------------------------------------
// Original name unknown. Returns the address of the 8-byte global at
// 0x140a61eb0. When both flag bytes 0x140a61e90 and 0x140a625a0 are zero, the
// global is set to 0. Otherwise its two dwords become the values of 0x140b16a98
// and 0x140b16a9c, read at run time (movss copies the bits unchanged).
void* Refresh_Global_Pair_Address() {
    void* pair = engine::ui::Panel_Offset_Bits();
    if (engine::ui::Droid_Log().Active == 0 && engine::ui::Tech_Tree().Active == 0) {
        engine::ui::Panel_Offset_Bits()[0] = engine::ui::Panel_Offset_Bits()[1] = 0;
        return pair;
    }
    engine::ui::Panel_Offset_Bits()[0] = *engine::config::Game_Constants_Field<std::uint32_t,0x1298>();
    engine::ui::Panel_Offset_Bits()[1] = *engine::config::Game_Constants_Field<std::uint32_t,0x129c>();
    return pair;
}
REIMPL_REPLACE(0x14009db00, Refresh_Global_Pair_Address);

// ---- 0x1400b9c60 ------------------------------------------------------------
// Original name unknown. Does nothing for a null object. Otherwise, when the
// object is the one 0x1403355d0 returns for the global 0x140b2ba20, calls
// 0x1400b62e0 and then 0x1400b1240. Both callees take no arguments: rcx is
// whatever the first call left in it, which the original never sets. The
// lookup is the recovered leaf::Get_Local_Player_Locked_BQ (leaf_bq).
void Release_If_Current_Object(void* object) {
    if (object == nullptr) {
        return;
    }
    void* current = leaf::Get_Local_Player_Locked_BQ(engine::net::Broadcaster_Field<void>(0x0));
    if (object != current) {
        return;
    }
    leaf::Clear_Preview_Callbacks_QB();
    leaf::Initialize_Lan_Lobby_WE();
}
REIMPL_REPLACE(0x1400b9c60, Release_If_Current_Object);

// ---- 0x1400d6770 ------------------------------------------------------------
// Original name unknown. Looks up the table at 0x140a62110 with the key
// argument (0x1400db2c0 takes the key by pointer, from a copy in the frame, and
// a 24-byte result buffer), then stores the dword at 0x140b0a320 into the node
// at +0x18. The original leaves that dword in eax, so it is returned.
struct Table_Node_Value_18 {
    std::uint8_t Pad_0[0x18];
    std::uint32_t Value_18;
};
static_assert(offsetof(Table_Node_Value_18, Value_18) == 0x18);

std::uint32_t Store_Global_Dword_At_Table_Key(std::uintptr_t key) {
    std::uintptr_t key_slot = key;
    std::uint8_t result[0x18] = {};
    void** found = static_cast<void**>(leaf::Insert_Id_Dword_LH(&engine::ui::Command_Object_Timestamps(), result, &key_slot));
    auto* node = static_cast<Table_Node_Value_18*>(*found);
    const std::uint32_t value = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    node->Value_18 = value;
    return value;
}
REIMPL_REPLACE(0x1400d6770, Store_Global_Dword_At_Table_Key);

}  // namespace

#include "game/ui/command_callbacks.hpp"
namespace leaf {void* Command_Global_Pair_Callback(){return Refresh_Global_Pair_Address();}std::uint32_t Command_Store_Dword_Callback(std::uintptr_t key){return Store_Global_Dword_At_Table_Key(key);}}

namespace leaf {void Free_Metadata_Capture_HO(void* self){Free_Buffer_And_Reset(self);}}
