#include "game/saves/owner_animation.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ai/force_evaluator.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/render/skeleton_count.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/text/text_crawl.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/leaf/leaf_gl/leaf_api_gl.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/render/model_animations.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/modes/mode_resource_cleanup.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_sync.hpp"
#include <mutex>
#include "game/platform/steam_callbacks.hpp"
#include "game/platform/steam_lifecycle.hpp"
#include <memory>
#include "game/platform/steam_context.hpp"
#include "game/net/primary_network.hpp"
#include "leaf_api_ro.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/anim/animation_math.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_rf/leaf_api_rf.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include <windows.h>
#include <emmintrin.h>
#include <cmath>
#include <cstring>

namespace {
using Word = std::uintptr_t;
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
#define OFF(T, F, N) static_assert(offsetof(T, F) == N)

// Game object views, from the field accesses in 140504880 and 1406dbd50.
struct TypeRO {
    std::uint8_t pad00[0x1e]; std::uint8_t Enabled; std::uint8_t pad1f[0xb0];
    std::uint8_t AllowsSpecial; std::uint8_t padD0[3]; std::uint8_t Excluded;
    std::uint8_t padD4[0x1648-0xd4]; std::uint64_t Categories;
    std::uint8_t pad1650[8]; std::uint64_t AlternateCategories;
    std::uint8_t pad1660[0x169c-0x1660]; std::int32_t Movement;
};
OFF(TypeRO,Enabled,0x1e); OFF(TypeRO,AllowsSpecial,0xcf); OFF(TypeRO,Excluded,0xd3);
OFF(TypeRO,Categories,0x1648); OFF(TypeRO,AlternateCategories,0x1658); OFF(TypeRO,Movement,0x169c);
struct ObjectRO {
    void* Vtable; std::uint8_t pad08[0x10]; std::uint8_t Membership[0x20];
    std::uint8_t Signal[0x20]; std::int32_t Player; std::uint8_t pad5c[0x1c];
    float X,Y; std::uint8_t pad80[0xb8-0x80]; void* Planet;
    std::uint8_t padC0[0x188-0xc0]; void* Orders;
    std::uint8_t pad190[0x298-0x190]; TypeRO* Type;
    std::uint8_t pad2a0[0x336-0x2a0]; std::uint8_t FleetFlag;
    std::uint8_t pad337[0x11]; std::uint8_t BehaviorFlag;
    std::uint8_t pad349[0x3a0-0x349]; std::uint8_t Flags;
};
OFF(ObjectRO,Membership,0x18); OFF(ObjectRO,Signal,0x38); OFF(ObjectRO,Player,0x58);
OFF(ObjectRO,X,0x78); OFF(ObjectRO,Y,0x7c); OFF(ObjectRO,Planet,0xb8);
OFF(ObjectRO,Orders,0x188); OFF(ObjectRO,Type,0x298); OFF(ObjectRO,FleetFlag,0x336);
OFF(ObjectRO,BehaviorFlag,0x348); OFF(ObjectRO,Flags,0x3a0);
struct OrdersRO { std::uint8_t pad00[0x20]; void* Active; }; OFF(OrdersRO,Active,0x20);
struct DemolitionRO {
    void* Vtable; std::uint8_t pad08[0x178]; float Probability, Base, Scale;
    std::uint8_t pad18c[0xc]; std::uint64_t Context; std::uint32_t Mode;
    std::uint32_t Position[3]; std::uint32_t Flags; float Amount;
};
OFF(DemolitionRO,Probability,0x180); OFF(DemolitionRO,Base,0x184); OFF(DemolitionRO,Scale,0x188);
OFF(DemolitionRO,Context,0x198); OFF(DemolitionRO,Mode,0x1a0); OFF(DemolitionRO,Position,0x1a4);
OFF(DemolitionRO,Flags,0x1b0); OFF(DemolitionRO,Amount,0x1b4);

// MSVC tree node used by Draw3DTextCrawlClass and Steam peer tracking.
struct TreeRO {
    TreeRO* Left; TreeRO* Parent; TreeRO* Right;
    std::uint8_t Color, Nil; std::uint8_t pad1a[6]; std::uint64_t Key; void* Value;
};
OFF(TreeRO,Left,0); OFF(TreeRO,Parent,8); OFF(TreeRO,Right,0x10);
OFF(TreeRO,Nil,0x19); OFF(TreeRO,Key,0x20); OFF(TreeRO,Value,0x28);
struct TreeHeaderRO { TreeRO* Head; std::uint64_t Count; };
OFF(TreeHeaderRO,Head,0); OFF(TreeHeaderRO,Count,8);
struct CrawlRO {
    void* Vtable; std::uint8_t pad08[8]; std::uint8_t TextRecord[0x50];
    void* Ref60; void* Ref68; void* Ref70; std::uint8_t pad78[8]; void* Ref80; void* Ref88;
    std::uint8_t pad90[0x28]; game_stl::String Text; TreeHeaderRO Items;
    std::uint64_t Cached; std::uint8_t OwnsItems;
};
OFF(CrawlRO,TextRecord,0x10); OFF(CrawlRO,Ref60,0x60); OFF(CrawlRO,Ref68,0x68);
OFF(CrawlRO,Ref70,0x70); OFF(CrawlRO,Ref80,0x80); OFF(CrawlRO,Ref88,0x88);
OFF(CrawlRO,Text,0xb8); OFF(CrawlRO,Items,0xd8); OFF(CrawlRO,Cached,0xe8); OFF(CrawlRO,OwnsItems,0xf0);
void Free_Tree_Spine(TreeHeaderRO* tree) {
    auto* node=tree->Head->Parent;
    while(!node->Nil) {
        reimpl::original<void(*)(void*,void*,void*)>(0x14006c2e0)(tree,tree,node->Right);
        auto* next=node->Left; game_stl::Game_Delete(node,0x30); node=next;
    }
}
struct LocomotorRO {
    void* Vtable; void* RefVtable; std::uint64_t RefData; void* SignalVtable;
    std::uint8_t pad20[0x20]; game_stl::Vector<void*> Pointers;
};
OFF(LocomotorRO,RefVtable,8); OFF(LocomotorRO,SignalVtable,0x18);
OFF(LocomotorRO,Pointers,0x40);
static_assert(sizeof(LocomotorRO)==0x58);
struct FreeStoreRO { std::uint8_t pad00[0x28]; std::uint8_t Listener[8]; }; OFF(FreeStoreRO,Listener,0x28);
struct TypeChainRO { void* Tag; TypeChainRO* Parent; }; OFF(TypeChainRO,Parent,8);
struct PointerArrayRO { void* Vtable; ObjectRO** Data; std::int32_t Count; };
OFF(PointerArrayRO,Data,8); OFF(PointerArrayRO,Count,0x10);
struct ListenerRO {
    std::uint8_t pad00[0x30]; std::uint8_t Signal[0x10]; std::int32_t Total, Remaining, Pending;
};
OFF(ListenerRO,Signal,0x30); OFF(ListenerRO,Total,0x40); OFF(ListenerRO,Remaining,0x44); OFF(ListenerRO,Pending,0x48);
struct HardpointTypeRO { std::uint8_t pad00[0x4d]; std::uint8_t IsLevel; }; OFF(HardpointTypeRO,IsLevel,0x4d);
struct HardpointRO { std::uint8_t pad00[0x20]; HardpointTypeRO* Type; float Value; };
OFF(HardpointRO,Type,0x20); OFF(HardpointRO,Value,0x28);
struct HardpointArrayRO { void* Vtable; HardpointRO** Data; std::int32_t Count; };
OFF(HardpointArrayRO,Data,8); OFF(HardpointArrayRO,Count,0x10);
struct HardpointOwnerRO { std::uint8_t pad00[0x2d0]; HardpointArrayRO* Hardpoints; }; OFF(HardpointOwnerRO,Hardpoints,0x2d0);
struct MembershipOwnerRO { std::uint8_t pad00[0xd8]; void* Members; }; OFF(MembershipOwnerRO,Members,0xd8);

struct ModelAnimationRO {
    std::uint8_t pad00[0x30]; std::uint8_t Flags; std::uint8_t pad31[0xe8-0x31]; void* Skeleton;
    std::uint8_t padF0[0x80]; std::uint32_t Mode; std::uint8_t pad174[4];
    void* First; float Blend; std::uint8_t pad184[4]; void* Second; float Frame, Weight;
};
OFF(ModelAnimationRO,Flags,0x30); OFF(ModelAnimationRO,Skeleton,0xe8); OFF(ModelAnimationRO,Mode,0x170);
OFF(ModelAnimationRO,First,0x178); OFF(ModelAnimationRO,Blend,0x180); OFF(ModelAnimationRO,Second,0x188);
OFF(ModelAnimationRO,Frame,0x190); OFF(ModelAnimationRO,Weight,0x194);
struct TerrainRO { std::uint8_t pad00[0x338]; void* Grid; }; OFF(TerrainRO,Grid,0x338);
struct CellRO { std::uint8_t pad00[0x18]; std::uint16_t X,Y; }; OFF(CellRO,X,0x18); OFF(CellRO,Y,0x1a);
struct FloatPairRO { float X,Y; };
struct CameraStateRO {
    std::uint8_t pad00[0x30]; float Near,Far; std::uint8_t pad38[0xc]; std::uint32_t Projection;
    std::uint8_t pad48[8]; float Left,Right,Bottom,Top;
};
OFF(CameraStateRO,Near,0x30); OFF(CameraStateRO,Far,0x34); OFF(CameraStateRO,Projection,0x44);
OFF(CameraStateRO,Left,0x50); OFF(CameraStateRO,Right,0x54); OFF(CameraStateRO,Bottom,0x58); OFF(CameraStateRO,Top,0x5c);
struct CameraRO { std::uint8_t pad00[0x40]; CameraStateRO* State; }; OFF(CameraRO,State,0x40);
struct DrawVectorRO { void* Vtable; std::uint64_t Data,CountAndFlags; };
OFF(DrawVectorRO,Data,8); OFF(DrawVectorRO,CountAndFlags,0x10); static_assert(sizeof(DrawVectorRO)==0x18);
struct SceneRO { void* Vtable; std::uint32_t Flags; std::uint8_t pad0c[4]; DrawVectorRO Layers[6]; CameraRO* Camera; };
OFF(SceneRO,Flags,8); OFF(SceneRO,Layers,0x10); OFF(SceneRO,Camera,0xa0);
struct TransformRO {
    void* Vtable; std::uint8_t pad08[0x29]; std::uint8_t Flags; std::uint8_t pad32[6];
    float Local[12]; float Parent[12];
};
OFF(TransformRO,Flags,0x31); OFF(TransformRO,Local,0x38); OFF(TransformRO,Parent,0x68);

// Animation state is exactly the 0x30-byte record constructed by 140278e50.
struct AnimationStateRO {
    void* Resource; std::uint32_t Id,Group,Mode,Index; float Frame,Speed;
    std::uint8_t Fading; std::uint8_t pad21[3]; float FadeDuration,FadeRemaining,FadeValue;
};
OFF(AnimationStateRO,Resource,0); OFF(AnimationStateRO,Id,8); OFF(AnimationStateRO,Group,0xc);
OFF(AnimationStateRO,Mode,0x10); OFF(AnimationStateRO,Index,0x14); OFF(AnimationStateRO,Frame,0x18);
OFF(AnimationStateRO,Speed,0x1c); OFF(AnimationStateRO,Fading,0x20); OFF(AnimationStateRO,FadeDuration,0x24);
OFF(AnimationStateRO,FadeRemaining,0x28); OFF(AnimationStateRO,FadeValue,0x2c); static_assert(sizeof(AnimationStateRO)==0x30);
struct ModelRO {
    void* Vtable; std::uint32_t RefCount; std::uint8_t pad0c[4]; void* RefVtable; std::uint64_t RefData;
    std::uint64_t State20,State28,State30,State38; float Scale; std::uint8_t pad44[4];
    void* RenderObject; std::uint64_t State50,State58; std::uint32_t State60; std::uint8_t pad64[4];
    void* Ref68; std::uint64_t State70; float Red,Green,Blue,Alpha;
    std::int32_t Index; std::uint8_t Flag; std::uint8_t pad8d[3]; std::uint64_t State90;
    std::uint32_t State98; float RadiusX,RadiusY,RadiusZ; std::int64_t Key; void* Animations;
    AnimationStateRO Current,Previous,Overlay; float Time;
};
OFF(ModelRO,RefCount,8); OFF(ModelRO,RefVtable,0x10); OFF(ModelRO,RefData,0x18);
OFF(ModelRO,State20,0x20); OFF(ModelRO,State28,0x28); OFF(ModelRO,State30,0x30); OFF(ModelRO,State38,0x38);
OFF(ModelRO,Scale,0x40); OFF(ModelRO,RenderObject,0x48); OFF(ModelRO,State50,0x50); OFF(ModelRO,State58,0x58);
OFF(ModelRO,State60,0x60); OFF(ModelRO,Ref68,0x68); OFF(ModelRO,State70,0x70);
OFF(ModelRO,Red,0x78); OFF(ModelRO,Green,0x7c); OFF(ModelRO,Blue,0x80); OFF(ModelRO,Alpha,0x84);
OFF(ModelRO,Index,0x88); OFF(ModelRO,Flag,0x8c); OFF(ModelRO,State90,0x90); OFF(ModelRO,State98,0x98);
OFF(ModelRO,RadiusX,0x9c); OFF(ModelRO,RadiusY,0xa0); OFF(ModelRO,RadiusZ,0xa4); OFF(ModelRO,Key,0xa8);
OFF(ModelRO,Animations,0xb0); OFF(ModelRO,Current,0xb8); OFF(ModelRO,Previous,0xe8); OFF(ModelRO,Overlay,0x118); OFF(ModelRO,Time,0x148);
}

