#include "game/audio/music_database.hpp"
#include "game/modes/manager.hpp"
#include "game/application/startup_settings.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/renderable.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/leaf/leaf_e/leaf_e.hpp"

#include <windows.h>

#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"

namespace leaf_e {

namespace {

// First entry in list order whose hidden byte is zero and whose key matches,
// or null. A zero count returns null without walking the list.
ListedObject* Find_Visible_By_Key(ObjectListOwner* self, std::int32_t key) {
    if (self->Count_98 == 0) {
        return nullptr;
    }
    ListNode* head = self->Head_90;
    for (ListNode* node = head->Next_00; node != head; node = node->Next_00) {
        ListedObject* object = node->Value_10;
        if (object->Hidden_e0 == 0 && object->Key_00 == key) {
            return object;
        }
    }
    return nullptr;
}

}  // namespace

// 0x140022bf0. Original name unknown. Clears the pending flags and, when the
// pending value is nonzero and the global 0x140a13e10 is still zero, latches
// it into that global. The argument (dl, a byte) reaches the callee
// zero-extended in ecx.
void Reset_Pending_State(PendingState* self, std::uint8_t arg) {
    if (self->Flag_0d == 0) {
        return;
    }
    self->Flag_0d = 0;
    if (self->Flag_0c == 0) {
        return;
    }
    self->Flag_0c = 0;
    const std::int32_t value = self->Value_10;
    if (value != 0 && *engine::application::Startup_Field<std::int32_t >(&engine::application::Startup().Sync_Filter) == 0) {
        *engine::application::Startup_Field<std::int32_t >(&engine::application::Startup().Sync_Filter) = value;
    }
    *audio::Music_Field<std::uint8_t,0x80>() = 0;
    *audio::Primary_Sound_Manager_Field<std::uint8_t,0x94>() = 0;
    leaf::Process_Leaving_Players_ABX(static_cast<std::uint8_t>(arg));
    *engine::modes::Manager_Field<std::uint8_t,0x1e4>() = 0;
}

// 0x14013fc10. Original name unknown. Calls slot 15 (offset 0x78) of the
// object at +0xb0 when present, then returns bit 1 of the flags byte at +0x30.
bool Refresh_Child_And_Get_Flag_Bit1(FlaggedChainOwner* self) {
    return engine::graphics::Refresh_Renderable_Parent_Flag(self);
}

VirtualObject* Find_Chain_Owner_Of_Global_Node(FlaggedChainOwner* self) {
    return engine::graphics::Find_Renderable_Scene_As<VirtualObject>(self);
}

// 0x140141260. Original name unknown. Dispatches on the int mode at +0x44 to
// one of two layout helpers on the sub-object at +0xb4. Mode 0 uses the
// (value at +0x30 - product) pair, mode 1 uses four floats at +0x50..+0x5c.
// Other modes do nothing.


// 0x1401c2960. Original name unknown. First visible entry (hidden byte zero)
// with the given key in the object list, or null.
ListedObject* ObjectList_Find_By_Key(ObjectListOwner* self, std::int32_t key) {
    return Find_Visible_By_Key(self, key);
}

// 0x1401c3dd0. Original name unknown. Finds the visible entry with the key;
// resolves the name through leaf::Find_Entry_By_Name (0x1401e1ef0) and, when
// that yields an entry, calls 0x1401cc020 with the remaining arguments.
// p7 and p8 are bytes on the stack; p5 and p6 are 32-bit words.
void ObjectList_Find_Then_Call_Entry(ObjectListOwner* self, std::int32_t key, std::string* name,
                                     void* p4, std::uint32_t p5, std::uint32_t p6,
                                     std::uint8_t p7, std::uint8_t p8, void* p9) {
    ListedObject* object = Find_Visible_By_Key(self, key);
    if (object == nullptr) {
        return;
    }
    void* entry = leaf::Find_Entry_By_Name(object, name);
    if (entry != nullptr) {
        leaf::Add_List_Row_VH(entry, p4, p5, p6, p7, p8, reinterpret_cast<const char *>(p9));
    }
}

// 0x1401c4570. Original name unknown. Finds the visible entry with the key,
// resolves the name, and returns the result of 0x1401cea90 on the resolved
// entry. Returns -1 on any miss.
std::int32_t ObjectList_Find_Then_Get_Index(ObjectListOwner* self, std::int32_t key,
                                            std::string* name) {
    ListedObject* object = Find_Visible_By_Key(self, key);
    if (object == nullptr) {
        return -1;
    }
    void* entry = leaf::Find_Entry_By_Name(object, name);
    if (entry == nullptr) {
        return -1;
    }
    return static_cast<std::int32_t>(leaf::Selected_Entry_Id_Or_Minus1(entry));
}

// 0x1401c7500. Original name unknown. Finds the visible entry with the key,
// resolves the name, and stores value at +0x9c of the resolved entry.
void ObjectList_Find_Set_Field_9c(ObjectListOwner* self, std::int32_t key, std::string* name,
                                  std::int32_t value) {
    ListedObject* object = Find_Visible_By_Key(self, key);
    if (object == nullptr) {
        return;
    }
    void* entry = leaf::Find_Entry_By_Name(object, name);
    if (entry != nullptr) {
        static_cast<NamedEntry*>(entry)->Field_9c = value;
    }
}

}  // namespace leaf_e

