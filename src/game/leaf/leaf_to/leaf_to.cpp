#include "game/ui/menu_dialogs.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/saves/path_storage.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/ai/perception_tokens.hpp"
#include <new>
#include "game/foundation/movement_classes.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_acj/leaf_api_acj.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/cleanup.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/foundation/memory.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/signals/generator.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/custom_image.hpp"
#include "game/ui/frame_control.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/dynamic_terrain_track.hpp"
#include "game/net/packet.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
// Original names unknown; layouts and calls recovered from the assigned disassembly.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/core/camera_signal_trace.hpp"
#include <windows.h>
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
#include <cstring>

namespace {
// Lua callback holder: 0x1405124c6 reads the smart pointer at +0x58.
struct Lua_Holder_TO { std::uint8_t Pad[0x58]; luascript::LuaVar* Value; };
static_assert(offsetof(Lua_Holder_TO, Value) == 0x58);
struct Texture_Rect_TO { std::uint8_t Data[0x90]; };
static_assert(sizeof(Texture_Rect_TO) == 0x90);
// File state: 0x1401f9074 selects the rectangle vector at +0x98.
struct Texture_File_TO { std::uint8_t Pad[0x98]; game_stl::Vector<Texture_Rect_TO> Rectangles; };
static_assert(offsetof(Texture_File_TO, Rectangles) == 0x98);
// Story victory callback stores its looked-up faction at +0x360.
struct Story_Victory_TO { std::uint8_t Pad[0x360]; void* Faction; };
static_assert(offsetof(Story_Victory_TO, Faction) == 0x360);
// Selection object: parent +0x2b0 and sentinel selector byte +0x335.
struct Selection_Object_TO { std::uint8_t Pad[0x2b0]; void* Parent; std::uint8_t Gap[0x7d]; std::uint8_t Selector; };
static_assert(offsetof(Selection_Object_TO, Parent) == 0x2b0);
static_assert(offsetof(Selection_Object_TO, Selector) == 0x335);
// Count predicate: virtual provider +0x30, total/current flag +0x38, threshold +0x3c.
struct Count_Predicate_TO { std::uint8_t Pad[0x30]; void* Provider; std::uint8_t Total; std::uint8_t Gap[3]; std::int32_t Threshold; };
static_assert(offsetof(Count_Predicate_TO, Provider) == 0x30);
static_assert(offsetof(Count_Predicate_TO, Total) == 0x38);
static_assert(offsetof(Count_Predicate_TO, Threshold) == 0x3c);
}
namespace leaf {
void* Return_Held_Lua_Value_TO(void* self) {
    auto* value = static_cast<Lua_Holder_TO*>(self)->Value;
    if (!value) return nullptr;
    return luascript::Return_Variable(nullptr,value);
}
REIMPL_REPLACE(0x1405124c0, leaf::Return_Held_Lua_Value_TO);
void* Clear_Texture_Rectangles_TO(void* self) {
    return engine::ui::Clear_Frame_Control(self);
}
REIMPL_REPLACE(0x1401f9060, leaf::Clear_Texture_Rectangles_TO);
void Set_Story_Victory_Faction_TO(void* self, std::int32_t index, const void* values) {
    if (index != 0) return;
    auto* names = static_cast<const game_stl::String* const*>(values);
    const char* name = names[0]->c_str();
    game_stl::String temporary;
    temporary.Pointer = nullptr;
    game_stl::Construct_Empty(&temporary);
    auto* event = static_cast<Story_Victory_TO*>(self);
    engine::lua::With_Cleanup(&temporary,engine::lua::Tidy_String,[&]{
        Assign_String_TA(&temporary,name,std::strlen(name));
        event->Faction=Find_Named_Element_Entry(&engine::factions::Primary(),&temporary);
    });
    if (!event->Faction) Story_Log_Printf_NL("ERROR! STORY_VICTORY - Unable to find faction %s\015\012", names[0]->c_str());
}
REIMPL_REPLACE(0x140466e60, leaf::Set_Story_Victory_Faction_TO);
void Begin_Object_Selection_TO(void* object) {
    *engine::ui::HUD_Field<void*,0x68>() = object;
    *engine::ui::HUD_Field<std::uint8_t,0xe4>() = 1;
    auto& selected = *engine::ui::HUD_Field<DynamicVectorClass<void*>,0x40>();
    selected.ActiveCount = 0;
    *engine::ui::HUD_Field<void*,0x78>() = nullptr;
    auto* source = static_cast<Selection_Object_TO*>(object);
    if (source->Selector != 0xff) {
        *engine::ui::HUD_Field<void*,0x70>() = object;
        return;
    }
    *engine::ui::HUD_Field<void*,0x70>() = source->Parent;
    std::int32_t index = 0;
    const auto capacity = selected.VectorMax;
    if (capacity <= 0) {
        const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
        Resize_Pointer_Vector_BV(&selected, static_cast<std::uint32_t>(capacity + growth), 0, 1);
        index = selected.ActiveCount;
    }
    selected.Vector[index] = object;
    ++selected.ActiveCount;
    if (selected.ActiveCount > 0) {
        void* event = game_stl::Game_New(0x248);
        if (event) event = Construct_Select_Event_TA(event);
        Collect_Unique_Object_Ids(event, &selected);
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
    }
}
REIMPL_REPLACE(0x1400374b0, leaf::Begin_Object_Selection_TO);
void* Test_Task_Force_Count_TO(void* self) {
    auto* predicate = static_cast<Count_Predicate_TO*>(self);
    auto* provider = predicate->Provider;
    // Signature from call site 0x14069aa9e: rcx provider, edx = 3; rax read as pointer.
    using Get = void* (*)(void*, std::uint32_t);
    void* behavior = (*static_cast<Get**>(provider))[2](provider, 3);
    // Both recovered tiny targets read the second argument; no header declares them.
    using Count = std::int32_t (*)(void*, void*);
    const auto count = predicate->Total
        ? reimpl::original<Count>(0x1403f8aa0)(behavior, predicate->Provider)
        : reimpl::original<Count>(0x1403f8b30)(behavior, predicate->Provider);
    auto* value = luascript::New_Bool(count >= predicate->Threshold);
    if (!value) return nullptr;
    auto* table = luascript::Alloc_Lua_Table();
    // LuaValue<bool,5> slots 0/1, AddRef/Release (0x14069aaf4 etc.).
    luascript::Push(table, value);
    return table;
}
REIMPL_REPLACE(0x14069aa80, leaf::Test_Task_Force_Count_TO);
}

#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
namespace {
// ReferenceListClass<GameObjectClass>, vtable 0x14085b948; array stride 0x48.
struct Reference_List_TO { void* Vtable; std::uint8_t Links[0x40]; };
static_assert(sizeof(Reference_List_TO) == 0x48);
// Returned membership sits at +0x18 in its reference-counted owner.
struct Reference_Member_TO { void* Vtable; std::uint8_t Pad[0x10]; std::uint8_t Membership; };
static_assert(offsetof(Reference_Member_TO, Membership) == 0x18);
// Two-string story action record, allocated at 0x1404469bb.
struct Named_Action_TO { std::int32_t Kind; std::uint8_t Pad[4]; game_stl::String First; game_stl::String Second; };
static_assert(offsetof(Named_Action_TO, Kind) == 0);
static_assert(offsetof(Named_Action_TO, First) == 8);
static_assert(offsetof(Named_Action_TO, Second) == 0x28);
static_assert(sizeof(Named_Action_TO) == 0x48);
struct Named_Actions_TO { std::uint8_t Pad[0x28]; DynamicVectorClass<Named_Action_TO*> Actions; std::uint8_t Active; };
static_assert(offsetof(Named_Actions_TO, Actions) == 0x28);
static_assert(offsetof(Named_Actions_TO, Active) == 0x40);
// alDynamicTerrainTrack, primary/secondary RTTI vtables 0x140819930/958.
// Constructor stores establish each field; vectors are reset through 0x14015d780.
struct Terrain_Track_TO {
    void* Vtable; std::uint32_t Refcount; std::uint8_t Pad0c[4];
    void* SecondaryVtable; std::uint64_t Link; void* Resource;
    game_stl::String Name; float Scale; std::uint8_t Pad4c[4];
    std::uint64_t Time; std::uint16_t Flags; std::uint8_t Pad5a[2];
    float Width; float Opacity; std::uint32_t Mode; float Distance; float Height;
    float Radius; std::uint32_t RadiusExtra; std::uint8_t Pad78[4];
    float Duration; std::uint32_t DurationExtra; std::uint32_t State;
    std::uint64_t Id; std::int32_t Index; std::uint8_t Pad94[4];
    game_stl::Vector<std::uint8_t> Records;
    game_stl::Vector<std::uint32_t> FirstIndices;
    game_stl::Vector<std::uint32_t> SecondIndices;
    game_stl::Vector<void*> Objects;
    std::uint64_t Storage[6]; std::uint8_t Pad128[0x18]; std::uint8_t Enabled;
};
static_assert(offsetof(Terrain_Track_TO, Vtable) == 0x0);
static_assert(offsetof(Terrain_Track_TO, Refcount) == 0x8);
static_assert(offsetof(Terrain_Track_TO, SecondaryVtable) == 0x10);
static_assert(offsetof(Terrain_Track_TO, Link) == 0x18);
static_assert(offsetof(Terrain_Track_TO, Resource) == 0x20);
static_assert(offsetof(Terrain_Track_TO, Name) == 0x28);
static_assert(offsetof(Terrain_Track_TO, Scale) == 0x48);
static_assert(offsetof(Terrain_Track_TO, Time) == 0x50);
static_assert(offsetof(Terrain_Track_TO, Flags) == 0x58);
static_assert(offsetof(Terrain_Track_TO, Width) == 0x5c);
static_assert(offsetof(Terrain_Track_TO, Opacity) == 0x60);
static_assert(offsetof(Terrain_Track_TO, Mode) == 0x64);
static_assert(offsetof(Terrain_Track_TO, Distance) == 0x68);
static_assert(offsetof(Terrain_Track_TO, Height) == 0x6c);
static_assert(offsetof(Terrain_Track_TO, Radius) == 0x70);
static_assert(offsetof(Terrain_Track_TO, RadiusExtra) == 0x74);
static_assert(offsetof(Terrain_Track_TO, Duration) == 0x7c);
static_assert(offsetof(Terrain_Track_TO, DurationExtra) == 0x80);
static_assert(offsetof(Terrain_Track_TO, State) == 0x84);
static_assert(offsetof(Terrain_Track_TO, Id) == 0x88);
static_assert(offsetof(Terrain_Track_TO, Index) == 0x90);
static_assert(offsetof(Terrain_Track_TO, Records) == 0x98);
static_assert(offsetof(Terrain_Track_TO, FirstIndices) == 0xb0);
static_assert(offsetof(Terrain_Track_TO, SecondIndices) == 0xc8);
static_assert(offsetof(Terrain_Track_TO, Objects) == 0xe0);
static_assert(offsetof(Terrain_Track_TO, Storage) == 0xf8);
static_assert(offsetof(Terrain_Track_TO, Enabled) == 0x140);
}
namespace leaf {
void* Delete_GameObject_Reference_List_TO(void* self, std::uint32_t flags) {
    auto* list = static_cast<Reference_List_TO*>(self);
    if (flags & 2) {
        auto* cookie = reinterpret_cast<std::uint64_t*>(list) - 1;
        auto remaining = *cookie;
        auto* end = list + remaining;
        while (remaining) {
            --end; --remaining;
            gameobject::Install_Registry_Reference_List_Table(end);
            while (gameobject::First_Registry_List_Object(end)) {
                void* output;
                void* member = Take_First_Membership(end, &output);
                if (member) {
                    auto* object = static_cast<std::uint8_t*>(member) - offsetof(Reference_Member_TO, Membership);
                    if (object) {
                        // Signature from call site 0x14029b53e: rcx adjusted owner only, slot 1 Release.
                        using Release = void (*)(void*);
                        (*reinterpret_cast<Release**>(object))[1](object);
                    }
                }
            }
            Set_Generic_Multi_Linked_List_Vtable_RW(end);
        }
        if (flags & 1) foundation::Deallocate_Sized(cookie,*cookie*0x48+8);
        return cookie;
    }
    Destroy_GameObject_Reference_List_TD(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x48);
    return self;
}
REIMPL_REPLACE(0x14029b4c0, leaf::Delete_GameObject_Reference_List_TO);
void Add_Named_Action_TO(void* self, std::int32_t kind, const void* first, const void* second) {
    if (kind == 0) return;
    auto* owner = static_cast<Named_Actions_TO*>(self);
    if (kind == 5) {
        owner->Active = 0;
        Destroy_Two_String_Record_Array_OV(self);
        return Destroy_Named_Records_OU(self);
    }
    auto* a = static_cast<const game_stl::String*>(first);
    auto* b = static_cast<const game_stl::String*>(second);
    const auto count = owner->Actions.ActiveCount;
    auto** cursor = owner->Actions.Vector;
    for (std::int32_t i = 0; i < count; ++i, ++cursor) {
        auto* record = *cursor;
        if (record->Kind == kind && record->First.Size == a->Size &&
            std::memcmp(record->First.c_str(), a->c_str(), record->First.Size) == 0 &&
            record->Second.Size == b->Size &&
            std::memcmp(record->Second.c_str(), b->c_str(), record->Second.Size) == 0) return;
    }
    auto* record = static_cast<Named_Action_TO*>(game_stl::Game_New(0x48));
    if (record) {
        record->First.Pointer = nullptr; game_stl::Construct_Empty(&record->First);
        record->Second.Pointer = nullptr; game_stl::Construct_Empty(&record->Second);
    }
    record->Kind = kind;
    if (&record->First != a) Assign_String_TA(&record->First, a->c_str(), a->Size);
    if (&record->Second != b) Assign_String_TA(&record->Second, b->c_str(), b->Size);
    auto index = owner->Actions.ActiveCount;
    const auto capacity = owner->Actions.VectorMax;
    if (index >= capacity) {
        const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
        Resize_Pointer_Vector_BV(&owner->Actions, static_cast<std::uint32_t>(capacity + growth), 0, 1);
        index = owner->Actions.ActiveCount;
    }
    owner->Actions.Vector[index] = record;
    ++owner->Actions.ActiveCount;
}
REIMPL_REPLACE(0x1404468e0, leaf::Add_Named_Action_TO);
void* Construct_Dynamic_Terrain_Track_TO(void* self) {return engine::graphics::Construct_Dynamic_Terrain_Track(self);}
REIMPL_REPLACE(0x140158580, leaf::Construct_Dynamic_Terrain_Track_TO);
}

