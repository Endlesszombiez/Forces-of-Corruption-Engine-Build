#include "game/modes/mode_dispatch.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/leaf/leaf_ar/flagged_child.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_context.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_visibility.hpp"
#include "game/render/terrain_renderer_resources.hpp"
#include "game/render/terrain_renderer_patches.hpp"
#include "game/render/terrain_vector_lifetime.hpp"
#include "game/render/terrain_tree.hpp"
#include "game/render/model_access.hpp"
#include "game/players/registry_access.hpp"
#include "game/anim/animation_math.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/collision/collision_common.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/singletons.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cmath>
#include <cstring>

namespace {
using U8=std::uint8_t; using U32=std::uint32_t; using I32=std::int32_t;
using U64=std::uint64_t; using Word=std::uintptr_t;
template<class F> F Slot(void* p,std::size_t n) { return (*static_cast<F**>(p))[n]; }
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Original names unknown except where RTTI is identified below; layouts follow the assigned disassembly.
struct SteamInterfaces { void* Interfaces[20]; }; static_assert(sizeof(SteamInterfaces)==0xa0);
FIELD(SteamInterfaces,Interfaces,0);
struct AttachOwner { U8 pad[0x18]; U8 VectorVtable[8]; void** Objects; I32 Count; U32 CapacityFlags; };
FIELD(AttachOwner,VectorVtable,0x18); FIELD(AttachOwner,Objects,0x20); FIELD(AttachOwner,Count,0x28); FIELD(AttachOwner,CapacityFlags,0x2c);
struct SavedRecord { U8 pad[0x78]; U32 Values[3]; U8 Flag; };
FIELD(SavedRecord,Values,0x78); FIELD(SavedRecord,Flag,0x84);
struct Curve { void* Vtable; U8 State[0x20]; }; static_assert(sizeof(Curve)==0x28);
struct DistanceWeight { U8 pad[0x48]; I32 Mode; float Constant; Curve Distance; Curve Speed; };
FIELD(DistanceWeight,Mode,0x48); FIELD(DistanceWeight,Constant,0x4c); FIELD(DistanceWeight,Distance,0x50); FIELD(DistanceWeight,Speed,0x78);
struct Position { U8 pad[0x78]; float XYZ[3]; }; FIELD(Position,XYZ,0x78);
struct TypeInfo { void* Id; TypeInfo* Parent; }; FIELD(TypeInfo,Parent,8);
struct AnimationState { void* Resource; U32 Id,Group; I32 Mode,Index; float Frame,Speed; U8 Fading; U8 pad21[3]; float FadeDuration,FadeRemaining,FadeValue; };
static_assert(sizeof(AnimationState)==0x30); FIELD(AnimationState,Resource,0); FIELD(AnimationState,Mode,0x10); FIELD(AnimationState,Index,0x14); FIELD(AnimationState,Frame,0x18); FIELD(AnimationState,Speed,0x1c); FIELD(AnimationState,Fading,0x20); FIELD(AnimationState,FadeDuration,0x24); FIELD(AnimationState,FadeRemaining,0x28); FIELD(AnimationState,FadeValue,0x2c);
struct ModelAnimations { U8 pad[0x48]; void* Model; U8 gap[0x68]; AnimationState Base,Blend,Overlay; float Time; };
FIELD(ModelAnimations,Model,0x48); FIELD(ModelAnimations,Base,0xb8); FIELD(ModelAnimations,Blend,0xe8); FIELD(ModelAnimations,Overlay,0x118); FIELD(ModelAnimations,Time,0x148);
struct Pair24 { U64 Key; void* Reference; U64 Value; }; static_assert(sizeof(Pair24)==0x18); FIELD(Pair24,Reference,8);
struct Pair40 { U8 Value[0x28]; }; static_assert(sizeof(Pair40)==0x28);
struct Map80 { U8 State[0x80]; }; struct Map40 { U8 State[0x40]; };
struct DeferredMaps { U8 pad[0x48]; Map80 First,Second; Map40 Third,Fourth,Fifth; U8 gap[0x40]; game_stl::Vector<Pair24> A,B; game_stl::Vector<Pair40> C,D,E; };
FIELD(DeferredMaps,First,0x48); FIELD(DeferredMaps,Second,0xc8); FIELD(DeferredMaps,Third,0x148); FIELD(DeferredMaps,Fourth,0x188); FIELD(DeferredMaps,Fifth,0x1c8); FIELD(DeferredMaps,A,0x248); FIELD(DeferredMaps,B,0x260); FIELD(DeferredMaps,C,0x278); FIELD(DeferredMaps,D,0x290); FIELD(DeferredMaps,E,0x2a8);
struct GalacticMode { U8 pad[0x320]; void* References[4]; U8 gap[8]; game_stl::String Name; U64 State; U32 Count; };
FIELD(GalacticMode,References,0x320); FIELD(GalacticMode,Name,0x348); FIELD(GalacticMode,State,0x368); FIELD(GalacticMode,Count,0x370);
struct ListNode { ListNode* Previous; ListNode* Next; void* Unknown; void* Member; };
FIELD(ListNode,Next,8); FIELD(ListNode,Member,0x18);
struct ObjectList { void* Unknown; ListNode Sentinel; }; FIELD(ObjectList,Sentinel,8);
struct CategoryType { U8 pad[0x1648]; U64 Categories; }; FIELD(CategoryType,Categories,0x1648);
struct CategoryObject { U8 pad[0x18]; U8 Membership[0x20]; U8 gap[0x260]; CategoryType* Type; U8 gap2[0x97]; U8 TypeSelector; };
FIELD(CategoryObject,Membership,0x18); FIELD(CategoryObject,Type,0x298); FIELD(CategoryObject,TypeSelector,0x337);
struct CategoryOwner { U8 pad[0x88]; game_stl::Vector<ObjectList*> Lists; }; FIELD(CategoryOwner,Lists,0x88);
struct SignalOwner { U8 pad[0x28]; void* Object; U8 Listener[0x30]; }; FIELD(SignalOwner,Object,0x28); FIELD(SignalOwner,Listener,0x30);
struct SignalListener { U8 pad[0x10]; game_stl::Vector<I32> Ids; void* Reference; }; FIELD(SignalListener,Ids,0x10); FIELD(SignalListener,Reference,0x28);
struct SignalObject { U8 pad[0x38]; U8 Signal[0x18]; I32 Id; U8 gap[0x25c]; void* Script; }; FIELD(SignalObject,Signal,0x38); FIELD(SignalObject,Id,0x50); FIELD(SignalObject,Script,0x2b0);
struct WrappedObject { U8 pad[0xf0]; void* Renderable; }; FIELD(WrappedObject,Renderable,0xf0);
// RTTI alD3dTerrainRender, vtable 0x14081b610. Its 14 scratch vectors have stride 0x30.
struct ScratchVector { game_stl::Vector<void*> Storage; U8 Unknown[0x18]; }; static_assert(sizeof(ScratchVector)==0x30); FIELD(ScratchVector,Storage,0);
struct Terrain {
    void* Vtable;
    U8 Pad8[0x8];
    I32 Width;
    I32 Height;
    void* PatchVtable;
    void** Patches;
    I32 PatchCount;
    U32 PatchCapacityFlags;
    U8 Pad30[0x8];
    void* IndexBuffer;
    U8 Pad40[0x10];
    void* VertexBuffer;
    void* AuxBuffer;
    void* Ref60;
    U8 Pad68[0x20];
    void* Ref88;
    void* Ref90;
    U8 Pad98[0x10];
    void* RefA8;
    U8 PadB0[0x10];
    void* RefC0;
    U8 PadC8[0x30];
    void* RefF8;
    void* Ref100;
    void* Ref108;
    U8 Pad110[0x8];
    void* Tree;
    game_stl::Vector<void*> Pointers;
    U8 Pad138[0x18];
    ScratchVector Scratch[14];
    U8 Pad3F0[0x8];
    void* Ref3F8;
    void* Ref400;
    void* Ref408;
};
FIELD(Terrain,Vtable,0x0);
FIELD(Terrain,Width,0x10);
FIELD(Terrain,Height,0x14);
FIELD(Terrain,PatchVtable,0x18);
FIELD(Terrain,Patches,0x20);
FIELD(Terrain,PatchCount,0x28);
FIELD(Terrain,PatchCapacityFlags,0x2c);
FIELD(Terrain,IndexBuffer,0x38);
FIELD(Terrain,VertexBuffer,0x50);
FIELD(Terrain,AuxBuffer,0x58);
FIELD(Terrain,Ref60,0x60);
FIELD(Terrain,Ref88,0x88);
FIELD(Terrain,Ref90,0x90);
FIELD(Terrain,RefA8,0xa8);
FIELD(Terrain,RefC0,0xc0);
FIELD(Terrain,RefF8,0xf8);
FIELD(Terrain,Ref100,0x100);
FIELD(Terrain,Ref108,0x108);
FIELD(Terrain,Tree,0x118);
FIELD(Terrain,Pointers,0x120);
FIELD(Terrain,Scratch,0x150);
FIELD(Terrain,Ref3F8,0x3f8);
FIELD(Terrain,Ref400,0x400);
FIELD(Terrain,Ref408,0x408);

struct SelectionState { void* Models[4]; U8 Active; U8 Pad21[3]; I32 Index; };
FIELD(SelectionState,Models,0); FIELD(SelectionState,Active,0x20); FIELD(SelectionState,Index,0x24);
union SelectionSlots { void* Models[5]; SelectionState State; };
struct MarkerOwner { U8 pad[0x2150]; void* Selected; U8 gap[0xf0]; SelectionSlots Selection; void* Pending; };
FIELD(MarkerOwner,Selected,0x2150); FIELD(MarkerOwner,Selection,0x2248); FIELD(MarkerOwner,Pending,0x2270);
struct SelectedObject { U8 pad[0x58]; I32 Player; }; FIELD(SelectedObject,Player,0x58);
struct PlayerMarker { U8 pad[0x68]; void* Marker; }; FIELD(PlayerMarker,Marker,0x68);
struct MarkerModel { U8 pad[0x13c]; float Color[4]; }; FIELD(MarkerModel,Color,0x13c);
struct ModeCamera { U8 pad[0x90]; void* Camera; }; FIELD(ModeCamera,Camera,0x90);
struct Matrix34 { float M[3][4]; }; static_assert(sizeof(Matrix34)==0x30);
// All of these smart references use slot 1; calls only define RCX after earlier calls.
void Release(void* p) { if(p) Slot<void(*)(void*)>(p,1)(p); }
void ClearReference(void*& p) { if(p) { Release(p); p=nullptr; } }
}
namespace leaf {
bool Reset_Steam_Interfaces_RS(void* self) {
    return engine::steam::Reset_Interfaces(*static_cast<engine::steam::Interfaces*>(self),engine::steam::Shared_Context_Library_Api());
}
REIMPL_REPLACE(0x14006b2e0,leaf::Reset_Steam_Interfaces_RS);

bool Attach_And_Detach_Object_RS(void* self,void* source,void* object,U8 preserve) {
    if(!source || !object) return false;
    auto* owner=static_cast<AttachOwner*>(self);
    I32 capacity=static_cast<I32>(owner->CapacityFlags<<1)>>1;
    if(owner->Count>=capacity) Resize_Pointer_Vector_BV(&owner->VectorVtable,static_cast<U32>(capacity+((capacity/10<10)?10:capacity/10)),0,1);
    owner->Objects[owner->Count]=object; ++owner->Count;
    gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(object),static_cast<GameObjectClass*>(source));
    Detach_Object_And_Children_RN(self,object,preserve);
    return true;
}
REIMPL_REPLACE(0x140379d30,leaf::Attach_And_Detach_Object_RS);

