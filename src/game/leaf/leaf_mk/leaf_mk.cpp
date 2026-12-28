#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/render/game_scene.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/render_references.hpp"
#include "game/net/connection.hpp"
// Recovery group mk; descriptive names where original symbols are unavailable.
#include "core/hook.hpp"
#include "leaf_api_mk.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
#define F(T,M,O) static_assert(offsetof(T,M)==O)
// SteamCallbacksImpl: CCallbackImpl<8>/<9> bases, from 14006c4c0.
struct Callback { void* VTable; std::uint8_t Flags,Rest[0x17]; };
F(Callback,VTable,0); F(Callback,Flags,8); static_assert(sizeof(Callback)==0x20);
struct Callbacks { void* VTable; std::uint8_t Pad8[8]; Callback First,Second; };
F(Callbacks,VTable,0); F(Callbacks,First,0x10); F(Callbacks,Second,0x30);
// alRenderableMesh::SubMesh, constructor/copy 14014bc80: two refcounted objects.
struct SubMesh { void* Mesh; void* Shader; }; F(SubMesh,Mesh,0); F(SubMesh,Shader,8); static_assert(sizeof(SubMesh)==0x10);
struct Mesh { std::uint8_t Pad[0xf0]; SubMesh* Parts; std::int32_t Count; }; F(Mesh,Parts,0xf0); F(Mesh,Count,0xf8);
// alD3dEffectParamInterface and alD3dTextureEffectParam, constructor 14018c6d0.
struct Param { void* VTable; const char* Handle; std::uint8_t Pad10[8]; void* Texture; }; F(Param,Handle,8); F(Param,Texture,0x18);
struct Light { std::uint8_t Pad[0x2c]; float Scale[4]; }; F(Light,Scale,0x2c);
// alD3dEffect: D3DXCreateEffect result at +68, constructor 1401ae720.
struct Effect { std::uint8_t Pad[0x68]; void* Interface; std::uint8_t Pad70[0x170]; Light* Lighting; }; F(Effect,Interface,0x68); F(Effect,Lighting,0x1e0);
// Packet-stream owner: fields read by 14020a090; original class name unknown.
struct Payload { std::uint8_t Pad[0x10]; void* Value; }; F(Payload,Value,0x10);
struct PayloadHolder { Payload* Record; }; F(PayloadHolder,Record,0);
struct Stream { std::int32_t State; std::uint8_t Pad4[0x44]; PayloadHolder* PayloadLink; void* Available; std::uint8_t Pad58[0x10]; CRITICAL_SECTION Lock; }; F(Stream,State,0); F(Stream,PayloadLink,0x48); F(Stream,Available,0x50); F(Stream,Lock,0x68);
// LuaExternalFunction, destructor 1402592b0 and save 140259b00.
struct External { std::uint8_t Base[0x28],Listener[0x10]; void* Function; void* Owner; }; F(External,Listener,0x28); F(External,Function,0x38); F(External,Owner,0x40);
// SimpleSceneClass: CameraClass at +10; alSimpleScene +78 (140266940).
struct Camera { std::uint8_t Pad[0x40]; void* RenderCamera; }; F(Camera,RenderCamera,0x40);
struct Scene { std::uint8_t Pad[0x10]; Camera* View; std::uint8_t Pad18[0x60]; void* RenderScene; }; F(Scene,View,0x10); F(Scene,RenderScene,0x78);
// LandRetreatCoordinatorClass vector read by 140535c40.
struct Retreat { std::uint8_t Pad[0x38]; void** Objects; std::int32_t Count; }; F(Retreat,Objects,0x38); F(Retreat,Count,0x40);
// BlockingStatus subclasses, LuaUserVar base and SignalListenerClass at +30.
struct Block { std::uint8_t Base[0x28]; void* Object; std::uint8_t Listener[0x10]; void* Collection; void* First; void* Second; }; F(Block,Object,0x28); F(Block,Listener,0x30); F(Block,Collection,0x40); F(Block,First,0x48); F(Block,Second,0x50);
// LandLocationPerceptualEvaluatorClass cache, 1406d6540.
struct Location { std::uint8_t Pad[0xf8]; float Position[3]; }; F(Location,Position,0xf8);
// GameObjectClass locomotor fields, 14070cae0.
struct Object { std::uint8_t Pad[0x110]; void* Group; std::uint8_t Pad118[0x230]; std::uint8_t Locomotor; }; F(Object,Group,0x110); F(Object,Locomotor,0x348);
#undef F

