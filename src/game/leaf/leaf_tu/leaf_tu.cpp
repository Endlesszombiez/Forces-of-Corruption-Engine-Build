#include <algorithm>
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/saves/path_storage.hpp"
#include "game/render/model_link.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/render/lightning.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/render/effect_lifecycle.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/lobby_storage.hpp"
#include "game/platform/steam_context.hpp"
#include "game/application/executable_access.hpp"
#include "game/application/build_version.hpp"
#include "game/ui/dialog_frame.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/gadget.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/camera_fitting.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include <windows.h>
#include <oleauto.h>
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/core/debug.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include <intrin.h>
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "leaf_api_tu.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include <cmath>
#include <cstddef>
#include <cstring>

namespace {
// Original class names unknown; layouts follow the loads/stores in the assigned routines.
struct Triple_TU { float X, Y, Z; };
static_assert(sizeof(Triple_TU)==12);
struct Sphere_TU { Triple_TU Center; std::uint8_t Pad0c[12]; float Radius; std::uint8_t Pad1c[8]; };
static_assert(sizeof(Sphere_TU)==0x24);
static_assert(offsetof(Sphere_TU,Center)==0);
static_assert(offsetof(Sphere_TU,Radius)==0x18);
struct Sphere_Owner_TU { std::uint8_t Pad[0x1c0]; game_stl::Vector<Sphere_TU> Spheres; };
static_assert(offsetof(Sphere_Owner_TU,Spheres)==0x1c0);
struct Object_List_Node_TU { Object_List_Node_TU* Next; std::uint8_t Pad08[16]; void* Object; };
static_assert(offsetof(Object_List_Node_TU,Next)==0);
static_assert(offsetof(Object_List_Node_TU,Object)==0x18);
struct Record_Object_TU { std::uint8_t Pad[0x40]; game_stl::Vector<void*> Records; };
static_assert(offsetof(Record_Object_TU,Records)==0x40);
struct Record_Manager_TU { std::uint8_t Pad[0x40]; Object_List_Node_TU* Head; std::uint8_t Pad48[0x30]; std::uint8_t Map[0x40]; };
static_assert(offsetof(Record_Manager_TU,Head)==0x40);
static_assert(offsetof(Record_Manager_TU,Map)==0x78);
struct Layout_Target_TU { std::uint8_t Pad[0x38]; std::int32_t State; };
static_assert(offsetof(Layout_Target_TU,State)==0x38);
struct Layout_Owner_TU { Layout_Target_TU* Target; std::uint8_t Pad08[0x10]; std::int32_t Mode; };
static_assert(offsetof(Layout_Owner_TU,Target)==0);
static_assert(offsetof(Layout_Owner_TU,Mode)==0x18);
// UPnP connection description, copied by 0x140226420.
struct Connection_Description_TU {
    game_stl::WString Text[12]; std::uint8_t Nat, Mapping, Pad182[6];
    game_stl::WString Access, Link; std::uint32_t Upstream, Downstream;
};
static_assert(offsetof(Connection_Description_TU,Text)==0);
static_assert(offsetof(Connection_Description_TU,Nat)==0x180);
static_assert(offsetof(Connection_Description_TU,Mapping)==0x181);
static_assert(offsetof(Connection_Description_TU,Access)==0x188);
static_assert(offsetof(Connection_Description_TU,Link)==0x1a8);
static_assert(offsetof(Connection_Description_TU,Upstream)==0x1c8);
static_assert(offsetof(Connection_Description_TU,Downstream)==0x1cc);
static_assert(sizeof(Connection_Description_TU)==0x1d0);

}
namespace leaf {
void Add_Text_Forward_TU(const char* text) { Add_Global_Text_TQ(text); }
REIMPL_REPLACE(0x14013e160,leaf::Add_Text_Forward_TU);

std::int32_t Allocate_Vertex_Stream_TU(std::int32_t count,std::int32_t* index) {
    return engine::graphics::Lock_Primitive_Vertex_36(count,index);
}

void Collect_Overlapping_Spheres_TU(void* self,const float* center,float radius,void* output) {
    auto* owner=static_cast<Sphere_Owner_TU*>(self);
    auto* result=static_cast<game_stl::Vector<void*>*>(output);
    if(owner->Spheres.Last-owner->Spheres.First==0) return;
    std::uint32_t i=0;
    do {
        auto* sphere=owner->Spheres.First+i;
        const float x=sphere->Center.X-center[0], z=sphere->Center.Z-center[2], y=sphere->Center.Y-center[1];
        // COMISS/JAE skips only ordered >=; unordered distances are included.
        if(!(std::sqrt((y*y+x*x)+z*z)>=radius+sphere->Radius)) {
            void* value=sphere;
            if(result->Last==result->End) Insert_Qword_SX(result,result->Last,&value);
            else *result->Last++=value;
        }
        ++i;
    } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(owner->Spheres.Last-owner->Spheres.First));
}
REIMPL_REPLACE(0x140199a50,leaf::Collect_Overlapping_Spheres_TU);

void Rebuild_Object_Record_Map_TU(void* self) {
    auto* manager=static_cast<Record_Manager_TU*>(self);
    reimpl::original<void(*)(void*)>(0x14050b200)(manager->Map);
    for(auto* node=manager->Head->Next;node!=manager->Head;node=node->Next) {
        auto* object=static_cast<Record_Object_TU*>(node->Object);
        if(object && object->Records.Last-object->Records.First!=0) {
            std::uint32_t i=0;
            do { Add_Object_Record_Id_TM(self,object->Records.First[i],object); ++i; }
            while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(object->Records.Last-object->Records.First));
        }
    }
}
REIMPL_REPLACE(0x140503880,leaf::Rebuild_Object_Record_Map_TU);

void Enable_Group_Select_Controls_TU() {
    const auto* names=reimpl::at<char>(0x1408063d0); // RIP at 0x1400aa651; IDC_EDIT_GROUP_1_SELECT.
    for(std::int32_t i=0;i<24;++i) {
        game_stl::String key{}; game_stl::Construct_Empty(&key);
        const char* name=names+i*32;
        Assign_String_TA(&key,name,std::strlen(name));
        Dispatch_Gadget_Flag28_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11520),reinterpret_cast<const std::string*>(&key),1,1,1);
        game_stl::Tidy(&key);
    }
}
REIMPL_REPLACE(0x1400aa640,leaf::Enable_Group_Select_Controls_TU);

void Set_Layout_Mode_TU(void* self,std::int32_t mode) {
    auto* owner=static_cast<Layout_Owner_TU*>(self); owner->Mode=mode;
    auto** table=engine::graphics::Phase_Effects<void>(); // RIP at 0x140181a68.
    if(table[mode]) {
        // Signatures from call sites 0x140181a81/90/9a/a4: first preserves EDX mode; 0x90 defines EDX=1.
        auto invoke=[&](std::size_t slot) { void* p=table[mode]; (*static_cast<void(***)(void*)>(p))[slot](p); };
        void* first=table[mode]; (*static_cast<void(***)(void*,std::int32_t)>(first))[10](first,mode);
        void* p=table[mode]; (*static_cast<void(***)(void*,std::uint32_t)>(p))[9](p,1);
        invoke(10); invoke(11);
    }
    if(mode==6) { owner->Target->State=0; Dispatch_Box_Layout_By_Mode(owner->Target); Apply_Camera_Range_TD(owner->Target); Draw_Fullscreen_Background_TP(); }
}
REIMPL_REPLACE(0x140181a50,leaf::Set_Layout_Mode_TU);

void* Copy_Connection_Description_TU(void* self,const void* source) {
    auto* dst=static_cast<Connection_Description_TU*>(self); const auto* src=static_cast<const Connection_Description_TU*>(source);
    auto copy=[](game_stl::WString& d,const game_stl::WString& s) { if(&d!=&s) Assign_Wide_Text_TC(&d,s.c_str(),s.Size); };
    for(std::size_t i=0;i<12;++i) copy(dst->Text[i],src->Text[i]);
    dst->Nat=src->Nat; dst->Mapping=src->Mapping;
    copy(dst->Access,src->Access); copy(dst->Link,src->Link);
    dst->Upstream=src->Upstream; dst->Downstream=src->Downstream; return self;
}
REIMPL_REPLACE(0x140226420,leaf::Copy_Connection_Description_TU);

// Native 3D voice selection: game/audio/sample_playback.cpp.
}

namespace {
// GUIGadgetTextClass (RTTI vtable 0x140850760); common gadget fields copied by clone.
struct Text_Gadget_TU {
    void* Vtable; std::uint32_t Id, Pad0c; game_stl::String Name;
    std::uint32_t Style; std::uint32_t Rect[4]; std::uint32_t Flags44, Flags48, Flags4c, Flags50, Pad54;
    game_stl::WString Caption; std::uint8_t Pad78[0x20];
    void* Draw_Vector_Vtable; void** Draws; std::int32_t Draw_Count; std::uint32_t Draw_Capacity;
    std::uint8_t Dirty; std::uint8_t Padb1[7]; game_stl::WString Cached_Text;
};
static_assert(sizeof(Text_Gadget_TU)==0xd8);
static_assert(offsetof(Text_Gadget_TU,Id)==8);
static_assert(offsetof(Text_Gadget_TU,Name)==0x10);
static_assert(offsetof(Text_Gadget_TU,Style)==0x30);
static_assert(offsetof(Text_Gadget_TU,Rect)==0x34);
static_assert(offsetof(Text_Gadget_TU,Flags44)==0x44);
static_assert(offsetof(Text_Gadget_TU,Flags48)==0x48);
static_assert(offsetof(Text_Gadget_TU,Flags4c)==0x4c);
static_assert(offsetof(Text_Gadget_TU,Flags50)==0x50);
static_assert(offsetof(Text_Gadget_TU,Caption)==0x58);
static_assert(offsetof(Text_Gadget_TU,Draw_Vector_Vtable)==0x98);
static_assert(offsetof(Text_Gadget_TU,Draws)==0xa0);
static_assert(offsetof(Text_Gadget_TU,Draw_Count)==0xa8);
static_assert(offsetof(Text_Gadget_TU,Draw_Capacity)==0xac);
static_assert(offsetof(Text_Gadget_TU,Dirty)==0xb0);
static_assert(offsetof(Text_Gadget_TU,Cached_Text)==0xb8);
struct Render_Clone_Owner_TU { std::uint8_t Pad[0x900]; game_stl::Vector<void*> Objects; void* Prototype; };
static_assert(offsetof(Render_Clone_Owner_TU,Objects)==0x900);
static_assert(offsetof(Render_Clone_Owner_TU,Prototype)==0x918);
struct Effect_Key_TU { std::uint64_t Words[4]; };
static_assert(sizeof(Effect_Key_TU)==0x20);
struct Effect_Record_TU { std::uint32_t Value, Time, Hash, Pad; Effect_Key_TU Key; };
static_assert(sizeof(Effect_Record_TU)==0x30);
static_assert(offsetof(Effect_Record_TU,Key)==0x10);
struct Effect_Map_Holder_TU { std::uint8_t Pad[0x138]; void* Map; };
static_assert(offsetof(Effect_Map_Holder_TU,Map)==0x138);
struct Effect_Target_TU { std::uint8_t Pad[0xf0]; Effect_Map_Holder_TU* Holder; };
static_assert(offsetof(Effect_Target_TU,Holder)==0xf0);
struct Effect_Owner_TU { std::uint8_t Pad[0x17c]; std::int32_t Key; };
static_assert(offsetof(Effect_Owner_TU,Key)==0x17c);
}
namespace leaf {
// Callback: GUIGadgetTextClass slot 8, vtable pointer at 0x1408507a0.


void Add_Translated_Render_Clone_TU(void* self,const float* position) {
    auto* owner=static_cast<Render_Clone_Owner_TU*>(self);
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode) return;
    // Signature from call site 0x14003ec88: RCX mode, untouched RDX position; RAX scene.
    void* scene=(*static_cast<void*(***)(void*,const float*)>(mode))[32](mode,position);
    if(!scene) return;
    // Signature from call site 0x14003ecab: RCX prototype, EDX=0, R8 is vtable scratch.
    void* clone=(*static_cast<void*(***)(void*,std::uint32_t)>(owner->Prototype))[4](owner->Prototype,0);
    float transform[12]={1,0,0,position[0],0,1,0,position[1],0,0,1,position[2]};
    // Signatures from 0x14003ed10/1c: RCX receiver, RDX transform/clone.
    (*static_cast<void(***)(void*,const float*)>(clone))[5](clone,transform);
    (*static_cast<void(***)(void*,void*)>(scene))[5](scene,clone);
    // Signatures from 0x14003ed2a/45/68: RCX only, slots 0/1 retain/release.
    (*static_cast<void(***)(void*)>(clone))[0](clone);
    if(owner->Objects.Last==owner->Objects.End)
        Insert_Reference_SV(&owner->Objects,owner->Objects.Last,&clone);
    else {
        *owner->Objects.Last=clone;
        (*static_cast<void(***)(void*)>(clone))[0](clone);
        ++owner->Objects.Last;
    }
    (*static_cast<void(***)(void*)>(clone))[1](clone);
}
REIMPL_REPLACE(0x14003ec60,leaf::Add_Translated_Render_Clone_TU);