#include "game/mega/mega_file.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <intrin.h>
namespace {
struct Archive_Record_TO { game_stl::String Name; std::uint8_t Gap[8]; MegaFileClass Archive; std::uint8_t Tail[8]; };
static_assert(offsetof(Archive_Record_TO, Name) == 0);
static_assert(offsetof(Archive_Record_TO, Archive) == 0x28);
static_assert(sizeof(Archive_Record_TO) == 0x148);
struct Archive_Node_TO { Archive_Node_TO* Next; Archive_Node_TO* Previous; Archive_Record_TO* Value; };
static_assert(offsetof(Archive_Node_TO, Next) == 0);
static_assert(offsetof(Archive_Node_TO, Previous) == 8);
static_assert(offsetof(Archive_Node_TO, Value) == 0x10);
struct Archive_Manager_TO {
    Archive_Node_TO* Head; std::uint64_t Size; std::uint8_t Pad[0x18]; HANDLE Mutex; const char* Owner;
};
static_assert(offsetof(Archive_Manager_TO, Head) == 0);
static_assert(offsetof(Archive_Manager_TO, Size) == 8);
static_assert(offsetof(Archive_Manager_TO, Mutex) == 0x28);
static_assert(offsetof(Archive_Manager_TO, Owner) == 0x30);
// Imports through the exact game IAT entries, preserving the inlined mutex behavior.
void Lock_Archives_TO(Archive_Manager_TO* manager) {
    using Wait = DWORD (WINAPI*)(HANDLE, DWORD);
    if ((*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(manager->Mutex, 10000) == 0) manager->Owner = nullptr;
    else Debug_Printf("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012", manager->Owner ? manager->Owner : "Unknown");
}
void Unlock_Archives_TO(Archive_Manager_TO* manager) {
    const auto* owner = manager->Owner;
    manager->Owner = nullptr;
    using Release = BOOL (WINAPI*)(HANDLE);
    using Error = DWORD (WINAPI*)();
    if (!(*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(manager->Mutex))
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012", (*reimpl::at<Error>(reimpl::Import::KERNEL32_GetLastError))(), "RunDebugBuild", owner);
}
struct Player_Filter_TO { std::uint8_t Pad[0x80]; std::int32_t Owner; };
static_assert(offsetof(Player_Filter_TO, Owner) == 0x80);
struct Target_State_TO { std::uint8_t Pad[0x28]; void* Target; std::uint64_t Value; };
static_assert(offsetof(Target_State_TO, Target) == 0x28);
static_assert(offsetof(Target_State_TO, Value) == 0x30);
struct Position_TO { std::uint8_t Pad[0x78]; float Position[3]; };
static_assert(offsetof(Position_TO, Position) == 0x78);
struct Vector_Owner_TO { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Values; };
static_assert(offsetof(Vector_Owner_TO, Values) == 0x10);
struct Path_State_TO { std::uint8_t Pad[8]; float Position[3]; std::uint8_t Gap[0x6c]; std::uint32_t State; std::uint8_t Gap84[0x34]; game_stl::Vector<std::uint32_t> Ids; };
static_assert(offsetof(Path_State_TO, Position) == 8);
static_assert(offsetof(Path_State_TO, State) == 0x80);
static_assert(offsetof(Path_State_TO, Ids) == 0xb8);
struct Path_Object_TO { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Gap[0x4c]; Path_State_TO* Path; };
static_assert(offsetof(Path_Object_TO, Owner) == 0x58);
static_assert(offsetof(Path_Object_TO, Path) == 0xa8);
struct Registry_Mode_TO { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Registry_Mode_TO, Registry) == 0x18);
struct Player_Options_TO { std::uint8_t Pad[0x68]; void* Options; };
static_assert(offsetof(Player_Options_TO, Options) == 0x68);
}
namespace leaf {
// Native implementation in game/io/archive_manager.cpp.
// Native implementation in game/io/archive_manager.cpp.
void Collect_Planets_With_Travel_Pairs_TO(void* self, void* input, void* output) {
    auto* owner = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), static_cast<Player_Filter_TO*>(self)->Owner);
    if (!owner) return;
    auto* source = static_cast<DynamicVectorClass<void*>*>(input);
    auto* destination = static_cast<game_stl::Vector<std::uint64_t>*>(output);
    game_stl::Vector<std::uint32_t> counts{};
    const auto initial = static_cast<std::uint32_t>(source->ActiveCount);
    if (initial) {
        counts.First = static_cast<std::uint32_t*>(game_stl::Allocate_Bytes(static_cast<std::uint64_t>(initial) * 4));
        counts.Last = counts.End = counts.First + initial;
        std::memset(counts.First, 0, static_cast<std::size_t>(initial) * 4);
    }
    // The original appends a second run of zeroes after its initial value-initialized range.
    auto remaining = static_cast<std::uint32_t>(source->ActiveCount);
    const std::uint32_t zero = 0;
    while (remaining--) {
        if (counts.Last == counts.End) Insert_Dword_Reallocate_TA(&counts, counts.Last, &zero);
        else *counts.Last++ = 0;
    }
    for (std::int32_t i = 0; i < source->ActiveCount; ++i) {
        void* first = source->Vector[i];
        for (std::int32_t j = 0; j < source->ActiveCount; ++j) {
            void* second = source->Vector[j];
            if (first != second && Planet_Travel_Distance_PG(self, first, second, owner) >= 0.0) {
                ++counts.First[i]; ++counts.First[j];
            }
        }
    }
    const auto size = static_cast<std::uint64_t>(counts.Last - counts.First);
    for (std::uint32_t i = 0; i < size; ++i) {
        if (counts.First[i]) {
            const auto* value = reinterpret_cast<const std::uint64_t*>(source->Vector + static_cast<std::int32_t>(i));
            if (destination->Last == destination->End) Insert_Qword_Vector_TB(destination, destination->Last, value);
            else *destination->Last++ = *value;
        }
    }
    if (counts.First) game_stl::Deallocate_Bytes(counts.First, counts.capacity() * 4);
}
REIMPL_REPLACE(0x140662710, leaf::Collect_Planets_With_Travel_Pairs_TO);
bool Select_Nearest_Moving_Target_TO(void* self, void* source, void* result) {
    auto* state = static_cast<Target_State_TO*>(result);
    auto& values = static_cast<Vector_Owner_TO*>(self)->Values;
    auto& candidates = engine::modes::Moving_Target_Candidates();
    if (candidates.Last != candidates.First) candidates.Last = candidates.First;
    if (values.Last != values.First) {
        std::uint32_t i = 0;
        do {
            void* item = values.First[i];
            if (static_cast<std::int32_t>(foundation::Formation_Member_Count(item))) {
                auto get = [&values, i] { return leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(values.First[i]), 0); };
                if (static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(get()),static_cast<std::uint8_t>( 0))) && get() != state->Target) {
                    auto candidate = reinterpret_cast<std::uint64_t>(get());
                    if (candidates.Last == candidates.End) Insert_Qword_Vector_TB(&candidates, candidates.Last, &candidate);
                    else *candidates.Last++ = candidate;
                }
            }
            ++i;
        } while (i < static_cast<std::uint64_t>(values.Last - values.First));
    }
    if (candidates.Last == candidates.First) return false;
    float center[3];
    Nearest_Eligible_To_Centroid_PZ(&static_cast<Vector_Owner_TO*>(source)->Values, center);
    float distance = (0x1.bc16d6p+59f);
    void* nearest = nullptr;
    const auto count = static_cast<std::uint64_t>(candidates.Last - candidates.First);
    for (std::uint32_t i = 0; i < count; ++i) {
        auto* item = reinterpret_cast<Position_TO*>(candidates.First[i]);
        const float y = item->Position[1] - center[1];
        const float x = item->Position[0] - center[0];
        const float z = item->Position[2] - center[2];
        const float squared = (y*y + x*x) + z*z;
        if (distance > squared) { distance = squared; nearest = item; }
    }
    state->Target = nearest; state->Value = 0;
    return nearest != nullptr;
}
REIMPL_REPLACE(0x1405d1710, leaf::Select_Nearest_Moving_Target_TO);
bool Set_Path_And_Endpoint_Position_TO(void* self, void* ids, void* object) {
    auto* unit = static_cast<Path_Object_TO*>(object);
    if (!self || !unit || !unit->Path || !ids) return false;
    auto* path = unit->Path;
    auto* source = static_cast<game_stl::Vector<std::uint32_t>*>(ids);
    auto* mode = static_cast<Registry_Mode_TO*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    const auto route = Resolve_Fleet_Route_AAM(mode ? mode->Registry : nullptr, *source);
    if (!route.Destination) return false;
    if (&path->Ids != source) {
        const auto count = source->Last - source->First;
        auto* first = source->First;
        if (static_cast<std::uint64_t>(count) > path->Ids.capacity()) Discard_And_Grow_Dwords_ST(&path->Ids, count);
        std::memmove(path->Ids.First, first, static_cast<std::size_t>(count) * 4);
        path->Ids.Last = path->Ids.First + count;
    }
    path->State = 0;
    void* first = route.Origin;
    void* second = route.Next;
    float firstPoint[4], secondPoint[4];
    Offset_Endpoints_By_Model_Extent_CM(self, first, second, firstPoint, secondPoint);
    Set_Position_Refresh(static_cast<GameObjectClass*>(object), firstPoint, 1);
    path->Position[0] = secondPoint[0]; path->Position[2] = secondPoint[2]; path->Position[1] = secondPoint[1];
    // Signature from call site 0x14056a134: rcx object, edx = 4; rax behavior pointer.
    using Get = void* (*)(void*, std::uint32_t);
    void* behavior = (*static_cast<Get**>(object))[2](object, 4);
    auto* player = static_cast<Player_Options_TO*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), unit->Owner));
    void* options = player ? player->Options : nullptr;
    const float modifier = Get_Object_Pair_Modifier_MC(object, options, first, second);
    const float scale = Get_Object_Scale_SE(behavior, object);
    Set_Contained_Float_SD(behavior, object, scale * modifier);
    return true;
}
REIMPL_REPLACE(0x14056a010, leaf::Set_Path_And_Endpoint_Position_TO);
}

