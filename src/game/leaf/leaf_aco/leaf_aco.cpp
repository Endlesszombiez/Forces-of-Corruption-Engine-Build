#include "game/foundation/last_formation_order.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aco/leaf_api_aco.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_y/leaf_api_lua_y.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/singletons.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_abi/leaf_api_abi.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"

#include <cstddef>
#include <cstdint>

namespace {
using U8 = std::uint8_t;
using U32 = std::uint32_t;
using I32 = std::int32_t;
using U64 = std::uint64_t;
using LuaVar = luascript::LuaVar;
using LuaTable = luascript::LuaTable;

template <typename Fn> Fn Slot_ACO(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}

// Particle-system owner and holder bounds, read by 14013c20a..14013c23e.
struct Particle_Holder_ACO {
    U8 Pad[0xd0];
    void** First;
    void** Last;
};
static_assert(offsetof(Particle_Holder_ACO, First) == 0xd0);
static_assert(offsetof(Particle_Holder_ACO, Last) == 0xd8);
struct Particle_Owner_ACO { U8 Pad[0xd0]; Particle_Holder_ACO* Children; };
static_assert(offsetof(Particle_Owner_ACO, Children) == 0xd0);

// TaskForceClass secondary signal-listener subobject at +0x28 (RTTI
// 1408a8ed0). Offsets here are relative to that subobject, as in 1405fe5d0.
struct Task_Context_ACO { U8 Pad[0x88]; void* Name; };
static_assert(offsetof(Task_Context_ACO, Name) == 0x88);
struct Task_Force_ACO {
    U8 Pad00[0x38];
    game_stl::Vector<void*> Types;
    game_stl::Vector<void*> Objects;
    U8 Pad68[0x60];
    Task_Context_ACO* Context;
    U8 PadD0[0x10];
    game_stl::Vector<I32> Ability_Ids;
    luascript::GameObjectWrapper* Tracked;
};
static_assert(offsetof(Task_Force_ACO, Types) == 0x38);
static_assert(offsetof(Task_Force_ACO, Objects) == 0x50);
static_assert(offsetof(Task_Force_ACO, Context) == 0xc8);
static_assert(offsetof(Task_Force_ACO, Ability_Ids) == 0xe0);
static_assert(offsetof(Task_Force_ACO, Tracked) == 0xf8);
struct Task_Type_ACO {
    U8 Pad00[0x13]; U8 Flag13; U8 Flag14;
    U8 Pad15[9]; U8 Flag1E;
};
static_assert(offsetof(Task_Type_ACO, Flag13) == 0x13);
static_assert(offsetof(Task_Type_ACO, Flag14) == 0x14);
static_assert(offsetof(Task_Type_ACO, Flag1E) == 0x1e);

// GameObjectClass fields used by task-force signal handlers.
struct Object_Type_Ability_ACO { U8 Pad[0x70]; void* Ability; };
static_assert(offsetof(Object_Type_Ability_ACO, Ability) == 0x70);
struct Object_ACO {
    U8 Pad00[0xa8]; void* Behaviors;
    U8 PadB0[0x10]; Object_Type_Ability_ACO* Type;
    U8 PadC8[0x1e8]; Object_ACO* Parent;
    U8 Pad2B8[0x7e]; U8 Marker336;
    U8 Pad337[0x69]; U8 Flags3A0;
};
static_assert(offsetof(Object_ACO, Behaviors) == 0xa8);
static_assert(offsetof(Object_ACO, Type) == 0xc0);
static_assert(offsetof(Object_ACO, Parent) == 0x2b0);
static_assert(offsetof(Object_ACO, Marker336) == 0x336);
static_assert(offsetof(Object_ACO, Flags3A0) == 0x3a0);
struct Behavior_Set_ACO { U8 Pad[0x1f0]; void* State; };
static_assert(offsetof(Behavior_Set_ACO, State) == 0x1f0);
struct State_Flags_ACO { U8 Pad[0x48]; U32 Flags; };
static_assert(offsetof(State_Flags_ACO, Flags) == 0x48);

// Signal data has a type-chain query in slot 0, not LuaVar::Get_Type_Info.
struct Signal_Data_ACO {
    void* Vtable;
    union { Object_ACO* Object; U32 String_Id; };
    union { U8 Flag; void* Ability; };
};
static_assert(offsetof(Signal_Data_ACO, Object) == 8);
static_assert(offsetof(Signal_Data_ACO, String_Id) == 8);
static_assert(offsetof(Signal_Data_ACO, Flag) == 0x10);
static_assert(offsetof(Signal_Data_ACO, Ability) == 0x10);
struct Ability_Id_ACO { U8 Pad[0x48]; I32 Id; };
static_assert(offsetof(Ability_Id_ACO, Id) == 0x48);
struct Ability_Holder_ACO { U8 Pad[0x20]; Ability_Id_ACO* Definition; };
static_assert(offsetof(Ability_Holder_ACO, Definition) == 0x20);

void* Task_Base_ACO(void* self) { return static_cast<U8*>(self) - 0x28; }
Object_ACO* Signal_Object_ACO(void* generator) {
    return generator ? reinterpret_cast<Object_ACO*>(static_cast<U8*>(generator) - 0x38) : nullptr;
}
void* Object_Generator_ACO(void* object) {
    return object ? static_cast<U8*>(object) + 0x38 : nullptr;
}
void* Task_Script_ACO(Task_Force_ACO* task) {
    return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(task->Context));
}
// TaskForceClass slot 49: (base, GameObjectClass*) -> AL. Implementations
// 1405ff610, 1406d0370, 1406e8aa0 return AL 0/1; 1406ee5e0 tail-forwards
// 1405ff610. None reads incoming R8/R9 or XMM arguments.
void Add_Ref_ACO(LuaVar* value) { if (value) luascript::Add_Ref(value); }
void Release_ACO(LuaVar* value) { if (value) luascript::Release(value); }
void Finish_Arguments_ACO(LuaTable*& table) {
    leaf::Queue_Sole_Reference_UQ(&table, 0, 0, 0);
    Release_ACO(table);
}
LuaVar* Wrap_Object_ACO(Task_Force_ACO* task, void* object) {
    void* script = Task_Script_ACO(task);
    return static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(object, script, 1));
}
LuaTable* Object_Arguments_ACO(Task_Force_ACO* task, void* object) {
    LuaVar* wrapped = Wrap_Object_ACO(task, object);
    auto* table = luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(Task_Base_ACO(task)), wrapped);
    Add_Ref_ACO(table);
    return table;
}
// Inlined SmartPtr sequence: LuaVar AddRef/Release slots 0/1, e.g.
// 1405fe840/1405fe87f, 1406e850e/1406e854f, 1406ed4dd/1406ed51e.
void Append_Argument_ACO(LuaTable* table, LuaVar* value) {
    LuaVar* temporary = value;
    Add_Ref_ACO(value);
    if (table->Value.Last == table->Value.End) {
        luascript::Emplace_Reallocate(&table->Value, table->Value.Last, &temporary);
    } else {
        *table->Value.Last = value;
        Add_Ref_ACO(value);
        ++table->Value.Last;
    }
    Release_ACO(value);
}
bool Signal_Is_ACO(Signal_Data_ACO* data, std::uintptr_t type) {
    if (!data) return false;
    // Signature from call site: 1405fea76, 1405febec, 1405fed4f,
    // 1406e8442 and 1406ed413 define only RCX, then read full RAX.
    auto* info = Slot_ACO<const luascript::LuaVarTypeInfo* (*)(void*)>(data, 0)(data);
    for (; info; info = info->Parent) if (engine::lua::Type_Matches(info,type)) return true;
    return false;
}
void Detach_Signal_ACO(void* generator, void* self, U32 signal) {
    void* manager = statics::Signal_Generator();
    leaf::Find_Dword_Key_Or_Return_Self_JZ(manager, generator, self, signal);
}
void Attach_Signal_ACO(void* generator, void* self, I32 signal) {
    void* manager = statics::Signal_Generator();
    leaf::Attach_Signal_If_Present_QP(manager, generator, self, signal);
}
void* Wrapped_Object_ACO(void* wrapper) {
    return ::engine::lua::Wrapped_Object_Value<void*>(wrapper);
}
} // namespace