bool Remove_Matching_Effect_Records_TU(void* self,void* source,void* target) {
    auto* object=static_cast<Effect_Target_TU*>(target);
    if(!source || !target || !object->Holder || !object->Holder->Map) return false;
    Effect_Key_TU key;
    void* value=Init_Object_Key_From_Name(self,&key,source,0);
    auto* records=static_cast<game_stl::Vector<Effect_Record_TU>*>(Tree_Vector_Value_TA(object->Holder->Map,&static_cast<Effect_Owner_TU*>(self)->Key));
    std::int32_t removed=0;
    for(auto* record=records->First;record!=records->Last;) {
        if(!leaf_h::Record_Key_Equal(reinterpret_cast<const leaf_h::RecordKey*>(&record->Key),static_cast<const leaf_h::RecordKey*>(value))) { ++record; continue; }
        for(auto* next=record+1;next!=records->Last;++next) std::memcpy(next-1,next,sizeof(*next));
        Clear_Object_Key_Record(&records->Last[-1].Key);
        --records->Last; ++removed;
    }
    Clear_Object_Key_Record(&key);
    Remove_Named_Object_Effect(self,source,target,0);
    return removed>0;
}
REIMPL_REPLACE(0x1406fb1f0,leaf::Remove_Matching_Effect_Records_TU);
}

namespace {
struct Owned_Name_TU { void* Pointer; std::uint64_t Token; };
static_assert(sizeof(Owned_Name_TU)==0x10);
struct Saved_Record_TU { std::uint64_t Key, Value; Owned_Name_TU Name; std::uint64_t Extra; };
static_assert(sizeof(Saved_Record_TU)==0x28);
static_assert(offsetof(Saved_Record_TU,Key)==0);
static_assert(offsetof(Saved_Record_TU,Value)==8);
static_assert(offsetof(Saved_Record_TU,Name)==0x10);
static_assert(offsetof(Saved_Record_TU,Extra)==0x20);
struct Saved_Record_Owner_TU { std::uint8_t Pad[0x28]; game_stl::Vector<Saved_Record_TU> Records; };
static_assert(offsetof(Saved_Record_Owner_TU,Records)==0x28);
}
namespace leaf {
std::uint8_t Save_Game_Metadata_TU(void* /*unused*/,void* stream,const void* title) {
    auto* writer=static_cast<ChunkWriterClass*>(stream);
    std::uint32_t no_scoring=0;
    std::uint32_t version=*engine::simulation::Random_State_Field<std::uint32_t>();
    const auto frame=Calculate_Frame_CRC_TP(engine::simulation::Synchronizer_Field<void,0x0>(),&no_scoring)+*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    const auto count=Count_Flagged62_And_180(::players::Primary_Field<void>());
    const std::uint8_t mode=leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());
    const auto file_version=engine::build::Current().Build();
    std::uint8_t result=1;
    auto field=[&](std::uint8_t id,const void* data,std::int32_t size) {
        result &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id));
        result &= static_cast<std::uint8_t>(writer->Write(data,size,nullptr));
        result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    };
    field(5,&mode,1); field(4,&count,4); field(3,&current,4); field(1,&frame,4); field(2,&version,4);
    result &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));
    result &= static_cast<std::uint8_t>(writer->Write_WString(static_cast<const game_stl::WString*>(title)->c_str(),nullptr));
    result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    field(6,&file_version,4); return result;
}
REIMPL_REPLACE(0x140053950,leaf::Save_Game_Metadata_TU);

std::uint32_t Load_Named_Records_TU(void* self,void* /*unused*/,void* stream) {
    auto* owner=static_cast<Saved_Record_Owner_TU*>(self); auto* reader=static_cast<ChunkReaderClass*>(stream);
    Resize_Owned40_Vector_TC(&owner->Records,0);
    while(reader->Open_Chunk()) {
        if(reader->Cur_Chunk_Id()==0) {
            Saved_Record_TU record; record.Key=0; record.Value=0; Clear_Pair16_Base(&record.Name); record.Extra=0;
            if(owner->Records.Last==owner->Records.End) Insert_Owned_Record40_SZ(&owner->Records,owner->Records.Last,&record);
            else {
                auto* dst=owner->Records.Last; dst->Key=record.Key; dst->Value=record.Value;
                Copy_Registered_String_QE(&dst->Name,&record.Name); dst->Extra=record.Extra; ++owner->Records.Last;
            }
            Release_Owned_Pointer_Base(&record.Name.Pointer);
            auto* saved=owner->Records.Last-1;
            game_stl::String name{}; game_stl::Construct_Empty(&name);
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                    case 1: reader->Read(&saved->Key,8,nullptr); break;
                    case 2: reader->Read(&saved->Value,8,nullptr); break;
                    case 3: reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr); break;
                    case 4: reader->Read(&saved->Extra,8,nullptr); break;
                    default: break;
                }
                reader->Close_Micro_Chunk();
            }
            if(name.Size) Assign_Registered_Owned_Cstr_CC(&saved->Name,reinterpret_cast<const std::string*>(&name));
            Resolve_Name_Unless_None(&saved->Name); game_stl::Tidy(&name);
        }
        reader->Close_Chunk();
    }
    return 1;
}
REIMPL_REPLACE(0x14068dcf0,leaf::Load_Named_Records_TU);
}

namespace {
struct Draw_Buffer_TU { void* Buffer; std::uint32_t Pad08; std::int32_t Base, Count; std::uint32_t Pad14, Format; };
static_assert(offsetof(Draw_Buffer_TU,Buffer)==0);
static_assert(offsetof(Draw_Buffer_TU,Base)==0xc);
static_assert(offsetof(Draw_Buffer_TU,Count)==0x10);
static_assert(offsetof(Draw_Buffer_TU,Format)==0x18);
struct Draw_Index_Range_TU { std::uint8_t Pad[0x10]; std::int32_t Count; };
static_assert(offsetof(Draw_Index_Range_TU,Count)==0x10);
struct Gadget_Child_TU { std::uint8_t Pad[0x78]; std::uint8_t Flag78,Flag79; };
static_assert(offsetof(Gadget_Child_TU,Flag78)==0x78);
static_assert(offsetof(Gadget_Child_TU,Flag79)==0x79);
struct Gadget_Child_Node_TU { Gadget_Child_Node_TU* Next; void* Prev; Gadget_Child_TU* Child; };
static_assert(offsetof(Gadget_Child_Node_TU,Next)==0);
static_assert(offsetof(Gadget_Child_Node_TU,Child)==0x10);
struct Dialog_Layout_TU {
    std::uint8_t Pad00[8]; std::uint32_t Id; std::uint8_t Pad0c[0x44];
    std::int32_t Width,Height; std::uint8_t Pad58[0x60];
    float X,Y,W,H; Gadget_Child_Node_TU* Children;
    std::uint8_t Padd0[0x3c]; float Top,Left,Right,Bottom;
};
static_assert(offsetof(Dialog_Layout_TU,Id)==8);
static_assert(offsetof(Dialog_Layout_TU,Width)==0x50);
static_assert(offsetof(Dialog_Layout_TU,Height)==0x54);
static_assert(offsetof(Dialog_Layout_TU,X)==0xb8);
static_assert(offsetof(Dialog_Layout_TU,Y)==0xbc);
static_assert(offsetof(Dialog_Layout_TU,W)==0xc0);
static_assert(offsetof(Dialog_Layout_TU,H)==0xc4);
static_assert(offsetof(Dialog_Layout_TU,Children)==0xc8);
static_assert(offsetof(Dialog_Layout_TU,Top)==0x10c);
static_assert(offsetof(Dialog_Layout_TU,Left)==0x110);
static_assert(offsetof(Dialog_Layout_TU,Right)==0x114);
static_assert(offsetof(Dialog_Layout_TU,Bottom)==0x118);
}
namespace leaf {
std::uint32_t Draw_Current_Buffer_TU(std::int32_t kind,std::uint32_t effect,std::int32_t alternate,std::int32_t cull) {
    Set_Render_Mode_OC(reinterpret_cast<void*>(static_cast<std::intptr_t>(kind)),effect,alternate,cull);
    const auto enabled=engine::graphics::Fog_Enable();
    Set_Render_State_28_SE(0); Set_Render_State_MS(0x89,0);
    auto* buffer=*engine::graphics::Primitive_Buffer_Field<Draw_Buffer_TU*,0x48>();
    // Signature from call site 0x14017fcb9: RCX buffer; RDX holds vtable scratch.
    (*static_cast<void(***)(void*)>(buffer->Buffer))[12](buffer->Buffer);
    auto* indices=*engine::graphics::Primitive_Buffer_Field<Draw_Index_Range_TU*,0x60>();
    std::uint8_t result;
    if(indices->Count>0) {
        Invoke_Held_Object_Slot12_SG(indices,0,0,0);
        result=Draw_Vertex_Range_SY(*engine::graphics::Primitive_Buffer_Field<void*,0x48>(),kind,*engine::graphics::Primitive_Buffer_Field<void*,0x60>(),1);
    } else if(kind==4) {
        buffer=*engine::graphics::Primitive_Buffer_Field<Draw_Buffer_TU*,0x48>(); kind=0;
        const auto primitives=(buffer->Count>>2)*2;
        Set_Cached_Indices_LY(*engine::graphics::Postprocess_Field<void*,engine::graphics::Postprocess_Slot::Indices>());
        Set_Global_FVF_RX(buffer->Format); Set_Stream_Source_MS(0,buffer->Buffer,0,0x18);
        Draw_Indexed_Primitive_NA(engine::graphics::Primitive_Types[0],buffer->Base,0,buffer->Count,0,primitives);
        result=1; buffer->Base+=buffer->Count; buffer->Count=0;
    } else result=Draw_Buffer_24_CT(*engine::graphics::Primitive_Buffer_Field<void*,0x48>(),kind,1);
    Select_Primitive_Effect_PU(reinterpret_cast<void*>(static_cast<std::intptr_t>(kind)),effect);
    Set_Render_State_28_SE(enabled); return result;
}
REIMPL_REPLACE(0x14017fc70,leaf::Draw_Current_Buffer_TU);

void Resize_Dialog_Layout_TU(void* self,std::uint8_t notify) {
    engine::ui::Resize_Dialog_Layout(self,notify);
}
REIMPL_REPLACE(0x1401e31f0,leaf::Resize_Dialog_Layout_TU);
}

namespace leaf {
void Clip_Polygon_To_Plane_TU(void* self,const float* plane) {
    engine::graphics::Clip_Polygon(self,plane);
}


}

