#include "game/ai/scoring_manager.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/lua_api.hpp"
#include <cmath>
#include <cstdio>
#include "game/modes/land_search.hpp"
#include "game/modes/formation_scratch.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/leaf/leaf_xa/empty_routine.hpp"
#include "game/leaf/leaf_es/member_values.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/ai/execution_system.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/application/development_session.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/render_features.hpp"
#include "game/render/device_cursor.hpp"
#include "game/render/multisample_quality.hpp"
#include "game/render/device_description.hpp"
#include "game/render/application_state.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/display_enumeration.hpp"
#include "game/render/window_collection.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "core/hook.hpp"
#include "game/application/background_cursor.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/core/debug.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include <windows.h>
#include "game/render/device.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include <bit>
#include <cstddef>
#include <cstring>

namespace {
// Original names unknown; layouts follow the member accesses in this group.
struct Particle_Group_ZE {
    std::uint8_t Unknown00[0xd0]; void** First; void** Last;
    std::uint8_t UnknownE0[0x31d-0xe0]; std::uint8_t Advance;
};
static_assert(offsetof(Particle_Group_ZE, First)==0xd0);
static_assert(offsetof(Particle_Group_ZE, Last)==0xd8);
static_assert(offsetof(Particle_Group_ZE, Advance)==0x31d);
struct Particle_Task_ZE {
    std::uint8_t Unknown00[0x10]; Particle_Group_ZE* Group;
    std::uint8_t Unknown18[0x50]; std::uint32_t First; std::uint32_t Last; std::uint8_t Selected;
};
static_assert(offsetof(Particle_Task_ZE, Group)==0x10);
static_assert(offsetof(Particle_Task_ZE, First)==0x68);
static_assert(offsetof(Particle_Task_ZE, Last)==0x6c);
static_assert(offsetof(Particle_Task_ZE, Selected)==0x70);
struct Type_Link_ZE { void* Name; Type_Link_ZE* Parent; };
static_assert(offsetof(Type_Link_ZE, Parent)==8);
struct Production_Script_ZE { std::uint8_t Unknown00[0x121]; std::uint8_t Running; };
static_assert(offsetof(Production_Script_ZE, Running)==0x121);
struct Production_ZE {
    std::uint8_t Unknown00[0x48]; Production_Script_ZE* Script;
    std::uint8_t Unknown50[0x30]; std::uint8_t Suspended;
    std::uint8_t Unknown81[7]; void* Registrations;
};
static_assert(offsetof(Production_ZE, Script)==0x48);
static_assert(offsetof(Production_ZE, Suspended)==0x80);
static_assert(offsetof(Production_ZE, Registrations)==0x88);
struct Execution_Owner_ZE { std::uint8_t Unknown00[0x34]; std::int32_t State; };
static_assert(offsetof(Execution_Owner_ZE, State)==0x34);
// AIExecutionSystemClass, RTTI at vtable 0x140890428.
struct Execution_System_ZE {
    void* Vtable; std::uint8_t Unknown08[0x20]; Execution_Owner_ZE* Owner;
    std::uint8_t Unknown30[8]; void* Script; void* Listener; void* Owned;
};
static_assert(offsetof(Execution_System_ZE, Owner)==0x28);
static_assert(offsetof(Execution_System_ZE, Script)==0x38);
static_assert(offsetof(Execution_System_ZE, Listener)==0x40);
static_assert(offsetof(Execution_System_ZE, Owned)==0x48);
struct Component_Holder_ZE { void* Component; };
static_assert(offsetof(Component_Holder_ZE, Component)==0);
struct Command_Owner_ZE { std::uint8_t Unknown00[0x2028]; Component_Holder_ZE* Holder; };
static_assert(offsetof(Command_Owner_ZE, Holder)==0x2028);
}
namespace leaf {
void Prepare_Particle_Group_ZE(void* self, void* camera, std::uint8_t selected) {
    auto* group=static_cast<Particle_Group_ZE*>(self);
    std::uint8_t property=0;
    if(group->Last-group->First==0) return;
    std::uint32_t index=0;
    do {
        Get_Render_Property_BY(group->First[index],0x3b,&property);
        const bool all=engine::graphics::Render_Features().Bypass_Distortion!=0;
        if(all || (selected ? property!=0 : property==0))
            Prepare_Particle_Vertices_YY(group->First[index],camera,group->Advance);
        ++index;
    } while(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(group->Last-group->First));
}
REIMPL_REPLACE(0x1401721c0,leaf::Prepare_Particle_Group_ZE);
void Prepare_Particle_Task_ZE(void* self, void* camera, std::uint32_t first, std::uint32_t last) {
    auto* task=static_cast<Particle_Task_ZE*>(self);
    auto* group=task->Group;
    if(!group) return;
    // Signature from call site 0x140174e71: only RCX is defined after loading the vtable.
    auto* type=(*reinterpret_cast<Type_Link_ZE*(***)(void*)>(group))[4](group);
    while(type && type!=engine::graphics::Particle_Group_Type<Type_Link_ZE>()) type=type->Parent;
    if(!type) return;
    task->First=first; task->Last=last;
    const auto selected=task->Selected;
    // Identical loop to 0x1401721c0, including the property local persisting across iterations.
    Prepare_Particle_Group_ZE(group,camera,selected);
}
REIMPL_REPLACE(0x140174e40,leaf::Prepare_Particle_Task_ZE);
void Resume_Production_ZE(void* self) {
    auto* owner=static_cast<Production_ZE*>(self);
    if(owner->Suspended) return;
    Resume_Script_Threads_YZ(owner->Script);
    if(!owner->Script->Running && reimpl::original<bool(*)(void*)>(0x140245c70)(owner->Script)) return;
    Remove_GUI_Registrations_US(owner->Registrations);
    Stop_Scripted_Production_YW(self);
}
REIMPL_REPLACE(0x1405f8310,leaf::Resume_Production_ZE);
void* Delete_AI_Execution_System_ZE(void* self, std::uint32_t flags) {
    auto* system=static_cast<Execution_System_ZE*>(self);
    engine::ai::Install_Execution_Table(self);
    // Signature from call site 0x140524dca: RCX listener, EDX=1; return ignored.
    if(system->Listener) (*reinterpret_cast<void(***)(void*,std::uint32_t)>(system->Listener))[1](system->Listener,1);
    system->Listener=nullptr;
    if(system->Script) Shutdown_Owned_Script_YV(system->Script);
    // Signature from call sites 0x140524def / 0x140524e30: only RCX defined.
    if(system->Script) {
        (*reinterpret_cast<void(***)(void*)>(system->Script))[1](system->Script);
        system->Script=nullptr;
    }
    if(system->Owner->State==0) Snapshot_Global_Qword_RX();
    // Destructor slot 0, RCX and EDX=1 at 0x140524e1a.
    if(system->Owned) (*reinterpret_cast<void*(***)(void*,std::uint32_t)>(system->Owned))[0](system->Owned,1);
    system->Owned=nullptr;
    if(system->Script) (*reinterpret_cast<void(***)(void*)>(system->Script))[1](system->Script);
    Destroy_Serviced_AI_System_WL(self,0,0,0);
    if(flags&1) game_stl::Game_Delete(self,std::uint64_t{0x58});
    return self;
}
REIMPL_REPLACE(0x140524da0,leaf::Delete_AI_Execution_System_ZE);
std::uintptr_t Set_Command_Widget_Value_ZE(void* self, float value, std::uintptr_t, std::uintptr_t pass_r9) {
    auto* owner=static_cast<Command_Owner_ZE*>(self);
    if(!owner->Holder) Ensure_Command_Widget_YV(self);
    auto* component=owner->Holder->Component;
    // Signature from call site 0x140311aa2: RCX receiver, XMM1 value, R8D=0;
    // R9 passed through per rule 9. Caller 0x1402880f1 ignores RAX and XMM0.
    using Forward=std::uintptr_t(*)(void*,float,std::uint32_t,std::uintptr_t);
    return (*reinterpret_cast<Forward**>(component))[30](component,value,0,pass_r9);
}
REIMPL_REPLACE(0x140311a60,leaf::Set_Command_Widget_Value_ZE);
}

namespace {
struct Named_Script_ZE { std::uint8_t Unknown00[0x68]; game_stl::String Name; };
static_assert(offsetof(Named_Script_ZE,Name)==0x68);
struct Scoring_Manager_ZE { std::uint8_t Unknown00[0x10]; Named_Script_ZE* Script; std::uint8_t Flag; };
static_assert(offsetof(Scoring_Manager_ZE,Script)==0x10);
static_assert(offsetof(Scoring_Manager_ZE,Flag)==0x18);
struct Production_Type_ZE { std::uint8_t Unknown00[0x40]; game_stl::String Name; };
static_assert(offsetof(Production_Type_ZE,Name)==0x40);
struct Saved_Production_ZE {
    std::uint8_t Unknown00[0x48]; void* Script; void* Values50; void* Values58;
    Production_Type_ZE* Type; game_stl::Vector<void*> Values;
    std::uint8_t Suspended; std::uint8_t Unknown81[7]; void* Registrations;
    void* Table; std::uint8_t Flag; std::uint8_t Unknown99[7]; void* ValuesA0;
};
static_assert(offsetof(Saved_Production_ZE,Script)==0x48);
static_assert(offsetof(Saved_Production_ZE,Values50)==0x50);
static_assert(offsetof(Saved_Production_ZE,Values58)==0x58);
static_assert(offsetof(Saved_Production_ZE,Type)==0x60);
static_assert(offsetof(Saved_Production_ZE,Values)==0x68);
static_assert(offsetof(Saved_Production_ZE,Suspended)==0x80);
static_assert(offsetof(Saved_Production_ZE,Registrations)==0x88);
static_assert(offsetof(Saved_Production_ZE,Table)==0x90);
static_assert(offsetof(Saved_Production_ZE,Flag)==0x98);
static_assert(offsetof(Saved_Production_ZE,ValuesA0)==0xa0);
}
namespace leaf {
std::uint32_t Save_Production_ZE(void* self, void* output) {
    auto* owner=static_cast<Saved_Production_ZE*>(self);
    auto* writer=static_cast<ChunkWriterClass*>(output);
    const std::int32_t count=static_cast<std::int32_t>(owner->Values.Last-owner->Values.First);
    game_stl::String name;
    Copy_String_Construct(&name,&owner->Type->Name);
    std::uint8_t success=static_cast<std::uint8_t>(writer->Begin_Chunk(0)) & 1;
    auto data=[&](std::uint8_t id,const void* value,std::int32_t size) {
        success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id));
        success &= static_cast<std::uint8_t>(writer->Write(value,size,nullptr));
        success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    };
    success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(4));
    success &= static_cast<std::uint8_t>(writer->Write_String(owner->Type->Name.c_str(),nullptr));
    success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    data(11,&count,4);
    success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(5));
    success &= static_cast<std::uint8_t>(writer->Write_String(name.c_str(),nullptr));
    success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    data(6,&owner->Suspended,1);
    data(7,&owner->Registrations,8);
    data(9,&owner->Flag,1);
    void* identity=self;
    data(10,&identity,8);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    identity=self;
    data(14,&identity,8);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    success &= static_cast<std::uint8_t>(writer->End_Chunk());
    if(owner->Script) {
        auto value=[&](std::uint32_t id,void* item) {
            success &= static_cast<std::uint8_t>(writer->Begin_Chunk(id));
            success &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,item,owner->Script));
            success &= static_cast<std::uint8_t>(writer->End_Chunk());
        };
        value(2,owner->Values50);
        value(3,owner->Values58);
        value(13,owner->ValuesA0);
        for(std::int32_t i=0;i<count;++i) {
            success &= static_cast<std::uint8_t>(writer->Begin_Chunk(12));
            success &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,owner->Values.First[i],owner->Script));
            success &= static_cast<std::uint8_t>(writer->End_Chunk());
        }
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(8));
        success &= static_cast<std::uint8_t>(Save_Script_Table_ZA(owner->Table,writer));
        success &= static_cast<std::uint8_t>(writer->End_Chunk());
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
        success &= Save_Script_Threads_YV(owner->Script,writer);
        success &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    game_stl::Tidy(&name);
    return success;
}
REIMPL_REPLACE(0x1405f7f80,leaf::Save_Production_ZE);
std::uint32_t Save_Scoring_Manager_ZE(void* self,void* output) {
    auto* manager=static_cast<Scoring_Manager_ZE*>(self);
    auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t success=static_cast<std::uint8_t>(writer->Begin_Chunk(2)) & 1;
    success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));
    success &= static_cast<std::uint8_t>(writer->Write(&manager->Flag,1,nullptr));
    success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    void* identity=self;
    success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(4));
    success &= static_cast<std::uint8_t>(writer->Write(&identity,8,nullptr));
    success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    success &= static_cast<std::uint8_t>(writer->End_Chunk());
    if(manager->Script) {
        reimpl::original<void(*)(std::uint32_t,const char*,...)>(0x14027d370)(8,"%s -- \n","TheGameScoringManagerClass::Save");
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0));
        success &= static_cast<std::uint8_t>(writer->Write_String(manager->Script->Name.c_str(),nullptr));
        success &= static_cast<std::uint8_t>(writer->End_Chunk());
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
        success &= Save_Script_Threads_YV(manager->Script,writer);
        success &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    return success;
}
REIMPL_REPLACE(0x140487870,leaf::Save_Scoring_Manager_ZE);
}

