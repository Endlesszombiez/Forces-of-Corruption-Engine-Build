#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Lua binding group lua_ag: script methods of BudgetWrapper, StoryEventWrapper,
// StoryPlotWrapper, PositionWrapper, AITargetLocationWrapper and LuaGetTime (see
// leaf_api_lua_ag.hpp and REPORT.txt for every address and its status).

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"

namespace leaf {
namespace {

using luascript::LuaBool;
using luascript::LuaNumber;
using luascript::LuaScriptClass;
using luascript::LuaString;
using luascript::LuaTable;
using luascript::LuaVar;
using luascript::Script_Error;

// The object a BudgetWrapper reaches through Owner (+0x28): its budget manager pointer is at +0x88.
struct BudgetOwnerFields {
    std::uint8_t Unknown00[0x88];
    std::uint8_t* Budget;           // +0x88
};
static_assert(offsetof(BudgetOwnerFields, Budget) == 0x88);

// The story plot object (StoryPlotWrapper +0x38): its name string is at +0x640.
struct StoryPlotFields {
    std::uint8_t Unknown00[0x640];
    game_stl::String Name;          // +0x640
};
static_assert(offsetof(StoryPlotFields, Name) == 0x640);

// The story event object (StoryEventWrapper +0x38).
struct StoryEventFields {
    std::uint8_t Unknown00[0x3c];
    std::uint32_t Reward_Type;      // +0x3c (Set_Reward_Type)
    std::uint8_t Unknown40[0x230 - 0x40];
    game_stl::String Dialog;        // +0x230 (Set_Dialog)
    std::uint8_t Unknown250[0x2c0 - 0x250];
    game_stl::WString* Text_First;  // +0x2c0 (Clear_Dialog_Text tidies each element)
    game_stl::WString* Text_Last;   // +0x2c8 (reset to Text_First by Clear_Dialog_Text)
};
static_assert(offsetof(StoryEventFields, Reward_Type) == 0x3c);
static_assert(offsetof(StoryEventFields, Dialog) == 0x230);
static_assert(offsetof(StoryEventFields, Text_First) == 0x2c0);
static_assert(offsetof(StoryEventFields, Text_Last) == 0x2c8);

// The galactic clock object found by 0x14028a950: the int32 at +0x10 is scaled by a float global.
struct GalacticClockFields {
    std::uint8_t Unknown00[0x10];
    std::int32_t Tick_Count;        // +0x10 (original name unknown)
};
static_assert(offsetof(GalacticClockFields, Tick_Count) == 0x10);

// PositionWrapper coordinates: 1e18 on all three axes means "no position".
constexpr float kUnsetCoordinate = 1e18f;

// Script error text (format strings from .rdata).
const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }

// Calls the virtual at byte offset `slot` of `object` (0x30 is slot 6, 0x68 is slot 13).
template <class R, class... Args>
R Call_Slot(void* object, std::size_t slot, Args... args) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<R (*)(void*, Args...)>(vtable[slot / sizeof(void*)])(object, args...);
}

// The budget manager of a BudgetWrapper: Owner->Budget (no null check, as the original).
std::uint8_t* Budget_Manager(const lua_ag::BudgetWrapper* self) {
    return static_cast<BudgetOwnerFields*>(self->Owner)->Budget;
}

// Returns a result table holding a boolean (nullptr when the boolean cannot be allocated).
LuaTable* Return_Bool(luascript::LuaUserVar* self, bool value) {
    return luascript::Return_Variable(self, luascript::New_Bool(value));
}

// Missing or wrong-count check of a one-argument method: reports the count and returns true.
bool Wrong_Count(LuaScriptClass* script, LuaTable* params, std::uint64_t expected, std::uintptr_t text) {
    const std::uint64_t count = luascript::Param_Count(params);
    if (count == expected) return false;
    Script_Error(script, Text(text), count);
    return true;
}

