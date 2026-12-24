#include "game/ui/command_bar_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/audio/sfx_event_reference.hpp"
// Leaf group abw. Original names are unknown except where RTTI identifies a class.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abw/leaf_api_abw.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_abq/leaf_api_abq.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/collision/collision_common.hpp"
#include "game/io/file_class.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include <cstring>
#include <new>

namespace {
using I32 = std::int32_t;
using U8 = std::uint8_t;
using U64 = std::uint64_t;
#define FIELD_ABW(T, F, O) static_assert(offsetof(T, F) == O)

// GameObjectClass and its planetary data, from 14039e920's loads.
struct Garrison_Object_ABW {
    U8 Pad00[0x58]; I32 Owner;
    U8 Pad5c[0x343]; U8 Occupies_Slot;
};
FIELD_ABW(Garrison_Object_ABW, Owner, 0x58);
FIELD_ABW(Garrison_Object_ABW, Occupies_Slot, 0x39f);
struct Planet_Data_ABW {
    U8 Pad00[0xc8]; Garrison_Object_ABW** Space_Units; I32 Space_Count;
    U8 Padd4[0xc]; Garrison_Object_ABW** Ground_Units; I32 Ground_Count;
    U8 Padec[0x38]; I32 Ground_Owner;
    U8 Pad128[0x14]; I32 Space_Owner;
};
FIELD_ABW(Planet_Data_ABW, Space_Units, 0xc8); FIELD_ABW(Planet_Data_ABW, Space_Count, 0xd0);
FIELD_ABW(Planet_Data_ABW, Ground_Units, 0xe0); FIELD_ABW(Planet_Data_ABW, Ground_Count, 0xe8);
FIELD_ABW(Planet_Data_ABW, Ground_Owner, 0x124); FIELD_ABW(Planet_Data_ABW, Space_Owner, 0x13c);
struct Planet_Object_ABW {
    void** VTable; U8 Pad08[0xb0]; Planet_Data_ABW* Planet;
    U8 Padc0[0x1d8]; void* Type;
};
FIELD_ABW(Planet_Object_ABW, VTable, 0); FIELD_ABW(Planet_Object_ABW, Planet, 0xb8);
FIELD_ABW(Planet_Object_ABW, Type, 0x298);
// FactionClass: color-selection flag and the five tooltip textures.
struct Faction_ABW {
    U8 Pad00[0x108]; U8 Single_Special_Icon;
    U8 Pad109[0x217]; void* Special_Texture; void* Ground_Texture; void* Space_Texture;
    void* Ground_Garrison_Texture; void* Space_Garrison_Texture;
};
FIELD_ABW(Faction_ABW, Single_Special_Icon, 0x108); FIELD_ABW(Faction_ABW, Special_Texture, 0x320);
FIELD_ABW(Faction_ABW, Ground_Texture, 0x328); FIELD_ABW(Faction_ABW, Space_Texture, 0x330);
FIELD_ABW(Faction_ABW, Ground_Garrison_Texture, 0x338); FIELD_ABW(Faction_ABW, Space_Garrison_Texture, 0x340);
struct Player_Id_ABW { U8 Pad00[0x4c]; I32 Id; };
FIELD_ABW(Player_Id_ABW, Id, 0x4c);
// 1403f8620 constructs this complete 0x30-byte modifier/map result at rbp-59.
// The next local is the saved xmm10 at rsp+70, precisely 0x30 bytes later.
struct Modifier_Result_ABW {
    float Value; I32 Index; I32 Alternate_Value, Alternate_Index;
    void* Head; U64 Size; U64 Lookup; std::uint16_t Flags; U8 Pad2a[6];
};
FIELD_ABW(Modifier_Result_ABW, Value, 0); FIELD_ABW(Modifier_Result_ABW, Head, 0x10);
FIELD_ABW(Modifier_Result_ABW, Flags, 0x28); static_assert(sizeof(Modifier_Result_ABW) == 0x30);

void Dim_Color_ABW(float* color) {
    // divss by .rdata 1408007d4 (2.0); alpha is deliberately unchanged.
    color[0] /= 2.0f; color[1] /= 2.0f; color[2] /= 2.0f;
}
void Add_Grid_Icon_ABW(void* tooltip, I32 row, I32 column, float* color, void* texture) {
    game_stl::String empty;
    empty.Pointer = nullptr; empty.Size = 0; empty.Capacity = 15;
    leaf::Add_Tooltip_Grid_Image_ABQ(tooltip, &empty, row, column, color, texture);
    if (empty.Capacity >= 16) game_stl::Deallocate_Bytes(empty.Pointer, empty.Capacity + 1);
}
void Add_Spacer_ABW(void* tooltip, const wchar_t* bytes, U64 count) {
    game_stl::WString text;
    text.Pointer = nullptr; text.Size = 0; text.Capacity = 7;
    leaf::Assign_Wide_Text_TC(&text, bytes, count);
    leaf::Add_Tooltip_Line_UR(tooltip, &text, 0);
    if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity * 2 + 2);
}
I32 Default_Player_Id_ABW() {
    void* faction = leaf::First_Element_With_Flag_108((&engine::factions::Primary()));
    auto* player = leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(), faction);
    return reinterpret_cast<Player_Id_ABW*>(player)->Id;
}

