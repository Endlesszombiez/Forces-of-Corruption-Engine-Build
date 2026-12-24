#include "game/foundation/movement_order_fallback.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/allocation.hpp"
#include "game/players/control_source_query.hpp"
#include "game/render/model_link.hpp"
#include "game/events/ev_b/set_ability_autofire_event.hpp"
#include <memory>
#include "game/statics/record12_storage.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/foundation/type_value_vectors.hpp"
#include "game/config/game_constants.hpp"
#include <stdexcept>
#include "game/lua/script/instance_registry.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/gui_manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_water_effects.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/render_references.hpp"
#include "game/xml/document.hpp"
#include "game/players/registry_access.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
#include <algorithm>

namespace {
// Original names unknown. Layouts established by the assigned routines' loads/stores.
struct Child_Identity_Owner_SN {
    std::uint8_t Padding[0x28]; void* Object;
    std::uint8_t Padding30[0xc8]; foundation::IdentityMap Identities;
};
static_assert(offsetof(Child_Identity_Owner_SN, Object) == 0x28);
static_assert(offsetof(Child_Identity_Owner_SN, Identities) == 0xf8);
struct Ability_Owner_SN {
    std::uint8_t Padding[0x2b70]; std::uint8_t Pending;
    std::uint8_t Padding71[3]; std::int32_t First; std::int32_t Second;
};
static_assert(offsetof(Ability_Owner_SN, Pending) == 0x2b70);
static_assert(offsetof(Ability_Owner_SN, First) == 0x2b74);
static_assert(offsetof(Ability_Owner_SN, Second) == 0x2b78);
struct Storage_Client_SN { std::uint8_t Padding[0x2c]; std::uint32_t Flags; std::uint32_t Error; };
static_assert(offsetof(Storage_Client_SN, Flags) == 0x2c);
static_assert(offsetof(Storage_Client_SN, Error) == 0x30);
struct Steam_Context_SN { std::uint8_t Padding[0x40]; void* Storage; };
static_assert(offsetof(Steam_Context_SN, Storage) == 0x40);
struct Record44_SN { std::uint32_t Values[11]; };
static_assert(sizeof(Record44_SN) == 0x2c);
}

namespace leaf {
void* Delete_Scene_Subobject_SN(void* self, std::uint32_t flags) {
    return Delete_Scene_SH(static_cast<char*>(self) - 0x20, flags);
}
REIMPL_REPLACE(0x14019a308, leaf::Delete_Scene_Subobject_SN);
std::uint64_t Find_Child_Identity_SN(void* self, std::uint64_t key) {
    auto* owner = static_cast<Child_Identity_Owner_SN*>(self);
    if (Find_Global_Child_SF(owner->Object) && key) {
        foundation::IdentityNode* node;
        foundation::find_identity(&owner->Identities, &node, &key);
        if (node != owner->Identities.sentinel) return node->value;
    }
    return 0;
}
REIMPL_REPLACE(0x1406b8fd0, leaf::Find_Child_Identity_SN);
void Submit_Special_Ability_SN(void* self) {
    auto* owner = static_cast<Ability_Owner_SN*>(self);
    void* event = game_stl::Game_New(0x158);
    if (event) event = SpecialAbilityEvent_Construct_QE(event);
    reimpl::original<void (*)(void*, std::int32_t, std::int32_t, float)>(0x1404b5400)(event, owner->First, owner->Second, *engine::config::Game_Constants_Field<float,0x12140>());
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
    owner->Pending = 0; owner->First = 0x3fffff; owner->Second = 0x3fffff;
    auto* control = reinterpret_cast<leaf_c::FlagNode*>(leaf_c::Global_Table72_Value(0x3b9));
    if (!leaf_c::Has_Flag2_In_Chain(control)) {
        // Signature from call site 0x1403cd393/3a2: RCX control, DL=1;
        // R8 explicitly holds the vtable in both calls.
        using Enable = void (*)(void*, std::uint8_t, void*);
        auto** table = *reinterpret_cast<void***>(control);
        reinterpret_cast<Enable>(table[16])(control, 1, table);
        table = *reinterpret_cast<void***>(control);
        reinterpret_cast<Enable>(table[15])(control, 1, table);
    }
}
REIMPL_REPLACE(0x1403cd300, leaf::Submit_Special_Ability_SN);
bool Read_Steam_Storage_SN(void* self, const void* data, std::uint32_t length, std::uint64_t* size, void* identity) {
    return static_cast<engine::steam::Steam_Socket*>(self)->Receive(data,length,size,identity);
}
REIMPL_REPLACE(0x14006bf20, leaf::Read_Steam_Storage_SN);
void* Grow_String_Preserving_Terminator_SN(void* self, std::uint64_t extra) {
    auto* text = static_cast<game_stl::String*>(self);
    constexpr std::uint64_t maximum = 0x7fffffffffffffff;
    const auto size = text->Size, old_capacity = text->Capacity;
    if (maximum - size < extra) Throw_Vector_Too_Long_RW();
    std::uint64_t capacity = maximum;
    const auto rounded = (size + extra) | 0xf;
    if (rounded <= maximum && old_capacity <= maximum - (old_capacity >> 1))
        capacity = (std::max)(rounded, old_capacity + (old_capacity >> 1));
    auto* buffer = static_cast<char*>(game_stl::Allocate_Bytes(capacity + 1));
    text->Size = size + extra; text->Capacity = capacity;
    if (old_capacity >= 0x10) {
        char* old = text->Pointer;
        std::memmove(buffer, old, size + 1);
        game_stl::Deallocate_Bytes(old, old_capacity + 1);
    } else std::memmove(buffer, text->Buffer, size + 1);
    text->Pointer = buffer; return self;
}
REIMPL_REPLACE(0x140530850, leaf::Grow_String_Preserving_Terminator_SN);
void Grow_Zero_Records44_SN(void* self, std::uint64_t size) {
    auto* vector = static_cast<game_stl::Vector<Record44_SN>*>(self);
    constexpr std::uint64_t maximum = 0x5d1745d1745d174;
    if (size > maximum) {
        leaf::Throw_Container_Length_RX(); __assume(0);
    }
    const auto old_size = vector->size(), old_capacity = vector->capacity();
    auto capacity = maximum;
    if (old_capacity <= maximum - (old_capacity >> 1))
        capacity = (std::max)(old_capacity + (old_capacity >> 1), size);
    auto* buffer = static_cast<Record44_SN*>(static_cast<void*>(statics::Allocate<44>(self, capacity)));
    for (auto* record = buffer + old_size; record != buffer + size; ++record) *record = {};
    Copy_Records44_LK(self, vector->First, vector->Last, buffer);
    return reimpl::original<void (*)(void*, void*, std::uint64_t, std::uint64_t)>(0x14015d480)(self, buffer, size, capacity);
}
REIMPL_REPLACE(0x14015d120, leaf::Grow_Zero_Records44_SN);
}

#include "game/leaf/leaf_rt/leaf_api_rt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
namespace {
struct Reference_SN { void* Vtable; void** Reference_Vtable; };
static_assert(offsetof(Reference_SN, Reference_Vtable) == 8);
struct Triple_SN { std::uint32_t Values[3]; };
static_assert(sizeof(Triple_SN) == 12);
struct Player_Query_SN { std::uint8_t Padding[0x98]; void* Player; };
static_assert(offsetof(Player_Query_SN, Player) == 0x98);
struct Registry_Holder_SN { std::uint8_t Padding[0x18]; void* Registry; };
static_assert(offsetof(Registry_Holder_SN, Registry) == 0x18);
struct Related_Object_SN { std::uint8_t Padding[0x54]; std::int32_t Related_Id; };
static_assert(offsetof(Related_Object_SN, Related_Id) == 0x54);
struct Category_Type_SN { std::uint8_t Padding[0x1648]; std::uint64_t Categories; };
static_assert(offsetof(Category_Type_SN, Categories) == 0x1648);
}
namespace leaf {
void* Insert_Record44_Reallocate_SN(void* self, const void* position, const void* value) {
    auto* vector = static_cast<game_stl::Vector<Record44_SN>*>(self);
    const auto index = static_cast<const Record44_SN*>(position) - vector->First;
    const auto old_size = vector->size(), old_capacity = vector->capacity();
    constexpr std::uint64_t maximum = 0x5d1745d1745d174;
    if (old_size == maximum) { leaf::Throw_Container_Length_RX(); __assume(0); }
    auto capacity = maximum;
    if (old_capacity <= maximum - (old_capacity >> 1)) capacity = (std::max)(old_capacity + (old_capacity >> 1), old_size + 1);
    auto* buffer = static_cast<Record44_SN*>(static_cast<void*>(statics::Allocate<44>(self, capacity)));
    auto* inserted = buffer + index;
    auto* source = static_cast<const Record44_SN*>(value);
    for (unsigned i = 0; i != 11; ++i) inserted->Values[i] = source->Values[i];
    if (position == vector->Last) Copy_Records44_LK(self, vector->First, vector->Last, buffer);
    else {
        using Copy = void* (*)(void*, const void*, const void*, void*);
        reimpl::original<Copy>(0x14015d530)(self, vector->First, position, buffer);
        reimpl::original<Copy>(0x14015d530)(self, position, vector->Last, inserted + 1);
    }
    reimpl::original<void (*)(void*, void*, std::uint64_t, std::uint64_t)>(0x14015d480)(self, buffer, old_size + 1, capacity);
    return inserted;
}
REIMPL_REPLACE(0x14015ce30, leaf::Insert_Record44_Reallocate_SN);
void Reset_Reference_Vector_Capacity_SN(void* self, std::uint64_t requested) {
    auto* vector = static_cast<game_stl::Vector<Reference_SN*>*>(self);
    constexpr std::uint64_t maximum = 0x1fffffffffffffff;
    if (requested > maximum) { Throw_Container_Length_RX(); }
    const auto old_capacity = vector->First?vector->capacity():0;
    auto capacity = maximum;
    if (old_capacity <= maximum - (old_capacity >> 1)) capacity = (std::max)(requested, old_capacity + (old_capacity >> 1));
    if (vector->First) {
        gameobject::Release_Type_Secondary_Range(reinterpret_cast<void**>(vector->First),reinterpret_cast<void**>(vector->Last));
        game_stl::Deallocate_Bytes(vector->First, vector->capacity() * 8);
        vector->First = vector->Last = vector->End = nullptr;
    }
    if (capacity > maximum) { Throw_Bad_Array_New_Length_Entry(); }
    auto* buffer = static_cast<Reference_SN**>(game_stl::Allocate_Bytes(capacity * 8));
    vector->First = vector->Last = buffer; vector->End = buffer + capacity;
}
REIMPL_REPLACE(0x1403795b0, leaf::Reset_Reference_Vector_Capacity_SN);
void Assign_Triples_SN(void* self, const void* first, const void* last) {
    auto* vector = static_cast<game_stl::Vector<Triple_SN>*>(self);
    auto* source = static_cast<const Triple_SN*>(first);
    auto* end = static_cast<const Triple_SN*>(last);
    const auto count = static_cast<std::uint64_t>(end - source);
    auto old_size = vector->size();
    auto* destination = vector->First;
    auto* tail = vector->Last;
    if (count > old_size) {
        const auto old_capacity = vector->capacity();
        if (count > old_capacity) {
            constexpr std::uint64_t maximum = 0x1555555555555555;
            if (count > maximum) { leaf::Throw_Container_Length_RX(); __assume(0); }
            auto capacity = maximum;
            if (old_capacity <= maximum - (old_capacity >> 1)) capacity = (std::max)(count, old_capacity + (old_capacity >> 1));
            old_size = 0;
            if (destination) {
                game_stl::Deallocate_Bytes(destination, old_capacity * 12);
                vector->First = vector->Last = vector->End = nullptr;
            }
            destination = static_cast<Triple_SN*>(static_cast<void*>(statics::Allocate_Record12_Storage(self, capacity)));
            vector->First = vector->Last = destination;
            vector->End = destination + capacity; tail = destination;
        }
        const auto* middle = source + old_size;
        if (source != middle) {
            for (; source != middle; ++source, ++destination)
                for (unsigned j = 0; j != 3; ++j) destination->Values[j] = source->Values[j];
            tail = vector->Last;
        }
        for (; source != end; ++source, ++tail)
            for (unsigned j = 0; j != 3; ++j) tail->Values[j] = source->Values[j];
        vector->Last = tail;
    } else {
        auto* new_end = destination + count;
        for (; source != end; ++source, ++destination)
            for (unsigned j = 0; j != 3; ++j) destination->Values[j] = source->Values[j];
        vector->Last = new_end;
    }
}
REIMPL_REPLACE(0x14040abe0, leaf::Assign_Triples_SN);
bool Accumulate_Category_Type_Values_SN(void* self, void* table, double* result, std::uint8_t desired) {
    auto* query = static_cast<Player_Query_SN*>(self);
    if (!query->Player || !Query_Category_Weight_RT(self, table, result, desired)) return false;
    std::uint64_t categories = ~std::uint64_t{0};
    Lookup_Lua_Pointer_Bits_NL(table, *engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(), &categories);
    void* session = engine::modes::Manager_Field<void,0x0>();
    const bool all = leaf_f::Has_Kind3_Pointer_Not_Kind1(static_cast<leaf_f::KindOwner*>(session)) || reimpl::original<bool (*)(void*)>(0x14028af80)(session);
    float point[3]{};
    auto* game = *engine::modes::Manager_Field<Registry_Holder_SN*,0x38>();
    struct Pointer_List { void* Vtable; void** Data; std::int32_t Count; };
    static_assert(offsetof(Pointer_List, Data) == 8);
    static_assert(offsetof(Pointer_List, Count) == 0x10);
    auto* list = static_cast<Pointer_List*>(Filter_Objects_KX(game->Registry, 0x36, -1, -1, point, 0.0f, 0x7fffffff, -1));
    if (!list) return false;
    for (std::int32_t i = 0; i < list->Count; ++i) {
        void* object = list->Data[i];
        if (!object || reimpl::original<std::uint8_t (*)(void*, void*, std::uint32_t)>(0x14039a2c0)(object, query->Player, 0) != desired) continue;
        const auto id = static_cast<Related_Object_SN*>(object)->Related_Id;
        if (!all && id != 0x3fffff) {
            object = reimpl::original<void* (*)(void*, void*, std::int32_t)>(0x14028aa50)(session, *engine::modes::Manager_Field<void*,0x38>(), id);
            if (!object) continue;
        }
        auto* type = static_cast<Category_Type_SN*>(GameObject_Get_Effective_Type_OV(object));
        if (type && (type->Categories & categories)) *result = static_cast<double>(Get_Type_Scaled_Value_MC(type)) + *result;
    }
    return true;
}
REIMPL_REPLACE(0x1406d4180, leaf::Accumulate_Category_Type_Values_SN);
}