namespace leaf {
bool DemolitionAbilityClass_Activate_RO(void* self, void* owner, void* target) {
    auto* ability=static_cast<DemolitionRO*>(self); auto* object=static_cast<ObjectRO*>(owner);
    // signature from call site 1406f6648: RCX owner, EDX=0x33, R8 untouched target.
    void* behavior=Slot<void*(*)(void*,std::uint32_t,void*)>(owner,2)(owner,0x33,target);
    if(!behavior) return false;
    // signature from call site 1406f6663: RCX self, RDX owner, R8 target, R9 self vtable; AL tested.
    if(!Slot<bool(*)(void*,void*,void*,void*)>(self,5)(self,owner,target,ability->Vtable) || !ability->Context ||
       !object->Orders || static_cast<OrdersRO*>(object->Orders)->Active) return false;
    if(!Check_Target_With_Script_Override(self,owner,target,nullptr) ||
       Check_Target_Exclusion_With_Script_Override(self,owner,target,nullptr) ||
       leaf_h::Random_Unit()>=ability->Probability) return false;
    Apply_Effect_To_Two_Objects_CG(self,owner,target);
    float amount=Get_Modified_Speed_RJ(static_cast<ObjectRO*>(target)->Type,target)*ability->Scale;
    amount=amount+ability->Base;
    Start_Pending_Action_RJ(behavior,owner,target,ability->Context,ability->Mode,amount,ability->Amount,ability->Flags,ability->Position);
    return true;
}
REIMPL_REPLACE(0x1406f6620,leaf::DemolitionAbilityClass_Activate_RO);

Word Draw3DTextCrawlClass_Destroy_RO(void* self) {return engine::text::Destroy_Text_Crawl(self);}
REIMPL_REPLACE(0x1405d8d00,leaf::Draw3DTextCrawlClass_Destroy_RO);

void* TeamLocomotorBehaviorClass_Create_RO() {
    behaviors::Native_Locomotor_Dispatch(behaviors::LocomotorKind::Team);
    behaviors::Locomotor_Curve_Basis();
    auto* object=static_cast<LocomotorRO*>(game_stl::Game_New(0x58)); if(!object) return nullptr;
    try {
        Construct_Locomotor_Common_RG(object);
        behaviors::Install_Locomotor_Dispatch(object,behaviors::LocomotorKind::Team);
        object->Pointers={}; return object;
    } catch(...) {
        // Common constructs BehaviorClass before its potentially throwing table/basis setup.
        static_cast<BehaviorClass*>(static_cast<void*>(object))->BehaviorClass::~BehaviorClass();
        game_stl::Game_Delete(object,0x58);
        throw;
    }
}
REIMPL_REPLACE(0x14062f730,leaf::TeamLocomotorBehaviorClass_Create_RO);

bool SpaceFreeStoreClass_Remove_RO(void* self,void* object) {
    if(!(AIFreeStoreClass_Remove_RF(self,object)&0xff)) return false;
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),object?static_cast<ObjectRO*>(object)->Signal:nullptr,
                                   self?static_cast<FreeStoreRO*>(self)->Listener:nullptr,0x16);
    return true;
}
REIMPL_REPLACE(0x1406907d0,leaf::SpaceFreeStoreClass_Remove_RO);