namespace leaf {
// Callback tables 140a196e0/140a1a0b8/140a1aa90; RIP target = 140347ad0+7e0490.
void Drag_Fleet_Unit_Callback_ACO(void* source, void* destination, void* context) {
    Drag_Fleet_Unit_YC(engine::ui::Command_Bar_At<void,0x140b27f60>(), source, destination, context);
}
REIMPL_REPLACE(0x140347ac0, leaf::Drag_Fleet_Unit_Callback_ACO);
extern "C" void* Owned_Named_Method_140347ac0() noexcept {return reinterpret_cast<void*>(&leaf::Drag_Fleet_Unit_Callback_ACO);}

// Callback table 140a209d8..140a20b40. Rule 15: only residual RAX on either path.
void Update_Command_Cost_Callback_ACO(void* button) {
    if (leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(button), 0) != ~U64{0})
        Update_Command_Cost_SR(engine::ui::Command_Bar_At<void,0x140b27f60>(), button);
}
REIMPL_REPLACE(0x140346d80, leaf::Update_Command_Cost_Callback_ACO);
extern "C" void* Owned_Named_Method_140346d80() noexcept {return reinterpret_cast<void*>(&leaf::Update_Command_Cost_Callback_ACO);}

// Original name unknown; rule 15, no deliberate return value.
void Scale_Child_Particles_ACO(void* self, float scale, U32 flags) {
    auto* owner = static_cast<Particle_Owner_ACO*>(self);
    if (!owner->Children) return;
    const auto count = static_cast<I32>(owner->Children->Last - owner->Children->First);
    for (I32 i = 0; i < count; ++i)
        Scale_Particle_YR(Find_Holder_Index_By_Id(owner->Children, i, nullptr), scale, flags);
}
REIMPL_REPLACE(0x14013c200, leaf::Scale_Child_Particles_ACO);

// TaskForceClass signal-listener slot 1. Rule 15: all returns are residual.
// 1405fef88/1405fefb0 decoded as RVA table + byte case map; no call to 1405ff002.
void TaskForce_Receive_Signal_ACO(void* self, void* generator, I32 signal, void* opaque_data) {
    auto* task = static_cast<Task_Force_ACO*>(self);
    auto* data = static_cast<Signal_Data_ACO*>(opaque_data);
    void* base = Task_Base_ACO(self);
    if (task->Context->Name)
        reimpl::original<const char* (*)(void*)>(0x140692c80)(task->Context->Name);
    Object_ACO* object = Signal_Object_ACO(generator);
    if (signal == 0x10 || signal == 0x1a) {
        // Signature from call site 1405fe653: RCX base, RDX object; AL tested.
        if (Slot_ACO<bool (*)(void*, void*)>(base, 49)(base, object))
            Invoke_GUI_Command_YV(base, 2, nullptr, 0);
        bool all_restricted = true;
        U32 i = 0;
        if (task->Types.Last != task->Types.First) do {
            auto* type = reinterpret_cast<Task_Type_ACO*>(tiny::Get_Qword_Field<0x28>(task->Types.First[i]));
            if (!type->Flag13 && !type->Flag14 && !type->Flag1E &&
                !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type), 0x37, 1)) {
                all_restricted = false;
                break;
            }
            ++i;
        } while (i < static_cast<U64>(task->Types.Last - task->Types.First));
        if (all_restricted) Invoke_GUI_Command_YV(base, 7, nullptr, 0);
        for (U32 key : {0x1au, 0x10u, 0x1eu, 0x1fu, 0x20u, 0x21u, 0x2bu, 0x2cu, 0x29u, 0x2du})
            Detach_Signal_ACO(generator, self, key);
        return;
    }
    LuaTable* arguments;
    I32 command;
    switch (signal) {
    case 0x1e:
    case 0x20: {
        void* target = Find_Attached_Target_BQ(object, nullptr);
        if (!target) return;
        arguments = luascript::Alloc_Lua_Table();
        Add_Ref_ACO(arguments);
        Append_Argument_ACO(arguments, Wrap_Object_ACO(task, object));
        Append_Argument_ACO(arguments, Wrap_Object_ACO(task, target));
        command = signal == 0x1e ? 0xc : 0x10;
        break;
    }
    case 0x1f:
        arguments = Object_Arguments_ACO(task, object); command = 0xf; break;
    case 0x21: {
        if (!Signal_Is_ACO(data, 0x140a2bf30)) return;
        const auto count = static_cast<U64>(task->Ability_Ids.Last - task->Ability_Ids.First);
        if (!count) return;
        const I32 id = static_cast<Ability_Holder_ACO*>(data->Ability)->Definition->Id;
        U32 i = 0;
        while (task->Ability_Ids.First[i] != id) if (++i >= count) return;
        arguments = luascript::Alloc_Lua_Table();
        Add_Ref_ACO(arguments);
        Append_Argument_ACO(arguments, Wrap_Object_ACO(task, object));
        Append_Argument_ACO(arguments, Wrap_Object_ACO(task, data->Object));
        command = 0x11;
        break;
    }
    case 0x29:
        if (object->Flags3A0 & 2) return;
        arguments = Object_Arguments_ACO(task, object); command = 0x13; break;
    case 0x2b:
    case 0x2c: {
        if (!Signal_Is_ACO(data, 0x140a2bf40)) return;
        arguments = Object_Arguments_ACO(task, object);
        auto* value = static_cast<luascript::LuaString*>(game_stl::Game_New(0x30));
        if (value) {
            game_stl::String text; // 1405fec6d: full 0x20-byte returned string at rbp-0x20.
            void* database = *(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability));
            // Signature from call site 1405fec78/1405fedd9: RCX database,
            // RDX string out buffer, R8D id; full RAX is the source string.
            void* source = Slot_ACO<void* (*)(void*, void*, U32)>(database, 5)(database, &text, data->String_Id);
            value->RefCount = 0;
            engine::lua::Initialize_String_Header(value);
            Copy_String_Construct(&value->Value, source);
            Append_Argument_ACO(arguments, value);
            if (text.Capacity >= 0x10) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity + 1);
        } else {
            Append_Argument_ACO(arguments, nullptr);
        }
        command = signal == 0x2b ? 0x15 : 0x16;
        break;
    }
    case 0x2d:
        arguments = Object_Arguments_ACO(task, object); command = 0x17; break;
    default: return;
    }
    Invoke_GUI_Command_YV(base, command, arguments, 0);
    Finish_Arguments_ACO(arguments);
}
REIMPL_REPLACE(0x1405fe5d0, leaf::TaskForce_Receive_Signal_ACO);
} // namespace leaf