#include "game/net/bit_stream.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
namespace {
struct Script_Node_SN { Script_Node_SN* Next; Script_Node_SN* Previous; std::int32_t Id; std::uint32_t Padding; void* Script; };
static_assert(offsetof(Script_Node_SN, Id) == 0x10);
static_assert(offsetof(Script_Node_SN, Script) == 0x18);
struct Script_Bucket_SN { Script_Node_SN* First; Script_Node_SN* Last; };
struct Dialog_Node_SN { Dialog_Node_SN* Next; Dialog_Node_SN* Previous; void* Dialog; };
static_assert(offsetof(Dialog_Node_SN, Dialog) == 0x10);
struct Dialog_SN { std::uint8_t Padding[0xc8]; Dialog_Node_SN* Head; std::uint64_t Count; std::uint8_t PaddingD8[0x10]; void (*Notify)(void*); };
static_assert(offsetof(Dialog_SN, Head) == 0xc8);
static_assert(offsetof(Dialog_SN, Count) == 0xd0);
static_assert(offsetof(Dialog_SN, Notify) == 0xe8);
#pragma pack(push, 4)
struct Dialog_Message_SN {
    std::int32_t Type; std::uint32_t Padding; game_stl::String Text;
    std::uint8_t Flag; std::uint8_t Padding29[3]; std::uint64_t First, Second;
    std::uint32_t Padding3C; game_stl::WString Wide; std::uint64_t Tail[2];
};
#pragma pack(pop)
static_assert(offsetof(Dialog_Message_SN, Text) == 8);
static_assert(offsetof(Dialog_Message_SN, Flag) == 0x28);
static_assert(offsetof(Dialog_Message_SN, First) == 0x2c);
static_assert(offsetof(Dialog_Message_SN, Second) == 0x34);
static_assert(offsetof(Dialog_Message_SN, Wide) == 0x40);
static_assert(offsetof(Dialog_Message_SN, Tail) == 0x60);
static_assert(sizeof(Dialog_Message_SN) == 0x70);
struct Ice_Parameters_SN {
    std::uint8_t Padding[0x208]; void* Texture; void* Bump;
    std::uint8_t Padding218[0x68]; float Base_Transform[4], Bump_Transform[4];
    float Diffuse[3]; std::uint8_t Padding2AC[0x1c]; float Distortion;
    std::uint8_t Padding2CC[0x14]; float Time;
};
static_assert(offsetof(Ice_Parameters_SN, Texture) == 0x208);
static_assert(offsetof(Ice_Parameters_SN, Bump) == 0x210);
static_assert(offsetof(Ice_Parameters_SN, Base_Transform) == 0x280);
static_assert(offsetof(Ice_Parameters_SN, Bump_Transform) == 0x290);
static_assert(offsetof(Ice_Parameters_SN, Diffuse) == 0x2a0);
static_assert(offsetof(Ice_Parameters_SN, Distortion) == 0x2c8);
static_assert(offsetof(Ice_Parameters_SN, Time) == 0x2e0);
struct Ice_Shader_SN {
    std::uint8_t Padding[8]; Ice_Parameters_SN* Parameters;
    std::uint8_t Padding10[0x8c]; std::int32_t Texture_Index;
    std::uint8_t PaddingA0[8]; void* Effect;
    std::uint8_t PaddingB0[8]; std::int32_t Lookup_Index, Bump_Index;
};
static_assert(offsetof(Ice_Shader_SN, Parameters) == 8);
static_assert(offsetof(Ice_Shader_SN, Texture_Index) == 0x9c);
static_assert(offsetof(Ice_Shader_SN, Effect) == 0xa8);
static_assert(offsetof(Ice_Shader_SN, Lookup_Index) == 0xb8);
static_assert(offsetof(Ice_Shader_SN, Bump_Index) == 0xbc);
struct Record40_SN { std::uint64_t First[2], Second[2], Third; };
static_assert(sizeof(Record40_SN) == 40);
}
namespace leaf {
void Process_Remove_Breakpoint_Request_SN(void*, void*, void* stream) {
    auto* reader = static_cast<BitStreamClass*>(stream);
    const auto id = reader->Read_Bits(32), thread = reader->Read_Bits(32);
    game_stl::String name{}; game_stl::Construct_Empty(&name);
    reader->Read_String(*reinterpret_cast<std::string*>(&name));
    const auto line = reader->Read_Bits(32);
    game_stl::String extra{}; game_stl::Construct_Empty(&extra);
    reader->Read_String(*reinterpret_cast<std::string*>(&extra));
    Debug_Printf("LuaNetworkDebuggerClass::Process_Remove_Breakpoint_Request -- Script ID: %d, Thread ID: %d, Name: %s, Line: %d\012", id, thread, name.c_str(), line);
    const std::uint32_t seed = (id ^ 0xdeadbeef) & 0x7fffffff;
    const std::uint32_t mixed = (seed % 127773) * 16807 - (seed / 127773) * 2836;
    const auto hash = static_cast<std::int32_t>(mixed) < 0 ? mixed + 0x7fffffff : mixed;
    const auto index = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(hash))) & *engine::lua::Instance_Registry_Field<std::uint64_t,0x30>();
    auto* bucket = *engine::lua::Instance_Registry_Field<Script_Bucket_SN*,0x18>() + index;
    auto* sentinel = *engine::lua::Instance_Registry_Field<Script_Node_SN*,0x8>();
    auto* node = bucket->Last; void* script = nullptr;
    if (node != sentinel) {
        while (node->Id > static_cast<std::int32_t>(id)) {
            if (node == bucket->First) { node = sentinel; break; }
            node = node->Previous;
        }
        if (node != sentinel && node->Id >= static_cast<std::int32_t>(id)) script = node->Script;
    }
    Remove_Lua_Debug_Subscriptions_KX(script, static_cast<std::int32_t>(thread), &name, static_cast<std::int32_t>(line));
    game_stl::Tidy(&extra); game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x14024ed30, leaf::Process_Remove_Breakpoint_Request_SN);