namespace {
struct Grid_Attachment_ZE { std::uint8_t Unknown00[0x20]; void* Renderer; };
static_assert(offsetof(Grid_Attachment_ZE,Renderer)==0x20);
struct Grid_Object_ZE {
    std::uint8_t Unknown00[0x78]; float X; float Y;
    std::uint8_t Unknown80[0xc]; float Angle;
    std::uint8_t Unknown90[0x208]; void* Type;
    std::uint8_t Unknown2A0[0x18]; Grid_Attachment_ZE* Attachment;
};
static_assert(offsetof(Grid_Object_ZE,X)==0x78);
static_assert(offsetof(Grid_Object_ZE,Y)==0x7c);
static_assert(offsetof(Grid_Object_ZE,Angle)==0x8c);
static_assert(offsetof(Grid_Object_ZE,Type)==0x298);
static_assert(offsetof(Grid_Object_ZE,Attachment)==0x2b8);
struct Terrain_Cell_ZE { std::uint8_t Storage[0x1c]; };
static_assert(sizeof(Terrain_Cell_ZE)==0x1c);
struct Terrain_Grid_ZE { std::int32_t Width; std::int32_t Height; float CellX; float CellY; float OriginX; float OriginY; Terrain_Cell_ZE* Cells; };
static_assert(offsetof(Terrain_Grid_ZE,Width)==0);
static_assert(offsetof(Terrain_Grid_ZE,Height)==4);
static_assert(offsetof(Terrain_Grid_ZE,CellX)==8);
static_assert(offsetof(Terrain_Grid_ZE,CellY)==12);
static_assert(offsetof(Terrain_Grid_ZE,OriginX)==16);
static_assert(offsetof(Terrain_Grid_ZE,OriginY)==20);
static_assert(offsetof(Terrain_Grid_ZE,Cells)==24);
}
namespace leaf {
void Remove_Object_From_Terrain_Grid_ZE(void*,void* object) {
    auto* obj=static_cast<Grid_Object_ZE*>(object);
    void* renderer=nullptr;
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>()) renderer=obj->Attachment->Renderer;
    const float x=obj->X, y=obj->Y;
    const float width=Get_Model_Width_YW(obj->Type);
    const float height=Get_Scaled_Model_Radius_YV(obj->Type);
    const float startX=Get_Type_Height_YX(obj->Type);
    const float startY=Get_Type_Minimum_Extent_YZ(obj->Type);
    auto* grid=reinterpret_cast<Terrain_Grid_ZE*>(&engine::modes::Terrain_Grid());
    for(float dx=0;dx<width;dx+=10.0f) {
        for(float dy=0;dy<height;dy+=10.0f) {
            // Original computes (pi*180)/180 and 180/pi for the step; constants verified in .rdata.
            const float angle=obj->Angle*0.017453292f;
            const bool tiny=(std::bit_cast<std::uint32_t>(angle)&0x7f800000)<=0x1d000000;
            const float cosine=tiny ? 1.0f : foundation::Cosine(angle);
            const float sine=tiny ? angle : foundation::Sine(angle);
            const auto col=static_cast<std::int32_t>((x+((dx+startX)*cosine-(dy+startY)*sine)+grid->OriginX)/grid->CellX);
            const auto row=static_cast<std::int32_t>(((dx+startX)*sine+(dy+startY)*cosine+y+grid->OriginY)/grid->CellY);
            if(col<0 || col>=grid->Width || row<0 || row>=grid->Height) continue;
            auto* cell=grid->Cells+(row*grid->Width+col);
            if(!cell) continue;
            if(!reimpl::original<bool(*)(void*,void*)>(0x14059efa0)(cell,object)) continue;
            Recompute_Flags_KT(cell,object);
            if(renderer) {
                float color[4];
                engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,0.0f,1.0f,0.0f,1.0f);
                Set_Terrain_Cell_Color_RO(renderer,cell,1,nullptr);

            }
        }
    }
}
REIMPL_REPLACE(0x140629300,leaf::Remove_Object_From_Terrain_Grid_ZE);
void Create_Command_Icon_Row_ZE(void* self,std::int32_t x,std::int32_t active,std::int32_t count,std::uint8_t finish,std::uint8_t alternate,std::int32_t y,const char* text,const float* color) {
    float dim[4];
    engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(dim,(static_cast<std::uint32_t>(static_cast<std::int32_t>(color[0]*255.0f))&255)>>1,(static_cast<std::uint32_t>(static_cast<std::int32_t>(color[1]*255.0f))&255)>>1,(static_cast<std::uint32_t>(static_cast<std::int32_t>(color[2]*255.0f))&255)>>1,255);
    void* component=nullptr;
    for(std::int32_t i=0;i<count;++i) {
        component=Create_Panel_Component_YW(self,0x1ea,text,x,0,1.5f,alternate,0);
        if(component) {
            // Signatures from call sites 0x1402ec1aa (RCX/RDX) and 0x1402ec1bb (RCX/RDX, RAX output).
            (*reinterpret_cast<void(***)(void*,const float*)>(component))[2](component,i<active ? color : dim);
            float extent[2];
            const float* size=(*reinterpret_cast<float*(***)(void*,float*)>(component))[85](component,extent);
            const auto width=static_cast<std::int32_t>(*size);
            x=width+static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(component),1));
            Set_Pointer_Slot_RX(component,reinterpret_cast<void*>(static_cast<std::intptr_t>(y)),2);
        }
    }
    if(count>0 && component && finish) Set_Pointer_Slot_RX(component,reinterpret_cast<void*>(1),0);

}
REIMPL_REPLACE(0x1402ec0b0,leaf::Create_Command_Icon_Row_ZE);
}

namespace {
struct Flash_Component_ZE { std::uint8_t Unknown00[0xa4]; std::int32_t ID; };
static_assert(offsetof(Flash_Component_ZE,ID)==0xa4);
struct World_Position_ZE { std::uint8_t Unknown00[0x78]; float Position[3]; };
static_assert(offsetof(World_Position_ZE,Position)==0x78);
struct Flash_Arrow_ZE {
    void* Model; std::uint8_t Active; std::uint8_t Was_Hidden; std::uint8_t Flag;
    std::uint8_t Unknown0B; std::uint32_t Mode; void* Component; World_Position_ZE* Object;
    std::uint32_t Counter; std::int32_t Index; char Text[0x40];
};
static_assert(sizeof(Flash_Arrow_ZE)==0x68);
static_assert(offsetof(Flash_Arrow_ZE,Model)==0);
static_assert(offsetof(Flash_Arrow_ZE,Active)==8);
static_assert(offsetof(Flash_Arrow_ZE,Was_Hidden)==9);
static_assert(offsetof(Flash_Arrow_ZE,Flag)==10);
static_assert(offsetof(Flash_Arrow_ZE,Mode)==12);
static_assert(offsetof(Flash_Arrow_ZE,Component)==16);
static_assert(offsetof(Flash_Arrow_ZE,Object)==24);
static_assert(offsetof(Flash_Arrow_ZE,Counter)==32);
static_assert(offsetof(Flash_Arrow_ZE,Index)==36);
static_assert(offsetof(Flash_Arrow_ZE,Text)==40);
struct Flash_Owner_ZE {
    std::uint8_t Unknown00[0xfc0]; void* Camera;
    std::uint8_t UnknownFC8[0x40]; float ScaleX; float ScaleY;
    std::uint8_t Unknown1010[0x110c]; std::uint32_t Mode;
    std::uint8_t Unknown2120[0x168]; Flash_Arrow_ZE Arrows[10]; std::uint8_t Loaded;
};
static_assert(offsetof(Flash_Owner_ZE,Camera)==0xfc0);
static_assert(offsetof(Flash_Owner_ZE,ScaleX)==0x1008);
static_assert(offsetof(Flash_Owner_ZE,ScaleY)==0x100c);
static_assert(offsetof(Flash_Owner_ZE,Mode)==0x211c);
static_assert(offsetof(Flash_Owner_ZE,Arrows)==0x2288);
static_assert(offsetof(Flash_Owner_ZE,Loaded)==0x2698);
struct Mode_Camera_ZE { std::uint8_t Unknown00[0x90]; void* Camera; };
static_assert(offsetof(Mode_Camera_ZE,Camera)==0x90);
}
namespace leaf {
void Flash_Command_Component_ZE(void* self,void* component,std::uint8_t arrow,float duration,std::uint32_t parameter,const char* text) {
    if(!component) return;
    Debug_Printf("STORY REWARD - Flashing command bar component %s\012",Text_CStr_Or_Null_Entry(component));
    // Signature from call site 0x1402f512f: RCX, DL=1, R8B predicate, XMM3 duration, dword stack argument.
    (*reinterpret_cast<void(***)(void*,std::uint8_t,std::uint8_t,float,std::uint32_t)>(component))[36](component,1,duration==-1.0f,duration,parameter);
    auto* owner=static_cast<Flash_Owner_ZE*>(self);
    if(!static_cast<Flash_Component_ZE*>(component)->ID || !arrow) return;
    if(!owner->Loaded) Load_Ten_Render_Models_YZ(self,engine::graphics::model_names::Tutorial_Arrow);
    Flash_Arrow_ZE* entry=nullptr;
    for(auto& item:owner->Arrows) if(!item.Active) {entry=&item;break;}
    if(!entry) return;
    entry->Component=component; entry->Object=nullptr;
    if(text) std::strcpy(entry->Text,text); else entry->Text[0]=0;
    entry->Was_Hidden=!reimpl::original<std::uint32_t(*)(void*)>(0x14034ceb0)(component);
    entry->Mode=owner->Mode; entry->Flag=0; entry->Counter=0; entry->Index=-1; entry->Active=1;
    float position[3];
    if(entry->Component) {
        // Signature from call site 0x1402f5214: RCX receiver, RDX 12-byte output.
        (*reinterpret_cast<void(***)(void*,float*)>(entry->Component))[10](entry->Component,position);
        position[2]=-100.0f;
    } else {
        if(!entry->Object || owner->Mode!=1) return;
        std::memcpy(position,entry->Object->Position,sizeof position);
        float projected[2]={0,0};
        auto* mode=*engine::modes::Manager_Field<Mode_Camera_ZE*,0x38>();
        Project_World_Point_BW(mode->Camera,position,&projected[0],&projected[1],nullptr);
        projected[0]*=owner->ScaleX; projected[1]*=owner->ScaleY;
        float direction[4];
        Camera_Pixel_Ray_RY(owner->Camera,static_cast<std::int32_t>(projected[0]),static_cast<std::int32_t>(projected[1]),position,direction);
        position[2]=-100.0f;
    }
    float transform[12]={1,0,0,position[0],0,1,0,position[1],0,0,1,-100};
    // Signature from call site 0x1402f5337: RCX model, RDX 3x4 transform.
    (*reinterpret_cast<void(***)(void*,const float*)>(entry->Model))[5](entry->Model,transform);
    Set_Flag_Pair(entry->Model,0);
}
REIMPL_REPLACE(0x1402f50c0,leaf::Flash_Command_Component_ZE);
}

