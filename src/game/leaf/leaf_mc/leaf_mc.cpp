#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/modes/planet_connections.hpp"
#include "game/foundation/object_modifiers.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/terrain_decal_tasks.hpp"
#include "game/render/mesh_render.hpp"
#include "game/render/render_task.hpp"
#include "game/render/effect_parameters.hpp"
// Recovery group mc. Original names unknown except the RTTI class names.
#include "core/hook.hpp"
#include "leaf_api_mc.hpp"
#include "game/foundation/root_class.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_as/leaf_api_as.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cmath>

namespace {
// Four recovered callees have no usable public entry (see REPORT.txt); they
// are called through their patched original address.
using Release_Fn = std::uint32_t (*)(void*);
void Release_Reference(void* object) {
    // RefCountClass slot 1, 0x1401f92c0; also the IRootClass Release contract.
    (*static_cast<Release_Fn**>(object))[1](object);
}
void* Query_Interface(void* object, std::int32_t id) {
    // GameObjectClass / IRootClass slot 2, 0x140395ac0: (this, int32) -> pointer.
    using Fn = void* (*)(void*, std::int32_t);
    return (*static_cast<Fn**>(object))[2](object, id);
}
void Delete_Engine_Parameter(void* object) {
    // alD3dEngineParamInterface slot 0: 0x1401acfe0, derived 0x1401ad090.
    using Fn = void* (*)(void*, std::uint32_t);
    (*static_cast<Fn**>(object))[0](object, 1);
}
struct Reference_Pair { std::uintptr_t Key; void* Reference; };
static_assert(sizeof(Reference_Pair) == 0x10);
static_assert(offsetof(Reference_Pair, Reference) == 8);
struct Weighted_Reference { void* Reference; std::uint64_t Weight; };
static_assert(sizeof(Weighted_Reference) == 0x10);
static_assert(offsetof(Weighted_Reference, Reference) == 0);
// alTerrain owns a DynamicVectorClass<alTerrainDecal*> at +0x128.
struct Decal { std::uint8_t Pad[0xe4]; std::uint8_t Expired; };
static_assert(offsetof(Decal, Expired) == 0xe4);
struct Decal_Vector { void* VTable; Decal** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Decal_Vector, VTable) == 0);
static_assert(offsetof(Decal_Vector, Capacity) == 0x14);
static_assert(offsetof(Decal_Vector, Data) == 8);
static_assert(offsetof(Decal_Vector, Count) == 0x10);
struct Terrain { std::uint8_t Pad[0x128]; Decal_Vector Decals; };
static_assert(offsetof(Terrain, Decals) == 0x128);
// alRenderTask / alMeshRenderTask: constructor 0x14015e0d0.
struct Render_Task {
    void* VTable; std::uint64_t Link; void* Renderable; void* Pass; void* Transform;
    std::uint32_t Flags; std::uint32_t Bounds[4]; std::uint8_t Pad3c[0x14];
    void* Context; std::uint64_t Next; std::uint32_t State; std::uint8_t Pad64[4];
    void* Geometry; std::uintptr_t Mesh; void* Material;
};
static_assert(offsetof(Render_Task, VTable) == 0);
static_assert(offsetof(Render_Task, Link) == 8);
static_assert(offsetof(Render_Task, Renderable) == 0x10);
static_assert(offsetof(Render_Task, Pass) == 0x18);
static_assert(offsetof(Render_Task, Transform) == 0x20);
static_assert(offsetof(Render_Task, Flags) == 0x28);
static_assert(offsetof(Render_Task, Bounds) == 0x2c);
static_assert(offsetof(Render_Task, Context) == 0x50);
static_assert(offsetof(Render_Task, Next) == 0x58);
static_assert(offsetof(Render_Task, State) == 0x60);
static_assert(offsetof(Render_Task, Geometry) == 0x68);
static_assert(offsetof(Render_Task, Mesh) == 0x70);
static_assert(offsetof(Render_Task, Material) == 0x78);
struct Render_Bounds { std::uint32_t Values[4]; };
static_assert(sizeof(Render_Bounds) == 0x10);
// Overlapping context views: the original has independently indexed state stacks.
struct Bounds_Context { std::uint8_t Pad[0xa4]; Render_Bounds Bounds[18]; std::int32_t Index; };
static_assert(offsetof(Bounds_Context, Bounds) == 0xa4);
static_assert(offsetof(Bounds_Context, Index) == 0x1c4);
struct Context_Stack { std::uint8_t Pad[0x248]; void* Entries[17]; std::int32_t Index; };
static_assert(offsetof(Context_Stack, Entries) == 0x248);
static_assert(offsetof(Context_Stack, Index) == 0x2d0);
struct Material_Context { std::uint8_t Pad[0x28]; void* Entries[17]; std::int32_t Index; };
static_assert(offsetof(Material_Context, Entries) == 0x28);
static_assert(offsetof(Material_Context, Index) == 0xb0);
struct Effect { std::uint8_t Pad[0x138]; game_stl::Vector<void*> Parameters; };
static_assert(offsetof(Effect, Parameters) == 0x138);
// GUIGadgetTextClass, vtable 0x140850760. Constructor zeroes the vector before the loop.
struct Text_Gadget {
    std::uint8_t Pad[0x98]; void* Vector_VTable; void** Text;
    std::uint64_t Count_And_Capacity; std::uint8_t Owns_Text; std::uint8_t Padb1[7];
    game_stl::WString String;
};
static_assert(offsetof(Text_Gadget, Vector_VTable) == 0x98);
static_assert(offsetof(Text_Gadget, Text) == 0xa0);
static_assert(offsetof(Text_Gadget, Count_And_Capacity) == 0xa8);
static_assert(offsetof(Text_Gadget, Owns_Text) == 0xb0);
static_assert(offsetof(Text_Gadget, String) == 0xb8);
struct Reference_Node { Reference_Node* Next; Reference_Node* Previous; void* Reference; };
static_assert(sizeof(Reference_Node) == 0x18);
static_assert(offsetof(Reference_Node, Next) == 0);
static_assert(offsetof(Reference_Node, Previous) == 8);
static_assert(offsetof(Reference_Node, Reference) == 0x10);
struct Reference_List { Reference_Node* Head; std::uint64_t Count; };
static_assert(offsetof(Reference_List, Head) == 0);
static_assert(sizeof(Reference_List) == 0x10);
struct Ability_List { std::uint8_t Pad[0x1a98]; game_stl::Vector<void*> Abilities; };
static_assert(offsetof(Ability_List, Abilities) == 0x1a98);
struct Ability_User { std::uint8_t Pad[0x10]; void* Object; Ability_List* Type; };
static_assert(offsetof(Ability_User, Object) == 0x10);
static_assert(offsetof(Ability_User, Type) == 0x18);
struct Object_Type { std::uint8_t Pad[0x3d4]; std::uint8_t Special; };
static_assert(offsetof(Object_Type, Special) == 0x3d4);
struct Combat_Data { std::uint8_t Pad[0xf8]; float Value; std::uint8_t Padfc[0x3c]; void* Parameters; };
static_assert(offsetof(Combat_Data, Value) == 0xf8);
static_assert(offsetof(Combat_Data, Parameters) == 0x138);
struct Planet_Data { std::uint8_t Pad[0x2f4]; std::int32_t Index; };
static_assert(offsetof(Planet_Data, Index) == 0x2f4);
struct Game_Object {
    std::uint8_t Pad[0x58]; std::int32_t Owner;
    std::uint8_t Pad5c[0x5c]; Planet_Data* Planet;
    std::uint8_t Padc0[0x30]; Combat_Data* Combat;
    std::uint8_t Padf8[0x1a0]; Object_Type* Type;
    std::uint8_t Pad2a0[0xa1]; std::uint8_t Interface_F8;
};
static_assert(offsetof(Game_Object, Owner) == 0x58);
static_assert(offsetof(Game_Object, Planet) == 0xb8);
static_assert(offsetof(Game_Object, Combat) == 0xf0);
static_assert(offsetof(Game_Object, Type) == 0x298);
static_assert(offsetof(Game_Object, Interface_F8) == 0x341);
struct Modifier_Options { std::uint8_t Pad[0x10b]; std::uint8_t Enabled; };
static_assert(offsetof(Modifier_Options, Enabled) == 0x10b);
struct Pair_Modifier { std::uint8_t Pad[0x50]; float Value; };
static_assert(offsetof(Pair_Modifier, Value) == 0x50);
struct Projection_Owner { std::uint8_t Pad[0xfc0]; void* Camera; std::uint8_t Padfc8[0x40]; float Scale_X; float Scale_Y; };
static_assert(offsetof(Projection_Owner, Camera) == 0xfc0);
static_assert(offsetof(Projection_Owner, Scale_X) == 0x1008);
static_assert(offsetof(Projection_Owner, Scale_Y) == 0x100c);
struct Story_Event { std::uint8_t Pad[0x4c]; std::uint8_t Triggered, Active, Multiplayer, Disabled; };
static_assert(offsetof(Story_Event, Triggered) == 0x4c);
static_assert(offsetof(Story_Event, Active) == 0x4d);
static_assert(offsetof(Story_Event, Multiplayer) == 0x4e);
static_assert(offsetof(Story_Event, Disabled) == 0x4f);
struct Story_Plot { std::uint8_t Pad[0x480]; Story_Event** Events; std::int32_t Count; };
static_assert(offsetof(Story_Plot, Events) == 0x480);
static_assert(offsetof(Story_Plot, Count) == 0x488);
struct Dispatch_Entry { std::uint8_t Pad[0x20]; std::int32_t Kind; };
static_assert(offsetof(Dispatch_Entry, Kind) == 0x20);
struct Dispatch_Owner { std::uint8_t Pad[0x50]; game_stl::Vector<Dispatch_Entry*> Entries; };
static_assert(offsetof(Dispatch_Owner, Entries) == 0x50);
struct Lua_Record { void* Reference; std::uint8_t Pad08[8]; game_stl::Vector<std::uint32_t> Values; std::uint8_t Pad28[0x28]; };
static_assert(sizeof(Lua_Record) == 0x50);
static_assert(offsetof(Lua_Record, Reference) == 0);
static_assert(offsetof(Lua_Record, Values) == 0x10);
struct Mode_Lookup { std::uint8_t Pad[0x18]; void* Lookup; };
static_assert(offsetof(Mode_Lookup, Lookup) == 0x18);
struct Object_Vector { void* VTable; void** Data; std::int32_t Count; };
static_assert(offsetof(Object_Vector, Data) == 8);
static_assert(offsetof(Object_Vector, Count) == 0x10);
struct Marked_Interface { std::uint8_t Pad[0x68]; std::uint8_t Marked; };
static_assert(offsetof(Marked_Interface, Marked) == 0x68);
}
namespace leaf {
std::uintptr_t Tidy_Reference_Vector_MC(void* self) {
    auto* vector = static_cast<game_stl::Vector<void*>*>(self);
    if (vector->First) {
        void** end = vector->Last;
        for (void** it = vector->First; it != end; ++it) if (*it) Release_Reference(*it);
        game_stl::Free_Storage(vector);
    }
    return 0; // xor eax on the non-null path; null path has no defined rax.
}
REIMPL_REPLACE(0x1400466c0, leaf::Tidy_Reference_Vector_MC);
std::uintptr_t Tidy_Second_Reference_Vector_MC(void* self) {
    auto* vector = static_cast<game_stl::Vector<Reference_Pair>*>(self);
    if (vector->First) {
        auto* end = vector->Last;
        for (auto* it = vector->First; it != end; ++it) if (it->Reference) Release_Reference(it->Reference);
        game_stl::Free_Storage(vector);
    }
    return 0;
}
REIMPL_REPLACE(0x14012ed60, leaf::Tidy_Second_Reference_Vector_MC);
void Update_Terrain_Decals_MC(void* self) {const int quality=engine::graphics::Terrain_Decal_Source_Projection_Requires_Quality(self)?engine::graphics::Shader_Quality():1;engine::graphics::Update_Terrain_Decals(self,quality);}

REIMPL_REPLACE(0x1401371d0, leaf::Update_Terrain_Decals_MC);
void* Construct_Mesh_Render_Task_MC(void* self,void* context,void* renderable,std::uintptr_t mesh,void* pass,void* transform) {return engine::graphics::Construct_Mesh_Render_Task(self,context,renderable,mesh,pass,transform);}
// Registered by render/mesh_render.cpp.
void* Clear_Engine_Parameters_MC(void* self) {
    return engine::graphics::Clear_Effect_Engine_Parameters(self);
}
// Registered by render/effect_parameters.cpp.

void Destroy_Reference_List_Range_MC(void* first, void* last) {
    for (auto* list = static_cast<Reference_List*>(first); list != last; ++list) {
        auto* head = list->Head;
        head->Previous->Next = nullptr;
        auto* node = head->Next;
        while (node) {
            auto* next = node->Next;
            if (node->Reference) Release_Reference(node->Reference);
            game_stl::Game_Delete(node, 0x18);
            node = next;
        }
        game_stl::Game_Delete(list->Head, 0x18);
    }
}
REIMPL_REPLACE(0x140259c50, leaf::Destroy_Reference_List_Range_MC);

bool Any_Special_Ability_Accepts_MC(void* self) {
    auto* user = static_cast<Ability_User*>(self);
    auto& abilities = user->Type->Abilities;
    std::uint32_t index = 0;
    if (abilities.Last != abilities.First) {
        do {
            void* ability = abilities.First[index];
            // SpecialAbilityClass slot 6: bool(this, GameObjectClass*).
            // Base 0x14013b7d0; ArcSweep 0x1406eefa0, Earthquake 0x1406f75e0,
            // Eat 0x1406f7fb0, Lightning 0x1406fd6b0, Telekinesis 0x1406fe4f0,
            // GenericAttack 0x140700340, Hack 0x140701b60, Flame 0x140705d70,
            // Repair 0x14070cae0, Radioactive 0x140712790, Drain 0x14071b540.
            using Fn = bool (*)(void*, void*);
            if (ability && (*static_cast<Fn**>(ability))[6](ability, user->Object)) return true;
            ++index;
        } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(abilities.Last - abilities.First));
    }
    return false;
}
REIMPL_REPLACE(0x14037c520, leaf::Any_Special_Ability_Accepts_MC);
namespace {
struct Modifier_Sources {
    engine::modifiers::Settings* Player;
    engine::modifiers::Settings* Combat;
};
Modifier_Sources Object_Modifiers(void* self) {
    auto* object = static_cast<Game_Object*>(self);
    // GameModeClass slot 68: land 0x1403b7d40, space 0x1404d7610,
    // galactic 0x14017d070. Shared declaration supplies the exact signature.
    void* player = game::Active_Game_Mode()->Get_Player_Record(object->Owner);
    void* combat = object->Combat ? object->Combat->Parameters : nullptr;
    using engine::modifiers::Settings;
    return {static_cast<Settings*>(player), static_cast<Settings*>(combat)};
}
}