// True when the argument is a non-null LuaVar of the given type (the original tests the
// pointer first, then walks the type chain).
bool Is_Argument(luascript::LuaVar* var, std::uintptr_t type_info_va) {
    return var != nullptr && luascript::Is_Kind_Of(var, type_info_va);
}

// Shared body of Get_Spendable_Resources and Get_Unallocated_Resources. The original
// allocates the result first, then calls the manager getter (a float) and stores it as a number.
template <std::uintptr_t Getter>
LuaTable* Budget_Float_Result(lua_ag::BudgetWrapper* self) {
    auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (number == nullptr) return nullptr;
    number->RefCount = 0;
    engine::lua::Initialize_Number_Header(number);
    auto* manager=Budget_Manager(self);void* table=*reinterpret_cast<void**>(manager+0x80);
    const float value=table?(Getter==0x140613690?leaf::Get_Min_Of_Sum_3c_38_And_2c(table,manager):leaf::Get_Holder_Value_28(table,manager)):0.0f;
    number->Value = static_cast<double>(value);
    return luascript::Return_Variable(self, number);
}

// Shared body of Give_Resources_To_Goal and Take_Resources_From_Goal: the amount (a double)
// must not be negative; the sign is applied in float precision. The result is the boolean
// byte returned by the manager (stored raw, as the original does).
LuaTable* Budget_Goal_Transfer(lua_ag::BudgetWrapper* self, LuaScriptClass* script, LuaTable* params, bool give,
                               std::uintptr_t count_text, std::uintptr_t number_text, std::uintptr_t value_text,
                               std::uintptr_t goal_text) {
    if (Wrong_Count(script, params, 2, count_text)) return nullptr;
    LuaVar* amount_var = luascript::Param(params, 0);
    if (!Is_Argument(amount_var, luascript::type_info::kLuaNumber)) {
        Script_Error(script, Text(number_text));
        return nullptr;
    }
    const double amount = static_cast<LuaNumber*>(amount_var)->Value;
    if (amount <= 0.0 && amount != 0.0) {
        Script_Error(script, Text(value_text), amount);
        return nullptr;
    }
    LuaVar* goal_var = luascript::Param(params, 1);
    if (!Is_Argument(goal_var, luascript::type_info::kLuaString)) {
        Script_Error(script, Text(goal_text));
        return nullptr;
    }
    const float signed_amount = give ? static_cast<float>(amount) : -static_cast<float>(amount);
    const std::uint8_t ok = static_cast<std::uint8_t>(leaf::Transfer_Named_Budget_WA(Budget_Manager(self), signed_amount,
                                                       &static_cast<LuaString*>(goal_var)->Value));
    LuaBool* result = luascript::New_Bool(false);
    if (result == nullptr) return nullptr;
    *reinterpret_cast<std::uint8_t*>(&result->Value) = ok;
    return luascript::Return_Variable(self, result);
}

}  // namespace

// ---- 0x140258770 ----------------------------------------------------------------
// StoryEventWrapper::Is_Valid, shared with LuaScriptWrapper, AITargetLocationWrapper and
// StoryPlotWrapper: a boolean that is true when the object at +0x38 is set.
luascript::LuaTable* StoryEventWrapper_Is_Valid(lua_ag::StoryEventWrapper* self, LuaScriptClass*, LuaTable*) {
    return luascript::Return_Variable(self,luascript::New_Bool(self->Event != nullptr));
}

// ---- 0x1405406b0 ----------------------------------------------------------------
// LuaGetTime::Frame: a uint32 global divided by an int32 global (both read at run time),
// computed in float and returned as a number.
luascript::LuaTable* LuaGetTime_Frame(lua_ag::LuaGetTime* self, LuaScriptClass*, LuaTable*) {
    auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (number == nullptr) return nullptr;
    number->RefCount = 0;
    engine::lua::Initialize_Number_Header(number);
    const float numerator = static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>());
    const float denominator = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    number->Value = static_cast<double>(numerator / denominator);
    return luascript::Return_Variable(self, number);
}