namespace {
void Append_Text_TO(game_stl::String* text, const char* data, std::uint64_t length) {
    if (text->Capacity - text->Size < length) leaf::Grow_String_Append_SW(text, length, 0, data, length);
    else {
        char* buffer = text->Capacity >= 16 ? text->Pointer : text->Buffer;
        char* end = buffer + text->Size;
        text->Size += length;
        std::memmove(end, data, static_cast<std::size_t>(length));
        end[length] = 0;
    }
}
struct Mode_Holder_TO { std::uint8_t Pad[0x40]; void* Mode; };
static_assert(offsetof(Mode_Holder_TO, Mode) == 0x40);
}
namespace leaf {

void Make_Tactical_Primary_Text_Key_TO(void* self, void* result, std::uintptr_t first, std::uintptr_t second) {
    void* mode = static_cast<Mode_Holder_TO*>(self)->Mode;
    // Signature from call site 0x140327e4c: rcx mode, rdx/r8/r9 still hold this routine's parameters.
    using GetMode = std::int32_t (*)(void*, void*, std::uintptr_t, std::uintptr_t);
    const auto kind = (*static_cast<GetMode**>(mode))[0xe0/8](mode, result, first, second);
    const auto length = kind == 2 ? 5ULL : 4ULL;
    game_stl::String temporary;
    temporary.Pointer = static_cast<char*>(game_stl::Game_New(32));
    temporary.Size = 22 + length; temporary.Capacity = 31;
    std::memcpy(temporary.Pointer, "TEXT_TACTICAL_PRIMARY_", 22);
    // LAND is embedded at 0x140327e44; SPACE is the rdata constant at 0x14085af00.
    const std::uint32_t land = 0x444e414c;
    if (kind == 2) std::memcpy(temporary.Pointer + 22, "SPACE", 5);
    else std::memcpy(temporary.Pointer + 22, &land, 4);
    temporary.Pointer[temporary.Size] = 0;
    Append_Text_TO(&temporary, (first == second ? "_DEFEND" : "_ATTACK"), 7);
    auto* output = static_cast<game_stl::String*>(result);
    game_stl::Tidy(output);
    std::memcpy(output, &temporary, sizeof temporary);
    temporary.Size = 0; temporary.Capacity = 15; temporary.Buffer[0] = 0;
}
REIMPL_REPLACE(0x140327e00, leaf::Make_Tactical_Primary_Text_Key_TO);
}

#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
namespace {
// Hashed signal table node: callback list value at +0x18; sentinel at table+8.
struct Signal_Node_TO { std::uint8_t Pad[0x18]; void* Value; };
static_assert(offsetof(Signal_Node_TO, Value) == 0x18);
struct Signal_Table_TO { std::uint8_t Pad[8]; void* Head; };
static_assert(offsetof(Signal_Table_TO, Head) == 8);
struct Signal_Link_TO { void* Previous; Signal_Link_TO* Next; void* Owner; void* Listener; };
static_assert(offsetof(Signal_Link_TO, Next) == 8);
static_assert(offsetof(Signal_Link_TO, Listener) == 0x18);
struct Signal_List_TO { void* Vtable; Signal_Link_TO Sentinel; std::uint8_t Gap[8]; std::int32_t Count; };
static_assert(offsetof(Signal_List_TO, Sentinel) == 8);
static_assert(offsetof(Signal_List_TO, Count) == 0x30);
struct Signal_Dispatch_TO { void* Vtable; std::uint8_t Modified; std::uint8_t Pad[3]; std::uint32_t Depth; Signal_Table_TO* Table; };
static_assert(offsetof(Signal_Dispatch_TO, Modified) == 8);
static_assert(offsetof(Signal_Dispatch_TO, Depth) == 0xc);
static_assert(offsetof(Signal_Dispatch_TO, Table) == 0x10);
}
namespace leaf {

}