namespace {
struct Political_Source_TU { std::uint8_t Pad[0x298]; void* Type; };
static_assert(offsetof(Political_Source_TU,Type)==0x298);
struct Political_Owner_TU { std::uint8_t Pad[0x28]; leaf_h::RecordSource* Source; };
static_assert(offsetof(Political_Owner_TU,Source)==0x28);
struct Political_Target_TU { std::uint8_t Pad[0xa0]; std::uint8_t Map[0x28]; };
static_assert(offsetof(Political_Target_TU,Map)==0xa0);
struct Player_Identity_TU { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; std::uint64_t Faction; };
static_assert(offsetof(Player_Identity_TU,Id)==0x4c);
static_assert(offsetof(Player_Identity_TU,Faction)==0x68);
struct Component_TU { void* Vtable; std::uint8_t Pad08[0x20]; Component_TU* Parent; };
static_assert(offsetof(Component_TU,Parent)==0x28);
struct Drag_Manager_TU { std::uint8_t Pad[0x2168]; DynamicVectorClass<void*> Drag; std::uint8_t Pad2180[0x2a]; std::uint8_t Shift; };
static_assert(offsetof(Drag_Manager_TU,Drag)==0x2168);
static_assert(offsetof(Drag_Manager_TU,Shift)==0x21aa);
}
namespace leaf {
void Update_Political_Leaning_TU(void* self,void* source,void* target,std::int32_t* player) {
    auto* object=static_cast<Political_Source_TU*>(source);
    if(!object->Type || !player) return;
    std::int32_t leaning=0;
    const auto faction=leaf::Read_Political_Control_AC(object->Type,&leaning,nullptr);
    if(leaning<0) leaning=0; else if(leaning>5) leaning=5;
    if(*player==-1) {
        if(leaning>0) {
            auto* found=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),reinterpret_cast<void*>(faction));
            if(found) *player=reinterpret_cast<Player_Identity_TU*>(found)->Id;
        }
    } else {
        auto* found=static_cast<Player_Identity_TU*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),*player));
        if(found && found->Faction!=faction) leaning=-leaning;
    }
    std::int32_t key_id=0; Effect_Key_TU key;
    auto* value=leaf_h::Key_Init_From_Source(reinterpret_cast<leaf_h::RecordKey*>(&key),static_cast<Political_Owner_TU*>(self)->Source,5,0);
    auto* map=static_cast<Political_Target_TU*>(target)->Map;
    auto* records=static_cast<game_stl::Vector<Effect_Record_TU>*>(Tree_Vector_Value_TA(map,&key_id));
    if(static_cast<std::uint64_t>(records->End-records->First)<16) Rebuild_Key_Vector_KQ(records,16);
    const auto time=Scale_Round_Plus_Base_Entry(map,-1.0f);
    for(auto* record=records->First;record!=records->Last;++record) {
        if(!leaf_h::Record_Key_Not_Equal(reinterpret_cast<const leaf_h::RecordKey*>(&record->Key),value)) {
            record->Value=leaning; record->Time=time;
            record->Hash=crc32_bytes_Entry("TEXT_TOOLTIP_POLITICAL_LEANING",30,0);
            Clear_Object_Key_Record(&key); return;
        }
    }
    Effect_Record_TU record; record.Value=leaning; record.Time=time;
    Copy_Object_Key_Record_Entry(&record.Key,value);
    record.Hash=crc32_bytes_Entry("TEXT_TOOLTIP_POLITICAL_LEANING",30,0);
    if(records->Last==records->End) Insert_Key_Triple_TE(records,records->Last,&record);
    else { records->Last->Value=record.Value; records->Last->Time=record.Time; records->Last->Hash=record.Hash; Copy_Object_Key_Record_Entry(&records->Last->Key,&record.Key); ++records->Last; }
    Clear_Object_Key_Record(&record.Key); Clear_Object_Key_Record(&key);
}
REIMPL_REPLACE(0x1403f5710,leaf::Update_Political_Leaning_TU);

void Update_Drag_Selection_TU(void* self,void* component) {
    auto* manager=static_cast<Drag_Manager_TU*>(self); auto* node=static_cast<Component_TU*>(component);
    while(node->Parent) node=node->Parent;
    void* selected=node;
    Debug_Printf("\012+++++++++++++++++++++++++++++++++++++++++ %s\012",Text_CStr_Or_Null_Entry(node));
    const auto object=leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(node),0);
    if(!object) {
        if(!manager->Shift) { Unselect_Campaign_Components_TE(self); Debug_Printf("Clicked on empty component %s.  Clear out selection list\012",Text_CStr_Or_Null_Entry(node)); }
        return;
    }
    const bool shift=manager->Shift!=0;
    if(!shift) Unselect_Campaign_Components_TE(self);
    // Signatures from 0x1403df6cd/de and 0x1403df7d9: RCX only; slots 59 (EAX) and 18 (AL).
    if(shift && (*reinterpret_cast<std::int32_t(***)(void*)>(node))[59](node)==3) {
        Debug_Printf("Attempting to remove %s......",Text_CStr_Or_Null_Entry(node));
        for(std::int32_t i=0;i<manager->Drag.ActiveCount;++i) {
            if(manager->Drag.Vector[i]==node) {
                void* receiver=manager->Drag.Vector[i];
                // Signature from 0x1403df7a8: RCX receiver, slot 19; no result read.
                (*static_cast<void(***)(void*)>(receiver))[19](receiver);
                Erase_Pointer_Vector_BP(&manager->Drag,i); return;
            }
        }
        return;
    }
    if(!(*reinterpret_cast<bool(***)(void*)>(node))[18](node)) {
        Debug_Printf(shift ? reimpl::at<const char>(0x140867b60) : reimpl::at<const char>(0x140867c10),Text_CStr_Or_Null_Entry(node)); return;
    }
    Dynamic_Vector_Add_Pointer(&manager->Drag,&selected);
    Debug_Printf(shift ? reimpl::at<const char>(0x140867b20) : reimpl::at<const char>(0x140867bd0),Text_CStr_Or_Null_Entry(node),manager->Drag.ActiveCount);
}
REIMPL_REPLACE(0x1403df630,leaf::Update_Drag_Selection_TU);
}

namespace {
std::uint32_t Hash_Integer_TU(std::uint32_t key) {
    const std::uint32_t value=(key^0xdeadbeef)&0x7fffffff;
    const auto signed_hash=static_cast<std::int32_t>((value%0x1f31d)*0x41a7-(value/0x1f31d)*0xb14);
    return static_cast<std::uint32_t>(signed_hash<0 ? signed_hash+0x7fffffff : signed_hash);
}
struct Integer_Hash_Node_TU { Integer_Hash_Node_TU *Next,*Prev; std::int32_t Key; std::uint32_t Pad14; game_stl::Vector<std::uint32_t> Values; };
static_assert(offsetof(Integer_Hash_Node_TU,Prev)==8);
static_assert(offsetof(Integer_Hash_Node_TU,Key)==0x10);
static_assert(offsetof(Integer_Hash_Node_TU,Values)==0x18);
struct Integer_Bucket_TU { Integer_Hash_Node_TU *First,*Last; };
struct Collision_Map_TU { std::uint8_t Pad[0x80]; Integer_Hash_Node_TU* Head; std::uint64_t Size; Integer_Bucket_TU* Buckets; std::uint8_t Pad98[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Collision_Map_TU,Head)==0x80);
static_assert(offsetof(Collision_Map_TU,Buckets)==0x90);
static_assert(offsetof(Collision_Map_TU,Mask)==0xa8);
struct Object_Id_TU { std::uint8_t Pad[0x50]; std::uint32_t Id; };
static_assert(offsetof(Object_Id_TU,Id)==0x50);
struct Lua_Thread_TU { void* State; std::uint8_t Pad[0x38]; };
static_assert(sizeof(Lua_Thread_TU)==0x40);
struct Lua_Owner_TU { std::uint8_t Pad[0x40]; game_stl::Vector<Lua_Thread_TU> Threads; void* Main; std::uint8_t Pad60[0xd0]; std::int32_t Id,Mode; };
static_assert(offsetof(Lua_Owner_TU,Threads)==0x40);
static_assert(offsetof(Lua_Owner_TU,Main)==0x58);
static_assert(offsetof(Lua_Owner_TU,Id)==0x130);
static_assert(offsetof(Lua_Owner_TU,Mode)==0x134);
struct Lua_Command_TU { std::int32_t Owner,Thread; game_stl::String First; std::uint32_t Kind,Pad2c; game_stl::String Second; };
static_assert(sizeof(Lua_Command_TU)==0x50);
static_assert(offsetof(Lua_Command_TU,Owner)==0);
static_assert(offsetof(Lua_Command_TU,Thread)==4);
static_assert(offsetof(Lua_Command_TU,First)==8);
static_assert(offsetof(Lua_Command_TU,Kind)==0x28);
static_assert(offsetof(Lua_Command_TU,Second)==0x30);
}
namespace leaf {
void Notify_Collisions_For_Object_TU(void* self,void* object) {
    if(!object) return;
    auto* map=static_cast<Collision_Map_TU*>(self);
    const auto key=static_cast<Object_Id_TU*>(object)->Id;
    game_stl::Vector<std::uint64_t> pending{};
    const auto& bucket=map->Buckets[static_cast<std::int64_t>(static_cast<std::int32_t>(Hash_Integer_TU(key)))&map->Mask];
    auto* node=bucket.Last;
    if(node!=map->Head) {
        while(node->Key>static_cast<std::int32_t>(key)) { if(node==bucket.First) { node=map->Head; break; } node=node->Prev; }
        if(node && node!=map->Head && node->Key>=static_cast<std::int32_t>(key) && node->Values.Last-node->Values.First!=0) {
            std::uint32_t i=0;
            do {
                void* collision=Find_Int_Keyed_Value_JM(self,node->Values.First[i]);
                if(collision && collision::Collision_Select_Peer(collision,object)) {
                    const auto value=reinterpret_cast<std::uint64_t>(collision);
                    if(pending.Last==pending.End) Insert_Qword_Vector_TB(&pending,pending.Last,&value);
                    else *pending.Last++=value;
                }
                ++i;
            } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(node->Values.Last-node->Values.First));
        }
    }
    if(pending.Last-pending.First!=0) {
        std::uint32_t i=0;
        do { if(pending.First[i]) Collision_Notify_Object_NS(reinterpret_cast<void*>(pending.First[i]),object); ++i; }
        while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(pending.Last-pending.First));
    }
    if(pending.First) game_stl::Deallocate_Bytes(pending.First,static_cast<std::uint64_t>(pending.End-pending.First)*8);
}
REIMPL_REPLACE(0x14050a020,leaf::Notify_Collisions_For_Object_TU);

void Queue_Lua_Command_TU(void* self,std::int32_t thread,const void* first,std::uint32_t kind,const void* second) {
    auto* owner=static_cast<Lua_Owner_TU*>(self);
    if(thread!=-1) {
        if(!owner || thread<0 || thread>=static_cast<std::int32_t>(owner->Threads.Last-owner->Threads.First) || !owner->Threads.First[thread].State) return;
    } else if(!owner && !engine::lua::Script_Debug_Enabled()) {
        auto** head=engine::lua::Instance_Registry_Field<Object_List_Node_TU*,0x8>();
        for(auto* node=(*head)->Next;node!=*head;node=node->Next) {
            auto* script=static_cast<Lua_Owner_TU*>(node->Object);
            if(script->Main && !script->Mode) {
                script->Mode=2; Lua_Set_Hook_CU(script->Main,reinterpret_cast<void*>(leaf::Lua_Debug_Hook_YC),4,0);
                for(std::int32_t i=0;i<static_cast<std::int32_t>(script->Threads.Last-script->Threads.First);++i)
                    if(script->Threads.First[i].State) Lua_Set_Hook_CU(script->Threads.First[i].State,reinterpret_cast<void*>(leaf::Lua_Debug_Hook_YC),4,0);
            }
        }
        engine::lua::Script_Debug_Enabled()=1;
    }
    auto* queue=engine::lua::Debugger_Field<game_stl::Vector<Lua_Command_TU>,0x140b09e90>();
    const auto old=static_cast<std::uint64_t>(queue->Last-queue->First), count=old+1;
    if(count<old) {
        auto* end=queue->First+count;
        reimpl::original<void(*)(void*,void*)>(0x14024c6c0)(end,queue->Last); queue->Last=end;
    } else if(count>old) {
        if(static_cast<std::uint64_t>(queue->End-queue->First)<count) { std::uint8_t tag[8]={}; /* 0x140250620 ignores its tag. */ Grow_Two_String80_SM(queue,count,tag); }
        else {
            auto* end=queue->Last;
            for(auto n=count-old;n;--n,++end) { std::memset(end,0,sizeof(*end)); game_stl::Construct_Empty(&end->First); game_stl::Construct_Empty(&end->Second); }
            reimpl::original<void(*)(void*,void*)>(0x14024c6c0)(end,end); queue->Last=end;
        }
    }
    queue->Last[-1].Owner=owner?owner->Id:-1; queue->Last[-1].Thread=thread;
    const auto* a=static_cast<const game_stl::String*>(first);
    if(&queue->Last[-1].First!=a) Assign_String_TA(&queue->Last[-1].First,a->c_str(),a->Size);
    const auto* b=static_cast<const game_stl::String*>(second);
    if(&queue->Last[-1].Second!=b) Assign_String_TA(&queue->Last[-1].Second,b->c_str(),b->Size);
    queue->Last[-1].Kind=kind;
}
REIMPL_REPLACE(0x140251360,leaf::Queue_Lua_Command_TU);
}

