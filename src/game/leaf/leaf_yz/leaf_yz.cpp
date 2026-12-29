#include "game/simulation/work_profile.hpp"
#include "game/render/effect_census.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/camera/ranking_storage.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/hero_models.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/lua/lua_bn/leaf_api_lua_bn.hpp"
#include "game/lua/script/execution_context.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/render/renderable.hpp"
#include "game/render/particle_state.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/camera/random.hpp"
#include "game/render/terrain_source.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/terrain_ribbon.hpp"
#include "game/render/terrain_decal_tasks.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/statics/singletons.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/io/file_class.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include <intrin.h>
#include <cstring>
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>

namespace {
template<class F> F Slot_YZ(void* object, std::size_t slot) {
    return (*static_cast<F**>(object))[slot];
}
// Original names unknown. Fields are evidenced by the assigned routines.
struct Mode_YZ { std::uint8_t Pad00[0x18]; void* Objects; };
static_assert(offsetof(Mode_YZ, Objects)==0x18);
struct Type_Size_YZ {
    std::uint8_t Pad00[0x658]; float Scale;
    std::uint8_t Pad65C[0xfdc]; float Cached;
    std::uint8_t Pad163C[0x7c]; float Radius;
    std::uint8_t Pad16BC[0x34]; float AlternateRadius;
};
static_assert(offsetof(Type_Size_YZ,Scale)==0x658);
static_assert(offsetof(Type_Size_YZ,Cached)==0x1638);
static_assert(offsetof(Type_Size_YZ,Radius)==0x16b8);
static_assert(offsetof(Type_Size_YZ,AlternateRadius)==0x16f0);
// Stack bounds output is rsp+20 through rsp+40 in both size queries.
struct Bounds_YZ { float Minimum[3]; float Maximum[3]; std::uint8_t Tail[8]; };
static_assert(sizeof(Bounds_YZ)==0x20);
static_assert(offsetof(Bounds_YZ,Maximum)==0xc);
std::int32_t Current_Mode_YZ() {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x140373b70: rcx only; eax read.
    return mode ? Slot_YZ<std::int32_t(*)(void*)>(mode,28)(mode)
                : *engine::modes::Manager_Field<std::int32_t,0x1c>();
}
struct Corruption_Model_YZ {
    std::uint8_t Pad00[0xfb8]; void* Display;
    std::uint8_t PadFC0[0x17e0]; void* Model;
};
static_assert(offsetof(Corruption_Model_YZ,Display)==0xfb8);
static_assert(offsetof(Corruption_Model_YZ,Model)==0x27a0);
struct Radar_YZ {
    void* Minimap; std::int32_t Mode; std::uint8_t Pad0C[0x5c]; void* Reference;
    std::uint8_t Pad70[0xc4]; std::int32_t Index;
    std::uint8_t Pad138[0x3b8]; game_stl::String Filename; std::uint64_t Timestamp;
};
static_assert(offsetof(Radar_YZ,Minimap)==0);
static_assert(offsetof(Radar_YZ,Mode)==8);
static_assert(offsetof(Radar_YZ,Reference)==0x68);
static_assert(offsetof(Radar_YZ,Index)==0x134);
static_assert(offsetof(Radar_YZ,Filename)==0x4f0);
static_assert(offsetof(Radar_YZ,Timestamp)==0x510);
struct Pointer_Vector_YZ { void* Vtable; void** Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(sizeof(Pointer_Vector_YZ)==0x18);
static_assert(offsetof(Pointer_Vector_YZ,Data)==8);
static_assert(offsetof(Pointer_Vector_YZ,Count)==0x10);
static_assert(offsetof(Pointer_Vector_YZ,CapacityFlags)==0x14);
struct Ability_Owner_YZ {
    std::uint8_t Pad00[0x1de8]; Pointer_Vector_YZ Targets;
    std::uint8_t Pad1E00[0x241]; std::uint8_t Disabled;
    std::uint8_t Pad2042[0xab2]; std::uint32_t Id;
};
static_assert(offsetof(Ability_Owner_YZ,Targets)==0x1de8);
static_assert(offsetof(Ability_Owner_YZ,Disabled)==0x2041);
static_assert(offsetof(Ability_Owner_YZ,Id)==0x2af4);
void Append_Pointer_YZ(Pointer_Vector_YZ* v,void* value) {
    const auto capacity=static_cast<std::int32_t>(v->CapacityFlags<<1)>>1;
    if(v->Count>=capacity) {
        std::int32_t growth=capacity/10;
        if(growth<10) growth=10;
        leaf::Resize_Pointer_Vector_BV(v,static_cast<std::uint32_t>(capacity+growth),0,1);
    }
    v->Data[v->Count]=value;
    ++v->Count;
}
struct Target_Kind_YZ { std::uint8_t Pad00[0x34]; std::int32_t Kind; };
struct Target_Value_YZ { std::uint8_t Pad00[0x28]; Target_Kind_YZ* Type; };
struct Group_Key_YZ { std::uint8_t Pad00[0x4b]; std::uint8_t Force; };
struct Group_Record_YZ { void* Type; std::uint32_t Value; std::uint32_t Padding; };
static_assert(offsetof(Target_Kind_YZ,Kind)==0x34);
static_assert(offsetof(Target_Value_YZ,Type)==0x28);
static_assert(offsetof(Group_Key_YZ,Force)==0x4b);
static_assert(offsetof(Group_Record_YZ,Type)==0);
static_assert(offsetof(Group_Record_YZ,Value)==8);
static_assert(sizeof(Group_Record_YZ)==16);
struct Save_Small_YZ {
    std::uint8_t Pad00[0x30]; std::uint8_t Identity[0x10];
    std::uint32_t Value; std::uint8_t Flag44; std::uint8_t Flag45;
    std::uint8_t Pad46[2]; void* ScriptValue;
};
static_assert(offsetof(Save_Small_YZ,Identity)==0x30);
static_assert(offsetof(Save_Small_YZ,Value)==0x40);
static_assert(offsetof(Save_Small_YZ,Flag44)==0x44);
static_assert(offsetof(Save_Small_YZ,Flag45)==0x45);
static_assert(offsetof(Save_Small_YZ,ScriptValue)==0x48);
struct Save_Large_YZ {
    std::uint8_t Pad00[0x30]; std::uint8_t Identity[0x10]; void* ScriptValue;
    std::uint8_t Pad48[8]; game_stl::Vector<std::uint32_t> Values;
    std::uint32_t X,Y,Z,Value74,Value78,Value7C,Value80;
    std::uint8_t Flag84;
};
static_assert(offsetof(Save_Large_YZ,Identity)==0x30);
static_assert(offsetof(Save_Large_YZ,ScriptValue)==0x40);
static_assert(offsetof(Save_Large_YZ,Values)==0x50);
static_assert(offsetof(Save_Large_YZ,X)==0x68);
static_assert(offsetof(Save_Large_YZ,Y)==0x6c);
static_assert(offsetof(Save_Large_YZ,Z)==0x70);
static_assert(offsetof(Save_Large_YZ,Value74)==0x74);
static_assert(offsetof(Save_Large_YZ,Value78)==0x78);
static_assert(offsetof(Save_Large_YZ,Value7C)==0x7c);
static_assert(offsetof(Save_Large_YZ,Value80)==0x80);
static_assert(offsetof(Save_Large_YZ,Flag84)==0x84);
struct Particle_Type_YZ {
    std::uint8_t Pad00[0x418]; std::uint32_t Kind;
    std::uint8_t Pad41C[0x454]; std::int32_t IndicesPerParticle;
    std::uint8_t Pad874[8]; std::uint8_t Sort;
};
static_assert(offsetof(Particle_Type_YZ,Kind)==0x418);
static_assert(offsetof(Particle_Type_YZ,IndicesPerParticle)==0x870);
static_assert(offsetof(Particle_Type_YZ,Sort)==0x87c);
struct Particle_Record_YZ { std::uint8_t Data[0x1c]; };
struct Particle_YZ {
    std::uint8_t Pad00[0xf8]; std::int32_t Active; std::uint8_t PadFC[4]; void* Owner;
    std::uint8_t Pad108[0x10]; Particle_Type_YZ* Type;
    std::uint8_t Pad120[0xd4]; std::int32_t Count;
    std::uint8_t Pad1F8[0x70]; std::uint8_t Cached; std::uint8_t Pad269[7];
    game_stl::Vector<Particle_Record_YZ> Particles;
    std::uint8_t Pad288[0x18]; float Detail; std::uint8_t Pad2A4[4];
    game_stl::Vector<std::uint64_t> Indices;
    std::uint8_t Pad2C0[4]; std::int32_t IndexCount;
};
static_assert(offsetof(Particle_YZ,Active)==0xf8);
static_assert(offsetof(Particle_YZ,Owner)==0x100);
static_assert(offsetof(Particle_YZ,Type)==0x118);
static_assert(offsetof(Particle_YZ,Count)==0x1f4);
static_assert(offsetof(Particle_YZ,Cached)==0x268);
static_assert(offsetof(Particle_YZ,Particles)==0x270);
static_assert(offsetof(Particle_YZ,Detail)==0x2a0);
static_assert(offsetof(Particle_YZ,Indices)==0x2a8);
static_assert(offsetof(Particle_YZ,IndexCount)==0x2c4);
struct Player_YZ { std::uint8_t Pad00[0x360]; void* Object; };
struct Object_List_YZ { std::uint8_t Pad00[8]; void** Data; std::int32_t Count; };
struct Label_Behavior_YZ { std::uint8_t Pad00[0x38]; void* State; };
static_assert(offsetof(Player_YZ,Object)==0x360);
static_assert(offsetof(Object_List_YZ,Data)==8);
static_assert(offsetof(Object_List_YZ,Count)==0x10);
static_assert(offsetof(Label_Behavior_YZ,State)==0x38);
struct Text_Node_YZ {
    Text_Node_YZ* Next; Text_Node_YZ* Previous; game_stl::WString Text;
    float Position[3]; float Reserved; float Elapsed; std::uint32_t Frame;
    void* Component;
};
static_assert(sizeof(Text_Node_YZ)==0x50);
static_assert(offsetof(Text_Node_YZ,Text)==0x10);
static_assert(offsetof(Text_Node_YZ,Position)==0x30);
static_assert(offsetof(Text_Node_YZ,Reserved)==0x3c);
static_assert(offsetof(Text_Node_YZ,Elapsed)==0x40);
static_assert(offsetof(Text_Node_YZ,Frame)==0x44);
static_assert(offsetof(Text_Node_YZ,Component)==0x48);
struct Text_List_Owner_YZ { std::uint8_t Pad00[0x2af8]; Text_Node_YZ* Head; std::uint64_t Count; };
static_assert(offsetof(Text_List_Owner_YZ,Head)==0x2af8);
static_assert(offsetof(Text_List_Owner_YZ,Count)==0x2b00);
struct Mode_Frame_YZ { std::uint8_t Pad00[0x10]; std::uint32_t Frame; };
static_assert(offsetof(Mode_Frame_YZ,Frame)==0x10);
struct Render_Record_YZ {
    void* Model; std::uint16_t Flags; std::uint8_t Active; std::uint8_t Pad0B;
    std::uint32_t State; std::uint64_t Value; std::uint8_t Pad18[0x10];
    std::uint8_t Visible; std::uint8_t Tail[0x3f];
};
static_assert(sizeof(Render_Record_YZ)==0x68);
static_assert(offsetof(Render_Record_YZ,Model)==0);
static_assert(offsetof(Render_Record_YZ,Flags)==8);
static_assert(offsetof(Render_Record_YZ,Active)==0xa);
static_assert(offsetof(Render_Record_YZ,State)==0xc);
static_assert(offsetof(Render_Record_YZ,Value)==0x10);
static_assert(offsetof(Render_Record_YZ,Visible)==0x28);
struct Render_Owner_YZ {
    std::uint8_t Pad00[0xfc8]; void* Display;
    std::uint8_t PadFD0[0x12b8]; Render_Record_YZ Records[10];
    std::uint8_t Loaded;
};
static_assert(offsetof(Render_Owner_YZ,Display)==0xfc8);
static_assert(offsetof(Render_Owner_YZ,Records)==0x2288);
static_assert(offsetof(Render_Owner_YZ,Loaded)==0x2698);
struct Screen_Text_YZ {
    void* Component; float Duration; std::uint8_t Pad0C[4];
    game_stl::String Key; game_stl::WString Text; std::uint32_t State;
    std::int32_t Clock; float Started; std::uint8_t Infinite,Hidden;
    std::uint8_t Pad5E[2]; float Color[4];
};
static_assert(sizeof(Screen_Text_YZ)==0x70);
static_assert(offsetof(Screen_Text_YZ,Component)==0);
static_assert(offsetof(Screen_Text_YZ,Duration)==8);
static_assert(offsetof(Screen_Text_YZ,Key)==0x10);
static_assert(offsetof(Screen_Text_YZ,Text)==0x30);
static_assert(offsetof(Screen_Text_YZ,State)==0x50);
static_assert(offsetof(Screen_Text_YZ,Clock)==0x54);
static_assert(offsetof(Screen_Text_YZ,Started)==0x58);
static_assert(offsetof(Screen_Text_YZ,Infinite)==0x5c);
static_assert(offsetof(Screen_Text_YZ,Hidden)==0x5d);
static_assert(offsetof(Screen_Text_YZ,Color)==0x60);
struct Screen_Text_Owner_YZ { std::uint8_t Pad00[0x1168]; Pointer_Vector_YZ Texts; };
static_assert(offsetof(Screen_Text_Owner_YZ,Texts)==0x1168);
struct Quad_Vertex_YZ {
    float Position[3]; float Normal[3]; float UV[2];
    float UV1[2]; float UV2[2]; float UV3[2]; float Color[4]; float Tangent[2];
    std::uint8_t Tail[0x40];
};
static_assert(sizeof(Quad_Vertex_YZ)==0x90);
static_assert(offsetof(Quad_Vertex_YZ,Position)==0);
static_assert(offsetof(Quad_Vertex_YZ,Normal)==0xc);
static_assert(offsetof(Quad_Vertex_YZ,UV)==0x18);
static_assert(offsetof(Quad_Vertex_YZ,UV1)==0x20);
static_assert(offsetof(Quad_Vertex_YZ,UV2)==0x28);
static_assert(offsetof(Quad_Vertex_YZ,UV3)==0x30);
static_assert(offsetof(Quad_Vertex_YZ,Color)==0x38);
static_assert(offsetof(Quad_Vertex_YZ,Tangent)==0x48);
struct Mesh_Name_YZ { std::uint8_t Pad00[0xc8]; game_stl::String Name; };
static_assert(offsetof(Mesh_Name_YZ,Name)==0xc8);
struct Mode_Id_YZ { std::uint8_t Pad00[0xc]; std::int32_t Id; };
static_assert(offsetof(Mode_Id_YZ,Id)==0xc);
struct Script_Thread_YZ {
    void* State; void* Argument; game_stl::String Name; std::int32_t Count;
    std::uint8_t Flag; std::uint8_t Pad35[3]; void* Result;
};
static_assert(sizeof(Script_Thread_YZ)==0x40);
static_assert(offsetof(Script_Thread_YZ,State)==0);
static_assert(offsetof(Script_Thread_YZ,Argument)==8);
static_assert(offsetof(Script_Thread_YZ,Name)==0x10);
static_assert(offsetof(Script_Thread_YZ,Count)==0x30);
static_assert(offsetof(Script_Thread_YZ,Flag)==0x34);
static_assert(offsetof(Script_Thread_YZ,Result)==0x38);
struct Script_YZ { std::uint8_t Pad00[0x40]; game_stl::Vector<Script_Thread_YZ> Threads; std::uint8_t Pad58[0xc9]; std::uint8_t Shutdown; };
static_assert(offsetof(Script_YZ,Threads)==0x40);
static_assert(offsetof(Script_YZ,Shutdown)==0x121);
struct Type_Link_YZ { void* Type; Type_Link_YZ* Next; };
static_assert(offsetof(Type_Link_YZ,Next)==8);
struct Lua_Bool_YZ { std::uint8_t Pad00[0x10]; std::uint8_t Value; };
static_assert(offsetof(Lua_Bool_YZ,Value)==0x10);
void Release_YZ(void* p) { if(p) Slot_YZ<void(*)(void*)>(p,1)(p); }
void Addref_YZ(void* p) { if(p) Slot_YZ<void(*)(void*)>(p,0)(p); }
void Clear_Thread_YZ(Script_YZ* s,std::int32_t index) {
    Script_Thread_YZ empty; empty.State=nullptr; empty.Argument=nullptr;
    empty.Name.Pointer=nullptr; empty.Name.Size=0; empty.Name.Capacity=15;
    empty.Count=0; empty.Flag=0; empty.Result=nullptr;
    auto* entry=&s->Threads.First[index];
    entry->State=nullptr;
    if(entry->Argument) { Release_YZ(entry->Argument); entry->Argument=nullptr; }
    leaf::Move_Assign_String_KX_Entry(&entry->Name,&empty.Name);
    entry->Count=empty.Count; entry->Flag=empty.Flag;
    void* result=empty.Result;
    if(entry->Result!=result) { Release_YZ(entry->Result); entry->Result=result; Addref_YZ(result); }
    Release_YZ(result); game_stl::Tidy(&empty.Name);
}
struct View_YZ { std::uint8_t Pad00[0x30]; float Near,Far; std::uint8_t Tail[0x2d8]; };
static_assert(sizeof(View_YZ)==0x310);
static_assert(offsetof(View_YZ,Near)==0x30);
static_assert(offsetof(View_YZ,Far)==0x34);
struct Render_Descriptor_YZ { View_YZ* View; std::uint8_t Pad08[0x14]; std::uint32_t Flags; };
static_assert(offsetof(Render_Descriptor_YZ,View)==0);
static_assert(offsetof(Render_Descriptor_YZ,Flags)==0x1c);
struct Cached_List_Node_YZ { std::uint8_t Pad00[8]; Cached_List_Node_YZ* Next; std::uint8_t Pad10[8]; void* ObjectAnchor; };
static_assert(offsetof(Cached_List_Node_YZ,Next)==8);
static_assert(offsetof(Cached_List_Node_YZ,ObjectAnchor)==0x18);
struct Track_YZ { std::uint8_t Pad00[0x10]; std::uint8_t Anchor; std::uint8_t Pad11[0x12f]; std::uint8_t Active; };
static_assert(offsetof(Track_YZ,Anchor)==0x10);
static_assert(offsetof(Track_YZ,Active)==0x140);
// List view begins at the sentinel, eight bytes after its vtable.
struct Track_Cache_YZ { void* SentinelNext; Cached_List_Node_YZ* Head; std::uint8_t Pad10[0x18]; std::uint32_t Count,Version; std::int32_t Index; std::uint8_t Pad34[4]; Cached_List_Node_YZ* Current; };
static_assert(sizeof(Track_Cache_YZ)==0x40);
static_assert(offsetof(Track_Cache_YZ,SentinelNext)==0);
static_assert(offsetof(Track_Cache_YZ,Head)==8);
static_assert(offsetof(Track_Cache_YZ,Count)==0x28);
static_assert(offsetof(Track_Cache_YZ,Version)==0x2c);
static_assert(offsetof(Track_Cache_YZ,Index)==0x30);
static_assert(offsetof(Track_Cache_YZ,Current)==0x38);
struct Terrain_Track_Owner_YZ { std::uint8_t Pad00[0x178]; Track_Cache_YZ Tracks; void* DynamicVtable; Track_Cache_YZ DynamicTracks; };
static_assert(offsetof(Terrain_Track_Owner_YZ,Tracks)==0x178);
static_assert(offsetof(Terrain_Track_Owner_YZ,DynamicTracks)==0x1c0);
struct Decoration_Batch_YZ { void** First; void** Last; void** End; std::int32_t Vertices,Indices,VertexBuffer,VertexOffset,IndexBuffer,IndexOffset; };
static_assert(sizeof(Decoration_Batch_YZ)==0x30);
static_assert(offsetof(Decoration_Batch_YZ,First)==0);
static_assert(offsetof(Decoration_Batch_YZ,Last)==8);
static_assert(offsetof(Decoration_Batch_YZ,Vertices)==0x18);
static_assert(offsetof(Decoration_Batch_YZ,Indices)==0x1c);
static_assert(offsetof(Decoration_Batch_YZ,VertexBuffer)==0x20);
static_assert(offsetof(Decoration_Batch_YZ,VertexOffset)==0x24);
static_assert(offsetof(Decoration_Batch_YZ,IndexBuffer)==0x28);
static_assert(offsetof(Decoration_Batch_YZ,IndexOffset)==0x2c);
struct Decoration_YZ {
    std::uint8_t Pad00[8]; Terrain_Track_Owner_YZ* Terrain;
    std::uint8_t Pad10[0xf8]; void* Renderer;
    std::uint8_t Pad110[0x10]; game_stl::Vector<void*> Meshes;
    std::uint8_t Pad138[0x18]; Decoration_Batch_YZ Batches[14];
};
static_assert(offsetof(Decoration_YZ,Terrain)==8);
static_assert(offsetof(Decoration_YZ,Renderer)==0x108);
static_assert(offsetof(Decoration_YZ,Meshes)==0x120);
static_assert(offsetof(Decoration_YZ,Batches)==0x150);
struct Decoration_Task_YZ { std::uint8_t Pad00[0x68]; Decoration_YZ* Terrain; std::int32_t Mode; };
static_assert(offsetof(Decoration_Task_YZ,Terrain)==0x68);
static_assert(offsetof(Decoration_Task_YZ,Mode)==0x70);
Track_YZ* Track_At_YZ(Track_Cache_YZ* list,std::int32_t i) {
    if(i==list->Index+1) { list->Index=i; list->Current=list->Current->Next; }
    else if(i!=list->Index) {
        list->Current=list->Head; list->Index=0;
        for(std::int32_t j=0;j<i;++j) { list->Current=list->Current->Next; ++list->Index; }
    }
    void* anchor=list->Current->ObjectAnchor;
    return anchor?reinterpret_cast<Track_YZ*>(static_cast<std::uint8_t*>(anchor)-offsetof(Track_YZ,Anchor)):nullptr;
}
}
namespace leaf {
void Update_Fleet_Summary_YZ(void* self,std::int32_t frame) {
    if(!*reimpl::at<std::uint8_t>(0x140a62568) || !self) return;
    // signature from call site 0x1401154c0: rcx and entry edx are defined.
    if(Slot_YZ<std::int32_t(*)(void*,std::int32_t)>(self,28)(self,frame)) {
        Close_Fleet_Chart_Dialog(); return;
    }
    const auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)-*reimpl::at<std::uint32_t>(0x140a6256c));
    if(elapsed>=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) {
        *reimpl::at<std::int32_t>(0x140a6256c)=frame;
        Populate_Fleet_Summary_YT(self);
    }
}
REIMPL_REPLACE(0x1401154a0,leaf::Update_Fleet_Summary_YZ);