// GameObjectTypeClass: parsed flag, source filename, and inherited parent.
struct Object_Type_ABW {
    U8 Pad00[0x68]; U8 Parsed; U8 Pad69[0xf7]; game_stl::String Filename;
    U8 Pad180[0x1cb0]; Object_Type_ABW* Parent;
};
FIELD_ABW(Object_Type_ABW, Parsed, 0x68); FIELD_ABW(Object_Type_ABW, Filename, 0x160);
FIELD_ABW(Object_Type_ABW, Parent, 0x1e30);
struct Filename_Node_ABW {
    Filename_Node_ABW* Next; Filename_Node_ABW* Previous; game_stl::String Name;
};
FIELD_ABW(Filename_Node_ABW, Next, 0); FIELD_ABW(Filename_Node_ABW, Name, 0x10);
struct Script_File_ABW { game_stl::String Name; U64 Timestamp; void* Type; };
FIELD_ABW(Script_File_ABW, Name, 0); FIELD_ABW(Script_File_ABW, Timestamp, 0x20);
FIELD_ABW(Script_File_ABW, Type, 0x28); static_assert(sizeof(Script_File_ABW) == 0x30);
// Database has a CRITICAL_SECTION at +0, type vector +28, source list +50,
// timestamps +68, script records +78, and changed-type vector +a0.
struct Object_Database_ABW {
    CRITICAL_SECTION Lock; DynamicVectorClass<Object_Type_ABW*> Types;
    U8 Pad40[0x10]; Filename_Node_ABW* Source_Head; U64 Source_Count;
    void* Timestamp_VTable; U64* Timestamps; U8 Pad70[8];
    game_stl::Vector<Script_File_ABW> Scripts; U8 Pad90[0x10];
    DynamicVectorClass<Object_Type_ABW*> Changed;
};
FIELD_ABW(Object_Database_ABW, Lock, 0); FIELD_ABW(Object_Database_ABW, Types, 0x28);
FIELD_ABW(Object_Database_ABW, Source_Head, 0x50); FIELD_ABW(Object_Database_ABW, Timestamps, 0x68);
FIELD_ABW(Object_Database_ABW, Scripts, 0x78); FIELD_ABW(Object_Database_ABW, Changed, 0xa0);
bool Contains_Changed_ABW(const DynamicVectorClass<Object_Type_ABW*>& changed, Object_Type_ABW* type) {
    if (changed.Vector) {
        const I32 count = changed.ActiveCount;
        for (I32 i = 0; i < count; ++i) if (changed.Vector[i] == type) return true;
    }
    return false;
}
// SpaceReinforceBlockStatus (vtable 1408ce108, slot 19): queue and completion state.
struct Reinforce_Status_ABW {
    U8 Pad00[0x50]; I32* Queue_First; I32* Queue_Last; U8 Pad60[0x14];
    I32 Completion_Frame; I32 Placed_Count;
};
FIELD_ABW(Reinforce_Status_ABW, Queue_First, 0x50); FIELD_ABW(Reinforce_Status_ABW, Queue_Last, 0x58);
FIELD_ABW(Reinforce_Status_ABW, Completion_Frame, 0x74); FIELD_ABW(Reinforce_Status_ABW, Placed_Count, 0x78);
} // namespace

