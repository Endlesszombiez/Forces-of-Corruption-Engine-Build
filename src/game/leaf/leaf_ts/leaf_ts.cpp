#include "game/modes/land_pathfinder.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/collision/object_extents.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/render/model_link.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/statics/static_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/campaign_vectors.hpp"
#include "game/ui/component_categories.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/editbox.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_context.hpp"
#include "game/audio/sfx_runtime.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/audio/event_controls.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/sample_pool.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/render/mesh_render.hpp"
#include "game/render/render_features.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
#include "game/net/connection.hpp"
#include "game/net/connection_events.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>

namespace {
template<class Fn> Fn Slot(void* object,std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
// Original names unknown; layouts follow the field reads in these routines.
struct Buffer { void* Object; std::uint8_t Pad08[8]; std::int32_t Count; };
static_assert(offsetof(Buffer,Object)==0); static_assert(offsetof(Buffer,Count)==0x10);
struct IndexEntry { std::uint64_t Key; std::uint8_t Pad08[0x28]; void* BufferObject; };
static_assert(offsetof(IndexEntry,Key)==0); static_assert(offsetof(IndexEntry,BufferObject)==0x30);
struct Editbox {
    std::uint8_t Pad00[0x98]; game_stl::WString Caption;
    std::uint8_t PadB8[0xc]; float ColorA[4]; float ColorB[4];
    std::uint8_t PadE4[0xc]; game_stl::WString Text;
    std::uint8_t Pad110[4]; std::uint32_t Cursor; std::uint8_t Editing;
    std::uint8_t Pad119[3]; std::uint32_t Selection; std::int32_t Index;
    std::uint8_t Pad124[0x1c]; game_stl::WString Composition;
    std::uint8_t Rectangles[0x18]; std::uint8_t DrawText[0xc8]; std::uint8_t Primitive[0x50];
};
static_assert(offsetof(Editbox,Caption)==0x98); static_assert(offsetof(Editbox,ColorA)==0xc4);
static_assert(offsetof(Editbox,ColorB)==0xd4); static_assert(offsetof(Editbox,Text)==0xf0);
static_assert(offsetof(Editbox,Cursor)==0x114); static_assert(offsetof(Editbox,Editing)==0x118);
static_assert(offsetof(Editbox,Selection)==0x11c); static_assert(offsetof(Editbox,Index)==0x120);
static_assert(offsetof(Editbox,Composition)==0x140); static_assert(offsetof(Editbox,Rectangles)==0x160);
static_assert(offsetof(Editbox,DrawText)==0x178); static_assert(offsetof(Editbox,Primitive)==0x240);
struct ProductionObject { void* Vtable; std::uint8_t Pad08[0xc8]; void* Queue; };
static_assert(offsetof(ProductionObject,Queue)==0xd0);
struct ProductionQueryOwner { std::uint8_t Pad00[0x98]; ProductionObject* Object; };
static_assert(offsetof(ProductionQueryOwner,Object)==0x98);
struct QueryTarget { std::uint8_t Pad00[0x68]; void* Object; };
static_assert(offsetof(QueryTarget,Object)==0x68);
struct QueryContext { std::uint8_t Pad00[0x50]; QueryTarget* Target; };
static_assert(offsetof(QueryContext,Target)==0x50);
struct Query { std::uint8_t Pad00[0x58]; QueryContext* Context; };
static_assert(offsetof(Query,Context)==0x58);
struct PositionObject { std::uint8_t Pad00[0x78]; float Position[3]; };
static_assert(offsetof(PositionObject,Position)==0x78);
struct ShadowOwner {
    std::uint8_t Pad00[0x860]; void* Shadow;
    std::uint8_t Pad868[0xc1]; std::uint8_t Enabled;
    std::uint8_t Pad92A[0xe]; PositionObject** Target;
    std::uint8_t Pad940[0x10]; float Radius;
};
static_assert(offsetof(ShadowOwner,Shadow)==0x860); static_assert(offsetof(ShadowOwner,Enabled)==0x929);
static_assert(offsetof(ShadowOwner,Target)==0x938); static_assert(offsetof(ShadowOwner,Radius)==0x950);
struct ShadowSettings { std::uint8_t Pad00[0x2d68]; float Scale; };
static_assert(offsetof(ShadowSettings,Scale)==0x2d68);
struct Settings { std::uint8_t Pad00[0x68]; ShadowSettings* Shadow; };
static_assert(offsetof(Settings,Shadow)==0x68);
struct StoryOwner { std::uint8_t Pad00[0x390]; game_stl::Vector<std::uint32_t> Indices; };
static_assert(offsetof(StoryOwner,Indices)==0x390);
struct NamedGroup;
struct GroupNode { GroupNode* Next; GroupNode* Prev; NamedGroup* Group; };
static_assert(offsetof(GroupNode,Next)==0); static_assert(offsetof(GroupNode,Prev)==8);
static_assert(offsetof(GroupNode,Group)==0x10); static_assert(sizeof(GroupNode)==0x18);
struct NamedGroup { GroupNode* Head; std::uint64_t Count; game_stl::String Name; };
static_assert(offsetof(NamedGroup,Head)==0); static_assert(offsetof(NamedGroup,Count)==8);
static_assert(offsetof(NamedGroup,Name)==0x10); static_assert(sizeof(NamedGroup)==0x30);
struct GroupOwner { std::uint8_t Pad00[0x650]; GroupNode* Head; std::uint64_t Count; };
static_assert(offsetof(GroupOwner,Head)==0x650); static_assert(offsetof(GroupOwner,Count)==0x658);
struct GroupGadget { std::uint8_t Pad00[0x90]; NamedGroup* Group; };
static_assert(offsetof(GroupGadget,Group)==0x90);
}
namespace leaf {
void Queue_Priority_Text_TS(const void* text,const float* color) {
    Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),text,color,1,nullptr);
}
REIMPL_REPLACE(0x1402e0550,leaf::Queue_Priority_Text_TS);
std::uintptr_t Draw_Mesh_Passes_TS(void* mesh,void* passes) {
    return engine::graphics::Draw_Effect_Mesh(mesh,passes);
}
REIMPL_REPLACE(0x1401809b0,leaf::Draw_Mesh_Passes_TS);
std::uint32_t Draw_Buffer_Passes_TS(std::int32_t topology,void* passes) {
    auto* indices=*engine::graphics::Primitive_Buffer_Field<Buffer*,0x60>();
    const auto indexed=indices->Count;
    if(indexed>0) engine::graphics::Unlock_Dynamic_Index_Buffer(indices);
    auto* buffer=*engine::graphics::Primitive_Buffer_Field<Buffer*,0x50>();
    // Signature from call site 0x1401800df: only RCX defined after optional call.
    engine::graphics::Unlock_Dynamic_Vertex_Buffer(buffer);
    // Signature from call sites 0x1401800f0/118/181/196, as the mesh-pass loop above.
    auto count=Slot<std::int32_t(*)(void*,std::uint32_t,std::uint32_t)>(passes,8)(passes,0,0);
    if(count<=0) engine::graphics::Discard_Unused_Indices(indices,indexed);
    std::uint8_t result=0;
    for(std::int32_t i=0;i<count;++i) {
        Slot<void(*)(void*,std::int32_t)>(passes,9)(passes,i);
        buffer=*engine::graphics::Primitive_Buffer_Field<Buffer*,0x50>();
        if(indexed>0) result=Draw_Buffer_Range_SX(buffer,topology,*engine::graphics::Primitive_Buffer_Field<void*,0x60>(),static_cast<std::uint8_t>(i==count-1));
        else if(topology==4) {
            topology=0;
            result=Stream_Entry_Stride36_Apply(buffer,0,*engine::graphics::Postprocess_Field<std::uintptr_t,engine::graphics::Postprocess_Slot::Indices>(),static_cast<std::uint32_t>((buffer->Count>>2)*2),static_cast<std::uint8_t>(i==count-1));
        } else result=Draw_Buffer_36_CT(buffer,topology,static_cast<std::uint8_t>(i==count-1));
        Slot<void(*)(void*)>(passes,10)(passes);
    }
    Slot<void(*)(void*)>(passes,11)(passes);
    return result;
}
REIMPL_REPLACE(0x1401800a0,leaf::Draw_Buffer_Passes_TS);

void* GUIGadgetEditboxClass_Delete_TS(void* self,std::uint32_t flags) {return engine::ui::Delete_Editbox(self,flags);}
REIMPL_REPLACE(0x1401e4260,leaf::GUIGadgetEditboxClass_Delete_TS);
bool Query_Production_Time_TS(void* self,void* query,double* result) {
    auto* s=static_cast<ProductionQueryOwner*>(self);
    if(!s->Object) return false;
    std::uint32_t index=0xffffffff;
    Lookup_Lua_Dword_NL(query,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43ed0>(),&index);
    if(index==0xffffffff) return false;
    // Signature from call sites 0x14065ba6b/bae2: RCX object, EDX category, RAX pointer.
    auto* behavior=Slot<void*(*)(void*,std::uint32_t)>(s->Object,2)(s->Object,3);
    auto* object=reimpl::original<void*(*)(void*,void*)>(0x1403f85e0)(behavior,s->Object);
    if(object!=static_cast<Query*>(query)->Context->Target->Object) { *result=0.0; return true; }
    *result=static_cast<double>(Sum_Production_Timing_TC(Pointer_Pair_At_38(s->Object->Queue,static_cast<std::int32_t>(index)),0,nullptr));
    behavior=Slot<void*(*)(void*,std::uint32_t)>(s->Object,2)(s->Object,6);
    *result=static_cast<double>(Sum_Production_Intervals_CA(reinterpret_cast<std::uintptr_t>(behavior),s->Object,static_cast<std::int32_t>(index)))+*result;
    return true;
}
REIMPL_REPLACE(0x14065ba10,leaf::Query_Production_Time_TS);
void Update_Terrain_Shadow_TS(void* self) {
    auto* s=static_cast<ShadowOwner*>(self);
    if(!s->Enabled||!s->Shadow||0.0f>=s->Radius) return;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    auto type=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    // Signature from call site 0x1400355b0: only RCX, result read in EAX.
    if(mode) type=Slot<std::int32_t(*)(void*)>(mode,28)(mode);
    if(type!=1||!*engine::modes::Manager_Field<void*,0x38>()||!s->Shadow) return;
    auto* target=*s->Target;
    if(!target) return;
    float scale=s->Radius*2.0f;
    auto* settings=static_cast<Settings*>(Current_Pointer(::players::Primary_Field<void>()));
    if(settings->Shadow) scale=scale*settings->Shadow->Scale;
    float position[3]={target->Position[0],target->Position[1],target->Position[2]};
    float size[2]={scale,scale};
    Update_Terrain_Shadow_Transform_TM(s->Shadow,position,0.0f,size,1.0f);
    Set_Byte_2c_Unless_Owner_Thread(s->Shadow,1);
}
REIMPL_REPLACE(0x140035560,leaf::Update_Terrain_Shadow_TS);
std::uint32_t Load_Story_Indices_TS(void* self,void* reader) {
    auto* s=static_cast<StoryOwner*>(self); auto* r=static_cast<ChunkReaderClass*>(reader);
    std::uint8_t result=1;
    while(r->Open_Chunk()) {
        const auto id=r->Cur_Chunk_Id();
        if(id==0x19) result&=static_cast<std::uint8_t>(Load_Story_Fields_TN(self,reader));
        else if(id==0x1a) {
            if(s->Indices.Last!=s->Indices.First) s->Indices.Last=s->Indices.First;
            while(r->Open_Micro_Chunk()) {
                if(r->Cur_Micro_Chunk_Id()==0x1f) {
                    std::uint32_t value=0; r->Read(&value,4,nullptr);
                    if(s->Indices.Last==s->Indices.End) Insert_Dword_Reallocate_TA(&s->Indices,s->Indices.Last,&value);
                    else *s->Indices.Last++=value;
                }
                r->Close_Micro_Chunk();
            }
        }
        r->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x14045b550,leaf::Load_Story_Indices_TS);
void Associate_Named_Gadget_TS(void* self,void* gadget) { engine::ui::Associate_Component_Category(self,gadget); }
REIMPL_REPLACE(0x1402de080,leaf::Associate_Named_Gadget_TS);
}