std::uintptr_t Set_Corruption_Model_YZ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    (void)pass_rdx;(void)pass_r8;(void)pass_r9;
    return engine::ui::Initialize_Corruption_Model(self);
}
REIMPL_REPLACE(0x1402fa810,leaf::Set_Corruption_Model_YZ);

float Get_Type_Minimum_Extent_YZ(void* self) {
    auto* s=static_cast<Type_Size_YZ*>(self);
    if(s->Cached!=0.0f) return s->Cached;
    void* model=Get_Type_Model_YP(self,Current_Mode_YZ(),nullptr);
    if(!model) return 0.0f;
    Bounds_YZ bounds;
    // signature from call site 0x140372f2b: rcx model, rdx stack bounds.
    Slot_YZ<void(*)(void*,Bounds_YZ*)>(model,11)(model,&bounds);
    return -static_cast<float>(std::fabs(static_cast<double>(bounds.Maximum[0])))*s->Scale;
}
REIMPL_REPLACE(0x140372ec0,leaf::Get_Type_Minimum_Extent_YZ);

float Get_Type_Footprint_YZ(void* self) {
    auto* s=static_cast<Type_Size_YZ*>(self);
    void* model=Get_Type_Model_YP(self,Current_Mode_YZ(),nullptr);
    if(!model) return 0.0f;
    Bounds_YZ bounds;
    // signature from call site 0x140373ba4: rcx model, rdx stack bounds.
    Slot_YZ<void(*)(void*,Bounds_YZ*)>(model,11)(model,&bounds);
    const float a=static_cast<float>(std::fabs(static_cast<double>(bounds.Maximum[0])));
    const float b=static_cast<float>(std::fabs(static_cast<double>(bounds.Maximum[1])));
    float extent=(a>b?a:b)*2.0f/20.0f; // MAXSS chooses its source for NaN/equality.
    float override_radius=s->Radius;
    if(!(override_radius>0.0f)) override_radius=s->AlternateRadius;
    if(override_radius>0.0f) extent=override_radius*2.0f/20.0f;
    return s->Scale*extent;
}
REIMPL_REPLACE(0x140373b50,leaf::Get_Type_Footprint_YZ);