// Forwarded from recovered code, so registered under the leaf namespace.

// 0x14012d430. Original name unknown. Sets bit 1 of byte [index] of the array
// at owner+0xe8 to the low bit of value (the original adds value to itself,
// so the bit is value*2 truncated to a byte).
void leaf::Set_Bit1_Of_Byte_At(void* owner, std::int32_t index, std::uint8_t value) {
    auto* self = static_cast<leaf_e::BitFlagOwner*>(owner);
    std::uint8_t* bytes = self->Holder_e8->Bytes_10;
    const auto shifted = static_cast<std::uint8_t>(value * 2);
    bytes[index] = static_cast<std::uint8_t>((bytes[index] & 0xfd) | shifted);
}

// 0x14012fba0. Original name unknown. Stores value at +0x2c, except when the
// current thread is the thread in global 0x140a155d0 and the global flag at
// 0x140a62740 is nonzero (the store is then skipped).
void leaf::Set_Byte_2c_Unless_Owner_Thread(void* owner, std::uint8_t value) {
    engine::graphics::Set_Shadow_Active(owner,value);
}

REIMPL_REPLACE(0x140022bf0, leaf_e::Reset_Pending_State);

REIMPL_REPLACE(0x1401c2960, leaf_e::ObjectList_Find_By_Key);
REIMPL_REPLACE(0x1401c3dd0, leaf_e::ObjectList_Find_Then_Call_Entry);
REIMPL_REPLACE(0x1401c4570, leaf_e::ObjectList_Find_Then_Get_Index);
REIMPL_REPLACE(0x1401c7500, leaf_e::ObjectList_Find_Set_Field_9c);
REIMPL_REPLACE(0x14012d430, leaf::Set_Bit1_Of_Byte_At);
// Native shadow active setter registered by terrain_shadow.cpp.

// Untyped entry point for other groups (leaf_api.hpp).

namespace engine::ui {
void Add_Named_Listbox_Row(void* manager,std::uint32_t id,const void* name,const void* columns,std::uint32_t row,std::uint32_t data,std::uint8_t select,std::uint8_t update,const char* image) {
    leaf_e::ObjectList_Find_Then_Call_Entry(static_cast<leaf_e::ObjectListOwner*>(manager),std::bit_cast<std::int32_t>(id),const_cast<std::string*>(static_cast<const std::string*>(name)),const_cast<void*>(columns),row,data,select,update,const_cast<char*>(image));
}
}

namespace engine::ui {
std::int32_t Selected_Named_Listbox_Row_Id(void* manager,std::uint32_t id,const void* name) {
    return leaf_e::ObjectList_Find_Then_Get_Index(static_cast<leaf_e::ObjectListOwner*>(manager),std::bit_cast<std::int32_t>(id),const_cast<std::string*>(static_cast<const std::string*>(name)));
}
void Set_Named_Listbox_Visible_Count(void* manager,std::uint32_t id,const void* name,std::uint32_t count) {
    leaf_e::ObjectList_Find_Set_Field_9c(static_cast<leaf_e::ObjectListOwner*>(manager),std::bit_cast<std::int32_t>(id),const_cast<std::string*>(static_cast<const std::string*>(name)),std::bit_cast<std::int32_t>(count));
}
}