namespace {
struct AI_Player_ZE { std::uint8_t Unknown00[0x360]; void* AI; };
static_assert(offsetof(AI_Player_ZE,AI)==0x360);
struct Tactical_AI_ZE { std::uint8_t Unknown00[0x48]; void* Planning; };
static_assert(offsetof(Tactical_AI_ZE,Planning)==0x48);
struct Goal_ZE { std::uint8_t Unknown00[0x10]; void* Membership; };
static_assert(offsetof(Goal_ZE,Membership)==0x10);
struct Goal_Node_ZE { void* Unknown00; Goal_Node_ZE* Next; void* Unknown10; Goal_ZE* Goal; };
static_assert(offsetof(Goal_Node_ZE,Next)==8);
static_assert(offsetof(Goal_Node_ZE,Goal)==0x18);
struct Goal_List_ZE { void* Unknown00; Goal_Node_ZE Sentinel; };
static_assert(offsetof(Goal_List_ZE,Sentinel)==8);
struct Scored_Type_ZE { std::uint8_t Unknown00[0xf8]; game_stl::String Name; };
static_assert(offsetof(Scored_Type_ZE,Name)==0xf8);
}
namespace leaf {
std::uint32_t Purge_AI_Goals_ZE(void*,void* script,void* arguments) {
    auto* params=static_cast<luascript::LuaTable*>(arguments);
    const auto count=params->Value.Last-params->Value.First;
    if(count!=1) { Script_Error_VR(script,"Purge_Goals -- invalid number of parameters.  Expected 1, got %d.",count); return 0; }
    auto* value=params->Value.First[0];
    if(!value || !luascript::Is_Kind_Of(value,luascript::type_info::kPlayerWrapper)) {
        Script_Error_VR(script,"Purge_Goals -- invalid type for parameter 1.  Expected a player."); return 0;
    }
    value->AddRef();
    auto* player=static_cast<AI_Player_ZE*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(value)));
    if(player) {
        if(!player->AI) Script_Error_VR(script,"Purge_Goals -- player does not appear to be AI.");
        else {
            auto* mode=game::Active_Game_Mode();
            const auto modeID=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
            auto* tactical=static_cast<Tactical_AI_ZE*>(Find_Current_Global_Child_ST(player->AI,modeID));
            if(!tactical) Script_Error_VR(script,"Purge_Goals -- AI player has no tactical manager for current mode.  How???");
            else if(!tactical->Planning) Script_Error_VR(script,"Purge_Goals -- AI player has no planning system for current mode.  Oh dear.");
            else {
                auto* goals=reinterpret_cast<Goal_List_ZE*>(::tiny::Get_Qword_Field<0x38>(tactical->Planning));
                auto* node=goals->Sentinel.Next;
                while(node!=&goals->Sentinel) {
                    auto* goal=node->Goal;
                    if(!goal || reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(goal))==script || !::tiny::Get_Byte_Field<0x98>(goal)) node=node->Next;
                    else {
                        Stop_Scripted_Production_YW(goal);
                        goal=node->Goal;
                        if(goal) {
                            node=node->Next;
                            if(Detach_Intrusive_Membership_BP(goals,goal)) {
                                // Signature from call site 0x14069c8f1: RCX points to secondary reference-counted base +0x10, no other defined arguments.
                                (*reinterpret_cast<void(***)(void*)>(&goal->Membership))[1](&goal->Membership);
                            }
                        }
                    }
                }
            }
        }
    }
    value->Release(); return 0;
}
REIMPL_REPLACE(0x14069c750,leaf::Purge_AI_Goals_ZE);
std::int32_t Get_Neutralized_Type_Count_ZE(void* self,void* type,std::int32_t playerID) {
    auto* state=engine::ai::Scoring_Script_State(self);
    if(!type || !state) return 0;
    void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),playerID);
    if(!player) return 0;
    const char* name=static_cast<Scored_Type_ZE*>(type)->Name.c_str();
    leaf_f::Log_Masked_Formatted(8,"%s -- PID: %d, OT: %s\n",
        "TheGameScoringManagerClass::Get_Neutralized_Count_For_Type",playerID,name);

    struct Query {
        lua50::lua_State* State;
        void* Script;
        void* Type;
        void* Player;
        std::int32_t Count;
    } query{state,static_cast<Scoring_Manager_ZE*>(self)->Script,type,player,0};
    const auto valid=engine::ai::Run_Scoring_Operation(self,+[](void* raw)->std::uint32_t {
        auto& q=*static_cast<Query*>(raw);
        // GameScoring indexes the player bucket by the script's type wrapper.
        auto* args=static_cast<luascript::LuaTable*>(Make_Lua_Table_With_Reference_UA(Create_Type_Wrapper_YD(q.Type,q.Script)));
        if(!args) return 0;
        args->AddRef();
        return engine::lua::With_Reference(args,[&]()->std::uint32_t {
            auto* playerValue=static_cast<luascript::LuaVar*>(Get_Player_Result_QQ(q.Player,q.Script));
            if(!playerValue) return 0;
            luascript::Push(args,playerValue);
            void* result=nullptr;
            return engine::lua::With_Reference(result,[&]()->std::uint32_t {
                const int top=lua_gettop(q.State);
                Invoke_Named_Callback_YW(q.Script,&result,"Get_Neutralized_Count_For_Type",args,0);
                // A failed protected Lua call can leave its error above the caller's stack.
                if(lua_gettop(q.State)>top) lua_settop(q.State,top);
                Queue_Sole_Reference_UQ(&args,0,0,0);
                if(!result || !luascript::Is_Kind_Of(static_cast<luascript::LuaVar*>(result),luascript::type_info::kLuaNumber)) return 0;
                const double value=static_cast<luascript::LuaNumber*>(result)->Value;
                if(!std::isfinite(value) || value < -2147483648.0 || value >= 2147483648.0) return 0;
                q.Count=static_cast<std::int32_t>(value);
                return 1;
            });
        });
    },&query);
    if(!valid) leaf_f::Log_Masked_Formatted(8,"Get_Neutralized_Count_For_Type returned no usable count for player %d\n",playerID);
    if(engine::development::Current().Enabled) {
        static unsigned samples=0,failures=0;
        if(valid ? samples<8 : failures<8) {
            ++(valid ? samples : failures);
            std::fprintf(stderr,"Fork neutralized count: player=%d valid=%u count=%d\n",playerID,valid,query.Count);
            std::fflush(stderr);
        }
    }
    return valid ? query.Count : 0;
}
REIMPL_REPLACE(0x1404859a0,leaf::Get_Neutralized_Type_Count_ZE);
}

namespace {
struct Priority_Object_ZE {
    std::uint8_t Unknown00[0x2b0]; void* Parent;
    std::uint8_t Unknown2B8[0x7e]; std::uint8_t Parent_Valid; std::uint8_t Child_Valid;
};
static_assert(offsetof(Priority_Object_ZE,Parent)==0x2b0);
static_assert(offsetof(Priority_Object_ZE,Parent_Valid)==0x336);
static_assert(offsetof(Priority_Object_ZE,Child_Valid)==0x337);
struct Target_Context_ZE { std::uint8_t Unknown00[0x28]; void* Context; };
static_assert(offsetof(Target_Context_ZE,Context)==0x28);
struct Execution_Context_ZE { std::uint8_t Unknown00[0x50]; void* Manager; };
static_assert(offsetof(Execution_Context_ZE,Manager)==0x50);
struct Removal_Manager_ZE { std::uint8_t Unknown00[0x38]; void* Target; };
static_assert(offsetof(Removal_Manager_ZE,Target)==0x38);
struct Goal_Objects_ZE {
    std::uint8_t Unknown00[0x60]; game_stl::Vector<luascript::LuaVar*> Pending;
    game_stl::Vector<luascript::LuaVar*> Objects;
    std::uint8_t Unknown90[0x60]; void* Target;
};
static_assert(offsetof(Goal_Objects_ZE,Pending)==0x60);
static_assert(offsetof(Goal_Objects_ZE,Objects)==0x78);
static_assert(offsetof(Goal_Objects_ZE,Target)==0xf0);
}
namespace leaf {
void Remove_Priority_Goal_Objects_ZE(void* self,float fraction) {
    auto* goal=static_cast<Goal_Objects_ZE*>(self);
    if(goal->Objects.Last==goal->Objects.First) return;
    // COMISS followed by MINSS: NaN follows the MINSS second operand.
    const float amount=0.0f>fraction ? 0.0f : (1.0f<fraction ? 1.0f : fraction);
    auto* target=static_cast<Target_Context_ZE*>(Get_Target_Child_Value_UB(goal->Target));
    auto* manager=static_cast<Removal_Manager_ZE*>(static_cast<Execution_Context_ZE*>(target->Context)->Manager);
    const auto removeCount=static_cast<std::int32_t>(static_cast<float>(static_cast<std::uint64_t>(goal->Objects.Last-goal->Objects.First))*amount);
    for(std::int32_t n=0;n<removeCount;++n) {
        std::int32_t chosen=-1; float best=-1.0e18f;
        for(std::int32_t i=0;i<static_cast<std::int32_t>(goal->Objects.Last-goal->Objects.First);++i) {
            auto* wrapper=goal->Objects.First[i];
            auto* object=wrapper ? ::engine::lua::Wrapped_Object_Value<Priority_Object_ZE*>(wrapper) : nullptr;
            if(!object) { chosen=i; break; }
            const float score=Get_Type_Scaled_Value_MC(Resolve_Object_Type_BX(object));
            if(object->Child_Valid!=255 && object->Parent && static_cast<Priority_Object_ZE*>(object->Parent)->Parent_Valid!=255) { chosen=i; break; }
            if(score>best) { chosen=i; best=score; }
        }
        if(chosen==-1) break;
        auto* wrapper=goal->Objects.First[chosen];
        if(!wrapper || !::engine::lua::Wrapped_Object_Value<void*>(wrapper)) {
            auto* stop=goal->Objects.Last;
            auto* source=goal->Objects.First+chosen+1;
            auto* destination=source-1;
            for(;source!=stop;++source,++destination) {
                auto* next=*source;
                if(*destination!=next) {
                    if(*destination) { (*destination)->Release(); next=*source; }
                    *destination=next;
                    if(next) next->AddRef();
                }
            }
            auto* end=goal->Objects.Last;
            if(end[-1]) { end[-1]->Release(); end=goal->Objects.Last; }
            goal->Objects.Last=end-1;
        } else {
            void* receiver=manager->Target;
            auto* object=::engine::lua::Wrapped_Object_Value<void*>(wrapper);
            // Signature from call site 0x1405ff193: RCX receiver, RDX object; no return consumed.
            (*reinterpret_cast<void(***)(void*,void*)>(receiver))[19](receiver,object);
            Resolve_Object_Type_BX(::engine::lua::Wrapped_Object_Value<void*>(wrapper));
            // Signature from call site 0x1405ff1ba: goal slot 49, RCX goal/RDX object, return ignored.
            auto* vtable=*reinterpret_cast<void***>(self);
            object=::engine::lua::Wrapped_Object_Value<void*>(wrapper);
            reinterpret_cast<void(*)(void*,void*)>(vtable[49])(self,object);
        }
    }
    if(goal->Pending.First==goal->Pending.Last || amount==1.0f) Invoke_GUI_Command_YV(self,7,nullptr,0);
}
REIMPL_REPLACE(0x1405fefd0,leaf::Remove_Priority_Goal_Objects_ZE);
}