bool Reload_Changed_Radar_YZ(void* self) {
    auto* s=static_cast<Radar_YZ*>(self);
    FileClass file(s->Filename.c_str());
    if(file.FileClass::Open(0,false)) {
        const auto stamp=file.FileClass::Get_Date_Time();
        file.FileClass::Close();
        if(stamp!=s->Timestamp) {
            if(!Load_Radar_Database_YU(self,&s->Filename,1))return false;
            Configure_Radar_Map_WJ(self,s->Mode,s->Index,s->Reference);
            Update_Minimap_WF(s->Minimap,true);
        }
    }
    return true;
}
REIMPL_REPLACE(0x140356960,leaf::Reload_Changed_Radar_YZ);

void Add_Ability_Target_YZ(void* self,void* object) {
    auto* s=static_cast<Ability_Owner_YZ*>(self);
    if(s->Id==0x3fffff) return;
    auto* mode=*engine::modes::Manager_Field<Mode_YZ*,0x38>();
    void* target=::collision::Find_Object_By_Id(mode->Objects,s->Id);
    if(!target) return;
    bool found=false;
    const auto count=s->Targets.Count;
    for(std::int32_t i=0;i<count;++i) if(s->Targets.Data[i]==target) { found=true; break; }
    if(!found) Append_Pointer_YZ(&s->Targets,target);
    Toggle_Selected_Ability_YJ(self,0x37,0x37);
    // signature from call site 0x1402e7fb8: rcx object, edx/r8d zero.
    if(!s->Disabled) Slot_YZ<void(*)(void*,std::uint32_t,std::uint32_t)>(object,93)(object,0,0);
}
REIMPL_REPLACE(0x1402e7ed0,leaf::Add_Ability_Target_YZ);

void* Create_Target_Group_YZ(void* self,void* target,void* groups) {
    auto* value=static_cast<Target_Value_YZ*>(Get_Target_Child_Value_UB(target));
    const auto kind=value->Type->Kind;
    auto* records=static_cast<game_stl::Vector<Group_Record_YZ>*>(Collect_Group_Objects_UN(groups,self));
    if(records->Last==records->First) {
        auto* other=static_cast<game_stl::Vector<Group_Record_YZ>*>(Collect_Key_Groups_TL(groups,self));
        if(other->First==other->Last && !static_cast<Group_Key_YZ*>(self)->Force) return nullptr;
    }
    void* result=nullptr;
    using Create=void*(*)(void*,void*);
    if(kind==0) result=reimpl::original<Create>(0x1406cd360)(self,target);
    else if(kind==2) result=reimpl::original<Create>(0x1406e6640)(self,target);
    else if(kind==1) result=reimpl::original<Create>(0x1406eaa20)(self,target);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(records->Last-records->First);++i)
        Append_Type_And_Value_YK(result,records->First[i].Type,records->First[i].Value);
    return result;
}
REIMPL_REPLACE(0x14066fb30,leaf::Create_Target_Group_YZ);

std::uint8_t Save_Small_Script_State_YZ(void* self,void* script,void* writer) {
    auto* s=static_cast<Save_Small_YZ*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t ok=w->Begin_Chunk(0);
    ok &= Write_Chunk_With_Callback(self,script,writer); ok &= static_cast<std::uint8_t>(w->End_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Chunk(1));
    void* identity=s?&s->Identity:nullptr;
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(2)); ok &= static_cast<std::uint8_t>(w->Write(&identity,8,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3)); ok &= static_cast<std::uint8_t>(w->Write(&s->Value,4,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(4)); ok &= static_cast<std::uint8_t>(w->Write(&s->Flag44,1,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(5)); ok &= static_cast<std::uint8_t>(w->Write(&s->Flag45,1,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->End_Chunk()); ok &= static_cast<std::uint8_t>(w->Begin_Chunk(6));
    ok &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,s->ScriptValue,script));
    ok &= static_cast<std::uint8_t>(w->End_Chunk()); return ok;
}
REIMPL_REPLACE(0x1406a1b90,leaf::Save_Small_Script_State_YZ);

std::uint8_t Save_Large_Script_State_YZ(void* self,void* script,void* writer) {
    auto* s=static_cast<Save_Large_YZ*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t ok=w->Begin_Chunk(0);
    ok &= Write_Chunk_With_Callback(self,script,writer); ok &= static_cast<std::uint8_t>(w->End_Chunk()); ok &= static_cast<std::uint8_t>(w->Begin_Chunk(1));
    void* identity=s?&s->Identity:nullptr;
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(2)); ok &= static_cast<std::uint8_t>(w->Write(&identity,8,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(4));
    ok &= static_cast<std::uint8_t>(w->Write(&s->X,4,nullptr)); ok &= static_cast<std::uint8_t>(w->Write(&s->Y,4,nullptr)); ok &= static_cast<std::uint8_t>(w->Write(&s->Z,4,nullptr));
    ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(5)); ok &= static_cast<std::uint8_t>(w->Write(&s->Value78,4,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(6)); ok &= static_cast<std::uint8_t>(w->Write(&s->Value74,4,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(12)); ok &= static_cast<std::uint8_t>(w->Write(&s->Value7C,4,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(10)); ok &= static_cast<std::uint8_t>(w->Write(&s->Value80,4,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(11)); ok &= static_cast<std::uint8_t>(w->Write(&s->Flag84,1,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->End_Chunk());
    const auto count=static_cast<std::uint32_t>(s->Values.Last-s->Values.First);
    std::uint8_t values_ok=static_cast<std::uint8_t>(w->Begin_Chunk(3))&1;
    for(std::uint32_t i=0;i<count;++i) {
        values_ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3)); values_ok &= static_cast<std::uint8_t>(w->Write(s->Values.First+i,4,nullptr)); values_ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    }
    values_ok &= static_cast<std::uint8_t>(w->End_Chunk());
    ok &= values_ok; ok &= static_cast<std::uint8_t>(w->Begin_Chunk(9));
    ok &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,s->ScriptValue,script));
    ok &= static_cast<std::uint8_t>(w->End_Chunk()); return ok;
}
REIMPL_REPLACE(0x140723e70,leaf::Save_Large_Script_State_YZ);

void Refresh_Planet_Conflict_Labels_YZ() {
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(engine::ai::Galactic_Perception_Shared().Active.Last-engine::ai::Galactic_Perception_Shared().Active.First);++i)
        Rebuild_Planet_Travel_Weights_TT((engine::ai::Galactic_Perception_Shared().Active.First)[i]);
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(engine::ai::Galactic_Perception_Shared().Inactive.Last-engine::ai::Galactic_Perception_Shared().Inactive.First);++i)
        Rebuild_Planet_Travel_Weights_TT((engine::ai::Galactic_Perception_Shared().Inactive.First)[i]);
    auto* mode=static_cast<Mode_YZ*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    if(!mode) return;
    float origin[3]={0,0,0};
    auto* objects=static_cast<Object_List_YZ*>(Filter_Objects_KX(mode->Objects,3,-1,-1,origin,0.0f,INT32_MAX,-1));
    if(!objects) return;
    for(std::int32_t i=0;i<objects->Count;++i) {
        void* object=objects->Data[i]; Update_Object_Text_WK(object);
        // signature from call site 0x1404e47ab: rcx object, edx 3, rax used.
        void* behavior=Slot_YZ<void*(*)(void*,std::uint32_t)>(object,2)(object,3);
        Apply_Planet_Label_Color_RH(behavior,object,0);
    }
    for(std::int32_t i=0;i<static_cast<std::int32_t>(*::players::Primary_Field<void**, 0x8>()-*::players::Primary_Field<void**>());++i) {
        auto* player=::players::Native_Index_Lookup<Player_YZ*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
        if(player->Object) {
            auto* behavior=static_cast<Label_Behavior_YZ*>(Find_Current_Global_Child_ST(player->Object,0));
            Evaluate_Force_Conflicts_YR(behavior->State);
        }
    }
}
REIMPL_REPLACE(0x1404e4670,leaf::Refresh_Planet_Conflict_Labels_YZ);

std::uint32_t Add_Positioned_Text_YZ(void* self,const void* text,const float* position) {
    const auto* source=static_cast<const game_stl::WString*>(text);
    if(!source->Size) return 0;
    game_stl::WString copy; copy.Pointer=nullptr; copy.Size=0; copy.Capacity=7;
    Assign_Wide_Text_TC(&copy,L"",0);
    Assign_Wide_Text_TC(&copy,source->c_str(),source->Size);
    const auto* mode=*engine::modes::Manager_Field<Mode_Frame_YZ*,0x38>();
    const auto frame=mode?mode->Frame:0;
    bool success=false;
    void* component_source=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x37d));
    if(component_source) {
        void* component=Clone_Component_YP(component_source,0,nullptr,nullptr);
        if(component) {
            // signature from call site 0x1402de4f2: rcx component, rdx text,
            // r8b true, r9d zero; no return read.
            Slot_YZ<void(*)(void*,const void*,std::uint8_t,std::uint32_t)>(component,41)(component,text,1,0);
            auto* s=static_cast<Text_List_Owner_YZ*>(self);
            Text_Node_YZ* head=s->Head;
            if(s->Count==0x333333333333333) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
            auto* node=static_cast<Text_Node_YZ*>(game_stl::Game_New(0x50));
            node->Text.Pointer=nullptr; node->Text.Size=0; node->Text.Capacity=0;
            const auto size=copy.Size;
            std::uint64_t capacity=7;
            if(size<8) std::memcpy(node->Text.Buffer,copy.c_str(),16);
            else {
                capacity=size|7;
                if(capacity>0x7ffffffffffffffe) capacity=0x7ffffffffffffffe;
                node->Text.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&node->Text,capacity+1));
                std::memmove(node->Text.Pointer,copy.c_str(),size*2+2);
            }
            node->Text.Size=size; node->Text.Capacity=capacity;
            node->Frame=frame; node->Component=component;
            node->Position[0]=position[0]; node->Position[1]=position[1]; node->Position[2]=position[2];
            node->Reserved=0; node->Elapsed=0;
            ++s->Count; node->Next=head; node->Previous=head->Previous;
            head->Previous=node; node->Previous->Next=node; success=true;
        }
    }
    game_stl::Tidy(&copy); return success?1u:0u;
}
REIMPL_REPLACE(0x1402de390,leaf::Add_Positioned_Text_YZ);

void Load_Ten_Render_Models_YZ(void* self,const char* filename) {
    auto* s=static_cast<Render_Owner_YZ*>(self);
    if(s->Loaded) Clear_Ten_Render_Records_OS(self);
    for(auto& record:s->Records) {
        record.Flags=0; record.Value=0; record.Visible=0; record.Active=0; record.State=0;
    }
    void* model=Load_Model_Animations_YP(filename,nullptr);
    if(!model) return;
    if(s->Records[0].Model!=model) {
        if(s->Records[0].Model) Slot_YZ<void(*)(void*)>(s->Records[0].Model,1)(s->Records[0].Model);
        s->Records[0].Model=model;
        // signature from call site 0x1402fad69: rcx new model only.
        Slot_YZ<void(*)(void*)>(model,0)(model);
    }
    for(std::size_t i=1;i<10;++i) {
        // signature from call site 0x1402fad88: rcx source, edx zero; rax result.
        void* clone=Slot_YZ<void*(*)(void*,std::uint32_t)>(model,4)(model,0);
        auto& record=s->Records[i];
        if(record.Model!=clone) {
            if(record.Model) Slot_YZ<void(*)(void*)>(record.Model,1)(record.Model);
            record.Model=clone;
            if(clone) Slot_YZ<void(*)(void*)>(clone,0)(clone);
        }
    }
    for(auto& record:s->Records) {
        Set_Flag_Pair(record.Model,1);
        leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(record.Model)),0);
        const float time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        Set_Model_Animation_State_RO(record.Model,0,0,1,0.0f,1.0f,time,0);
        // signature from call site 0x1402fae4a: rcx display, rdx model.
        if(s->Display) Slot_YZ<void(*)(void*,void*)>(s->Display,5)(s->Display,record.Model);
    }
    s->Loaded=1;
}
REIMPL_REPLACE(0x1402fab80,leaf::Load_Ten_Render_Models_YZ);

