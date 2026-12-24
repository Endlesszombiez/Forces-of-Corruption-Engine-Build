#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/math_runtime.hpp"
// GameObjectWrapper script methods, group lua_aa (see ASSIGNMENT.txt and
// REPORT.txt for the addresses that are not recovered and why).
#include "game/lua/lua_aa/leaf_api_lua_aa.hpp"

#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"

namespace leaf_f {
// 0x14028aa50 (recovered in leaf_f_objects.cpp, not declared in a header).
void* Find_Successor_Value_Call(PointerArrayOwner* self, void* key, std::uint32_t argument);
}  // namespace leaf_f

namespace leaf {
namespace {

// Virtual slot 2 of GameObjectClass (vtable 0x1408661b8 names 0x140395ac0,
// not identified yet). The original calls it through the object's own vtable
// with edx = kind; the same dispatch is reproduced here.
void* Call_Object_Slot2(GameObjectClass* object, std::int32_t kind) {
    void* const* vtable = *reinterpret_cast<void* const* const*>(object);
    auto* slot = reinterpret_cast<void* (*)(GameObjectClass*, std::int32_t)>(vtable[2]);
    return slot(object, kind);
}

// Byte at +0x348 of a GameObjectClass (low byte of Unknown330[12]).
std::uint8_t Byte_348(const GameObjectClass* object) {
    return static_cast<std::uint8_t>(object->Unknown330[12]);
}

// The 0x18-byte {vtable, RefCount, bool} local-highlight argument the
// original builds on the stack: a zero qword and the float value at +8.
struct HighlightArguments {
    std::uint64_t Zero;     // +0x00 (local_28 = 0)
    float Value;            // +0x08 (local_20)
};
static_assert(sizeof(HighlightArguments) == 0x10);
static_assert(offsetof(HighlightArguments, Value) == 0x08);

// Shared body of GameObjectWrapper::Highlight and Highlight_Small. They differ
// only in the error strings and the r8 argument of 0x140398860 (0 or 1).
luascript::LuaTable* Highlight_Common(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script,
                                      luascript::LuaTable* params, std::uintptr_t count_message,
                                      std::uintptr_t first_message, std::uintptr_t second_message,
                                      std::int32_t highlight_mode) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count - 1 >= 2) {
        luascript::Script_Error(script, reimpl::at<const char>(count_message));
        return nullptr;
    }
    luascript::LuaVar* flag = luascript::Param(params, 0);
    if (flag == nullptr || !luascript::Is_Kind_Of(flag, luascript::type_info::kLuaBool)) {
        luascript::Script_Error(script, reimpl::at<const char>(first_message));
        return nullptr;
    }
    luascript::Add_Ref(flag);
    float value = 0.0f;
    if (count == 2) {
        luascript::LuaVar* amount = luascript::Param(params, 1);
        if (amount == nullptr || !luascript::Is_Kind_Of(amount, luascript::type_info::kLuaNumber)) {
            luascript::Script_Error(script, reimpl::at<const char>(second_message));
            luascript::Release(flag);
            return nullptr;
        }
        luascript::Add_Ref(amount);
        value = static_cast<float>(static_cast<luascript::LuaNumber*>(amount)->Value);
        luascript::Release(amount);
    }
    if (!static_cast<luascript::LuaBool*>(flag)->Value) {
        gameobject::Release_Light_Effect_Object(object);
    } else {
        HighlightArguments args{0, value};
        leaf::Create_Object_Highlight_AAE(object, reinterpret_cast<const float*>(&args), static_cast<std::uint8_t>(highlight_mode));
    }
    luascript::Release(flag);
    return nullptr;
}

}  // namespace