namespace {
struct Player_Interface_ZE { std::uint8_t Unknown00[0x68]; void* Faction; };
static_assert(offsetof(Player_Interface_ZE,Faction)==0x68);
struct Invading_Faction_ZE { std::uint8_t Unknown00[0x2260]; void* Sound; };
static_assert(offsetof(Invading_Faction_ZE,Sound)==0x2260);
}
namespace leaf {
void Update_Invading_Forces_Preview_ZE() {
    game_stl::WString text; text.Capacity=7; text.Buffer[0]=0; text.Size=0;
    float color[4]; ::Float4_Set_One(color);
    game_stl::String name;
    name.Pointer=static_cast<char*>(reimpl::call<void*>(0x140769c58,std::uint64_t{32}));
    name.Size=24; name.Capacity=31;
    // The original copies 24 bytes, including the source's first trailing NUL, then writes byte 24.
    std::memcpy(name.Pointer,"IDC_INVADING_FORCES_LIST",24); name.Pointer[24]=0;
    const auto index=Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11bc0),reinterpret_cast<const std::string*>(&name),&text,color,nullptr,nullptr);
    game_stl::Tidy(&name);
    if(index!=0xffffffff) {
        void* comparison=engine::graphics::Palette_Color(9);
        if(Color_Equal(color,comparison)) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0,0,0);
        else if(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>())) {
            if(*reimpl::at<std::uint8_t>(0x140a62150)) {
                Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11bc0),1);
                *reimpl::at<std::int32_t>(0x140a11bc0)=-1;
                *reimpl::at<std::uint8_t>(0x140a62150)=0;
            }
            auto* player=static_cast<Player_Interface_ZE*>(Current_Pointer(::players::Primary_Field<void>()));
            auto* faction=static_cast<Invading_Faction_ZE*>(player->Faction);
            if(faction->Sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),faction->Sound,0,0,0);
            Select_Preview_Scenario_YW(engine::ui::HUD_Field<void,0x0>(),static_cast<std::int32_t>(index));
        }
    }

    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400dc200,leaf::Update_Invading_Forces_Preview_ZE);
}

namespace {
struct Fleet_Object_ZE;
struct Fleet_State_ZE {
    std::uint8_t Unknown00[0x10]; Fleet_Object_ZE** Children; std::int32_t Count;
    std::uint8_t Unknown1C[0x24]; Fleet_Object_ZE* Planet; std::int32_t Owner; std::int32_t Previous_Owner;
};
static_assert(offsetof(Fleet_State_ZE,Children)==0x10);
static_assert(offsetof(Fleet_State_ZE,Count)==0x18);
static_assert(offsetof(Fleet_State_ZE,Planet)==0x40);
static_assert(offsetof(Fleet_State_ZE,Owner)==0x48);
static_assert(offsetof(Fleet_State_ZE,Previous_Owner)==0x4c);
struct Planet_State_ZE {
    std::uint8_t Unknown00[0xc0]; void* Fleets_Vtable; Fleet_Object_ZE** Fleets; std::int32_t Count;
    std::uint8_t UnknownD4[0x5c]; std::uint32_t Ground_Limit;
    std::uint8_t Unknown134[0x14]; std::uint32_t Space_Limit;
};
static_assert(offsetof(Planet_State_ZE,Fleets_Vtable)==0xc0);
static_assert(offsetof(Planet_State_ZE,Fleets)==0xc8);
static_assert(offsetof(Planet_State_ZE,Count)==0xd0);
static_assert(offsetof(Planet_State_ZE,Ground_Limit)==0x130);
static_assert(offsetof(Planet_State_ZE,Space_Limit)==0x148);
struct Fleet_Object_ZE {
    void* Vtable; std::uint8_t Unknown08[0x30]; std::uint8_t Signal_Base[0x20]; std::int32_t Owner;
    std::uint8_t Unknown5C[0x1c]; float Position[3];
    std::uint8_t Unknown84[0x34]; Planet_State_ZE* Planet_State; Fleet_State_ZE* Fleet_State;
    std::uint8_t UnknownC8[0x26d]; std::uint8_t Planet_Valid; std::uint8_t Fleet_Valid;
};
static_assert(offsetof(Fleet_Object_ZE,Signal_Base)==0x38);
static_assert(offsetof(Fleet_Object_ZE,Owner)==0x58);
static_assert(offsetof(Fleet_Object_ZE,Position)==0x78);
static_assert(offsetof(Fleet_Object_ZE,Planet_State)==0xb8);
static_assert(offsetof(Fleet_Object_ZE,Fleet_State)==0xc0);
static_assert(offsetof(Fleet_Object_ZE,Planet_Valid)==0x335);
static_assert(offsetof(Fleet_Object_ZE,Fleet_Valid)==0x336);
struct Fleet_Parent_ZE { std::uint8_t Unknown00[0x18]; std::uint8_t Listener_Base; };
static_assert(offsetof(Fleet_Parent_ZE,Listener_Base)==0x18);
struct AI_Visibility_Player_ZE { std::uint8_t Unknown00[0x62]; std::uint8_t AI; };
static_assert(offsetof(AI_Visibility_Player_ZE,AI)==0x62);
struct Signal_Listener_ZE { std::uint8_t Unknown00[0x18]; std::uint8_t Listener_Base; };
static_assert(offsetof(Signal_Listener_ZE,Listener_Base)==0x18);
}
namespace leaf {
void Detach_Fleet_At_Planet_ZE(void* self,void* fleetArg,void* planetArg) {
    auto* fleet=static_cast<Fleet_Object_ZE*>(fleetArg);
    auto* planet=static_cast<Fleet_Object_ZE*>(planetArg);
    if(!fleet || !planet || fleet->Fleet_Valid==255 || planet->Planet_Valid==255 || !planet->Planet_State) return;
    auto* state=planet->Planet_State;
    if(state->Fleets) for(std::int32_t i=0;i<state->Count;++i) if(state->Fleets[i]==fleet) { Erase_Pointer_Vector_BP(&state->Fleets_Vtable,i); break; }
    // Signature from 0x140435981 and other slot-2 calls: RCX GameObjectClass, EDX behavior kind, RAX pointer.
    auto behavior=[&](std::int32_t kind)->void* { return (*reinterpret_cast<void*(***)(void*,std::int32_t)>(planet))[2](planet,kind); };
    auto* b=static_cast<Signal_Listener_ZE*>(behavior(3));
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),fleet->Signal_Base,b ? &b->Listener_Base : nullptr,0x28);
    auto* fs=fleet->Fleet_State;
    auto* parent=static_cast<Fleet_Parent_ZE*>(self);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),fs->Planet ? fs->Planet->Signal_Base : nullptr,parent ? &parent->Listener_Base : nullptr,0x28);
    fs->Previous_Owner=fs->Owner; fs->Planet=nullptr;
    auto clearOwner=[&](Fleet_Object_ZE* object) {
        if(!object || !object->Fleet_State || object->Fleet_State->Owner==-1) return;
        object->Fleet_State->Owner=-1;
        void* ownerBehavior=behavior(3);
        auto* player=static_cast<AI_Visibility_Player_ZE*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));
        if(player->AI) (+[](void*,void*,void*) -> void { Empty_Routine_XA(); })(ownerBehavior,planet,player);
    };
    clearOwner(fleet);
    (+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(fleet,nullptr);
    for(std::int32_t i=0;i<fs->Count;++i) {
        auto* child=fs->Children[i];
        if(child->Fleet_Valid!=255) {
            child->Fleet_State->Planet=nullptr;
            // Signature from 0x140435a8c: RCX child, EDX=4; return ignored.
            child=fs->Children[i];
            (*reinterpret_cast<void*(***)(void*,std::int32_t)>(child))[2](child,4);
            clearOwner(fs->Children[i]);
        }
    }
    Transfer_Planet_Ownership_WM(self,fleet,planet);
    void* production=behavior(6);
    if(production && Any_Member_Value_Positive_ES(production,planet)==1) {
        Reevaluate_Ground_Production_UT(production,planet,state->Ground_Limit);
        Reevaluate_Space_Production_UU(production,planet,state->Space_Limit);
    }
    float position[3]; std::memcpy(position,planet->Position,sizeof position);
    Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(fleet),position,1);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(*::players::Primary_Field<void**, 0x8>()-*::players::Primary_Field<void**>());++i) {
        auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
        if(player) Notify_Owner_Visibility_VR(fleet,player);
    }
    if(void* ownerBehavior=behavior(3)) Refresh_Build_Entries_VS(ownerBehavior);
    GameObjectClass_Refresh_Model_YW(fleet);
}
REIMPL_REPLACE(0x1404358c0,leaf::Detach_Fleet_At_Planet_ZE);
}