void Add_Screen_Text_YZ(void* self,const void* text,const char* key,float duration,std::int32_t clock,std::uint8_t hidden,const float* color) {
    if(!text) return;
    auto* item=static_cast<Screen_Text_YZ*>(game_stl::Game_New(0x70));
    if(item) {
        item->Key.Pointer=nullptr; item->Key.Size=0; item->Key.Capacity=15;
        item->Text.Pointer=nullptr; item->Text.Size=0; item->Text.Capacity=7;
        Float4_Set_One(item->Color);
    }
    item->Component=Clone_Component_YP(reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x20d)),0,nullptr,nullptr);
    item->Duration=duration; item->Infinite=duration==-1.0f; item->Hidden=hidden;
    // TextComponentClass/TextButtonComponentClass slot 41: 140352250/140351d50.
    if(!hidden) Slot_YZ<void(*)(void*,const void*,std::uint8_t,std::uint32_t)>(item->Component,41)(item->Component,text,1,0);
    const auto* source=static_cast<const game_stl::WString*>(text);
    if(&item->Text!=text) Assign_Wide_Text_TC(&item->Text,source->c_str(),source->Size);
    Assign_String_TA(&item->Key,key,std::strlen(key));
    item->Clock=clock; item->State=0;
    std::memcpy(item->Color,color,16);
    // TextComponentClass slot 37 (140354a90) and TextButtonComponentClass
    // slot 37 (140354a60) both forward byte RGBA to 1401f9470.
    Slot_YZ<void(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint8_t,std::uint8_t)>(item->Component,37)(
        item->Component,static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(color[0]*255.0f))),
        static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(color[1]*255.0f))),
        static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(color[2]*255.0f))),255,1);
    if(clock==0) {
        const auto now=engine::timing::Clock_Ticks();
        item->Started=static_cast<float>(now-engine::timing::Clock_Origin())/1000.0f;
    } else item->Started=0;
    Append_Pointer_YZ(&static_cast<Screen_Text_Owner_YZ*>(self)->Texts,item);
    Debug_Printf_RZ("SCREEN TEXT - %s\n",key);
}
REIMPL_REPLACE(0x1402dfd10,leaf::Add_Screen_Text_YZ);

void Open_Income_Summary_YZ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    if(*reimpl::at<std::uint8_t>(0x140a62558)==1 || !self) return;
    // signature from call site 0x14010f5c9: entry integer parameters forwarded.
    if(Slot_YZ<std::int32_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(self,28)(self,pass_rdx,pass_r8,pass_r9)) return;
    auto make=[](std::uintptr_t address,std::uint64_t length) {
        game_stl::String name;
        name.Pointer=static_cast<char*>(game_stl::Game_New(32)); name.Size=length; name.Capacity=31;
        std::memcpy(name.Pointer,reimpl::at<const char>(address),static_cast<std::size_t>(length)+1);
        return name;
    };
    void* manager=engine::ui::Primary_GUI_Field<void,0>();
    auto name=make(0x1408182c0,26);
    *reimpl::at<std::uint32_t>(0x140a12228)=Create_Named_Dialog_UZ(manager,&name,reimpl::at<void>(0x14010fd30),0,1,1.0f,1);
    game_stl::Tidy(&name);
    name=make(0x1407ffb28,23);
    Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),0);
    game_stl::Tidy(&name);
    *reimpl::at<std::int32_t>(0x140a62360)=1; *reimpl::at<std::int32_t>(0x140a62560)=0;
    Populate_Income_Summary_YT(self); *reimpl::at<std::uint8_t>(0x140a62558)=1;
    auto set=[&](std::uintptr_t address,std::uint64_t length,std::int32_t value,bool checked,bool assign) {
        if(assign) { name.Pointer=nullptr; name.Size=0; name.Capacity=15; Assign_String_TA(&name,reimpl::at<const char>(address),length); }
        else name=make(address,length);
        if(checked) Dispatch_Gadget_Flag21_BS(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),static_cast<std::uint8_t>(value));
        else engine::ui::Set_Named_Listbox_Visible_Count(manager,*reimpl::at<std::int32_t>(0x140a12228),&name,value);
        game_stl::Tidy(&name);
    };
    set(0x1408056e0,19,1,false,false); set(0x1408056f8,20,1,false,false);
    set(0x140805710,19,1,false,false); set(0x140805728,24,1,false,false);
    set(0x140805728,24,1,true,false); set(0x1408182e0,20,2,false,false);
    set(0x1408182f8,16,2,false,true); set(0x140818310,17,2,false,true); set(0x140818310,17,1,true,true);
    if((*engine::modes::Manager_Field<Mode_Id_YZ*,0x38>())->Id==0) {
        if(!*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()) { *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=1; *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0; }
        *engine::ui::Panel_Phase_Field<std::int32_t>()=3;
    }
}
REIMPL_REPLACE(0x14010f5a0,leaf::Open_Income_Summary_YZ);

void Resume_Script_Threads_YZ(void* self) {
    engine::simulation::Work_Profile::Span scope(engine::simulation::Work_Profile::Scripts);
    auto* s=static_cast<Script_YZ*>(self);
    // All indirect calls here use the LuaVar addref/release slots (0/1),
    // or slot 4 at 140247c87, signature from call site: rcx only, rax type chain.
    if(!s->Shutdown) {
        for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Threads.Last-s->Threads.First);++i) {
            if(!s->Threads.First[i].State) continue;
            Push_Script_Value_WF(s->Threads.First[i].State,s->Threads.First[i].Argument);
            bool have_result=false;
            if(s->Threads.First[i].Result) {
                have_result=true; Push_Script_Value_WF(s->Threads.First[i].State,s->Threads.First[i].Result);
                auto* entry=&s->Threads.First[i];
                if(entry->Result) { Release_YZ(entry->Result); entry->Result=nullptr; }
            }
            void* state=s->Threads.First[i].State;
            const auto status=leaf::lua_resume_with_error_handler_api(static_cast<lua50::lua_State*>(state),have_result?1:0,s->Threads.First[i].Count);
            if(status) {
                Report_Lua_Errors_WC(s->Threads.First[i].State);
                engine::lua::Remove_Thread_Root(self,s->Threads.First[i].State);
                Clear_Thread_YZ(s,i); continue;
            }
            void* value=Read_Lua_Value_YJ(s->Threads.First[i].State,0,1,0);
            void* bool_value=nullptr;
            if(value) {
                Addref_YZ(value);
                auto* type=Slot_YZ<Type_Link_YZ*(*)(void*)>(value,4)(value);
                for(;type;type=type->Next) {
                    if(engine::lua::Type_Matches(type,0x140a157b0)) { Addref_YZ(value); bool_value=value; break; }
                }
            }
            if(!bool_value || !static_cast<Lua_Bool_YZ*>(bool_value)->Value) {
                engine::lua::Remove_Thread_Root(self,s->Threads.First[i].State);
                Clear_Thread_YZ(s,i);
            }
            const bool shutdown=s->Shutdown!=0;
            Release_YZ(bool_value); Release_YZ(value);
            if(shutdown) break;
        }
        if(!s->Shutdown) return;
    }
    Shutdown_Script_YQ(self);
}
REIMPL_REPLACE(0x140247a90,leaf::Resume_Script_Threads_YZ);

void Draw_Terrain_Decorations_YZ(void* self,void* descriptor) {
    auto* s=static_cast<Decoration_Task_YZ*>(self); auto* d=static_cast<Render_Descriptor_YZ*>(descriptor);
    if(s->Mode==2){engine::graphics::Draw_Terrain_Ribbon_Task(self,descriptor);return;}
    if(s->Mode==1){engine::graphics::Draw_Terrain_Decal_Task(self,descriptor);return;}
    const std::uint32_t identity[12]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};
    Set_Matrix_And_Enable_SQ(identity);
    if(s->Mode==0) { Draw_Queued_Batches_UM(s->Terrain,reinterpret_cast<void**>(descriptor)); return; }
    if(s->Mode==3||s->Mode==5){engine::graphics::Draw_Terrain_Spline_Task(self,descriptor);return;}
    if(s->Mode==4){engine::graphics::Draw_Terrain_Overlay_Task(self,descriptor);return;}
    throw std::invalid_argument("Unknown terrain decoration draw mode");
}
REIMPL_REPLACE(0x1401946f0,leaf::Draw_Terrain_Decorations_YZ);
}

namespace leaf {
void* Construct_Terrain_YZ(void* self) {return ::new(self) engine::graphics::Terrain_Source(engine::graphics::Terrain_Material_Textures());}
REIMPL_REPLACE(0x140130b60,leaf::Construct_Terrain_YZ);
}