#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/lua/script/lua_script.hpp"
#include <bit>
#include <cmath>
#include <algorithm>
namespace {
struct BitIterator { std::uint32_t* Word; std::uint64_t Bit; };
static_assert(offsetof(BitIterator,Word)==0); static_assert(offsetof(BitIterator,Bit)==8);
BitIterator Advance_Bits(BitIterator it,std::int64_t count) {
    const auto sum=it.Bit+static_cast<std::uint64_t>(count);
    const auto words=count<0&&it.Bit<(0-static_cast<std::uint64_t>(count)) ? -static_cast<std::int64_t>((~sum>>5)+1) : static_cast<std::int64_t>(sum>>5);
    it.Word+=words; it.Bit=sum&31; return it;
}
struct SelectionRecord { std::uint8_t Data[0x68]; };
static_assert(sizeof(SelectionRecord)==0x68);
struct SelectionVector { void* Vtable; SelectionRecord* Data; std::int32_t Count; std::uint32_t FlagsCapacity; };
static_assert(offsetof(SelectionVector,Data)==8); static_assert(offsetof(SelectionVector,Count)==0x10); static_assert(offsetof(SelectionVector,FlagsCapacity)==0x14);
struct SelectionType {
    std::uint8_t Pad00[0x2464]; std::int32_t First;
    std::uint8_t Pad2468[0x1a0]; std::int32_t Second;
    std::uint8_t Pad260C[0x19c]; std::int32_t Third;
};
static_assert(offsetof(SelectionType,First)==0x2464); static_assert(offsetof(SelectionType,Second)==0x2608); static_assert(offsetof(SelectionType,Third)==0x27a8);
struct ObjectTypeOwner { std::uint8_t Pad00[0x298]; void* Type; };
static_assert(offsetof(ObjectTypeOwner,Type)==0x298);
struct Triple { float X,Y,Z; };
static_assert(sizeof(Triple)==0xc);
struct LineEffect {
    std::uint8_t Pad00[0xc8]; float Start[3]; float End[3]; float Matrix[12]; float Color[4];
    void* Texture; std::uint32_t Mode; std::uint8_t Pad12C[4]; game_stl::Vector<Triple> Points;
};
static_assert(offsetof(LineEffect,Start)==0xc8); static_assert(offsetof(LineEffect,End)==0xd4);
static_assert(offsetof(LineEffect,Matrix)==0xe0); static_assert(offsetof(LineEffect,Color)==0x110);
static_assert(offsetof(LineEffect,Texture)==0x120); static_assert(offsetof(LineEffect,Mode)==0x128); static_assert(offsetof(LineEffect,Points)==0x130);
struct EligibleObject {
    void* Vtable; std::uint8_t Pad08[0x290]; void* Type;
    std::uint8_t Pad2A0[0xa8]; std::int8_t Single;
    std::uint8_t Pad349[0x57]; std::uint8_t Flags;
    std::uint8_t Pad3A1[0x13]; std::uint8_t Excluded;
};
static_assert(offsetof(EligibleObject,Type)==0x298); static_assert(offsetof(EligibleObject,Single)==0x348);
static_assert(offsetof(EligibleObject,Flags)==0x3a0); static_assert(offsetof(EligibleObject,Excluded)==0x3b4);
struct ObjectList { void* Vtable; EligibleObject** Data; std::int32_t Count; };
static_assert(offsetof(ObjectList,Data)==8); static_assert(offsetof(ObjectList,Count)==0x10);
struct ModeOwner { std::uint8_t Pad00[0x18]; void* Object; };
static_assert(offsetof(ModeOwner,Object)==0x18);
struct EdgeNode { std::uint8_t Pad00[0x30]; float Position[3]; std::uint8_t Pad3C[0x54]; std::uint8_t Cells[1]; };
static_assert(offsetof(EdgeNode,Position)==0x30); static_assert(offsetof(EdgeNode,Cells)==0x90);
struct EdgeMultiplier { std::uint32_t Mask; float Weight; };
static_assert(offsetof(EdgeMultiplier,Mask)==0); static_assert(offsetof(EdgeMultiplier,Weight)==4);
struct EdgeHint { game_stl::String Name; float Weight; std::uint8_t Pad24[4]; };
static_assert(sizeof(EdgeHint)==0x28); static_assert(offsetof(EdgeHint,Name)==0); static_assert(offsetof(EdgeHint,Weight)==0x20);
struct EdgeCost {
    std::uint8_t Pad00[0x108]; void* Player; std::uint8_t Pad110[8]; void* Destination;
    game_stl::Vector<EdgeHint> Hints; game_stl::Vector<EdgeMultiplier> Multipliers;
    float MaximumThreat; float ThreatScale; std::int32_t Mask;
};
static_assert(offsetof(EdgeCost,Player)==0x108); static_assert(offsetof(EdgeCost,Destination)==0x118);
static_assert(offsetof(EdgeCost,Hints)==0x120); static_assert(offsetof(EdgeCost,Multipliers)==0x138);
static_assert(offsetof(EdgeCost,MaximumThreat)==0x150); static_assert(offsetof(EdgeCost,ThreatScale)==0x154); static_assert(offsetof(EdgeCost,Mask)==0x158);
struct BlockingResult { std::uint8_t Pad00[0x40]; luascript::LuaVar* Result; std::uint8_t Pad48[8]; std::uintptr_t Begin; std::uintptr_t End; };
static_assert(offsetof(BlockingResult,Result)==0x40); static_assert(offsetof(BlockingResult,Begin)==0x50); static_assert(offsetof(BlockingResult,End)==0x58);
}
namespace leaf {
void* Fill_Bit_Gap_TS(void* self,void* result,const void* position,std::int64_t count,const std::uint8_t* value) {
    BitIterator copy=*static_cast<const BitIterator*>(position);
    const auto offset=Make_Bit_Gap_TQ(self,&copy,static_cast<std::uint64_t>(count));
    auto* out=static_cast<BitIterator*>(result);
    *out=Advance_Bits({*static_cast<std::uint32_t**>(self),0},static_cast<std::int64_t>(offset));
    const auto end=Advance_Bits(*out,count);
    if(out->Word!=end.Word||out->Bit!=end.Bit) {
        const auto set=*value;
        const auto left=0xffffffffU<<static_cast<unsigned>(out->Bit&31);
        if(out->Word==end.Word) {
            const auto right=0xffffffffU>>((32-static_cast<unsigned>(end.Bit))&31);
            *out->Word=(set?right:0)&left|(~right|~left)&*out->Word;
        } else {
            *out->Word=(set?left:0)|(*out->Word&~left);
            std::memset(out->Word+1,*value?0xff:0,static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(end.Word)-reinterpret_cast<std::uintptr_t>(out->Word+1)));
            if(end.Bit) {
                const auto right=0xffffffffU>>((32-static_cast<unsigned>(end.Bit))&31);
                *end.Word=(*end.Word&~right)|(set?right:0);
            }
        }
    }
    return result;
}
REIMPL_REPLACE(0x1403f2980,leaf::Fill_Bit_Gap_TS);
void Append_Type_Selections_TS(void* self,std::uintptr_t,void* object) {
    if(!object) return;
    auto* type=static_cast<SelectionType*>(static_cast<ObjectTypeOwner*>(object)->Type);
    if(!type) return;
    auto* vector=static_cast<SelectionVector*>(self);
    auto append=[&](std::int32_t id) {
        if(id==-1) return;
        alignas(8) std::uint8_t temporary[0x70]; // Original stack local 0x70, constructor writes 0x68.
        Init_Object_With_Two_Vectors_And_Name_LE_Entry(temporary);
        Populate_Slot_State_TJ(temporary,type,static_cast<std::uint32_t>(id));
        auto index=vector->Count;
        const auto capacity=static_cast<std::int32_t>(vector->FlagsCapacity<<1)>>1;
        if(index>=capacity) { Resize_Type_Selection_Vector_QH(self,capacity+std::max(capacity/10,10),0,1); index=vector->Count; }
        vector->Count=index+1;
        Copy_Record_522(vector->Data+index,temporary);
        Clear_Type_Selection_PU(temporary);
    };
    append(type->First); append(type->Second); append(type->Third);
}
REIMPL_REPLACE(0x14052b690,leaf::Append_Type_Selections_TS);
bool Initialize_Line_Effect_TS(void* self,const float* start,const float* end,const char* texture,const float* color,std::uint32_t mode) {
    auto* s=static_cast<LineEffect*>(self);
    for(int i=0;i<3;++i) s->Start[i]=start[i];
    for(int i=0;i<3;++i) s->End[i]=end[i];
    auto* loaded=Load_Texture_Wrapper_BT(texture,1,1);
    if(s->Texture!=loaded) {
        // Signatures from call sites 0x140428bd0/be5: RCX only, release/addref slots 1/0.
        if(s->Texture) Slot<void(*)(void*)>(s->Texture,1)(s->Texture);
        s->Texture=loaded; if(loaded) Slot<void(*)(void*)>(loaded,0)(loaded);
    }
    float saved[4]; std::memcpy(saved,color,sizeof saved); s->Mode=mode; std::memcpy(s->Color,saved,sizeof saved);
    Look_At_Matrix_CH(s->Matrix,s->Start,s->End,0.0f);
    float axis[3]={0,0,1}; reimpl::original<void(*)(float*,const float*)>(0x140148700)(s->Matrix,axis);
    for(int i: {2,6,10}) s->Matrix[i]=std::bit_cast<float>(std::bit_cast<std::uint32_t>(s->Matrix[i])^0x80000000U);
    Triple point{0,0,0};
    if(s->Points.Last==s->Points.End) Insert_Triple_Vector_TB(&s->Points,s->Points.Last,&point); else *s->Points.Last++=point;
    const auto x=s->Start[0]-s->End[0],y=s->Start[1]-s->End[1],z=s->Start[2]-s->End[2];
    point.Z=foundation::Square_Root((x*x+y*y)+z*z);
    if(s->Points.Last==s->Points.End) Insert_Triple_Vector_TB(&s->Points,s->Points.Last,&point); else *s->Points.Last++=point;
    return true;
}
REIMPL_REPLACE(0x140428b50,leaf::Initialize_Line_Effect_TS);
void Collect_Eligible_Objects_TS(std::uintptr_t,void* type,void* output,void* allowed_type) {
    auto* mode=*engine::modes::Manager_Field<ModeOwner*,0x38>();
    auto* list=static_cast<ObjectList*>(Collect_Objects_Of_Type_BQ(mode->Object,type,nullptr));
    if(!list) return;
    auto* vector=static_cast<game_stl::Vector<void*>*>(output);
    auto eligible=[&](EligibleObject* object) {
        if(reimpl::original<std::uint8_t(*)(void*)>(0x14039ae20)(object)==1) return false;
        const auto flags=object->Flags;
        if((flags&0xc2)!=0||object->Excluded==1) return false;
        auto* attached=static_cast<ObjectTypeOwner*>(Find_Attached_Target_BQ(object,nullptr));
        return !attached||attached->Type==allowed_type;
    };
    for(std::int32_t i=0;i<list->Count;++i) {
        auto* object=list->Data[i]; if(!object) continue;
        bool accept=false;
        if(object->Single==-1) accept=eligible(object);
        else {
            // Signature from call site 0x14056c5de: RCX, EDX category 0x16; RAX pointer.
            auto* members=Slot<void*(*)(void*,std::uint32_t)>(object,2)(object,0x16);
            if(members) {
                const auto count=collision::Interface_Member_Count(members);
                if(count>0) {
                    accept=true;
                    for(std::int32_t j=0;j<count;++j) {
                        auto* member=static_cast<EligibleObject*>(collision::Interface_Member_At(members,j));
                        if(!member||!eligible(member)) { accept=false; break; }
                    }
                }
            }
        }
        if(accept) { std::uint64_t value=reinterpret_cast<std::uint64_t>(object); if(vector->Last==vector->End) Insert_Qword_Vector_TB(vector,vector->Last,&value); else *vector->Last++=object; }
    }
}
REIMPL_REPLACE(0x14056c540,leaf::Collect_Eligible_Objects_TS);
bool Compute_Path_Edge_Cost_TS(void* self,void* const* start,void* const* end,std::uintptr_t,float* result) {
    auto* s=static_cast<EdgeCost*>(self); auto* a=static_cast<EdgeNode*>(*start); auto* b=static_cast<EdgeNode*>(*end);
    if(s->Mask!=-1&&!static_cast<std::uint8_t>(Lookup_Key_Mask_KM(a,reinterpret_cast<std::uint64_t>(b),static_cast<std::uint32_t>(s->Mask)))) return false;
    const float x=a->Position[0]-b->Position[0],y=a->Position[1]-b->Position[1],z=a->Position[2]-b->Position[2];
    *result=foundation::Square_Root((x*x+y*y)+z*z);
    if(*end==s->Destination) return true;
    float weight=1.0f;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Multipliers.Last-s->Multipliers.First);++i) {
        const auto entry=s->Multipliers.First[i];
        if(static_cast<std::uint8_t>(Lookup_Key_Mask_KM(a,reinterpret_cast<std::uint64_t>(b),entry.Mask))) weight=weight*entry.Weight;
    }
    *result=weight**result;
    float adjustment=0.0f;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Hints.Last-s->Hints.First);++i) {
        auto* hint=s->Hints.First+i; const float hint_weight=hint->Weight; std::uint32_t key=0xffffffff;
        auto* names=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        // Signature from call site 0x1405a6ad1: RCX table, RDX string, R8 out dword; AL success.
        if(!Slot<bool(*)(void*,const void*,std::uint32_t*)>(names,4)(names,hint,&key)) continue;
        game_stl::String name{}; game_stl::Construct_Empty(&name);
        std::memcpy(name.Buffer,"Test_Hint_Set\000",14); name.Size=13;
        std::uint64_t bits=0;
        const bool found=Find_Global_Name_Int_Value_KS(&name,key,&bits); game_stl::Tidy(&name);
        if(!found) continue;
        std::uint32_t value_bits=0;
        Assign_String_TA(&name,hint->Name.c_str(),std::strlen(hint->Name.c_str()));
        const bool has=Find_Owner_Name_Value_QF(b,&name,&value_bits); game_stl::Tidy(&name);
        if(has) adjustment=(std::bit_cast<float>(value_bits)-static_cast<float>(std::bit_cast<double>(bits)))**result*hint_weight;
        *result=adjustment+*result;
    }
    auto* threat=*engine::modes::Tactical_Perception_Grid_Field<void*>();
    if(threat) {
        const float value=Sum_Threat_Cells_PF(threat,b->Cells,s->Player);
        if(value!=0.0f) {
            if(value>s->MaximumThreat) return false;
            *result=((value*s->ThreatScale)/s->MaximumThreat+1.0f)**result;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1405a6940,leaf::Compute_Path_Edge_Cost_TS);
void* Take_Blocking_Result_TS(void* self) {
    auto* s=static_cast<BlockingResult*>(self);auto* value=s->Result;
    if(value) {
        luascript::Add_Ref(value);luascript::Release(s->Result);s->Result=nullptr;
        return engine::lua::With_Reference(value,[&]()->void* {return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),value);});
    }
    auto* boolean=luascript::New_Bool(false);
    boolean->Value=((s->End-s->Begin)&~std::uintptr_t{3})==0;
    return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),boolean);
}
REIMPL_REPLACE(0x140723d00,leaf::Take_Blocking_Result_TS);
}