namespace {
struct Path_Point_ZE { float Position[3]; std::uint8_t Unknown0C[0x28]; };
static_assert(sizeof(Path_Point_ZE)==0x34);
struct Moving_Path_ZE {
    std::uint8_t Unknown00[0x18]; game_stl::Vector<Path_Point_ZE> Points;
    std::uint8_t Unknown30[0x30]; std::uint32_t Index;
};
static_assert(offsetof(Moving_Path_ZE,Points)==0x18);
static_assert(offsetof(Moving_Path_ZE,Index)==0x60);
}
namespace leaf {
std::uint32_t Find_Clear_Path_Position_ZE(void* self,void* pathArg,float padding,float* distance,float* output,float* next,void* spatial,void* search) {
    auto* object=static_cast<World_Position_ZE*>(engine::pathfinding::Query().Object);
    auto* path=static_cast<Moving_Path_ZE*>(pathArg);
    const auto index=path->Index;
    if(!object) return 0;
    auto entry=[&](std::uint32_t i) { return static_cast<float*>(Get_Entry_Clamped(&path->Points,i)); };
    float end[3]; std::memcpy(end,entry(static_cast<std::uint32_t>(path->Points.Last-path->Points.First-1)),sizeof end);
    float current[3]; std::memcpy(current,entry(index),sizeof current);
    float direction[3]={0,0,0};
    if(!Get_Path_Segment_Delta(path,index,direction)) return 0;
    const float length=foundation::Square_Root(direction[1]*direction[1]+direction[0]*direction[0]+direction[2]*direction[2]);
    Normalize_Vector3_Fast_BP(direction);
    const float projection=direction[0]*(object->Position[0]-current[0])+direction[1]*(object->Position[1]-current[1])+(object->Position[2]-current[2])*direction[2];
    const float clamped=0.0f>projection ? 0.0f : (length<projection ? length : projection);
    const float start=Path_Length_Before_CD(&path->Points,index)+clamped+padding+2.0f;
    const float total=Compute_Path_Length_BU(&path->Points);
    float positionDistance=*distance>start ? *distance : start;
    *distance=positionDistance;
    while(positionDistance<total) {
        float sampled[3]={0,0,0}; std::uint32_t segment=0; float fraction=0;
        reimpl::original<bool(*)(void*,float,std::uint32_t*,float*,float*)>(0x14054ead0)(&path->Points,positionDistance<=total ? positionDistance : total,&segment,&fraction,sampled);
        float adjusted[3]; std::memcpy(adjusted,sampled,sizeof adjusted);
        positionDistance+=10.0f;
        if(Check_Spatial_Collision_Peers_VG(self,object,sampled,end,spatial,adjusted)) {
            std::memcpy(output,adjusted,sizeof adjusted);
            std::memcpy(next,entry(segment+1),sizeof adjusted);
            *distance=positionDistance; return 1;
        }
    }
    float last[3]; std::memcpy(last,entry(static_cast<std::uint32_t>(path->Points.Last-path->Points.First-1)),sizeof last);
    auto* attached=static_cast<World_Position_ZE*>(Find_Attached_Target_BQ(object,nullptr));
    float extension;
    if(!attached) {
        Get_Path_Segment_Delta(path,static_cast<std::uint32_t>(path->Points.Last-path->Points.First-2),direction);
        extension=*engine::config::Game_Constants_Field<float,0x14e4>();
    } else {
        for(int i=0;i<3;++i) direction[i]=attached->Position[i]-last[i];
        extension=foundation::Square_Root(direction[1]*direction[1]+direction[0]*direction[0]+direction[2]*direction[2]);
    }
    direction[2]=0; Normalize_Vector3_Fast_BP(direction);
    positionDistance-=total;
    while(positionDistance<extension) {
        float sampled[3]={last[0]+direction[0]*positionDistance,last[1]+direction[1]*positionDistance,last[2]+direction[2]*positionDistance};
        float adjusted[3]; std::memcpy(adjusted,sampled,sizeof adjusted);
        positionDistance+=10.0f;
        const bool clear=Check_Spatial_Collision_Peers_VG(self,object,sampled,end,spatial,adjusted)!=0;
        if(!Check_Path_Length_YY(self,object,last,adjusted)) break;
        if(clear) {
            std::memcpy(output,adjusted,sizeof adjusted); next[0]=0;next[1]=0;next[2]=0;
            *distance=positionDistance+total; return 1;
        }
    }
    float dx=direction[0],dy=direction[1];
    const float norm=foundation::Square_Root(dy*dy+dx*dx);
    if(norm>0) { const float reciprocal=1.0f/norm; dx*=reciprocal;dy*=reciprocal; }
    float candidate[3];
    do {
        candidate[0]=0;candidate[1]=0;candidate[2]=0;
        if(!Find_Ring_Position_NR(Get_Singleton_Token_TY(),search,candidate)) return 0;
    } while((candidate[1]-last[1])*dy+dx*(candidate[0]-last[0])< -0.001);
    if(!Check_Path_Length_YY(self,object,last,candidate)) return 0;
    std::memcpy(output,candidate,sizeof candidate);next[0]=0;next[1]=0;next[2]=0;return 1;
}
REIMPL_REPLACE(0x14067ad20,leaf::Find_Clear_Path_Position_ZE);
}

namespace {
struct Device_Mode_ZE { std::uint32_t Unknown00; D3DDEVTYPE Type; std::uint8_t Unknown08[0x20]; std::uint32_t Flags; };
static_assert(offsetof(Device_Mode_ZE,Type)==4);
static_assert(offsetof(Device_Mode_ZE,Flags)==0x28);
}
namespace leaf {
std::int32_t Create_Render_Device_ZE() {
    const bool alternate=*engine::graphics::Display_Field<std::uint8_t,0x0>()!=0;
    auto* adapter=*(alternate ? engine::graphics::Display_Field<engine::graphics::Display_Adapter*,0x8>() : engine::graphics::Display_Field<engine::graphics::Display_Adapter*,0x50>());
    auto* mode=*(alternate ? engine::graphics::Display_Field<Device_Mode_ZE*,0x10>() : engine::graphics::Display_Field<Device_Mode_ZE*,0x58>());
    *engine::graphics::Windowed_Field<std::uint8_t>()=static_cast<std::uint8_t>(alternate);
    engine::graphics::Switch_Window_Style_And_Menu();
    Set_Presentation_Parameters_KO(nullptr,nullptr);
    if(mode->Flags&0x1000) Display_D3D_Error_NV(static_cast<std::int32_t>(0x8200000d),0);
    const auto processing=*(*engine::graphics::Display_Field<std::uint8_t,0x0>() ? engine::graphics::Display_Field<std::int32_t,0x3c>() : engine::graphics::Display_Field<std::int32_t,0x84>());
    const std::uint32_t flags=processing==0 ? 0x20 : processing==1 ? 0x80 : 0x40;
    const auto type=mode->Type;
    const auto ordinal=**(*engine::graphics::Display_Field<std::uint8_t,0x0>() ? engine::graphics::Display_Field<std::uint32_t*,0x18>() : engine::graphics::Display_Field<std::uint32_t*,0x60>());
    HRESULT error=0;
    for(std::int32_t tries=5;;) {
        // IDirect3D9 slot 16: CreateDevice.
        error=engine::graphics::Create_Device(ordinal,type,*engine::graphics::Window_Main_Field<HWND,0x8>(),flags,engine::graphics::Presentation_Field<D3DPRESENT_PARAMETERS,0x0>());
        if(error>=0) break;
        (*reimpl::at<decltype(&Sleep)>(reimpl::Import::KERNEL32_Sleep))(1000);
        if(--tries) continue;
        if(error==static_cast<HRESULT>(0x8200000b) || error==static_cast<HRESULT>(0x80070002) || mode->Type!=D3DDEVTYPE_HAL || !Select_Windowed_Display_NI(false,true,nullptr)) return error;
        *engine::graphics::Windowed_Field<std::uint8_t>()=1;
        engine::graphics::Switch_Window_Style_And_Menu();
        const RECT rectangle=*engine::graphics::Window_Main_Field<RECT,0x10>();
        (*reimpl::at<decltype(&SetWindowPos)>(reimpl::Import::USER32_SetWindowPos))(*engine::graphics::Window_Main_Field<HWND,0x0>(),HWND_NOTOPMOST,rectangle.left,rectangle.top,rectangle.right-rectangle.left,rectangle.bottom-rectangle.top,engine::development::Window_Position_Flags(0x40));
        Display_D3D_Error_NV(error,2);
        return Create_Render_Device_ZE();
    }
    // IDirect3DDevice9 slot 4: GetAvailableTextureMem.
    engine::graphics::Capture_Device_Texture_Memory(*engine::graphics::Device());
    const auto window_status=engine::graphics::Restore_Window_Chains();if(window_status<0)return window_status;
    const bool windowed=*engine::graphics::Windowed_Field<std::uint8_t>()!=0;
    if(!windowed) engine::graphics::Refresh_Monitor_Bounds();
    const RECT bounds=*(windowed ? engine::graphics::Window_Main_Field<RECT,0x10>() : &engine::graphics::Window_Platform().Monitor_Bounds);
    if(engine::development::Current().Enabled){RECT client{};GetClientRect(*engine::graphics::Window_Main_Field<HWND>(),&client);std::fprintf(stderr,"Fork device window geometry: windowed=%u saved=%ldx%ld client=%ldx%ld\n",unsigned(windowed),bounds.right-bounds.left,bounds.bottom-bounds.top,client.right,client.bottom);std::fflush(stderr);}
    (*reimpl::at<decltype(&SetWindowPos)>(reimpl::Import::USER32_SetWindowPos))(*engine::graphics::Window_Main_Field<HWND,0x0>(),windowed ? HWND_NOTOPMOST : HWND_TOPMOST,bounds.left,bounds.top,bounds.right-bounds.left,bounds.bottom-bounds.top,engine::development::Window_Position_Flags(0x40));
    // IDirect3DDevice9 slot 7: GetDeviceCaps; IDirect3D9 slot 5 (+0x28 at 140179a78): GetAdapterIdentifier,
    // flags 0, into the identifier that 0x1401771c0 returns (DeviceId +0x42c feeds the graphics benchmark).
    const auto info_status=engine::graphics::Refresh_Device_Information(engine::graphics::Device());if(info_status<0)return info_status;
    *engine::graphics::Display_Field<std::uint32_t,0x9c>()=flags;
    Apply_Pending_Texture_Quality();
    const auto shader=*engine::graphics::Device_Info_Field<std::uint16_t,0xcc>();
    const std::int32_t vertexLevels[4]={0,0x103,0x104,0x200};
    const std::int32_t pixelLevels[4]={0,0x103,0x200,0x200};
    auto level=[&](const std::int32_t* levels) { std::int32_t result=3; if(shader<0x200) { std::int32_t i=3; do {if(i<1) break;--i;--result;} while(shader<levels[i]);} return result; };
    auto vertex=level(vertexLevels); auto pixel=level(pixelLevels);
    const auto maxVertex=engine::graphics::Shader_Quality(); if(maxVertex<=vertex) vertex=maxVertex;
    engine::graphics::Shader_Quality_Settings().Pending=vertex;
    const auto maxPixel=engine::graphics::Water_Quality(); if(maxPixel<=pixel) pixel=maxPixel;
    engine::graphics::Water_Quality_Settings().Pending=pixel;
    Apply_Pending_Texture_Quality();
    engine::graphics::Update_Device_Description(mode->Type,flags,adapter->Identifier);
    if(engine::application::Desktop_Cursor_Allowed() && *engine::graphics::Display_Field<std::uint8_t,0x9a>() && !*engine::graphics::Windowed_Field<std::uint8_t>()) {
        auto icon=GetClassLongPtrA(*engine::graphics::Window_Main_Field<HWND,0x0>(),GCLP_HICON);
        engine::graphics::Set_Device_Icon_Cursor(engine::graphics::Device(),reinterpret_cast<HICON>(icon),1);
        // IDirect3DDevice9 slot 12: ShowCursor.
        (*engine::graphics::Device_Field<IDirect3DDevice9*>())->ShowCursor(TRUE);
    }
    if(engine::application::Desktop_Cursor_Allowed() && *engine::graphics::Display_Field<std::uint8_t,0x9b>()) {
        RECT rectangle;
        RECT* clip=nullptr;
        if(!*engine::graphics::Windowed_Field<std::uint8_t>()) { (*reimpl::at<decltype(&GetWindowRect)>(reimpl::Import::USER32_GetWindowRect))(*engine::graphics::Window_Main_Field<HWND,0x0>(),&rectangle);clip=&rectangle; }
        (*reimpl::at<decltype(&ClipCursor)>(reimpl::Import::USER32_ClipCursor))(clip);
    }
    Initialize_Global_Effects_WA(); Initialize_Transition_Resources_QH();
    *engine::graphics::Display_Field<std::uint8_t,0x96>()=1;
    Restore_D3d_Resources_ML(); Initialize_Primitive_Rendering_YV();
    *engine::graphics::Display_Field<std::uint8_t,0x97>()=1;
    return 0;
}
REIMPL_REPLACE(0x1401797f0,leaf::Create_Render_Device_ZE);
}