void Destroy_Dialog_And_Notify_SN(void*, void* dialog) {
    engine::ui::Delete_Dialog_And_Notify(static_cast<engine::ui::Dialog*>(dialog));
}
REIMPL_REPLACE(0x1401c1380, leaf::Destroy_Dialog_And_Notify_SN);
void Set_Ice_Shader_Parameters_SN(void* object,void* context) {engine::graphics::Begin_Terrain_Ice_Effect(object,context);}
void* Insert_Record40_Reallocate_SN(void* self, const void* position, const void* value) {
    auto* vector = static_cast<game_stl::Vector<Record40_SN>*>(self);
    const auto index = static_cast<const Record40_SN*>(position) - vector->First;
    const auto size = vector->size(), old_capacity = vector->capacity();
    constexpr std::uint64_t maximum = 0x666666666666666;
    if (size == maximum) { leaf::Throw_Container_Length_RX(); __assume(0); }
    if (old_capacity > maximum - (old_capacity >> 1)) { reimpl::original<void (*)()>(0x1400225f0)(); __assume(0); }
    const auto capacity = (std::max)(size + 1, old_capacity + (old_capacity >> 1));
    if (capacity > maximum) { reimpl::original<void (*)()>(0x1400225f0)(); __assume(0); }
    auto* buffer = static_cast<Record40_SN*>(game_stl::Allocate_Bytes(capacity * 40));
    auto* inserted = buffer + index;
    // Original copies two sixteen-byte groups, then the final qword.
    std::memcpy(inserted->First, static_cast<const Record40_SN*>(value)->First, 16);
    std::memcpy(inserted->Second, static_cast<const Record40_SN*>(value)->Second, 16);
    inserted->Third = static_cast<const Record40_SN*>(value)->Third;
    if (position == vector->Last) std::memmove(buffer, vector->First, size * 40);
    else {
        std::memmove(buffer, vector->First, static_cast<std::size_t>(index) * 40);
        std::memmove(inserted + 1, position, static_cast<std::size_t>(vector->Last - static_cast<const Record40_SN*>(position)) * 40);
    }
    if (vector->First) game_stl::Deallocate_Bytes(vector->First, vector->capacity() * 40);
    vector->First = buffer; vector->Last = buffer + size + 1; vector->End = buffer + capacity;
    return inserted;
}
REIMPL_REPLACE(0x14051fd80, leaf::Insert_Record40_Reallocate_SN);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct Ability_Type_SN { std::uint8_t Padding[0xaf]; std::uint8_t Disabled; std::uint8_t PaddingB0[0x2300]; float Range; };
static_assert(offsetof(Ability_Type_SN, Disabled) == 0xaf);
static_assert(offsetof(Ability_Type_SN, Range) == 0x23b0);
struct Ability_Queue_Owner_SN { std::uint8_t Padding[0x1f0]; void* Queue; };
static_assert(offsetof(Ability_Queue_Owner_SN, Queue) == 0x1f0);
struct Active_Ability_SN { void* Vtable; void* Target; };
static_assert(offsetof(Active_Ability_SN, Target) == 8);
struct Ability_Object_SN {
    std::uint8_t Padding[0x58]; std::int32_t Owner;
    std::uint8_t Padding5C[0x4c]; Ability_Queue_Owner_SN* Locomotor;
    std::uint8_t PaddingB0[0x40]; Active_Ability_SN* Ability;
    std::uint8_t PaddingF8[0x1a0]; Ability_Type_SN* Type;
};
static_assert(offsetof(Ability_Object_SN, Owner) == 0x58);
static_assert(offsetof(Ability_Object_SN, Locomotor) == 0xa8);
static_assert(offsetof(Ability_Object_SN, Ability) == 0xf0);
static_assert(offsetof(Ability_Object_SN, Type) == 0x298);
struct Ability_Behavior_SN { void** Vtable; std::uint8_t Padding[0x20]; Ability_Object_SN* Object; };
static_assert(offsetof(Ability_Behavior_SN, Object) == 0x28);
struct Player_State_SN { std::uint8_t Padding[0x62]; std::uint8_t Flag; };
static_assert(offsetof(Player_State_SN, Flag) == 0x62);
struct Effect_SN { void** Vtable; std::uint8_t Padding[0x10]; game_stl::String Name; std::uint8_t Padding38[0x132]; std::uint8_t Restoring; };
static_assert(offsetof(Effect_SN, Name) == 0x18);
static_assert(offsetof(Effect_SN, Restoring) == 0x16a);
struct Named_Type_SN { std::uint8_t Padding[0xf8]; game_stl::String Name; };
static_assert(offsetof(Named_Type_SN, Name) == 0xf8);
struct Effect_Object_SN { std::uint8_t Padding[0x100]; void* Effects; std::uint8_t Padding108[0x190]; Named_Type_SN* Type; };
static_assert(offsetof(Effect_Object_SN, Effects) == 0x100);
static_assert(offsetof(Effect_Object_SN, Type) == 0x298);
struct Effect_Node_SN { Effect_Node_SN* Next; Effect_Node_SN* Previous; std::uint32_t Id; std::uint32_t Padding; };
static_assert(sizeof(Effect_Node_SN) == 0x18);
struct Effect_List_SN { Effect_Node_SN* Head; std::uint64_t Count; };
static_assert(offsetof(Effect_List_SN, Count) == 8);
struct Scoring_Type_SN { std::uint8_t Padding[0x13]; std::uint8_t First, Second; std::uint8_t Padding15[0xe3]; game_stl::String Name; };
static_assert(offsetof(Scoring_Type_SN, First) == 0x13);
static_assert(offsetof(Scoring_Type_SN, Second) == 0x14);
static_assert(offsetof(Scoring_Type_SN, Name) == 0xf8);
struct Scoring_Children_SN { std::uint8_t Padding[0x20]; void** Children; std::int32_t Count; };
static_assert(offsetof(Scoring_Children_SN, Children) == 0x20);
static_assert(offsetof(Scoring_Children_SN, Count) == 0x28);
struct Scoring_Mode_SN { std::uint8_t Padding[0x20]; void* Mode; };
static_assert(offsetof(Scoring_Mode_SN, Mode) == 0x20);
struct Scoring_Object_SN {
    void** Vtable; std::uint8_t Padding08[0x30]; std::uint8_t Signal[0x18]; std::int32_t Id;
    std::uint8_t Padding54[0xa4]; Scoring_Children_SN* Children;
    std::uint8_t Padding100[0x198]; Scoring_Type_SN* Type;
    std::uint8_t Padding2A0[0x18]; Scoring_Mode_SN* Mode;
    std::uint8_t Padding2C0[0x77]; std::int8_t Mode_Index;
};
static_assert(offsetof(Scoring_Object_SN, Signal) == 0x38);
static_assert(offsetof(Scoring_Object_SN, Id) == 0x50);
static_assert(offsetof(Scoring_Object_SN, Children) == 0xf8);
static_assert(offsetof(Scoring_Object_SN, Type) == 0x298);
static_assert(offsetof(Scoring_Object_SN, Mode) == 0x2b8);
static_assert(offsetof(Scoring_Object_SN, Mode_Index) == 0x337);
}
namespace leaf {
void Insert_Dword_Range_SN(void* self, void* position, const void* first, const void* last) {
    auto* vector = static_cast<game_stl::Vector<std::uint32_t>*>(self);
    auto* at = static_cast<std::uint32_t*>(position);
    auto* source = static_cast<const std::uint32_t*>(first);
    const auto count = static_cast<std::uint64_t>(static_cast<const std::uint32_t*>(last) - source);
    if (!count) return;
    auto* begin = vector->First; auto* end = vector->Last;
    if (count > static_cast<std::uint64_t>(vector->End - end)) {
        const auto size = static_cast<std::uint64_t>(end - begin), old_capacity = vector->capacity();
        constexpr std::uint64_t maximum = 0x3fffffffffffffff;
        if (count > maximum - size) { leaf::Throw_Container_Length_RX(); __assume(0); }
        auto capacity = maximum;
        if (old_capacity <= maximum - (old_capacity >> 1)) capacity = (std::max)(size + count, old_capacity + (old_capacity >> 1));
        auto* buffer = static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(self, capacity));
        const auto index = at - begin;
        std::memmove(buffer + index, source, count * 4);
        if (count == 1 && at == end) std::memmove(buffer, begin, size * 4);
        else {
            std::memmove(buffer, begin, static_cast<std::size_t>(index) * 4);
            std::memmove(buffer + index + count, at, static_cast<std::size_t>(end - at) * 4);
        }
        Reset_Vector_Dwords_IY(self, buffer, size + count, capacity);
    } else {
        const auto tail = static_cast<std::uint64_t>(end - at);
        if (count < tail) {
            auto* middle = end - count;
            std::memmove(end, middle, count * 4);
            vector->Last = end + count;
            std::memmove(at + count, at, static_cast<std::size_t>(middle - at) * 4);
        } else {
            std::memmove(at + count, at, tail * 4);
            vector->Last = at + count + tail;
        }
        std::memmove(at, source, count * 4);
    }
}
REIMPL_REPLACE(0x1406bde90, leaf::Insert_Dword_Range_SN);
bool Can_Execute_Queued_Ability_SN(void* self) {
    auto* behavior = static_cast<Ability_Behavior_SN*>(self);
    auto* ability = behavior->Object->Ability;
    if (!ability || !Byte_D1_Of_Ptr_298_Or_Zero(behavior->Object) ||
        !gameobject::Get_Type_Flag_Byte(reinterpret_cast<GameObjectClass*>(behavior->Object), true) ||
        behavior->Object->Type->Disabled || GameObject_Can_Move_OT(behavior->Object) ||
        GameObjectClass_Is_Locomotor_State24_OI(behavior->Object)) return false;
    void* target = nullptr; auto* locomotor = behavior->Object->Locomotor;
    if (locomotor && locomotor->Queue) target = Find_Queued_Target_CF(locomotor->Queue, nullptr, -1);
    // Signature from call site 0x140568f19: RCX behavior, RDX its vtable;
    // AL is tested; no other defined arguments after queue query.
    using Check = bool (*)(void*, void*);
    if (reinterpret_cast<Check>(behavior->Vtable[33])(self, behavior->Vtable)) return true;
    void* players = ::players::Primary_Field<void>();
    if (collision::Find_Owner_By_Index(players, behavior->Object->Owner)) {
        void* player = collision::Find_Owner_By_Index(players, behavior->Object->Owner);
        if ( ::players::Control_Source_Present<bool, void*>(player) && !static_cast<Player_State_SN*>(player)->Flag) return true;
    }
    if (target != ability->Target) return false;
    if (behavior->Object->Type->Range > 0.0f) return true;
    if (!reimpl::original<std::int32_t (*)(void*)>(0x14041afb0)(locomotor->Queue)) return false;
    void* record = foundation::First_Movement_Order(locomotor->Queue);
    if (Has_Mask_Bits_SD(record, 1)) return true;
    record = foundation::First_Movement_Order(locomotor->Queue);
    return Has_Mask_Bits_SD(record, 2);
}
REIMPL_REPLACE(0x140568e60, leaf::Can_Execute_Queued_Ability_SN);
void Restore_Object_Effect_SN(void* self, void* object, void* source) {
    if (!object) return;
    auto* effect = static_cast<Effect_SN*>(self);
    auto* target = static_cast<Effect_Object_SN*>(object);
    effect->Restoring = 1;
    Debug_Printf("%s is RESTORING %s's %s effect.\012", static_cast<Effect_Object_SN*>(source)->Type->Name.c_str(), target->Type->Name.c_str(), effect->Name.c_str());
    if (!target->Effects) return; // Original leaves Restoring set on this path.
    auto* list = static_cast<Effect_List_SN*>(Find_Crc_Keyed_Entry(target->Effects, *reinterpret_cast<std::string*>(&effect->Name)));
    auto* node = list->Head->Next;
    while (node != list->Head) {
        auto* game = *engine::modes::Manager_Field<Registry_Holder_SN*,0x38>();
        void* found = collision::Find_Object_By_Id(game->Registry, node->Id);
        if (!found) {
            auto* next = node->Next;
            node->Previous->Next = next; node->Next->Previous = node->Previous;
            --list->Count; game_stl::Game_Delete(node, 0x18); node = next;
        } else {
            // Signature from call site 0x14048eade: RCX effect, RDX target,
            // R8 is the object returned by lookup; return ignored, slot 30.
            using Restore = void (*)(void*, void*, void*);
            reinterpret_cast<Restore>(effect->Vtable[30])(self, object, found);
            node = node->Next;
        }
    }
    effect->Restoring = 0;
}
REIMPL_REPLACE(0x14048e9e0, leaf::Restore_Object_Effect_SN);
void Listen_To_Scoring_Object_SN(void* self, void* object) {
    auto* unit = static_cast<Scoring_Object_SN*>(object);
    void* mode = unit->Mode->Mode;
    // Signature from call site 0x1404864ae: RCX mode, RDX incoming object;
    // EAX tested. No other argument register is defined by this routine.
    using Get_Mode = std::int32_t (*)(void*, void*);
    if ((*reinterpret_cast<Get_Mode**>(mode))[28](mode, object) == 0 && unit->Mode_Index == -1) {
        auto* type = static_cast<leaf_c::BitTableOwner*>(GameObject_Get_Effective_Type_OV(object));
        if (!leaf_c::Bit_Test_Table(type, 0x5e, -1) && !leaf_c::Bit_Test_Table(type, 0x5f, -1) &&
            !leaf_c::Bit_Test_Table(type, 0x60, -1) && !leaf_c::Bit_Test_Table(type, 0x61, -1)) return;
    }
    auto* children = unit->Children;
    if (children) for (std::int32_t i = 0; i < children->Count; ++i) {
        auto* child = static_cast<Scoring_Object_SN*>(children->Children[i]);
        if (child && (child->Type->First || child->Type->Second)) {
            Attach_Signal_If_Present_QP(statics::Signal_Generator(), child->Signal, self, 0x1a);
            Attach_Signal_If_Present_QP(statics::Signal_Generator(), child->Signal, self, 0x25);
            Attach_Signal_If_Present_QP(statics::Signal_Generator(), child->Signal, self, 0x27);
        }
    }
    Debug_Printf("GameScoring -- Listening to new Object: %s (%d)\012", unit->Type->Name.c_str(), unit->Id);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(), unit->Signal, self, 0x1a);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(), unit->Signal, self, 0x25);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(), unit->Signal, self, 0x27);
    // Signature from call site 0x14048665b: RCX object, EDX=0x29, RAX tested.
    using Query = void* (*)(void*, std::uint32_t);
    if (reinterpret_cast<Query>(unit->Vtable[2])(object, 0x29))
        Attach_Signal_If_Present_QP(statics::Signal_Generator(), unit->Signal, self, 0x22);
}
REIMPL_REPLACE(0x140486490, leaf::Listen_To_Scoring_Object_SN);
}

