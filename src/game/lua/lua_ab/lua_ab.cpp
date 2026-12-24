#include "game/simulation/auto_resolve.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
// Lua binding group lua_ab: script methods of PlayerWrapper (self->Player at +0x28 is a
// PlayerClass*). REPORT.txt lists every address with its status.

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/lua/lua_ab/leaf_api_lua_ab.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"

namespace leaf {
namespace {

using luascript::LuaBool;
using luascript::LuaNumber;
using luascript::LuaScriptClass;
using luascript::LuaString;
using luascript::LuaTable;
using luascript::LuaVar;
using luascript::PlayerWrapper;
using luascript::Script_Error;
using luascript::Script_Message;

// The faction record that PlayerClass +0x68 points to. Its first member is the faction
// name (copied by Get_Faction_Name); the byte at +0x108 is the neutral flag (Is_Neutral).
struct FactionRecord {
    game_stl::String Name;                  // +0x00
    std::uint8_t Unknown20[0xe8];           // +0x20
    std::uint8_t Is_Neutral;                // +0x108
};
static_assert(offsetof(FactionRecord, Is_Neutral) == 0x108);

// PlayerClass fields used by this group. There is no shared PlayerClass header yet; each
// field is named after the script method that reads or writes it.
struct PlayerClassFields {
    std::uint8_t Unknown00[0x4c];
    std::int32_t Player_Index;              // +0x4c (Get_ID; passed to Make_Ally / Make_Enemy)
    std::uint8_t Unknown50[0x4];
    std::int32_t Team;                      // +0x54 (Get_Team)
    std::uint8_t Unknown58[0xa];
    std::uint8_t Is_Human;                  // +0x62 (Is_Human, a raw byte)
    std::uint8_t Unknown63[0x5];
    FactionRecord* Faction;                 // +0x68 (Get_Faction_Name, Is_Neutral)
    float Credits;                          // +0x70 (Get_Credits)
    std::uint8_t Unknown74[0x10];
    std::int32_t Tech_Level;                // +0x84 (Get_Tech_Level)
    std::uint8_t Unknown88[0x2d8];
    void* AI_Controller;                    // +0x360 (Release_Credits_For_Tactical; null when not AI)
    std::uint8_t Unknown368[0x30];
    std::int32_t GameSpy_Stats_Player_ID;   // +0x398 (Get_GameSpy_Stats_Player_ID)
    std::uint8_t Unknown39c[0xac];
    std::uint8_t Black_Market_Tutorial;     // +0x448 (Set_Black_Market_Tutorial, raw byte)
    std::uint8_t Sabotage_Tutorial;         // +0x449 (Set_Sabotage_Tutorial, raw byte)
    std::uint8_t Unknown44a[0x3a];
    std::int32_t Clan_ID;                   // +0x484 (Get_Clan_ID)
};
static_assert(offsetof(PlayerClassFields, Player_Index) == 0x4c);
static_assert(offsetof(PlayerClassFields, Team) == 0x54);
static_assert(offsetof(PlayerClassFields, Is_Human) == 0x62);
static_assert(offsetof(PlayerClassFields, Faction) == 0x68);
static_assert(offsetof(PlayerClassFields, Credits) == 0x70);
static_assert(offsetof(PlayerClassFields, Tech_Level) == 0x84);
static_assert(offsetof(PlayerClassFields, AI_Controller) == 0x360);
static_assert(offsetof(PlayerClassFields, GameSpy_Stats_Player_ID) == 0x398);
static_assert(offsetof(PlayerClassFields, Black_Market_Tutorial) == 0x448);
static_assert(offsetof(PlayerClassFields, Sabotage_Tutorial) == 0x449);
static_assert(offsetof(PlayerClassFields, Clan_ID) == 0x484);

// The galactic AI reached from the AI controller: +0x40 is the credits owner whose
// +0x190 field receives the released credits.
struct GalacticAiFields {
    std::uint8_t Unknown00[0x40];
    void* Credits_Owner;                    // +0x40
};
static_assert(offsetof(GalacticAiFields, Credits_Owner) == 0x40);

// The game-mode object at 0x140b15418: +0x30 is the retreat coordinator.
struct ModeObjectFields {
    std::uint8_t Unknown00[0x30];
    void* Retreat_Coordinator;              // +0x30
};
static_assert(offsetof(ModeObjectFields, Retreat_Coordinator) == 0x30);

PlayerClassFields* Player_Fields(PlayerClass* player) {
    return reinterpret_cast<PlayerClassFields*>(player);
}

// Script error and message text (format strings from .rdata).
const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }

// Calls the virtual at byte offset `slot` of `object` (0xe0 is slot 28).
template <class R, class... Args>
R Call_Slot(void* object, std::size_t slot, Args... args) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<R (*)(void*, Args...)>(vtable[slot / sizeof(void*)])(object, args...);
}

