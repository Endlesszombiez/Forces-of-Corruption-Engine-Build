#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ui/hero_models.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/diagnostic_overlays.hpp"
#include "game/text/font_manager.hpp"
#include "game/ui/component_lifetime.hpp"
#include "game/render/terrain_decal_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include <memory>
#include "game/application/startup_settings.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/render/atlas_index.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/application/build_version.hpp"
#include "game/io/content_root.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_handler.hpp"
// Leaf group vw. Original names unknown unless identified below.
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/core/debug.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_fy/leaf_api_fy.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using String = game_stl::String;
template<class F> F Slot_VW(void* p, unsigned slot) { return (*static_cast<F**>(p))[slot]; }
// Smart-pointer pair, evidenced by 0x14006a3f0.
struct Reference_Pair_VW { void* Table; void* Object; void* Auxiliary; };
static_assert(offsetof(Reference_Pair_VW,Object)==8);
static_assert(offsetof(Reference_Pair_VW,Auxiliary)==0x10);
struct Effect_VW { std::uint8_t Pad[0x17c]; std::uint8_t Active; };
static_assert(offsetof(Effect_VW,Active)==0x17c);
struct Owner_Index_VW { std::uint8_t Pad[0x58]; std::uint32_t Owner; };
static_assert(offsetof(Owner_Index_VW,Owner)==0x58);
struct Typed_Object_VW { std::uint8_t Pad[0x2a0]; void* Type; };
static_assert(offsetof(Typed_Object_VW,Type)==0x2a0);
struct Script_Vector_VW { std::uint8_t Pad[0x10]; void** First; void** Last; };
static_assert(offsetof(Script_Vector_VW,First)==0x10);
static_assert(offsetof(Script_Vector_VW,Last)==0x18);
// Binding list entries contain the key dword and value pointer at +0x10/+0x18.
struct Binding_Node_VW { Binding_Node_VW* Next; Binding_Node_VW* Prev; std::uint32_t Key; std::uint32_t Pad; void* Value; };
static_assert(offsetof(Binding_Node_VW,Key)==0x10);
static_assert(offsetof(Binding_Node_VW,Value)==0x18);
struct Binding_State_VW { std::uint8_t Pad0[0x10]; Binding_Node_VW* Head; std::uint64_t Count; std::uint8_t Pad20[0x28]; double Value; std::int32_t Tick; };
static_assert(offsetof(Binding_State_VW,Head)==0x10);
static_assert(offsetof(Binding_State_VW,Count)==0x18);
static_assert(offsetof(Binding_State_VW,Value)==0x48);
static_assert(offsetof(Binding_State_VW,Tick)==0x50);
void Print_String_VW(String* s) {
    leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),s);
}
void Print_Constant_VW(std::uintptr_t text, std::uint64_t length, bool heap) {
    String s;
    s.Size=length; s.Capacity=heap ? 31 : 15;
    if(heap) s.Pointer=static_cast<char*>(game_stl::Game_New(32));
    std::memcpy(const_cast<char*>(s.c_str()),reimpl::at<const char>(text),static_cast<std::size_t>(length));
    const_cast<char*>(s.c_str())[length]=0;
    Print_String_VW(&s); game_stl::Tidy(&s);
}
void Print_Number_VW(std::uintptr_t buffer, std::uintptr_t prefix, std::uint64_t length, double value) {
    leaf::Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(buffer),"%f",value);
    String s{}; s.Size=length; s.Capacity=15;
    std::memcpy(s.Buffer,reimpl::at<const char>(prefix),static_cast<std::size_t>(length));
    s.Buffer[length]=0;
    const auto n=static_cast<std::uint64_t>(std::strlen(reimpl::at<const char>(buffer)));
    String* result=&s;
    if(n>15-length) result=static_cast<String*>(leaf::Grow_String_Append_SW(&s,n,0,reimpl::at<char>(buffer),n));
    else { s.Size+=n; std::memmove(s.Buffer+length,reimpl::at<char>(buffer),static_cast<std::size_t>(n)); s.Buffer[length+n]=0; }
    String moved=*result; game_stl::Construct_Empty(result);
    Print_String_VW(&moved); game_stl::Tidy(&moved); game_stl::Tidy(&s);
}
template<class Print> void Print_Bindings_VW(void* self,void* input,std::uintptr_t buffer,Print print) {
    auto* state=static_cast<Binding_State_VW*>(input);
    Print_Constant_VW(0x1408b4100,20,true);
    Print_Constant_VW(0x1408b4118,20,true);
    if(state->Count==0) Print_Constant_VW(0x1408b4130,13,false);
    else for(auto* node=state->Head->Next;node!=state->Head;node=node->Next) if(node->Value) print(self,node->Key,node->Value);
    const auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(state->Tick));
    Print_Number_VW(buffer,0x1408b4140,5,static_cast<double>(static_cast<float>(elapsed)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())));
    Print_Number_VW(buffer,0x1408b4148,7,state->Value);
    Print_Constant_VW(0x1408b4100,20,true);
}
// Terrain decal FX record: three strings, scalar options and a vector at +0x88.
struct Decal_FX_VW {
    String Name, Blend, Technique;
    float Opacity, Width, Height; std::uint32_t Zero6c;
    float Lifetime; std::uint8_t Enabled; std::uint8_t Pad75[3];
    std::uint32_t Mode; std::uint8_t Flag; std::uint8_t Pad7d[3];
    std::uint32_t Zero80; std::uint8_t Pad84[4]; game_stl::Vector<void*> Records;
};
static_assert(offsetof(Decal_FX_VW,Name)==0);
static_assert(offsetof(Decal_FX_VW,Blend)==0x20);
static_assert(offsetof(Decal_FX_VW,Technique)==0x40);
static_assert(offsetof(Decal_FX_VW,Opacity)==0x60);
static_assert(offsetof(Decal_FX_VW,Width)==0x64);
static_assert(offsetof(Decal_FX_VW,Height)==0x68);
static_assert(offsetof(Decal_FX_VW,Zero6c)==0x6c);
static_assert(offsetof(Decal_FX_VW,Lifetime)==0x70);
static_assert(offsetof(Decal_FX_VW,Enabled)==0x74);
static_assert(offsetof(Decal_FX_VW,Mode)==0x78);
static_assert(offsetof(Decal_FX_VW,Flag)==0x7c);
static_assert(offsetof(Decal_FX_VW,Zero80)==0x80);
static_assert(offsetof(Decal_FX_VW,Records)==0x88);
}
namespace leaf {
void Clear_Effect_VW(void* self) {
    Clear_Owning_References_UR(self); Clear_Effect_Resources_US(self);
    static_cast<Effect_VW*>(self)->Active=0;
    // The sole direct caller 0x1404d97a0 ignores RAX; both recovered callees are void.
}
REIMPL_REPLACE(0x140598f20,leaf::Clear_Effect_VW);
bool Can_Use_Owner_Action_VW(void* self,void* owner,void* target) {
    if(!owner || !target) return false;
    if(!Relate_Related_Owner_Pair_Entry(target,static_cast<Owner_Index_VW*>(owner)->Owner,0))return false;
    if(!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),target))return false;
    return static_cast<Typed_Object_VW*>(target)->Type && Can_Perform_Object_Action_VN(owner,0x12,1,1);
}
REIMPL_REPLACE(0x140711590,leaf::Can_Use_Owner_Action_VW);
void Push_Script_Vector_VW(void* state,void* input) {
    auto* vector=static_cast<Script_Vector_VW*>(input);
    leaf::lua_newtable(static_cast<lua50::lua_State*>(state));
    for(std::int32_t i=0;i<static_cast<std::int32_t>(vector->Last-vector->First);++i) {
        leaf::lua_pushnumber(static_cast<lua50::lua_State*>(state),static_cast<double>(i+1));
        Push_Script_Value_WF(state,vector->First[i]);
        void* value=vector->First[i];
        // Signature from call site 0x140247380: only RCX defined; EAX selects cleanup.
        if(Slot_VW<std::uint32_t(*)(void*)>(value,5)(value)==2) Queue_Sole_Reference_UQ(vector->First+i,0,0,0);
        leaf::lua_settable(static_cast<lua50::lua_State*>(state),-3);
    }
}
REIMPL_REPLACE(0x140247310,leaf::Push_Script_Vector_VW);
void Print_Budget_Bindings_VW(void* self,void* input) { Print_Bindings_VW(self,input,0x140b39a00,Print_Lua_Value_D_VM); }
REIMPL_REPLACE(0x1406509f0,leaf::Print_Budget_Bindings_VW);
void Print_Goal_Bindings_VW(void* self,void* input) { Print_Bindings_VW(self,input,0x140b3a910,Print_Goal_Value_VO); }
REIMPL_REPLACE(0x1406d3790,leaf::Print_Goal_Bindings_VW);
void Print_Script_Bindings_VW(void* self,void* input) { Print_Bindings_VW(self,input,0x140b3b3a8,[](void* s,std::uint32_t k,void* v){reimpl::original<void(*)(std::uintptr_t,std::uint32_t,void*)>(0x140737010)(reinterpret_cast<std::uintptr_t>(s),k,v);}); }
REIMPL_REPLACE(0x140734870,leaf::Print_Script_Bindings_VW);
void* Construct_Decal_FX_VW(void* self,void* cursor) {
    auto* s=static_cast<Decal_FX_VW*>(self);
    s->Name.Pointer=nullptr;s->Name.Size=0;s->Name.Capacity=15;
    s->Blend.Pointer=nullptr;s->Blend.Size=6;s->Blend.Capacity=15;
    s->Technique.Pointer=nullptr;s->Technique.Size=0;s->Technique.Capacity=15;
    s->Width=0;s->Height=0;s->Records={nullptr,nullptr,nullptr};
    std::memmove(s->Blend.Buffer,"OPAQUE",6);s->Blend.Buffer[6]=0;
    s->Technique.Size=7;std::memmove(s->Technique.Buffer,"DEFAULT",7);s->Technique.Buffer[7]=0;
    s->Records.Last=s->Records.First;s->Opacity=1.0f;s->Width=100.0f;s->Height=100.0f;s->Zero6c=0;
    s->Lifetime=10.0f;s->Enabled=0;s->Flag=0;s->Zero80=0;s->Mode=1;
    try{if(cursor) Parse_Terrain_Decal_FX_VO(self,cursor);}catch(...){engine::graphics::Tidy_Decal_FX_Definition(self);throw;}
    return self;
}
REIMPL_REPLACE(0x1405f04d0,leaf::Construct_Decal_FX_VW);
void Sort_By_Distance_VW(void** first,void** last,std::int64_t budget,const float* point) {
    while(last-first>32) {
        if(budget<=0) {
            reimpl::original<void(*)(void**,void**,const float*)>(0x1403c5020)(first,last,point);
            while(last-first>=2) {
                --last; void* value=*last;*last=*first;
                reimpl::original<void(*)(void**,std::int64_t,std::int64_t,void**,const float*)>(0x1403c5950)(first,0,last-first,&value,point);
            }
            return;
        }
        void** partition[2]; Partition_By_Distance_LS(partition,first,last,point);
        budget=(budget>>1)+(budget>>2);
        if(partition[0]-first<last-partition[1]) { Sort_By_Distance_VW(first,partition[0],budget,point);first=partition[1]; }
        else {Sort_By_Distance_VW(partition[1],last,budget,point);last=partition[0];}
    }
    reimpl::original<void(*)(void**,void**,const float*)>(0x1403c4e80)(first,last,point);
}
REIMPL_REPLACE(0x1403c5b20,leaf::Sort_By_Distance_VW);
}

