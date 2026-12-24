#include <cstdio>
#include "game/config/game_constants.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/render/scene2d.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/effect_records.hpp"
// Indirect-call recovery group ns. See REPORT.txt for unresolved receivers.
#include "core/hook.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "game/collision/collision_common.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstring>
#include <cstddef>
#include <cstdint>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}
// alD3dTexture2D/TextureCube: native resource set by 14018d9f0/140199320.
template<class T> struct TextureResource {
    std::uint8_t Padding[0x78];
    T* Resource;
};
static_assert(offsetof(TextureResource<IDirect3DTexture9>, Resource) == 0x78);
static_assert(offsetof(TextureResource<IDirect3DCubeTexture9>, Resource) == 0x78);
// alD3dEffect::EffectTex: string destroyed at +8, alTexture reference at +0.
struct EffectTex {
    void* Texture;
    game_stl::String Name;
};
static_assert(offsetof(EffectTex, Texture) == 0);
static_assert(offsetof(EffectTex, Name) == 8);
// alRenderable: CullObjectClass is its +0x20 subobject; mask is +0x34.
// RTTI classes.md and alSimpleScene::slot8 (1401b33b0) establish the base.
struct Renderable {
    std::uint8_t Prefix[0x20];
    std::uint8_t CullObject[0x10];
    std::uint32_t Flags;
    std::uint32_t Mask;
};
static_assert(offsetof(Renderable, CullObject) == 0x20);
static_assert(offsetof(Renderable, Mask) == 0x34);
struct RenderQuery {
    std::uint8_t Padding[0x1c];
    std::uint32_t Mask;
};
static_assert(offsetof(RenderQuery, Mask) == 0x1c);
// Query chain nodes, as traversed in 1401b3f00 after 14020e9f0.
struct QueryNode {
    void* Unused;
    void* CullObject;
    void* Unused10;
    QueryNode* Next;
};
static_assert(offsetof(QueryNode, CullObject) == 8);
static_assert(offsetof(QueryNode, Next) == 0x18);
struct QueryChain {
    void* Unused;
    QueryNode* First;
};
static_assert(offsetof(QueryChain, First) == 8);
// LuaScriptWrapper (140257d00 constructor): SignalListenerClass at +0x28,
// held LuaScriptClass at +0x38. The secondary base is reset before unlinking.
struct ScriptWrapper {
    std::uint8_t Prefix[0x28];
    void* ListenerVtable;
    void* ListenerChain;
    void* Script;
};
static_assert(offsetof(ScriptWrapper, ListenerVtable) == 0x28);
static_assert(offsetof(ScriptWrapper, Script) == 0x38);
// Difficulty settings owner, original name unknown; read/written by 14027bf00.
struct DifficultySettings {
    std::uint8_t Prefix[0x18];
    std::uint32_t Value;
    std::uint8_t Padding[0xb090 - 0x1c];
    std::int32_t Current;
    std::uint32_t Tactical;
    std::uint32_t Galactic;
};
static_assert(offsetof(DifficultySettings, Value) == 0x18);
static_assert(offsetof(DifficultySettings, Current) == 0xb090);
static_assert(offsetof(DifficultySettings, Tactical) == 0xb094);
static_assert(offsetof(DifficultySettings, Galactic) == 0xb098);
// Object manager's intrusive list at +0x178; GameObjectClass's member at +0x18.
struct ObjectManager {
    std::uint8_t Padding[0x178];
    std::uint8_t Objects[0x40];
};
static_assert(offsetof(ObjectManager, Objects) == 0x178);
struct ManagedObject {
    std::uint8_t Padding[0x18];
    std::uint8_t Membership[0x10];
};
static_assert(offsetof(ManagedObject, Membership) == 0x18);
// Fade state initialized by 14044ce30: +0x38 is a FillRectClass (140268200).
struct FadeState {
    std::uint8_t Initialized;
    std::uint8_t Unused01;
    std::uint8_t Attached;
    std::uint8_t Padding03[9];
    std::uint8_t Faded;
    std::uint8_t Padding0d[0x1b];
    void* Parent;
    void* Unused30;
    void* Rectangle;
};
static_assert(offsetof(FadeState, Initialized) == 0);
static_assert(offsetof(FadeState, Attached) == 2);
static_assert(offsetof(FadeState, Faded) == 0xc);
static_assert(offsetof(FadeState, Parent) == 0x28);
static_assert(offsetof(FadeState, Rectangle) == 0x38);
struct DifficultyEvent {
    std::uint8_t Padding[0x360];
    std::int32_t Difficulty;
};
static_assert(offsetof(DifficultyEvent, Difficulty) == 0x360);
// HeroClashManagerClass: constructor 14056c2b0; list of HeroClashInterface*.
struct ClashNode {
    ClashNode* Next;
    ClashNode* Prev;
    void* Clash;
};
static_assert(offsetof(ClashNode, Next) == 0);
static_assert(offsetof(ClashNode, Clash) == 0x10);
struct ClashManager {
    void* Vtable;
    ClashNode* Head;
};
static_assert(offsetof(ClashManager, Head) == 8);
// XML factory objects: the reference-count subobject is at +8, demonstrated
// by the AddRef in 140515e80 and Release in 140516c40 (database case 0x38).
struct XmlReference {
    void* XmlVtable;
    void* ReferenceVtable;
};
static_assert(offsetof(XmlReference, ReferenceVtable) == 8);
// CollisionClass: pointer vector +0x40 and delayed update tick +0x70.
struct CollisionState {
    std::uint8_t Padding[0x40];
    void** First;
    void** Last;
    std::uint8_t Padding50[0x20];
    std::uint32_t UpdateTick;
};
static_assert(offsetof(CollisionState, First) == 0x40);
static_assert(offsetof(CollisionState, Last) == 0x48);
static_assert(offsetof(CollisionState, UpdateTick) == 0x70);
// GameObjectPerceptualEvaluatorClass family: target at +0x98.
struct ObjectEvaluator {
    std::uint8_t Padding[0x98];
    void* Object;
};
static_assert(offsetof(ObjectEvaluator, Object) == 0x98);
// Evaluator's TaskForceDefinitionClass pointer vector (14066eec0 adds refs).
struct TaskForceVector {
    std::uint8_t Padding[0x28];
    void** First;
    void** Last;
};
static_assert(offsetof(TaskForceVector, First) == 0x28);
static_assert(offsetof(TaskForceVector, Last) == 0x30);