// 0x1405750a0 GameObjectWrapper::Contains_Object_Type(type): true when the
// object's type matches the GameObjectTypeWrapper argument (0x14038fdc0).
luascript::LuaTable* GameObjectWrapper_Contains_Object_Type(luascript::GameObjectWrapper* self,
                                                            luascript::LuaScriptClass* script,
                                                            luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089d970), count);
        return nullptr;
    }
    luascript::LuaVar* var = luascript::Param(params, 0);
    if (var == nullptr || !luascript::Is_Kind_Of(var, luascript::type_info::kGameObjectTypeWrapper)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089d9d0));
        return nullptr;
    }
    luascript::Add_Ref(var);
    // The original allocates the bool (0x18 bytes) before reading the type
    // and calling 0x14038fdc0; the result is stored only if the allocation worked.
    auto* contained = static_cast<luascript::LuaBool*>(game_stl::Game_New(sizeof(luascript::LuaBool)));
    if (contained != nullptr) {
        auto* type = static_cast<luascript::GameObjectTypeWrapper*>(var)->Type;
        const bool result = static_cast<bool>(leaf::Hierarchy_Contains_Type_VM(self->Object, type));
        contained->RefCount = 0;
        engine::lua::Initialize_Bool_Header(contained);
        contained->Value = result;
    }
    luascript::LuaTable* table = luascript::Return_Variable(self, contained);
    luascript::Release(var);
    return table;
}

// 0x1405752a0 GameObjectWrapper::Despawn(): removes the object (and, for a
// squadron or interface list, every member) from the despawn queues.
luascript::LuaTable* GameObjectWrapper_Despawn(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script,
                                               luascript::LuaTable*) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) {
        luascript::Script_Message(script, "GameObjectWrapper::Despawn -- this object is dead!");
        return nullptr;
    }
    if (Byte_348(object) == 0xff) {
        leaf::Connect_Object_And_Children_KS(statics::Quit_Handler_Singleton(), object);
        if (object->Unknown54 != 0x3fffff) {
            void* found = leaf_f::Find_Successor_Value_Call(engine::modes::Manager_Field<leaf_f::PointerArrayOwner,0x0>(),
                                                            *engine::modes::Manager_Field<void*,0x38>(),
                                                            static_cast<std::uint32_t>(object->Unknown54));
            if (found != nullptr) {
                leaf::Connect_Object_And_Children_KS(statics::Quit_Handler_Singleton(), found);
            }
        }
        leaf::Destroy_Object_ZI(object, true);
        return nullptr;
    }
    void* list = Call_Object_Slot2(object, 0x16);
    if (list == nullptr) return nullptr;
    for (std::int32_t index = collision::Interface_Member_Count(list) - 1; index >= 0; --index) {
        auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(list, index));
        if (member == nullptr) continue;
        leaf::Connect_Object_And_Children_KS(statics::Quit_Handler_Singleton(), member);
        if (member->Unknown54 != 0x3fffff) {
            void* found = leaf_f::Find_Successor_Value_Call(engine::modes::Manager_Field<leaf_f::PointerArrayOwner,0x0>(),
                                                            *engine::modes::Manager_Field<void*,0x38>(),
                                                            static_cast<std::uint32_t>(member->Unknown54));
            if (found != nullptr) {
                leaf::Connect_Object_And_Children_KS(statics::Quit_Handler_Singleton(), found);
            }
        }
        leaf::Destroy_Object_ZI(member, true);
    }
    return nullptr;
}

// 0x140575a20 GameObjectWrapper::Enable_Behavior(index, enabled).
luascript::LuaTable* GameObjectWrapper_Enable_Behavior(luascript::GameObjectWrapper* self,
                                                       luascript::LuaScriptClass* script,
                                                       luascript::LuaTable* params) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 2) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a1280), count);
        return nullptr;
    }
    luascript::LuaVar* index_var = luascript::Param(params, 0);
    if (index_var == nullptr || !luascript::Is_Kind_Of(index_var, luascript::type_info::kLuaNumber)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a12e0));
        return nullptr;
    }
    luascript::Add_Ref(index_var);
    const double index_value = static_cast<luascript::LuaNumber*>(index_var)->Value;
    // Unsigned compare of the truncated value: anything above 0x69 is invalid.
    if (static_cast<std::uint32_t>(static_cast<std::int32_t>(index_value)) > 0x69) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a1338));
        luascript::Release(index_var);
        return nullptr;
    }
    luascript::LuaVar* state = luascript::Param(params, 1);
    if (state == nullptr || !luascript::Is_Kind_Of(state, luascript::type_info::kLuaBool)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a1370));
        luascript::Release(index_var);
        return nullptr;
    }
    luascript::Add_Ref(state);
    leaf::Set_Behavior_Enabled_OY(object, static_cast<std::int32_t>(index_value),
                       static_cast<std::uint8_t>(static_cast<luascript::LuaBool*>(state)->Value));
    luascript::Release(state);
    luascript::Release(index_var);
    return nullptr;
}

