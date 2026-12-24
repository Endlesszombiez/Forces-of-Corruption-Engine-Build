#include "game/foundation/memory.hpp"
#include "game/render/particle_owner_dispatch.hpp"
#include "game/render/renderable.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_sync.hpp"
#include <mutex>
#include "game/platform/steam_context.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/render/renderable_mesh.hpp"
#include "game/render/model_access.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/render/callback_queue.hpp"
#include "game/net/primary_network.hpp"
// Indirect-call recovery group pm. Descriptive names where originals are unknown.
#include "leaf_api_pm.hpp"
#include "core/hook.hpp"
#include "game/anim/animation_math.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_mn/leaf_api_mn.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* object, std::size_t slot) { return (*reinterpret_cast<F* const*>(object))[slot]; }
// RefCountClass slots 0/1, 1401f92b0/1401f92c0: uint32_t(this).
// Constructors 13b820/14bb50 and the resource assignments establish these bases.
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
std::uint32_t AddRef(void* p) { return Slot<std::uint32_t(*)(void*)>(p,0)(p); }
struct TypeLink { void* Name; TypeLink* Parent; }; FIELD(TypeLink,Parent,8);
struct CullNode { void* Owner; void* Previous; CullNode* Next; };
FIELD(CullNode,Owner,0); FIELD(CullNode,Next,0x10);
struct Bounds { float Values[6]; }; static_assert(sizeof(Bounds)==0x18);
// alRenderable/alBlob, constructor 13f590 and setter 13f7c0.
struct Renderable {
    void* VTable; std::uint8_t Pad08[8]; void* LinkVTable; std::uint8_t Pad18[8];
    void* CullVTable; CullNode* Nodes; std::uint8_t Flags; std::uint8_t TransformFlags;
    std::uint8_t Pad32[6]; float Transform[12]; float Relative[12]; Bounds Box;
    Renderable* Parent;
};
FIELD(Renderable,VTable,0); FIELD(Renderable,LinkVTable,0x10); FIELD(Renderable,CullVTable,0x20);
FIELD(Renderable,Nodes,0x28); FIELD(Renderable,Flags,0x30); FIELD(Renderable,TransformFlags,0x31);
FIELD(Renderable,Transform,0x38); FIELD(Renderable,Relative,0x68); FIELD(Renderable,Box,0x98); FIELD(Renderable,Parent,0xb0);
// alEmitter, constructor 13b820: particle and particle-group references.
struct Emitter { Renderable Base; std::uint8_t PadB8[0x10]; void* Particle; void* Group;
    std::uint8_t PadD8[0x214]; std::uint8_t Detach; std::uint8_t AlternateDetach;
    std::uint8_t Pad2ee[2]; std::uint32_t Attachment; };
