#include "game/lua/script/invasion_status.hpp"
#include "game/events/ev_b/move_to_ray_facing_event.hpp"
#include "game/events/ev_a/move_to_ray_event.hpp"
#include "game/events/ev_a/set_unit_ability_mode_event.hpp"
#include "game/events/ev_d/move_through_objects_event.hpp"
#include "game/events/ev_b/attack_event.hpp"
#include "game/ai/execution_system.hpp"
#include "game/modes/score_list.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/ui/cinematic_input.hpp"
#include "game/ability/tactical_bribe_runtime.hpp"
#include "game/ability/stealth_runtime.hpp"
#include "game/events/ev_c/fleet_management_event.hpp"
#include "game/audio/speech_database.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/modes/resources.hpp"
// Leaf group leaf_it: ready-retry recoveries (see src/game/leaf/READY_ROUND.txt).

#include <cstddef>
#include <cstdint>
#include <new>

#include "core/hook.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/events/event.hpp"
#include "game/events/ev_c/debug_event.hpp"
#include "game/leaf/leaf_am/leaf_api_am.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_it/leaf_api_it.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"

namespace {

// Event constructors share the base constructor 0x140512c50, which is the
// recovered ScheduledEventClass() (game/events/event.cpp).
void Construct_Scheduled_Base(void* self) {
    new (self) ScheduledEventClass();
}

// ---- 0x1403add90 ------------------------------------------------------------
// MoveToPositionFacingEventClass constructor (vtable 0x140866a38).
struct MoveToPositionFacingEventObject {
    std::uint8_t Pad_00[0x20];
    std::int32_t Field_20;
    std::uint8_t Pad_24[0x24];
    std::uint64_t Field_48;
    std::uint64_t Field_50;
    std::int32_t Field_58;
    std::uint8_t Pad_5c[0x1fc];
    std::int32_t Field_258;
};
static_assert(offsetof(MoveToPositionFacingEventObject, Field_20) == 0x20);
static_assert(offsetof(MoveToPositionFacingEventObject, Field_48) == 0x48);
static_assert(offsetof(MoveToPositionFacingEventObject, Field_50) == 0x50);
static_assert(offsetof(MoveToPositionFacingEventObject, Field_58) == 0x58);
static_assert(offsetof(MoveToPositionFacingEventObject, Field_258) == 0x258);

void* Construct_MoveToPositionFacingEvent(void* self) {
    Construct_Scheduled_Base(self);
    reimpl::use_original_vtable(self, 0x140866a38);
    auto* obj = static_cast<MoveToPositionFacingEventObject*>(self);
    obj->Field_20 = 0x2f;
    obj->Field_48 = 0;
    obj->Field_50 = 0;
    obj->Field_58 = 0;
    obj->Field_258 = 0;
    return self;
}
REIMPL_REPLACE(0x1403add90, Construct_MoveToPositionFacingEvent);

// ---- 0x1403ae4a0 ------------------------------------------------------------
// MoveToRayEventClass constructor (vtable 0x140866ab0).
struct MoveToRayEventObject {
    std::uint8_t Pad_00[0x20];
    std::int32_t Field_20;
    std::uint8_t Pad_24[0x24];
    std::uint64_t Field_48;
    std::uint64_t Field_50;
    std::uint64_t Field_58;
    std::int32_t Field_60;
};
static_assert(offsetof(MoveToRayEventObject, Field_20) == 0x20);
static_assert(offsetof(MoveToRayEventObject, Field_48) == 0x48);
static_assert(offsetof(MoveToRayEventObject, Field_60) == 0x60);

void* Construct_MoveToRayEvent(void* self) {
    return new(self) MoveToRayEventClass();
}
REIMPL_REPLACE(0x1403ae4a0, Construct_MoveToRayEvent);

// ---- 0x1403ae950 ------------------------------------------------------------
void* Construct_MoveToRayFacingEvent(void* self) {
    return ::new (self) MoveToRayFacingEventClass();
}
REIMPL_REPLACE(0x1403ae950, Construct_MoveToRayFacingEvent);

// ---- 0x1403af4c0 ------------------------------------------------------------
// AttackEventClass constructor (vtable 0x140866c90).
void* Construct_AttackEvent(void* self) { return events::Construct_Attack_Event(self); }
REIMPL_REPLACE(0x1403af4c0, Construct_AttackEvent);

// ---- 0x1403c41c0 ------------------------------------------------------------
// MoveThroughObjectsEventClass constructor (vtable 0x1408678f8).
struct MoveThroughObjectsEventObject {
    std::uint8_t Pad_00[0x20];
    std::int32_t Field_20;
    std::uint8_t Pad_24[0x24];
    std::uint64_t Field_48;
    std::uint64_t Field_50;
    std::uint64_t Field_58;
    std::int32_t Field_60;
};
static_assert(offsetof(MoveThroughObjectsEventObject, Field_20) == 0x20);
static_assert(offsetof(MoveThroughObjectsEventObject, Field_48) == 0x48);
static_assert(offsetof(MoveThroughObjectsEventObject, Field_60) == 0x60);

void* Construct_MoveThroughObjectsEvent(void* self) {return ::new(self) MoveThroughObjectsEventClass();}

REIMPL_REPLACE(0x1403c41c0, Construct_MoveThroughObjectsEvent);

// ---- 0x14042fee0 ------------------------------------------------------------
// SetUnitAbilityModeEventClass constructor (vtable 0x14086a880). The second
// argument is a byte flag (only dl is read) stored at +0x24c.
struct SetUnitAbilityModeEventObject {
    std::uint8_t Pad_00[0x20];
    std::int32_t Field_20;
    std::uint8_t Pad_24[0x220];
    std::uint32_t Dword_244;  // 0x244 and 0x248: one unaligned qword zero store
    std::uint32_t Dword_248;
    std::uint8_t Flag_24c;
    std::uint8_t Pad_24d[3];
    std::uint64_t Field_250;
    std::int32_t Field_258;
    std::uint16_t Word_25c;
    std::uint8_t Pad_25e[2];
    std::int32_t Field_260;
};
static_assert(offsetof(SetUnitAbilityModeEventObject, Field_20) == 0x20);
static_assert(offsetof(SetUnitAbilityModeEventObject, Dword_244) == 0x244);
static_assert(offsetof(SetUnitAbilityModeEventObject, Dword_248) == 0x248);
static_assert(offsetof(SetUnitAbilityModeEventObject, Flag_24c) == 0x24c);
static_assert(offsetof(SetUnitAbilityModeEventObject, Field_250) == 0x250);
static_assert(offsetof(SetUnitAbilityModeEventObject, Field_258) == 0x258);
static_assert(offsetof(SetUnitAbilityModeEventObject, Word_25c) == 0x25c);
static_assert(offsetof(SetUnitAbilityModeEventObject, Field_260) == 0x260);

void* Construct_SetUnitAbilityModeEvent(void* self, std::uint8_t flag) {
    auto* event=new(self)SetUnitAbilityModeEventClass();
    event->Flag_24c=flag;
    return event;
}
REIMPL_REPLACE(0x14042fee0, Construct_SetUnitAbilityModeEvent);

// ---- 0x1404ad0f0 ------------------------------------------------------------
// The complete native constructor installs its own event and target tables.
void* Construct_DebugEvent(void* self) {
    return new(self)DebugEventClass();
}
// Constructor registration lives with DebugEventClass.

// ---- 0x1405af020 ------------------------------------------------------------
// FleetManagementEventClass constructor (vtable 0x1408a3ab8).
struct FleetManagementEventObject {
    std::uint8_t Pad_00[0x20];
    std::int32_t Field_20;
    std::uint8_t Pad_24[0x24];
    std::int32_t Field_48;
    std::int32_t Field_4c;
    std::int32_t Field_50;
    std::int32_t Field_54;
    std::uint8_t Pad_58[4];
    std::int32_t Field_5c;
};
static_assert(offsetof(FleetManagementEventObject, Field_20) == 0x20);
static_assert(offsetof(FleetManagementEventObject, Field_48) == 0x48);
static_assert(offsetof(FleetManagementEventObject, Field_54) == 0x54);
static_assert(offsetof(FleetManagementEventObject, Field_5c) == 0x5c);

void* Construct_FleetManagementEvent(void* self) {return ::new(self)FleetManagementEventClass();}
REIMPL_REPLACE(0x1405af020, Construct_FleetManagementEvent);

// ---- 0x140511820 ------------------------------------------------------------
void* Construct_InvasionBlockStatus(void* self) { return engine::lua::Construct_Invasion_Status(self); }
REIMPL_REPLACE(0x140511820, Construct_InvasionBlockStatus);

// ---- 0x140524ce0 ------------------------------------------------------------
// AIExecutionSystemClass constructor (vtable 0x140890428). Its context argument
// (rdx, never changed here) goes to the ServicedAI base constructor 0x14064c250.
struct AIExecutionSystemObject {
    void* VTable_00;
    std::uint8_t Pad_08[0x18];
    std::uint8_t Byte_20;
    std::uint8_t Pad_21[0x17];
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::int32_t Zero_50;
};
static_assert(offsetof(AIExecutionSystemObject, Byte_20) == 0x20);
static_assert(offsetof(AIExecutionSystemObject, Zero_38) == 0x38);
static_assert(offsetof(AIExecutionSystemObject, Zero_50) == 0x50);

void* Construct_AIExecutionSystem(void* self, void* context) {
    leaf::Construct_ServicedAI_Object(self, context);
    engine::ai::Install_Execution_Table(self);
    auto* obj = static_cast<AIExecutionSystemObject*>(self);
    obj->Zero_38 = 0;
    obj->Zero_40 = 0;
    obj->Zero_48 = 0;
    obj->Zero_50 = 0;
    obj->Byte_20 = 0;
    return self;
}
REIMPL_REPLACE(0x140524ce0, Construct_AIExecutionSystem);

// ---- 0x140537710 ------------------------------------------------------------
// Original class unknown. Its +0 and +8 are an empty MSVC std::list (head node
// pointer, then size): a 0x18-byte sentinel whose next and prev point to
// itself, and size 0. The object has no vtable.
struct EmptyListHolderObject {
    game_stl::List List_00;
};
static_assert(offsetof(EmptyListHolderObject, List_00) == 0);

void* Construct_EmptyListHolder(void* self) {
    auto* obj = static_cast<EmptyListHolderObject*>(self);
    obj->List_00.Head = nullptr;
    obj->List_00.Size = 0;
    auto* sentinel = static_cast<game_stl::ListNode*>(game_stl::Game_New(0x18));
    sentinel->Next = sentinel;
    sentinel->Prev = sentinel;
    obj->List_00.Head = sentinel;
    return self;
}
REIMPL_REPLACE(0x140537710, Construct_EmptyListHolder);

// ---- 0x14056c2b0 ------------------------------------------------------------
// HeroClashManagerClass constructor (vtable 0x14089a3b0). Its std::list member
// lives at +8 (head node pointer) and +0x10 (size); the list is empty.
struct HeroClashManagerObject {
    void* VTable_00;
    game_stl::List List_08;
};
static_assert(offsetof(HeroClashManagerObject, List_08) == 0x8);



// ---- 0x140570210 ------------------------------------------------------------
// std::range_error(const char*) constructor. The message is copied through the
// MSVC helper __std_exception_copy (0x14076af54, not recovered): a local
// {what, do_free = 1} record is the source and the exception's own data at +8
// the destination. The vtables are std::exception (0x1407ff7f8) and then
// range_error (0x14089a3f0).
struct StdExceptionData {
    const char* What_00;
    std::uint8_t DoFree_08;
    std::uint8_t Pad_09[7];
};
static_assert(sizeof(StdExceptionData) == 0x10);

struct StdRangeErrorObject {
    void* VTable_00;
    StdExceptionData Data_08;
};
static_assert(offsetof(StdRangeErrorObject, Data_08) == 0x8);

void* Construct_StdRangeError(void* self, const char* message) {
    auto* obj = static_cast<StdRangeErrorObject*>(self);
    StdExceptionData source{};
    source.What_00 = message;
    source.DoFree_08 = 1;
    reimpl::use_original_vtable(self, 0x1407ff7f8);
    obj->Data_08.What_00 = nullptr;
    obj->Data_08.DoFree_08 = 0;
    reimpl::call<void>(0x14076af54, &source, &obj->Data_08);
    reimpl::use_original_vtable(self, 0x14089a3f0);
    return self;
}
REIMPL_REPLACE(0x140570210, Construct_StdRangeError);

// ---- 0x140592600 ------------------------------------------------------------
// StealthAbilityClass constructor (vtables 0x1408a32a0 at +0 and 0x1408a33a8 at
// +8). Runs the special-ability base constructor, then sets the float4 at
// +0x178 to 1.0 (what 0x1401f92f0 does) and the dword at +0x188 to zero.
struct StealthAbilityObject {
    void* VTable_00;
    void* VTable_08;
    std::uint8_t Pad_10[0x168];
    float Vector_178[4];
    std::int32_t Dword_188;
};
static_assert(offsetof(StealthAbilityObject, Vector_178) == 0x178);
static_assert(offsetof(StealthAbilityObject, Dword_188) == 0x188);

void* Construct_StealthAbility(void* self) { return engine::abilities::Construct_Stealth(self); }
REIMPL_REPLACE(0x140592600, Construct_StealthAbility);

// ---- 0x1405b06c0 ------------------------------------------------------------
// TacticalBribeAbilityClass constructor (vtables 0x1408a3c08 at +0 and
// 0x1408a3d10 at +8). Runs the special-ability base constructor, then clears
// two Pair16 sub-objects and constructs two SFXEventReferenceClass objects.
struct TacticalBribeAbilityObject {
    void* VTable_00;
    void* VTable_08;
    std::uint8_t Pad_10[0x168];
    std::uint64_t Zero_178;
    std::uint8_t Pair_180[0x10];
    std::uint8_t Pair_190[0x10];
    std::int32_t Dword_1a0;
    std::uint8_t Pad_1a4[4];
    SFXEventReferenceClass Sfx_1a8;
    SFXEventReferenceClass Sfx_1b8;
};
static_assert(offsetof(TacticalBribeAbilityObject, Zero_178) == 0x178);
static_assert(offsetof(TacticalBribeAbilityObject, Pair_180) == 0x180);
static_assert(offsetof(TacticalBribeAbilityObject, Pair_190) == 0x190);
static_assert(offsetof(TacticalBribeAbilityObject, Dword_1a0) == 0x1a0);
static_assert(offsetof(TacticalBribeAbilityObject, Sfx_1a8) == 0x1a8);
static_assert(offsetof(TacticalBribeAbilityObject, Sfx_1b8) == 0x1b8);

void* Construct_TacticalBribeAbility(void* self) {
    game::Construct_Special_Ability(self);
    auto* obj = static_cast<TacticalBribeAbilityObject*>(self);
    obj->Zero_178 = 0;
    engine::abilities::Install_Tactical_Bribe_Table(self);
    leaf::Clear_Pair16_Base(obj->Pair_180);
    leaf::Clear_Pair16_Base(obj->Pair_190);
    obj->Dword_1a0 = 0;
    bool firstSound=false;
    try {
        new (static_cast<void*>(&obj->Sfx_1a8)) SFXEventReferenceClass();firstSound=true;
        new (static_cast<void*>(&obj->Sfx_1b8)) SFXEventReferenceClass();
    }catch(...) {
        if(firstSound)obj->Sfx_1a8.~SFXEventReferenceClass();
        leaf::Release_Owned_Pointer_Base(reinterpret_cast<void**>(obj->Pair_190));
        leaf::Release_Owned_Pointer_Base(reinterpret_cast<void**>(obj->Pair_180));
        game::Destroy_Special_Ability(self);throw;
    }
    return self;
}
REIMPL_REPLACE(0x1405b06c0, Construct_TacticalBribeAbility);

void* Construct_CountedRecordArray(void* self) {return engine::modes::Construct_Vote_Resources(self);}

// ---- 0x1404eab00 ------------------------------------------------------------
// Original class unknown: an MSVC std::_Tree-style container. The head node is
// 0x30 bytes with left, parent and right links pointing to itself, and the
// word at +0x18 set to 0x101 (black, nil). The object holds the head pointer at
// +0, the size at +8 and two zeroed qwords at +0x10 and +0x18.
struct TreeHeadNode {
    TreeHeadNode* Left_00;
    TreeHeadNode* Parent_08;
    TreeHeadNode* Right_10;
    std::uint16_t Word_18;
    std::uint8_t Pad_1a[0x16];
};
static_assert(sizeof(TreeHeadNode) == 0x30);

struct TreeHolderObject {
    TreeHeadNode* Head_00;
    std::uint64_t Size_08;
    std::uint64_t Zero_10;
    std::uint64_t Zero_18;
};
static_assert(offsetof(TreeHolderObject, Size_08) == 0x8);
static_assert(offsetof(TreeHolderObject, Zero_10) == 0x10);
static_assert(offsetof(TreeHolderObject, Zero_18) == 0x18);

void* Construct_TreeHolder(void* self) {return engine::modes::fog::Construct(self);}
REIMPL_REPLACE(0x1404eab00, Construct_TreeHolder);

// ---- 0x140483ea0 ------------------------------------------------------------
// Walks the circular list at +0x10 of `self` (the sentinel's first link is
// read from the sentinel at +0x10). For each node calls 0x14054dbf0 with the
// node's payload at +0x30; that thunk adds 0x28 and jumps to Refresh_Key_Values
// (0x1404c4e30), so the adjusted pointer is passed here.
struct RefreshListNode {
    RefreshListNode* Next_00;
    std::uint8_t Pad_08[0x28];
    void* Payload_30;
};
static_assert(offsetof(RefreshListNode, Payload_30) == 0x30);

struct RefreshListOwner {
    std::uint8_t Pad_00[0x10];
    RefreshListNode* Sentinel_10;
};
static_assert(offsetof(RefreshListOwner, Sentinel_10) == 0x10);

// Adds the constant the thunk 0x14054dbf0 adds to its argument (add rcx, 0x28).
template <std::uintptr_t Offset>
void* Adjust_Pointer(void* pointer) {
    return static_cast<std::uint8_t*>(pointer) + Offset;
}

void Refresh_List_Payload_Keys_140483ea0(void* self) {
    auto* owner = static_cast<RefreshListOwner*>(self);
    RefreshListNode* node = owner->Sentinel_10->Next_00;
    if (node == owner->Sentinel_10) {
        return;
    }
    do {
        leaf::Refresh_Key_Values(Adjust_Pointer<0x28>(node->Payload_30));
        node = node->Next_00;
    } while (node != owner->Sentinel_10);
}
REIMPL_REPLACE(0x140483ea0, Refresh_List_Payload_Keys_140483ea0);

// ---- 0x14044b3f0 / 0x14044b3a0 ----------------------------------------------
// Two methods of one unidentified class. Both return 0 when the global at
// 0x140a78510 has a non-zero qword at +0x98 (tiny::Qword_Field_Nonzero), and
// otherwise return the byte at +0x81 zero-extended. The second one also
// returns 0 when its edx argument is 0x1b.
struct GatedFlagObject {
    std::uint8_t Pad_00[0x81];
    std::uint8_t Flag_81;
};
static_assert(offsetof(GatedFlagObject, Flag_81) == 0x81);

std::uint32_t Gated_Flag_14044b3f0(void* self) {
    if (tiny::Qword_Field_Nonzero<0x98>(engine::ui::Primary_GUI_Field<void,0>())) {
        return 0;
    }
    return static_cast<GatedFlagObject*>(self)->Flag_81;
}
REIMPL_REPLACE(0x14044b3f0, Gated_Flag_14044b3f0);

std::uint32_t Gated_Flag_Except_1b_14044b3a0(void* self, std::uint32_t code) {
    if (tiny::Qword_Field_Nonzero<0x98>(engine::ui::Primary_GUI_Field<void,0>())) {
        return 0;
    }
    if (code == 0x1b) {
        return 0;
    }
    return static_cast<GatedFlagObject*>(self)->Flag_81;
}
REIMPL_REPLACE(0x14044b3a0, Gated_Flag_Except_1b_14044b3a0);

// ---- 0x1404e1dc0 ------------------------------------------------------------
// Original name unknown. Returns false when `holder` (r8) or `first` (rcx) is
// null. Otherwise takes the int32 at +0x48 of `holder` as an index into the
// pointer table whose global is 0x140b31aa0 (when the flag byte r9b is set) or
// 0x140b31ab8 (when it is clear), and tail-calls the map lookup
// leaf::Map_Find_Value_By_Source_Key (0x140662a60) with that table entry, `first`
// and `second`.
struct TableIndexHolder {
    std::uint8_t Pad_00[0x48];
    std::int32_t Index_48;
};
static_assert(offsetof(TableIndexHolder, Index_48) == 0x48);

bool Find_Table_Entry_1404e1dc0(void* first, void* second, void* holder, std::uint8_t use_first_table) {
    if (holder == nullptr || first == nullptr) {
        return false;
    }
    const std::int32_t index = static_cast<TableIndexHolder*>(holder)->Index_48;
    void** table = (use_first_table != 0 ? engine::ai::Galactic_Perception_Shared().Active.First : engine::ai::Galactic_Perception_Shared().Inactive.First);
    void* entry = table[static_cast<std::ptrdiff_t>(index)];
    return leaf::Map_Find_Value_By_Source_Key_Entry(entry, first, reinterpret_cast<void**>(second));
}
REIMPL_REPLACE(0x1404e1dc0, Find_Table_Entry_1404e1dc0);

// ---- 0x140322730 ------------------------------------------------------------
// Unregisters the callback 0x140322400 from the vector at 0x140b2b378 (the
// counterpart of 0x1403226e0, which registers it). Only runs when the word at
// `flag` holds 1; then clears it, resets the dwords at 0x140a17250 and
// 0x140b2b398 and the qword at 0x140b2b3a0, and returns the removal result.
// The early exit leaves rax as it entered, so false is returned there.
bool Unregister_Callback_140322730(std::uint16_t* flag) {
    if ((*flag & 0xff) != 1) {
        return false;
    }
    *flag = 0;
    *reinterpret_cast<std::int32_t*>(&audio::Speech_Conversation_Phase()) = -1;
    *audio::Speech_Conversation_Field<std::uint32_t,0x0>() = 0;
    *audio::Speech_Conversation_Field<std::uint64_t,0x8>() = 0;
    void* callback = reinterpret_cast<void*>(&leaf::Advance_Hero_Clash_TI);
    return leaf::Remove_First_Vector_Pointer_BV(audio::Speech_Field<void,0x78>(), &callback);
}
REIMPL_REPLACE(0x140322730, Unregister_Callback_140322730);

// Formatting entry moved to foundation/formatting_legacy.cpp.

// ---- 0x140344190 ------------------------------------------------------------
// Resets a record: the qword at +0 becomes -1, the qword at +8, the dword at
// +0x10 and the byte at +0x14 become zero. Then the std::string vector at +0x18
// is cleared: every element (0x20 bytes, a std::string) is destroyed, and the
// end pointer is set back to the begin pointer.
struct StringVectorRecord {
    std::int64_t Field_00;
    std::uint64_t Field_08;
    std::int32_t Field_10;
    std::uint8_t Flag_14;
    std::uint8_t Pad_15[3];
    std::uint8_t* Begin_18;
    std::uint8_t* End_20;
};
static_assert(offsetof(StringVectorRecord, Field_10) == 0x10);
static_assert(offsetof(StringVectorRecord, Begin_18) == 0x18);
static_assert(offsetof(StringVectorRecord, End_20) == 0x20);

void Reset_String_Vector_Record_140344190(void* self) {
    auto* obj = static_cast<StringVectorRecord*>(self);
    obj->Field_00 = -1;
    obj->Field_08 = 0;
    obj->Field_10 = 0;
    obj->Flag_14 = 0;
    std::uint8_t* first = obj->Begin_18;
    std::uint8_t* last = obj->End_20;
    if ((static_cast<std::int64_t>(last - first) >> 5) != 0) {
        statics::Destroy_Range_Strings<0x20>(first, last);
        obj->End_20 = first;
    }
}
REIMPL_REPLACE(0x140344190, Reset_String_Vector_Record_140344190);

}  // namespace