Word Attach_Matching_Object_Signals_RO(void* self,void* object,std::int32_t player,void* array) {
    if(!object) return 0;
    // signature from call site 14073dbb5: RCX=RDX object, R8D player and R9 array untouched, slot 4.
    auto* type=Slot<TypeChainRO*(*)(void*,void*,std::int32_t,void*)>(object,4)(object,object,player,array);
    if(!type) return 0;
    while(type!=reimpl::at<TypeChainRO>(0x140a441e0)) { type=type->Parent; if(!type) return 0; }
    Set_Ref_Field_28(self,object);
    auto* listener=static_cast<ListenerRO*>(self); auto* objects=static_cast<PointerArrayRO*>(array);
    listener->Total=objects->Count; listener->Remaining=listener->Total; listener->Pending=listener->Total;
    Word result=static_cast<std::uint32_t>(listener->Total);
    if(!listener->Total) return result;
    for(std::int32_t i=0;i<objects->Count;++i) {
        result=reinterpret_cast<Word>(objects->Data);
        auto* item=objects->Data[i]; if(item->Player==player)
            result=Attach_Signal_If_Present_QP(statics::Signal_Generator(),item?item->Signal:nullptr,listener->Signal,0x10);
    }
    return result;
}
REIMPL_REPLACE(0x14073db90,leaf::Attach_Matching_Object_Signals_RO);

float Get_Level_Hardpoint_Ratio_RO(void* self) {
    auto* owner=static_cast<HardpointOwnerRO*>(self); auto* points=owner->Hardpoints;
    if(!points || points->Count<=0) return 0.0f;
    const std::int32_t count=points->Count; std::int32_t levels=0;
    for(std::int32_t i=0;i<count;++i) if(points->Data[i] && points->Data[i]->Type->IsLevel==1) ++levels;
    if(levels<1 || static_cast<std::uint32_t>(levels)==Count_Destroyed_Level_Hardpoints_CL(self)) return 0.0f;
    float value=0.0f,limit=0.0f;
    for(std::int32_t i=0;i<count;++i) {
        auto* point=owner->Hardpoints->Data[i];
        if(point->Type->IsLevel==1) { value=value+point->Value; limit=limit+Get_Modified_Mode_Value_RI(point); }
    }
    return value!=0.0f && limit!=0.0f ? value/limit : 0.0f;
}
REIMPL_REPLACE(0x140396070,leaf::Get_Level_Hardpoint_Ratio_RO);