namespace {
struct Token_Node_TU { Token_Node_TU* Next; void* Prev; std::uint32_t Kind,Pad14; game_stl::String Text; std::uint32_t Number; std::uint8_t Flag,Pad3d[3]; };
static_assert(offsetof(Token_Node_TU,Next)==0);
static_assert(offsetof(Token_Node_TU,Text)==0x18);
static_assert(offsetof(Token_Node_TU,Number)==0x38);
struct Parsed_Gadget_TU { std::uint8_t Pad[0x58]; game_stl::WString Text; std::uint8_t Pad78[8]; std::uint32_t Value; };
static_assert(offsetof(Parsed_Gadget_TU,Text)==0x58);
static_assert(offsetof(Parsed_Gadget_TU,Value)==0x80);
void Move_Wide_Text_TU(game_stl::WString* dst,game_stl::WString* src) {
    if(dst!=src) { game_stl::Tidy(dst); std::memcpy(dst,src,sizeof(*dst)); src->Size=0; src->Capacity=7; src->Buffer[0]=0; }
}
struct Steam_Message_TU { std::uint8_t Pad[8]; game_stl::String Text; std::uint8_t Pad28[8]; std::uint64_t User; };
static_assert(offsetof(Steam_Message_TU,Text)==8);
static_assert(offsetof(Steam_Message_TU,User)==0x30);
struct Steam_Player_TU { std::uint8_t Pad[0x68]; std::uint64_t User; std::uint8_t Pad70[0x20]; std::int32_t Id; std::uint8_t Pad94[0x144]; };
static_assert(sizeof(Steam_Player_TU)==0x1d8);
static_assert(offsetof(Steam_Player_TU,User)==0x68);
static_assert(offsetof(Steam_Player_TU,Id)==0x90);
struct Steam_Message_Queue_TU {
    std::uint8_t Pad[0x2d0]; game_stl::Vector<Steam_Player_TU> Players;
    std::uint64_t Pad2e8; Steam_Message_TU** Map; std::uint64_t Map_Size,Offset,Size;
};
static_assert(offsetof(Steam_Message_Queue_TU,Players)==0x2d0);
static_assert(offsetof(Steam_Message_Queue_TU,Map)==0x2f0);
static_assert(offsetof(Steam_Message_Queue_TU,Map_Size)==0x2f8);
static_assert(offsetof(Steam_Message_Queue_TU,Offset)==0x300);
static_assert(offsetof(Steam_Message_Queue_TU,Size)==0x308);
struct Steam_Context_TU { std::uint8_t Pad[0x10]; void* Friends; };
static_assert(offsetof(Steam_Context_TU,Friends)==0x10);
void Convert_UTF8_TU(game_stl::WString* out,const game_stl::String* text) {
    leaf::Construct_Wide_From_UTF8_BP(out,reinterpret_cast<const std::string*>(text));
}
}
namespace leaf {
void Parse_Gadget_Value_And_Text_TU(void* /*unused*/,void* output,void* iterator) {
    auto* dst=static_cast<Parsed_Gadget_TU*>(output); auto** cursor=static_cast<Token_Node_TU**>(iterator);
    game_stl::String token{}; game_stl::Construct_Empty(&token);
    auto assign=[&] { const auto& text=(*cursor)->Text; if(&token!=&text) Assign_String_TA(&token,text.c_str(),text.Size); };
    assign(); *cursor=(*cursor)->Next; assign(); dst->Value=(*cursor)->Number;
    *cursor=(*cursor)->Next; assign();
    game_stl::String copy;
    leaf::Copy_String_Construct(&copy,&token);
    game_stl::WString wide; Convert_UTF8_TU(&wide,&copy);
    Move_Wide_Text_TU(&dst->Text,&wide); game_stl::Tidy(&wide);
    for(std::uint32_t i=0;i<4;++i) { *cursor=(*cursor)->Next; assign(); }
    game_stl::Tidy(&copy); game_stl::Tidy(&token);
}
REIMPL_REPLACE(0x1401dc920,leaf::Parse_Gadget_Value_And_Text_TU);

bool Pop_Steam_Message_TU(void* self,void* message,void* name,std::int32_t* player,std::uint64_t* user) {
    auto* queue=static_cast<Steam_Message_Queue_TU*>(self); if(!queue->Size) return false;
    auto* entry=queue->Map[(queue->Map_Size-1)&queue->Offset];
    *player=-1; *user=entry->User;
    game_stl::WString wide; Convert_UTF8_TU(&wide,&entry->Text);
    Move_Wide_Text_TU(static_cast<game_stl::WString*>(message),&wide); game_stl::Tidy(&wide);
    // IAT 0x1407fdc70 verified as SteamInternal_ContextInit; RIP 0x1400713a5 is context 0x140a10e00.
    using Context_Init_TU=Steam_Context_TU*(*)(void*);
    auto* context=engine::steam::Context_Call<Context_Init_TU>();
    // Signature from 0x1400713bd: RCX friends receiver, RDX user id, RAX is a narrow string.
    const char* persona=(*static_cast<const char*(***)(void*,std::uint64_t)>(context->Friends))[7](context->Friends,entry->User);
    game_stl::String text{}; game_stl::Construct_Empty(&text); Assign_String_TA(&text,persona,std::strlen(persona));
    Convert_UTF8_TU(&wide,&text); Move_Wide_Text_TU(static_cast<game_stl::WString*>(name),&wide);
    game_stl::Tidy(&wide); game_stl::Tidy(&text);
    const auto count=static_cast<std::uint64_t>(queue->Players.Last-queue->Players.First);
    for(std::uint64_t i=0;i<count;++i) if(queue->Players.First[i].User==entry->User) { if(queue->Players.First+i) *player=queue->Players.First[i].Id; break; }
    engine::steam::Pop_Message_Front(*reinterpret_cast<engine::steam::Message_Queue*>(reinterpret_cast<std::uint8_t*>(queue)+0x2e8));
    return true;
}
REIMPL_REPLACE(0x1400712b0,leaf::Pop_Steam_Message_TU);

bool Verify_Executable_Access_TU() {
    const auto result=engine::application::Verify_Executable_Access();
    if(result.Invoked)Debug_Printf("VistaUtilsClass:: Call to VerifyAccess returned result %08X, has_access = %s\n",
        static_cast<std::uint32_t>(result.Result),result.Has_Access?"true":"false");
    return result.Allowed;
}
REIMPL_REPLACE(0x14007f880,leaf::Verify_Executable_Access_TU);
}

namespace {
struct Save_File_TU { std::uint8_t Pad[0x28]; game_stl::String Name; std::uint8_t Pad48[0x24]; std::uint8_t Multiplayer,Pad6d[3]; };
static_assert(sizeof(Save_File_TU)==0x70);
static_assert(offsetof(Save_File_TU,Name)==0x28);
static_assert(offsetof(Save_File_TU,Multiplayer)==0x6c);
struct Save_File_List_TU { void* Vtable; Save_File_TU* Files; std::int32_t Count; };
static_assert(offsetof(Save_File_List_TU,Files)==8);
static_assert(offsetof(Save_File_List_TU,Count)==0x10);
struct Effect_Type_TU { std::uint8_t Pad[0x120]; game_stl::String Name; };
static_assert(offsetof(Effect_Type_TU,Name)==0x120);
struct Typed_Effect_Object_TU { std::uint8_t Pad[0x298]; Effect_Type_TU* Type; };
static_assert(offsetof(Typed_Effect_Object_TU,Type)==0x298);
struct Timed_Effect_Owner_TU { std::uint8_t Pad[0x178]; float Value; std::int32_t Key; };
static_assert(offsetof(Timed_Effect_Owner_TU,Value)==0x178);
static_assert(offsetof(Timed_Effect_Owner_TU,Key)==0x17c);
struct Effect_Target_Map_TU { std::uint8_t Pad[0x78]; std::uint8_t Map[0x28]; };
static_assert(offsetof(Effect_Target_Map_TU,Map)==0x78);
struct Effect_Target_Holder_TU { std::uint8_t Pad[0xb8]; Effect_Target_Map_TU* Holder; };
static_assert(offsetof(Effect_Target_Holder_TU,Holder)==0xb8);
}
namespace leaf {
bool Is_Multiplayer_Save_TU(void* self,const void* filename) {
    auto* list=static_cast<Save_File_List_TU*>(self); const auto* file=static_cast<const game_stl::String*>(filename);
    Debug_Printf("Checking if %s is a mp save game\012",file->c_str());
    for(std::int32_t i=0;i<list->Count;++i) {
        const char* name=list->Files[i].Name.c_str();
        game_stl::String prefix{}; game_stl::Construct_Empty(&prefix);
        const char* prefix_text=*engine::application::Startup_Field<const char* >(&engine::application::Startup().Save_Extension);
        Assign_String_TA(&prefix,prefix_text,std::strlen(prefix_text));
        game_stl::String format{}; game_stl::Construct_Empty(&format); format.Size=4;
        std::memcpy(format.Buffer,"\\%s.",5);
        const auto* extension=engine::saves::Path_Text(engine::saves::Path_Kind::Directory);
        game_stl::String* inserted=&format;
        if(extension->Size<=11) {
            format.Size=extension->Size+4;
            std::memmove(format.Buffer+extension->Size,format.Buffer,5);
            std::memmove(format.Buffer,extension->c_str(),extension->Size);
        } else inserted=static_cast<game_stl::String*>(Grow_Insert_String_ST(&format,extension->Size,0,0,extension->c_str(),extension->Size));
        game_stl::String left; std::memcpy(&left,inserted,sizeof(left));
        inserted->Size=0; inserted->Capacity=15; inserted->Buffer[0]=0;
        game_stl::String combined;
        Concatenate_Moved_Strings_SV(&combined,reinterpret_cast<std::uintptr_t>(self)&0xff,&left,&prefix);
        char path[272]; Format_Narrow_Unbounded_Flagged_IY(path,combined.c_str(),name);
        game_stl::Tidy(&combined); game_stl::Tidy(&left); game_stl::Tidy(&format); game_stl::Tidy(&prefix);
        Debug_Printf("Comparing against %s\012",path);
        if(_stricmp(file->c_str(),path)==0) return list->Files[i].Multiplayer!=0;
    }
    return false;
}
REIMPL_REPLACE(0x140055250,leaf::Is_Multiplayer_Save_TU);


bool Add_Timed_Effect_Record_TU(void* self,void* source,void* target) {
    // Signature from call site 0x140709660: RCX self, untouched RDX source and R8 target; AL result.
    if(!(*static_cast<bool(***)(void*,void*,void*)>(self))[5](self,source,target)) return false;
    auto* holder=static_cast<Effect_Target_Holder_TU*>(target)->Holder; if(!holder) return false;
    const auto& name=static_cast<Typed_Effect_Object_TU*>(source)->Type->Name;
    game_stl::String text; leaf::Copy_String_Construct(&text,&name);
    Effect_Key_TU key; void* value=Init_Object_Key_From_Name(self,&key,source,0);
    auto* owner=static_cast<Timed_Effect_Owner_TU*>(self);
    auto* records=static_cast<game_stl::Vector<Effect_Record_TU>*>(Tree_Vector_Value_TA(holder->Map,&owner->Key));
    if(static_cast<std::uint64_t>(records->End-records->First)<16) Rebuild_Key_Vector_KQ(records,16);
    Effect_Record_TU record;
    // Original constant at 0x140891814 is -1.0: expiry branch resolves to -1.
    std::memcpy(&record.Value,&owner->Value,4); record.Time=UINT32_MAX;
    Copy_Object_Key_Record_Entry(&record.Key,value);
    const char* label=text.c_str(); record.Hash=label?crc32_bytes_Entry(label,static_cast<std::uint32_t>(std::strlen(label)),0):0;
    if(records->Last==records->End) Insert_Key_Triple_TE(records,records->Last,&record);
    else { records->Last->Value=record.Value; records->Last->Time=record.Time; records->Last->Hash=record.Hash; Copy_Object_Key_Record_Entry(&records->Last->Key,&record.Key); ++records->Last; }
    Clear_Object_Key_Record(&record.Key); Clear_Object_Key_Record(&key); game_stl::Tidy(&text);
    Apply_Named_Object_Effect(self,source,target,0,1); Apply_Effect_To_Two_Objects_CG(self,source,target); return true;
}
REIMPL_REPLACE(0x140709640,leaf::Add_Timed_Effect_Record_TU);
}

