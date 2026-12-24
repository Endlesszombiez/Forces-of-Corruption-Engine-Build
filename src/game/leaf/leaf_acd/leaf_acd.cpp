#include "game/leaf/leaf_ea/leaf_api_ea.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_ef/maximum_technology.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_jx/leaf_api_jx.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/modes/time_scale.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/gameplay_resources.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_acd/leaf_api_acd.hpp"

#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_acc/leaf_api_acc.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_mo/leaf_api_mo.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using I32 = std::int32_t;
using U8 = std::uint8_t;

// Partial GameModeClass layout. Field evidence: 0x1403639d0 and its direct
// callers LandModeClass::Update (0x1403bb440), GalacticModeClass::Update
// (0x1404b2ef0), SpaceModeClass::Update (0x1404d95a0).
struct Setup_ACD { U8 Pad00[0x30]; U8 Active; };
static_assert(offsetof(Setup_ACD, Active) == 0x30);
struct Speech_ACD { game_stl::String Name; I32 Id; };
static_assert(offsetof(Speech_ACD, Name) == 0);
static_assert(offsetof(Speech_ACD, Id) == 0x20);
struct Mode_ACD {
    game::GameModeVTable* VTable;
    U8 Pad08[8];
    I32 Frame;
    U8 Pad14[4];
    void* Registry;
    void* Secondary_Registry;
    void* Victory;
    void* Update_System;
    void* Bombing_Runs;
    void* Bombardment;
    U8 Pad48[0x52];
    U8 Environment_Dirty;
    U8 Pad9b[1];
    I32 Maximum_Technology;
    // The story system is embedded at +0xa0; only its address is used here.
    U8 Story_System[0xf0];
    I32 Visibility_Count;
    U8 Pad194[4];
    void** Visibility;
    U8 Pad1a0[8];
    std::uint64_t Palette_Version;
    U8 Pad1b0[0x40];
    Setup_ACD* Setup;
    U8 Pad1f8[0x38];
    float Scaled_Time;
    float Time_Scale;
    U8 Pad238[0x60];
    void* Expiring_Objects;
    void* Fogged_Models;
    U8 Pad2a8[8];
    U8 Timer_Active;
    U8 Pad2b1[3];
    I32 Timer;
    I32 Timer_Player;
    I32 Battle_Winner;
    I32 Battle_Loser;
    I32 Battle_Planet;
    I32 Battle_Mode;
    U8 Pad2cc[8];
    I32 Speech_Id;
    Speech_ACD* Speech;
    game_stl::String Movie;
    game_stl::String Subtitle;
    U8 Pad320[0x54];
    I32 Pending_Planet;
};
static_assert(offsetof(Mode_ACD, VTable) == 0);
static_assert(offsetof(Mode_ACD, Frame) == 0x10);
static_assert(offsetof(Mode_ACD, Registry) == 0x18);
static_assert(offsetof(Mode_ACD, Secondary_Registry) == 0x20);
static_assert(offsetof(Mode_ACD, Victory) == 0x28);
static_assert(offsetof(Mode_ACD, Update_System) == 0x30);
static_assert(offsetof(Mode_ACD, Bombing_Runs) == 0x38);
static_assert(offsetof(Mode_ACD, Bombardment) == 0x40);
static_assert(offsetof(Mode_ACD, Environment_Dirty) == 0x9a);
static_assert(offsetof(Mode_ACD, Maximum_Technology) == 0x9c);
static_assert(offsetof(Mode_ACD, Story_System) == 0xa0);
static_assert(offsetof(Mode_ACD, Visibility_Count) == 0x190);
static_assert(offsetof(Mode_ACD, Visibility) == 0x198);
static_assert(offsetof(Mode_ACD, Palette_Version) == 0x1a8);
static_assert(offsetof(Mode_ACD, Setup) == 0x1f0);
static_assert(offsetof(Mode_ACD, Scaled_Time) == 0x230);
static_assert(offsetof(Mode_ACD, Time_Scale) == 0x234);
static_assert(offsetof(Mode_ACD, Expiring_Objects) == 0x298);
static_assert(offsetof(Mode_ACD, Fogged_Models) == 0x2a0);
static_assert(offsetof(Mode_ACD, Timer_Active) == 0x2b0);
static_assert(offsetof(Mode_ACD, Timer) == 0x2b4);
static_assert(offsetof(Mode_ACD, Timer_Player) == 0x2b8);
static_assert(offsetof(Mode_ACD, Battle_Winner) == 0x2bc);
static_assert(offsetof(Mode_ACD, Battle_Loser) == 0x2c0);
static_assert(offsetof(Mode_ACD, Battle_Planet) == 0x2c4);
static_assert(offsetof(Mode_ACD, Battle_Mode) == 0x2c8);
static_assert(offsetof(Mode_ACD, Speech_Id) == 0x2d4);
static_assert(offsetof(Mode_ACD, Speech) == 0x2d8);
static_assert(offsetof(Mode_ACD, Movie) == 0x2e0);
static_assert(offsetof(Mode_ACD, Subtitle) == 0x300);
static_assert(offsetof(Mode_ACD, Pending_Planet) == 0x374);

