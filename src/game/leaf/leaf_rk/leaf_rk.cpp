#include "game/ui/audio_options.hpp"
#include "game/ui/audio_options_text.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_frame.hpp"
#include "game/render/renderable_mesh.hpp"
#include "game/render/render_features.hpp"
#include "game/render/render_statistics.hpp"
// leaf_rk: original names unknown except RTTI class names. Layouts follow disassembly.
#include "core/hook.hpp"
#include "game/leaf/leaf_rk/leaf_api_rk.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/anim/animation_math.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <cstring>
#include <immintrin.h>

namespace {
using String=game_stl::String;
template<class T> using Vector=game_stl::Vector<T>;
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct Link { std::uint8_t Pad[0x28]; Link* Next; };
FIELD(Link,Next,0x28);
struct HashOwner { std::uint8_t Pad[0x40]; Link* Context; void* Third; };
FIELD(HashOwner,Context,0x40); FIELD(HashOwner,Third,0x48);
// alD3dTerrainRender: model at +8, inverse matrix prefix at +d8.
struct TerrainNode { void* Unused; TerrainNode* Next; void* Unused10; void* Spline; };
FIELD(TerrainNode,Next,8); FIELD(TerrainNode,Spline,0x18);
struct TerrainModel { std::uint8_t Pad[0x1c8]; TerrainNode* Head; std::uint8_t Pad1[0x18]; std::uint32_t Count; std::uint32_t Pad2; std::int32_t Index; std::uint32_t Pad3; TerrainNode* Cursor; };
FIELD(TerrainModel,Head,0x1c8); FIELD(TerrainModel,Count,0x1e8); FIELD(TerrainModel,Index,0x1f0); FIELD(TerrainModel,Cursor,0x1f8);
struct SplineTimes { std::uint8_t Pad[0xc8]; std::uint32_t* Begin; std::uint32_t* End; };
FIELD(SplineTimes,Begin,0xc8); FIELD(SplineTimes,End,0xd0);
struct TerrainRender { void* Vtable; TerrainModel* Model; std::uint8_t Pad[0xc8]; float InversePrefix[8]; };
FIELD(TerrainRender,Model,8); FIELD(TerrainRender,InversePrefix,0xd8);
struct Story { std::uint8_t Pad[0x18]; String Name; std::uint8_t Pad38[0x17]; std::uint8_t Empty; std::uint8_t Pad50[0x310]; Vector<String> Planets; Vector<std::uint32_t> First; Vector<std::uint32_t> Second; std::uint32_t Value; };
FIELD(Story,Name,0x18); FIELD(Story,Empty,0x4f); FIELD(Story,Planets,0x360); FIELD(Story,First,0x378); FIELD(Story,Second,0x390); FIELD(Story,Value,0x3a8);
// AILearningSystem linked maps: node payload has name pointer, identity, history.
struct History { std::uint8_t State; std::uint8_t Pad[3]; std::int32_t Frame; };
FIELD(History,State,0); FIELD(History,Frame,4); static_assert(sizeof(History)==8);
struct LearningNode { LearningNode* Next; LearningNode* Prev; void* Key; std::uint64_t Identity; History* Begin; History* End; History* Capacity; };
FIELD(LearningNode,Next,0); FIELD(LearningNode,Key,0x10); FIELD(LearningNode,Identity,0x18); FIELD(LearningNode,Begin,0x20); FIELD(LearningNode,End,0x28);
struct LearningMap { std::uint8_t Pad[0x18]; LearningNode* Head; std::uint32_t Count; std::uint8_t Rest[0x1c]; };
FIELD(LearningMap,Head,0x18); FIELD(LearningMap,Count,0x20); static_assert(sizeof(LearningMap)==0x40);
#pragma pack(push,4)
struct LearningFinalNode { LearningFinalNode* Next; LearningFinalNode* Prev; std::uint32_t Key; std::uint64_t Value; };
#pragma pack(pop)
FIELD(LearningFinalNode,Next,0); FIELD(LearningFinalNode,Key,0x10); FIELD(LearningFinalNode,Value,0x14);
struct Learning { std::uint8_t Pad[0x38]; LearningMap Objects; LearningMap ObjectValues; LearningMap Names; LearningMap NameValues; LearningMap ObjectHistory; LearningMap NameHistory; LearningMap OtherHistory; std::uint8_t Pad1f8[0x10]; void* FinalVtable; LearningFinalNode* FinalHead; };
FIELD(Learning,Objects,0x38); FIELD(Learning,ObjectValues,0x78); FIELD(Learning,Names,0xb8); FIELD(Learning,NameValues,0xf8); FIELD(Learning,ObjectHistory,0x138); FIELD(Learning,NameHistory,0x178); FIELD(Learning,OtherHistory,0x1b8); FIELD(Learning,FinalVtable,0x208); FIELD(Learning,FinalHead,0x210);
struct ObjectName { std::uint8_t Pad[0x40]; String Name; }; FIELD(ObjectName,Name,0x40);
// alMeshRender pass descriptors and render context.
struct Pass { std::uint8_t Pad[0x20]; std::int32_t Kind; std::int32_t Group; }; FIELD(Pass,Kind,0x20); FIELD(Pass,Group,0x24);
struct MeshPass { std::uintptr_t Mesh; Pass* Descriptor; }; FIELD(MeshPass,Mesh,0); FIELD(MeshPass,Descriptor,8); static_assert(sizeof(MeshPass)==0x10);
struct Renderable { std::uint8_t Pad[0x30]; std::uint8_t Flags; std::int8_t Statistics; std::uint8_t Pad32[0x66]; float Transform[12]; std::uint8_t Padc8[0x28]; MeshPass* Passes; std::int32_t Count; }; FIELD(Renderable,Flags,0x30); FIELD(Renderable,Statistics,0x31); FIELD(Renderable,Transform,0x98); FIELD(Renderable,Passes,0xf0); FIELD(Renderable,Count,0xf8);
struct ContextPass { std::uint8_t Pad[0x20]; std::uint32_t Mask; std::uint32_t Pad24; Pass* Descriptor; }; FIELD(ContextPass,Mask,0x20); FIELD(ContextPass,Descriptor,0x28);
struct RenderContext { std::uint8_t Pad[0x14]; std::uint32_t Mask; std::uint8_t Pad18[0x1b0]; ContextPass* Passes[16]; std::int32_t Count; std::uint8_t Pad24c[0x6c08c]; std::uint32_t Values[4]; }; FIELD(RenderContext,Mask,0x14); FIELD(RenderContext,Passes,0x1c8); FIELD(RenderContext,Count,0x248); FIELD(RenderContext,Values,0x6c2d8);
struct MeshTask { std::uint8_t Pad[0x3c]; std::uint32_t Values[4]; }; FIELD(MeshTask,Values,0x3c);
struct RenderStatistics { float Value; std::uint8_t Pad[0x2c]; }; FIELD(RenderStatistics,Value,0); static_assert(sizeof(RenderStatistics)==0x30);
String Make_Control_Name(std::uintptr_t text,std::uint64_t size,std::uint64_t capacity) {
    String name; name.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1)); name.Size=size; name.Capacity=capacity;
    std::memcpy(name.Pointer,(engine::ui::Audio_Options_Text(text)?engine::ui::Audio_Options_Text(text):reimpl::at<const char>(text)),static_cast<std::size_t>(size+1)); return name;
}
void Free_String_Buffer(String& text) { if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1); }
void Prune_History(LearningMap& map) {
    for(auto* node=map.Head->Next;node!=map.Head;node=node->Next) {
        auto* begin=node->Begin; auto* end=node->End;
        for(auto* it=begin;it!=end;++it) {
            if(it->Frame>0 && it->Frame>*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()) {
                if(it!=begin) { auto* out=begin; for(;it!=end;++it,++out) { out->State=it->State; out->Frame=it->Frame; } node->End=out; }
                break;
            }
            if(it==end-1) { if(end!=begin) node->End=begin; break; }
        }
    }
}
}
namespace leaf {
std::uint32_t Update_Linked_Context_Hash_RK(void* self,void* second) {
    auto* owner=static_cast<HashOwner*>(self);
    return Update_Context_Hash_RI(owner->Context->Next->Next->Next,second,owner->Third);
}
REIMPL_REPLACE(0x1404e0160,leaf::Update_Linked_Context_Hash_RK);
std::uintptr_t alD3dTerrainRender_Update_RK(void* self,float elapsed) {return engine::graphics::Update_Terrain_Renderer_Frame(self,elapsed);}
REIMPL_REPLACE(0x14018ec30,leaf::alD3dTerrainRender_Update_RK);
void Hide_Audio_Technology_Controls_RK() {
    for(int action=0;action<4;++action) {
        String name=Make_Control_Name(action==3?0x1408046b0:0x140804688,action==3?0x1c:0x20,action==3?0x1f:0x2f);
        auto* manager=engine::ui::Primary_GUI_Field<std::uint8_t,0>(); const auto id=engine::ui::Audio_Options().Id;
        const auto* text=reinterpret_cast<const std::string*>(&name);
        if(action==0) statics::Dialog_Control_Action<0x1401e94d0>(manager,id,text);
        else if(action==1) Invoke_Named_Control_Slot12_RD(manager,id,text);
        else Set_Gadget_Visible_NY(manager,id,text,0);
        Free_String_Buffer(name);
    }
}
REIMPL_REPLACE(0x140082630,leaf::Hide_Audio_Technology_Controls_RK);
void Set_Audio_Sliders_Disabled_RK(std::uint8_t disabled) {
    constexpr std::uintptr_t texts[]={0x1408045a8,0x1408045c8,0x1408045e8,0x140804608};
    constexpr std::uint64_t lengths[]={0x18,0x1f,0x18,0x17};
    for(int i=0;i<4;++i) {
        String name=Make_Control_Name(texts[i],lengths[i],0x1f); auto* manager=engine::ui::Primary_GUI_Field<void,0>(); auto id=engine::ui::Audio_Options().Id;
        if(disabled) Named_Control_Slot11_RA(manager,id,reinterpret_cast<const std::string*>(&name));
        else Invoke_Named_Control_Slot12_RD(manager,id,reinterpret_cast<const std::string*>(&name));
        Free_String_Buffer(name);
    }
}
REIMPL_REPLACE(0x140082890,leaf::Set_Audio_Sliders_Disabled_RK);
std::uint8_t StoryEvent_Planets_Save_RK(void* self,void* output) {
    auto* story=static_cast<Story*>(self); auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(writer->Begin_Chunk(0x19))&1; ok&=StoryEventClass_Save(self,output); ok&=static_cast<std::uint8_t>(writer->End_Chunk()); ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x1a));
    auto writeVector=[&](Vector<std::uint32_t>& values,std::uint8_t tag) { for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(values.Last-values.First);++i) { ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(tag)); ok&=static_cast<std::uint8_t>(writer->Write(values.First+i,4,nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); } };
    writeVector(story->First,0x1f); writeVector(story->Second,0x26);
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(story->Planets.Last-story->Planets.First);++i) { ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0x25)); ok&=static_cast<std::uint8_t>(writer->Write_String(story->Planets.First[i].c_str(),nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); }
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0x27)); ok&=static_cast<std::uint8_t>(writer->Write(&story->Value,4,nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); ok&=static_cast<std::uint8_t>(writer->End_Chunk()); return ok;
}
REIMPL_REPLACE(0x140463a60,leaf::StoryEvent_Planets_Save_RK);
void* AILearningSystem_Service_RK(void* self) {
    auto* object=static_cast<Learning*>(self); ServicedAISystemClass_Schedule_MM(self);
    Prune_History(object->ObjectHistory); Prune_History(object->NameHistory); Prune_History(object->OtherHistory);
    return object->OtherHistory.Head; // RAX is the final list sentinel on every exit.
}
REIMPL_REPLACE(0x14058b410,leaf::AILearningSystem_Service_RK);
void alMeshRender_Queue_RK(void* self,void* context){engine::graphics::Queue_Renderable_Mesh(self,context);}
void StoryEvent_Remove_Planet_RK(void* self,const void* name) {
    auto* story=static_cast<Story*>(self); const auto* key=static_cast<const String*>(name);
    for(auto* it=story->Planets.First;it!=story->Planets.Last;++it) {
        String copy; copy.Size=it->Size;
        if(copy.Size<16) { std::memcpy(copy.Buffer,it->c_str(),16); copy.Capacity=15; }
        else { copy.Capacity=copy.Size|15; if(copy.Capacity>0x7fffffffffffffffULL) copy.Capacity=0x7fffffffffffffffULL; copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity+1)); std::memmove(copy.Pointer,it->c_str(),static_cast<std::size_t>(copy.Size+1)); }
        if(copy.Size==key->Size && std::memcmp(copy.c_str(),key->c_str(),static_cast<std::size_t>(copy.Size))==0) {
            Story_Log_Printf_NL("EVENT %s, removing planet %s\015\012",story->Name.c_str(),key->c_str());
            for(auto* source=it+1;source!=story->Planets.Last;++source) { auto* dest=source-1; Free_String_Buffer(*dest); std::memcpy(dest,source,0x20); game_stl::Construct_Empty(source); }
            game_stl::Tidy(story->Planets.Last-1); --story->Planets.Last;
            if(story->Planets.First==story->Planets.Last) { story->Empty=1; Free_String_Buffer(copy); return; }
        }
        Free_String_Buffer(copy);
    }
}
REIMPL_REPLACE(0x14045d4e0,leaf::StoryEvent_Remove_Planet_RK);
}