namespace {
struct String_Key_SN { game_stl::String Name; std::uint32_t Key; std::uint32_t Padding; };
static_assert(offsetof(String_Key_SN, Key) == 0x20);
static_assert(sizeof(String_Key_SN) == 0x28);
struct Special_Ability_XML_SN {
    std::uint8_t Padding[0x68]; game_stl::String Icon; std::uint32_t Icon_CRC;
    std::uint8_t Padding8C[0x9c]; game_stl::String Armor, Damage;
    std::uint32_t Armor_CRC, Damage_CRC;
    std::uint8_t Padding170[0xb8]; game_stl::String Name; std::uint32_t Name_CRC;
};
static_assert(offsetof(Special_Ability_XML_SN, Icon) == 0x68);
static_assert(offsetof(Special_Ability_XML_SN, Icon_CRC) == 0x88);
static_assert(offsetof(Special_Ability_XML_SN, Armor) == 0x128);
static_assert(offsetof(Special_Ability_XML_SN, Damage) == 0x148);
static_assert(offsetof(Special_Ability_XML_SN, Armor_CRC) == 0x168);
static_assert(offsetof(Special_Ability_XML_SN, Damage_CRC) == 0x16c);
static_assert(offsetof(Special_Ability_XML_SN, Name) == 0x228);
static_assert(offsetof(Special_Ability_XML_SN, Name_CRC) == 0x248);
}
namespace leaf {
void* Insert_String_Key_Reallocate_SN(void* self, void* position, void* value) {
    auto* vector = static_cast<game_stl::Vector<String_Key_SN>*>(self);
    auto* at = static_cast<String_Key_SN*>(position);
    const auto index = at - vector->First;
    const auto size = vector->size(), old_capacity = vector->capacity();
    constexpr std::uint64_t maximum = 0x666666666666666;
    if (size == maximum) { leaf::Throw_Container_Length_RX(); __assume(0); }
    auto capacity = maximum;
    if (old_capacity <= maximum - (old_capacity >> 1)) capacity = (std::max)(size + 1, old_capacity + (old_capacity >> 1));
    auto* buffer = static_cast<String_Key_SN*>(static_cast<void*>(statics::Allocate<40>(self, capacity)));
    auto* inserted = buffer + index; auto* source = static_cast<String_Key_SN*>(value);
    inserted->Name.Pointer = nullptr; inserted->Name.Size = 0; inserted->Name.Capacity = 0;
    inserted->Name = source->Name; game_stl::Construct_Empty(&source->Name); inserted->Key = source->Key;
    using Move = void* (*)(void*, void*, void*, std::uintptr_t);
    if (at == vector->Last) reimpl::original<Move>(0x1405a6090)(vector->First, vector->Last, buffer, reinterpret_cast<std::uintptr_t>(self));
    else {
        reimpl::original<Move>(0x1405a6090)(vector->First, at, buffer, reinterpret_cast<std::uintptr_t>(self));
        reimpl::original<Move>(0x1405a6090)(at, vector->Last, inserted + 1, reinterpret_cast<std::uintptr_t>(self));
    }
    if (vector->First) {
        reimpl::original<void (*)(void*, void*, void*)>(0x14032f9f0)(vector->First, vector->Last, self);
        game_stl::Deallocate_Bytes(vector->First, vector->capacity() * 40);
    }
    vector->First = buffer; vector->Last = buffer + size + 1; vector->End = buffer + capacity;
    return inserted;
}
REIMPL_REPLACE(0x1405a5df0, leaf::Insert_String_Key_Reallocate_SN);
void* Insert_Triple_Reallocate_SN(void* self, void* position, const void* value) {
    auto* vector = static_cast<game_stl::Vector<Triple_SN>*>(self);
    auto* at = static_cast<Triple_SN*>(position);
    const auto index = vector->First ? at - vector->First : 0;
    const auto size = vector->size(), old_capacity = vector->capacity();
    constexpr std::uint64_t maximum = 0x1555555555555555;
    if (size == maximum) throw std::length_error("vector too long");
    auto capacity = maximum;
    if (old_capacity <= maximum - (old_capacity >> 1)) capacity = (std::max)(size + 1, old_capacity + (old_capacity >> 1));
    auto* buffer = static_cast<Triple_SN*>(game_stl::Allocate_Bytes(capacity * sizeof(Triple_SN)));
    auto* inserted = buffer + index;
    std::memcpy(inserted, value, 8); inserted->Values[2] = static_cast<const Triple_SN*>(value)->Values[2];
    auto* src = vector->First; auto* dest = buffer;
    auto* end = at == vector->Last ? vector->Last : at;
    for (; src != end; ++src, ++dest) { std::memcpy(dest, src, 8); dest->Values[2] = src->Values[2]; }
    if (at != vector->Last) for (dest = inserted + 1, end = vector->Last, src = at; src != end; ++src, ++dest) {
        std::memcpy(dest, src, 8); dest->Values[2] = src->Values[2];
    }
    if (vector->First) game_stl::Deallocate_Bytes(vector->First, vector->capacity() * 12);
    vector->First = buffer; vector->Last = buffer + size + 1; vector->End = buffer + capacity;
    return inserted;
}
REIMPL_REPLACE(0x1402c2da0, leaf::Insert_Triple_Reallocate_SN);
void Read_Special_Ability_XML_SN(void* self,void* cursor){engine::abilities::Parse_Unit(self,cursor);}
REIMPL_REPLACE(0x1405659c0, leaf::Read_Special_Ability_XML_SN);
}

#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
namespace {
struct Effect_Key_SN { std::uint8_t Bytes[0x20]; };
struct Permanent_Effect_Node_SN { Permanent_Effect_Node_SN* Next; Permanent_Effect_Node_SN* Previous; std::uint8_t Permanent; std::uint8_t Padding11[3]; std::int32_t Expiration; std::uint32_t CRC; std::uint32_t Padding1C; Effect_Key_SN Key; };
static_assert(offsetof(Permanent_Effect_Node_SN, Permanent) == 0x10);
static_assert(offsetof(Permanent_Effect_Node_SN, Expiration) == 0x14);
static_assert(offsetof(Permanent_Effect_Node_SN, CRC) == 0x18);
static_assert(offsetof(Permanent_Effect_Node_SN, Key) == 0x20);
static_assert(sizeof(Permanent_Effect_Node_SN) == 0x40);
struct Effect_Player_SN { std::uint8_t Padding[0x180]; Permanent_Effect_Node_SN* Head; std::uint64_t Count; };
static_assert(offsetof(Effect_Player_SN, Head) == 0x180);
static_assert(offsetof(Effect_Player_SN, Count) == 0x188);
struct Effect_Source_Type_SN { std::uint8_t Padding[0x120]; game_stl::String Name; };
static_assert(offsetof(Effect_Source_Type_SN, Name) == 0x120);
struct Effect_Source_SN { std::uint8_t Padding[0x58]; std::uint32_t Owner; std::uint8_t Padding5C[0x23c]; Effect_Source_Type_SN* Type; };
static_assert(offsetof(Effect_Source_SN, Owner) == 0x58);
static_assert(offsetof(Effect_Source_SN, Type) == 0x298);
}
namespace leaf {
void Grow_Intrusive_Pointer_Vector_SN(void* self, std::uint64_t size) {
    auto* vector = static_cast<game_stl::Vector<void*>*>(self);
    constexpr std::uint64_t maximum = 0x1fffffffffffffff;
    if (size > maximum) { leaf::Throw_Container_Length_RX(); __assume(0); }
    const auto old_size = vector->size(), old_capacity = vector->capacity();
    if (old_capacity > maximum - (old_capacity >> 1)) { reimpl::original<void (*)()>(0x1400225f0)(); __assume(0); }
    const auto capacity = (std::max)(size, old_capacity + (old_capacity >> 1));
    if (capacity > maximum) { reimpl::original<void (*)()>(0x1400225f0)(); __assume(0); }
    auto* buffer = static_cast<void**>(game_stl::Allocate_Bytes(capacity * 8));
    for (auto* p = buffer + old_size; p != buffer + size; ++p) *p = nullptr;
    auto* last = vector->Last; auto* out = buffer;
    for (auto* p = vector->First; p != last; ++p, ++out) {
        void* object = *p; *out = object;
        if (object) {
            // Signature from call site 0x1406883ca: RCX pointee only,
            // slot 0 retain; no result read.
            using Retain = void (*)(void*);
            (*reinterpret_cast<Retain**>(object))[0](object);
        }
    }
    if (vector->First) {
        last = vector->Last;
        for (auto* p = vector->First; p != last; ++p) if (void* object = *p) {
            // Signature from call site 0x14068842b: RCX pointee only,
            // slot 1 release; no result read.
            using Release = void (*)(void*);
            (*reinterpret_cast<Release**>(object))[1](object);
        }
        game_stl::Deallocate_Bytes(vector->First, vector->capacity() * 8);
    }
    vector->First = buffer; vector->Last = buffer + size; vector->End = buffer + capacity;
}
REIMPL_REPLACE(0x140688220, leaf::Grow_Intrusive_Pointer_Vector_SN);
void Parse_Wide_Table_Field_SN(void*, const wchar_t* text, std::int32_t length, std::int32_t* index, void* result, std::uint8_t* newline, std::uint8_t* quoted) {
    auto* output = static_cast<game_stl::WString*>(result);
    output->Size = 0;
    (output->Capacity >= 8 ? output->Pointer : output->Buffer)[0] = 0;
    *newline = 0; *quoted = 0;
    auto* cursor = text + *index;
    if (*cursor == L'"') { ++*index; ++cursor; }
    if (*index >= length) return;
    for (;;) {
        const wchar_t ch = *cursor;
        if (ch == L'\t') { if (*cursor == L'\t') ++*index; return; }
        if (ch == L'\r' || ch == L'\n') break;
        if (ch != L'"') {
            const auto size = output->Size, capacity = output->Capacity;
            if (size < capacity) {
                output->Size = size + 1;
                auto* buffer = capacity >= 8 ? output->Pointer : output->Buffer;
                buffer[size] = ch; buffer[size + 1] = 0;
            } else {
                constexpr std::uint64_t maximum = 0x7ffffffffffffffe;
                if (maximum - size < 1) Throw_Vector_Too_Long_RW();
                auto grown = (size + 1) | 7;
                if (grown > maximum || capacity > maximum - (capacity >> 1)) grown = maximum;
                else grown = (std::max)(grown, capacity + (capacity >> 1));
                auto* buffer = static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(output, grown + 1));
                output->Capacity = grown; output->Size = size + 1;
                if (capacity >= 8) {
                    auto* old = output->Pointer; std::memmove(buffer, old, size * 2);
                    buffer[size] = ch; buffer[size + 1] = 0;
                    game_stl::Deallocate_Bytes(old, capacity * 2 + 2);
                } else { std::memmove(buffer, output->Buffer, size * 2); buffer[size] = ch; buffer[size + 1] = 0; }
                output->Pointer = buffer;
            }
        }
        ++*index; ++cursor;
        if (*index >= length) { if (*cursor == L'\t') ++*index; return; }
    }
    const auto* next = cursor + 1;
    *newline = 1;
    if (*index + 1 < length && *next == L'"') *quoted = 1;
    else if (*quoted != 1) { if (*cursor == L'\t') ++*index; return; }
    *newline = 0; ++*index; cursor = next;
    if (*next == L'"') {
        ++cursor; ++*index;
        if (*cursor == L'\r' || *cursor == L'\n') {
            ++cursor; ++*index; *newline = 1;
            if (*cursor == L'\r' || *cursor == L'\n') { ++cursor; ++*index; *newline = 1; }
        }
    }
    while (*cursor == L'\r' || *cursor == L'\n') {
        ++cursor; ++*index; if (*index >= length) return;
    }
    if (*cursor == L'\t') ++*index;
}
REIMPL_REPLACE(0x1401fc830, leaf::Parse_Wide_Table_Field_SN);
bool Queue_Permanent_Effect_SN(void* self, void* object, void* source) {
    // Signature from call site 0x14070d143: RCX effect, RDX object,
    // R8 source are unchanged entry arguments; AL tested, slot 5.
    using Enabled = bool (*)(void*, void*, void*);
    if (!(*reinterpret_cast<Enabled**>(self))[5](self, object, source)) return false;
    void* game = *engine::modes::Manager_Field<void*,0x38>();
    if (!game) return false;
    // Signature from call site 0x14070d164: RCX game only, AL tested, slot 30.
    using Active = bool (*)(void*);
    if (!(*reinterpret_cast<Active**>(game))[30](game)) return false;
    auto* unit = static_cast<Effect_Source_SN*>(object);
    // Signature from call site 0x14070d17b: RCX game, EDX owner, RAX pointer.
    using Player = void* (*)(void*, std::uint32_t);
    auto* player = static_cast<Effect_Player_SN*>((*reinterpret_cast<Player**>(game))[68](game, unit->Owner));
    if (!player) return false;
    const auto& name = unit->Type->Name;
    game_stl::String copy;
    const auto size = name.Size;
    if (size < 16) { std::memcpy(copy.Buffer, name.c_str(), 16); copy.Size = size; copy.Capacity = 15; }
    else {
        copy.Capacity = (std::min)(size | 15, std::uint64_t{0x7fffffffffffffff});
        copy.Pointer = static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity + 1));
        std::memmove(copy.Pointer, name.c_str(), size + 1); copy.Size = size;
    }
    Effect_Key_SN temporary, key;
    void* record = Init_Object_Key_From_Name(self, &temporary, object, 4);
    Copy_Object_Key_Record_Entry(&key, record);
    const char* characters = copy.c_str();
    const auto crc = characters ? crc32_bytes_Entry(characters, static_cast<std::uint32_t>(std::strlen(characters)), 0) : 0;
    auto* head = player->Head;
    if (player->Count == 0x3ffffffffffffff) { reimpl::original<void (*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0)); __assume(0); }
    auto* node = static_cast<Permanent_Effect_Node_SN*>(game_stl::Game_New(0x40));
    // Duration constant at 0x140891814 is -1.0f; the timed-expiration branch is unreachable.
    node->Permanent = 1; node->Expiration = -1; node->CRC = crc;
    Copy_Object_Key_Record_Entry(&node->Key, &key);
    ++player->Count;
    auto* previous = head->Previous; node->Previous = previous; node->Next = head; head->Previous = node; previous->Next = node;
    Clear_Object_Key_Record(&key); Clear_Object_Key_Record(&temporary); game_stl::Tidy(&copy);
    Apply_Effect_To_Two_Objects_CG(self, object, source); return true;
}
REIMPL_REPLACE(0x14070d120, leaf::Queue_Permanent_Effect_SN);
}

