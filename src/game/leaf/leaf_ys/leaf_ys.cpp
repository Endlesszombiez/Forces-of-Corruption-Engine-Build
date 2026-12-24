#include "game/modes/land_pathfinder.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/ui/story_summary.hpp"
#include "game/audio/speech_database.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/execution_context.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/lua/script/result_pool.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/terrain_visibility.hpp"
#include "game/render/terrain_renderer_patches.hpp"
#include "game/render/terrain_renderer_resources.hpp"
#include "game/render/terrain_renderer.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "leaf_api_ys.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <bit>

namespace {
// Original class names unknown. Layouts established by the assigned instructions.
struct Byte_Key_YS { std::uint8_t Value; std::uint8_t Padding[3]; float Time; };
static_assert(offsetof(Byte_Key_YS,Time)==4);
static_assert(sizeof(Byte_Key_YS)==8);
struct Byte_Curve_YS {
    game_stl::Vector<Byte_Key_YS> Keys;
    std::uint8_t Padding[0x14];
    std::uint8_t Samples[0x20];
    std::uint8_t Tail[4];
};
static_assert(offsetof(Byte_Curve_YS,Keys)==0);
static_assert(offsetof(Byte_Curve_YS,Samples)==0x2c);
static_assert(sizeof(Byte_Curve_YS)==0x50);
struct Particle_Data_YS {
    std::uint8_t Pad0[0x4f8]; Byte_Curve_YS Red,Green,Blue,Alpha;
    std::uint8_t Pad638[0x247]; std::uint8_t Dynamic;
    std::uint8_t Pad880[0x450]; void* Texture; char Texture_Name[0x100];
};
static_assert(offsetof(Particle_Data_YS,Red)==0x4f8);
static_assert(offsetof(Particle_Data_YS,Green)==0x548);
static_assert(offsetof(Particle_Data_YS,Blue)==0x598);
static_assert(offsetof(Particle_Data_YS,Alpha)==0x5e8);
static_assert(offsetof(Particle_Data_YS,Dynamic)==0x87f);
static_assert(offsetof(Particle_Data_YS,Texture)==0xcd0);
static_assert(offsetof(Particle_Data_YS,Texture_Name)==0xcd8);
struct Particle_Editor_YS { std::uint8_t Pad0[0x118]; Particle_Data_YS* Data; std::uint8_t Pad120[0x148]; std::uint8_t Refresh; };
static_assert(offsetof(Particle_Editor_YS,Data)==0x118);
static_assert(offsetof(Particle_Editor_YS,Refresh)==0x268);
template<class Fn> Fn Slot_YS(void* object,std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
// Signature from call sites 140161d4c/140161d61: rcx is the sole defined argument;
// rdx is a vtable scratch on release, other volatile registers come from earlier calls.
void Retain_YS(void* p) { Slot_YS<void(*)(void*)>(p,0)(p); }
void Release_YS(void* p) { Slot_YS<void(*)(void*)>(p,1)(p); }
void Erase_Key_YS(Byte_Curve_YS* curve,std::int32_t index) {
    auto* key=curve->Keys.First+index;
    std::memmove(key,key+1,static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(curve->Keys.Last)-reinterpret_cast<std::uintptr_t>(key+1)));
    --curve->Keys.Last;
}
void Resample_YS(Byte_Curve_YS* curve) { leaf::Sample_Byte_Curve_KV(curve,curve->Samples,0x20); }
void Append_Key_YS(Byte_Curve_YS* curve,std::uint8_t value,float time) {
    reimpl::original<std::uint64_t(*)(void*,std::uint8_t,float)>(0x14016f500)(curve,value,time);
}
void Refresh_YS(Particle_Editor_YS* editor) {
    if(editor->Refresh || editor->Data->Dynamic) leaf::Refresh_Particles_YI(editor,1);
}
struct Mode_YS { void* Vtable; std::uint8_t Pad8[0x28]; void* Session; };
static_assert(offsetof(Mode_YS,Session)==0x30);
struct Player_YS { std::uint8_t Pad0[0x68]; void* Context; };
static_assert(offsetof(Player_YS,Context)==0x68);
struct Model_Owner_YS { std::uint8_t Pad0[0x328]; void* Model; std::uint8_t Pad330[8]; void* Light; };
static_assert(offsetof(Model_Owner_YS,Model)==0x328);
static_assert(offsetof(Model_Owner_YS,Light)==0x338);
struct Model_State_YS { std::uint8_t Pad0[0x1ac]; float Direction[3]; };
static_assert(offsetof(Model_State_YS,Direction)==0x1ac);
float Model_Float_YS(std::uintptr_t address,void* model) { return reimpl::original<float(*)(void*,std::int32_t)>(address)(model,-1); }
game_stl::String* Model_Name_YS(void* model) { return reimpl::original<game_stl::String*(*)(void*,std::int32_t)>(0x140273130)(model,-1); }
void Rotate_YS(float* xyz,float angle) {
    const auto magnitude=std::bit_cast<std::uint32_t>(angle)&0x7f800000u;
    const float cosine=magnitude>0x1d000000u ? foundation::Cosine(angle):1.0f;
    const float sine=magnitude>0x1d000000u ? foundation::Sine(angle):angle;
    float x=xyz[0],y=xyz[1];
    xyz[0]=x*cosine-y*sine;
    xyz[1]=x*sine+y*cosine;
}
struct Decal_Batch_YS {
    game_stl::Vector<void*> Objects; std::int32_t Vertices,Indices,Vertex_Buffer,Vertex_Offset,Index_Buffer,Index_Offset;
};
static_assert(sizeof(Decal_Batch_YS)==0x30);
static_assert(offsetof(Decal_Batch_YS,Objects)==0);
static_assert(offsetof(Decal_Batch_YS,Vertices)==0x18);
static_assert(offsetof(Decal_Batch_YS,Indices)==0x1c);
static_assert(offsetof(Decal_Batch_YS,Vertex_Buffer)==0x20);
static_assert(offsetof(Decal_Batch_YS,Vertex_Offset)==0x24);
static_assert(offsetof(Decal_Batch_YS,Index_Buffer)==0x28);
static_assert(offsetof(Decal_Batch_YS,Index_Offset)==0x2c);
struct Decal_Renderer_YS { std::uint8_t Pad0[0x150]; Decal_Batch_YS Batches[14]; };
static_assert(offsetof(Decal_Renderer_YS,Batches)==0x150);
struct View_YS { std::uint8_t Pad0[0x30]; float Near,Far; std::uint8_t Tail[0x2d8]; };
static_assert(offsetof(View_YS,Near)==0x30);
static_assert(offsetof(View_YS,Far)==0x34);
static_assert(sizeof(View_YS)==0x310);
}
namespace leaf {
void Replace_Color_Key_YS(void* self,std::int32_t index,std::uint32_t color,float time) {
    auto* editor=static_cast<Particle_Editor_YS*>(self);
    auto* curve=&editor->Data->Red; Erase_Key_YS(curve,index); Append_Key_YS(curve,static_cast<std::uint8_t>(color),time); Resample_YS(curve);
    curve=&editor->Data->Green; Erase_Key_YS(curve,index); Append_Key_YS(curve,static_cast<std::uint8_t>(color>>8),time); Resample_YS(curve);
    curve=&editor->Data->Blue; Erase_Key_YS(curve,index); Append_Key_YS(curve,static_cast<std::uint8_t>(color>>16),time); Resample_YS(curve);
    Refresh_YS(editor);
}
REIMPL_REPLACE(0x140162150,leaf::Replace_Color_Key_YS);
void Remove_Color_Key_YS(void* self,std::int32_t index) {
    auto* editor=static_cast<Particle_Editor_YS*>(self);
    auto* curve=&editor->Data->Red; Erase_Key_YS(curve,index); Resample_YS(curve);
    curve=&editor->Data->Green; Erase_Key_YS(curve,index); Resample_YS(curve);
    curve=&editor->Data->Blue; Erase_Key_YS(curve,index); Resample_YS(curve);
    Refresh_YS(editor);
}
REIMPL_REPLACE(0x140162400,leaf::Remove_Color_Key_YS);
void Replace_Alpha_Key_YS(void* self,std::int32_t index,std::uint8_t alpha,float time) {
    auto* editor=static_cast<Particle_Editor_YS*>(self); auto* curve=&editor->Data->Alpha;
    Erase_Key_YS(curve,index); Append_Key_YS(curve,alpha,time); Resample_YS(curve); Refresh_YS(editor);
}
REIMPL_REPLACE(0x1401626b0,leaf::Replace_Alpha_Key_YS);
bool Set_Particle_Texture_YS(void* self,const char* name) {
    if(!name) return false;
    auto* editor=static_cast<Particle_Editor_YS*>(self);
    void* texture=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),name,1,1,0);
    auto* data=editor->Data;
    if(data->Texture!=texture) { if(data->Texture) Release_YS(data->Texture); data->Texture=texture; if(texture) Retain_YS(texture); }
    if(!editor->Data->Texture) return false;
    Lowercase_Base_Name_CK(editor->Data->Texture_Name,name);
    return true;
}
REIMPL_REPLACE(0x140161cf0,leaf::Set_Particle_Texture_YS);
void Issue_Global_Cursor_Target_YS(const float* mouse) { Issue_Cursor_Target_Event_YK(engine::ui::HUD_Field<void,0x0>(),mouse); }
REIMPL_REPLACE(0x140037900,leaf::Issue_Global_Cursor_Target_YS);
std::uintptr_t Start_Mode_Thunk_YS(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) { return Start_Game_Mode_YN(self,pass_rdx,pass_r8,pass_r9); }
REIMPL_REPLACE(0x1403b5e10,leaf::Start_Mode_Thunk_YS);
std::uintptr_t Render_Queued_Geometry_Thunk_YS(void* self) { return Render_And_Clear_Queued_Geometry_YL(self); }
REIMPL_REPLACE(0x14013d3f0,leaf::Render_Queued_Geometry_Thunk_YS);
void Open_Mode_Buy_Dialog_YS() {
    auto* mode=*engine::modes::Manager_Field<Mode_YS*,0x38>();
    // Signature from call site 140036263: rcx receiver; result tested in al (slot 30).
    if(!mode || Slot_YS<std::uint8_t(*)(void*)>(mode,30)(mode)!=1) return;
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1) {
        if(*reimpl::at<std::uint8_t>(0x140a62210)) return;
        auto* player=static_cast<Player_YS*>(Current_Pointer(::players::Primary_Field<void>()));
        if(!player) return;
        mode=*engine::modes::Manager_Field<Mode_YS*,0x38>();
        // Signature from call site 1400362a9: rcx only, eax compared to 2 (slot 28).
        auto kind=Slot_YS<std::int32_t(*)(void*)>(mode,28)(mode);
        Open_Skirmish_Buy_Dialog_YL(player->Context,kind==2,*engine::modes::Manager_Field<std::uint32_t,0x18>());
    } else {
        mode=*engine::modes::Manager_Field<Mode_YS*,0x38>();
        if(!::collision::Session_Has_Owner(mode->Session)) Show_Reinforcement_Dialog_YF();
    }
}
REIMPL_REPLACE(0x140036250,leaf::Open_Mode_Buy_Dialog_YS);
void Show_Kicked_Dialog_YS(void* context) {
    Reset_Lobby_Connection_YJ(context);
    if(engine::ui::Deferred_Dialog().Active) return;
    game_stl::WString right,center,left,caption;
    right.Pointer=nullptr; right.Size=0; right.Capacity=7;
    Assign_Wide_Text_TC(&right,reimpl::at<wchar_t>(0x1407ff7e8),0);
    center.Pointer=nullptr; center.Size=0; center.Capacity=7;
    Assign_Wide_Text_TC(&center,reimpl::at<wchar_t>(0x1407ff7e8),0);
    left.Pointer=nullptr; left.Size=0; left.Capacity=7;
    Assign_Wide_Text_TC(&left,reimpl::at<wchar_t>(0x1407fff88),14);
    caption.Pointer=nullptr; caption.Size=0; caption.Capacity=7;
    Assign_Wide_Text_TC(&caption,reimpl::at<wchar_t>(0x140803fb8),27);
    Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x1400792c0)),&caption,&left,&center,&right,nullptr,nullptr,nullptr,nullptr,0);
    game_stl::Tidy(&caption); game_stl::Tidy(&left); game_stl::Tidy(&center); game_stl::Tidy(&right);
}
REIMPL_REPLACE(0x140073160,leaf::Show_Kicked_Dialog_YS);
void Update_Model_Light_YS(void* self) {
    auto* owner=static_cast<Model_Owner_YS*>(self); if(!owner->Light) return;
    const float radians=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
    float xyz[3]={Model_Float_YS(0x140273100,owner->Model),0.0f,0.0f};
    Rotate_YS(xyz,Model_Float_YS(0x1402732b0,owner->Model)*radians);
    const float scalar=Model_Float_YS(0x1402730d0,owner->Model);
    reimpl::original<void(*)(void*,float,const float*)>(0x140136590)(owner->Light,scalar,xyz);
    void* texture=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),Model_Name_YS(owner->Model)->c_str(),1,1,0);
    // Signature from call sites 1403bc05e/1403bc1ac: rcx only, result ignored (slots 0/1).
    if(texture) Retain_YS(texture);
    Set_Referenced_Object_Name_TZ(owner->Light,texture,Model_Name_YS(owner->Model)->c_str());
    xyz[0]=Model_Float_YS(0x1402732e0,owner->Model); xyz[1]=0.0f; xyz[2]=0.0f;
    Rotate_YS(xyz,Model_Float_YS(0x1402732b0,owner->Model)*radians);
    // Signature from call site 1403bc16a: rcx Model, pointer return, slot 15.
    auto* state=Slot_YS<Model_State_YS*(*)(void*)>(owner->Model,15)(owner->Model);
    state->Direction[0]=xyz[0]; state->Direction[1]=xyz[1]; state->Direction[2]=xyz[2];
    if(texture) Release_YS(texture);
}
REIMPL_REPLACE(0x1403bbed0,leaf::Update_Model_Light_YS);
void Render_Decal_Batches_YS(void* self,void** view) {
    auto* renderer=static_cast<Decal_Renderer_YS*>(self); auto* current=static_cast<View_YS*>(*view);
    View_YS saved; Construct_Float_Defaults_KJ(&saved); Copy_View_State_QI(&saved,current);
    current->Near+=(0x1.333334p-2f); current->Far+=(0x1.333334p-2f);
    Dispatch_Box_Layout_By_Mode(current); Update_Camera_Frusta_QP(current); Apply_Camera_Range_TD(current);
    auto* texture=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),reimpl::at<char>(0x14081b7d0),1,1,0);
    reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,texture,0,0);
    for(std::int32_t i=0;i<14;++i) {
        auto& b=renderer->Batches[i];
        if(static_cast<std::int32_t>(b.Objects.Last-b.Objects.First)!=0 && b.Vertices>0) {
            reimpl::original<std::uint64_t(*)(std::uint64_t,std::uint64_t,std::uint64_t,std::uint64_t,std::uint32_t,std::int32_t,std::int32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(0x14013d780)(static_cast<std::uint32_t>(b.Vertex_Buffer),static_cast<std::uint32_t>(b.Vertex_Offset),static_cast<std::uint32_t>(b.Index_Buffer),static_cast<std::uint32_t>(b.Index_Offset),b.Vertices,b.Indices/3,0,i,0,0);
            b.Vertices=0; b.Indices=0; b.Index_Buffer=-1; b.Vertex_Buffer=-1;
        }
        if(b.Objects.Last-b.Objects.First!=0) b.Objects.Last=b.Objects.First;
    }
    Apply_Camera_Range_TD(&saved); Copy_View_State_QI(current,&saved);
    reimpl::original<void(*)(void*)>(0x140140500)(&saved);
}
REIMPL_REPLACE(0x140191c00,leaf::Render_Decal_Batches_YS);
} // namespace leaf