namespace {
struct Component_Vector_ZE { void* Vtable; void** Data; std::int32_t Size; std::uint32_t Capacity_Flags; };
static_assert(offsetof(Component_Vector_ZE,Data)==8);
static_assert(offsetof(Component_Vector_ZE,Size)==16);
static_assert(offsetof(Component_Vector_ZE,Capacity_Flags)==20);
struct Tooltip_Entry_ZE;
struct Tooltip_Entry_Pair_ZE { Tooltip_Entry_ZE* Entry; void* Unknown08; };
static_assert(sizeof(Tooltip_Entry_Pair_ZE)==16);
struct Tooltip_Entry_ZE {
    std::uint8_t Unknown00[0x98]; game_stl::String Image;
    std::uint8_t UnknownB8[8]; game_stl::String Title; game_stl::String Description;
    std::uint8_t Unknown100[8]; game_stl::String* Icons; std::int32_t Icon_Count;
};
static_assert(offsetof(Tooltip_Entry_ZE,Image)==0x98);
static_assert(offsetof(Tooltip_Entry_ZE,Title)==0xc0);
static_assert(offsetof(Tooltip_Entry_ZE,Description)==0xe0);
static_assert(offsetof(Tooltip_Entry_ZE,Icons)==0x108);
static_assert(offsetof(Tooltip_Entry_ZE,Icon_Count)==0x110);
struct Tooltip_Object_Entry_ZE { void* Object; std::uint8_t Unknown08[0x180]; };
static_assert(sizeof(Tooltip_Object_Entry_ZE)==0x188);
struct Tooltip_Object_ZE { std::uint8_t Unknown00[0x298]; void* Type; };
static_assert(offsetof(Tooltip_Object_ZE,Type)==0x298);
struct Tooltip_Type_ZE {
    std::uint8_t Unknown00[0x1820]; game_stl::String Image;
    std::uint8_t Unknown1840[0x90]; game_stl::String Tooltip_Image; game_stl::String Title; game_stl::String Description;
};
static_assert(offsetof(Tooltip_Type_ZE,Image)==0x1820);
static_assert(offsetof(Tooltip_Type_ZE,Tooltip_Image)==0x18d0);
static_assert(offsetof(Tooltip_Type_ZE,Title)==0x18f0);
static_assert(offsetof(Tooltip_Type_ZE,Description)==0x1910);
struct Tooltip_Owner_ZE {
    std::uint8_t Unknown00[0x560]; Component_Vector_ZE Components;
    std::uint8_t Unknown578[0x38]; float Icon_Width;
    std::uint8_t Unknown5B4[0x82c]; Tooltip_Object_Entry_ZE* Objects;
    std::uint8_t UnknownDE8[0x1368]; Tooltip_Object_ZE* Selected;
    std::uint8_t Unknown2158[0x790]; game_stl::Vector<Tooltip_Entry_Pair_ZE> Entries;
    std::uint8_t Unknown2900[8]; void* Active;
};
static_assert(offsetof(Tooltip_Owner_ZE,Components)==0x560);
static_assert(offsetof(Tooltip_Owner_ZE,Icon_Width)==0x5b0);
static_assert(offsetof(Tooltip_Owner_ZE,Objects)==0xde0);
static_assert(offsetof(Tooltip_Owner_ZE,Selected)==0x2150);
static_assert(offsetof(Tooltip_Owner_ZE,Entries)==0x28e8);
static_assert(offsetof(Tooltip_Owner_ZE,Active)==0x2908);
struct Component_ID_ZE { std::uint8_t Unknown00[0xa8]; std::int32_t ID; };
static_assert(offsetof(Component_ID_ZE,ID)==0xa8);
struct Matchup_Strings_ZE { void* Vtable; game_stl::String* Data; std::int32_t Count; };
static_assert(offsetof(Matchup_Strings_ZE,Data)==8);
static_assert(offsetof(Matchup_Strings_ZE,Count)==16);
void* Template_Component_ZE(std::int32_t id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
float Component_Width_ZE(void* component) { return *static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(component)); }
float Component_Left_ZE(void* component) { return *static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(component)); }
void Component_Slot_ZE(void* component,std::int32_t value,std::int32_t slot) { leaf::Set_Pointer_Slot_RX(component,reinterpret_cast<void*>(static_cast<std::intptr_t>(value)),slot); }
std::int32_t Component_Get_Slot_ZE(void* component,std::int32_t slot) { return static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(component),slot)); }
void Append_Component_ZE(Tooltip_Owner_ZE* owner,void* component) {
    auto* vector=&owner->Components;
    const std::int32_t capacity=static_cast<std::int32_t>(vector->Capacity_Flags<<1)>>1;
    if(vector->Size>=capacity) { const auto grow=capacity/10<10 ? 10 : capacity/10; leaf::Resize_Pointer_Vector_BV(vector,static_cast<std::uint32_t>(capacity+grow),0,1); }
    vector->Data[vector->Size]=component; ++vector->Size;
}
void Set_Component_Color_ZE(void* component,const float* color) {
    // Signatures from 0x1402eaa9f / 0x1402ec1aa: slot 2, RCX component and RDX Color4.
    (*reinterpret_cast<void(***)(void*,const float*)>(component))[2](component,color);
}
float Component_Extent_ZE(void* component) {
    float size[2];
    // Signature from 0x1402eaaac / 0x1402ec1bb: slot 85, RCX receiver and RDX float[2] output, RAX points to result.
    return *(*reinterpret_cast<float*(***)(void*,float*)>(component))[85](component,size);
}
void* Image_Component_ZE(const char* image,bool first) {
    void* component=leaf::Clone_Component_YP(Template_Component_ZE(0x1ea),0,reinterpret_cast<void*>(static_cast<std::uintptr_t>(first)),nullptr);
    // Signature from 0x1402ea930: slot 20, RCX component, RDX image, R8D=0; return ignored.
    (*reinterpret_cast<void(***)(void*,const char*,std::uint32_t)>(component))[20](component,image,0);
    // Signature from 0x1402ea948: slot 8; RDX is vtable scratch, XMM1 holds scale.
    (*reinterpret_cast<void(***)(void*,float)>(component))[8](component,1.0f);
    return component;
}
void Center_Image_ZE(Tooltip_Owner_ZE* owner,const char* image,std::int32_t x,bool first) {
    void* component=Image_Component_ZE(image,first);
    Component_Slot_ZE(component,x-static_cast<std::int32_t>(Component_Left_ZE(Template_Component_ZE(0x1e5))),1);
    Component_Slot_ZE(component,0,3); Append_Component_ZE(owner,component);
}
void Build_Tooltip_Banner_ZE(Tooltip_Owner_ZE* owner,const char* image,game_stl::WString* title,game_stl::WString* description) {
    void* layout=Template_Component_ZE(0x1e5);
    const float width=Component_Width_ZE(layout);
    Center_Image_ZE(owner,"e_topbar2.tga",static_cast<std::int32_t>(width/2.0f),false);
    std::int32_t x=*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
    if(image) {
        x=*engine::config::Game_Constants_Field<std::int32_t,0x13a8>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
        void* component=Image_Component_ZE(image,false);
        Component_Slot_ZE(component,x-static_cast<std::int32_t>(Component_Left_ZE(Template_Component_ZE(0x1e5))),1);
        Component_Slot_ZE(component,0,3); Append_Component_ZE(owner,component);
        Component_Slot_ZE(component,*engine::config::Game_Constants_Field<std::int32_t,0x13ac>(),2);
        Component_Slot_ZE(component,1,3);
        x=*engine::config::Game_Constants_Field<std::int32_t,0x13a0>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
    }
    const auto titleWidth=static_cast<std::int32_t>(Component_Width_ZE(Template_Component_ZE(0x1e6)))+8;
    leaf::Create_Wrapped_Text_YY(owner,Template_Component_ZE(0x1e6),title,&owner->Components,nullptr,1,x,0,1,static_cast<std::uint32_t>(titleWidth));
    if(image) {
        Component_Width_ZE(layout); Component_Left_ZE(layout);
        Center_Image_ZE(owner,"e_line.tga",static_cast<std::int32_t>(width/2.0f),true);
    }
    if(description) leaf::Create_Wrapped_Text_YY(owner,Template_Component_ZE(0x1e7),description,&owner->Components,nullptr,1,0,0,0,0);
}
void* Create_Matchup_Icon_ZE(Tooltip_Owner_ZE* owner,const char* key,game_stl::String& image) {
    game_stl::Construct_Empty(&image);
    if(key) {
        auto* type=static_cast<Tooltip_Type_ZE*>(leaf::Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),key));
        if(type) {
            game_stl::String copy; leaf::Copy_String_Construct(&copy,&type->Image);
            leaf::Assign_String_TA(&image,copy.c_str(),copy.Size); game_stl::Tidy(&copy);
        }
    }
    void* component;
    std::int32_t x;
    if(image.Size) {
        component=Image_Component_ZE(image.c_str(),false);
        x=-static_cast<std::int32_t>(Component_Left_ZE(Template_Component_ZE(0x1e5)));
    } else {
        component=Image_Component_ZE(nullptr,false);
        const auto half=static_cast<std::int32_t>(Component_Extent_ZE(component)/2.0f);
        const auto available=static_cast<std::int32_t>(owner->Icon_Width);
        x=available<half ? available-half : half>0 ? half : 0;
    }
    Component_Slot_ZE(component,x,1); Component_Slot_ZE(component,0,3); Append_Component_ZE(owner,component);
    return component;
}
}
namespace leaf {
std::uint32_t Build_Object_Tooltip_ZE(void* self,void* component) {
    auto* owner=static_cast<Tooltip_Owner_ZE*>(self);
    auto* object=static_cast<Component_ID_ZE*>(component)->ID==0x2c0 ? owner->Selected : static_cast<Tooltip_Object_ZE*>(owner->Objects[Component_Get_Slot_ZE(component,0)].Object);
    if(object) {
        auto* type=static_cast<Tooltip_Type_ZE*>(object->Type);
        game_stl::String image,title,description;
        Copy_String_Construct(&image,&type->Tooltip_Image);
        Copy_String_Construct(&title,&type->Title);
        Copy_String_Construct(&description,&type->Description);
        auto* localized=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),&title,1));
        game_stl::WString wide;
        // Inline wstring copy has the same SSO/capacity policy as 0x14007a960.
        Copy_Construct_WString(&wide,localized);
        Build_Tooltip_Banner_ZE(owner,image.c_str(),&wide,nullptr);
        localized=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),&description,1));
        if(&wide!=localized) Assign_Wide_Text_TC(&wide,localized->c_str(),localized->Size);
        Create_Wrapped_Text_YY(owner,Template_Component_ZE(0x1e7),&wide,&owner->Components,nullptr,1,0,0,0,0);
        game_stl::Tidy(&wide);game_stl::Tidy(&description);game_stl::Tidy(&title);game_stl::Tidy(&image);
    }
    return 1;
}
REIMPL_REPLACE(0x1402f0af0,leaf::Build_Object_Tooltip_ZE);
void Build_Entry_Tooltip_ZE(void* self,std::int32_t index) {
    auto* owner=static_cast<Tooltip_Owner_ZE*>(self);
    if(index<0 || index>=static_cast<std::int32_t>(owner->Entries.Last-owner->Entries.First) || !owner->Active) return;
    auto* entry=owner->Entries.First[index].Entry;
    game_stl::String image,title,description;
    Copy_String_Construct(&image,&entry->Image);Copy_String_Construct(&title,&entry->Title);Copy_String_Construct(&description,&entry->Description);
    game_stl::WString wideTitle,wideDescription;
    Copy_Construct_WString(&wideTitle,Find_Localized_Name_UQ(localization::Master_As<void>(),&title,1));
    Copy_Construct_WString(&wideDescription,Find_Localized_Name_UQ(localization::Master_As<void>(),&description,1));
    Build_Tooltip_Banner_ZE(owner,image.c_str(),&wideTitle,&wideDescription);
    void* layout=Template_Component_ZE(0x1e5);
    const float width=Component_Width_ZE(layout), left=Component_Left_ZE(layout);
    Center_Image_ZE(owner,"e_line2.tga",static_cast<std::int32_t>(width/2.0f-left),true);
    void* frame=Image_Component_ZE("e_against_frame.tga",false);
    Component_Slot_ZE(frame,-static_cast<std::int32_t>(Component_Left_ZE(Template_Component_ZE(0x1e5))),1);
    Component_Slot_ZE(frame,0,3);Append_Component_ZE(owner,frame);
    const auto extent=static_cast<std::int32_t>(Component_Extent_ZE(frame));
    const auto step=extent/3;
    const auto halfStep=step/2;
    std::int32_t x=Component_Get_Slot_ZE(frame,1);
    Component_Slot_ZE(frame,extent/2+x,1);
    for(std::int32_t i=0;i<3;++i) {
        const char* key=i<entry->Icon_Count ? entry->Icons[i].c_str() : nullptr;
        game_stl::String iconImage;
        void* icon=Create_Matchup_Icon_ZE(owner,key,iconImage);
        Component_Slot_ZE(icon,halfStep+x,1);
        x+=step;
        if(i==2) Component_Slot_ZE(icon,1,0);
        game_stl::Tidy(&iconImage);
    }
    game_stl::Tidy(&wideDescription);game_stl::Tidy(&wideTitle);game_stl::Tidy(&description);game_stl::Tidy(&title);game_stl::Tidy(&image);
}
REIMPL_REPLACE(0x1402ec600,leaf::Build_Entry_Tooltip_ZE);
}