namespace {
struct Ability_UI_YZ {
 std::uint8_t Pad00[0xfc0]; void* Camera; std::uint8_t PadFC8[0x38]; float TextScale,Unused1004,ScaleX,ScaleY;
 std::uint8_t Pad1010[0x1060]; void* PrimaryButton; void* SecondaryButton; void* PrimaryLabel; void* SecondaryLabel;
 std::int32_t PrimaryAbility,SecondaryAbility; void* Object; float Position[3]; std::uint8_t Visible; std::uint8_t Pad20AD[0x6f];
 std::int32_t Mode; std::uint8_t Pad2120[0xc]; float ScreenX,ScreenY;
};
#define ABILITY_FIELD_YZ(f,o) static_assert(offsetof(Ability_UI_YZ,f)==o)
ABILITY_FIELD_YZ(Camera,0xfc0); ABILITY_FIELD_YZ(TextScale,0x1000); ABILITY_FIELD_YZ(ScaleX,0x1008); ABILITY_FIELD_YZ(ScaleY,0x100c);
ABILITY_FIELD_YZ(PrimaryButton,0x2070); ABILITY_FIELD_YZ(SecondaryButton,0x2078); ABILITY_FIELD_YZ(PrimaryLabel,0x2080); ABILITY_FIELD_YZ(SecondaryLabel,0x2088);
ABILITY_FIELD_YZ(PrimaryAbility,0x2090); ABILITY_FIELD_YZ(SecondaryAbility,0x2094); ABILITY_FIELD_YZ(Object,0x2098); ABILITY_FIELD_YZ(Position,0x20a0); ABILITY_FIELD_YZ(Visible,0x20ac); ABILITY_FIELD_YZ(Mode,0x211c); ABILITY_FIELD_YZ(ScreenX,0x212c); ABILITY_FIELD_YZ(ScreenY,0x2130);
#undef ABILITY_FIELD_YZ
struct Text_Metrics_YZ { std::uint8_t Pad00[0x10]; std::int32_t Width; };
static_assert(offsetof(Text_Metrics_YZ,Width)==0x10);
struct Text_Result_YZ { std::uint8_t Pad00[8]; Text_Metrics_YZ* Metrics; };
static_assert(offsetof(Text_Result_YZ,Metrics)==8);
struct Label_Rect_YZ { std::uint8_t Pad00[0x14]; float Width; };
static_assert(offsetof(Label_Rect_YZ,Width)==0x14);
// All UI slots below use signatures from the call sites in 140307de0:
// 15: rcx,edx; 58: rcx,edx; 20: rcx,rdx,r8d; 30: rcx,xmm1,r8d;
// 41: rcx,rdx,r8b,r9d; 78: rcx,edx -> rax; 76/79: rcx -> rax;
// 72/73: rcx,rdx. Volatile residues from previous calls are not arguments.
std::int32_t Label_Width_YZ(void* label) {
 return Slot_YZ<Text_Result_YZ*(*)(void*,std::uint8_t)>(label,78)(label,1)->Metrics->Width;
}
void Size_Label_YZ(void* label,std::int32_t width,const float* half) {
 Slot_YZ<Label_Rect_YZ*(*)(void*)>(label,76)(label)->Width=static_cast<float>(width);
 Slot_YZ<Label_Rect_YZ*(*)(void*)>(label,79)(label)->Width=static_cast<float>(width);
 Slot_YZ<void(*)(void*,const float*)>(label,72)(label,half);
 Slot_YZ<void(*)(void*,const float*)>(label,73)(label,half);
}
}
namespace leaf {
void Update_Object_Ability_Labels_YZ(void* self,void* object) {
 auto* s=static_cast<Ability_UI_YZ*>(self);
 if(static_cast<std::uint32_t>(s->Mode)-2>1) return;
 if(!Child_Id_Lookup_Then_Flag_Clear(object,Current_Pointer(::players::Primary_Field<void>()),0)) return;
 void* type;
 const auto primary=static_cast<std::int32_t>(Get_Usable_Unit_Ability_VX(self,object,&type,0));
 const auto secondary=static_cast<std::int32_t>(Get_Usable_Unit_Ability_VX(self,object,&type,1));
 if(!primary) { s->Visible=0; s->Object=nullptr; s->PrimaryAbility=0; s->SecondaryAbility=0; return; }
 s->Visible=1; s->Object=object;
 void* button_template=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x278));
 void* label_template=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x279));
 // State outputs occupy 16 bytes in the original frame.
 std::uint64_t state[2]; Get_Ability_State_VZ(self,state,object,primary);
 const auto active=static_cast<std::uintptr_t>(static_cast<std::int32_t>(state[0])==1);
 const auto primary_pointer=reinterpret_cast<void*>(static_cast<std::intptr_t>(primary));
 if(!s->PrimaryButton) {
  s->PrimaryButton=Clone_Component_YP(button_template,0,primary_pointer,reinterpret_cast<void*>(active));
  s->PrimaryLabel=Clone_Component_YP(label_template,0,primary_pointer,reinterpret_cast<void*>(active));
 } else {
  Set_Pointer_Slot_RX(s->PrimaryButton,primary_pointer,0); Set_Pointer_Slot_RX(s->PrimaryButton,reinterpret_cast<void*>(active),1);
  Slot_YZ<void(*)(void*,std::uint32_t)>(s->PrimaryButton,15)(s->PrimaryButton,0);
  Set_Pointer_Slot_RX(s->PrimaryLabel,primary_pointer,0); Set_Pointer_Slot_RX(s->PrimaryLabel,reinterpret_cast<void*>(active),1);
  Slot_YZ<void(*)(void*,std::uint32_t)>(s->PrimaryLabel,15)(s->PrimaryLabel,0);
 }
 Set_Pointer_Slot_RX(s->PrimaryLabel,type,2); Set_Pointer_Slot_RX(s->PrimaryLabel,nullptr,3);
 Set_Pointer_Slot_RX(s->PrimaryButton,type,2); Set_Pointer_Slot_RX(s->PrimaryButton,nullptr,3);
 float progress=Update_Ability_Button_WO(self,button_template,object,primary,0);
 Slot_YZ<void(*)(void*,std::uint32_t)>(s->PrimaryButton,58)(s->PrimaryButton,1);
 game_stl::String name;
 auto* name_result=Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&name),0,type);
 Slot_YZ<void(*)(void*,const char*,std::uint32_t)>(s->PrimaryButton,20)(s->PrimaryButton,reinterpret_cast<game_stl::String*>(name_result)->c_str(),0);
 game_stl::Tidy(&name);
 Slot_YZ<void(*)(void*,float,std::uint32_t)>(s->PrimaryButton,30)(s->PrimaryButton,progress,0);
 void* text_name=Get_Object_Ability_Tooltip_Name_UK(engine::ability::Table_As<void>(),&name,0,type);
 void* localized=Find_Localized_Name_UQ(localization::Master_As<void>(),text_name,1);
 game_stl::WString text; Copy_Construct_WString(&text,localized); game_stl::Tidy(&name);
 Slot_YZ<void(*)(void*,const void*,std::uint8_t,std::uint32_t)>(s->PrimaryLabel,41)(s->PrimaryLabel,&text,1,0);
 const auto primary_width=Label_Width_YZ(s->PrimaryLabel);
 std::uint64_t secondary_state[2]; auto* state_result=static_cast<std::uint64_t*>(Get_Ability_State_VZ(self,secondary_state,object,secondary)); state[0]=state_result[0];
 const auto secondary_active=static_cast<std::uintptr_t>(static_cast<std::int32_t>(state[0])==1);
 const bool hidden=secondary==0;
 const auto secondary_pointer=reinterpret_cast<void*>(static_cast<std::intptr_t>(secondary));
 if(!s->SecondaryButton) {
  s->SecondaryButton=Clone_Component_YP(button_template,hidden,secondary_pointer,reinterpret_cast<void*>(secondary_active));
  s->SecondaryLabel=Clone_Component_YP(label_template,hidden,secondary_pointer,reinterpret_cast<void*>(secondary_active));
 } else {
  Set_Pointer_Slot_RX(s->SecondaryButton,secondary_pointer,0); Set_Pointer_Slot_RX(s->SecondaryButton,reinterpret_cast<void*>(secondary_active),1);
  Slot_YZ<void(*)(void*,std::uint32_t)>(s->SecondaryButton,15)(s->SecondaryButton,hidden);
  Set_Pointer_Slot_RX(s->SecondaryLabel,secondary_pointer,0); Set_Pointer_Slot_RX(s->SecondaryLabel,reinterpret_cast<void*>(secondary_active),1);
  Slot_YZ<void(*)(void*,std::uint32_t)>(s->SecondaryLabel,15)(s->SecondaryLabel,hidden);
 }
 Set_Pointer_Slot_RX(s->SecondaryButton,type,2); Set_Pointer_Slot_RX(s->SecondaryButton,reinterpret_cast<void*>(1),3); Set_Pointer_Slot_RX(s->SecondaryButton,primary_pointer,4);
 Set_Pointer_Slot_RX(s->SecondaryLabel,type,2); Set_Pointer_Slot_RX(s->SecondaryLabel,reinterpret_cast<void*>(1),3); Set_Pointer_Slot_RX(s->SecondaryLabel,primary_pointer,4);
 std::int32_t secondary_width=0;
 if(hidden) {
  Slot_YZ<void(*)(void*,const char*,std::uint32_t)>(s->SecondaryButton,20)(s->SecondaryButton,nullptr,0);
  Slot_YZ<void(*)(void*,const void*,std::uint8_t,std::uint32_t)>(s->SecondaryLabel,41)(s->SecondaryLabel,nullptr,1,0);
 } else {
  progress=Update_Ability_Button_WO(self,button_template,object,secondary,1);
  Slot_YZ<void(*)(void*,std::uint32_t)>(s->SecondaryButton,58)(s->SecondaryButton,1);
  name_result=Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&name),1,type);
  Slot_YZ<void(*)(void*,const char*,std::uint32_t)>(s->SecondaryButton,20)(s->SecondaryButton,reinterpret_cast<game_stl::String*>(name_result)->c_str(),0); game_stl::Tidy(&name);
  Slot_YZ<void(*)(void*,float,std::uint32_t)>(s->SecondaryButton,30)(s->SecondaryButton,progress,0);
  text_name=Get_Object_Ability_Tooltip_Name_UK(engine::ability::Table_As<void>(),&name,1,type);
  auto* wide=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),text_name,1));
  if(&text!=wide) Assign_Wide_Text_TC(&text,wide->c_str(),wide->Size);
  game_stl::Tidy(&name);
  Slot_YZ<void(*)(void*,const void*,std::uint8_t,std::uint32_t)>(s->SecondaryLabel,41)(s->SecondaryLabel,&text,1,0);
  secondary_width=Label_Width_YZ(s->SecondaryLabel);
 }
 auto max_width=secondary_width<primary_width?primary_width:secondary_width;
 const auto scaled=static_cast<std::int32_t>(static_cast<float>(max_width)*s->TextScale);
 const float* extra=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(label_template));
 const auto width=static_cast<std::int32_t>(static_cast<std::uint32_t>(scaled)+static_cast<std::uint32_t>(static_cast<std::int32_t>(*extra)));
 float half[2]={static_cast<float>(width)/2.0f,0};
 Size_Label_YZ(s->PrimaryLabel,width,half); if(!hidden) Size_Label_YZ(s->SecondaryLabel,width,half);
 s->PrimaryAbility=primary; s->SecondaryAbility=secondary;
 float position[4]; float direction[10];
 Camera_Pixel_Ray_RY(s->Camera,static_cast<std::int32_t>(s->ScreenX),static_cast<std::int32_t>(s->ScreenY),position,direction);
 const float* spacing=static_cast<const float*>(leaf::Select_Subfield_300_Or_308_Entry(button_template));
 const float* offset=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(button_template));
 position[0]+=offset[0]; position[1]+=offset[1];
 s->Position[0]=position[0]; s->Position[1]=position[1]; s->Position[2]=position[2];
 float screen[2]={0,0};
 auto place=[&](void* component,const float* point) {
  Project_World_Point_BW(s->Camera,point,&screen[0],&screen[1],nullptr);
  screen[0]*=s->ScaleX; screen[1]*=s->ScaleY; Set_Component_Position_OQ(component,screen,nullptr,1);
 };
 place(s->PrimaryButton,position);
 float other[4]; other[0]=position[0]+spacing[0]; other[1]=position[1]; other[2]=position[2];
 place(s->PrimaryLabel,other);
 other[0]=position[0]; other[1]=position[1]+spacing[1]; other[2]=position[2]; place(s->SecondaryButton,other);
 other[0]+=spacing[0]; place(s->SecondaryLabel,other);
 game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x140307de0,leaf::Update_Object_Ability_Labels_YZ);
}