#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qu/leaf_api_qu.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
namespace {
struct Generator_TO { std::uint8_t Pad[0x38]; std::uint8_t Signal; };
static_assert(offsetof(Generator_TO, Signal) == 0x38);
struct Signal_Target_TO { std::uint8_t Pad[0x88]; std::uint8_t Listener[0x10]; void* Target; void* Provider; };
static_assert(offsetof(Signal_Target_TO, Listener) == 0x88);
static_assert(offsetof(Signal_Target_TO, Target) == 0x98);
static_assert(offsetof(Signal_Target_TO, Provider) == 0xa0);
void* Ensure_Signal_Dispatcher_TO() {
    void* dispatcher=engine::signals::Get_Dispatcher();
    return dispatcher;
}
}
namespace leaf {
void Retarget_And_Rebind_Signals_TO(void* self, void* target, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto* object = static_cast<Signal_Target_TO*>(self);
    using Get = void* (*)(void*, void*, std::uintptr_t, std::uintptr_t);
    // Signature from call site 0x14066d6ec: rcx provider; other entry registers unchanged.
    auto* values = static_cast<game_stl::Vector<void*>*>((*static_cast<Get**>(object->Provider))[8](object->Provider, target, pass_r8, pass_r9));
    if (values->First != values->Last) {
        std::uint32_t i = 0;
        do {
            void* item = values->First[i];
            // Signature from call site 0x14066d727: rcx item, r9 freshly loaded begin;
            // the initial iteration also defines r8 = count. rdx is volatile after a call.
            auto* generator = static_cast<Generator_TO*>((*static_cast<Get**>(item))[6](item, nullptr,
                i == 0 ? static_cast<std::uintptr_t>(values->Last-values->First) : 0,
                reinterpret_cast<std::uintptr_t>(values->First)));
            if (generator) {
                Find_Dword_Key_Or_Return_Self_JZ(Ensure_Signal_Dispatcher_TO(), &generator->Signal, object->Listener, 0x11);
                Find_Dword_Key_Or_Return_Self_JZ(Ensure_Signal_Dispatcher_TO(), &generator->Signal, object->Listener, 0x13);
            }
            ++i;
        } while (i < static_cast<std::uint64_t>(values->Last-values->First));
    }
    Set_Signal_Target_QU(self, target);
    if (object->Target && values->First != values->Last) {
        std::uint32_t i = 0;
        do {
            void* item = values->First[i];
            // Signature from call site 0x14066d897: rcx item, rdx zero-extended index;
            // r8/r9 are volatile after earlier calls and are not arguments.
            auto* generator = static_cast<Generator_TO*>((*static_cast<Get**>(item))[6](item, reinterpret_cast<void*>(static_cast<std::uintptr_t>(i)), 0, 0));
            if (generator) {
                Attach_Signal_If_Present_QP(Ensure_Signal_Dispatcher_TO(), &generator->Signal, object->Listener, 0x11);
                Attach_Signal_If_Present_QP(Ensure_Signal_Dispatcher_TO(), &generator->Signal, object->Listener, 0x13);
            }
            ++i;
        } while (i < static_cast<std::uint64_t>(values->Last-values->First));
    }
}
REIMPL_REPLACE(0x14066d6c0, leaf::Retarget_And_Rebind_Signals_TO);
}

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
namespace {
// Scheduled command event, fields read by the seven switch arms in 0x1404b4470.
struct Command_Event_TO {
    std::uint8_t Base[0x48]; void* PrimaryType; float Speed; float Delay;
    void* NamedEntry; float NamedValue; std::uint8_t Pad64[4]; void* FromType; void* ToType;
    std::uint32_t TypeId; std::uint8_t Pad7c[4]; std::uint8_t TimedRecords[0x20];
    float FirstValue; float SecondValue; std::uint8_t Pada8[0x20]; std::uint8_t Flags[3];
    std::uint8_t Padcb[5]; std::uint8_t NetworkRecord[0x68];
    std::uint32_t Kind; std::uint32_t FirstId; std::uint32_t SecondId; float Duration;
    std::uint32_t ExtraId; float ExtraValue; std::uint8_t Flag;
};
static_assert(offsetof(Command_Event_TO, PrimaryType) == 0x48);
static_assert(offsetof(Command_Event_TO, Speed) == 0x50);
static_assert(offsetof(Command_Event_TO, Delay) == 0x54);
static_assert(offsetof(Command_Event_TO, NamedEntry) == 0x58);
static_assert(offsetof(Command_Event_TO, NamedValue) == 0x60);
static_assert(offsetof(Command_Event_TO, FromType) == 0x68);
static_assert(offsetof(Command_Event_TO, ToType) == 0x70);
static_assert(offsetof(Command_Event_TO, TypeId) == 0x78);
static_assert(offsetof(Command_Event_TO, TimedRecords) == 0x80);
static_assert(offsetof(Command_Event_TO, FirstValue) == 0xa0);
static_assert(offsetof(Command_Event_TO, SecondValue) == 0xa4);
static_assert(offsetof(Command_Event_TO, Flags) == 0xc8);
static_assert(offsetof(Command_Event_TO, NetworkRecord) == 0xd0);
static_assert(offsetof(Command_Event_TO, Kind) == 0x138);
static_assert(offsetof(Command_Event_TO, FirstId) == 0x13c);
static_assert(offsetof(Command_Event_TO, SecondId) == 0x140);
static_assert(offsetof(Command_Event_TO, Duration) == 0x144);
static_assert(offsetof(Command_Event_TO, ExtraId) == 0x148);
static_assert(offsetof(Command_Event_TO, ExtraValue) == 0x14c);
static_assert(offsetof(Command_Event_TO, Flag) == 0x150);
}
namespace leaf {
bool Unpack_Command_Event_TO(void* self, void* input) {
    if (!input) return false;
    auto* stream = static_cast<BitStreamClass*>(input);
    if (!static_cast<ScheduledEventClass*>(self)->ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(3)) return false;
    auto* event = static_cast<Command_Event_TO*>(self);
    event->Kind = stream->Read_Bits(3);
    const auto typeBits = [&] { return net::Event_Quantizers()[5].Bits; };
    const auto extraBits = [&] { return net::Event_Quantizers()[8].Bits; };
    auto ids = [&] { event->FirstId = stream->Read_Bits(32); event->SecondId = stream->Read_Bits(32); };
    auto type = [&] {
        const auto id = stream->Read_Bits(16);
        return foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(), id);
    };
    auto duration = [&] { event->Duration = Read_Quantized_Field(stream,5); event->Flag = static_cast<std::uint8_t>(stream->Read_Bits(1)&1); };
    switch (event->Kind) {
    case 1:
        if (!stream->Can_Read_Bits(64)) return false;
        ids(); return true;
    case 2:
        if (!stream->Can_Read_Bits(typeBits()*2 + 0x51 + extraBits())) return false;
        ids(); event->PrimaryType = type();
        event->Speed = Read_Quantized_Field(stream,8);
        event->Delay = Read_Quantized_Field(stream,5) / 1000.0f;
        duration(); return true;
    case 3: {
        if (!stream->Can_Read_Bits(typeBits()*2 + 0x83 + extraBits())) return false;
        ids(); event->TypeId = stream->Read_Bits(32);
        event->FromType = type(); event->ToType = type();
        const float key = Read_Quantized_Field(stream,8);
        alignas(8) std::uint8_t record[0x20];
        auto* value = Init_Key_Record_Mask_3fffff_Entry(record);
        Append_Timed_Record_TB(event->TimedRecords, reinterpret_cast<const std::uint32_t*>(&key), value, reimpl::at<const char>(0x1407ff8a8), -1.0f);
        Clear_Object_Key_Record(record);
        event->FirstValue = Read_Quantized_Field(stream,5);
        event->SecondValue = Read_Quantized_Field(stream,5);
        event->Flags[0] = static_cast<std::uint8_t>(stream->Read_Bits(1)&1);
        event->Flags[1] = static_cast<std::uint8_t>(stream->Read_Bits(1)&1);
        event->Flags[2] = static_cast<std::uint8_t>(stream->Read_Bits(1)&1);
        return true;
    }
    case 4: {
        if (!stream->Can_Read_Bits(typeBits()+extraBits()+0x45)) return false;
        ids(); const auto key = stream->Read_Bits(32);
        event->NamedEntry = engine::resources::Find_Black_Market_Item(engine::resources::Black_Market_Items(),key);
        event->NamedValue = Read_Quantized_Field(stream,8); duration(); return true;
    }
    case 5:
        if (!stream->Can_Read_Bits(typeBits()+extraBits()+0x60)) return false;
        ids(); event->ExtraId = stream->Read_Bits(32);
        event->ExtraValue = Read_Quantized_Field(stream,8);
        event->Duration = Read_Quantized_Field(stream,5); return true;
    case 6:
        if (!stream->Can_Read_Bits(64)) return false;
        ids(); return static_cast<std::uint8_t>(Read_Network_Record_OG(event->NetworkRecord, stream)) != 0;
    case 7:
        if (!stream->Can_Read_Bits(extraBits()+64)) return false;
        ids(); event->ExtraValue = Read_Quantized_Field(stream,8); return true;
    default: return false;
    }
}
REIMPL_REPLACE(0x1404b4470, leaf::Unpack_Command_Event_TO);
void Populate_Wrapped_Dialog_Text_TO(const char* name, const void* text, void* context) {
    game_stl::Vector<game_stl::WString> lines{};
    auto key = [&] {
        game_stl::String value; value.Pointer = nullptr; game_stl::Construct_Empty(&value);
        Assign_String_TA(&value,name,std::strlen(name)); return value;
    };
    auto dialog = [] { return engine::ui::Single_Player().Dialog; };
    void* gui = engine::ui::Primary_GUI_Field<void,0>();
    auto value = key();
    engine::ui::Clear_Named_Listbox_Rows(gui,dialog(),&value,false);
    game_stl::Tidy(&value);
    value = key();
    Wrap_Gadget_Text_By_Name_BS(gui, dialog(), reinterpret_cast<const std::string*>(&value), static_cast<const std::wstring*>(text), reinterpret_cast<std::vector<std::wstring>*>(&lines));
    game_stl::Tidy(&value);
    if (lines.First != lines.Last) {
        std::uint32_t i = 0;
        do {
            value = key();
            Dispatch_Named_Dialog_Entry_Thunk(gui,dialog(),reinterpret_cast<const std::string*>(&value),lines.First+i,i,context,context,0,0,1,0);
            game_stl::Tidy(&value);
            ++i;
        } while (i < static_cast<std::uint64_t>(lines.Last-lines.First));
    }
    value = key(); engine::ui::Reset_Named_Listbox_Scroll(gui,dialog(),&value); game_stl::Tidy(&value);
    value = key(); engine::ui::Refresh_Named_Listbox(gui,dialog(),&value); game_stl::Tidy(&value);
    value = key(); engine::ui::Set_Named_Control_Active_By_Id(gui,dialog(),&value,false); game_stl::Tidy(&value);
    if (lines.First) {
        for (auto* line = lines.First; line != lines.Last; ++line) game_stl::Tidy(line);
        game_stl::Deallocate_Bytes(lines.First,lines.capacity()*0x20);
    }
}
REIMPL_REPLACE(0x1400ea430, leaf::Populate_Wrapped_Dialog_Text_TO);
}

