#include "game/ai/property_lists.hpp"
#include "game/players/ship_names.hpp"
#include "game/video/playback.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/lua/script/thread_value.hpp"
#include "game/platform/steam_context.hpp"
#include "game/input/cursor_resources.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "game/input/cursor_manager.hpp"
#include "core/hook.hpp"
#include "leaf_api_qw.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include <cstddef>

namespace {
// Original names unknown except the RTTI classes named below; fields follow
// the loads/stores in the corresponding assigned routines.
struct Interface { void** Vtable; };
static_assert(offsetof(Interface,Vtable)==0);
template<class Fn> Fn Slot(void* object, unsigned slot) {
    return reinterpret_cast<Fn>(static_cast<Interface*>(object)->Vtable[slot]);
}
struct PlanetType { unsigned char Pad[0x354]; std::uint32_t Id; };
struct PlanetObject { unsigned char Pad[0xb8]; PlanetType* Type; };
struct PlanetTarget { unsigned char Pad[0x10]; void* Evaluators; unsigned char Gap[0x10]; PlanetObject* Object; };
static_assert(offsetof(PlanetType,Id)==0x354);
static_assert(offsetof(PlanetObject,Type)==0xb8);
static_assert(offsetof(PlanetTarget,Evaluators)==0x10);
static_assert(offsetof(PlanetTarget,Object)==0x28);
struct CollisionObject { unsigned char Pad[0x298]; void* Type; };
static_assert(offsetof(CollisionObject,Type)==0x298);
struct DepthSecondary { unsigned char Primary[0x20]; Interface Secondary; };
static_assert(offsetof(DepthSecondary,Secondary)==0x20);
struct Occupant { unsigned char Pad[0x34]; std::int32_t State; };
struct Vehicle { unsigned char Pad[0x210]; Occupant* OccupantObject; };
struct Garrison { unsigned char Pad[0x28]; Vehicle* Object; };
static_assert(offsetof(Occupant,State)==0x34);
static_assert(offsetof(Vehicle,OccupantObject)==0x210);
static_assert(offsetof(Garrison,Object)==0x28);
struct ModelComponent { unsigned char Pad[0xc8]; void** Model; };
static_assert(offsetof(ModelComponent,Model)==0xc8);
struct ClashOwner { unsigned char Pad[0x3f8]; unsigned char ClashList[0x18]; };
static_assert(offsetof(ClashOwner,ClashList)==0x3f8);
struct SteamContext { unsigned char Pad[0x10]; void* Friends; };
static_assert(offsetof(SteamContext,Friends)==0x10);
struct MembershipObject { Interface Base; unsigned char Pad[8]; unsigned char Membership[0x10]; };
struct MembershipOwner { unsigned char Pad[0x170]; unsigned char List[0x10]; };
static_assert(offsetof(MembershipObject,Membership)==0x10);
static_assert(offsetof(MembershipOwner,List)==0x170);
struct HeroClash { void* Vtable; std::uint64_t First; std::uint64_t Second; };
static_assert(offsetof(HeroClash,First)==8);
static_assert(offsetof(HeroClash,Second)==0x10);
struct TrackOwner { unsigned char Pad[0xfb8]; void* DefaultTrack; unsigned char Gap0[8]; void* FirstTrack; unsigned char Gap1[8]; void* SecondTrack; };
static_assert(offsetof(TrackOwner,DefaultTrack)==0xfb8);
static_assert(offsetof(TrackOwner,FirstTrack)==0xfc8);
static_assert(offsetof(TrackOwner,SecondTrack)==0xfd8);
struct ReferenceOwner { unsigned char Pad[0x30]; void** First; void** Last; };
static_assert(offsetof(ReferenceOwner,First)==0x30);
static_assert(offsetof(ReferenceOwner,Last)==0x38);
struct HackTarget { unsigned char Pad[0x335]; std::uint8_t Player; };
static_assert(offsetof(HackTarget,Player)==0x335);
struct TaskPlanet { unsigned char Pad[0xd0]; void* Tasks; };
struct BuildTask { unsigned char Pad[0x28]; TaskPlanet* Planet; unsigned char Gap[0x24]; std::int32_t Id; };
static_assert(offsetof(TaskPlanet,Tasks)==0xd0);
static_assert(offsetof(BuildTask,Planet)==0x28);
static_assert(offsetof(BuildTask,Id)==0x54);
struct CursorManager { std::uint8_t Active; unsigned char Pad[0x10af]; void* Renderer; unsigned char Gap[2]; std::uint8_t Suppressed; std::uint8_t Enabled; std::uint8_t Visible; };
static_assert(offsetof(CursorManager,Renderer)==0x10b0);
static_assert(offsetof(CursorManager,Suppressed)==0x10ba);
static_assert(offsetof(CursorManager,Enabled)==0x10bb);
static_assert(offsetof(CursorManager,Visible)==0x10bc);
struct LuaVectorOwner { unsigned char Pad[0x28]; game_stl::Vector<unsigned char> Values; };
static_assert(offsetof(LuaVectorOwner,Values)==0x28);
struct SecondaryReference { unsigned char Pad[8]; Interface Reference; };
static_assert(offsetof(SecondaryReference,Reference)==8);
struct ShipNames { void* Vtable; unsigned char Map[0x40]; unsigned char References[0x20]; };
static_assert(offsetof(ShipNames,Map)==8);
static_assert(offsetof(ShipNames,References)==0x48);
}
namespace leaf {
std::uint64_t PlanetAITargetLocationClass_Find_Evaluator_QW(void* self) {
    auto* target=static_cast<PlanetTarget*>(self);
    return engine::ai::Lookup_Perception_Value(target->Evaluators,target->Object->Type->Id);
}
float CollisionClass_Get_Speed_QW(void*,void* object) {
    return object ? collision::Collision_Type_Speed(static_cast<CollisionObject*>(object)->Type,object) : 0.0f;
}

void Forward_Global_Movement_QW(void*,float* position,float duration,float x,float y,float z,std::uint8_t polar,void* identity,std::uint8_t flag,std::uint8_t identityFlag) {
    // Caller 0x140544fc0 ignores RAX; callee has a declared void contract.
    Forward_Movement_QP(engine::camera::Motion_Field<void,0x0>(),position,duration,x,y,z,polar,identity,flag,identityFlag);
}
std::uintptr_t GarrisonVehicleBehaviorClass_Stop_QW(void* self) {
    auto* vehicle=static_cast<Garrison*>(self)->Object;
    if(vehicle->OccupantObject && vehicle->OccupantObject->State!=0) return reinterpret_cast<std::uintptr_t>(vehicle->OccupantObject);
    return Set_Movement_Threshold_PG(vehicle,0.0f);
}
void Scene_Assign_Reference_QW(void* self,void* object) {
    // SceneClass slot 15, signature from call site 0x1402681ec:
    // RCX is self and RDX is the unchanged object parameter; RAX is used.
    void* target=Slot<void*(*)(void*,void*)>(self,15)(self,object);
    // Rule 7: callers 0x1403b98de and 0x1403bbdbf ignore RAX;
    // no virtual/callback table entry exists for this wrapper.
    reimpl::original<void(*)(void*,void*)>(0x140199bd0)(target,object);
}
std::uintptr_t ModelComponent_Query_QW(void* self) {
    auto* model=static_cast<ModelComponent*>(self)->Model;
    if(!model || !*model) return 0;
    // Signature from call site 0x14034bf07, slot 9: RCX is *model;
    // no other argument is established; tail RAX passes through (rule 5).
    return Slot<std::uintptr_t(*)(void*)>(*model,9)(*model);
}
std::uintptr_t Restore_Cursor_QW() {
    if(*reimpl::at<std::uint32_t>(0x140a118f0)>0x34) return 0; // rule 5, untouched incoming RAX
    void* manager=engine::input::Get_Cursor_Manager();
    return Select_Cursor_PO(manager,*reimpl::at<std::int32_t>(0x140a118f0),0);
}
std::uintptr_t Remove_Object_And_Clash_QW(void* self,void* object) {
    Remove_Object_From_Group_LU(self,object);
    return HeroClashManagerClass_Remove_Object_OY(static_cast<ClashOwner*>(self)->ClashList,object);
}
std::uintptr_t SteamFriends_Activate_Overlay_QW(void*,const void* text) {
    using Init=SteamContext*(*)(void*);
    auto* context=engine::steam::Context_Call<Init>();
    auto* string=static_cast<const game_stl::String*>(text);
    // SteamFriends015 slot 30; signature from call site 0x140071f2f:
    // RCX=context->Friends, RDX=string data; other volatile arguments undefined.
    return Slot<std::uintptr_t(*)(void*,const char*)>(context->Friends,30)(context->Friends,string->c_str());
}
std::uintptr_t Detach_And_Release_QW(void* self,void* object) {
    auto* member=static_cast<MembershipObject*>(object);
    Detach_Intrusive_Membership_BP(static_cast<MembershipOwner*>(self)->List,member ? member->Membership : nullptr);
    // Signature from call site 0x1401372ed, slot 1: only RCX is defined after detach.
    return Slot<std::uintptr_t(*)(void*)>(object,1)(object);
}
void* ContrastInstantiationMarshallerClass_Delete_QW(void* self,std::uint32_t flags) {
    engine::ai::Contrast_Marshaller_Instance_Storage()=nullptr;
    *static_cast<const void**>(self)=engine::ai::Instantiation_Marshaller_Base_Table();
    if(flags&1) game_stl::Game_Delete(self,0x10);
    return self;
}
std::uintptr_t Dispatch_Track_QW(void* self,std::uintptr_t value,std::uintptr_t first,std::uintptr_t second) {
    auto* owner=static_cast<TrackOwner*>(self);
    void* track=static_cast<std::uint8_t>(first) ? owner->FirstTrack : static_cast<std::uint8_t>(second) ? owner->SecondTrack : owner->DefaultTrack;
    if(!static_cast<std::uint8_t>(first) && !static_cast<std::uint8_t>(second) && !track) return 0;
    // Signature from call sites 0x1402ff20f/222/235, slot 6: RCX=track,
    // RDX/R8/R9 unchanged entry parameters; tail RAX passes through.
    return Slot<std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(track,6)(track,value,first,second);
}
void* HeroClashInterface_Delete_QW(void* self,std::uint32_t flags) {
    reimpl::use_original_vtable(self,0x1408ce458);
    auto* clash=static_cast<HeroClash*>(self);
    clash->Second=0; clash->First=0;
    if(flags&1) game_stl::Game_Delete(self,0x18);
    return self;
}
void Release_Owned_References_QW(void* self) {
    auto* owner=static_cast<ReferenceOwner*>(self);
    for(void** current=owner->First;current!=owner->Last;++current) {
        // Signature from call site 0x14007d78d, slot 1: RCX=*current;
        // no other parameter is established, and the result is unused.
        Slot<void(*)(void*)>(*current,1)(*current);
    }
}
bool HackSuperWeaponAbilityClass_Can_Target_QW(void*,void* source,void* target) {
    return source && target && static_cast<HackTarget*>(target)->Player!=0xff && Find_Special_Contained_Object_PG(target)!=nullptr;
}
void Remove_Build_Task_QW(void* self) {
    auto* task=static_cast<BuildTask*>(self);
    // Rule 7: 0x140647d47, 0x140647e3c, 0x14064ad19 ignore RAX;
    // wrapper has no virtual/callback table entry.
    if(task->Planet) Remove_Planet_Build_Task_KM(Pointer_Pair_At_38(task->Planet->Tasks,task->Id),self);
    else reimpl::original<void(*)(void*)>(0x14053c780)(self);
}
void Update_Active_Cursor_QW(void* self,float) {
 engine::input::Draw_Cursor_Frame(self);
}
void* ThreadValue_Delete_QW(void* self,std::uint32_t flags) {
    engine::lua::Tidy_Thread_Map_Vector(&static_cast<LuaVectorOwner*>(self)->Values);
    Destroy_Lua_User_Var_LT(self);
    if(flags&1) game_stl::Game_Delete(self,0x40);
    return self;
}
void* LuaDiscreteDistributionClass_Delete_QW(void* self,std::uint32_t flags) {
    Tidy_Weighted_Lua_References_MC(&static_cast<LuaVectorOwner*>(self)->Values);
    Destroy_Lua_User_Var_LT(self);
    if(flags&1) game_stl::Game_Delete(self,0x40);
    return self;
}
void Release_Secondary_References_QW(void** first,void** last) {
    bool beforeCall=true;
    for(;first!=last;++first) {
        if(!*first) continue;
        void* reference=&static_cast<SecondaryReference*>(*first)->Reference;
        // Signature from call site 0x140366b65, slot 1: RCX=secondary;
        // RDX=entry last until the first call, then volatile and undefined.
        if(beforeCall) Slot<void(*)(void*,void**)>(reference,1)(reference,last);
        else Slot<void(*)(void*)>(reference,1)(reference);
        beforeCall=false;
    }
}
void Clear_Global_Render_Objects_QW() {
    auto** render=engine::video::Field<void*,0x140b306b8>();
    if(*render) {
        Remove_From_Six_Render_Lists_CE(engine::ui::Movie_UI_Scene<void*>(),*render);
        if(*render) {
            // Signature from call site 0x14044e560, destructor slot 0:
            // RCX=current render object, EDX=1; result unused.
            Slot<void*(*)(void*,std::uint32_t)>(*render,0)(*render,1);
        }
        *render=nullptr;
    }
    auto** raster=engine::video::Field<void*,0x140b306c0>();
    if(*raster) { Release_Cached_Raster_QJ(engine::text::Font_Manager(),*raster); *raster=nullptr; }
}
void* TheShipNamesManagerClass_Delete_QW(void* self,std::uint32_t flags) {
    return ::players::ship_names::Delete_Manager(self,flags);
}
}
REIMPL_REPLACE(0x140665670,leaf::PlanetAITargetLocationClass_Find_Evaluator_QW);
REIMPL_REPLACE(0x1405c78e0,leaf::CollisionClass_Get_Speed_QW);
REIMPL_REPLACE(0x14044d0b0,leaf::Forward_Global_Movement_QW);
REIMPL_REPLACE(0x140636090,leaf::GarrisonVehicleBehaviorClass_Stop_QW);
REIMPL_REPLACE(0x1402681e0,leaf::Scene_Assign_Reference_QW);
REIMPL_REPLACE(0x14034bef0,leaf::ModelComponent_Query_QW);
REIMPL_REPLACE(0x1400c7610,leaf::Restore_Cursor_QW);
REIMPL_REPLACE(0x1403b7a70,leaf::Remove_Object_And_Clash_QW);
REIMPL_REPLACE(0x140071f00,leaf::SteamFriends_Activate_Overlay_QW);
REIMPL_REPLACE(0x1401372c0,leaf::Detach_And_Release_QW);
REIMPL_REPLACE(0x14072aa90,leaf::ContrastInstantiationMarshallerClass_Delete_QW);
REIMPL_REPLACE(0x1402ff200,leaf::Dispatch_Track_QW);
REIMPL_REPLACE(0x140724800,leaf::HeroClashInterface_Delete_QW);
REIMPL_REPLACE(0x14007d770,leaf::Release_Owned_References_QW);
REIMPL_REPLACE(0x14061b9b0,leaf::HackSuperWeaponAbilityClass_Can_Target_QW);
REIMPL_REPLACE(0x140695560,leaf::Remove_Build_Task_QW);
REIMPL_REPLACE(0x140262aa0,leaf::Update_Active_Cursor_QW);
REIMPL_REPLACE(0x140254ae0,leaf::ThreadValue_Delete_QW);
REIMPL_REPLACE(0x1406a3880,leaf::LuaDiscreteDistributionClass_Delete_QW);
REIMPL_REPLACE(0x140366b40,leaf::Release_Secondary_References_QW);
REIMPL_REPLACE(0x14044e530,leaf::Clear_Global_Render_Objects_QW);
REIMPL_REPLACE(0x1404e5ae0,leaf::TheShipNamesManagerClass_Delete_QW);
