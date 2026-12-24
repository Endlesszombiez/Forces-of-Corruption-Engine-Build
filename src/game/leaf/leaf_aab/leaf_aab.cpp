#include "game/application/tactical_controls.hpp"
#include "game/application/content_title.hpp"
#include "game/ui/object_diagnostics.hpp"
#include "game/leaf/leaf_xa/empty_routine.hpp"
#include "game/production/construction_record.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/control_source_query.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/ui/menu_background.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/modes/movement_system.hpp"
#include "game/render/scene_root.hpp"
#include "game/ui/diagnostic_overlays.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/notifications.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/render/weather_system.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/render/weather.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/render/lens_flare_database.hpp"
#include "game/render/light_database.hpp"
#include "game/leaf/leaf_aw/leaf_api_aw.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/render/lightning.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/render/trade_routes.hpp"
#include "game/ui/hero_models.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/render/scene2d.hpp"
#include "game/ui/component_lifetime.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/xml/document.hpp"
#include "game/audio/animation_database.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/leaf/leaf_it/leaf_api_it.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/text/text_crawl.hpp"
#include "game/ui/tooltip.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/render/startup_targets.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_eq/debug_access.hpp"
#include "game/application/debug_window_manager.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ai/data_manager.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/random_state.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/modes/manager.hpp"
#include "game/application/development_session.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/type_asset_storage.hpp"
#include <cstdio>
#include "game/signals/runtime.hpp"
#include "game/events/queue.hpp"
#include "game/console/storage.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/input/cursor_database.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/mode_fonts.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/text/embedded_fonts.hpp"
#include "game/text/font_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/graphics_profiles.hpp"
#include "game/render/terrain_track_definitions.hpp"
#include "game/localization/database.hpp"
#include "game/io/archive_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"

namespace leaf_fo { void Clear_Global_Profile_Tree_Entry(); }

namespace {
// Original names unknown. Fields follow the vector accesses at 140425f9f/140425fa3.
struct Formation_Vector_AAB {
    std::uint8_t Unknown[8];
    void** First;
    void** Last;
};
static_assert(offsetof(Formation_Vector_AAB, First) == 8);
static_assert(offsetof(Formation_Vector_AAB, Last) == 0x10);
// Command owner: pointer vector at +10/+18; command arguments at +28/+30.
struct Command_Owner_AAB {
    std::uint8_t Unknown[0x10];
    void** First;
    void** Last;
};
static_assert(offsetof(Command_Owner_AAB, First) == 0x10);
static_assert(offsetof(Command_Owner_AAB, Last) == 0x18);
struct Command_AAB {
    std::uint8_t Unknown[0x28];
    void* Argument1;
    void* Argument2;
};
static_assert(offsetof(Command_AAB, Argument1) == 0x28);
static_assert(offsetof(Command_AAB, Argument2) == 0x30);
// AI player owner and player name link, from 1402886f9 and 14028873b.
struct AI_Owner_AAB {
    std::uint8_t Unknown[0x360];
    void* Player;
};
static_assert(offsetof(AI_Owner_AAB, Player) == 0x360);
struct AI_Player_AAB {
    std::uint8_t Unknown[0x30];
    const game_stl::String* Name;
};
static_assert(offsetof(AI_Player_AAB, Name) == 0x30);
}

namespace leaf {
void Clear_Formation_Vector_AAB(void* self) {
 engine::modes::Clear_Movement_System(self);
}
REIMPL_REPLACE(0x140425f90, leaf::Clear_Formation_Vector_AAB);

void Queue_Formation_Command_Members_AAB(void* self, void* command) {
    Queue_Formation_Command_ZJ(self, command);
    auto* owner = static_cast<Command_Owner_AAB*>(self);
    auto* args = static_cast<Command_AAB*>(command);
    if (static_cast<std::uint32_t>(owner->Last - owner->First) == 0) return;
    std::uint32_t index = 0;
    do {
        if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(owner->Last - owner->First)) {
            void* member = owner->First[index];
            if (member) {
                // signature from call site 14041cfcf: rcx member, edx interface id;
                // GameObjectClass Get_Interface uses only rcx and edx (shared root ABI).
                using Query = void* (*)(void*, std::uint32_t);
                void* component = (*static_cast<Query**>(member))[2](member, 9);
                if (component) {
                    // signature from call site 14041cfed: rcx, rdx, r8 pointer arguments,
                    // r9b=1 and byte stack argument=0.
                    using Issue = void (*)(void*, void*, void*, std::uint8_t, std::uint8_t);
                    (*static_cast<Issue**>(component))[26](component, args->Argument1, args->Argument2, 1, 0);
                }
            }
        }
        ++index;
    } while (index < static_cast<std::uint32_t>(owner->Last - owner->First));
}
REIMPL_REPLACE(0x14041cf70, leaf::Queue_Formation_Command_Members_AAB);

void Set_AI_Player_Name_AAB(void* self, const void* name) {
    auto* owner = static_cast<AI_Owner_AAB*>(self);
    auto* text = static_cast<const game_stl::String*>(name);
    using Compare = int (*)(const char*, const char*);
    const auto compare = foundation::Compare_Case_Insensitive;
    if (compare(text->c_str(), "Human") == 0) {
        if (owner->Player) {
            // signature from call site 140288715: rcx receiver, edx deleting flag.
            using Destroy = void* (*)(void*, std::uint32_t);
            (*static_cast<Destroy**>(owner->Player))[0](owner->Player, 1);
            owner->Player = nullptr;
        }
        return;
    }
    if (owner->Player) {
        game_stl::String previous;
        Copy_String_Construct(&previous, static_cast<AI_Player_AAB*>(owner->Player)->Name);
        const bool same = compare(text->c_str(), previous.c_str()) == 0;
        game_stl::Tidy(&previous);
        if (same) return;
        if (owner->Player) {
            // signature from call site 1402887c4: rcx receiver, edx deleting flag.
            using Destroy = void* (*)(void*, std::uint32_t);
            (*static_cast<Destroy**>(owner->Player))[0](owner->Player, 1);
        }
        owner->Player = nullptr;
    }
    owner->Player = Create_AI_Player_ZU(self, name);
}
REIMPL_REPLACE(0x1402886d0, leaf::Set_AI_Player_Name_AAB);
}

#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/statics/singletons.hpp"
#include <intrin.h>

namespace {
// Save fields from 1404b2d60; original class name unknown.
struct Saved_Mode_AAB {
    std::uint8_t Unknown[0x340];
    std::uint8_t Enabled;
    std::uint8_t Padding[7];
    game_stl::String Name;
    std::uint32_t Values[3];
};
static_assert(offsetof(Saved_Mode_AAB, Enabled) == 0x340);
static_assert(offsetof(Saved_Mode_AAB, Name) == 0x348);
static_assert(offsetof(Saved_Mode_AAB, Values) == 0x368);
struct Behavior_Owner_AAB {
    std::uint8_t Unknown[0x28];
    void* Object;
};
static_assert(offsetof(Behavior_Owner_AAB, Object) == 0x28);
// Transport animation state. Registry block +60 is passed intact to 1404ad3a0.
struct Landing_State_AAB {
    std::uint8_t Unknown[0x50];
    std::int32_t State;
    std::uint8_t Padding[0xc];
    std::uint8_t Registry[0x60];
    float Progress;
    float Scale;
    std::uint8_t Complete;
};
static_assert(offsetof(Landing_State_AAB, State) == 0x50);
static_assert(offsetof(Landing_State_AAB, Registry) == 0x60);
static_assert(offsetof(Landing_State_AAB, Progress) == 0xc0);
static_assert(offsetof(Landing_State_AAB, Scale) == 0xc4);
static_assert(offsetof(Landing_State_AAB, Complete) == 0xc8);
struct Garrison_State_AAB {
    std::uint8_t Unknown[8];
    std::int32_t State;
};
static_assert(offsetof(Garrison_State_AAB, State) == 8);
struct Garrison_Object_AAB {
    std::uint8_t Unknown[0xf8];
    void* Garrison;
    std::uint8_t Padding[0x110];
    Garrison_State_AAB* State;
};
static_assert(offsetof(Garrison_Object_AAB, Garrison) == 0xf8);
static_assert(offsetof(Garrison_Object_AAB, State) == 0x210);
struct Garrison_Members_AAB {
    std::uint8_t Unknown[0x20];
    Garrison_Object_AAB** Members;
    std::int32_t Count;
};
static_assert(offsetof(Garrison_Members_AAB, Members) == 0x20);
static_assert(offsetof(Garrison_Members_AAB, Count) == 0x28);
struct Garrison_Link_AAB {
    std::uint8_t Unknown[0xf8];
    Garrison_Members_AAB* Garrison;
};
static_assert(offsetof(Garrison_Link_AAB, Garrison) == 0xf8);
// PlanetaryDataPackClass ownership record at +68, with map at record+10.
struct Planet_Owner_Record_AAB {
    float Owner;
    std::int32_t Faction;
    float PreviousOwner;
    std::int32_t PreviousFaction;
    std::uint8_t Map[0x20];
    std::int32_t OwnerIndex;
    std::int32_t FactionIndex;
};
static_assert(offsetof(Planet_Owner_Record_AAB, Owner) == 0);
static_assert(offsetof(Planet_Owner_Record_AAB, Faction) == 4);
static_assert(offsetof(Planet_Owner_Record_AAB, PreviousOwner) == 8);
static_assert(offsetof(Planet_Owner_Record_AAB, PreviousFaction) == 0xc);
static_assert(offsetof(Planet_Owner_Record_AAB, OwnerIndex) == 0x30);
static_assert(offsetof(Planet_Owner_Record_AAB, FactionIndex) == 0x34);
struct Planet_Data_AAB {
    std::uint8_t Unknown[0x68];
    Planet_Owner_Record_AAB Ownership;
};
static_assert(offsetof(Planet_Data_AAB, Ownership) == 0x68);
struct Planet_Object_AAB {
    std::uint8_t Unknown[0x38];
    std::uint8_t SignalSource[0x80];
    Planet_Data_AAB* Data;
};
static_assert(offsetof(Planet_Object_AAB, SignalSource) == 0x38);
static_assert(offsetof(Planet_Object_AAB, Data) == 0xb8);
struct Faction_Player_AAB {
    std::uint8_t Unknown[0x68];
    void* Faction;
};
static_assert(offsetof(Faction_Player_AAB, Faction) == 0x68);
struct Faction_Change_AAB {
    void* Vtable;
    std::uint64_t BaseData;
    void* Faction;
    std::uint64_t Unknown;
    void* Player;
    void* Object;
};
static_assert(offsetof(Faction_Change_AAB, BaseData) == 8);
static_assert(offsetof(Faction_Change_AAB, Faction) == 0x10);
static_assert(offsetof(Faction_Change_AAB, Unknown) == 0x18);
static_assert(offsetof(Faction_Change_AAB, Player) == 0x20);
static_assert(offsetof(Faction_Change_AAB, Object) == 0x28);
}

namespace leaf {
std::uint8_t Save_Mode_Fields_AAB(void* self, void* output, std::uint8_t componentOnly) {
    auto* fields = static_cast<Saved_Mode_AAB*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok = static_cast<std::uint8_t>(writer->Begin_Chunk(0)) & 1;
    ok &= Save_Game_Mode_ZV(self, output, componentOnly);
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));
    ok &= static_cast<std::uint8_t>(writer->Write(&fields->Enabled, 1, nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1));
    ok &= static_cast<std::uint8_t>(writer->Write_String(fields->Name.c_str(), nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    for (std::uint8_t i = 0; i != 3; ++i) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(static_cast<std::uint8_t>(i + 2)));
        ok &= static_cast<std::uint8_t>(writer->Write(&fields->Values[i], 4, nullptr));
        ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x1404b2d60, leaf::Save_Mode_Fields_AAB);

void Finish_Landing_Animation_AAB(void* self, void* state) {
    auto* owner = static_cast<Behavior_Owner_AAB*>(self);
    auto* landing = static_cast<Landing_State_AAB*>(state);
    const std::int32_t mode = landing->State;
    if (mode < 0 || mode > 4) { landing->Complete = 1; return; }
    if (mode == 0 || mode == 1 || mode == 4) Finish_Transport_Landing_ZT(self, state);
    const std::int32_t group = mode == 3 ? 0x2c : 0x2b;
    Change_Object_Animation_YF(owner->Object, group, 0, 0, 0.0f,
        ::engine::constants::Scalar_One, 0, 0, 0, 0);
    const auto frames = reimpl::original<std::int32_t (*)(void*)>(0x140395570)(owner->Object);
    const std::int32_t last = static_cast<std::int32_t>(static_cast<std::uint32_t>(frames) - 1);
    const auto repeats = mode == 2 ? last : _mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(last) * landing->Progress));
    Change_Object_Animation_YF(owner->Object, group, 0, 0, 0.0f,
        ::engine::constants::Scalar_One, repeats, 0, 0, (mode == 0 || mode == 1 || mode == 4) ? 1 : 0);
    if (mode == 2 || mode == 3) Set_Registry_Value_And_Scaled(landing->Registry, mode == 2 ? landing->Scale : 0.0f);
    landing->Complete = 1;
}
REIMPL_REPLACE(0x140644040, leaf::Finish_Landing_Animation_AAB);

