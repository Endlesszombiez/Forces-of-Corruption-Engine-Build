#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/core/debug.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// GameObjectClass fields read by the fleet and planet routines, from their disassembly.
struct Object_AAM {
    void** VTable;
    std::uint8_t Pad08[0x30];
    std::uint8_t Signal[0x18];
    std::uint32_t Id;
    std::uint8_t Pad54[4];
    std::int32_t Owner;
    std::uint8_t Pad5c[0x5c];
    void* Planet;
    std::uint8_t Padc0[0x1d8];
    void* Type;
    std::uint8_t Pad2a0[0x18];
    void* Registry;
    std::uint8_t Pad2c0[0x73];
    std::uint8_t MovementBehavior;
    std::uint8_t Pad334[2];
    std::uint8_t FleetBehavior;
    std::uint8_t Pad337[0x69];
    std::uint8_t Flags;
};
static_assert(offsetof(Object_AAM, VTable) == 0);
static_assert(offsetof(Object_AAM, Signal) == 0x38);
static_assert(offsetof(Object_AAM, Id) == 0x50);
static_assert(offsetof(Object_AAM, Owner) == 0x58);
static_assert(offsetof(Object_AAM, Planet) == 0xb8);
static_assert(offsetof(Object_AAM, Type) == 0x298);
static_assert(offsetof(Object_AAM, Registry) == 0x2b8);
static_assert(offsetof(Object_AAM, MovementBehavior) == 0x333);
static_assert(offsetof(Object_AAM, FleetBehavior) == 0x336);
static_assert(offsetof(Object_AAM, Flags) == 0x3a0);
struct Player_AAM {
    std::uint8_t Pad00[0x3c0];
    std::uint8_t IsAI;
};
static_assert(offsetof(Player_AAM, IsAI) == 0x3c0);
struct Planet_Fleets_AAM {
    std::uint8_t Pad00[0xc8];
    Object_AAM** Fleets;
    std::int32_t FleetCount;
};
static_assert(offsetof(Planet_Fleets_AAM, Fleets) == 0xc8);
static_assert(offsetof(Planet_Fleets_AAM, FleetCount) == 0xd0);
void* Player_By_Index_AAM(std::int32_t index) {
    return collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index);
}
}