namespace {
// Shared instruction sequence in SpaceTaskForceClass and LandTaskForceClass
// signal 0x18; slot-0 type queries and LuaVar slots 0/1 as documented above.
void Task_Attack_Signal_ACO(Task_Force_ACO* task, void* generator, Signal_Data_ACO* data) {
    if (!Signal_Is_ACO(data, 0x140a2bf00)) return;
    if (!data->Object || (data->Object->Flags3A0 & 2)) return;
    void* base = Task_Base_ACO(task);
    if (static_cast<U8>(leaf::Forward_Keyed_Lookup(base, 0xe))) return;
    LuaTable* arguments = Object_Arguments_ACO(task, Signal_Object_ACO(generator));
    Append_Argument_ACO(arguments, Wrap_Object_ACO(task, data->Object));
    auto* boolean = static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if (boolean) {
        boolean->RefCount = 0;
        engine::lua::Initialize_Bool_Header(boolean);
        // Preserve the byte verbatim, including a noncanonical bool value.
        *reinterpret_cast<U8*>(&boolean->Value) = data->Flag;
    }
    Append_Argument_ACO(arguments, boolean);
    leaf::Invoke_GUI_Command_YV(base, 0xe, arguments, 1);
    Finish_Arguments_ACO(arguments);
}
void Release_Tracked_ACO(Task_Force_ACO* task) {
    leaf::GameObjectWrapper_Release(task->Tracked, nullptr, nullptr);
    if (task->Tracked) {
        Release_ACO(task->Tracked);
        task->Tracked = nullptr;
    }
}
} // namespace