// PlayerClass and faction/type fields read at 0x140363b23, 0x140363c03,
// 0x1403641d9 and 0x14036423b. The flag names describe their use here.
struct Faction_ACD {
    U8 Pad00[0x108];
    U8 Preserve_For_Conquest;
    U8 Pad109[0x20a8 - 0x109];
    U8 Persistent;
};
static_assert(offsetof(Faction_ACD, Preserve_For_Conquest) == 0x108);
static_assert(offsetof(Faction_ACD, Persistent) == 0x20a8);
struct Player_ACD {
    U8 Pad00[0x4c];
    I32 Index;
    U8 Pad50[0x18];
    Faction_ACD* Faction;
    U8 Pad70[8];
    I32 Previous_Count;
    I32 Current_Count;
    I32 Pending_Count;
};
static_assert(offsetof(Player_ACD, Index) == 0x4c);
static_assert(offsetof(Player_ACD, Faction) == 0x68);
static_assert(offsetof(Player_ACD, Previous_Count) == 0x78);
static_assert(offsetof(Player_ACD, Current_Count) == 0x7c);
static_assert(offsetof(Player_ACD, Pending_Count) == 0x80);

// Battle records returned by registry +0x470/+0x488 (0x1402ad0e0/2ac5a0).
struct Battle_ACD {
    I32 Planet;
    I32 First_Player;
    I32 Second_Player;
    U8 Pad0c[0x1c];
    I32 Object_Id;
};
static_assert(offsetof(Battle_ACD, Planet) == 0);
static_assert(offsetof(Battle_ACD, First_Player) == 4);
static_assert(offsetof(Battle_ACD, Second_Player) == 8);
static_assert(offsetof(Battle_ACD, Object_Id) == 0x28);

// Victory condition record: frame local rsp+0xa8 through rsp+0xd7, and
// temporary at rsp+0x58 through rsp+0x87. Copy helper 0x140341c40 writes
// the string vector at +0x18; the complete record stride is 0x30.
struct Victory_Record_ACD {
    I32 Kind;
    I32 Player;
    std::int64_t Frames_And_Extra;
    std::uint32_t Extra;
    std::uint16_t Flags;
    U8 Padding[2];
    game_stl::Vector<game_stl::String> Strings;
};
static_assert(sizeof(Victory_Record_ACD) == 0x30);
static_assert(offsetof(Victory_Record_ACD, Kind) == 0);
static_assert(offsetof(Victory_Record_ACD, Player) == 4);
static_assert(offsetof(Victory_Record_ACD, Frames_And_Extra) == 8);
static_assert(offsetof(Victory_Record_ACD, Extra) == 0x10);
static_assert(offsetof(Victory_Record_ACD, Flags) == 0x14);
static_assert(offsetof(Victory_Record_ACD, Strings) == 0x18);