U8 Save_Extended_Path_RS(void* self,void* writer) {
    auto* record=static_cast<SavedRecord*>(self); auto* stream=static_cast<ChunkWriterClass*>(writer);
    U8 result=Save_Path_Record_RN(self,writer);
    result&=static_cast<U8>(stream->Begin_Chunk(0x10000));
    for(U8 i=0;i<4;++i) {
        result&=static_cast<U8>(stream->Begin_Micro_Chunk(i));
        result&=static_cast<U8>(stream->Write(i<3?static_cast<const void*>(record->Values+i):static_cast<const void*>(&record->Flag),i<3?4:1,nullptr));
        result&=static_cast<U8>(stream->End_Micro_Chunk());
    }
    result&=static_cast<U8>(stream->End_Chunk()); return result;
}
REIMPL_REPLACE(0x140684be0,leaf::Save_Extended_Path_RS);

float Evaluate_Distance_Weight_RS(void* self,void* first,void* second) {
    if(!first) return 0.0f;
    auto* weight=static_cast<DistanceWeight*>(self); const I32 mode=weight->Mode;
    if(mode==0) return weight->Constant;
    if(mode<1 || mode>3) return 0.0f;
    float distance=0.0f;
    if(mode!=2) {
        if(!second) return 0.0f;
        auto* a=static_cast<Position*>(first); auto* b=static_cast<Position*>(second);
        float x=a->XYZ[0]-b->XYZ[0],y=a->XYZ[1]-b->XYZ[1],z=a->XYZ[2]-b->XYZ[2];
        float sum=(x*x+y*y)+z*z;
        distance=foundation::Square_Root(sum);
        // signature from call sites 0x1405e923e / 0x1405e92e9: RCX curve, XMM1 distance, float XMM0; slot 2.
        distance=Slot<float(*)(void*,float)>(&weight->Distance,2)(&weight->Distance,distance);
        if(mode==1) return distance;
    }
    float speed=Get_Speed_Fraction_RN(first);
    // signature from call sites 0x1405e9257 / 0x1405e928b: RCX curve, XMM1 speed, float XMM0; slot 2.
    speed=Slot<float(*)(void*,float)>(&weight->Speed,2)(&weight->Speed,speed);
    return mode==2?speed:speed*distance;
}
REIMPL_REPLACE(0x1405e91a0,leaf::Evaluate_Distance_Weight_RS);

