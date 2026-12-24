#include "game/modes/formation_scratch.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/production/construction_record.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/leaf/leaf_mo/leaf_api_mo.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/collision/object_extents.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/cleanup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_runtime.hpp"
#include "game/audio/sfx_definition.hpp"
#include "game/audio/event_controls.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/sound_manager_storage.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/cull_queries.hpp"
#include "game/foundation/radical_inverse.hpp"
#include "game/render/render_features.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <windows.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <bit>
#include <cstring>

namespace {
template<class F> F Slot_XA(void* p,std::size_t slot) { return (*static_cast<F**>(p))[slot]; }
struct Path_Request_XA { void* Player; void* From; void* To; std::uint8_t Flags[6]; };
static_assert(offsetof(Path_Request_XA,Player)==0);
static_assert(offsetof(Path_Request_XA,From)==8);
static_assert(offsetof(Path_Request_XA,To)==0x10);
static_assert(offsetof(Path_Request_XA,Flags)==0x18);
static_assert(sizeof(Path_Request_XA)==0x20);
struct Player_Flags_XA { std::uint8_t Pad[0x108]; std::uint8_t Restricted; };
static_assert(offsetof(Player_Flags_XA,Restricted)==0x108);
struct Path_Player_XA { std::uint8_t Pad[0x68]; Player_Flags_XA* Flags; };
static_assert(offsetof(Path_Player_XA,Flags)==0x68);
// Intrusive links from 0x1402a7520; the payload is an interior +0x18 pointer.
struct Render_Link_XA { void* Prev; Render_Link_XA* Next; void* Owner; std::uint8_t* Payload; };
static_assert(offsetof(Render_Link_XA,Next)==8);
static_assert(offsetof(Render_Link_XA,Payload)==0x18);
struct Render_Owner_XA { std::uint8_t Pad[0x40]; Render_Link_XA Head; std::uint8_t Gap[0x63c-0x60]; std::uint8_t Enabled; };
static_assert(offsetof(Render_Owner_XA,Head)==0x40);
static_assert(offsetof(Render_Owner_XA,Enabled)==0x63c);
struct Position_Owner_XA { std::uint8_t Pad[0x78]; float Position[3]; float Euler[3]; };
static_assert(offsetof(Position_Owner_XA,Position)==0x78);
static_assert(offsetof(Position_Owner_XA,Euler)==0x84);
struct Planet_Marker_XA { std::uint8_t Pad[0x335]; std::uint8_t Marker; };
static_assert(offsetof(Planet_Marker_XA,Marker)==0x335);
struct Area_Owner_XA { void* VTable; std::uint8_t Pad[0xa0]; Position_Owner_XA* Source; std::uint8_t Gap[0x40]; void* Area; };
static_assert(offsetof(Area_Owner_XA,Source)==0xa8);
static_assert(offsetof(Area_Owner_XA,Area)==0xf0);
struct Settings_Node_XA { Settings_Node_XA* Left; std::uint8_t Pad[0x20]; void* Settings; };
static_assert(offsetof(Settings_Node_XA,Settings)==0x28);
struct Settings_Tree_XA { Settings_Node_XA* Head; std::uint64_t Size; };
struct Command_Resource_XA { std::uint8_t Pad[0x78]; void* Reference; };
static_assert(offsetof(Command_Resource_XA,Reference)==0x78);
struct Command_Bar_XA { std::uint8_t Pad[0x608]; std::uint8_t Initialized; std::uint8_t Gap[0x27]; Settings_Tree_XA Settings; std::uint8_t Gap2[0xdd0-0x640]; Command_Resource_XA* Resources; };
static_assert(offsetof(Command_Bar_XA,Initialized)==0x608);
static_assert(offsetof(Command_Bar_XA,Settings)==0x630);
static_assert(offsetof(Command_Bar_XA,Resources)==0xdd0);
// LandPerceptionSystemClass RTTI at both vtables; destructor member accesses.
struct Damage_Data_XA { void* VTable; void* Target; bool Attached; };
static_assert(offsetof(Damage_Data_XA,Target)==8);
static_assert(offsetof(Damage_Data_XA,Attached)==0x10);
struct Damage_Behavior_XA { std::uint8_t Pad[0x28]; GameObjectClass* Object; };
static_assert(offsetof(Damage_Behavior_XA,Object)==0x28);
using Active_SFX_XA=audio::ActiveSFX;

void Free_Dynamic_XA(DynamicVectorClass<Active_SFX_XA*>* v) {
    if (!v->Vector) return;
    if (v->IsAllocated) {
        auto heap=(*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v->Vector);
    } else game_stl::Game_Delete(v->Vector,0);
    v->VectorMax=0; v->Vector=nullptr; v->ActiveCount=0;
}
void Grow_SFX_Vector_XA(DynamicVectorClass<Active_SFX_XA*>* v,std::int32_t count) {
    if (count==0) { Free_Dynamic_XA(v); return; }
    const auto elements=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    const auto bytes=elements>UINT64_MAX/8 ? UINT64_MAX:elements*8;
    Active_SFX_XA** buffer;
    if (v->IsAllocated) {
        auto heap=(*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))();
        if (v->Vector) buffer=static_cast<Active_SFX_XA**>((*reimpl::at<decltype(&HeapReAlloc)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,v->Vector,elements*8));
        else buffer=static_cast<Active_SFX_XA**>((*reimpl::at<decltype(&HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,elements*8));
    } else {
        buffer=reimpl::call<Active_SFX_XA**>(0x140769c9c,bytes);
        if (v->Vector) {
            const auto copied=std::min(count,v->VectorMax);
            for (std::int32_t i=0;i<copied;++i) buffer[i]=v->Vector[i];
            game_stl::Game_Delete(v->Vector,0);
        }
    }
    const bool had_storage=v->Vector!=nullptr;
    v->Vector=buffer; v->VectorMax=count;
    v->ActiveCount=had_storage ? std::min(count,v->ActiveCount):0;
}
}

namespace leaf {
bool Find_Fleet_Path_XA(void*,void* from,void* to,void* gate,void* player,void* output) {
    const auto enabled=gate ? static_cast<std::uint8_t>(Get_Object_Gate(gate)):std::uint8_t{0};
    Path_Request_XA request;
    reimpl::original<void*(*)(void*)>(0x1403eeff0)(&request);
    request.Player=player; request.From=from; request.To=to;
    request.Flags[0]=(static_cast<Path_Player_XA*>(player)->Flags->Restricted!=0 || enabled!=0);
    request.Flags[1]=enabled; request.Flags[4]=1; request.Flags[2]=enabled;
    auto* paths=engine::modes::Get_Galactic_Pathfinder();
    return Find_Object_Path_WS(paths,&request,output);
}
REIMPL_REPLACE(0x1403ce870,leaf::Find_Fleet_Path_XA);

void Set_Contained_Render_Color_XA(void* self,std::uint8_t enabled) {
    auto* owner=static_cast<Render_Owner_XA*>(self);
    for (auto* node=owner->Head.Next;node!=&owner->Head;node=node->Next) {
        auto* object=node->Payload ? node->Payload-0x18:nullptr;
        Update_Object_Render_Color_WU(object,enabled,nullptr,1);
    }
    owner->Enabled=enabled;
}
REIMPL_REPLACE(0x1402a74f0,leaf::Set_Contained_Render_Color_XA);

bool Count_Land_Area_Matches_XA(void* self,void* request,double* output,std::uint8_t flag) {
    auto* owner=static_cast<Area_Owner_XA*>(self);
    if (owner->Source) {
        auto* mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1);
        if (!mode) return false;
        // Signature from call site 0x1406d5b12: rcx mode, rdx position; full rax result, slot 48.
        auto* area=Slot_XA<void*(*)(void*,const float*)>(mode,48)(mode,owner->Source->Position);
        if (area && area!=owner->Area) {
            // Signature from call site 0x1406d5b2f: rcx self, rdx area; r8 is vtable scratch, slot 13.
            Slot_XA<void(*)(void*,void*)>(self,13)(self,area);
        }
        if (!owner->Area) { *output=0.0; return true; }
    }
    return Count_Area_Matches_WV(self,request,output,flag);
}
REIMPL_REPLACE(0x1406d5ac0,leaf::Count_Land_Area_Matches_XA);

void Clear_Command_Bar_Settings_XA(void* self) {
    auto* owner=static_cast<Command_Bar_XA*>(self);
    if (!owner->Initialized) return;
    Clear_UI_Resources_VW(self,0,0,0);
    while (owner->Settings.Size) {
        auto* node=owner->Settings.Head->Left;
        if (node->Settings) { Destroy_String_Settings_LS(node->Settings); game_stl::Game_Delete(node->Settings,0x3e8); }
        auto* removed=Extract_Tree_Node_LH(&owner->Settings,node);
        game_stl::Game_Delete(removed,0x30);
    }
    Reset_Command_Bar_WR(self);
    auto* resource=owner->Resources;
    if (resource->Reference) {
        // Signature from call site 0x14030c38b: only rcx reference defined; slot 1, result unused.
        Slot_XA<void(*)(void*)>(resource->Reference,1)(resource->Reference);
        resource->Reference=nullptr;
    }
}
REIMPL_REPLACE(0x14030c2e0,leaf::Clear_Command_Bar_Settings_XA);

void* Destroy_Land_Perception_System_XA(void* self,std::uint32_t flags) {
    return engine::ai::Delete_Land_Perception(self,flags);
}
REIMPL_REPLACE(0x1406b8a60,leaf::Destroy_Land_Perception_System_XA);

void Notify_Unit_Damaged_XA(void* self,void*,void* target) {
    auto* behavior=static_cast<Damage_Behavior_XA*>(self);
    if (!target || (behavior->Object->Flags3A0&0x40)) return;
    auto* object=static_cast<GameObjectClass*>(target);
    if (gameobject::Has_Link_Object_With_Byte_348(object)) object=static_cast<GameObjectClass*>(object->Unknown2B0);
    auto* source=behavior->Object;
    Damage_Data_XA data;
    engine::production::Install_Unit_Damaged_Table(&data);
    data.Target=object; data.Attached=Find_Attached_Target_BQ(object,nullptr)==source;
    auto* signal_source=source ? reinterpret_cast<std::uint8_t*>(source)+0x38:nullptr;
    void* dispatcher=engine::signals::Get_Dispatcher();
    Dispatch_Optional_Signal_UB(dispatcher,signal_source,0x18,reinterpret_cast<std::uintptr_t>(&data));
    Attack_Target_If_In_Range_WU(self,object);
}
REIMPL_REPLACE(0x1404f59d0,leaf::Notify_Unit_Damaged_XA);
}