void Eject_Garrison_Members_AAB(void* self, void* object, std::uint8_t immediate) {
    if (!object) return;
    auto* members = static_cast<Garrison_Link_AAB*>(object)->Garrison;
    if (!members) return;
    game_stl::Vector<Garrison_Object_AAB*> selected{};
    for (std::int32_t i = 0; i < members->Count; ++i) {
        Garrison_Object_AAB* item = members->Members[i];
        if (item && item->State) {
            if (selected.Last == selected.End) {
                Insert_Qword_Vector_TB(&selected, selected.Last, reinterpret_cast<const std::uint64_t*>(&item));
            } else *selected.Last++ = item;
        }
    }
    const auto count = selected.Last - selected.First;
    for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(count); ++i) {
        auto* item = selected.First[i];
        if (immediate) Eject_Garrison_Object_ZL(self, item);
        else if (static_cast<Garrison_Link_AAB*>(static_cast<Behavior_Owner_AAB*>(self)->Object)->Garrison) {
            item->State->State = 3;
            // signature from call site 140444bc8: only rcx=self is defined after setup.
            using Update = void (*)(void*);
            (*static_cast<Update**>(self))[29](self);
        }
    }
    if (selected.First) game_stl::Free_Storage(&selected);
}
REIMPL_REPLACE(0x140444ab0, leaf::Eject_Garrison_Members_AAB);

void Update_Planet_Faction_AAB(void* self, void* object) {
    auto* planet = static_cast<Planet_Object_AAB*>(object);
    auto* record = &planet->Data->Ownership;
    // Original stack reservation rsp+50 through rsp+7f is 0x30 bytes.
    alignas(8) std::uint8_t previous[0x30];
    Copy_Object_Key_Owner_XR(previous, record);
    std::int32_t faction = -1;
    const auto owner = Update_Production_Modifiers_UK(self, object, &faction);
    record->Faction = faction;
    record->PreviousFaction = faction;
    const float ownerFloat = static_cast<float>(owner);
    record->FactionIndex = faction;
    record->Owner = ownerFloat;
    record->PreviousOwner = ownerFloat;
    record->OwnerIndex = _mm_cvtt_ss2si(_mm_set_ss(ownerFloat));
    Faction_Change_AAB signal;
    engine::production::Install_Ownership_Change_Table(&signal);
    signal.Unknown = 0;
    signal.Player = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), record->Faction);
    signal.BaseData = 0;
    signal.Faction = static_cast<Faction_Player_AAB*>(signal.Player)->Faction;
    signal.Object = object;
    Change_Object_Owner_ZH(object, record->Faction, nullptr);
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(), planet->SignalSource, 0xe, reinterpret_cast<std::uintptr_t>(&signal));
    engine::production::Install_Signal_Data_Table(&signal);
    leaf::Reset_Map_Pair_JL(previous);
}
REIMPL_REPLACE(0x1403fa160, leaf::Update_Planet_Faction_AAB);
}

#include "game/behaviors/behavior.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"

namespace {
struct Position_AAB { float X, Y, Z; };
static_assert(sizeof(Position_AAB) == 12);
struct Destination_AAB {
    std::uint8_t Unknown[0x28];
    Position_AAB Point;
    float Radius;
};
static_assert(offsetof(Destination_AAB, Point) == 0x28);
static_assert(offsetof(Destination_AAB, Radius) == 0x34);
// GameObjectClass fields used by these abilities and movement behavior.
struct Ability_Object_AAB {
    std::uint8_t Unknown[0x38];
    std::uint8_t SignalSource[0x20];
    std::int32_t OwnerId;
    std::uint8_t Padding5c[0x1c];
    Position_AAB Position;
    std::uint8_t Padding84[0x7c];
    void* AbilityData;
    std::uint8_t Padding108[8];
    void* Team;
    std::uint8_t Padding118[8];
    Destination_AAB* Destination;
    std::uint8_t Padding128[0x170];
    void* Type;
    std::uint8_t Padding2a0[0x10];
    Ability_Object_AAB* Parent;
    std::uint8_t Padding2b8[0x90];
    std::int8_t TeamTag;
};
static_assert(offsetof(Ability_Object_AAB, SignalSource) == 0x38);
static_assert(offsetof(Ability_Object_AAB, OwnerId) == 0x58);
static_assert(offsetof(Ability_Object_AAB, Position) == 0x78);
static_assert(offsetof(Ability_Object_AAB, AbilityData) == 0x100);
static_assert(offsetof(Ability_Object_AAB, Team) == 0x110);
static_assert(offsetof(Ability_Object_AAB, Destination) == 0x120);
static_assert(offsetof(Ability_Object_AAB, Type) == 0x298);
static_assert(offsetof(Ability_Object_AAB, Parent) == 0x2b0);
static_assert(offsetof(Ability_Object_AAB, TeamTag) == 0x348);
struct Game_State_AAB {
    std::uint8_t Unknown[0x18];
    void* Registry;
};
static_assert(offsetof(Game_State_AAB, Registry) == 0x18);
struct Query_Result_AAB {
    std::uint8_t Unknown[8];
    Ability_Object_AAB** Objects;
    std::int32_t Count;
};
static_assert(offsetof(Query_Result_AAB, Objects) == 8);
static_assert(offsetof(Query_Result_AAB, Count) == 0x10);
struct Perception_Record_AAB {
    std::uint64_t Key;
    double Value;
    std::uint8_t Space;
    std::uint8_t Padding[7];
};
static_assert(sizeof(Perception_Record_AAB) == 0x18);
static_assert(offsetof(Perception_Record_AAB, Key) == 0);
static_assert(offsetof(Perception_Record_AAB, Value) == 8);
static_assert(offsetof(Perception_Record_AAB, Space) == 0x10);
struct Contrast_Node_AAB {
    Contrast_Node_AAB* Next;
    Contrast_Node_AAB* Previous;
    std::uint64_t Value;
};
static_assert(offsetof(Contrast_Node_AAB, Next) == 0);
static_assert(offsetof(Contrast_Node_AAB, Value) == 0x10);
struct Contrast_Definition_AAB {
    std::uint8_t Unknown[0x68];
    Contrast_Node_AAB* Head;
    std::uint8_t Padding70[0x34];
    float Base;
    std::uint8_t Paddinga8[0x2c];
    float PerObject;
};
static_assert(offsetof(Contrast_Definition_AAB, Head) == 0x68);
static_assert(offsetof(Contrast_Definition_AAB, Base) == 0xa4);
static_assert(offsetof(Contrast_Definition_AAB, PerObject) == 0xd4);
struct Mode_Number_AAB { std::uint8_t Unknown[0x34]; std::int32_t Mode; };
static_assert(offsetof(Mode_Number_AAB, Mode) == 0x34);
struct Mode_Link_AAB { std::uint8_t Unknown[0x28]; Mode_Number_AAB* Mode; };
static_assert(offsetof(Mode_Link_AAB, Mode) == 0x28);
struct Perception_Object_AAB { std::uint8_t Unknown[0x10]; Mode_Link_AAB* Link; };
static_assert(offsetof(Perception_Object_AAB, Link) == 0x10);
struct Contrast_Child_AAB { std::uint8_t Unknown[0x58]; void* Entries; };
static_assert(offsetof(Contrast_Child_AAB, Entries) == 0x58);
struct Contrast_Adjustment_AAB { std::uint8_t Unknown[0x38]; float Ground, Space; };
static_assert(offsetof(Contrast_Adjustment_AAB, Ground) == 0x38);
static_assert(offsetof(Contrast_Adjustment_AAB, Space) == 0x3c);
struct Ability_Effect_AAB { std::uint8_t Unknown[0x18]; game_stl::String Name; };
static_assert(offsetof(Ability_Effect_AAB, Name) == 0x18);
struct Effect_Entry_AAB { std::uint64_t* First; std::uint64_t Size; };
static_assert(offsetof(Effect_Entry_AAB, First) == 0);
static_assert(offsetof(Effect_Entry_AAB, Size) == 8);
struct Effect_Id_AAB { std::uint8_t Unknown[0x10]; std::uint32_t Id; };
static_assert(offsetof(Effect_Id_AAB, Id) == 0x10);
struct Ability_Target_Data_AAB { std::uint8_t Unknown[0x270]; std::uint64_t Target; std::int32_t Id; };
static_assert(offsetof(Ability_Target_Data_AAB, Target) == 0x270);
static_assert(offsetof(Ability_Target_Data_AAB, Id) == 0x278);
}
namespace leaf {
std::uint32_t Update_Return_To_Destination_AAB(void* self, void* object, std::int32_t frame) {
    constexpr std::uint32_t success = 0x650000, failure = 0x80650001;
    if (Has_Positive_Count_SB(self)) return success;
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object), frame);
    auto* unit = static_cast<Ability_Object_AAB*>(object);
    auto* parent = unit->Parent;
    if (parent && parent->TeamTag != -1 && Get_First_Node_Link(parent->Team) != unit) return 0;
    if (unit->TeamTag != -1 && !parent) unit = static_cast<Ability_Object_AAB*>(Get_First_Node_Link(unit->Team));
    // signature from call site 140632ba1: rcx unit, edx interface id 1.
    using Query = void* (*)(void*, std::uint32_t);
    void* component = (*reinterpret_cast<Query**>(unit))[2](unit, 1);
    if (!component) return failure;
    // signature from call sites 140632bb6/140632bc6/140632bd6: only rcx;
    // rdx in the first two is the vtable scratch, not an argument.
    using Flag = bool (*)(void*);
    auto* table = *static_cast<Flag**>(component);
    const bool busy = table[53](component) || table[54](component) || table[55](component);
    // signature from call site 140632bf0: rcx component and edx=0.
    using FlagWithIndex = bool (*)(void*, std::uint32_t);
    bool mayMove = !(*static_cast<FlagWithIndex**>(component))[56](component, 0) && !busy;
    auto* destination = unit->Destination;
    const Position_AAB point = destination->Point;
    if (point.X == 0.0f && point.Y == 0.0f && point.Z == 0.0f) return failure;
    const float dy = unit->Position.Y - point.Y;
    const float dx = unit->Position.X - point.X;
    const float dz = unit->Position.Z - point.Z;
    const float distance = (dy * dy + dx * dx) + dz * dz;
    if (Find_Attached_Target_BQ(unit, nullptr)) mayMove = false;
    else if (mayMove) {
        const auto* game = *engine::modes::Manager_Field<Game_State_AAB*,0x38>();
        auto* result = static_cast<Query_Result_AAB*>(Filter_Objects_KX(game->Registry, -1, -1,
            unit->OwnerId, reinterpret_cast<const float*>(&point), destination->Radius, 100, unit->OwnerId));
        const std::int32_t count = result->Count;
        if (count != 0) {
            float bestDistance = 1.0e18f; // .rdata 140800804
            Ability_Object_AAB* best = nullptr;
            bool inRange = false;
            for (std::int32_t i = 0; i < count; ++i) {
                auto* candidate = result->Objects[i];
                const float cy = candidate->Position.Y - point.Y;
                const float cx = candidate->Position.X - point.X;
                const float cz = candidate->Position.Z - point.Z;
                const float candidateDistance = (cy * cy + cx * cx) + cz * cz;
                if (bestDistance > candidateDistance) {
                    best = candidate;
                    bestDistance = candidateDistance;
                    const float range = Get_Object_Scale_WI(unit->Type, unit);
                    if (range >= candidateDistance) { inRange = true; break; }
                }
            }
            if (!inRange && best && Move_Linked_Team_ZS(unit, reinterpret_cast<const float*>(&best->Position))) return success;
            mayMove = false;
        }
    }
    if (2500.0f >= distance || !mayMove || Move_Linked_Team_ZS(unit, reinterpret_cast<const float*>(&point))) return success;
    return failure;
}
REIMPL_REPLACE(0x140632af0, leaf::Update_Return_To_Destination_AAB);

void Build_Mode_Perception_Records_AAB(void* self, void* object, void* definition, void* output, std::uint8_t special) {
    if (*engine::ai::Contrast_Field<std::uint64_t,0x140b396c0>() == 0)
        Load_Contrast_Definitions_ZW(engine::ai::Contrast_Field<std::uint64_t,0x140b396a0>(), engine::ai::Contrast_Field<std::uint64_t,0x140b396a8>(), engine::ai::Contrast_Field<void,0x140b396b0>());
    const bool space = static_cast<Perception_Object_AAB*>(object)->Link->Mode->Mode == 1;
    double factor = *engine::ai::Contrast_Field<double,0x140b396a8>();
    Contrast_Node_AAB** head = engine::ai::Contrast_Field<Contrast_Node_AAB*,0x140b396b8>();
    if (definition) {
        auto* config = static_cast<Contrast_Definition_AAB*>(definition);
        const double base = static_cast<double>(config->Base);
        std::int32_t mode;
        void* game = *engine::modes::Manager_Field<void*,0x38>();
        if (game) {
            // signature from call site 1405f1da0: rcx game; returns eax mode.
            using Mode = std::int32_t (*)(void*);
            mode = (*static_cast<Mode**>(game))[28](game);
        } else mode = *engine::modes::Manager_Field<std::int32_t,0x1c>();
        auto* child = static_cast<Contrast_Child_AAB*>(Find_Current_Global_Child_ST(self, mode));
        const auto count = static_cast<std::int32_t>(Count_Empty_Low_Target_Entries_OV(child->Entries, reinterpret_cast<std::uintptr_t>(definition), object));
        factor = base + static_cast<double>(static_cast<float>(count) * config->PerObject);
        auto* adjustment = static_cast<Contrast_Adjustment_AAB*>(Get_Adjustment_KZ(self));
        factor *= static_cast<double>(space ? adjustment->Space : adjustment->Ground);
        head = &config->Head;
    }
    Resize_Zero_Records24_UC(output, 0);
    const double initial = Evaluate_Object_Mode_Perception_WA(self, object, 0, special);
    auto* vector = static_cast<game_stl::Vector<Perception_Record_AAB>*>(output);
    Perception_Record_AAB record;
    record.Key = 0; record.Value = initial; record.Space = space;
    if (vector->Last == vector->End) Insert_Record24_SX(output, vector->Last, &record);
    else { vector->Last->Key = record.Key; vector->Last->Value = record.Value; vector->Last->Space = record.Space; ++vector->Last; }
    const bool positive = initial > 0.0; // comisd/jbe takes the zero branch for NaN too.
    for (auto* node = (*head)->Next; node != *head; node = node->Next) {
        if (positive) record.Value = Evaluate_Object_Mode_Perception_WA(self, object, node->Value, special) * factor;
        else record.Value = 0.0;
        record.Key = node->Value; record.Space = space;
        if (vector->Last == vector->End) Insert_Record24_SX(output, vector->Last, &record);
        else { vector->Last->Key = record.Key; vector->Last->Value = record.Value; vector->Last->Space = record.Space; ++vector->Last; }
    }
}
REIMPL_REPLACE(0x1405f1d00, leaf::Build_Mode_Perception_Records_AAB);