namespace leaf {

// Entry points for other groups (their reimpl::call sites forward here).
void Reset_String_Vector_Record(void* self) {
    ::Reset_String_Vector_Record_140344190(self);
}

bool Find_Table_Entry(void* first, void* second, void* holder, std::uint8_t use_first_table) {
    return ::Find_Table_Entry_1404e1dc0(first, second, holder, use_first_table);
}

void* Construct_AIExecutionSystem(void* self, void* context) {
    return ::Construct_AIExecutionSystem(self, context);
}

}  // namespace leaf
namespace leaf { void* Construct_StdRangeError_Entry(void* self, const char* message) { return Construct_StdRangeError(self, message); } }  // 0x140570210

namespace leaf { void* Construct_SetUnitAbilityModeEvent_Entry(void* self, std::uint8_t flag) { return ::Construct_SetUnitAbilityModeEvent(self, flag); } }  // 0x14042fee0
namespace leaf { void* Construct_InvasionBlockStatus_Entry(void* self) { return ::Construct_InvasionBlockStatus(self); } }  // 0x140511820
namespace leaf { void* Construct_FleetManagementEvent_Entry(void* self) { return ::Construct_FleetManagementEvent(self); } }  // 0x1405af020
namespace leaf { void* Construct_CountedRecordArray_Entry(void* self) { return ::Construct_CountedRecordArray(self); } }  // 0x140490610

namespace leaf {bool Shutdown_Speech_Conversation_IT(std::uint16_t* flag){return Unregister_Callback_140322730(flag);}}

namespace engine::abilities {void* Construct_Tactical_Bribe(void* self){return ::Construct_TacticalBribeAbility(self);}}

namespace engine::ui {std::uint32_t Cinematic_Input_Flag(void* modal){return ::Gated_Flag_14044b3f0(modal);}}

namespace engine::modes {void* Construct_Score_List(void* self){return ::Construct_EmptyListHolder(self);}}