namespace {
struct Particle_Bounds_YZ { float Center[3],Extent[3]; };
static_assert(sizeof(Particle_Bounds_YZ)==0x18);
static_assert(offsetof(Particle_Bounds_YZ,Extent)==0xc);
struct Particle_Link_YZ { void* Receiver; void* Unknown; Particle_Link_YZ* Next; };
static_assert(offsetof(Particle_Link_YZ,Receiver)==0);
static_assert(offsetof(Particle_Link_YZ,Next)==0x10);
struct Particle_Parent_YZ { std::uint8_t Pad00[0x30]; std::uint8_t Flags; };
static_assert(offsetof(Particle_Parent_YZ,Flags)==0x30);
struct Particle_Definition_YZ { std::uint8_t Pad00[0x1107]; std::uint8_t Threaded; };
static_assert(offsetof(Particle_Definition_YZ,Threaded)==0x1107);
struct Particle_Element_YZ { std::uint8_t Pad00[0xf8]; std::int32_t Active; std::uint8_t PadFC[0x1c]; Particle_Definition_YZ* Type; std::uint8_t Pad120[0x9d]; std::uint8_t VectorsReady; };
static_assert(offsetof(Particle_Element_YZ,Active)==0xf8);
static_assert(offsetof(Particle_Element_YZ,Type)==0x118);
static_assert(offsetof(Particle_Element_YZ,VectorsReady)==0x1bd);
struct Particle_Scene_YZ { std::uint8_t Pad00[0x1ac]; float Wind[3]; };
static_assert(offsetof(Particle_Scene_YZ,Wind)==0x1ac);
// alParticleGroup, vtable 140819b60, slot 7. Bounds callbacks use the same
// rsp+20 0x30-byte scratch as the full Matrix3x4 output (highest write +2c).
struct Particle_Group_YZ {
 std::uint8_t Pad00[0x28]; Particle_Link_YZ* Links; std::uint8_t Flags; std::uint8_t Pad31[0x67]; Particle_Bounds_YZ Bounds;
 Particle_Parent_YZ* Parent; std::uint8_t PadB8[0x10]; std::uint8_t Suspended,Forced; std::uint8_t PadCA[2]; float Accumulated;
 game_stl::Vector<Particle_Element_YZ*> Elements; std::uint8_t PadE8[0x108]; Particle_Parent_YZ* Attachment;
 float Velocity[3]; std::uint8_t Pad204[0xc]; float PreviousPosition[3],Wind[3]; std::uint8_t Pad228[0x64]; Particle_Bounds_YZ GroupBounds;
 std::uint8_t Persistent,UpdateBounds; std::uint8_t Pad2A6[2]; float Value,Goal,ValueVelocity,Unknown2B4,Rate;
 std::uint8_t Pad2BC[0x14]; float Scale,ScaleGoal,ScaleVelocity,Unknown2DC,ScaleRate;
 std::uint8_t Components[0x38]; std::uint8_t Pad31C; std::uint8_t Updated,Initialized;
};
#define PARTICLE_FIELD_YZ(f,o) static_assert(offsetof(Particle_Group_YZ,f)==o)
PARTICLE_FIELD_YZ(Links,0x28); PARTICLE_FIELD_YZ(Flags,0x30); PARTICLE_FIELD_YZ(Bounds,0x98); PARTICLE_FIELD_YZ(Parent,0xb0);
PARTICLE_FIELD_YZ(Suspended,0xc8); PARTICLE_FIELD_YZ(Forced,0xc9); PARTICLE_FIELD_YZ(Accumulated,0xcc); PARTICLE_FIELD_YZ(Elements,0xd0); PARTICLE_FIELD_YZ(Attachment,0x1f0);
PARTICLE_FIELD_YZ(Velocity,0x1f8); PARTICLE_FIELD_YZ(PreviousPosition,0x210); PARTICLE_FIELD_YZ(Wind,0x21c); PARTICLE_FIELD_YZ(GroupBounds,0x28c); PARTICLE_FIELD_YZ(Persistent,0x2a4); PARTICLE_FIELD_YZ(UpdateBounds,0x2a5);
PARTICLE_FIELD_YZ(Value,0x2a8); PARTICLE_FIELD_YZ(Goal,0x2ac); PARTICLE_FIELD_YZ(ValueVelocity,0x2b0); PARTICLE_FIELD_YZ(Rate,0x2b8); PARTICLE_FIELD_YZ(Scale,0x2d0); PARTICLE_FIELD_YZ(ScaleGoal,0x2d4); PARTICLE_FIELD_YZ(ScaleVelocity,0x2d8); PARTICLE_FIELD_YZ(ScaleRate,0x2e0); PARTICLE_FIELD_YZ(Components,0x2e4); PARTICLE_FIELD_YZ(Updated,0x31d); PARTICLE_FIELD_YZ(Initialized,0x31e);
#undef PARTICLE_FIELD_YZ
bool Particle_Thread_Enabled_YZ() {
 using Thread_Id=std::uint32_t(*)();
 return (*reimpl::at<Thread_Id>(reimpl::Import::KERNEL32_GetCurrentThreadId))()!=*engine::threading::Main_Id_Field<std::uint32_t>() || !*engine::graphics::Render_Pass_Active_Field<std::uint8_t>();
}
std::uint64_t Particle_Count_YZ(Particle_Group_YZ* s) { return static_cast<std::uint64_t>(s->Elements.Last-s->Elements.First); }
void Update_Particle_Vectors_YZ(Particle_Group_YZ* s) {
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<Particle_Count_YZ(s);++i) {
  auto* e=s->Elements.First[i]; if(!e->VectorsReady && e->Type->Threaded) leaf::Init_Vectors_1c4_1d0(e);
 }
}
float Damp_Particle_YZ(float value,float target,float& velocity,float rate,float dt) {
 const float omega=rate+rate,delta=value-target,x=omega*dt;
 const float decay=1.0f/(((x*0.235f+0.48f)*x+1.0f)*x+1.0f);
 const float step=(delta*omega+velocity)*dt;
 velocity=(velocity-step*omega)*decay; return (step+delta)*decay+target;
}
}
namespace leaf {
void Update_Particle_Group_YZ(void* self,float delta) {
 auto* s=static_cast<Particle_Group_YZ*>(self);
 if(!Particle_Thread_Enabled_YZ()) return;
 s->Updated=0;
 if(*engine::graphics::Particle_Override_Field() && s->Initialized) {
  delta+=s->Accumulated; s->Accumulated=delta;
  if(!(delta>=0.1f) && !s->Forced) return;
  s->Accumulated=0;
 }
 s->Forced=0;
 // ucomiss/je also exits on unordered.
 if(delta==0 || std::isnan(delta)) return;
 bool active=false;
 const auto count=static_cast<std::uint32_t>(Particle_Count_YZ(s));
 for(std::uint32_t i=0;i<count;++i) if(s->Elements.First[i]->Active>0) { active=true; break; }
 auto* attachment=s->Attachment;
 if(attachment && (engine::graphics::Refresh_Renderable_Parent_Flag(attachment) || (attachment->Flags&0xd)) && !active) return;
 const auto frame=*engine::graphics::Statistics_Field<std::int32_t,0>();
 engine::graphics::Statistics_Field<float,44>()[static_cast<std::int64_t>(frame)*12]+=1.0f; s->Updated=1;
 if(Particle_Thread_Enabled_YZ()) {
  const float previous=s->Scale;
  s->Scale=Damp_Particle_YZ(s->Scale,s->ScaleGoal,s->ScaleVelocity,s->ScaleRate,delta);
  if(!std::isnan(s->Scale) && !std::isnan(previous) && s->Scale!=previous) engine::graphics::Refresh_Particle_Activation(self);
  s->Value=Damp_Particle_YZ(s->Value,s->Goal,s->ValueVelocity,s->Rate,delta);
  Smooth_Damp_Four_Components_CN(s->Components,delta);
 }
 auto* scene=engine::graphics::Find_Renderable_Scene_As<Particle_Scene_YZ>(self);
 if(scene) { s->Wind[0]=scene->Wind[0]; s->Wind[1]=scene->Wind[1]; s->Wind[2]=scene->Wind[2]; }
 else { s->Wind[0]=0; s->Wind[1]=0; s->Wind[2]=0; }
 if(!s->Initialized) { alParticleGroup_Copy_Parent_Transform_OE(self); s->Initialized=1; }
 if(Particle_Thread_Enabled_YZ() && (*engine::graphics::Particle_Override_Field() || !s->Suspended)) {
  for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<Particle_Count_YZ(s);++i) {
   auto* e=s->Elements.First[i]; if(e->Type->Threaded) Begin_Particle_Update_WB(e,delta);
  }
 }
 if(!s->Attachment) for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<Particle_Count_YZ(s);++i) {
  auto* e=s->Elements.First[i]; if(!e->Type->Threaded) leaf::Set_Particle_Transient_Flag(e,1);
 }
 Update_Particle_Suspension_YT(self);
 union Scratch { float Matrix[12]; Particle_Bounds_YZ Bounds; } scratch;
 auto* transform=static_cast<float*>(Get_Particle_Transform_NL(self,scratch.Matrix));
 const float inverse=1.0f/delta;
 s->Velocity[0]=(transform[3]-s->PreviousPosition[0])*inverse; s->Velocity[1]=(transform[7]-s->PreviousPosition[1])*inverse; s->Velocity[2]=(transform[11]-s->PreviousPosition[2])*inverse;
 if(s->UpdateBounds) {
  for(auto& c:s->GroupBounds.Center) c=0;
  for(auto& e:s->GroupBounds.Extent) e=1;
  bool have_bounds=false;
  for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<Particle_Count_YZ(s);++i) {
   if(s->Suspended || !s->Elements.First[i]->Type->Threaded) Update_Particle_Bounds_XW(s->Elements.First[i],delta);
   auto* e=s->Elements.First[i]; if(e->Active<=0) continue;
   // signature from call site 14017168a, alParticleEmitter slot 10:
   // rcx emitter, rdx bounds scratch; no return consumed.
   Slot_YZ<void(*)(void*,void*)>(e,10)(e,&scratch.Bounds);
   if(!have_bounds) { s->GroupBounds=scratch.Bounds; have_bounds=true; }
   else {
    float low[3],high[3];
    for(std::size_t axis=0;axis<3;++axis) {
     const float old_low=s->GroupBounds.Center[axis]-s->GroupBounds.Extent[axis];
     const float old_high=s->GroupBounds.Center[axis]+s->GroupBounds.Extent[axis];
     const float new_low=scratch.Bounds.Center[axis]-scratch.Bounds.Extent[axis];
     const float new_high=scratch.Bounds.Extent[axis]+scratch.Bounds.Center[axis];
     // minss/maxss choose the source operand on equality or unordered.
     low[axis]=old_low<new_low?old_low:new_low; high[axis]=old_high>new_high?old_high:new_high;
    }
    s->GroupBounds.Center[0]=(high[0]+low[0])*0.5f;
    s->GroupBounds.Extent[0]=std::fabs(high[0]-low[0]); s->GroupBounds.Extent[1]=std::fabs(high[1]-low[1]);
    s->GroupBounds.Center[1]=(high[1]+low[1])*0.5f; s->GroupBounds.Center[2]=(high[2]+low[2])*0.5f;
    s->GroupBounds.Extent[0]*=0.5f; s->GroupBounds.Extent[2]=std::fabs(high[2]-low[2]); s->GroupBounds.Extent[2]*=0.5f; s->GroupBounds.Extent[1]*=0.5f;
   }
  }
  s->Bounds=s->GroupBounds; s->Flags&=0xef;
  if(s->Parent && (s->Parent->Flags&0x40)) {
   Update_Renderable_Bounds_OW(self,nullptr);
   for(auto* link=s->Links;link;link=link->Next) {
    // signature from call site 14017191c, slot 4: rcx receiver,
    // rdx linked-list node, r8 address of the group's bounds.
    Slot_YZ<void(*)(void*,void*,void*)>(link->Receiver,4)(link->Receiver,link,&s->Bounds);
   }
  }
 }
 engine::graphics::Effect_Census::Observe(s->Elements);
 std::uint8_t all_done=1; bool remove=!s->Attachment && !s->Persistent;
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<Particle_Count_YZ(s);++i) {
  all_done=static_cast<std::uint8_t>(all_done&static_cast<std::uint8_t>(Query_Flag_Or_Byte_194(s->Elements.First[i])));
  if(!s->Attachment && s->Elements.First[i]->Active>0) remove=false;
  if(!all_done) break;
 }
 if(all_done) {
  for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<Particle_Count_YZ(s);++i) leaf::Reset_Flag_194_If_Pending(s->Elements.First[i]);
  if(Particle_Thread_Enabled_YZ()) Update_Particle_Vectors_YZ(s);
  if(!s->Persistent && s->UpdateBounds) s->UpdateBounds=0;
 }
 if(!s->Attachment && remove) {
  void* owner=engine::graphics::Find_Renderable_Scene_As<>(self);
  // signature from call site 140171ae4, scene slot 27: rcx owner,
  // rdx group, r8d zero; r9 holds the vtable and is scratch.
  Slot_YZ<void(*)(void*,void*,std::uint32_t)>(owner,27)(owner,self,0);
  if(Particle_Thread_Enabled_YZ()) Update_Particle_Vectors_YZ(s);
 }
 alParticleGroup_Copy_Parent_Transform_OE(self);
}
REIMPL_REPLACE(0x140171120,leaf::Update_Particle_Group_YZ);
}