bool Apply_Tractor_Beam_AAB(void* self, void* source, void* target) {
    // signature from call site 14071014b: rcx self, untouched rdx source/r8 target;
    // AL is tested by the caller.
    using Ready = bool (*)(void*, void*, void*);
    if (!(*static_cast<Ready**>(self))[5](self, source, target)) return false;
    auto* unit = static_cast<Ability_Object_AAB*>(source);
    if (!unit->AbilityData || !Scan_Records_From_Index_Entry(source, 0x1e)) return false;
    if (!Check_Target_With_Script_Override(self, source, target, nullptr) ||
        Check_Target_Exclusion_With_Script_Override(self, source, target, nullptr)) return false;
    if (unit->AbilityData) {
        auto* effect = static_cast<Ability_Effect_AAB*>(self);
        auto* entry = static_cast<Effect_Entry_AAB*>(Find_Crc_Keyed_Entry(unit->AbilityData,
            *reinterpret_cast<const std::string*>(&effect->Name)));
        if (entry->Size > 0) {
            auto* id = reinterpret_cast<Effect_Id_AAB*>(*entry->First);
            void* found = collision::Find_Object_By_Id((*engine::modes::Manager_Field<Game_State_AAB*,0x38>())->Registry, id->Id);
            if (found) Remove_Planetary_Modifier_ZS(self, source, found);
        }
    }
    Apply_Named_Object_Effect(self, source, target, 0, 0);
    Position_AAB position{};
    Perform_Ability_ZH(source, 0x1e, 1, &position, -1, 0x3fffff);
    Apply_Object_Modifier_UH(self, source, target);
    Update_Tractor_Beam_TU(self, source, target);
    return true;
}
REIMPL_REPLACE(0x140710130, leaf::Apply_Tractor_Beam_AAB);

void Remove_Ability_29_AAB(void* self, void* object, void* target) {
    Remove_Named_Object_Effect(self, object, target, 0);
    Position_AAB position{};
    Perform_Ability_ZH(object, 0x29, 0, &position, -1, 0x3fffff);
    auto* unit = static_cast<Ability_Object_AAB*>(object);
    std::int32_t ratio = 0;
    std::int32_t members = 0, removed = 0;
    if (unit->TeamTag != -1) {
        // signature from call site 1407052ad: rcx object and edx interface id 16.
        using Query = void* (*)(void*, std::uint32_t);
        void* team = (*static_cast<Query**>(object))[2](object, 0x16);
        const std::int32_t count = collision::Interface_Member_Count(team);
        members = count;
        for (std::int32_t i = 0; i < count; ++i) {
            void* member = collision::Interface_Member_At(team, i);
            const bool enabled=Is_Unit_Ability_Enabled_VU(member, 0x29, 1);
            engine::application::Observe_Ion_Refresh(object,nullptr,"remove",member,enabled?"enabled":"inactive");
            if (enabled) {
                ++removed;
                Position_AAB zero{};
                Perform_Ability_ZH(member, 0x29, 0, &zero, -1, 0x3fffff);
            }
        }
        if (count != removed) ratio = count / (count - removed);
    }
    auto* data = static_cast<Ability_Target_Data_AAB*>(unit->AbilityData);
    if (!data) return;
    data->Target = 0; data->Id = -1;
    engine::application::Observe_Ion_Transition(ratio > 0 ? "recharge" : "end", object, members, removed);
    if (ratio > 0) Set_Interface_46_Value(static_cast<GameObjectClass*>(object), 0x29);
    void* dispatcher=engine::signals::Get_Dispatcher();
    Dispatch_Optional_Signal_UB(dispatcher, unit->SignalSource, 0x29, 0);
}
REIMPL_REPLACE(0x140705250, leaf::Remove_Ability_29_AAB);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
// NeutralizeHeroAbilityClass fields observed in 140615fd0.
struct Neutralize_Ability_AAB { std::uint8_t Unknown[0x208]; std::uint8_t AllowSpecial, AllowHero; };
static_assert(offsetof(Neutralize_Ability_AAB, AllowSpecial) == 0x208);
static_assert(offsetof(Neutralize_Ability_AAB, AllowHero) == 0x209);
struct Neutralize_Type_AAB {
    std::uint8_t Unknown[0x13]; std::uint8_t Hero, Special;
    std::uint8_t Padding15[0x66]; std::uint8_t Ground, Space;
};
static_assert(offsetof(Neutralize_Type_AAB, Hero) == 0x13);
static_assert(offsetof(Neutralize_Type_AAB, Special) == 0x14);
static_assert(offsetof(Neutralize_Type_AAB, Ground) == 0x7b);
static_assert(offsetof(Neutralize_Type_AAB, Space) == 0x7c);
struct Neutralize_Record_AAB {
    void* Type; void* Payload; std::uint8_t Lists[0x50];
    std::uint8_t Enabled, Candidate; std::uint8_t Padding62[6];
};
static_assert(sizeof(Neutralize_Record_AAB) == 0x68);
static_assert(offsetof(Neutralize_Record_AAB, Type) == 0);
static_assert(offsetof(Neutralize_Record_AAB, Payload) == 8);
static_assert(offsetof(Neutralize_Record_AAB, Enabled) == 0x60);
static_assert(offsetof(Neutralize_Record_AAB, Candidate) == 0x61);
struct Neutralize_Player_AAB { std::uint8_t Unknown[0x62]; std::uint8_t Human; std::uint8_t Padding63[0xd]; float Credits; };
static_assert(offsetof(Neutralize_Player_AAB, Human) == 0x62);
static_assert(offsetof(Neutralize_Player_AAB, Credits) == 0x70);
struct Object_Identity_AAB { std::uint8_t Unknown[0x50]; std::uint32_t Id; };
static_assert(offsetof(Object_Identity_AAB, Id) == 0x50);
struct Weighted_Index_AAB { std::int32_t Index; float Cumulative; };
static_assert(sizeof(Weighted_Index_AAB) == 8);
static_assert(offsetof(Weighted_Index_AAB, Index) == 0);
static_assert(offsetof(Weighted_Index_AAB, Cumulative) == 4);
}
namespace leaf {
bool Neutralize_Target_AAB(void* self, void* source, void* target) {
    // signature from call site 140615ffc: rcx self, untouched rdx/r8;
    // slot 5 returns AL, tested immediately.
    using Ready = bool (*)(void*, void*, void*);
    if (!(*static_cast<Ready**>(self))[5](self, source, target)) return false;
    auto* unit = static_cast<Ability_Object_AAB*>(source);
    auto* player = static_cast<Neutralize_Player_AAB*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), unit->OwnerId));
    if (!player) return false;
    void* first = ::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(target);
    if (!first) return false;
    void* second = ::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(target);
    if (!second) return false;
    game_stl::Vector<Neutralize_Record_AAB> records{};
    Collect_Target_Records_WI(self, first, &records, source, 1);
    Collect_Target_Records_WI(self, second, &records, source, 0);
    // signature from call site 14061609f: rcx target, edx=3, pointer result.
    using Query = void* (*)(void*, std::uint32_t);
    void* component = (*static_cast<Query**>(target))[2](target, 3);
    if (component && reimpl::original<bool (*)(void*)>(0x1403fa0d0)(component)) {
        const auto key = reimpl::original<std::int32_t (*)(void*)>(0x1403f94c0)(component);
        if (Relate_Flag_Owner_Pair_Entry(source, static_cast<std::uintptr_t>(static_cast<std::uint32_t>(key)), 0) != 1) {
            auto* type = static_cast<Neutralize_Type_AAB*>(reimpl::original<void* (*)(void*)>(0x1403f94a0)(component));
            if (type) {
                void* payload = reimpl::original<void* (*)(void*)>(0x1403f9480)(component);
                if (payload) {
                    Neutralize_Record_AAB record;
                    Construct_List_Record_LE_Entry(&record, nullptr);
                    record.Type = type; record.Payload = payload; record.Enabled = record.Candidate = 1;
                    auto* ability = static_cast<Neutralize_Ability_AAB*>(self);
                    if (type->Special == 1) record.Enabled = ability->AllowSpecial != 0;
                    if (type->Hero == 1 && !ability->AllowHero) record.Enabled = 0;
                    if (static_cast<Neutralize_Type_AAB*>(unit->Type)->Hero == 1) {
                        if (!type->Space) record.Enabled = 0;
                    } else if (!type->Ground) record.Enabled = 0;
                    if (records.Last == records.End) Insert_Key_List_Record_UL(&records, records.Last, &record);
                    else { Construct_Key_List_Copy_TZ(records.Last, &record); ++records.Last; }
                    Destroy_List_Record_KL(&record);
                }
            }
        }
    }
    Compute_Neutralization_Costs_ZQ(self, &records, source, target);
    auto cleanup = [&] {
        if (records.First) {
            for (auto* record = records.First; record != records.Last; ++record) Destroy_List_Record_KL(record);
            game_stl::Free_Storage(&records);
        }
    };
    if (records.First == records.Last) {
        if (unit->OwnerId == Current_Pointer_Field_4C(::players::Primary_Field<void>()) &&
            !*engine::ui::Command_Bar_At<std::uint8_t,0x140b2aa68>() && !*engine::ui::Command_Bar_At<std::uint64_t,0x140b2a840>() &&
            !*engine::ui::Command_Bar_At<std::uint64_t,0x140b2a868>())
            Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), *audio::Audio_Constants_Field<void*,0x68>(), 0.0f, 0, 0);
        cleanup(); return false;
    }
    if (player == Current_Pointer(::players::Primary_Field<void>()) && player->Human) {
        Open_Neutralize_Menu_ZA(engine::ui::Command_Bar_At<void,0x140b27f60>(), &records, static_cast<std::int32_t>(static_cast<Object_Identity_AAB*>(source)->Id), target);
        cleanup(); return false;
    }
    if ( ::players::Control_Source_Present<std::uint8_t, void*>(player) != 1) { cleanup(); return false; }
    game_stl::Vector<Weighted_Index_AAB> candidates{};
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(records.Last - records.First); ++i) {
        if (records.First[i].Candidate && !(Sum_Clamped_Float_List_BX(records.First + i) > player->Credits)) {
            // COMISS/JA admits an unordered cost, matching the original.
            Weighted_Index_AAB item{ i, (candidates.Last == candidates.First ? 0.0f : candidates.Last[-1].Cumulative) + 1.0f };
            if (candidates.Last == candidates.End) Insert_Qword_SU(&candidates, candidates.Last, &item);
            else *candidates.Last++ = item;
        }
    }
    bool result = false;
    const auto count = static_cast<std::int32_t>(candidates.Last - candidates.First);
    if (count != 0) {
        std::int32_t index = 0;
        const auto last = static_cast<std::uint32_t>(count - 1);
        const float total = candidates.First[last].Cumulative;
        if (!(0.0f >= total)) {
            const double sample = static_cast<double>(leaf_h::Random_Float_Between(0.0f, total));
            std::uint32_t low = 0, high = last, pick = 0;
            for (;;) {
                const std::uint32_t mid = (high + low) >> 1;
                const double prior = mid ? static_cast<double>(candidates.First[mid - 1].Cumulative) : 0.0;
                if (prior >= sample) { if (!mid) break; high = mid - 1; }
                else if (!(sample > static_cast<double>(candidates.First[mid].Cumulative))) { pick = mid; break; }
                else if (mid >= last) { pick = last; break; }
                else low = mid + 1;
            }
            index = candidates.First[pick].Index;
        }
        result = Neutralize_Hero_ZU(records.First + index, static_cast<Object_Identity_AAB*>(source)->Id, target);
    }
    if (candidates.First) game_stl::Free_Storage(&candidates);
    cleanup(); return result;
}
REIMPL_REPLACE(0x140615fd0, leaf::Neutralize_Target_AAB);
}