namespace leaf {
void* Resolve_Fleet_Planet_AAM(void* registry, std::uint32_t id) {
    if (!registry) return nullptr;
    auto* planet = static_cast<Object_AAM*>(collision::Find_Object_By_Id(registry, id));
    if (!planet || !planet->Planet || !planet->Type || (planet->Flags & 2)) return nullptr;
    return planet;
}

bool Can_Follow_Fleet_Route_AAM(void* self, const Fleet_Route_AAM& route) {
    if (!self || !route.Origin || !route.Next || !route.Destination) return false;
    const auto* object = static_cast<Object_AAM*>(self);
    const auto* fleet = static_cast<GameObjectClass*>(self);
    // A queued order can outlive a merge, a departure or a change of orbit.
    return !(object->Flags & 2) && object->MovementBehavior != 0xff && object->FleetBehavior != 0xff &&
           fleet->LocomotorData && fleet->FleetData && fleet->Unknown2B0 == route.Origin;
}

// Validate every stop before the event pays tolls or the fleet leaves orbit.
// The movement code consumes the first leg even when the destination is farther away.
Fleet_Route_AAM Resolve_Fleet_Route_AAM(void* registry, const game_stl::Vector<std::uint32_t>& path) {
    if (!registry || !path.First || !path.Last || !path.End ||
        path.Last <= path.First || path.Last > path.End || path.size() < 2) return {};
    Fleet_Route_AAM route{};
    for (auto* stop = path.First; stop != path.Last; ++stop) {
        auto* planet = Resolve_Fleet_Planet_AAM(registry, *stop);
        if (!planet) return {};
        if (stop == path.First) route.Origin = planet;
        if (stop == path.First + 1) route.Next = planet;
        route.Destination = planet;
    }
    return route;
}

// Original name unknown. Virtual signatures from call sites 0x14039f3d5,
// 0x14039f410: RCX receiver, EDX behavior index; RAX pointer result.
bool Send_Fleet_Along_Path_AAM(void* self, void* ids) {
    if (!self || !ids) return false;
    auto* object = static_cast<Object_AAM*>(self);
    auto* path = static_cast<game_stl::Vector<std::uint32_t>*>(ids);
    if(engine::development::Background()&&engine::development::Environment("EAW_FORK_MOVE_FLEET")=="1"){std::fprintf(stderr,"Fork fleet path gates: id=%u movement=%u fleet=%u\n",object->Id,unsigned(object->MovementBehavior),unsigned(object->FleetBehavior));std::fflush(stderr);}
    const auto route = Resolve_Fleet_Route_AAM(object->Registry, *path);
    if (!Can_Follow_Fleet_Route_AAM(self, route)) return false;
    using Get_Behavior = void* (*)(void*, std::uint32_t);
    void* movement = reinterpret_cast<Get_Behavior>(object->VTable[2])(self, 1);
    if (!movement) return false;
    void* fleet = reinterpret_cast<Get_Behavior>(object->VTable[2])(self, 4);
    if (!fleet) return false;
    if (static_cast<std::uint8_t>(Start_Fleet_Journey_AAL(fleet, self, route.Destination)) != 1) {
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(), &object->Signal, 11, 0);
        return false;
    }
    void* player = Current_Pointer(::players::Primary_Field<void>());
    if (player) {
        bool audible = Player_By_Index_AAM(object->Owner) == player;
        if (!audible) {
            // signature from call site 0x14039f462: RCX fleet, RDX player;
            // R8 is vtable-address scratch, AL is compared with 1.
            using Can_Hear = std::uint8_t (*)(void*, void*);
            audible = (*reinterpret_cast<Can_Hear**>(fleet))[20](fleet, player) == 1;
            if (!audible) audible = static_cast<Player_AAM*>(player)->IsAI == 1;
        }
        if (audible) {
            game_stl::String name;
            name.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
            name.Size = 0x19;
            name.Capacity = 0x1f;
            // RIP targets at 0x14039f484/4b0/4c0 resolve to this 26-byte text.
            std::memcpy(name.Pointer, "Galactic_Fleet_Hyperspace\000", 0x1a);
            Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &name, 0.0f, 0, 0);
            game_stl::Tidy(&name);
        }
    }
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(), &object->Signal, 9, 0);
    return Set_Path_And_Endpoint_Position_TO(movement, path, self);
}
REIMPL_REPLACE(0x14039f380, leaf::Send_Fleet_Along_Path_AAM);

