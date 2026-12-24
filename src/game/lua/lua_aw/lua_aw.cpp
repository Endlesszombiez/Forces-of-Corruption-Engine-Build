#include "game/ui/command_bar_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/localization/database.hpp"
#include "game/lua/lua_aw/leaf_api_lua_aw.hpp"

#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

// External recovered entry in leaf_a/float4.cpp (no shared declaration).
float* Float4_From_Bytes(float* out, std::int32_t a, std::int32_t b, std::int32_t c, std::int32_t d);

namespace leaf {
namespace {
using namespace luascript;

// LuaScriptClass: Is_Thread_Active compares a signed index against the
// 0x40-byte thread-record vector at +0x40/+0x48 (0x140255d4b).
struct ThreadRecord { std::uint8_t Unknown00[0x40]; };
static_assert(sizeof(ThreadRecord) == 0x40);
struct ScriptThreads {
    std::uint8_t Unknown00[0x40];
    ThreadRecord* First;
    ThreadRecord* Last;
};
static_assert(offsetof(ScriptThreads, First) == 0x40);
static_assert(offsetof(ScriptThreads, Last) == 0x48);

// GameModeClass: the object registry is +0x18 at the three binding call sites.
struct ModeFields {
    std::uint8_t Unknown00[0x18];
    void* Registry;
};
static_assert(offsetof(ModeFields, Registry) == 0x18);

// PlayerClass: player identifier used by generic-object creation and FOW reveal.
struct PlayerFields {
    std::uint8_t Unknown00[0x4c];
    std::int32_t ID;
};
static_assert(offsetof(PlayerFields, ID) == 0x4c);

// LuaFOWCellsClass: Reveal passes the embedded cell vector to the mode and
// writes the owning player ID, at 0x1406a5a4a and 0x1406a5a51 respectively.
struct FOWCells : LuaUserVar {
    game_stl::Vector<std::int32_t> Cells;
    std::int32_t Player_ID;
};
static_assert(offsetof(FOWCells, Cells) == 0x28);
static_assert(offsetof(FOWCells, Player_ID) == 0x40);

// BudgetWrapper and BudgetBlockStatus: 0x1406bd9be..0x1406bd9d9.
struct BudgetFields : LuaUserVar { void* Owner; };
static_assert(offsetof(BudgetFields, Owner) == 0x28);
struct BudgetStatus : LuaUserVar {
    LuaVar* Source;
    bool Waiting_For_Spendable;
    std::uint8_t Unknown31[7];
    void* Owner;
    float Amount;
};
static_assert(offsetof(BudgetStatus, Source) == 0x28);
static_assert(offsetof(BudgetStatus, Waiting_For_Spendable) == 0x30);
static_assert(offsetof(BudgetStatus, Owner) == 0x38);
static_assert(offsetof(BudgetStatus, Amount) == 0x40);

const char* Text(std::uintptr_t address) { return reimpl::at<const char>(address); }
bool Is_Argument(LuaVar* var, std::uintptr_t type) {
    return var != nullptr && Is_Kind_Of(var, type);
}
LuaVar* Retain_Argument(LuaVar* var, std::uintptr_t type) {
    if (!Is_Argument(var, type)) return nullptr;
    Add_Ref(var);
    return var;
}
void Release_If_Set(LuaVar* var) { if (var != nullptr) Release(var); }
std::int32_t Player_ID(PlayerWrapper* wrapper) {
    return reinterpret_cast<PlayerFields*>(wrapper->Player)->ID;
}
// The original result-table paths call the pool directly, without the
// Return_Variable null check after allocating the table.
LuaTable* Push_Result(LuaVar* var) {
    if (var == nullptr) return nullptr;
    LuaTable* table = Alloc_Lua_Table();
    Push(table, var);
    return table;
}
} // namespace

LuaTable* LuaCreateThread_Is_Thread_Active(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error_VR(script, "LuaCreateThread::Is_Thread_Active -- invalid number of parameters.  Expected 1, got %d.", count);
        return nullptr;
    }
    LuaVar* var = Retain_Argument(Param(params, 0), luascript::type_info::kLuaNumber);
    if (var == nullptr) {
        Script_Error_VR(script, "LuaCreateThread::Is_Thread_Active -- Expected a thread id.");
        return nullptr;
    }
    return engine::lua::With_Reference(var,[&]() -> LuaTable* {
    const auto index = static_cast<std::int32_t>(static_cast<LuaNumber*>(var)->Value);
    const auto* threads = reinterpret_cast<const ScriptThreads*>(script);
    LuaTable* result = nullptr;
    if (index < 0 || index >= static_cast<std::int32_t>(threads->Last - threads->First)) {
        LuaBool* value = New_Bool(false);
        if (value != nullptr) result = Push_Result(value);
    } else {
        // Allocation precedes the thread lookup, and failed allocation must
        // still call Return_Variable(self, nullptr).
        auto* value = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
        if (value != nullptr) {
            const bool active = Get_Record64_Payload(script, index) != nullptr;
            engine::lua::Initialize_Bool_Header(value);
            value->Value = active;
            value->RefCount = 0;
        }
        result = Return_Variable(self, value);
    }
    return result;
    });
}
REIMPL_REPLACE(0x140255c90, leaf::LuaCreateThread_Is_Thread_Active);