namespace {
// Spatial tree node and linked result item, from 0x14020e780.
struct Bounds_Item_VW { std::uint8_t Pad0[0x18]; Bounds_Item_VW* Next; std::uint8_t Pad20[0xc]; std::uint8_t Bounds[0x18]; };
static_assert(offsetof(Bounds_Item_VW,Next)==0x18);
static_assert(offsetof(Bounds_Item_VW,Bounds)==0x2c);
struct Bounds_Node_VW { std::uint8_t Bounds[0x18]; Bounds_Item_VW** First; Bounds_Item_VW** Last; void* End; Bounds_Node_VW* Left; Bounds_Node_VW* Right; };
static_assert(offsetof(Bounds_Node_VW,First)==0x18);
static_assert(offsetof(Bounds_Node_VW,Last)==0x20);
static_assert(offsetof(Bounds_Node_VW,Left)==0x30);
static_assert(offsetof(Bounds_Node_VW,Right)==0x38);
struct Bounds_Query_VW { void* Unknown; Bounds_Item_VW* Results; Bounds_Node_VW* Root; };
static_assert(offsetof(Bounds_Query_VW,Results)==8);
static_assert(offsetof(Bounds_Query_VW,Root)==0x10);
struct Tree_Node_VW { Tree_Node_VW* Left;Tree_Node_VW* Parent;Tree_Node_VW* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];std::uint64_t Key;void* Value; };
static_assert(offsetof(Tree_Node_VW,Left)==0);
static_assert(offsetof(Tree_Node_VW,Parent)==8);
static_assert(offsetof(Tree_Node_VW,Right)==0x10);
static_assert(offsetof(Tree_Node_VW,Nil)==0x19);
static_assert(offsetof(Tree_Node_VW,Value)==0x28);
static_assert(sizeof(Tree_Node_VW)==0x30);
struct Shadow_Registry_VW { Tree_Node_VW* Head;std::uint64_t Count;void* First;void* Last;std::uint64_t Unknown20;std::uint16_t Flags;std::uint8_t Pad2a[6];String Name; };
static_assert(offsetof(Shadow_Registry_VW,Head)==0);
static_assert(offsetof(Shadow_Registry_VW,Count)==8);
static_assert(offsetof(Shadow_Registry_VW,First)==0x10);
static_assert(offsetof(Shadow_Registry_VW,Last)==0x18);
static_assert(offsetof(Shadow_Registry_VW,Flags)==0x28);
static_assert(offsetof(Shadow_Registry_VW,Name)==0x30);
struct Vec3_VW {float X,Y,Z;};
static_assert(sizeof(Vec3_VW)==12);
struct Path_Point_VW {std::uint8_t Data[0x34];};
static_assert(sizeof(Path_Point_VW)==0x34);
struct Path_Source_VW {
    std::uint8_t Pad0[0x108];float StartX,StartY;std::uint32_t Pad110;float EndX,EndY;
    std::uint8_t Pad11c[0x2b];std::uint8_t Simplify;std::uint8_t Pad148;std::uint8_t Debug;
    std::uint8_t Pad14a[6];std::int32_t X1,Y1,X2,Y2;std::uint8_t Pad160[0x20];std::uint8_t DebugEnabled;
};
static_assert(offsetof(Path_Source_VW,StartX)==0x108);static_assert(offsetof(Path_Source_VW,StartY)==0x10c);
static_assert(offsetof(Path_Source_VW,EndX)==0x114);static_assert(offsetof(Path_Source_VW,EndY)==0x118);
static_assert(offsetof(Path_Source_VW,Simplify)==0x147);static_assert(offsetof(Path_Source_VW,Debug)==0x149);
static_assert(offsetof(Path_Source_VW,X1)==0x150);static_assert(offsetof(Path_Source_VW,Y1)==0x154);
static_assert(offsetof(Path_Source_VW,X2)==0x158);static_assert(offsetof(Path_Source_VW,Y2)==0x15c);
static_assert(offsetof(Path_Source_VW,DebugEnabled)==0x180);
}
namespace leaf {
void Query_Spatial_Bounds_VW(void* self,const void* box) {
    auto* query=static_cast<Bounds_Query_VW*>(self);auto* root=query->Root;
    game_stl::Vector<Bounds_Item_VW*> found{};query->Results=nullptr;
    auto add=[&](Bounds_Item_VW** item) {
        if(found.Last==found.End) leaf::Insert_Qword_Vector_TB(&found,found.Last,reinterpret_cast<const std::uint64_t*>(item));
        else *found.Last++=*item;
    };
    if(root->First!=root->Last || root->Left || root->Right) {
        auto kind=leaf::Classify_Box_Against_Box_BV(box,root);
        if(kind!=1) {
            if(kind==2) for(auto** item=root->First;item!=root->Last;++item)add(item);
            else {
                const auto count=static_cast<std::uint32_t>(root->Last-root->First);
                for(std::uint32_t i=0;i<count;++i) {
                    auto* item=root->First[i];
                    if(i+1<count) leaf::Prefetch_If_Enabled_RW(root->First[i+1]->Bounds);
                    if(leaf::Classify_Box_Against_Box_BV(box,item->Bounds)!=1)add(&item);
                }
            }
            if(root->Left) Collect_Box_Objects_VM(root->Left,box,&found,kind==2);
            if(root->Right) Collect_Box_Objects_VM(root->Right,box,&found,kind==2);
        }
    }
    for(std::uint32_t i=0;i<found.size();++i) {auto* item=found.First[i];item->Next=query->Results;query->Results=item;}
    ++engine::graphics::Cull_Statistics().Box_Queries;
    if(found.First) game_stl::Deallocate_Bytes(found.First,found.capacity()*8);
}
REIMPL_REPLACE(0x14020e780,leaf::Query_Spatial_Bounds_VW);
void Clear_Shadow_Registry_VW(void* self) {
    engine::graphics::Clear_Shadow_Materials(*static_cast<engine::graphics::Shadow_Material_Registry*>(self));
}
REIMPL_REPLACE(0x140427fc0,leaf::Clear_Shadow_Registry_VW);
void Build_Path_Points_VW(void* self,void* output) {
    auto* s=static_cast<Path_Source_VW*>(self);game_stl::Vector<Vec3_VW> points{};
    const float z=engine::modes::Terrain_Grid().Offset_Y*0.0f;
    const Vec3_VW start{z+s->StartX,z+s->StartY,0},end{z+s->EndX,z+s->EndY,0};
    const Vec3_VW a{static_cast<float>(s->X1)* engine::modes::Terrain_Grid().Cell_Width,static_cast<float>(s->Y1)* engine::modes::Terrain_Grid().Cell_Height,0};
    const Vec3_VW b{static_cast<float>(s->X2)* engine::modes::Terrain_Grid().Cell_Width,static_cast<float>(s->Y2)* engine::modes::Terrain_Grid().Cell_Height,0};
    auto add=[&](const Vec3_VW& p) {if(points.Last==points.End) leaf::Insert_Triple_Vector_TB(&points,points.Last,&p);else *points.Last++=p;};
    if(start.X!=a.X || start.Y!=a.Y)add(start);add(a);add(b);
    if(end.X!=b.X || end.Y!=b.Y)add(end);
    reimpl::original<void(*)(void*)>(0x14054e720)(output);
    if(s->Simplify) {
        leaf::Simplify_Path_Points_TH(self,&points,output);
        const auto length=leaf::Compute_Path_Length_BU(output);
        Optimize_Path_Interval_VL(self,output,0.0f,length);
    } else {
        auto* destination=static_cast<game_stl::Vector<Path_Point_VW>*>(output);
        for(std::uint32_t i=0;i<points.size();++i) {
            Vec3_VW zero{};
            // Original local occupies [rsp+0x78,rsp+0xb0); constructor writes 0x34 bytes.
            Path_Point_VW point;
            void* result=leaf_h::Construct_Record52(reinterpret_cast<leaf_h::Record52*>(&point),reinterpret_cast<const std::uint32_t*>(points.First+i),reinterpret_cast<const std::uint32_t*>(&zero));
            if(destination->Last==destination->End) leaf::Insert_Record52_SZ(output,destination->Last,result);
            else {leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(destination->Last),static_cast<const leaf_h::ToolTipInfo*>(result));++destination->Last;}
        }
    }
    if(s->Debug && s->DebugEnabled) leaf::Draw_Debug_Path_TS(self,output);
    if(points.First)game_stl::Deallocate_Bytes(points.First,points.capacity()*12);
}
REIMPL_REPLACE(0x1405a3ba0,leaf::Build_Path_Points_VW);
}