#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {
struct Material_SN {
    void* Texture; std::uint8_t Padding08[0x20]; float Diffuse[3], Specular[3], Shininess;
    std::uint8_t Padding44[0xc]; float U[4], V[4]; std::uint8_t Padding70[0x18]; void* Extra;
    std::uint8_t Padding90[0x20];
};
static_assert(offsetof(Material_SN, Diffuse) == 0x28);
static_assert(offsetof(Material_SN, Specular) == 0x34);
static_assert(offsetof(Material_SN, Shininess) == 0x40);
static_assert(offsetof(Material_SN, U) == 0x50);
static_assert(offsetof(Material_SN, V) == 0x60);
static_assert(offsetof(Material_SN, Extra) == 0x88);
static_assert(sizeof(Material_SN) == 0xb0);
struct Material_Array_SN { std::uint8_t Padding[0xc8]; Material_SN* Materials; };
static_assert(offsetof(Material_Array_SN, Materials) == 0xc8);
struct Material_Shader_SN { std::uint8_t Padding[0xc0]; void* Effect; std::uint32_t PaddingC8; std::int32_t Texture, Secondary, Extra; };
static_assert(offsetof(Material_Shader_SN, Effect) == 0xc0);
static_assert(offsetof(Material_Shader_SN, Texture) == 0xcc);
static_assert(offsetof(Material_Shader_SN, Secondary) == 0xd0);
static_assert(offsetof(Material_Shader_SN, Extra) == 0xd4);
struct Material_Renderer_SN { Material_Array_SN* Array; Material_Shader_SN* Shader; std::uint8_t Padding10[0x88]; void* Debug_Texture; };
static_assert(offsetof(Material_Renderer_SN, Array) == 0);
static_assert(offsetof(Material_Renderer_SN, Shader) == 8);
static_assert(offsetof(Material_Renderer_SN, Debug_Texture) == 0x98);
struct Material_Batch_SN { std::uint32_t Primitives; std::int32_t Vertices; std::uint8_t Padding08[8]; std::int32_t Material; std::uint32_t Padding14; void* Indices; void* Texture; };
static_assert(offsetof(Material_Batch_SN, Primitives) == 0);
static_assert(offsetof(Material_Batch_SN, Vertices) == 4);
static_assert(offsetof(Material_Batch_SN, Material) == 0x10);
static_assert(offsetof(Material_Batch_SN, Indices) == 0x18);
static_assert(offsetof(Material_Batch_SN, Texture) == 0x20);
struct Render_Stats_SN { float Vertices, Draws; std::uint8_t Padding08[0x28]; };
static_assert(sizeof(Render_Stats_SN) == 0x30);
static_assert(offsetof(Render_Stats_SN, Vertices) == 0);
static_assert(offsetof(Render_Stats_SN, Draws) == 4);
struct Autofire_Ability_SN { std::uint8_t Padding[0x18]; std::int32_t Kind; std::uint8_t Padding1C[0x230]; std::uint8_t Autofire; };
static_assert(offsetof(Autofire_Ability_SN, Kind) == 0x18);
static_assert(offsetof(Autofire_Ability_SN, Autofire) == 0x24c);
struct Autofire_Type_SN { std::uint8_t Padding[0x1ab0]; Autofire_Ability_SN** First; Autofire_Ability_SN** Last; };
static_assert(offsetof(Autofire_Type_SN, First) == 0x1ab0);
static_assert(offsetof(Autofire_Type_SN, Last) == 0x1ab8);
struct Autofire_Object_SN { std::uint8_t Padding[0x58]; std::int32_t Owner; std::uint8_t Padding5C[0x344]; std::uint8_t Flags; };
static_assert(offsetof(Autofire_Object_SN, Owner) == 0x58);
static_assert(offsetof(Autofire_Object_SN, Flags) == 0x3a0);
struct Autofire_Registry_SN { std::uint8_t Padding[0x68]; std::int32_t Count; };
static_assert(offsetof(Autofire_Registry_SN, Count) == 0x68);
}
namespace leaf {
void Draw_Material_Batch_SN(void* self, void* batch) {
    engine::graphics::Draw_Terrain_Material(self,batch);
}
void Set_Local_Ability_Autofire_SN(std::uint8_t enabled) {
    auto* game = *engine::modes::Manager_Field<Registry_Holder_SN*,0x38>();
    // Signature from call sites 0x1400a2d69/7a: RCX game, EAX mode.
    using Mode = std::int32_t (*)(void*);
    if ((*reinterpret_cast<Mode**>(game))[28](game) != 1 && (*reinterpret_cast<Mode**>(game))[28](game) != 2) return;
    auto* registry = static_cast<Autofire_Registry_SN*>(game->Registry);
    for (std::int32_t i = 0; i < registry->Count; ++i) {
        auto* object = static_cast<Autofire_Object_SN*>(Cached_List_Element_At_Entry(registry, i));
        if (!object || (object->Flags & 2)) continue;
        const auto owner = object->Owner;
        if (owner != Current_Pointer_Field_4C(::players::Primary_Field<void>())) continue;
        auto* type = static_cast<Autofire_Type_SN*>(GameObject_Get_Effective_Type_OV(object));
        for (std::uint32_t j = 0; j < static_cast<std::uint64_t>(type->Last - type->First); ++j) {
            auto* ability = type->First[j];
            const auto kind = ability->Kind;
            if (!ability->Autofire || static_cast<std::uint32_t>(kind - 1) > 0x4b) continue;
            foundation::OwnedTrivialVector<void*> objects;
            objects.Append(object);
            std::unique_ptr<EventClass> event(events::Create_Set_Ability_Autofire_Event());
            events::Initialize_Ability_Autofire(event.get(), &objects, kind, enabled);
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event.release());
        }
    }
}
REIMPL_REPLACE(0x1400a2d50, leaf::Set_Local_Ability_Autofire_SN);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
namespace {
struct Gui_Index_Data_SN { std::uint8_t Padding[8]; std::int32_t Index; std::uint8_t PaddingC[0x26]; std::uint8_t Broadcast; };
static_assert(offsetof(Gui_Index_Data_SN, Index) == 8);
static_assert(offsetof(Gui_Index_Data_SN, Broadcast) == 0x32);
struct Gui_Index_Object_SN { std::uint8_t Padding[0x50]; std::uint32_t Id; std::uint8_t Padding54[0x15c]; Gui_Index_Data_SN* Gui; };
static_assert(offsetof(Gui_Index_Object_SN, Id) == 0x50);
static_assert(offsetof(Gui_Index_Object_SN, Gui) == 0x1b0);
struct Gui_Index_Owner_SN { std::uint8_t Padding[0x2150]; void* Collection; };
static_assert(offsetof(Gui_Index_Owner_SN, Collection) == 0x2150);
void Assign_Gui_Index_SN(Gui_Index_Object_SN* object, std::int32_t index) {
    if (object && (index == *engine::config::Game_Constants_Field<std::int32_t,0x120b0>() || (object->Gui && object->Gui->Broadcast))) {
        void* event = game_stl::Game_New(0x50);
        if (event) event = leaf::Construct_SetGuiIndex_Event(event);
        leaf::Set_Dword_Pair_RV(event, object->Id, static_cast<std::uint32_t>(index));
        leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
    }
    reimpl::original<void (*)(void*, std::int32_t)>(0x1403a87c0)(object, index);
}
}
namespace leaf {
void Reorder_Gui_Indices_SN(void* self, std::int32_t index, std::int32_t count, void* selected) {
    auto* list = static_cast<DynamicVectorClass<Gui_Index_Object_SN*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(static_cast<Gui_Index_Owner_SN*>(self)->Collection));
    const auto size = list->ActiveCount;
    if (size > 14) return;
    Gui_Index_Object_SN* slots[28]{};
    std::int32_t pending = 0;
    for (std::int32_t i = 0; i < size; ++i) {
        auto* object = list->Vector[i];
        if (object == selected) continue;
        if (object->Gui && object->Gui->Index >= 0 && object->Gui->Index < count && !slots[object->Gui->Index]) slots[object->Gui->Index] = object;
        else slots[14 + pending++] = object;
    }
    if (selected) {
        bool insert = true;
        if (slots[index]) {
            std::int32_t vacant = index - 1;
            while (vacant >= 0 && slots[vacant]) --vacant;
            if (vacant >= 0) {
                for (auto i = vacant; i < index; ++i) { slots[i] = slots[i + 1]; Assign_Gui_Index_SN(slots[i], i); }
            } else {
                vacant = index + 1;
                while (vacant < count && slots[vacant]) ++vacant;
                if (vacant == count) insert = false;
                else for (auto i = vacant; i > index; --i) { slots[i] = slots[i - 1]; Assign_Gui_Index_SN(slots[i], i); }
            }
        }
        if (insert) { slots[index] = static_cast<Gui_Index_Object_SN*>(selected); Assign_Gui_Index_SN(slots[index], index); }
    }
    for (std::int32_t i = 0; i < pending; ++i) {
        for (std::int32_t j = 0; j < count; ++j) if (!slots[j]) { slots[j] = slots[14 + i]; Assign_Gui_Index_SN(slots[j], j); break; }
    }
}
REIMPL_REPLACE(0x1403cbbf0, leaf::Reorder_Gui_Indices_SN);
}