FIELD(Emitter,Base,0); FIELD(Emitter,Particle,0xc8); FIELD(Emitter,Group,0xd0);
FIELD(Emitter,Detach,0x2ec); FIELD(Emitter,AlternateDetach,0x2ed); FIELD(Emitter,Attachment,0x2f0);
struct ChildRecord { std::uint32_t Id; std::uint32_t Pad04; Renderable* Object; };
static_assert(sizeof(ChildRecord)==0x10); FIELD(ChildRecord,Id,0); FIELD(ChildRecord,Object,8);
struct Model { std::uint8_t Pad00[0xf0]; ChildRecord* First; ChildRecord* Last; };
FIELD(Model,First,0xf0); FIELD(Model,Last,0xf8);
// alRenderableMesh, 14bb50; vector of two RefCountClass references per submesh.
struct Submesh { void* Mesh; void* Material; }; static_assert(sizeof(Submesh)==0x10);
FIELD(Submesh,Mesh,0); FIELD(Submesh,Material,8);
struct SubmeshVector { void* VTable; Submesh* Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(SubmeshVector,VTable,0); FIELD(SubmeshVector,Data,8); FIELD(SubmeshVector,Count,0x10);
struct Mesh { Renderable Base; std::uint8_t PadB8[0x10]; game_stl::String Name; SubmeshVector Submeshes; };
FIELD(Mesh,Base,0); FIELD(Mesh,Name,0xc8); FIELD(Mesh,Submeshes,0xe8);
// alD3dTexture2D base strings, 18d940/1864f0.
struct Texture { std::uint8_t Pad00[0x20]; game_stl::String Name; std::uint8_t Pad40[8]; game_stl::String Label; };
FIELD(Texture,Name,0x20); FIELD(Texture,Label,0x48);
// GUIGadgetPushbuttonClass, 1ee950; embedded TextureRectClass and DrawTextClass.
struct TextureRect { std::uint8_t Bytes[0x90]; };
struct Pushbutton { std::uint8_t Pad00[0xa0]; TextureRect Rects[3]; std::uint8_t Pad250[0xc0];
    void* Textures[4]; std::uint8_t Text[0xc8]; float Colors[2][4]; };
FIELD(Pushbutton,Rects,0xa0); FIELD(Pushbutton,Textures,0x310); FIELD(Pushbutton,Text,0x330); FIELD(Pushbutton,Colors,0x3f8);
// GameObjectClass, constructor 388720, interface table consulted by 395ac0.
struct Object { std::uint8_t Pad00[0x58]; std::uint32_t Owner; std::uint8_t Pad5c[0x244];
    void* LandData; std::uint8_t Pad2a8[0x8b]; std::int8_t Locomotor; std::uint8_t Pad334[0x14];
    std::int8_t Team; std::uint8_t Pad349[0x1a]; std::int8_t Earthquake; std::uint8_t Pad364[0x50]; std::uint8_t HeroClash; };
FIELD(Object,Owner,0x58); FIELD(Object,LandData,0x2a0); FIELD(Object,Locomotor,0x333);
FIELD(Object,Team,0x348); FIELD(Object,Earthquake,0x363); FIELD(Object,HeroClash,0x3b4);
// GameObjectClass slot 2, 395ac0, returns the requested BehaviorClass interface.
void* Query(void* object,std::int32_t id) { return Slot<void*(*)(void*,std::int32_t)>(object,2)(object,id); }
bool Eligible(void* self,Object* source,Object* target) {
    return source && target && leaf::Relate_Related_Owner_Pair_Entry(target,source->Owner,0) &&
        leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),target);
}
bool Hero_Compatible(Object* source,Object* target) {
    return (source->HeroClash!=1 && target->HeroClash!=1) || leaf::GameObject_Shares_Hero_Clash_OT(source,target);
}
struct Income { std::uint8_t Pad00[0x178]; std::int32_t Amount; float Duration; float Rate;
    std::uint8_t Pad184; std::uint8_t Periodic; std::uint8_t Alternate; };
FIELD(Income,Amount,0x178); FIELD(Income,Duration,0x17c); FIELD(Income,Rate,0x180); FIELD(Income,Periodic,0x185); FIELD(Income,Alternate,0x186);
struct IncomeRecord { std::uint8_t Pad00[0x10]; std::int32_t Amount; std::uint8_t Pad14[0x70]; std::uint32_t Mode; };
FIELD(IncomeRecord,Amount,0x10); FIELD(IncomeRecord,Mode,0x84);
struct PeerNode { PeerNode* Left; PeerNode* Parent; PeerNode* Right; std::uint8_t Color; std::uint8_t Nil;
    std::uint8_t Pad1a[6]; std::uint64_t Peer; };