namespace leaf {
void Add_Planet_Status_Icons_ABW(void* self, void* tooltip) {
    auto* object = static_cast<Planet_Object_ABW*>(self);
    Add_Spacer_ABW(tooltip, L"     ", 5); // UTF-16 five spaces, checked in image.
    // GameObjectClass slot 2, 140395ac0: rcx=this, edx=behavior kind; rax=behavior.
    using Get_Behavior = void* (*)(void*, I32);
    void* behavior = reinterpret_cast<Get_Behavior>(object->VTable[2])(self, 3);
    auto* faction = static_cast<Faction_ABW*>(Find_Object_Owner_Target(behavior, self));
    float color[4];
    Copy_Float4(color, static_cast<const float*>(Select_Field_By_Current(faction, 0)));
    const I32 special_count = *engine::config::Game_Constants_Field<I32,0xf0>();
    Modifier_Result_ABW modifiers;
    auto* result = static_cast<Modifier_Result_ABW*>(Copy_Object_Modifiers_XW(behavior, &modifiers, self));
    const float special = result->Value;
    leaf::Reset_Map_Pair_JL(&modifiers);
    bool dimmed = special == 0.0f;
    if (dimmed) Dim_Color_ABW(color);
    I32 special_column = 0;
    for (I32 i = 0; i < special_count; ++i) {
        if (faction->Special_Texture) Add_Grid_Icon_ABW(tooltip, 1, special_column++, color, faction->Special_Texture);
        if (!dimmed) {
            if (special > 0.0f && static_cast<float>(i) >= special - 1.0f) {
                Dim_Color_ABW(color); dimmed = true;
            }
            if (special < 0.0f && static_cast<float>(i) >= -(special + 1.0f)) {
                Dim_Color_ABW(color); dimmed = true;
            }
        }
        if (faction->Single_Special_Icon) break;
    }
    Add_Spacer_ABW(tooltip, L" ", 1);
    const I32 ground_capacity = static_cast<I32>(Capped_Value_92c_Or_Delegate_Entry(object->Type, self));
    const I32 ground_active = static_cast<I32>(reimpl::original<std::uint32_t(*)(void*,void*)>(0x1403f8aa0)(behavior, self));
    I32 owner = object->Planet->Ground_Owner;
    if (owner == -1) owner = Default_Player_Id_ABW();
    collision::Find_Owner_By_Index(::players::Primary_Field<void>(), owner); // result deliberately unused.
    std::memcpy(color, Select_Field_By_Current(faction, 0), sizeof(color));
    dimmed = false;
    for (I32 i = 0; i < ground_capacity; ++i) {
        if (!dimmed && i == ground_active) { Dim_Color_ABW(color); dimmed = true; }
        Add_Grid_Icon_ABW(tooltip, 2, i, color, faction->Ground_Texture);
    }
    I32 ground_count = object->Planet->Ground_Count;
    owner = ground_count == 0 ? Default_Player_Id_ABW() : object->Planet->Ground_Units[0]->Owner;
    collision::Find_Owner_By_Index(::players::Primary_Field<void>(), owner);
    if (!Has_Ground_Visibility_Or_Bit7_QL(self, -1)) ground_count = 0;
    std::memcpy(color, Select_Field_By_Current(faction, 0), sizeof(color));
    dimmed = false;
    for (I32 i = 0; i < 5; ++i) {
        if (!dimmed && i == ground_count) { Dim_Color_ABW(color); dimmed = true; }
        Add_Grid_Icon_ABW(tooltip, 2, i + 6, color, faction->Ground_Garrison_Texture);
    }
    Add_Spacer_ABW(tooltip, L" ", 1);
    const I32 space_capacity = reimpl::original<I32(*)(void*,void*)>(0x140372780)(object->Type, self);
    const I32 space_active = static_cast<I32>(reimpl::original<std::uint32_t(*)(void*,void*)>(0x1403f8b30)(behavior, self));
    owner = object->Planet->Space_Owner;
    if (owner == -1) owner = Default_Player_Id_ABW();
    collision::Find_Owner_By_Index(::players::Primary_Field<void>(), owner);
    std::memcpy(color, Select_Field_By_Current(faction, 0), sizeof(color));
    dimmed = false;
    for (I32 i = 0; i < space_capacity; ++i) {
        if (!dimmed && i == space_active) { Dim_Color_ABW(color); dimmed = true; }
        Add_Grid_Icon_ABW(tooltip, 3, i, color, faction->Space_Texture);
    }
    auto* planet = object->Planet;
    I32 space_count = planet->Space_Count;
    // The original retains Space_Owner when a nonempty list starts with null.
    if (space_count == 0) {
        owner = Default_Player_Id_ABW(); planet = object->Planet;
    } else if (planet->Space_Units[0]) owner = planet->Space_Units[0]->Owner;
    const I32 list_count = planet->Space_Count;
    auto** units = planet->Space_Units;
    for (I32 i = 0; i < list_count; ++i) {
        if (units[i] && !units[i]->Occupies_Slot) --space_count;
    }
    if (!Object_Is_Visible_Or_Special_OR(self, -1)) space_count = 0;
    collision::Find_Owner_By_Index(::players::Primary_Field<void>(), owner);
    std::memcpy(color, Select_Field_By_Current(faction, 0), sizeof(color));
    dimmed = false;
    for (I32 i = 0; i < 5; ++i) {
        if (!dimmed && i == space_count) { Dim_Color_ABW(color); dimmed = true; }
        Add_Grid_Icon_ABW(tooltip, 3, i + 6, color, faction->Space_Garrison_Texture);
    }

}
REIMPL_REPLACE(0x14039e920, leaf::Add_Planet_Status_Icons_ABW);

void Reload_Changed_Object_Types_ABW(void* self) {
    auto* database = static_cast<Object_Database_ABW*>(self);
    // IAT slots verified as EnterCriticalSection and LeaveCriticalSection.
    using Critical_Section_Fn = void (WINAPI*)(LPCRITICAL_SECTION);
    (*reimpl::at<Critical_Section_Fn>(reimpl::Import::KERNEL32_EnterCriticalSection))(&database->Lock);
    std::size_t timestamp_index = 0;
    for (auto* node = database->Source_Head->Next; node != database->Source_Head; node = node->Next) {
        char path[128];
        std::memcpy(path, ".\\Data\\XML\\\000", 12); // ".\\Data\\XML\\" + NUL.
        std::memset(path + 12, 0, 116);
        std::strcpy(path + std::strlen(path), node->Name.c_str());
        alignas(FileClass) U8 storage[sizeof(FileClass)];
        auto* file = new (storage) FileClass(path);
        if (file->FileClass::Open(0, false)) {
            const U64 timestamp = file->FileClass::Get_Date_Time();
            file->FileClass::Close();
            if (timestamp != database->Timestamps[timestamp_index]) {
                database->Timestamps[timestamp_index] = timestamp;
                Load_Game_Object_Database_ABS(self, &node->Name, 1, 0);
            }
        }
        ++timestamp_index;
        file->FileClass::~FileClass();
    }
    for (I32 i = 0; i < static_cast<I32>(database->Scripts.size()); ++i) {
        alignas(FileClass) U8 storage[sizeof(FileClass)];
        auto* file = new (storage) FileClass(database->Scripts.First[i].Name.c_str());
        if (file->FileClass::Open(0, false)) {
            const U64 timestamp = file->FileClass::Get_Date_Time();
            file->FileClass::Close();
            if (timestamp != database->Scripts.First[i].Timestamp) {
                database->Scripts.First[i].Timestamp = timestamp;
                Reload_Type_Script_AAC(database->Scripts.First[i].Type, 1);
            }
        }
        file->FileClass::~FileClass();
    }
    Call_Entries_Of_Two_Lists();
    reimpl::original<void(*)()>(0x1404c56c0)();
    foundation::Resolve_Primary_Speech_References();
    audio::Resolve_Primary_Music_References();
    foundation::Resolve_Primary_Faction_References();
    const I32 initial_count = database->Types.ActiveCount;
    for (I32 i = 0; i < initial_count; ++i) Resolve_Type_Definitions_ZF(database->Types.Vector[i]);
    bool propagated;
    do {
        propagated = false;
        for (I32 i = 0; i < database->Types.ActiveCount; ++i) {
            auto* type = database->Types.Vector[i];
            auto* parent = type->Parent;
            if (parent && (Contains_Changed_ABW(database->Changed, parent) || !parent->Parsed) && type->Parsed) {
                type->Parsed = 0; propagated = true;
            }
        }
    } while (propagated);
    for (I32 pass = 0; pass < 10; ++pass) {
        bool complete = true;
        if (database->Types.ActiveCount <= 0) break;
        for (I32 i = 0; i < database->Types.ActiveCount; ++i) {
            auto* type = database->Types.Vector[i];
            if (type->Parsed) continue;
            complete = false;
            auto& changed = database->Changed;
            if (Contains_Changed_ABW(changed, type)) continue;
            const I32 capacity = changed.VectorMax;
            if (changed.ActiveCount >= capacity) {
                I32 growth = capacity / 10;
                if (growth < 10) growth = 10;
                Resize_Pointer_Vector_BV(&changed, static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth), 0, 1);
            }
            changed.Vector[changed.ActiveCount] = type;
            ++changed.ActiveCount;
        }
        if (complete) break;
        for (auto* node = database->Source_Head->Next; node != database->Source_Head; node = node->Next) {
            for (I32 i = 0; i < database->Types.ActiveCount; ++i) {
                auto* type = database->Types.Vector[i];
                if (type && !type->Parsed && type->Filename.Size == node->Name.Size &&
                    std::memcmp(type->Filename.c_str(), node->Name.c_str(), type->Filename.Size) == 0) {
                    Load_Game_Object_Database_ABS(self, &node->Name, 0, 1);
                }
            }
        }
    }
    for (I32 i = 0; i < database->Changed.ActiveCount; ++i) {
        reimpl::original<void(*)(void*,void*)>(0x14028bb10)(engine::modes::Manager_Field<void,0x0>(), database->Changed.Vector[i]);
    }
    Release_Two_Static_Buffers();
    database->Changed.ActiveCount = 0;
    audio::Clear_Sound_References();
    foundation::Clear_Speech_References();
    audio::Clear_Music_References();
    foundation::Clear_Faction_References();
    // Rule 15: only residual rax is returned by the import tail.
    (*reimpl::at<Critical_Section_Fn>(reimpl::Import::KERNEL32_LeaveCriticalSection))(&database->Lock);
}
REIMPL_REPLACE(0x1404093c0, leaf::Reload_Changed_Object_Types_ABW);