// The integer game mode as the original reads it: the mode object's slot 28 when the
// object exists, else the global int.
std::int32_t Game_Mode() {
    void* mode_object = *engine::modes::Manager_Field<void*,0x38>();
    if (mode_object != nullptr) return Call_Slot<std::int32_t>(mode_object, 0xe0);
    return *engine::modes::Manager_Field<std::int32_t,0x1c>();
}

// Conversion of an int32 through float (cvtdq2ps then cvtps2pd) as the original does.
double Int_Through_Float(std::int32_t value) { return static_cast<double>(static_cast<float>(value)); }

// Returns a result table holding a number (nullptr when the number cannot be allocated).
LuaTable* Return_Number(PlayerWrapper* self, double value) {
    return luascript::Return_Variable(self, luascript::New_Number(value));
}

// The original's raw byte copy of a LuaBool value (movzx + store).
std::uint8_t Raw_Byte(const bool& value) { return *reinterpret_cast<const std::uint8_t*>(&value); }

// Returns a result table holding a boolean (nullptr when the boolean cannot be allocated).
LuaTable* Return_Bool(PlayerWrapper* self, bool value) {
    return luascript::Return_Variable(self, luascript::New_Bool(value));
}

// Shared body of Is_Ally and Is_Enemy: relation(self's player, the argument's player) as
// a boolean. count_text is the wrong-count message and type_text the one for a missing
// player argument (the original reports both through its error handler).
template <class Relation>
LuaTable* Player_Relation(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params, std::uintptr_t count_text,
                          std::uintptr_t type_text, Relation relation) {
    if (self->Player == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(count_text), count);
        return Return_Bool(self, false);
    }
    LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kPlayerWrapper)) {
        Script_Error(script, Text(type_text));
        return Return_Bool(self, false);
    }
    luascript::Add_Ref(var);
    auto* target = static_cast<PlayerWrapper*>(var);
    if (target->Player == nullptr) {
        Script_Error(script, Text(type_text));
        LuaTable* result = Return_Bool(self, false);
        luascript::Release(var);
        return result;
    }
    LuaTable* result = nullptr;
    auto* boolean = luascript::New_Bool(false);
    if (boolean != nullptr) {
        boolean->Value = relation(self->Player, target->Player);
        result = luascript::Return_Variable(self, boolean);
    }
    luascript::Release(var);
    return result;
}

// Missing-argument test of the setters: no parameter table, or no parameter at all.
bool Missing_Parameter(const LuaTable* params) {
    return params == nullptr || luascript::Param_Count(params) == 0;
}

}  // namespace

// ---- 0x140602690 -----------------------------------------------------------------
// PlayerWrapper:Get_Clan_ID: the clan id as a number, -1 for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_Clan_ID(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Player == nullptr) return Return_Number(self, -1.0);
    return Return_Number(self, Int_Through_Float(Player_Fields(self->Player)->Clan_ID));
}

// ---- 0x1406027f0 -----------------------------------------------------------------
// PlayerWrapper:Get_Credits: the credits (a float field, widened to double); nothing for
// an invalid player.
luascript::LuaTable* PlayerWrapper_Get_Credits(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Player == nullptr) return nullptr;
    return Return_Number(self, static_cast<double>(Player_Fields(self->Player)->Credits));
}

// ---- 0x140602ae0 -----------------------------------------------------------------
// PlayerWrapper:Get_GameSpy_Stats_Player_ID: -1 for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_GameSpy_Stats_Player_ID(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Player == nullptr) return Return_Number(self, -1.0);
    return Return_Number(self, Int_Through_Float(Player_Fields(self->Player)->GameSpy_Stats_Player_ID));
}

// ---- 0x140602a00 -----------------------------------------------------------------
// PlayerWrapper:Get_Faction_Name: a copy of the faction record's name string; nothing for
// an invalid player or when the string object cannot be allocated.
luascript::LuaTable* PlayerWrapper_Get_Faction_Name(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
 if(!self->Player)return nullptr;
 auto* value=engine::lua::New_String_Copy(Player_Fields(self->Player)->Faction);
 return luascript::Return_Variable(self,static_cast<LuaString*>(value));
}

