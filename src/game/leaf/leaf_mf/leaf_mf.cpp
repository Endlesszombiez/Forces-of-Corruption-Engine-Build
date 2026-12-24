#include "game/simulation/auto_resolve.hpp"
#include "game/modes/manager.hpp"
#include "game/render/scene.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/render_state.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_state.hpp"
// Indirect-call recoveries, group mf. Descriptive names are used where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_mf.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_fc/leaf_api_fc.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
// Layouts are limited to fields accessed in the assigned disassembly.
struct Terrain {
    std::uint8_t BeforeRenderer[0xd8]; void* Renderer;
    std::uint8_t BeforeVelocity[0x2c]; float VelocityX, VelocityY, VelocityZ;
    float PositionX, PositionY, PositionZ;
    std::uint8_t BeforeAge[0x1bc]; float Age;
};
static_assert(offsetof(Terrain, Renderer)==0xd8);
static_assert(offsetof(Terrain, VelocityX)==0x10c);
static_assert(offsetof(Terrain, VelocityY)==0x110);
static_assert(offsetof(Terrain, VelocityZ)==0x114);
static_assert(offsetof(Terrain, PositionX)==0x118);
static_assert(offsetof(Terrain, PositionY)==0x11c);
static_assert(offsetof(Terrain, PositionZ)==0x120);
static_assert(offsetof(Terrain, Age)==0x2e0);
struct TerrainLists { std::uint8_t BeforeDecals[0x128]; std::uint8_t Decals[0x90]; std::uint8_t Renderables[1]; };
static_assert(offsetof(TerrainLists, Decals)==0x128);
static_assert(offsetof(TerrainLists, Renderables)==0x1b8);
struct Renderable { void* VTable; std::uint8_t BeforeMembership[8]; std::uint8_t Membership[1]; };
static_assert(offsetof(Renderable, Membership)==0x10);
// alD3dEffect::Load (1401ae720) passes &Effect to D3DXCreateEffect.
struct EffectOwner { std::uint8_t BeforeEffect[0x68]; void* Effect; };
static_assert(offsetof(EffectOwner, Effect)==0x68);
struct EffectParam { void* VTable; const char* Handle; };
static_assert(offsetof(EffectParam, Handle)==8);
// ID3DXBaseEffect slots 30 SetFloat and 34 SetVector (inherited by ID3DXEffect).
using SetFloat = HRESULT (*)(void*, const char*, float);
using SetVector = HRESULT (*)(void*, const char*, const void*);
struct XmlError { std::uint8_t BeforeFilename[0x10]; game_stl::String Filename; };
static_assert(offsetof(XmlError, Filename)==0x10);
struct LockedPair { void* First; void* Second; CRITICAL_SECTION Lock; };
static_assert(offsetof(LockedPair, First)==0);
static_assert(offsetof(LockedPair, Second)==8);
static_assert(offsetof(LockedPair, Lock)==0x10);
struct MembershipOwner { std::uint8_t BeforeMembers[0xe8]; std::uint8_t Members[1]; };
static_assert(offsetof(MembershipOwner, Members)==0xe8);
struct MemberObject { std::uint8_t BeforeMembership[0x18]; std::uint8_t Membership[1]; };
static_assert(offsetof(MemberObject, Membership)==0x18);
// 14030ae50 constructs each of these scenes with 140272100 (RtsSceneClass).
struct SceneOwner { std::uint8_t BeforeScenes[0xfb8]; void* Normal; void* NormalCamera; void* Alternate; void* AlternateCamera; void* Overlay; };
static_assert(offsetof(SceneOwner, Normal)==0xfb8);
static_assert(offsetof(SceneOwner, Alternate)==0xfc8);
static_assert(offsetof(SceneOwner, Overlay)==0xfd8);
// 1403564e0 constructs Scene with 1401b2660, alSimpleScene (vtable 14081dd10).
struct Preview { void* Records; std::uint8_t BeforeScene[0x130]; void* Scene; std::uint8_t BeforeState[0x3a8]; std::uint32_t State; };
static_assert(offsetof(Preview, Records)==0);
static_assert(offsetof(Preview, Scene)==0x138);
static_assert(offsetof(Preview, State)==0x4e8);
// LandModeClass: 1403b8950 constructs Scene with 140272100, RtsSceneClass.
struct LandMode { std::uint8_t BeforeScene[0x328]; void* Scene; };
static_assert(offsetof(LandMode, Scene)==0x328);
struct Withdrawal { std::uint8_t BeforePlayer[0x24]; std::int32_t Player; };
static_assert(offsetof(Withdrawal, Player)==0x24);
struct TaskForce { std::uint8_t BeforePlan[0xf0]; void* Plan; };
static_assert(offsetof(TaskForce, Plan)==0xf0);
struct Player { std::uint8_t BeforeId[0x4c]; std::int32_t Id; };
static_assert(offsetof(Player, Id)==0x4c);
// PlanBehaviorClass ctor 1405f6870: RefCountClass subobject at +0x10.
struct PlanBehavior { std::uint8_t BeforeReference[0x10]; std::uint8_t Reference[1]; };
static_assert(offsetof(PlanBehavior, Reference)==0x10);
}