void* GalacticModeClass_Delete_RS(void* self,U32 flags) {
    auto* mode=static_cast<GalacticMode*>(self); *static_cast<const void**>(self)=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data();
    // signature from call site 0x1404b14bf: RCX reference, EDX original deletion flags, slot 1.
    if(mode->References[0]) { Slot<void(*)(void*,U32)>(mode->References[0],1)(mode->References[0],flags); mode->References[0]=nullptr; }
    // signature from call sites 0x1404b14d8/14f1/150a: only RCX is defined, slot 1.
    for(int i=1;i<4;++i) ClearReference(mode->References[i]);
    mode->State=0; mode->Count=0; game_stl::Tidy(&mode->Name);
    // signature from call sites 0x1404b158a/159c/15ae/15c0: only RCX, slot 1.
    for(int i=3;i>=0;--i) Release(mode->References[i]);
    GameModeClass_Destroy_RO(self);
    if(flags&1) game_stl::Game_Delete(self,0x378);
    return self;
}
REIMPL_REPLACE(0x1404b1490,leaf::GalacticModeClass_Delete_RS);

void Flush_Deferred_Maps_RS(void* self) {
    auto* maps=static_cast<DeferredMaps*>(self);
    // Output lives at rsp+0x20 through rsp+0x30; helper result is 16 bytes.
    U64 output[2];
    auto insert24=[&](void* map,game_stl::Vector<Pair24>& values) {
        if(values.Last-values.First) { U32 i=0; do { Insert_Reference_Value_RP(map,output,values.First+i); ++i; } while(static_cast<U64>(i)<static_cast<U64>(values.Last-values.First)); }
    };
    auto insert40=[&](void* map,game_stl::Vector<Pair40>& values) {
        if(values.Last-values.First) { U32 i=0; do { Insert_Pair_Vector_RO(map,output,values.First+i); ++i; } while(static_cast<U64>(i)<static_cast<U64>(values.Last-values.First)); }
    };
    insert24(&maps->First,maps->A); insert24(&maps->Second,maps->B);
    insert40(&maps->Third,maps->C); insert40(&maps->Fourth,maps->D); insert40(&maps->Fifth,maps->E);
    auto clear24=[](game_stl::Vector<Pair24>& values) {
        auto* p=values.First; auto* end=values.Last;
        // signature from call sites 0x14058a060/0x14058a09c: RCX reference only, slot 1.
        if(p!=end) { do { Release(p->Reference); ++p; } while(p!=end); p=values.First; }
        values.Last=p;
    };
    auto clear40=[](game_stl::Vector<Pair40>& values) {
        auto* p=values.First; auto* end=values.Last;
        if(p!=end) { do { Destroy_Reference_Record_RB(p); ++p; } while(p!=end); p=values.First; }
        values.Last=p;
    };
    clear24(maps->A); clear24(maps->B); clear40(maps->C); clear40(maps->D); clear40(maps->E);
}
REIMPL_REPLACE(0x140589d90,leaf::Flush_Deferred_Maps_RS);