#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_ix/leaf_api_ix.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
#include <limits>
namespace {
struct AnimationFields { std::uint32_t Fields[5]; std::uint8_t Enabled; std::uint8_t Loop;
    std::uint8_t Pad16[2]; game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(AnimationFields,Fields)==0); static_assert(offsetof(AnimationFields,Enabled)==0x14);
static_assert(offsetof(AnimationFields,Loop)==0x15); static_assert(offsetof(AnimationFields,Names)==0x18);
struct StringValue { game_stl::String Text; std::uint32_t Value; std::uint8_t Pad24[4]; };
static_assert(sizeof(StringValue)==0x28); static_assert(offsetof(StringValue,Text)==0); static_assert(offsetof(StringValue,Value)==0x20);
struct StringValueArray { void* Vtable; StringValue* Data; std::int32_t Count; std::uint32_t FlagsCapacity; };
static_assert(offsetof(StringValueArray,Data)==8); static_assert(offsetof(StringValueArray,Count)==0x10); static_assert(offsetof(StringValueArray,FlagsCapacity)==0x14);
struct Debugger { std::uint8_t Pad00[0x30]; void* Handler; };
static_assert(offsetof(Debugger,Handler)==0x30);
struct DebugConnection { std::uint8_t Pad00[0x18]; std::uint32_t Id; };
static_assert(offsetof(DebugConnection,Id)==0x18);
struct ThreadName { std::uint32_t Id; std::uint8_t Pad04[4]; game_stl::String Name; };
static_assert(sizeof(ThreadName)==0x28); static_assert(offsetof(ThreadName,Id)==0); static_assert(offsetof(ThreadName,Name)==8);
void Append_Text(game_stl::String* target,const char* source,std::uint64_t length) {
    if(target->Capacity-target->Size<length) leaf::Grow_String_Append_SW(target,length,0,source,length);
    else { char* data=target->Capacity>=16?target->Pointer:target->Buffer; auto* tail=data+target->Size;
        target->Size+=length; std::memmove(tail,source,static_cast<std::size_t>(length)); tail[length]=0; }
}
struct PathRecord { std::uint8_t Pad00[0x18]; std::uint8_t Path[0x30]; std::int32_t Kind; };
static_assert(offsetof(PathRecord,Path)==0x18); static_assert(offsetof(PathRecord,Kind)==0x48);
struct PathObject { std::uint8_t Pad00[0xa8]; void* Paths; };
static_assert(offsetof(PathObject,Paths)==0xa8);
}
namespace leaf {
std::uint32_t Load_Animation_Fields_TS(void* self,void* reader) {
    auto* s=static_cast<AnimationFields*>(self); auto* r=static_cast<ChunkReaderClass*>(reader); std::uint8_t result=1;
    while(r->Open_Chunk()) {
        switch(r->Cur_Chunk_Id()) {
        case 10:
            while(r->Open_Micro_Chunk()) {
                const auto id=r->Cur_Micro_Chunk_Id();
                // Jump table 0x140343010 maps 0xd..0x14; 0x13 is the failure case.
                if(id>=0xd&&id<=0x11) r->Read(&s->Fields[id-0xd],4,nullptr);
                else if(id==0x12) r->Read(&s->Enabled,1,nullptr);
                else if(id==0x14) r->Read(&s->Loop,1,nullptr);
                else result=0;
                r->Close_Micro_Chunk();
            } break;
        case 11:
            while(r->Open_Micro_Chunk()) {
                game_stl::String empty{}; game_stl::Construct_Empty(&empty);
                if(s->Names.Last==s->Names.End) { Insert_String_Move_Reallocate_TD(&s->Names,s->Names.Last,&empty); game_stl::Tidy(&empty); }
                else *s->Names.Last++=empty;
                if(r->Cur_Micro_Chunk_Id()==0x13) r->Read_String(reinterpret_cast<std::string*>(s->Names.Last-1),nullptr); else result=0;
                r->Close_Micro_Chunk();
            } break;
        default: result=0; break;
        }
        r->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140342de0,leaf::Load_Animation_Fields_TS);
void Resize_String_Value_Array_TS(void* self,std::int32_t count,std::uint8_t activate,std::uint8_t preserve) {
    engine::resources::Resize_Campaign_Override_Values(self,count,activate,preserve);
}
REIMPL_REPLACE(0x1404798c0,leaf::Resize_String_Value_Array_TS);
void Process_Script_Suspended_TS(void* self,void* connection,void* packet) {
    const auto script=reimpl::original<std::uint32_t(*)(void*,std::uint32_t)>(0x1402043b0)(packet,32);
    const auto thread=reimpl::original<std::uint32_t(*)(void*,std::uint32_t)>(0x1402043b0)(packet,32);
    game_stl::String filename{}; game_stl::Construct_Empty(&filename);
    reimpl::original<void(*)(void*,void*)>(0x140204930)(packet,&filename);
    Debug_Printf("LuaNetworkDebuggerClass::Process_Script_Suspended_Response -- Script: %d, Thread: %d, File: %s\012",script,thread,filename.c_str());
    game_stl::Vector<game_stl::String> stack{};
    const auto signed_count=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x1402043b0)(packet,32);
    const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(signed_count));
    if(count) Grow_String_Vector_ST(&stack,count);
    for(std::int64_t i=0;i<static_cast<std::int64_t>(count);++i) {
        reimpl::original<void(*)(void*,void*)>(0x140204930)(packet,stack.First+static_cast<std::int32_t>(i));
        Debug_Printf("LuaNetworkDebuggerClass::Process_Script_Suspended_Response -- Callstack %2.2d: %s\012",static_cast<std::uint32_t>(i),stack.First[i].c_str());
    }
    const auto threads_count=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x1402043b0)(packet,32);
    game_stl::Vector<ThreadName> threads{};
    for(std::int32_t i=0;i<threads_count;++i) {
        const auto size=threads.size()+1;
        if(size>threads.capacity()) Grow_Keyed_Text_SL(&threads,size);
        else { auto* entry=threads.Last++; entry->Id=0; entry->Name.Pointer=nullptr; game_stl::Construct_Empty(&entry->Name); }
        auto* entry=threads.Last-1;
        entry->Id=reimpl::original<std::uint32_t(*)(void*,std::uint32_t)>(0x1402043b0)(packet,32);
        reimpl::original<void(*)(void*,void*)>(0x140204930)(packet,&entry->Name);
        Debug_Printf("LuaNetworkDebuggerClass::Process_Script_Suspended_Response -- Thread: %d, Name: %s\012",entry->Id,entry->Name.c_str());
    }
    auto* handler=static_cast<Debugger*>(self)->Handler;
    // Signature from call site 0x14024f2c1: RCX handler; EDX connection ID;
    // R8D/R9D script/thread, then filename and both vectors on the stack.
    if(handler) Slot<void(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,const void*,const void*,const void*)>(handler,4)(handler,static_cast<DebugConnection*>(connection)->Id,script,thread,&filename,&stack,&threads);
    if(threads.First) { for(auto* i=threads.First;i!=threads.Last;++i) game_stl::Tidy(&i->Name); game_stl::Free_Storage(&threads); }
    if(stack.First) { for(auto* i=stack.First;i!=stack.Last;++i) game_stl::Tidy(i); game_stl::Free_Storage(&stack); }
    game_stl::Tidy(&filename);
}
REIMPL_REPLACE(0x14024ef30,leaf::Process_Script_Suspended_TS);
void Refresh_Lua_Search_Path_TS() {
    auto* path=(&engine::lua::Search_Path()); path->Size=0;
    (path->Capacity>=16?path->Pointer:path->Buffer)[0]=0;
    Assign_String_TA(path,"./?.lua;./?.lc",14);
    auto* dirs=(&engine::lua::Search_Directories());
    for(std::int32_t i=0;i<static_cast<std::int32_t>(dirs->Last-dirs->First);++i) {
        auto* directory=dirs->First+i;
        engine::lua::Path_Text semicolon_guard,compiled_guard,source_guard;
        auto& semicolon=semicolon_guard.Value;auto& compiled=compiled_guard.Value;auto& source=source_guard.Value;
        game_stl::Construct_Empty(&semicolon); semicolon.Buffer[0]=';'; semicolon.Buffer[1]=0; semicolon.Size=1;
        game_stl::Construct_Empty(&compiled); std::memcpy(compiled.Buffer,"?.lc",5); compiled.Size=4;
        game_stl::Construct_Empty(&source); std::memcpy(source.Buffer,"?.lua;",6); source.Buffer[6]=0; source.Size=6;
        Append_Text(&semicolon,directory->c_str(),directory->Size);
        engine::lua::Path_Text moved_guard;auto& moved=moved_guard.Value;moved=semicolon; game_stl::Construct_Empty(&semicolon);
        engine::lua::Path_Text first_guard;auto& first=first_guard.Value;
        Concatenate_Moved_Strings_SV(&first,0,&moved,&source);
        Append_Text(&first,directory->c_str(),directory->Size);
        engine::lua::Path_Text second_guard;auto& second_moved=second_guard.Value;second_moved=first; game_stl::Construct_Empty(&first);
        engine::lua::Path_Text combined_guard;auto& combined=combined_guard.Value;
        Concatenate_Moved_Strings_SV(&combined,0,&second_moved,&compiled);
        Append_Text(path,combined.c_str(),combined.Size);
    }
}
REIMPL_REPLACE(0x140242f20,leaf::Refresh_Lua_Search_Path_TS);
void Trim_Overlapping_Paths_TS(std::uintptr_t,void* object,float distance) {
    if(!object) return;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x140684134: RCX mode, entry RDX object and XMM2 distance.
    auto* manager=Slot<void*(*)(void*,void*,float)>(mode,69)(mode,object,distance);
    if(!manager) return;
    auto* paths=static_cast<PathObject*>(object)->Paths; if(!paths) return;
    float original_position[3]; Record12_Copy_Current_Or_Default_Entry(paths,original_position);
    auto* current=static_cast<PathRecord*>(collision::Collision_Last_Ticket(paths)); if(!current) return;
    game_stl::Vector<std::uint64_t> objects{};
    auto* group=gameobject::Locomotor_Formation(manager,object);
    const bool grouped=group&&current->Kind==1;
    if(grouped) {
        if(static_cast<std::uint32_t>(foundation::Formation_Member_Count(group))!=0) {
            std::uint32_t i=0;
            do { const auto value=reinterpret_cast<std::uint64_t>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(group),i));
                if(objects.Last==objects.End) Insert_Qword_Vector_TB(&objects,objects.Last,&value); else *objects.Last++=value;
                ++i;
            } while(i<static_cast<std::uint32_t>(foundation::Formation_Member_Count(group)));
        }
    } else { const auto value=reinterpret_cast<std::uint64_t>(object); Insert_Qword_Vector_TB(&objects,nullptr,&value); }
    auto* first=objects.First; auto* end=objects.Last; auto* capacity=objects.End;
    for(auto* it=first;it!=end;++it) {
        auto* candidate=reinterpret_cast<PathObject*>(*it); auto* candidate_paths=candidate->Paths; void* record=nullptr;
        if(grouped) {
            if(candidate!=object) {
                float position[3]; Record12_Copy_Current_Or_Default_Entry(candidate_paths,position);
                if(position[0]>=original_position[0]) continue;
                const float radius=collision::Collision_Object_Height(candidate);
                const float own_radius=collision::Collision_Object_Height(object);
                const auto diff=static_cast<float>(foundation::Absolute(static_cast<double>(position[1]-original_position[1])));
                if(diff>radius+own_radius) continue;
            }
            record=Keyed_Record_Find_From_Back(candidate_paths,1);
        } else record=collision::Collision_Last_Ticket(candidate_paths);
        if(record) { auto* path=static_cast<PathRecord*>(record)->Path; const auto length=Compute_Path_Length_BU(path); Trim_Path_To_Distance_CJ(path,length-distance); }
    }
    if(first) game_stl::Deallocate_Bytes(first,static_cast<std::uint64_t>(capacity-first)*8);
}
REIMPL_REPLACE(0x140684100,leaf::Trim_Overlapping_Paths_TS);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
namespace {
struct Connection {
    std::uint32_t State; std::uint8_t Pad04[4]; char* Name; char* Peer;
    std::uint8_t Pad18[8]; void* Sequencer; void* Handler; std::uint8_t OwnHandler;
    std::uint8_t Pad31[3]; std::uint32_t LastHello; std::uint32_t StartTime;
    std::uint8_t Pad3C[4]; std::uint64_t Address;
};
static_assert(offsetof(Connection,State)==0); static_assert(offsetof(Connection,Name)==8); static_assert(offsetof(Connection,Peer)==0x10);
static_assert(offsetof(Connection,Sequencer)==0x20); static_assert(offsetof(Connection,Handler)==0x28);
static_assert(offsetof(Connection,OwnHandler)==0x30); static_assert(offsetof(Connection,LastHello)==0x34);
static_assert(offsetof(Connection,StartTime)==0x38); static_assert(offsetof(Connection,Address)==0x40);
struct SequencerState { std::uint8_t Pad00[0x18]; std::int32_t Pending; };
static_assert(offsetof(SequencerState,Pending)==0x18);
struct Packet { std::uint8_t Pad00[0x78]; std::uint32_t Kind; std::uint8_t Pad7C[0x1c]; std::uint64_t Address; };
static_assert(offsetof(Packet,Kind)==0x78); static_assert(offsetof(Packet,Address)==0x98);



struct Firewall {
    std::uint8_t Pad00[0x50]; void* Manager; void* Policy; void* Profile;
    std::uint8_t Pad68[0x10]; std::uint32_t* Ports; std::int32_t PortCount; std::uint32_t PortCapacity;
    std::uint8_t Pad88[8]; game_stl::WString* Protocols; std::int32_t ProtocolCount; std::uint32_t ProtocolCapacity;
};
static_assert(offsetof(Firewall,Manager)==0x50); static_assert(offsetof(Firewall,Policy)==0x58); static_assert(offsetof(Firewall,Profile)==0x60);
static_assert(offsetof(Firewall,Ports)==0x78); static_assert(offsetof(Firewall,PortCount)==0x80); static_assert(offsetof(Firewall,PortCapacity)==0x84);
static_assert(offsetof(Firewall,Protocols)==0x90); static_assert(offsetof(Firewall,ProtocolCount)==0x98); static_assert(offsetof(Firewall,ProtocolCapacity)==0x9c);
struct SpeechSamples { std::uint8_t Pad00[0x28]; game_stl::Vector<game_stl::String> Texts; game_stl::Vector<game_stl::String> Speech; };
static_assert(offsetof(SpeechSamples,Texts)==0x28); static_assert(offsetof(SpeechSamples,Speech)==0x40);
void Heap_Text(game_stl::String& text,const char* source,std::uint64_t length) {
    text.Pointer=static_cast<char*>(game_stl::Game_New(32)); text.Size=length; text.Capacity=31;
    std::memcpy(text.Pointer,source,static_cast<std::size_t>(length+1));
}
struct ReferencedObject { std::uint8_t Pad00[0x50]; std::int32_t Id; };
static_assert(offsetof(ReferencedObject,Id)==0x50);
struct IndexedObject { std::uint8_t Pad00[0x38]; std::uint32_t Id; std::uint8_t Pad3C[4]; game_stl::Vector<ReferencedObject*> References; };
static_assert(offsetof(IndexedObject,Id)==0x38); static_assert(offsetof(IndexedObject,References)==0x40);
struct IndexNode { IndexNode* Next; IndexNode* Prev; std::int32_t Key; std::uint8_t Pad14[4]; game_stl::Vector<std::uint32_t> Values; };
static_assert(offsetof(IndexNode,Prev)==8); static_assert(offsetof(IndexNode,Key)==0x10); static_assert(offsetof(IndexNode,Values)==0x18);
struct IndexBucket { IndexNode* First; IndexNode* Last; };
static_assert(sizeof(IndexBucket)==0x10); static_assert(offsetof(IndexBucket,First)==0); static_assert(offsetof(IndexBucket,Last)==8);
struct ObjectIndex { std::uint8_t Pad00[0x38]; std::uint8_t Objects[0x40]; std::uint8_t Header[8]; IndexNode* Head;
    std::uint8_t Pad88[8]; IndexBucket* Buckets; std::uint8_t Pad98[0x10]; std::uint64_t Mask; };
static_assert(offsetof(ObjectIndex,Objects)==0x38); static_assert(offsetof(ObjectIndex,Header)==0x78); static_assert(offsetof(ObjectIndex,Head)==0x80);
static_assert(offsetof(ObjectIndex,Buckets)==0x90); static_assert(offsetof(ObjectIndex,Mask)==0xa8);
struct IdPointer { std::uint32_t Id; std::uint8_t Pad04[4]; void* Object; };
static_assert(offsetof(IdPointer,Id)==0); static_assert(offsetof(IdPointer,Object)==8);
struct IdValues { std::uint32_t Id; std::uint8_t Pad04[4]; game_stl::Vector<std::uint32_t> Values; };
static_assert(offsetof(IdValues,Id)==0); static_assert(offsetof(IdValues,Values)==8);
}
namespace leaf {

// Entry implemented by game/net/connection.cpp.

// Entry implemented by game/net/connection.cpp.
// Entry implemented by game/net/firewall.cpp.

void Refresh_Speech_Sample_TS() {
    if(*reimpl::at<std::int32_t>(0x140a11f2c)<0) return;
    auto* samples=static_cast<SpeechSamples*>(Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),*reimpl::at<std::int32_t>(0x140a11f2c)));
    if(!samples) return;
    game_stl::String control; Heap_Text(control,reimpl::at<const char>(0x140816de0),16);
    auto selection=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),&control);
    game_stl::Tidy(&control); if(selection<0) selection=0;
    const auto index=selection<static_cast<std::int32_t>(samples->Texts.Last-samples->Texts.First)?selection:0;
    game_stl::String narrow{}; game_stl::Construct_Empty(&narrow);
    const auto* text=samples->Texts.First[index].c_str(); Assign_String_TA(&narrow,text,std::strlen(text));
    game_stl::WString wide; Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow)); game_stl::Tidy(&narrow);
    Heap_Text(control,reimpl::at<const char>(0x140816d40),22);
    auto* color=static_cast<const float*>(engine::graphics::Palette_Color(1));
    Set_Gadget_Text_Color_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&control),reinterpret_cast<const std::wstring*>(&wide),color);
    game_stl::Tidy(&control);
    const auto speech_index=index<static_cast<std::int32_t>(samples->Speech.Last-samples->Speech.First)?index:0;
    game_stl::Construct_Empty(&narrow); text=samples->Speech.First[speech_index].c_str(); Assign_String_TA(&narrow,text,std::strlen(text));
    game_stl::WString moved; auto* converted=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&moved,reinterpret_cast<const std::string*>(&narrow)));
    if(&wide!=converted) { game_stl::Tidy(&wide); wide=*converted; converted->Size=0; converted->Capacity=7; converted->Buffer[0]=0; }
    game_stl::Tidy(&moved); game_stl::Tidy(&narrow);
    Heap_Text(control,reimpl::at<const char>(0x140817830),27);
    color=static_cast<const float*>(engine::graphics::Palette_Color(1));
    Set_Gadget_Text_Color_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&control),reinterpret_cast<const std::wstring*>(&wide),color);
    game_stl::Tidy(&control); game_stl::Tidy(&wide);
}
REIMPL_REPLACE(0x1400f9af0,leaf::Refresh_Speech_Sample_TS);
void Index_Referenced_Objects_TS(void* self,void* object) {
    if(!object) return;
    auto* s=static_cast<ObjectIndex*>(self); auto* source=static_cast<IndexedObject*>(object);
    IdPointer pair{source->Id,{},object}; std::uint8_t insertion[16];
    Insert_Dword_Pointer_QJ(s->Objects,insertion,&pair);
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(source->References.Last-source->References.First);++i) {
        auto* ref=source->References.First[i]; if(!ref) continue;
        const auto id=static_cast<std::uint32_t>(ref->Id); const auto owner=source->Id;
        const auto seed=(id^0xdeadbeefU)&0x7fffffffU;
        const auto raw=static_cast<std::int32_t>((seed%0x1f31dU)*0x41a7U-(seed/0x1f31dU)*0xb14U);
        const auto hash=raw<0?static_cast<std::int32_t>(static_cast<std::uint32_t>(raw)+0x7fffffffU):raw;
        auto* bucket=s->Buckets+(static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&s->Mask);
        auto* node=bucket->Last; bool found=false;
        if(node!=s->Head) {
            while(node->Key>ref->Id) { if(node==bucket->First) { node=s->Head; break; } node=node->Prev; }
            if(node!=s->Head&&node->Key>=ref->Id) { if(!node) node=s->Head; found=node!=s->Head; }
        }
        if(found) {
            if(node->Values.Last==node->Values.End) Insert_Dword_Reallocate_TA(&node->Values,node->Values.Last,&owner); else *node->Values.Last++=owner;
        } else {
            game_stl::Vector<std::uint32_t> temporary{}; Insert_Dword_Reallocate_TA(&temporary,nullptr,&owner);
            IdValues value{id,{},{}};
            if(temporary.First!=temporary.Last) {
                const auto count=temporary.Last-temporary.First;
                value.Values.First=static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(&value.Values,static_cast<std::uint64_t>(count)));
                value.Values.End=value.Values.First+count;
                std::memmove(value.Values.First,temporary.First,static_cast<std::size_t>(count)*4); value.Values.Last=value.Values.End;
            }
            Insert_Integer_Vector_QO(s->Header,insertion,&value);
            if(value.Values.First) game_stl::Free_Storage(&value.Values);
            if(temporary.First) game_stl::Free_Storage(&temporary);
        }
    }
}
REIMPL_REPLACE(0x1405049e0,leaf::Index_Referenced_Objects_TS);
}

