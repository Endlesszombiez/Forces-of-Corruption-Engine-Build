#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
// Leaf group dz: routines over a table of 72-byte (0x48) records and the
// object pointers they hold. Original names are unknown for all of them; the
// names describe what each routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

namespace leaf_dz {
namespace {

// 72-byte record of Record72Table. Only the fields the routines touch are named.
struct Record72 {
    std::uint8_t Byte00;
    std::uint8_t Unknown01[0x17];
    void* Object18;
    std::uint8_t Flag20;
    std::uint8_t Unknown21[0x27];
};
static_assert(sizeof(Record72) == 0x48);
static_assert(offsetof(Record72, Object18) == 0x18);
static_assert(offsetof(Record72, Flag20) == 0x20);

// Table object: enable byte at +0, record array at +0x20, count at +0x28.
struct Record72Table {
    std::uint8_t Enabled;
    std::uint8_t Unknown01[0x1f];
    Record72* Records;
    std::int32_t Count;
};
static_assert(offsetof(Record72Table, Records) == 0x20);
static_assert(offsetof(Record72Table, Count) == 0x28);

// Shared body of the two forwarders. The object held by the record is
// dereferenced at `offset`; when that pointer is set, the sub-object is passed
// to 0x1402d5290 with the global 0x140b27e60 as its first argument.
void Forward_Record72_Object_Sub(Record72Table* table, std::int32_t index, std::uintptr_t offset) {
    if (index == -1) return;
    if (index != leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>())) return;
    auto* object = static_cast<std::uint8_t*>(table->Records[index].Object18);
    if (object == nullptr) return;
    void* sub = *reinterpret_cast<void**>(object + offset);
    if (sub == nullptr) return;
    leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), sub, 0.0f, std::int32_t{0},
                       std::int32_t{0});
}

}  // namespace

// 0x1405289e0. Returns the Flag20 byte of record `index`, or 0 when the table is
// disabled or the index is outside [0, Count). The original's hit path is
// movzx eax (32-bit result); its miss path is xor al, al, so only al is defined
// there and callers test the low byte.
std::uint32_t Get_Record72_Flag20_Or_Zero(Record72Table* table, std::int32_t index) {
    if (table->Enabled != 0 && index >= 0 && index < table->Count) {
        return table->Records[index].Flag20;
    }
    return 0;
}

// 0x14052aee0. Stores `value` into Byte00 of record `index` when the index is
// inside [0, Count). The enable byte is not checked.
void Set_Record72_Byte00_If_In_Range(Record72Table* table, std::int32_t index, std::uint8_t value) {
    if (index >= 0 && index < table->Count) {
        table->Records[index].Byte00 = value;
    }
}

// 0x140528a10. Returns Byte00 of record `index` (no range check) only when the
// table is enabled, the global byte 0x140b15490 is clear, and either the flag
// test 0x14028afb0 on 0x140b153e0 returns false or the global byte 0x140b154bc
// has bit 4 set. Otherwise 0. The original's miss path leaves rax's upper bits
// from the callee; a 32-bit 0 is returned here.
std::uint32_t Get_Record72_Byte00_Gated(Record72Table* table, std::int32_t index) {
    if (table->Enabled == 0) return 0;
    if (*engine::modes::Manager_Field<std::uint8_t,0xb0>() != 0) return 0;
    const std::uint8_t test_result = static_cast<std::uint8_t>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()));
    if (test_result == 0 || (*engine::modes::Manager_Field<std::uint8_t,0xdc>() & 4) != 0) {
        return table->Records[index].Byte00;
    }
    return 0;
}

// 0x1405295f0. Forwards to the sub-object at +0x1390 of the record's object.
void Forward_Record72_Object_Sub_1390(Record72Table* table, std::int32_t index) {
    Forward_Record72_Object_Sub(table, index, 0x1390);
}

// 0x1405296d0. Same as 0x1405295f0 with the sub-object at +0x1360.
void Forward_Record72_Object_Sub_1360(Record72Table* table, std::int32_t index) {
    Forward_Record72_Object_Sub(table, index, 0x1360);
}

namespace {

// Value passed by address as the fifth argument; zeroed before the call.
struct Local16 {
    std::uint64_t Value;
    std::int32_t Extra;
};
static_assert(offsetof(Local16, Extra) == 0x8);

// Manager of id-indexed object pointers: table pointer at +0x27a8, count at +0x27b0.
struct IdTableManager {
    std::uint8_t Unknown00[0x27a8];
    void** Table;
    std::int32_t Count;
};
static_assert(offsetof(IdTableManager, Table) == 0x27a8);
static_assert(offsetof(IdTableManager, Count) == 0x27b0);

// Object with an id at +0x2c and a sub-object at +0x30.
struct IdObject {
    std::uint8_t Unknown00[0x2c];
    std::int32_t Id;
};
static_assert(offsetof(IdObject, Id) == 0x2c);

}  // namespace

// 0x140529660. When the object's id is below the manager's count, looks up the
// manager's table entry for that id and passes it, with the object's sub-object
// at +0x30, through 0x14029f810 (flag argument `flag`, two zero bytes). The
// returned pointer goes to 0x14038c730. Original names are unknown. The first
// argument is unused.
void Register_Id_Entry_With_Manager(void* unused, void* object, void* manager, std::int32_t flag) {
    (void)unused;
    auto* obj = static_cast<IdObject*>(object);
    auto* mgr = static_cast<IdTableManager*>(manager);
    if (obj->Id >= mgr->Count) return;
    Local16 local{};
    void* element = mgr->Table[obj->Id];
    std::uint8_t* global = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    void* target = *reinterpret_cast<void**>(global + 0x18);
    void* entry = static_cast<void*>(leaf::Create_Object_ZI(target, element, flag,
                                      static_cast<void*>(reinterpret_cast<std::uint8_t*>(obj) + 0x30),
                                      static_cast<void*>(&local), std::uint8_t{0}, std::uint8_t{0}));
    leaf::Attach_Object_Render_Model_UQ(entry);
}

}  // namespace leaf_dz

REIMPL_REPLACE(0x1405289e0, leaf_dz::Get_Record72_Flag20_Or_Zero);
REIMPL_REPLACE(0x14052aee0, leaf_dz::Set_Record72_Byte00_If_In_Range);
REIMPL_REPLACE(0x140528a10, leaf_dz::Get_Record72_Byte00_Gated);
REIMPL_REPLACE(0x1405295f0, leaf_dz::Forward_Record72_Object_Sub_1390);
REIMPL_REPLACE(0x1405296d0, leaf_dz::Forward_Record72_Object_Sub_1360);
REIMPL_REPLACE(0x140529660, leaf_dz::Register_Id_Entry_With_Manager);
namespace leaf { void Set_Record72_Byte00_If_In_Range_Entry(void* table, std::int32_t index, std::uint8_t value) { leaf_dz::Set_Record72_Byte00_If_In_Range(static_cast<leaf_dz::Record72Table*>(table), index, value); } }  // 0x14052aee0