float Sum_Category_Weights_RS(void* self,U64 categories,void* player,U8 desired,float factor) {
    auto* owner=static_cast<CategoryOwner*>(self); float sum=0.0f;
    if(owner->Lists.Last-owner->Lists.First==0) return sum;
    U32 i=0; do {
        void* entry=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<I32>(i));
        if(entry && (!player || (!Has_Flagged_Child_68_AR(player) && static_cast<U8>(Flag_Table_Is_Clear_For_Entry(player,entry))==desired))) {
            auto* list=owner->Lists.First[i]; auto* end=&list->Sentinel; auto* node=end->Next;
            while(node!=end) {
                auto* object=node->Member?reinterpret_cast<CategoryObject*>(reinterpret_cast<Word>(node->Member)-offsetof(CategoryObject,Membership)):nullptr;
                auto* type=object->TypeSelector==0xff?static_cast<CategoryType*>(Query_Slot2_Then_Forward(object)):object->Type;
                if(type->Categories&categories) {
                    const float speed=Get_Speed_Fraction_RN(object);
                    const float weight=1.0f-(1.0f-speed)*factor; // .rdata 0x1407ffaf8 = 1.0f
                    sum=sum+Get_Type_Scaled_Value_MC(type)*weight;
                }
                node=node->Next;
            }
        }
        ++i;
    } while(static_cast<U64>(i)<static_cast<U64>(owner->Lists.Last-owner->Lists.First));
    return sum;
}
REIMPL_REPLACE(0x140656400,leaf::Sum_Category_Weights_RS);