// Original name unknown. Chooses the fallback destination in the original order.
void Evacuate_Owner_Fleets_AAM(void* registry, void* planet, std::int32_t owner) {
    if (!registry || !planet) return;
    auto* object = static_cast<Object_AAM*>(planet);
    if (!object->Planet) return;
    void* destination = Find_Nearest_Eligible_Owner_Object_CV(registry, planet, owner, planet);
    if (!destination) destination = Find_Nearest_Eligible_Alternate_Object_CV(registry, planet, owner, planet);
    if (!destination) destination = Find_Nearest_Eligible_Any_Owner_Object_CV(registry, planet, planet);
    if (!destination) destination = Find_Nearest_Eligible_Object_CV(registry, planet, planet);
    if (!destination) destination = planet;
    // Set_Path_And_Endpoint_Position_TO copies the two IDs before returning.
    std::uint32_t stops[] = {object->Id, static_cast<Object_AAM*>(destination)->Id};
    game_stl::Vector<std::uint32_t> path{stops, stops + 2, stops + 2};
    auto* fleets = static_cast<Planet_Fleets_AAM*>(object->Planet);
    for (std::int64_t i = static_cast<std::int32_t>(static_cast<std::uint32_t>(fleets->FleetCount) - 1); i >= 0; --i) {
        if (!fleets->Fleets || i >= fleets->FleetCount) continue;
        auto* fleet = fleets->Fleets[i];
        if (fleet && fleet->Owner == owner && !(fleet->Flags & 2)) {
            Send_Fleet_Along_Path_AAM(fleet, &path);
            Dispatch_Optional_Signal_UB(statics::Signal_Generator(), &fleet->Signal, 27, 0);
        }
    }
}
REIMPL_REPLACE(0x1402ba6c0, leaf::Evacuate_Owner_Fleets_AAM);
}
namespace {
// PlanetaryDataPackClass fields accessed by 0x1403faa10.
struct Planet_Data_AAM {
    std::uint8_t Pad00[0xc8];
    Object_AAM** Fleets;
    std::int32_t FleetCount;
    std::uint8_t Padd4[0xc];
    Object_AAM** Companies;
    std::int32_t CompanyCount;
    std::uint8_t Padec[0x38];
    std::int32_t GroundOwner;
    std::uint8_t Pad128[0x14];
    std::int32_t SpaceOwner;
    std::uint8_t Pad140[8];
    std::int32_t SpaceLevel;
};
static_assert(offsetof(Planet_Data_AAM, Fleets) == 0xc8);
static_assert(offsetof(Planet_Data_AAM, FleetCount) == 0xd0);
static_assert(offsetof(Planet_Data_AAM, Companies) == 0xe0);
static_assert(offsetof(Planet_Data_AAM, CompanyCount) == 0xe8);
static_assert(offsetof(Planet_Data_AAM, GroundOwner) == 0x124);
static_assert(offsetof(Planet_Data_AAM, SpaceOwner) == 0x13c);
static_assert(offsetof(Planet_Data_AAM, SpaceLevel) == 0x148);
struct Player_Record_AAM {
    std::uint8_t Pad00[0x4c];
    std::int32_t Id;
    std::uint8_t Pad50[0x18];
    game_stl::String* Faction;
};
static_assert(offsetof(Player_Record_AAM, Id) == 0x4c);
static_assert(offsetof(Player_Record_AAM, Faction) == 0x68);
struct Object_Type_AAM {
    std::uint8_t Pad00[0xf8];
    game_stl::String Name;
};
static_assert(offsetof(Object_Type_AAM, Name) == 0xf8);
struct Planet_Behavior_AAM {
    std::uint8_t Pad00[0x28];
    Object_AAM* Object;
};
static_assert(offsetof(Planet_Behavior_AAM, Object) == 0x28);
struct Game_State_AAM {
    std::uint8_t Pad00[0xa0];
    std::uint8_t Story;
};
static_assert(offsetof(Game_State_AAM, Story) == 0xa0);
void* Get_Behavior_AAM(Object_AAM* object, std::uint32_t kind) {
    // signature from call sites 0x1403faaec/0x1403fabe1/0x1403fac7c:
    // RCX object, EDX selector; RAX is the behavior pointer.
    return reinterpret_cast<void* (*)(void*, std::uint32_t)>(object->VTable[2])(object, kind);
}
}
namespace leaf {
// Original name unknown. Removes only assets owned by the selected player.
void Obliterate_Player_Planet_Assets_AAM(void* self, void* planet, void* player) {
    auto* object = static_cast<Object_AAM*>(planet);
    auto* selected = static_cast<Player_Record_AAM*>(player);
    auto* owner_object = static_cast<Planet_Behavior_AAM*>(self)->Object;
    auto* owner_data = static_cast<Planet_Data_AAM*>(owner_object->Planet);
    std::int32_t player_id = selected->Id;
    auto print = [&](const char* assets) {
        Debug_Printf("Removing %s at %s for player %d\n", assets,
                     static_cast<Object_Type_AAM*>(object->Type)->Name.c_str(), selected->Id);
    };
    if (static_cast<Planet_Data_AAM*>(object->Planet)->SpaceOwner == player_id) {
        print("orbital structures");
        Process_Pending_Objects_BU(object->Planet, object);
        auto* data = static_cast<Planet_Data_AAM*>(object->Planet);
        if (data->SpaceLevel > 0) {
            auto* game = *engine::modes::Manager_Field<Game_State_AAM*,0x38>();
            Post_Story_Value_UP(&game->Story, object, 1);
        }
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(), &object->Signal, 38, 0);
        reimpl::original<bool (*)(void*, void*)>(0x1404bda40)(data, nullptr);
        if (void* production = Get_Behavior_AAM(object, 6)) Reevaluate_Space_Production_UU(production, object, 0);
        data->SpaceOwner = -1;
        player_id = selected->Id;
    }
    if (static_cast<Planet_Data_AAM*>(object->Planet)->GroundOwner == player_id) {
        print("ground structures");
        Trim_Contained_Units_To_Level_AAK(owner_data, 0, object, -1);
    }
    if (owner_data->FleetCount > 0) {
        for (std::int64_t i = owner_data->FleetCount - 1; i >= 0; --i) {
            Object_AAM* fleet = owner_data->Fleets[i];
            if (fleet && Player_By_Index_AAM(fleet->Owner) == player) {
                print("fleet");
                Remove_Contained_Heroes_AAA(Get_Behavior_AAM(fleet, 4), fleet);
                Destroy_Object_ZI(fleet, 1);
            }
        }
    }
    if (owner_data->CompanyCount > 0) {
        for (std::int64_t i = owner_data->CompanyCount - 1; i >= 0; --i) {
            Object_AAM* company = owner_data->Companies[i];
            if (Player_By_Index_AAM(company->Owner) == player) {
                print("company");
                Destroy_Child_Objects_CA(reinterpret_cast<std::uintptr_t>(Get_Behavior_AAM(company, 5)), company, nullptr);
                Destroy_Object_ZI(company, 1);
            }
        }
    }
}
REIMPL_REPLACE(0x1403faa10, leaf::Obliterate_Player_Planet_Assets_AAM);
}
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
namespace {
struct Battle_Entry_AAM {
    void* Object;
    std::uint8_t Pad08[0x130];
    void* Control;
    std::uint8_t Pad140[0x40];
    std::uint8_t Selected;
    std::uint8_t Pad181[7];
};
static_assert(offsetof(Battle_Entry_AAM, Object) == 0);
static_assert(offsetof(Battle_Entry_AAM, Control) == 0x138);
static_assert(offsetof(Battle_Entry_AAM, Selected) == 0x180);
static_assert(sizeof(Battle_Entry_AAM) == 0x188);
struct Battle_UI_AAM {
    std::uint8_t Pad00[0xde0];
    Battle_Entry_AAM* Entries;
    std::int32_t Count;
    std::uint8_t Paddec[0x210];
    float Height;
    std::uint8_t Pad1000[0x1150];
    void* SelectedObject;
    std::uint8_t Pad2158[0x7b0];
    void* Record;
    std::uint8_t Pad2910[0x124];
    std::uint8_t Selecting;
    std::uint8_t Pad2a35[0xd3];
    std::uint8_t CorruptionOpen;
    std::uint8_t Pad2b09[3];
    std::uint32_t CorruptionValue;
    std::uint32_t CorruptionId;
    std::uint8_t Pad2b14[4];
    std::uint64_t CorruptionObject;
    std::uint8_t Pad2b20[0x38];
    std::uint8_t CorruptionDetails;
};
static_assert(offsetof(Battle_UI_AAM, Entries) == 0xde0);
static_assert(offsetof(Battle_UI_AAM, Count) == 0xde8);
static_assert(offsetof(Battle_UI_AAM, Height) == 0xffc);
static_assert(offsetof(Battle_UI_AAM, SelectedObject) == 0x2150);
static_assert(offsetof(Battle_UI_AAM, Record) == 0x2908);
static_assert(offsetof(Battle_UI_AAM, Selecting) == 0x2a34);
static_assert(offsetof(Battle_UI_AAM, CorruptionOpen) == 0x2b08);
static_assert(offsetof(Battle_UI_AAM, CorruptionValue) == 0x2b0c);
static_assert(offsetof(Battle_UI_AAM, CorruptionId) == 0x2b10);
static_assert(offsetof(Battle_UI_AAM, CorruptionObject) == 0x2b18);
static_assert(offsetof(Battle_UI_AAM, CorruptionDetails) == 0x2b58);
struct UI_Control_AAM {
    void** VTable;
    std::uint8_t Pad08[0xa4];
    std::uint32_t StateAC;
    std::uint8_t Padb0[4];
    std::uint32_t StateB4;
    std::uint8_t Padb8[8];
    std::uint8_t Flags;
};
static_assert(offsetof(UI_Control_AAM, VTable) == 0);
static_assert(offsetof(UI_Control_AAM, StateAC) == 0xac);
static_assert(offsetof(UI_Control_AAM, StateB4) == 0xb4);
static_assert(offsetof(UI_Control_AAM, Flags) == 0xc0);
struct GUI_Pack_AAM {
    std::uint8_t Pad00[0x20];
    float X;
    float Y;
    float Z;
};
static_assert(offsetof(GUI_Pack_AAM, X) == 0x20);
static_assert(offsetof(GUI_Pack_AAM, Y) == 0x24);
static_assert(offsetof(GUI_Pack_AAM, Z) == 0x28);
struct GUI_Object_AAM {
    std::uint8_t Pad00[0x1b0];
    GUI_Pack_AAM* GUI;
};
static_assert(offsetof(GUI_Object_AAM, GUI) == 0x1b0);
void* Control_At_AAM(std::int32_t index) {
    return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));
}
// signature from call sites in 0x1403ca480: RCX control, EDX or DL flag;
// vtable in R8 is scratch, no return register is consumed.
void Control_Flag_AAM(void* control, std::uint32_t slot, std::uint32_t value) {
    (*reinterpret_cast<void (***)(void*, std::uint32_t)>(control))[slot](control, value);
}
void Set_Battle_Button_AAM(void* control, const char* key, bool hide) {
    game_stl::WString text;
    text.Pointer = nullptr;
    text.Size = 0;
    text.Capacity = 7;
    leaf::Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(), key, &text);
    // signature from call sites 0x1403ca723/7cf/90d: RCX control,
    // RDX text, R8B true, R9D zero; no result consumed.
    using Set_Text = void (*)(void*, void*, std::uint8_t, std::uint32_t);
    (*reinterpret_cast<Set_Text**>(control))[41](control, &text, 1, 0);
    using Set_Name = void (*)(void*, void*);
    Set_Name setter = (*reinterpret_cast<Set_Name**>(control))[23];
    auto* name = const_cast<char*>(statics::String_Element_Or_Null<0xa8>(static_cast<const std::uint8_t*>(control), 0));
    // signature from call sites 0x1403ca73c/7e9/927: RCX control,
    // RDX returned string pointer; no result consumed. Vtable is saved before getter.
    setter(control, name);
    if (hide) Control_Flag_AAM(control, 15, 0);
    game_stl::Tidy(&text);
}
}
namespace leaf {
// Original name unknown. The selection flag is a byte, not a normalized bool.
void Select_Battle_Object_AAM(void* self, void* object, std::uint8_t selected) {
    auto* ui = static_cast<Battle_UI_AAM*>(self);
    if (object != ui->SelectedObject) {
        if (ui->Selecting == 1) Select_Campaign_Object_AAL(self);
        Select_Campaign_Object_AAL(self);
    }
    game::Set_Object_GUI_State(static_cast<GameObjectClass*>(object), selected ? 4 : 0);
    if (selected) {
        if (auto* gui = static_cast<GUI_Object_AAM*>(object)->GUI) {
            gui->X = 6.0f;
            gui->Y = 0.0f;
            gui->Z = 0.0f;
        }
    }
    for (std::int32_t i = 0; i < ui->Count; ++i) {
        if (ui->Entries[i].Object == object) {
            auto* control = static_cast<UI_Control_AAM*>(ui->Entries[i].Control);
            if (selected == 1) {
                // signature from call site 0x1403ca551: RCX control, EDX/R8D 1,
                // XMM3 0.5 (RIP constant 0x1408007c0), fifth dword 3.
                using Select = void (*)(void*, std::uint32_t, std::uint32_t, float, std::uint32_t);
                reinterpret_cast<Select>(control->VTable[36])(control, 1, 1, 0.5f, 3);
            } else {
                control->Flags &= 0xef;
                control->StateB4 = 0;
                control->StateAC = 0;
            }
        }
    }
    float position[3] = {0.0f, ui->Height / 2.0f, 0.0f}; // 0x1408007d4 = 2.0f.
    std::uint8_t pending = 0;
    if (*engine::tutorial::Field<std::uint8_t>(0x72) && object) {
        void* registry = static_cast<Object_AAM*>(object)->Registry;
        if (reimpl::original<bool (*)(void*, void*)>(0x1402b0470)(registry, object)) {
            pending = static_cast<std::uint8_t>(Has_Pending_Contained_Object_OH(registry));
            pending |= static_cast<std::uint8_t>(Has_Object_Theater_Entry_CM(engine::tutorial::Field<void>(0x0), object, 0));
        } else if (reimpl::original<bool (*)(void*, void*)>(0x1402b0310)(registry, object)) {
            pending = static_cast<std::uint8_t>(Has_Object_Theater_Entry_CM(engine::tutorial::Field<void>(0x0), object, 1));
        }
    }
    const bool alternate = *engine::config::Game_Constants_Field<std::uint8_t,0x2f0>() == 1 ||
        *engine::tutorial::Field<std::uint8_t>(0x1f5) || pending ||
        static_cast<Player_AAM*>(Current_Pointer(::players::Primary_Field<void>()))->IsAI ||
        reimpl::original<bool (*)(void*, void*)>(0x1404472a0)(engine::tutorial::Field<void>(0x0), object);
    const std::int32_t panel = alternate ? 0x2ae : 0x233;
    if (void* control = Control_At_AAM(panel)) {
        if (leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(control))) {
            Control_Flag_AAM(control, 16, 0);
            Control_Flag_AAM(control, 15, 0);
            float scale[3] = {1.0f, 1.0f, 1.0f};
            // signature from call sites 0x1403ca6b9/8a3: RCX control,
            // RDX position record, R8 scale record; no result consumed.
            using Set_Transform = void (*)(void*, const float*, const float*);
            (*reinterpret_cast<Set_Transform**>(control))[25](control, position, scale);
            Restart_Slot_Animation_RU(panel, 0, 0, 0);
        }
    }
    if (void* control = Control_At_AAM(alternate ? 0x2b0 : 0x235)) Set_Battle_Button_AAM(control, "TEXT_BUTTON_BEGIN", false);
    if (!alternate) {
        if (void* control = Control_At_AAM(0x236)) Set_Battle_Button_AAM(control, "TEXT_BUTTON_RESOLVE_BATTLE", true);
        Refresh_Battle_Panels_WQ(self);
    }
    const std::int32_t count = ui->Count;
    Battle_Entry_AAM* entries = ui->Entries;
    for (std::int32_t i = 0; i < count; ++i) {
        if (entries[i].Object == object) {
            ui->Entries[i].Selected = selected;
            break;
        }
    }
    if (ui->Record) Clear_Record_UI_VU(self);
    if (ui->CorruptionOpen) {
        if (void* control = Control_At_AAM(0x355)) {
            Control_Flag_AAM(control, 15, 1);
            Control_Flag_AAM(control, 16, 1);
            ui->CorruptionValue = 0;
            ui->CorruptionObject = 0;
            ui->CorruptionId = 0x3fffff;
            ui->CorruptionOpen = 0;
            for (std::int32_t i = 0x35b; i <= 0x364; ++i) {
                if (void* item = Control_At_AAM(i)) {
                    Set_Pointer_Slot_RX(item, nullptr, 0);
                    Set_Pointer_Slot_RX(item, reinterpret_cast<void*>(~std::uintptr_t{0}), 1);
                }
            }
        }
    }
    if (ui->CorruptionDetails) Close_Corruption_Dialog_VV(self);
    leaf::Reset_Command_Counter_AA(self, 0, 0);
}
REIMPL_REPLACE(0x1403ca480, leaf::Select_Battle_Object_AAM);
}
namespace {
// Campaign coordinator fields read by 0x14028d7f0 and 0x140291330.
struct Campaign_AAM {
    std::uint8_t Pad00[0x18];
    std::int32_t Mode;
    std::uint8_t Pad1c[0x1c];
    void* Active;
    std::uint8_t Pad40[0x190];
    void* BattleObject;
    std::uint8_t Ground;
    std::uint8_t Pad1d9[3];
    std::uint32_t StartTime;
    std::uint8_t Pad1e0[2];
    std::uint8_t Deferred;
};
static_assert(offsetof(Campaign_AAM, Mode) == 0x18);
static_assert(offsetof(Campaign_AAM, Active) == 0x38);
static_assert(offsetof(Campaign_AAM, BattleObject) == 0x1d0);
static_assert(offsetof(Campaign_AAM, Ground) == 0x1d8);
static_assert(offsetof(Campaign_AAM, StartTime) == 0x1dc);
static_assert(offsetof(Campaign_AAM, Deferred) == 0x1e2);
struct Active_Mode_AAM {
    void** VTable;
    std::uint8_t Pad08[0x10];
    void* Registry;
};
static_assert(offsetof(Active_Mode_AAM, VTable) == 0);
static_assert(offsetof(Active_Mode_AAM, Registry) == 0x18);
struct Pending_Registry_AAM {
    std::uint8_t Pad00[0x478];
    std::int32_t SpaceCount;
    std::uint8_t Pad47c[0x14];
    std::int32_t GroundCount;
};
static_assert(offsetof(Pending_Registry_AAM, SpaceCount) == 0x478);
static_assert(offsetof(Pending_Registry_AAM, GroundCount) == 0x490);
struct Battle_Sounds_AAM {
    std::uint8_t Pad00[0x1f60];
    void* GroundSFX;
    std::uint8_t Pad1f68[8];
    void* SpaceSFX;
    std::uint8_t Pad1f78[0x28];
    void* GroundSpeech;
    std::uint8_t Pad1fa8[0x20];
    void* SpaceSpeech;
};
static_assert(offsetof(Battle_Sounds_AAM, GroundSFX) == 0x1f60);
static_assert(offsetof(Battle_Sounds_AAM, SpaceSFX) == 0x1f70);
static_assert(offsetof(Battle_Sounds_AAM, GroundSpeech) == 0x1fa0);
static_assert(offsetof(Battle_Sounds_AAM, SpaceSpeech) == 0x1fc8);
}
namespace leaf {
void Announce_Battle_Selection_AAM(void* self) {
    auto* campaign = static_cast<Campaign_AAM*>(self);
    Select_Battle_Object_AAM(engine::ui::Command_Bar_At<void,0x140b27f60>(), campaign->BattleObject, 1);
    void* current = Current_Pointer(::players::Primary_Field<void>());
    auto* sounds = reinterpret_cast<Battle_Sounds_AAM*>(static_cast<Player_Record_AAM*>(current)->Faction);
    if (!sounds) return;
    void* sfx = campaign->Ground == 1 ? sounds->GroundSFX : sounds->SpaceSFX;
    void* speech = campaign->Ground == 1 ? sounds->GroundSpeech : sounds->SpaceSpeech;
    if (sfx) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), sfx, 0.0f, 0, 0);
    if (speech) Queue_Playback_TX(audio::Music_Field<void,0x0>(), speech, 5, 0, 0);
}
REIMPL_REPLACE(0x140291330, leaf::Announce_Battle_Selection_AAM);
void Begin_Pending_Battle_AAM(void* self, std::uint32_t id, std::uint8_t ground) {
    auto* campaign = static_cast<Campaign_AAM*>(self);
    if (!campaign->Active || *engine::config::Game_Constants_Field<std::uint8_t,0x118a1>() != 1) return;
    auto* registry = static_cast<Pending_Registry_AAM*>(static_cast<Active_Mode_AAM*>(campaign->Active)->Registry);
    if (!registry) return;
    if (id == 0x3fffff) {
        void* record;
        if (registry->SpaceCount >= 1) record = Get_Item_470_If_Count_Positive_Entry(registry);
        else {
            if (registry->GroundCount < 1) return;
            record = Get_Head_If_Count_Entry(registry);
            if (!record) return;
            ground = 1;
        }
        if (!record) return;
        id = *static_cast<std::uint32_t*>(record);
        if (id == 0x3fffff) return;
    }
    void* object = collision::Find_Object_By_Id(registry, id);
    if (!object) return;
    void* active = campaign->Active;
    // signature from call site 0x14028d8a5: RCX active mode, RDX object,
    // R8D zero-extended selection byte, R9D zero; no return consumed.
    using Select = void (*)(void*, void*, std::uint32_t, std::uint32_t);
    (*reinterpret_cast<Select**>(active))[78](active, object, ground, 0);
    campaign->BattleObject = object;
    campaign->Ground = ground;
    campaign->StartTime = engine::timing::Clock_Ticks() - engine::timing::Clock_Origin();
    const auto mode = static_cast<std::uint32_t>(campaign->Mode);
    const auto count = static_cast<std::int32_t>(static_cast<std::int64_t>(*audio::Speech_Field<std::uintptr_t,0x68>() - *audio::Speech_Field<std::uintptr_t,0x60>()) >> 3);
    if ((((mode - 1) & ~std::uint32_t{3}) != 0 || mode == 3) && count != 0) {
        campaign->Deferred = 1;
        return;
    }
    campaign->Deferred = 0;
    Announce_Battle_Selection_AAM(self);
}
REIMPL_REPLACE(0x14028d7f0, leaf::Begin_Pending_Battle_AAM);
}