#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
namespace {
struct LobbyRecord {
    std::uint64_t Lobby,Owner; game_stl::String Text[5];
    std::uint32_t Fields[6]; std::int32_t Index; std::uint8_t Flag; std::uint8_t PadCD[3];
};
static_assert(sizeof(LobbyRecord)==0xd0); static_assert(offsetof(LobbyRecord,Lobby)==0); static_assert(offsetof(LobbyRecord,Owner)==8);
static_assert(offsetof(LobbyRecord,Text)==0x10); static_assert(offsetof(LobbyRecord,Fields)==0xb0);
static_assert(offsetof(LobbyRecord,Index)==0xc8); static_assert(offsetof(LobbyRecord,Flag)==0xcc);
struct LobbyBrowser { std::uint8_t Pad00[0x310]; game_stl::Vector<LobbyRecord> Lobbies; std::uint8_t Pad328[0x20]; std::uint8_t Ready; };
static_assert(offsetof(LobbyBrowser,Lobbies)==0x310); static_assert(offsetof(LobbyBrowser,Ready)==0x348);
struct SteamContext { std::uint8_t Pad00[0x20]; void* Matchmaking; };
static_assert(offsetof(SteamContext,Matchmaking)==0x20);
struct TypeChain { void* Name; TypeChain* Parent; };
static_assert(offsetof(TypeChain,Parent)==8);
struct LuaOwnerCondition { std::uint8_t Pad00[0x30]; std::int32_t Owner; };
static_assert(offsetof(LuaOwnerCondition,Owner)==0x30);
struct ConditionObject { std::uint8_t Pad00[0x348]; std::int8_t Single; };
static_assert(offsetof(ConditionObject,Single)==0x348);
}
namespace leaf {


void* Query_Owned_Objects_Inactive_TS(void* self) {
    auto* active=reinterpret_cast<luascript::LuaVar*>(tiny::Get_Qword_Field<0x28>(self));
    luascript::LuaVar* held=nullptr;
    if(active) {
        // Signature from call site 0x1406ae6ce: RCX only, RAX type-info pointer (slot 4).
        auto* type=Slot<TypeChain*(*)(void*)>(active,4)(active);
        for(;type;type=type->Parent) if(type==reimpl::at<TypeChain>(0x140a43b18)) { held=active; luascript::Add_Ref(held); break; }
    }
    bool result=true; bool direct_return=false; bool no_result=false;
    if(held&&::engine::lua::Wrapped_Object_Value<void*>(held)) {
        auto* object=::engine::lua::Wrapped_Object_Value<void*>(held);
        if(!object) no_result=true;
        else {
            auto owner=static_cast<LuaOwnerCondition*>(self);
            auto matches=[&](void* obj) {
                return ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(obj))==owner->Owner &&
                     ::gameobject::Object_Animation_State(obj)!=2;
            };
            if(static_cast<ConditionObject*>(object)->Single==-1) result=!matches(object);
            else {
                // Signature from call site 0x1406ae794: RCX object, EDX=0x16; RAX behavior (slot 2).
                auto* behavior=Slot<void*(*)(void*,std::uint32_t)>(object,2)(object,0x16);
                if(!behavior) direct_return=true;
                else for(std::int32_t i=0;i<collision::Interface_Member_Count(behavior);++i) {
                    auto* member=collision::Interface_Member_At(behavior,i);
                    if(member&&matches(member)) result=false;
                }
            }
        }
    }
    luascript::LuaTable* table=nullptr;
    if(!no_result) {
        auto* value=luascript::New_Bool(result);
        if(direct_return) table=luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),value);
        else if(value) { table=luascript::Alloc_Lua_Table(); luascript::Push(table,value); }
    }
    // Signature from call sites 0x1406ae8af/c8/e1/ef: RCX only, release slot 1.
    if(held) luascript::Release(held);
    return table;
}
REIMPL_REPLACE(0x1406ae6a0,leaf::Query_Owned_Objects_Inactive_TS);
}