namespace leaf {
// SpaceTaskForceClass secondary signal slot 1; rule 15, residual RAX only.
void SpaceTaskForce_Receive_Signal_ACO(void* self, void* generator, I32 signal, void* opaque_data) {
    auto* task = static_cast<Task_Force_ACO*>(self);
    if (signal == 0x18) {
        Task_Attack_Signal_ACO(task, generator, static_cast<Signal_Data_ACO*>(opaque_data));
    } else if (signal == 0x2a) {
        auto* object = Signal_Object_ACO(generator);
        if (object->Flags3A0 & 2) return;
        LuaTable* arguments = Object_Arguments_ACO(task, object);
        Invoke_GUI_Command_YV(Task_Base_ACO(self), 0x14, arguments, 1);
        Finish_Arguments_ACO(arguments);
    } else {
        TaskForce_Receive_Signal_ACO(self, generator, signal, opaque_data);
    }
}
REIMPL_REPLACE(0x1406e8370, leaf::SpaceTaskForce_Receive_Signal_ACO);

// GalacticTaskForceClass secondary signal slot 1; rule 15.
void GalacticTaskForce_Receive_Signal_ACO(void* self, void* generator, I32 signal, void* data) {
    auto* task = static_cast<Task_Force_ACO*>(self);
    void* base = Task_Base_ACO(self);
    if (signal == 0x1b) {
        if (task->Tracked && generator == Object_Generator_ACO(Wrapped_Object_ACO(task->Tracked))) {
            if (!task->Tracked) return;
            if (generator != Object_Generator_ACO(Wrapped_Object_ACO(task->Tracked))) return;
            // GalacticTaskForceClass slot 22, 1406d0320 -> 1405fefd0:
            // (base, float) and residual RAX (void under rule 15).
            // Signature from call site 1406cf8a1: RCX base, XMM1=1.0f,
            // RDX is volatile from 1405791e0 and not an argument.
            Slot_ACO<void (*)(void*, float)>(base, 22)(base, ::engine::constants::Scalar_One);
            return;
        }
        // Signature from call site 1406cf8bf: RCX base, RDX object;
        // result ignored (base handler reads this same slot's AL).
        Slot_ACO<bool (*)(void*, void*)>(base, 49)(base, Signal_Object_ACO(generator));
        if ((reinterpret_cast<std::uintptr_t>(task->Types.Last) -
             reinterpret_cast<std::uintptr_t>(task->Types.First)) & ~U64{7}) return;
        Invoke_GUI_Command_YV(base, 7, nullptr, 0);
        return;
    }
    if (signal != 0x10) {
        TaskForce_Receive_Signal_ACO(self, generator, signal, data);
        return;
    }
    auto* object = Signal_Object_ACO(generator);
    // Original null-generator path dereferences absolute 0x336 / 0xc0.
    // Using the null object's named fields preserves that invalid-input fault.
    // 1406cf91c loads object+0xc0 once, then 1406cf91f tests type+0x70.
    if (object->Marker336 == 0xff || object->Type->Ability)
        TaskForce_Receive_Signal_ACO(self, generator, signal, data);
    if (task->Objects.First == task->Objects.Last && task->Tracked) {
        Invoke_GUI_Command_YV(base, 3, nullptr, 0);
        void* listener = base ? self : nullptr;
        Detach_Signal_ACO(Object_Generator_ACO(Wrapped_Object_ACO(task->Tracked)), listener, 0x1b);
        Detach_Signal_ACO(Object_Generator_ACO(Wrapped_Object_ACO(task->Tracked)), listener, 0x10);
        Release_Tracked_ACO(task);
    }
    if (!task->Tracked) return;
    if (generator != Object_Generator_ACO(Wrapped_Object_ACO(task->Tracked)) &&
        Wrapped_Object_ACO(task->Tracked)) return;
    Invoke_GUI_Command_YV(base, 3, nullptr, 0);
    void* listener = base ? self : nullptr;
    Detach_Signal_ACO(generator, listener, 0x10);
    Detach_Signal_ACO(generator, listener, 0x1b);
    Release_Tracked_ACO(task);
    U32 i = 0;
    if (task->Objects.First == task->Objects.Last) return;
    do {
        auto* member = static_cast<Object_ACO*>(Wrapped_Object_ACO(task->Objects.First[i]));
        auto* parent = member->Parent;
        if (parent && parent->Marker336 != 0xff && !(parent->Flags3A0 & 2)) {
            auto* replacement = static_cast<luascript::GameObjectWrapper*>(Wrap_Object_ACO(task, parent));
            auto* tracked = task->Tracked;
            if (tracked != replacement) {
                Release_ACO(tracked);
                task->Tracked = replacement;
                tracked = replacement;
                if (replacement) {
                    Add_Ref_ACO(replacement);
                    tracked = task->Tracked;
                }
            }
            Attach_Signal_ACO(Object_Generator_ACO(Wrapped_Object_ACO(tracked)), listener, 0x10);
            Attach_Signal_ACO(Object_Generator_ACO(Wrapped_Object_ACO(task->Tracked)), listener, 0x1b);
            return;
        }
        ++i;
    } while (i < static_cast<U64>(task->Objects.Last - task->Objects.First));
}
REIMPL_REPLACE(0x1406cf810, leaf::GalacticTaskForce_Receive_Signal_ACO);

// LandTaskForceClass secondary signal slot 1; rule 15.
void LandTaskForce_Receive_Signal_ACO(void* self, void* generator, I32 signal, void* opaque_data) {
    auto* task = static_cast<Task_Force_ACO*>(self);
    if (signal == 0x18) {
        Task_Attack_Signal_ACO(task, generator, static_cast<Signal_Data_ACO*>(opaque_data));
        return;
    }
    if (signal != 0x2a) {
        TaskForce_Receive_Signal_ACO(self, generator, signal, opaque_data);
        return;
    }
    auto* object = Signal_Object_ACO(generator);
    if (object->Flags3A0 & 2) return;
    LuaTable* arguments;
    if (!gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object))) {
        arguments = Object_Arguments_ACO(task, object);
    } else {
        auto* parent = object->Parent;
        // Signature from call site 1406ed29c: RCX parent, EDX=0x16;
        // RAX is used as the behavior receiver, no defined XMM arguments.
        void* behavior = Slot_ACO<void* (*)(void*, U32)>(parent, 2)(parent, 0x16);
        I32 i = 0;
        if (collision::Interface_Member_Count(behavior) > 0) do {
            auto* child = static_cast<Object_ACO*>(collision::Interface_Member_At(behavior, i));
            if (child && child->Behaviors) {
                void* state = static_cast<Behavior_Set_ACO*>(child->Behaviors)->State;
                if (state) {
                    auto* flags = static_cast<State_Flags_ACO*>(foundation::Last_Movement_Command(state));
                    if (flags->Flags & 0x40) return;
                }
            }
            ++i;
        } while (i < collision::Interface_Member_Count(behavior));
        LuaVar* wrapped = Wrap_Object_ACO(task, object->Parent);
        if (!wrapped) {
            arguments = nullptr;
        } else {
            arguments = luascript::Alloc_Lua_Table();
            Append_Argument_ACO(arguments, wrapped);
            Add_Ref_ACO(arguments);
        }
    }
    Invoke_GUI_Command_YV(Task_Base_ACO(self), 0x14, arguments, 0);
    Finish_Arguments_ACO(arguments);
}
REIMPL_REPLACE(0x1406ed230, leaf::LandTaskForce_Receive_Signal_ACO);
} // namespace leaf