// ---- 0x140602c40 -----------------------------------------------------------------
// PlayerWrapper:Get_ID: the player's index as a number, -1 for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_ID(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Player == nullptr) return Return_Number(self, -1.0);
    return Return_Number(self, Int_Through_Float(Player_Fields(self->Player)->Player_Index));
}

// ---- 0x140602ee0 -----------------------------------------------------------------
// PlayerWrapper:Get_Team: the team as a number, -1 for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_Team(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Player == nullptr) return Return_Number(self, -1.0);
    return Return_Number(self, Int_Through_Float(Player_Fields(self->Player)->Team));
}

// ---- 0x140603040 -----------------------------------------------------------------
// PlayerWrapper:Get_Tech_Level: the tech level as a number; nothing for an invalid player.
luascript::LuaTable* PlayerWrapper_Get_Tech_Level(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Player == nullptr) return nullptr;
    return Return_Number(self, Int_Through_Float(Player_Fields(self->Player)->Tech_Level));
}

// ---- 0x140603960 -----------------------------------------------------------------
// PlayerWrapper:Is_Human: the raw flag byte as a boolean; nothing for an invalid player.
luascript::LuaTable* PlayerWrapper_Is_Human(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Player == nullptr) return nullptr;
    auto* boolean = luascript::New_Bool(false);
    if (boolean == nullptr) return nullptr;
    // The original stores the byte itself, not a normalised bool.
    *reinterpret_cast<std::uint8_t*>(&boolean->Value) = Player_Fields(self->Player)->Is_Human;
    return luascript::Return_Variable(self, boolean);
}

// ---- 0x140603a40 -----------------------------------------------------------------
// PlayerWrapper:Is_Neutral: the neutral flag of the faction record as a boolean; nothing
// for an invalid player.
luascript::LuaTable* PlayerWrapper_Is_Neutral(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Player == nullptr) return nullptr;
    auto* boolean = luascript::New_Bool(false);
    if (boolean == nullptr) return nullptr;
    *reinterpret_cast<std::uint8_t*>(&boolean->Value) = Player_Fields(self->Player)->Faction->Is_Neutral;
    return luascript::Return_Variable(self, boolean);
}

// ---- 0x140603130 -----------------------------------------------------------------
// PlayerWrapper:Give_Money(amount): the number is passed to the player's money routine
// 0x14027f370 as a float, with the flag true.
luascript::LuaTable* PlayerWrapper_Give_Money(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (Missing_Parameter(params)) {
        Script_Error(script, Text(0x1408aa5a0));
        return nullptr;
    }
    LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kLuaNumber)) {
        Script_Error(script, Text(0x1408aa5e0));
        return nullptr;
    }
    luascript::Add_Ref(var);
    const auto amount = static_cast<float>(static_cast<LuaNumber*>(var)->Value);
    leaf::Player_Add_Credits_NF(self->Player, amount, true);
    luascript::Release(var);
    return nullptr;
}

// ---- 0x140603c70 -----------------------------------------------------------------
// PlayerWrapper:Release_Credits_For_Tactical([amount]): only valid in land tactical mode
// (mode 1). With no amount the value is -1. The amount is then added to the galactic AI's
// credits owner through Add_Clamped_Amount_8c.
luascript::LuaTable* PlayerWrapper_Release_Credits_For_Tactical(PlayerWrapper* self, LuaScriptClass* script,
                                                                LuaTable* params) {
    if (self->Player == nullptr) return nullptr;
    if (Game_Mode() != 1) {
        Script_Error(script, Text(0x1408aa6c0));
        return nullptr;
    }
    const std::uint64_t count = luascript::Param_Count(params);
    if (count >= 2) {
        Script_Error(script, Text(0x1408aa730), count);
        return nullptr;
    }
    float amount = -1.0f;
    if (count == 1) {
        LuaVar* var = luascript::Param(params, 0);
        if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kLuaNumber)) {
            Script_Error(script, Text(0x1408aa7a0));
            return nullptr;
        }
        luascript::Add_Ref(var);
        amount = static_cast<float>(static_cast<LuaNumber*>(var)->Value);
        luascript::Release(var);
    }
    void* controller = Player_Fields(self->Player)->AI_Controller;
    if (controller == nullptr) {
        Script_Error(script, Text(0x1408aa800));
        return nullptr;
    }
    void* galactic_ai = static_cast<void*>(leaf::Find_Current_Global_Child_ST(controller, 0));
    if (galactic_ai == nullptr) {
        Script_Message(script, "PlayerWrapper::Release_Credits_For_Tactical - player has no associated galactic AI.");
        return nullptr;
    }
    auto* ai = static_cast<GalacticAiFields*>(galactic_ai);
    if (ai->Credits_Owner != nullptr) {
        leaf::Add_Clamped_Amount_8c(static_cast<std::uint8_t*>(ai->Credits_Owner) + 0x190, amount);
    }
    return nullptr;
}