#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
namespace {
// Vehicle-steal ability and GameObjectClass fields, 1407112f0.
struct Steal_Ability_AAB { std::uint8_t Unknown[0x178]; float Minimum, Maximum, Chance; };
static_assert(offsetof(Steal_Ability_AAB, Minimum) == 0x178);
static_assert(offsetof(Steal_Ability_AAB, Maximum) == 0x17c);
static_assert(offsetof(Steal_Ability_AAB, Chance) == 0x180);
struct Steal_Type_AAB { std::uint8_t Unknown[0xda8]; void* Replacement; };
static_assert(offsetof(Steal_Type_AAB, Replacement) == 0xda8);
struct Steal_Object_AAB {
    std::uint8_t Unknown[0x78]; Position_AAB Position, Orientation;
    std::uint8_t Padding90[0x2a0]; std::uint8_t NewOwner;
};
static_assert(offsetof(Steal_Object_AAB, Position) == 0x78);
static_assert(offsetof(Steal_Object_AAB, Orientation) == 0x84);
static_assert(offsetof(Steal_Object_AAB, NewOwner) == 0x330);
struct Stolen_Record_AAB { void* Type; std::int32_t Owner; std::uint8_t Padding[4]; };
static_assert(sizeof(Stolen_Record_AAB) == 0x10);
static_assert(offsetof(Stolen_Record_AAB, Type) == 0);
static_assert(offsetof(Stolen_Record_AAB, Owner) == 8);
struct Stolen_Game_AAB { std::uint8_t Unknown[0x208]; game_stl::Vector<Stolen_Record_AAB> Stolen; };
static_assert(offsetof(Stolen_Game_AAB, Stolen) == 0x208);
}
namespace leaf {
bool Steal_Target_Vehicle_AAB(void* self, void* source, void* target) {
    // signature from call site 140711324: rcx source, edx=0x32,
    // untouched incoming r8 target; pointer result.
    using Query = void* (*)(void*, std::uint32_t, void*);
    void* behavior = (*static_cast<Query**>(source))[2](source, 0x32, target);
    if (!behavior) return false;
    // signature from call site 14071133f: rcx self, rdx source, r8 target.
    // r9 is the vtable scratch, AL tested.
    using Ready = bool (*)(void*, void*, void*);
    if (!(*static_cast<Ready**>(self))[5](self, source, target)) return false;
    auto* from = static_cast<Ability_Object_AAB*>(source);
    auto* to = static_cast<Ability_Object_AAB*>(target);
    const float x = from->Position.X - to->Position.X;
    const float y = from->Position.Y - to->Position.Y;
    const float distance = foundation::Square_Root(x*x + y*y) - GameObject_Get_Bounds_Radius_OV(target);
    const auto* ability = static_cast<Steal_Ability_AAB*>(self);
    // JA rejects only ordered greater; unordered distances and chances proceed.
    if (ability->Minimum > distance || distance > ability->Maximum || leaf_h::Random_Unit() >= ability->Chance) return false;
    void* replacement = static_cast<Steal_Type_AAB*>(to->Type)->Replacement;
    if (replacement) {
        auto* object = static_cast<Steal_Object_AAB*>(target);
        const Position_AAB position = object->Position, orientation = object->Orientation;
        const std::int32_t owner = to->OwnerId;
        object->NewOwner = static_cast<std::uint8_t>(from->OwnerId);
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(), to->SignalSource, 0x25, 0);
        Stolen_Record_AAB record;
        record.Type = GameObject_Get_Effective_Type_OV(target); record.Owner = owner;
        auto* records = &(*engine::modes::Manager_Field<Stolen_Game_AAB*,0x38>())->Stolen;
        if (records->Last == records->End) Insert_Words16_SW(records, records->Last, &record);
        else { records->Last->Type = record.Type; records->Last->Owner = record.Owner; ++records->Last; }
        auto* game = *engine::modes::Manager_Field<Game_State_AAB*,0x38>();
        void* created = Create_Object_ZI(game->Registry, replacement, owner, &position, &orientation, 1, 0);
        if (!created) return false;
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(), to->SignalSource, 1, reinterpret_cast<std::uintptr_t>(created));
        Destroy_Object_ZI(target, 0);
        target = created;
    }
    Apply_Named_Object_Effect(self, source, target, 0, 1);
    Apply_Object_Modifier_UH(self, source, target);
    Transfer_Stolen_Vehicle_ZX(behavior, source, target);
    Position_AAB zero{};
    Perform_Ability_ZH(source, 0x12, 1, &zero, -1, 0x3fffff);
    return true;
}
REIMPL_REPLACE(0x1407112f0, leaf::Steal_Target_Vehicle_AAB);
}

#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
namespace {
struct Move_Command_UI_AAB { std::uint8_t Unknown[0x8e4]; std::uint8_t MoveCentroid; };
static_assert(offsetof(Move_Command_UI_AAB, MoveCentroid) == 0x8e4);
struct Reference_Node_AAB { void* Previous; Reference_Node_AAB* Next; void* Unknown; void* ObjectMember; };
static_assert(offsetof(Reference_Node_AAB, Next) == 8);
static_assert(offsetof(Reference_Node_AAB, ObjectMember) == 0x18);
struct Selection_Entry_AAB { std::uint8_t Unknown[8]; Reference_Node_AAB Head; };
static_assert(offsetof(Selection_Entry_AAB, Head) == 8);
}
namespace leaf {
void Issue_Map_Move_AAB(void* self, const float* point, std::uint8_t queued, std::uint8_t sound) {
    Clear_Selection_And_Release_Objects_BV(self);
    const bool control = reimpl::original<bool (*)()>(0x14020e2b0)();
    const bool alt = reimpl::original<bool (*)()>(0x14020e290)();
    std::uint32_t flags = 4;
    std::uint8_t alternate = 0, special = 0;
    if ((control && alt) || *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>()) { flags = 6; special = 1; }
    else if (control || *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc3>()) { flags = 5; alternate = 1; }
    if (queued) flags |= 0x80;
    bool changed = (alt || *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>()) && !special;
    if (!changed) Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(), 0);
    const auto previous = *engine::modes::Manager_Field<std::int32_t,0xb4>();
    if (previous == 1) flags |= 8;
    if (changed && previous == 0) Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(), 1);
    float mapped[2];
    reimpl::original<float* (*)(void*, float*, float, float)>(0x140269b30)(*engine::graphics::Radar_Field<void*,0x0>(), mapped, point[0], point[1]);
    float position[3]{ mapped[0], mapped[1], 0.0f };
    if (engine::development::Background() && engine::development::Environment("EAW_FORK_MINIMAP_TEST") == "1") {
        std::fprintf(stderr,"Fork minimap command: point=%.4f,%.4f target=%.3f,%.3f queued=%u\n",
                     point[0],point[1],position[0],position[1],unsigned(queued));
        std::fflush(stderr);
    }
    if (!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && static_cast<Move_Command_UI_AAB*>(self)->MoveCentroid) {
        Move_Selected_Centroid_YC(self, position); return;
    }
    void* event = game_stl::Game_New(0x60);
    if (event) event = reimpl::original<void* (*)(void*)>(0x1403acee0)(event);
    Set_Event_Fields_48(event, reinterpret_cast<const std::uint32_t*>(position), flags, 0);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
    void* game = *engine::modes::Manager_Field<void*,0x38>();
    std::int32_t mode = *engine::modes::Manager_Field<std::int32_t,0x1c>();
    if (game) {
        // signature from call site 14003b226: rcx game, EAX mode result.
        using Mode = std::int32_t (*)(void*);
        mode = (*static_cast<Mode**>(game))[28](game);
        game = *engine::modes::Manager_Field<void*,0x38>();
    }
    if (mode == 1) {
        if (!game) return;
        const auto owner = Current_Pointer_Field_4C(::players::Primary_Field<void>());
        auto* registry = static_cast<leaf_c::Entry72Owner*>((*engine::modes::Manager_Field<Game_State_AAB*,0x38>())->Registry);
        auto* selection = reinterpret_cast<Selection_Entry_AAB*>(leaf_c::Entry72_At(registry, owner));
        bool allMoving = true;
        if (selection) {
            for (auto* node = selection->Head.Next; node != &selection->Head; node = node->Next) {
                void* object = node->ObjectMember ? static_cast<std::uint8_t*>(node->ObjectMember) - 0x18 : nullptr;
                if (!GameObject_Has_Active_Locomotion_PF(object)) { allMoving = false; break; }
            }
        }
        if (allMoving) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), *audio::Audio_Constants_Field<void*,0x68>(), 0.0f, 0, 0);
        else Spawn_Map_Indicator_ZY(self, position, queued, alternate, special);
    } else {
        Spawn_Map_Indicator_ZY(self, position, queued, alternate, special);
        *engine::ui::Command_Bar_At<std::uint16_t,0x140b29fc1>() = 0;
        *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>() = 0;
    }
    if (sound == 1) {
        if (!alternate) Play_Selection_Move_ZQ(self, position);
        else Play_Selection_Command_SFX_XJ(self, nullptr, nullptr, nullptr);
    }
}
REIMPL_REPLACE(0x14003b090, leaf::Issue_Map_Move_AAB);
}
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"

#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/statics/singletons.hpp"

#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
namespace leaf {
void Shutdown_Game_Resources_AAB() {
    if (*engine::video::Field<void*,0x140b30690>()) Stop_Movie_Rendering_RN();
    engine::ui::Release_Menu_Background();
    Enable_Font_Items_WB(engine::ui::Profile_Diagnostic_Overlay(), 0);
    engine::ui::Shutdown_Object_Diagnostics();
    Set_Text_Overlay_Enabled_CW(engine::ui::Network_Diagnostic_Overlay(), 0);
    Clear_Global_Objects_And_Flag_QQ(&engine::graphics::Graphics_Profiles());
    [[maybe_unused]] void* singletonfc30 = engine::ai::Get_Data_Manager();
    Shutdown_Game_Systems_TC();
    Reset_Type_Manager_RR(&engine::factions::Primary());
    Clear_Command_Bar_Settings_XA(engine::ui::Command_Bar_At<void,0x140b27f60>());
    Reset_Modal_Rectangles_PA(engine::ui::Modal_State());
    Clear_Trade_Routes_QQ(engine::resources::Trade_Routes());
    engine::resources::Clear_Ready_Campaign_Database(*engine::resources::Campaigns());
    engine::resources::Clear_Hardpoint_Manager(*engine::resources::Hardpoints());
    Clear_Sound_Manager_TI(audio::Primary_Sound_Manager_Field<void,0x0>());
    Clear_Trade_Routes_QK(&engine::graphics::Trade_Line_Database());
    Release_Entry_Array(&engine::graphics::Surface_FX_Database());
    engine::graphics::Track_Effects().Clear();
    Clear_Text_Crawl_Database_NY(&engine::text::Text_Crawl_Database());
    Clear_Shadow_Registry_WC(engine::graphics::Shadow_Materials());
    Reset_Radar_Resources_RR(engine::graphics::Radar_Field<void,0x0>(), 0);
    leaf::Empty_Routine_XA();
    void* singletonfd50 = statics::Quit_Handler_Singleton();
    Clear_Script_Holder_YY(singletonfd50);
    Reset_Stream_Registry_KY(audio::Music_Field<void,0x0>());
    if (auto& speech = audio::Speech_Database(); speech.Enabled) audio::Reset_Speech_Manager(speech);
    leaf::Shutdown_Speech_Conversation_IT(audio::Speech_Conversation_Field<std::uint16_t,0x10>());
    audio::Reset_SFX_Conversation(audio::SFX_Conversation_Field<void,0x10>());
    Clear_Name_And_Map_SD(audio::Animation_Field<void,0x0>());
    Clear_Raster_Dialogs_SV(engine::ui::Primary_GUI_Field<void,0>());
    Clear_Owned_Text_Arrays_KW(localization::Credits_As<void>());
    Clear_Owned_Text_Arrays_KW(localization::Master_As<void>());
    Shutdown_Audio_UU(audio::Primary_Audio_Field<void,0x0>());
    Reset_Game_Constants_Forward_UQ(engine::config::Game_Constants_Field<void,0x0>());
    Reset_Display_Settings_SB(audio::Audio_Constants_Field<void,0x0>());
    engine::input::Mouse_Database().Clear();
    Clear_Weather_Renderable_MG(static_cast<void*>(&engine::graphics::Weather_System()));
    Clear_Weather_Audio_UT(static_cast<void*>(&audio::Weather_Audio()));
    Clear_Lightning_Manager_PF(&engine::graphics::Lightning_Templates());
    engine::graphics::Clear_Lens_Flares();
    engine::graphics::Clear_Weather(engine::graphics::Weather_Scenarios());
    [[maybe_unused]] void* singletonfb30 = Get_Byte_Singleton_TZ();
    Destroy_Type_Registries_OX();
    void* singletonfb80 = engine::console::Get();
    Shutdown_Console_QN(singletonfb80);
    Clear_Named_Allocations_NJ();
    Clear_Global_Object_SG();
    Drain_Node_List(&engine::resources::Movies());
    Clear_Hero_Clash_Registry_QB();
    engine::graphics::Clear_Light_Types();
    Delete_Pointer_Array_Elements_NT(static_cast<void*>(&engine::resources::Black_Market_Items()));
    void* singletonfaa0 = engine::ai::Get_Diagnostics_Manager();
    leaf_eq::Release_Diagnostics_Font(singletonfaa0);
    if (engine::application::Current().UI_Ready) {
        Clear_Resource_Manager_ZT(engine::ui::HUD_Field<void,0x0>());
        engine::ui::Shutdown_Tooltip();
        Stop_Texture_Manager_RN(engine::input::Get_Cursor_Manager());
        engine::console::Release();
        engine::graphics::Shutdown_Galactic_Camera();
        engine::ui::Release_UI_Overlay();
        engine::ui::Clear_UI_Scene_Bindings();
        Clear_Render_Rectangles_MP(); Clear_Global_Draw_Text_OU(); Clear_Global_Texture_Rectangles_PA();
        engine::ui::Release_UI_Primary();
        engine::graphics::Release_Startup_Targets();
        Clear_Text_Records_OV();
        Reset_Global_Vector_A20();
        // A failed initialization can also enter here. Never initialize a
        // directory during teardown or detach resources from a live mode.
        if(!*engine::modes::Manager_Field<void*,0x38>()) {
            if(const auto* directory=foundation::Peek_Type_Directory()) {
                const auto released=engine::graphics::Release_Type_Models(*directory);
                if(engine::development::Background())
                    std::fprintf(stderr,"Fork graphics type models released: slots=%u\n",released);
            }
        }
        leaf::Clear_Hardware_Profile_Registry_CU();
        engine::application::Current().UI_Ready = 0;
    }
    engine::ui::Shutdown_UI_Scenes([]{Clear_Render_Rectangles_MP();Clear_Global_Draw_Text_OU();Clear_Global_Texture_Rectangles_PA();});
    engine::text::Shutdown_All_Mode_Fonts();engine::text::Shutdown_Startup_Fonts();
    Reset_Extension_Callbacks_PA(); Unload_Render_Library_MM(); Shutdown_Network_Services_VU();
    leaf_fo::Clear_Global_Profile_Tree_Entry();
    Clear_Render_Records_RH(engine::ui::Notifications(engine::ui::Notification_Kind::Chat));
    Clear_Render_Records_RH(engine::ui::Notifications(engine::ui::Notification_Kind::Status));
    DebugWindowManager_Close_RD(engine::application::Get_Debug_Window_Manager());
    engine::tutorial::Release_Font_Binding();
    engine::text::Shutdown_Font_Manager(engine::text::Font_Manager());
    if (!engine::text::Shutdown_Embedded_Fonts())
        OutputDebugStringA("Engine embedded font removal failed; handles retained for retry.\n");
    ::players::Current_Selection_Callback() = nullptr;
}
REIMPL_REPLACE(0x14004da50, leaf::Shutdown_Game_Resources_AAB);
}