namespace {
// SpecialAbilityDataPackClass, RTTI 140899980. The chunk ids give the
// persisted widths; original semantic names for these values are unknown.
struct Ability_Data_ACO {
    U8 Header[8]; U8 Manager[0x40]; U8 Active_Map[0x40];
    U32 Value88, Value8C, Value90, Value94;
    U8 Flag98, Flag99, Flag9A, Pad9B[5];
    U8 Effect_Map[0x40];
    U32 ValueE0, ValueE4; U8 FlagE8, PadE9[7];
    game_stl::Vector<U32> IdsF0;
    U32 Value108, Value10C; U8 Flag110, Pad111[7];
    game_stl::Vector<U32> Ids118;
    U32 Value130, Value134, Value138, Value13C, Value140;
    U8 Pad144[4]; void* Cable; U8 Loaded, Pad151[3]; I32 Value154;
    U8 Pad158[0x44]; U32 Value19C, Value1A0; U8 Pad1A4[0x1c];
    GameObjectVectorClass Objects;
    U8 Pad1D8[0x30]; U64 Reference208;
    U8 Flag210, Flag211, Flag212, Flag213;
    U32 Value214, Value218; U8 Flag21C, Pad21D[3]; U64 Reference220;
    U8 Flag228, Flag229, Pad22A[2]; U32 Value22C; U8 Flag230;
    U8 Pad231[0x27]; U32 Value258; U8 Pad25C[0x14]; U64 Reference270;
    U32 Value278; U8 Pad27C[4]; U64 Reference280; U32 Value288;
    U8 Flag28C, Pad28D[3]; U8 Record290[0x14]; U8 Flag2A4, Pad2A5[3];
    float Color[4]; U32 Value2B8, Value2BC, Value2C0, Value2C4, Value2C8, Value2CC, Value2D0;
    U8 Flag2D4, Pad2D5[3]; U8 Position2D8[0xc]; U32 Value2E4, Value2E8;
    U8 Pad2EC[0x2c]; U32 Value318, Value31C; U8 Record320[0xc];
    U8 Pad32C[0x10]; U32 Value33C, Value340; U8 Flag344, Pad345[3];
    game_stl::Vector<U32> Ids348;
    U8 Pad360[0x10]; U32 Value370, Value374, Value378; U8 Pad37C[0x14];
    U32 Value390, Value394, Value398, Value39C, Value3A0;
    U8 Record3A4[0xc]; U32 Value3B0, Value3B4;
};
#define ACO_FIELD(type, member, offset) static_assert(offsetof(type, member) == offset)
ACO_FIELD(Ability_Data_ACO, Manager, 8);
ACO_FIELD(Ability_Data_ACO, Active_Map, 0x48);
ACO_FIELD(Ability_Data_ACO, Value88, 0x88); ACO_FIELD(Ability_Data_ACO, Value8C, 0x8c);
ACO_FIELD(Ability_Data_ACO, Value90, 0x90); ACO_FIELD(Ability_Data_ACO, Value94, 0x94);
ACO_FIELD(Ability_Data_ACO, Flag98, 0x98); ACO_FIELD(Ability_Data_ACO, Flag99, 0x99);
ACO_FIELD(Ability_Data_ACO, Flag9A, 0x9a); ACO_FIELD(Ability_Data_ACO, Effect_Map, 0xa0);
ACO_FIELD(Ability_Data_ACO, ValueE0, 0xe0); ACO_FIELD(Ability_Data_ACO, ValueE4, 0xe4);
ACO_FIELD(Ability_Data_ACO, FlagE8, 0xe8); ACO_FIELD(Ability_Data_ACO, IdsF0, 0xf0);
ACO_FIELD(Ability_Data_ACO, Value108, 0x108); ACO_FIELD(Ability_Data_ACO, Value10C, 0x10c);
ACO_FIELD(Ability_Data_ACO, Flag110, 0x110); ACO_FIELD(Ability_Data_ACO, Ids118, 0x118);
ACO_FIELD(Ability_Data_ACO, Value130, 0x130); ACO_FIELD(Ability_Data_ACO, Value134, 0x134);
ACO_FIELD(Ability_Data_ACO, Value138, 0x138); ACO_FIELD(Ability_Data_ACO, Value13C, 0x13c);
ACO_FIELD(Ability_Data_ACO, Value140, 0x140); ACO_FIELD(Ability_Data_ACO, Cable, 0x148);
ACO_FIELD(Ability_Data_ACO, Loaded, 0x150); ACO_FIELD(Ability_Data_ACO, Value154, 0x154);
ACO_FIELD(Ability_Data_ACO, Value19C, 0x19c); ACO_FIELD(Ability_Data_ACO, Value1A0, 0x1a0);
ACO_FIELD(Ability_Data_ACO, Objects, 0x1c0); ACO_FIELD(Ability_Data_ACO, Reference208, 0x208);
ACO_FIELD(Ability_Data_ACO, Flag210, 0x210); ACO_FIELD(Ability_Data_ACO, Flag211, 0x211);
ACO_FIELD(Ability_Data_ACO, Flag212, 0x212); ACO_FIELD(Ability_Data_ACO, Flag213, 0x213);
ACO_FIELD(Ability_Data_ACO, Value214, 0x214); ACO_FIELD(Ability_Data_ACO, Value218, 0x218);
ACO_FIELD(Ability_Data_ACO, Flag21C, 0x21c); ACO_FIELD(Ability_Data_ACO, Reference220, 0x220);
ACO_FIELD(Ability_Data_ACO, Flag228, 0x228); ACO_FIELD(Ability_Data_ACO, Flag229, 0x229);
ACO_FIELD(Ability_Data_ACO, Value22C, 0x22c); ACO_FIELD(Ability_Data_ACO, Flag230, 0x230);
ACO_FIELD(Ability_Data_ACO, Value258, 0x258); ACO_FIELD(Ability_Data_ACO, Reference270, 0x270);
ACO_FIELD(Ability_Data_ACO, Value278, 0x278); ACO_FIELD(Ability_Data_ACO, Reference280, 0x280);
ACO_FIELD(Ability_Data_ACO, Value288, 0x288); ACO_FIELD(Ability_Data_ACO, Flag28C, 0x28c);
ACO_FIELD(Ability_Data_ACO, Record290, 0x290); ACO_FIELD(Ability_Data_ACO, Flag2A4, 0x2a4);
ACO_FIELD(Ability_Data_ACO, Color, 0x2a8); ACO_FIELD(Ability_Data_ACO, Value2B8, 0x2b8);
ACO_FIELD(Ability_Data_ACO, Value2BC, 0x2bc); ACO_FIELD(Ability_Data_ACO, Value2C0, 0x2c0);
ACO_FIELD(Ability_Data_ACO, Value2C4, 0x2c4); ACO_FIELD(Ability_Data_ACO, Value2C8, 0x2c8);
ACO_FIELD(Ability_Data_ACO, Value2CC, 0x2cc); ACO_FIELD(Ability_Data_ACO, Value2D0, 0x2d0);
ACO_FIELD(Ability_Data_ACO, Flag2D4, 0x2d4); ACO_FIELD(Ability_Data_ACO, Position2D8, 0x2d8);
ACO_FIELD(Ability_Data_ACO, Value2E4, 0x2e4); ACO_FIELD(Ability_Data_ACO, Value2E8, 0x2e8);
ACO_FIELD(Ability_Data_ACO, Value318, 0x318); ACO_FIELD(Ability_Data_ACO, Value31C, 0x31c);
ACO_FIELD(Ability_Data_ACO, Record320, 0x320); ACO_FIELD(Ability_Data_ACO, Value33C, 0x33c);
ACO_FIELD(Ability_Data_ACO, Value340, 0x340); ACO_FIELD(Ability_Data_ACO, Flag344, 0x344);
ACO_FIELD(Ability_Data_ACO, Ids348, 0x348); ACO_FIELD(Ability_Data_ACO, Value370, 0x370);
ACO_FIELD(Ability_Data_ACO, Value374, 0x374); ACO_FIELD(Ability_Data_ACO, Value378, 0x378);
ACO_FIELD(Ability_Data_ACO, Value390, 0x390); ACO_FIELD(Ability_Data_ACO, Value394, 0x394);
ACO_FIELD(Ability_Data_ACO, Value398, 0x398); ACO_FIELD(Ability_Data_ACO, Value39C, 0x39c);
ACO_FIELD(Ability_Data_ACO, Value3A0, 0x3a0); ACO_FIELD(Ability_Data_ACO, Record3A4, 0x3a4);
ACO_FIELD(Ability_Data_ACO, Value3B0, 0x3b0); ACO_FIELD(Ability_Data_ACO, Value3B4, 0x3b4);
static_assert(sizeof(Ability_Data_ACO) == 0x3b8);

void Enqueue_Ability_Reference_ACO(U64& destination) {
    if (destination) foundation::enqueue_reference_fixup(reinterpret_cast<U64>(&destination), destination, 0, 0);
}
void Load_Ability_Ids_ACO(game_stl::Vector<U32>& ids, ChunkReaderClass* reader, U32 key, U8& ok) {
    while (reader->Open_Micro_Chunk()) {
        if (reader->Cur_Micro_Chunk_Id() == key) {
            U32 id = 0x3fffff;
            ok &= static_cast<U8>(reader->Read_Dword(&id, nullptr));
            if (id != 0x3fffff) {
                if (ids.Last == ids.End) leaf::Insert_Dword_Reallocate_TA(&ids, ids.Last, &id);
                else *ids.Last++ = id;
            }
        }
        ok &= static_cast<U8>(reader->Close_Micro_Chunk());
    }
}
// Hash node returned by 140388370: two links, dword key/padding, value list.
struct Ability_Map_Node_ACO { U8 Pad[0x18]; game_stl::List Values; };
ACO_FIELD(Ability_Map_Node_ACO, Values, 0x18);
struct Ability_Map_Result_ACO { Ability_Map_Node_ACO* Node; U64 Inserted; };
static_assert(sizeof(Ability_Map_Result_ACO) == 0x10);
}