Word Attach_Eligible_Path_Object_RO(void* self,void* argument) {
    auto* owner=static_cast<MembershipOwnerRO*>(self); auto* object=static_cast<ObjectRO*>(argument);
    if(!object || !owner->Members) return 0;
    auto* type=object->Type;
    if(!type || type->Excluded || type->Movement==-1 || ((object->Flags&0x80) && !type->AllowsSpecial)) return 0;
    // signature from call site 1405048fc: RCX object, EDX=1, slot 2, RAX receiver.
    void* behavior=Slot<void*(*)(void*,std::uint32_t)>(object,2)(object,1);
    if(behavior) {
        if(object->BehaviorFlag!=0xff) {
            // signature from call site 140504916: RCX behavior, RDX vtable, slot 70; AL tested.
            const auto status=Slot<Word(*)(void*,void*)>(behavior,70)(behavior,*static_cast<void**>(behavior));
            if(!(status&0xff)) return status;
        }
        // signature from call site 14050492a: RCX behavior only, slot 69; AL tested.
        const auto status=Slot<Word(*)(void*)>(behavior,69)(behavior);
        if(status&0xff) return status;
    }
    if(static_cast<std::uint32_t>(type->Movement)-2u<=2) {
        std::int32_t cell[2]={_mm_cvttss_si32(_mm_set_ss((engine::modes::Terrain_Grid().Offset_X+object->X)/ engine::modes::Terrain_Grid().Cell_Width)),
                              _mm_cvttss_si32(_mm_set_ss((engine::modes::Terrain_Grid().Offset_Y+object->Y)/ engine::modes::Terrain_Grid().Cell_Height))};
        const auto flags=Query_Regional_Path_Flags_CS(&engine::modes::Collision_Grid(),cell,0);
        if(flags&0x22) return flags;
    }
    Attach_Intrusive_Membership_BP(owner->Members,object->Membership,1);
    return Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->Signal,self,0x10);
}
REIMPL_REPLACE(0x140504880,leaf::Attach_Eligible_Path_Object_RO);

void Set_Model_Animation_Pair_RO(void* self,void* first,float blend,void* second,float frame,float weight) {
    auto* model=static_cast<ModelAnimationRO*>(self);
    // Rule 7: sole direct caller 1402653e2 ignores RAX (continues at 14026540c); no vtable/data entry.
    if(first) {
        const auto count=engine::graphics::Skeleton_Count(model->Skeleton);
        // signature from call site 14012d12f: RCX first, R8 vtable, slot 8; EAX incremented. RDX is volatile (unused position).
        if(count!=Slot<std::uint32_t(*)(void*,Word,void*)>(first,8)(first,0,*static_cast<void**>(first))+1u) { Set_Model_Animation_PF(self,nullptr,0.0f); return; }
    }
    if(second) {
        const auto count=engine::graphics::Skeleton_Count(model->Skeleton);
        // signature from call site 14012d152: RCX second, RDX vtable, slot 8; EAX incremented.
        if(count!=Slot<std::uint32_t(*)(void*,void*)>(second,8)(second,*static_cast<void**>(second))+1u) { Set_Model_Animation_PF(self,nullptr,0.0f); return; }
    }
    model->Mode=2;
    if(model->First!=first) {
        // signature from call sites 14012d18b/1a0: RCX reference only, slots 1/0; result unused.
        if(model->First) Slot<void(*)(void*)>(model->First,1)(model->First);
        model->First=first; if(first) Slot<void(*)(void*)>(first,0)(first);
    }
    model->Blend=blend;
    if(model->Second!=second) {
        // signature from call sites 14012d1be/1d3: RCX reference only, slots 1/0; result unused.
        if(model->Second) Slot<void(*)(void*)>(model->Second,1)(model->Second);
        model->Second=second; if(second) Slot<void(*)(void*)>(second,0)(second);
    }
    model->Flags|=0x20; model->Frame=frame; model->Weight=weight;
}
REIMPL_REPLACE(0x14012d0f0,leaf::Set_Model_Animation_Pair_RO);

void Set_Terrain_Cell_Color_RO(void* self,void* argument,std::uint8_t update,const float* color) {
    auto* terrain=static_cast<TerrainRO*>(self); auto* cell=static_cast<CellRO*>(argument);
    if(!cell || !terrain->Grid) return;
    const auto* scaled=static_cast<FloatPairRO*>(Scale_Word_Pair_LU(reinterpret_cast<void*>(&engine::modes::Terrain_Grid()),cell));
    const float x=scaled->X,y=scaled->Y; std::uint32_t packed;
    if(color) {
        const auto channel=[](float f) { return static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(f*255.0f))); };
        packed=channel(color[2]) | (channel(color[1])<<8) | (channel(color[0])<<16) | (channel(color[3])<<24);
    } else packed=Terrain_Cell_Color_CI(self,cell->X,cell->Y);
    // Original out_x storage has 0x10 bytes up to the saved XMM7; out_y is an 8-byte home slot.
    std::int32_t out_x[4]; std::int32_t out_y[2];
    if(!(Coordinates_To_Grid_KO(terrain->Grid,x+0.5f,y+0.5f,out_x,out_y)&0xff)) return;
    reimpl::original<void(*)(void*,std::int32_t,std::int32_t,std::uint32_t)>(0x140136120)(terrain->Grid,out_x[0],out_y[0],packed);
    if(update) Update_Terrain_Region_RG(terrain->Grid,out_x[0],out_y[0],out_x[0],out_y[0],0,0,1);
}
REIMPL_REPLACE(0x1403bb6d0,leaf::Set_Terrain_Cell_Color_RO);



Word Set_Parent_Transform_RO(void* self,const float* transform) {
    auto* object=static_cast<TransformRO*>(self); const auto flags=object->Flags;
    // alRenderable slot 12 (14013f890), also shared by alBlob/alHModel: this -> matrix pointer.
    const float* world=Slot<const float*(*)(void*)>(self,12)(self);
    float saved[12]; for(int i=0;i<12;++i) saved[i]=world[i];
    if(flags&2) {
        float previous[12]; std::memcpy(previous,object->Parent,sizeof previous);
        float inverse[12]; Invert_Affine_Matrix_RC(previous,inverse);
        std::memcpy(previous,inverse,sizeof previous);
        multiply_resource_transforms(object->Local,previous,saved);
    }
    // Sequential dword copies preserve the original behavior even for overlapping input.
    for(int i=0;i<11;++i) std::memcpy(object->Parent+i,transform+i,4);
    std::uint32_t last; std::memcpy(&last,transform+11,4); object->Flags|=2; std::memcpy(object->Parent+11,&last,4);
    // alRenderable slot 11: 14013f7c0 (alBlob), 14012c6a0 (alHModel),
    // 14014acd0 (alLightSource) consume this/matrix; integer/residual RAX per rule 5.
    // The known slot signature excludes scratch XMM1 from the matrix-copy loop.
    return Slot<Word(*)(void*,const float*)>(self,11)(self,saved);
}
REIMPL_REPLACE(0x14013f910,leaf::Set_Parent_Transform_RO);