#include "game/gameobject/go_d/go_d.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
namespace {
// HeroClashClass state, accessed by 1406ad230.
struct Clash_Config_AAB {
    std::uint8_t Unknown[0x70]; float BaseDamage, DamageScale;
    std::uint8_t Padding78[0x20]; std::int32_t FirstGroups[3];
    std::uint8_t Paddinga4[0x14]; std::int32_t SecondGroups[3];
};
static_assert(offsetof(Clash_Config_AAB, BaseDamage) == 0x70);
static_assert(offsetof(Clash_Config_AAB, DamageScale) == 0x74);
static_assert(offsetof(Clash_Config_AAB, FirstGroups) == 0x98);
static_assert(offsetof(Clash_Config_AAB, SecondGroups) == 0xb8);
struct Clash_State_AAB {
    std::uint8_t Unknown[0x10]; Clash_Config_AAB* Config; void* First; void* Second;
    std::uint8_t Padding28[0x10]; float FirstStrength, SecondStrength;
    std::uint8_t Padding40[0x10]; std::uint8_t Applied;
    std::uint8_t Padding51[7]; void* Target; void* Attacker;
    std::uint8_t Padding68[0x50]; std::int32_t State;
};
static_assert(offsetof(Clash_State_AAB, Config) == 0x10);
static_assert(offsetof(Clash_State_AAB, First) == 0x18);
static_assert(offsetof(Clash_State_AAB, Second) == 0x20);
static_assert(offsetof(Clash_State_AAB, FirstStrength) == 0x38);
static_assert(offsetof(Clash_State_AAB, SecondStrength) == 0x3c);
static_assert(offsetof(Clash_State_AAB, Applied) == 0x50);
static_assert(offsetof(Clash_State_AAB, Target) == 0x58);
static_assert(offsetof(Clash_State_AAB, Attacker) == 0x60);
static_assert(offsetof(Clash_State_AAB, State) == 0xb8);
struct Clash_Object_AAB { std::uint8_t Unknown[0x2a0]; void* Animation; std::uint8_t Padding2a8[0xf8]; std::uint8_t Flags; };
static_assert(offsetof(Clash_Object_AAB, Animation) == 0x2a0);
static_assert(offsetof(Clash_Object_AAB, Flags) == 0x3a0);
struct Clash_Animation_AAB { std::uint8_t Unknown[0xb0]; void* Collection; };
static_assert(offsetof(Clash_Animation_AAB, Collection) == 0xb0);
}
namespace leaf {
void Update_Hero_Clash_AAB(void* self) {
    auto* clash = static_cast<Clash_State_AAB*>(self);
    bool reset = false, ready = false;
    if (clash->State == 4) {
        if (reimpl::original<bool (*)()>(0x1403223f0)()) return;
        reset = true;
    } else {
        void* first = clash->First;
        if (!first) reset = true;
        else {
            const auto group = gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(first));
            const auto* config = clash->Config;
            const std::int32_t* groups = first == clash->First ? config->FirstGroups : (first == clash->Second ? config->SecondGroups : nullptr);
            if (!groups || (group != groups[0] && group != groups[2] && group != groups[1])) reset = true;
            else {
                if ( ::gameobject::Object_Animation_State(clash->First) == 2) {
                    if ( ::gameobject::Object_Animation_State(clash->Second) != 2) return;
                    ready = true;
                } else {
                    void* animation = static_cast<Clash_Object_AAB*>(clash->First)->Animation;
                    void* clip = reinterpret_cast<void*>(::tiny::Get_Qword_Field<0xb8>(animation));
                    // signature from call site 1406ad315: rcx clip, rdx vtable
                    // scratch; EAX is converted from a signed frame count.
                    using Frames = std::int32_t (*)(void*);
                    const auto frames = (*static_cast<Frames**>(clip))[5](clip);
                    const float elapsed = Gated_Float_Or_Minus1(static_cast<Clash_Object_AAB*>(clash->First)->Animation);
                    const float ratio = elapsed / static_cast<float>(frames);
                    const float clamped = _mm_cvtss_f32(_mm_max_ss(_mm_setzero_ps(), _mm_min_ss(_mm_set_ss(1.0f), _mm_set_ss(ratio))));
                    if (!(clamped >= (0x1.99999ap-1f))) return;
                }
                if (!clash->Applied) {
                    if (clash->Attacker) {
                        const float strength = clash->Attacker == clash->First ? clash->FirstStrength : clash->SecondStrength;
                        const float damage = strength * clash->Config->DamageScale + clash->Config->BaseDamage;
                        const float multiplier = reimpl::original<float (*)(void*, void*)>(0x140480ed0)(clash->Config, static_cast<Ability_Object_AAB*>(clash->Target)->Type);
                        const auto rounded = Round_Float_To_Int(damage * multiplier);
                        Take_Damage_ZT(clash->Attacker, 1, static_cast<float>(rounded), clash->Target, nullptr, nullptr, nullptr, 0, 0, 0xffffffff, 0, nullptr, 0, nullptr);
                        if (static_cast<Clash_Object_AAB*>(clash->Attacker)->Flags & 0x40) {
                            reimpl::original<void (*)(void*, void*)>(0x1406ac660)(self, clash->Target); return;
                        }
                    }
                    clash->Applied = 1;
                }
                if (!ready) return;
            }
        }
    }
    (void)reset; // All remaining original paths enter the common state reset.
    clash->Applied = 0; clash->Target = nullptr; clash->Attacker = nullptr;
    std::uint32_t firstGroup = 0xffffffff, secondGroup = 0xffffffff;
    Select_Weighted_State_SQ(self, &firstGroup, &secondGroup);
    auto collection = [](void* object) { return static_cast<Clash_Animation_AAB*>(static_cast<Clash_Object_AAB*>(object)->Animation)->Collection; };
    const auto count = static_cast<std::int32_t>(Pointer_Range_Count(collection(clash->First), static_cast<std::int32_t>(firstGroup)));
    if (count != static_cast<std::int32_t>(Pointer_Range_Count(collection(clash->Second), static_cast<std::int32_t>(secondGroup)))) return;
    const auto index = count ? foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), 0, static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1)) : 0;
    void* firstClip = Slot_Pointer_At_Or_Null(collection(clash->First), static_cast<std::int32_t>(firstGroup), static_cast<std::uint32_t>(index));
    void* secondClip = Slot_Pointer_At_Or_Null(collection(clash->Second), static_cast<std::int32_t>(secondGroup), static_cast<std::uint32_t>(index));
    if (!firstClip || !secondClip) return;
    // signature from call sites 1406ad525/1406ad530: rcx clip,
    // rdx vtable scratch; EAX frame count. Slots 7 below return XMM0.
    using Frames = std::int32_t (*)(void*);
    const auto secondFrames = (*static_cast<Frames**>(secondClip))[5](secondClip);
    if ((*static_cast<Frames**>(firstClip))[5](firstClip) != secondFrames) return;
    using Duration = float (*)(void*);
    const float duration = (*static_cast<Duration**>(firstClip))[7](firstClip);
    if (duration != (*static_cast<Duration**>(secondClip))[7](secondClip)) return;
    const float blend = (0x1.99999ap-4f), rate = (1.0f);
    Change_Object_Animation_YF(clash->First, static_cast<std::int32_t>(firstGroup), index, 0, blend, rate, 0, 0, 0, 0);
    Change_Object_Animation_YF(clash->Second, static_cast<std::int32_t>(secondGroup), index, 0, blend, rate, 0, 0, 0, 0);
    if (clash->State == 4) Play_Next_Hero_Clash_WJ();
}
REIMPL_REPLACE(0x1406ad230, leaf::Update_Hero_Clash_AAB);
}

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
namespace {
struct Ion_Type_AAB { std::uint8_t Unknown[0xe6]; std::uint8_t TerrainDamage; std::uint8_t Paddinge7[0x1da5]; std::int32_t Enabled; float Radius; };
static_assert(offsetof(Ion_Type_AAB, TerrainDamage) == 0xe6);
static_assert(offsetof(Ion_Type_AAB, Enabled) == 0x1e8c);
static_assert(offsetof(Ion_Type_AAB, Radius) == 0x1e90);
struct Ion_Object_AAB { std::uint8_t Unknown[0x333]; std::int8_t Team; };
static_assert(offsetof(Ion_Object_AAB, Team) == 0x333);
struct Ion_Data_AAB { std::uint8_t Unknown[0x2a4]; std::uint8_t Timed; };
static_assert(offsetof(Ion_Data_AAB, Timed) == 0x2a4);
struct Ion_Terrain_AAB { std::uint8_t Unknown[0x204]; std::int32_t Enabled; };
static_assert(offsetof(Ion_Terrain_AAB, Enabled) == 0x204);
struct Ion_Player_AAB { std::uint8_t Unknown[0x4c]; std::int32_t Id; };
static_assert(offsetof(Ion_Player_AAB, Id) == 0x4c);
// Import names checked in the PE import directory at these IAT addresses.
void* Process_Heap_AAB() { return (*reimpl::at<void* (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void Free_Ion_Vector_AAB(DynamicVectorClass<void*>* vector) {
    if (!vector->Vector) return;
    if (vector->IsAllocated) (*reimpl::at<std::int32_t (*)(void*, std::uint32_t, void*)>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap_AAB(), 0, vector->Vector);
    else game_stl::Game_Delete(vector->Vector, 0);
}
}
namespace leaf {
void Apply_Radial_Ion_Stun_AAB(void* self, void* type) {
    if (!type || !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type), 8, -1)) return;
    auto* owner = static_cast<Behavior_Owner_AAB*>(self);
    if (!owner->Object || static_cast<Ability_Object_AAB*>(owner->Object)->Type != type) return;
    const float radius = static_cast<Ion_Type_AAB*>(type)->Radius;
    void* game = *engine::modes::Manager_Field<void*,0x38>();
    std::int32_t mode = *engine::modes::Manager_Field<std::int32_t,0x1c>();
    using Mode = std::int32_t (*)(void*);
    // signature from call site 1404cbc37: rcx game, EAX mode.
    if (game) { mode = (*static_cast<Mode**>(game))[28](game); game = *engine::modes::Manager_Field<void*,0x38>(); }
    void* terrain = nullptr;
    if (mode == 1 && game) {
        // signature from call sites 1404cbc51/1404cbc62: only rcx;
        // rdx in the second is vtable scratch. Both return pointers.
        using Get = void* (*)(void*);
        void* tactical = (*static_cast<Get**>(game))[32](game);
        if (tactical) terrain = engine::graphics::Scene_Root<void*>((*static_cast<Get**>(tactical))[15](tactical));
    }
    if (!(radius > 0.0f) || !static_cast<Ion_Type_AAB*>(type)->Enabled) return;
    DynamicVectorClass<void*> players;
    engine::players::Install_Player_Vector(&players,0x1408159c8); // DynamicVectorClass<PlayerClass*> RTTI.
    players.IsAllocated = -1;
    players.Vector = static_cast<void**>((*reimpl::at<void* (*)(void*, std::uint32_t, std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_AAB(), 0, 0x40));
    players.ActiveCount = 0; players.VectorMax = 8;
    Collect_Players_With_Flag_BT(::players::Primary_Field<void>(), static_cast<Ability_Object_AAB*>(owner->Object)->OwnerId, &players);
    for (std::int32_t i = 0; i < players.ActiveCount; ++i) {
        const Position_AAB position = static_cast<Ability_Object_AAB*>(owner->Object)->Position;
        const auto player = static_cast<Ion_Player_AAB*>(players.Vector[i])->Id;
        void* result = Query_Radius_Objects_VY((*engine::modes::Manager_Field<Game_State_AAB*,0x38>())->Registry, -1, player,
            reinterpret_cast<const float*>(&position), radius, 0x7fffffff, 0);
        if (!result) continue;
        DynamicVectorClass<void*> objects;
        Copy_Pointer_Vector_BS(&objects, result);
        const std::int32_t count = objects.ActiveCount;
        void** first = objects.Vector;
        for (std::int32_t j = 0; j < count; ++j) {
            void* object = first[j];
            // signature from call sites 1404cbe0c/1404cbe33: rcx object,
            // edx interface id. Pointer results; slot 86 below returns AL.
            using Query = void* (*)(void*, std::uint32_t);
            bool immune = false;
            if (object && static_cast<Ion_Object_AAB*>(object)->Team != -1) {
                void* component = (*static_cast<Query**>(object))[2](object, 1);
                if (component) {
                    // signature from call site 1404cbe1a: rcx component,
                    // rdx is vtable scratch, AL tested.
                    using Flag = bool (*)(void*);
                    immune = (*static_cast<Flag**>(component))[86](component);
                }
            }
            if (immune) continue;
            // The original's null-object branch enters this dereference too.
            void* ion = (*static_cast<Query**>(object))[2](object, 0x45);
            if (ion) Apply_Ion_Stun_ZT(ion, object, type);
            auto* unit = static_cast<Ability_Object_AAB*>(object);
            auto* data = static_cast<Ion_Data_AAB*>(unit->AbilityData);
            if (data && data->Timed) Begin_Timed_Effect_UQ(object, (0x1.333334p-2f));
            if (!terrain || !static_cast<Ion_Type_AAB*>(unit->Type)->TerrainDamage) continue;
            const Position_AAB point = unit->Position;
            const float height = Terrain_Bilinear_Height_CE(terrain, point.X, point.Y);
            const float sample = Query_Terrain_Height_KU(terrain, reinterpret_cast<const float*>(&point));
            if (static_cast<Ion_Terrain_AAB*>(terrain)->Enabled && sample - *reimpl::at<float>(0x1408007c0) > height)
                Take_Damage_ZT(object, 1, (0x1.e847ep+19f), nullptr, nullptr, nullptr, nullptr,
                    0, 1, static_cast<std::uint32_t>(static_cast<Ability_Object_AAB*>(owner->Object)->OwnerId), 0, nullptr, 0, nullptr);
        }
        // The original caches the buffer before the object loop.
        objects.Vector = first;
        Free_Ion_Vector_AAB(&objects);
    }
    engine::players::Install_Player_Vector(&players,0x1408159c8);
    Free_Ion_Vector_AAB(&players);
}
REIMPL_REPLACE(0x1404cbbb0, leaf::Apply_Radial_Ion_Stun_AAB);
}

#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
namespace {
struct Script_Config_AAB { std::uint8_t Unknown[0x4c]; std::int32_t Key; std::uint8_t Padding50[0x280]; std::int32_t Count; };
static_assert(offsetof(Script_Config_AAB, Key) == 0x4c);
static_assert(offsetof(Script_Config_AAB, Count) == 0x2d0);
struct Script_Names_AAB { std::uint8_t Unknown[0x28]; game_stl::String* Names; };
static_assert(offsetof(Script_Names_AAB, Names) == 0x28);
struct Script_Definition_AAB { std::uint8_t Unknown[0x28]; Script_Config_AAB* Config; Script_Names_AAB* Strings; };
static_assert(offsetof(Script_Definition_AAB, Config) == 0x28);
static_assert(offsetof(Script_Definition_AAB, Strings) == 0x30);
struct Script_Mode_AAB { std::uint8_t Unknown[0x28]; Script_Definition_AAB* Definition; std::uint8_t Padding30[4]; std::int32_t Index; };
static_assert(offsetof(Script_Mode_AAB, Definition) == 0x28);
static_assert(offsetof(Script_Mode_AAB, Index) == 0x34);
struct Script_Link_AAB { std::uint8_t Unknown[0x28]; Script_Mode_AAB* Mode; };
static_assert(offsetof(Script_Link_AAB, Mode) == 0x28);
struct Script_State_AAB { std::uint8_t Unknown[0x38]; Script_Link_AAB* Link; std::uint8_t Padding40[0x48]; game_stl::Vector<std::uint64_t> Units; };
static_assert(offsetof(Script_State_AAB, Link) == 0x38);
static_assert(offsetof(Script_State_AAB, Units) == 0x88);
struct Persistent_Map_AAB { std::uint8_t Unknown[0x40]; std::uint8_t Map[0x10]; };
static_assert(offsetof(Persistent_Map_AAB, Map) == 0x40);
struct Persistent_Node_AAB { std::uint8_t Unknown[0x28]; std::int32_t Count; };
static_assert(offsetof(Persistent_Node_AAB, Count) == 0x28);
}
namespace leaf {
std::uint8_t Initialize_Mode_Script_AAB(void* self) {
    auto* state = static_cast<Script_State_AAB*>(self);
    const std::int32_t index = state->Link->Mode->Index;
    if (state->Units.Last != state->Units.First) state->Units.Last = state->Units.First;
    bool resize = false;
    std::uint64_t count = 0;
    if (Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
        count = static_cast<std::uint64_t>(static_cast<std::int64_t>(state->Link->Mode->Definition->Config->Count)); resize = true;
    } else {
        auto* persistent = static_cast<Persistent_Map_AAB*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(), *engine::modes::Manager_Field<void*,0x38>()));
        if (persistent) {
            const std::int32_t key = state->Link->Mode->Definition->Config->Key;
            alignas(8) std::uint8_t result[0x10];
            auto* found = static_cast<Persistent_Node_AAB**>(Insert_Persistent_Units_QP(persistent->Map, result, &key));
            if (reinterpret_cast<std::uintptr_t>(*found) + 0x18 != 0) {
                count = static_cast<std::uint64_t>(static_cast<std::int64_t>((*found)->Count)); resize = true;
            }
        }
    }
    if (resize) {
        const std::uint64_t size = state->Units.size();
        if (count < size) state->Units.Last = state->Units.First + count;
        else if (count > size) {
            if (count > state->Units.capacity()) { const std::uint64_t zero = 0; Grow_Qwords_Fill_TA(&state->Units, count, &zero); }
            else { std::memset(state->Units.Last, 0, static_cast<std::size_t>(count - size) * 8); state->Units.Last += count - size; }
        }
    }
    auto* definition = state->Link->Mode->Definition;
    auto* name = definition->Strings->Names + index;
    if (name->Size) return static_cast<std::uint8_t>(FreeStore_Load_Script_ZY(self, name->c_str(), 0));
    // Empty-name RET leaves the definition pointer in RAX; preserve its AL.
    // The nonempty path tail-forwards the loader's byte result.
    return static_cast<std::uint8_t>(reinterpret_cast<std::uintptr_t>(definition));
}
REIMPL_REPLACE(0x1404d3a80, leaf::Initialize_Mode_Script_AAB);

// Callback installed at 14004bc61 and invoked as void() at 1401c1cdb.
void Reset_Command_Selection_AAB() {
    Reset_Command_Mode_ZW(engine::ui::HUD_Field<void,0x0>());
    void* game = *engine::modes::Manager_Field<void*,0x38>();
    if (game) {
        // signature from call sites 14003785f/1400378b1: rcx game, AL
        // compared with exactly 1. Slots 61 return a pointer.
        using Flag = std::uint8_t (*)(void*);
        const auto tactical = (*static_cast<Flag**>(game))[30](game);
        game = *engine::modes::Manager_Field<void*,0x38>();
        if (tactical == 1) {
            using Get = void* (*)(void*);
            void* camera = (*static_cast<Get**>(game))[61](game);
            tiny::Store_Byte_Field<0x10d,0>(camera);
            game = *engine::modes::Manager_Field<void*,0x38>();
            camera = (*static_cast<Get**>(game))[61](game);
            tiny::Store_Byte_Field<0x10c,0>(camera);
        } else if (game && (*static_cast<Flag**>(game))[31](game) == 1)
            tiny::Store_Byte_Field<0x48,0>(engine::graphics::Galactic_Camera<void>());
    }
    Clear_Selection_Notify_UP(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0, 0, 0);
}
REIMPL_REPLACE(0x140037840, leaf::Reset_Command_Selection_AAB);
}