#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
namespace {
// Effect emitter, object and work list layouts from 0x1406fdc40.
struct Beam_Emitter_TU { std::uint8_t Pad[0x190]; game_stl::String Effect,SourceBone,TargetBone; };
static_assert(offsetof(Beam_Emitter_TU,Effect)==0x190);
static_assert(offsetof(Beam_Emitter_TU,SourceBone)==0x1b0);
static_assert(offsetof(Beam_Emitter_TU,TargetBone)==0x1d0);
struct Beam_Object_TU { std::uint8_t Pad[0x2a0]; void* Render; };
static_assert(offsetof(Beam_Object_TU,Render)==0x2a0);
struct Beam_List_TU { std::uint8_t Pad[0x1a8]; void* Vtable; void** Beams; std::int32_t BeamCount,BeamCapacity; void* TargetsVtable; Beam_Object_TU** Targets; std::int32_t TargetCount; std::uint32_t TargetCapacity; DynamicVectorClass<std::int32_t> SourceBones,TargetBones; };
static_assert(offsetof(Beam_List_TU,Beams)==0x1b0);
static_assert(offsetof(Beam_List_TU,BeamCount)==0x1b8);
static_assert(offsetof(Beam_List_TU,BeamCapacity)==0x1bc);
static_assert(offsetof(Beam_List_TU,Targets)==0x1c8);
static_assert(offsetof(Beam_List_TU,TargetCount)==0x1d0);
static_assert(offsetof(Beam_List_TU,SourceBones)==0x1d8);
static_assert(offsetof(Beam_List_TU,TargetBones)==0x1f0);
struct Bone_Matrix_TU { float Rows[3][4]; };
static_assert(sizeof(Bone_Matrix_TU)==0x30);
}
namespace leaf {
void Create_Target_Beams_TU(void* self,void* source,void* output) {
    auto* emitter=static_cast<Beam_Emitter_TU*>(self); auto* object=static_cast<Beam_Object_TU*>(source); auto* list=static_cast<Beam_List_TU*>(output);
    if(!object || !list || !object->Render) return;
    Triple_TU start;  ::gameobject::Position_With_Type_Offset<void*, void*>(source,&start);
    auto sourceBone=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(object->Render),emitter->SourceBone.c_str());
    Bone_Matrix_TU matrix;
    if(sourceBone>=0) { alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(object->Render),sourceBone,&matrix); start={matrix.Rows[0][3],matrix.Rows[1][3],matrix.Rows[2][3]}; }
    for(std::int32_t i=0;i<list->TargetCount;++i) {
        auto* target=list->Targets[i]; if(!target || !target->Render) continue;
        Triple_TU end;  ::gameobject::Position_With_Type_Offset<void*, void*>(target,&end);
        auto targetBone=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(target->Render),emitter->TargetBone.c_str());
        if(targetBone>=0) { alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(target->Render),targetBone,&matrix); end={matrix.Rows[0][3],matrix.Rows[1][3],matrix.Rows[2][3]}; }
        Triple_TU a=start,b=end;
        void* beam=Spawn_Template_SV(&engine::graphics::Lightning_Templates(),&a.X,&b.X,&emitter->Effect,1); if(!beam) continue;
        void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(source));
        // Signature from call site 0x1406fde28: RCX scene, RDX vtable scratch; RAX receiver.
        if(scene) scene=(*static_cast<void*(***)(void*)>(scene))[15](scene);
        // Signature from call site 0x1406fde39: RCX receiver, RDX beam; R8 vtable scratch.
        if(scene) (*static_cast<void(***)(void*,void*)>(scene))[21](scene,beam);
        Add_Vector_Dword_BV(&list->SourceBones,&sourceBone); Add_Vector_Dword_BV(&list->TargetBones,&targetBone);
        // Signature from call sites 0x1406fde66/ed6/ede: RCX beam, slots 0 retain/1 release, no other defined registers.
        (*static_cast<void(***)(void*)>(beam))[0](beam);
        auto count=list->BeamCount; auto capacity=(list->BeamCapacity<<1)>>1;
        if(count>=capacity) { Resize_Texture_References_PO(&list->Vtable,capacity+(capacity/10<10?10:capacity/10),0,1); count=list->BeamCount; }
        auto** beams=list->Beams; list->BeamCount=count+1; void* old=beams[count];
        if(old!=beam) {
            // Signature from call site 0x1406fdec9: RCX old, no other defined argument registers.
            if(old) (*static_cast<void(***)(void*)>(old))[1](old);
            beams[count]=beam; (*static_cast<void(***)(void*)>(beam))[0](beam);
        }
        (*static_cast<void(***)(void*)>(beam))[1](beam);
    }
    if(list->Targets[0]) Apply_Effect_To_Two_Objects_CG(self,source,list->Targets[0]);
}
REIMPL_REPLACE(0x1406fdc40,leaf::Create_Target_Beams_TU);
}

#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
namespace {
struct Modifier_Record_TU { float Value; std::uint8_t Pad[0x2c]; };
static_assert(sizeof(Modifier_Record_TU)==0x30);
struct Modifier_Node_TU { Modifier_Node_TU *Left,*Parent,*Right; std::uint8_t Color,Nil,Pad[6]; std::int32_t Key; std::uint32_t Pad24; game_stl::Vector<Modifier_Record_TU> Records; };
static_assert(sizeof(Modifier_Node_TU)==0x40);
static_assert(offsetof(Modifier_Node_TU,Left)==0);
static_assert(offsetof(Modifier_Node_TU,Parent)==8);
static_assert(offsetof(Modifier_Node_TU,Right)==0x10);
static_assert(offsetof(Modifier_Node_TU,Nil)==0x19);
static_assert(offsetof(Modifier_Node_TU,Records)==0x28);
struct Modifier_Map_TU { Modifier_Node_TU* Head; std::uint64_t Size; float Minimum,Maximum; std::uint8_t HasMinimum,HasMaximum; };
static_assert(offsetof(Modifier_Map_TU,Head)==0);
static_assert(offsetof(Modifier_Map_TU,Size)==8);
static_assert(offsetof(Modifier_Map_TU,Minimum)==0x10);
static_assert(offsetof(Modifier_Map_TU,Maximum)==0x14);
static_assert(offsetof(Modifier_Map_TU,HasMinimum)==0x18);
static_assert(offsetof(Modifier_Map_TU,HasMaximum)==0x19);
struct Modifier_Hash_Node_TU { Modifier_Hash_Node_TU *Next,*Previous; std::uint64_t Key; Modifier_Map_TU Value; };
static_assert(offsetof(Modifier_Hash_Node_TU,Previous)==8);
static_assert(offsetof(Modifier_Hash_Node_TU,Key)==0x10);
static_assert(offsetof(Modifier_Hash_Node_TU,Value)==0x18);
struct Modifier_Bucket_TU { Modifier_Hash_Node_TU *First,*Last; };
struct Modifier_Owner_TU { std::uint8_t Pad[0x88]; std::uint64_t Load; Modifier_Hash_Node_TU* Head; std::uint64_t Size; game_stl::Vector<Modifier_Bucket_TU> Buckets; std::uint64_t Mask; };
static_assert(offsetof(Modifier_Owner_TU,Load)==0x88);
static_assert(offsetof(Modifier_Owner_TU,Head)==0x90);
static_assert(offsetof(Modifier_Owner_TU,Buckets)==0xa0);
static_assert(offsetof(Modifier_Owner_TU,Mask)==0xb8);
struct Owner_Index_TU { std::uint32_t Pad; std::int32_t Index; };
static_assert(offsetof(Owner_Index_TU,Index)==4);
}
namespace leaf {
float Calculate_Modifier_Complement_TU(void* self,void* object,std::uint64_t key) {
    void* playerMap=nullptr;
    if(object) {
        auto* index=static_cast<Owner_Index_TU*>(Get_Cached_Owner_Value_KR(object));
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index->Index);
        if(player) { playerMap=Find_Second_U64_Value_Slot_CV(player,key); if(playerMap) Remove_Expired_Key_Records_KS(playerMap); }
    }
    auto* owner=static_cast<Modifier_Owner_TU*>(self); Modifier_Map_TU* objectMap=nullptr;
    const std::uint32_t seed=(static_cast<std::uint32_t>(key)^0xdeadbeefu)&0x7fffffffu;
    const auto next=static_cast<std::int32_t>((seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14);
    const auto hash=next<0?static_cast<std::int32_t>(static_cast<std::uint32_t>(next)+0x7fffffffu):next;
    const auto& bucket=owner->Buckets.First[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&owner->Mask];
    auto* node=bucket.Last;
    if(node!=owner->Head) {
        bool missing=false;
        while(key<node->Key) { if(node==bucket.First) { missing=true; break; } node=node->Previous; }
        if(!missing && key<=node->Key) {
            if(!node) node=owner->Head;
            if(node!=owner->Head) { objectMap=&node->Value; Remove_Expired_Key_Records_KS(objectMap); if(Tree_All_Pairs_Equal_Entry(objectMap)==true) { objectMap=nullptr; Erase_Tree_Value_KT(&owner->Load,&key); } }
        }
    }
    // Expired entries must still be removed before skipping the empty sum.
    if (!playerMap && !objectMap) return 1.0f;
    engine::modifiers::Float_Reduction_Owner merged;
    if(playerMap) Merge_Key_Record_Maps_TO(&merged.Value,playerMap);
    if(objectMap) Merge_Key_Record_Maps_TO(&merged.Value,objectMap);
    float total=engine::modifiers::Sum_Maxima(&merged.Value);
    if(total>=1.0f) total=0.9999989867210388f;
    return 1.0f-total;
}
REIMPL_REPLACE(0x140559c10,leaf::Calculate_Modifier_Complement_TU);
}

#include <upnp.h>
namespace {
struct UPnP_Reader_TU { std::uint8_t Pad[0x118]; Connection_Description_TU* Connections; std::uint8_t Gap[0xc]; std::int32_t Index; std::uint8_t Gap130[9]; char Indent[1]; };
static_assert(offsetof(UPnP_Reader_TU,Connections)==0x118);
static_assert(offsetof(UPnP_Reader_TU,Index)==0x12c);
static_assert(offsetof(UPnP_Reader_TU,Indent)==0x139);
}
namespace leaf {
// Entry implemented by game/net/upnp_discovery.cpp.

}

#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/statics/tiny_templates.hpp"
namespace {
struct Tractor_Line_TU { void* Line; void* Scene; void* Model; std::uint8_t Added; std::uint8_t Pad[7]; };
static_assert(sizeof(Tractor_Line_TU)==0x20);
static_assert(offsetof(Tractor_Line_TU,Line)==0);
static_assert(offsetof(Tractor_Line_TU,Scene)==8);
static_assert(offsetof(Tractor_Line_TU,Model)==0x10);
static_assert(offsetof(Tractor_Line_TU,Added)==0x18);
struct Tractor_State_TU { std::uint8_t Pad[0x238]; Tractor_Line_TU* Line; void* Beam; };
static_assert(offsetof(Tractor_State_TU,Line)==0x238);
static_assert(offsetof(Tractor_State_TU,Beam)==0x240);
struct Tractor_Object_TU { std::uint8_t Pad[0x100]; Tractor_State_TU* State; };
static_assert(offsetof(Tractor_Object_TU,State)==0x100);
}
namespace leaf {
void Update_Tractor_Beam_TU(void* unused,void* source,void* target) {
    (void)unused; auto* state=static_cast<Tractor_Object_TU*>(source)->State; if(!state) return;
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return;
    // Signature from call site 0x140710cb4: RCX mode, untouched RDX source and R8 target; RAX scene.
    void* scene=(*static_cast<void*(***)(void*,void*,void*)>(mode))[32](mode,source,target); if(!scene) return;
    float color[4],temporary[4]; Float4_Set_One(color); Copy_Float4(temporary,engine::config::Game_Constants_Field<float,0x11a34>()); std::memcpy(color,temporary,16); tiny::Do_Nothing();
    auto* line=state->Line; const float width=*engine::config::Game_Constants_Field<float,0x11a08>(); const auto value=*engine::config::Game_Constants_Field<std::int32_t,0x11a30>();
    if(!line) {
        line=static_cast<Tractor_Line_TU*>(game_stl::Game_New(0x20));
        if(line) {
            line->Line=nullptr; line->Model=nullptr; line->Added=0; line->Scene=nullptr;
            void* storage=game_stl::Game_New(0x990); void* created=storage?Construct_Line_Sub_NB(storage,0):nullptr;
            if(line->Line!=created) {
                // Signature from call sites 0x140710d85/d96: RCX old/new line, no other defined arguments; retain/release slots 0/1.
                if(line->Line) (*static_cast<void(***)(void*)>(line->Line))[1](line->Line);
                line->Line=created; if(created) (*static_cast<void(***)(void*)>(created))[0](created);
            }
        }
        state->Line=line; Scale_And_Clamp_Color_BV(color,temporary,0.7f); // 0x140815dec.
        if(line->Line) {
            float size[2]={3.5f,3.5f}; Append_Line_Segment_SX(line->Line,-0.45f,50.0f,size,temporary);
            if(line->Line) { size[0]=3.5f; size[1]=3.5f; Append_Line_Segment_SX(line->Line,-0.7f,50.0f,size,temporary);
                if(line->Line) { size[0]=3.5f; size[1]=3.5f; Append_Line_Segment_SX(line->Line,-0.5f,50.0f,size,temporary);
                    if(line->Line) { size[0]=3.5f; size[1]=3.5f; Append_Line_Segment_SX(line->Line,-0.89f,50.0f,size,temporary);
                        if(line->Line) reimpl::original<void(*)(void*,std::int32_t)>(0x14037e910)(line->Line,value);
                    }
                }
            }
        }
        tiny::Do_Nothing(); line=state->Line;
    }
    Triple_TU start; Read_Link_Bone_Position(source,reinterpret_cast<std::uint32_t*>(&start));
    auto* position=static_cast<Triple_TU*>( ::gameobject::Position_With_Type_Offset<void*, void*>(target,temporary)); Triple_TU end=*position;
    if(line) {
        void* oldScene=line->Scene; const char* texture=engine::config::Game_Constants_Field<game_stl::String,0x11a10>()->c_str();
        // Signature from call site 0x140710f37: RCX old scene, RDX model; other argument registers volatile.
        if(oldScene && oldScene!=scene && line->Model) (*static_cast<void(***)(void*,void*)>(oldScene))[6](oldScene,line->Model);
        line->Scene=scene;
        if(Create_Line_SI(line->Line,&start.X,&end.X,texture,color,width,"w_galaxy_dot.tga",1) && (!line->Added || oldScene!=line->Scene)) {
            line->Added=1; void* storage=game_stl::Game_New(0x150); void* model=storage?ModelClass_Construct_RO(storage):nullptr;
            void* receiver=line->Model;
            if(receiver!=model) {
                // Signature from call sites 0x140710fb7/fc9: RCX old/new model; no other defined argument registers.
                if(receiver) (*static_cast<void(***)(void*)>(receiver))[1](receiver);
                line->Model=model; receiver=model;
                if(model) { (*static_cast<void(***)(void*)>(model))[0](model); receiver=line->Model; }
            }
            engine::graphics::Set_Model_Renderable(receiver,nullptr); engine::graphics::Set_Model_Renderable(line->Model,line->Line);
            // Signature from call site 0x140710fed: RCX scene, RDX model.
            (*static_cast<void(***)(void*,void*)>(line->Scene))[5](line->Scene,line->Model);
        }
    }
    if(!state->Beam) {
        game_stl::String name; game_stl::Construct_Empty(&name); std::memcpy(name.Buffer,"Tractor_Beam\000",13); name.Size=12;
        Triple_TU a=start,b=end; void* beam=Spawn_Template_SV(&engine::graphics::Lightning_Templates(),&a.X,&b.X,&name,0); game_stl::Tidy(&name);
        if(beam) {
            // Signature from call site 0x1407110d2: RCX scene; RDX/R8/R9 volatile. Slot 15 returns receiver.
            void* receiver=(*static_cast<void*(***)(void*)>(scene))[15](scene);
            // Signature from call site 0x1407110e3: RCX receiver, RDX beam; R8 vtable scratch.
            if(receiver) (*static_cast<void(***)(void*,void*)>(receiver))[21](receiver,beam);
            state->Beam=beam;
        }
    } else { Triple_TU a=start,b=end; Set_Corners_And_Notify_Children(state->Beam,&a.X,&b.X); }
    tiny::Do_Nothing();
}
REIMPL_REPLACE(0x140710c70,leaf::Update_Tractor_Beam_TU);
}