#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
namespace {
struct Texture_Name_TO { char Name[0x104]; };
static_assert(sizeof(Texture_Name_TO) == 0x104);
}
namespace leaf {
void Compress_Texture_Name_List_TO(const char* options, const char* directory) {
    auto& textures = *reimpl::at<game_stl::Vector<Texture_Name_TO>>(0x140a784e8);
    if (textures.Last == textures.First) return;
    Create_Path_Prefixes_PB(directory);
    void* file = reimpl::original<void* (*)(const char*,const char*)>(0x14078013c)("comptex.txt","w+");
    if (!file) return;
    if (textures.First != textures.Last) {
        std::uint32_t i = 0;
        do {
            char path[272];
            using Copy = LPSTR (WINAPI*)(LPSTR,LPCSTR);
            (*reimpl::at<Copy>(reimpl::Import::KERNEL32_lstrcpyA))(path,textures.First[i].Name);
            foundation::Tokenize(path,".");
            (*reimpl::at<Copy>(reimpl::Import::KERNEL32_lstrcatA))(path,".dds");
            alignas(FileClass) std::uint8_t storage[0x90];
            auto* probe = new (storage) FileClass(path);
            if (probe->FileClass::Open(0,false)) {
                probe->FileClass::Close();
                using Delete = BOOL (WINAPI*)(LPCSTR);
                (*reimpl::at<Delete>(reimpl::Import::KERNEL32_DeleteFileA))(path);
            }
            const auto* name = textures.First[i].Name;
            using Write = std::size_t (*)(const void*,std::size_t,std::size_t,void*);
            reimpl::original<Write>(0x140784d0c)(name,1,std::strlen(name),file);
            reimpl::original<Write>(0x140784d0c)("\n",1,1,file);
            probe->FileClass::~FileClass();
            ++i;
        } while (i < static_cast<std::uint64_t>(textures.Last-textures.First));
    }
    reimpl::original<int (*)(void*)>(0x14077ff48)(file);
    game_stl::String command; command.Pointer = nullptr; game_stl::Construct_Empty(&command);
    const auto* prefix = *reimpl::at<const char*>(0x140a13580);
    Assign_String_TA(&command,prefix,std::strlen(prefix));
    Append_Text_TO(&command,options,std::strlen(options));
    Append_Text_TO(&command," -outdir ",9);
    Append_Text_TO(&command,directory,std::strlen(directory));
    Run_Art_Process_PS(command.c_str());
    using Delete = BOOL (WINAPI*)(LPCSTR);
    (*reimpl::at<Delete>(reimpl::Import::KERNEL32_DeleteFileA))("comptex.txt");
    game_stl::Tidy(&command);
}
REIMPL_REPLACE(0x1401bd8e0, leaf::Compress_Texture_Name_List_TO);
}
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace {
struct Key_Record_TO { std::uint32_t Triple[3]; std::uint8_t Pad[4]; std::uint8_t Key[0x20]; };
static_assert(offsetof(Key_Record_TO, Triple) == 0);
static_assert(offsetof(Key_Record_TO, Key) == 0x10);
static_assert(sizeof(Key_Record_TO) == 0x30);
// MSVC map node layout observed in 0x140536330 and 0x140481a00.
struct Tree_Node_TO {
    Tree_Node_TO* Left; Tree_Node_TO* Parent; Tree_Node_TO* Right;
    std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; std::int32_t Key;
    std::uint8_t Gap[4]; game_stl::Vector<Key_Record_TO> Records;
};
static_assert(offsetof(Tree_Node_TO, Left) == 0);
static_assert(offsetof(Tree_Node_TO, Parent) == 8);
static_assert(offsetof(Tree_Node_TO, Right) == 0x10);
static_assert(offsetof(Tree_Node_TO, Color) == 0x18);
static_assert(offsetof(Tree_Node_TO, Nil) == 0x19);
static_assert(offsetof(Tree_Node_TO, Key) == 0x20);
static_assert(offsetof(Tree_Node_TO, Records) == 0x28);
static_assert(sizeof(Tree_Node_TO) == 0x40);
struct Key_Map_TO {
    Tree_Node_TO* Head; std::uint64_t Size; float Maximum; float Minimum; std::uint8_t HasMaximum; std::uint8_t HasMinimum;
};
static_assert(offsetof(Key_Map_TO, Head) == 0);
static_assert(offsetof(Key_Map_TO, Size) == 8);
static_assert(offsetof(Key_Map_TO, Maximum) == 0x10);
static_assert(offsetof(Key_Map_TO, Minimum) == 0x14);
static_assert(offsetof(Key_Map_TO, HasMaximum) == 0x18);
static_assert(offsetof(Key_Map_TO, HasMinimum) == 0x19);
struct Tree_Location_TO { Tree_Node_TO* Parent; std::uint32_t Left; std::uint8_t Pad[4]; };
static_assert(offsetof(Tree_Location_TO, Parent) == 0);
static_assert(offsetof(Tree_Location_TO, Left) == 8);
Tree_Node_TO* Next_Tree_Node_TO(Tree_Node_TO* node) {
    if (!node->Right->Nil) {
        node = node->Right;
        while (!node->Left->Nil) node = node->Left;
    } else {
        auto* parent = node->Parent;
        while (!parent->Nil && node == parent->Right) { node = parent; parent = parent->Parent; }
        node = parent;
    }
    return node;
}
}
namespace leaf {
}

#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
namespace {
struct Lightning_Prototype_TO {
    std::uint8_t Pad[0x30]; game_stl::String Name; game_stl::String Texture;
    std::uint32_t First; std::uint32_t Second; float Maximum; float Minimum;
    std::uint32_t Triple[3]; std::uint32_t Flags; std::uint8_t BlockA[16]; std::uint8_t BlockB[16];
    float EndMaximum; float EndMinimum; std::uint32_t Mode; float WidthA; float WidthB;
    std::uint32_t TailValues[3]; std::uint8_t Enabled; std::uint8_t LastFlag;
    std::uint8_t Gap[6]; Tree_Node_TO* Head; std::uint64_t Size;
};
struct Lightning_Effect_TO {
    std::uint8_t Pad[0xe0]; std::uint32_t Flags; std::uint8_t Gape4[0x4c];
    game_stl::String Texture; std::uint32_t First; std::uint32_t Second;
    std::uint32_t TailValues[3]; std::uint8_t Enabled; std::uint8_t Gap165[3];
    game_stl::String Name; std::uint8_t Gap188[0x20]; std::uint8_t LastFlag;
};
static_assert(offsetof(Lightning_Prototype_TO, Name) == 0x30);
static_assert(offsetof(Lightning_Prototype_TO, Texture) == 0x50);
static_assert(offsetof(Lightning_Prototype_TO, First) == 0x70);
static_assert(offsetof(Lightning_Prototype_TO, Second) == 0x74);
static_assert(offsetof(Lightning_Prototype_TO, Maximum) == 0x78);
static_assert(offsetof(Lightning_Prototype_TO, Minimum) == 0x7c);
static_assert(offsetof(Lightning_Prototype_TO, Triple) == 0x80);
static_assert(offsetof(Lightning_Prototype_TO, Flags) == 0x8c);
static_assert(offsetof(Lightning_Prototype_TO, BlockA) == 0x90);
static_assert(offsetof(Lightning_Prototype_TO, BlockB) == 0xa0);
static_assert(offsetof(Lightning_Prototype_TO, EndMaximum) == 0xb0);
static_assert(offsetof(Lightning_Prototype_TO, EndMinimum) == 0xb4);
static_assert(offsetof(Lightning_Prototype_TO, Mode) == 0xb8);
static_assert(offsetof(Lightning_Prototype_TO, WidthA) == 0xbc);
static_assert(offsetof(Lightning_Prototype_TO, WidthB) == 0xc0);
static_assert(offsetof(Lightning_Prototype_TO, TailValues) == 0xc4);
static_assert(offsetof(Lightning_Prototype_TO, Enabled) == 0xd0);
static_assert(offsetof(Lightning_Prototype_TO, LastFlag) == 0xd1);
static_assert(offsetof(Lightning_Prototype_TO, Head) == 0xd8);
static_assert(offsetof(Lightning_Prototype_TO, Size) == 0xe0);
static_assert(offsetof(Lightning_Effect_TO, Flags) == 0xe0);
static_assert(offsetof(Lightning_Effect_TO, Texture) == 0x130);
static_assert(offsetof(Lightning_Effect_TO, First) == 0x150);
static_assert(offsetof(Lightning_Effect_TO, Second) == 0x154);
static_assert(offsetof(Lightning_Effect_TO, TailValues) == 0x158);
static_assert(offsetof(Lightning_Effect_TO, Enabled) == 0x164);
static_assert(offsetof(Lightning_Effect_TO, Name) == 0x168);
static_assert(offsetof(Lightning_Effect_TO, LastFlag) == 0x1a8);
struct Lightning_Node_TO {
    Tree_Node_TO* Left; Tree_Node_TO* Parent; Tree_Node_TO* Right;
    std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; std::uint32_t Key; std::uint8_t Gap[4]; void* Value;
};
static_assert(sizeof(Lightning_Node_TO) == 0x30);
static_assert(offsetof(Lightning_Node_TO, Key) == 0x20);
static_assert(offsetof(Lightning_Node_TO, Value) == 0x28);
}
namespace leaf {
void Create_Lightning_Prototype_TO(void* self) {
    auto* source = static_cast<Lightning_Prototype_TO*>(self);
    void* allocation = game_stl::Game_New(0x1b0);
    Lightning_Effect_TO* effect;
    try{effect=static_cast<Lightning_Effect_TO*>(Construct_Lightning_Effect_ACH(allocation));}catch(...){game_stl::Game_Delete(allocation,0x1b0);throw;}
    reinterpret_cast<RefCountClass*>(effect)->AddRef();
    engine::lua::With_Reference(effect,[&]{
    if (&effect->Name != &source->Name) Assign_String_TA(&effect->Name,source->Name.c_str(),source->Name.Size);
    if (&effect->Texture != &source->Texture) Assign_String_TA(&effect->Texture,source->Texture.c_str(),source->Texture.Size);
    effect->First = source->First; effect->Second = source->Second;
    statics::Set_Min_Max<0xf0,0xf4>(reinterpret_cast<std::uint8_t*>(effect),source->Minimum,source->Maximum);
    std::uint32_t triple[3]; std::memcpy(triple,source->Triple,sizeof triple);
    statics::Set_Three_Ints<0xe4>(reinterpret_cast<std::uint8_t*>(effect),triple);
    effect->Flags = source->Flags;
    Set_Block_Pair_100(effect,source->BlockA,source->BlockB);
    statics::Set_Min_Max<0xf8,0xfc>(reinterpret_cast<std::uint8_t*>(effect),source->EndMinimum,source->EndMaximum);
    Set_Lightning_Iterations_ACH(effect,source->Mode);
    statics::Set_Min_Max<0x124,0x128>(reinterpret_cast<std::uint8_t*>(effect),source->WidthA,source->WidthB);
    effect->TailValues[0]=source->TailValues[0]; effect->TailValues[1]=source->TailValues[1]; effect->TailValues[2]=source->TailValues[2];
    effect->Enabled=source->Enabled; effect->LastFlag=source->LastFlag;
    std::string upper=source->Name.c_str();
    foundation::Uppercase(upper.data());
    Assign_String_TA(&source->Name,upper.c_str(),upper.size());
    const auto key = crc32_bytes_Entry(upper.c_str(),static_cast<std::uint32_t>(upper.size()),0);
    // Signature from call sites 0x140481c02/1c83/1cb5: LightningEffectClass slots 0/1,
    // rcx effect only (rdx is the vtable-address scratch), AddRef/Release.
    using Ref = void (*)(void*);
    auto* head = source->Head;
    Tree_Location_TO location; location.Parent = head->Parent; location.Left = 0;
    auto* found = head; auto* cursor = head->Parent;
    while (!cursor->Nil) {
        location.Parent = cursor;
        if (static_cast<std::uint32_t>(cursor->Key) < key) { cursor=cursor->Right; location.Left=0; }
        else { found=cursor; cursor=cursor->Left; location.Left=1; }
    }
    if (found->Nil || key < static_cast<std::uint32_t>(found->Key)) {
        if (source->Size == 0x555555555555555ULL) Throw_Vector_Too_Long_RZ();
        auto* node = static_cast<Lightning_Node_TO*>(game_stl::Game_New(0x30));
        node->Key = key; node->Value = effect;
        node->Left=node->Parent=node->Right=head; node->Color=node->Nil=0;
        Insert_Tree_Node_QI(&source->Head,&location,node);
        (*reinterpret_cast<Ref**>(effect))[0](effect);
    }
    });
}
REIMPL_REPLACE(0x140481a00, leaf::Create_Lightning_Prototype_TO);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
namespace {
struct Texture_Selection_TO {
    std::uint8_t Pad[0x98]; std::uint8_t Rect[0x78]; void* Texture;
    std::uint8_t Gap118[0x10]; float Color[4]; game_stl::Vector<Texture_Rect_TO> Rectangles;
};
static_assert(offsetof(Texture_Selection_TO,Rect)==0x98);
static_assert(offsetof(Texture_Selection_TO,Texture)==0x110);
static_assert(offsetof(Texture_Selection_TO,Color)==0x128);
static_assert(offsetof(Texture_Selection_TO,Rectangles)==0x138);
}
namespace leaf {
void Set_Texture_Selection_TO(void* self,const void* name,const float* color,std::uint32_t mode,std::uint8_t enabled) {
    engine::ui::Select_Custom_Image(self,name,color,mode,enabled);
}
REIMPL_REPLACE(0x1401eb000,leaf::Set_Texture_Selection_TO);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
namespace {
struct Timer_Registry_TO { std::uint8_t Pad[0x3c8]; void** Objects; std::int32_t Count; };
struct Timer_Mode_TO { void* Vtable; std::uint8_t Gap8[0x10]; Timer_Registry_TO* Registry; std::uint8_t Gap20[0x78]; std::uint8_t Enabled; };
struct Timer_Link_TO { std::uint8_t Pad[0x10]; void* Value; };
struct Timer_Object_TO { std::uint8_t Pad[0x148]; Timer_Link_TO* Link; };
static_assert(offsetof(Timer_Registry_TO,Objects)==0x3c8);
static_assert(offsetof(Timer_Registry_TO,Count)==0x3d0);
static_assert(offsetof(Timer_Mode_TO,Registry)==0x18);
static_assert(offsetof(Timer_Mode_TO,Enabled)==0x98);
static_assert(offsetof(Timer_Link_TO,Value)==0x10);
static_assert(offsetof(Timer_Object_TO,Link)==0x148);
}
namespace leaf {
float Draw_Object_Timer_Text_TO(std::uintptr_t, float pass_xmm1,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* mode=*engine::modes::Manager_Field<Timer_Mode_TO*,0x38>();
    // Signature from call site 0x14003cb29: rcx mode; entry xmm1/r8/r9 untouched.
    using Enabled=bool (*)(void*,float,std::uintptr_t,std::uintptr_t);
    if(!mode || !mode->Enabled || !(*reinterpret_cast<Enabled**>(mode))[30](mode,pass_xmm1,pass_r8,pass_r9)) return pass_xmm1;
    auto* registry=(*engine::modes::Manager_Field<Timer_Mode_TO*,0x38>())->Registry;
    for(std::int32_t i=0;i<registry->Count;++i) {
        auto* object=static_cast<Timer_Object_TO*>(registry->Objects[i]);
        // Signature from call site 0x14003cb86: rcx object, edx behavior ID 0x2c.
        using Behavior=void* (*)(void*,std::uint32_t);
        void* behavior=(*reinterpret_cast<Behavior**>(object))[2](object,0x2c);
        if(!behavior) continue;
        if(reimpl::original<std::uint8_t (*)(void*,std::uint8_t)>(0x14042a6d0)(behavior,1)!=1 && !Is_Inner_Value_Four_Entry(behavior)) continue;
        float timer=reimpl::original<float (*)(void*)>(0x14042a040)(behavior);
        if(!(timer>=0.0f)) continue;
        game_stl::WString text{}; text.Capacity=7;
        float color[4]; Copy_Float4(color,static_cast<const float*>(engine::graphics::Palette_Color(13)));
        if(Is_Inner_Value_Four_Entry(behavior)) std::memcpy(color,engine::graphics::Palette_Color(10),16);
        const auto integral=_mm_cvttss_si32(_mm_set_ss(timer));
        const auto fractional=_mm_cvttss_si32(_mm_set_ss((timer-static_cast<float>(integral))*1000.0f));
        auto* buffer=reimpl::at<char>(0x140a61820);
        Format_Narrow_Unbounded_Flagged_IY(buffer," %03d.%03d",integral,fractional);
        game_stl::String narrow{}; narrow.Capacity=15;
        Assign_String_TA(&narrow,buffer,std::strlen(buffer));
        game_stl::WString wide;
        auto* result=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow)));
        if(&text!=result) { game_stl::Tidy(&text); std::memcpy(&text,result,32); result->Size=0; result->Capacity=7; result->Buffer[0]=0; }
        game_stl::Tidy(&wide); game_stl::Tidy(&narrow);
        if(object->Link && object->Link->Value) reimpl::original<void (*)(void*,const float*,const void*)>(0x14031d2b0)(engine::ui::Command_Bar_At<void,0x140b27f60>(),color,&text);