namespace {
struct IconOwner { std::uint8_t Pad[0x39c]; float BlinkPeriod; std::uint8_t Pad3a0[0x41]; std::uint8_t Flags; std::uint8_t Pad3e2; std::uint8_t BlinkFlags; };
FIELD(IconOwner,BlinkPeriod,0x39c); FIELD(IconOwner,Flags,0x3e1); FIELD(IconOwner,BlinkFlags,0x3e3);
struct IconParent { std::uint8_t Pad[0xc8]; void* Hierarchy; }; FIELD(IconParent,Hierarchy,0xc8);
struct IconRenderRecord { std::uint8_t Prefix[8]; float Position[3]; std::uint8_t Rest[0x3c]; }; FIELD(IconRenderRecord,Position,8); static_assert(sizeof(IconRenderRecord)==0x50);
struct MainIconRecord { std::uint8_t Prefix[8]; float Position[3]; std::uint8_t Pad14[0x25]; std::uint8_t Color[3]; std::uint32_t Pad3c; void* Image; std::uint8_t Pad48[8]; };
FIELD(MainIconRecord,Position,8); FIELD(MainIconRecord,Color,0x39); FIELD(MainIconRecord,Image,0x40); static_assert(sizeof(MainIconRecord)==0x50);
struct Icon {
    std::uint8_t Pad0[0x70];
    float Color[3];
    std::uint8_t Pad7c[0x4];
    IconOwner* Owner;
    IconParent* Parent;
    std::uint8_t Pad90[0x10];
    std::int32_t Bone;
    std::uint8_t Pada4[0x8];
    float ExtraAlpha;
    std::uint8_t Padb0[0xc];
    std::int32_t Level;
    std::uint8_t Flags;
    std::uint8_t Padc1[0x87];
    MainIconRecord Main;
    IconRenderRecord Background;
    IconRenderRecord Extra;
    float BackgroundAlpha;
    float BlinkTime;
    std::uint8_t Pad240[0x20];
    float Offset[2];
    std::uint8_t Pad268[0x8];
    std::uint8_t Options;
};
FIELD(Icon,Color,0x70);
FIELD(Icon,Owner,0x80);
FIELD(Icon,Parent,0x88);
FIELD(Icon,Bone,0xa0);
FIELD(Icon,ExtraAlpha,0xac);
FIELD(Icon,Level,0xbc);
FIELD(Icon,Flags,0xc0);
FIELD(Icon,Main,0x148);
FIELD(Icon,Background,0x198);
FIELD(Icon,Extra,0x1e8);
FIELD(Icon,BackgroundAlpha,0x238);
FIELD(Icon,BlinkTime,0x23c);
FIELD(Icon,Offset,0x260);
FIELD(Icon,Options,0x270);

}
namespace leaf {
std::uintptr_t IconComponentClass_Render_RK(void* self) {
    auto* icon=static_cast<Icon*>(self); std::uintptr_t result=0;
    if(icon->Flags&2) return 0;
    auto* parent=icon->Parent;
    if(parent && leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(parent))) return 0;
    const auto bone=icon->Bone; if(bone==-1) return 0;
    if(icon->Options&4) {
        auto* owner=icon->Owner;
        const float period=owner?owner->BlinkPeriod:0.0f;
        const auto phase=_mm_cvttss_si32(_mm_set_ss(icon->BlinkTime/period));
        const bool dim=(phase&1)!=0;
        if(dim && (!owner || !(owner->BlinkFlags&0x10))) return static_cast<std::uint32_t>(phase);
        for(int i=0;i<3;++i) { const auto value=static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(icon->Color[i]*255.0f /* .rdata 0x1408054e8 */))); icon->Main.Color[i]=dim?static_cast<std::uint8_t>(value>>1):value; }
    }
    void* model=game::Get_Hierarchy_Model(parent->Hierarchy);
    float matrix[12]; // rsp+0x20 to rsp+0x50: full 0x30-byte bone matrix.
    result=alHModel_Copy_Matrix_NF(model,bone,matrix);
    const float x=matrix[3],y=matrix[7],z=matrix[11]; std::int32_t mode=2;
    auto submit=[&](void* record,std::int32_t flags) { result=Add_Object_By_Level_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),record,icon->Level,flags); };
    auto special=[&]() { return (icon->Owner && (icon->Owner->Flags&2)) || (icon->Options&0x20); };
    if((icon->Options&2) && icon->BackgroundAlpha>0.0f && icon->Main.Image) {
        icon->Background.Position[0]=x; icon->Background.Position[1]=y; icon->Background.Position[2]=z;
        submit(&icon->Background,special()?1:2);
    }
    if((icon->Options&1) || icon->Main.Image) {
        const float px=x+icon->Offset[0],py=y+icon->Offset[1];
        icon->Main.Position[0]=px; icon->Main.Position[1]=py; icon->Main.Position[2]=z;
        if(icon->Main.Image) submit(&icon->Main,0);
        else {
            if(special()) mode=1;
            if(icon->BackgroundAlpha>0.0f) submit(&icon->Background,mode);
            submit(&icon->Main,mode);
            if(icon->ExtraAlpha==0.0f) return result;
            icon->Extra.Position[0]=px; icon->Extra.Position[1]=py; icon->Extra.Position[2]=z;
            submit(&icon->Extra,1);
        }
    }
    return result;
}
REIMPL_REPLACE(0x14034edd0,leaf::IconComponentClass_Render_RK);