namespace {
struct Type_Link_XA { void* Name; Type_Link_XA* Next; };
static_assert(offsetof(Type_Link_XA,Next)==8);
bool Has_Type_XA(void* object,std::uintptr_t type) {
    if (!object) return false;
    // Signature from call sites 0x140174cd2, 0x1406aee04 and 0x1406a45a5:
    // rcx object, vtable slot 4 returns the linked type descriptors in rax.
    auto* link=Slot_XA<Type_Link_XA*(*)(void*)>(object,4)(object);
    for (;link;link=link->Next) if (type==0x140a12650 ? link==engine::graphics::Particle_Group_Type<Type_Link_XA>() : engine::lua::Type_Matches(link,type)) return true;
    return false;
}
struct Render_Data_XA { std::uint8_t Pad[0x414]; std::uint8_t Enabled; };
static_assert(offsetof(Render_Data_XA,Enabled)==0x414);
struct Render_Primitive_XA { std::uint8_t Pad[0x118]; Render_Data_XA* Data; };
static_assert(offsetof(Render_Primitive_XA,Data)==0x118);
struct Render_Collection_XA { std::uint8_t Pad[0xd0]; game_stl::Vector<Render_Primitive_XA*> Primitives; };
static_assert(offsetof(Render_Collection_XA,Primitives)==0xd0);
struct Render_Controller_XA { std::uint8_t Pad[0x10]; Render_Collection_XA* Collection; std::uint8_t Gap[0x50]; std::int32_t Buffer; std::uint32_t Pass; };
static_assert(offsetof(Render_Controller_XA,Collection)==0x10);
static_assert(offsetof(Render_Controller_XA,Buffer)==0x68);
static_assert(offsetof(Render_Controller_XA,Pass)==0x6c);
struct Render_Context_XA { std::uint8_t Pad[0x18]; std::int32_t Pass; };
static_assert(offsetof(Render_Context_XA,Pass)==0x18);
struct Spatial_Item_XA { std::uint8_t Pad[0x28]; std::uint32_t Index; std::uint8_t Gap[0xc]; float Extents[3]; };
static_assert(offsetof(Spatial_Item_XA,Index)==0x28);
static_assert(offsetof(Spatial_Item_XA,Extents)==0x38);
struct Spatial_Node_XA { std::uint8_t Pad[0xc]; float Extents[3]; game_stl::Vector<Spatial_Item_XA*> Items; Spatial_Node_XA* Children[2]; };
static_assert(offsetof(Spatial_Node_XA,Extents)==0xc);
static_assert(offsetof(Spatial_Node_XA,Items)==0x18);
static_assert(offsetof(Spatial_Node_XA,Children)==0x30);
struct Spatial_Owner_XA { std::uint8_t Pad[0x10]; Spatial_Node_XA* Root; std::uint8_t Gap[4]; std::int32_t Split; std::uint8_t Dirty; std::uint8_t Gap2[3]; std::uint32_t Pending; float Threshold; };
static_assert(offsetof(Spatial_Owner_XA,Root)==0x10);
static_assert(offsetof(Spatial_Owner_XA,Split)==0x1c);
static_assert(offsetof(Spatial_Owner_XA,Dirty)==0x20);
static_assert(offsetof(Spatial_Owner_XA,Pending)==0x24);
static_assert(offsetof(Spatial_Owner_XA,Threshold)==0x28);
template<class T> void Append_Pointer_XA(game_stl::Vector<T*>* v,T* p) {
    if (v->Last==v->End) leaf::Insert_Qword_Vector_TB(v,v->Last,reinterpret_cast<const std::uint64_t*>(&p));
    else *v->Last++=p;
}
struct Terrain_Mode_XA { std::uint8_t Pad[0x338]; void* Terrain; };
static_assert(offsetof(Terrain_Mode_XA,Terrain)==0x338);
struct Terrain_Type_XA { std::uint8_t Pad[0x4dc]; float Height; std::uint8_t Gap[0x1688-0x4e0]; std::uint32_t Surface; };
static_assert(offsetof(Terrain_Type_XA,Height)==0x4dc);
static_assert(offsetof(Terrain_Type_XA,Surface)==0x1688);
struct Path_Record_XA { std::uint8_t Pad[0x28]; GameObjectClass* Target; };
static_assert(offsetof(Path_Record_XA,Target)==0x28);
}
namespace leaf {
void Draw_Filtered_Primitives_XA(void* self,void* context) {
    auto* owner=static_cast<Render_Controller_XA*>(self);
    auto* collection=owner->Collection;
    if (!Has_Type_XA(collection,0x140a12650)) return;
    const auto pass=owner->Pass;
    const auto buffer=owner->Buffer;
    const auto all=engine::graphics::Render_Features().Bypass_Distortion;
    const bool special=all ? false:static_cast<Render_Context_XA*>(context)->Pass==0xb;
    for (std::uint32_t i=0;i<collection->Primitives.size();++i) {
        if (!all) {
            std::uint8_t property;
            Get_Render_Property_BY(collection->Primitives.First[i],0x3b,&property);
            if (special!=static_cast<bool>(property)) continue;
        }
        auto* primitive=collection->Primitives.First[i];
        if (primitive->Data->Enabled) {
            // r9d holds pass, but 0x140162a20 never reads it (only rcx, rdx, r8d).
            (void)pass;
            Draw_Pending_Primitives_WP(primitive,static_cast<const float* const*>(context),buffer);
        }
    }
}
REIMPL_REPLACE(0x140174cb0,leaf::Draw_Filtered_Primitives_XA);

void Rebuild_Spatial_Tree_XA(void* self) {engine::graphics::Rebuild_Cull_Tree(self);}

bool Can_Reach_Terrain_Position_XA(void* self,void* object,const float* from,const float* to) {
    if (!object) return false;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x14040f7f9: rcx mode; slot 28 returns eax.
    const auto kind=Slot_XA<std::int32_t(*)(void*)>(mode,28)(mode);
    mode=*engine::modes::Manager_Field<void*,0x38>();
    if (kind!=1 || !mode) return true;
    auto* source=static_cast<GameObjectClass*>(object);
    auto* land=static_cast<Terrain_Mode_XA*>(mode);
    float start[3]={from[0],from[1],0};
    start[2]=Terrain_Bilinear_Height_CE(land->Terrain,start[0],start[1]);
    auto* type=static_cast<Terrain_Type_XA*>(source->Type);
    const auto surface=type->Surface;
    auto* registry=foundation::Get_Movement_Class_Manager();
    if (Find_I32_Value_By_Key_JL(registry,surface)&0x20) {
        const auto height=Query_Terrain_Height_KU(land->Terrain,start);
        if (!(start[2]>height)) start[2]=height;
    }
    start[2]+=static_cast<Terrain_Type_XA*>(source->Type)->Height;
    auto* record=static_cast<Path_Record_XA*>(static_cast<void*>(foundation::Last_Movement_Command_At_E8(self)));
    float end[3]={to[0],to[1],to[2]};
    end[2]+=static_cast<Terrain_Type_XA*>(record->Target->Type)->Height;
    const float radius=Length_From_Two_Outputs_LB_Entry(reinterpret_cast<std::uint64_t>(source->Type));
    auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),source->OwnerIndex);
    return !Crosses_Object_Radius_WV(mode,source,record->Target,start,end,player,0,radius);
}
REIMPL_REPLACE(0x14040f7c0,leaf::Can_Reach_Terrain_Position_XA);

// Original name unknown. The first vector element is deliberately reused on
// every iteration (0x1405cf960 loads [r8], without applying the loop index).
float Choose_Formation_Curvature_XA(void*,void* objects,void* target,const float* position,float radius,std::uintptr_t,float fallback,float first,float second) {
    auto* vector=static_cast<game_stl::Vector<void*>*>(objects);
    if ((reinterpret_cast<std::uintptr_t>(vector->Last)-reinterpret_cast<std::uintptr_t>(vector->First)&~std::uintptr_t{7})==8) return fallback;
    float point[3]; Clamp_Target_Position_WP(target,point,nullptr);
    const float dx=point[0]-position[0],dy=point[1]-position[1],dz=point[2]-position[2];
    const float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    if (distance>radius*3.0f) return fallback;
    float direction[4]; Direction_To_Euler_BV(direction,position,point);
    float total=0.0f;
    for (std::uint32_t i=0;i<vector->size();++i) {
        if (!*vector->First) continue;
        auto* object=static_cast<GameObjectClass*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(*vector->First),0));
        if (!object) continue;
        const float turn=Scaled_Field_38C_By_Mode(object->Type);
        const float speed=collision::Collision_Type_Speed(object->Type,object);
        const float scaled=(speed/(3.1415927410125732f*2.0f))*(360.0f/turn);
        float difference[4]; Subtract_Euler_Once_CE(direction,difference,reinterpret_cast<Position_Owner_XA*>(object)->Euler);
        const float angle=::Wrap_Degrees_180(difference[2]);
        const float radians=((3.1415927410125732f*2.0f)/360.0f)*angle;
        const float cosine=(std::bit_cast<std::uint32_t>(radians)&0x7f800000)<=0x1d000000 ? 1.0f:foundation::Cosine(radians);
        float value=(1.0f-cosine)*scaled;
        if (0.0f>angle) value=-value;
        total+=value;
    }
    const float average=total/static_cast<float>(vector->size());
    const float distance2=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
    const float curve=average/distance2;
    const float a=static_cast<float>(foundation::Absolute(static_cast<double>(curve-first)));
    const float b=static_cast<float>(foundation::Absolute(static_cast<double>(curve-second)));
    return b>a ? first:second;
}
REIMPL_REPLACE(0x1405cf810,leaf::Choose_Formation_Curvature_XA);

void Queue_Fleet_Move_XA(void*,void* object,void* from,void* to) {
    if (!object || !to) return;
    auto* fleet=static_cast<GameObjectClass*>(object);
    auto* origin=static_cast<GameObjectClass*>(from);
    if (!origin) { origin=fleet->Unknown2B0; if (!origin || reinterpret_cast<Planet_Marker_XA*>(origin)->Marker==0xff) return; }
    auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),fleet->OwnerIndex);
    game_stl::Vector<void*> path{};
    const auto gate=static_cast<std::uint8_t>(Get_Object_Gate(fleet));
    Path_Request_XA request;
    reimpl::original<void*(*)(void*)>(0x1403eeff0)(&request);
    request.Player=player; request.From=origin; request.To=to;
    request.Flags[0]=static_cast<Path_Player_XA*>(player)->Flags->Restricted!=0 || gate!=0;
    request.Flags[1]=gate; request.Flags[4]=1; request.Flags[2]=gate;
    auto* paths=engine::modes::Get_Galactic_Pathfinder();
    if (Find_Object_Path_WS(paths,&request,&path)) {
        paths=engine::modes::Get_Galactic_Pathfinder();
        if (engine::modes::Validate_Galactic_Path(paths,&path)) {
            DynamicVectorClass<Active_SFX_XA*> objects;
            engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
            objects.Vector=nullptr; objects.IsAllocated=0; objects.ActiveCount=0;
            objects.Vector=reimpl::call<Active_SFX_XA**>(0x140769c9c,std::uint64_t{0x50});
            objects.VectorMax=10; objects.Vector[0]=reinterpret_cast<Active_SFX_XA*>(fleet); ++objects.ActiveCount;
            auto* memory=game_stl::Game_New(0x248);
            auto* select=memory ? Construct_Select_Event_TA(memory):nullptr;
            Collect_Unique_Object_Ids(select,&objects);
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),select);
            memory=game_stl::Game_New(0x68);
            auto* move=memory ? reimpl::original<void*(*)(void*)>(0x1403c41c0)(memory):nullptr;
            Copy_Object_Ids_UP(move,&path,fleet);
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),move);
            objects.ActiveCount=0;
            memory=game_stl::Game_New(0x248);
            select=memory ? Construct_Select_Event_TA(memory):nullptr;
            Collect_Unique_Object_Ids(select,&objects);
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),select);
            engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
            Free_Dynamic_XA(&objects);
        }
    }
    if (path.First) game_stl::Free_Storage(&path);
}
REIMPL_REPLACE(0x1403d2f70,leaf::Queue_Fleet_Move_XA);
}