FIELD(PeerNode,Left,0); FIELD(PeerNode,Parent,8); FIELD(PeerNode,Right,0x10); FIELD(PeerNode,Nil,0x19); FIELD(PeerNode,Peer,0x20);
struct Socket { std::uint8_t Pad00[0x10]; PeerNode* Head; std::uint64_t Size; std::uint64_t LocalPeer; };
FIELD(Socket,Head,0x10); FIELD(Socket,LocalPeer,0x20);
struct SteamContext { std::uint8_t Pad00[0x40]; void* Networking; }; FIELD(SteamContext,Networking,0x40);
// Output starts at rsp+20; the next local (peer value) is rsp+50.
struct SessionState { std::uint8_t Bytes[0x30]; }; static_assert(sizeof(SessionState)==0x30);
}
namespace leaf {
void Prune_Steam_Peers_PM(void* self) {
    static_cast<engine::steam::Steam_Socket*>(self)->Prune_Peers();
}
REIMPL_REPLACE(0x14006c0c0,leaf::Prune_Steam_Peers_PM);
bool alHModel_Remove_Child_PM(void* self,std::uint32_t index,std::uint8_t update) {
    auto* model=static_cast<Model*>(self);
    if(static_cast<std::uint64_t>(index)>=static_cast<std::uint64_t>(model->Last-model->First)) return false;
    auto* child=model->First[index].Object;
    auto* owner=engine::graphics::Find_Renderable_Scene_As<>(self);
    // alRenderable slot 14, alEmitter 13c140 and base 01fa90: (this,alScene*).
    if(owner) Slot<std::uintptr_t(*)(void*,void*)>(child,14)(child,owner);
    child->Parent=nullptr;
    auto* end=model->Last;
    auto* next=model->First+index+1;
    if(next!=end) {
        do {
            next[-1].Id=next->Id;
            auto* old=next[-1].Object;
            auto* replacement=next->Object;
            if(old!=replacement) {
                if(old) { Release(old); replacement=next->Object; }
                next[-1].Object=replacement;
                if(replacement) AddRef(replacement);
            }
            ++next;
        } while(next!=end);
        end=model->Last;
    }
    if(end[-1].Object) { Release(end[-1].Object); end=model->Last; }
    model->Last=end-1;
    if(update) alHModel_Update_Bounds_PH(self);
    return true;
}
REIMPL_REPLACE(0x14012d9b0,leaf::alHModel_Remove_Child_PM);
void* alEmitter_Destroy_PM(void* self) {
    auto* s=static_cast<Emitter*>(self);
    engine::graphics::Install_Emitter_Tables(self);
    
    
    if(s->Particle) { Release(s->Particle); s->Particle=nullptr; }
    alParticleGroup_Clear_PA(s->Group,0);
    if(s->Particle) { Release(s->Particle); s->Particle=nullptr; }
    alParticleGroup_Clear_PA(s->Group,1);
    if(s->Group) { Release(s->Group); s->Group=nullptr; }
    if(s->Particle) Release(s->Particle);
    return Destroy_Al_Renderable_LK(self);
}
REIMPL_REPLACE(0x14013bb00,leaf::alEmitter_Destroy_PM);
std::uintptr_t alEmitter_Attach_PM(void* self,void* scene) {
    auto* s=static_cast<Emitter*>(self);
    alParticleGroup_Set_Parent_PA(s->Group,self);
    // alScene/alSimpleScene slot 21, 1b34a0; integer residual return.
    auto result=Slot<std::uintptr_t(*)(void*,void*)>(scene,21)(scene,s->Group);
    if(s->Attachment!=0) return result;
    auto* parent=s->Base.Parent;
    if(!parent) return result;
    // alRenderable slot 4, alHModel 12ef90, emitter 13cac0: type chain.
    auto* type=Slot<TypeLink*(*)(void*)>(parent,4)(parent);
    result=reinterpret_cast<std::uintptr_t>(type);
    if(!type) return result;
    while(type!=engine::graphics::Hierarchy_Type<TypeLink>()) { type=type->Parent; if(!type) return 0; }
    const auto count=engine::graphics::Hierarchy_Count_As<std::int64_t>(parent);
    result=static_cast<std::uintptr_t>(count);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(count);++i) {
        auto* object=Pair16_Value_At(parent,i);
        result=reinterpret_cast<std::uintptr_t>(object);
        if(object==self) { result=engine::graphics::Hierarchy_Key_As<std::uint32_t>(parent,i); s->Attachment=static_cast<std::uint32_t>(result); }
    }
    return result;
}
REIMPL_REPLACE(0x14013c060,leaf::alEmitter_Attach_PM);
std::uintptr_t alEmitter_Detach_PM(void* self,void* scene) {
    auto* s=static_cast<Emitter*>(self);
    if((*engine::graphics::Particle_Override_Field()?s->AlternateDetach:s->Detach)==0) {
        // alScene/alSimpleScene slot 22, 1b3540, integer residual.
        auto result=Slot<std::uintptr_t(*)(void*,void*)>(scene,22)(scene,s->Group);
        s->Attachment=0; return result;
    }
    // alParticleGroup slot 5, 171bb0: clone(this) -> alParticleGroup*.
    auto* clone=Slot<void*(*)(void*)>(s->Group,5)(s->Group);
    alParticleGroup_Set_Parent_PA(clone,self);
    auto result=alParticleGroup_Set_Parent_PA(s->Group,nullptr);
    if(s->Group!=clone) {
        if(s->Group) result=Release(s->Group);
        s->Group=clone;
        if(clone) result=AddRef(clone);
    }
    s->Attachment=0;
    return result;
}
REIMPL_REPLACE(0x14013c140,leaf::alEmitter_Detach_PM);
void* alEmitter_Delete_PM(void* self,std::uint32_t flags) {
    alEmitter_Destroy_PM(self);
    if(flags&1) foundation::Deallocate_Sized(self,0x2f8);
    return self;
}
REIMPL_REPLACE(0x14013c9d0,leaf::alEmitter_Delete_PM);
void* alRenderableMesh_Destroy_PM(void* self){return engine::graphics::Destroy_Renderable_Mesh(self);}
void* alRenderableMesh_Delete_PM(void* self,std::uint32_t flags){return engine::graphics::Delete_Renderable_Mesh(self,flags);}
std::uintptr_t alD3dTexture2D_Load_PM(void* self,const char* name) {
    auto* s=static_cast<Texture*>(self);
    s->Name.Size=0; (s->Name.Capacity>=16?s->Name.Pointer:s->Name.Buffer)[0]=0;
    s->Label.Size=0; (s->Label.Capacity>=16?s->Label.Pointer:s->Label.Buffer)[0]=0;
    Load_Texture_Resource_PB(self,name,0,1);
    // alD3dTexture2D slot 8, 18d9f0, no extra parameters, HRESULT in eax.
    if(engine::graphics::Is_Render_Thread()) return Slot<std::uintptr_t(*)(void*)>(self,8)(self);
    engine::graphics::Enqueue_Before(+[](void* object) { (void)leaf::Refresh_Texture_RW(object,0,0,0); },self);
    return 0; // Queue append has no defined return value.
}
REIMPL_REPLACE(0x14018d940,leaf::alD3dTexture2D_Load_PM);
void* GUIGadgetPushbutton_Delete_PM(void* self,std::uint32_t flags) {
    return engine::ui::Delete_Pushbutton(self,flags);
}
REIMPL_REPLACE(0x1401eeb60,leaf::GUIGadgetPushbutton_Delete_PM);
bool EarthquakeAttackAbility_Valid_Target_PM(void* self,void* source,void* target) {
    auto* a=static_cast<Object*>(source); auto* b=static_cast<Object*>(target);
    if(!Eligible(self,a,b) || b->Earthquake==-1) return false;
    if(!Hero_Compatible(a,b)) return false;
    if(!b->LandData) return false;
    auto* behavior=Query(b,0x31);
    return behavior && reimpl::original<bool(*)(void*,void*)>(0x1406331b0)(behavior,b)!=true;
}
REIMPL_REPLACE(0x1406f7510,leaf::EarthquakeAttackAbility_Valid_Target_PM);
bool EatAttackAbility_Valid_Target_PM(void* self,void* source,void* target) {
    auto* a=static_cast<Object*>(source); auto* b=static_cast<Object*>(target);
    if(!Eligible(self,a,b) || !Hero_Compatible(a,b)) return false;
    if(b->LandData) return true;
    if(b->Team==-1) return false;
    auto* team=Query(b,0x16);
    if(!team || !collision::Interface_Member_Count(team)) return false;
    if(!collision::Interface_Member_At(team,0)) return false;
    auto* member=static_cast<Object*>(collision::Interface_Member_At(team,0));
    return member->LandData!=nullptr;
}
REIMPL_REPLACE(0x1406f7ec0,leaf::EatAttackAbility_Valid_Target_PM);
bool IncomeStreamAbility_Apply_PM(void* self,void* object,void* target) {
    // IncomeStreamAbilityClass slot 5, 6eff20: (this,object,target), bool.
    // r8 is an entry argument passed untouched by the original.
    if(!Slot<bool(*)(void*,void*,void*)>(self,5)(self,object,target)) return false;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode) return false;
    // GameModeClass/LandModeClass/SpaceModeClass slot 40, 047940: this only.
    auto* manager=Slot<void*(*)(void*)>(mode,40)(mode);
    if(!manager) return false;
    auto* record=static_cast<IncomeRecord*>(Append_Mask_Record_PJ(manager,object));
    if(!record) return false;
    auto* s=static_cast<Income*>(self);
    record->Amount=s->Amount;
    reimpl::original<void(*)(void*,float)>(0x1406953c0)(record,s->Duration);
    if(s->Periodic==1) {
        record->Mode=1;
        reimpl::original<void(*)(void*,float)>(0x140695420)(record,s->Rate);
    } else if(s->Alternate==1) record->Mode=2;
    Record_Related_Playable_Players_CP(self,object,record);
    Apply_Named_Object_Effect(self,object,object,0,1);
    Apply_Effect_To_Two_Objects_CG(self,object,nullptr);
    return true;
}
REIMPL_REPLACE(0x140703990,leaf::IncomeStreamAbility_Apply_PM);
bool IonCannonShotAttackAbility_Valid_Target_PM(void* self,void* source,void* target) {
    auto* a=static_cast<Object*>(source); auto* b=static_cast<Object*>(target);
    if(!Eligible(self,a,b)) return false;
    if(b->Locomotor!=-1) {
        auto* locomotor=Query(b,1);
        // LocomotorBehaviorClass slot 86, 42c640 (all concrete overrides
        // share it except FleetLocomotorBehaviorClass's false stub 13b7d0).
        if(locomotor && Slot<bool(*)(void*)>(locomotor,86)(locomotor)) return false;
    }
    if(!Hero_Compatible(a,b)) return false;
    return b->LandData!=nullptr;
}
REIMPL_REPLACE(0x140704a80,leaf::IonCannonShotAttackAbility_Valid_Target_PM);
}