// SignalListClass constructed in 1402406c0 has RefCountClass at +0x48.
struct SignalList {
    std::uint8_t Padding[0x48];
    void* ReferenceVtable;
};
static_assert(offsetof(SignalList, ReferenceVtable) == 0x48);
struct SignalNode {
    SignalNode* Next;
    SignalNode* Prev;
    std::uint64_t Key;
    SignalList* Value;
};
static_assert(sizeof(SignalNode) == 0x20);
static_assert(offsetof(SignalNode, Next) == 0);
static_assert(offsetof(SignalNode, Prev) == 8);
static_assert(offsetof(SignalNode, Value) == 0x18);
// GameObjectClass's model/renderable field, read by 1404b7f90.
struct ModelObject {
    std::uint8_t Padding[0x2a0];
    game::ModelHierarchyOwner* Renderable;
};
static_assert(offsetof(ModelObject, Renderable) == 0x2a0);
// GameModeClass +0x30, set by 14035e560 to a land/space retreat coordinator.
struct RetreatMode {
    std::uint8_t Padding[0x30];
    void* Coordinator;
};
static_assert(offsetof(RetreatMode, Coordinator) == 0x30);
struct RetreatPlayer {
    std::uint8_t Padding[0x4c];
    std::int32_t Id;
};
static_assert(offsetof(RetreatPlayer, Id) == 0x4c);
struct PlayerEvaluator {
    std::uint8_t Padding[0x98];
    RetreatPlayer* Player;
};
static_assert(offsetof(PlayerEvaluator, Player) == 0x98);

