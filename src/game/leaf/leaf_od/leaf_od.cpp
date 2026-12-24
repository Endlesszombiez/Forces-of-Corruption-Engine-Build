#include "game/lua/script/result_pool.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/render/texture_rect.hpp"
#include "game/input/ime_state.hpp"
#include "game/input/ime_reading.hpp"
#include "game/foundation/string_case.hpp"
// Recovery group od. Names describe the original behavior where symbols are absent.
#include "game/leaf/leaf_a/float4_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_od.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t index) {
    return (*static_cast<Fn**>(object))[index];
}
// IRefCountClass / RefCountClass slot 0: 1401f92b0 increments +8, returns EAX.
// IRootClass has the same AddRef contract (root_class.hpp).
void Add_Reference(void* object) { Slot<std::uint32_t(*)(void*)>(object, 0)(object); }
// RefCountClass slot 1, 1401f92c0: this only, EAX reference count.
void Release_Reference(void* object) { Slot<std::uint32_t(*)(void*)>(object, 1)(object); }

struct Indexed_Reference {
    std::uint32_t Index; std::uint32_t Padding; void* Reference;
};
static_assert(sizeof(Indexed_Reference) == 0x10);
static_assert(offsetof(Indexed_Reference, Index) == 0);
static_assert(offsetof(Indexed_Reference, Reference) == 8);
struct Weighted_Reference {
    void* Reference; std::uint32_t Weight_Bits; std::uint32_t Padding;
};
static_assert(sizeof(Weighted_Reference) == 0x10);
static_assert(offsetof(Weighted_Reference, Reference) == 0);
static_assert(offsetof(Weighted_Reference, Weight_Bits) == 8);
// alAssetManager's arrays, populated by 140142170 and 140143190.
struct Asset_Manager {
    std::uint8_t Pad00[0x28]; void** Animations; std::int32_t Animation_Count;
    std::uint8_t Pad34[0xc]; void** Emitters; std::int32_t Emitter_Count;
};
static_assert(offsetof(Asset_Manager, Animations) == 0x28);
static_assert(offsetof(Asset_Manager, Animation_Count) == 0x30);
static_assert(offsetof(Asset_Manager, Emitters) == 0x40);
static_assert(offsetof(Asset_Manager, Emitter_Count) == 0x48);
// alD3dEffectInstance, vector populated by 14018c050..14018c530.
struct Effect_Instance {
    std::uint8_t Pad00[0x38]; void** Parameters; void** Parameters_End;
};
static_assert(offsetof(Effect_Instance, Parameters) == 0x38);
static_assert(offsetof(Effect_Instance, Parameters_End) == 0x40);
// Terrain renderer's alShaderInstance crust effect, used by 1401938f0/140192ea0.
struct Terrain_Renderer { std::uint8_t Pad00[0x90]; void* Crust_Effect; };
static_assert(offsetof(Terrain_Renderer, Crust_Effect) == 0x90);
// TextureRectClass member of a GUI control; 1401d11d0 writes both flags.
struct Control {
    std::uint8_t Pad00[0xc1]; std::uint8_t Active;
    std::uint8_t Padc2[6]; std::uint8_t Requested_Active;
    std::uint8_t Padc9[0x3f]; std::uint8_t Rectangle[0x90];
};
static_assert(offsetof(Control, Active) == 0xc1);
static_assert(offsetof(Control, Requested_Active) == 0xc8);
static_assert(offsetof(Control, Rectangle) == 0x108);
// Thread startup record, 14022e440 stores the current handle/id.
struct Thread_Record {
    std::uint8_t Pad00[8]; std::uint8_t Running;
    std::uint8_t Pad09[0xf]; void* Thread_Handle; std::uint32_t Thread_Id;
};
static_assert(offsetof(Thread_Record, Running) == 8);
static_assert(offsetof(Thread_Record, Thread_Handle) == 0x18);
static_assert(offsetof(Thread_Record, Thread_Id) == 0x20);
struct Reference_Node { Reference_Node* Next; Reference_Node* Previous; void* Reference; };
static_assert(sizeof(Reference_Node) == 0x18);
static_assert(offsetof(Reference_Node, Next) == 0);
static_assert(offsetof(Reference_Node, Previous) == 8);
static_assert(offsetof(Reference_Node, Reference) == 0x10);
struct Reference_List { Reference_Node* Head; std::uint64_t Size; };
static_assert(offsetof(Reference_List, Head) == 0);
// TextureRectClass, constructor 140260490 and destructor 140260500.
struct Texture_Rectangle {
    void* VTable; std::uint8_t Pad08[0x38]; void* Reference_VTable;
    std::uint8_t Pad48[8]; game_stl::String Name;
    std::uint8_t Pad70[8]; void* Texture;
};
static_assert(offsetof(Texture_Rectangle, VTable) == 0);
static_assert(offsetof(Texture_Rectangle, Reference_VTable) == 0x40);
static_assert(offsetof(Texture_Rectangle, Name) == 0x50);
static_assert(offsetof(Texture_Rectangle, Texture) == 0x78);
struct Object_Link { std::uint8_t Pad00[8]; Object_Link* Next; std::uint8_t Pad10[8]; void* Member; };
static_assert(offsetof(Object_Link, Next) == 8);
static_assert(offsetof(Object_Link, Member) == 0x18);
struct Object_List_Owner {
    std::uint8_t Pad00[0x40]; Object_Link Sentinel;
    std::uint8_t Pad60[0x5de]; std::uint8_t Enabled;
};
static_assert(offsetof(Object_List_Owner, Sentinel) == 0x40);
static_assert(offsetof(Object_List_Owner, Enabled) == 0x63e);
// GameObjectClass has its MultiLinkedListMember subobject at +0x18.
struct Linked_Game_Object {
    std::uint8_t Pad00[0x18]; std::uint8_t List_Member[0x18];
    std::uint8_t Pad30[0x31a]; std::int8_t Visibility;
};
static_assert(offsetof(Linked_Game_Object, List_Member) == 0x18);
static_assert(offsetof(Linked_Game_Object, Visibility) == 0x34a);
struct Dirty_Interface { std::uint8_t Pad00[0x68]; std::uint8_t Dirty; };
static_assert(offsetof(Dirty_Interface, Dirty) == 0x68);
// AIDiagnosticsManagerClass, 1404757a0 destroys the vector after clearing it.
struct Diagnostics_Manager {
    std::uint8_t Pad00[8]; void* Render_Lists; std::uint8_t Pad10[8];
    foundation::IdentityMap Nodes_By_Id; void** Nodes; void** Nodes_End;
};
static_assert(offsetof(Diagnostics_Manager, Render_Lists) == 8);
static_assert(offsetof(Diagnostics_Manager, Nodes_By_Id) == 0x18);
static_assert(offsetof(Diagnostics_Manager, Nodes) == 0x58);
static_assert(offsetof(Diagnostics_Manager, Nodes_End) == 0x60);
// AITargetPerceptionNodeClass's SignalListener subobject (this is whole+8).
// 1404dbca0 populates the whole object's +0x28 vector with AIGoalTargetPerceptionFunctionNodeClass.
struct Target_Listener { std::uint8_t Pad00[0x20]; void** Nodes; void** Nodes_End; };
static_assert(offsetof(Target_Listener, Nodes) == 0x20);
static_assert(offsetof(Target_Listener, Nodes_End) == 0x28);
// DebugTreeItem, constructor 1405f5e70.
struct Debug_Tree_Item {
    void* VTable; std::uint8_t Pad08[8]; void* Value;
    game_stl::Vector<void*> Children; std::uint8_t Pad30[8]; game_stl::String Name;
};
static_assert(offsetof(Debug_Tree_Item, VTable) == 0);
static_assert(offsetof(Debug_Tree_Item, Value) == 0x10);
static_assert(offsetof(Debug_Tree_Item, Children) == 0x18);
static_assert(offsetof(Debug_Tree_Item, Name) == 0x38);
struct Locomotor_Position { std::uint8_t Pad00[8]; float X, Y, Z; };
static_assert(offsetof(Locomotor_Position, X) == 8);
static_assert(offsetof(Locomotor_Position, Y) == 0xc);
static_assert(offsetof(Locomotor_Position, Z) == 0x10);
struct Mode_Holder { std::uint8_t Pad00[0x20]; game::GameModeClass* Mode; };
static_assert(offsetof(Mode_Holder, Mode) == 0x20);
struct Locomotor_Object {
    std::uint8_t Pad00[0x78]; float X, Y, Z; std::uint8_t Pad84[0x24];
    Locomotor_Position* Position; std::uint8_t Padb0[0x208]; Mode_Holder* Owner;
};
static_assert(offsetof(Locomotor_Object, X) == 0x78);
static_assert(offsetof(Locomotor_Object, Y) == 0x7c);
static_assert(offsetof(Locomotor_Object, Z) == 0x80);
static_assert(offsetof(Locomotor_Object, Position) == 0xa8);
static_assert(offsetof(Locomotor_Object, Owner) == 0x2b8);
struct Fogged_Evaluator { std::uint8_t Pad00[0xc0]; std::uint8_t Revealed; };
static_assert(offsetof(Fogged_Evaluator, Revealed) == 0xc0);
// Planet force evaluator callback receiver, constructed by 1406d8e60/1406d8ef0;
// 1406dcb70 supplies this receiver to the callback holder at 1406d83c0.
struct Planet_Type { std::uint8_t Pad00[0x140]; void* Value_Type; };
static_assert(offsetof(Planet_Type, Value_Type) == 0x140);
struct Planet_Object { std::uint8_t Pad00[0xb8]; Planet_Type* Type; };
static_assert(offsetof(Planet_Object, Type) == 0xb8);
struct Planet_Force_Evaluator { std::uint8_t Pad00[0x98]; Planet_Object* Planet; };
static_assert(offsetof(Planet_Force_Evaluator, Planet) == 0x98);
struct Perception_Context { std::uint8_t Pad00[0x50]; void* Player; };
static_assert(offsetof(Perception_Context, Player) == 0x50);
struct Perception_Argument { std::uint8_t Pad00[0x58]; Perception_Context* Context; };
static_assert(offsetof(Perception_Argument, Context) == 0x58);
std::uint64_t Pointer_Count(void** first, void** last) {
    return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(last) - reinterpret_cast<std::intptr_t>(first)) >> 3);
}
} // namespace