// 0x1405784f0 GameObjectWrapper::Get_Distance(position): distance from the
// object to the position argument, returned as a number.
luascript::LuaTable* GameObjectWrapper_Get_Distance(luascript::GameObjectWrapper* self,
                                                    luascript::LuaScriptClass* script,
                                                    luascript::LuaTable* params) {
    if (self->Object == nullptr) {
        leaf::Script_Error_VR(script, "GameObjectWrapper::Get_Distance -- this object is already dead.");
        return nullptr;
    }
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        leaf::Script_Error_VR(script, "GameObjectWrapper::Get_Distance -- invalid number of parameters.  Expceted 1, got %d.", count);
        return nullptr;
    }
    // A returning diagnostic in the original falls through with unwritten
    // coordinates. Do not fabricate a successful distance on that path.
    float position[3];
    if (!static_cast<bool>(leaf::Resolve_Wrapper_Position_PU(luascript::Param(params, 0), position, nullptr))) {
        leaf::Script_Error_VR(script, "GameObjectWrapper::Get_Distance -- could not extract a position from parameter 1.");
        return nullptr;
    }
    GameObjectClass* object = self->Object;
    const float dx = object->PositionX - position[0];
    const float dy = object->PositionY - position[1];
    const float dz = object->PositionZ - position[2];
    const float distance = foundation::Square_Root(dx * dx + dy * dy + dz * dz);
    return luascript::Return_Variable(self, luascript::New_Number(static_cast<double>(distance)));
}

// 0x14057a6f0 GameObjectWrapper::Highlight(on [, amount]).
luascript::LuaTable* GameObjectWrapper_Highlight(luascript::GameObjectWrapper* self,
                                                 luascript::LuaScriptClass* script, luascript::LuaTable* params) {
    return Highlight_Common(self, script, params, 0x1408a08e0, 0x1408a0930, 0x1408a0990, 0);
}

// 0x14057a860 GameObjectWrapper::Highlight_Small(on [, amount]).
luascript::LuaTable* GameObjectWrapper_Highlight_Small(luascript::GameObjectWrapper* self,
                                                       luascript::LuaScriptClass* script,
                                                       luascript::LuaTable* params) {
    return Highlight_Common(self, script, params, 0x1408a09e0, 0x1408a0a40, 0x1408a0aa0, 1);
}

// 0x14057eab0 GameObjectWrapper::Play_SFX_Event(name [, volume]).
luascript::LuaTable* GameObjectWrapper_Play_SFX_Event(luascript::GameObjectWrapper* self,
                                                      luascript::LuaScriptClass* script,
                                                      luascript::LuaTable* params) {
    GameObjectClass* object = self->Object;
    if (object == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count - 1 >= 2) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a0110), count);
        return nullptr;
    }
    luascript::LuaVar* name = luascript::Param(params, 0);
    if (name == nullptr || !luascript::Is_Kind_Of(name, luascript::type_info::kLuaString)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a0170));
        return nullptr;
    }
    luascript::Add_Ref(name);
    float volume = 0.0f;
    if (count == 2) {
        luascript::LuaVar* amount = luascript::Param(params, 1);
        if (amount == nullptr || !luascript::Is_Kind_Of(amount, luascript::type_info::kLuaNumber)) {
            luascript::Script_Error(script, reimpl::at<const char>(0x1408a01d0));
            luascript::Release(name);
            return nullptr;
        }
        luascript::Add_Ref(amount);
        volume = static_cast<float>(static_cast<luascript::LuaNumber*>(amount)->Value);
        luascript::Release(amount);
    }
    auto* text = static_cast<luascript::LuaString*>(name);
    const std::int32_t result = static_cast<std::int32_t>(leaf::Start_Named_Object_Sfx_XS(audio::Primary_Sound_Manager_Field<void,0x0>(),
                                                           &text->Value, self->Object, volume, false));
    if (result == -1) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a0230), text->Value.c_str());
    }
    luascript::Release(name);
    return nullptr;
}