struct Planetary_ACD { U8 Pad00[0x2c8]; U8 Excluded; };
static_assert(offsetof(Planetary_ACD, Excluded) == 0x2c8);
struct Object_Type_ACD { U8 Pad00[0x1f]; U8 Stops_Battle; };
static_assert(offsetof(Object_Type_ACD, Stops_Battle) == 0x1f);
// GameObjectClass, fields confirmed against the shared game_object.hpp.
struct Object_ACD {
    U8 Pad00[0x58];
    I32 Owner;
    U8 Pad5c[0x5c];
    Planetary_ACD* Planetary;
    U8 Padc0[0x1d8];
    Object_Type_ACD* Type;
    U8 Pad2a0[0x100];
    U8 Flags;
};
static_assert(offsetof(Object_ACD, Owner) == 0x58);
static_assert(offsetof(Object_ACD, Planetary) == 0xb8);
static_assert(offsetof(Object_ACD, Type) == 0x298);
static_assert(offsetof(Object_ACD, Flags) == 0x3a0);
struct Filter_Result_ACD { U8 Pad00[8]; Object_ACD** Objects; I32 Count; };
static_assert(offsetof(Filter_Result_ACD, Objects) == 8);
static_assert(offsetof(Filter_Result_ACD, Count) == 0x10);
struct Owner_Result_ACD { U8 Pad00[4]; I32 Player; };
static_assert(offsetof(Owner_Result_ACD, Player) == 4);
struct Map_State_ACD { U8 Pad00[0x1c0]; U8* First; U8* Last; };
static_assert(offsetof(Map_State_ACD, First) == 0x1c0);
static_assert(offsetof(Map_State_ACD, Last) == 0x1c8);
struct Multiplayer_ACD { U8 Pad00[0x1c]; I32 Player; };
static_assert(offsetof(Multiplayer_ACD, Player) == 0x1c);
struct Player_Table_ACD { void** First; void** Last; };
static_assert(offsetof(Player_Table_ACD, First) == 0);
static_assert(offsetof(Player_Table_ACD, Last) == 8);

// Partial active-mode prefix, including the embedded story-system address.
struct Active_Mode_ACD {
    U8 Pad00[0x18];
    void* Registry;
    U8 Pad20[0x10];
    Multiplayer_ACD* Multiplayer;
    U8 Pad38[0x68];
    U8 Story_System[1];
};
static_assert(offsetof(Active_Mode_ACD, Registry) == 0x18);
static_assert(offsetof(Active_Mode_ACD, Multiplayer) == 0x30);
static_assert(offsetof(Active_Mode_ACD, Story_System) == 0xa0);

Active_Mode_ACD* Get_Active_Mode_ACD() { return *engine::modes::Manager_Field<Active_Mode_ACD*,0x38>(); }
I32 Player_Count_ACD() {
    auto* table = ::players::Primary_Field<Player_Table_ACD>();
    const auto bytes = reinterpret_cast<std::intptr_t>(table->Last) - reinterpret_cast<std::intptr_t>(table->First);
    return static_cast<I32>(bytes >> 3);
}
Player_ACD* Player_At_ACD(I32 index) {
    return static_cast<Player_ACD*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index));
}
Mode_ACD* Parent_Mode_ACD(Mode_ACD* mode) {
    return static_cast<Mode_ACD*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), mode));
}