namespace leaf {
void* Copy_Indexed_References_OD(void*, void* first, void* last, void* destination) {
    auto* source = static_cast<Indexed_Reference*>(first);
    auto* end = static_cast<Indexed_Reference*>(last);
    auto* out = static_cast<Indexed_Reference*>(destination);
    while (source != end) {
        out->Index = source->Index;
        out->Reference = source->Reference;
        if (out->Reference) Add_Reference(out->Reference);
        ++source; ++out;
    }
    return out;
}
REIMPL_REPLACE(0x14012f350, leaf::Copy_Indexed_References_OD);

void* Find_Animation_By_Name_OD(void* self, const char* name) {
    auto* owner = static_cast<Asset_Manager*>(self);
    if (!name) return nullptr;
    char normalized[0x400];
    Normalize_Asset_Basename_BY(normalized, name);
    for (std::int32_t i = 0; i < owner->Animation_Count; ++i) {
        void* animation = owner->Animations[i];
        // alRawAnim/alQuantizedAnim (alAnim) slot 4: 14019f3f0, char*(this).
        const char* candidate = Slot<const char*(*)(void*)>(animation, 4)(animation);
        if (foundation::Compare_Case_Insensitive(normalized, candidate) == 0) return owner->Animations[i];
    }
    return nullptr;
}
REIMPL_REPLACE(0x140142f80, leaf::Find_Animation_By_Name_OD);

void* Find_Emitter_By_Name_OD(void* self, const char* name) {
    auto* owner = static_cast<Asset_Manager*>(self);
    if (!name) return nullptr;
    char normalized[0x400];
    Normalize_Asset_Basename_BY(normalized, name);
    for (std::int32_t i = 0; i < owner->Emitter_Count; ++i) {
        void* emitter = owner->Emitters[i];
        // alEmitter slot 6, 14013cab0 returns this+0xd8 (the name).
        const char* candidate = Slot<const char*(*)(void*)>(emitter, 6)(emitter);
        if (foundation::Compare_Case_Insensitive(normalized, candidate) == 0) return owner->Emitters[i];
    }
    return nullptr;
}
REIMPL_REPLACE(0x140143100, leaf::Find_Emitter_By_Name_OD);



std::uintptr_t End_Terrain_Crust_Effect_OD(void* self) {
    auto* renderer = static_cast<Terrain_Renderer*>(self);
    void* effect = renderer->Crust_Effect;
    // alShaderInstance implementations alD3dEffect (1401ae540/560) and alD3dEffectInstance
    // (14018b650/670) slots 10/11 read this only; RAX is residual/forwarded.
    Slot<std::uintptr_t(*)(void*)>(effect, 10)(effect);
    effect = renderer->Crust_Effect;
    return Slot<std::uintptr_t(*)(void*)>(effect, 11)(effect);
}
REIMPL_REPLACE(0x140193b10, leaf::End_Terrain_Crust_Effect_OD);



std::uint32_t Capture_Input_Context_OD(void* window) {
    return engine::ime::Capture_Context(window,*engine::ime::State_Alias<void*>(engine::ime::Shared_State().Borrowed_Context));
}
REIMPL_REPLACE(0x1401d4700, leaf::Capture_Input_Context_OD);



void Destroy_Global_Reference_List_OD() {engine::lua::Destroy_Result_Table_Pool();}
REIMPL_REPLACE(0x14024c170, leaf::Destroy_Global_Reference_List_OD);

bool Destroy_Texture_Rectangle_OD(void* self) {
    return engine::graphics::Destroy_Texture_Rect(self);
}
REIMPL_REPLACE(0x140260500, leaf::Destroy_Texture_Rectangle_OD);

void Mark_Linked_Object_Interfaces_Dirty_OD(void* self) {
    auto* owner = static_cast<Object_List_Owner*>(self);
    if (!owner->Enabled || *engine::modes::Manager_Field<std::uint8_t,0xb0>()) return;
    auto* sentinel = &owner->Sentinel;
    for (auto* link = sentinel->Next; link != sentinel; link = link->Next) {
        auto* member = link->Member;
        auto* object = member ? reinterpret_cast<Linked_Game_Object*>(static_cast<std::uint8_t*>(member) - offsetof(Linked_Game_Object, List_Member)) : nullptr;
        if (object && object->Visibility != -1) {
            // GameObjectClass / IRootClass slot 2: 140395ac0 (this, int32) -> interface.
            auto* result = Slot<Dirty_Interface*(*)(void*, std::int32_t)>(object, 2)(object, 0x18);
            if (result) result->Dirty = 1;
        }
    }
}
REIMPL_REPLACE(0x1402b3a30, leaf::Mark_Linked_Object_Interfaces_Dirty_OD);

void Clear_Diagnostics_Nodes_OD(void* self) {
    auto* manager = static_cast<Diagnostics_Manager*>(self);
    if (Pointer_Count(manager->Nodes, manager->Nodes_End)) {
        std::uint32_t index = 0;
        do {
            void* node = manager->Nodes[index];
            Remove_From_Six_Render_Lists_CE(manager->Render_Lists, node);
            // DrawTextClass slot 0, 14025b4e0 (constructed by 14025b070
            // in 140475c90): deleting destructor (this, uint32 flags) -> this.
            if (node) Slot<void*(*)(void*, std::uint32_t)>(node, 0)(node, 1);
            ++index;
        } while (index < Pointer_Count(manager->Nodes, manager->Nodes_End));
    }
    manager->Nodes_End = manager->Nodes;
    foundation::clear_identity_map(&manager->Nodes_By_Id);
}
REIMPL_REPLACE(0x140476440, leaf::Clear_Diagnostics_Nodes_OD);

std::uint64_t AITargetPerceptionNodeClass_Clear_Nodes_OD(void* self) {
    auto* listener = static_cast<Target_Listener*>(self);
    auto count = Pointer_Count(listener->Nodes, listener->Nodes_End);
    if (count) {
        std::uint32_t index = 0;
        do {
            void* node = listener->Nodes[index];
            // AIGoalTargetPerceptionFunctionNodeClass slot 1, 1404db060;
            // deleting destructor (this, uint64 flags) -> this.
            if (node) Slot<void*(*)(void*, std::uint64_t)>(node, 1)(node, 1);
            ++index;
            count = Pointer_Count(listener->Nodes, listener->Nodes_End);
        } while (index < count);
    }
    if (count) listener->Nodes_End = listener->Nodes;
    return count;
}
REIMPL_REPLACE(0x1404dfb60, leaf::AITargetPerceptionNodeClass_Clear_Nodes_OD);

void* Create_Tactical_AI_Manager_OD(std::int32_t player_id, void* owner) {
    if (player_id == -1 || !owner) return nullptr;
    void* storage = game_stl::Game_New(std::uint64_t{0x70});
    void* manager = storage ? Construct_Tactical_AI_Manager(storage) : nullptr;
    // TacticalAIManagerClass slot 10, 1405f55f0: (this, int32, owner) -> AL.
    // Preserve the original null-allocation dereference and failure leak.
    if (Slot<bool(*)(void*, std::int32_t, void*)>(manager, 10)(manager, player_id, owner)) return manager;
    return nullptr;
}
REIMPL_REPLACE(0x1405f5160, leaf::Create_Tactical_AI_Manager_OD);

void* Destroy_Debug_Tree_Item_OD(void* self) {
    auto* item = static_cast<Debug_Tree_Item*>(self);
    reimpl::use_original_vtable(item, 0x1408a8a08);
    game_stl::Tidy(&item->Name);
    Tidy_Reference_Vector_MC(&item->Children);
    if (item->Value) Release_Reference(item->Value);
    reimpl::use_original_vtable(item, 0x1407ff8b8);
    return reimpl::at<void>(0x1407ff8b8); // The final LEA explicitly leaves the vtable in RAX.
}
REIMPL_REPLACE(0x1405f5eb0, leaf::Destroy_Debug_Tree_Item_OD);

void StarshipLocomotorBehaviorClass_Reattach_OD(void* self, void* object) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Reattach_To_Object(static_cast<GameObjectClass*>(object));
    auto* ship = static_cast<Locomotor_Object*>(object);
    auto* position = ship->Position;
    if (!position) return;
    position->X = ship->X; position->Y = ship->Y; position->Z = ship->Z;
    auto* mode = ship->Owner->Mode;
    // GameModeClass slot 28, Galactic/Land/Space: 14017d070/14018ceb0/14018cec0.
    if (mode && mode->Get_Sub_Mode_Type() == game::SubGameModeType::Space) {
        position->Z = position->Z + 0.0f;
        position->Y = position->Y + 0.0f;
        position->X = position->X + 10.0f; // .rdata 140805898
    }
}
REIMPL_REPLACE(0x140623620, leaf::StarshipLocomotorBehaviorClass_Reattach_OD);