std::uint32_t Query_Registry_String(void* key, const char* name, char* output,
                                   std::uint32_t capacity, const char* fallback) {
    using Query = LSTATUS (WINAPI*)(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
    DWORD type;
    DWORD bytes = capacity;
    // Preserve the original inverted status check, including its fallback copy
    // on error and E_FAIL on ERROR_SUCCESS.
    if ((*reimpl::at<Query>(reimpl::Import::ADVAPI32_RegQueryValueExA))(static_cast<HKEY>(key), name, nullptr,
            &type, reinterpret_cast<LPBYTE>(output), &bytes) == 0) return 0x80004005u;
    reimpl::call<char*>(0x140783a84, output, fallback, static_cast<std::uint64_t>(capacity));
    output[static_cast<std::uint32_t>(capacity - 1)] = 0;
    return type == REG_SZ ? 0u : 0x80004005u;
}
std::uintptr_t Set_Fade(FadeState* state, std::int32_t alpha, std::uint8_t faded) {
    if (!state->Initialized) return 0;
    leaf::Remove_From_Six_Render_Lists_CE(state->Parent, state->Rectangle);
    state->Attached = 0;
    // FillRectClass slot 5, inherited DrawPrimitiveClass::Set_Color,
    // 14026f7d0: (this, const float[4]); every path returns in RAX, not XMM0.
    using SetColor = std::uintptr_t (*)(void*, const float*);
    auto set_color = Slot<SetColor>(state->Rectangle, 5);
    float color[4]; // rsp+0x30 to rsp+0x40 in the original 0x40-byte frame.
    using MakeColor = float* (*)(float*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    auto* result = engine::graphics::Color_Constructor<MakeColor>(color, 0, 0, 0, alpha);
    set_color(state->Rectangle, result);
    tiny::Do_Nothing(); // 1401f9440: trivial color destructor.
    // 14025c2b0 leaves the backing-array pointer in RAX after insertion.
    auto& layer=static_cast<engine::graphics::Scene2D*>(state->Parent)->Layers[2];
    foundation::append_trivial_vector(&layer,state->Rectangle);
    std::memcpy(static_cast<unsigned char*>(state->Rectangle)+0x38,&state->Parent,sizeof(void*));
    const auto result_value=reinterpret_cast<std::uintptr_t>(layer.Vector);
    state->Attached = 1;
    state->Faded = faded;
    return result_value;
}
// ServicedAISystemClass slot 5: 14064c350 and overrides 1404df230,
// 1404e28e0, 140526280, 140588c30, 1406ca450, 1406b9350, 1406ba6e0,
// 1406bb2d0, 1406bc090. PerceptualEvaluatorClass slot 7: 14064e0f0,
// 14064e030, 1406d8120, 140661000, 14066ccd0, 14072fa10, 1406e0e70,
// 1406def90, 1406df860, 1406e3fd0. All consume this and reader, result AL.
std::uint32_t Load_Chunks(void* self, ChunkReaderClass* reader, std::size_t slot) {
    std::uint32_t success = 1;
    while (reader->Open_Chunk()) {
        using Load = std::uint8_t (*)(void*, ChunkReaderClass*);
        if (Slot<Load>(self, slot)(self, reader) == 0) {
            std::fprintf(stderr,"Fork AI chunk rejected: slot=%llu chunk=%u\n",
                static_cast<unsigned long long>(slot),unsigned(reader->Cur_Chunk_Id()));
            success = 0;
        }
        reader->Close_Chunk();
    }
    return success;
}
bool Query_Object_Ratio(void* self, double* output, bool alternate) {
    auto* evaluator = static_cast<ObjectEvaluator*>(self);
    if (!evaluator->Object) return false;
    // GameObjectClass primary slot 2, Get_Interface(3), implementation
    // 140395ac0: (GameObjectClass*, int32) -> pointer, as RootClass declares.
    using QueryInterface = void* (*)(void*, std::int32_t);
    void* part = Slot<QueryInterface>(evaluator->Object, 2)(evaluator->Object, 3);
    const std::uint32_t raw = alternate
        ? tiny::Get_Dword_Through_Second<0xb8, 0x148>(part, evaluator->Object)
        : tiny::Get_Dword_Through_Second<0xb8, 0x130>(part, evaluator->Object);
    const double numerator = static_cast<double>(static_cast<std::int32_t>(raw));
    *output = numerator;
    const auto denominator = *engine::config::Game_Constants_Offset<std::uint32_t>(alternate ? 0xf4 : 0xf8);
    *output = numerator / static_cast<double>(denominator);
    return true;
}
} // namespace

namespace leaf {
std::uint32_t Registry_Read_String_NS(void* key, const char* name, char* output, std::uint32_t capacity, const char* fallback) {
    return Query_Registry_String(key, name, output, capacity, fallback);
}
REIMPL_REPLACE(0x1401a7120, leaf::Registry_Read_String_NS);
std::uint32_t Registry_Read_String_Alternate_NS(void* key, const char* name, char* output, std::uint32_t capacity, const char* fallback) {
    return Query_Registry_String(key, name, output, capacity, fallback);
}
REIMPL_REPLACE(0x1401a71a0, leaf::Registry_Read_String_Alternate_NS);
std::uintptr_t alD3dEffect_Destroy_Texture_Record_NS(void* self) {
    return engine::graphics::Destroy_Effect_Texture_Record(self);
}
REIMPL_REPLACE(0x1401b12f0, leaf::alD3dEffect_Destroy_Texture_Record_NS);
std::uintptr_t alSimpleScene_Render_Query_NS(void*, void* context, const void* planes, void* query) {return engine::graphics::Queue_Cull_Frustum_Objects(nullptr,context,planes,query);}
void* LuaScriptWrapper_Delete_NS(void* self, std::uint32_t flags) {
    auto* wrapper = static_cast<ScriptWrapper*>(self);
    engine::lua::Install_Script_Proxy_Tables(self);
    Remove_Resource_Token_CU(self);
    if (wrapper->Script) {
        // LuaScriptClass slot 1, RefCountClass::Release (1401f92c0).
        using Release = std::uint32_t (*)(void*);
        Slot<Release>(wrapper->Script, 1)(wrapper->Script);
    }
    engine::lua::Install_Script_Proxy_Listener_Base(&wrapper->ListenerVtable);
    reinterpret_cast<MultiLinkedListMember*>(&wrapper->ListenerVtable)->Unlink_All();
    Destroy_Lua_User_Var_LT(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x50);
    return self;
}
REIMPL_REPLACE(0x140257f80, leaf::LuaScriptWrapper_Delete_NS);
std::uint32_t Set_Mode_Difficulty_NS(void* self, std::uint32_t tactical, std::uint32_t galactic) {
    auto* settings = static_cast<DifficultySettings*>(self);
    if (tactical <= 4) settings->Tactical = tactical;
    if (galactic <= 4) settings->Galactic = galactic;
    auto* mode = game::Active_Game_Mode();
    if (!mode || *engine::modes::Manager_Field<std::uint8_t,0x1e4>()) return 0;
    // GameModeClass slot 28, shared declaration and concrete overrides:
    // galactic 14017d070, land 14018ceb0, space 14018cec0.
    const auto kind = mode->Get_Sub_Mode_Type();
    if (kind == game::SubGameModeType::Galactic) settings->Current = settings->Galactic;
    else if (kind == game::SubGameModeType::Land || kind == game::SubGameModeType::Space)
        settings->Current = settings->Tactical;
    settings->Value = engine::simulation::Game_Speed_Frequency(settings->Current);
    return settings->Value;
}
REIMPL_REPLACE(0x14027bf00, leaf::Set_Mode_Difficulty_NS);
bool Remove_Managed_Game_Object_NS(void* self, void* object) {
    if (!object) return false;
    auto* manager = static_cast<ObjectManager*>(self);
    auto* member = static_cast<ManagedObject*>(object);
    if (!Value_List_Contains(manager->Objects, member->Membership)) return false;
    if (Detach_Intrusive_Membership_BP(manager->Objects, member->Membership)) {
        // GameObjectClass primary slot 1, RootClass::Release 140340890.
        using Release = std::uint32_t (*)(void*);
        Slot<Release>(object, 1)(object);
    }
    return true;
}
REIMPL_REPLACE(0x1402b69b0, leaf::Remove_Managed_Game_Object_NS);
std::uintptr_t Fade_To_Clear_NS(void* self) { return Set_Fade(static_cast<FadeState*>(self), 0, 1); }
REIMPL_REPLACE(0x14044ca50, leaf::Fade_To_Clear_NS);
std::uintptr_t Fade_To_Black_NS(void* self) { return Set_Fade(static_cast<FadeState*>(self), 255, 0); }
REIMPL_REPLACE(0x14044cad0, leaf::Fade_To_Black_NS);
std::uintptr_t StoryEventDifficulty_Set_Parameter_NS(void* self, std::int32_t index, const void* parameters) {
    if (index != 0) return 0;
    auto* event = static_cast<DifficultyEvent*>(self);
    const auto* name = *static_cast<const game_stl::String* const*>(parameters);
    // EnumConversionClass<DifficultyLevelType> slot 4, 1401dc260 -> 1401dc270:
    // (this, const game string*, int32*) -> bool.
    const bool found = game::Difficulty_Level_Types()->String_To_Enum(name, &event->Difficulty);
    if (found) return 1;
    name = *static_cast<const game_stl::String* const*>(parameters);
    return Story_Log_Printf_NL("WARNING!  Difficulty level %s unrecognized!\015\012", name->c_str());
}
REIMPL_REPLACE(0x1404652f0, leaf::StoryEventDifficulty_Set_Parameter_NS);
std::uintptr_t Clear_XML_Reference_Vector_NS(void* self) {
    auto* vector = static_cast<game_stl::Vector<XmlReference*>*>(self);
    auto* last = vector->Last;
    if (vector->First == last) { vector->Last = vector->First; return 0; }
    for (auto* it = vector->First; it != last; ++it) {
        if (*it) {
            // RefCountClass subobject slot 1 (1401f92c0), at object+8.
            using Release = std::uint32_t (*)(void*);
            void* reference = &(*it)->ReferenceVtable;
            Slot<Release>(reference, 1)(reference);
            *it=nullptr;
        }
    }
    vector->Last = vector->First;
    return reinterpret_cast<std::uintptr_t>(vector->First);
}
REIMPL_REPLACE(0x14051f5a0, leaf::Clear_XML_Reference_Vector_NS);
void* HeroClashManager_Find_Object_NS(void* self, void* object) {
    auto* manager = static_cast<ClashManager*>(self);
    for (auto* node = manager->Head->Next; node != manager->Head; node = node->Next) {
        void* clash = node->Clash;
        // HeroClashInterface slot 3: ActionDriven 1406ab490 / Melee 1406ac920;
        // both (this, GameObjectClass*) -> bool, compare AL to exactly one.
        using Contains = std::uint8_t (*)(void*, void*);
        if (clash && Slot<Contains>(clash, 3)(clash, object) == 1) return clash;
    }
    return nullptr;
}
REIMPL_REPLACE(0x14056c720, leaf::HeroClashManager_Find_Object_NS);
std::uintptr_t Collision_Notify_Object_NS(void* self, void* object) {
    if (!object) return 0;
    auto* state = static_cast<CollisionState*>(self);
    auto* last = state->Last;
    for (auto* it = state->First; it != last; ++it) {
        if (*it == object) {
            void* peer = collision::Collision_Select_Peer(self, object);
            // CollisionClass slot 15: MovingVsMoving 140680ef0, base and
            // other concrete classes 14013b7d0; (this, GameObject*) -> AL.
            using Notify = std::uintptr_t (*)(void*, void*);
            auto result = Slot<Notify>(self, 15)(self, peer);
            if (static_cast<std::uint8_t>(result)) {
                result = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>() + 2u;
                state->UpdateTick = static_cast<std::uint32_t>(result);
            }
            return result;
        }
    }
    return reinterpret_cast<std::uintptr_t>(last);
}
REIMPL_REPLACE(0x1405c7cb0, leaf::Collision_Notify_Object_NS);
std::uint32_t ServicedAISystem_Load_Chunks_NS(void* self, void* reader) {
    return Load_Chunks(self, static_cast<ChunkReaderClass*>(reader), 5);
}
REIMPL_REPLACE(0x14064c2e0, leaf::ServicedAISystem_Load_Chunks_NS);
std::uint32_t PerceptualEvaluator_Load_Chunks_NS(void* self, void* reader) {
    return Load_Chunks(self, static_cast<ChunkReaderClass*>(reader), 7);
}
REIMPL_REPLACE(0x14064dd50, leaf::PerceptualEvaluator_Load_Chunks_NS);
bool ObjectEvaluator_Query_Ratio_130_NS(void* self, void*, double* output) {
    return Query_Object_Ratio(self, output, false);
}
REIMPL_REPLACE(0x14065c1a0, leaf::ObjectEvaluator_Query_Ratio_130_NS);
bool ObjectEvaluator_Query_Ratio_148_NS(void* self, void*, double* output) {
    return Query_Object_Ratio(self, output, true);
}
REIMPL_REPLACE(0x14065ea30, leaf::ObjectEvaluator_Query_Ratio_148_NS);
std::uintptr_t Clear_Task_Force_Definitions_NS(void* self) {
    auto* vector = static_cast<TaskForceVector*>(self);
    auto* last = vector->Last;
    if (vector->First == last) { vector->Last = vector->First; return 0; }
    for (auto* it = vector->First; it != last; ++it) {
        // TaskForceDefinitionClass slot 1, 1401f92c0 (RefCountClass::Release).
        using Release = std::uint32_t (*)(void*);
        if (*it) Slot<Release>(*it, 1)(*it);
    }
    vector->Last = vector->First;
    return reinterpret_cast<std::uintptr_t>(vector->First);
}
REIMPL_REPLACE(0x14066ef30, leaf::Clear_Task_Force_Definitions_NS);
void Destroy_Signal_Map_Nodes_NS(void* self) {
    auto** head = static_cast<SignalNode**>(self);
    (*head)->Prev->Next = nullptr;
    for (auto* node = (*head)->Next; node;) {
        auto* next = node->Next;
        if (node->Value) {
            // SignalListClass secondary RefCountClass slot 1, 1401f92c0.
            using Release = std::uint32_t (*)(void*);
            void* reference = &node->Value->ReferenceVtable;
            Slot<Release>(reference, 1)(reference);
        }
        game_stl::Game_Delete(node, 0x20);
        node = next;
    }
    game_stl::Game_Delete(*head, 0x20);
}
REIMPL_REPLACE(0x1402415e0, leaf::Destroy_Signal_Map_Nodes_NS);
void* Find_Object_Emitter_NS(void* self) {
    auto* object = *static_cast<ModelObject**>(self);
    if (!object || !object->Renderable) return nullptr;
    // 140264a30 is the recovered +0x48 getter; reuse the native field getter.
    using GetModel = void* (*)(void*);
    auto* model = static_cast<game::RenderTypeObject*>(
        reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object->Renderable)));
    if (!model) return nullptr;
    // alObject slot 4, shared model_hierarchy.hpp declaration; alEmitter
    // implementation 14013cac0 returns descriptor 140a124d8, parent +8.
    for (auto* type = model->VTable->Get_Type(model); type; type = type->Parent) {
        if (type == engine::graphics::Emitter_Type<game::RenderTypeDescriptor>()) return model;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1404b7f90, leaf::Find_Object_Emitter_NS);
bool PlayerEvaluator_Can_Retreat_NS(void* self, void*, double* output) {
    auto* evaluator = static_cast<PlayerEvaluator*>(self);
    if (!evaluator->Player) return false;
    auto* mode = *engine::modes::Manager_Field<RetreatMode*,0x38>();
    void* coordinator = mode->Coordinator;
    if (!coordinator) return false;
    // RetreatCoordinatorClass slot 9, Land 1405354d0 / Space 1405334e0:
    // (this, int32 player_id) -> integer status in EAX; no XMM return.
    using Status = std::uint32_t (*)(void*, std::int32_t);
    const auto status = Slot<Status>(coordinator, 9)(coordinator, evaluator->Player->Id);
    *output = status == 0 ? 1.0 : 0.0; // 140854f30 = IEEE double 1.0.
    return true;
}
REIMPL_REPLACE(0x140734fc0, leaf::PlayerEvaluator_Can_Retreat_NS);
} // namespace leaf

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65c1a0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::ObjectEvaluator_Query_Ratio_130_NS(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65ea30(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::ObjectEvaluator_Query_Ratio_148_NS(self,context,const_cast<double*>(output)))!=0;}
}