#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
namespace {
struct Movement_Type_TU {
    std::uint8_t Pad[0xe9]; std::uint8_t Special; std::uint8_t Gap[0x52c-0xea]; float RadiusA,RadiusB; std::uint32_t Gap534; float RadiusC;
    std::uint8_t Gap53c[0x16dc-0x53c]; std::int32_t Class; std::uint8_t Gap16e0[0x211c-0x16e0]; float TargetRadius;
};
static_assert(offsetof(Movement_Type_TU,Special)==0xe9);
static_assert(offsetof(Movement_Type_TU,RadiusA)==0x52c);
static_assert(offsetof(Movement_Type_TU,RadiusB)==0x530);
static_assert(offsetof(Movement_Type_TU,RadiusC)==0x538);
static_assert(offsetof(Movement_Type_TU,Class)==0x16dc);
static_assert(offsetof(Movement_Type_TU,TargetRadius)==0x211c);
struct Movement_Object_TU { std::uint8_t Pad[0x58]; std::int32_t Player; std::uint8_t Gap[0x110-0x5c]; void* Parent; std::uint8_t Gap118[0x298-0x118]; Movement_Type_TU* Type; std::uint8_t Gap2a0[0x333-0x2a0]; std::int8_t Flag333; std::uint8_t Gap334[3]; std::int8_t Flag337; std::uint8_t Gap338[3]; std::int8_t Flag33b; std::uint8_t Gap33c[12]; std::int8_t Flag348; std::uint8_t Gap349[0x27]; std::int8_t Flag370; };
static_assert(offsetof(Movement_Object_TU,Player)==0x58);
static_assert(offsetof(Movement_Object_TU,Parent)==0x110);
static_assert(offsetof(Movement_Object_TU,Type)==0x298);
static_assert(offsetof(Movement_Object_TU,Flag333)==0x333);
static_assert(offsetof(Movement_Object_TU,Flag337)==0x337);
static_assert(offsetof(Movement_Object_TU,Flag33b)==0x33b);
static_assert(offsetof(Movement_Object_TU,Flag348)==0x348);
static_assert(offsetof(Movement_Object_TU,Flag370)==0x370);
struct Movement_Point_TU { std::uint8_t Pad[0x24]; std::int32_t Kind; Movement_Object_TU* Target; std::uint8_t Gap[0x18]; std::uint32_t Flags; std::uint8_t Gap4c[0x12]; std::uint8_t State; std::uint8_t Gap5f[9]; };
static_assert(sizeof(Movement_Point_TU)==0x68);
static_assert(offsetof(Movement_Point_TU,Kind)==0x24);
static_assert(offsetof(Movement_Point_TU,Target)==0x28);
static_assert(offsetof(Movement_Point_TU,Flags)==0x48);
static_assert(offsetof(Movement_Point_TU,State)==0x5e);
struct Movement_Path_Record_TU { std::uint8_t Bytes[0x34]; };
struct Movement_Path_TU { std::uint8_t Pad[0x18]; game_stl::Vector<Movement_Path_Record_TU> Points; };
static_assert(offsetof(Movement_Path_TU,Points)==0x18);
struct Movement_Owner_TU { std::uint8_t Pad[0x10]; game_stl::Vector<Movement_Object_TU*> Objects; std::uint8_t Gap[0xf8-0x28]; game_stl::Vector<Movement_Point_TU> Points; std::uint8_t Gap110[0xc0]; std::int32_t Mode; std::uint8_t Gap1d4[0x5c]; Movement_Path_TU* Path; };
static_assert(offsetof(Movement_Owner_TU,Objects)==0x10);
static_assert(offsetof(Movement_Owner_TU,Points)==0xf8);
static_assert(offsetof(Movement_Owner_TU,Mode)==0x1d0);
static_assert(offsetof(Movement_Owner_TU,Path)==0x230);
}
namespace leaf {
bool Is_Movement_Within_Range_TU(void* self) {
    auto* owner=static_cast<Movement_Owner_TU*>(self); const auto objectCount=owner->Objects.Last-owner->Objects.First;
    if(static_cast<std::int32_t>(objectCount)==0) return false;
    auto* object=objectCount?owner->Objects.First[0]:nullptr; const auto pointCount=owner->Points.Last-owner->Points.First; const auto count=static_cast<std::int32_t>(pointCount);
    if(count==0) return false;
    auto* last=pointCount?owner->Points.First+pointCount-1:static_cast<Movement_Point_TU*>(foundation::Last_Formation_Order_Fallback());
    if(Has_Mask_Bits_SD(last,2)) return true;
    if(Has_Mask_Bits_SD(last,0x10)) return false;
    if(last->Target && Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),object->Player,last->Target,1)) return false;
    auto* first=(owner->Points.Last-owner->Points.First)?owner->Points.First:static_cast<Movement_Point_TU*>(foundation::Movement_Order_Fallback());
    if(count==1) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 0x140416736: RCX mode; RDX recomputed qword count and R8 first point; EAX mode id.
        const auto kind=(*static_cast<std::int32_t(***)(void*,std::uint64_t,void*)>(mode))[28](mode,static_cast<std::uint64_t>(owner->Points.Last-owner->Points.First),owner->Points.First);
        if(kind==2 && object->Type->Class!=0 && !object->Type->Special) return false;
        return first->Kind==3;
    }
    Triple_TU origin; object=static_cast<Movement_Object_TU*>(Nearest_Eligible_To_Centroid_PZ(&owner->Objects,&origin.X));
    auto* type=object->Flag337==-1?static_cast<Movement_Type_TU*>(GameObject_Get_Effective_Type_OV(object)):object->Type;
    auto point=[&](std::uint32_t i) { return static_cast<Movement_Point_TU*>(foundation::Movement_Order_At(&owner->Objects,i)); };
    Triple_TU destination,scratch; float radius;
    if((!last->Target || !(first->Flags&1)) && (owner->Mode==3 || !point(count-2)->State)) {
        radius=(first->Flags&2)?type->RadiusA:type->RadiusB;
        auto* p=Clamp_Position_To_Mode_PT(point(count-2),&scratch.X,object); destination={p[0],p[1],p[2]};
    } else {
        auto* path=owner->Path;
        if(!path) destination=origin;
        else if(!Get_Path_Position_And_Direction_CD(path,&destination.X,&scratch.X)) {
            auto* p=static_cast<Triple_TU*>(Get_Entry_Clamped(&path->Points,static_cast<std::uint32_t>(path->Points.Last-path->Points.First-1))); destination=*p;
        }
        radius=type->RadiusC;
    }
    if(last->Target) {
        auto* previous=point(count-2); bool increase=false;
        if(Has_Mask_Bits_SD(previous,2) && previous->Target && previous->Target->Flag370!=-1 && previous->Target->Flag333!=-1) {
            auto* targetObject=previous->Target;
            const bool active=GameObjectClass_Has_Active_Orders_OI(targetObject) && !Path_Has_Flag16_TA(targetObject);
            if(GameObjectClass_Cascade_Query_OJ(targetObject,last->Target)) increase=true;
            else if(active) return false;
        }
        if(!increase) {
            std::uint32_t i=0; auto n=owner->Objects.Last-owner->Objects.First;
            if(static_cast<std::int32_t>(n)!=0) do {
                if(i<static_cast<std::uint64_t>(n) && owner->Objects.First[i] && GameObjectClass_Cascade_Query_OJ(owner->Objects.First[i],last->Target)) { increase=true; break; }
                ++i; n=owner->Objects.Last-owner->Objects.First;
            } while(i<static_cast<std::uint32_t>(n));
        }
        if(increase) radius+=type->TargetRadius;
    }
    const float dy=origin.Y-destination.Y, dx=origin.X-destination.X;
    if(foundation::Square_Root(dy*dy+dx*dx)>=radius) return false;
    if(last->Target) {
        auto* p=Clamp_Position_To_Mode_PT(last,&origin.X,object); const float y=p[1]-destination.Y, x=p[0]-destination.X; origin={x,y,0};
        if(!(radius>=normalize_constraint_vector(&origin.X))) {
            scratch={destination.X+origin.X*radius,destination.Y+origin.Y*radius,destination.Z+origin.Z*radius};
            Movement_Object_TU* queryObject=object;
            if(object->Flag33b==-1) {
                queryObject=nullptr;
                if(object->Flag348!=-1 && Get_First_Node_Link(object->Parent) && static_cast<Movement_Object_TU*>(Get_First_Node_Link(object->Parent))->Flag33b!=-1) queryObject=static_cast<Movement_Object_TU*>(Get_First_Node_Link(object->Parent));
            }
            origin={0,0,0}; return Query_Targeting_Segment_OE(&scratch,queryObject,last->Target,0,&origin);
        }
    }
    return true;
}
REIMPL_REPLACE(0x1404165f0,leaf::Is_Movement_Within_Range_TU);
}