// Direct callers ignore RAX (14003401a/34288, 14027191f/198c, 14029fcc8,
// 1403059f6/5a29/5a53/5a6a, 14034fd38, 140358a10, 14039c814,
// 1403a7208, 1403bfc0b, 1404ec3f7, 1405dab53, 1406a8097);
// 140347d91 tail-forwards the same void update.
void Update_Model_Animations_RS(void* self,float time,U8 force) {
    auto* model=static_cast<ModelAnimations*>(self);
    // UCOMISS equality includes unordered (no JP branch in original).
    if(model->Blend.Resource && (model->Blend.Speed==0.0f || std::isnan(model->Blend.Speed))) {
        model->Blend.Speed=model->Base.Speed;
        if(model->Blend.Speed==0.0f || std::isnan(model->Blend.Speed)) model->Blend.Speed=1.0f;
    }
    U8 blend=static_cast<U8>(Advance_Model_Animation_State_RO(self,&model->Blend,time));
    U8 base=static_cast<U8>(Advance_Model_Animation_State_RO(self,&model->Base,time));
    U8 overlay=static_cast<U8>(Advance_Model_Animation_State_RO(self,&model->Overlay,time));
    void* render=model->Model;
    if(render) {
        // signature from call site 0x140265336: RCX render, RDX loaded vtable; RAX type chain (slot 4).
        auto* type=Slot<TypeInfo*(*)(void*,void*)>(render,4)(render,*static_cast<void**>(render));
        while(type && type!=engine::graphics::Hierarchy_Type<TypeInfo>()) type=type->Parent;
        if(!type) render=nullptr;
    }
    if(base==1 || (force && model->Base.Resource)) {
        if(blend==1) {
            float weight=1.0f;
            if(model->Blend.Fading==1) {
                weight=1.0f-model->Blend.FadeRemaining/model->Blend.FadeDuration;
                model->Blend.FadeValue=weight;
            }
            if(render) Set_Model_Animation_Pair_RO(render,model->Blend.Resource,model->Blend.Frame,model->Base.Resource,model->Base.Frame,weight);
        } else if(render) Set_Model_Animation_PF(render,model->Base.Resource,model->Base.Frame);
    }
    if((overlay || force) && render) {
        if(model->Overlay.Mode==2) { alHModel_Attach_Animation_NM(render,nullptr,0.0f); model->Overlay.Index=-1; }
        else alHModel_Attach_Animation_NM(render,model->Overlay.Resource,model->Overlay.Frame);
    }
    model->Time=time;
}
REIMPL_REPLACE(0x140265280,leaf::Update_Model_Animations_RS);