        game_stl::Tidy(&text);
    }
    return pass_xmm1;
}
REIMPL_REPLACE(0x14003cad0,leaf::Draw_Object_Timer_Text_TO);
}

#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/statics/singletons.hpp"
#include "game/foundation/identity_map.hpp"
namespace {
struct Production_Type_TO { std::uint8_t Pad[0xa8]; float Duration; };
struct Production_Object_TO { std::uint8_t Pad[0x60]; std::uint64_t Type; };
struct Production_Entry_TO { std::uint8_t Pad[0x48]; Production_Type_TO** Type; std::uint8_t Gap50[8]; void* Provider; };
struct Signal_Base_TO { std::uint8_t Pad[0x38]; std::uint8_t Signal; };
struct Production_Stats_TO { std::uint8_t Pad[0x48]; std::uint8_t ByType[0x40]; foundation::IdentityMap TypeTotals; std::uint8_t ByEntry[0x40]; foundation::IdentityMap EntryTotals; std::uint8_t TypeTimes[0x40]; std::uint8_t EntryTimes[0x40]; };
struct Production_Pair_TO { std::uint64_t Type; void* Provider; };
struct Production_Count_TO { std::uint8_t Pad[0x20]; std::uint32_t Selected; std::uint32_t Total; };
struct Production_Time_TO { std::uint8_t Pad[0x20]; game_stl::Vector<std::uint64_t> Times; };
static_assert(offsetof(Production_Type_TO,Duration)==0xa8);
static_assert(offsetof(Production_Object_TO,Type)==0x60);
static_assert(offsetof(Production_Entry_TO,Type)==0x48);
static_assert(offsetof(Production_Entry_TO,Provider)==0x58);
static_assert(offsetof(Signal_Base_TO,Signal)==0x38);
static_assert(offsetof(Production_Stats_TO,ByType)==0x48);
static_assert(offsetof(Production_Stats_TO,TypeTotals)==0x88);
static_assert(offsetof(Production_Stats_TO,ByEntry)==0xc8);
static_assert(offsetof(Production_Stats_TO,EntryTotals)==0x108);
static_assert(offsetof(Production_Stats_TO,TypeTimes)==0x148);
static_assert(offsetof(Production_Stats_TO,EntryTimes)==0x188);
static_assert(offsetof(Production_Pair_TO,Provider)==8);
static_assert(offsetof(Production_Count_TO,Selected)==0x20);
static_assert(offsetof(Production_Count_TO,Total)==0x24);
static_assert(offsetof(Production_Time_TO,Times)==0x20);
}
namespace leaf {
void Add_Production_Statistics_TO(void* self,void* input,std::uint8_t selected) {
    if(!input) return;
    auto get_object=::engine::lua::Wrapped_Object_Value<void*>;
    if(!get_object(input)) return;
    auto* entry=static_cast<Production_Entry_TO*>(input);
    auto* stats=static_cast<Production_Stats_TO*>(self);
    // Signatures from call sites 0x14058a779/795: rcx provider only, rax generator.
    using Generator=Signal_Base_TO* (*)(void*); using Ref=void (*)(void*);
    if(entry->Provider && (*reinterpret_cast<Generator**>(entry->Provider))[6](entry->Provider)) {
        auto* generator=(*reinterpret_cast<Generator**>(entry->Provider))[6](entry->Provider);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator?&generator->Signal:nullptr,self?&static_cast<Signal_Base_TO*>(self)->Signal:nullptr,0x10);
    }
    Production_Pair_TO a{reinterpret_cast<std::uint64_t>(*entry->Type),entry->Provider};
    // Signatures from call sites 0x14058a7d8/7fd/973/982: rcx provider, slots 0/1 reference management.
    if(a.Provider) (*reinterpret_cast<Ref**>(a.Provider))[0](a.Provider);
    void* provider=entry->Provider;
    Production_Pair_TO b{static_cast<Production_Object_TO*>(get_object(input))->Type,provider};
    if(b.Provider) (*reinterpret_cast<Ref**>(b.Provider))[0](b.Provider);
    void* out[2];
    auto* ca=*static_cast<Production_Count_TO**>(Insert_Pair_Qword_RO(stats->ByEntry,out,&a));
    foundation::IdentityInsertResult identity;
    std::uint64_t raw=reinterpret_cast<std::uint64_t>(*entry->Type);
    auto* cb=foundation::get_or_create_identity(&stats->EntryTotals,&identity,&raw)->node;
    auto* cc=*static_cast<Production_Count_TO**>(Insert_Pair_Qword_RO(stats->ByType,out,&b));
    const auto type=static_cast<Production_Object_TO*>(get_object(input))->Type;
    auto* cd=foundation::get_or_create_identity(&stats->TypeTotals,&identity,&type)->node;
    ++ca->Total; ++reinterpret_cast<std::uint32_t*>(&cb->value)[1]; ++cc->Total; ++reinterpret_cast<std::uint32_t*>(&cd->value)[1];
    if(selected) { ++ca->Selected; ++reinterpret_cast<std::uint32_t*>(&cb->value)[0]; ++cc->Selected; ++reinterpret_cast<std::uint32_t*>(&cd->value)[0]; }
    float duration=(*entry->Type)->Duration;
    std::int32_t time;
    if(duration>0.0f) time=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*duration)))+static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()));
    else if(duration<0.0f) time=-1;
    else { if(b.Provider) (*reinterpret_cast<Ref**>(b.Provider))[1](b.Provider); if(a.Provider) (*reinterpret_cast<Ref**>(a.Provider))[1](a.Provider); return; }
    // Bytes 1..3 are retained from the earlier raw pointer stack home at 0x14058a825.
    const std::uint64_t record=(raw&0xffffff00ULL)|selected|(static_cast<std::uint64_t>(static_cast<std::uint32_t>(time))<<32);
    auto append=[&](void* map,const Production_Pair_TO* key) {
        auto* node=*static_cast<Production_Time_TO**>(Insert_Reference_Vector_RP(map,out,key));
        auto& v=node->Times;
        if(v.Last==v.End) Insert_Qword_And_Reset_TE(&v,v.Last,&record);
        else *v.Last++=record;
    };
    append(stats->TypeTimes,&b); append(stats->EntryTimes,&a);
    if(b.Provider) (*reinterpret_cast<Ref**>(b.Provider))[1](b.Provider);
    if(a.Provider) (*reinterpret_cast<Ref**>(a.Provider))[1](a.Provider);
}
REIMPL_REPLACE(0x14058a720,leaf::Add_Production_Statistics_TO);
}