namespace {
struct Effect_YS { std::uint8_t Pad0[0x68]; void* Interface; std::uint8_t Pad70[0xe8]; };
static_assert(offsetof(Effect_YS,Interface)==0x68);
struct Texture_Parameter_YS { std::uint8_t Pad0[0x18]; void* Texture; };
static_assert(offsetof(Texture_Parameter_YS,Texture)==0x18);
struct Effect_Reader_YS { std::uint8_t Pad0[0x30]; Effect_YS* Effect; game_stl::Vector<Texture_Parameter_YS*> Parameters; };
static_assert(offsetof(Effect_Reader_YS,Effect)==0x30);
static_assert(offsetof(Effect_Reader_YS,Parameters)==0x38);
struct Effect_Entry_YS { void* Texture; std::uint8_t Pad8[0x20]; void* Parameter; std::uint8_t Tail[8]; };
static_assert(offsetof(Effect_Entry_YS,Texture)==0);
static_assert(offsetof(Effect_Entry_YS,Parameter)==0x28);
static_assert(sizeof(Effect_Entry_YS)==0x38);
struct Effect_Table_YS { std::uint8_t Pad0[0x68]; void* Interface; std::uint8_t Pad70[0xe8]; Effect_Entry_YS* Entries; std::int32_t Count; };
static_assert(offsetof(Effect_Table_YS,Interface)==0x68);
static_assert(offsetof(Effect_Table_YS,Entries)==0x158);
static_assert(offsetof(Effect_Table_YS,Count)==0x160);
// D3DXPARAMETER_DESC: original stack locals at rsp+30 and rsp+68, each 0x38 bytes.
struct Parameter_Description_YS { const char* Name; std::uint8_t Pad8[0xc]; std::uint32_t Type; std::uint8_t Pad18[0xc]; std::uint32_t Annotations; std::uint8_t Tail[0x10]; };
static_assert(offsetof(Parameter_Description_YS,Name)==0);
static_assert(offsetof(Parameter_Description_YS,Type)==0x14);
static_assert(offsetof(Parameter_Description_YS,Annotations)==0x24);
static_assert(sizeof(Parameter_Description_YS)==0x38);
struct Move_Object_YS { std::uint8_t Pad0[0x78]; float Position[3]; float Rotation[3]; std::uint8_t Pad90[0x18]; void* Movement; std::uint8_t Padb0[0x1e8]; void* Type; };
static_assert(offsetof(Move_Object_YS,Position)==0x78);
static_assert(offsetof(Move_Object_YS,Rotation)==0x84);
static_assert(offsetof(Move_Object_YS,Movement)==0xa8);
static_assert(offsetof(Move_Object_YS,Type)==0x298);
struct Locomotor_YS { void* Vtable; std::uint8_t Pad8[0x20]; Move_Object_YS* Owner; };
static_assert(offsetof(Locomotor_YS,Vtable)==0);
static_assert(offsetof(Locomotor_YS,Owner)==0x28);
struct Movement_YS { std::uint8_t Pad0[0xec]; float Speed; };
static_assert(offsetof(Movement_YS,Speed)==0xec);
}
namespace leaf {


bool Follow_Parent_Offset_YS(void* self,std::uint32_t* status) {
    auto* locomotor=static_cast<Locomotor_YS*>(self); auto* object=locomotor->Owner;
    void* type=object->Type; auto* movement=static_cast<Movement_YS*>(object->Movement);
    if(type && movement) {
        float from[3],to[3]; std::memcpy(from,object->Position,sizeof from); std::memcpy(to,from,sizeof to);
        if(Locomotor_Parent_Offset_Position_OR(self,to)) {
            float euler[20]; Direction_To_Euler_BV(euler,from,to);
            float heading=reimpl::original<float(*)(void*)>(0x14062c3d0)(self);
            Turn_Owner_Heading_JM(self,euler,&heading);
            float speed=collision::Collision_Type_Speed(type,locomotor->Owner);
            float dx=from[0]-to[0],dy=from[1]-to[1],dz=from[2]-to[2];
            float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
            float factor=Movement_Scaled_Factor_PT(type,locomotor->Owner);
            if(factor>0.0f && distance<(movement->Speed*movement->Speed)/(factor*2.0f)) speed=0.0f;
            Update_Movement_Animation_YL(self); Step_Locomotor_Speed_CS(self,speed);
            float angle=((((0x1.921fb6p+1f)*2.0f)/ (360.0f))*locomotor->Owner->Rotation[2]);
            auto bits=std::bit_cast<std::uint32_t>(angle)&0x7f800000u;
            float sine=bits>0x1d000000u?foundation::Sine(angle):angle;
            float cosine=bits>0x1d000000u?foundation::Cosine(angle):1.0f;
            float position[3]={cosine*movement->Speed+locomotor->Owner->Position[0],sine*movement->Speed+locomotor->Owner->Position[1],locomotor->Owner->Position[2]+0.0f};
            // Signature from call site 14062d3b2: rcx self, rdx triple, no result read (slot 95).
            Slot_YS<void(*)(void*,const float*)>(self,95)(self,position); return true;
        }
    }
    *status=0x80650001; return true;
}
REIMPL_REPLACE(0x14062d190,leaf::Follow_Parent_Offset_YS);
} // namespace leaf
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
namespace {
struct Lua_Table_YS { void* Vtable; std::int32_t Refcount; std::uint32_t Padc; game_stl::Vector<void*> Values; };
static_assert(offsetof(Lua_Table_YS,Refcount)==8);
static_assert(offsetof(Lua_Table_YS,Values)==0x10);
struct Pool_Node_YS { Pool_Node_YS* Next; Pool_Node_YS* Prev; void* Value; };
static_assert(offsetof(Pool_Node_YS,Next)==0);
static_assert(offsetof(Pool_Node_YS,Prev)==8);
static_assert(offsetof(Pool_Node_YS,Value)==0x10);
struct Table_Pool_YS { Pool_Node_YS* Head; std::uint64_t Size; };
static_assert(offsetof(Table_Pool_YS,Head)==0);
static_assert(offsetof(Table_Pool_YS,Size)==8);
void Pool_Table_YS(Lua_Table_YS* table) {engine::lua::Queue_Result_Table(table);}
}
namespace leaf {
std::int32_t Lua_Invoke_User_Function_YS(void* state) {
    auto* L=static_cast<lua50::lua_State*>(state);
    return engine::lua::With_User_Invocation(L,[&]{
    auto** userdata=static_cast<void**>(lua_touserdata(L,1)); auto* object=*userdata;
    // Signature from call site 14024a59d: rcx receiver, al used, slot 17.
    std::uint8_t map=Slot_YS<std::uint8_t(*)(void*)>(object,17)(object);
    std::int32_t count=lua_gettop(L);
    auto* args=reinterpret_cast<Lua_Table_YS*>(luascript::Alloc_Lua_Table()); if(args) Retain_YS(args);
    return engine::lua::With_Reference(args,[&]{
    for(std::int32_t i=2;i<=count;++i) {
        lua_pushvalue(L,i); void* value=Read_Lua_Value_YJ(state,map,1,0); if(value) Retain_YS(value);
        engine::lua::With_Reference(value,[&]{
        if(args->Values.Last==args->Values.End) Insert_Ref_Vector_TB(&args->Values,args->Values.Last,&value);
        else { *args->Values.Last=value; if(value) Retain_YS(value); ++args->Values.Last; }
        });
    }
    auto* script=engine::lua::Execution_Context(state);
    Find_Record_Index_By_Key(script,reinterpret_cast<std::uint64_t>(state));
    object=*userdata;
    // LuaUserVar::Function_Call slot 10, implementation 14017d070; signature also in lua_script.hpp.
    auto* results=Slot_YS<Lua_Table_YS*(*)(void*,void*,void*)>(object,10)(object,script,args);
    if(results) Retain_YS(results); return engine::lua::With_Reference(results,[&]{
    Pool_Table_YS(args);
    std::int32_t pushed=0;
    if(results) {
        for(std::int32_t i=0;i<static_cast<std::int32_t>(results->Values.Last-results->Values.First);++i) {
            Push_Script_Value_WF(state,results->Values.First[i]); void* value=results->Values.First[i];
            // LuaVar::Get_Type slot 5, rcx only/eax result at call site 14024a727.
            if(Slot_YS<std::int32_t(*)(void*)>(value,5)(value)==2) Queue_Sole_Reference_UQ(&results->Values.First[i],0,0,0);
            ++pushed;
        }
        Pool_Table_YS(results);
    }
    return pushed;
    });
    });
    });
}
REIMPL_REPLACE(0x14024a570,leaf::Lua_Invoke_User_Function_YS);
} // namespace leaf
namespace {
struct Spline_Mesh_YS {
    std::uint8_t Pad0[0x20]; std::uint8_t Points[0x18]; std::uint8_t Pad38[0xb0];
    std::uint32_t FieldE8; std::uint8_t Padec[0x10]; std::uint32_t FieldFC,Field100;
    std::uint8_t Pad104[0xa0]; std::uint32_t Field1A4,Field1A8; std::uint8_t Pad1ac[4];
    game_stl::Vector<std::uint32_t> Values; std::uint8_t Pad1c8[0x1c]; std::uint32_t Field1E4,Field1E8,Field1EC;
    std::uint8_t Pad1f0[0x30]; void* Texture; game_stl::String Texture_Name; std::uint32_t Field248;
    std::uint8_t Pad24c[4]; game_stl::Vector<std::uint32_t> Other_Values;
    std::uint32_t Field268,Field26C; std::uint8_t Flag270,Flag271;
};
#define CHECK_SPLINE_YS(field,offset) static_assert(offsetof(Spline_Mesh_YS,field)==offset)
CHECK_SPLINE_YS(Points,0x20); CHECK_SPLINE_YS(FieldE8,0xe8); CHECK_SPLINE_YS(FieldFC,0xfc); CHECK_SPLINE_YS(Field100,0x100);
CHECK_SPLINE_YS(Field1A4,0x1a4); CHECK_SPLINE_YS(Field1A8,0x1a8); CHECK_SPLINE_YS(Values,0x1b0);
CHECK_SPLINE_YS(Field1E4,0x1e4); CHECK_SPLINE_YS(Field1E8,0x1e8); CHECK_SPLINE_YS(Field1EC,0x1ec);
CHECK_SPLINE_YS(Texture,0x220); CHECK_SPLINE_YS(Texture_Name,0x228); CHECK_SPLINE_YS(Field248,0x248);
CHECK_SPLINE_YS(Other_Values,0x250); CHECK_SPLINE_YS(Field268,0x268); CHECK_SPLINE_YS(Field26C,0x26c); CHECK_SPLINE_YS(Flag270,0x270); CHECK_SPLINE_YS(Flag271,0x271);
#undef CHECK_SPLINE_YS
}
namespace leaf {
bool Load_Spline_Mesh_YS(void* self,void* input) {return engine::graphics::Load_Terrain_Track(*static_cast<engine::graphics::Terrain_Spline*>(self),*static_cast<ChunkReaderClass*>(input));}
REIMPL_REPLACE(0x1401547a0,leaf::Load_Spline_Mesh_YS);
} // namespace leaf
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
namespace {
struct Tether_Movement_YS { std::uint8_t Pad0[8]; float Position[3]; std::uint8_t Pad14[0x6c]; std::int32_t Index; std::uint8_t Pad84[0x34]; game_stl::Vector<std::uint32_t> Ids; };
static_assert(offsetof(Tether_Movement_YS,Position)==8);
static_assert(offsetof(Tether_Movement_YS,Index)==0x80);
static_assert(offsetof(Tether_Movement_YS,Ids)==0xb8);
struct Tether_Object_YS { void* Vtable; std::uint8_t Pad8[0x20]; void* Owner; std::uint8_t Pad30[0x20]; std::uint32_t Id; std::uint32_t Pad54; std::int32_t Player; std::uint8_t Pad5c[0x4c]; Tether_Movement_YS* Movement; };
static_assert(offsetof(Tether_Object_YS,Owner)==0x28);
static_assert(offsetof(Tether_Object_YS,Id)==0x50);
static_assert(offsetof(Tether_Object_YS,Player)==0x58);
static_assert(offsetof(Tether_Object_YS,Movement)==0xa8);
struct Registry_Owner_YS { std::uint8_t Pad0[0x18]; void* Registry; };
static_assert(offsetof(Registry_Owner_YS,Registry)==0x18);
struct Story_Mode_YS { std::uint8_t Pad0[0xa0]; std::uint8_t Events[0x18]; };
static_assert(offsetof(Story_Mode_YS,Events)==0xa0);
Tether_Object_YS* Find_Tether_Object_YS(std::uint32_t id) {
    auto* game=static_cast<Registry_Owner_YS*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    return static_cast<Tether_Object_YS*>(collision::Find_Object_By_Id(game->Registry,id));
}
void Update_Tether_Scale_YS(void* behavior,Tether_Object_YS* object,void* first,void* second) {
    auto* player=static_cast<Player_YS*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Player));
    float factor=leaf::Get_Object_Pair_Modifier_MC(object,player?player->Context:nullptr,first,second);
    float scale=leaf::Get_Object_Scale_SE(behavior,object);
    leaf::Set_Contained_Float_SD(behavior,object,scale*factor);
}
}
namespace leaf {
void Update_Fleet_Tether_YS(void* self,void* input,void* target) {
    auto* object=static_cast<Tether_Object_YS*>(input); if(!object) return;
    // Signature from call sites 1405699bd/140569bc0: rcx object, edx=4, pointer returned (slot 2).
    auto* behavior=Slot_YS<Tether_Object_YS*(*)(void*,std::uint32_t)>(object,2)(object,4);
    auto* movement=object->Movement; if(!movement || !movement->Index) return;
    auto* fleet=gameobject::Fleet_Target(behavior,behavior->Owner);
    if(target==fleet) {
        auto* mode=*engine::modes::Manager_Field<Story_Mode_YS*,0x38>(); Story_Object_Interaction(&mode->Events,target,object);
        auto* other=Find_Tether_Object_YS(movement->Ids.First[static_cast<std::uint32_t>(movement->Index-1)]); if(!other) return;
        game_stl::Vector<std::uint32_t> ids{}; std::uint32_t id=static_cast<Tether_Object_YS*>(target)->Id;
        Insert_Dword_Reallocate_TA(&ids,nullptr,&id); id=other->Id;
        if(ids.Last==ids.End) Insert_Dword_Reallocate_TA(&ids,ids.Last,&id); else *ids.Last++=id;
        auto* saved_end=ids.End;
        Set_Fleet_Tether_Target_YL(behavior,object,other,0);
        movement=object->Movement; auto* saved_first=ids.First;
        auto* vector=&movement->Ids;
        if(vector!=&ids) {
            const auto count=ids.Last-ids.First;
            if(static_cast<std::uint64_t>(vector->End-vector->First)<static_cast<std::uint64_t>(count)) Discard_And_Grow_Dwords_ST(vector,count);
            std::memmove(vector->First,saved_first,static_cast<std::size_t>(count)*4); vector->Last=vector->First+count;
        }
        movement->Index=0;
        auto* first=Find_Tether_Object_YS(saved_first[0]); auto* second=Find_Tether_Object_YS(saved_first[1]);
        float position[3];
        // Original reuses the vector's first twelve bytes as the first endpoint output.
        Offset_Endpoints_By_Model_Extent_CM(self,first,second,reinterpret_cast<float*>(&ids),position);
        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),reinterpret_cast<float*>(&ids),1);
        movement->Position[0]=position[0]; movement->Position[2]=position[2]; movement->Position[1]=position[1];
        behavior=Slot_YS<Tether_Object_YS*(*)(void*,std::uint32_t)>(object,2)(object,4);
        Update_Tether_Scale_YS(behavior,object,first,second);
        game_stl::Deallocate_Bytes(saved_first,static_cast<std::uint64_t>(saved_end-saved_first)*4);
    } else {
        auto* other=Find_Tether_Object_YS(movement->Ids.First[static_cast<std::uint32_t>(movement->Index+1)]);
        float first_position[10],position[3];
        Offset_Endpoints_By_Model_Extent_CM(self,target,other,first_position,position);
        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),first_position,0);
        movement->Position[0]=position[0]; movement->Position[2]=position[2]; movement->Position[1]=position[1];
        Update_Tether_Scale_YS(behavior,object,target,other);
    }
}
REIMPL_REPLACE(0x140569980,leaf::Update_Fleet_Tether_YS);
} // namespace leaf
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
namespace {
template<std::size_t N>void Construct_Dialog_Name_YS(game_stl::String* name,const char (&text)[N]) {
    game_stl::Construct_Empty(name);
    leaf::Assign_String_TA(name,text,N-1);
}
}
namespace leaf {
void Show_Story_Summary_YS(void* context,void* goals,const char* name,std::int32_t category) {
    auto* manager=engine::ui::Primary_GUI_Field<void,0>(); game_stl::String text;
    if(!*reimpl::at<std::uint8_t>(0x140a62320)) {
        Construct_Dialog_Name_YS(&text,"IDD_STORY_SUMMARY_DIALOG");
        engine::ui::Story_Summary().Dialog=Create_Named_Dialog_UZ(manager,&text,reinterpret_cast<void*>(&Handle_Story_Dialog_Event_YT),0,1,1.0f,1); game_stl::Tidy(&text);
        Construct_Dialog_Name_YS(&text,"IDC_DIALOG_CLOSE_BUTTON");
        Set_Gadget_Visible_NY(manager,engine::ui::Story_Summary().Dialog,reinterpret_cast<std::string*>(&text),0); game_stl::Tidy(&text);
        Construct_Dialog_Name_YS(&text,"IDC_RADIO_ACTIVE");
        engine::ui::Set_Named_Listbox_Visible_Count(manager,engine::ui::Story_Summary().Dialog,reinterpret_cast<std::string*>(&text),1); game_stl::Tidy(&text);
        const bool enabled=*engine::tutorial::Field<std::uint8_t>(0x298)!=0;
        Construct_Dialog_Name_YS(&text,"IDC_RADIO_COMPLETED");
        if(enabled) engine::ui::Set_Named_Listbox_Visible_Count(manager,engine::ui::Story_Summary().Dialog,reinterpret_cast<std::string*>(&text),1);
        else Set_Gadget_Visible_NY(manager,engine::ui::Story_Summary().Dialog,reinterpret_cast<std::string*>(&text),0);
        game_stl::Tidy(&text);
        Construct_Dialog_Name_YS(&text,"IDC_RADIO_ACTIVE");
        Dispatch_Gadget_Flag21_BS(manager,engine::ui::Story_Summary().Dialog,reinterpret_cast<std::string*>(&text),1); game_stl::Tidy(&text);
        engine::ui::Story_Summary().Active_Filter=1; audio::Speech_Completion_Flag()=1;
        if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
            void* mode=*engine::modes::Manager_Field<void*,0x38>();
            // Signature from call site 140107674: rcx only, eax used (slot 28).
            std::int32_t kind=mode?Slot_YS<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
            mode=*engine::modes::Manager_Field<void*,0x38>();
            if(kind==0) reimpl::original<std::int32_t(*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());
            // Signature from call site 14010769b: rcx only, no result used (slot 7).
            else if(mode) Slot_YS<void(*)(void*)>(mode,7)(mode);
        }
        text.Size=15; text.Capacity=15; std::memcpy(text.Buffer,"IDC_STORY_RECAP\000",16);
        engine::ui::Set_Named_Control_Active_By_Id(manager,engine::ui::Story_Summary().Dialog,reinterpret_cast<std::string*>(&text),false); game_stl::Tidy(&text);
    }
    engine::ui::Story_Summary().Goals=static_cast<engine::story::Dialog_Record_Table*>(goals);
    engine::ui::Story_Summary().Cache=context;
    Construct_Dialog_Name_YS(&text,"IDC_SUMMARY_DIALOG_ABANDON");
    Set_Gadget_Visible_NY(manager,engine::ui::Story_Summary().Dialog,reinterpret_cast<std::string*>(&text),0); game_stl::Tidy(&text);
    Rebuild_Goal_List_UZ();
    if(!*reimpl::at<std::uint8_t>(0x140a62320)) Start_Story_Goal_YM(name,category);
    if(engine::ui::Story_Summary().Selected==-1) {
        if(engine::ui::Story_Summary().Goals->Records.Count==0) { *reimpl::at<std::uint8_t>(0x140a62320)=1; return; }
        engine::ui::Story_Summary().Selected=0;
    }
    text.Pointer=nullptr; text.Size=0; text.Capacity=15; Assign_String_TA(&text,"IDC_GOAL_LIST",13);
    engine::ui::Select_Named_Listbox_Id(manager,engine::ui::Story_Summary().Dialog,reinterpret_cast<std::string*>(&text),engine::ui::Story_Summary().Selected); game_stl::Tidy(&text);
    engine::ui::Story_Summary().Record=Select_Story_Goal_KU(nullptr,0); *reimpl::at<std::uint8_t>(0x140a62320)=1;
}
REIMPL_REPLACE(0x140107280,leaf::Show_Story_Summary_YS);
} // namespace leaf
#include <windows.h>
#include <d3d9.h>
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
namespace {
// alD3dTerrainRender RTTI at 14081b610; constructor 14018e060.
struct Terrain_Renderer_YS {
    void* Vtable; void* Terrain; std::int32_t Columns,Rows; DynamicVectorClass<void*> Patches;
    std::uint32_t Vertex_Format,Pad34; IDirect3DIndexBuffer9* Indices;
    std::uint64_t Buffers[5]; std::uint64_t Invalid_Handles[4];
    std::uint64_t Pointers88[2]; std::uint64_t Invalid98[2]; std::uint64_t PointerA8;
    std::uint64_t InvalidB0[2]; std::uint64_t PointerC0; std::uint64_t InvalidC8[2];
    std::uint8_t Padd8[0x20]; std::uint64_t ResourcesF8[3]; std::int32_t Handle110; std::uint8_t Pad114[4];
    void* Tree; std::uint64_t Resources120[3]; std::uint8_t Pad138[0x18]; Decal_Batch_YS Batches[14];
    std::uint32_t Capacity; std::uint8_t Pad3f4[4]; std::uint64_t Tail_Pointers[3]; std::uint8_t Flag;
};
#define CHECK_TERRAIN_YS(field,offset) static_assert(offsetof(Terrain_Renderer_YS,field)==offset)
CHECK_TERRAIN_YS(Vtable,0); CHECK_TERRAIN_YS(Terrain,8); CHECK_TERRAIN_YS(Columns,0x10); CHECK_TERRAIN_YS(Rows,0x14); CHECK_TERRAIN_YS(Patches,0x18);
CHECK_TERRAIN_YS(Vertex_Format,0x30); CHECK_TERRAIN_YS(Indices,0x38); CHECK_TERRAIN_YS(Buffers,0x40); CHECK_TERRAIN_YS(Invalid_Handles,0x68);
CHECK_TERRAIN_YS(Pointers88,0x88); CHECK_TERRAIN_YS(Invalid98,0x98); CHECK_TERRAIN_YS(PointerA8,0xa8); CHECK_TERRAIN_YS(InvalidB0,0xb0);
CHECK_TERRAIN_YS(PointerC0,0xc0); CHECK_TERRAIN_YS(InvalidC8,0xc8); CHECK_TERRAIN_YS(ResourcesF8,0xf8); CHECK_TERRAIN_YS(Handle110,0x110);
CHECK_TERRAIN_YS(Tree,0x118); CHECK_TERRAIN_YS(Resources120,0x120); CHECK_TERRAIN_YS(Batches,0x150); CHECK_TERRAIN_YS(Capacity,0x3f0); CHECK_TERRAIN_YS(Tail_Pointers,0x3f8); CHECK_TERRAIN_YS(Flag,0x410);
#undef CHECK_TERRAIN_YS

}
namespace leaf {
void* Construct_Terrain_Renderer_YS(void* self,void* terrain) {
    return engine::graphics::Construct_Terrain_Renderer_With_Shared_Quality(self,terrain);
}
REIMPL_REPLACE(0x14018e060,leaf::Construct_Terrain_Renderer_YS);
} // namespace leaf

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
namespace {
// Locomotor path and movement fields read by 14063abe0; original class names unknown.
struct Motion_Path_YS { std::uint8_t Pad0[0x18]; std::uint8_t Segments[0x44]; std::uint8_t Ignore_Grid; std::uint8_t Pad5d[3]; std::uint32_t Index; std::uint8_t Pad64[8]; std::uint8_t Turned,Queued; };
static_assert(offsetof(Motion_Path_YS,Segments)==0x18); static_assert(offsetof(Motion_Path_YS,Ignore_Grid)==0x5c); static_assert(offsetof(Motion_Path_YS,Index)==0x60); static_assert(offsetof(Motion_Path_YS,Turned)==0x6c); static_assert(offsetof(Motion_Path_YS,Queued)==0x6d);
struct Path_Movement_YS { std::uint8_t Pad0[0x48]; std::uint32_t Mode; std::uint8_t Pad4c[0xa0]; float Speed; std::uint8_t Padf0[0x10c]; float Lateral; };
static_assert(offsetof(Path_Movement_YS,Mode)==0x48); static_assert(offsetof(Path_Movement_YS,Speed)==0xec); static_assert(offsetof(Path_Movement_YS,Lateral)==0x1fc);
struct Motion_Type_YS { std::uint8_t Pad0[0x3bc]; float Lateral_Rate; };
static_assert(offsetof(Motion_Type_YS,Lateral_Rate)==0x3bc);
Motion_Path_YS* Last_Path_YS(void* movement) { return static_cast<Motion_Path_YS*>(collision::Collision_Last_Ticket(movement)); }
Motion_Path_YS* Previous_Path_YS(void* movement) { return reimpl::original<Motion_Path_YS*(*)(void*)>(0x140556960)(movement); }
void Set_Motion_Mode_YS(void* movement) { tiny::Set_Dword_Field<0x48>(movement,0x23); }
float Root_YS(float value) { return foundation::Square_Root(value); }
float Abs_YS(float value) { return static_cast<float>(foundation::Absolute(static_cast<double>(value))); }
float Min_YS(float a,float b) { return a<b?a:b; }
void Sin_Cos_YS(float heading,float& sine,float& cosine) {
    float angle=heading*0.017453292f; // 1408007dc * 1408007d4 / 1408007f4.
    bool large=(std::bit_cast<std::uint32_t>(angle)&0x7f800000u)>0x1d000000u;
    sine=large?foundation::Sine(angle):angle;
    cosine=large?foundation::Cosine(angle):1.0f;
}
void Normalize_YS(float* p) { float length=Root_YS((p[0]*p[0]+p[1]*p[1])+p[2]*p[2]); if(length>0) { float inverse=1.0f/length; for(int i=0;i<3;++i) p[i]*=inverse; } }
}
namespace leaf {
bool Advance_Path_Movement_YS(void* self) {
    auto* locomotor=static_cast<Locomotor_YS*>(self);
    auto* movement=static_cast<Path_Movement_YS*>(locomotor->Owner->Movement);
    auto* type=static_cast<Motion_Type_YS*>(locomotor->Owner->Type);
    auto* path=Last_Path_YS(movement);
    float speed=collision::Collision_Type_Speed(type,locomotor->Owner);
    float residual=Scaled_Field_38C_By_Mode(type);
    // Signature from call site 14063ac84: slot 92, rcx self, xmm0 float result.
    float acceleration=Slot_YS<float(*)(void*)>(self,92)(self);
    if(speed==0) return true;
    if(path && !path->Queued) Set_Motion_Mode_YS(movement);
    if(Update_Movement_Speed_UL(self)) return true;
    const float initial_speed=movement->Speed;
    const auto mode=movement->Mode;
    float remaining=initial_speed;
    if(((mode-0x21u)&0xfffffffdu)==0) residual=(initial_speed/speed)*residual;
    float saved_residual=residual;
    auto fail=[&]() {
        void* game_mode=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 14063b473: slot 70, rcx mode, pointer result.
        void* manager=Slot_YS<void*(*)(void*)>(game_mode,70)(game_mode);
        if(manager) Create_Indexed_Collision_UC(manager,locomotor->Owner);
        return true;
    };
    auto commit=[&](float* position) {
        // Signature from call sites 14063b3ae/14063b3e2/14063b5e8: slot 95,
        // rcx locomotor and rdx three-float position, return ignored.
        Slot_YS<void(*)(void*,const float*)>(self,95)(self,position);
    };
    for(;;) {
        float position[3]; std::memcpy(position,locomotor->Owner->Position,sizeof(position));
        const float start_x=position[0],start_y=position[1];
        if(!path || reimpl::original<bool(*)(void*)>(0x1405c5910)(path)) {
            auto* next=Previous_Path_YS(movement);
            if(!next || !next->Queued || mode==0x14) {
                Set_Motion_Mode_YS(movement);
                float sine,cosine; Sin_Cos_YS(locomotor->Owner->Rotation[2],sine,cosine);
                float direction[3]={cosine,sine,0}; Normalize_YS(direction);
                for(int i=0;i<3;++i) position[i]+=direction[i]*remaining;
                if((path && path->Ignore_Grid) || Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),locomotor->Owner,position,0)) { commit(position); return true; }
                return fail();
            }
            static_cast<LocomotorDataPackClass*>(static_cast<void*>(movement))->LocomotorDataPackClass::Pop_Last_Queued_Element(locomotor->Owner);
            path=next;
        }
        float delta[3]={0,0,0};
        if(!Get_Path_Segment_Delta(path,path->Index,delta)) return true;
        delta[2]=0;
        float length=Root_YS((delta[1]*delta[1]+delta[0]*delta[0])+delta[2]*delta[2]);
        if(length>0) { float inverse=1.0f/length; for(int i=0;i<3;++i) delta[i]*=inverse; }
        float bisector[4]; behaviors::Locomotor_Path_Bisector(path,bisector,locomotor->Owner);
        if(!(static_cast<double>(bisector[2]*(start_x-bisector[0])+bisector[3]*(start_y-bisector[1])) < -0.001)) { Advance_Progress_SG(path); continue; }
        float orientation[3]={0,0,0},steering[3];
        auto* latest=Last_Path_YS(locomotor->Owner->Movement);
        if(!latest) { std::memcpy(orientation,locomotor->Owner->Rotation,sizeof(orientation)); steering[0]=steering[1]=steering[2]=0; }
        else Compute_Path_Heading_UA(self,latest,latest->Index,locomotor->Owner->Position,1,0,orientation,steering);
        if(residual>0) { Advance_Turn_Toward_Target_YL(self,orientation,&saved_residual); residual=saved_residual; if(residual>0 && !path->Turned) path->Turned=1; }
        if(initial_speed==0) return true;
        auto* current_movement=static_cast<Path_Movement_YS*>(locomotor->Owner->Movement);
        auto* current_type=static_cast<Motion_Type_YS*>(locomotor->Owner->Type);
        float sine,cosine; Sin_Cos_YS(locomotor->Owner->Rotation[2],sine,cosine);
        float dot=(steering[0]*-sine+steering[1]*cosine)+steering[2]*0.0f;
        float lateral=current_movement->Lateral,rate=current_type->Lateral_Rate;
        if(dot>lateral) lateral+=Min_YS(dot-lateral,rate);
        else if(lateral>dot) lateral-=Min_YS(lateral-dot,rate);
        float base_speed=collision::Collision_Type_Speed(current_type,locomotor->Owner);
        float limit=current_movement->Speed/base_speed;
        lateral=(-limit>lateral)?-limit:Min_YS(limit,lateral);
        current_movement->Lateral=lateral;
        float direction[3]={-sine*lateral,cosine*lateral,lateral*0.0f};
        Sin_Cos_YS(locomotor->Owner->Rotation[2],sine,cosine);
        direction[0]+=cosine; direction[1]=sine+direction[1]; direction[2]+=0.0f; Normalize_YS(direction);
        float dx=delta[0],dy=delta[1]; length=Root_YS(dy*dy+dx*dx);
        if(static_cast<double>(length)>0) { float inverse=1.0f/length; dx*=inverse; dy*=inverse; }
        float tangent_x=-bisector[3],tangent_y=bisector[2];
        float alignment=Abs_YS(bisector[2]*dy+dx*tangent_x);
        float determinant=dx*tangent_y-dy*tangent_x;
        if(alignment==1 || determinant==0) { Advance_Progress_SG(path); residual=saved_residual; continue; }
        float t=((bisector[0]-start_x)*dy-(bisector[1]-start_y)*dx)/determinant;
        float distance_x=start_x-(bisector[0]+t*tangent_x),distance_y=start_y-(bisector[1]+t*tangent_y);
        float distance=Root_YS(distance_y*distance_y+distance_x*distance_x);
        float projection=(delta[0]*direction[0]+delta[1]*direction[1])+direction[2]*delta[2];
        if(projection==0) { Advance_Progress_SG(path); residual=saved_residual; continue; }
        float travel=Abs_YS(distance/projection),step=remaining>travel?travel:remaining;
        for(int i=0;i<3;++i) position[i]+=direction[i]*step;
        if(!path->Ignore_Grid && !Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),locomotor->Owner,position,0)) return fail();
        if(remaining>travel) { Advance_Progress_SG(path); remaining-=travel; commit(position); residual=saved_residual; continue; }
        float overflow=travel-remaining; remaining=0; commit(position);
        float path_length=Path_Length_After_CD(path->Segments,path->Index+1);
        auto* next=Previous_Path_YS(movement);
        float braking=(initial_speed*initial_speed)/(acceleration*2.0f);
        if(!(static_cast<double>(braking)>static_cast<double>(path_length)+static_cast<double>(overflow))) return true;
        if(!next || !next->Queued) Set_Motion_Mode_YS(movement);
        return true;
    }
}
REIMPL_REPLACE(0x14063abe0,leaf::Advance_Path_Movement_YS);
}
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
namespace {
struct Oriented_Rect_YS { float Axis[2],Perpendicular[2],Center[2],Extent[2]; };
static_assert(sizeof(Oriented_Rect_YS)==0x20); static_assert(offsetof(Oriented_Rect_YS,Axis)==0); static_assert(offsetof(Oriented_Rect_YS,Perpendicular)==8); static_assert(offsetof(Oriented_Rect_YS,Center)==0x10); static_assert(offsetof(Oriented_Rect_YS,Extent)==0x18);
struct Formation_Order_YS { float Position[3]; std::uint8_t Data[0x53]; std::uint8_t Special; std::uint8_t Tail[8]; };
static_assert(sizeof(Formation_Order_YS)==0x68); static_assert(offsetof(Formation_Order_YS,Position)==0); static_assert(offsetof(Formation_Order_YS,Data)==0xc); static_assert(offsetof(Formation_Order_YS,Special)==0x5f);
struct Formation_YS { game_stl::Vector<void*> Objects; std::uint8_t Pad18[0x1ac]; std::uint32_t Owner; std::uint8_t Pad1c8[0x88]; float Extent[2]; Oriented_Rect_YS Last_Rect; };
static_assert(offsetof(Formation_YS,Objects)==0); static_assert(offsetof(Formation_YS,Owner)==0x1c4); static_assert(offsetof(Formation_YS,Extent)==0x250); static_assert(offsetof(Formation_YS,Last_Rect)==0x258);
struct Formation_Type_YS { std::uint8_t Pad0[0x169c]; std::uint32_t Category; };
static_assert(offsetof(Formation_Type_YS,Category)==0x169c);
struct Formation_Object_YS { void* Vtable; std::uint8_t Pad8[0x48]; std::uint32_t Id; std::uint8_t Pad54[0x54]; void* Movement; std::uint8_t Padb0[0x1e8]; Formation_Type_YS* Type; };
static_assert(offsetof(Formation_Object_YS,Vtable)==0); static_assert(offsetof(Formation_Object_YS,Id)==0x50); static_assert(offsetof(Formation_Object_YS,Movement)==0xa8); static_assert(offsetof(Formation_Object_YS,Type)==0x298);
struct Rect_Node_YS { Rect_Node_YS* Next; Rect_Node_YS* Prev; std::int32_t Key; Oriented_Rect_YS Rect; std::uint8_t Pad34[4]; };
static_assert(sizeof(Rect_Node_YS)==0x38); static_assert(offsetof(Rect_Node_YS,Next)==0); static_assert(offsetof(Rect_Node_YS,Prev)==8); static_assert(offsetof(Rect_Node_YS,Key)==0x10); static_assert(offsetof(Rect_Node_YS,Rect)==0x14);
struct Rect_Map_YS { std::uint8_t Traits; std::uint8_t Pad1[3]; float Load; Rect_Node_YS* Head; std::uint64_t Size; game_stl::Vector<Rect_Node_YS*> Buckets; std::uint64_t Mask,Max_Index; };
static_assert(sizeof(Rect_Map_YS)==0x40); static_assert(offsetof(Rect_Map_YS,Traits)==0); static_assert(offsetof(Rect_Map_YS,Load)==4); static_assert(offsetof(Rect_Map_YS,Head)==8); static_assert(offsetof(Rect_Map_YS,Size)==0x10); static_assert(offsetof(Rect_Map_YS,Buckets)==0x18); static_assert(offsetof(Rect_Map_YS,Mask)==0x30); static_assert(offsetof(Rect_Map_YS,Max_Index)==0x38);
struct Formation_Query_YS { float Start[3],Finish[3]; void* Object; std::uint32_t Owner,Zero; std::uint64_t Zero28; float One; std::uint32_t One_Half,Zero38; std::uint8_t Flag3c; std::uint8_t Zero3d[2]; std::uint8_t Flag3f; std::uint16_t Zero40; std::uint8_t Tail[6]; };
static_assert(sizeof(Formation_Query_YS)==0x48); static_assert(offsetof(Formation_Query_YS,Start)==0); static_assert(offsetof(Formation_Query_YS,Finish)==0xc); static_assert(offsetof(Formation_Query_YS,Object)==0x18); static_assert(offsetof(Formation_Query_YS,Owner)==0x20); static_assert(offsetof(Formation_Query_YS,Zero)==0x24); static_assert(offsetof(Formation_Query_YS,Zero28)==0x28); static_assert(offsetof(Formation_Query_YS,One)==0x30); static_assert(offsetof(Formation_Query_YS,One_Half)==0x34); static_assert(offsetof(Formation_Query_YS,Zero38)==0x38); static_assert(offsetof(Formation_Query_YS,Flag3c)==0x3c); static_assert(offsetof(Formation_Query_YS,Zero3d)==0x3d); static_assert(offsetof(Formation_Query_YS,Flag3f)==0x3f); static_assert(offsetof(Formation_Query_YS,Zero40)==0x40);
struct Mode_Registry_YS { void* Vtable; std::uint8_t Pad8[0x10]; void* Registry; };
static_assert(offsetof(Mode_Registry_YS,Registry)==0x18);
Formation_Object_YS* Formation_Object_At_YS(void* formation,std::uint32_t index) { return reimpl::original<Formation_Object_YS*(*)(void*,std::uint32_t)>(0x14041b480)(formation,index); }
Formation_Order_YS* Formation_Order_At_YS(void* formation) { return static_cast<Formation_Order_YS*>(foundation::Last_Formation_Order(formation)); }
bool Rect_Intersects_YS(const void* a,const void* b) { return reimpl::original<bool(*)(const void*,const void*)>(0x14020d690)(a,b); }
void Destroy_Rect_Map_YS(Rect_Map_YS* map) { reimpl::original<void(*)(void*)>(0x140325eb0)(map); }
std::uint32_t Formation_Count_YS(Formation_YS* formation) { return static_cast<std::uint32_t>(formation->Objects.Last-formation->Objects.First); }
// Original class names unknown: slots are typed from the two call sites.
bool Formation_Special_Object_YS(void* object) {
    // 14043d86b and 14043e02d: slot 2, rcx object, edx=1, pointer result.
    void* behavior=Slot_YS<void*(*)(void*,std::uint32_t)>(object,2)(object,1);
    // 14043d879 and 14043e03b: slot 70, sole defined argument rcx, al result.
    return behavior && Slot_YS<bool(*)(void*)>(behavior,70)(behavior);
}
Rect_Node_YS* Find_Rect_YS(Rect_Map_YS* map,std::uint32_t id) {
    std::uint32_t value=(id^0xdeadbeefu)&0x7fffffffu;
    auto hash=static_cast<std::int32_t>((value%0x1f31du)*0x41a7u-(value/0x1f31du)*0xb14u);
    if(hash<0) hash=static_cast<std::int32_t>(static_cast<std::uint32_t>(hash)+0x7fffffffu);
    auto bucket=static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&map->Mask;
    auto* node=map->Buckets.First[bucket*2+1];
    if(node==map->Head) return nullptr;
    while(node->Key>static_cast<std::int32_t>(id)) { if(node==map->Buckets.First[bucket*2]) return nullptr; node=node->Prev; }
    if(node->Key<static_cast<std::int32_t>(id) || node==map->Head) return nullptr;
    return node;
}
}
namespace leaf {
bool Find_Formation_Placement_YS(void* self,const float* center,const float* axis,const float* direction,std::uint8_t check_origin,std::uint8_t alternate,void* rectangles,void* ignored_objects,std::uint8_t force) {
    auto* formation=static_cast<Formation_YS*>(self);
    bool special=Formation_Order_At_YS(self)->Special!=0;
    float margin=*engine::config::Game_Constants_Field<float,0x14ec>(),extra=*engine::config::Game_Constants_Field<float,0x14f0>();
    Oriented_Rect_YS rect;
    reimpl::original<void*(*)(void*)>(0x14020cfb0)(&rect);
    rect.Center[0]=center[0]; rect.Center[1]=center[1]; rect.Extent[0]=margin+formation->Extent[0]; rect.Extent[1]=formation->Extent[1]+margin;
    rect.Axis[0]=axis[0]; rect.Axis[1]=axis[1]; rect.Perpendicular[0]=std::bit_cast<float>(std::bit_cast<std::uint32_t>(axis[1])^0x80000000u); rect.Perpendicular[1]=axis[0];
    Oriented_Rect_YS backup; Copy_Oriented_Rect_BV(&backup,&rect);
    void* game_mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 14043d7be: mode slot 71, rcx only, pointer result.
    void* spatial=Slot_YS<void*(*)(void*)>(game_mode,71)(game_mode);
    if(!spatial) return false;
    auto* first=Formation_Object_At_YS(self,0); if(!first) return false;
    bool categories56=true,categories9=true,all_special=true;
    for(std::uint32_t i=0;i<Formation_Count_YS(formation);++i) {
        auto* object=Formation_Object_At_YS(self,i); if(!object) continue;
        if(object->Type->Category-5u>1u) categories56=false;
        if(object->Type->Category!=9) categories9=false;
        if(!Formation_Special_Object_YS(object)) all_special=false;
    }
    std::uint32_t owner=formation->Owner;
    void* lookup=foundation::Get_Movement_Class_Manager();
    auto grid_mask=Find_I32_Value_By_Key_JL(lookup,owner);
    bool secondary=false,failed=false,have_backup=false;
    float origin[3]={rect.Center[0],rect.Center[1],0},offset=0;
    if(special) for(std::uint32_t i=0;i<Formation_Count_YS(formation);++i) { auto* object=Formation_Object_At_YS(self,i); if(object) Set_Object_Byte_State_NG(self,object,1); }
    auto* prior=static_cast<game_stl::Vector<Oriented_Rect_YS>*>(rectangles);
    auto* ignored=static_cast<game_stl::Vector<void*>*>(ignored_objects);
    bool accept=false;
    for(std::uint32_t attempt=0;attempt<40;++attempt) {
        float candidate[3],distance=offset+0.0f;
        const auto side=attempt&7u;
        if(side<4 || special) {
            if(!alternate || failed || secondary) { for(int k=0;k<3;++k) candidate[k]=distance*direction[k]; }
            else { float sign=(attempt&1u)?-0.75f:1.0f; distance*=0.5f; for(int k=0;k<3;++k) candidate[k]=(distance*direction[k])*sign; }
            for(int k=0;k<3;++k) candidate[k]+=origin[k];
            offset+=7.0f;
        } else {
            float radius=Min_YS(rect.Extent[0],rect.Extent[1]); distance-=28.0f;
            if(alternate && !failed && !secondary) distance*=0.5f;
            constexpr float sides[]{1,0,0,1,-1,0,0,-1}; // verified {1,0,0,1,-1,0,0,-1}.
            candidate[2]=(distance*direction[2]+origin[2])+0.0f;
            candidate[1]=(distance*direction[1]+origin[1])+radius*sides[(side-4)*2+1];
            candidate[0]=(distance*direction[0]+origin[0])+radius*sides[(side-4)*2];
        }
        rect.Center[0]=candidate[0]; rect.Center[1]=candidate[1];
        if(check_origin && Oriented_Rect_Contains_Point_BV(&rect,origin)) { continue; }
        bool collision=false;
        for(auto* p=prior->First;p!=prior->Last;++p) if(Rect_Intersects_YS(&rect,p)) { collision=true; break; }
        if(collision) continue;
        bool allowed=Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),first,candidate,grid_mask);
        // 14017dc70 is the folded constant-true routine; no arguments are read.
        bool shape_allowed=::folded::Return_True();
        if(!allowed || !shape_allowed) {
            if(special) { for(std::uint32_t i=0;i<Formation_Count_YS(formation);++i) { auto* object=Formation_Object_At_YS(self,i); if(object) Set_Object_Byte_State_NG(self,object,0); } accept=true; break; }
            if(have_backup) { rect=backup; break; }
            failed=true; continue;
        }
        if(failed) { secondary=true; failed=false; have_backup=true; }
        if(secondary) {
            have_backup=secondary;
            if(!reimpl::original<bool(*)(void*,const float*,const float*,std::uint32_t,std::uint32_t)>(0x14050ee10)(&engine::modes::Collision_Grid(),origin,candidate,owner,0)) continue;
            std::uint32_t query_flag=0;
            auto* finder=engine::modes::Land_Pathfinder();
            if(!reimpl::original<bool(*)(void*,const float*,const float*,std::uint32_t,std::uint32_t*)>(0x1405a4c10)(finder,origin,candidate,owner,&query_flag)) {
                Formation_Query_YS query; std::memcpy(query.Start,origin,12); std::memcpy(query.Finish,candidate,12);
                query.Object=first; query.Owner=owner; query.Zero=0; query.Zero28=0; query.One=1.0f; query.One_Half=0x3fc00000; query.Zero38=0; query.Flag3c=1; query.Zero3d[0]=query.Zero3d[1]=0; query.Flag3f=1; query.Zero40=0;
                // Original frame reserves 0x50 bytes for this path output (callee uses 0x48).
                alignas(8) std::uint8_t path_output[0x50]; Init_Default_Record(path_output);
                void* manager=reimpl::original<void*(*)()>(0x1403b7cb0)();
                bool long_path=false;
                if(static_cast<std::uint8_t>(Refine_Path_Clearance_YO(manager,&query,path_output))) { float x=origin[0]-candidate[0],y=origin[1]-candidate[1],z=origin[2]-candidate[2]; float direct=Root_YS((y*y+x*x)+z*z); float path_length=Compute_Path_Length_BU(path_output); long_path=path_length>direct*1.8f; }
                reinterpret_cast<LocomotorSubObject*>(path_output)->~LocomotorSubObject();
                if(long_path) continue;
            }
        }
        Rect_Map_YS map; map.Traits=0; map.Load=0; map.Head=nullptr; map.Size=0;
        auto* head=static_cast<Rect_Node_YS*>(game_stl::Game_New(0x38)); head->Next=head; head->Prev=head; map.Head=head;
        map.Buckets.First=map.Buckets.Last=map.Buckets.End=nullptr; map.Mask=7; map.Max_Index=8; map.Load=1;
        Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(head));
        game_stl::Vector<std::uint32_t> ids; ids.First=ids.Last=ids.End=nullptr;
        bool enough_space=true;
        {
            for(std::uint32_t i=0;i<Formation_Count_YS(formation);++i) {
                auto* object=Formation_Object_At_YS(self,i); if(!object || !object->Movement) continue;
                float displacement[3]; if(!reimpl::original<bool(*)(void*,void*,float*)>(0x14041a8d0)(self,object,displacement)) continue;
                Oriented_Rect_YS object_rect; Copy_Oriented_Rect_BV(&object_rect,&rect);
                object_rect.Center[1]=(displacement[0]*object_rect.Axis[1]+object_rect.Center[1])+displacement[1]*object_rect.Perpendicular[1];
                object_rect.Center[0]=displacement[1]*object_rect.Perpendicular[0]+(displacement[0]*object_rect.Axis[0]+object_rect.Center[0]);
                collision::Collision_Object_Dimensions(object,&object_rect.Extent[0],&object_rect.Extent[1]); object_rect.Extent[0]+=margin; object_rect.Extent[1]+=margin;
                struct Integer_Rect_YS { std::uint32_t Id; Oriented_Rect_YS Rect; } value; static_assert(offsetof(Integer_Rect_YS,Rect)==4);
                value.Id=object->Id; Copy_Oriented_Rect_BV(&value.Rect,&object_rect);
                std::uint8_t insert_result[0xb8]; Insert_Integer_Rect_NZ(&map,insert_result,&value);
            }
            Copy_Oriented_Rect_BV(&backup,&rect);
            Oriented_Rect_YS query_rect; Copy_Oriented_Rect_BV(&query_rect,&rect); query_rect.Extent[0]+=extra; query_rect.Extent[1]+=extra;
            Find_Type16_Spatial_Ids_VR(spatial,&query_rect,&ids);
            float occupied=0;
            for(std::uint32_t i=0;i<static_cast<std::uint64_t>(ids.Last-ids.First);++i) {
                auto* mode=static_cast<Mode_Registry_YS*>(*engine::modes::Manager_Field<void*,0x38>());
                auto* object=static_cast<Formation_Object_YS*>(collision::Find_Object_By_Id(mode->Registry,ids.First[i]));
                if(!object || !GameObject_Can_Move_OP(object)) continue;
                bool ignored_object=false; for(auto* p=ignored->First;p!=ignored->Last;++p) if(*p==object) { ignored_object=true; break; } if(ignored_object) continue;
                if(!all_special && (categories56 || categories9) && object->Type->Category==5 && !Formation_Special_Object_YS(object)) continue;
                Oriented_Rect_YS obstacle; reimpl::original<void*(*)(void*)>(0x14020cfb0)(&obstacle); Get_Movement_Bounds_MY(object,&obstacle);
                have_backup=true;
                for(std::uint32_t j=0;j<Formation_Count_YS(formation);++j) {
                    auto* member=Formation_Object_At_YS(self,j); if(!member) continue;
                    auto* node=Find_Rect_YS(&map,member->Id); if(!node) continue;
                    Oriented_Rect_YS member_rect; Copy_Oriented_Rect_BV(&member_rect,&node->Rect);
                    if(Rect_Intersects_YS(&member_rect,&obstacle) && Object_Categories_Compatible_NE(member,object) && !reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(member,object)) {
                        Set_Object_Byte_State_NG(self,member,0); have_backup=false; if(!special) break;
                    }
                }
                if(!have_backup && object->Type) { enough_space=false; occupied+=obstacle.Extent[0]*obstacle.Extent[1]; }
            }
            if(!enough_space && !special && occupied>(rect.Extent[1]*rect.Extent[0])*0.15f) enough_space=false; else enough_space=true;
        }
        if(ids.First) game_stl::Free_Storage(&ids); Destroy_Rect_Map_YS(&map);
        if(!enough_space) { have_backup=secondary; continue; }
        accept=true; break;
    }
    if(!accept && !force) return false;
    Formation_Order_YS order; auto* current=Formation_Order_At_YS(self); std::memcpy(order.Data,current->Data,sizeof(order.Data)); order.Special=current->Special; std::memcpy(order.Tail,current->Tail,sizeof(order.Tail));
    order.Position[0]=backup.Center[0]; order.Position[1]=backup.Center[1]; order.Position[2]=0;
    reimpl::original<void(*)(void*,std::uint32_t,const void*)>(0x140423e70)(self,0,&order);
    if(prior->Last==prior->End) Insert_Rect32_SM(prior,prior->Last,&backup); else { Copy_Oriented_Rect_BV(prior->Last,&backup); ++prior->Last; }
    if(&formation->Last_Rect!=&backup) { std::memcpy(formation->Last_Rect.Axis,backup.Axis,16); }
    formation->Last_Rect.Center[0]=backup.Center[0]; formation->Last_Rect.Center[1]=backup.Center[1]; formation->Last_Rect.Extent[0]=backup.Extent[0]-margin; formation->Last_Rect.Extent[1]=backup.Extent[1]-margin;
    return true;
}
REIMPL_REPLACE(0x14043d6a0,leaf::Find_Formation_Placement_YS);
}