#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include <cstdio>
namespace {
struct Scoped_String_AAB {
    game_stl::String Value;
    Scoped_String_AAB() { game_stl::Construct_Empty(&Value); }
    ~Scoped_String_AAB() { game_stl::Tidy(&Value); }
    void Fixed32(std::uintptr_t address, std::uint64_t count) {
        Value.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
        Value.Size = count; Value.Capacity = 0x1f;
        std::memcpy(Value.Pointer, reimpl::at<const char>(address), static_cast<std::size_t>(count));
        Value.Pointer[count] = 0;
    }
};
struct Scoped_WString_AAB {
    game_stl::WString Value;
    Scoped_WString_AAB() { Value.Buffer[0] = 0; Value.Size = 0; Value.Capacity = 7; }
    ~Scoped_WString_AAB() { game_stl::Tidy(&Value); }
};
struct Text_Node_AAB {
    Text_Node_AAB *Left, *Parent, *Right;
    std::uint16_t Flags; std::uint8_t Padding1a[6]; game_stl::String Text;
};
static_assert(sizeof(Text_Node_AAB) == 0x40);
static_assert(offsetof(Text_Node_AAB, Left) == 0);
static_assert(offsetof(Text_Node_AAB, Parent) == 8);
static_assert(offsetof(Text_Node_AAB, Right) == 0x10);
static_assert(offsetof(Text_Node_AAB, Flags) == 0x18);
static_assert(offsetof(Text_Node_AAB, Text) == 0x20);
struct Text_Tree_AAB { Text_Node_AAB* Head; std::uint64_t Size; };
static_assert(offsetof(Text_Tree_AAB, Head) == 0);
static_assert(offsetof(Text_Tree_AAB, Size) == 8);
struct Tree_Hint_AAB { std::uint64_t Location[2]; std::uint8_t Found; std::uint8_t Padding[7]; };
static_assert(sizeof(Tree_Hint_AAB) == 0x18);
static_assert(offsetof(Tree_Hint_AAB, Location) == 0);
static_assert(offsetof(Tree_Hint_AAB, Found) == 0x10);
}
namespace leaf {
void Initialize_Text_Validation_AAB() {
    if (*reimpl::at<std::uint8_t>(0x140a625f0) == 1) return;
    *engine::ui::Primary_GUI_Field<std::uint8_t,0x12f1>() = 0;
    void* manager = engine::ui::Primary_GUI_Field<void,0>();
    auto& dialog = *reimpl::at<std::uint32_t>(0x140a12238);
    { Scoped_String_AAB name; name.Fixed32(0x140818740, 0x1a);
      dialog = Create_Named_Dialog_UZ(manager, &name.Value, reimpl::at<void>(0x140120a00), 0, 1, 1.0f, 1); }
    { Scoped_String_AAB name; name.Fixed32(0x1407ffb28, 0x17);
      Set_Gadget_Visible_NY(manager, static_cast<std::int32_t>(dialog), reinterpret_cast<const std::string*>(&name.Value), 0); }
    for (const auto address : {0x140816cf0ull, 0x140816d10ull}) {
        Scoped_String_AAB name; name.Fixed32(address, address == 0x140816cf0 ? 0x19 : 0x1d);
        Dispatch_Gadget_Flag21_BS(manager, static_cast<std::int32_t>(dialog), reinterpret_cast<const std::string*>(&name.Value), 0);
    }
    for (const auto address : {0x140816cf0ull, 0x140816d10ull}) {
        Scoped_String_AAB name; name.Fixed32(address, address == 0x140816cf0 ? 0x19 : 0x1d);
        engine::ui::Set_Named_Listbox_Visible_Count(manager, static_cast<std::int32_t>(dialog), &name.Value, 0);
    }
    {
        Scoped_WString_AAB text;
        Assign_Wide_Text_TC(&text.Value, L"TextID", 6);
        Scoped_String_AAB name; name.Fixed32(0x140816d40, 0x16);
        const float* color = static_cast<const float*>(engine::graphics::Palette_Color(1));
        Set_Gadget_Text_Color_By_Name_BS(manager, static_cast<std::int32_t>(dialog), reinterpret_cast<const std::string*>(&name.Value), reinterpret_cast<const std::wstring*>(&text.Value), color);
    }
    {
        Scoped_WString_AAB text;
        Assign_Wide_Text_TC(&text.Value, L"SFX", 3);
        Scoped_String_AAB name; Assign_String_TA(&name.Value, "IDC_CURR_SFX_STATIC", 0x13);
        const float* color = static_cast<const float*>(engine::graphics::Palette_Color(1));
        Set_Gadget_Text_Color_By_Name_BS(manager, static_cast<std::int32_t>(dialog), reinterpret_cast<const std::string*>(&name.Value), reinterpret_cast<const std::wstring*>(&text.Value), color);
    }
    for (const auto address : {0x140a625f8ull, 0x140a62600ull}) {
        void* tree = game_stl::Game_New(0x30); if (tree) tree = Init_Tree_Header(tree);
        *reimpl::at<void*>(address) = tree;
    }
    localization::Load_File(*reimpl::at<void*>(0x140a625f8), 0, reimpl::at<const char>(0x140800a50));
    localization::Load_File(*reimpl::at<void*>(0x140a62600), 0, reimpl::at<const char>(0x140800a50));
    *reimpl::at<std::uint32_t>(0x140a12240) = 0;
    *reimpl::at<std::uint8_t>(0x140a625f1) = 1;
    for (const auto address : {0x140816cf0ull, 0x140816d10ull}) {
        Scoped_String_AAB name; Assign_String_TA(&name.Value, reimpl::at<const char>(address), address == 0x140816cf0 ? 0x19 : 0x1d);
        Dispatch_Gadget_Flag21_BS(manager, static_cast<std::int32_t>(dialog), reinterpret_cast<const std::string*>(&name.Value), address == 0x140816d10 ? 1 : 0);
    }
    auto* tree = reimpl::at<Text_Tree_AAB>(0x140a62608);
    auto* head = tree->Head;
    Erase_String_Tree40_VL(reinterpret_cast<std::uintptr_t>(tree), reinterpret_cast<std::uintptr_t>(tree), head->Parent);
    head->Parent = head; head->Left = head; head->Right = head; tree->Size = 0;
    auto* archives = reimpl::at<DynamicVectorClass<std::int32_t>>(0x140a12248);
    for (std::int32_t i = 0; i < 11; ++i) {
        if (i == localization::Current_As<std::int32_t>()) continue;
        const auto id = Add_Megafile_Name_US(The_Archive_Manager(), reimpl::at<const char*>(0x140a12270)[i], 0, 0);
        if (id == -1) continue;
        const std::int32_t capacity = archives->VectorMax;
        if (capacity <= archives->ActiveCount) {
            const std::int32_t increment = capacity / 10 < 10 ? 10 : capacity / 10;
            foundation::set_dword_vector_capacity(archives, static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(increment), 0, 1);
        }
        archives->Vector[archives->ActiveCount] = id; ++archives->ActiveCount;
    }
    std::FILE* file = reimpl::original<std::FILE* (*)(const char*, const char*)>(0x14078013c)(*reimpl::at<const char*>(0x140a12260), reimpl::at<const char>(0x140816dac));
    if (file) {
        char buffer[0x110];
        while (reimpl::original<char* (*)(char*, std::int32_t, std::FILE*)>(0x140780078)(buffer, 0x100, file)) {
            Scoped_String_AAB key; Scoped_WString_AAB text;
            for (std::int32_t i = 0; i < 0x100; ++i) if (buffer[i] == '\n' || !buffer[i]) { buffer[i] = 0; break; }
            if (!Find_Or_Add_Narrow_Localization_UR(*reimpl::at<void*>(0x140a625f8), buffer, &text.Value)) continue;
            Assign_String_TA(&key.Value, buffer, std::strlen(buffer));
            Tree_Hint_AAB hint;
            auto* result = static_cast<Tree_Hint_AAB*>(Find_Tree_Hint_QI(tree, &hint, tree->Head->Left, &key.Value));
            const Tree_Hint_AAB location = *result;
            if (!location.Found) {
                if (tree->Size == 0x3ffffffffffffff) Throw_Vector_Too_Long_RZ();
                auto* node = static_cast<Text_Node_AAB*>(game_stl::Game_New(0x40));
                try { Copy_String_Construct(&node->Text, &key.Value); }
                catch (...) { game_stl::Game_Delete(node, 0x40); throw; }
                node->Left = tree->Head; node->Parent = tree->Head; node->Right = tree->Head; node->Flags = 0;
                Insert_Tree_Node_QI(tree, location.Location, node);
            }
        }
        reimpl::original<std::int32_t (*)(std::FILE*)>(0x14077ff48)(file);
    }
    Populate_Language_List_TV(); Refresh_Text_Id_List_ZT();
    *reimpl::at<std::uint8_t>(0x140a625f0) = 1;
    *reimpl::at<std::uint32_t>(0x140a625f4) = 0;
    *reimpl::at<std::int32_t>(0x140a1223c) = -1;
    Refresh_Text_Selection_VC();
}
REIMPL_REPLACE(0x14011fc60, leaf::Initialize_Text_Validation_AAB);
}