namespace {
struct Lua_Arguments_XA { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Values; };
static_assert(offsetof(Lua_Arguments_XA,Values)==0x10);
struct Lua_Bool_XA { void* VTable; std::uint32_t References; std::uint8_t Pad[4]; std::uint8_t Value; };
static_assert(offsetof(Lua_Bool_XA,Value)==0x10);
struct Movement_Status_XA { std::uint8_t Pad[0x40]; std::uint8_t Finished; std::uint8_t Waiting; std::uint8_t Gap[6]; void* Fleet; void* Destination; std::int32_t Policy; };
static_assert(offsetof(Movement_Status_XA,Finished)==0x40);
static_assert(offsetof(Movement_Status_XA,Waiting)==0x41);
static_assert(offsetof(Movement_Status_XA,Fleet)==0x48);
static_assert(offsetof(Movement_Status_XA,Destination)==0x50);
static_assert(offsetof(Movement_Status_XA,Policy)==0x58);
struct Movement_Mode_Data_XA { std::uint8_t Pad[0x478]; std::int32_t Pending; std::uint8_t Gap[0x14]; std::int32_t Active; };
static_assert(offsetof(Movement_Mode_Data_XA,Pending)==0x478);
static_assert(offsetof(Movement_Mode_Data_XA,Active)==0x490);
struct Movement_Mode_XA { std::uint8_t Pad[0x18]; Movement_Mode_Data_XA* Data; };
static_assert(offsetof(Movement_Mode_XA,Data)==0x18);
struct Task_Force_XA { std::uint8_t Pad[0xf0]; void* ScriptWrapper; };
static_assert(offsetof(Task_Force_XA,ScriptWrapper)==0xf0);
struct Movement_Player_Flags_XA { std::uint8_t Pad[0x10b]; std::uint8_t AllowHostile; };
static_assert(offsetof(Movement_Player_Flags_XA,AllowHostile)==0x10b);
struct Movement_Player_XA { std::uint8_t Pad[0x68]; Movement_Player_Flags_XA* Flags; };
static_assert(offsetof(Movement_Player_XA,Flags)==0x68);
struct Fleet_Data_XA { std::uint8_t Pad[0x96]; std::uint8_t MovingHostile; };
static_assert(offsetof(Fleet_Data_XA,MovingHostile)==0x96);
struct Object_Name_Type_XA { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Object_Name_Type_XA,Name)==0xf8);
void* Wrapped_Object_XA(void* wrapper) { return *reinterpret_cast<void**>(static_cast<char*>(wrapper)+0x60); }
void* Wrapped_Value_XA(void* wrapper) { return *reinterpret_cast<void**>(static_cast<char*>(wrapper)+0x28); }
void Ref_XA(void* object,std::size_t slot) {
    // Signature from call sites 0x1406a468e/0x1406a4709 and 0x1406af1fc:
    // rcx object is the only defined argument; slots 0/1 AddRef/Release, return unused.
    Slot_XA<void(*)(void*)>(object,slot)(object);
}
}
namespace leaf {
void* Are_On_Opposite_Sides_Of_Shield_XA(void*,void* script,void* parameters) {
    auto* args=static_cast<Lua_Arguments_XA*>(parameters);
    const auto count=args->Values.size();
    if (((count-2)&~std::uint64_t{2})!=0) { Script_Error_VR(script,"Are_On_Opposite_Sides_Of_Shield -- invalid number of parameters.  Expected 2 or 4, got %d.",count); return nullptr; }
    float first[4],second[4];
    if (!static_cast<std::uint8_t>(Resolve_Wrapper_Position_PU(args->Values.First[0],first,nullptr))) { Script_Error_VR(script,"Are_On_Opposite_Sides_Of_Shield -- could not extract a position from parameter 1."); return nullptr; }
    auto* source=Has_Type_XA(args->Values.First[0],0x140a43b18) ? Wrapped_Object_XA(args->Values.First[0]):nullptr;
    auto* target=Has_Type_XA(args->Values.First[1],0x140a43b18) ? Wrapped_Object_XA(args->Values.First[1]):nullptr;
    if (!static_cast<std::uint8_t>(Resolve_Wrapper_Position_PU(args->Values.First[1],second,nullptr))) { Script_Error_VR(script,"Are_On_Opposited_Sides_Of_Shield -- could not extract a position from parameter 2."); return nullptr; }
    void* player=nullptr; std::uint8_t relation=0;
    if (args->Values.size()==4) {
        auto* p=args->Values.First[2];
        if (!Has_Type_XA(p,0x140a44260)) { Script_Error_VR(script,"Are_On_Opposite_Sides_Of_Shield -- invalid type for parameter 3.  Expected player."); return nullptr; }
        auto* retained=static_cast<luascript::LuaVar*>(p);retained->AddRef();bool valid=true;
        engine::lua::With_Reference(retained,[&]{
            auto* b=args->Values.First[3];
            if (!Has_Type_XA(b,0x140a157b0)) {valid=false;Script_Error_VR(script,"Are_On_Opposite_Sides_Of_Shield -- invalid type for parameter 4.  Expected boolean.");return;}
            auto* boolean=static_cast<luascript::LuaVar*>(b);boolean->AddRef();engine::lua::With_Reference(boolean,[&]{player=Wrapped_Value_XA(p);relation=static_cast<Lua_Bool_XA*>(b)->Value;});
        });
        if(!valid)return nullptr;
    }
    auto* mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1);
    if (!mode) { Script_Error_VR(script,"Are_On_Opposite_Sides_Of_Shield -- this function is only valid in land mode."); return nullptr; }
    auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if (!value) return nullptr;
    value->RefCount=0; engine::lua::Initialize_Bool_Header(value);value->AddRef();
    return engine::lua::With_Reference(value,[&]()->void*{value->Value=Crosses_Object_Radius_WV(mode,source,target,first,second,player,relation,0.0f);return luascript::Return_Variable(nullptr,value);});
}
REIMPL_REPLACE(0x1406a44e0,leaf::Are_On_Opposite_Sides_Of_Shield_XA);

void* Movement_Get_Next_Hop_XA(void* self) {
    auto* status=static_cast<Movement_Status_XA*>(self);
    auto* mode=*engine::modes::Manager_Field<Movement_Mode_XA*,0x38>();
    if (mode->Data->Pending>0 || mode->Data->Active>0) { status->Waiting=1; return nullptr; }
    auto* value=Wrapped_Value_XA(self);
    void* script=value;
    if (!Has_Type_XA(value,0x140a15740)) {
        script=nullptr; value=Wrapped_Value_XA(self);
        if (Has_Type_XA(value,0x140a441e0)) {
            script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(static_cast<Task_Force_XA*>(value)->ScriptWrapper));
            if (TaskForce_Get_Unit_Count_SF(value)==0) { status->Finished=1; return nullptr; }
        }
    }
    if (!status->Fleet || !Wrapped_Object_XA(status->Fleet)) {
        status->Finished=1;
        if (script) {
            luascript::Script_Message(static_cast<luascript::LuaScriptClass*>(script),"MovementBlockStatus::Get_Next_Hop -- ResultObject no longer valid.");
            if (status->Fleet) { Ref_XA(status->Fleet,1); status->Fleet=nullptr; }
        }
        return nullptr;
    }
    auto* planet=static_cast<GameObjectClass*>(Wrapped_Object_XA(status->Fleet))->Unknown2B0;
    if (!planet || reinterpret_cast<Planet_Marker_XA*>(planet)->Marker==0xff) {
        status->Finished=1;
        if (script) luascript::Script_Message(static_cast<luascript::LuaScriptClass*>(script),"MovementBlockStatus::Get_Next_Hop -- Fleet: %8.8X doesn't appear to be on a planet",
                                            static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(Wrapped_Object_XA(status->Fleet))));
        return nullptr;
    }
    if (planet==Wrapped_Object_XA(status->Destination)) { status->Finished=1; return nullptr; }
    auto* fleet=static_cast<GameObjectClass*>(Wrapped_Object_XA(status->Fleet));
    auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),fleet->OwnerIndex);
    Path_Request_XA request;
    reimpl::original<void*(*)(void*,void*)>(0x1403eefd0)(&request,player);
    request.From=planet; request.To=Wrapped_Object_XA(status->Destination);
    const auto policy=status->Policy;
    request.Flags[0]=policy==5; request.Flags[1]=policy==5; request.Flags[2]=policy==5;
    request.Flags[4]=policy>=2; request.Flags[3]=policy>=3;
    request.Flags[5]=Has_Type_XA(Wrapped_Value_XA(self),0x140a441e0);
    game_stl::Vector<void*> path{};
    auto* paths=engine::modes::Get_Galactic_Pathfinder();
    void* next=nullptr;
    if (!Find_Object_Path_WS(paths,&request,&path)) {
        status->Finished=1;
        if (script) {
            auto* destination=static_cast<GameObjectClass*>(Wrapped_Object_XA(status->Destination));
            const char* to=static_cast<Object_Name_Type_XA*>(destination->Type)->Name.c_str();
            const char* from=static_cast<Object_Name_Type_XA*>(planet->Type)->Name.c_str();
            luascript::Script_Message(static_cast<luascript::LuaScriptClass*>(script),"MovementBlockStatus::Get_Next_Hop -- Unable to find a path from %s to %s.",from,to);
        }
    } else {
        auto* candidate=path.size()>1 ? path.First[1]:nullptr;
        // Signature from call site 0x1406af0b8: rcx candidate, edx 3; slot 2 returns interface in rax.
        auto* behavior=Slot_XA<void*(*)(void*,std::uint32_t)>(candidate,2)(candidate,3);
        auto* owner=behavior ? Planetary_Find_Owner_NF(behavior):nullptr;
        bool accept=true;
        if (owner) {
            fleet=static_cast<GameObjectClass*>(Wrapped_Object_XA(status->Fleet));
            auto* own=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),fleet->OwnerIndex);
            if (owner!=own) {
                bool hostile=false;
                if (candidate!=Wrapped_Object_XA(status->Destination)) {
                    fleet=static_cast<GameObjectClass*>(Wrapped_Object_XA(status->Fleet));
                    auto* record=static_cast<Movement_Player_XA*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),fleet->OwnerIndex));
                    auto* flags=record ? record->Flags:nullptr;
                    if (flags->AllowHostile) {
                        fleet=static_cast<GameObjectClass*>(Wrapped_Object_XA(status->Fleet));
                        reinterpret_cast<Fleet_Data_XA*>(fleet->FleetData)->MovingHostile=1;
                        hostile=true;
                    }
                }
                if (!hostile && status->Policy<2) { status->Finished=1; accept=false; }
            }
        }
        if (accept) next=candidate;
    }
    if (path.First) game_stl::Free_Storage(&path);
    return next;
}
REIMPL_REPLACE(0x1406aedc0,leaf::Movement_Get_Next_Hop_XA);
}