void Restore_Model_Animations_RS(void* self,float time) {
    // Slot frames are already at the save boundary. The loader clears the
    // transient model clock, so an ordinary update here would advance the
    // saved pose by the entire session and prematurely finish one-shots.
    static_cast<ModelAnimations*>(self)->Time=time;
    Update_Model_Animations_RS(self,time,1);
}

Word Handle_Target_Signal_RS(void* self,void* signal,U32 code) {
    auto* listener=static_cast<SignalListener*>(self);
    auto* object=signal?reinterpret_cast<SignalObject*>(reinterpret_cast<Word>(signal)-offsetof(SignalObject,Signal)):nullptr;
    if(code==16) {
        const auto count=listener->Ids.Last-listener->Ids.First;
        if(count) listener->Ids.Last=listener->Ids.First;
        if(!listener->Reference) return static_cast<Word>(count);
        // signature from call site 0x14072c191: RCX reference, unchanged RDX signal, R8D code, RAX forwarded (slot 1).
        Word result=Slot<Word(*)(void*,void*,U32)>(listener->Reference,1)(listener->Reference,signal,code);
        listener->Reference=nullptr; return result;
    }
    if(!object || (code!=5 && code!=8)) return 0; // incoming RAX is not a usable result (rule 5).
    const U32 id=static_cast<U32>(object->Id);
    Word result=id;
    auto* end=listener->Ids.Last;
    for(auto* p=listener->Ids.First;p!=end;++p) if(static_cast<U32>(*p)==id) {
        std::memmove(p,p+1,static_cast<std::size_t>(end-(p+1))*4);
        result=reinterpret_cast<Word>(p); --listener->Ids.Last; break;
    }
    if(code==8) return result;
    auto* owner=reinterpret_cast<SignalOwner*>(reinterpret_cast<Word>(self)-offsetof(SignalOwner,Listener));
    void* wrapper=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(owner));
    if(wrapper) {
        // signature from call site 0x14072c250: RCX wrapper only; RAX type chain, slot 4.
        auto* type=Slot<TypeInfo*(*)(void*)>(wrapper,4)(wrapper);
        while(type && !engine::lua::Type_Matches(type,0x140a44a40)) type=type->Parent;
        if(!type) wrapper=nullptr;
    }
    if(wrapper && static_cast<WrappedObject*>(wrapper)->Renderable && !tiny::Get_Qword_Field<0x120>(wrapper)) {
        void* render=static_cast<WrappedObject*>(wrapper)->Renderable;
        void* target=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(render));
        void* value=Wrap_Game_Object_RP(object->Script,target,1);
        Retain_First_Target_And_Register_CP(wrapper,value);
    }
    void* adjusted=owner?self:nullptr;
    return Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),object?&object->Signal:nullptr,adjusted,5);
}
REIMPL_REPLACE(0x14072c130,leaf::Handle_Target_Signal_RS);