namespace {
// GameObjectClass fields evidenced by 0x1403a1ce0/0x140636260/0x1406f6e30.
struct Object_Events_VW { std::uint8_t Pad0[8];std::uint8_t Dispatcher[0x20];std::uint8_t Disabled; };
static_assert(offsetof(Object_Events_VW,Dispatcher)==8);static_assert(offsetof(Object_Events_VW,Disabled)==0x28);
struct Object_State_VW {std::uint8_t Pad0[0x110];std::uint32_t AbilityTick;};
static_assert(offsetof(Object_State_VW,AbilityTick)==0x110);
struct Object_Type_VW {
 std::uint8_t Pad0[0x13];std::uint8_t Discoverer,Discoverable;std::uint8_t Pad15[0xe3];String Name;
 std::uint8_t Pad118[0x424];float Radius;
};
static_assert(offsetof(Object_Type_VW,Discoverer)==0x13);static_assert(offsetof(Object_Type_VW,Discoverable)==0x14);
static_assert(offsetof(Object_Type_VW,Name)==0xf8);static_assert(offsetof(Object_Type_VW,Radius)==0x53c);
struct Counted_Interface_VW {void* Table;std::int32_t Count;};static_assert(offsetof(Counted_Interface_VW,Count)==8);
struct Object_VW {
 void* Table;std::uint8_t Pad08[0x48];std::uint32_t Id;std::uint32_t Pad54;std::uint32_t Owner;
 std::uint8_t Pad5c[0x1c];Vec3_VW Position;std::uint8_t Pad84[0x6c];Object_State_VW* State;
 std::uint8_t Padf8[8];Object_Events_VW* Events;std::uint8_t Pad108[0x108];Counted_Interface_VW* Counted;
 std::uint8_t Pad218[0x80];Object_Type_VW* Type;void* Live;std::uint8_t Pad2a8[8];Object_VW* Parent;
 std::uint8_t Pad2b8[0x7b];std::uint8_t LocomotorIndex;std::uint8_t Pad334;std::uint8_t ParentIndex,ContainerIndex,TransportIndex;
 std::uint8_t Pad338[2];std::uint8_t SpecialIndex;std::uint8_t Pad33b[0xd];std::uint8_t TeamIndex;
 std::uint8_t Pad349[0x2f];std::uint8_t AbilityIndex;std::uint8_t Pad379[0xa];std::uint8_t CountedIndex;
 std::uint8_t Pad384[6];std::uint8_t ExcludedIndex;std::uint8_t Pad38b[0x15];std::uint8_t Flags;
 std::uint8_t Pad3a1[6];std::uint8_t RequiresCount;std::uint8_t Pad3a8[0x48];void* Action;
};
static_assert(offsetof(Object_VW,Id)==0x50);static_assert(offsetof(Object_VW,Owner)==0x58);
static_assert(offsetof(Object_VW,Position)==0x78);static_assert(offsetof(Object_VW,State)==0xf0);
static_assert(offsetof(Object_VW,Events)==0x100);static_assert(offsetof(Object_VW,Counted)==0x210);
static_assert(offsetof(Object_VW,Type)==0x298);static_assert(offsetof(Object_VW,Live)==0x2a0);
static_assert(offsetof(Object_VW,Parent)==0x2b0);static_assert(offsetof(Object_VW,LocomotorIndex)==0x333);
static_assert(offsetof(Object_VW,ParentIndex)==0x335);static_assert(offsetof(Object_VW,ContainerIndex)==0x336);
static_assert(offsetof(Object_VW,TransportIndex)==0x337);static_assert(offsetof(Object_VW,SpecialIndex)==0x33a);
static_assert(offsetof(Object_VW,TeamIndex)==0x348);static_assert(offsetof(Object_VW,AbilityIndex)==0x378);
static_assert(offsetof(Object_VW,CountedIndex)==0x383);static_assert(offsetof(Object_VW,ExcludedIndex)==0x38a);
static_assert(offsetof(Object_VW,Flags)==0x3a0);static_assert(offsetof(Object_VW,RequiresCount)==0x3a7);
static_assert(offsetof(Object_VW,Action)==0x3f0);
struct Mode_VW {void* Table;std::uint8_t Pad08[0x10];void* Registry;};static_assert(offsetof(Mode_VW,Registry)==0x18);
struct Objects_VW {void* Table;Object_VW** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Objects_VW,Data)==8);static_assert(offsetof(Objects_VW,Count)==0x10);static_assert(offsetof(Objects_VW,Capacity)==0x14);
void* Query_Interface_VW(void* object,std::uint32_t id) {
 // Signature from call sites 0x1403a1d2a/1e6f/1eb4/1f0f/1f42, 0x1406844aa/4bb and 0x1406f6fb5/7003:
 // GameObject slot 2, RCX receiver and EDX id defined, pointer RAX read.
 return Slot_VW<void*(*)(void*,std::uint32_t)>(object,2)(object,id);
}
std::int32_t Member_Count_VW(void* p) {return collision::Interface_Member_Count(p);}
void* Member_At_VW(void* p,std::int32_t i) {return collision::Interface_Member_At(p,i);}
struct Discovery_Behavior_VW {std::uint8_t Pad0[0x17c];float Chance;std::uint8_t Enabled;};
static_assert(offsetof(Discovery_Behavior_VW,Chance)==0x17c);static_assert(offsetof(Discovery_Behavior_VW,Enabled)==0x180);
struct Action_Check_VW {std::uint8_t Pad0[0x38];std::uint32_t Action;std::uint32_t Pad3c;Object_VW** First;Object_VW** Last;std::uint8_t Pad50[0x28];std::uint32_t State;std::uint32_t Id;};
static_assert(offsetof(Action_Check_VW,Action)==0x38);static_assert(offsetof(Action_Check_VW,First)==0x40);
static_assert(offsetof(Action_Check_VW,Last)==0x48);static_assert(offsetof(Action_Check_VW,State)==0x78);static_assert(offsetof(Action_Check_VW,Id)==0x7c);
struct Type_Filter_VW {std::uint8_t Pad0[0x360];game_stl::Vector<String> Owners;game_stl::Vector<String> Targets;};
static_assert(offsetof(Type_Filter_VW,Owners)==0x360);static_assert(offsetof(Type_Filter_VW,Targets)==0x378);
}
namespace leaf {
bool Activate_Object_Action_VW(void* self,std::uint8_t check) {
 auto* o=static_cast<Object_VW*>(self);
 if(!engine::ability::Flag2a(engine::ability::Table_As<void>(),2) && o->TeamIndex!=0xff) {
   void* team=Query_Interface_VW(o,0x16);bool found=false;
   for(std::int32_t i=0;i<Member_Count_VW(team);++i) {void* m=Member_At_VW(team,i);if(m && Has_Unit_Ability_VO(m,2)){found=true;break;}}
   if(!found)return false;
 } else if(!o->Action)return false;
 auto eligible=[&]() {
   if(o->State && ::leaf::Ratio_104_Below_Limit_Entry(o->State))return false;
   if(o->State && ::leaf::Ratio_110_At_Most_Limit_Entry(o->State) && engine::ability::Flag2c(engine::ability::Table_As<void>(),2))return false;
   if(o->RequiresCount) {
     auto* source=o->CountedIndex!=0xff ? o : o->Parent;
     if(!source || source->CountedIndex==0xff || !source->Counted || !source->Counted->Count)return false;
   }
   if((o->Events && o->Events->Disabled) || o->ExcludedIndex!=0xff)return false;
   if(o->AbilityIndex!=0xff) {void* p=Query_Interface_VW(o,0x46);if(p && !leaf::Slot_Value_Nonpositive(p,2) && leaf::Slot_Flag_Clear_Or_Value_Ordered(p,2))return false;}
   if(o->TeamIndex!=0xff) {void* team=Query_Interface_VW(o,0x16);for(std::int32_t i=0;i<Member_Count_VW(team);++i) {void* m=Member_At_VW(team,i);if(m && !Can_Perform_Object_Action_VN(m,2,1,1))return false;}}
   if(o->LocomotorIndex!=0xff) {void* p=Query_Interface_VW(o,1);
     // Signature from call site 0x1403a1f1d: slot 86, RCX only (RDX is vtable scratch), AL tested.
     if(p && Slot_VW<bool(*)(void*)>(p,86)(p))return false;
   }
   return true;
 };
 const bool allowed=eligible();if(check && !allowed)return false;
 if(!check) {void* p=Query_Interface_VW(o,9);if(p) {
   // Signature from call site 0x1403a1f52: slot 27, RCX and DL=1 defined; R8 vtable scratch.
   Slot_VW<void(*)(void*,std::uint8_t)>(p,27)(p,1);
 }}
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x1403a1f63: mode slot 69, RCX only; pointer RAX.
 void* coordinator=Slot_VW<void*(*)(void*)>(mode,69)(mode);
 if(coordinator) {Remove_Object_From_Coordinators_NM(coordinator,self);Ensure_Movement_Coordinator_UQ(self);}
 if(check) GameObject_Stop_Locomotor_OP(self);else Set_Movement_Threshold_PG(self,0.0f);
 return true;
}
REIMPL_REPLACE(0x1403a1ce0,leaf::Activate_Object_Action_VW);
std::uint32_t Refresh_Nearby_Abilities_VW(void* self,void* object,std::int32_t frame) {
 if(!object)return 0x80650001;
 static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(object), frame);
 auto* source=static_cast<Object_VW*>(object);Vec3_VW point=source->Position;const float radius=source->Type->Radius;
 auto* mode=*engine::modes::Manager_Field<Mode_VW*,0x38>();
 auto* found=static_cast<Objects_VW*>(Filter_Objects_KX(mode->Registry,2,-1,static_cast<std::int32_t>(source->Owner),&point.X,radius,0x7fffffff,-1));
 if(!found)return 0x80650001;
 for(std::int32_t i=0;i<found->Count;++i) {
   auto* o=found->Data[i];if(!o || (o->Flags&0xc2) || o->SpecialIndex!=0xff || !o->Live)continue;
   const float y=o->Position.Y-source->Position.Y,x=o->Position.X-source->Position.X,z=o->Position.Z-source->Position.Z;
   if(!(radius*radius>=x*x+y*y+z*z) || !o->Type)continue;
   for(std::int32_t a=0;a<0x4d;++a)if(Has_Unit_Ability_VO(o,a) && engine::ability::Flag2c(engine::ability::Table_As<void>(),a) && o->State)o->State->AbilityTick=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
 }
 return 0x650000;
}
REIMPL_REPLACE(0x140636260,leaf::Refresh_Nearby_Abilities_VW);
bool Advance_Pair_Action_VW(void* self) {
 auto* s=static_cast<Action_Check_VW*>(self);
 if(static_cast<std::uint64_t>(s->Last-s->First)<2 || !s->First[0] || !s->First[1]) {s->State=5;return true;}
 auto* a=s->First[0];auto* b=s->First[1];void* ai=Query_Interface_VW(a,1);void* bi=Query_Interface_VW(b,1);
 bool finish=(a->Id==s->Id && !ai) || (b->Id==s->Id && !bi);
 if(!finish) {
   auto needs_action=[&](void* p,Object_VW* o) {
     // Signature from call sites 0x1406844e6/4548: slot 58, RCX only, AL tested.
     return p && !Slot_VW<bool(*)(void*)>(p,58)(p) && !Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),o,&o->Position.X,0);
   };
   void* action=nullptr;
   if(needs_action(ai,a))action=ai;else if(needs_action(bi,b))action=bi;
   if(action) {
     // Signature from call site 0x140684513: slot 40, RCX receiver and EDX action; result ignored.
     Slot_VW<void(*)(void*,std::uint32_t)>(action,40)(action,s->Action);finish=true;
   } else if(s->Id!=0x3fffff && !::collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_VW*,0x38>())->Registry,s->Id))finish=true;
 }
 if(finish){s->State=6;return true;}return false;
}
REIMPL_REPLACE(0x140684450,leaf::Advance_Pair_Action_VW);
bool Matches_Type_Filter_VW(void* self,void* owner,void* target) {
 if(!owner || !target)return false;auto* s=static_cast<Type_Filter_VW*>(self);bool found=false;
 for(std::uint32_t i=0;i<s->Owners.size();++i) {
   void* type=leaf::Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(s->Owners.First+i));
   if(type && Hierarchy_Contains_Type_VM(owner,type)){found=true;break;}
 }
 if(!found)return false;
 const auto* begin=s->Targets.First;const auto count=s->Targets.size();if(!count)return false;
 auto* type=static_cast<Object_VW*>(target)->Type;const auto capacity=type->Name.Capacity;
 for(std::uint32_t i=0;i<count;++i) {
   const auto& name=begin[i];const char* text=capacity>=16?type->Name.Pointer:type->Name.Buffer;
   if(name.Size==type->Name.Size && std::memcmp(name.c_str(),text,static_cast<std::size_t>(name.Size))==0)return true;
 }
 return false;
}
REIMPL_REPLACE(0x140452510,leaf::Matches_Type_Filter_VW);
void Discover_Nearby_Objects_VW(void* self,void* object) {
 auto* target=static_cast<Object_VW*>(object);if(!target || !target->Type)return;
 auto* owner=reinterpret_cast<Object_VW*>(gameobject::Find_Chain_Object_With_Marker(reinterpret_cast<GameObjectClass*>(target)));if(!owner)return;
 game_stl::Vector<Object_VW*> objects{};
 Gather_Eligible_Children_VO(self,::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(owner),&objects);
 Gather_Eligible_Children_VO(self,::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(owner),&objects);
 auto* behavior=static_cast<Discovery_Behavior_VW*>(self);
 for(auto** i=objects.First;i!=objects.Last;++i) {
   auto* other=*i;if(!other || !other->Type)continue;if(target->Flags&0x42)break;
   void* player=::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),other->Owner);
   if(Child_Id_Lookup_Then_Flag_Clear(target,player,0))continue;
   if(target->Type->Discoverable && other->Type->Discoverer)continue;
   if(!(target->Type->Discoverer && other->Type->Discoverable)) {
     if(!(leaf_h::Random_Unit()<behavior->Chance) || !reimpl::original<bool(*)(void*,void*)>(0x1403a0b70)(other,target))continue;
   }
   Log_Object_Discovery_TE(other,target);reimpl::original<void(*)(void*,void*)>(0x1403a0110)(target,other);
 }
 if(!(target->Flags&0x42) && behavior->Enabled) {
   void* p=Query_Interface_VW(owner,3);
   if(p && reimpl::original<bool(*)(void*)>(0x1403fa0d0)(p)) {
     void* player=::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),target->Owner);
     if(Child_Id_Lookup_Then_Flag_Clear(owner,player,0) && !(leaf_h::Random_Unit()>=behavior->Chance)) {
       p=Query_Interface_VW(owner,3);
       if(p && reimpl::original<bool(*)(void*,void*)>(0x1403fb010)(p,target)) {leaf::Credit_Siphon_Discovery_Note(p,target);reimpl::original<void(*)(void*,void*)>(0x1403a00f0)(target,owner);}
     }
   }
 }
 if(objects.First)game_stl::Deallocate_Bytes(objects.First,objects.capacity()*8);
}
REIMPL_REPLACE(0x1406f6e30,leaf::Discover_Nearby_Objects_VW);
}