namespace {
struct Formation_Record_XA { std::uint8_t Pad[0x28]; GameObjectClass* Target; void* Parameter; std::uint8_t Gap[0x10]; std::uint32_t Flags; std::uint8_t Tail[0x1c]; };
static_assert(offsetof(Formation_Record_XA,Target)==0x28);
static_assert(offsetof(Formation_Record_XA,Parameter)==0x30);
static_assert(offsetof(Formation_Record_XA,Flags)==0x48);
static_assert(sizeof(Formation_Record_XA)==0x68);
struct Formation_XA { game_stl::Vector<GameObjectClass*> Objects; std::uint8_t Pad[0xe8-0x18]; game_stl::Vector<Formation_Record_XA> Records; std::uint8_t Gap[0x218-0x100]; std::int32_t Mode; std::uint8_t Gap2[0x14]; std::uint8_t SkipTeams; };
static_assert(offsetof(Formation_XA,Objects)==0);
static_assert(offsetof(Formation_XA,Records)==0xe8);
static_assert(offsetof(Formation_XA,Mode)==0x218);
static_assert(offsetof(Formation_XA,SkipTeams)==0x230);
struct Object_Kind_XA { std::uint8_t Pad[0x33b]; std::uint8_t MovementKind; std::uint8_t Gap[0xc]; std::uint8_t TeamKind; };
static_assert(offsetof(Object_Kind_XA,MovementKind)==0x33b);
static_assert(offsetof(Object_Kind_XA,TeamKind)==0x348);
struct Position_Type_XA { std::uint8_t Pad[0xa4]; std::uint8_t PositionFlag; };
static_assert(offsetof(Position_Type_XA,PositionFlag)==0xa4);
std::int32_t Mode_Kind_XA() {
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call sites 0x14040ef41/0x14040f011: rcx mode, slot 28, eax result.
    return mode ? Slot_XA<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
}
void* Object_Interface_XA(void* object,std::uint32_t kind) {
    // Signature from call sites 0x14040efd3/0x14040f051: rcx object, edx kind, slot 2 returns rax.
    return Slot_XA<void*(*)(void*,std::uint32_t)>(object,2)(object,kind);
}
bool Is_Individual_XA(void* interface) {
    // Signature from call site 0x14040efe1: only rcx interface, slot 70 returns al.
    return Slot_XA<bool(*)(void*)>(interface,70)(interface);
}
}
namespace leaf {
bool Can_Formation_Reach_Target_XA(void* self) {
    auto* formation=static_cast<Formation_XA*>(self);
    const auto count=static_cast<std::uint32_t>(formation->Records.size());
    if (!count || static_cast<std::uint32_t>(formation->Objects.size())==0) return true;
    auto* record=formation->Records.Last-1;
    if (count>1 && (record->Flags&0x10)) record=static_cast<Formation_Record_XA*>(foundation::Movement_Order_At(self,count-2));
    auto* target=record->Target;
    if (!target) return true;
    if (leaf::Timeout_Check_Field_2BC_Entry(target)) {
        auto* first=formation->Objects.size() ? *formation->Objects.First:nullptr;
        if (!static_cast<Position_Type_XA*>(first->Type)->PositionFlag) return false;
    }
    auto* first=formation->Objects.size() ? *formation->Objects.First:nullptr;
    if (Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),first->OwnerIndex,target,1)) return false;
    const auto kind=Mode_Kind_XA();
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    void* land=(kind==1 && formation->Mode==1) ? mode:nullptr;
    auto* predicted=static_cast<float*>(Predict_Position_RM(target,1.0f));
    const float position[3]={predicted[0],predicted[1],predicted[2]};
    for (std::uint32_t i=0;i<static_cast<std::uint32_t>(formation->Objects.size());++i) {
        auto* object=static_cast<std::uint64_t>(i)<formation->Objects.size() ? formation->Objects.First[i]:nullptr;
        if (!object) continue;
        if (reinterpret_cast<Object_Kind_XA*>(object)->TeamKind!=0xff) {
            auto* interface=Object_Interface_XA(object,1);
            if (interface && !Is_Individual_XA(interface)) object=static_cast<GameObjectClass*>(Get_First_Node_Link(object->TeamData));
            if (Mode_Kind_XA()==2 && formation->SkipTeams) continue;
        }
        if (gameobject::Special_Ability_Accepts(object) || reinterpret_cast<Object_Kind_XA*>(object)->MovementKind==0xff) continue;
        auto* movement=Object_Interface_XA(object,9);
        // Signature from call site 0x14040f068: rcx interface, rdx position,
        // r8 target, r9 record parameter; slot 46 returns al.
        if (Slot_XA<bool(*)(void*,const float*,void*,void*)>(movement,46)(movement,&object->PositionX,target,record->Parameter)) return false;
        float checked[3]={position[0],position[1],position[2]};
        // Signature from call site 0x14040f0a5: same four registers, plus
        // stack +0x20 checked position; slot 43 returns al.
        if (!Slot_XA<bool(*)(void*,const float*,void*,void*,float*)>(movement,43)(movement,&object->PositionX,target,record->Parameter,checked)) return false;
        if (land) {
            float start[4],end[4];
             ::gameobject::Position_With_Type_Offset<void*, void*>(object,start);
             ::gameobject::Position_With_Type_Offset<void*, void*>(target,end);
            auto* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerIndex);
            if (Crosses_Object_Radius_WV(land,object,target,start,end,owner,0,0.0f)) return false;
        }
    }
    return true;
}
REIMPL_REPLACE(0x14040edd0,leaf::Can_Formation_Reach_Target_XA);
}

namespace {
struct Float_Pair_XA { float X,Y; };
static_assert(sizeof(Float_Pair_XA)==8);
struct Formation_Behavior_XA { std::uint8_t Pad[0x28]; GameObjectClass* Object; };
static_assert(offsetof(Formation_Behavior_XA,Object)==0x28);
struct Formation_Offset_XA { std::uint8_t Pad[0x114]; float Position[3]; };
static_assert(offsetof(Formation_Offset_XA,Position)==0x114);
float Next_Radical_XA(void* sequence) { return foundation::Next_Radical_Inverse(sequence); }
float Type_Spacing_XA(void* type) { return ::tiny::Get_Float_Field<0x16d4>(type); }
}
namespace leaf {
bool Scatter_Formation_Members_XA(void* self,std::uint8_t move,const float* direction) {
    auto* behavior=static_cast<Formation_Behavior_XA*>(self);
    const float perpendicular=-direction[1],forward=direction[0];
    // Signature from call site 0x1405ac2fb: rcx owner, edx 22,
    // r8 direction remains the entry argument; slot 2 returns rax.
    auto* team=Slot_XA<void*(*)(void*,std::uint32_t,const float*)>(behavior->Object,2)(behavior->Object,22,direction);
    if (!team) return false;
    const auto count=static_cast<std::uint32_t>(collision::Interface_Member_Count(team));
    if (!count) return false;
    auto* first=static_cast<GameObjectClass*>(collision::Interface_Member_At(team,0));
    if (!first || !first->Type) return false;
    const auto root=static_cast<std::int64_t>(foundation::Square_Root(static_cast<float>(count)));
    auto columns=static_cast<std::uint32_t>(root);
    if (columns*columns!=count) ++columns;
    if (!columns) return false;
    const auto rows=count/columns+(count%columns!=0);
    float x_extent,y_extent;
    float separation=reimpl::original<float(*)(void*,float*,float*)>(0x140371e30)(first->Type,&x_extent,&y_extent);
    const float gap=Type_Spacing_XA(first->Type)*20.0f;
    float width=static_cast<float>(columns-1)*gap+static_cast<float>(columns)*x_extent;
    float height=static_cast<float>(rows-1)*gap+static_cast<float>(rows)*y_extent;
    if (Is_Unit_Ability_Enabled_VU(behavior->Object,7,1)) {
        const float scale=*engine::config::Game_Constants_Field<float,0x153c>(); width*=scale; height*=scale; separation*=scale;
    }
    game_stl::Vector<Float_Pair_XA> points{};
    const auto seed=static_cast<std::uint32_t>(behavior->Object->Unknown50)* *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    std::uint32_t sequence_x[2],sequence_y[2];
    Set_Dword_Pair_SG(sequence_x,2,seed); Set_Dword_Pair_SG(sequence_y,3,seed);
    std::uint32_t attempts=0;
    do {
        if (points.size()>=count) break;
        ++attempts;
        Float_Pair_XA point;
        point.X=(Next_Radical_XA(sequence_x)-0.5f)*width;
        point.Y=(Next_Radical_XA(sequence_y)-0.5f)*height;
        bool overlapping=false;
        for (std::uint32_t i=0;i<points.size();++i) {
            const float dy=point.Y-points.First[i].Y,dx=point.X-points.First[i].X;
            const float distance=foundation::Square_Root(dy*dy+dx*dx);
            if (5.0f+separation>distance) { overlapping=true; break; }
        }
        if (!overlapping) {
            if (points.Last==points.End) Insert_Pair32_Allocated_SY(&points,points.Last,&point);
            else *points.Last++=point;
        }
    } while (attempts<1000);
    bool result;
    if (points.size()<count) result=static_cast<std::uint8_t>(Place_Formation_Members_WU(self,move,direction))!=0;
    else {
        const auto comparator=static_cast<std::uint8_t>(reinterpret_cast<std::uintptr_t>(direction));
        Sort_Float_Pairs_WN(points.First,points.Last,static_cast<std::int64_t>(points.size()),comparator);
        game_stl::Vector<GameObjectClass*> members{};
        for (std::uint32_t i=0;i<count;++i) {
            auto* member=static_cast<GameObjectClass*>(collision::Interface_Member_At(team,static_cast<std::int32_t>(i)));
            if (member) Append_Pointer_XA(&members,member);
        }
        auto* owner=behavior->Object;
        engine::modes::Formation_Projection projection(owner->PositionX,owner->PositionY,owner->PositionZ,direction);
        auto predicate=engine::modes::Formation_Projection::Greater;
        Sort_Pointers_By_Callback_VP(reinterpret_cast<void**>(members.First),reinterpret_cast<void**>(members.Last),static_cast<std::int64_t>(members.size()),predicate);
        projection.AxisX=perpendicular; projection.AxisY=forward;
        std::uint32_t end=0;
        do {
            const auto begin=end;
            const float threshold=height/static_cast<float>(rows);
            while (end<count) {
                if (points.First[begin].X-points.First[end].X>threshold) break;
                ++end;
            }
            Sort_Pointers_By_Callback_VP(reinterpret_cast<void**>(members.First+begin),reinterpret_cast<void**>(members.First+end),end-begin,predicate);
            Sort_Descending_Second_Floats_VQ(points.First+begin,points.First+end,end-begin,comparator);
            // The original skips the first element following each completed range.
            ++end;
        } while (end<count);
        const auto member_count=members.size();
        for (std::uint32_t i=0;i<member_count;++i) {
            auto* object=members.First[i];
            const auto point=points.First[i];
            auto* offsets=reinterpret_cast<Formation_Offset_XA*>(object->LocomotorData);
            offsets->Position[0]=point.X; offsets->Position[1]=point.Y; offsets->Position[2]=0.0f;
            if (move) {
                owner=behavior->Object;
                float world[3];
                world[2]=(point.X*0.0f+owner->PositionZ)+point.Y*0.0f;
                world[1]=(point.X*direction[1]+owner->PositionY)+point.Y*forward;
                world[0]=perpendicular*point.Y+(point.X*direction[0]+owner->PositionX);
                Set_Position_Refresh(object,world,0);
                Set_Object_Position_Pair(object,reinterpret_cast<Position_Owner_XA*>(behavior->Object)->Euler);
            }
        }
        result=true;
        if (members.First) game_stl::Free_Storage(&members);
    }
    if (points.First) game_stl::Free_Storage(&points);
    return result;
}
REIMPL_REPLACE(0x1405ac2a0,leaf::Scatter_Formation_Members_XA);
}