// ---- 0x1405460a0 ----------------------------------------------------------------
// LuaGetTime::Galactic_Time: the galactic clock object (found by id 0 under the global at
// 0x140b153e0) has its tick count scaled by the float global at 0x140b0a344. The lookup is
// made before and after the allocation, as the original does.
luascript::LuaTable* LuaGetTime_Galactic_Time(lua_ag::LuaGetTime* self, LuaScriptClass*, LuaTable*) {
    void* owner = engine::modes::Manager_Field<std::uint8_t,0x0>();
    if (Find_Child_By_Id(owner, 0) == nullptr) return nullptr;
    auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (number == nullptr) return nullptr;
    number->RefCount = 0;
    engine::lua::Initialize_Number_Header(number);
    // The original reads the clock without a null check after the first lookup succeeded.
    const auto* clock = static_cast<const GalacticClockFields*>(Find_Child_By_Id(owner, 0));
    number->Value = static_cast<double>(static_cast<float>(clock->Tick_Count) * *engine::simulation::Synchronizer_Field<float,0x24>());
    return luascript::Return_Variable(self, number);
}

// ---- 0x14060e560 ----------------------------------------------------------------
// AITargetLocationWrapper::Get_Game_Object: the target's slot 6 is called twice (once as a
// check, once for the argument) and the result goes to 0x1405751d0 with the script and true.
luascript::LuaTable* AITargetLocationWrapper_Get_Game_Object(lua_ag::AITargetLocationWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (self->Target == nullptr) return nullptr;
    if (Call_Slot<void*>(self->Target, 0x30) == nullptr) return nullptr;
    void* found = static_cast<void*>(leaf::Wrap_Game_Object_RP(Call_Slot<void*>(self->Target, 0x30), script, true));
    if (found == nullptr) return nullptr;
    return luascript::Return_Variable(self, static_cast<LuaVar*>(found));
}

// ---- 0x14060efb0 ----------------------------------------------------------------
// PositionWrapper::Is_Valid: false only when X, Y and Z all equal 1e18 (NaN compares unequal).
luascript::LuaTable* PositionWrapper_Is_Valid(lua_ag::PositionWrapper* self, LuaScriptClass*, LuaTable*) {
    const bool unset = self->X == kUnsetCoordinate && self->Y == kUnsetCoordinate && self->Z == kUnsetCoordinate;
    return Return_Bool(self, !unset);
}

// ---- 0x1406bcc80 ----------------------------------------------------------------
// BudgetWrapper::Allocate_Resources(amount): the manager's float setter (through the
// statics forwarder for 0x1406110e0); nothing is returned.
luascript::LuaTable* BudgetWrapper_Allocate_Resources(lua_ag::BudgetWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (Wrong_Count(script, params, 1, 0x1408be950)) return nullptr;
    LuaVar* var = luascript::Param(params, 0);
    if (!Is_Argument(var, luascript::type_info::kLuaNumber)) {
        Script_Error(script, Text(0x1408be9b0));
        return nullptr;
    }
    statics::Forward_Float_To_Record<0x1406110e0>(Budget_Manager(self), static_cast<float>(static_cast<LuaNumber*>(var)->Value));
    return nullptr;
}

// ---- 0x1406bd020 ----------------------------------------------------------------
// BudgetWrapper::Get_Spendable_Resources.
luascript::LuaTable* BudgetWrapper_Get_Spendable_Resources(lua_ag::BudgetWrapper* self, LuaScriptClass*, LuaTable*) {
    return Budget_Float_Result<0x140613690>(self);
}

// ---- 0x1406bd0e0 ----------------------------------------------------------------
// BudgetWrapper::Get_Unallocated_Resources.
luascript::LuaTable* BudgetWrapper_Get_Unallocated_Resources(lua_ag::BudgetWrapper* self, LuaScriptClass*, LuaTable*) {
    return Budget_Float_Result<0x140613790>(self);
}