template<class Fn> Fn Slot_ACD(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
game::GameModeClass* Interface_ACD(Mode_ACD* mode) { return reinterpret_cast<game::GameModeClass*>(mode); }
I32 Mode_Kind_ACD(Mode_ACD* mode) {
    // GameModeClass slot 28: implementations 0x14017d070/18ceb0/18cec0.
    return static_cast<I32>(Interface_ACD(mode)->Get_Sub_Mode_Type());
}
void Clear_Text_ACD(game_stl::String& text) {
    text.Size = 0;
    (text.Capacity >= 16 ? text.Pointer : text.Buffer)[0] = 0;
}
void Tidy_Strings_ACD(game_stl::Vector<game_stl::String>& strings) {
    if (!strings.First) return;
    auto* const end = strings.Last;
    for (auto* current = strings.First; current != end; ++current) game_stl::Tidy(current);
    game_stl::Deallocate_Bytes(strings.First,
        (reinterpret_cast<std::uintptr_t>(strings.End) - reinterpret_cast<std::uintptr_t>(strings.First)) & ~std::uint64_t{31});
}
void Begin_Condition_ACD(void* victory, I32 kind, I32 player, I32 frames) {
    Victory_Record_ACD condition;
    condition.Kind = kind;
    condition.Player = player;
    condition.Frames_And_Extra = frames;
    condition.Extra = 0;
    condition.Flags = 0;
    condition.Strings = {nullptr, nullptr, nullptr};
    // The two padding bytes are unwritten in the original.
    leaf::Begin_Victory_YN(victory, &condition);
    Tidy_Strings_ACD(condition.Strings);
}
bool Has_Condition_ACD(void* victory, I32 kind, I32 player) {
    return reimpl::original<bool(*)(void*, I32, I32)>(0x1403464b0)(victory, kind, player);
}
void Mode_Changed_ACD(Mode_ACD* mode) {
    // signature from call sites 0x1403640f9/4754: previous calls invalidate
    // argument registers, so this callback receives no defined arguments.
    (*engine::simulation::Auto_Resolve_Field<void(*)(),0x18>())();
    // signature from call sites 0x140364104/475f: rcx=mode, edx=0;
    // r8/r9 are volatile after the preceding callback; the return is ignored.
    engine::ui::Battle_Summary_Callback()(mode,0);
}

void Finish_Battle_ACD(Mode_ACD* mode, const Victory_Record_ACD& result) {
    void* manager = engine::modes::Manager_Field<void,0x0>();
    if (engine::ui::Battle_Summary_Callback() && !Parent_Mode_ACD(mode) && !*engine::modes::Manager_Field<U8,0x1e4>()) Mode_Changed_ACD(mode);
    I32 conquest_player = -1;
    Multiplayer_ACD* multiplayer = Get_Active_Mode_ACD()->Multiplayer;
    if (multiplayer && reimpl::original<bool(*)(void*)>(0x14033fe20)(multiplayer) == 1) conquest_player = multiplayer->Player;
    const I32 winner = result.Player;
    if (!Parent_Mode_ACD(mode)) return;
    Mode_ACD* parent = Parent_Mode_ACD(mode);
    const I32 kind = Mode_Kind_ACD(mode);
    const I32 second_kind = Mode_Kind_ACD(mode);
    auto* battle = static_cast<Battle_ACD*>(second_kind == 2
        ? leaf::Get_Item_470_If_Count_Positive_Entry(parent->Registry)
        : leaf::Get_Head_If_Count_Entry(parent->Registry));
    const I32 planet_id = battle->Planet;
    I32 second_player = battle->Second_Player;
    Player_ACD* const winner_record = Player_At_ACD(winner);
    const I32 loser = winner == second_player ? battle->First_Player : second_player;
    Player_ACD* const loser_record = Player_At_ACD(loser);
    Faction_ACD* const loser_faction = loser_record->Faction;
    if (!loser_faction || !loser_faction->Persistent) {
        reimpl::original<void(*)(void*, I32)>(0x1402a6710)(mode->Registry, loser);
        leaf::Mark_Persistent_Group_QT(mode->Registry, static_cast<std::uint32_t>(loser));
    }
    I32 story_player = result.Kind == 0x10 ? loser : (result.Kind == 0xe ? second_player : conquest_player);
    if (result.Kind == 0xf) {
        Faction_ACD* faction = Player_At_ACD(second_player)->Faction;
        if (!faction->Persistent && !faction->Preserve_For_Conquest)
            reimpl::original<void(*)(void*, I32)>(0x1402a6710)(mode->Registry, second_player);
        else story_player = second_player;
    }
    leaf::Current_Pointer(::players::Primary_Field<void>());
    if (battle->Object_Id != 0x3fffff) {
        auto* planet = static_cast<Object_ACD*>(collision::Find_Object_By_Id(Get_Active_Mode_ACD()->Registry, static_cast<std::uint32_t>(battle->Object_Id)));
        if (planet) {
            bool destroyed = false;
            Mode_ACD* strategic = Parent_Mode_ACD(mode);
            if (planet->Owner != winner && !(planet->Flags & 0x42)) {
                float point[3] = {0.0f, 0.0f, 0.0f}; // rsp+0x48..+0x53, not the victory record.
                auto* objects = static_cast<Filter_Result_ACD*>(leaf::Filter_Objects_KX(Get_Active_Mode_ACD()->Registry, -1, winner, -1, point, 0.0f, 0x7fffffff, -1));
                if (objects) {
                    // This count is captured once, before the loop.
                    const std::int64_t count = objects->Count;
                    Object_ACD** current = objects->Objects;
                    bool stop = false;
                    for (std::int64_t i = 0; i < count; ++i, ++current) {
                        if (*current && (*current)->Type->Stops_Battle) { stop = true; break; }
                    }
                    if (stop) {
                        leaf::Destroy_Object_ZI(planet, 1);
                        if (strategic && strategic->Victory) {
                            if (Has_Condition_ACD(strategic->Victory, 3, winner) == 1)
                                Begin_Condition_ACD(strategic->Victory, 3, winner, 5);
                            else if (Mode_Kind_ACD(strategic) == 0) strategic->Pending_Planet = battle->Planet;
                        }
                        destroyed = true;
                    } else story_player = winner;
                }
            }
            I32 condition_player;
            I32 check_player;
            if (Has_Condition_ACD(strategic->Victory, 6, winner) == 1 && planet->Owner == winner) {
                condition_player = winner;
                check_player = loser_faction && loser_faction->Persistent ? loser : -1;
            } else if (Has_Condition_ACD(strategic->Victory, 6, loser) == 1 && planet->Owner == loser) {
                condition_player = loser_faction && loser_faction->Persistent ? loser : -1;
                check_player = winner;
            } else {
                condition_player = -1;
                check_player = -1;
            }
            if (condition_player != -1 && check_player != -1 && !destroyed) {
                float point[3] = {0.0f, 0.0f, 0.0f};
                auto* objects = static_cast<Filter_Result_ACD*>(leaf::Filter_Objects_KX(strategic->Registry, 3, -1, -1, point, 0.0f, 0x7fffffff, -1));
                const std::int64_t count = objects->Count;
                bool survivor = false;
                for (std::int64_t i = 0; i < count; ++i) {
                    Object_ACD* object = objects->Objects[i];
                    auto* owner = static_cast<Owner_Result_ACD*>(leaf::Get_Cached_Owner_Value_KR(object));
                    if (owner->Player == check_player && !object->Planetary->Excluded) { survivor = true; break; }
                }
                if (!survivor) Begin_Condition_ACD(strategic->Victory, 6, condition_player, 30);
            }
        }
    }
    parent->Battle_Winner = winner;
    parent->Battle_Loser = loser;
    parent->Battle_Planet = planet_id;
    parent->Battle_Mode = Mode_Kind_ACD(mode);
    const U8 alternate = *engine::tutorial::Field<U8>(0x1f5);
    leaf::Update_Battle_Production_AAY(manager, winner, 0, 0); // rule 9: volatile pass-throughs are don't-care.
    leaf::Pop_Active_Mode_WQ(manager, 1);
    leaf::Finish_Battle_ABH(manager, kind, winner, story_player, planet_id, alternate);
    leaf::Refresh_Linked_Objects_ABA(manager);
    if (engine::ui::Battle_Summary_Callback() && !*engine::modes::Manager_Field<U8,0x1e4>()) Mode_Changed_ACD(parent);
    void* planet = collision::Find_Object_By_Id(Get_Active_Mode_ACD()->Registry, static_cast<std::uint32_t>(planet_id));
    if (kind == 1) {
        leaf::Story_Won_Land_Battle(Get_Active_Mode_ACD()->Story_System, planet, winner_record);
        leaf::Story_Lost_Land_Battle(Get_Active_Mode_ACD()->Story_System, planet, loser_record);
    } else if (kind == 2) {
        leaf::Story_Won_Space_Battle(Get_Active_Mode_ACD()->Story_System, planet, winner_record);
        leaf::Story_Lost_Space_Battle(Get_Active_Mode_ACD()->Story_System, planet, loser_record);
    }
    if (story_player != -1) {
        Player_ACD* player = Player_At_ACD(story_player);
        reimpl::original<void(*)(void*, void*)>(0x14032b330)(Get_Active_Mode_ACD()->Story_System, player);
    }
    leaf::Refresh_List_Visibility_VZ(Get_Active_Mode_ACD()->Registry);
}
} // namespace