std::uint32_t Advance_Model_Animation_State_RO(void* self,void* record,float time) {
    auto* model=static_cast<ModelRO*>(self); auto* state=static_cast<AnimationStateRO*>(record);
    if(!state->Resource) return 0;
    float elapsed=(time-model->Time)*state->Speed;
    // signature from call site 140265141: RCX resource, RDX state, XMM2 time, slot 7; XMM0 is float.
    float current=Slot<float(*)(void*,void*,float)>(state->Resource,7)(state->Resource,record,time)*elapsed;
    current=current+state->Frame; std::uint32_t changed=0;
    if(state->Mode==0) {
        // Original 14026523b/25f subtracts 2.0: the final stored key is
        // the loop seam and must not become a one-shot endpoint.
        // signature from call sites 140265229/24e: RCX resource only, slot 5; EAX converted signed to float.
        auto count=[&]() { return Slot<std::int32_t(*)(void*)>(state->Resource,5)(state->Resource); };
        if(!(current>=static_cast<float>(count())-2.0f)) state->Frame=current;
        else { float end=static_cast<float>(count())-2.0f; state->Mode=2; state->Frame=end>0.0f?end:0.0f; }
        changed=1;
    } else if(state->Mode==1) {
        // signature from call sites 14026516a/189/1a2: RCX resource only, slot 6; EAX signed count.
        auto count=[&]() { return Slot<std::int32_t(*)(void*)>(state->Resource,6)(state->Resource); };
        if(current>=static_cast<float>(count())) {
            do { const float old=current; current=current-static_cast<float>(count());
                 if(old==current || std::isnan(old) || std::isnan(current)) break;
            } while(current>=static_cast<float>(count()));
        }
        state->Frame=current; changed=1;
    }
    if(state->Fading==1) {
        state->FadeRemaining=state->FadeRemaining-(time-model->Time);
        if(!(state->FadeRemaining>0.0f)) {
            state->Mode=2; state->FadeDuration=0.0f; state->FadeRemaining=0.0f; state->FadeValue=0.0f;
            state->Fading=0; state->Speed=1.0f;
        }
        return 1;
    }
    return changed;
}
REIMPL_REPLACE(0x1402650f0,leaf::Advance_Model_Animation_State_RO);


bool Set_Model_Animation_State_RO(void* self,std::int32_t group,std::uint32_t index,std::uint8_t mode,
                                  float duration,float speed,float time,std::int32_t transition) {
    auto* model=static_cast<ModelRO*>(self);
    if(group==-1) {
        if(model->Previous.Resource) {
            // signature from call site 140265595: RCX previous, EDX group, R8D index, R9B mode untouched, slot 1.
            Slot<void(*)(void*,std::int32_t,std::uint32_t,std::uint8_t)>(model->Previous.Resource,1)(model->Previous.Resource,group,index,mode);
            model->Previous.Resource=nullptr;
        }
        if(model->Current.Resource) {
            // signature from call site 1402655ae: RCX current, slot 1; other registers volatile after previous call.
            // If previous was null, EDX/R8/R9 still hold the entry arguments.
            Slot<void(*)(void*,std::int32_t,std::uint32_t,std::uint8_t)>(model->Current.Resource,1)(model->Current.Resource,group,index,mode);
            model->Current.Resource=nullptr;
        }
        return true;
    }
    if(index>=static_cast<std::uint32_t>(Pointer_Range_Count(model->Animations,group)) || !model->Animations) return false;
    void* resource=Slot_Pointer_At_Or_Null(model->Animations,group,index);
    auto id=leaf::Get_Int_From_Table24(model->Animations,group,index);
    // Selection (including any random index draw) has already happened.
    // Reapplying the identical owner loop would clear its saved phase and blend.
    const auto& current=model->Current;
    if(group==0 && mode==1 && duration==0.0f && engine::saves::Space_Owner_Fixups::Resuming(self)
        && resource && current.Resource==resource
        && current.Group==0 && current.Mode==1 && current.Index==index && current.Speed==speed
        && model->Time==time) {
        // Load_Animated_Model_VX clears the cached ID at slot +8. Rebind
        // it from the resolved table entry without restarting playback.
        model->Current.Id=static_cast<std::uint32_t>(id);
        return true;
    }
    if(!(duration>0.0f)) Reset_Animation_State_RB(&model->Previous);
    else {
        const auto fading=model->Previous.Fading;
        const auto policy=fading?transition:0;
        if(!(fading==1 && 0.25f>=model->Previous.FadeValue) && (policy==0 || policy==2 || policy==3)) {
            float fraction=0.0f;
            if(policy==2 || policy==3) fraction=model->Previous.FadeRemaining/model->Previous.FadeDuration;
            if(model->Previous.Resource!=model->Current.Resource) {
                if(model->Previous.Resource) {
                    // signature from call sites 1402656b1/75f/7f1: RCX=RDX old previous, slot 1.
                    void* old=model->Previous.Resource; Slot<void(*)(void*,void*)>(old,1)(old,old);
                }
                model->Previous.Resource=model->Current.Resource;
                if(model->Previous.Resource) {
                    // signature from call sites 1402656ca/778/80a: RCX current, slot 0; result unused.
                    Slot<void(*)(void*)>(model->Previous.Resource,0)(model->Previous.Resource);
                }
            }
            model->Previous.Id=model->Current.Id; model->Previous.Group=model->Current.Group;
            model->Previous.Mode=model->Current.Mode; model->Previous.Index=model->Current.Index;
            model->Previous.Frame=model->Current.Frame; model->Previous.Speed=model->Current.Speed;
            model->Previous.FadeRemaining=policy==0?duration:(policy==2?fraction*duration:(1.0f-fraction)*duration);
            model->Previous.FadeDuration=duration; model->Previous.Fading=1; model->Previous.FadeValue=0.0f;
        }
    }
    if(model->Current.Resource!=resource) {
        // signature from call sites 14026588f/8a4: RCX reference only, slots 1/0; result unused.
        if(model->Current.Resource) Slot<void(*)(void*)>(model->Current.Resource,1)(model->Current.Resource);
        model->Current.Resource=resource; if(resource) Slot<void(*)(void*)>(resource,0)(resource);
    }
    model->Current.Speed=speed; model->Current.Id=static_cast<std::uint32_t>(id);
    model->Current.Group=static_cast<std::uint32_t>(group); model->Current.Index=index; model->Current.Frame=0.0f;
    model->Current.Fading=0; model->Current.FadeDuration=0.0f; model->Current.FadeRemaining=0.0f; model->Current.FadeValue=0.0f;
    model->Current.Mode=mode; model->Time=time; return true;
}
REIMPL_REPLACE(0x140265560,leaf::Set_Model_Animation_State_RO);
}