#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
namespace {
struct Selection_Mode_TU { std::uint8_t Pad[0x18]; leaf_c::Entry72Owner* Objects; };
static_assert(offsetof(Selection_Mode_TU,Objects)==0x18);
struct Selection_Member_TU { std::uint8_t Pad[0x18]; std::uint8_t Link[8]; };
static_assert(offsetof(Selection_Member_TU,Link)==0x18);
struct Selection_Node_TU { std::uint64_t Pad; Selection_Node_TU* Next; std::uint64_t Gap; Selection_Member_TU* Link; };
static_assert(offsetof(Selection_Node_TU,Next)==8);
static_assert(offsetof(Selection_Node_TU,Link)==0x18);
struct Selection_List_TU { std::uint64_t Pad; Selection_Node_TU Head; };
static_assert(offsetof(Selection_List_TU,Head)==8);
void Free_Dynamic_Objects_TU(DynamicVectorClass<void*>& objects) {
    reimpl::use_original_vtable(&objects,0x140800488);
    if(objects.Vector) {
        if(objects.IsAllocated) (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,objects.Vector);
        else game_stl::Game_Delete(objects.Vector,0); // sized delete ignores the leftover size.
    }
}
}
namespace leaf {
void Select_Other_Objects_TU(void* unused,void* source) {
    (void)unused; void* selected=reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(source),0));
    // Signature from call site 0x14030d04d: RCX source, R8 vtable scratch; other registers volatile; EAX selection kind.
    const auto kind=(*static_cast<std::int32_t(***)(void*)>(source))[60](source);
    DynamicVectorClass<void*> objects{}; reimpl::use_original_vtable(&objects,0x140800488);
    const auto player=leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* mode=*engine::modes::Manager_Field<Selection_Mode_TU*,0x38>(); auto* list=reinterpret_cast<Selection_List_TU*>(leaf_c::Entry72_At(mode->Objects,player));
    auto append=[&](void* object) {
        if(objects.ActiveCount>=objects.VectorMax) {
            const auto oldCapacity=objects.VectorMax; const auto capacity=oldCapacity+(oldCapacity/10<10?10:oldCapacity/10);
            if(capacity==0) { if(objects.Vector) { game_stl::Game_Delete(objects.Vector,0); objects.Vector=nullptr; objects.VectorMax=0; objects.ActiveCount=0; } }
            else {
                auto** storage=static_cast<void**>(reimpl::call<void*>(0x140769c9c,static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8));
                if(objects.Vector) {
                    const auto copied=capacity<oldCapacity?capacity:oldCapacity;
                    for(std::int32_t i=0;i<copied;++i) storage[i]=objects.Vector[i];
                    game_stl::Game_Delete(objects.Vector,0); if(objects.ActiveCount>capacity) objects.ActiveCount=capacity;
                } else objects.ActiveCount=0;
                objects.Vector=storage; objects.VectorMax=capacity;
            }
        }
        objects.Vector[objects.ActiveCount]=object; ++objects.ActiveCount;
    };
    if(kind==1) {
        if(static_cast<Movement_Object_TU*>(selected)->Flag348!=-1) {
            // Signature from call site 0x14030d0aa: RCX selected, EDX=0x16, R8 vtable scratch; RAX interface.
            void* team=(*static_cast<void*(***)(void*,std::uint32_t)>(selected))[2](selected,0x16);
            for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
                auto* member=static_cast<Selection_Member_TU*>(collision::Interface_Member_At(team,i));
                if(member && Detach_Intrusive_Membership_BP(list,member->Link)) {
                    // Signature from call site 0x14030d0e9: RCX member, RDX vtable scratch; no other defined registers.
                    (*reinterpret_cast<void(***)(void*)>(member))[1](member);
                }
            }
        }
        for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
            void* object=node->Link?reinterpret_cast<Selection_Member_TU*>(reinterpret_cast<std::uint8_t*>(node->Link)-offsetof(Selection_Member_TU,Link)):nullptr;
            if(object!=selected) append(object);
        }
    } else {
        void* type=selected?GameObject_Get_Effective_Type_OV(selected):nullptr;
        for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
            void* object=node->Link?reinterpret_cast<Selection_Member_TU*>(reinterpret_cast<std::uint8_t*>(node->Link)-offsetof(Selection_Member_TU,Link)):nullptr;
            void* objectType=object?GameObject_Get_Effective_Type_OV(object):nullptr; if(objectType!=type) append(object);
        }
    }
    void* storage=game_stl::Game_New(0x248); void* event=storage?Construct_Select_Event_TA(storage):nullptr;
    Collect_Unique_Object_Ids(event,&objects); Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    auto callback=*engine::simulation::Auto_Resolve_Field<void(*)(void*,std::uint32_t),0x20>();
    // Signature from call site 0x14030d589: RCX vector, EDX=0; other registers volatile; return ignored.
    if(callback) callback(&objects,0);
    Free_Dynamic_Objects_TU(objects);
}
REIMPL_REPLACE(0x14030d010,leaf::Select_Other_Objects_TU);
}

#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
namespace {
struct Requirement_Record_TU { std::int32_t Id; float Price; std::uint8_t Pad[0x18]; std::int32_t Required,Slot,Limit; std::uint32_t Gap; DynamicVectorClass<void*> Types; std::uint8_t Tail[0x20]; };
static_assert(sizeof(Requirement_Record_TU)==0x68);
static_assert(offsetof(Requirement_Record_TU,Id)==0);
static_assert(offsetof(Requirement_Record_TU,Price)==4);
static_assert(offsetof(Requirement_Record_TU,Required)==0x20);
static_assert(offsetof(Requirement_Record_TU,Slot)==0x24);
static_assert(offsetof(Requirement_Record_TU,Limit)==0x28);
static_assert(offsetof(Requirement_Record_TU,Types)==0x30);
struct Requirement_UI_TU { std::uint8_t Pad[0x2b30]; Requirement_Record_TU* Records; std::int32_t Count; std::uint32_t Gap; std::uint32_t ObjectId; std::uint8_t LocalPlayer; std::uint8_t Gap45[0x13]; std::uint8_t Enabled; };
static_assert(offsetof(Requirement_UI_TU,Records)==0x2b30);
static_assert(offsetof(Requirement_UI_TU,Count)==0x2b38);
static_assert(offsetof(Requirement_UI_TU,ObjectId)==0x2b40);
static_assert(offsetof(Requirement_UI_TU,LocalPlayer)==0x2b44);
static_assert(offsetof(Requirement_UI_TU,Enabled)==0x2b58);
struct Player_Credits_TU { std::uint8_t Pad[0x70]; float Credits; };
static_assert(offsetof(Player_Credits_TU,Credits)==0x70);
void Set_Requirement_Color_TU(void* gadget,bool enabled) {
    // Signature from call sites 0x1403e6779/6786,68a8/68c2,6a27/6a41,6bac/6bb9:
    // RCX gadget, EDX or DL red=255, R8D green, R9B/R9D blue, stack bytes alpha=255 and update=1.
    (*static_cast<void(***)(void*,std::uint8_t,std::uint32_t,std::uint8_t,std::uint8_t,std::uint8_t)>(gadget))[37](gadget,255,enabled?255u:0u,enabled?std::uint8_t{255}:std::uint8_t{0},255,1);
}
void Set_Requirement_Tint_TU(void* gadget,const float* color) {
    // Signature from call sites 0x1403e68b5/68cf,6a34/6a4e,6cd6/6d06: RCX gadget, RDX color; no other defined args.
    (*static_cast<void(***)(void*,const float*)>(gadget))[2](gadget,color);
}

}
namespace leaf {
void Update_Requirement_Gadgets_TU(void* self) {
    auto* owner=static_cast<Requirement_UI_TU*>(self); if(!owner->Enabled) return;
    void* player=Current_Pointer(::players::Primary_Field<void>());
    if(!owner->LocalPlayer) {
        void* object=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Selection_Mode_TU*,0x38>())->Objects,owner->ObjectId); if(!object) return;
        player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Movement_Object_TU*>(object)->Player);
    }
    if(!player)return;
    for(std::int32_t i=0;i<owner->Count;++i) {
        auto* record=owner->Records+i; if(record->Id==-1) continue;
        auto gadget=[](std::int32_t index) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index)); };
        void* button=gadget(0x389+i); void* price=gadget(0x38c+i);
        const bool affordable=static_cast<Player_Credits_TU*>(player)->Credits>=record->Price;
        Set_Requirement_Color_TU(price,affordable); bool allowed=affordable;
        float bright[4],dim[4]; engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(bright,255,255,255,255);
        engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(dim,128,128,128,255);
        std::uint32_t used=0; wchar_t buffer[36];
        auto show=[&](void* label,void* icon,bool success,std::int32_t present,std::int32_t required) {
            Format_Wide_Counted_IY(buffer,32,L"%d/%d",present<required?present:required,required);
            game_stl::WString text{}; text.Capacity=7; Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
            // Signature from call sites 0x1403e687b/69fa: RCX label, RDX text, R8B=1, R9D=0.
            (*static_cast<void(***)(void*,const void*,std::uint8_t,std::uint32_t)>(label))[41](label,&text,1,0);
            Set_Requirement_Color_TU(label,success); Set_Requirement_Tint_TU(icon,success?bright:dim); if(!success) allowed=false;
            // Signature from call sites 0x1403e68dd/6a5d/6bc8: RCX label, EDX=0; return ignored.
            (*static_cast<void(***)(void*,std::uint32_t)>(label))[15](label,0); game_stl::Tidy(&text);
        };
        if(record->Slot!=-1) {
            void* icon=gadget(0x3a1+i*8); void* label=gadget(0x3a2+i*8); const auto required=record->Limit; std::int32_t present=0;
            const bool success=reimpl::original<bool(*)(void*,void*,std::int32_t*)>(0x1405237b0)(record,player,&present); show(label,icon,success,present,required); used=1;
        }
        if(Select_Type_With_Objects_CD(record)) {
            const auto base=(i*2+used)*4; void* icon=gadget(base+0x3a1); void* label=gadget(base+0x3a2); const auto required=record->Required; std::int32_t present=0;
            const bool success=Check_Required_Object_Count_OO(record,player,&present); show(label,icon,success,present,required); ++used;
        }
        if(used<2) {
            const auto& types=record->Types;
            if(types.ActiveCount>0) {
                void* label=gadget((std::min)(types.ActiveCount,used?3:7)+0x3a1+(i*2+used)*4); foundation::OwnedTrivialVector<void*> objects;
                const bool success=Collect_Group_Player_Objects_CM(record,player,objects.Storage());
                Format_Wide_Counted_IY(buffer,32,L"%d/1",objects.ActiveCount<1?objects.ActiveCount:1);
                game_stl::WString text{}; text.Capacity=7; Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
                // Signature from call site 0x1403e6b7f: RCX label, RDX text, R8B=1, R9D=0.
                (*static_cast<void(***)(void*,const void*,std::uint8_t,std::uint32_t)>(label))[41](label,&text,1,0);
                Set_Requirement_Color_TU(label,success); if(!success) allowed=false;
                (*static_cast<void(***)(void*,std::uint32_t)>(label))[15](label,0); game_stl::Tidy(&text);
            }
        }
        float tint[4];
        // Slot 16 disables the button. Re-evaluate when credits or requirements change.
        (*static_cast<void(***)(void*,std::uint8_t)>(button))[16](button,!allowed || owner->LocalPlayer!=0);
        if(allowed) {
            engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(tint,255,255,255,255);
        } else engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(tint,128,128,128,255);
        Set_Requirement_Tint_TU(button,tint); tiny::Do_Nothing(); tiny::Do_Nothing(); tiny::Do_Nothing();
    }
}
REIMPL_REPLACE(0x1403e6630,leaf::Update_Requirement_Gadgets_TU);
}