namespace leaf {
// Micro-chunk jump table 14055ecf8, 78 RVAs. Return AL on null, EAX otherwise;
// callers use AL, so the external contract is the low-byte success flag.
U8 Load_Ability_Micro_Chunks_ACO(void* self, void* input) {
    if (!input) return 0;
    auto* data = static_cast<Ability_Data_ACO*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    U8 ok = 1;
    while (reader->Open_Micro_Chunk()) {
        void* destination = nullptr;
        I32 bytes = 4;
        U64* reference = nullptr;
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 0: destination = &data->Value88; break;
        case 1: destination = &data->Value8C; break;
        case 2: destination = &data->Flag98; bytes = 1; break;
        case 3: destination = &data->Value90; break;
        case 4: destination = &data->Value94; break;
        case 5: destination = &data->Flag99; bytes = 1; break;
        case 6: destination = &data->Flag9A; bytes = 1; break;
        case 7: destination = &data->ValueE0; break;
        case 8: destination = &data->ValueE4; break;
        case 9: destination = &data->FlagE8; bytes = 1; break;
        case 11: destination = &data->Value138; break;
        case 12: destination = &data->Value13C; break;
        case 13: destination = &data->Value140; break;
        case 14: reference = &data->Reference208; break;
        case 15: destination = &data->Flag210; bytes = 1; break;
        case 16: destination = &data->Flag211; bytes = 1; break;
        case 17: destination = &data->Flag212; bytes = 1; break;
        case 18: destination = &data->Flag213; bytes = 1; break;
        case 19: destination = &data->Value218; break;
        case 20: destination = &data->Value214; break;
        case 21: destination = &data->Flag229; bytes = 1; break;
        case 22: destination = &data->Flag228; bytes = 1; break;
        case 23: reference = &data->Reference220; break;
        case 24: destination = &data->Value154; break;
        case 25: destination = &data->Value22C; break;
        case 26: destination = &data->Flag230; bytes = 1; break;
        case 28: destination = &data->Flag21C; bytes = 1; break;
        case 29: destination = &data->Value1A0; break;
        case 30: destination = &data->Value19C; break;
        case 31: destination = &data->Value258; break;
        case 33: reference = &data->Reference270; break;
        case 34: reference = &data->Reference280; break;
        case 37: destination = &data->Value278; break;
        case 38: destination = &data->Value288; break;
        case 39: destination = &data->Flag28C; bytes = 1; break;
        case 40: destination = &data->Value130; break;
        case 41: destination = &data->Value134; break;
        case 42: destination = data->Record290; bytes = 0x14; break;
        case 43: destination = &data->Flag2A4; bytes = 1; break;
        case 44: destination = data->Color; bytes = 0x10; break;
        case 45: destination = &data->Value108; break;
        case 46: destination = &data->Value10C; break;
        case 47: destination = &data->Flag110; bytes = 1; break;
        case 49: destination = &data->Value2C0; break;
        case 50: destination = &data->Value2C4; break;
        case 51: destination = &data->Value2C8; break;
        case 52: destination = &data->Value2CC; break;
        case 53: destination = &data->Value2D0; break;
        case 54: destination = data->Position2D8; bytes = 0xc; break;
        case 55: destination = &data->Value2E4; break;
        case 56: destination = &data->Value2E8; break;
        case 57: destination = &data->Value2B8; break;
        case 58: destination = &data->Value318; break;
        case 59: destination = &data->Value31C; break;
        case 60: destination = data->Record320; bytes = 0xc; break;
        case 61: destination = &data->Value33C; break;
        case 62: destination = &data->Value340; break;
        case 63: destination = &data->Flag344; bytes = 1; break;
        case 65: destination = &data->Value370; break;
        case 66: destination = &data->Value378; break;
        case 67: destination = &data->Value2BC; break;
        case 68: destination = &data->Value374; break;
        case 69: destination = &data->Value390; break;
        case 70: destination = &data->Value394; break;
        case 71: destination = &data->Value398; break;
        case 72: destination = &data->Value39C; break;
        case 73: destination = &data->Value3A0; break;
        case 74: destination = data->Record3A4; bytes = 0xc; break;
        case 75: destination = &data->Value3B0; break;
        case 76: destination = &data->Value3B4; break;
        case 77: destination = &data->Flag2D4; bytes = 1; break;
        default: break;
        }
        if (reference) {
            ok &= static_cast<U8>(reader->Read(reference, 8, nullptr));
            Enqueue_Ability_Reference_ACO(*reference);
        } else if (destination) {
            // The ordinary scalar read's result is deliberately NOT accumulated.
            reader->Read(destination, bytes, nullptr);
        }
        ok &= static_cast<U8>(reader->Close_Micro_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x14055e7c0, leaf::Load_Ability_Micro_Chunks_ACO);

U8 SpecialAbilityDataPack_Load_ACO(void* self, void* input) {
    if (!input) return 0;
    auto* data = static_cast<Ability_Data_ACO*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    U8 ok = 1;
    statics::Clear_Hash_Map<0x140560600, 0x14055cf10>(data->Active_Map);
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0: ok &= Load_Ability_Micro_Chunks_ACO(self, reader); break;
        case 1: ok &= static_cast<U8>(Load_Keyed_Text_SU(data->Manager, reader)); break;
        case 2: Load_Ability_Ids_ACO(data->IdsF0, reader, 10, ok); break;
        case 3: {
            void* cable = game_stl::Game_New(0x298);
            if (cable) cable = reimpl::original<void* (*)(void*)>(0x1407afc90)(cable);
            data->Cable = cable;
            ok &= static_cast<U8>(Load_Cable_ACH(cable, reader));
            if (!ok) {
                if (data->Cable) {
                    // Signature from call site 14055e65c: RCX cable, EDX=1;
                    // slot 2 is the RefCountClass deleting destructor.
                    Slot_ACO<void* (*)(void*, U32)>(data->Cable, 2)(data->Cable, 1);
                }
                data->Cable = nullptr;
            }
            break;
        }
        case 4: {
            U32 key = 0;
            while (reader->Open_Chunk()) {
                switch (reader->Cur_Chunk_Id()) {
                case 5:
                    while (reader->Open_Micro_Chunk()) {
                        if (reader->Cur_Micro_Chunk_Id() == 0x1b) reader->Read(&key, 4, nullptr);
                        else ok = 0;
                        reader->Close_Micro_Chunk();
                    }
                    break;
                case 6: {
                    Ability_Map_Result_ACO result;
                    auto* found = static_cast<Ability_Map_Result_ACO*>(Insert_Empty_List_LS(data->Effect_Map, &result, &key));
                    ok &= static_cast<U8>(Load_Flag_Key_List_KX(&found->Node->Values, reader));
                    break;
                }
                default: ok = 0; break;
                }
                reader->Close_Chunk();
            }
            break;
        }
        case 7: ok &= static_cast<U8>(Load_Dword_List_Entry_NZ(self, reader)); break;
        case 10: {
            const bool loaded = Load_Game_Object_References(reader, &data->Objects);
            if (loaded) for (I32 i = 0; i < data->Objects.ActiveCount; ++i) {
                foundation::enqueue_reference_fixup(reinterpret_cast<U64>(&data->Objects.Vector[i]),
                    reinterpret_cast<U64>(data->Objects.Vector[i]), 0, 0);
            }
            ok &= static_cast<U8>(loaded);
            break;
        }
        case 11: Load_Ability_Ids_ACO(data->Ids118, reader, 0x30, ok); break;
        case 12: Load_Ability_Ids_ACO(data->Ids348, reader, 0x40, ok); break;
        default: break;
        }
        ok &= static_cast<U8>(reader->Close_Chunk());
    }
    data->Loaded = 1;
    return ok;
}
REIMPL_REPLACE(0x14055e380, leaf::SpecialAbilityDataPack_Load_ACO);
} // namespace leaf