namespace {
// Steam peer manager at +0x10 and local Steam ID at +0x20 (14006b950).
struct SteamManagerRO { std::uint8_t pad00[0x10]; TreeRO* Peers; std::uint8_t pad18[8]; std::uint64_t LocalId; };
OFF(SteamManagerRO,Peers,0x10); OFF(SteamManagerRO,LocalId,0x20);
struct SteamContextRO { void* Init; void* User; std::uint8_t pad10[0x30]; void* Networking; };
OFF(SteamContextRO,User,8); OFF(SteamContextRO,Networking,0x40);
TreeRO* Next_Peer(TreeRO* node) {
    if(node->Right->Nil) {
        auto* parent=node->Parent;
        while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; }
        return parent;
    }
    node=node->Right; while(!node->Left->Nil) node=node->Left; return node;
}

// LuaScriptClass's signed-key unordered registry (1402427e0).
struct RegistryNodeRO { RegistryNodeRO* Next; RegistryNodeRO* Prev; std::int32_t Key; std::uint8_t pad14[4]; void* Value; };
OFF(RegistryNodeRO,Next,0); OFF(RegistryNodeRO,Prev,8); OFF(RegistryNodeRO,Key,0x10); OFF(RegistryNodeRO,Value,0x18);
struct RegistryBucketRO { RegistryNodeRO* First; RegistryNodeRO* Last; }; static_assert(sizeof(RegistryBucketRO)==0x10);
struct ScriptRegistryRO {
    std::uint8_t pad00[8]; RegistryNodeRO* Head; std::uint64_t Count; RegistryBucketRO* Buckets;
    std::uint8_t pad20[0x10]; std::uint64_t Mask;
};
OFF(ScriptRegistryRO,Head,8); OFF(ScriptRegistryRO,Count,0x10); OFF(ScriptRegistryRO,Buckets,0x18); OFF(ScriptRegistryRO,Mask,0x30);
struct LuaScriptRO {
    void* Vtable; std::uint8_t pad08[0x20]; std::uint8_t Signal[0x18]; std::uint8_t Records[0x28];
    game_stl::String Text68,Text88,TextA8; std::uint8_t padC8[0x10]; void* Ref;
    std::uint8_t padE0[0x50]; std::int32_t Id;
};
OFF(LuaScriptRO,Signal,0x28); OFF(LuaScriptRO,Records,0x40); OFF(LuaScriptRO,Text68,0x68);
OFF(LuaScriptRO,Text88,0x88); OFF(LuaScriptRO,TextA8,0xa8); OFF(LuaScriptRO,Ref,0xd8); OFF(LuaScriptRO,Id,0x130);

// MSVC unordered maps keyed by {qword, reference}. Nodes differ only in mapped value size.
struct PairKeyRO { std::uint64_t Id; void* Reference; }; OFF(PairKeyRO,Id,0); OFF(PairKeyRO,Reference,8);
struct PairNodeRO { PairNodeRO* Next; PairNodeRO* Prev; PairKeyRO Key; std::uint64_t Value; };
OFF(PairNodeRO,Next,0); OFF(PairNodeRO,Prev,8); OFF(PairNodeRO,Key,0x10); OFF(PairNodeRO,Value,0x20);
static_assert(sizeof(PairNodeRO)==0x28);
struct PairVectorNodeRO { PairNodeRO* Next; PairNodeRO* Prev; PairKeyRO Key; game_stl::Vector<std::uint64_t> Value; };
OFF(PairVectorNodeRO,Key,0x10); OFF(PairVectorNodeRO,Value,0x20); static_assert(sizeof(PairVectorNodeRO)==0x38);
struct PairBucketRO { PairNodeRO* First; PairNodeRO* Last; }; static_assert(sizeof(PairBucketRO)==0x10);
struct PairMapRO {
    std::uint32_t State; float LoadFactor; PairNodeRO* Head; std::uint64_t Count;
    PairBucketRO* Buckets; PairBucketRO* Last; PairBucketRO* End; std::uint64_t Mask,BucketCount;
};
OFF(PairMapRO,LoadFactor,4); OFF(PairMapRO,Head,8); OFF(PairMapRO,Count,0x10);
OFF(PairMapRO,Buckets,0x18); OFF(PairMapRO,Mask,0x30); OFF(PairMapRO,BucketCount,0x38);
struct InsertResultRO { PairNodeRO* Node; std::uint8_t Inserted; }; OFF(InsertResultRO,Node,0); OFF(InsertResultRO,Inserted,8);
int Compare_Key(const PairKeyRO& a,const PairKeyRO& b) {
    if(a.Id!=b.Id) return a.Id<b.Id?-1:1;
    const auto ap=reinterpret_cast<Word>(a.Reference),bp=reinterpret_cast<Word>(b.Reference);
    return ap==bp?0:(ap<bp?-1:1);
}
float Unsigned_To_Float(std::uint64_t value) {
    if(value<0x8000000000000000ull) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
// Returns the node before which a new node is inserted, and an equal node if present.
struct PairPositionRO { PairNodeRO* Before; PairNodeRO* Equal; };
PairPositionRO Find_Pair_Position(PairMapRO* map,std::uint64_t hash,const PairKeyRO& key) {
    auto& bucket=map->Buckets[hash&map->Mask]; auto* node=bucket.Last;
    if(node==map->Head) return {map->Head,nullptr};
    for(;;) {
        const auto order=Compare_Key(key,node->Key);
        if(order>=0) return {node->Next,order==0?node:nullptr};
        if(node==bucket.First) return {node,nullptr};
        node=node->Prev;
    }
}
template<bool VectorValue> void* Insert_Pair(PairMapRO* map,InsertResultRO* out,const PairKeyRO* key) {
    const std::uint64_t hash=(key->Id^0xdeadbeefull)+(reinterpret_cast<Word>(key->Reference)^0xdeadbeefull);
    auto position=Find_Pair_Position(map,hash,*key);
    if(position.Equal) { out->Node=position.Equal; out->Inserted=0; return out; }
    constexpr auto limit=VectorValue?0x492492492492492ull:0x666666666666666ull;
    if(map->Count==limit) {
        reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x140800768)); __assume(0);
    }
    auto* node=static_cast<PairNodeRO*>(game_stl::Game_New(VectorValue?0x38:0x28));
    node->Key.Id=key->Id; node->Key.Reference=key->Reference;
    if(node->Key.Reference) {
        void* ref=node->Key.Reference;
        // signature from call sites 140585107/1405857e7: RCX reference, RDX its vtable, slot 0; result unused.
        Slot<void(*)(void*,void*)>(ref,0)(ref,*static_cast<void**>(ref));
    }
    if constexpr(VectorValue) {
        // Source is a 0x28-byte pair with the mapped vector following its 0x10-byte key.
        struct SourceRO { PairKeyRO Key; game_stl::Vector<std::uint64_t> Value; };
        OFF(SourceRO,Value,0x10);
        leaf::Copy_Qword_Vector_QE(&reinterpret_cast<PairVectorNodeRO*>(node)->Value,&reinterpret_cast<const SourceRO*>(key)->Value);
    } else node->Value=0;
    if(Unsigned_To_Float(map->Count+1)/Unsigned_To_Float(map->BucketCount)>map->LoadFactor) {
        leaf::Grow_Pair_Table_NB(map); position=Find_Pair_Position(map,hash,node->Key);
    }
    auto* before=position.Before; auto* prev=before->Prev;
    ++map->Count; node->Next=before; node->Prev=prev; prev->Next=node; before->Prev=node;
    auto& bucket=map->Buckets[hash&map->Mask];
    if(bucket.First==map->Head) { bucket.First=node; bucket.Last=node; }
    else if(bucket.First==before) bucket.First=node;
    else if(bucket.Last==prev) bucket.Last=node;
    out->Node=node; out->Inserted=1; return out;
}
}