#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
namespace {
struct Ground_Mode_TO { void* Vtable; std::uint8_t Pad8[0x330]; void* Terrain; };
struct Ground_Type_TO { std::uint8_t Pad[0x658]; float Scale; std::uint8_t Gap65c[0x102c]; std::uint32_t MaskId; std::uint8_t Gap168c[0x394]; float Width; float Length; };
static_assert(offsetof(Ground_Mode_TO,Terrain)==0x338);
static_assert(offsetof(Ground_Type_TO,Scale)==0x658);
static_assert(offsetof(Ground_Type_TO,MaskId)==0x1688);
static_assert(offsetof(Ground_Type_TO,Width)==0x1a20);
static_assert(offsetof(Ground_Type_TO,Length)==0x1a24);
}
namespace leaf {
bool Compute_Ground_Height_And_Slopes_TO(const float* position,float* height,float* slope_a,float* slope_b,float angle,const void* input) {
    *height=position[2]; *slope_a=0.0f; *slope_b=0.0f;
    auto* mode=*engine::modes::Manager_Field<Ground_Mode_TO*,0x38>();
    // Signature from call site 0x14042bb86: rcx mode, rdx height, r8/r9 slope outputs remain defined.
    using Mode=std::int32_t (*)(void*,float*,float*,float*);
    if(!mode || (*reinterpret_cast<Mode**>(mode))[28](mode,height,slope_a,slope_b)!=1 || !mode->Terrain) return false;
    auto* terrain=mode->Terrain;
    *height=Terrain_Bilinear_Height_CE(terrain,position[0],position[1]);
    float secondary=Query_Terrain_Height_KU(terrain,position);
    auto* type=static_cast<const Ground_Type_TO*>(input);
    const auto mask_id=type->MaskId;
    void* manager=foundation::Get_Movement_Class_Manager();
    const bool clamp=(Find_I32_Value_By_Key_JL(manager,mask_id)&0x20)!=0;
    if(clamp && secondary>*height) *height=secondary;
    float direction[3]{1.0f,0.0f,0.0f};
    // Original evaluates pi * 2 / 360, then multiplies the supplied angle.
    Rotate_Vec2_By_Angle_KS_Entry(direction,((3.1415927410125732f*2.0f)/360.0f)*angle);
    float distances[2]; distances[0]=0.0f;
    auto sample=[&](float extent,bool second,float* slope) {
        float positive[4],negative[4];
        const float half=extent/2.0f;
        for(int i=0;i<3;++i) positive[i]=direction[i]*half+position[i];
        auto* finder=reimpl::original<void* (*)()>(0x1403b7cb0)();
        auto check=reimpl::original<bool (*)(void*,const float*,const float*,std::int32_t,float*)>(0x1405a4c10);
        if(!check(finder,position,positive,static_cast<std::int32_t>(mask_id),distances)) for(int i=0;i<3;++i) positive[i]=direction[i]*distances[0]+position[i];
        const float minus_half=-extent/2.0f;
        for(int i=0;i<3;++i) negative[i]=direction[i]*minus_half+position[i];
        finder=reimpl::original<void* (*)()>(0x1403b7cb0)();
        if(!check(finder,position,negative,static_cast<std::int32_t>(mask_id),distances)) {
            // Original second-axis failure overwrites the positive endpoint.
            float* endpoint=second?positive:negative;
            for(int i=0;i<3;++i) endpoint[i]=position[i]-direction[i]*distances[0];
        }
        const float positive_secondary=Query_Terrain_Height_KU(terrain,positive);
        const float negative_secondary=Query_Terrain_Height_KU(terrain,negative);
        positive[2]=Terrain_Bilinear_Height_CE(terrain,positive[0],positive[1]);
        negative[2]=Terrain_Bilinear_Height_CE(terrain,negative[0],negative[1]);
        if(clamp) { if(positive_secondary>positive[2]) positive[2]=positive_secondary; if(negative_secondary>negative[2]) negative[2]=negative_secondary; }
        float angles[4]; Direction_To_Euler_BV(angles,second?positive:negative,second?negative:positive);
        *slope=angles[1];
        if(!second) *height=static_cast<float>(foundation::Absolute(static_cast<double>(positive[2]-negative[2])))/5.0f+*height;
    };
    const float width=type->Width*type->Scale;
    if(width>0.0f) sample(width,false,slope_a);
    const float length=type->Length*type->Scale;
    if(length>0.0f) { Rotate_Vec2_By_Angle_KS_Entry(direction,((3.1415927410125732f*2.0f)/360.0f)*90.0f); sample(length,true,slope_b); }
    return true;
}
REIMPL_REPLACE(0x14042bb40,leaf::Compute_Ground_Height_And_Slopes_TO);
}

#include "game/leaf/leaf_kl/leaf_api_kl.hpp"

namespace leaf {
void* Assign_Settings_TO(void* self,const void* input) {
 engine::resources::Assign_Hardpoint_Record(*static_cast<engine::resources::Hardpoint_Record*>(self),*static_cast<const engine::resources::Hardpoint_Record*>(input));return self;
}
REIMPL_REPLACE(0x140472560,leaf::Assign_Settings_TO);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
namespace {
struct Weighted_Node_TO { Weighted_Node_TO* Next; Weighted_Node_TO* Prev; std::int32_t Key; std::uint32_t Pad; luascript::LuaVar* Value; };
struct Weighted_Bucket_TO { Weighted_Node_TO* First; Weighted_Node_TO* Last; };
struct Weighted_Hash_TO { std::uint64_t Policy; Weighted_Node_TO* Head; std::uint64_t Size; Weighted_Bucket_TO* Buckets; void* Last; void* End; std::uint64_t Mask; };
struct Weighted_Map_TO { std::uint64_t Prefix; Weighted_Hash_TO Hash; };
struct Weighted_Pair_TO { std::uint32_t Key; std::uint32_t Pad; luascript::LuaVar* Value; };
static_assert(offsetof(Weighted_Node_TO,Key)==0x10);
static_assert(offsetof(Weighted_Node_TO,Value)==0x18);
static_assert(offsetof(Weighted_Map_TO,Hash)==8);
static_assert(offsetof(Weighted_Hash_TO,Head)==8);
static_assert(offsetof(Weighted_Hash_TO,Size)==0x10);
static_assert(offsetof(Weighted_Hash_TO,Buckets)==0x18);
static_assert(offsetof(Weighted_Hash_TO,Mask)==0x30);
static_assert(offsetof(Weighted_Pair_TO,Value)==8);
}
namespace leaf {
bool Add_Weighted_Lua_Value_TO(void* self,std::uint32_t key,double payload) {
    auto matches=[&](std::uintptr_t address) { return key==static_cast<std::uint32_t>(engine::ai::Perception_Token_Slot(address)); };
    luascript::LuaVar* value=nullptr;
    std::uint64_t bits; std::memcpy(&bits,&payload,8);
    if(matches(0x140a43c68)||matches(0x140a43dec)||matches(0x140a43ec4)||matches(0x140a43f10)) {
        auto* text=static_cast<luascript::LuaString*>(engine::lua::New_String_Copy(reinterpret_cast<const void*>(bits)));
        if(text) { text->RefCount=0; text->AddRef(); value=text; }
    } else if(matches(0x140a43c60)||matches(0x140a43c6c)||matches(0x140a43ed0)||matches(0x140a43f88)) {
        auto* pointer=static_cast<luascript::LuaPointer*>(game_stl::Game_New(0x18));
        if(pointer) { engine::lua::Initialize_Pointer_Header(pointer,engine::lua::Pointer_Kind::Void_Pointer); pointer->Value=reinterpret_cast<void*>(bits); pointer->RefCount=0; pointer->RefCountClass::AddRef(); value=pointer; }
    } else {
        if(!(matches(0x140a43c64)||matches(0x140a43df0)||matches(0x140a43df4)||matches(0x140a43f14)||matches(0x140a43df8)||matches(0x140a43f1c)||matches(0x140a43f50))) return false;
        auto* number=static_cast<luascript::LuaNumber*>(game_stl::Game_New(0x18));
        if(number) { number->RefCount=0; engine::lua::Initialize_Number_Header(number); number->Value=payload; number->RefCountClass::AddRef(); value=number; }
    }
    if(!value)throw std::bad_alloc();
    struct Ref {luascript::LuaVar* Value;explicit Ref(luascript::LuaVar* p):Value(p){}~Ref(){if(Value)Value->Release();}} temporary(value);
    auto* map=&static_cast<Weighted_Map_TO*>(self)->Hash;
    const auto seed=(key^0xdeadbeefU)&0x7fffffffU;
    const auto step=static_cast<std::int32_t>((seed%0x1f31dU)*0x41a7U-(seed/0x1f31dU)*0xb14U);
    const auto hash=static_cast<std::int32_t>(static_cast<std::uint32_t>(step)+(step<0?0x7fffffffU:0));
    const auto& bucket=map->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&map->Mask];
    auto* node=bucket.Last;
    if(node!=map->Head) {
        while(static_cast<std::int32_t>(key)<node->Key) { if(node==bucket.First) { node=map->Head; break; } node=node->Prev; }
        if(node!=map->Head && node->Key<static_cast<std::int32_t>(key)) node=map->Head;
        if(!node) node=map->Head;
    }
    auto append=[](luascript::LuaTable* table,luascript::LuaVar** source) {
        auto& v=table->Value;
        if(v.Last==v.End) Insert_Reference_SV(&v,v.Last,source);
        else { *v.Last=*source; if(*source) (*source)->AddRef(); ++v.Last; }
    };
    if(node==map->Head) {
        Weighted_Pair_TO pair; pair.Key=key; pair.Value=value;
        if(value) value->AddRef();
        Ref pairReference(value);
        void* result[2];
        // Helper reads the key dword and pointer qword separately; padding is not read.
        Insert_Weighted_Lua_Value_MY(map,result,&pair);
    } else {
        auto* prior=node->Value;
        bool table_value=false;
        if(prior) for(auto* info=prior->Get_Type_Info();info;info=info->Parent) if(engine::lua::Type_Matches(info,0x140a15790)) { table_value=true; break; }
        luascript::LuaTable* table;
        if(table_value) { table=static_cast<luascript::LuaTable*>(prior); table->AddRef(); Ref tableReference(table); append(table,&value); }
        else {
            table=luascript::Alloc_Lua_Table(); if(!table)throw std::bad_alloc(); table->AddRef(); Ref tableReference(table);
            append(table,&node->Value); append(table,&value);
            if(node->Value!=table) { if(node->Value) node->Value->Release(); node->Value=table; if(table) table->AddRef(); }
        }
    }
    return true;
}
REIMPL_REPLACE(0x1405f3aa0,leaf::Add_Weighted_Lua_Value_TO);
}