namespace {
// ProjectileBehaviorClass (140878d58), projectile state and object/type
// fields read by 1404ce6a0. Original member names are unknown.
struct Projectile_Object_ACO;
struct Projectile_State_ACO {
    U8 Pad00[0x18]; Projectile_Object_ACO* Target; I32 Target_Index;
    U8 Pad24[0x3c]; I32 Start_Frame;
    U8 Pad64[0x28]; U32 Last_Frame; float Speed, Height;
    U8 Pad98[0x18]; void* Sfx;
};
ACO_FIELD(Projectile_State_ACO, Target, 0x18);
ACO_FIELD(Projectile_State_ACO, Target_Index, 0x20);
ACO_FIELD(Projectile_State_ACO, Start_Frame, 0x60);
ACO_FIELD(Projectile_State_ACO, Last_Frame, 0x8c);
ACO_FIELD(Projectile_State_ACO, Speed, 0x90);
ACO_FIELD(Projectile_State_ACO, Height, 0x94);
ACO_FIELD(Projectile_State_ACO, Sfx, 0xb0);
struct Projectile_Type_ACO {
    U8 Pad00[0x4c4]; float Search_Radius;
    U8 Pad4C8[0x19c0]; float Height_Step;
    U8 Pad1E8C[0x15c]; U32 Motion_Kind;
};
ACO_FIELD(Projectile_Type_ACO, Search_Radius, 0x4c4);
ACO_FIELD(Projectile_Type_ACO, Height_Step, 0x1e88);
ACO_FIELD(Projectile_Type_ACO, Motion_Kind, 0x1fe8);
struct Frame_Context_ACO { U8 Pad[0x10]; I32 Frame; };
ACO_FIELD(Frame_Context_ACO, Frame, 0x10);
struct Projectile_Mode_ACO { U8 Pad[0x20]; Frame_Context_ACO* Context; };
ACO_FIELD(Projectile_Mode_ACO, Context, 0x20);
struct Projectile_Object_ACO {
    U8 Pad00[0x58]; I32 Player_Index; U8 Pad5C[0x1c];
    float Position[3]; U8 Pad84[4]; float Yaw, Pitch;
    U8 Pad90[0x58]; Projectile_State_ACO* State;
    U8 PadF0[0x1a8]; Projectile_Type_ACO* Type;
    U8 Pad2A0[0x18]; Projectile_Mode_ACO* Mode;
    U8 Pad2C0[0xdf]; U8 Disabled;
};
ACO_FIELD(Projectile_Object_ACO, Player_Index, 0x58);
ACO_FIELD(Projectile_Object_ACO, Position, 0x78);
ACO_FIELD(Projectile_Object_ACO, Yaw, 0x88);
ACO_FIELD(Projectile_Object_ACO, Pitch, 0x8c);
ACO_FIELD(Projectile_Object_ACO, State, 0xe8);
ACO_FIELD(Projectile_Object_ACO, Type, 0x298);
ACO_FIELD(Projectile_Object_ACO, Mode, 0x2b8);
ACO_FIELD(Projectile_Object_ACO, Disabled, 0x39f);
struct Projectile_Behavior_ACO { U8 Pad[0x28]; Projectile_Object_ACO* Owner; };
ACO_FIELD(Projectile_Behavior_ACO, Owner, 0x28);
struct Player_Id_ACO { U8 Pad[0x4c]; I32 Id; };
ACO_FIELD(Player_Id_ACO, Id, 0x4c);
struct Query_Manager_ACO { U8 Pad[0x18]; void* Spatial; };
ACO_FIELD(Query_Manager_ACO, Spatial, 0x18);
struct Pointer_Query_ACO { void* Vtable; Projectile_Object_ACO** Data; I32 Count; };
ACO_FIELD(Pointer_Query_ACO, Data, 8);
ACO_FIELD(Pointer_Query_ACO, Count, 0x10);
struct Pointer_Bounds_ACO { void** First; void** Last; };
ACO_FIELD(Pointer_Bounds_ACO, First, 0);
ACO_FIELD(Pointer_Bounds_ACO, Last, 8);
#undef ACO_FIELD
}