LuaTable* GameObjectWrapper_Get_Game_Scoring_Type(GameObjectWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    void* type = nullptr;
    void* behavior = self->Object->Get_Interface(0x16);
    if (behavior != nullptr) type = Owner_Ext110_Ptr_58_Or_Null(behavior);
    if (type == nullptr) {
        behavior = self->Object->Get_Interface(5);
        if (behavior != nullptr) {
            behavior = self->Object->Get_Interface(5);
            type = reinterpret_cast<void*>(tiny::Get_Qword_Through_Second<0xc8, 0x48>(behavior, self->Object));
            if (type == nullptr && self->Object->Unknown54 != 0x3fffff && game::Active_Game_Mode() != nullptr) {
                void* mode = leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), game::Active_Game_Mode());
                if (mode != nullptr) {
                    void* object = collision::Find_Object_By_Id(static_cast<ModeFields*>(mode)->Registry,
                        static_cast<std::uint32_t>(self->Object->Unknown54));
                    if (object != nullptr) type = static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(object));
                }
            }
        }
        if (type == nullptr) type = static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
    }
    return Push_Result(static_cast<LuaVar*>(leaf::Create_Type_Wrapper_YD(type, script)));
}
REIMPL_REPLACE(0x14057d0c0, leaf::GameObjectWrapper_Get_Game_Scoring_Type);

LuaTable* LuaCreateGenericObjectClass_Function_Call(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 3) {
        Script_Error(script, Text(0x1408b9e10), count);
        return nullptr;
    }
    LuaVar* name = Retain_Argument(Param(params, 0), luascript::type_info::kLuaString);
    LuaVar* type_wrapper = Retain_Argument(Param(params, 0), luascript::type_info::kGameObjectTypeWrapper);
    auto* player = static_cast<PlayerWrapper*>(Retain_Argument(Param(params, 2), luascript::type_info::kPlayerWrapper));
    LuaTable* result = nullptr;
    if (player == nullptr) {
        Script_Error(script, Text(0x1408b9e60));
    } else {
        void* type = nullptr;
        if (type_wrapper != nullptr) {
            type = static_cast<GameObjectTypeWrapper*>(type_wrapper)->Type;
        } else if (name != nullptr) {
            type = Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),
                reinterpret_cast<const std::string*>(&static_cast<LuaString*>(name)->Value));
        }
        if (type == nullptr) {
            Script_Error(script, Text(0x1408b9eb0));
        } else {
            float position[3];
            if (!static_cast<bool>(leaf::Resolve_Wrapper_Position_PU(Param(params, 1), position, static_cast<float*>(nullptr)))) {
                Script_Error(script, Text(0x1408b9f00));
            } else {
                float zero[3] = {};
                const auto id = Player_ID(player);
                auto* mode = reinterpret_cast<ModeFields*>(game::Active_Game_Mode());
                auto* object = static_cast<GameObjectClass*>(leaf::Create_Object_ZI(mode->Registry, type, id,
                    position, zero, true, false));
                if (object == nullptr) {
                    // The original supplies no extra argument for this %s.
                    Script_Error(script, Text(0x1408b9f50));
                } else {
                    auto* wrapper = static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(object, script, true));
                    result = Return_Variable(self, wrapper);
                }
            }
        }
    }
    Release_If_Set(player);
    Release_If_Set(type_wrapper);
    Release_If_Set(name);
    return result;
}
REIMPL_REPLACE(0x1406a1d20, leaf::LuaCreateGenericObjectClass_Function_Call);

LuaTable* LuaGameMessageClass_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) != 1) {
        // Unlike the other count errors, this routine never sets r8 to count.
        Script_Error_VR(script, "Game_Message -- invalid number of parameters.  Expected 1, got %d.", params);
        return nullptr;
    }
    if (*engine::simulation::Auto_Resolve_Field<void*,0x10>() == nullptr) {
        Script_Error_VR(script, "Game_Message -- no method for text display found.", params);
        return nullptr;
    }
    LuaVar* text = Retain_Argument(Param(params, 0), luascript::type_info::kLuaString);
    if (text == nullptr) {
        Script_Error_VR(script, "Game_Message -- invalid type for parameter 1.  Expected string.");
        return nullptr;
    }
    return engine::lua::With_Reference(text,[&]() -> LuaTable* {
    float color[4];
    float* color_ptr = ::Float4_From_Bytes(color, 255, 255, 255, 255);
    auto* localized = static_cast<game_stl::WString*>(leaf::Find_Localized_Name_UQ(localization::Master_As<void>(),
        &static_cast<LuaString*>(text)->Value, true));
    leaf::Queue_Text_Message_TI(engine::ui::Command_Bar(), localized, color_ptr, true, reinterpret_cast<void *>(std::uintptr_t{0}));
    tiny::Do_Nothing(); // Recovered 0x1401f9440: trivial color destructor.
    return nullptr;
    });
}
REIMPL_REPLACE(0x1406a33e0, leaf::LuaGameMessageClass_Function_Call);