bool Fogged_Planet_Unit_Is_Visible_OD(void* self) {
    const auto* evaluator = static_cast<Fogged_Evaluator*>(self);
    auto* mode = game::Active_Game_Mode();
    const auto type = mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    std::uint8_t fog = 0;
    switch (type) {
        case 0: fog = engine::config::AI_Uses_Fog_Of_War(0); break;
        case 1: fog = engine::config::AI_Uses_Fog_Of_War(1); break;
        case 2: fog = engine::config::AI_Uses_Fog_Of_War(2); break;
        default: break;
    }
    return evaluator->Revealed != 0 || fog == 0;
}
REIMPL_REPLACE(0x140660f80, leaf::Fogged_Planet_Unit_Is_Visible_OD);

void* Copy_Weighted_References_OD(void*, void* first, void* last, void* destination) {
    auto* source = static_cast<Weighted_Reference*>(first);
    auto* end = static_cast<Weighted_Reference*>(last);
    auto* out = static_cast<Weighted_Reference*>(destination);
    while (source != end) {
        out->Reference = source->Reference;
        if (out->Reference) Add_Reference(out->Reference);
        // Read the weight after AddRef, as in 1406a44ac (overlap/callback ordering).
        out->Weight_Bits = source->Weight_Bits;
        ++out; ++source;
    }
    return out;
}
REIMPL_REPLACE(0x1406a4460, leaf::Copy_Weighted_References_OD);

bool Evaluate_Planet_Force_Type_Value_OD(void* self, void* argument, double* result) {
    auto* evaluator = static_cast<Planet_Force_Evaluator*>(self);
    if (!evaluator->Planet) return false;
    *result = 0.0;
    auto* context = static_cast<Perception_Argument*>(argument)->Context;
    // PlanetEnemyForcePerceptualEvaluatorClass slot 11, 1406de1f0,
    // and PlanetFriendlyForcePerceptualEvaluatorClass slot 11, 1406de210:
    // (this, planet, player) -> AL via 14039a4e0/14039a2c0 respectively.
    const bool matches = Slot<bool(*)(void*, void*, void*)>(self, 11)(self, evaluator->Planet, context->Player);
    if (matches) {
        auto* type = evaluator->Planet->Type;
        if (!type) return false;
        if (type->Value_Type) {
            const float value = Get_Type_Scaled_Value_MC(type->Value_Type);
            *result = static_cast<double>(value) + *result;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1406dc1c0, leaf::Evaluate_Planet_Force_Type_Value_OD);
} // namespace leaf

namespace engine::ai {
bool Planet_Callback_6dc1c0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Planet_Force_Type_Value_OD(self,context,const_cast<double*>(output)))!=0;}
}