Word alD3dTerrainRender_Destroy_RS(void* self) {
    engine::graphics::Destroy_Terrain_Renderer(self);
    // Original RAX is the base table address, discarded by the deleting
    // destructor and direct callers. A destroyed native owner has no interface.
    return 0;
}
REIMPL_REPLACE(0x14018e830,leaf::alD3dTerrainRender_Destroy_RS);
// All three callers (1403d69d9, 1403dd2b9, 1403de7e8) ignore RAX and call
// operator new before reading it. This routine is not a vtable/callback entry.
void Update_Selection_Marker_RS(void* self,const float* point) {
    auto* owner=static_cast<MarkerOwner*>(self);
    if(reinterpret_cast<Word>(self)==Word{0}-offsetof(MarkerOwner,Selection)) return;
    if(reimpl::original<bool(*)(void*)>(0x14030a6a0)(self)) return;
    if(!owner->Selected) { Remove_Pending_Selection_OZ(self); return; }
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    auto* player=static_cast<PlayerMarker*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<SelectedObject*>(owner->Selected)->Player));
    void* marker=player->Marker;
    if(Is_Visible_To_Player_RN(owner->Selected,-1)!=1) {
        for(int i=0;i<4;++i) {
            game_stl::String name;
            // The seven bytes and terminator are copied from .rdata 0x140817d08.
            std::memcpy(name.Buffer,"Neutral",7);
            name.Buffer[7]=0; name.Size=7; name.Capacity=15;
            marker=Find_Named_Element_Entry((&engine::factions::Primary()),&name);
            game_stl::Tidy(&name);
        }
    }
    if(!marker) { Remove_Pending_Selection_OZ(self); return; }
    if(!mode) return;
    // signature from call site 0x1403c9c01: RCX mode only, EAX mode id; slot 28.
    if(Slot<I32(*)(void*)>(mode,28)(mode)!=0) return;
    auto current=[&]() { return owner->Selection.Models[owner->Selection.State.Index]; };
    if(!owner->Selection.State.Active || owner->Pending!=marker) {
        Remove_Pending_Selection_OZ(self); owner->Selection.State.Index=0; owner->Pending=marker;
        // signature from call site 0x1403c9c82: RCX mode only, RAX scene; slot 32.
        void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
        // signature from call site 0x1403c9c9d: RCX scene, RDX model, R8 loaded vtable; slot 5.
        Slot<void(*)(void*,void*,void*)>(scene,5)(scene,current(),*static_cast<void**>(scene));
        Set_Flag_Pair(current(),0);
        leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(current())),1);
        const float aspect=static_cast<float>(static_cast<U64>(*engine::simulation::Synchronizer_Field<U32,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());
        Set_Model_Animation_State_RO(current(),0,0,1,0.0f,1.0f,aspect,0);
        auto* color=static_cast<const float*>(Select_Field_By_Current(marker,0));
        float copy[4]; Copy_Float4(copy,color); // rsp+0x50 through +0x60, 16 bytes.
        auto* render=static_cast<MarkerModel*>(game::Get_Hierarchy_Model(current()));
        render->Color[0]=copy[0]; render->Color[1]=copy[1]; render->Color[2]=copy[2]; render->Color[3]=1.0f;
        tiny::Do_Nothing();
    }
    // Camera output occupies rbp-0x50..-0x20 (rsp+0xb0..0xe0), 0x30 bytes.
    Matrix34 camera;
    reimpl::original<void(*)(void*,Matrix34*)>(0x1402619f0)(static_cast<ModeCamera*>(mode)->Camera,&camera);
    float forward[4]={camera.M[0][3]-point[0],camera.M[1][3]-point[1],camera.M[2][3]-point[2],0};
    normalize_constraint_vector(forward);
    const float x=forward[0],y=forward[1],z=forward[2];
    float right[4]={z*0.0f-y,-(z*0.0f-x),y*0.0f-x*0.0f,0};
    normalize_constraint_vector(right);
    const float rx=right[0],ry=right[1],rz=right[2];
    float up[4]={y*rz-ry*z,-(x*rz-rx*z),x*ry-rx*y,0};
    normalize_constraint_vector(up);
    Matrix34 transform={{{rx,up[0],x,point[0]},{ry,up[1],y,point[1]},{rz,up[2],z,point[2]}}};
    // ModelClass slot 5, implementation 140265fb0 -> alRenderable slot 11.
    // Implementations 14013f7c0 (alBlob) / 14012c6a0 (alHModel) read RCX and RDX
    // only. The known signature excludes the matrix-construction scratch XMM1..3.
    Slot<void(*)(void*,const Matrix34*)>(current(),5)(current(),&transform);
    owner->Selection.State.Active=1;
}
REIMPL_REPLACE(0x1403c9ab0,leaf::Update_Selection_Marker_RS);

}