#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <bit>
namespace {
struct Curve_Key_TU { float X,Y,Z; std::uint8_t Rest[0x28]; };
static_assert(sizeof(Curve_Key_TU)==0x34);
static_assert(offsetof(Curve_Key_TU,X)==0);
static_assert(offsetof(Curve_Key_TU,Y)==4);
struct Curve_Path_TU { std::uint8_t Pad[0x18]; game_stl::Vector<Curve_Key_TU> Keys; std::uint8_t Gap[0x30]; std::uint32_t Cursor; std::uint8_t Gap64[8]; std::uint8_t Dirty,Continue; };
static_assert(offsetof(Curve_Path_TU,Keys)==0x18);
static_assert(offsetof(Curve_Path_TU,Cursor)==0x60);
static_assert(offsetof(Curve_Path_TU,Dirty)==0x6c);
static_assert(offsetof(Curve_Path_TU,Continue)==0x6d);
struct Curve_Type_TU { std::uint8_t Pad[0x3ac]; float Minimum; std::uint8_t Gap[0x1688-0x3b0]; std::int32_t PathFlags; };
static_assert(offsetof(Curve_Type_TU,Minimum)==0x3ac);
static_assert(offsetof(Curve_Type_TU,PathFlags)==0x1688);
struct Curve_Object_TU { std::uint8_t Pad[0x8c]; float Heading; std::uint8_t Gap[0x18]; void* Locomotor; std::uint8_t Gapb0[0x1e8]; Curve_Type_TU* Type; };
static_assert(offsetof(Curve_Object_TU,Heading)==0x8c);
static_assert(offsetof(Curve_Object_TU,Locomotor)==0xa8);
static_assert(offsetof(Curve_Object_TU,Type)==0x298);
float Curve_Min_TU(float a,float b) { return a<b?a:b; }
float Curve_Max_TU(float a,float b) { return a>b?a:b; }
float Curve_Sine_TU(float angle) { return (std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000?foundation::Sine(angle):angle; }
float Curve_Cosine_TU(float angle) { return (std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000?foundation::Cosine(angle):1.0f; }
float Curve_Absolute_TU(float angle) { return static_cast<float>(foundation::Absolute(static_cast<double>(angle))); }
float Curve_Length_TU(float x,float y) { return foundation::Square_Root(x*x+y*y); }
void Curve_Normalize_TU(float& x,float& y) {
    const float square=x*x+y*y;
    if(square>0.0f) {
        const auto bits=static_cast<std::uint32_t>(0x5f375a86-(std::bit_cast<std::int32_t>(square)>>1)); float inverse=std::bit_cast<float>(bits); const float half=square*0.5f;
        inverse=inverse*(1.5f-(half*inverse)*inverse); inverse=inverse*(1.5f-(half*inverse)*inverse); x*=inverse; y*=inverse;
    }
}
float Curve_Angle_TU(float x) { const float dot=x< -1.0f?-1.0f:Curve_Min_TU(1.0f,x); return reimpl::call<float>(0x1407823c8,dot); }
}
namespace leaf {
void Limit_Path_Turn_Speeds_TU(void* input,void* objectInput,void* output) {
    auto* object=static_cast<Curve_Object_TU*>(objectInput); if(!object || !object->Type) return;
    auto* type=object->Type; auto* keys=static_cast<game_stl::Vector<Curve_Key_TU>*>(input); auto* result=static_cast<Curve_Path_TU*>(output);
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); std::int32_t kind;
    if(mode) {
        // Signature from call site 0x140507114: RCX mode; untouched RDX object and R8 output; EAX mode id.
        kind=(*static_cast<std::int32_t(***)(void*,void*,void*)>(mode))[28](mode,objectInput,output);
    } else kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind!=1) return;
    auto* continuation=static_cast<Curve_Path_TU*>(collision::Collision_Last_Ticket(object->Locomotor));
    std::uint32_t continuationIndex=0,continuationLimit=0; bool extended=false;
    // Scratch is reused as a 52-byte key and as a 0x48-byte path; the original frame reserves both.
    alignas(8) std::uint8_t scratch[0x48];
    if(continuation && continuation->Continue && static_cast<std::uint32_t>(continuation->Keys.Last-continuation->Keys.First)>1) {
        continuationIndex=continuation->Cursor; continuationLimit=static_cast<std::uint32_t>(continuation->Keys.Last-continuation->Keys.First)-2; extended=true;
        auto* p=static_cast<Curve_Key_TU*>(Get_Entry_Clamped(&continuation->Keys,continuationIndex+1)); Triple_TU position{p->X,p->Y,p->Z},zero{0,0,0};
        auto append=[&](void* vector) {
            zero={0,0,0}; auto* key=leaf_h::Construct_Record52(reinterpret_cast<leaf_h::Record52*>(scratch),reinterpret_cast<const std::uint32_t*>(&position),reinterpret_cast<const std::uint32_t*>(&zero));
            auto* v=static_cast<game_stl::Vector<Curve_Key_TU>*>(vector);
            if(v->Last==v->End) Insert_Record52_SZ(v,v->Last,key);
            else { leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(v->Last),reinterpret_cast<const leaf_h::ToolTipInfo*>(key)); ++v->Last; }
        };
        append(&result->Keys); append(keys);
    }
    if(static_cast<std::uint32_t>(keys->Last-keys->First)<2) return;
    const float maximum=collision::Collision_Type_Speed(type,object);
    const float minimum=Object_Type_Mode_Scale_OQ(type,object);
    const float angular=Scaled_Field_38C_By_Mode(type)*((3.1415927410125732f*2.0f)/360.0f); // checked 0x1408007dc/7d4/7f4.
    const auto count=static_cast<std::uint64_t>(keys->Last-keys->First); const float identity=angular/angular; const float degrees=(3.1415927410125732f*2.0f)/360.0f;
    std::uint32_t previous=0,next=1;
    while(next<static_cast<std::uint32_t>(count)) {
        auto* start=static_cast<Curve_Key_TU*>(Get_Entry_Clamped(keys,previous)); const float originalX=start->X,originalY=start->Y;
        float xDirection,yDirection;
        if(previous==0) { const float heading=degrees*object->Heading; yDirection=Curve_Sine_TU(heading); xDirection=Curve_Cosine_TU(heading); }
        else { auto* before=static_cast<Curve_Key_TU*>(Get_Entry_Clamped(keys,previous-1)); yDirection=originalY-before->Y; xDirection=originalX-before->X; Curve_Normalize_TU(xDirection,yDirection); }
        bool useContinuation=(next+1==static_cast<std::uint32_t>(count) && extended); std::uint32_t candidateIndex=next+1,finalIndex=next;
        auto* endpoint=static_cast<Curve_Key_TU*>(Get_Entry_Clamped(keys,next));
        float endX=endpoint->X,endY=endpoint->Y; float dx=endX-originalX,dy=endY-originalY;
        float savedX=originalX,savedY=originalY,length=Curve_Length_TU(dx,dy); Curve_Normalize_TU(dx,dy);
        float angle=Curve_Angle_TU(xDirection*dx+yDirection*dy); const float cross=xDirection*dy-yDirection*dx;
        if(type->Minimum>0.0f) {
            float required=((maximum*2.0f)*Curve_Sine_TU(Curve_Absolute_TU(angle)))/angular;
            if(required>length) {
                while(required>length) {
                    if(candidateIndex>=static_cast<std::uint32_t>(count) && (!useContinuation || continuationIndex>continuationLimit)) break;
                    auto* candidate=static_cast<Curve_Key_TU*>(Get_Entry_Clamped(useContinuation?static_cast<void*>(&continuation->Keys):static_cast<void*>(keys),useContinuation?continuationIndex+1:candidateIndex));
                    const float candidateX=candidate->X,candidateY=candidate->Y;
                    float candidateDx=candidateX-originalX,candidateDy=candidateY-originalY; const float candidateLength=Curve_Length_TU(candidateDx,candidateDy); Curve_Normalize_TU(candidateDx,candidateDy);
                    if(cross*(xDirection*candidateDy-yDirection*candidateDx)<0.0f) break;
                    const float candidateAngle=Curve_Angle_TU(xDirection*candidateDx+yDirection*candidateDy);
                    if(static_cast<double>(Curve_Absolute_TU(candidateAngle))>3.141592653589793) break;
                    if(useContinuation) ++continuationIndex;
                    else { ++finalIndex; ++candidateIndex; if(candidateIndex==static_cast<std::uint32_t>(count) && extended) useContinuation=true; }
                    savedX=endX; savedY=endY; endX=candidateX; endY=candidateY; length=candidateLength; dx=candidateDx; dy=candidateDy; angle=candidateAngle;
                    required=((maximum*2.0f)*Curve_Sine_TU(Curve_Absolute_TU(candidateAngle)))/angular;
                }
            }
            if(length>required) {
                const float available=Curve_Length_TU(endX-savedX,endY-savedY)-(length-required);
                const float distance=Curve_Max_TU(0.0f,available); endX=savedX+dx*distance; endY=savedY+dy*distance;
                float newDx=endX-originalX,newDy=endY-originalY; length=Curve_Length_TU(newDx,newDy); Curve_Normalize_TU(newDx,newDy);
                angle=Curve_Angle_TU(xDirection*newDx+yDirection*newDy); Curve_Sine_TU(Curve_Absolute_TU(angle)); // original keeps this call even though its result is unused.
            }
        }
        if(cross>0.0f) angle=-angle;
        const float span=Curve_Max_TU(20.0f,Curve_Min_TU(100.0f,length*0.5f));
        const float curvature=(angular/(1.0f-Curve_Cosine_TU(-angle)))*span;
        float radius=maximum;
        if(angle!=0.0f) radius=(length*angular)/(Curve_Sine_TU(Curve_Absolute_TU(angle))*2.0f);
        if(!(Curve_Min_TU(curvature,maximum)>radius)) radius=Curve_Min_TU(curvature,maximum);
        while(radius>0.0f) {
            leaf_h::Init_Default_Record(reinterpret_cast<leaf_h::DefaultRecord*>(scratch));
            float a[2]={originalX,originalY},b[2]={endX,endY}; Generate_Curved_Path_TG(object,scratch,radius,angular,angle,a,b);
            auto* curve=reinterpret_cast<game_stl::Vector<Curve_Key_TU>*>(scratch); const auto flags=object->Type->PathFlags; bool clear=true;
            if(static_cast<std::int32_t>(curve->Last-curve->First)!=1) {
                std::uint32_t i=0;
                do {
                    auto* first=static_cast<Curve_Key_TU*>(Get_Entry_Clamped(curve,i)); ++i; auto* second=static_cast<Curve_Key_TU*>(Get_Entry_Clamped(curve,i)); float distance=0;
                    auto* finder=engine::modes::Land_Pathfinder();
                    if(!reimpl::original<bool(*)(void*,const float*,const float*,std::int32_t,float*)>(0x1405a4c10)(finder,&first->X,&second->X,flags,&distance)) { clear=false; break; }
                } while(i<static_cast<std::uint32_t>(static_cast<std::int32_t>(curve->Last-curve->First)-1));
            }
            bool stop=false;
            if(clear && ((static_cast<double>(radius)<static_cast<double>(maximum)*0.2 && previous!=0) || Path_Avoids_Land_Entries_MY(scratch,object))) stop=true;
            if(!stop) {
                radius=static_cast<float>(static_cast<double>(radius)/1.5);
                if(minimum>radius || maximum*0.1f>radius) { radius=clear?minimum:0.0f; stop=true; }
            }
            reinterpret_cast<LocomotorSubObject*>(scratch)->LocomotorSubObject::~LocomotorSubObject();
            if(stop) break;
        }
        float ratio=radius/maximum; auto limit=finalIndex;
        if(type->Minimum>ratio) { ratio=0; limit=next; }
        float pair[2]={identity,ratio}; double packed; std::memcpy(&packed,pair,8);
        for(std::uint32_t i=previous;i<limit;++i) Store_Double_At_Checked(result,i,&packed);
        previous=limit; next=limit+1;
    }
    const auto finalCount=keys->Last-keys->First;
    if(extended) {
        reimpl::original<void(*)(void*,std::uint32_t)>(0x140550670)(&result->Keys,static_cast<std::uint32_t>(finalCount-1));
        reimpl::original<void(*)(void*,std::uint32_t)>(0x140550670)(keys,static_cast<std::uint32_t>(finalCount-1));
        auto* pair=static_cast<float*>(Gated_Pointer_Element_QF(continuation,continuationIndex)); auto* other=static_cast<float*>(Gated_Pointer_Element_QF(result,static_cast<std::uint32_t>(finalCount-2))); pair[1]=other[1];
        double packed; std::memcpy(&packed,pair,8); Store_Double_At_Checked(continuation,continuationIndex,&packed); continuation->Dirty=0;
    } else { const double packed=std::bit_cast<double>(UINT64_C(0x3f8000003f800000)); Store_Double_At_Checked(result,static_cast<std::uint32_t>(finalCount-1),&packed); }
    // Signature from call site 0x140507f81: RCX object, EDX=1; other registers volatile; RAX interface.
    void* interfaceObject=(*reinterpret_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,1); if(!interfaceObject) return;
    // Signature from call site 0x140507f93: RCX interface, RDX vtable scratch; XMM0 acceleration.
    const float acceleration=(*static_cast<float(***)(void*)>(interfaceObject))[92](interfaceObject);
    // COMISS zero,acceleration JAE: NaN follows the acceleration path.
    if(0.0f>=acceleration) return;
    const float speed=collision::Collision_Type_Speed(object->Type,object); if(speed==0.0f) return;
    const auto segments=static_cast<std::uint32_t>(result->Keys.Last-result->Keys.First); if(segments<=2) return;
    float previousSpeed=0;
    for(std::uint32_t i=segments-2;;--i) {
        float delta[3]={0,0,0}; if(!Get_Path_Segment_Delta(result,i,delta)) break;
        const float distance=Curve_Length_TU(delta[0],delta[1]); const float reachable=foundation::Square_Root(((acceleration*2.0f)*distance)+previousSpeed*previousSpeed);
        auto* pair=static_cast<float*>(Gated_Pointer_Element_QF(result,i)); const float ratio=reachable/speed; if(pair[1]>ratio) pair[1]=ratio;
        previousSpeed=speed*pair[1]; if(i==0) break;
    }
}
REIMPL_REPLACE(0x1405070b0,leaf::Limit_Path_Turn_Speeds_TU);
}
