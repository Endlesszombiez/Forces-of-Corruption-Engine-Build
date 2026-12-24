#include "game/events/ev_a/move_to_garrison_event.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/random_state.hpp"
// Lua binding retry group lua_ay; layouts and branches follow the assigned disassembly.
#include "game/lua/lua_ay/leaf_api_lua_ay.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/statics/static_templates.hpp"
#include <cstring>
#include <emmintrin.h>
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"

namespace leaf {
namespace {
using namespace luascript;

// LuaScriptWrapper, 0x14025804a: its wrapped script is at +0x38.
struct ScriptWrapperFields {
    std::uint8_t Padding00[0x38];
    LuaScriptClass* Script;
};
static_assert(offsetof(ScriptWrapperFields, Script) == 0x38);

// GameObjectTypeClass name, read by Garrison and Lock_Build_Pad_Contents.
struct ObjectTypeFields {
    std::uint8_t Padding00[0xf8];
    game_stl::String Name;
};
static_assert(offsetof(ObjectTypeFields, Name) == 0xf8);

// Byte behavior indices in GameObjectClass, as tested in the assigned routines.
struct ObjectBehaviorFields {
    std::uint8_t Padding00[0x335];
    std::uint8_t Planet;
    std::uint8_t Padding336[0x381 - 0x336];
    std::uint8_t GarrisonStructure;
    std::uint8_t GarrisonVehicle;
    std::uint8_t GarrisonUnit;
    std::uint8_t Padding384[4];
    std::uint8_t GarrisonHoverTransport;
};
static_assert(offsetof(ObjectBehaviorFields, Planet) == 0x335);
static_assert(offsetof(ObjectBehaviorFields, GarrisonStructure) == 0x381);
static_assert(offsetof(ObjectBehaviorFields, GarrisonVehicle) == 0x382);
static_assert(offsetof(ObjectBehaviorFields, GarrisonUnit) == 0x383);
static_assert(offsetof(ObjectBehaviorFields, GarrisonHoverTransport) == 0x388);

// TacticalBuildObjectsDataPackClass, 0x14057ccd9..0x14057cd15.
struct BuildPadFields {
    std::uint8_t Padding00[8];
    void* Contents;
    void* PendingContents;
    std::uint8_t Padding18[0x14];
    std::uint8_t Locked;
};
static_assert(offsetof(BuildPadFields, Contents) == 8);
static_assert(offsetof(BuildPadFields, PendingContents) == 0x10);
static_assert(offsetof(BuildPadFields, Locked) == 0x2c);

// Object's mode holder -> GameModeClass (+0x20), 0x1405796b9..0x1405796c7.
struct ModeHolderFields {
    std::uint8_t Padding00[0x20];
    game::GameModeClass* Mode;
};
static_assert(offsetof(ModeHolderFields, Mode) == 0x20);
struct CacheNodeFields {
    std::uint8_t Padding00[0x20];
    GameObjectWrapper* Wrapper;
};
static_assert(offsetof(CacheNodeFields, Wrapper) == 0x20);

// WeightedTypeListClass: vector at +0x28, entries built at 0x14068e223..0x14068e336.
struct OwnedTypeName {
    void* Name;
    void* Type;
};
static_assert(offsetof(OwnedTypeName, Name) == 0);
static_assert(offsetof(OwnedTypeName, Type) == 8);
struct WeightedEntry {
    double Weight;
    std::uint64_t Categories;
    OwnedTypeName NamedType;
    std::uint64_t Properties;
};
static_assert(offsetof(WeightedEntry, Weight) == 0);
static_assert(offsetof(WeightedEntry, Categories) == 8);
static_assert(offsetof(WeightedEntry, NamedType) == 0x10);
static_assert(offsetof(WeightedEntry, Properties) == 0x20);
static_assert(sizeof(WeightedEntry) == 0x28);
struct WeightedListFields {
    std::uint8_t Padding00[0x28];
    game_stl::Vector<WeightedEntry> Entries;
};
static_assert(offsetof(WeightedListFields, Entries) == 0x28);

// Embedded objective manager in GameModeClass, 0x14069e024.
struct ObjectiveModeFields {
    std::uint8_t Padding00[0xa0];
    std::uint8_t Objectives[1];
};
static_assert(offsetof(ObjectiveModeFields, Objectives) == 0xa0);

const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
bool Is(LuaVar* var, std::uintptr_t type) { return var && Is_Kind_Of(var, type); }
LuaVar* Retain_As(LuaVar* var, std::uintptr_t type) {
    if (!Is(var, type)) return nullptr;
    Add_Ref(var);
    return var;
}
// Casts through a temporary SmartPtr: AddRef precedes the type query.
LuaVar* Temporary_Cast(LuaVar* var, std::uintptr_t type) {
    if (!var) return nullptr;
    Add_Ref(var);
    LuaVar* result = Retain_As(var, type);
    Release(var);
    return result;
}
const char* Type_Name(void* type) { return static_cast<ObjectTypeFields*>(type)->Name.c_str(); }
ObjectBehaviorFields* Behaviors(GameObjectClass* object) { return reinterpret_cast<ObjectBehaviorFields*>(object); }
LuaNumber* Random_Number(std::uint32_t* state, std::int32_t low, std::int32_t high) {
    auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (!number) return nullptr;
    const auto value = foundation::random_integer(state, low, high);
    number->RefCount = 0;
    engine::lua::Initialize_Number_Header(number);
    number->Value = static_cast<double>(static_cast<float>(value));
    return number;
}
}

LuaTable* LuaScriptWrapper_Call_Function(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* wrapper = reinterpret_cast<ScriptWrapperFields*>(self);
    if (!wrapper->Script) return nullptr;
    const auto count = Param_Count(params);
    if (count < 1) {
        leaf::Script_Error_VR(script, "LuaScriptWrapper::Call_Function -- invalid number of parameters.  Expected at least 1, got %d.", count);
        return nullptr;
    }
    auto* name = static_cast<LuaString*>(Retain_As(Param(params, 0), luascript::type_info::kLuaString));
    if (!name) {
        leaf::Script_Error_VR(script, "LuaScriptWrapper::Call_Function -- invalid type for parameter 1.  Expected string.");
        return nullptr;
    }
    return engine::lua::With_Reference(name,[&]() -> LuaTable* {
    LuaTable* arguments = nullptr;
    if (Param_Count(params) > 1) {
        LuaVar** first = params->Value.First;
        LuaVar** last = params->Value.Last;
        for (LuaVar** source = first + 1; source != last; ++source) {
            LuaVar** destination = source - 1;
            if (*destination != *source) {
                if (*destination) Release(*destination);
                *destination = *source;
                if (*source) Add_Ref(*source);
            }
        }
        last = params->Value.Last;
        if (last[-1]) Release(last[-1]);
        --params->Value.Last;
        arguments = params;
    }
    LuaVar* function=nullptr;auto* target=*reinterpret_cast<lua50::lua_State**>(reinterpret_cast<char*>(wrapper->Script)+0x58);
    engine::lua::With_Target_Recovery(target,[&]{function=static_cast<LuaVar*>(Forward_Object58_Flag_Entry(wrapper->Script,const_cast<char*>(name->Value.c_str()),0));});
    LuaTable* result = nullptr;
    if (Is(function, luascript::type_info::kLuaFunctionVoid)) {
        Add_Ref(function);
        engine::lua::With_Reference(function,[&]{
        LuaVar* returned=nullptr;
        leaf::Invoke_Script_Callback_YQ(wrapper->Script, reinterpret_cast<void**>(&returned), function, arguments, true);
        if (returned) {
            engine::lua::With_Reference(returned,[&]{result=Return_Variable(self,returned);});
        }
        });
    }else if(function && !function->RefCount)function->Destroy();
    return result;
    });
}
REIMPL_REPLACE(0x140258040, leaf::LuaScriptWrapper_Call_Function);

LuaTable* LuaGameRandom_Free_Random(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        Script_Message(script, Text(0x1408988f0));
        return Function_Call(self, script, params);
    }
    if (Param_Count(params) == 0) {
        LuaNumber* number = Random_Number(engine::simulation::Random_State_Field<std::uint32_t>(), 0, 0xffff);
        if (!number) return nullptr;
        LuaTable* result = Alloc_Lua_Table();
        Push(result, number);
        return result;
    }
    auto* first = static_cast<LuaNumber*>(Temporary_Cast(Param(params, 0), luascript::type_info::kLuaNumber));
    LuaTable* result;
    if (!first) {
        Script_Error(script, Text(0x140898980));
        result = Return_Variable(self, Random_Number(&foundation::Free_Random_State(), 0, 0xffff));
    } else {
        const std::int32_t low = _mm_cvttsd_si32(_mm_set_sd(first->Value));
        if (Param_Count(params) == 1) {
            result = Return_Variable(self, Random_Number(&foundation::Free_Random_State(), 0, low));
        } else {
            auto* second = static_cast<LuaNumber*>(Temporary_Cast(Param(params, 1), luascript::type_info::kLuaNumber));
            if (!second) {
                Script_Error(script, Text(0x1408989d0));
                result = Return_Variable(self, Random_Number(&foundation::Free_Random_State(), 0, low));
            } else {
                const std::int32_t high = _mm_cvttsd_si32(_mm_set_sd(second->Value));
                result = Return_Variable(self, Random_Number(&foundation::Free_Random_State(), low, high));
                Release(second);
            }
        }
        Release(first);
    }
    return result;
}
REIMPL_REPLACE(0x140540770, leaf::LuaGameRandom_Free_Random);