#pragma float_control(precise, on, push)
#pragma fp_contract(off)
namespace leaf {
U32 ProjectileBehavior_Update_ACO(void* self, void* opaque_object, U32 frame) {
    auto* object = static_cast<Projectile_Object_ACO*>(opaque_object);
    // Direct base call: R8D carries the frame (rule 13); no virtual redispatch.
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(
        static_cast<GameObjectClass*>(opaque_object), static_cast<I32>(frame));
    Projectile_State_ACO* state = object->State;
    Projectile_Type_ACO* type = object->Type;
    if (!state) return 0x650000;
    const I32 mode_frame = object->Mode->Context->Frame;
    if (state->Start_Frame < mode_frame) {
        const float speed = state->Speed + 0.0f;
        // maxss uses the second operand (+0) on equality or unordered.
        state->Speed = speed > 0.0f ? speed : 0.0f;
        // 1404cec54: nine RVA entries for motion kinds 1 through 9.
        switch (type->Motion_Kind) {
        case 1: {
            if (state->Target && state->Target_Index != -1 &&
                !Vector_Element_Or_Null(state->Target, state->Target_Index)) state->Target_Index = -1;
            if (state->Target && !Link_Ratio_Check(state->Target)) Update_Projectile_Aim_ABH(self, object);
            else Update_Projectile_Range_Position_ABI(self, object);
            if (state->Target) break;
            type = object->Type;
            // comiss 0,radius; jb enters the search on positive OR NaN.
            if (!(0.0f >= type->Search_Radius)) {
                const auto* bounds = ::players::Primary_Field<Pointer_Bounds_ACO>();
                const auto count = static_cast<I32>(bounds->Last - bounds->First);
                auto* player = ::players::Native_Index_Lookup<Player_Id_ACO* (*)(void*, I32)>()(
                    ::players::Primary_Field<void>(), object->Player_Index);
                Projectile_Object_ACO* best = nullptr;
                float best_distance = 0.0f; // Original starts at zero, not infinity.
                for (I32 i = 0; i < count; ++i) {
                    auto* other = ::players::Native_Index_Lookup<Player_Id_ACO* (*)(void*, I32)>()(
                        ::players::Primary_Field<void>(), i);
                    if (!other || other->Id == player->Id ||
                        !collision::Owners_Related(player, other)) continue;
                    float position[3] = {object->Position[0], object->Position[1], object->Position[2]};
                    auto* manager = *engine::modes::Manager_Field<Query_Manager_ACO*,0x38>();
                    auto* found = static_cast<Pointer_Query_ACO*>(Query_Radius_Objects_VY(
                        manager->Spatial, -1, other->Id, position, type->Search_Radius, 0x7fffffff, 0));
                    for (I32 j = 0; j < found->Count; ++j) {
                        auto* candidate = found->Data[j];
                        if (!candidate || Link_Ratio_Check(candidate)) continue;
                        const float x = candidate->Position[0] - object->Position[0];
                        const float y = candidate->Position[1] - object->Position[1];
                        const float z = candidate->Position[2] - object->Position[2];
                        const float distance = (x * x + y * y) + z * z;
                        if (best_distance > distance) { best = candidate; best_distance = distance; }
                    }
                }
                state->Target = best;
                if (best) Attach_Signal_ACO(Object_Generator_ACO(best), self ? static_cast<U8*>(self) + 0x18 : nullptr, 0x28);
            } else {
                state->Target = nullptr;
            }
            state->Target_Index = -1;
            break;
        }
        case 2:
        case 5:
        case 9: {
            type = object->Type;
            if (!type || type->Motion_Kind == 5) break;
            auto* motion = object->State;
            // Constants checked at 140800820/830/840; 1408007dc is the
            // float pi (40490fdb), 1408007d4=2, 1408007f4=360.
            float matrix[12] = {1,0,0,0, 0,1,0,0, 0,0,1,0};
            const float pi = (0x1.921fb6p+1f);
            const float pitch_radians = ((pi * 2.0f) / 360.0f) * object->Pitch;
            const float yaw = object->Yaw;
            const float x = object->Position[0], y = object->Position[1], z = object->Position[2];
            const float travel = motion->Speed;
            Rotate_Matrix_Z_BP(matrix, pitch_radians);
            const float yaw_radians = ((pi * 2.0f) / 360.0f) * yaw;
            Rotate_Matrix_Y_BT(matrix, yaw_radians);
            float position[3];
            position[0] = travel * ((matrix[1] * 0.0f + matrix[0]) + matrix[2] * 0.0f) + x;
            position[1] = travel * ((matrix[5] * 0.0f + matrix[4]) + matrix[6] * 0.0f) + y;
            position[2] = (travel * ((matrix[9] * 0.0f + matrix[8]) + matrix[10] * 0.0f) + z) - motion->Height;
            motion->Height = type->Height_Step + motion->Height;
            Update_Projectile_Hit_ABD(self, object, position);
            break;
        }
        case 3: Update_Ballistic_Projectile_ABD(self, object, static_cast<I32>(frame)); break;
        case 4:
        case 6: Update_Avoiding_Spline_ABI(self, object); break;
        case 8: Update_Damaging_Spline_ABI(self, object); break;
        default: Update_Projectile_Range_Position_ABI(self, object); break;
        }
    } else if (state->Start_Frame == mode_frame) {
        auto* behavior = static_cast<Projectile_Behavior_ACO*>(self);
        if (!behavior->Owner->Disabled) {
            Mark_Attachment_For_Update_SA(behavior->Owner);
            state->Last_Frame = frame;
            if (state->Sfx) Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), state->Sfx, behavior->Owner, 0.0f, 0);
        }
    }
    return 0x650000;
}
REIMPL_REPLACE(0x1404ce6a0, leaf::ProjectileBehavior_Update_ACO);
} // namespace leaf
#pragma float_control(pop)