namespace {
struct Weighted_Entry_VW { std::int32_t Key;std::uint32_t Pad;void* Value;};
static_assert(offsetof(Weighted_Entry_VW,Value)==8);
struct Weighted_Node_VW {std::uint8_t Pad0[0x18];void* Value;};static_assert(offsetof(Weighted_Node_VW,Value)==0x18);
struct Weighted_Owner_VW {std::uint8_t Pad0[8];void* Head;void* Root;std::uint8_t Pad18[0x30];std::uint64_t Value;std::uint32_t Age;};
static_assert(offsetof(Weighted_Owner_VW,Head)==8);static_assert(offsetof(Weighted_Owner_VW,Root)==0x10);
static_assert(offsetof(Weighted_Owner_VW,Value)==0x48);static_assert(offsetof(Weighted_Owner_VW,Age)==0x50);
void Free_Objects_VW(Objects_VW& v) {
 engine::modes::Install_Vector_Table(&v,engine::modes::Vector_Kind::Object_Pointers);
 if(v.Data) {
   if(v.Capacity&0x80000000) {
     void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
     (*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v.Data);
   } else game_stl::Game_Delete(v.Data,0);
   v.Data=nullptr;v.Count=0;v.Capacity&=0x80000000;
 }
}
}
namespace leaf {
std::uint32_t Load_Weighted_Values_VW(void* self,void* reader) {
 auto* s=static_cast<Weighted_Owner_VW*>(self);auto* r=static_cast<ChunkReaderClass*>(reader);std::uint8_t success=1;
 while(r->Open_Chunk()) {
   auto id=r->Cur_Chunk_Id();
   if(id==0) {
     while(r->Open_Micro_Chunk()) {auto micro=r->Cur_Micro_Chunk_Id();if(micro==0)r->Read(&s->Value,8,nullptr);else if(micro==2)r->Read(&s->Age,4,nullptr);r->Close_Micro_Chunk();}
   } else if(id==1) {
     auto* node=static_cast<Weighted_Node_VW*>(s->Root);std::int32_t key=-1;
     while(r->Open_Chunk()) {
       if(r->Cur_Chunk_Id()==2) {
         while(r->Open_Chunk()) {
           auto sub=r->Cur_Chunk_Id();
           if(sub==3)success&=Load_Lua_Value_VO(reader,&node->Value,nullptr);
           else if(sub==4) {
             while(r->Open_Micro_Chunk()) {
               if(r->Cur_Micro_Chunk_Id()==1)r->Read(&key,4,nullptr);else success=0;
               r->Close_Micro_Chunk();Weighted_Entry_VW input{key,0,nullptr};void* result[2];
               Insert_Weighted_Lua_Value_MY(&s->Head,result,&input);
               if(input.Value) {
                 // Signature from call site 0x1405f4990: slot 1, RCX only; return ignored.
                 Slot_VW<void(*)(void*)>(input.Value,1)(input.Value);
               }
               node=static_cast<Weighted_Node_VW*>(result[0]);
             }
           } else success=0;
           r->Close_Chunk();
         }
       } else success=0;
       r->Close_Chunk();
     }
   } else success=0;
   r->Close_Chunk();
 }
 return success;
}
REIMPL_REPLACE(0x1405f4870,leaf::Load_Weighted_Values_VW);
bool Dispatch_Hierarchy_Events_VW(void* self,void* object,void* argument) {
 auto* o=static_cast<Object_VW*>(object);
 for(auto* parent=o->Parent;parent;parent=parent->Parent)if(parent->ParentIndex!=0xff) {if(parent!=argument)return false;break;}
 for(std::int32_t n=0;n<*engine::config::Game_Constants_Field<std::int32_t,0x1078>();++n) {
   auto* name=*engine::config::Game_Constants_Field<String*,0x1070>()+n;if(!argument)continue;
   if(o->ContainerIndex!=0xff) {
     Objects_VW children{};engine::modes::Install_Vector_Table(&children,engine::modes::Vector_Kind::Object_Pointers);Append_Contained_Objects_CF(object,&children,0);
     if(children.Count>1) {Free_Objects_VW(children);continue;}
     bool found=false;
     for(std::int32_t i=0;i<children.Count;++i)if(children.Data[i] && Dispatch_Child_Event_VO(self,children.Data[i],argument,name)){found=true;break;}
     Free_Objects_VW(children);if(found)return true;
   }
   if(o->TransportIndex!=0xff) {
     auto* children=static_cast<Objects_VW*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
     if(children)for(std::int32_t i=0;i<children->Count;++i)if(children->Data[i] && Dispatch_Child_Event_VO(self,children->Data[i],argument,name))return true;
   }
   if(o->Events && static_cast<std::uint8_t>(Dispatch_Named_Event_UP(o->Events->Dispatcher,name->c_str(),argument,0))==1)return true;
 }
 return false;
}
REIMPL_REPLACE(0x1402e5c20,leaf::Dispatch_Hierarchy_Events_VW);
bool Initialize_Network_Mode_VW(std::int32_t mode,std::uint16_t port) {
 if(net::Network_Mode_Initialized())return true;
 bool temporary=false;
 if(mode==1 && net::Primary_Network_Initialized()) {
   net::Network_Pause_Flag()=1;
   (*reimpl::at<void(*)(std::uint32_t)>(reimpl::Import::KERNEL32_Sleep))(20);
   temporary=true;Shutdown_Connection_Service_UR();
 }
 bool success=true;
 if(net::Primary_Network_Initialized() || (success=Initialize_Network_Packets_US(port,mode==1))) {
   Set_Text_Overlay_Enabled_CW(engine::ui::Network_Diagnostic_Overlay(),0);
   if(mode==3)Create_Player_TR(::players::Primary_Field<void>(),player_profile::Field<void>(&PlayerProfileClass::Name),1,0,0xffffffff,nullptr,nullptr);
 }
 auto value=net::Network_Pause_Flag().load();if(temporary)value=0;
 net::Network_Mode_Initialized()=1;net::Network_Pause_Flag()=value;
 return success;
}
REIMPL_REPLACE(0x14002d640,leaf::Initialize_Network_Mode_VW);
}