namespace {
struct Reward_Context_XA { std::uint8_t Pad[0x638]; void* Player; };
static_assert(offsetof(Reward_Context_XA,Player)==0x638);
struct Fleet_Reward_XA { std::uint8_t Pad[0x50]; game_stl::String From,To,Relation; std::uint8_t Gap[0x228-0xb0]; Reward_Context_XA* Context; };
static_assert(offsetof(Fleet_Reward_XA,From)==0x50);
static_assert(offsetof(Fleet_Reward_XA,To)==0x70);
static_assert(offsetof(Fleet_Reward_XA,Relation)==0x90);
static_assert(offsetof(Fleet_Reward_XA,Context)==0x228);
struct Mode_Data_Pointer_XA { std::uint8_t Pad[0x18]; void* Data; };
static_assert(offsetof(Mode_Data_Pointer_XA,Data)==0x18);
}
namespace leaf {
void Move_Story_Fleet_XA(void* self) {
    auto* reward=static_cast<Fleet_Reward_XA*>(self);
    if (!reward->From.Size || !reward->To.Size || !reward->Relation.Size) return;
    const auto find_planet=[](const char* name) {
        auto* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name);
        auto* mode=*engine::modes::Manager_Field<Mode_Data_Pointer_XA*,0x38>();
        auto* objects=static_cast<DynamicVectorClass<GameObjectClass*>*>(Collect_Objects_Of_Type_BQ(mode->Data,type,nullptr));
        if (!objects->ActiveCount) {
            Story_Log_Printf_NL("STORY REWARD FLASH OBJECT- Unable to find planet %s\015\012",&static_cast<Object_Name_Type_XA*>(type)->Name);
            return static_cast<GameObjectClass*>(nullptr);
        }
        return objects->Vector[0];
    };
    auto* source=find_planet(reward->From.c_str());
    auto* destination=find_planet(reward->To.c_str());
    if (!source || !destination) return;
    DynamicVectorClass<Active_SFX_XA*> selected;
    reimpl::use_original_vtable(&selected,0x140800488);
    selected.Vector=nullptr; selected.ActiveCount=0; selected.VectorMax=0; selected.IsAllocated=0;
    const auto relation=leaf_h::Hashed_Name_Value(reward->Relation.c_str());
    auto* contents=static_cast<DynamicVectorClass<GameObjectClass*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(source));
    for (std::int32_t i=0;i<contents->ActiveCount;++i) {
        auto* object=contents->Vector[i];
        const bool matches=Child_Id_Lookup_Then_Flag_Clear(object,reward->Context->Player,0);
        if (matches ? relation==1:relation==3) {
            if (selected.ActiveCount>=selected.VectorMax) Grow_SFX_Vector_XA(&selected,selected.VectorMax+std::max(selected.VectorMax/10,10));
            selected.Vector[selected.ActiveCount++]=reinterpret_cast<Active_SFX_XA*>(object);
        }
    }
    void* player=reward->Context->Player;
    if (relation==3) player=First_Player_With_Flag_OS(player);
    if (selected.ActiveCount) {
        auto* fleet=reinterpret_cast<GameObjectClass*>(selected.Vector[0]);
        if (selected.ActiveCount>1) {
            for (std::int32_t i=1;i<selected.ActiveCount;++i) {
                auto* member=reinterpret_cast<GameObjectClass*>(selected.Vector[i]);
                auto* allocation=game_stl::Game_New(0x68);
                auto* event=allocation ? Construct_FleetManagementEvent_Entry(allocation):nullptr;
                Set_Object_Reference_Ids(event,source->Unknown50,fleet->Unknown50,member->Unknown50,3,0,0x3fffff,0x3fffff);
                Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
            }
            Free_Dynamic_XA(&selected);
            if (selected.ActiveCount>=selected.VectorMax) Grow_SFX_Vector_XA(&selected,selected.VectorMax+std::max(selected.VectorMax/10,10));
            selected.Vector[selected.ActiveCount++]=reinterpret_cast<Active_SFX_XA*>(fleet);
        }
        auto* allocation=game_stl::Game_New(0x248);
        auto* event=allocation ? Construct_Select_Event_TA(allocation):nullptr;
        Collect_Unique_Object_Ids(event,&selected);
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
        game_stl::Vector<void*> path{};
        Path_Request_XA request;
        reimpl::original<void*(*)(void*)>(0x1403eeff0)(&request);
        request.Player=player; request.From=source; request.To=destination;
        request.Flags[0]=static_cast<Path_Player_XA*>(player)->Flags->Restricted!=0 || static_cast<std::uint8_t>(Get_Object_Gate(fleet))!=0;
        request.Flags[1]=static_cast<std::uint8_t>(Get_Object_Gate(fleet));
        request.Flags[4]=1;
        request.Flags[2]=static_cast<std::uint8_t>(Get_Object_Gate(fleet));
        void* singleton=engine::modes::Get_Galactic_Pathfinder();
        if (Find_Object_Path_WS(singleton,&request,&path)) {
            allocation=game_stl::Game_New(0x68);
            event=allocation ? reimpl::original<void*(*)(void*)>(0x1403c41c0)(allocation):nullptr;
            Copy_Object_Ids_UP(event,&path,fleet);
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
            Story_Log_Printf_NL("STORY REWARD - Moving fleet from %s to %s\015\012",static_cast<Object_Name_Type_XA*>(source->Type)->Name.c_str(),static_cast<Object_Name_Type_XA*>(destination->Type)->Name.c_str());
        }
        if (path.First) game_stl::Free_Storage(&path);
    }
    reimpl::use_original_vtable(&selected,0x140800488);
    Free_Dynamic_XA(&selected);
}
REIMPL_REPLACE(0x140460050,leaf::Move_Story_Fleet_XA);
}