std::uint8_t AILearningSystemClass_Save_RK(void* self,void* output) {
    auto* object=static_cast<Learning*>(self); auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=ServicedAISystemClass_Save(self,output); ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x50000)); ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x5000a));
    auto micro=[&](std::uint8_t id,const void* value,std::int32_t bytes) { ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id)); ok&=static_cast<std::uint8_t>(writer->Write(value,bytes,nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); };
    auto count=object->Objects.Count; micro(3,&count,4); count=object->Names.Count; micro(4,&count,4); count=object->ObjectHistory.Count; micro(5,&count,4); count=object->NameHistory.Count; micro(6,&count,4); count=object->OtherHistory.Count; micro(9,&count,4);
    void* identity=self; micro(7,&identity,8); foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    identity=&object->Objects; micro(8,&identity,8); foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity)); ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    auto keyName=[](LearningNode* node,bool isObject) { return isObject?&static_cast<ObjectName*>(node->Key)->Name:static_cast<String*>(node->Key); };
    auto name=[&](LearningNode* node,bool isObject) { ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)); ok&=static_cast<std::uint8_t>(writer->Write_String(keyName(node,isObject)->c_str(),nullptr)); ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); };
    auto optionalIdentity=[&](LearningNode* node) { if(node->Identity) { ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1)); std::uint8_t saved=static_cast<std::uint8_t>(writer->Write(&node->Identity,8,nullptr))&1; saved&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); ok&=saved; } };
    auto values=[&](LearningMap& map,std::uint32_t chunk,bool isObject,bool withIdentity) {
        for(auto* node=map.Head->Next;node!=map.Head;node=node->Next) { ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(chunk)); name(node,isObject); if(withIdentity) optionalIdentity(node); micro(2,withIdentity?static_cast<void*>(&node->Begin):static_cast<void*>(&node->Identity),8); ok&=static_cast<std::uint8_t>(writer->End_Chunk()); }
    };
    values(object->Objects,0x50005,true,true); values(object->Names,0x50006,false,true); values(object->ObjectValues,0x50003,true,false); values(object->NameValues,0x50004,false,false);
    auto history=[&](LearningMap& map,std::uint32_t chunk,bool isObject) {
        for(auto* node=map.Head->Next;node!=map.Head;node=node->Next) {
            ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(chunk)); ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x50007)); name(node,isObject); optionalIdentity(node); ok&=static_cast<std::uint8_t>(writer->End_Chunk());
            const auto size=static_cast<std::uint32_t>(node->End-node->Begin);
            std::uint8_t saved=static_cast<std::uint8_t>(writer->Begin_Chunk(0x50008))&1;
            for(std::uint64_t i=0;i<size;++i) { saved&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3)); saved&=static_cast<std::uint8_t>(writer->Write(node->Begin+i,8,nullptr)); saved&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); }
            saved&=static_cast<std::uint8_t>(writer->End_Chunk()); saved&=static_cast<std::uint8_t>(writer->End_Chunk()); ok&=saved;
        }
    };
    history(object->ObjectHistory,0x50001,true); history(object->NameHistory,0x50002,false); history(object->OtherHistory,0x5000b,false);
    std::uint8_t finalResult=0;
    if(reinterpret_cast<std::uintptr_t>(self)!=std::uintptr_t{0}-0x208 && output) {
        finalResult=static_cast<std::uint8_t>(writer->Begin_Chunk(0x50009))&1;
        for(auto* node=object->FinalHead->Next;node!=object->FinalHead;node=node->Next) {
            std::uint8_t entry=static_cast<std::uint8_t>(writer->Begin_Chunk(0))&1;
            entry&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1)); entry&=static_cast<std::uint8_t>(writer->Write(&node->Key,4,nullptr)); entry&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
            entry&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2)); entry&=static_cast<std::uint8_t>(writer->Write(&node->Value,8,nullptr)); entry&=static_cast<std::uint8_t>(writer->End_Micro_Chunk()); entry&=static_cast<std::uint8_t>(writer->End_Chunk()); finalResult&=entry;
        }
        finalResult&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    const std::uint8_t last=static_cast<std::uint8_t>(writer->End_Chunk()); return last&finalResult&ok;
}
REIMPL_REPLACE(0x14058a9f0,leaf::AILearningSystemClass_Save_RK);
}