LuaTable* GameObjectWrapper_Garrison(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    if (Behaviors(self->Object)->GarrisonUnit == 0xff) {
        void* type = static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
        Script_Message(script, Text(0x1408a16b0), Type_Name(type));
        return nullptr;
    }
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x1408a1720), count);
        return nullptr;
    }
    auto* object = static_cast<GameObjectWrapper*>(Retain_As(Param(params, 0), luascript::type_info::kGameObjectWrapper));
    auto* target = static_cast<AITargetLocationWrapper*>(Retain_As(Param(params, 0), luascript::type_info::kAITargetLocationWrapper));
    GameObjectClass* destination = nullptr;
    if (object) destination = object->Object;
    else if (target && target->Target) destination = target->Target->Get_Target_Object();
    else Script_Error(script, Text(0x1408a1780));
    if (!destination) Script_Error(script, Text(0x1408a17e8));
    else if (!Relate_Flag_Owner_Pair_Entry(destination, static_cast<std::uint32_t>(self->Object->OwnerIndex), 0)) {
        Script_Error(script, Text(0x1408a1820));
    } else {
        auto* behavior = Behaviors(destination);
        if (behavior->GarrisonVehicle == 0xff && behavior->GarrisonStructure == 0xff && behavior->GarrisonHoverTransport == 0xff) {
            Script_Error(script, Text(0x1408a1860), Type_Name(destination->Type));
        } else if (!Masks_Overlap_Or_Unset_Entry(destination, self->Object)) {
            const char* destination_name = Type_Name(destination->Type);
            void* type = static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
            Script_Message(script, Text(0x1408a1910), Type_Name(type), destination_name);
        } else {
            MoveToGarrisonEventClass event;
            event.PlayerID = self->Object->OwnerIndex;
            leaf::Select_Approach_Point_PI(&event, destination, self->Object, std::int32_t{0});
            event.Execute();
        }
    }
    if (target) Release(target);
    if (object) Release(object);
    return nullptr;
}
REIMPL_REPLACE(0x140576f80, leaf::GameObjectWrapper_Garrison);