#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include <bit>
#include <cmath>
#include <intrin.h>
namespace {
struct Direction_Object_SN { std::uint8_t Padding[0x78]; float Position[3], Angles[3]; std::uint8_t Padding90[0x208]; void* Type; std::uint8_t Padding2A0[0x97]; std::int8_t Type_Index; };
static_assert(offsetof(Direction_Object_SN, Position) == 0x78);
static_assert(offsetof(Direction_Object_SN, Angles) == 0x84);
static_assert(offsetof(Direction_Object_SN, Type) == 0x298);
static_assert(offsetof(Direction_Object_SN, Type_Index) == 0x337);
struct Direction_Request_SN { std::uint8_t Padding[0x48]; Direction_Object_SN* Object; std::int32_t Direction; float Distance, Threshold; };
static_assert(offsetof(Direction_Request_SN, Object) == 0x48);
static_assert(offsetof(Direction_Request_SN, Direction) == 0x50);
static_assert(offsetof(Direction_Request_SN, Distance) == 0x54);
static_assert(offsetof(Direction_Request_SN, Threshold) == 0x58);
struct Direction_Type_SN { std::uint8_t Padding[0x1d6c]; float Spacing; };
static_assert(offsetof(Direction_Type_SN, Spacing) == 0x1d6c);
struct Direction_Context_SN { std::uint8_t Padding[0xf0]; void* Player_Context; };
static_assert(offsetof(Direction_Context_SN, Player_Context) == 0xf0);
struct Pick_Node_SN { void* Previous; Pick_Node_SN* Next; void* Other; void* Member; };
static_assert(offsetof(Pick_Node_SN, Next) == 8);
static_assert(offsetof(Pick_Node_SN, Member) == 0x18);
struct Pick_Owner_SN { std::uint8_t Padding[0x10]; void* Camera; std::uint8_t Padding18[8]; Pick_Node_SN Sentinel; };
static_assert(offsetof(Pick_Owner_SN, Camera) == 0x10);
static_assert(offsetof(Pick_Owner_SN, Sentinel) == 0x20);
struct Pick_Output_SN { std::uint16_t Flags; std::uint16_t Padding; float Values[6]; std::uint64_t Tail; };
static_assert(offsetof(Pick_Output_SN, Values) == 4);
// The output begins at rbp-50; its qword at +1c requires packed layout.
#pragma pack(push, 4)
struct Pick_Result_SN { std::uint16_t Flags; std::uint16_t Padding; float Values[6]; std::uint64_t Tail; };
#pragma pack(pop)
static_assert(offsetof(Pick_Result_SN, Tail) == 0x1c);
struct Pick_Ray_SN { float Start[3], End[3], Delta[3], Unit[3], Squared_Length, Length; };
static_assert(sizeof(Pick_Ray_SN) == 0x38);
static_assert(offsetof(Pick_Ray_SN, End) == 0xc);
static_assert(offsetof(Pick_Ray_SN, Delta) == 0x18);
static_assert(offsetof(Pick_Ray_SN, Unit) == 0x24);
static_assert(offsetof(Pick_Ray_SN, Squared_Length) == 0x30);
static_assert(offsetof(Pick_Ray_SN, Length) == 0x34);
struct Pick_Query_SN { Pick_Result_SN* Output; void* Hit; std::uint8_t Flag; std::uint8_t Padding[3]; std::uint32_t Mask; Pick_Ray_SN Ray; };
static_assert(offsetof(Pick_Query_SN, Hit) == 8);
static_assert(offsetof(Pick_Query_SN, Flag) == 0x10);
static_assert(offsetof(Pick_Query_SN, Mask) == 0x14);
static_assert(offsetof(Pick_Query_SN, Ray) == 0x18);
struct Pick_Transform_SN { float Row0[3], X, Row1[3], Y, Row2[3], Z; };
static_assert(offsetof(Pick_Transform_SN, X) == 0xc);
static_assert(offsetof(Pick_Transform_SN, Y) == 0x1c);
static_assert(offsetof(Pick_Transform_SN, Z) == 0x2c);
}
namespace leaf {
float* Find_Directional_Safe_Position_SN(void* self, float* output) {
    auto* request = static_cast<Direction_Request_SN*>(self);
    auto fail = [output]() { output[0] = output[1] = output[2] = 1.0e18f; return output; };
    auto* object = request->Object;
    if (!object) return fail();
    float angle = object->Angles[2];
    if (object->Angles[0] == 0.0f && object->Angles[1] == 0.0f && angle == 0.0f) angle = 0.0f;
    // rdata 1408007d4/7dc/7f4: 2, pi, 360, with original single-precision order.
    angle = ((3.1415927410125732f * 2.0f) / 360.0f) * angle;
    bool trig = (std::bit_cast<std::uint32_t>(angle) & 0x7f800000) > 0x1d000000;
    float sine = trig ? foundation::Sine(angle) : angle;
    float cosine = trig ? foundation::Cosine(angle) : 1.0f;
    float direction[3];
    switch (request->Direction) {
    case 0: direction[0]=cosine; direction[1]=sine; direction[2]=0.0f; break;
    case 1: direction[0]=-sine; direction[1]=cosine; direction[2]=0.0f; break;
    case 2: direction[0]=sine; direction[1]=-cosine; direction[2]=0.0f; break;
    case 3: direction[0]=-cosine; direction[1]=-sine; direction[2]=-0.0f; break;
    default: return fail();
    }
    object = request->Object;
    void* type = object->Type_Index == -1 ? GameObject_Get_Effective_Type_OV(object) : object->Type;
    object = request->Object;
    float spacing = static_cast<Direction_Type_SN*>(type)->Spacing;
    if (0.0f >= spacing) spacing = *engine::config::Game_Constants_Field<float,0x10d0>();
    float position[3]; for (int i=0;i<3;++i) position[i]=request->Distance*direction[i]+object->Position[i];
    float rect[4]{0,0,spacing,spacing};
    if (!Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 2)) return fail();
    auto* context = reinterpret_cast<Direction_Context_SN*>(tiny::Get_Qword_Field<0x28>(self));
    void* player = reimpl::original<void* (*)(void*)>(0x1405f7020)(context->Player_Context);
    for (;;) {
        // Signature from call site 14073a3cf: RCX game, RDX output, R8 vtable, RAX bounds.
        void* game = *engine::modes::Manager_Field<void*,0x38>();
        auto* vtable = *static_cast<void***>(game);
        float bounds_storage[8]; // rsp50..rsp70 in the original frame.
        auto* bounds = reinterpret_cast<float* (*)(void*, float*, void*)>(vtable[63])(game,bounds_storage,vtable);
        if (std::fabs(position[0]-bounds[0]) > bounds[3] || std::fabs(position[1]-bounds[1]) > bounds[4] || std::fabs(position[2]-bounds[2]) > bounds[5]) return fail();
        rect[0]=position[0]-spacing/2.0f; rect[1]=position[1]-spacing/2.0f;
        float threat=Sum_Rectangle_Threats_RU(*engine::modes::Tactical_Perception_Grid_Field<void*>(),rect,~std::uint64_t{0},player,0,0.0f,nullptr,nullptr);
        if (request->Threshold >= threat) { for(int i=0;i<3;++i)output[i]=position[i]; return output; }
        for(int i=0;i<3;++i)position[i]=position[i]+direction[i]*spacing;
    }
}
REIMPL_REPLACE(0x14073a140, leaf::Find_Directional_Safe_Position_SN);
void* Pick_Nearest_Render_Object_SN(void* self, float x, float y, void* camera, bool (*filter)(void*), void** detail) {
    auto* owner=static_cast<Pick_Owner_SN*>(self); if(!camera)camera=owner->Camera; if(!camera)return nullptr;
    auto px=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(Read_First_Of_Zeroed_Pair())*x));
    auto py=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(Read_Second_Of_Zeroed_Pair())*y));
    float direction[3],origin[3]; Camera_Pixel_Ray_RY(camera,px,py,origin,direction);
    Pick_Result_SN result; result.Flags=1; result.Values[0]=1.0f; result.Values[1]=0.0f;
    std::memcpy(result.Values+2,engine::math::Identity_Affine_Data<2>(),16); result.Tail=0;
    Pick_Query_SN query; query.Output=&result; query.Hit=nullptr; query.Flag=0; query.Mask=1;
    for(int i=0;i<3;++i){query.Ray.Start[i]=origin[i];query.Ray.End[i]=direction[i]*500000.0f+origin[i];query.Ray.Delta[i]=query.Ray.End[i]-origin[i];}
    auto& ray=query.Ray;
    ray.Squared_Length=(ray.Delta[1]*ray.Delta[1]+ray.Delta[0]*ray.Delta[0])+ray.Delta[2]*ray.Delta[2];
    ray.Length=std::sqrt(ray.Squared_Length); float reciprocal=1.0f/ray.Length;
    for(int i=0;i<3;++i)ray.Unit[i]=ray.Delta[i]*reciprocal;
    float camera_position[4]; reimpl::original<void (*)(void*,float*)>(0x140261a40)(camera,camera_position);
    void* best=nullptr; float best_distance=0;
    for(auto* node=owner->Sentinel.Next;node!=&owner->Sentinel;node=node->Next){
        void* object=node->Member ? static_cast<std::uint8_t*>(node->Member)-0x10 : nullptr;
        // Signature from call site 140267270: RCX object, AL predicate.
        if(!object || (filter && !filter(object)))continue;
        void* model=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object));
        auto* table=*static_cast<void***>(model);
        // Signature from call site 14026728e: RCX model, RDX query, R8 table, AL hit.
        if(!reinterpret_cast<bool (*)(void*,Pick_Query_SN*,void*)>(table[16])(model,&query,table))continue;
        if(detail){ // Signature from call site 1402672a6: RCX hit, RAX detail.
            auto* hit_table=*static_cast<void***>(query.Hit);
            *detail=reinterpret_cast<void* (*)(void*)>(hit_table[6])(query.Hit);
        }
        // Signature from call site 1402672b2: RCX object, RAX transform.
        auto* object_table=*static_cast<void***>(object);
        auto* transform=reinterpret_cast<Pick_Transform_SN* (*)(void*)>(object_table[7])(object);
        float dx=transform->X-camera_position[0],dy=transform->Y-camera_position[1],dz=transform->Z-camera_position[2];
        float distance=(dy*dy+dx*dx)+dz*dz;
        if(!best || !(distance>=best_distance)){best=object;best_distance=distance;}
    }
    return best;
}
REIMPL_REPLACE(0x140267070, leaf::Pick_Nearest_Render_Object_SN);
}

#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
namespace {
struct Tether_Holder_SN { void* Line; void* Mode; void* Render; std::uint8_t Attached; std::uint8_t Padding[7]; };
static_assert(sizeof(Tether_Holder_SN)==0x20);
static_assert(offsetof(Tether_Holder_SN, Line)==0);
static_assert(offsetof(Tether_Holder_SN, Mode)==8);
static_assert(offsetof(Tether_Holder_SN, Render)==0x10);
static_assert(offsetof(Tether_Holder_SN, Attached)==0x18);
struct Tether_Pack_SN { std::uint8_t Padding[0x50]; void* Source; Tether_Holder_SN* Holder; float Distance; };
static_assert(offsetof(Tether_Pack_SN, Source)==0x50);
static_assert(offsetof(Tether_Pack_SN, Holder)==0x58);
static_assert(offsetof(Tether_Pack_SN, Distance)==0x60);
struct Tether_Locomotor_SN { std::uint8_t Padding[8]; float Destination[3]; std::uint8_t Padding14[0x6c]; std::int32_t Index; std::uint8_t Padding84[0x34]; std::uint32_t* First; std::uint32_t* Last; };
static_assert(offsetof(Tether_Locomotor_SN, Destination)==8);
static_assert(offsetof(Tether_Locomotor_SN, Index)==0x80);
static_assert(offsetof(Tether_Locomotor_SN, First)==0xb8);
static_assert(offsetof(Tether_Locomotor_SN, Last)==0xc0);
struct Tether_Object_SN { std::uint8_t Padding[0x58]; std::int32_t Owner; std::uint8_t Padding5C[0x1c]; float Position[3]; std::uint8_t Padding84[0x24]; Tether_Locomotor_SN* Locomotor; std::uint8_t PaddingB0[0x10]; Tether_Pack_SN* Pack; std::uint8_t PaddingC8[0x1d8]; void* Model; std::uint8_t Padding2A8[0x10]; void* Mode; std::uint8_t Padding2C0[0xdf]; std::uint8_t Enabled; };
static_assert(offsetof(Tether_Object_SN, Owner)==0x58);
static_assert(offsetof(Tether_Object_SN, Position)==0x78);
static_assert(offsetof(Tether_Object_SN, Locomotor)==0xa8);
static_assert(offsetof(Tether_Object_SN, Pack)==0xc0);
static_assert(offsetof(Tether_Object_SN, Model)==0x2a0);
static_assert(offsetof(Tether_Object_SN, Mode)==0x2b8);
static_assert(offsetof(Tether_Object_SN, Enabled)==0x39f);
struct Tether_Behavior_SN { std::uint8_t Padding[0x28]; Tether_Object_SN* Owner; };
static_assert(offsetof(Tether_Behavior_SN, Owner)==0x28);
struct Tether_Mode_SN { std::uint8_t Padding[0x20]; void* Interface; };
static_assert(offsetof(Tether_Mode_SN, Interface)==0x20);
struct Tether_Player_SN { std::uint8_t Padding[0x68]; void* Type; };
static_assert(offsetof(Tether_Player_SN, Type)==0x68);
void Assign_Tether_Reference_SN(void*& destination, void* value) {
    if(destination==value)return;
    // Signatures from call sites 140435cd6/ce7 and 140435f5a/f6c: RCX reference, no consumed result.
    if(destination)reinterpret_cast<void (*)(void*)>((*static_cast<void***>(destination))[1])(destination);
    destination=value;
    if(value)reinterpret_cast<void (*)(void*)>((*static_cast<void***>(value))[0])(value);
}
}
namespace leaf {
void Update_Tether_Render_SN(void* self, void* target) {
    auto* behavior=static_cast<Tether_Behavior_SN*>(self);auto* object=static_cast<Tether_Object_SN*>(target);auto* pack=object->Pack;
    if(!pack->Source || !object->Enabled){if(pack->Holder){Delete_Line_Holder_PG(pack->Holder,1);pack->Holder=nullptr;}return;}
    if(!pack->Holder){
        auto* holder=static_cast<Tether_Holder_SN*>(game_stl::Game_New(0x20));
        if(holder){holder->Line=nullptr;holder->Mode=nullptr;holder->Render=nullptr;holder->Attached=0;
            void* line=game_stl::Game_New(0x990);if(line)line=Construct_Line_Sub_NB(line,0);
            Assign_Tether_Reference_SN(holder->Line,line);
        }pack->Holder=holder;
    }
    float origin[3]{object->Position[0],object->Position[1],object->Position[2]},destination[3];
    auto* locomotor=object->Locomotor;Tether_Object_SN* next=nullptr;
    if(behavior->Owner && behavior->Owner->Locomotor){auto* path=behavior->Owner->Locomotor;
        if(path->Last!=path->First){auto id=path->First[static_cast<std::uint32_t>(path->Index)+1];
            auto* mode=static_cast<Registry_Holder_SN*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
            next=static_cast<Tether_Object_SN*>(collision::Find_Object_By_Id(mode->Registry,id));
        }
    }
    for(int i=0;i<3;++i)destination[i]=next?next->Position[i]:locomotor->Destination[i];
    // The original's slot for this output is 32 bytes ([rbp-9] up to the
    // saved xmm7); only +0xc (the radius) is read back. 16 bytes overran
    // our stack cookie in a skirmish (0xC0000409).
    auto* source=static_cast<Tether_Object_SN*>(pack->Source);alignas(16) float bounds[8];
    // Signature from call site 140435dc6: RCX source model, RDX bounds output (up to 32 bytes).
    reinterpret_cast<void (*)(void*,float*)>((*static_cast<void***>(source->Model))[12])(source->Model,bounds);
    float copy[3]{destination[0],destination[1],destination[2]};
    float distance=reimpl::original<float (*)(void*,const float*)>(0x140396520)(object,copy);
    float fraction=bounds[3]/distance,remaining=1.0f-fraction;
    destination[2]=origin[2]*fraction+destination[2]*remaining;
    destination[0]=destination[0]*remaining+origin[0]*fraction;
    destination[1]=origin[1]*fraction+destination[1]*remaining;
    auto* player=static_cast<Tether_Player_SN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));
    auto* color_source=static_cast<const float*>(Select_Field_By_Current(player?player->Type:nullptr,0));
    float color[4];Copy_Float4(color,color_source);
    void* interface=static_cast<Tether_Mode_SN*>(object->Mode)->Interface;
    // Signature from call site 140435e93: RCX mode interface, RAX rendering mode.
    void* mode=reinterpret_cast<void* (*)(void*)>((*static_cast<void***>(interface))[32])(interface);
    if(mode){auto* holder=pack->Holder;void* old=holder->Mode;
        if(old && old!=mode && holder->Render){ // Signature from 140435edd: RCX old mode, RDX render object.
            reinterpret_cast<void (*)(void*,void*)>((*static_cast<void***>(old))[6])(old,holder->Render);
        }
        holder->Mode=mode;
        if(Create_Line_SI(holder->Line,destination,origin,engine::config::Game_Constants_Field<game_stl::String,0x50>()->c_str(),color,2.0f,nullptr,1) && (!holder->Attached || old!=holder->Mode)){
            holder->Attached=1;void* render=game_stl::Game_New(0x150);if(render)render=ModelClass_Construct_RO(render);
            Assign_Tether_Reference_SN(holder->Render,render);
            engine::graphics::Set_Model_Renderable(holder->Render,nullptr);
            engine::graphics::Set_Model_Renderable(holder->Render,holder->Line);
            // Signature from 140435f90: RCX mode, RDX render object.
            reinterpret_cast<void (*)(void*,void*)>((*static_cast<void***>(holder->Mode))[5])(holder->Mode,holder->Render);
        }pack->Distance=distance;
    }

}
REIMPL_REPLACE(0x140435c30, leaf::Update_Tether_Render_SN);
}