template<class Fn> Fn Slot(void* object,std::size_t slot) { return (*reinterpret_cast<Fn* const*>(object))[slot]; }
// RefCountClass slot 1, 1401f92c0: only self; uint32 remaining count.
std::uint32_t Release(void* object) { return Slot<std::uint32_t (*)(void*)>(object,1)(object); }
void Unlink(void* object) { static_cast<MultiLinkedListMember*>(object)->Unlink_All(); }
void Delete(void* object,std::uint64_t size) { reimpl::call<void>(0x140769c94,object,size); }
// alTexture slot 7: alD3dTexture2D 14018d9e0 / cube 140199310,
// both return the IDirect3DBaseTexture9 pointer at +78, only self read.
using GetTexture=void* (*)(void*);
// ID3DXEffect COM slot 52 = SetTexture, HRESULT(this,D3DXHANDLE,texture).
using SetTexture=std::int32_t (*)(void*,const char*,void*);
std::int32_t Apply_Texture(Param* param,Effect* effect,void* texture) {
    const char* handle=param->Handle;
    void* interface=effect->Interface;
    const auto set=Slot<SetTexture>(interface,52);
    if(texture) { void* resource=Slot<GetTexture>(texture,7)(texture); return set(effect->Interface,handle,resource); }
    return set(interface,handle,nullptr);
}
}
namespace leaf {
void* SteamCallbacksImpl_Delete_MK(void* self,std::uint32_t flags) {
    return engine::steam::Delete_Socket_Callback_Owner(self,flags);
}
REIMPL_REPLACE(0x14006c4c0,leaf::SteamCallbacksImpl_Delete_MK);
std::uintptr_t alRenderableMesh_Release_Submeshes_MK(void* self) {
    auto* mesh=static_cast<Mesh*>(self); std::uintptr_t result=0;
    for(std::int32_t i=0;i<mesh->Count;++i) {
        SubMesh* part=mesh->Parts+i;
        if(part->Mesh) { result=Release(part->Mesh); part->Mesh=nullptr; }
        part=mesh->Parts+i;
        if(part->Shader) { result=Release(part->Shader); part->Shader=nullptr; }
    }
    return result;
}
REIMPL_REPLACE(0x14014dae0,leaf::alRenderableMesh_Release_Submeshes_MK);
std::int32_t alD3dCloudTextureEngineParam_Apply_MK(void* self,void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Cloud_Texture,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.
std::int32_t alD3dFOWTextureEngineParam_Apply_MK(void* self,void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Fow_Texture,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.
std::int32_t alLightScaleParam_Apply_MK(void* self,void* target) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Light_Scale,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),target);
}
// Registered by render/effect_bindings.cpp.
std::int32_t alD3dSkyCubeTextureEngineParam_Apply_MK(void* self,void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Sky_Texture,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.

// Entry implemented by game/net/connection.cpp.
void* LuaExternalFunction_Delete_MK(void* self,std::uint32_t flags) {
    auto* object=static_cast<External*>(self);
    reimpl::use_original_vtable(self,0x140857e40); reimpl::use_original_vtable(object->Listener,0x140857ee0);
    Remove_Alternate_Resource_Token_CU(self);
    if(object->Owner) Release(object->Owner);
    if(object->Function) Release(object->Function);
    reimpl::use_original_vtable(object->Listener,0x140857a30); Unlink(object->Listener);
    Destroy_Lua_User_Var_LT(self);
    if(flags&1) Delete(self,0x58);
    return self;
}
REIMPL_REPLACE(0x1402592b0,leaf::LuaExternalFunction_Delete_MK);
std::uintptr_t SimpleSceneClass_Set_Camera_MK(void* self,void* input) {
    return engine::graphics::Set_Simple_Game_Scene_Camera(self,input);
}
REIMPL_REPLACE(0x140267f50,leaf::SimpleSceneClass_Set_Camera_MK);
std::uintptr_t LandRetreatCoordinatorClass_Reset_Locomotors_MK(void* self) {
    auto* retreat=static_cast<Retreat*>(self); std::uintptr_t result=0;
    for(std::int32_t i=0;i<retreat->Count;++i) {
        void* object=retreat->Objects[i]; result=reinterpret_cast<std::uintptr_t>(object);
        if(!object) continue;
        // GameObjectClass slot 2, 140395ac0: behavior id 1 = locomotor.
        void* locomotor=Slot<void* (*)(void*,std::int32_t)>(object,2)(object,1);
        result=reinterpret_cast<std::uintptr_t>(locomotor);
        // LocomotorBehaviorClass slot 40: 14042c920; overrides 1405ad320,
        // 1405cb420,140625410,14062c970,14062fad0,140639a50,14063c210,
        // 140640f40 all read self,edx and return integer/residual RAX.
        if(locomotor) result=Slot<std::uintptr_t (*)(void*,std::int32_t)>(locomotor,40)(locomotor,0);
    }
    return result;
}
REIMPL_REPLACE(0x140535c40,leaf::LandRetreatCoordinatorClass_Reset_Locomotors_MK);
void* ReinforceBlockStatus_Delete_MK(void* self,std::uint32_t flags) {
    auto* block=static_cast<Block*>(self);
    engine::lua::Install_Land_Reinforcement_Status(self);
    Remove_Reserved_Position_CP(self);
    if(block->First) Release(block->First);
    engine::lua::Install_Script_Proxy_Listener_Base(block->Listener); Unlink(block->Listener);
    if(block->Object) Release(block->Object);
    Destroy_Lua_User_Var_LT(self);
    if(flags&1) Delete(self,0x68);
    return self;
}
REIMPL_REPLACE(0x14069fb20,leaf::ReinforceBlockStatus_Delete_MK);
void* ExploreAreaBlockStatus_Delete_MK(void* self,std::uint32_t flags) {
    return engine::lua::Delete_Explore_Status(self,flags);
}
REIMPL_REPLACE(0x1406aff10,leaf::ExploreAreaBlockStatus_Delete_MK);
std::uintptr_t LandLocationPerceptualEvaluatorClass_Refresh_MK(void* self) {
    auto* location=static_cast<Location*>(self); const float sentinel=(0x1.bc16d6p+59f);
    if(location->Position[0]==sentinel && location->Position[1]==sentinel && location->Position[2]==sentinel) return 0;
    void* land=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1);
    if(!land) return 0;
    // LandModeClass slot 48, 1403b7f50: pointer(this,const Vector3*).
    void* cell=Slot<void* (*)(void*,const float*)>(land,48)(land,location->Position);
    // LandLocationPerceptualEvaluatorClass slot 13, 1406d65d0:
    // (this,cell); inherited implementations agree; integer/residual RAX.
    return Slot<std::uintptr_t (*)(void*,void*)>(self,13)(self,cell);
}
REIMPL_REPLACE(0x1406d6540,leaf::LandLocationPerceptualEvaluatorClass_Refresh_MK);
std::uint8_t GalaxyWideUpgradeAbilityClass_Update_MK(void* self,void* object,std::int32_t skipApply,std::int32_t skipRemove) {
    if(!object) return 0;
    std::uint8_t result=0;
    // GalaxyWideUpgrade/ReduceTechnologyPrice slot 31: 1406ff8f0,14070c120;
    // slot 30: 1406ff530,14070bdb0. All read this/object; those reading r8
    // treat it as another object pointer. Every path returns AL.
    using Update=std::uint8_t (*)(void*,void*,void*);
    if(!skipRemove) result=Slot<Update>(self,31)(self,object,object);
    if(!skipApply) result=static_cast<std::uint8_t>(result|Slot<Update>(self,30)(self,object,object));
    return result;
}
REIMPL_REPLACE(0x1406ff7d0,leaf::GalaxyWideUpgradeAbilityClass_Update_MK);
bool RepairAbilityClass_Can_Repair_MK(void* self,void* target) {
    if(!target) return false;
    if(game::Active_Game_Mode()->Get_Sub_Mode_Type()!=game::SubGameModeType::Land) return false;
    auto* object=static_cast<Object*>(target);
    if(object->Locomotor!=0xff && object->Group) {
        // RepairAbilityClass slot 11, 140701ad0: pointer(this,GameObject*).
        target=Slot<void* (*)(void*,void*)>(self,11)(self,target);
        if(!target) return false;
    }
    return gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(target))==0x5b;
}
REIMPL_REPLACE(0x14070cae0,leaf::RepairAbilityClass_Can_Repair_MK);
void* FreeStoreMovementBlockStatus_Delete_MK(void* self,std::uint32_t flags) {
    auto* block=static_cast<Block*>(self);
    if(block->Second) Release(block->Second);
    if(block->First) Release(block->First);
    reimpl::use_original_vtable(block->Listener,0x140857a30); Unlink(block->Listener);
    if(block->Object) Release(block->Object);
    Destroy_Lua_User_Var_LT(self);
    if(flags&1) Delete(self,0x68);
    return self;
}
REIMPL_REPLACE(0x14071f690,leaf::FreeStoreMovementBlockStatus_Delete_MK);
}