#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
namespace leaf {
void Service_Sound_Instances_TS(void* self){
 auto context=audio::Production_SFX_Runtime();audio::Service_SFX_Instances(*static_cast<audio::SoundManagerStorage*>(self),context);
}
REIMPL_REPLACE(0x1402d7450,leaf::Service_Sound_Instances_TS);
}

#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct DebugLine { void* Line; void* Scene; void* Model; std::uint8_t Active; std::uint8_t Pad19[7]; };
static_assert(offsetof(DebugLine,Line)==0); static_assert(offsetof(DebugLine,Scene)==8); static_assert(offsetof(DebugLine,Model)==0x10); static_assert(offsetof(DebugLine,Active)==0x18); static_assert(sizeof(DebugLine)==0x20);
struct CrossOwner { std::uint8_t Pad00[0x1e0]; game_stl::Vector<std::uint64_t> Lines; };
static_assert(offsetof(CrossOwner,Lines)==0x1e0);
struct PathDebugOwner { std::uint8_t Pad00[0x168]; game_stl::Vector<std::uint64_t> Lines; };
static_assert(offsetof(PathDebugOwner,Lines)==0x168);
struct TerrainMode { std::uint8_t Pad00[0x338]; void* Terrain; };
static_assert(offsetof(TerrainMode,Terrain)==0x338);
struct PathPoint { float Position[3],Direction[3]; std::uint32_t Flags; std::uint8_t Pad1C[0x14]; float Time; };
static_assert(sizeof(PathPoint)==0x34); static_assert(offsetof(PathPoint,Position)==0); static_assert(offsetof(PathPoint,Direction)==0xc); static_assert(offsetof(PathPoint,Flags)==0x18); static_assert(offsetof(PathPoint,Time)==0x30);
struct MovementPath { game_stl::Vector<PathPoint> Points; game_stl::Vector<std::uint32_t> Indices; std::uint32_t Mode; std::uint8_t Pad34[0x14]; };
static_assert(sizeof(MovementPath)==0x48); static_assert(offsetof(MovementPath,Points)==0); static_assert(offsetof(MovementPath,Indices)==0x18); static_assert(offsetof(MovementPath,Mode)==0x30);
struct MovementObject { std::uint8_t Pad00[0x78]; float Position[3]; std::uint8_t Pad84[8]; float Heading; float Orientation[3]; std::uint8_t Pad9C[0x1fc]; void* Type; };
static_assert(offsetof(MovementObject,Position)==0x78); static_assert(offsetof(MovementObject,Heading)==0x8c); static_assert(offsetof(MovementObject,Orientation)==0x90); static_assert(offsetof(MovementObject,Type)==0x298);
struct MovementOwner { std::uint8_t Pad00[0x28]; MovementObject* Object; };
static_assert(offsetof(MovementOwner,Object)==0x28);
struct MovementType { std::uint8_t Pad00[0x16dc]; std::uint32_t Kind; };
static_assert(offsetof(MovementType,Kind)==0x16dc);
void Configure_Debug_Line(DebugLine* line,void* scene,const float* start,const float* end,const float* color,const char* texture) {
    auto* old_scene=line->Scene;
    // Signatures from call sites 0x140416c82/d3a and 0x1405a1124/11da:
    // scene slots 6 remove / 5 add, RCX scene, RDX model, no return consumed.
    if(old_scene&&old_scene!=scene&&line->Model) Slot<void(*)(void*,void*)>(old_scene,6)(old_scene,line->Model);
    line->Scene=scene;
    if(leaf::Create_Line_SI(line->Line,start,end,texture,color,2.0f,nullptr,1)&&(!line->Active||old_scene!=line->Scene)) {
        line->Active=1;
        auto* storage=game_stl::Game_New(0x150); auto* model=storage?leaf::ModelClass_Construct_RO(storage):nullptr;
        if(line->Model!=model) {
            // Signature from call sites 0x140416d04/d16: RCX only, release/addref slots 1/0.
            if(line->Model) Slot<void(*)(void*)>(line->Model,1)(line->Model);
            line->Model=model; if(model) Slot<void(*)(void*)>(model,0)(model);
        }
        engine::graphics::Set_Model_Renderable(line->Model,nullptr);
        engine::graphics::Set_Model_Renderable(line->Model,line->Line);
        Slot<void(*)(void*,void*)>(line->Scene,5)(line->Scene,line->Model);
    }
}
void Append_Debug_Line(game_stl::Vector<std::uint64_t>& lines,DebugLine* line) {
    auto value=reinterpret_cast<std::uint64_t>(line);
    if(lines.Last==lines.End) leaf::Insert_Qword_Vector_TB(&lines,lines.Last,&value); else *lines.Last++=value;
}
DebugLine* New_Debug_Line() { auto* storage=game_stl::Game_New(0x20); return storage?static_cast<DebugLine*>(leaf::Construct_Line_Holder_OY(storage,0)):nullptr; }
}
namespace leaf {
void Draw_Debug_Cross_TS(void* self,const float* center) {
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x140416b77: RCX mode, RAX scene (slot 32).
    auto* scene=Slot<void*(*)(void*)>(mode,32)(mode);
    float color[4]; engine::graphics::Color_Constructor<void*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,255,0,255);
    const auto diameter=*reimpl::at<std::int32_t>(0x140a28b08); const auto half=diameter/2;
    float a[3]={center[0]-static_cast<float>(half),center[1],center[2]};
    float b[3]={a[0]+static_cast<float>(diameter),center[1],center[2]};
    float c[3]={center[0],center[1]-static_cast<float>(half),center[2]};
    float d[3]={center[0],c[1]+static_cast<float>(diameter),center[2]};
    auto& lines=static_cast<CrossOwner*>(self)->Lines;
    auto* first=New_Debug_Line(); auto* texture=engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str();
    Configure_Debug_Line(first,scene,a,b,color,texture); Append_Debug_Line(lines,first);
    auto* second=New_Debug_Line(); texture=engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str();
    Configure_Debug_Line(second,scene,c,d,color,texture); Append_Debug_Line(lines,second);

}
REIMPL_REPLACE(0x140416b40,leaf::Draw_Debug_Cross_TS);
void Draw_Debug_Path_TS(void* self,void* path) {
    auto* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return;
    // Signatures from call sites 0x1405a0d53/d7e: RCX mode, EAX mode id / RAX scene.
    if(Slot<std::int32_t(*)(void*)>(mode,28)(mode)!=1) return;
    auto* terrain=static_cast<TerrainMode*>(mode)->Terrain;
    auto* scene=Slot<void*(*)(void*)>(mode,32)(mode);
    float white[4],red[4];
    using ColorFn=void*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t);
    engine::graphics::Color_Constructor<ColorFn>(white,255,255,255,255); engine::graphics::Color_Constructor<ColorFn>(red,255,0,0,255);
    Clear_Path_Attachments_PN(self);
    auto* points=static_cast<game_stl::Vector<PathPoint>*>(path);
    for(std::uint32_t i=1;i<static_cast<std::uint32_t>(points->Last-points->First);++i) {
        float start[3]; std::memcpy(start,Get_Entry_Clamped(path,i-1),sizeof(start));
        auto* end=static_cast<const float*>(Get_Entry_Clamped(path,i));
        float dir[3]={end[0]-start[0],end[1]-start[1],end[2]-start[2]};
        float squared=(dir[0]*dir[0]+dir[1]*dir[1])+dir[2]*dir[2];
        if(squared>0.0f) {
            auto bits=std::bit_cast<std::int32_t>(squared); float inverse=std::bit_cast<float>(0x5f375a86-(bits>>1));
            const float half=squared*0.5f; inverse*=1.5f-(half*inverse)*inverse; inverse=(1.5f-(half*inverse)*inverse)*inverse;
            for(auto& coordinate:dir) coordinate*=inverse;
        }
        float dx=start[0]-end[0],dy=start[1]-end[1],dz=start[2]-end[2];
        const float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
        for(float distance=0.0f;distance<length;) {
            const float next=std::min(distance+20.0f,length);
            float a[3],b[3]; for(int j=0;j<3;++j) { a[j]=start[j]+dir[j]*distance; b[j]=start[j]+dir[j]*next; }
            a[2]=Terrain_Bilinear_Height_CE(terrain,a[0],a[1])+1.0f;
            b[2]=Terrain_Bilinear_Height_CE(terrain,b[0],b[1])+1.0f;
            auto* line=static_cast<DebugLine*>(game_stl::Game_New(0x20));
            if(line) {
                line->Line=nullptr; line->Model=nullptr; line->Active=0; line->Scene=nullptr;
                auto* storage=game_stl::Game_New(0x990); auto* object=storage?Construct_Line_Sub_NB(storage,0):nullptr;
                // Signatures from call sites 0x1405a10d1/10e2: RCX only; release/addref slots 1/0.
                if(line->Line!=object) { if(line->Line) Slot<void(*)(void*)>(line->Line,1)(line->Line); line->Line=object; if(object) Slot<void(*)(void*)>(object,0)(object); }
            }
            const auto* texture=engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str();
            Configure_Debug_Line(line,scene,a,b,white,texture); Append_Debug_Line(static_cast<PathDebugOwner*>(self)->Lines,line);
            distance=next;
        }
        float a[3]={start[0],start[1],start[2]}; a[2]=Terrain_Bilinear_Height_CE(terrain,a[0],a[1])+2.0f;
        auto* line=New_Debug_Line(); const auto* texture=engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str();
        float b[3]={a[0]+dir[0],a[1]+dir[1],a[2]+dir[2]};
        Configure_Debug_Line(line,scene,a,b,red,texture); Append_Debug_Line(static_cast<PathDebugOwner*>(self)->Lines,line);
    }

}
REIMPL_REPLACE(0x1405a0d20,leaf::Draw_Debug_Path_TS);
bool Turn_Along_Direction_TS(void* self,const float* direction) {
    float normalized[3]={direction[0],direction[1],0.0f};
    auto length=foundation::Square_Root((normalized[0]*normalized[0]+normalized[1]*normalized[1])+0.0f*0.0f);
    if(length>0.0f) { const float inverse=1.0f/length; for(auto& component:normalized) component*=inverse; }
    MovementPath path; Init_Default_Record(&path);
    auto* owner=static_cast<MovementOwner*>(self); float zero[3]={0,0,0}; leaf_h::Record52 record;
    auto append=[&](const float* dir) {
        auto* value=leaf_h::Construct_Record52(&record,reinterpret_cast<const std::uint32_t*>(owner->Object->Position),reinterpret_cast<const std::uint32_t*>(dir));
        if(path.Points.Last==path.Points.End) Insert_Record52_SZ(&path,path.Points.Last,value);
        else { leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(path.Points.Last),reinterpret_cast<leaf_h::ToolTipInfo*>(value)); ++path.Points.Last; }
    };
    append(zero); append(normalized);
    auto* first=reinterpret_cast<PathPoint*>(reinterpret_cast<LocomotorSubObject*>(&path)->Key_Or_Default(static_cast<std::uint32_t>(0)));
    auto* second=reinterpret_cast<PathPoint*>(reinterpret_cast<LocomotorSubObject*>(&path)->Key_Or_Default(static_cast<std::uint32_t>(1)));
    Set_Object_Position_Pair(owner->Object,owner->Object->Orientation);
    float angle=((3.1415927410125732f*2.0f)/360.0f)*owner->Object->Heading; // .rdata 0x1408007dc/d4/f4.
    const bool trig=(std::bit_cast<std::uint32_t>(angle)&0x7f800000U)>0x1d000000U;
    float sine=trig?foundation::Sine(angle):angle;
    float cosine=trig?foundation::Cosine(angle):1.0f;
    first->Direction[0]=cosine; first->Direction[1]=sine; first->Direction[2]=0; first->Flags=0;
    first->Time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    std::memcpy(second->Direction,normalized,sizeof(normalized)); second->Flags=0;
    float a[4],b[4],delta[4]; Direction_To_Euler_BV(a,zero,first->Direction); std::memset(zero,0,sizeof(zero)); Direction_To_Euler_BV(b,zero,second->Direction);
    Subtract_Euler_Once_CE(b,delta,a); angle=::Wrap_Degrees_180(delta[2]);
    float factor=1.0f; auto kind=static_cast<MovementType*>(owner->Object->Type)->Kind;
    if(kind==4) factor=*engine::config::Game_Constants_Field<float,0x14c0>(); else if(kind==2) factor=*engine::config::Game_Constants_Field<float,0x14c4>(); else if(kind==1||kind==0x20) factor=*engine::config::Game_Constants_Field<float,0x14c8>();
    float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(angle)));
    second->Time=(absolute/Scaled_Field_38C_By_Mode(owner->Object->Type))*factor+first->Time;
    path.Mode=5;
    // Signatures from call sites 0x14062592e/93f/94d: RCX self,
    // EDX=0 / RDX path / EDX=0; return values ignored, slots 40/50/41.
    Slot<void(*)(void*,std::uint32_t)>(self,40)(self,0); Slot<void(*)(void*,void*)>(self,50)(self,&path); Slot<void(*)(void*,std::uint32_t)>(self,41)(self,0);
    reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject(); return true;
}
REIMPL_REPLACE(0x140625620,leaf::Turn_Along_Direction_TS);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
namespace {
struct IconButton { std::uint8_t Pad00[0x10]; IconButton* Below; std::uint8_t Pad18[8]; IconButton* Right; };
static_assert(offsetof(IconButton,Below)==0x10); static_assert(offsetof(IconButton,Right)==0x20);
struct IconState { std::uint8_t Pad00[0x30]; std::uint8_t Refresh; std::uint8_t Pad31[2]; std::uint8_t Split; };
static_assert(offsetof(IconState,Refresh)==0x30); static_assert(offsetof(IconState,Split)==0x33);
struct IconObject { std::uint8_t Pad00[0x58]; std::int32_t Owner; std::uint8_t Pad5C[0x154]; IconState* State; };
static_assert(offsetof(IconObject,Owner)==0x58); static_assert(offsetof(IconObject,State)==0x1b0);
struct IconType { std::uint8_t Pad00[0x1820]; game_stl::String Texture; };
static_assert(offsetof(IconType,Texture)==0x1820);
struct IconRectangle { std::uint8_t Pad00[0x14]; float Width,Height; };
static_assert(offsetof(IconRectangle,Width)==0x14); static_assert(offsetof(IconRectangle,Height)==0x18);
}
namespace leaf {
void Configure_Object_Icon_TS(std::uintptr_t,void* button,void* object,void* type,std::int32_t quantity,std::uint8_t known,std::uint8_t big,std::uint8_t flag) {
    game_stl::String texture; Copy_String_Construct(&texture,&static_cast<IconType*>(type)->Texture);
    auto* links=static_cast<IconButton*>(button); auto* right=links->Right; auto* below=links->Below; auto* corner=right?right->Below:nullptr;
    float offset[3]={0,0,0};
    auto link=[](void* child,void* parent) { reimpl::original<void(*)(void*,void*)>(0x1403534a0)(child,parent); };
    // Signatures from call sites 0x14030963a/664/6db/73f/74b/757:
    // slot 79 RCX -> RAX; slot 70 RCX/RDX vector; slot 20 RCX/RDX name/R8D=0 -> AL;
    // slot 27 RCX/RDX name; slot 8 RCX/XMM1 scale; slot 76 RCX -> RAX rectangle.
    auto crop=[&](std::int32_t variant) {
        auto* record=reimpl::original<const char*(*)(void*,std::int32_t)>(0x14034c5e0)(button,variant);
        auto* quad=Slot<void*(*)(void*)>(button,79)(button); Set_Quad_Texture_KY(quad,record,nullptr,1.0f);
    };
    auto set_texture=[&](const char* name) { return Slot<bool(*)(void*,const char*,std::uint32_t)>(button,20)(button,name,0); };
    link(button,nullptr); crop(0); Slot<void(*)(void*,const float*)>(button,70)(button,offset);
    if(texture.Size==0) set_texture("i_button_temporary.tga");
    else if(!known) set_texture("i_button_unknown.tga");
    else {
        if(big) { const auto enlarged=std::string("big_")+texture.c_str(); if(!set_texture(enlarged.c_str())) set_texture(texture.c_str()); }
        else set_texture(texture.c_str());
        auto* stealth=static_cast<std::uint8_t>(Get_Object_Gate(object))?"i_icon_stealth.tga":nullptr;
        Slot<void(*)(void*,const char*)>(button,27)(button,stealth);
        Slot<void(*)(void*,float)>(button,8)(button,1.0f);
        auto* rectangle=Slot<IconRectangle*(*)(void*)>(button,76)(button); bool split=false;
        auto* obj=static_cast<IconObject*>(object);
        if(rectangle->Width>=52.0f) {
            if(flag||!obj->State||!obj->State->Split) Slot<void(*)(void*,float)>(button,8)(button,0.5f);
            else { offset[0]=22.0f; if(right) link(right,button); crop(2); split=true; }
        }
        if((split||!flag)&&obj->State&&obj->State->Split&&rectangle->Height>=52.0f) {
            offset[1]=-22.0f; if(below) link(below,button);
            if(split&&corner) link(corner,button); crop(split?3:1);
        }
        Slot<void(*)(void*,const float*)>(button,70)(button,offset);
    }
    auto* obj=static_cast<IconObject*>(object);
    // Signature from call site 0x1403098b5: RCX only, slot 35, ignored return.
    if(obj->State&&obj->State->Refresh) { Slot<void(*)(void*)>(button,35)(button); if(obj->State) obj->State->Refresh=0; }
    const auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>()); const bool other=obj->Owner!=owner;
    // Signatures from call sites 0x1403098e5/8f1/92a/943/9bb/a0a:
    // slots 15/16 RCX/EDX boolean, 61 RCX/EDX count, 41 RCX/RDX string/R8B/R9D, 44 RCX/EDX=3.
    Slot<void(*)(void*,std::uint32_t)>(button,15)(button,0); Slot<void(*)(void*,std::uint32_t)>(button,16)(button,other);
    if(!known) { Set_Pointer_Slot_RX(button,nullptr,0); object=reinterpret_cast<void*>(1); }
    Set_Pointer_Slot_RX(button,object,known?0:1);
    Slot<void(*)(void*,std::int32_t)>(button,61)(button,quantity);
    if(quantity<2) Slot<void(*)(void*,const void*,std::uint8_t,std::uint32_t)>(button,41)(button,nullptr,1,0);
    else {
        wchar_t number[8]; Format_Wide_Counted_IY(number,6,L"x%d",quantity);
        game_stl::WString text{}; text.Capacity=7; Assign_Wide_Text_TC(&text,number,std::wcslen(number));
        Slot<void(*)(void*,const void*,std::uint8_t,std::uint32_t)>(button,41)(button,&text,1,0); game_stl::Tidy(&text);
    }
    Slot<void(*)(void*,std::uint32_t)>(button,44)(button,3); game_stl::Tidy(&texture);
}
REIMPL_REPLACE(0x1403095c0,leaf::Configure_Object_Icon_TS);
}