namespace leaf {
void Unload_Save_Library_MF(void* self) {
    auto& module=*reimpl::at<HMODULE>(0x140a61a70);
    if(module) {
        (*reimpl::at<decltype(&FreeLibrary)>(reimpl::Import::KERNEL32_FreeLibrary))(module);
        module=nullptr;
        *reimpl::at<std::uintptr_t>(0x140a61a78)=0;
    }
    // DynamicVectorClass<SaveGameStruct> destructor; no public declaration.
    reimpl::original<void (*)(void*)>(0x1400581c0)(self);
}
REIMPL_REPLACE(0x140052870, leaf::Unload_Save_Library_MF);

std::uintptr_t Advance_Terrain_MF(void* self, float delta) {
 return engine::graphics::Advance_Scene_Terrain(self,delta);
}

std::uintptr_t Remove_Terrain_Decal_MF(void* self, void* decal) {
    void* key=decal;
    if(!Remove_First_Vector_Pointer_BV(static_cast<TerrainLists*>(self)->Decals,&key)) return 0;
    // alTerrainDecal slot 1 = RefCountClass::Release, 1401f92c0 (uint32).
    using Fn=std::uint32_t (*)(void*);
    return (*static_cast<Fn**>(decal))[1](decal);
}
REIMPL_REPLACE(0x1401370f0, leaf::Remove_Terrain_Decal_MF);

std::uint32_t Detach_Terrain_Renderable_MF(void* self, void* object) {
    auto* r=static_cast<Renderable*>(object);
    Detach_Intrusive_Membership_BP(static_cast<TerrainLists*>(self)->Renderables,r ? r->Membership : nullptr);
    // alRenderable slot 1, 1401f92c0; all its refcount implementations agree.
    using Fn=std::uint32_t (*)(void*);
    return (*static_cast<Fn**>(object))[1](object);
}
REIMPL_REPLACE(0x140137350, leaf::Detach_Terrain_Renderable_MF);





std::uint32_t Create_Vertex_Buffer_MF(std::uint32_t length, std::uint32_t usage, std::uint32_t format, std::uint32_t pool, void* out) {
    return static_cast<std::uint32_t>((*engine::graphics::Device_Field<IDirect3DDevice9*>())->CreateVertexBuffer(length,usage,format,static_cast<D3DPOOL>(pool),static_cast<IDirect3DVertexBuffer9**>(out),nullptr));
}
REIMPL_REPLACE(0x140177f50, leaf::Create_Vertex_Buffer_MF);

std::uint32_t Set_Registry_Binary16_MF(void* key, const char* name, const void* data) {
    const LSTATUS result=(*reimpl::at<decltype(&RegSetValueExA)>(reimpl::Import::ADVAPI32_RegSetValueExA))(static_cast<HKEY>(key),name,0,REG_BINARY,static_cast<const BYTE*>(data),16);
    return result==0 ? 0u : 0x80004005u;
}
REIMPL_REPLACE(0x1401a7090, leaf::Set_Registry_Binary16_MF);

std::uint32_t alD3dEyePosParam_Apply_MF(void* self, void* owner) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Eye_Position,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),owner);
}
// Registered by render/effect_bindings.cpp.

std::uint32_t alD3dTimeParam_Apply_MF(void* self, void* owner) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Time,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),owner);
}
// Registered by render/effect_bindings.cpp.

std::uint32_t alD3dDistanceFadeParam_Apply_MF(void* self, void* owner) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Distance_Fade,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),owner);
}
// Registered by render/effect_bindings.cpp.

std::uint32_t alD3dShadowExtrusionParam_Apply_MF(void* self, void* owner) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Shadow_Distance,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),owner);
}
// Registered by render/effect_bindings.cpp.

std::int32_t Show_Xml_Parse_Error_MF(void* self, const char* error) {
    char buffer[0x100];
    auto& filename=static_cast<XmlError*>(self)->Filename;
    Format_Narrow_Unbounded_Flagged_IY(buffer,"xml parse error - File %s: %s\012",filename.c_str(),error);
    return (*reimpl::at<decltype(&MessageBoxA)>(reimpl::Import::USER32_MessageBoxA))(nullptr,buffer,reimpl::at<const char>(0x140855640),MB_ICONHAND);
}
REIMPL_REPLACE(0x14023abb0, leaf::Show_Xml_Parse_Error_MF);



std::uintptr_t Detach_Game_Object_MF(void* self, void* object) {
    if(!object) return 0;
    void* result=Detach_Intrusive_Membership_BP(static_cast<MembershipOwner*>(self)->Members,static_cast<MemberObject*>(object)->Membership);
    if(!result) return 0;
    // GameObjectClass primary slot 1, 140340890 -> RefCountClass::Release.
    using Fn=std::uint32_t (*)(void*);
    return (*static_cast<Fn**>(object))[1](object);
}
REIMPL_REPLACE(0x1402b6890, leaf::Detach_Game_Object_MF);