namespace leaf {
bool Triangle_Circumcenter_RK(float* a,float* b,float* c,float* output) {
    float abx=b[0]-a[0],aby=b[1]-a[1],abz=b[2]-a[2];
    const float acx=c[0]-a[0],acy=c[1]-a[1],acz=c[2]-a[2];
    float normal[4]={aby*acz-abz*acy,-(abx*acz-acx*abz),abx*acy-acx*aby,0};
    if(normal[1]*normal[1]+normal[0]*normal[0]+normal[2]*normal[2]>0.0f) normalize_constraint_vector(normal);
    else { normal[0]=0.0f; normal[1]=0.0f; normal[2]=1.0f; }
    // Re-read edges after the normalizer, matching the original's aliasing order.
    abx=b[0]-a[0]; aby=b[1]-a[1]; abz=b[2]-a[2];
    float nx=normal[0],ny=normal[1],nz=normal[2];
    float vx=nz*aby-ny*abz,vy=-(abx*nz-nx*abz),vz=abx*ny-nx*aby;
    float length=foundation::Square_Root(abx*abx+aby*aby+abz*abz);
    if(length>0.0f) { const float reciprocal=1.0f/length; abx*=reciprocal; aby*=reciprocal; abz*=reciprocal; }
    if(length==0.0f) return false;
    length=foundation::Square_Root(vy*vy+vx*vx+vz*vz);
    if(length>0.0f) { const float reciprocal=1.0f/length; vx*=reciprocal; vy*=reciprocal; vz*=reciprocal; }
    if(length==0.0f) return false;
    length=foundation::Square_Root(ny*ny+nx*nx+nz*nz);
    if(length>0.0f) { const float reciprocal=1.0f/length; nx*=reciprocal; ny*=reciprocal; nz*=reciprocal; }
    if(length==0.0f) return false;
    const float originX=a[0],originY=a[1],originZ=a[2];
    float matrix[12]={abx,vx,nx,a[0],aby,vy,ny,a[1],abz,vz,nz,a[2]}; float inverse[12]; // two 0x30-byte frame locals.
    Invert_Affine_Matrix_RC(matrix,inverse);
    const float ax=a[0],ay=a[1],az=a[2],bx=b[0],by=b[1],bz=b[2],cx=c[0],cy=c[1],cz=c[2];
    a[0]=inverse[0]*ax+inverse[1]*ay+inverse[2]*az+inverse[3];
    a[1]=inverse[4]*ax+inverse[5]*ay+inverse[6]*az+inverse[7];
    a[2]=inverse[8]*ax+inverse[9]*ay+inverse[10]*az+inverse[11];
    b[0]=inverse[1]*by+inverse[0]*bx+inverse[2]*bz+inverse[3];
    b[1]=inverse[5]*by+inverse[4]*bx+inverse[6]*bz+inverse[7];
    b[2]=inverse[9]*by+inverse[8]*bx+inverse[10]*bz+inverse[11];
    const float tcY=inverse[5]*cy+inverse[4]*cx+inverse[6]*cz+inverse[7];
    const float tcX=inverse[1]*cy+inverse[0]*cx+inverse[2]*cz+inverse[3];
    c[2]=inverse[9]*cy+inverse[8]*cx+inverse[10]*cz+inverse[11]; c[1]=tcY; c[0]=tcX;
    const float pbx=b[0],pby=b[1];
    const float aa=a[0]*a[0]+a[1]*a[1],bb=b[0]*b[0]+b[1]*b[1],cc=tcY*tcY+tcX*tcX;
    const float determinant=(pbx*tcY-pby*tcX)+(((pby-tcY)*a[0]+0.0f)-(pbx-tcX)*a[1]);
    if(determinant==0.0f) return false;
    const float z=a[2],factor=0.5f/determinant;
    const float x=((bb*tcY-cc*pby)+(((pby-tcY)*aa+0.0f)-(bb-cc)*a[1]))*factor;
    const float y=-factor*((bb*tcX-cc*pbx)+(((pbx-tcX)*aa+0.0f)-(bb-cc)*a[0]));
    output[0]=x*abx+y*vx+z*nx+originX;
    output[1]=x*aby+vy*y+z*ny+originY;
    output[2]=vz*y+x*abz+z*nz+originZ;
    return true;
}
REIMPL_REPLACE(0x14038ee10,leaf::Triangle_Circumcenter_RK);
}