#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
namespace {
struct PathCursor {
    game_stl::Vector<std::uint64_t> Distances; MovementPath Path;
    std::int32_t Segment; float Distance; std::uint32_t Flags; std::uint8_t AtEnd,Other; std::uint8_t Pad6E[2];
};
static_assert(sizeof(PathCursor)==0x70); static_assert(offsetof(PathCursor,Distances)==0); static_assert(offsetof(PathCursor,Path)==0x18); static_assert(offsetof(PathCursor,Segment)==0x60);
struct WidthOwner { std::uint8_t Pad00[0x58]; MovementPath Path; std::uint8_t PadA0[0x124]; std::uint32_t Mask; };
static_assert(offsetof(WidthOwner,Path)==0x58); static_assert(offsetof(WidthOwner,Mask)==0x1c4);
// The owner's byte +0x9c is the final byte flag in its MovementPath.
struct WidthFlags { std::uint8_t Pad00[0x9c]; std::uint8_t Uniform; };
static_assert(offsetof(WidthFlags,Uniform)==0x9c);
struct WidthPair { float Left,Right; };
static_assert(sizeof(WidthPair)==8); static_assert(offsetof(WidthPair,Left)==0); static_assert(offsetof(WidthPair,Right)==4);
bool Cursor_End(PathCursor& cursor) { return leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(&cursor)); }
void Destroy_Cursor(PathCursor& cursor) { reinterpret_cast<LocomotorSubObject*>(&cursor.Path)->~LocomotorSubObject(); if(cursor.Distances.First) game_stl::Free_Storage(&cursor.Distances); }
void* Width_Pathfinder() {
    auto* finder=engine::modes::Land_Pathfinder();
    return finder;
}
void Normalize_Corner(float* vector,bool reverse_sum) {
    const float squared=(reverse_sum?vector[1]*vector[1]+vector[0]*vector[0]:vector[0]*vector[0]+vector[1]*vector[1])+vector[2]*vector[2];
    if(squared>0) {
        float inverse=std::bit_cast<float>(0x5f375a86-(std::bit_cast<std::int32_t>(squared)>>1)); const float half=squared*0.5f;
        inverse*=1.5f-(half*inverse)*inverse; inverse=(1.5f-(half*inverse)*inverse)*inverse;
        for(int j=0;j<3;++j) vector[j]*=inverse;
    }
}
}
namespace leaf {
std::uint32_t Compute_Path_Widths_TS(void* self,void* output) {
    auto* s=static_cast<WidthOwner*>(self); auto& widths=*static_cast<game_stl::Vector<WidthPair>*>(output);
    const float radius=(Formation_Radius_QK(self)*20.0f)*0.5f; // .rdata 0x1408007e8/c0.
    PathCursor cursor; leaf::Construct_Path_Cursor_T(&cursor,&s->Path);
    bool carry=false; float previous_left=0,previous_right=0;
    if(widths.Last!=widths.First) widths.Last=widths.First;
    auto append=[&](float left,float right) { WidthPair pair{left,right}; if(widths.Last==widths.End) Insert_Double_SY(&widths,widths.Last,&pair); else *widths.Last++=pair; };
    if(static_cast<WidthFlags*>(self)->Uniform&&!Cursor_End(cursor)) {
        do { append(radius,radius); Advance_Path_Distance_CD(&cursor,engine::pathfinding::Path_Sample_Interval()); } while(!Cursor_End(cursor));
    }
    auto trace=[&](PathCursor& source,bool left,float& distance) {
        float position[3]={0,0,0},direction[3]={0,0,0};
        if(!Get_Path_Position_And_Direction_CD(&source,position,direction)) return false;
        float normal[3]={-direction[1],direction[0],0}; Normalize_Vector3_Fast_BP(normal);
        float target[3]; for(int j=0;j<3;++j) target[j]=left?position[j]+normal[j]*radius:position[j]-normal[j]*radius;
        auto* finder=reimpl::original<void*(*)()>(0x1403b7cb0)();
        if(reimpl::original<bool(*)(void*,const float*,const float*,std::uint32_t,float*)>(0x1405a4c10)(finder,position,target,s->Mask,&distance)) distance=radius;
        return true;
    };
    auto refine=[&](bool left,float& distance) {
        if(!(radius>distance)) return;
        PathCursor scan; reimpl::original<void*(*)(void*,const void*)>(0x1405c45d0)(&scan,&cursor);
        reimpl::original<void(*)(void*,float)>(0x1405c4930)(&scan,engine::pathfinding::Path_Sample_Interval());
        float sampled=0;
        for(std::uint32_t i=0;i<4;++i) {
            if(Cursor_End(scan)) break;
            if(trace(scan,left,sampled)) {
                if(!(sampled>distance)) distance=sampled;
                Advance_Path_Distance_CD(&scan,(engine::pathfinding::Path_Sample_Interval()*2.0f)/4.0f);
            }
        }
        Destroy_Cursor(scan);
    };
    while(!Cursor_End(cursor)) {
        float left=0,right=0;
        if(!trace(cursor,true,left)) { Destroy_Cursor(cursor); return 0; }
        refine(true,left);
        if(!trace(cursor,false,right)) { Destroy_Cursor(cursor); return 0; }
        refine(false,right);
        if(carry) { if(!(previous_left>left)) left=previous_left; if(!(previous_right>right)) right=previous_right; }
        carry=false; previous_left=left; previous_right=right;
        float corner_left=left,corner_right=right;
        auto segment=cursor.Segment; Advance_Path_Distance_CD(&cursor,engine::pathfinding::Path_Sample_Interval()); const auto next=cursor.Segment;
        if(segment!=next&&!Cursor_End(cursor)) {
            carry=true;
            do {
                float before[3],after[3]; Get_Path_Segment_Delta(&cursor,static_cast<std::uint32_t>(segment),before); ++segment; before[2]=0;
                Get_Path_Segment_Delta(&cursor,static_cast<std::uint32_t>(segment),after); after[2]=0;
                float position[3]; std::memcpy(position,Get_Entry_Clamped(&cursor.Path,static_cast<std::uint32_t>(next)),sizeof(position));
                Normalize_Corner(before,true); Normalize_Corner(after,false);
                const float dot=(after[0]*before[0]+after[1]*before[1])+after[2]*before[2];
                const float clamped=(-1.0f>dot)?-1.0f:(1.0f<dot?1.0f:dot); // MINSS selects dot when unordered.
                const float angle=reimpl::original<float(*)(float)>(0x1407823c8)(clamped);
                const float cross=after[1]*before[0]-after[0]*before[1]; const float sign=0.0f>cross?-1.0f:1.0f;
                // CVTSS2SD, ADDSD 1.0, CVTTSD2SI RDI; loop uses EDI.
                const auto raw=static_cast<std::int64_t>(static_cast<double>((angle*radius)/(engine::pathfinding::Path_Sample_Interval()/4.0f))+1.0);
                const auto count=static_cast<std::uint32_t>(raw); const float turn=sign*angle; const float z_offset=radius*0.0f;
                for(std::uint32_t i=0;i<count;++i) {
                    float theta=(static_cast<float>(i)*turn)/static_cast<float>(count); float cosine=1;
                    if((std::bit_cast<std::uint32_t>(theta)&0x7f800000U)>0x1d000000U) cosine=foundation::Cosine(theta);
                    float sine=theta;
                    if((std::bit_cast<std::uint32_t>(theta)&0x7f800000U)>0x1d000000U) sine=foundation::Sine(theta);
                    const float nx=(-before[1])*cosine-before[0]*sine; const float ny=(-before[1])*sine+before[0]*cosine;
                    float target[3]={position[0]+nx*radius,position[1]+ny*radius,position[2]+z_offset}; float distance=0;
                    auto* finder=Width_Pathfinder(); reimpl::original<bool(*)(void*,const float*,const float*,std::uint32_t,float*)>(0x1405a4c10)(finder,position,target,s->Mask,&distance);
                    if(!(distance>corner_left)) corner_left=distance;
                    target[0]=position[0]-nx*radius; target[1]=position[1]-ny*radius; target[2]=position[2]-z_offset; distance=0;
                    finder=Width_Pathfinder(); reimpl::original<bool(*)(void*,const float*,const float*,std::uint32_t,float*)>(0x1405a4c10)(finder,position,target,s->Mask,&distance);
                    if(!(distance>corner_right)) corner_right=distance;
                    previous_right=corner_right;
                }
            } while(segment!=next);
            previous_left=corner_left;
        }
        if(!(previous_left>left)) left=previous_left; if(!(previous_right>right)) right=previous_right;
        append(left,right);
    }
    Destroy_Cursor(cursor); return 1;
}
REIMPL_REPLACE(0x1404138b0,leaf::Compute_Path_Widths_TS);
}