namespace leaf {
void Build_Matchup_Tooltip_ZE(void* self,void* goodArg,void* badArg) {
    auto* good=static_cast<Matchup_Strings_ZE*>(goodArg); auto* bad=static_cast<Matchup_Strings_ZE*>(badArg);
    if(!good || !bad || (!good->Count && !bad->Count)) return;
    auto* owner=static_cast<Tooltip_Owner_ZE*>(self);
    float green[4],red[4];
    engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(green,0,192,0,255);
    engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(red,192,0,0,255);
    void* layout=Template_Component_ZE(0x1e5);
    const float width=Component_Width_ZE(layout),left=Component_Left_ZE(layout);
    Center_Image_ZE(owner,"e_line2.tga",static_cast<std::int32_t>(width/2.0f-left),true);
    void* frame=Image_Component_ZE("e_against_frame.tga",false);
    Component_Slot_ZE(frame,-static_cast<std::int32_t>(Component_Left_ZE(Template_Component_ZE(0x1e5))),1);
    Component_Slot_ZE(frame,0,3);Append_Component_ZE(owner,frame);
    Set_Component_Color_ZE(frame,green);
    const auto extent=static_cast<std::int32_t>(Component_Extent_ZE(frame));
    const std::int32_t step=extent/3, half=step/2;
    std::int32_t x=Component_Get_Slot_ZE(frame,1);
    const auto middle=x+extent/2;
    Component_Slot_ZE(frame,middle,1);
    frame=Image_Component_ZE("e_against_frame.tga",false);
    Component_Slot_ZE(frame,middle+(extent-x)+4-static_cast<std::int32_t>(Component_Left_ZE(Template_Component_ZE(0x1e5))),1);
    Component_Slot_ZE(frame,0,3);Append_Component_ZE(owner,frame);Set_Component_Color_ZE(frame,red);
    std::int32_t iconX=x+half;
    for(std::int32_t i=0;i<6;++i) {
        const char* key=i<3 ? (i<good->Count ? good->Data[i].c_str() : nullptr) : (i-3<bad->Count ? bad->Data[i-3].c_str() : nullptr);
        if(i==0 || i==3) {
            game_stl::WString heading;heading.Buffer[0]=0;heading.Size=0;heading.Capacity=7;
            if(i==3) { x+=4;iconX+=4; }
            Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),(i==0 ? "TEXT_GOOD_AGAINST" : "TEXT_VULNERABLE_TO"),&heading);
            Create_Wrapped_Text_YY(owner,Template_Component_ZE(0x1e7),&heading,&owner->Components,i==0 ? green : red,0,x,0x1b,0,0);
            game_stl::Tidy(&heading);
        }
        game_stl::String image;
        void* icon=Create_Matchup_Icon_ZE(owner,key,image);
        Component_Slot_ZE(icon,iconX,1);
        x+=step;iconX+=step;
        if(i==5) Component_Slot_ZE(icon,1,0);
        game_stl::Tidy(&image);
    }


}
REIMPL_REPLACE(0x1402ea810,leaf::Build_Matchup_Tooltip_ZE);
}