LuaTable* GameObjectWrapper_Get_Planet_Location(GameObjectWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (!self->Object) return nullptr;
    auto* mode = static_cast<ModeHolderFields*>(self->Object->Mode)->Mode;
    if (mode->Get_Sub_Mode_Type() != game::SubGameModeType::Galactic) {
        Script_Error(script, Text(0x1408a0f30));
        return nullptr;
    }
    GameObjectClass* object = self->Object;
    while (object && Behaviors(object)->Planet == 0xff) object = object->Unknown2B0;
    if (!object) return nullptr;
    auto* wrapper=static_cast<GameObjectWrapper*>(engine::lua::Wrap_Game_Object(object,script,1));
    return Return_Variable(self, wrapper);
}
REIMPL_REPLACE(0x1405796a0, leaf::GameObjectWrapper_Get_Planet_Location);

LuaTable* GameObjectWrapper_Lock_Build_Pad_Contents(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    const auto count = Param_Count(params);
    if (count != 1) {
        Script_Error(script, Text(0x14089f830), count);
        return nullptr;
    }
    auto* value = static_cast<LuaBool*>(Retain_As(Param(params, 0), luascript::type_info::kLuaBool));
    if (!value) {
        Script_Error(script, Text(0x14089f8a0));
        return nullptr;
    }
    auto* pad = reinterpret_cast<BuildPadFields*>(self->Object->TacticalBuildObjectsData);
    if (!pad) Script_Error(script, Text(0x14089f900), Type_Name(self->Object->Type));
    else if (!pad->Contents && !pad->PendingContents) Script_Message(script, Text(0x14089f950));
    else pad->Locked = *reinterpret_cast<std::uint8_t*>(&value->Value);
    Release(value);
    return nullptr;
}
REIMPL_REPLACE(0x14057cbe0, leaf::GameObjectWrapper_Lock_Build_Pad_Contents);