#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
namespace {
struct Command_Node_AAB {
    Command_Node_AAB *Left, *Parent, *Right;
    std::uint8_t Color, Nil; std::uint8_t Padding1a[6]; std::uint32_t Key;
    std::uint8_t Padding24[4]; void* Value;
};
static_assert(sizeof(Command_Node_AAB) == 0x30);
static_assert(offsetof(Command_Node_AAB, Left) == 0);
static_assert(offsetof(Command_Node_AAB, Parent) == 8);
static_assert(offsetof(Command_Node_AAB, Right) == 0x10);
static_assert(offsetof(Command_Node_AAB, Color) == 0x18);
static_assert(offsetof(Command_Node_AAB, Nil) == 0x19);
static_assert(offsetof(Command_Node_AAB, Key) == 0x20);
static_assert(offsetof(Command_Node_AAB, Value) == 0x28);
struct Command_File_Node_AAB {
    Command_File_Node_AAB *Left, *Parent, *Right;
    std::uint8_t Color, Nil; std::uint8_t Padding1a[6]; std::uint32_t Key;
    std::uint8_t Padding24[4]; game_stl::String Name; std::uint64_t Timestamp;
};
static_assert(sizeof(Command_File_Node_AAB) == 0x50);
static_assert(offsetof(Command_File_Node_AAB, Left) == 0);
static_assert(offsetof(Command_File_Node_AAB, Parent) == 8);
static_assert(offsetof(Command_File_Node_AAB, Right) == 0x10);
static_assert(offsetof(Command_File_Node_AAB, Color) == 0x18);
static_assert(offsetof(Command_File_Node_AAB, Nil) == 0x19);
static_assert(offsetof(Command_File_Node_AAB, Key) == 0x20);
static_assert(offsetof(Command_File_Node_AAB, Name) == 0x28);
static_assert(offsetof(Command_File_Node_AAB, Timestamp) == 0x48);
template<class Node> struct Command_Tree_AAB { Node* Head; std::uint64_t Size; };
static_assert(offsetof(Command_Tree_AAB<Command_Node_AAB>, Head) == 0);
static_assert(offsetof(Command_Tree_AAB<Command_Node_AAB>, Size) == 8);
struct Command_Location_AAB { void* Parent; std::uint32_t Left; std::uint32_t Padding; };
static_assert(offsetof(Command_Location_AAB, Parent) == 0);
static_assert(offsetof(Command_Location_AAB, Left) == 8);
template<class Node, class Allocate> Node* Command_Find_Or_Insert_AAB(Command_Tree_AAB<Node>* tree, std::uint32_t key, Allocate allocate) {
    auto* head = tree->Head; auto* node = head->Parent; auto* lower = head;
    Command_Location_AAB location; location.Parent = node; location.Left = 0;
    while (!node->Nil) {
        location.Parent = node; location.Left = key <= node->Key;
        if (location.Left) { lower = node; node = node->Left; } else node = node->Right;
    }
    if (!lower->Nil && key >= lower->Key) return lower;
    Node* created = allocate();
    created->Key = key; created->Left = head; created->Parent = head; created->Right = head;
    created->Color = 0; created->Nil = 0;
    return static_cast<Node*>(leaf::Insert_Tree_Node_QI(tree, &location, created));
}
// CommandBarClass fields observed in this initializer. Handle entries retain
// the argument order used by the disassembly, including p27/p28's swap.
struct Command_Bar_AAB {
    std::uint8_t Unknown[0x59c]; std::uint32_t Mode;
    std::uint8_t Padding5a0[0x68]; std::uint8_t Ready;
    std::uint8_t Padding609[7]; game_stl::String XMLName;
    Command_Tree_AAB<Command_Node_AAB> Settings, Components;
    std::uint8_t Padding650[0x20]; Command_Tree_AAB<Command_File_Node_AAB> Files;
    std::uint8_t Padding680[0x938]; void* Scene1; void* Camera1; void* Scene2; void* Camera2; void* Scene3; void* Camera3;
    std::uintptr_t Parameter3; void* Overlay;
    std::uint8_t Paddingff8[0x24]; Position_AAB SceneOffset;
    std::uint8_t Padding1028[0x1120]; std::uint32_t Viewport;
    std::uint8_t Padding214c[0x5bc]; game_stl::String Text1, Text2, Text3;
    std::uint8_t Padding2768[0x60]; std::uintptr_t Handles[31];
};
static_assert(offsetof(Command_Bar_AAB, Mode) == 0x59c);
static_assert(offsetof(Command_Bar_AAB, Ready) == 0x608);
static_assert(offsetof(Command_Bar_AAB, XMLName) == 0x610);
static_assert(offsetof(Command_Bar_AAB, Settings) == 0x630);
static_assert(offsetof(Command_Bar_AAB, Components) == 0x640);
static_assert(offsetof(Command_Bar_AAB, Files) == 0x670);
static_assert(offsetof(Command_Bar_AAB, Scene1) == 0xfb8);
static_assert(offsetof(Command_Bar_AAB, Camera1) == 0xfc0);
static_assert(offsetof(Command_Bar_AAB, Scene2) == 0xfc8);
static_assert(offsetof(Command_Bar_AAB, Camera2) == 0xfd0);
static_assert(offsetof(Command_Bar_AAB, Scene3) == 0xfd8);
static_assert(offsetof(Command_Bar_AAB, Camera3) == 0xfe0);
static_assert(offsetof(Command_Bar_AAB, Parameter3) == 0xfe8);
static_assert(offsetof(Command_Bar_AAB, Overlay) == 0xff0);
static_assert(offsetof(Command_Bar_AAB, SceneOffset) == 0x101c);
static_assert(offsetof(Command_Bar_AAB, Viewport) == 0x2148);
static_assert(offsetof(Command_Bar_AAB, Text1) == 0x2708);
static_assert(offsetof(Command_Bar_AAB, Text2) == 0x2728);
static_assert(offsetof(Command_Bar_AAB, Text3) == 0x2748);
static_assert(offsetof(Command_Bar_AAB, Handles) == 0x27c8);
template<class Node> Node* Next_Command_Node_AAB(Node* node) {
    if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;}
    else{auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
    return node;
}
struct Command_Settings_Holder_AAB {
    void* Value=nullptr;
    explicit Command_Settings_Holder_AAB(void* cursor) {
        void* raw=game_stl::Game_New(0x3e8);
        try{Value=leaf::Construct_Command_Settings_WK(raw,cursor);}
        catch(...){game_stl::Game_Delete(raw,0x3e8);throw;}
    }
    ~Command_Settings_Holder_AAB(){if(Value){leaf::Destroy_String_Settings_LS(Value);game_stl::Game_Delete(Value,0x3e8);}}
};
struct Command_Database_Stage_AAB {
    Command_Tree_AAB<Command_Node_AAB> Settings{};
    Command_Tree_AAB<Command_File_Node_AAB> Files{};
    game_stl::String Name;
    Command_Database_Stage_AAB(){
        game_stl::Construct_Empty(&Name);
        Settings.Head=static_cast<Command_Node_AAB*>(game_stl::Game_New(0x30));
        std::memset(Settings.Head,0,0x30);Settings.Head->Left=Settings.Head->Parent=Settings.Head->Right=Settings.Head;Settings.Head->Color=Settings.Head->Nil=1;
        try{Files.Head=static_cast<Command_File_Node_AAB*>(game_stl::Game_New(0x50));}
        catch(...){game_stl::Game_Delete(Settings.Head,0x30);throw;}
        std::memset(Files.Head,0,0x50);Files.Head->Left=Files.Head->Parent=Files.Head->Right=Files.Head;Files.Head->Color=Files.Head->Nil=1;
    }
    ~Command_Database_Stage_AAB(){
        auto erase=[](auto&& recurse,Command_Node_AAB* node)->void {
            if(node->Nil)return;recurse(recurse,node->Left);recurse(recurse,node->Right);
            if(node->Value){leaf::Destroy_String_Settings_LS(node->Value);game_stl::Game_Delete(node->Value,0x3e8);}
            game_stl::Game_Delete(node,0x30);
        };
        erase(erase,Settings.Head->Parent);game_stl::Game_Delete(Settings.Head,0x30);
        foundation::Erase_String_Tree50(&Files,&Files,Files.Head->Parent);game_stl::Game_Delete(Files.Head,0x50);game_stl::Tidy(&Name);
    }
    Command_Node_AAB* Record(std::uint32_t key){return Command_Find_Or_Insert_AAB(&Settings,key,[]{auto* p=static_cast<Command_Node_AAB*>(game_stl::Game_New(0x30));p->Value=nullptr;return p;});}
    Command_File_Node_AAB* File(std::uint32_t key){return Command_Find_Or_Insert_AAB(&Files,key,[]{auto* p=static_cast<Command_File_Node_AAB*>(game_stl::Game_New(0x50));game_stl::Construct_Empty(&p->Name);p->Timestamp=0;return p;});}
};
struct Command_Document_AAB {engine_xml::Document Value;~Command_Document_AAB(){engine_xml::Clear(Value);}};
void Setup_Command_Scene_AAB(void*& scene, void*& camera) {
    // Keep both constructed owners local until the actual scene/camera binding
    // and translation succeed. Constructor failures retain no raw allocations.
    struct Reference {
        void* Value=nullptr;
        ~Reference(){if(Value)engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(Value));}
    } pendingScene,pendingCamera;
    void* raw=game_stl::Game_New(0x140);
    try{pendingScene.Value=leaf::Construct_Rts_Scene_US(raw);}catch(...){game_stl::Game_Delete(raw,0x140);throw;}
    static_cast<RefCountClass*>(pendingScene.Value)->AddRef();
    raw=game_stl::Game_New(0x48);
    try{pendingCamera.Value=leaf::Construct_Camera_BT(raw);}catch(...){game_stl::Game_Delete(raw,0x48);throw;}
    static_cast<RefCountClass*>(pendingCamera.Value)->AddRef();
    leaf::RtsSceneClass_Set_Camera_OZ(pendingScene.Value,pendingCamera.Value);
    const float translation[3]{60.0f,0.0f,10.0f};leaf::Translate_Camera_Local_BT(pendingCamera.Value,translation);
    if(scene){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(scene));scene=nullptr;}
    if(camera){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(camera));camera=nullptr;}
    scene=pendingScene.Value;pendingScene.Value=nullptr;camera=pendingCamera.Value;pendingCamera.Value=nullptr;
}
}
namespace leaf {
bool Load_Command_Settings_AAB(void* self,const game_stl::String* filename,std::uint8_t refresh) {
    auto& bar=*static_cast<Command_Bar_AAB*>(self);
    // Parsing, timestamps and all deep assignments stage together. Runtime
    // components borrow settings addresses, so refresh commits into those owners.
    Command_Database_Stage_AAB stage;
    Assign_String_TA(&stage.Name,filename->c_str(),filename->Size);
    if(refresh){
        for(auto* p=bar.Files.Head->Left;p!=bar.Files.Head;p=Next_Command_Node_AAB(p)){
            auto* out=stage.File(p->Key);Assign_String_TA(&out->Name,p->Name.c_str(),p->Name.Size);out->Timestamp=p->Timestamp;
        }
        for(auto* p=bar.Settings.Head->Left;p!=bar.Settings.Head;p=Next_Command_Node_AAB(p)){
            auto* out=stage.Record(p->Key);
            if(p->Value){Command_Settings_Holder_AAB copy(nullptr);
                static_cast<std::uint8_t*>(copy.Value)[0x3e6]=static_cast<const std::uint8_t*>(p->Value)[0x3e6];
                Assign_Settings_Record_UG(copy.Value,p->Value);out->Value=copy.Value;copy.Value=nullptr;}
        }
    }else{
        Command_Document_AAB manifest;
        if(static_cast<std::int32_t>(engine_xml::Load(manifest.Value,std::string(filename->c_str(),filename->Size),true))<0)return false;
        do{
            std::string text;engine_xml::Text(&manifest.Value,&text);
            const std::string path=".\\Data\\XML\\"+text;
            FileClass file(path);if(!file.Open(0,false)){Debug_Printf("Error: Unable to open listed XML file '%s'\012",path.c_str());return false;}
            const auto key=crc32_bytes_Entry(path.data(),static_cast<std::uint32_t>(path.size()),0);
            auto* out=stage.File(key);Assign_String_TA(&out->Name,text.data(),text.size());out->Timestamp=file.Get_Date_Time();
        }while(engine_xml::Next(&manifest.Value)==0);
    }
    for(auto* p=stage.Files.Head->Left;p!=stage.Files.Head;p=Next_Command_Node_AAB(p)){
        const std::string path=std::string(".\\Data\\XML\\")+std::string(p->Name.c_str(),p->Name.Size);
        FileClass file(path);if(!file.Open(0,false))return false;const auto timestamp=file.Get_Date_Time();file.Close();
        if(refresh && timestamp<=p->Timestamp)continue;
        Command_Document_AAB document;
        if(static_cast<std::int32_t>(engine_xml::Load(document.Value,path,true))<0)return false;
        do{
            std::string name;engine_xml::Lookup(&document.Value,"Name",&name);foundation::Uppercase(name.data());
            const auto key=crc32_bytes_Entry(name.data(),static_cast<std::uint32_t>(name.size()),0);
            Command_Settings_Holder_AAB value(&document.Value);auto* out=stage.Record(key);
            if(refresh && out->Value)Assign_Settings_Record_UG(out->Value,value.Value);
            else{if(out->Value){Destroy_String_Settings_LS(out->Value);game_stl::Game_Delete(out->Value,0x3e8);}out->Value=value.Value;value.Value=nullptr;}
        }while(engine_xml::Next(&document.Value)==0);
        p->Timestamp=timestamp;
    }
    if(refresh){
        for(auto* p=bar.Settings.Head->Left;p!=bar.Settings.Head;p=Next_Command_Node_AAB(p)){
            auto* out=stage.Record(p->Key); // Already cloned; this lookup cannot allocate.
            if(p->Value && out->Value){
                auto* old=static_cast<std::uint8_t*>(p->Value);auto* incoming=static_cast<std::uint8_t*>(out->Value);
                for(std::size_t i=0;i<0x3e8;++i)std::swap(old[i],incoming[i]);
                std::swap(p->Value,out->Value);
            }
        }
    }
    std::swap(bar.Settings,stage.Settings);std::swap(bar.Files,stage.Files);std::swap(bar.XMLName,stage.Name);
    return true;
}
std::uint32_t Initialize_Command_Bar_AAB(void* self, const void* filename, std::uintptr_t p3, std::uintptr_t p4, std::uintptr_t p5, std::uintptr_t p6, std::uintptr_t p7, std::uintptr_t p8, std::uintptr_t p9, std::uintptr_t p10, std::uintptr_t p11, std::uintptr_t p12, std::uintptr_t p13, std::uintptr_t p14, std::uintptr_t p15, std::uintptr_t p16, std::uintptr_t p17, std::uintptr_t p18, std::uintptr_t p19, std::uintptr_t p20, std::uintptr_t p21, std::uintptr_t p22, std::uintptr_t p23, std::uintptr_t p24, std::uintptr_t p25, std::uintptr_t p26, std::uintptr_t p27, std::uintptr_t p28, std::uintptr_t p29, std::uintptr_t p30, std::uintptr_t p31, std::uintptr_t p32, std::uintptr_t p33, std::uintptr_t p34, std::uint8_t refresh) {
    auto* bar = static_cast<Command_Bar_AAB*>(self);
    const auto* name = static_cast<const game_stl::String*>(filename);
    Debug_Printf("Creating command bar components from XML database file %s...\012", name->c_str());
    // A failed earlier full initializer can leave components borrowing the
    // previous settings. Retire those borrowers before replacing full settings.
    engine::ui::Clear_Command_Models(self); // Drain staged/public scene borrowers before scene replacement.
    if(!refresh)engine::ui::Clear_Component_Payloads(self);
    if(!Load_Command_Settings_AAB(self,name,refresh))return 0;
    bar->SceneOffset = {-0.5f, -0.5f, 0.0f};
    Setup_Command_Scene_AAB(bar->Scene1, bar->Camera1);
    Setup_Command_Scene_AAB(bar->Scene2, bar->Camera2);
    Setup_Command_Scene_AAB(bar->Scene3, bar->Camera3);
    void* overlay = game_stl::Game_New(0xa8);try{overlay=Scene2dClass_Construct_RO(overlay);}catch(...){game_stl::Game_Delete(overlay,0xa8);throw;}try{if(bar->Overlay)engine::graphics::Delete_Scene2D(bar->Overlay,1);}catch(...){engine::graphics::Delete_Scene2D(overlay,1);throw;}bar->Overlay=overlay;
    Refresh_Tactical_Viewport_ZN(self, 1);
    auto* node = bar->Settings.Head->Left;
    while (node != bar->Settings.Head) {
        if (node->Value) {
            void* component = Create_Component_YP(node->Value);
            if (component) {
                try {
                const char* text = Text_CStr_Or_Null_Entry(component);
                const auto size = std::strlen(text);
                const auto key = crc32_bytes_Entry(Text_CStr_Or_Null_Entry(component), static_cast<std::uint32_t>(size), 0);
                auto* record = Command_Find_Or_Insert_AAB(&bar->Components, key, [&] {
                    if (bar->Components.Size == 0x555555555555555) Throw_Vector_Too_Long_RZ();
                    auto* created = static_cast<Command_Node_AAB*>(game_stl::Game_New(0x30)); created->Value = nullptr; return created;
                });
                if(record->Value)engine::ui::Destroy_Component(record->Value);
                record->Value = component;
                }catch(...){engine::ui::Destroy_Component(component);throw;}
            }
        }
        node=Next_Command_Node_AAB(node);
    }
    Resolve_Shell_References_SM(&bar->Components);
    engine::ui::Bind_Named_Metadata();
    bar->Parameter3 = p3;
    const std::uintptr_t handles[31] = {p6,p7,p8,p9,p10,p11,p12,p13,p14,p15,p16,p17,p18,p19,p20,p21,p22,p23,p24,p25,p26,p28,p27,p4,p29,p5,p30,p31,p32,p33,p34};
    std::memcpy(bar->Handles, handles, sizeof(handles));
    bar->Viewport = *engine::config::Game_Constants_Field<std::uint32_t,0x2a8>();
    bar->Mode = *player_profile::Field<std::uint8_t>(&PlayerProfileClass::TooltipDelayed) ? *engine::config::Game_Constants_Field<std::uint32_t,0x2b0>() : *engine::config::Game_Constants_Field<std::uint32_t,0x2ac>();
    Connect_Grid_Actions_KR(self);
    auto assign = [](game_stl::String* destination, const game_stl::String* source) { if (destination != source) Assign_String_TA(destination, source->c_str(), source->Size); };
    assign(&bar->Text1, engine::config::Game_Constants_Field<game_stl::String,0x12e0>());
    assign(&bar->Text2, engine::config::Game_Constants_Field<game_stl::String,0x1320>());
    assign(&bar->Text3, engine::config::Game_Constants_Field<game_stl::String,0x1360>());
    Create_Hero_Icons_YX(self);
    if (!engine::application::Base_Title()) Set_Corruption_Model_YZ(self, 0, 0, 0);
    bar->Ready = 1;
    return 1;
}
REIMPL_REPLACE(0x14030ae50, leaf::Initialize_Command_Bar_AAB);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
namespace {
// Intrusive object lists and effect ownership, from 1402b444a..1402b460c.
struct Effect_List_Node_AAB {
    void* Previous;
    Effect_List_Node_AAB* Next;
    void* Unknown10;
    void* ObjectIdentity;
};
static_assert(offsetof(Effect_List_Node_AAB, Next) == 8);
static_assert(offsetof(Effect_List_Node_AAB, ObjectIdentity) == 0x18);
struct Effect_Object_Type_AAB {
    std::uint8_t Unknown[0xe8];
    std::uint8_t AffectSelf;
    std::uint8_t UnknownE9[0x1648 - 0xe9];
    void* TargetEffects;
};
static_assert(offsetof(Effect_Object_Type_AAB, AffectSelf) == 0xe8);
static_assert(offsetof(Effect_Object_Type_AAB, TargetEffects) == 0x1648);
struct Effect_Data_AAB { std::uint8_t Unknown[8]; std::uint8_t Effects; };
static_assert(offsetof(Effect_Data_AAB, Effects) == 8);
struct Effect_Object_AAB {
    void* Vtable;
    std::uint8_t Unknown8[0x10];
    std::uint8_t Identity;
    std::uint8_t Unknown19[0x100 - 0x19];
    Effect_Data_AAB* Data;
    std::uint8_t Unknown108[0x298 - 0x108];
    Effect_Object_Type_AAB* Type;
};
static_assert(offsetof(Effect_Object_AAB, Identity) == 0x18);
static_assert(offsetof(Effect_Object_AAB, Data) == 0x100);
static_assert(offsetof(Effect_Object_AAB, Type) == 0x298);
struct Effect_Manager_AAB {
    std::uint8_t Unknown[0x40];
    Effect_List_Node_AAB Objects;
    std::uint8_t Unknown60[0x1c8 - 0x60];
    std::uint8_t Membership[8];
    Effect_List_Node_AAB OtherObjects;
    std::uint8_t Unknown1F0[0x63e - 0x1f0];
    std::uint8_t ApplyOtherEffects;
};
static_assert(offsetof(Effect_Manager_AAB, Objects) == 0x40);
static_assert(offsetof(Effect_Manager_AAB, Membership) == 0x1c8);
static_assert(offsetof(Effect_Manager_AAB, OtherObjects) == 0x1d0);
static_assert(offsetof(Effect_Manager_AAB, ApplyOtherEffects) == 0x63e);
Effect_Object_AAB* Effect_List_Object_AAB(Effect_List_Node_AAB* node) {
    return node->ObjectIdentity ? reinterpret_cast<Effect_Object_AAB*>(
        static_cast<std::uint8_t*>(node->ObjectIdentity) - offsetof(Effect_Object_AAB, Identity)) : nullptr;
}
}
namespace leaf {
void Update_Object_Target_Effects_AAB(void* self) {
    auto* manager = static_cast<Effect_Manager_AAB*>(self);
    std::int32_t outerIndex = 0;
    for (auto* node = manager->Objects.Next; node != &manager->Objects; node = node->Next, ++outerIndex) {
        auto* object = Effect_List_Object_AAB(node);
        Refresh_Object_Attachments_ZS(object);
        if (Type_Has_Special_Abilities_AA(object->Type)) {
            void* identity = object ? &object->Identity : nullptr;
            if (!Value_List_Contains(manager->Membership, identity)) {
                if (Attach_Intrusive_Membership_BP(manager->Membership, identity, 1)) {
                    // signature from call site 1402b4505: only RCX is defined
                    // after membership insertion; slot 0 result is ignored.
                    using Notify = void (*)(void*);
                    (*reinterpret_cast<Notify**>(object))[0](object);
                }
            }
            if (!*engine::modes::Manager_Field<std::uint8_t,0xb0>() && object && object->Data) {
                auto* effects = &object->Data->Effects;
                const auto affectSelf = object->Type->AffectSelf;
                std::int32_t innerIndex = 0;
                for (auto* inner = manager->Objects.Next; inner != &manager->Objects; inner = inner->Next) {
                    if (outerIndex >= 0 && innerIndex > outerIndex) break;
                    auto* target = Effect_List_Object_AAB(inner);
                    ++innerIndex;
                    if (target->Type->TargetEffects && target && (target != object || affectSelf))
                        Apply_Target_Effects_US(effects, target);
                }
            }
        }
        // 1402b459d reloads this flag even when the inner list is exhausted.
        if (manager->ApplyOtherEffects && !*engine::modes::Manager_Field<std::uint8_t,0xb0>() && object->Type->TargetEffects) {
            for (auto* other = manager->OtherObjects.Next; other != &manager->OtherObjects; other = other->Next) {
                auto* source = Effect_List_Object_AAB(other);
                if (source && source != object && source->Data)
                    Apply_Target_Effects_US(&source->Data->Effects, object);
            }
        }
    }
}
REIMPL_REPLACE(0x1402b4440, leaf::Update_Object_Target_Effects_AAB);
}