#include "game/io/file_class.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"


#include "game/leaf/leaf_gg/leaf_api_gg.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
namespace {
struct Marker_Object_SN { std::uint8_t Padding[0x50]; std::uint32_t Id; std::uint32_t Padding54; std::int32_t Owner; std::uint8_t Padding5C[0x354]; std::int32_t Marker; };
static_assert(offsetof(Marker_Object_SN, Id)==0x50);
static_assert(offsetof(Marker_Object_SN, Owner)==0x58);
static_assert(offsetof(Marker_Object_SN, Marker)==0x3b0);
struct Marker_Type_SN { std::uint8_t Padding[0x1820]; game_stl::String Icon; };
static_assert(offsetof(Marker_Type_SN, Icon)==0x1820);
struct Marker_Owner_SN { std::uint8_t Padding[0x2150]; Marker_Object_SN* Object; std::uint8_t Padding2158[0x948]; void** Markers; std::int32_t Count; std::uint32_t Capacity; std::uint8_t Padding2AB0[0x28]; std::int32_t Object_Count; std::uint8_t Padding2ADC[8]; std::uint8_t Enabled; };
static_assert(offsetof(Marker_Owner_SN, Object)==0x2150);
static_assert(offsetof(Marker_Owner_SN, Markers)==0x2aa0);
static_assert(offsetof(Marker_Owner_SN, Count)==0x2aa8);
static_assert(offsetof(Marker_Owner_SN, Capacity)==0x2aac);
static_assert(offsetof(Marker_Owner_SN, Object_Count)==0x2ad8);
static_assert(offsetof(Marker_Owner_SN, Enabled)==0x2ae4);
struct Pointer_Buffer_SN { void** Data=nullptr; std::int32_t Count=0, Capacity=0;
    void Add(void* value){if(Count>=Capacity){auto capacity=Capacity+std::max(Capacity/10,10);auto* data=static_cast<void**>(game_stl::Game_New(static_cast<std::uint64_t>(capacity)*8));
        for(std::int32_t i=0;i<Capacity;++i)data[i]=Data[i];if(Data)game_stl::Game_Delete(Data,0);Data=data;Capacity=capacity;
    }Data[Count++]=value;}
};
void Post_Marker_SN(Marker_Object_SN* object,std::uint32_t marker){void* event=game_stl::Game_New(0x50);if(event)event=leaf::Construct_SetMarkerID_Event(event);leaf::Set_Dword_Pair_RV(event,object->Id,marker);leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);}
void Update_Marker_SN(Marker_Owner_SN* owner,void* marker,Marker_Object_SN* object,Marker_Type_SN* type){
    leaf::Set_Pointer_Slot_RX(marker,object,0);game_stl::String icon;leaf::Copy_String_Construct(&icon,&type->Icon);
    // Signatures from 1403d9841/9ae6: RCX marker, RDX icon, R8D zero, no consumed result; slot 20.
    reinterpret_cast<void (*)(void*,const char*,std::uint32_t)>((*static_cast<void***>(marker))[20])(marker,icon.c_str(),0);game_stl::Tidy(&icon);
    // Signatures from 1403d988d/989c/98b8 and 1403d9b31/3f/5e: RCX marker, EDX zero (slots 22/15), DL enabled and R8 slot pointer (slot16).
    reinterpret_cast<void (*)(void*,std::uint32_t)>((*static_cast<void***>(marker))[22])(marker,0);
    reinterpret_cast<void (*)(void*,std::uint32_t)>((*static_cast<void***>(marker))[15])(marker,0);
    void* slot=(*static_cast<void***>(marker))[16];reinterpret_cast<void (*)(void*,std::uint8_t,void*)>(slot)(marker,owner->Enabled?1:0,slot);
}
}
namespace leaf {
void Refresh_Object_Markers_SN(void* self){
    auto* owner=static_cast<Marker_Owner_SN*>(self);auto* list=static_cast<DynamicVectorClass<Marker_Object_SN*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(owner->Object));
    Pointer_Buffer_SN pending;owner->Object_Count=list->ActiveCount;
    for(std::int32_t i=0;i<list->ActiveCount;++i){auto* object=list->Vector[i];
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);
        if(player!=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner->Object->Owner))continue;
        if(object->Marker==-1){pending.Add(object);continue;}
        void* marker=nullptr;
        for(std::int32_t j=0;j<owner->Count;++j){auto* value=reinterpret_cast<std::int32_t*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(owner->Markers[j]),1));
            if(value && *value==object->Marker){marker=owner->Markers[j];
                if(owner->Capacity&0x80000000)std::memmove(owner->Markers+j,owner->Markers+j+1,static_cast<std::size_t>(owner->Count-j-1)*8);
                else for(auto k=j;k<owner->Count-1;++k)owner->Markers[k]=owner->Markers[k+1];
                --owner->Count;break;
            }
        }
        if(marker){auto* type=static_cast<Marker_Type_SN*>(Tail_To_1403973b0_If_Nonnull(self,object));Update_Marker_SN(owner,marker,object,type);}
        else {pending.Add(object);Post_Marker_SN(object,~std::uint32_t{0});}
    }
    const auto count=std::min(pending.Count,owner->Count);
    for(std::int32_t i=0;i<count;++i){auto* object=static_cast<Marker_Object_SN*>(pending.Data[i]);void* marker=owner->Markers[i];
        auto* type=static_cast<Marker_Type_SN*>(Tail_To_1403973b0_If_Nonnull(self,object));auto* value=reinterpret_cast<std::uint32_t*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(marker),1));
        Update_Marker_SN(owner,marker,object,type);auto id=*value;if(object)Post_Marker_SN(object,id);
    }
    if(pending.Data)game_stl::Game_Delete(pending.Data,0);
}
REIMPL_REPLACE(0x1403d93f0, leaf::Refresh_Object_Markers_SN);
}