namespace leaf {
// Original name unknown. Rule 15: all return paths contain only residual rax.
void Update_Game_Mode_ACD(void* self) {
    auto* mode = static_cast<Mode_ACD*>(self);
    const I32 frame = mode->Frame;
    const auto palette_version = *engine::config::Game_Constants_Field<std::uint64_t,0x8>();
    if (mode->Palette_Version != palette_version) {
        mode->Palette_Version = palette_version;
        leaf::Set_Colour_Table_Entries_Entry(self);
    }
    mode->Scaled_Time = engine::modes::Scaled_Time(mode->Time_Scale);
    Refresh_Object_Weights_TV(foundation::Type_Directory_Field<void,0x0>());
    if (mode->Environment_Dirty == 1) {
        if (!*engine::modes::Manager_Field<U8,0x1e1>()) Play_Environment_By_Mode_WS(engine::modes::Manager_Field<void,0x0>(), 0);
        mode->Environment_Dirty = 0;
    }
    // GameModeClass slot 30: 0x14013b7d0 (galactic), 0x14017dc70 (tactical).
    if (Interface_ACD(mode)->Is_Tactical() == 1) Select_Mode_Speech_WW(self, frame);
    Check_Tactical_Advantage_YE(self, frame);
    // GameModeClass slot 72: same bool implementations as slot 30.
    // signature from call site 0x140363a92: only rcx=self is defined.
    if (Slot_ACD<bool(*)(void*)>(self, 72)(self) && mode->Visibility && (!mode->Setup || !mode->Setup->Active)) {
        const I32 phase = frame % 16;
        I32 count = mode->Visibility_Count;
        const I32 players = Player_Count_ACD();
        if (count >= players) count = players;
        for (I32 i = 0; i < count; ++i) {
            Player_ACD* player = Player_At_ACD(i);
            if (player && player->Index % 16 == phase) {
                void* visibility = mode->Visibility[player->Index];
                if (visibility) Decay_Visibility_MO(visibility, frame);
            }
        }
        if (mode->Fogged_Models) Update_Fogged_Models_SJ(mode->Fogged_Models);
    }
    // GameModeClass slot 71: 0x14017d070/3b8080/3b8070 return pointers.
    // signature from call site 0x140363b73: rcx=self, full rax is tested.
    if (void* threats = Slot_ACD<void*(*)(void*)>(self, 71)(self)) Clear_Expired_Threat_Records_YW(threats);
    // GameModeClass slot 32: 0x1403b81a0/4b2070 return a pointer, no other args.
    void* map = Slot_ACD<void*(*)(void*)>(self, 32)(self);
    // signature from call site 0x140363b98: rcx=map, rdx is the vtable scratch;
    // r8/r9 were invalidated by slot 32; the full rax is dereferenced.
    auto* state = static_cast<Map_State_ACD*>(Slot_ACD<void*(*)(void*)>(map, 15)(map));
    const auto bytes = reinterpret_cast<std::intptr_t>(state->Last) - reinterpret_cast<std::intptr_t>(state->First);
    if (bytes / 36 != 0) state->Last = state->First;
    for (I32 i = 0; i < Player_Count_ACD(); ++i) {
        if (Player_ACD* player = Player_At_ACD(i)) {
            player->Previous_Count = player->Current_Count;
            player->Current_Count = 0;
            player->Pending_Count = 0;
        }
    }
    if (mode->Registry) Update_Object_Registry_ACC(mode->Registry, static_cast<std::uint32_t>(frame));
    if (mode->Secondary_Registry) Update_Object_Registry_ACC(mode->Secondary_Registry, static_cast<std::uint32_t>(frame));
    leaf_ef::Maximum_Technology(&mode->Maximum_Technology);
    // GameModeClass slot 70: 0x1403b7f20/17d070 return pointers.
    if (void* collisions = mode->VTable->Unknown_Slot_70(Interface_ACD(mode))) Update_Collision_Object_List_XR(collisions);
    // GameModeClass slot 69: 0x1403b8070/4d77d0/17d070 return pointers.
    if (void* movements = Interface_ACD(mode)->Get_Movement_Coordinator_System()) Update_Formations_AAF(movements);
    if (mode->Setup) Finish_Setup_Stage_YN(mode->Setup);
    if (mode->Update_System && !*engine::modes::Manager_Field<U8,0xb0>()) {
        // signature from call site 0x140363cad: rcx=system, edx=frame;
        // r8/r9 are volatile after the preceding call; result ignored.
        Slot_ACD<void(*)(void*, I32)>(mode->Update_System, 5)(mode->Update_System, frame);
    }
    if (mode->Victory && !*engine::modes::Manager_Field<U8,0xb0>()) Update_Retry_Timer_OE(mode->Victory, frame);
    if (mode->Bombing_Runs) Update_Bombing_Runs_YF(mode->Bombing_Runs, static_cast<std::uint32_t>(frame));
    if (mode->Bombardment) Update_Planetary_Bombardment_AAF(mode->Bombardment, static_cast<std::uint32_t>(frame));
    if (mode->Expiring_Objects && !*engine::modes::Manager_Field<U8,0xb0>())
        leaf_ea::Notify_Or_Erase_Null_Entries(mode->Expiring_Objects, frame);
    if (Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) == 1) Share_Three_Team_Credits_SN(self);
    if (mode->Timer_Active) {
        mode->Timer = static_cast<I32>(static_cast<std::uint32_t>(mode->Timer) - 1u);
        Play_Timer_Warning_YB(self);
        if (mode->Timer < 1 && mode->Victory && !leaf::Counts_Clear_And_Flag20_Set_R(mode->Victory)) {
            leaf::Flag_Lookup_Or_Tail_V_Entry(mode->Victory, 0x15, mode->Timer_Player);
            mode->Timer_Active = 0;
            mode->Timer = -1;
            mode->Timer_Player = -1;
        }
    }
    void* speech_manager = audio::Speech_Field<void,0x0>();
    void* screen = engine::ui::Command_Bar_At<void,0x140b27f60>();
    if (mode->Speech_Id != 0) {
        if (reimpl::original<void*(*)(void*)>(0x140320c80)(speech_manager) == mode->Speech && mode->Subtitle.Size == 0) {
            const char* text = reimpl::original<const char*(*)(void*)>(0x140320cb0)(speech_manager);
            if (text) {
                leaf::Assign_String_TA(&mode->Subtitle, text, std::strlen(text));
                float color[4]; // original rsp+0x48..+0x57, 16-byte Copy_Float4.
                Copy_Float4(color, engine::config::Game_Constants_Field<const float,0x1280>());
                Add_Localized_Screen_Text_ZG(screen, mode->Subtitle.c_str(), -1.0f, nullptr, 1, color, 1); // 0x14080080c = -1.0f.
                Debug_Printf("External Hologram - Displaying subtitle text: %s\012", mode->Subtitle.c_str());
                tiny::Do_Nothing(); // 0x1401f9440: trivial color destructor.
            }
        }
        if (!reimpl::original<bool(*)(void*, I32)>(0x140320d50)(speech_manager, mode->Speech_Id)) {
            Debug_Printf("External Hologram - Stopping bink movie because speech event %s is no longer playing.\012", mode->Speech ? mode->Speech->Name.c_str() : "(CRC)");
            Reset_Text_And_Flags_Entry(screen);
            mode->Speech_Id = 0;
            mode->Speech = nullptr;
            Clear_Text_ACD(mode->Movie);
            if (mode->Subtitle.Size) {
                Debug_Printf("External Hologram - Removing subtitle text: %s\012", mode->Subtitle.c_str());
                Remove_Named_Text_VT(screen, mode->Subtitle.c_str());
                Clear_Text_ACD(mode->Subtitle);
            }
        }
    }
    if (*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>() == 0 && mode->Speech && mode->Movie.Size) {
        const bool changed = mode->Speech_Id != 0 && mode->Speech_Id != mode->Speech->Id;
        void* active = reimpl::original<void*(*)(void*)>(0x140320c80)(speech_manager);
        if ((active && active != mode->Speech) || changed) {
            Debug_Printf("External Hologram - Aborting pending hologram speech %s because another speech event is active.\012", mode->Speech->Name.c_str());
            mode->Speech = nullptr;
            Clear_Text_ACD(mode->Movie);
            Clear_Text_ACD(mode->Subtitle);
        } else if (mode->Speech_Id == 0 || !active) {
            Queue_Speech_Event_BQ(speech_manager, mode->Speech);
            Debug_Printf("External Hologram - Queueing speech event %s.\012", mode->Speech->Name.c_str());
            Play_Screen_Movie_WL(screen, mode->Movie.c_str(), 1);
            Debug_Printf("External Hologram - Playing bink movie %s.\012", mode->Movie.c_str());
            mode->Speech_Id = mode->Speech->Id;
        }
    }
    if (!mode->Victory || !leaf::Counts_Clear_And_Flag20_Set_R(mode->Victory)) return;
    Victory_Record_ACD result;
    // 0x140804fc0 was checked: two -1 dwords followed by eight zero bytes.
    result.Kind = -1;
    result.Player = -1;
    result.Frames_And_Extra = 0;
    result.Extra = 0;
    result.Flags = 0;
    result.Strings = {nullptr, nullptr, nullptr};
    reimpl::original<bool(*)(void*, void*)>(0x140342d80)(mode->Victory, &result);
    if (Interface_ACD(mode)->Is_Tactical()) Finish_Battle_ACD(mode, result);
    Begin_Ready_Battle_AAX(engine::modes::Manager_Field<void,0x0>());
    Tidy_Strings_ACD(result.Strings);
}
REIMPL_REPLACE(0x1403639d0, leaf::Update_Game_Mode_ACD);
} // namespace leaf
