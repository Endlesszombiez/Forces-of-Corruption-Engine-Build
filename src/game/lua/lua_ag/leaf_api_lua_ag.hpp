#pragma once

// Entry points of the Lua binding group lua_ag (script methods of BudgetWrapper,
// StoryEventWrapper, StoryPlotWrapper, PositionWrapper, AITargetLocationWrapper and
// LuaGetTime; see lua_ag.cpp and REPORT.txt). The address of the original routine is in
// the comment above each declaration.

#include <cstddef>
#include <cstdint>

#include "game/lua/script/lua_script.hpp"

namespace leaf {
namespace lua_ag {

// Script views of the wrapper classes that lua_script.hpp does not name yet. Each one
// derives from LuaUserVar (0x28 bytes); the fields are named after the methods that use them.

// BudgetWrapper: Owner (+0x28) is the object whose +0x88 is the budget manager.
struct BudgetWrapper : luascript::LuaUserVar {
    void* Owner;                    // +0x28
};
static_assert(offsetof(BudgetWrapper, Owner) == 0x28);

// StoryPlotWrapper: Plot (+0x38) is the story plot object (its name is at +0x640).
struct StoryPlotWrapper : luascript::LuaUserVar {
    std::uint8_t Unknown28[0x10];
    void* Plot;                     // +0x38
};
static_assert(offsetof(StoryPlotWrapper, Plot) == 0x38);

// StoryEventWrapper: Event (+0x38) is the story event object.
struct StoryEventWrapper : luascript::LuaUserVar {
    std::uint8_t Unknown28[0x10];
    void* Event;                    // +0x38
};
static_assert(offsetof(StoryEventWrapper, Event) == 0x38);

// AITargetLocationWrapper: Target (+0x38) is the located object (vtable slots 6 and 13 are
// used; slot 13 gives a float position).
struct AITargetLocationWrapper : luascript::LuaUserVar {
    std::uint8_t Unknown28[0x10];
    void* Target;                   // +0x38
};
static_assert(offsetof(AITargetLocationWrapper, Target) == 0x38);

// PositionWrapper: a position of three floats; all three at 1e18 mean "no position".
struct PositionWrapper : luascript::LuaUserVar {
    float X;                        // +0x28
    float Y;                        // +0x2c
    float Z;                        // +0x30
};
static_assert(offsetof(PositionWrapper, X) == 0x28);
static_assert(offsetof(PositionWrapper, Y) == 0x2c);
static_assert(offsetof(PositionWrapper, Z) == 0x30);

// LuaGetTime: a stateless view; its methods read game globals only.
struct LuaGetTime : luascript::LuaUserVar {};

}  // namespace lua_ag

// 0x140258770: StoryEventWrapper::Is_Valid. The same routine serves LuaScriptWrapper,
// AITargetLocationWrapper and StoryPlotWrapper (all keep their object at +0x38): true when
// that object is set.
luascript::LuaTable* StoryEventWrapper_Is_Valid(lua_ag::StoryEventWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1405406b0: LuaGetTime::Frame; the game frame rate as a number (uint32 global over int32
// global, as floats).
luascript::LuaTable* LuaGetTime_Frame(lua_ag::LuaGetTime* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1405460a0: LuaGetTime::Galactic_Time; nothing when the galactic lookup fails.
luascript::LuaTable* LuaGetTime_Galactic_Time(lua_ag::LuaGetTime* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x14060e560: AITargetLocationWrapper::Get_Game_Object; nothing for a dead target.
luascript::LuaTable* AITargetLocationWrapper_Get_Game_Object(lua_ag::AITargetLocationWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x14060efb0: PositionWrapper::Is_Valid; false only when all three coordinates are 1e18.
luascript::LuaTable* PositionWrapper_Is_Valid(lua_ag::PositionWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1406bcc80: BudgetWrapper::Allocate_Resources(amount).
luascript::LuaTable* BudgetWrapper_Allocate_Resources(lua_ag::BudgetWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1406bd020: BudgetWrapper::Get_Spendable_Resources.
luascript::LuaTable* BudgetWrapper_Get_Spendable_Resources(lua_ag::BudgetWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1406bd0e0: BudgetWrapper::Get_Unallocated_Resources.
luascript::LuaTable* BudgetWrapper_Get_Unallocated_Resources(lua_ag::BudgetWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1406bd1a0: BudgetWrapper::Give_Resources_To_Goal(amount, goal).
luascript::LuaTable* BudgetWrapper_Give_Resources_To_Goal(lua_ag::BudgetWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1406bd7a0: BudgetWrapper::Take_Resources_From_Goal(amount, goal).
luascript::LuaTable* BudgetWrapper_Take_Resources_From_Goal(lua_ag::BudgetWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x140724480: StoryPlotWrapper::Get_Event(name); nothing when the event is not in the plot.
luascript::LuaTable* StoryPlotWrapper_Get_Event(lua_ag::StoryPlotWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x1407246e0: StoryPlotWrapper::Reset.
luascript::LuaTable* StoryPlotWrapper_Reset(lua_ag::StoryPlotWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x14073e4f0: StoryEventWrapper::Clear_Dialog_Text (tidies the wide-string list at +0x2c0).
luascript::LuaTable* StoryEventWrapper_Clear_Dialog_Text(lua_ag::StoryEventWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x14073e9a0: StoryEventWrapper::Set_Dialog(text).
luascript::LuaTable* StoryEventWrapper_Set_Dialog(lua_ag::StoryEventWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

// 0x14073eef0: StoryEventWrapper::Set_Reward_Type(name); stores the hashed name.
luascript::LuaTable* StoryEventWrapper_Set_Reward_Type(lua_ag::StoryEventWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* params);

}  // namespace leaf