namespace {
// CommandBarClass member storage, from constructor 0x1402d9890.
struct Command_Text_XA { game_stl::String Text; std::uint8_t Pad[0x58]; };
static_assert(sizeof(Command_Text_XA)==0x78);
struct Command_Row_XA { DynamicVectorClass<void*> Components[6]; };
static_assert(sizeof(Command_Row_XA)==0x90);
struct Command_Record_XA { void* Object; std::uint8_t Pad[0x60]; };
static_assert(sizeof(Command_Record_XA)==0x68);
struct Command_Reference_Node_XA { void* Owner; void* Next; };
struct Command_Reference_XA { Command_Reference_Node_XA* Node; void* Fields[4]; };
static_assert(sizeof(Command_Reference_XA)==0x28);
struct Command_Tree_Node_XA { void* Left; void* Parent; void* Right; std::uint16_t Flags; };
static_assert(offsetof(Command_Tree_Node_XA,Left)==0);
static_assert(offsetof(Command_Tree_Node_XA,Parent)==8);
static_assert(offsetof(Command_Tree_Node_XA,Right)==0x10);
static_assert(offsetof(Command_Tree_Node_XA,Flags)==0x18);
#pragma pack(push,1)
struct Command_Constructor_XA {
    std::uint8_t Gap0[0x8];
    DynamicVectorClass<void*> Buttons;
    std::uint8_t Gap20[0x20];
    void* Focus;
    std::uint8_t Visible;
    std::uint8_t Gap49[0x7];
    game_stl::String Name;
    std::uint8_t Gap70[0x18];
    game_stl::String Label;
    std::uint8_t GapA8[0x58];
    Command_Text_XA TextEntries[8];
    game_stl::String LastText;
    std::uint8_t Gap4E0[0x48];
    DynamicVectorClass<void*> TutorialTexts;
    DynamicVectorClass<void*> Blips;
    std::uint8_t Gap558[0x8];
    DynamicVectorClass<void*> ActionButtons;
    std::uint8_t Gap578[0x60];
    DynamicVectorClass<void*> PlanetButtons;
    std::uint8_t Gap5F0[0x20];
    game_stl::String SettingsName;
    game_stl::List Settings;
    game_stl::List ButtonMap;
    game_stl::List ButtonList;
    game_stl::List TextMap;
    game_stl::List DisplayMap;
    Command_Row_XA Rows[13];
    void* Texture;
    DynamicVectorClass<void*> PlanetDisplays;
    std::uint8_t GapDF0[0x1b0];
    std::uint8_t DisplayEnabled;
    std::uint8_t GapFA1[0x7];
    std::uint64_t DisplayState;
    std::uint32_t DisplayCount;
    std::uint8_t GapFB4[0x4];
    void* DisplayPointers[6];
    std::uint8_t GapFE8[0x28];
    std::uint32_t Width;
    std::uint32_t Height;
    float Aspect;
    std::uint8_t Gap101C[0x24];
    void* Icons[16];
    std::uint8_t IconsEnabled;
    std::uint8_t Gap10C1[0x7];
    std::uint32_t IconCount;
    std::uint8_t Gap10CC[0x44];
    DynamicVectorClass<void*> Types;
    std::uint8_t Gap1128[0x8];
    DynamicVectorClass<void*> Components;
    DynamicVectorClass<void*> ExtraComponents;
    std::uint8_t Gap1160[0x8];
    DynamicVectorClass<void*> TutorialPointers;
    void* TutorialOwner;
    DynamicVectorClass<void*> ObjectGroups[77];
    DynamicVectorClass<void*> ExtraObjectGroups[77];
    game_stl::List ObjectMap;
    game_stl::List SelectionMap;
    game_stl::List AbilityMap;
    void* CurrentObject;
    std::uint8_t Gap2030[0x11];
    std::uint8_t ObjectFlag;
    std::uint8_t Gap2042[0xe];
    void* SelectionOwner;
    std::uint8_t SelectionEnabled;
    std::uint8_t Gap2059[0x17];
    std::uint64_t SelectionStates[4];
    std::uint8_t Gap2090[0x8];
    std::uint64_t SelectionMask;
    std::uint8_t Gap20A0[0xc];
    std::uint8_t SelectionFlag;
    std::uint8_t Gap20AD[0x3];
    std::uint8_t ActionFlag;
    std::uint8_t Gap20B1[0x1];
    std::uint16_t ActionFlags;
    std::uint8_t Gap20B4[0xc];
    void* ActionOwner;
    std::uint8_t Gap20C8[0x8];
    void* ActionPointers[3];
    std::uint8_t Gap20E8[0x8];
    DynamicVectorClass<void*> ActionTexts;
    void* ActionState[2];
    std::uint8_t ActionsEnabled;
    std::uint8_t Gap2119[0x3];
    std::uint32_t ActionIndex;
    std::uint8_t Gap2120[0xc];
    std::uint64_t ActionValue;
    std::uint8_t Gap2134[0x34];
    DynamicVectorClass<void*> ActionQuads;
    void* ActionData;
    std::uint8_t Gap2188[0x8];
    void* ActionTargets[2];
    std::uint8_t Gap21A0[0xb];
    std::uint16_t TargetFlags;
    std::uint8_t Gap21AD[0x17];
    std::uint32_t TargetCount;
    void* Targets[10];
    std::uint8_t Gap2218[0x4];
    std::uint64_t TargetValue;
    std::uint8_t Gap2224[0x4];
    DynamicVectorClass<void*> TargetBlips;
    std::uint16_t BlipFlags;
    std::uint8_t Gap2242[0x6];
    void* TargetIcons[4];
    std::uint8_t Gap2268[0x10];
    void* TargetOwner;
    std::uint8_t Gap2280[0x8];
    Command_Record_XA Records[10];
    std::uint16_t RecordFlags;
    std::uint8_t RecordsEnabled;
    std::uint8_t Gap269B[0x5];
    std::uint32_t RecordIndex;
    std::uint16_t RecordOptions;
    std::uint8_t Gap26A6[0x2];
    void* RecordOwner;
    std::uint16_t RecordState;
    std::uint8_t Gap26B2[0x6];
    game_stl::String RecordName;
    std::uint8_t RecordVisible;
    std::uint8_t Gap26D9[0xf];
    game_stl::WString RecordText;
    game_stl::String ModelName;
    game_stl::String ModelLabel;
    game_stl::String ModelDescription;
    DynamicVectorClass<void*> Models;
    DynamicVectorClass<void*> ExtraModels;
    std::uint8_t ModelFlag;
    std::uint8_t Gap2799[0x7];
    void* ModelOwner;
    DynamicVectorClass<void*> SelectedModels;
    void* ModelData;
    std::uint8_t Gap27C8[0xc0];
    void* ModelResource;
    std::uint8_t Gap2890[0x30];
    void* ModelStates[3];
    std::uint8_t Gap28D8[0x8];
    void* ModelTargets[4];
    std::uint8_t Gap2900[0x10];
    void* ModelChoices[3];
    std::uint8_t Gap2928[0x8];
    void* ModelSelection;
    DynamicVectorClass<void*> ModelButtons;
    DynamicVectorClass<void*> ExtraModelButtons;
    std::uint64_t ModelMode;
    Command_Reference_XA References[4];
    std::uint32_t ReferenceCount;
    std::uint8_t Gap2A14[0x4];
    DynamicVectorClass<void*> ReferenceButtons;
    std::uint8_t Gap2A30[0x1];
    std::uint16_t ReferenceFlags;
    std::uint8_t ReferenceFlag;
    std::uint8_t Gap2A34[0x4];
    void* ReferenceOwner;
    game_stl::List ReferenceMap;
    DynamicVectorClass<void*> ReferenceQuads[5];
    void* ReferenceData[2];
    std::uint8_t Gap2AD8[0xd];
    std::uint16_t ChoiceFlags;
    std::uint8_t Gap2AE7[0x1];
    void* ChoiceOwner;
    std::uint8_t ChoiceFlag;
    std::uint8_t Gap2AF1[0x3];
    std::uint32_t ChoiceId;
    game_stl::List Choices;
    std::uint8_t Gap2B08[0x18];
    void* CorruptionOwner;
    DynamicVectorClass<void*> CorruptionChoices;
    std::uint8_t Gap2B40[0x10];
    void* CorruptionData;
    std::uint8_t CorruptionFlag;
    std::uint8_t Gap2B59[0x7];
    void* CorruptionPointers[2];
    std::uint8_t CorruptionEnabled;
};
#pragma pack(pop)
static_assert(offsetof(Command_Constructor_XA,Buttons)==0x8);
static_assert(offsetof(Command_Constructor_XA,Focus)==0x40);
static_assert(offsetof(Command_Constructor_XA,Visible)==0x48);
static_assert(offsetof(Command_Constructor_XA,Name)==0x50);
static_assert(offsetof(Command_Constructor_XA,Label)==0x88);
static_assert(offsetof(Command_Constructor_XA,TextEntries)==0x100);
static_assert(offsetof(Command_Constructor_XA,LastText)==0x4c0);
static_assert(offsetof(Command_Constructor_XA,TutorialTexts)==0x528);
static_assert(offsetof(Command_Constructor_XA,Blips)==0x540);
static_assert(offsetof(Command_Constructor_XA,ActionButtons)==0x560);
static_assert(offsetof(Command_Constructor_XA,PlanetButtons)==0x5d8);
static_assert(offsetof(Command_Constructor_XA,SettingsName)==0x610);
static_assert(offsetof(Command_Constructor_XA,Settings)==0x630);
static_assert(offsetof(Command_Constructor_XA,ButtonMap)==0x640);
static_assert(offsetof(Command_Constructor_XA,ButtonList)==0x650);
static_assert(offsetof(Command_Constructor_XA,TextMap)==0x660);
static_assert(offsetof(Command_Constructor_XA,DisplayMap)==0x670);
static_assert(offsetof(Command_Constructor_XA,Rows)==0x680);
static_assert(offsetof(Command_Constructor_XA,Texture)==0xdd0);
static_assert(offsetof(Command_Constructor_XA,PlanetDisplays)==0xdd8);
static_assert(offsetof(Command_Constructor_XA,DisplayEnabled)==0xfa0);
static_assert(offsetof(Command_Constructor_XA,DisplayState)==0xfa8);
static_assert(offsetof(Command_Constructor_XA,DisplayCount)==0xfb0);
static_assert(offsetof(Command_Constructor_XA,DisplayPointers)==0xfb8);
static_assert(offsetof(Command_Constructor_XA,Width)==0x1010);
static_assert(offsetof(Command_Constructor_XA,Height)==0x1014);
static_assert(offsetof(Command_Constructor_XA,Aspect)==0x1018);
static_assert(offsetof(Command_Constructor_XA,Icons)==0x1040);
static_assert(offsetof(Command_Constructor_XA,IconsEnabled)==0x10c0);
static_assert(offsetof(Command_Constructor_XA,IconCount)==0x10c8);
static_assert(offsetof(Command_Constructor_XA,Types)==0x1110);
static_assert(offsetof(Command_Constructor_XA,Components)==0x1130);
static_assert(offsetof(Command_Constructor_XA,ExtraComponents)==0x1148);
static_assert(offsetof(Command_Constructor_XA,TutorialPointers)==0x1168);
static_assert(offsetof(Command_Constructor_XA,TutorialOwner)==0x1180);
static_assert(offsetof(Command_Constructor_XA,ObjectGroups)==0x1188);
static_assert(offsetof(Command_Constructor_XA,ExtraObjectGroups)==0x18c0);
static_assert(offsetof(Command_Constructor_XA,ObjectMap)==0x1ff8);
static_assert(offsetof(Command_Constructor_XA,SelectionMap)==0x2008);
static_assert(offsetof(Command_Constructor_XA,AbilityMap)==0x2018);
static_assert(offsetof(Command_Constructor_XA,CurrentObject)==0x2028);
static_assert(offsetof(Command_Constructor_XA,ObjectFlag)==0x2041);
static_assert(offsetof(Command_Constructor_XA,SelectionOwner)==0x2050);
static_assert(offsetof(Command_Constructor_XA,SelectionEnabled)==0x2058);
static_assert(offsetof(Command_Constructor_XA,SelectionStates)==0x2070);
static_assert(offsetof(Command_Constructor_XA,SelectionMask)==0x2098);
static_assert(offsetof(Command_Constructor_XA,SelectionFlag)==0x20ac);
static_assert(offsetof(Command_Constructor_XA,ActionFlag)==0x20b0);
static_assert(offsetof(Command_Constructor_XA,ActionFlags)==0x20b2);
static_assert(offsetof(Command_Constructor_XA,ActionOwner)==0x20c0);
static_assert(offsetof(Command_Constructor_XA,ActionPointers)==0x20d0);
static_assert(offsetof(Command_Constructor_XA,ActionTexts)==0x20f0);
static_assert(offsetof(Command_Constructor_XA,ActionState)==0x2108);
static_assert(offsetof(Command_Constructor_XA,ActionsEnabled)==0x2118);
static_assert(offsetof(Command_Constructor_XA,ActionIndex)==0x211c);
static_assert(offsetof(Command_Constructor_XA,ActionValue)==0x212c);
static_assert(offsetof(Command_Constructor_XA,ActionQuads)==0x2168);
static_assert(offsetof(Command_Constructor_XA,ActionData)==0x2180);
static_assert(offsetof(Command_Constructor_XA,ActionTargets)==0x2190);
static_assert(offsetof(Command_Constructor_XA,TargetFlags)==0x21ab);
static_assert(offsetof(Command_Constructor_XA,TargetCount)==0x21c4);
static_assert(offsetof(Command_Constructor_XA,Targets)==0x21c8);
static_assert(offsetof(Command_Constructor_XA,TargetValue)==0x221c);
static_assert(offsetof(Command_Constructor_XA,TargetBlips)==0x2228);
static_assert(offsetof(Command_Constructor_XA,BlipFlags)==0x2240);
static_assert(offsetof(Command_Constructor_XA,TargetIcons)==0x2248);
static_assert(offsetof(Command_Constructor_XA,TargetOwner)==0x2278);
static_assert(offsetof(Command_Constructor_XA,Records)==0x2288);
static_assert(offsetof(Command_Constructor_XA,RecordFlags)==0x2698);
static_assert(offsetof(Command_Constructor_XA,RecordsEnabled)==0x269a);
static_assert(offsetof(Command_Constructor_XA,RecordIndex)==0x26a0);
static_assert(offsetof(Command_Constructor_XA,RecordOptions)==0x26a4);
static_assert(offsetof(Command_Constructor_XA,RecordOwner)==0x26a8);
static_assert(offsetof(Command_Constructor_XA,RecordState)==0x26b0);
static_assert(offsetof(Command_Constructor_XA,RecordName)==0x26b8);
static_assert(offsetof(Command_Constructor_XA,RecordVisible)==0x26d8);
static_assert(offsetof(Command_Constructor_XA,RecordText)==0x26e8);
static_assert(offsetof(Command_Constructor_XA,ModelName)==0x2708);
static_assert(offsetof(Command_Constructor_XA,ModelLabel)==0x2728);
static_assert(offsetof(Command_Constructor_XA,ModelDescription)==0x2748);
static_assert(offsetof(Command_Constructor_XA,Models)==0x2768);
static_assert(offsetof(Command_Constructor_XA,ExtraModels)==0x2780);
static_assert(offsetof(Command_Constructor_XA,ModelFlag)==0x2798);
static_assert(offsetof(Command_Constructor_XA,ModelOwner)==0x27a0);
static_assert(offsetof(Command_Constructor_XA,SelectedModels)==0x27a8);
static_assert(offsetof(Command_Constructor_XA,ModelData)==0x27c0);
static_assert(offsetof(Command_Constructor_XA,ModelResource)==0x2888);
static_assert(offsetof(Command_Constructor_XA,ModelStates)==0x28c0);
static_assert(offsetof(Command_Constructor_XA,ModelTargets)==0x28e0);
static_assert(offsetof(Command_Constructor_XA,ModelChoices)==0x2910);
static_assert(offsetof(Command_Constructor_XA,ModelSelection)==0x2930);
static_assert(offsetof(Command_Constructor_XA,ModelButtons)==0x2938);
static_assert(offsetof(Command_Constructor_XA,ExtraModelButtons)==0x2950);
static_assert(offsetof(Command_Constructor_XA,ModelMode)==0x2968);
static_assert(offsetof(Command_Constructor_XA,References)==0x2970);
static_assert(offsetof(Command_Constructor_XA,ReferenceCount)==0x2a10);
static_assert(offsetof(Command_Constructor_XA,ReferenceButtons)==0x2a18);
static_assert(offsetof(Command_Constructor_XA,ReferenceFlags)==0x2a31);
static_assert(offsetof(Command_Constructor_XA,ReferenceFlag)==0x2a33);
static_assert(offsetof(Command_Constructor_XA,ReferenceOwner)==0x2a38);
static_assert(offsetof(Command_Constructor_XA,ReferenceMap)==0x2a40);
static_assert(offsetof(Command_Constructor_XA,ReferenceQuads)==0x2a50);
static_assert(offsetof(Command_Constructor_XA,ReferenceData)==0x2ac8);
static_assert(offsetof(Command_Constructor_XA,ChoiceFlags)==0x2ae5);
static_assert(offsetof(Command_Constructor_XA,ChoiceOwner)==0x2ae8);
static_assert(offsetof(Command_Constructor_XA,ChoiceFlag)==0x2af0);
static_assert(offsetof(Command_Constructor_XA,ChoiceId)==0x2af4);
static_assert(offsetof(Command_Constructor_XA,Choices)==0x2af8);
static_assert(offsetof(Command_Constructor_XA,CorruptionOwner)==0x2b20);
static_assert(offsetof(Command_Constructor_XA,CorruptionChoices)==0x2b28);
static_assert(offsetof(Command_Constructor_XA,CorruptionData)==0x2b50);
static_assert(offsetof(Command_Constructor_XA,CorruptionFlag)==0x2b58);
static_assert(offsetof(Command_Constructor_XA,CorruptionPointers)==0x2b60);
static_assert(offsetof(Command_Constructor_XA,CorruptionEnabled)==0x2b70);

void Empty_Command_Vector_XA(DynamicVectorClass<void*>* vector,engine::ui::CommandVector kind) {
    engine::ui::Install_Command_Vector(vector,kind);
    vector->Vector=nullptr; vector->ActiveCount=0; vector->VectorMax=0; vector->IsAllocated=0;
}
void Empty_Command_String_XA(game_stl::String* string) {
    string->Pointer=nullptr; string->Size=0; string->Capacity=15;
}
void Initialize_Command_Tree_XA(game_stl::List* tree,std::uint64_t bytes,bool allocator=false) {
    tree->Head=nullptr; tree->Size=0;
    auto* node=static_cast<Command_Tree_Node_XA*>(allocator ? leaf::Allocate_Record30_Storage_KQ_Entry(reinterpret_cast<std::uintptr_t>(tree),1):game_stl::Game_New(bytes));
    node->Left=node; node->Parent=node; node->Right=node; node->Flags=0x101;
    tree->Head=reinterpret_cast<game_stl::ListNode*>(node);
}
void Construct_Command_Buttons_XA(void* vector) { Empty_Command_Vector_XA(static_cast<DynamicVectorClass<void*>*>(vector),engine::ui::CommandVector::Buttons); }
void Construct_Command_Quads_XA(void* vector) { Empty_Command_Vector_XA(static_cast<DynamicVectorClass<void*>*>(vector),engine::ui::CommandVector::Components); }
}
namespace leaf {
void* Construct_Command_Bar_XA(void* self) {
    auto* bar=static_cast<Command_Constructor_XA*>(self);
    Empty_Command_Vector_XA(&bar->Buttons,engine::ui::CommandVector::Buttons);
    Empty_Command_String_XA(&bar->Name);
    // Label's first qword is cleared after Focus in the original.
    bar->Label.Pointer=nullptr; bar->Focus=nullptr; bar->Label.Size=0; bar->Label.Capacity=15;
    for (auto& entry:bar->TextEntries) Empty_Command_String_XA(&entry.Text);
    Empty_Command_String_XA(&bar->LastText);
    Empty_Command_Vector_XA(&bar->TutorialTexts,engine::ui::CommandVector::Named);
    Empty_Command_Vector_XA(&bar->Blips,engine::ui::CommandVector::Blips);
    Empty_Command_Vector_XA(&bar->ActionButtons,engine::ui::CommandVector::Buttons);
    Empty_Command_Vector_XA(&bar->PlanetButtons,engine::ui::CommandVector::Buttons);
    Empty_Command_String_XA(&bar->SettingsName);
    Initialize_Command_Tree_XA(&bar->Settings,0x30);
    Initialize_Command_Tree_XA(&bar->ButtonMap,0x30);
    bar->ButtonList.Head=nullptr; bar->ButtonList.Size=0;
    auto* list=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x18));
    list->Next=list; list->Prev=list; bar->ButtonList.Head=list;
    Initialize_Command_Tree_XA(&bar->TextMap,0x30);
    Initialize_Command_Tree_XA(&bar->DisplayMap,0x50);
    for (auto& row:bar->Rows) for (std::size_t i=0;i<6;++i) Empty_Command_Vector_XA(&row.Components[i],i==4 ? engine::ui::CommandVector::Text:engine::ui::CommandVector::Quads);
    bar->Texture=nullptr;
    Empty_Command_Vector_XA(&bar->PlanetDisplays,engine::ui::CommandVector::Planets);
    bar->DisplayEnabled=0; bar->DisplayState=0; bar->DisplayCount=0;
    for (auto& pointer:bar->DisplayPointers) pointer=nullptr;
    bar->Width=800; bar->Height=600; bar->Aspect=std::bit_cast<float>(std::uint32_t{0x3faaaaa8});
    for (auto& pointer:bar->Icons) pointer=nullptr;
    Empty_Command_Vector_XA(&bar->Types,engine::ui::CommandVector::Types);
    bar->IconsEnabled=0; bar->IconCount=0;
    Empty_Command_Vector_XA(&bar->Components,engine::ui::CommandVector::Components);
    Empty_Command_Vector_XA(&bar->ExtraComponents,engine::ui::CommandVector::Components);
    Empty_Command_Vector_XA(&bar->TutorialPointers,engine::ui::CommandVector::Tutorials);
    bar->TutorialOwner=nullptr;
    for (auto& vector:bar->ObjectGroups) Empty_Command_Vector_XA(&vector,engine::ui::CommandVector::Objects);
    for (auto& vector:bar->ExtraObjectGroups) Empty_Command_Vector_XA(&vector,engine::ui::CommandVector::Objects);
    Initialize_Command_Tree_XA(&bar->ObjectMap,0x30,true);
    Initialize_Command_Tree_XA(&bar->SelectionMap,0x30,true);
    Initialize_Command_Tree_XA(&bar->AbilityMap,0x30,true);
    bar->CurrentObject=nullptr; bar->ObjectFlag=0; bar->ActionFlag=0; bar->ActionFlags=0;
    bar->ActionOwner=nullptr;
    for (auto& pointer:bar->ActionPointers) pointer=nullptr;
    Construct_Command_Buttons_XA(&bar->ActionTexts);
    for (auto& pointer:bar->ActionState) pointer=nullptr;
    bar->ActionsEnabled=1; bar->ActionIndex=0; bar->ActionValue=0;
    Construct_Command_Quads_XA(&bar->ActionQuads);
    bar->ActionData=nullptr;
    for (auto& pointer:bar->ActionTargets) pointer=nullptr;
    bar->TargetFlags=0; bar->TargetCount=0; bar->TargetValue=0;
    Construct_Blip_Array_OE(&bar->TargetBlips,0,0);
    bar->BlipFlags=0x100;
    for (auto& pointer:bar->TargetIcons) pointer=nullptr;
    bar->TargetOwner=nullptr;
    for (auto& record:bar->Records) record.Object=nullptr;
    bar->RecordFlags=0; bar->RecordsEnabled=1; bar->RecordIndex=0; bar->RecordOptions=0x101; bar->RecordOwner=nullptr; bar->RecordState=0;
    Empty_Command_String_XA(&bar->RecordName); bar->RecordVisible=0;
    bar->RecordText.Pointer=nullptr; bar->RecordText.Size=0; bar->RecordText.Capacity=7;
    Empty_Command_String_XA(&bar->ModelName); Empty_Command_String_XA(&bar->ModelLabel); Empty_Command_String_XA(&bar->ModelDescription);
    Construct_Model_Vector_OJ(&bar->Models,0,0); Construct_Model_Vector_OJ(&bar->ExtraModels,0,0);
    bar->ModelFlag=0; bar->ModelOwner=nullptr;
    Construct_Model_Vector_OJ(&bar->SelectedModels,0,0);
    bar->ModelData=nullptr; bar->ModelResource=nullptr;
    for (auto& pointer:bar->ModelStates) pointer=nullptr;
    for (auto& pointer:bar->ModelTargets) pointer=nullptr;
    for (auto& pointer:bar->ModelChoices) pointer=nullptr;
    bar->ModelSelection=nullptr;
    Construct_Command_Buttons_XA(&bar->ModelButtons); Construct_Command_Buttons_XA(&bar->ExtraModelButtons);
    bar->ModelMode=1;
    for (auto& reference:bar->References) {
        reference.Node=nullptr;
        for (auto& pointer:reference.Fields) pointer=nullptr;
        auto* node=static_cast<Command_Reference_Node_XA*>(game_stl::Game_New(0x10));
        node->Next=nullptr; reference.Node=node; node->Owner=&reference;
    }
    bar->ReferenceCount=0;
    Construct_Command_Buttons_XA(&bar->ReferenceButtons);
    bar->ReferenceFlags=0; bar->ReferenceFlag=0; bar->ReferenceOwner=nullptr;
    Initialize_Command_Tree_XA(&bar->ReferenceMap,0x38);
    for (auto& vector:bar->ReferenceQuads) Construct_Command_Quads_XA(&vector);
    for (auto& pointer:bar->ReferenceData) pointer=nullptr;
    bar->ChoiceFlags=0; bar->ChoiceOwner=nullptr; bar->ChoiceFlag=0; bar->ChoiceId=0x3fffff;
    bar->Choices.Head=nullptr; bar->Choices.Size=0;
    list=static_cast<game_stl::ListNode*>(Allocate_Count_Records_80_IY(&bar->Choices,1));
    list->Next=list; list->Prev=list; bar->Choices.Head=list;
    Empty_Command_Vector_XA(&bar->CorruptionChoices,engine::ui::CommandVector::Corruption);
    bar->CorruptionOwner=nullptr; bar->CorruptionData=nullptr; bar->CorruptionFlag=0;
    for (auto& pointer:bar->CorruptionPointers) pointer=nullptr;
    bar->CorruptionEnabled=0;
    for (auto& pointer:bar->TargetIcons) if (pointer) {
        // Signature from call site 0x1402da3ac: rcx smart member, slot 1, no other defined arguments.
        Slot_XA<void(*)(void*)>(pointer,1)(pointer); pointer=nullptr;
    }
    for (auto& pointer:bar->Targets) pointer=nullptr;
    for (auto& pointer:bar->Icons) if (pointer) {
        // Signature from call site 0x1402da40d: rcx smart member, slot 1, no other defined arguments.
        Slot_XA<void(*)(void*)>(pointer,1)(pointer); pointer=nullptr;
    }
    bar->SelectionFlag=0;
    bar->SelectionStates[0]=0; bar->SelectionStates[2]=0; bar->SelectionStates[1]=0; bar->SelectionStates[3]=0; bar->SelectionMask=0;
    auto* allocation=game_stl::Game_New(0x90);
    auto* texture=allocation ? Construct_TextureRectClass(allocation):nullptr;
    if (bar->Texture!=texture) {
        struct Texture_Interface_XA { std::uint8_t Pad[0x40]; void* Reference; };
        static_assert(offsetof(Texture_Interface_XA,Reference)==0x40);
        if (bar->Texture) {
            auto* reference=&static_cast<Texture_Interface_XA*>(bar->Texture)->Reference;
            // Signature from call site 0x1402da47f: rcx interior +0x40 interface, slot 1.
            Slot_XA<void(*)(void*)>(reference,1)(reference);
        }
        bar->Texture=texture;
        if (texture) {
            auto* reference=&static_cast<Texture_Interface_XA*>(texture)->Reference;
            // Signature from call site 0x1402da496: rcx interior +0x40 interface, slot 0.
            Slot_XA<void(*)(void*)>(reference,0)(reference);
        }
    }
    bar->SelectionEnabled=0; bar->SelectionOwner=nullptr; bar->Visible=0;
    Reset_Command_Bar_WR(self);
    return self;
}
REIMPL_REPLACE(0x1402d9890,leaf::Construct_Command_Bar_XA);
}