#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace {
struct Placement_Player_SN { std::uint8_t Padding[0x4c]; std::uint32_t Id; };
static_assert(offsetof(Placement_Player_SN, Id)==0x4c);
struct Placement_Type_SN { std::uint8_t Padding[0x1e20]; float Radius; };
static_assert(offsetof(Placement_Type_SN, Radius)==0x1e20);
struct Placement_Object_SN { std::uint8_t Padding[0x78]; float Position[3]; std::uint8_t Padding84[0x214]; Placement_Type_SN* Type; };
static_assert(offsetof(Placement_Object_SN, Position)==0x78);
static_assert(offsetof(Placement_Object_SN, Type)==0x298);
struct Placement_Registry_SN { std::uint8_t Padding[0x2f0]; Pick_Node_SN Sentinel; };
static_assert(offsetof(Placement_Registry_SN, Sentinel)==0x2f0);
struct Placement_Tree_Node_SN { Placement_Tree_Node_SN* Left; Placement_Tree_Node_SN* Parent; Placement_Tree_Node_SN* Right; std::uint8_t Color, Nil; std::uint8_t Padding1A[6]; float Distance; std::uint32_t Padding24; Placement_Object_SN* Object; };
static_assert(sizeof(Placement_Tree_Node_SN)==0x30);
static_assert(offsetof(Placement_Tree_Node_SN, Left)==0);
static_assert(offsetof(Placement_Tree_Node_SN, Parent)==8);
static_assert(offsetof(Placement_Tree_Node_SN, Right)==0x10);
static_assert(offsetof(Placement_Tree_Node_SN, Color)==0x18);
static_assert(offsetof(Placement_Tree_Node_SN, Nil)==0x19);
static_assert(offsetof(Placement_Tree_Node_SN, Distance)==0x20);
static_assert(offsetof(Placement_Tree_Node_SN, Object)==0x28);
struct Placement_Tree_SN { Placement_Tree_Node_SN* Head; std::uint64_t Size; };
struct Placement_Location_SN { Placement_Tree_Node_SN* Parent; std::uint32_t Left; std::uint32_t Padding; };
static_assert(offsetof(Placement_Location_SN, Left)==8);
struct Placement_TLS_SN { std::uint8_t Padding[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Placement_TLS_SN, Epoch)==0xd4);
void Initialize_Placement_Angle_SN(std::uintptr_t guard_address,std::uintptr_t value_address,float divisor,std::int32_t epoch){
    auto* guard=reimpl::at<std::int32_t>(guard_address);
    if(epoch<*guard){reimpl::original<void (*)(std::int32_t*)>(0x14076a054)(guard);if(*guard==-1){*reimpl::at<float>(value_address)=3.1415927410125732f/divisor;reimpl::original<void (*)(std::int32_t*)>(0x140769ff4)(guard);}}
}
void Destroy_Placement_Tree_SN(Placement_Tree_SN& tree){auto* node=tree.Head->Parent;while(!node->Nil){
    reimpl::original<void (*)(void*,void*,void*)>(0x14006c2e0)(&tree,&tree,node->Right);auto* left=node->Left;game_stl::Game_Delete(node,0x30);node=left;
}game_stl::Game_Delete(tree.Head,0x30);}
void Rotate_Placement_SN(float* out,float angle,float radius,const float* center){
    bool trig=(std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000;
    float cosine=trig?foundation::Cosine(angle):1.0f;
    float sine=trig?foundation::Sine(angle):angle;
    out[2]=0.0f*radius+center[2];out[0]=(1.0f*cosine-0.0f*sine)*radius+center[0];out[1]=(1.0f*sine+0.0f*cosine)*radius+center[1];
}
}
namespace leaf {
float* Find_Valid_Placement_SN(void*,float* output,void* player,const float* center,float range,void* argument,std::uint8_t around_objects){
    auto fail=[output](){output[0]=output[1]=output[2]=1.0e18f;return output;};
    void* game=*engine::modes::Manager_Field<void*,0x38>();std::int32_t mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    // Signature from 14069fc78: RCX game, EAX mode, slot 28.
    if(game)mode=reinterpret_cast<std::int32_t (*)(void*)>((*static_cast<void***>(game))[28])(game);
    game=*engine::modes::Manager_Field<void*,0x38>();if(mode!=1 || !game)return fail();
    const auto id=static_cast<Placement_Player_SN*>(player)->Id;
    auto** tls=reinterpret_cast<Placement_TLS_SN**>(__readgsqword(0x58));auto epoch=tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch;
    auto query=[game,id,argument](float* position,std::uint8_t broad){
        // Signatures from 1406a003b/37d: RCX game, EDX player ID, R8 position, R9 argument, stack bytes broad/zero; AL result, slot 80.
        return reinterpret_cast<bool (*)(void*,std::uint32_t,float*,void*,std::uint8_t,std::uint8_t)>((*static_cast<void***>(game))[80])(game,id,position,argument,broad,0);
    };
    if(around_objects){
        Initialize_Placement_Angle_SN(0x140b3a308,0x140b3a304,4.0f,epoch);
        auto* current_game=*engine::modes::Manager_Field<Registry_Holder_SN*,0x38>();auto* registry=static_cast<Placement_Registry_SN*>(current_game->Registry);
        Placement_Tree_SN tree;tree.Size=0;tree.Head=static_cast<Placement_Tree_Node_SN*>(game_stl::Game_New(0x30));
        tree.Head->Left=tree.Head->Parent=tree.Head->Right=tree.Head;tree.Head->Color=1;tree.Head->Nil=1;
        float squared_range=range*range;
        for(auto* link=registry->Sentinel.Next;link!=&registry->Sentinel;link=link->Next){
            auto* object=link->Member?reinterpret_cast<Placement_Object_SN*>(static_cast<std::uint8_t*>(link->Member)-0x18):nullptr;
            if(!object || 0.0f>=object->Type->Radius || !Child_Id_Lookup_Then_Flag_Clear(object,player,0))continue;
            float dx=center[0]-object->Position[0],dy=center[1]-object->Position[1],distance=dx*dx+dy*dy;
            if(distance>squared_range)continue;
            auto* node=static_cast<Placement_Tree_Node_SN*>(game_stl::Game_New(0x30));node->Distance=distance;node->Object=object;
            node->Left=node->Parent=node->Right=tree.Head;node->Color=0;node->Nil=0;
            Placement_Location_SN location{tree.Head->Parent,0,0};auto* cursor=tree.Head->Parent;
            while(!cursor->Nil){location.Parent=cursor;location.Left=cursor->Distance>distance?1u:0u;cursor=location.Left?cursor->Left:cursor->Right;}
            if(tree.Size==0x555555555555555ull)Throw_Vector_Too_Long_RZ();
            Insert_Tree_Node_QI(&tree,&location,node);
        }
        auto* node=tree.Head->Left;
        while(node!=tree.Head){auto* object=node->Object;float radius=object->Type->Radius/2.0f;float angle=0;
            do{float position[3];Rotate_Placement_SN(position,angle,radius,object->Position);if(query(position,0)){
                for(int i=0;i<3;++i)output[i]=position[i];Destroy_Placement_Tree_SN(tree);return output;
            }angle=angle+*reimpl::at<float>(0x140b3a304);}while(angle<6.2831855f);
            if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;}
            else {auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
        }
        fail();Destroy_Placement_Tree_SN(tree);return output;
    }
    Initialize_Placement_Angle_SN(0x140b3a310,0x140b3a30c,8.0f,epoch);
    for(float radius=0.0f;radius<range;radius=radius+50.0f){float angle=0.0f;
        do{float position[3];Rotate_Placement_SN(position,angle,radius,center);if(query(position,1)){for(int i=0;i<3;++i)output[i]=position[i];return output;}
            if(radius==0.0f)break;angle=angle+*reimpl::at<float>(0x140b3a30c);
        }while(angle<6.2831855f);
    }return fail();
}
REIMPL_REPLACE(0x14069fc40, leaf::Find_Valid_Placement_SN);
}

#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
namespace {
struct Sharing_Type_SN { std::uint8_t Padding[0x20a8]; std::uint8_t Enabled; };
static_assert(offsetof(Sharing_Type_SN, Enabled)==0x20a8);
struct Sharing_Player_SN { std::uint8_t Padding[0x28]; game_stl::WString Name; std::uint8_t Padding48[0x20]; Sharing_Type_SN* Type; std::uint8_t Padding70[0xc]; float Contribution; std::uint8_t Padding80[0x408]; std::uint8_t Disabled; };
static_assert(offsetof(Sharing_Player_SN, Name)==0x28);
static_assert(offsetof(Sharing_Player_SN, Type)==0x68);
static_assert(offsetof(Sharing_Player_SN, Contribution)==0x7c);
static_assert(offsetof(Sharing_Player_SN, Disabled)==0x488);
struct Sharing_Tick_SN { std::uint8_t Padding[0x10]; std::int32_t Tick; };
static_assert(offsetof(Sharing_Tick_SN, Tick)==0x10);
struct Sharing_List_SN { void** First; void** Last; };
static_assert(offsetof(Sharing_List_SN, First)==0);
static_assert(offsetof(Sharing_List_SN, Last)==8);
void Append_Sharing_Player_SN(DynamicVectorClass<Sharing_Player_SN*>& vector,Sharing_Player_SN* player){
    if(vector.ActiveCount>=vector.VectorMax){auto capacity=vector.VectorMax+std::max(vector.VectorMax/10,10);
        using GetHeap=HANDLE (WINAPI*)();using Allocate=LPVOID (WINAPI*)(HANDLE,DWORD,SIZE_T);using Reallocate=LPVOID (WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T);
        auto heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
        vector.Vector=static_cast<Sharing_Player_SN**>(vector.Vector?(*reimpl::at<Reallocate>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,vector.Vector,static_cast<SIZE_T>(capacity)*8):(*reimpl::at<Allocate>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,static_cast<SIZE_T>(capacity)*8));vector.VectorMax=capacity;
    }vector.Vector[vector.ActiveCount++]=player;
}
void Free_Sharing_Players_SN(DynamicVectorClass<Sharing_Player_SN*>& vector){if(vector.Vector){
    using GetHeap=HANDLE (WINAPI*)();using Free=BOOL (WINAPI*)(HANDLE,DWORD,LPVOID);
    auto heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Vector);
}}
void Give_Shared_Credits_SN(DynamicVectorClass<Sharing_Player_SN*>& team,float amount,float total,std::int32_t remainder){
    auto debug=leaf::Debug_Printf_RZ;
    const auto count=team.ActiveCount;
    if(count<2){auto* player=team.Vector[0];if(!player->Disabled){leaf::Player_Add_Credits_NF(player,amount,0);if(!remainder)debug("%g credits given to %S\n",static_cast<double>(amount),team.Vector[0]->Name.c_str());}return;}
    for(std::int32_t i=0;i<count;++i){auto* player=team.Vector[i];if(!player)continue;
        float fraction=1.0f/static_cast<float>(count);if(total>0.0f)fraction=1.0f-player->Contribution/total;
        float credit=fraction*amount;if(!player->Disabled)leaf::Player_Add_Credits_NF(player,credit,0);
        if(!remainder && !player->Disabled)debug("%g credits given to %S (contribution_percentage=%g)\n",static_cast<double>(credit),player->Name.c_str(),static_cast<double>(fraction));
    }
}
}
namespace leaf {
void Share_Three_Team_Credits_SN(void* self){
    const auto remainder=static_cast<Sharing_Tick_SN*>(self)->Tick%300;
    DynamicVectorClass<Sharing_Player_SN*> teams[3]{};
    for(auto& team:teams){engine::players::Install_Player_Vector(&team,0x1408159c8);team.IsAllocated=-1;}
    auto* players=::players::Primary_Field<Sharing_List_SN>();
    for(std::int32_t i=0;i<static_cast<std::int32_t>(players->Last-players->First);++i){
        auto* player=static_cast<Sharing_Player_SN*>(collision::Find_Owner_By_Index(players,i));if(!player || !player->Type->Enabled)continue;
        int team=0;
        if(teams[0].ActiveCount>0 && !Flag_Table_Is_Clear_For_Entry(player,teams[0].Vector[0])){
            team=1;if(teams[1].ActiveCount>0 && !Flag_Table_Is_Clear_For_Entry(player,teams[1].Vector[0]))team=2;
        }
        Append_Sharing_Player_SN(teams[team],player);
        if(!remainder){const char* const formats[3]{"%S is on team A\n","%S is on team B\n","%S is on team C\n"};leaf::Debug_Printf_RZ(formats[team],player->Name.c_str());}
    }
    auto cleanup=[&](){Free_Sharing_Players_SN(teams[2]);Free_Sharing_Players_SN(teams[1]);Free_Sharing_Players_SN(teams[0]);};
    if(teams[0].ActiveCount<1 || teams[1].ActiveCount<1 || teams[2].ActiveCount<1){cleanup();return;}
    for(int t=1;t<3;++t)for(std::int32_t i=1;i<teams[t].ActiveCount;++i)if(!Flag_Table_Is_Clear_For_Entry(teams[t].Vector[i],teams[t].Vector[0])){cleanup();return;}
    float scores[3]{};for(int t=0;t<3;++t)for(std::int32_t i=0;i<teams[t].ActiveCount;++i)scores[t]=scores[t]+teams[t].Vector[i]->Contribution;
    if(scores[0]==0.0f && scores[1]==0.0f && scores[2]==0.0f){cleanup();return;}
    int low,middle,high;
    // Preserve the COMISS/JA decision tree, including unordered comparisons.
    if(scores[0]>scores[1]){
        if(scores[1]>scores[2]){low=2;middle=1;high=0;}
        else if(scores[2]>scores[0]){low=1;middle=0;high=2;}
        else {low=1;middle=2;high=0;}
    }else if(scores[0]>scores[2]){low=2;middle=0;high=1;}
    else if(scores[2]>scores[1]){low=0;middle=1;high=2;}
    else {low=0;middle=2;high=1;}
    bool give_low=true,give_middle=true;void* game=*engine::modes::Manager_Field<void*,0x38>();auto mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    // Signature from 14036207f: RCX game, EAX mode, slot28.
    if(game)mode=reinterpret_cast<std::int32_t (*)(void*)>((*static_cast<void***>(game))[28])(game);
    game=*engine::modes::Manager_Field<void*,0x38>();
    if(mode==2){float point[3]{};auto* objects=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(static_cast<Registry_Holder_SN*>(game)->Registry,0x5c,-1,-1,point,0.0f,0x7fffffff,-1));
        give_low=false;give_middle=false;
        for(std::int32_t i=0;i<objects->ActiveCount;++i){void* object=objects->Vector[i];if(Child_Id_Lookup_Then_Flag_Clear(object,teams[middle].Vector[0],0))give_middle=true;if(Child_Id_Lookup_Then_Flag_Clear(object,teams[low].Vector[0],0))give_low=true;}
    }
    if(give_middle)Give_Shared_Credits_SN(teams[middle],(scores[high]-scores[middle])**engine::config::Game_Constants_Field<float,0x5c0>(),scores[middle],remainder);
    if(give_low)Give_Shared_Credits_SN(teams[low],(scores[high]-scores[low])**engine::config::Game_Constants_Field<float,0x5c0>(),scores[low],remainder);
    cleanup();
}
REIMPL_REPLACE(0x1403615d0, leaf::Share_Three_Team_Credits_SN);
}