namespace leaf {
void Steam_Poll_Peers_RO(void* self) {
    static_cast<engine::steam::Steam_Socket*>(self)->Poll_Peers();
}
REIMPL_REPLACE(0x14006b950,leaf::Steam_Poll_Peers_RO);

void* LuaScriptClass_Destroy_RO(void* self) {
    auto* script=static_cast<LuaScriptRO*>(self);
    engine::lua::Install_Script_Tables(self);
    auto* registry=engine::lua::Instance_Registry_Field<ScriptRegistryRO>();
    const auto raw=(static_cast<std::uint32_t>(script->Id)^0xdeadbeefu)&0x7fffffffu;
    const std::uint32_t quotient=raw/127773u,remainder=raw%127773u;
    std::uint32_t mixed=remainder*16807u-quotient*2836u;
    if(static_cast<std::int32_t>(mixed)<0) mixed+=0x7fffffffu;
    auto& bucket=registry->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(mixed)))&registry->Mask];
    auto* node=bucket.Last;
    if(node!=registry->Head) {
        while(node->Key>script->Id && node!=bucket.First) node=node->Prev;
        if(node->Key==script->Id) {
            if(void* observer=engine::lua::Script_Debug_Observer()) {
                // signature from call site 1402428b3: RCX global observer, RDX script, R8D quotient, R9D remainder, slot 7.
                Slot<void(*)(void*,void*,std::uint32_t,std::uint32_t)>(observer,7)(observer,self,quotient,remainder);
            }
            // The iterator result occupies the 8-byte home slot at original RSP+0x30.
            void* result;
            Erase_Integer_Pointer_GL(registry,&result,node);
        }
    }
    if(script->Ref) {
        // signature from call site 1402428d9: RCX reference only, slot 1; result unused.
        Slot<void(*)(void*)>(script->Ref,1)(script->Ref);
    }
    game_stl::Tidy(&script->TextA8); game_stl::Tidy(&script->Text88); game_stl::Tidy(&script->Text68);
    engine::lua::Tidy_Script_Records(script->Records);
    game::Destroy_Signal_Generator(script->Signal); return Destroy_Lua_User_Var_LT(self);
}
REIMPL_REPLACE(0x1402427e0,leaf::LuaScriptClass_Destroy_RO);

void* Insert_Pair_Qword_RO(void* self,void* result,const void* key) {
    return Insert_Pair<false>(static_cast<PairMapRO*>(self),static_cast<InsertResultRO*>(result),static_cast<const PairKeyRO*>(key));
}
REIMPL_REPLACE(0x140585040,leaf::Insert_Pair_Qword_RO);
void* Insert_Pair_Vector_RO(void* self,void* result,const void* key) {
    return Insert_Pair<true>(static_cast<PairMapRO*>(self),static_cast<InsertResultRO*>(result),static_cast<const PairKeyRO*>(key));
}
REIMPL_REPLACE(0x140585720,leaf::Insert_Pair_Vector_RO);
}

namespace {
// GameModeClass (RTTI 1408651c8), fields in destructor 14035ad70.
struct GameModeRO {
    void* Vtable; std::uint8_t pad08[0x20]; std::uint64_t State28,State30,State38,State40;
    std::uint8_t pad48[8]; game_stl::String Text50,Text70; void* Ref90;
    std::uint8_t pad98[4]; std::int32_t Handle; std::uint8_t Story[0xf0];
    std::int32_t RecordCount; std::uint8_t pad194[4]; void** Records; void* Grid;
    std::uint8_t pad1a8[8]; void* Buffer; std::uint8_t IntVector[0x20]; std::uint8_t NestedVector[0x18];
    void* Setup; std::uint8_t pad1f8[0x10]; game_stl::Vector<std::uint8_t> Pairs;
    std::uint8_t pad220[0x18]; std::uint8_t Map[0x48]; std::uint8_t Vector[0x18];
    std::uint64_t State298; std::uint8_t pad2a0[0x10]; std::uint8_t Active; std::uint8_t pad2b1[3];
    std::uint32_t IdA,IdB; std::uint8_t pad2bc[0x24]; game_stl::String Text2e0,Text300;
};
OFF(GameModeRO,State28,0x28); OFF(GameModeRO,State30,0x30); OFF(GameModeRO,State38,0x38); OFF(GameModeRO,State40,0x40);
OFF(GameModeRO,Text50,0x50); OFF(GameModeRO,Text70,0x70); OFF(GameModeRO,Ref90,0x90); OFF(GameModeRO,Handle,0x9c);
OFF(GameModeRO,Story,0xa0); OFF(GameModeRO,RecordCount,0x190); OFF(GameModeRO,Records,0x198); OFF(GameModeRO,Grid,0x1a0);
OFF(GameModeRO,Buffer,0x1b0); OFF(GameModeRO,IntVector,0x1b8); OFF(GameModeRO,NestedVector,0x1d8); OFF(GameModeRO,Setup,0x1f0);
OFF(GameModeRO,Pairs,0x208); OFF(GameModeRO,Map,0x238); OFF(GameModeRO,Vector,0x280); OFF(GameModeRO,State298,0x298);
OFF(GameModeRO,Active,0x2b0); OFF(GameModeRO,IdA,0x2b4); OFF(GameModeRO,IdB,0x2b8);
OFF(GameModeRO,Text2e0,0x2e0); OFF(GameModeRO,Text300,0x300); static_assert(sizeof(GameModeRO)==0x320);
struct RefSubobjectRO { void* Vtable; };
struct SetupRO { std::uint8_t pad00[0x10]; RefSubobjectRO Reference; }; OFF(SetupRO,Reference,0x10);

// Callback context at 1406dbd50, bound at 1406dcb70; no RTTI assumption is needed for slot 11.
struct CostContextRO { void* Vtable; std::uint8_t pad08[0x90]; ObjectRO* Object; }; OFF(CostContextRO,Object,0x98);
struct CostParameterRO { std::uint8_t pad00[0x50]; void* Filter; }; OFF(CostParameterRO,Filter,0x50);
struct CostArgumentsRO { std::uint8_t pad00[0x58]; CostParameterRO* Parameter; }; OFF(CostArgumentsRO,Parameter,0x58);
struct FleetRO { std::uint8_t pad00[0x28]; void* Owner; }; OFF(FleetRO,Owner,0x28);
struct PlayerRO { std::uint8_t pad00[0x84]; std::uint32_t Category; }; OFF(PlayerRO,Category,0x84);
struct PlanetRO {
    std::uint8_t pad00[0x74]; std::int32_t Player; std::uint8_t pad78[0xc8]; void* Type;
    std::uint8_t pad148[0x10]; ObjectRO** Active; std::int32_t ActiveCount; std::uint8_t pad164[0xc];
    ObjectRO** Pending; std::int32_t PendingCount;
};
OFF(PlanetRO,Player,0x74); OFF(PlanetRO,Type,0x140); OFF(PlanetRO,Active,0x158); OFF(PlanetRO,ActiveCount,0x160);
OFF(PlanetRO,Pending,0x170); OFF(PlanetRO,PendingCount,0x178);
void Accumulate_Type_Children(void* type,std::uint32_t category,std::uint64_t mask,double* total,std::int32_t count) {
    for(std::int32_t i=0;i<count;++i) {
        auto* child=static_cast<TypeRO*>(leaf::Category_Value_With_Fallback_BZ(type,category,i));
        if(child && (child->Categories&mask)) {
            auto amount=leaf::Find_Tier_Value_BW(type,category,child);
            const float factor=static_cast<float>(static_cast<std::int32_t>(amount));
            const float cost=leaf::Get_Type_Scaled_Value_MC(child)*factor;
            *total=static_cast<double>(cost)+*total;
        }
    }
}
}