// ---- 0x140604480 -----------------------------------------------------------------
// PlayerWrapper:Set_Tech_Level(level): the level is truncated to an int and passed to
// 0x140288980 with the flags true and true.
luascript::LuaTable* PlayerWrapper_Set_Tech_Level(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (Missing_Parameter(params)) {
        Script_Error(script, Text(0x1408aa620));
        return nullptr;
    }
    LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kLuaNumber)) {
        Script_Error(script, Text(0x1408aa670));
        return nullptr;
    }
    luascript::Add_Ref(var);
    const auto level = static_cast<std::int32_t>(static_cast<LuaNumber*>(var)->Value);
    leaf::Set_Technology_Level_YD(self->Player, level, true, true);
    luascript::Release(var);
    return nullptr;
}

// ---- 0x140604300 -----------------------------------------------------------------
// PlayerWrapper:Set_Black_Market_Tutorial(flag): stores the flag byte at PlayerClass +0x448
// (no check of the player, as in the original).
luascript::LuaTable* PlayerWrapper_Set_Black_Market_Tutorial(PlayerWrapper* self, LuaScriptClass* script,
                                                             LuaTable* params) {
    if (Missing_Parameter(params)) {
        Script_Error(script, Text(0x1408ab040));
        return nullptr;
    }
    LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kLuaBool)) {
        Script_Error(script, Text(0x1408ab090));
        return nullptr;
    }
    luascript::Add_Ref(var);
    Player_Fields(self->Player)->Black_Market_Tutorial = Raw_Byte(static_cast<LuaBool*>(var)->Value);
    luascript::Release(var);
    return nullptr;
}

// ---- 0x1406043c0 -----------------------------------------------------------------
// PlayerWrapper:Set_Sabotage_Tutorial(flag): stores the flag byte at PlayerClass +0x449
// (no check of the player, as in the original).
luascript::LuaTable* PlayerWrapper_Set_Sabotage_Tutorial(PlayerWrapper* self, LuaScriptClass* script,
                                                         LuaTable* params) {
    if (Missing_Parameter(params)) {
        Script_Error(script, Text(0x1408ab100));
        return nullptr;
    }
    LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kLuaBool)) {
        Script_Error(script, Text(0x1408ab150));
        return nullptr;
    }
    luascript::Add_Ref(var);
    Player_Fields(self->Player)->Sabotage_Tutorial = Raw_Byte(static_cast<LuaBool*>(var)->Value);
    luascript::Release(var);
    return nullptr;
}

// ---- 0x1406046a0 -----------------------------------------------------------------
// PlayerWrapper:Make_Ally(player): the other player's index is passed to 0x140288800 with
// the flag false. The argument must be a PlayerWrapper that holds a player.
luascript::LuaTable* PlayerWrapper_Make_Ally(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Player == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x1408ab1b0), count);
        return nullptr;
    }
    LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kPlayerWrapper)) {
        Script_Error(script, Text(0x1408ab200));
        return nullptr;
    }
    luascript::Add_Ref(var);
    auto* target = static_cast<PlayerWrapper*>(var);
    if (target->Player == nullptr) {
        Script_Error(script, Text(0x1408ab250));
        luascript::Release(var);
        return nullptr;
    }
    leaf::Set_Indexed_Dword_SC(self->Player, Player_Fields(target->Player)->Player_Index, false);
    luascript::Release(var);
    return nullptr;
}

// ---- 0x140604780 -----------------------------------------------------------------
// PlayerWrapper:Make_Enemy(player): as Make_Ally, with the flag true.
luascript::LuaTable* PlayerWrapper_Make_Enemy(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Player == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x1408ab2c0), count);
        return nullptr;
    }
    LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kPlayerWrapper)) {
        Script_Error(script, Text(0x1408ab310));
        return nullptr;
    }
    luascript::Add_Ref(var);
    auto* target = static_cast<PlayerWrapper*>(var);
    if (target->Player == nullptr) {
        Script_Error(script, Text(0x1408ab360));
        luascript::Release(var);
        return nullptr;
    }
    leaf::Set_Indexed_Dword_SC(self->Player, Player_Fields(target->Player)->Player_Index, true);
    luascript::Release(var);
    return nullptr;
}