float Apply_Tactical_Stat(void* self, Tactical_Stat stat, float base) {
    using namespace engine::modifiers;
    const auto [player, combat] = Object_Modifiers(self);
    const auto index = static_cast<unsigned>(stat);

    // Empty groups normally give zero. Respect any clamp excluding zero.
    const auto neutral = [index](const Settings* source) {
        if (!source) return true;
        const auto& tree = source->Trees[index];
        return tree.Head->Left == tree.Head &&
               (!tree.HasLower || tree.Lower <= 0.0f) &&
               (!tree.HasUpper || tree.Upper >= 0.0f);
    };
    if (neutral(player) && neutral(combat)) return base;

    // Each tree is independent. Preserve player-before-object order and
    // the existing per-key reduction, without copying ten unrelated trees.
    Float_Reduction_Owner group;
    Set_Default_Bounds(group.Value, index);
    if (player) Merge_Key_Record_Maps_TO(&group.Value, &player->Trees[index]);
    if (combat) Merge_Key_Record_Maps_TO(&group.Value, &combat->Trees[index]);
    return (Sum_Maxima(&group.Value) + 1.0f) * base;
}

std::uint32_t Merge_Object_Parameters_MC(void* self, void* destination) {
    if (!destination) return 0;
    const auto [player, combat] = Object_Modifiers(self);
    if (player) Merge_Eleven_Parameter_Groups_CS(destination, player);
    if (combat) Merge_Eleven_Parameter_Groups_CS(destination, combat);
    return player || combat;
}
REIMPL_REPLACE(0x140395c70, leaf::Merge_Object_Parameters_MC);
bool Is_Type_Or_First_Team_Member_MC(void* self) {
    auto* object = static_cast<Game_Object*>(self);
    while (object->Type) {
        if (object->Type->Special == 1) return true;
        void* team = Query_Interface(object, 0x16);
        if (!team) return false;
        std::int32_t index = 0;
        for (;;) {
            if (index >= collision::Interface_Member_Count(team)) return false;
            object = static_cast<Game_Object*>(collision::Interface_Member_At(team, index));
            if (object) break;
            ++index;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140397160, leaf::Is_Type_Or_First_Team_Member_MC);
float Get_Object_Pair_Modifier_MC(void*, void* options, void* object, void* target) {
    auto* source = static_cast<Game_Object*>(object);
    auto* other = static_cast<Game_Object*>(target);
    float value = 1.0f; // .rdata 0x1407ffaf8
    if (options && static_cast<Modifier_Options*>(options)->Enabled && source->Planet->Index != -1 && other->Planet->Index != -1)
        value = *engine::config::Game_Constants_Field<float,0x1213c>();
    void* interface = Query_Interface(object, 3);
    using Contains = bool (*)(void*, void*, void*);
    if (engine::modes::Planet_Connection_Contains(interface, object, target)) {
        auto* modifier = static_cast<Pair_Modifier*>(Find_Pair_Element_In_Tree_JL(engine::resources::Trade_Routes(), object, target));
        if (modifier) value = value > modifier->Value ? value : modifier->Value; // MAXSS second operand on NaN.
    }
    return value;
}
REIMPL_REPLACE(0x140397470, leaf::Get_Object_Pair_Modifier_MC);
float Set_Or_Query_Object_F8_MC(void* self, float value) {
    auto* object = static_cast<Game_Object*>(self);
    if (value < 0.0f) return object->Interface_F8 != 0xff && object->Combat ? object->Combat->Value : 0.0f;
    void* interface = Query_Interface(self, 0xf);
    if (!interface) return 0.0f;
    Clamp_And_Store_F8(reinterpret_cast<std::uintptr_t>(interface), self, value);
    using Get = float (*)(std::uintptr_t, const void*);
    return reimpl::original<Get>(0x14056bfb0)(reinterpret_cast<std::uintptr_t>(interface), self);
}
REIMPL_REPLACE(0x1403a8630, leaf::Set_Or_Query_Object_F8_MC);
float* Project_Component_Offset_MC(void* self, float* output, void* component, float* offset) {
    auto* owner = static_cast<Projection_Owner*>(self);
    output[0] = 0; output[1] = 0;
    float position[3];
    // BaseComponentClass slot 10, 0x14034c7a0, shared by Shell/Icon/Button/
    // Text/TextButton/Model/Bar/Select components. Returns the output pointer.
    using Fn = float* (*)(void*, float*);
    (*static_cast<Fn**>(component))[10](component, position);
    const float x = position[0] + offset[0];
    const float y = position[1] + offset[1];
    offset[0] = x;
    const float z = position[2] + offset[2];
    offset[1] = y; offset[2] = z;
    Project_World_Point_BW(owner->Camera, offset, output, output + 1, nullptr);
    output[0] = owner->Scale_X * output[0];
    output[1] = owner->Scale_Y * output[1];
    return output;
}
REIMPL_REPLACE(0x1403d13d0, leaf::Project_Component_Offset_MC);
void Evaluate_Active_Story_Events_MC(void* self) {
    auto* plot = static_cast<Story_Plot*>(self);
    for (std::int32_t index = 0; index < plot->Count; ++index) {
        auto* event = plot->Events[index];
        if (!event || !event->Active || event->Triggered || event->Disabled) continue;
        const auto state = *engine::modes::Manager_Field<std::int32_t,0x18>();
        if (state != 0 && state != 3 && !event->Multiplayer) continue;
        // StoryEventClass slot 3: Evaluate(this, void*, void*), base 0x14001fa90;
        // derived Elapsed 0x140454980 and ObjectiveTimeout 0x140455340 read both
        // pointer arguments; Retreat 0x140455590 and String 0x140455870 read rdx.
        using Fn = void (*)(void*, void*, void*);
        (*static_cast<Fn**>(static_cast<void*>(event)))[3](event, nullptr, nullptr);
    }
}
REIMPL_REPLACE(0x14052e730, leaf::Evaluate_Active_Story_Events_MC);
std::uint64_t Dispatch_Land_Entry_MC(void* self, std::uint64_t argument, std::uint32_t third, std::uint32_t fourth) {
    if (game::Active_Game_Mode()->Get_Sub_Mode_Type() != game::SubGameModeType::Land) return 0;
    auto& entries = static_cast<Dispatch_Owner*>(self)->Entries;
    auto* first = entries.First;
    const auto count = entries.Last - first;
    for (std::uint32_t index = 0; static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count); ++index)
        if (first[index]->Kind == 0x10) {
            // The original forwards r8d/r9d through 0x1405d7ae0 to 0x1406b2fb0.
            // Its present public wrapper is incorrectly declared with two arguments;
            // preserve all four at our boundary (owner fix needed; see REPORT.txt).
            using Fn = std::uint64_t (*)(void*, std::uint64_t, std::uint32_t, std::uint32_t);
            return reimpl::original<Fn>(0x1405d7ae0)(first[index], argument, third, fourth);
        }
    return 0;
}
REIMPL_REPLACE(0x140538200, leaf::Dispatch_Land_Entry_MC);
std::uintptr_t Tidy_Weighted_Lua_References_MC(void* self) {
    auto* vector = static_cast<game_stl::Vector<Weighted_Reference>*>(self);
    if (vector->First) {
        auto* end = vector->Last;
        for (auto* it = vector->First; it != end; ++it) if (it->Reference) Release_Reference(it->Reference);
        game_stl::Free_Storage(vector);
    }
    return 0;
}
REIMPL_REPLACE(0x1406a37e0, leaf::Tidy_Weighted_Lua_References_MC);
void* Destroy_Lua_Record_Range_MC(void* first, void* last) {
    if (first == last) return nullptr;
    for (auto* record = static_cast<Lua_Record*>(first); record != last; ++record) {
        if (record->Values.First) game_stl::Free_Storage(&record->Values);
        if (record->Reference) Release_Reference(record->Reference);
    }
    return last; // final lea rax, [next record] before the terminating compare.
}
REIMPL_REPLACE(0x1406bdbf0, leaf::Destroy_Lua_Record_Range_MC);
void* Mark_Filtered_Objects_MC(void*, std::int32_t index) {
    const float position[3] = {0, 0, 0};
    auto* mode = reinterpret_cast<Mode_Lookup*>(game::Active_Game_Mode());
    auto* objects = static_cast<Object_Vector*>(Filter_Objects_KX(mode->Lookup, 0x18, index, -1, position, 0.0f, 0x7fffffff, -1));
    void* result = objects;
    if (objects) {
        for (std::int32_t i = 0; i < objects->Count; ++i) {
            result = objects->Data;
            if (!objects->Data[i]) continue;
            auto* interface = static_cast<Marked_Interface*>(Query_Interface(objects->Data[i], 0x18));
            result = interface;
            if (interface) interface->Marked = 1;
        }
    }
    return result;
}
REIMPL_REPLACE(0x1406f12a0, leaf::Mark_Filtered_Objects_MC);
bool Check_Ability_Target_MC(void* self, void* object, void* target) {
    if (!Check_Target_With_Script_Override(self, object, target, nullptr)) return false;
    if (Check_Target_Exclusion_With_Script_Override(self, object, target, nullptr)) return false;
    void* interface = Query_Interface(object, 0xb);
    if (!interface) return true;
    // 0x140631cc0's recovered return is uint64; this caller consumes AL only.
    using Lookup = std::uint64_t (*)(void*, std::uintptr_t);
    return static_cast<std::uint8_t>(reimpl::original<Lookup>(0x140631cc0)(interface, reinterpret_cast<std::uintptr_t>(target))) != 0;
}
REIMPL_REPLACE(0x1406f8010, leaf::Check_Ability_Target_MC);
}