LuaTable* LuaFOWRevealCommandClass_Reveal(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical()) {
        Script_Error_VR(script, "LuaFOWRevealCommandClass -- Command only valid in a tactical game.");
        return nullptr;
    }
    if (Param_Count(params) < 2) {
        Script_Error_VR(script, "LuaFOWRevealCommandClass -- Requires at least 2 parameters: (player, object).");
        return nullptr;
    }
    auto* player = static_cast<PlayerWrapper*>(Retain_Argument(Param(params, 0), luascript::type_info::kPlayerWrapper));
    if (player == nullptr) {
        Script_Error_VR(script, "LuaFOWRevealCommandClass -- Expected player object as first parameter.");
        return nullptr;
    }
    return engine::lua::With_Reference(player,[&]() -> LuaTable* {
    auto* object = static_cast<GameObjectWrapper*>(Retain_Argument(Param(params, 1), luascript::type_info::kGameObjectWrapper));
    return engine::lua::With_Reference(object,[&]() -> LuaTable* {
    float position[3] = {1.0e18f, 1.0e18f, 1.0e18f}; // 0x5d5e0b6b
    float radius = 0.0f;
    float outer_radius = 0.0f;
    LuaTable* result = nullptr;
    bool have_position = true;
    if (object != nullptr && Param_Count(params) < 3) {
        position[0] = object->Object->PositionX;
        position[1] = object->Object->PositionY;
        position[2] = object->Object->PositionZ;
    } else {
        Release_If_Set(object);
        object = nullptr;
        if (Param_Count(params) < 3) {
            Script_Error_VR(script, "LuaFOWRevealCommandClass -- Expected 3rd parameter for reveal radius.");
            have_position = false;
        } else {
            // Invalid radii are deliberately dereferenced as null, as in the
            // original; this binding does not report a radius type error.
            LuaVar* number = Retain_Argument(Param(params, 2), luascript::type_info::kLuaNumber);
            engine::lua::With_Reference(number,[&] {
            radius = static_cast<float>(static_cast<LuaNumber*>(number)->Value);
            outer_radius = radius;
            if (Param_Count(params) > 3) {
                LuaVar* other = Param(params, 3);
                if (!Is_Argument(other, luascript::type_info::kLuaNumber)) other = nullptr;
                if (number != other) {
                    Release(number);
                    number = other;
                    if (number != nullptr) Add_Ref(number);
                }
                outer_radius = static_cast<float>(static_cast<LuaNumber*>(number)->Value);
            }
            static_cast<bool>(leaf::Resolve_Wrapper_Position_PU(Param(params, 1), position, static_cast<float*>(nullptr)));
            });
        }
    }
    if (have_position) {
        if (position[0] == 1.0e18f && position[1] == 1.0e18f && position[2] == 1.0e18f) {
            Script_Error_VR(script, "LuaFOWRevealCommandClass -- Undable to get a valid position from parameter 2.");
        } else {
            auto* cells = static_cast<FOWCells*>(leaf::Create_Lua_FOW_Cells_WU(std::int32_t{0x828}));
            cells->AddRef();
            result = engine::lua::With_Reference(cells,[&]() -> LuaTable* {
            cells->Player_ID = Player_ID(player);
            if (object != nullptr) {
                GameObjectClass* target = object->Object;
                const auto id = Player_ID(player);
                leaf::Update_Object_Visibility_Radius_XQ(game::Active_Game_Mode(), id, target, reinterpret_cast<std::uintptr_t>(&cells->Cells), false);
            } else {
                const auto id = Player_ID(player);
                leaf::Apply_Scaled_Player_Effect_PN(game::Active_Game_Mode(), id, position, radius, outer_radius, reinterpret_cast<std::uint64_t>(&cells->Cells));
            }
            return Return_Variable(self, cells);
            });
        }
    }
    return result;
    });
    });
}
REIMPL_REPLACE(0x1406a5700, leaf::LuaFOWRevealCommandClass_Reveal);

LuaTable* BudgetWrapper_Wait_For_Spendable_Resources(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x1408beae0), count);
        return nullptr;
    }
    LuaVar* var = Param(params, 0);
    if (!Is_Argument(var, luascript::type_info::kLuaNumber)) {
        Script_Error(script, Text(0x1408beb40));
        return nullptr;
    }
    auto* status = static_cast<BudgetStatus*>(Factory_BudgetBlockStatus(0x80f));
    const float amount = static_cast<float>(static_cast<LuaNumber*>(var)->Value);
    void* owner = static_cast<BudgetFields*>(self)->Owner;
    Set_Ref_Field_28(status, self);
    status->Owner = owner;
    status->Waiting_For_Spendable = true;
    status->Amount = amount;
    return Push_Result(status);
}
REIMPL_REPLACE(0x1406bd910, leaf::BudgetWrapper_Wait_For_Spendable_Resources);
} // namespace leaf