// ---- 0x1406bd1a0 ----------------------------------------------------------------
// BudgetWrapper::Give_Resources_To_Goal(amount, goal).
luascript::LuaTable* BudgetWrapper_Give_Resources_To_Goal(lua_ag::BudgetWrapper* self, LuaScriptClass* script, LuaTable* params) {
    return Budget_Goal_Transfer(self, script, params, true, 0x1408bec80, 0x1408bece0, 0x1408bed50, 0x1408bede0);
}

// ---- 0x1406bd7a0 ----------------------------------------------------------------
// BudgetWrapper::Take_Resources_From_Goal(amount, goal).
luascript::LuaTable* BudgetWrapper_Take_Resources_From_Goal(lua_ag::BudgetWrapper* self, LuaScriptClass* script, LuaTable* params) {
    return Budget_Goal_Transfer(self, script, params, false, 0x1408bee50, 0x1408beeb0, 0x1408bef20, 0x1408befb0);
}

// ---- 0x140724480 ----------------------------------------------------------------
// StoryPlotWrapper::Get_Event(name): the plot's event lookup (by name), then the script
// wrapper of the event. A missing event is reported with its name and the plot's name.
luascript::LuaTable* StoryPlotWrapper_Get_Event(lua_ag::StoryPlotWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Plot == nullptr) return nullptr;
    const auto count=luascript::Param_Count(params);
    if(count!=1){leaf::Script_Error_VR(script,"StoryPlotWrapper::Get_Event -- invalid number of parameters.  Expected 1, got %d.",count);return nullptr;}
    LuaVar* var=luascript::Param(params,0);
    if(!Is_Argument(var,luascript::type_info::kLuaString)){
        leaf::Script_Error_VR(script,"StoryPlotWrapper::Get_Event -- invalid type for parameter 1.  Expected string.");return nullptr;
    }
    luascript::Add_Ref(var);
    return engine::lua::With_Reference(var,[&]()->LuaTable*{
        auto* name=static_cast<LuaString*>(var);
        const auto found=Find_Upper_Name_Entry(self->Plot,name->Value.c_str());
        if(!found){
            auto* plot=static_cast<StoryPlotFields*>(self->Plot);
            leaf::Script_Error_VR(script,"StoryPlotWrapper::Get_Event -- cannot find event %s in plot %s.",name->Value.c_str(),plot->Name.c_str());return nullptr;
        }
        auto* event=static_cast<LuaVar*>(Create_Story_Event_Wrapper_CY(reinterpret_cast<void*>(found),script));
        // Return_Variable owns the new unreferenced wrapper on every result failure.
        return luascript::Return_Variable(self,event);
    });
}

// ---- 0x1407246e0 ----------------------------------------------------------------
// StoryPlotWrapper::Reset: forwards to 0x14052fc10 with the plot object; the original leaves
// rdx and r8 (script and params) untouched, so they are passed through.
luascript::LuaTable* StoryPlotWrapper_Reset(lua_ag::StoryPlotWrapper* self, LuaScriptClass* /*script*/, LuaTable* /*params*/) {
    if (self->Plot != nullptr) leaf::StoryPlot_Reset_Events_OS(self->Plot);
    return nullptr;
}

// ---- 0x14073e4f0 ----------------------------------------------------------------
// StoryEventWrapper::Clear_Dialog_Text: tidies each wide string of the list at +0x2c0, then
// resets the end pointer to the first element (the storage is kept).
luascript::LuaTable* StoryEventWrapper_Clear_Dialog_Text(lua_ag::StoryEventWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Event == nullptr) return nullptr;
    auto* event = static_cast<StoryEventFields*>(self->Event);
    game_stl::WString* first = event->Text_First;
    for (game_stl::WString* text = first; text != event->Text_Last; ++text) game_stl::Tidy(text);
    event->Text_Last = first;
    return nullptr;
}