#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <Windows.h>
namespace {
struct ProductionChoices { std::uint8_t Pad00[0x158]; void** First; std::int32_t FirstCount; std::uint8_t Pad164[0xc]; void** Second; std::int32_t SecondCount; };
static_assert(offsetof(ProductionChoices,First)==0x158); static_assert(offsetof(ProductionChoices,FirstCount)==0x160); static_assert(offsetof(ProductionChoices,Second)==0x170); static_assert(offsetof(ProductionChoices,SecondCount)==0x178);
struct ProductionPlanet { std::uint8_t Pad00[0xb8]; ProductionChoices* Choices; };
static_assert(offsetof(ProductionPlanet,Choices)==0xb8);
struct ProductionScreen { std::uint8_t Pad00[0x2b08]; std::uint8_t Enabled; std::uint8_t Pad2B09[7]; std::uint32_t TargetId; std::uint8_t Pad2B14[4]; ProductionPlanet* Planet; };
static_assert(offsetof(ProductionScreen,Enabled)==0x2b08); static_assert(offsetof(ProductionScreen,TargetId)==0x2b10); static_assert(offsetof(ProductionScreen,Planet)==0x2b18);
struct ProductionPlayer { std::uint8_t Pad00[0x70]; float Credits; std::uint8_t Pad74[0x3d5]; std::uint8_t Alternate; };
static_assert(offsetof(ProductionPlayer,Credits)==0x70); static_assert(offsetof(ProductionPlayer,Alternate)==0x449);
struct ProductionType { std::uint8_t Pad00[0x140]; game_stl::WString Name; std::uint8_t Pad160[0x710]; std::int32_t Cost,AlternateCost; std::uint8_t Pad878[0xfa8]; game_stl::String Texture; };
static_assert(offsetof(ProductionType,Name)==0x140); static_assert(offsetof(ProductionType,Cost)==0x870); static_assert(offsetof(ProductionType,AlternateCost)==0x874); static_assert(offsetof(ProductionType,Texture)==0x1820);
struct ProductionTarget { std::uint8_t Pad00[0x100]; std::uint8_t* Manager; };
static_assert(offsetof(ProductionTarget,Manager)==0x100);
struct WrappedNames { void* Vtable; game_stl::WString* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(WrappedNames)==0x18); static_assert(offsetof(WrappedNames,Data)==8); static_assert(offsetof(WrappedNames,Count)==0x10); static_assert(offsetof(WrappedNames,Capacity)==0x14);
void* Production_Widget(std::int32_t id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
}
namespace leaf {
void Refresh_Production_Choices_TS(void* self) {
    auto* s=static_cast<ProductionScreen*>(self); if(!s->Enabled||!Production_Widget(0x355)) return;
    auto* choices=s->Planet->Choices;
    auto* player=static_cast<ProductionPlayer*>(Current_Pointer(::players::Primary_Field<void>()));
    const auto total=choices->FirstCount+choices->SecondCount; const auto credits=static_cast<std::int32_t>(player->Credits+0.5f);
    const auto alternate=static_cast<ProductionPlayer*>(Current_Pointer(::players::Primary_Field<void>()))->Alternate;
    std::int32_t removed=0;
    // Signatures from call sites 0x1403e726f/727d/72b4/72d0/72f9:
    // slots 20 RCX/RDX texture/R8D=0, 15 RCX/EDX hidden,
    // 8 RCX/XMM1 scale (RDX vtable scratch), 16 RCX/DL disabled, 2 RCX/RDX color.
    auto hidden=[](void* widget,std::uint8_t value) { Slot<void(*)(void*,std::uint8_t)>(widget,15)(widget,value); };
    auto disabled=[](void* widget,std::uint8_t value) { Slot<void(*)(void*,std::uint8_t)>(widget,16)(widget,value); };
    auto texture=[](void* widget,const char* name) { Slot<void(*)(void*,const char*,std::uint32_t)>(widget,20)(widget,name,0); };
    // Signature from call sites 0x1403e73a8/7532/755f/77c4/77d9: slot 41,
    // RCX widget/RDX wide string/R8B first line/R9D zero.
    auto text=[](void* widget,const void* value,std::uint8_t first) { Slot<void(*)(void*,const void*,std::uint8_t,std::uint32_t)>(widget,41)(widget,value,first,0); };
    // Signature from call sites 0x1403e73fb/7427/7589/759c/75ba: slot 37,
    // RCX, DL/R8D/R9B colors, stack alpha byte/line byte.
    auto color=[](void* widget,std::uint8_t r,std::uint32_t g,std::uint8_t b,std::uint8_t line) {
        Slot<void(*)(void*,std::uint8_t,std::uint32_t,std::uint8_t,std::uint8_t,std::uint8_t)>(widget,37)(widget,r,g,b,255,line);
    };
    for(std::int32_t i=0;i<total;++i) {
        const auto index=i-removed; auto* button=Production_Widget(index+0x35b);
        auto* object=i<choices->FirstCount?choices->First[i]:choices->Second[i-choices->FirstCount];
        auto* type=static_cast<ProductionType*>(static_cast<ObjectTypeOwner*>(object)->Type);
        const auto base=alternate?type->AlternateCost:type->Cost;
        if(base<1) { ++removed; continue; }
        std::int32_t cost=base;
        if(!alternate) {
            cost=0;
            if(s->TargetId!=0x3fffff&&s->Planet) {
                auto* mode=static_cast<ModeOwner*>(*engine::modes::Manager_Field<void*,0x38>());
                auto* target=static_cast<ProductionTarget*>(collision::Find_Object_By_Id(mode->Object,s->TargetId));
                if(target&&target->Manager) {
                    for(std::int32_t j=0;j<*engine::config::Game_Constants_Field<std::int32_t,0x1018>();++j) {
                        auto* names=*engine::config::Game_Constants_Field<game_stl::String*,0x1010>();
                        auto* rule=Find_Named_Object_In_Manager(target->Manager+8,names[j].c_str());
                        if(rule) { cost=reimpl::original<std::int32_t(*)(void*,void*,void*,void*)>(0x1405b1cc0)(rule,target,object,s->Planet); break; }
                    }
                }
            }
        }
        game_stl::String icon; Copy_String_Construct(&icon,&type->Texture);
        texture(button,icon.Size?icon.c_str():"i_button_temporary.tga"); hidden(button,0);
        Set_Pointer_Slot_RX(button,object,0); Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(~std::uintptr_t{0}),1);
        auto* dimensions=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(button));
        Slot<void(*)(void*,float)>(button,8)(button,dimensions[1]);
        const bool affordable=credits>=cost; disabled(button,static_cast<std::uint8_t>(!affordable));
        float tint[4]; const std::uint32_t component=affordable?255U:128U;
        engine::graphics::Color_Constructor<void*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(tint,component,component,component,255);
        Slot<void(*)(void*,const float*)>(button,2)(button,tint);
        auto* price_widget=Production_Widget(index+0x365);
        game_stl::WString price{}; price.Capacity=7; wchar_t buffer[40]; Format_Wide_Counted_IY(buffer,16,L"$ %d",cost);
        Assign_Wide_Text_TC(&price,buffer,std::wcslen(buffer)); text(price_widget,&price,1); hidden(price_widget,0); disabled(price_widget,0); texture(price_widget,nullptr);
        if(!affordable) color(price_widget,192,192,192,1); else if(cost>base) color(price_widget,240,0,0,1); else color(price_widget,255,255,255,1);
        Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>(cost)),2);
        auto* name_widget=Production_Widget(index+0x36f);
        WrappedNames lines{}; reimpl::use_original_vtable(&lines,0x1407ff8e0); // RTTI DynamicVectorClass<std::wstring>.
        dimensions=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(name_widget)); const float width=dimensions[0],height=dimensions[1];
        game_stl::WString name{};
        name.Size=type->Name.Size;
        if(name.Size<8) { std::memcpy(name.Buffer,type->Name.c_str(),16); name.Capacity=7; }
        else {
            name.Capacity=std::min(name.Size|7ULL,0x7ffffffffffffffeULL);
            name.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&name,name.Capacity+1));
            std::memmove(name.Pointer,type->Name.c_str(),static_cast<std::size_t>(name.Size*2+2));
        }
        // Signature from call site 0x1403e751b: slot 57, RCX widget/RDX string,
        // XMM2 width/R9D truncated height/stack output vector. R8 is volatile scratch.
        Slot<void(*)(void*,const void*,float,std::int32_t,void*)>(name_widget,57)(name_widget,&name,width,static_cast<std::int32_t>(height),&lines);
        text(name_widget,lines.Data,1); text(name_widget,lines.Count>1?lines.Data+1:nullptr,0);
        const std::uint8_t value=affordable?255:192; color(name_widget,value,value,value,1); color(name_widget,value,value,value,0);
        game_stl::Tidy(&name); reimpl::use_original_vtable(&lines,0x1407ff8e0);
        if(lines.Data) { if(lines.Capacity&0x80000000U) HeapFree(GetProcessHeap(),0,lines.Data); else Delete_WStrings_KO(lines.Data,3); lines.Data=nullptr; lines.Count=0; lines.Capacity&=0x80000000U; }
        game_stl::Tidy(&price); game_stl::Tidy(&icon);
    }
    auto available=Owned_Named_Category_Count(0x35b);
    for(std::int32_t i=total-removed;i<available;++i) {
        auto* button=Production_Widget(i+0x35b); if(!button) continue;
        disabled(button,1); Set_Pointer_Slot_RX(button,nullptr,0); Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(~std::uintptr_t{0}),0); hidden(button,1);
        auto* price=Production_Widget(i+0x365); if(!price) continue; hidden(price,1);
        auto* name=Production_Widget(i+0x36f); if(name) { text(name,nullptr,1); text(name,nullptr,0); }
    }
}
REIMPL_REPLACE(0x1403e6ff0,leaf::Refresh_Production_Choices_TS);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65ba10(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Query_Production_Time_TS(self,context,const_cast<double*>(output)))!=0;}
}