std::uintptr_t Add_To_Selected_Scene_MF(void* self, void* object, std::uintptr_t alternate, std::uintptr_t overlay) {
    auto* owner=static_cast<SceneOwner*>(self);
    void* scene=static_cast<std::uint8_t>(overlay) ? owner->Overlay : static_cast<std::uint8_t>(alternate) ? owner->Alternate : owner->Normal;
    if(!scene) return 0;
    // RtsSceneClass slot 5 (140266c80) reads only self and object; residual rax.
    using Fn=std::uintptr_t (*)(void*,void*);
    return (*static_cast<Fn**>(scene))[5](scene,object);
}
REIMPL_REPLACE(0x1402de6d0, leaf::Add_To_Selected_Scene_MF);

std::uintptr_t Render_Preview_MF(void* self) {
    auto* p=static_cast<Preview*>(self);
    if(p->State!=0) return 0;
    leaf_fc::Clear_Nonempty_Vector_Ends_Entry(p->Records);
    // alSimpleScene slot 20, 1401b2ae0 (self,uint32 flags), residual rax.
    using Fn=std::uintptr_t (*)(void*,std::uint32_t);
    return (*static_cast<Fn**>(p->Scene))[20](p->Scene,1);
}
REIMPL_REPLACE(0x140356920, leaf::Render_Preview_MF);

std::uintptr_t LandModeClass_Set_Camera_MF(void* self, void* camera) {
    statics::Assign_Member_Reference<0x90>(static_cast<std::uint8_t*>(self),camera);
    void* scene=static_cast<LandMode*>(self)->Scene;
    // RtsSceneClass slot 8, 140276930 (self,camera); forwards residual rax.
    using Fn=std::uintptr_t (*)(void*,void*);
    return (*static_cast<Fn**>(scene))[8](scene,camera);
}
REIMPL_REPLACE(0x1403bb6a0, leaf::LandModeClass_Set_Camera_MF);

std::uint32_t WithdrawlEventClass_Execute_MF(void* self) {
    const auto player=static_cast<Withdrawal*>(self)->Player;
    if(!collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player)) return 0;
    void* resolver=*engine::simulation::Auto_Resolve_Field<void*,0x0>();
    // AutoResolveClass slot 5, 14060cf00; uint32 status, player id in edx.
    using Fn=std::uint32_t (*)(void*,std::int32_t);
    return (*static_cast<Fn**>(resolver))[5](resolver,static_cast<Withdrawal*>(self)->Player);
}
REIMPL_REPLACE(0x1404adf40, leaf::WithdrawlEventClass_Execute_MF);

std::uint32_t TaskForceClass_Withdraw_MF(void* self) {
    void* resolver=*engine::simulation::Auto_Resolve_Field<void*,0x0>();
    using Fn=std::uint32_t (*)(void*,std::int32_t);
    auto fn=(*static_cast<Fn**>(resolver))[5]; // AutoResolveClass, 14060cf00.
    auto* player=static_cast<Player*>(reimpl::original<void* (*)(void*)>(0x1405f7020)(static_cast<TaskForce*>(self)->Plan));
    fn(*engine::simulation::Auto_Resolve_Field<void*,0x0>(),player->Id);
    return 0;
}
REIMPL_REPLACE(0x1405fdd50, leaf::TaskForceClass_Withdraw_MF);

std::uintptr_t SpaceObstacleBehaviorClass_Apply_Mask_MF(void*, void* object) {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 71: land 1403b8080, space 1403b8070, base/galactic
    // 14017d070. All read only self and return a pointer in rax.
    using Fn=void* (*)(void*);
    void* masks=(*static_cast<Fn**>(mode))[71](mode);
    if(!masks) return 0;
    // 140539470 has residual rax paths (rule 5); retain the patched callee's rax.
    return reimpl::original<std::uintptr_t (*)(void*,void*)>(0x140539470)(masks,object);
}
REIMPL_REPLACE(0x1406326b0, leaf::SpaceObstacleBehaviorClass_Apply_Mask_MF);

std::uint32_t Add_Plan_Behavior_MF(void* self, void* object) {
    const bool added=Prepend_Intrusive_Membership_BS(self,object,1);
    if(!added) return 0;
    void* reference=static_cast<PlanBehavior*>(object)->Reference;
    // PlanBehaviorClass secondary (+0x10) slot 0, 1401f92b0: uint32 AddRef.
    using Fn=std::uint32_t (*)(void*);
    return (*static_cast<Fn**>(reference))[0](reference);
}
REIMPL_REPLACE(0x140725910, leaf::Add_Plan_Behavior_MF);
} // namespace leaf