// ---- 0x14073e9a0 ----------------------------------------------------------------
// StoryEventWrapper::Set_Dialog(text): copies the text into the dialog string (unless it
// is already that string), then calls 0x14047d9c0 with the text and 0.
luascript::LuaTable* StoryEventWrapper_Set_Dialog(lua_ag::StoryEventWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if(!self->Event)return nullptr;const auto count=luascript::Param_Count(params);
    if(count!=1){leaf::Script_Error_VR(script,"StoryEventWrapper::Set_Dialog -- invalid number of parameters.  Expected 1, got %d.",count);return nullptr;}
    auto* var=luascript::Param(params,0);if(!Is_Argument(var,luascript::type_info::kLuaString)){leaf::Script_Error_VR(script,"StoryEventWrapper::Set_Dialog -- invalid type for parameter 1.  Expected string.");return nullptr;}
    luascript::Add_Ref(var);return engine::lua::With_Reference(var,[&]()->LuaTable*{
        if(!self->Event)return nullptr;
        auto* text=static_cast<LuaString*>(var);auto& target=static_cast<StoryEventFields*>(self->Event)->Dialog;
        if(&target!=&text->Value)leaf::Assign_String_TA(&target,text->Value.c_str(),text->Value.Size);
        leaf::Load_Story_Dialog_UA(text->Value.c_str(),nullptr);return nullptr;
    });
}

// ---- 0x14073eef0 ----------------------------------------------------------------
// StoryEventWrapper::Set_Reward_Type(name): stores the hashed name (leaf_h) in the event.
luascript::LuaTable* StoryEventWrapper_Set_Reward_Type(lua_ag::StoryEventWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if(!self->Event)return nullptr;
    const auto count=luascript::Param_Count(params);
    if(count!=1){leaf::Script_Error_VR(script,"StoryEventWrapper::Set_Reward_Type -- invalid number of parameters.  Expected 1, got %d.",count);return nullptr;}
    auto* var=luascript::Param(params,0);
    if(!Is_Argument(var,luascript::type_info::kLuaString)){leaf::Script_Error_VR(script,"StoryEventWrapper::Set_Reward_Type -- invalid type for parameter 1.  Expected string.");return nullptr;}
    luascript::Add_Ref(var);return engine::lua::With_Reference(var,[&]()->LuaTable*{
        if(!self->Event)return nullptr;
        static_cast<StoryEventFields*>(self->Event)->Reward_Type=leaf_h::Hashed_Name_Value(static_cast<LuaString*>(var)->Value.c_str());return nullptr;
    });
}

}  // namespace leaf

REIMPL_REPLACE(0x140258770, leaf::StoryEventWrapper_Is_Valid);
REIMPL_REPLACE(0x1405406b0, leaf::LuaGetTime_Frame);
REIMPL_REPLACE(0x1405460a0, leaf::LuaGetTime_Galactic_Time);
REIMPL_REPLACE(0x14060e560, leaf::AITargetLocationWrapper_Get_Game_Object);
REIMPL_REPLACE(0x14060efb0, leaf::PositionWrapper_Is_Valid);
REIMPL_REPLACE(0x1406bcc80, leaf::BudgetWrapper_Allocate_Resources);
REIMPL_REPLACE(0x1406bd020, leaf::BudgetWrapper_Get_Spendable_Resources);
REIMPL_REPLACE(0x1406bd0e0, leaf::BudgetWrapper_Get_Unallocated_Resources);
REIMPL_REPLACE(0x1406bd1a0, leaf::BudgetWrapper_Give_Resources_To_Goal);
REIMPL_REPLACE(0x1406bd7a0, leaf::BudgetWrapper_Take_Resources_From_Goal);
REIMPL_REPLACE(0x140724480, leaf::StoryPlotWrapper_Get_Event);
REIMPL_REPLACE(0x1407246e0, leaf::StoryPlotWrapper_Reset);
REIMPL_REPLACE(0x14073e4f0, leaf::StoryEventWrapper_Clear_Dialog_Text);
REIMPL_REPLACE(0x14073e9a0, leaf::StoryEventWrapper_Set_Dialog);
REIMPL_REPLACE(0x14073eef0, leaf::StoryEventWrapper_Set_Reward_Type);