namespace {
struct Camera_Type_YZ { std::uint8_t Pad00[0x22]; std::uint8_t CameraEligible; std::uint8_t Pad23[0x1625]; std::uint64_t Categories; };
static_assert(offsetof(Camera_Type_YZ,CameraEligible)==0x22);
static_assert(offsetof(Camera_Type_YZ,Categories)==0x1648);
struct Camera_Object_YZ {
 std::uint8_t Pad00[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x244]; Camera_Type_YZ* Type; void* Model;
 std::uint8_t Pad2A8[0x28]; Object_List_YZ* Children; std::uint8_t Pad2D8[0x5f]; std::uint8_t Flag337; std::uint8_t Pad338[0x10]; std::uint8_t Flag348;
 std::uint8_t Pad349[0x56]; std::uint8_t Attached,Flags;
};
static_assert(offsetof(Camera_Object_YZ,Id)==0x50);
static_assert(offsetof(Camera_Object_YZ,Type)==0x298);
static_assert(offsetof(Camera_Object_YZ,Model)==0x2a0);
static_assert(offsetof(Camera_Object_YZ,Children)==0x2d0);
static_assert(offsetof(Camera_Object_YZ,Flag337)==0x337);
static_assert(offsetof(Camera_Object_YZ,Flag348)==0x348);
static_assert(offsetof(Camera_Object_YZ,Attached)==0x39f);
static_assert(offsetof(Camera_Object_YZ,Flags)==0x3a0);
struct Camera_Selection_YZ {
 std::uint8_t Pad00[0x360]; Camera_Object_YZ* Object; std::uint32_t Id; std::uint8_t Pad36C[4]; Camera_Type_YZ* Type; std::int32_t Child;
 std::uint8_t Pad37C[0x2c]; std::uint8_t IgnoreVisibility;
};
static_assert(offsetof(Camera_Selection_YZ,Object)==0x360);
static_assert(offsetof(Camera_Selection_YZ,Id)==0x368);
static_assert(offsetof(Camera_Selection_YZ,Type)==0x370);
static_assert(offsetof(Camera_Selection_YZ,Child)==0x378);
static_assert(offsetof(Camera_Selection_YZ,IgnoreVisibility)==0x3a8);
struct Camera_Child_State_YZ { std::uint8_t Pad00[0x4d]; std::uint8_t State; };
static_assert(offsetof(Camera_Child_State_YZ,State)==0x4d);
struct Camera_Child_YZ { std::uint8_t Pad00[0x20]; Camera_Child_State_YZ* State; float Time; };
static_assert(offsetof(Camera_Child_YZ,State)==0x20);
static_assert(offsetof(Camera_Child_YZ,Time)==0x28);
struct Camera_Query_YZ { std::uint64_t Mask; float Point[3]; std::uint8_t Padding[4]; };
static_assert(offsetof(Camera_Query_YZ,Mask)==0);
static_assert(offsetof(Camera_Query_YZ,Point)==8);
static_assert(sizeof(Camera_Query_YZ)==0x18);
std::int32_t Camera_Random_YZ(std::int32_t upper) { return foundation::random_integer((&engine::camera::Random_State()),0,upper); }
}
namespace leaf {
std::uintptr_t Select_Camera_Object_YZ(void* self) {
 auto* s=static_cast<Camera_Selection_YZ*>(self); s->Child=-1;
 std::uintptr_t previous_result=0;
 if(s->Object) {
  if(!s->Id) s->Id=s->Object->Id;
  auto* game=*engine::modes::Manager_Field<Mode_YZ*,0x38>();
  void* resolved=collision::Find_Object_By_Id(game->Objects,s->Id); previous_result=reinterpret_cast<std::uintptr_t>(resolved);
  if(resolved!=s->Object) { s->Object=nullptr; s->Id=0; }
 } else s->Id=0;
 void* game=*engine::modes::Manager_Field<void*,0x38>();
 if(!game) return previous_result&~std::uintptr_t{0xff};
 if(s->Object && !(s->Object->Flags&0x40) && Camera_Random_YZ(2)>0) {
  auto* attached=static_cast<Camera_Object_YZ*>(Find_Attached_Target_BQ(s->Object,nullptr));
  if(attached && attached->Attached) {
   auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
   if(!Check_Mode_Grid_Points_PC(game,player,attached,0) && !(attached->Flags&0x40) && attached->Flag348==0xff && attached->Flag337==0xff && attached->Model && attached->Type->CameraEligible) {
    s->Object=attached; s->Type=attached->Type; s->Child=-1;
    return (reinterpret_cast<std::uintptr_t>(attached->Type)&~std::uintptr_t{0xff})|1;
   }
  }
 }
 // signature from call sites 1402cd248/398, GameMode slot 28: rcx,
 // eax mode. The slot-2 Get_Interface and slot-8 name queries below are
 // likewise fixed by rcx/edx and rcx-only at 1402cd3b3/3bc.
 const auto mode=Slot_YZ<std::int32_t(*)(void*)>(game,28)(game);
 Camera_Query_YZ query; query.Point[0]=0; query.Point[1]=0; query.Point[2]=0;
 auto* objects=static_cast<Object_List_YZ*>(Filter_Objects_KX((*engine::modes::Manager_Field<Mode_YZ*,0x38>())->Objects,1,-1,-1,query.Point,0,0x7fffffff,-1));
 DynamicVectorClass<void*> eligible; engine::modes::Install_Vector_Table(&eligible,engine::modes::Vector_Kind::Object_Pointers); eligible.Vector=nullptr; eligible.ActiveCount=0; eligible.VectorMax=0; eligible.IsAllocated=0;
 game_stl::String wall; wall.Pointer=nullptr; wall.Size=4; wall.Capacity=15; std::memcpy(wall.Buffer,"Wall",5);
 void* categories=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
 // signature from call site 1402cd2e8, slot 1: rcx category registry,
 // rdx game string, r8 mask output; r9 is only the vtable scratch.
 Slot_YZ<void(*)(void*,void*,void*)>(categories,1)(categories,&wall,&query.Mask); game_stl::Tidy(&wall);
 for(std::int32_t i=0;i<objects->Count;++i) {
  auto* object=static_cast<Camera_Object_YZ*>(objects->Data[i]); auto* type=object->Type; const auto category=type->Categories;
  if(!type->CameraEligible || !Get_Type_Model_YP(type,mode,nullptr) || (query.Mask&category)) continue;
  if(Slot_YZ<std::int32_t(*)(void*)>(game,28)(game)==1) {
   void* behavior=Slot_YZ<void*(*)(void*,std::uint32_t)>(object,2)(object,1);
   const char* name=Slot_YZ<const char*(*)(void*)>(behavior,8)(behavior);
   if(!foundation::Compare_Strings(name,"FlyingLocomotorBehaviorClass")) continue;
  }
  object=static_cast<Camera_Object_YZ*>(objects->Data[i]);
  if(!s->IgnoreVisibility && Check_Mode_Grid_Points_PC(game,Current_Pointer_Field_4C(::players::Primary_Field<void>()),object,0)) continue;
  Add_Vector_Pointer_BV(&eligible,&object);
 }
 const auto count=static_cast<std::int32_t>(Rank_Camera_Objects_XO(&engine::camera::Camera_Ranking(),&eligible));
 std::uintptr_t result=0;
 if(count) {
  const auto attempts=count-1<10?count-1:10;
  Camera_Object_YZ* chosen=nullptr; Camera_Type_YZ* type=nullptr;
  for(std::int32_t i=0;i<attempts;++i) {
   chosen=static_cast<Camera_Object_YZ*>(engine::camera::Camera_Ranking().Output.First[Camera_Random_YZ(attempts)]); type=chosen->Type;
   if(chosen!=s->Object && type!=s->Type) { s->Object=chosen; break; }
   chosen=nullptr;
  }
  if(!chosen) { chosen=static_cast<Camera_Object_YZ*>(engine::camera::Camera_Ranking().Output.First[0]); s->Object=chosen; type=chosen->Type; }
  s->Type=type;
  if(Camera_Random_YZ(3)>0 && s->Object->Children && s->Object->Children->Count>0) {
   const auto children=s->Object->Children->Count;
   for(std::int32_t i=0;i<children;++i) {
    const auto index=Camera_Random_YZ(children-1);
    auto* child=static_cast<Camera_Child_YZ*>(Vector_Element_Or_Null(s->Object,index));
    if(child && (!child->State || child->State->State!=1 || !(0.0f>=child->Time)) && Select_Owner_Object_AK(child)) { s->Child=index; break; }
   }
  }
  result=1;
 }
 engine::modes::Install_Vector_Table(&eligible,engine::modes::Vector_Kind::Object_Pointers); foundation::free_dynamic_vector_storage(&eligible);
 return result;
}
REIMPL_REPLACE(0x1402cd0d0,leaf::Select_Camera_Object_YZ);
}