namespace leaf {


bool Evaluate_Filtered_Object_Cost_RO(void* self,void* argument,double* result) {
    auto* context=static_cast<CostContextRO*>(self); auto* object=context->Object;
    if(!object) return false;
    // signature from call site 1406dbd8f: RCX object, EDX=3, R8 result untouched, slot 2; RAX tested.
    if(!Slot<void*(*)(void*,std::uint32_t,double*)>(object,2)(object,3,result)) return false;
    void* filter=static_cast<CostArgumentsRO*>(argument)->Parameter->Filter; *result=0.0;
    auto* fleets=static_cast<PointerArrayRO*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(context->Object));
    if(!fleets) return false;
    std::uint64_t mask=~std::uint64_t{0}; Lookup_Lua_Pointer_Bits_NL(argument,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&mask);
    for(std::int32_t i=0;i<fleets->Count;++i) {
        auto* fleetObject=fleets->Data[i]; if(!fleetObject || (fleetObject->Flags&2)) continue;
        // signature from call site 1406dbe2d: RCX fleet object, EDX=4, slot 2; RAX tested.
        void* fleet=Slot<void*(*)(void*,std::uint32_t)>(fleetObject,2)(fleetObject,4);
        if(!fleet) continue;
        const auto count=static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,fleetObject));
        if(!count) continue;
        void* first=leaf_h::Holder_Pointer_At_Or_Null(fleet,reinterpret_cast<leaf_h::PointerHolderOwner*>(fleetObject),0);
        // signature from call site 1406dbe77: RCX context, RDX first member, R8 filter, R9 context vtable, slot 11; AL tested.
        if(!Slot<bool(*)(void*,void*,void*,void*)>(self,11)(self,first,filter,context->Vtable)) continue;
        for(std::uint32_t j=0;j<count;++j) {
            auto* member=static_cast<ObjectRO*>(leaf_h::Holder_Pointer_At_Or_Null(fleet,reinterpret_cast<leaf_h::PointerHolderOwner*>(fleetObject),j));
            if(!member || (member->Flags&2)) continue;
            TypeRO* type;
            if(member->FleetFlag!=0xff) {
                // signature from call site 1406dbecb: RCX member, EDX=4, R8 member's vtable, slot 2.
                void* behavior=Slot<void*(*)(void*,std::uint32_t,void*)>(member,2)(member,4,member->Vtable);
                type=reimpl::original<TypeRO*(*)(void*,void*)>(0x140432780)(behavior,static_cast<FleetRO*>(behavior)->Owner);
            } else type=member->Type;
            if(!type) continue;
            if(type->Categories&mask) *result=static_cast<double>(Get_Type_Scaled_Value_MC(type))+*result;
            auto* player=static_cast<PlayerRO*>(collision::Find_Owner_By_Index(collision::Owner_Manager(),member->Player));
            auto category=player->Category;
            const auto children=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*,std::uint32_t)>(0x140373f40)(type,category));
            Accumulate_Type_Children(type,category,mask,result,children);
        }
    }
    // signature from call site 1406dbffc: RCX context, RDX context object, R8 filter, slot 11; AL tested.
    if(!Slot<bool(*)(void*,void*,void*)>(self,11)(self,context->Object,filter)) return true;
    auto* planet=static_cast<PlanetRO*>(context->Object->Planet); if(!planet) return false;
    if(planet->Type) {
        auto* player=static_cast<PlayerRO*>(collision::Find_Owner_By_Index(collision::Owner_Manager(),planet->Player));
        if(player) {
            const auto category=player->Category;
            const auto count=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*,std::uint32_t)>(0x140373f40)(planet->Type,category));
            Accumulate_Type_Children(planet->Type,category,mask,result,count);
        }
    }
    for(std::int32_t i=0;i<planet->ActiveCount;++i) {
        auto* item=planet->Active[i]; if(!item) continue; auto* type=item->Type;
        auto categories=type->AlternateCategories;
        if(!type->Enabled) continue;
        if(!categories) categories=engine::ai::Capital_Category_Mask();
        if(categories&mask) *result=static_cast<double>(Get_Type_Scaled_Value_MC(type))+*result;
    }
    for(std::int32_t i=0;i<planet->PendingCount;++i) {
        auto* item=planet->Pending[i]; if(!item) continue; auto* type=item->Type;
        auto categories=type->AlternateCategories; if(!categories) categories=engine::ai::Capital_Category_Mask();
        if(categories&mask) *result=static_cast<double>(Get_Type_Scaled_Value_MC(type))+*result;
    }
    return true;
}
REIMPL_REPLACE(0x1406dbd50,leaf::Evaluate_Filtered_Object_Cost_RO);
}

namespace engine::ai {
bool Planet_Callback_6dbd50(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Filtered_Object_Cost_RO(self,context,const_cast<double*>(output)))!=0;}
}