#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
namespace {
struct Demo_Player_TO {
    game_stl::WString Name; std::uint8_t Gap20[0x40]; std::uint32_t Id; std::uint8_t Gap64[0xc];
    std::uint64_t First; std::uint64_t Second; std::uint8_t Gap80[0x10];
    std::uint32_t Team, Faction, Color, Index, Credits, Handicap;
    std::uint8_t Gapa8[0x18]; std::uint8_t Flags[5]; std::uint8_t Gapc5[0x113];
};
struct Demo_Event_TO { void* Vtable; std::uint64_t Unknown; Demo_Event_TO* Next; Demo_Event_TO* Prev; };
struct Demo_Recorder_TO {
    std::uint8_t Pad[0x40]; Demo_Event_TO* Head; Demo_Event_TO* Tail; std::int32_t EventCount; std::uint8_t Gap54[0xc];
    std::uint32_t* FirstIds; std::int32_t FirstCount; std::uint8_t Gap6c[0xc];
    std::uint32_t* SecondIds; std::int32_t SecondCount; std::uint8_t Gap84[0x39]; std::uint8_t Enabled; std::uint8_t Gapbe[2];
    game_stl::String Name; std::uint8_t Gape0[0x40]; std::uint32_t Frame; std::uint8_t Gap124[0x24];
    std::uint32_t Seed; std::uint8_t Gap14c[0xc]; Demo_Player_TO* Players; std::int32_t PlayerCount; std::uint32_t PlayerCapacity; std::uint8_t Flag;
};
struct Demo_Packet_TO { std::uint8_t Prefix[0x10]; std::int32_t Bits; std::uint8_t Gap14[0x94]; void* Buffer; std::uint8_t Owned; std::uint8_t Tail[7]; };
static_assert(sizeof(Demo_Player_TO)==0x1d8);
static_assert(offsetof(Demo_Player_TO,Id)==0x60);
static_assert(offsetof(Demo_Player_TO,First)==0x70);
static_assert(offsetof(Demo_Player_TO,Second)==0x78);
static_assert(offsetof(Demo_Player_TO,Team)==0x90);
static_assert(offsetof(Demo_Player_TO,Faction)==0x94);
static_assert(offsetof(Demo_Player_TO,Color)==0x98);
static_assert(offsetof(Demo_Player_TO,Index)==0x9c);
static_assert(offsetof(Demo_Player_TO,Credits)==0xa0);
static_assert(offsetof(Demo_Player_TO,Handicap)==0xa4);
static_assert(offsetof(Demo_Player_TO,Flags)==0xc0);
static_assert(offsetof(Demo_Event_TO,Next)==0x10);
static_assert(offsetof(Demo_Event_TO,Prev)==0x18);
static_assert(offsetof(Demo_Recorder_TO,Head)==0x40);
static_assert(offsetof(Demo_Recorder_TO,Tail)==0x48);
static_assert(offsetof(Demo_Recorder_TO,EventCount)==0x50);
static_assert(offsetof(Demo_Recorder_TO,FirstIds)==0x60);
static_assert(offsetof(Demo_Recorder_TO,FirstCount)==0x68);
static_assert(offsetof(Demo_Recorder_TO,SecondIds)==0x78);
static_assert(offsetof(Demo_Recorder_TO,SecondCount)==0x80);
static_assert(offsetof(Demo_Recorder_TO,Enabled)==0xbd);
static_assert(offsetof(Demo_Recorder_TO,Name)==0xc0);
static_assert(offsetof(Demo_Recorder_TO,Frame)==0x120);
static_assert(offsetof(Demo_Recorder_TO,Seed)==0x148);
static_assert(offsetof(Demo_Recorder_TO,Players)==0x158);
static_assert(offsetof(Demo_Recorder_TO,PlayerCount)==0x160);
static_assert(offsetof(Demo_Recorder_TO,Flag)==0x168);
static_assert(sizeof(Demo_Packet_TO)==0xb8);
static_assert(offsetof(Demo_Packet_TO,Bits)==0x10);
static_assert(offsetof(Demo_Packet_TO,Buffer)==0xa8);
}
namespace leaf {
void Write_Demo_Recording_TO(void* self,std::uint32_t seed,const void* filename) {
    auto* recorder=static_cast<Demo_Recorder_TO*>(self);
    recorder->Frame=*engine::modes::Manager_Field<std::uint32_t,0xe0>();
    if(!recorder->Enabled) return;
    recorder->Seed=seed;
    Create_Path_All_PB(engine::saves::Path_Text(engine::saves::Path_Kind::Recordings)->c_str());
    game_stl::String name{}; name.Capacity=15;
    if(filename) { const auto* source=static_cast<const game_stl::String*>(filename); Assign_String_TA(&name,source->c_str(),source->Size); }
    else { const std::uint64_t temp=0x6365722e706d6574ULL; std::memcpy(name.Buffer,&temp,8); name.Buffer[8]=0; name.Size=8; }
    alignas(FileClass) std::uint8_t file_storage[0x90];
    auto* file=::new(file_storage) FileClass(*reinterpret_cast<const std::string*>(&name));
    if(file->FileClass::Open(1,false)) {
        void* allocation=game_stl::Game_New(0x38);
        auto* writer=allocation?::new(allocation) ChunkWriterClass(file):nullptr;
        bool success=true;
        success&=writer->ChunkWriterClass::Begin_Chunk(0);
        success&=writer->ChunkWriterClass::Begin_Chunk(0x32);
        success&=writer->ChunkWriterClass::Begin_Micro_Chunk(100);
        success&=writer->ChunkWriterClass::Write_String(recorder->Name.c_str(),nullptr);
        success&=writer->ChunkWriterClass::End_Micro_Chunk();
        auto micro=[&](std::uint8_t id,const void* data,std::int32_t bytes) {
            success&=writer->ChunkWriterClass::Begin_Micro_Chunk(id);
            success&=writer->ChunkWriterClass::Write(data,bytes,nullptr);
            success&=writer->ChunkWriterClass::End_Micro_Chunk();
        };
        micro(0x65,&recorder->Seed,4); micro(0x74,&recorder->Flag,1); micro(0x75,&recorder->Frame,4); micro(0x76,engine::modes::Manager_Field<void,0xbc>(),0x24);
        for(std::int32_t i=0;i<recorder->PlayerCount;++i) {
            success&=writer->ChunkWriterClass::Begin_Micro_Chunk(0x66);
            success&=writer->ChunkWriterClass::Write_WString(recorder->Players[i].Name.c_str(),nullptr);
            success&=writer->ChunkWriterClass::End_Micro_Chunk();
            // Reload the player storage for each write, as the original does.
            micro(0x67,&recorder->Players[i].Id,4); micro(0x68,&recorder->Players[i].First,8); micro(0x69,&recorder->Players[i].Second,8);
            micro(0x6a,&recorder->Players[i].Flags[3],1); micro(0x6b,&recorder->Players[i].Flags[4],1);
            micro(0x6c,&recorder->Players[i].Faction,4); micro(0x6d,&recorder->Players[i].Team,4); micro(0x77,&recorder->Players[i].Color,4);
            micro(0x6e,&recorder->Players[i].Flags[0],1); micro(0x6f,&recorder->Players[i].Flags[2],1); micro(0x70,&recorder->Players[i].Credits,4);
            micro(0x71,&recorder->Players[i].Flags[1],1); micro(0x72,&recorder->Players[i].Index,4); micro(0x73,&recorder->Players[i].Handicap,4);
        }
        success&=writer->ChunkWriterClass::End_Chunk(); success&=writer->ChunkWriterClass::Begin_Chunk(0x33);
        auto* event=recorder->Head;
        while(event && success) {
            auto* next=event->Next;
            Demo_Packet_TO packet;
            Construct_Packet_KQ(&packet,0x400,nullptr);
            static_cast<PacketClass*>(static_cast<void*>(&packet))->PacketClass::Reset();
            packet.Bits=0;
            // Signature from call site 0x1402c2707: rcx event, rdx local PacketClass.
            using Pack=void (*)(void*,void*); (*reinterpret_cast<Pack**>(event))[5](event,&packet);
            const auto bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(packet.Bits)+7U)/8;
            void* buffer=packet.Buffer;
            success&=writer->ChunkWriterClass::Begin_Chunk(0x97); success&=writer->ChunkWriterClass::Write(buffer,bytes,nullptr); success&=writer->ChunkWriterClass::End_Chunk();
            if(recorder->EventCount>0) {
                if(event->Next) event->Next->Prev=event->Prev;
                if(event->Prev) event->Prev->Next=event->Next;
                if(event==recorder->Head) recorder->Head=event->Next;
                if(event==recorder->Tail) recorder->Tail=event->Prev;
                --recorder->EventCount; event->Next=nullptr; event->Prev=nullptr;
            }
            // Signature from call site 0x1402c27a8: rcx event only, slot 1 Release.
            using Release=void (*)(void*); (*reinterpret_cast<Release**>(event))[1](event);
            Destroy_Packet_LT(&packet); event=next;
        }
        writer->ChunkWriterClass::End_Chunk(); writer->ChunkWriterClass::Begin_Chunk(0x34);
        std::int32_t count=recorder->FirstCount; writer->ChunkWriterClass::Write(&count,4,nullptr);
        if(count) writer->ChunkWriterClass::Write(recorder->FirstIds,static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*4),nullptr);
        writer->ChunkWriterClass::End_Chunk(); writer->ChunkWriterClass::Begin_Chunk(0x35);
        count=recorder->SecondCount; writer->ChunkWriterClass::Write(&count,4,nullptr);
        if(count) writer->ChunkWriterClass::Write(recorder->SecondIds,static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*4),nullptr);
        writer->ChunkWriterClass::End_Chunk(); writer->ChunkWriterClass::End_Chunk();
        // ChunkWriterClass slot 0 deleting destructor, call site 0x1402c28a4, edx=1.
        if(writer) { using Delete=void* (*)(void*,std::uint32_t); (*reinterpret_cast<Delete**>(writer))[0](writer,1); }
    }
    file->FileClass::~FileClass(); game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1402c20d0,leaf::Write_Demo_Recording_TO);
}