#include "game/anim/animation_bits.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include <intrin.h>
namespace {
// GameObjectTypeClass / GameObjectClass fields read by 1403b6170.
struct Formation_Type_ZE;
struct Formation_Member_ZE { std::uint64_t Key; Formation_Type_ZE* Type; };
struct Formation_Locomotor_ZE { std::uint8_t pad00[0x720]; game_stl::String* Names; std::int32_t Count; };
static_assert(offsetof(Formation_Locomotor_ZE,Names)==0x720);
static_assert(offsetof(Formation_Locomotor_ZE,Count)==0x728);
struct Formation_Type_ZE {
 std::uint8_t pad00[0x67]; std::uint8_t Is_Team;
 std::uint8_t pad68[0x958-0x68]; Formation_Member_ZE* Members; std::int32_t Count;
 std::uint8_t pad964[0x1b60-0x964]; Formation_Type_ZE* Alternate;
 std::uint8_t pad1b68[0x1df8-0x1b68]; float Enemy_Radius;
 std::uint8_t pad1dfc[0x1e20-0x1dfc]; float Friendly_Radius;
 std::uint8_t pad1e24[0x1e44-0x1e24]; std::int32_t Group_Size;
 std::uint8_t pad1e48[0x10]; Formation_Locomotor_ZE* Locomotor;
};
static_assert(offsetof(Formation_Type_ZE,Is_Team)==0x67);
static_assert(offsetof(Formation_Type_ZE,Members)==0x958);
static_assert(offsetof(Formation_Type_ZE,Count)==0x960);
static_assert(offsetof(Formation_Type_ZE,Alternate)==0x1b60);
static_assert(offsetof(Formation_Type_ZE,Enemy_Radius)==0x1df8);
static_assert(offsetof(Formation_Type_ZE,Friendly_Radius)==0x1e20);
static_assert(offsetof(Formation_Type_ZE,Group_Size)==0x1e44);
static_assert(offsetof(Formation_Type_ZE,Locomotor)==0x1e58);
struct Formation_Point_ZE { float X,Y,Z; };
struct Formation_Attachment_ZE { std::uint8_t pad00[0xc9]; std::uint8_t Enabled; };
static_assert(offsetof(Formation_Attachment_ZE,Enabled)==0xc9);
struct Formation_Object_ZE {
 std::uint8_t pad00[0x58]; std::int32_t Owner;
 std::uint8_t pad5c[0x78-0x5c]; Formation_Point_ZE Position;
 std::uint8_t pad84[0xc8-0x84]; Formation_Attachment_ZE* Attachment;
 std::uint8_t padd0[0x298-0xd0]; Formation_Type_ZE* Type;
 std::uint8_t pad2a0[0x333-0x2a0]; std::uint8_t Flag333;
 std::uint8_t pad334[0xd]; std::uint8_t Flag341;
 std::uint8_t pad342[4]; std::uint8_t Flag346;
 std::uint8_t pad347[0x21]; std::uint8_t Flag368;
 std::uint8_t pad369[0x1e]; std::uint8_t Flag387;
 std::uint8_t pad388[0x18]; std::uint8_t Flags;
};
static_assert(offsetof(Formation_Object_ZE,Owner)==0x58);
static_assert(offsetof(Formation_Object_ZE,Position)==0x78);
static_assert(offsetof(Formation_Object_ZE,Attachment)==0xc8);
static_assert(offsetof(Formation_Object_ZE,Type)==0x298);
static_assert(offsetof(Formation_Object_ZE,Flag333)==0x333);
static_assert(offsetof(Formation_Object_ZE,Flag341)==0x341);
static_assert(offsetof(Formation_Object_ZE,Flag346)==0x346);
static_assert(offsetof(Formation_Object_ZE,Flag368)==0x368);
static_assert(offsetof(Formation_Object_ZE,Flag387)==0x387);
static_assert(offsetof(Formation_Object_ZE,Flags)==0x3a0);
struct Formation_Mode_ZE { void** Vtable; std::uint8_t pad08[0x10]; void* Objects; };
static_assert(offsetof(Formation_Mode_ZE,Objects)==0x18);
struct Formation_Query_Node_ZE { void* Unknown; void* Payload; void* Previous; Formation_Query_Node_ZE* Next; };
static_assert(offsetof(Formation_Query_Node_ZE,Payload)==8);
static_assert(offsetof(Formation_Query_Node_ZE,Next)==0x18);
struct Formation_Query_ZE { void* Unknown; Formation_Query_Node_ZE* First; };
static_assert(offsetof(Formation_Query_ZE,First)==8);
struct Formation_Zone_Node_ZE { void* Previous; Formation_Zone_Node_ZE* Next; void* Unknown; void* Payload; };
static_assert(offsetof(Formation_Zone_Node_ZE,Next)==8);
static_assert(offsetof(Formation_Zone_Node_ZE,Payload)==0x18);
struct Formation_Manager_ZE { std::uint8_t pad00[0x2f0]; Formation_Zone_Node_ZE Sentinel; };
static_assert(offsetof(Formation_Manager_ZE,Sentinel)==0x2f0);
struct Formation_Active_ZE { std::uint8_t pad00[0x18]; Formation_Manager_ZE* Objects; };
static_assert(offsetof(Formation_Active_ZE,Objects)==0x18);
struct Formation_Box_ZE { Formation_Point_ZE Center,Extent; };
struct Formation_Rect_ZE { float Axis[2],Other[2],Center[2],Extent[2]; };
static_assert(sizeof(Formation_Rect_ZE)==0x20);
void Formation_Bit_ZE(AnimationBits* bits,std::int32_t i,bool value) {
 const auto mask=static_cast<std::uint8_t>(1u<<(static_cast<std::uint32_t>(i)&7));
 auto& byte=bits->Data[i>>3]; byte=value?static_cast<std::uint8_t>(byte|mask):static_cast<std::uint8_t>(byte&~mask);
}
Formation_Type_ZE* Formation_Model_Type_ZE(Formation_Type_ZE* type) {
 if(!leaf::Get_Type_Model_YP(type,1,nullptr) && type->Alternate) return type->Alternate;
 return type;
}
void Formation_Trig_ZE(float angle,float& sine,float& cosine,bool sine_first) {
 const bool tiny=(std::bit_cast<std::uint32_t>(angle)&0x7f800000)<=0x1d000000;
 auto sin_value=[&] { return tiny?angle:foundation::Sine(angle); };
 auto cos_value=[&] { return tiny?1.0f:foundation::Cosine(angle); };
 if(sine_first) { sine=sin_value(); cosine=cos_value(); } else { cosine=cos_value(); sine=sin_value(); }
}
}
namespace leaf {
std::uint8_t Build_Formation_Positions_ZE(void* self,const float* position,const float* angles,void* type_value,std::int32_t player,std::uint8_t zones,void* output,void* bit_output,std::uint32_t explicit_count,std::uint8_t bypass_grid,void* exclusions,std::uint8_t filter12,std::uint8_t filter13) {
 auto* mode=static_cast<Formation_Mode_ZE*>(self);
 auto* type=static_cast<Formation_Type_ZE*>(type_value);
 auto* points=static_cast<game_stl::Vector<Formation_Point_ZE>*>(output);
 auto* bits=static_cast<AnimationBits*>(bit_output);
 auto* excluded=static_cast<game_stl::Vector<Formation_Object_ZE*>*>(exclusions);
 const auto count=explicit_count?explicit_count:static_cast<std::uint32_t>(type->Count);
 if(!count) return 0;
 Resize_Uninitialized_Triples_SV(points,static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(count))));
 resize_animation_bits(bits,static_cast<std::int32_t>(count));
 for(std::int32_t i=0;i<static_cast<std::int32_t>(count);++i) { points->First[i]={position[0],position[1],position[2]}; Formation_Bit_ZE(bits,i,false); }
 auto* representative=explicit_count?type:type->Members[0].Type;
 auto* model_type=Formation_Model_Type_ZE(representative);
 float radii[2]={0,0};
 reimpl::original<void(*)(void*,float*,float*)>(0x14041b170)(model_type,radii,radii+1);
 engine::modes::Formation_Points<Formation_Point_ZE> inner_storage;
 auto* inner=&inner_storage.Values;
 Formation_Box_ZE bounds;
 std::uint8_t valid=1;
 auto check=[&](std::int32_t i,Formation_Type_ZE* member) {
  member=Formation_Model_Type_ZE(member);
  auto result=reimpl::original<bool(*)(void*,void*,std::uintptr_t,std::uint32_t)>(0x14050e120)(&engine::modes::Collision_Grid(),member,reinterpret_cast<std::uintptr_t>(&points->First[i]),0);
  if(!bypass_grid) result &= !GameModeClass_Grid_Point_OJ(mode,player,&points->First[i].X,0);
  valid &= static_cast<std::uint8_t>(result); Formation_Bit_ZE(bits,i,result!=0);
 };
 const float radians=((0x1.921fb6p+1f)*2.0f)/360.0f;
 if(!representative->Is_Team) {
  if(!Generate_Spaced_Rows_TG(radii,count,inner,&bounds)) return 0;
  for(std::int32_t i=0;i<static_cast<std::int32_t>(count);++i) {
   points->First[i]={position[0],position[1],position[2]};
   const auto point=inner->First[i]; float sine,cosine;
   Formation_Trig_ZE(angles[2]*radians,sine,cosine,false);
   auto& dest=points->First[i]; dest.Z=point.Z+dest.Z;
   dest.X=(cosine*point.X-sine*point.Y)+dest.X;
   dest.Y=(sine*point.X+cosine*point.Y)+dest.Y;
   check(i,explicit_count?type:type->Members[i].Type);
  }
 } else {
  const auto group_size=type->Count<type->Group_Size?type->Count:type->Group_Size;
  bool land=false; auto* locomotor=type->Locomotor;
  if(locomotor && reinterpret_cast<std::uintptr_t>(locomotor)!=static_cast<std::uintptr_t>(-0x718ll)) {
   auto* key=static_cast<char*>(reimpl::original<void*(*)(std::size_t)>(0x140769c58)(32));
   std::memcpy(key,"LAND_TEAM_CONTAINER_LOCOMOTOR\000",30);
   if(locomotor->Names) for(std::int32_t i=0;i<locomotor->Count;++i) {
    auto& name=locomotor->Names[i];
    if(name.Size==29 && !std::memcmp(name.c_str(),key,29)) {land=true;break;}
   }
   reimpl::original<void(*)(void*,std::size_t)>(0x140769c94)(key,0);
  }
  Formation_Box_ZE inner_bounds;
  if(land) {
   const float spacing=::tiny::Get_Float_Field<0x16d4>(representative);
   float dimensions[2]; Get_Type_Dimensions_YX(model_type,dimensions,dimensions+1);
   Build_Formation_Grid_TK(dimensions,spacing*20.0f,static_cast<std::uint32_t>(group_size),inner,&inner_bounds.Center.X);
  } else if(!Generate_Spaced_Rows_TG(radii,static_cast<std::uint32_t>(group_size),inner,&inner_bounds)) return 0;
  engine::modes::Formation_Points<Formation_Point_ZE> outer_storage;
  auto* outer=&outer_storage.Values;
  const auto groups=static_cast<std::int32_t>(static_cast<std::int64_t>(type->Count-1+group_size)/group_size);
  float outer_radii[2]={inner_bounds.Extent.X*2.5f,inner_bounds.Extent.Y*2.5f};
  if(!Generate_Spaced_Rows_TG(outer_radii,static_cast<std::uint32_t>(groups),outer,&bounds)) return 0;
  std::int32_t start=0;
  for(std::int32_t group=0;group<groups;++group) {
   Formation_Point_ZE direction; Formation_Point_ZE zero={0,0,0};
   Direction_To_Euler_BV(&direction,&zero,&outer->First[group]);
   const auto next=start+group_size; const auto limit=next<type->Count?next:type->Count;
   for(std::int32_t i=start;i<limit;++i) {
    points->First[i]={position[0],position[1],position[2]};
    const auto point=inner->First[i-start]; float sine,cosine;
    Formation_Trig_ZE(direction.Z*radians,sine,cosine,false);
    const auto center=outer->First[group];
    const float y=(sine*point.X+cosine*point.Y)+center.Y;
    const float x=(cosine*point.X-sine*point.Y)+center.X;
    Formation_Trig_ZE(angles[2]*radians,sine,cosine,false);
    auto& dest=points->First[i]; dest.Z=(point.Z+center.Z)+dest.Z;
    dest.X=(cosine*x-sine*y)+dest.X; dest.Y=(sine*x+cosine*y)+dest.Y;
    check(i,type->Members[i].Type);
   }
   start=next;
  }
 }
 float sine,cosine; Formation_Trig_ZE(radians*angles[2],sine,cosine,true);
 float axis[2]={cosine,sine},other[2]={-sine,cosine};
 float extent[2]={bounds.Extent.X*20.0f,bounds.Extent.Y*20.0f};
 Formation_Rect_ZE formation; Construct_Four_Pairs_BS(&formation,position,extent,axis,other);
 float planar_bounds[4]; Compute_Oriented_Rect_Bounds_TV(&formation,planar_bounds);
 bounds.Center={position[0],position[1],position[2]}; bounds.Extent={planar_bounds[2]/2.0f,planar_bounds[3]/2.0f,1000.0f};
 auto* query=reinterpret_cast<Formation_Query_ZE*>(::tiny::Get_Qword_Field<0xd8>(mode->Objects));
 Query_Spatial_Bounds_VW(query,&bounds);
 for(auto* node=query->First;node;node=node->Next) {
  auto* object=node->Payload?reinterpret_cast<Formation_Object_ZE*>(static_cast<std::uint8_t*>(node->Payload)-0x28):nullptr;
  if(!object) continue;
  if(!(object->Flag368==255 || !filter13 || (object->Attachment && object->Attachment->Enabled))) continue;
  if(!(object->Flag346!=255 || object->Flag333==255 || !filter12) || object->Flag387!=255) continue;
  bool omit=false;
  if(excluded && object->Type==excluded->First[0]->Type) {
   const auto n=static_cast<std::int32_t>(excluded->Last-excluded->First);
   for(std::int32_t i=0;i<n;++i) if(excluded->First[i]==object) {omit=true;break;}
  }
  if(omit) continue;
  Formation_Rect_ZE object_bounds; Construct_Rotated_Bounds_KR(object,&object_bounds);
  if(!reimpl::original<bool(*)(void*,void*)>(0x14020d690)(&formation,&object_bounds)) continue;
  for(std::int32_t i=0;i<type->Count;++i) {
   Formation_Point_ZE direction; Direction_To_Euler_BV(&direction,position,&points->First[i]);
   Formation_Trig_ZE(direction.Z*radians,sine,cosine,true);
   float member_axis[2]={cosine,sine},member_other[2]={-sine,cosine};
   auto* member=Formation_Model_Type_ZE(explicit_count?type:type->Members[i].Type);
   const float center[2]={points->First[i].X,points->First[i].Y}; float dimensions[2]={0,0};
   Get_Type_Dimensions_YX(member,dimensions,dimensions+1);
   Formation_Rect_ZE member_bounds; Construct_Four_Pairs_BS(&member_bounds,center,dimensions,member_axis,member_other);
   if(reimpl::original<bool(*)(void*,void*)>(0x14020d690)(&member_bounds,&object_bounds)) {valid=0;Formation_Bit_ZE(bits,i,false);}
  }
 }
 if(zones) {
  auto* manager=(*engine::modes::Manager_Field<Formation_Active_ZE*,0x38>())->Objects;
  auto* node=manager->Sentinel.Next;
  AnimationBits friendly; construct_animation_bits(&friendly,bits->BitCount);
  Fill_Bit_Array_KK(&friendly,*engine::config::Game_Constants_Field<std::uint8_t,0x118a0>()==0);
  for(;node!=&manager->Sentinel;node=node->Next) {
   auto* object=node->Payload?reinterpret_cast<Formation_Object_ZE*>(static_cast<std::uint8_t*>(node->Payload)-0x18):nullptr;
   if(!object || (object->Flags&0x42)) continue;
   void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);
   float radius=object->Type->Friendly_Radius;
   if(radius>0.0f && Flag_Table_Is_Clear(owner,player) && *engine::config::Game_Constants_Field<std::uint8_t,0x118a0>()) {
    radius*=radius;
    for(std::uint32_t i=0;i<points->size();++i) {
     const float dy=object->Position.Y-points->First[i].Y,dx=object->Position.X-points->First[i].X;
     if(radius>=dy*dy+dx*dx) Formation_Bit_ZE(&friendly,static_cast<std::int32_t>(i),true);
    }
   }
   // Signature from call site 1403b725a: RCX mode, EDX owner; full RAX result used.
   auto* record=reinterpret_cast<void*(*)(void*,std::int32_t)>(mode->Vtable[0x220/8])(mode,object->Owner);
   radius=object->Type->Enemy_Radius;
   if(radius>0.0f && !Flag_Table_Is_Clear(owner,player) && (object->Flag341==255 || (record && engine::calculation::Player_Eligibility(record)))) {
    radius*=radius;
    for(std::uint32_t i=0;i<points->size();++i) {
     const float dy=object->Position.Y-points->First[i].Y,dx=object->Position.X-points->First[i].X;
     if(radius>dy*dy+dx*dx) {valid=0;Formation_Bit_ZE(bits,static_cast<std::int32_t>(i),false);}
    }
   }
  }
  for(std::int32_t i=0;i<bits->BitCount;++i) {
   const auto mask=static_cast<std::uint8_t>(1u<<(static_cast<std::uint32_t>(i)&7));
   const bool enabled=(bits->Data[i>>3]&mask) && (friendly.Data[i>>3]&mask);
   if(!enabled) valid=0;
   Formation_Bit_ZE(bits,i,enabled);
  }
  clear_animation_auxiliary_storage(&friendly);
 }
 return valid;
}
REIMPL_REPLACE(0x1403b6170,Build_Formation_Positions_ZE);
}