namespace {
struct List_Node_VW {List_Node_VW* Next;List_Node_VW* Prev;void* Value;};
static_assert(offsetof(List_Node_VW,Next)==0);static_assert(offsetof(List_Node_VW,Prev)==8);static_assert(offsetof(List_Node_VW,Value)==0x10);static_assert(sizeof(List_Node_VW)==0x18);
struct List_VW {List_Node_VW* Head;std::uint64_t Count;};static_assert(offsetof(List_VW,Head)==0);static_assert(offsetof(List_VW,Count)==8);
struct Named_List_VW {List_VW List;String Name;};static_assert(offsetof(Named_List_VW,List)==0);static_assert(offsetof(Named_List_VW,Name)==0x10);static_assert(sizeof(Named_List_VW)==0x30);
struct Tree_VW {Tree_Node_VW* Head;std::uint64_t Count;};static_assert(offsetof(Tree_VW,Head)==0);static_assert(offsetof(Tree_VW,Count)==8);
struct UI_Slot_VW {void* Object;std::uint8_t Active;std::uint8_t Pad09[0x5f];};
static_assert(offsetof(UI_Slot_VW,Object)==0);static_assert(offsetof(UI_Slot_VW,Active)==8);static_assert(sizeof(UI_Slot_VW)==0x68);
struct Pointer_Array_VW {std::uint8_t Unknown[8];void** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Pointer_Array_VW,Data)==8);static_assert(offsetof(Pointer_Array_VW,Count)==0x10);
struct UI_Resources_VW {
 std::uint8_t Pad0[0x640];Tree_VW Tree;List_VW Lists;std::uint8_t Pad660[0x958];void* RefA;void* RefB;void* Manager;void* RefD;void* RefE;void* RefF;std::uint8_t Padfe8[8];void* Owned;
 std::uint8_t Padff8[0x1160];std::uint32_t State;std::uint8_t Pad215c[4];void* Current;
 std::uint8_t Pad2168[0x120];UI_Slot_VW Slots[10];std::uint8_t Active;
 std::uint8_t Pad2699[0x29f];Pointer_Array_VW Primary,Secondary;
};
static_assert(offsetof(UI_Resources_VW,Tree)==0x640);static_assert(offsetof(UI_Resources_VW,Lists)==0x650);
static_assert(offsetof(UI_Resources_VW,RefA)==0xfb8);static_assert(offsetof(UI_Resources_VW,RefB)==0xfc0);
static_assert(offsetof(UI_Resources_VW,Manager)==0xfc8);static_assert(offsetof(UI_Resources_VW,RefD)==0xfd0);
static_assert(offsetof(UI_Resources_VW,RefE)==0xfd8);static_assert(offsetof(UI_Resources_VW,RefF)==0xfe0);
static_assert(offsetof(UI_Resources_VW,Owned)==0xff0);static_assert(offsetof(UI_Resources_VW,State)==0x2158);
static_assert(offsetof(UI_Resources_VW,Current)==0x2160);static_assert(offsetof(UI_Resources_VW,Slots)==0x2288);
static_assert(offsetof(UI_Resources_VW,Active)==0x2698);static_assert(offsetof(UI_Resources_VW,Primary)==0x2938);static_assert(offsetof(UI_Resources_VW,Secondary)==0x2950);
template<class Node> Node* Next_Node_VW(Node* node) {
 if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil)node=node->Left;return node;}
 auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}return parent;
}
void Break_List_VW(List_Node_VW* head) {
 head->Prev->Next=nullptr;auto* node=head->Next;
 while(node) {auto* next=node->Next;game_stl::Game_Delete(node,0x18);node=next;}
}
}
namespace leaf {
void Clear_UI_Resources_VW(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 auto* s=static_cast<UI_Resources_VW*>(self);bool called=false;
 engine::ui::Drain_Command_Model_Pending(self);
 engine::ui::Clear_Component_Payloads(self);
 auto release=[&](void*& p) {if(p) {
   // Signature from call sites 0x1402fc5c1/5da/610/63a/653/66c/685/6bb: slot 1, RCX; other registers volatile after calls.
   Slot_VW<void(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(p,1)(p,called?0:pass_rdx,called?0:pass_r8,called?0:pass_r9);called=true;p=nullptr;
 }};
 release(s->RefA);release(s->RefB);
 for(auto& slot:s->Slots) {
   if(s->Manager) {
     // Signature from call site 0x1402fc602: slot 6, RCX manager, RDX slot object; result ignored.
     Slot_VW<void(*)(void*,void*)>(s->Manager,6)(s->Manager,slot.Object);called=true;
   }
   release(slot.Object);slot.Active=0;
 }
 s->Active=0;release(s->Manager);release(s->RefD);release(s->RefE);release(s->RefF);
 if(s->Owned) {
   // Signature from call site 0x1402fc6a3: destructor slot 0, RCX object, EDX=1.
   Slot_VW<void*(*)(void*,std::uint32_t)>(s->Owned,0)(s->Owned,1);s->Owned=nullptr;called=true;
 }
 release(atlas::Command_Bar_Texture_As<void>());engine::text::Clear_Component_Fallback_Font();
 s->State=7;s->Current=nullptr;
 auto clear=[](Pointer_Array_VW& v) {for(std::int32_t i=0;i<v.Count;++i) {void* p=v.Data[i];if(p){Destroy_Text_Button_VM(p);game_stl::Game_Delete(p,0x7e8);}}v.Count=0;};
 clear(s->Primary);clear(s->Secondary);
}
REIMPL_REPLACE(0x1402fc390,leaf::Clear_UI_Resources_VW);
}

namespace {
void Append_Text_VW(String& s,const char* text,std::uint64_t length) {
 if(length>s.Capacity-s.Size){leaf::Grow_String_Append_SW(&s,length,0,text,length);return;}
 auto* buffer=const_cast<char*>(s.c_str());auto old=s.Size;s.Size+=length;
 std::memmove(buffer+old,text,static_cast<std::size_t>(length));buffer[old+length]=0;
}
const char* Art_Text_VW(std::uintptr_t address) {return *reimpl::at<const char*>(address);}
}
namespace leaf {
void Copy_Art_VW(const void* source,const void* destination,std::uint8_t queue) {
 const auto* from=static_cast<const String*>(source);const auto* to=static_cast<const String*>(destination);
 Write_Art_Process_Log_PN(reimpl::at<const char>(0x14084e8a0));
 Write_Art_Process_Log_PN(reimpl::at<const char>(0x14084e8d0));
 Write_Art_Process_Log_PN(reimpl::at<const char>(0x14084e8f0));
 // Every path occupies 0x110 bytes in the original stack frame.
 char paths[9][0x110];char command_bar[0x110];char output[0x110];char command[0x110];
 const std::uintptr_t suffixes[]={0x140a13520,0x140a13528,0x140a13530,0x140a13508,0x140a13510,0x140a13518,0x140a13540,0x140a13548,0x140a13550};
 // Original builds the command-bar paths between entries 5 and 6.
 for(unsigned i=0;i<6;++i){std::strcpy(paths[i],from->c_str());std::strcat(paths[i],Art_Text_VW(suffixes[i]));}
 std::strcpy(command_bar,from->c_str());std::strcat(command_bar,Art_Text_VW(0x140a13538));
 std::strcpy(output,to->c_str());std::strcat(output,Art_Text_VW(0x140a13570));
 for(unsigned i=6;i<9;++i){std::strcpy(paths[i],from->c_str());std::strcat(paths[i],Art_Text_VW(suffixes[i]));}
 if(queue)Delete_Texture_Files_Recursive_VN(to->c_str());
 const std::uintptr_t options[]={0x140a135b0,0x140a135a0,0x140a135a8,0x140a13590,0x140a13590,0x140a13598,0x140a13590,0x140a13588,0x140a135b8};
 for(unsigned i=0;i<9;++i) {
   const char* dir=to->c_str();const char* option=Art_Text_VW(options[i]);
   *reimpl::at<void*>(0x140a784f0)=*reimpl::at<void*>(0x140a784e8);
   Copy_Newer_Files_Recursive_VN(paths[i],dir,(i>=3 && i!=7)?1:0,i==7?0:queue);
   Compress_Texture_Name_List_TO(option,dir);
 }
 if(Any_File_Newer_NI(command_bar,output,Art_Text_VW(0x140a13558))) {
   Format_Narrow_Unbounded_Flagged_IY(command,"megatexture \"%s\" \"%s\" ALPHA EDGE_DOUBLED 2048",command_bar,output);Run_Art_Process_PS(command);
 }
 String text{};text.Capacity=15;text.Size=12;std::memcpy(text.Buffer,".\\nvdxt.exe \000",13);
 auto append_pointer=[&](std::uintptr_t p) {const char* t=Art_Text_VW(p);Append_Text_VW(text,t,std::strlen(t));};
 append_pointer(0x140a135c0);Append_Text_VW(text,reimpl::at<const char>(0x14084e960),7);
 Append_Text_VW(text,to->c_str(),to->Size);append_pointer(0x140a13570);
 Append_Text_VW(text,reimpl::at<const char>(0x14084e968),9);Append_Text_VW(text,to->c_str(),to->Size);append_pointer(0x140a13578);
 Run_Art_Process_PS(text.c_str());game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1401bc6c0,leaf::Copy_Art_VW);
}
namespace {
struct File_Map_Node_VW {File_Map_Node_VW* Left;File_Map_Node_VW* Parent;File_Map_Node_VW* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];String Key,Path;};
static_assert(offsetof(File_Map_Node_VW,Left)==0);static_assert(offsetof(File_Map_Node_VW,Parent)==8);static_assert(offsetof(File_Map_Node_VW,Right)==0x10);
static_assert(offsetof(File_Map_Node_VW,Color)==0x18);static_assert(offsetof(File_Map_Node_VW,Nil)==0x19);static_assert(offsetof(File_Map_Node_VW,Key)==0x20);static_assert(offsetof(File_Map_Node_VW,Path)==0x40);static_assert(sizeof(File_Map_Node_VW)==0x60);
struct File_Map_VW {File_Map_Node_VW* Head;std::uint64_t Count;};static_assert(offsetof(File_Map_VW,Head)==0);static_assert(offsetof(File_Map_VW,Count)==8);
struct File_Position_VW {File_Map_Node_VW* Parent;std::uint32_t Left;std::uint32_t Pad;};static_assert(offsetof(File_Position_VW,Parent)==0);static_assert(offsetof(File_Position_VW,Left)==8);
int Compare_Strings_VW(const String& a,const String& b) {
 const auto n=a.Size<b.Size?a.Size:b.Size;const auto cmp=std::memcmp(a.c_str(),b.c_str(),static_cast<std::size_t>(n));
 if(cmp)return cmp;return a.Size<b.Size?-1:(a.Size>b.Size?1:0);
}
// Inlined string construction in 0x14004e480 uses rounded capacity, at least 22 for substrings.
String Construct_Text_VW(const char* data,std::uint64_t size,bool minimum22) {
 String text{};text.Size=size;text.Capacity=15;
 if(size>15) {
   if(size>0x7fffffffffffffffULL)leaf::Throw_Vector_Too_Long_RW();
   auto cap=size|15ULL;if(cap>0x7fffffffffffffffULL)cap=0x7fffffffffffffffULL;
   if(minimum22 && cap<22)cap=22;
   text.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(cap+1));text.Capacity=cap;
 }
 auto* buffer=const_cast<char*>(text.c_str());std::memmove(buffer,data,static_cast<std::size_t>(size));buffer[size]=0;return text;
}
}
namespace {
struct Owned_Text_VW:String {
 Owned_Text_VW(){game_stl::Construct_Empty(this);}
 explicit Owned_Text_VW(String text):String(text){}
 Owned_Text_VW(const Owned_Text_VW&)=delete;
 ~Owned_Text_VW(){game_stl::Tidy(this);}
};
struct Owned_Files_VW:game_stl::Vector<String>{
 Owned_Files_VW(){First=Last=End=nullptr;}
 ~Owned_Files_VW(){if(First){for(auto* p=First;p!=Last;++p)game_stl::Tidy(p);game_stl::Free_Storage(this);}}
};
struct Free_Checksum_Node_VW{void operator()(File_Map_Node_VW* p)const noexcept{if(p){leaf::Tidy_String_Pair_KQ_Entry(&p->Key);foundation::Deallocate_Sized(p,0x60);}}};
void Clear_Checksum_Tree_VW(File_Map_Node_VW* p){if(!p || p->Nil)return;Clear_Checksum_Tree_VW(p->Left);Clear_Checksum_Tree_VW(p->Right);Free_Checksum_Node_VW{}(p);}
struct Owned_Map_VW:File_Map_VW{Owned_Map_VW(){Head=nullptr;Count=0;}~Owned_Map_VW(){if(Head){Clear_Checksum_Tree_VW(Head->Parent);foundation::Deallocate_Sized(Head,0x60);}}};
struct Free_Checksum_Buffer_VW{void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
}
namespace leaf {
std::uint32_t Compute_XML_Checksum_VW() {
 const auto* prefix=(&engine_io::Base_Game_Path());
 if(0x7fffffffffffffffULL-prefix->Size<9)leaf::Throw_Vector_Too_Long_RW();
 // Construct the concatenation with its final capacity, as the original does.
 Owned_Text_VW directory;directory.Size=prefix->Size+9;directory.Capacity=15;
 if(directory.Size>15) {auto cap=directory.Size|15ULL;if(cap>0x7fffffffffffffffULL)cap=0x7fffffffffffffffULL;if(cap<22)cap=22;directory.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(cap+1));directory.Capacity=cap;}
 auto* dir=const_cast<char*>(directory.c_str());std::memmove(dir,prefix->c_str(),static_cast<std::size_t>(prefix->Size));
 std::memcpy(dir+prefix->Size,"Data\\XML\\",9);dir[directory.Size]=0;
 Owned_Files_VW files;
 Reserve_Checksum_File_Strings(&files,0x1000);
 Gather_Matching_Files_VO(&files,".\\Data\\XML\\","*.*");
 Gather_Matching_Files_VO(&files,directory.c_str(),"*.*");
 const auto roots=FileClass::Data_Roots_Snapshot(true);
 for(const auto& root:roots) {
   Owned_Text_VW path(Construct_Text_VW(root.c_str(),root.size(),false));
   if(path.Size && path.c_str()[path.Size-1]!='/' && path.c_str()[path.Size-1]!='\\') {
     if(path.Size<path.Capacity){auto old=path.Size++;auto* data=const_cast<char*>(path.c_str());data[old]='\\';data[old+1]=0;}
     else Grow_String_One_Character_TB(&path,1,0,0x5c);
   }
   Append_Text_VW(path,"Data\\XML\\",9);
   Gather_Matching_Files_VO(&files,path.c_str(),"*.*");
 }
 Owned_Map_VW map;map.Count=0;map.Head=static_cast<File_Map_Node_VW*>(game_stl::Game_New(0x60));
 map.Head->Left=map.Head;map.Head->Parent=map.Head;map.Head->Right=map.Head;map.Head->Color=1;map.Head->Nil=1;
 for(std::uint64_t i=0;i<files.size();++i) {
   auto* upper=static_cast<String*>(Uppercase_Thread_String_UB(files.First+i));Owned_Text_VW path(Construct_Text_VW(upper->c_str(),upper->Size,false));
   std::uint64_t position=~std::uint64_t{0};
   if(path.Size>=10) {
     auto offset=path.Size-10;const auto* data=path.c_str();
     for(;;) {
       if(data[offset]=='\\' && std::memcmp(data+offset,"\\DATA\\XML\\",10)==0){position=offset;break;}
       if(!offset)break;--offset;
     }
   }
   if(position!=~std::uint64_t{0}) {
     Owned_Text_VW key(Construct_Text_VW(path.c_str()+position,path.Size-position,true));
     auto* data=const_cast<char*>(key.c_str());for(std::uint64_t j=0;j<key.Size;++j)if(data[j]=='/')data[j]='\\';
     auto* candidate=map.Head;auto* node=map.Head->Parent;File_Position_VW location{node,0,0};
     while(!node->Nil) {
       location.Parent=node;
       if(Compare_Strings_VW(node->Key,key)>=0){candidate=node;location.Left=1;node=node->Left;}
       else {location.Left=0;node=node->Right;}
     }
     if(candidate->Nil || Compare_Strings_VW(key,candidate->Key)<0) {
       if(map.Count==0x2aaaaaaaaaaaaaaULL)leaf::Throw_Vector_Too_Long_RZ();
       std::unique_ptr<File_Map_Node_VW,Free_Checksum_Node_VW> pending(static_cast<File_Map_Node_VW*>(game_stl::Game_New(0x60)));auto* inserted=pending.get();game_stl::Construct_Empty(&inserted->Key);game_stl::Construct_Empty(&inserted->Path);Copy_String_Construct(&inserted->Key,&key);
       inserted->Path.Pointer=nullptr;inserted->Path.Size=0;inserted->Path.Capacity=15;
       inserted->Left=map.Head;inserted->Parent=map.Head;inserted->Right=map.Head;inserted->Color=0;inserted->Nil=0;
       candidate=static_cast<File_Map_Node_VW*>(Insert_Tree_Node_QI(&map,&location,inserted));pending.release();
     }
     Assign_String_TA(&candidate->Path,path.c_str(),path.Size);
   }

 }
 std::uint32_t checksum=static_cast<std::uint32_t>(roots.size())*19;
 for(auto* node=map.Head->Left;node!=map.Head;node=Next_Node_VW(node)) {
   // Keep the original exact exclusion, even though keys retain the XML-directory prefix.
   if(node->Key.Size==13 && std::memcmp(node->Key.c_str(),"MEGAFILES.XML",13)==0)continue;
   FileClass ownedFile(node->Path.c_str());auto* file=&ownedFile;
   if(!file->FileClass::Open(0,false)) Debug_Printf("Could not open file: %s\012",node->Path.c_str());
   else {
     const auto bytes=static_cast<std::int32_t>(file->FileClass::Size());
     if(bytes>0) {
       std::unique_ptr<void,Free_Checksum_Buffer_VW> buffer(foundation::Allocate(static_cast<std::uint64_t>(bytes)));void* data=buffer.get();
       file->FileClass::Read(data,static_cast<std::uint32_t>(bytes));checksum=crc32_bytes_Entry(data,static_cast<std::uint32_t>(bytes),checksum);
       file->FileClass::Close();
       Debug_Printf("CRC: %08X - %s\012",checksum,node->Path.c_str());
     }
   }

 }
 engine::application::Startup().Raw_XML_Checksum=checksum+7;
 auto version=engine::application::Startup().Checksum_Build_Override;
 if(!version){version=engine::build::Current().Build();checksum=engine::application::Startup().Raw_XML_Checksum;}
 else checksum=engine::application::Startup().Raw_XML_Checksum;
 engine::application::Startup().Checksum_Build=version;const auto result=version+checksum;
 return result+0x1000000;
}
REIMPL_REPLACE(0x14004e480,leaf::Compute_XML_Checksum_VW);
}