namespace {
struct Walk_Type_YZ {
 std::uint8_t Pad00[0x26]; std::uint8_t Special; std::uint8_t Pad27[0xf]; std::uint8_t TurnAnimations; std::uint8_t Pad37[0x3d]; std::uint8_t Silent;
 std::uint8_t Pad75[0x53f]; float DeployAngles[3]; std::uint8_t Pad5C0[0x10a8]; float DeploySpeed;
 std::uint8_t Pad166C[0xd44]; float DeployHeight; std::uint8_t Pad23B4[8]; float HoverHeight;
};
static_assert(offsetof(Walk_Type_YZ,Special)==0x26); static_assert(offsetof(Walk_Type_YZ,TurnAnimations)==0x36); static_assert(offsetof(Walk_Type_YZ,Silent)==0x74);
static_assert(offsetof(Walk_Type_YZ,DeployAngles)==0x5b4); static_assert(offsetof(Walk_Type_YZ,DeploySpeed)==0x1668); static_assert(offsetof(Walk_Type_YZ,DeployHeight)==0x23b0); static_assert(offsetof(Walk_Type_YZ,HoverHeight)==0x23bc);
struct Walk_Collision_YZ {
 std::uint8_t Pad00[0x48]; std::int32_t State; std::uint8_t Pad4C[0x9c]; float Turn,Speed,Progress;
 std::uint8_t PadF4[0x181]; std::uint8_t Pending; std::uint8_t Pad276[0x32]; std::uint32_t Vertical;
 std::uint8_t Pad2AC[4]; std::uint8_t Moving,Idle,Unknown2B2,DeployPending;
};
static_assert(offsetof(Walk_Collision_YZ,State)==0x48); static_assert(offsetof(Walk_Collision_YZ,Turn)==0xe8); static_assert(offsetof(Walk_Collision_YZ,Speed)==0xec); static_assert(offsetof(Walk_Collision_YZ,Progress)==0xf0);
static_assert(offsetof(Walk_Collision_YZ,Pending)==0x275); static_assert(offsetof(Walk_Collision_YZ,Vertical)==0x2a8); static_assert(offsetof(Walk_Collision_YZ,Moving)==0x2b0); static_assert(offsetof(Walk_Collision_YZ,Idle)==0x2b1); static_assert(offsetof(Walk_Collision_YZ,DeployPending)==0x2b3);
struct Walk_Model_YZ { std::uint8_t Pad00[0x48]; float Angles[3]; };
static_assert(offsetof(Walk_Model_YZ,Angles)==0x48);
struct Walk_Object_YZ {
 std::uint8_t Pad00[0x38]; std::uint8_t Signal; std::uint8_t Pad39[0x3f]; float Position[3],Angles[3]; std::uint8_t Pad90[0x18]; Walk_Collision_YZ* Collision;
 std::uint8_t PadB0[0x40]; Walk_Model_YZ* Model; std::uint8_t PadF8[0x1a0]; Walk_Type_YZ* Type; std::uint8_t Pad2A0[0x9d]; std::uint8_t DeployState;
};
static_assert(offsetof(Walk_Object_YZ,Signal)==0x38); static_assert(offsetof(Walk_Object_YZ,Position)==0x78); static_assert(offsetof(Walk_Object_YZ,Angles)==0x84); static_assert(offsetof(Walk_Object_YZ,Collision)==0xa8); static_assert(offsetof(Walk_Object_YZ,Model)==0xf0); static_assert(offsetof(Walk_Object_YZ,Type)==0x298); static_assert(offsetof(Walk_Object_YZ,DeployState)==0x33d);
struct Walk_Locomotor_YZ { std::uint8_t Pad00[0x28]; Walk_Object_YZ* Object; };
static_assert(offsetof(Walk_Locomotor_YZ,Object)==0x28);
struct Walk_Path_YZ { std::uint8_t Pad00[0x54]; std::uint32_t Frame; std::uint8_t Pad58[8]; std::uint32_t Index; std::uint8_t Pad64[9]; std::uint8_t Active; };
static_assert(offsetof(Walk_Path_YZ,Frame)==0x54); static_assert(offsetof(Walk_Path_YZ,Index)==0x60); static_assert(offsetof(Walk_Path_YZ,Active)==0x6d);
struct Walk_Mode_YZ { std::uint8_t Pad00[0x338]; void* Terrain; };
static_assert(offsetof(Walk_Mode_YZ,Terrain)==0x338);
struct Walk_Point_YZ { std::uint8_t Pad00[4]; float Speed; };
static_assert(offsetof(Walk_Point_YZ,Speed)==4);
std::int32_t Walk_Animation_YZ(Walk_Object_YZ* o) { return gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(o)); }
float Walk_Frame_YZ(Walk_Object_YZ* o) { return gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(o)); }
std::int32_t Walk_Frame_Count_YZ(Walk_Object_YZ* o) {
 // Static-family tail forward: preserve all integer positions; the caller's
 // volatile residues are don't-care pass-throughs under indirect rule 9.
 return static_cast<std::int32_t>(reimpl::original<std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(0x140395570)(o,0,0,0));
}
void Walk_Set_State_YZ(Walk_Collision_YZ* c,std::uint32_t state) { tiny::Set_Dword_Field<0x48>(c,state); }
Walk_Path_YZ* Walk_Path_Back_YZ(Walk_Collision_YZ* c) { return static_cast<Walk_Path_YZ*>(collision::Collision_Last_Ticket(c)); }
void Walk_Signal_YZ(Walk_Locomotor_YZ* s) {
 void* signal=s->Object?&s->Object->Signal:nullptr;
 leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(),signal,0x29,0);
}
bool Walk_Can_Deploy_YZ(Walk_Object_YZ* o) { return o->DeployState==0xff || leaf::Angles_Equal_Within_Tolerance_BZ(o->Type->DeployAngles,o->Model->Angles); }
void Walk_Disable_Deploy_YZ(Walk_Object_YZ* o) {
 // signature from call sites 14061f094/303: GameObject slot 2,
 // rcx object, edx 11; full rax passed to the direct helper.
 void* behavior=Slot_YZ<void*(*)(void*,std::uint32_t)>(o,2)(o,11);
 reimpl::original<void(*)(void*,std::uint8_t)>(0x1406319d0)(behavior,0);
}
std::uint32_t Walk_Finish_YZ(Walk_Locomotor_YZ* s,Walk_Collision_YZ* collision) {
 float angles[4];
 // signature from call site 14061f3be, WalkLocomotor slot 61:
 // rcx self, rdx 16-byte output; rax points to the returned angle vector.
 const void* heading=Slot_YZ<const void*(*)(void*,void*)>(s,61)(s,angles);
 leaf::Set_Secondary_Orientation_AA(s->Object,heading);
 if(s->Object->Type->Silent) return 0x650000;
 if(collision->Speed!=0) {
  collision->Idle=0; leaf::Set_Engine_Idle_Audio_XJ(s->Object,0); collision->Moving=1; leaf::Set_Engine_Moving_Audio_BU(s->Object,1);
 } else {
  collision->Moving=0; leaf::Set_Engine_Moving_Audio_BU(s->Object,0); collision->Idle=1; leaf::Set_Engine_Idle_Audio_XJ(s->Object,1);
 }
 return 0x650000;
}
void Walk_Start_Turn_Animation_YZ(Walk_Locomotor_YZ* s,Walk_Type_YZ* type,std::int32_t group) {
 const float rate=reimpl::original<float(*)(void*)>(0x1403736a0)(type);
 leaf::Change_Object_Animation_YF(s->Object,group,0xffff,0,(0.03333f*6.0f),rate,0,0,0,0);
}
}
namespace leaf {
std::uint32_t Update_Walk_Locomotor_YZ(void* self,void* object,std::int32_t frame) {
 auto* s=static_cast<Walk_Locomotor_YZ*>(self);
 constexpr std::uint32_t success=0x650000,missing=0x80650001,wrong_state=0x80650002;
 if(!s->Object) return missing;
 reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 // signature from call site 14061e990, WalkLocomotor slot 66: rcx only,
 // AL predicate, all other volatile registers belong to the preceding call.
 if(Slot_YZ<std::uint8_t(*)(void*)>(self,66)(self) || !s->Object) return success;
 if(s->Object->Type->Special==1) {
  std::int32_t animation[2]; animation[0]=Walk_Animation_YZ(s->Object);
  if(gameobject::Animation_Is_Listed(animation)==1 &&
     static_cast<std::int32_t>( ::gameobject::Object_Animation_State_Raw(s->Object,0,0,0))!=2) return success;
 }
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 auto current_mode=mode?Slot_YZ<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 // signature from call site 14061e9f6, GameMode slot 28: rcx only, eax mode.
 mode=*engine::modes::Manager_Field<void*,0x38>();
 if(current_mode!=1) return success;
 auto* collision=s->Object->Collision; if(!collision) return missing;
 if(collision->Vertical>1) {
  auto* type=s->Object->Type; if(!type) return success;
  float position[4]; std::memcpy(position,s->Object->Position,12);
  // At 14061ea69 xmm1 and xmm2 still contain the position loaded above.
  const float height=Terrain_Bilinear_Height_CE(static_cast<Walk_Mode_YZ*>(mode)->Terrain,position[0],position[1]);
  if(collision->Vertical==2) {
   if(!(height+type->HoverHeight>position[2])) {
    position[2]=height+type->HoverHeight; Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Object),position,0); collision->Vertical=1; collision->Speed=0; return success;
   }
   position[2]+=collision::Collision_Type_Speed(type,s->Object);
   if(position[2]>height+type->HoverHeight) { position[2]=height+type->HoverHeight; collision->Vertical=1; collision->Speed=0; }
  } else {
   if(collision->Vertical!=3) return success;
   if(!(position[2]>height)) {
    position[2]=height; Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Object),position,0); collision->Vertical=0; collision->Speed=0; return success;
   }
   position[2]-=collision::Collision_Type_Speed(type,s->Object);
   if(height>position[2]) { position[2]=height; collision->Vertical=0; collision->Speed=0; }
  }
  Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Object),position,0); return success;
 }
 if(collision->State && static_cast<std::uint32_t>(collision->State)-15>11) return wrong_state;
 auto* path=Walk_Path_Back_YZ(collision);
 if(path) { const auto now=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(); if(path->Frame>now) return success; if(path->Frame==now) collision->Pending=0; }
 if(!s->Object->Type) return missing;
 std::uint32_t status=success;
 for(;;) {
  bool finished=false;
  switch(collision->State) {
   case 0: {
    auto* c=s->Object->Collision; if(!c) return missing;
    auto* p=Walk_Path_Back_YZ(c); if(!p) return Walk_Finish_YZ(s,collision);
    if(!p->Active) { Walk_Set_State_YZ(c,22); return Walk_Finish_YZ(s,collision); }
    auto* type=s->Object->Type; if(!type) return missing;
    const float tolerance=Scaled_Field_38C_By_Mode(type);
    float angles[4]; std::memcpy(angles,s->Object->Angles,12); float heading[4],difference[4];
    Compute_Current_Path_Heading_UR(self,heading,0); Subtract_Euler_Once_CE(heading,difference,angles);
    const float turn=std::fabs(::Wrap_Degrees_180(difference[2]));
    const bool within= tolerance>=turn;
    const float alternative=reimpl::original<float(*)(void*)>(0x140371310)(type);
    const bool within_alternative=alternative>=turn;
    auto* point=static_cast<Walk_Point_YZ*>(Gated_Vector_Element_JN(p,p->Index));
    const bool moving=point->Speed>0;
    Walk_Set_State_YZ(c,within || (within_alternative&&moving)?18u:15u); continue;
   }
   case 15: {
    auto* c=s->Object->Collision; if(!c) return missing;
    auto* type=s->Object->Type; if(!type) return missing;
    const auto turn_animations=type->TurnAnimations;
    float angles[4]; std::memcpy(angles,s->Object->Angles,12); float heading[4],difference[4];
    Compute_Current_Path_Heading_UR(self,heading,0); Subtract_Euler_Once_CE(heading,difference,angles);
    const auto group=difference[2]>0 && 180.0f>difference[2]?12:14;
    if(turn_animations && Object_Animation_Frame_Count_ML(s->Object,group)) {
     if(Walk_Animation_YZ(s->Object)!=group) { Walk_Start_Turn_Animation_YZ(s,type,group); return Walk_Finish_YZ(s,collision); }
     if(!Is_Animation_At_End_ST(s->Object)) return Walk_Finish_YZ(s,collision);
    }
    c->Turn=0; Walk_Set_State_YZ(c,16); continue;
   }
   case 16: finished=Update_Movement_Turn_YU(self,&status); break;
   case 17: {
    auto* c=s->Object->Collision; if(!c) return missing;
    auto* type=s->Object->Type; if(!type) return missing;
    const auto turn_animations=type->TurnAnimations;
    auto group=static_cast<std::int32_t>(Type_Code_Or_Minus_One(self));
    if(turn_animations && Object_Animation_Frame_Count_ML(s->Object,group)) {
     group=static_cast<std::int32_t>(Type_Code_Or_Minus_One(self));
     if(Walk_Animation_YZ(s->Object)!=group) { Walk_Start_Turn_Animation_YZ(s,type,group); return Walk_Finish_YZ(s,collision); }
     if(!Is_Animation_At_End_ST(s->Object)) return Walk_Finish_YZ(s,collision);
    }
    Walk_Set_State_YZ(c,18); continue;
   }
   case 18: finished=Update_Movement_Path_State_YL(self,&status); break;
   case 19: finished=Update_Movement_Animation_YK(self,&status); break;
   case 20: finished=Update_Movement_Animation_YO(self,&status); break;
   case 21: finished=Advance_Locomotor_State_YN(self,&status); break;
   case 22: {
    auto* c=s->Object->Collision; if(!c) return missing; c->Progress=0;
    auto* p=Walk_Path_Back_YZ(c);
    if(p) { if(!p->Active) { p->Active=1; Walk_Set_State_YZ(c,0); } else Walk_Set_State_YZ(c,21); }
    else if(c->DeployPending) {
     c->DeployPending=0; Walk_Set_State_YZ(c,25);
     const auto count=Object_Animation_Frame_Count_ML(s->Object,25);
     Change_Object_Animation_YF(s->Object,25,0,0,0.2f,1.0f,static_cast<std::int32_t>(count-1),0,0,0);
    } else {
     if(!Byte_D1_Of_Ptr_298_Or_Zero(s->Object) || !(s->Object->Type->DeployHeight>0) || Has_Unit_Ability_VO(s->Object,2)) return Walk_Finish_YZ(s,collision);
     // signature from call site 14061f01e, WalkLocomotor slot 35:
     // rcx self, dl true, all other positions volatile after the ability query.
     Slot_YZ<void(*)(void*,std::uint8_t)>(self,35)(self,1);
    }
    continue;
   }
   case 24: {
    status=success; auto* c=s->Object->Collision;
    if(!c) status=missing;
    else if(Walk_Animation_YZ(s->Object)==25) {
     if(Is_Animation_At_End_ST(s->Object)) { Walk_Set_State_YZ(c,25); Walk_Signal_YZ(s); Attach_Deployed_Behaviors_XB(s->Object); }
    } else {
     auto* o=s->Object;
     if(Walk_Can_Deploy_YZ(o)) {
      std::int32_t repeats=0;
      if(Walk_Animation_YZ(o)==26) {
       const auto current=static_cast<std::int32_t>(Walk_Frame_YZ(s->Object));
       const auto end=Walk_Frame_Count_YZ(s->Object);
       repeats=static_cast<std::int32_t>(static_cast<std::uint32_t>(end)+~static_cast<std::uint32_t>(current)); if(repeats<0) repeats=0;
      }
      Change_Object_Animation_YF(s->Object,25,0xffff,0,0.03333f,s->Object->Type->DeploySpeed,repeats,0,0,0);
     } else Walk_Disable_Deploy_YZ(o);
    }
    finished=true; break;
   }
   case 25: {
    auto* c=s->Object->Collision;
    if(!c) status=missing;
    else {
     c->Speed=0; c->Progress=0;
     if(s->Object->Type->DeployHeight>0) { auto* p=Walk_Path_Back_YZ(c); if(p) { p->Active=1; Walk_Set_State_YZ(c,18); c->DeployPending=1; } }
     status=success;
    }
    finished=true; break;
   }
   case 26: {
    status=success; auto* c=s->Object->Collision; if(!c) return missing; c->DeployPending=0;
    if(Walk_Animation_YZ(s->Object)==26) {
     if(!Is_Animation_At_End_ST(s->Object)) return Walk_Finish_YZ(s,collision);
     Walk_Set_State_YZ(c,0); Walk_Signal_YZ(s); continue;
    }
    auto* o=s->Object;
    if(Walk_Can_Deploy_YZ(o)) {
     std::int32_t repeats=0;
     if(Walk_Animation_YZ(o)==25) {
      const auto end=Walk_Frame_Count_YZ(s->Object); const float current=Walk_Frame_YZ(s->Object);
      repeats=static_cast<std::int32_t>(((static_cast<float>(end)-current)-1.0f)-s->Object->Type->DeploySpeed); if(repeats<0) repeats=0;
     }
     Change_Object_Animation_YF(s->Object,26,0xffff,0,0.03333f,s->Object->Type->DeploySpeed,repeats,0,0,0); Remove_Incompatible_Attachments_TX(s->Object);
    } else Walk_Disable_Deploy_YZ(o);
    return Walk_Finish_YZ(s,collision);
   }
   default: continue; // decoded 27-entry table at 14061f4a0 loops here.
  }
  if(status!=success) return status;
  if(finished) return Walk_Finish_YZ(s,collision);
 }
}
REIMPL_REPLACE(0x14061e930,leaf::Update_Walk_Locomotor_YZ);
}