LuaTable* GameObjectWrapper_Set_Prefer_Ground_Over_Space(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!params || Param_Count(params) == 0) {
        Script_Error(script, Text(0x14089b350));
        return nullptr;
    }
    auto* value = static_cast<LuaBool*>(Retain_As(Param(params, 0), luascript::type_info::kLuaBool));
    void* ai = self->Object ? static_cast<IRootClass*>(self->Object)->Get_Interface(0x12) : nullptr;
    if (!ai) Script_Error(script, Text(0x14089b3b0));
    else {
        // Deliberately preserves the original null dereference for a non-boolean argument.
        const auto byte = *reinterpret_cast<volatile std::uint8_t*>(&value->Value);
        statics::Set_Nested_Byte<0x108, 0x39>(static_cast<std::uint8_t*>(ai), byte);
    }
    if (value) Release(value);
    return nullptr;
}
REIMPL_REPLACE(0x14057d460, leaf::GameObjectWrapper_Set_Prefer_Ground_Over_Space);

LuaTable* WeightedTypeListClass_Parse(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) < 2) {
        leaf::Script_Error_VR(script, "WeightedTypeListClass -- Not enough parameters");
        return nullptr;
    }
    auto* types = static_cast<LuaTable*>(Temporary_Cast(Param(params, 0), luascript::type_info::kLuaTable));
    return engine::lua::With_Reference(types,[&]() -> LuaTable* {
    auto* weights = static_cast<LuaTable*>(Temporary_Cast(Param(params, 1), luascript::type_info::kLuaTable));
    return engine::lua::With_Reference(weights,[&]() -> LuaTable* {
    if (!types || !weights) leaf::Script_Error_VR(script, "WeightedTypeListClass -- Invalid parameters");
    else {
        auto* list = reinterpret_cast<WeightedListFields*>(self);
        leaf::Resize_Owned40_Vector_TC(&list->Entries, std::uint64_t{0});
        const auto count = Param_Count(types);
        if (list->Entries.capacity() < count) {
            if (count > 0x666666666666666ULL) leaf::Throw_Container_Length_RX();
            leaf::Reallocate_Weighted_Entries_QR(&list->Entries, count);
        }
        for (std::int32_t index = 0; index < static_cast<std::int32_t>(Param_Count(types)); ++index) {
            if (index >= static_cast<std::int32_t>(Param_Count(weights))) {
                leaf::Script_Error_VR(script, "WeightedTypeListClass -- Types and Weights are mismatched!");
                break;
            }
            auto* type = static_cast<LuaString*>(Temporary_Cast(Param(types, index), luascript::type_info::kLuaString));
            engine::lua::With_Reference(type,[&]{
            auto* weight = static_cast<LuaNumber*>(Temporary_Cast(Param(weights, index), luascript::type_info::kLuaNumber));
            engine::lua::With_Reference(weight,[&]{
            if (!weight) leaf::Script_Error_VR(script, "WeightedTypeListClass -- Invalid Entry: %d, for Weight list.!", index);
            else {
                // As in the original, a missing type is dereferenced when the weight is valid.
                game_stl::String name;
                game_stl::Construct_Empty(&name);
                engine::lua::With_Cleanup(&name,engine::lua::Tidy_String,[&]{
                leaf::Assign_String_TA(&name, type->Value.c_str(), std::uint64_t{std::strlen(type->Value.c_str())});
                const double value = weight->Value;
                WeightedEntry entry;
                entry.Weight = 0.0;
                entry.Categories = 0;
                Clear_Pair16_Base(&entry.NamedType);
                entry.Properties = 0;
                if (list->Entries.Last == list->Entries.End) {
                    static_cast<WeightedEntry*>(leaf::Insert_Owned_Record40_SZ(&list->Entries, list->Entries.Last, &entry));
                } else {
                    WeightedEntry* destination = list->Entries.Last;
                    destination->Weight = entry.Weight;
                    destination->Categories = entry.Categories;
                    static_cast<void*>(leaf::Copy_Registered_String_QE(&destination->NamedType, &entry.NamedType));
                    destination->Properties = entry.Properties;
                    ++list->Entries.Last;
                }
                Release_Owned_Pointer_Base(&entry.NamedType.Name);
                WeightedEntry* added = list->Entries.Last - 1;
                if (!game::Game_Object_Category_Types()->String_To_Enum(&name, &added->Categories) &&
                    !game::Game_Object_Property_Types()->String_To_Enum(&name, &added->Properties)) {
                    Assign_Registered_Owned_Cstr_CC(&added->NamedType, reinterpret_cast<const std::string*>(&name));
                }
                added->Weight = value;
                if (list->Entries.Last[-1].NamedType.Name) {
                    Resolve_Name_Unless_None(&list->Entries.Last[-1].NamedType);
                    if (!list->Entries.Last[-1].NamedType.Type) leaf::Script_Error_VR(script, "WeightedTypeListClass -- Unable to find type or category: %s!", type->Value.c_str());
                }
                });
            }
            });
            });
        }
    }
    return nullptr;
    });
    });
}
REIMPL_REPLACE(0x14068df70, leaf::WeightedTypeListClass_Parse);

LuaTable* LuaAddObjectiveClass_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) != 2) {
        // This original error leaves r8 holding params rather than a count.
        Script_Error(script, Text(0x1408b8f60), params);
        return nullptr;
    }
    auto* name = static_cast<LuaString*>(Retain_As(Param(params, 0), luascript::type_info::kLuaString));
    if (!name) {
        Script_Error(script, Text(0x1408b8fb0));
        return nullptr;
    }
    auto* flag = static_cast<LuaBool*>(Retain_As(Param(params, 1), luascript::type_info::kLuaBool));
    if (!flag) Script_Error(script, Text(0x1408b9000));
    else if (!game::Active_Game_Mode()) Script_Error(script, Text(0x1408b9048));
    else {
        auto* mode = reinterpret_cast<ObjectiveModeFields*>(game::Active_Game_Mode());
        leaf::Add_Objective_ZR(mode->Objectives, &name->Value, nullptr,
                           *reinterpret_cast<std::uint8_t*>(&flag->Value), std::int32_t{-1});
    }
    if (flag) Release(flag);
    Release(name);
    return nullptr;
}
REIMPL_REPLACE(0x14069df00, leaf::LuaAddObjectiveClass_Function_Call);
}