void* Space_Reinforce_Is_Finished_ABW(void* self) {
    auto* status = static_cast<Reinforce_Status_ABW*>(self);
    auto bytes = reinterpret_cast<std::uintptr_t>(status->Queue_Last) - reinterpret_cast<std::uintptr_t>(status->Queue_First);
    if ((static_cast<std::int64_t>(bytes) >> 2) != 0) Place_Next_Reinforcement_ABQ(self);
    const bool finished = status->Completion_Frame >= 0 && status->Completion_Frame <= *engine::simulation::Synchronizer_Field<I32,0x0>();
    bytes = reinterpret_cast<std::uintptr_t>(status->Queue_Last) - reinterpret_cast<std::uintptr_t>(status->Queue_First);
    const bool empty = (bytes & ~std::uintptr_t{3}) == 0 && status->Placed_Count <= 0;
    return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),luascript::New_Bool(finished || empty));
}
REIMPL_REPLACE(0x1407236f0, leaf::Space_Reinforce_Is_Finished_ABW);

void Toggle_Selected_Object_Shadow_ABW(void* self) {
    // ASSIGNMENT ruling / rule 15: both tails are void; the null path returns
    // only the tested rax. Callback pointer is stored at 140a1b560.
    if (*engine::ui::Command_Bar_At<I32,0x140b2a07c>() == 2) {
        const auto selected = leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(self), 0);
        if (selected) Activate_Object_Toggle_YO(engine::ui::Command_Bar_At<void,0x140b27f60>(), reinterpret_cast<void*>(selected));
    } else {
        Toggle_Shadow_Blob_YB(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0);
    }
}
REIMPL_REPLACE(0x140346a80, leaf::Toggle_Selected_Object_Shadow_ABW);
extern "C" void* Owned_Named_Method_140346a80() noexcept {return reinterpret_cast<void*>(&leaf::Toggle_Selected_Object_Shadow_ABW);}
} // namespace leaf