namespace {
// Formation placement's unordered ID -> local position map (0x14041f8c9).
struct Formation_Position_Node_XA { void* Next; Formation_Position_Node_XA* Prev; std::int32_t Id; float Position[3]; };
static_assert(offsetof(Formation_Position_Node_XA,Prev)==8);
static_assert(offsetof(Formation_Position_Node_XA,Id)==0x10);
static_assert(offsetof(Formation_Position_Node_XA,Position)==0x14);
struct Formation_Bucket_XA { Formation_Position_Node_XA* First; Formation_Position_Node_XA* Last; };
static_assert(sizeof(Formation_Bucket_XA)==0x10);
struct Formation_Placement_XA {
    game_stl::Vector<GameObjectClass*> Objects;
    std::uint8_t Pad[0x108-0x18];
    Formation_Position_Node_XA* Head;
    std::uint64_t Size;
    game_stl::Vector<Formation_Bucket_XA> Buckets;
    std::uint64_t Mask;
    std::uint8_t Gap[0x218-0x138];
    std::int32_t Mode;
    std::uint8_t Gap2[0x238-0x21c];
    float Angle;
};
static_assert(offsetof(Formation_Placement_XA,Objects)==0);
static_assert(offsetof(Formation_Placement_XA,Head)==0x108);
static_assert(offsetof(Formation_Placement_XA,Size)==0x110);
static_assert(offsetof(Formation_Placement_XA,Buckets)==0x118);
static_assert(offsetof(Formation_Placement_XA,Mask)==0x130);
static_assert(offsetof(Formation_Placement_XA,Mode)==0x218);
static_assert(offsetof(Formation_Placement_XA,Angle)==0x238);
struct Formation_Point_XA { float X,Y,Z; };
static_assert(sizeof(Formation_Point_XA)==0xc);
struct Formation_Queue_XA { std::uint8_t Pad[0xf8]; game_stl::Vector<Formation_Point_XA> Points; };
static_assert(offsetof(Formation_Queue_XA,Points)==0xf8);
struct Formation_Type_Height_XA { std::uint8_t Pad[0xdfc]; float Height; };
static_assert(offsetof(Formation_Type_Height_XA,Height)==0xdfc);
bool Formation_Individual_XA(void* object,void* interface) {
    if (static_cast<Object_Kind_XA*>(object)->TeamKind==0xff) return true;
    // Signature from call sites 0x14041f115/275/531: rcx interface,
    // rdx is vtable scratch, slot 70, AL tested.
    return Slot_XA<bool(*)(void*)>(interface,70)(interface);
}
void* Formation_Interface_XA(void* object,std::uint32_t kind) {
    // Signature from call sites 0x14041f0d6/103/12a/25f/28e/51f/546:
    // rcx receiver and edx interface kind, slot 2, full RAX result.
    return Slot_XA<void*(*)(void*,std::uint32_t)>(object,2)(object,kind);
}
float Formation_Radius_XA(void* object) { return collision::Collision_Object_Height(object); }
void Pop_Formation_Front_XA(game_stl::Vector<GameObjectClass*>* vector) {
    std::memmove(vector->First,vector->First+1,static_cast<std::size_t>(vector->Last-vector->First-1)*8);
    --vector->Last;
}
void Push_Formation_Front_XA(game_stl::Vector<GameObjectClass*>* vector,GameObjectClass* object) {
    if (vector->Last==vector->End) leaf::Insert_Qword_Vector_TB(vector,vector->First,reinterpret_cast<const std::uint64_t*>(&object));
    else if (vector->First==vector->Last) *vector->Last++=object;
    else {
        auto* old_end=vector->Last;
        *old_end=old_end[-1]; ++vector->Last;
        std::memmove(vector->First+1,vector->First,static_cast<std::size_t>(old_end-vector->First-1)*8);
        *vector->First=object;
    }
}
}
namespace leaf {
std::uint32_t Place_Formation_Rows_XA(void* self,const float* frame,std::uint8_t queued,std::uint32_t order_count) {
    auto* formation=static_cast<Formation_Placement_XA*>(self);
    if (!queued) {
        foundation::Formation_Speed_Tolerance()=0.0f;
        Sort_Pointers_By_Callback_VP(reinterpret_cast<void**>(formation->Objects.First),reinterpret_cast<void**>(formation->Objects.Last),static_cast<std::int64_t>(formation->Objects.size()),+[](const void* a,const void* b){return leaf::Hero_Speed_Less_WT(const_cast<void*>(a),const_cast<void*>(b));});
        auto groups=static_cast<std::uint32_t>(Count_Increasing_Hero_Speeds_WW(self));
        for (std::uint32_t i=0;i<foundation::Formation_Speed_Group_Passes();++i) {
            if (groups<4) break;
            foundation::Formation_Speed_Tolerance()+=15.0f; // .rdata 0x140816894.
            groups=static_cast<std::uint32_t>(Count_Increasing_Hero_Speeds_WW(self));
        }
    }
    game_stl::Vector<GameObjectClass*> working{};
    if (formation->Objects.First!=formation->Objects.Last) {
        const auto count=formation->Objects.size();
        if (count>0x1fffffffffffffff) Throw_Bad_Array_New_Length_Entry();
        working.First=static_cast<GameObjectClass**>(game_stl::Allocate_Bytes(count*8));
        working.End=working.First+count;
        std::memmove(working.First,formation->Objects.First,count*8);
        working.Last=working.End;
    }
    const float angle=formation->Angle;
    const auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000;
    const float cosine=exponent>0x1d000000 ? foundation::Cosine(angle):1.0f;
    const float sine=exponent>0x1d000000 ? foundation::Sine(angle):angle;
    const float direction_x=frame[0]*cosine-frame[1]*sine;
    const float direction_y=frame[0]*sine+frame[1]*cosine;
    float row_position=0.0f,first_extent=0.0f,total_extent=0.0f;
    bool first_row=true;
    std::uint32_t previous_count=0;
    std::uint32_t result=1;
    while (working.size()) {
        auto* first=*working.First;
        const auto count=working.size();
        if (static_cast<std::uint64_t>(previous_count)==count) { result=0; break; }
        const auto saved_count=static_cast<std::uint32_t>(count);
        game_stl::Vector<GameObjectClass*> row{};
        Insert_Qword_Vector_TB(&row,nullptr,reinterpret_cast<const std::uint64_t*>(working.First));
        Pop_Formation_Front_XA(&working);
        while (working.size() && Compare_Hero_Speed_WO(*working.First,first)==0) {
            if (row.Last==row.End) Insert_Qword_Vector_TB(&row,row.Last,reinterpret_cast<const std::uint64_t*>(working.First));
            else *row.Last++=*working.First;
            Pop_Formation_Front_XA(&working);
        }
        if (!row.size()) {
            if (row.First) game_stl::Free_Storage(&row);
            result=0; break;
        }
        foundation::Formation_Sort_Direction()[0]=direction_x;
        foundation::Formation_Sort_Direction()[1]=direction_y;
        Sort_Pointers_By_Callback_VP(reinterpret_cast<void**>(row.First),reinterpret_cast<void**>(row.Last),static_cast<std::int64_t>(row.size()),queued ? foundation::Compare_Formation_Queued_Positions : +[](const void* a,const void* b){return leaf::Compare_Projected_Team_Positions_MO(const_cast<void*>(a),const_cast<void*>(b));});
        const float width_limit=frame[7]*2.0f;
        float used_width=0.0f;
        void* team=nullptr;
        if ((*row.First)->Unknown2B0) team=Formation_Interface_XA((*row.First)->Unknown2B0,22);
        for (auto* current=row.First;current!=row.Last;) {
            auto* object=*current;
            float width=0.0f;
            auto* interface=Formation_Interface_XA(object,1);
            if (Formation_Individual_XA(object,interface)) {
                if (object && object->Type) {
                    const float radius=Formation_Radius_XA(object);
                    width=Type_Spacing_XA(object->Type)+(radius*2.0f)/20.0f;
                }
            } else width=(Path_Bounding_Radius_KY(Formation_Interface_XA(object,22))*2.0f)/20.0f;
            // COMISS/JBE accepts unordered widths as well.
            bool accepted=!(width+used_width>width_limit) || current==row.First;
            if (accepted) {
                if (team) accepted=Owner_List_Contains_Pointer(team,object);
                else accepted=!object->Unknown2B0 || reinterpret_cast<Object_Kind_XA*>(object->Unknown2B0)->TeamKind==0xff;
            }
            if (accepted) { ++current; used_width+=width; }
            else {
                Push_Formation_Front_XA(&working,object);
                std::memmove(current,current+1,static_cast<std::size_t>(row.Last-current-1)*8);
                --row.Last;
            }
        }
        foundation::Formation_Sort_Direction()[1]=-direction_x;
        foundation::Formation_Sort_Direction()[0]=direction_y;
        Sort_Pointers_By_Callback_VP(reinterpret_cast<void**>(row.First),reinterpret_cast<void**>(row.Last),static_cast<std::int64_t>(row.size()),queued ? foundation::Compare_Formation_Queued_Positions : foundation::Compare_Formation_Weighted_Positions);
        const auto row_count=row.size();
        float depth=0.0f,total_width=0.0f;
        for (std::uint32_t i=0;static_cast<std::uint64_t>(i)<row_count;++i) {
            auto* object=row.First[i];
            auto* interface=Formation_Interface_XA(object,1);
            float object_depth,object_width;
            if (Formation_Individual_XA(object,interface)) {
                float extent_x,extent_y;
                collision::Collision_Object_Dimensions(object,&extent_x,&extent_y);
                const float spacing=Type_Spacing_XA(object->Type);
                object_depth=(extent_x*2.0f)/20.0f+spacing;
                object_width=(extent_y*2.0f)/20.0f+spacing;
            } else {
                object_depth=(Path_Bounding_Radius_KY(Formation_Interface_XA(object,22))*2.0f)/20.0f;
                object_width=object_depth;
            }
            // MAXSS returns its second operand for equality and unordered.
            depth=object_depth>depth ? object_depth:depth;
            total_width+=object_width;
        }
        if (0.0f>row_position) row_position-=depth*0.5f;
        if (first_row) first_extent=depth*0.5f*20.0f;
        if (!working.size()) total_extent=first_extent-(row_position-depth*0.5f)*20.0f;
        float inverse[4]{};
        Invert_Matrix2_LQ(frame,inverse);
        const float base_x=(-frame[7]*inverse[1]+(row_position+frame[6])*inverse[0])+frame[4];
        const float base_y=(-frame[7]*inverse[3]+(row_position+frame[6])*inverse[2])+frame[5];
        const float gap=(frame[7]*2.0f-total_width)/static_cast<float>(row_count+1);
        float lateral=gap;
        Formation_Point_XA local{row_position*20.0f,0.0f,0.0f};
        for (std::uint32_t i=0;static_cast<std::uint64_t>(i)<row_count;++i) {
            auto* object=row.First[i];
            auto* interface=Formation_Interface_XA(object,1);
            float half_width=0.0f;
            if (Formation_Individual_XA(object,interface)) {
                if (object->Type) {
                    const float radius=Formation_Radius_XA(object);
                    half_width=Type_Spacing_XA(object->Type)+(radius*2.0f)/20.0f;
                }
                half_width*=0.5f;
            } else half_width=Path_Bounding_Radius_KY(Formation_Interface_XA(object,22))/20.0f;
            lateral+=half_width;
            auto* locomotor=reinterpret_cast<Formation_Queue_XA*>(object->LocomotorData);
            local.Y=(lateral-frame[7])*20.0f;
            if (queued && order_count>1) {
                auto* points=&locomotor->Points;
                if (points->Last==points->End) Insert_Triple_Vector_TB(points,points->Last,&local);
                else *points->Last++=local;
            } else if (formation->Mode==1) {
                const float position[3]={
                    (base_x+(inverse[1]*lateral+inverse[0]*0.0f))* engine::modes::Terrain_Grid().Cell_Width-engine::modes::Terrain_Grid().Offset_X,
                    (base_y+(inverse[3]*lateral+inverse[2]*0.0f))* engine::modes::Terrain_Grid().Cell_Height-engine::modes::Terrain_Grid().Offset_Y,0.0f};
                Set_Formation_Secondary_Position_QK(self,object,position);
                Set_Formation_Primary_Position_QK(self,object,&local.X);
            } else {
                const float x=base_x+(inverse[1]*lateral+inverse[0]*0.0f);
                const float y=base_y+(inverse[3]*lateral+inverse[2]*0.0f);
                auto* type=static_cast<Formation_Type_Height_XA*>(GameObject_Get_Effective_Type_OV(object));
                const float position[3]={x,y,type->Height};
                Set_Formation_Secondary_Position_QK(self,object,position);
                Set_Formation_Primary_Position_QK(self,object,&local.X);
            }
            lateral+=half_width+gap;
        }
        first_row=false;
        row_position-=depth*0.5f;
        game_stl::Free_Storage(&row);
        previous_count=saved_count;
    }
    if (result) {
        const float shift=total_extent*0.5f-first_extent;
        if (static_cast<std::int32_t>(formation->Objects.size())!=0) {
            std::uint32_t i=0;
            do {
                auto* object=static_cast<std::uint64_t>(i)<formation->Objects.size() ? formation->Objects.First[i]:nullptr;
                if (object) {
                    if (queued && order_count>1) static_cast<LocomotorDataPackClass*>(object->LocomotorData)->Add_Last_Record_Offset(shift);
                    else {
                        const auto id=static_cast<std::uint32_t>(object->Unknown50);
                        const auto key=(id^0xdeadbeef)&0x7fffffff;
                        const auto hash=static_cast<std::int32_t>((key%0x1f31d)*0x41a7-(key/0x1f31d)*0xb14);
                        const auto positive=hash<0 ? static_cast<std::uint32_t>(hash)+0x7fffffff:static_cast<std::uint32_t>(hash);
                        const auto& bucket=formation->Buckets.First[static_cast<std::uint64_t>(positive)&formation->Mask];
                        auto* node=bucket.Last;
                        if (node!=formation->Head) {
                            bool found=true;
                            while (node->Id>static_cast<std::int32_t>(id)) {
                                if (node==bucket.First) { found=false; break; }
                                node=node->Prev;
                            }
                            if (found && node->Id>=static_cast<std::int32_t>(id)) {
                                if (!node) node=formation->Head;
                                if (node!=formation->Head) {
                                    const float position[3]={node->Position[0]+shift,node->Position[1],node->Position[2]};
                                    Set_Formation_Primary_Position_QK(self,object,position);
                                }
                            }
                        }
                    }
                }
                ++i;
            } while (i<static_cast<std::uint32_t>(formation->Objects.size()));
        }
    }
    if (working.First) game_stl::Free_Storage(&working);
    return result;
}
REIMPL_REPLACE(0x14041ece0,leaf::Place_Formation_Rows_XA);
}

// 0x14001fa90: the folded empty routine (`ret 0`), used as _guard_check_icall
// and as many empty virtual methods; it reads no register.
namespace leaf {
void Empty_Routine_XA() {}
}
REIMPL_REPLACE(0x14001fa90,leaf::Empty_Routine_XA);
extern "C" void* Owned_Component_Method_14001fa90() noexcept { return reinterpret_cast<void*>(&leaf::Empty_Routine_XA); }