// ---- 0x140603de0 -----------------------------------------------------------------
// PlayerWrapper:Retreat(): in game mode 0 the player's index goes to the object at
// 0x140b31400 (slot 40) and true is returned. Otherwise the retreat coordinator (mode
// object +0x30) is asked (slot 72); when it allows the retreat, the player is passed to
// 0x140340920 and true is returned, else false.
luascript::LuaTable* PlayerWrapper_Retreat(PlayerWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (self->Player == nullptr) return nullptr;
    void* mode_object = *engine::modes::Manager_Field<void*,0x38>();
    const std::int32_t index = Player_Fields(self->Player)->Player_Index;
    if (Call_Slot<std::int32_t>(mode_object, 0xe0) == 0) {
        Call_Slot<void>(*engine::simulation::Auto_Resolve_Field<void*,0x0>(), 0x28, index);
        return Return_Bool(self, true);
    }
    void* coordinator = reinterpret_cast<ModeObjectFields*>(*engine::modes::Manager_Field<void*,0x38>())->Retreat_Coordinator;
    if (coordinator == nullptr) {
        Script_Error(script, Text(0x1408aa8d0));
        return Return_Bool(self, false);
    }
    if (Call_Slot<std::int32_t>(coordinator, 0x48, index) == 0) {
        leaf::Request_Retreat_TE(coordinator, index, false);
        return Return_Bool(self, true);
    }
    return Return_Bool(self, false);
}

// ---- 0x140603560 -----------------------------------------------------------------
// PlayerWrapper:Is_Ally(player): true when the flag-table entry of the argument's player is
// clear for this player (leaf::Flag_Table_Is_Clear_For_Entry, 0x1402823e0).
luascript::LuaTable* PlayerWrapper_Is_Ally(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    return Player_Relation(self, script, params, 0x1408aac30, 0x1408aac90,
                           [](PlayerClass* owner, PlayerClass* other) {
                               return Flag_Table_Is_Clear_For_Entry(owner, other);
                           });
}

// ---- 0x140603760 -----------------------------------------------------------------
// PlayerWrapper:Is_Enemy(player): the owners-related test (collision::Owners_Related,
// 0x1402824f0) between this player and the argument's player.
luascript::LuaTable* PlayerWrapper_Is_Enemy(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    return Player_Relation(self, script, params, 0x1408aab70, 0x1408aabd0,
                           [](PlayerClass* owner, PlayerClass* other) {
                               return collision::Owners_Related(owner, other);
                           });
}

}  // namespace leaf

REIMPL_REPLACE(0x140602690, leaf::PlayerWrapper_Get_Clan_ID);
REIMPL_REPLACE(0x1406027f0, leaf::PlayerWrapper_Get_Credits);
REIMPL_REPLACE(0x140602ae0, leaf::PlayerWrapper_Get_GameSpy_Stats_Player_ID);
REIMPL_REPLACE(0x140602a00, leaf::PlayerWrapper_Get_Faction_Name);
REIMPL_REPLACE(0x140602c40, leaf::PlayerWrapper_Get_ID);
REIMPL_REPLACE(0x140602ee0, leaf::PlayerWrapper_Get_Team);
REIMPL_REPLACE(0x140603040, leaf::PlayerWrapper_Get_Tech_Level);
REIMPL_REPLACE(0x140603960, leaf::PlayerWrapper_Is_Human);
REIMPL_REPLACE(0x140603a40, leaf::PlayerWrapper_Is_Neutral);
REIMPL_REPLACE(0x140603130, leaf::PlayerWrapper_Give_Money);
REIMPL_REPLACE(0x140603c70, leaf::PlayerWrapper_Release_Credits_For_Tactical);
REIMPL_REPLACE(0x140604480, leaf::PlayerWrapper_Set_Tech_Level);
REIMPL_REPLACE(0x140604300, leaf::PlayerWrapper_Set_Black_Market_Tutorial);
REIMPL_REPLACE(0x1406043c0, leaf::PlayerWrapper_Set_Sabotage_Tutorial);
REIMPL_REPLACE(0x1406046a0, leaf::PlayerWrapper_Make_Ally);
REIMPL_REPLACE(0x140604780, leaf::PlayerWrapper_Make_Enemy);
REIMPL_REPLACE(0x140603de0, leaf::PlayerWrapper_Retreat);
REIMPL_REPLACE(0x140603560, leaf::PlayerWrapper_Is_Ally);
REIMPL_REPLACE(0x140603760, leaf::PlayerWrapper_Is_Enemy);