// 0x14057f050 GameObjectWrapper::Prevent_Opportunity_Fire(bool): sets bit 0x10
// of the flags at +0x3a1 on this object and on its interface members.
luascript::LuaTable* GameObjectWrapper_Prevent_Opportunity_Fire(luascript::GameObjectWrapper* self,
                                                                luascript::LuaScriptClass* script,
                                                                luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089ff80), count);
        return nullptr;
    }
    luascript::LuaVar* flag = luascript::Param(params, 0);
    if (flag == nullptr || !luascript::Is_Kind_Of(flag, luascript::type_info::kLuaBool)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x14089fff0));
        return nullptr;
    }
    luascript::Add_Ref(flag);
    const std::uint8_t value = static_cast<std::uint8_t>(static_cast<luascript::LuaBool*>(flag)->Value);
    bool write_own = true;
    if (Byte_348(self->Object) != 0xff) {
        void* list = Call_Object_Slot2(self->Object, 0x16);
        write_own = list != nullptr;
        if (list != nullptr) {
            std::int32_t index = 0;
            std::int32_t limit = collision::Interface_Member_Count(list);
            if (0 < limit) {
                do {
                    auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(list, index));
                    if (member != nullptr) {
                        const std::uint8_t flags = member->Flags3A1;
                        member->Flags3A1 = flags ^ ((static_cast<std::uint8_t>(value << 4) ^ flags) & 0x10);
                    }
                    ++index;
                    limit = collision::Interface_Member_Count(list);
                } while (index < limit);
            }
        }
    }
    if (write_own) {
        GameObjectClass* object = self->Object;
        const std::uint8_t flags = object->Flags3A1;
        object->Flags3A1 = flags ^ ((static_cast<std::uint8_t>(value << 4) ^ flags) & 0x10);
    }
    luascript::Release(flag);
    return nullptr;
}

// 0x140580010 GameObjectWrapper::Set_Cannot_Be_Killed(bool): sets bit 0x80 of
// the flags at +0x3a1 on this object and on its interface members.
luascript::LuaTable* GameObjectWrapper_Set_Cannot_Be_Killed(luascript::GameObjectWrapper* self,
                                                            luascript::LuaScriptClass* script,
                                                            luascript::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const std::uint64_t count = luascript::Param_Count(params);
    if (count != 1) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a0050), count);
        return nullptr;
    }
    luascript::LuaVar* flag = luascript::Param(params, 0);
    if (flag == nullptr || !luascript::Is_Kind_Of(flag, luascript::type_info::kLuaBool)) {
        luascript::Script_Error(script, reimpl::at<const char>(0x1408a00b0));
        return nullptr;
    }
    luascript::Add_Ref(flag);
    const bool value = static_cast<luascript::LuaBool*>(flag)->Value;
    const std::uint8_t top_bit = value ? 0x80 : 0x00;
    bool write_own = true;
    if (Byte_348(self->Object) != 0xff) {
        void* list = Call_Object_Slot2(self->Object, 0x16);
        write_own = list != nullptr;
        if (list != nullptr) {
            std::int32_t index = 0;
            std::int32_t limit = collision::Interface_Member_Count(list);
            if (0 < limit) {
                do {
                    auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(list, index));
                    if (member != nullptr) {
                        member->Flags3A1 = static_cast<std::uint8_t>(top_bit | (member->Flags3A1 & 0x7f));
                    }
                    ++index;
                    limit = collision::Interface_Member_Count(list);
                } while (index < limit);
            }
        }
    }
    if (write_own) {
        GameObjectClass* object = self->Object;
        object->Flags3A1 = static_cast<std::uint8_t>(top_bit | (object->Flags3A1 & 0x7f));
    }
    luascript::Release(flag);
    return nullptr;
}

}  // namespace leaf

REIMPL_REPLACE(0x1405750a0, leaf::GameObjectWrapper_Contains_Object_Type);
REIMPL_REPLACE(0x1405752a0, leaf::GameObjectWrapper_Despawn);
REIMPL_REPLACE(0x140575a20, leaf::GameObjectWrapper_Enable_Behavior);
REIMPL_REPLACE(0x1405784f0, leaf::GameObjectWrapper_Get_Distance);
REIMPL_REPLACE(0x14057a6f0, leaf::GameObjectWrapper_Highlight);
REIMPL_REPLACE(0x14057a860, leaf::GameObjectWrapper_Highlight_Small);
REIMPL_REPLACE(0x14057eab0, leaf::GameObjectWrapper_Play_SFX_Event);
REIMPL_REPLACE(0x14057f050, leaf::GameObjectWrapper_Prevent_Opportunity_Fire);
REIMPL_REPLACE(0x140580010, leaf::GameObjectWrapper_Set_Cannot_Be_Killed);
