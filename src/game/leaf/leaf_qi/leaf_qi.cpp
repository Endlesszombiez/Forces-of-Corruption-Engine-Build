#include "game/ui/story_summary.hpp"
#include "game/ui/ingame_options_state.hpp"
#include "game/render/settings_copy.hpp"
#include "game/ui/advanced_video_options_text.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/ui/advanced_video_options.hpp"
#include "game/leaf/leaf_jo/leaf_api_jo.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/byte_compare.hpp"
#include "game/players/index_lookup.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/combobox.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/render/particle_owner_dispatch.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/draw_text.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/terrain_frame.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/camera_geometry.hpp"
#include "game/render/light_source.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/anim/skeleton.hpp"
#include "game/render/mesh_snapshot.hpp"
#include "game/render/task_sort.hpp"
#include "game/model/vertex_types.hpp"
#include "game/render/effect_parameters.hpp"
#include "game/render/effect_records.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Recovery group qi. Original names are unknown except for RTTI class names.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_y/leaf_api_y.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>

namespace {
using game_stl::String;
using game_stl::WString;
template<class T> using Vector = game_stl::Vector<T>;
// MSVC tree links and insertion search result, from 14004fe80/1400e90a0.
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; String Key; };
static_assert(offsetof(TreeNode,Left)==0);
static_assert(offsetof(TreeNode,Parent)==8);
static_assert(offsetof(TreeNode,Right)==0x10);
static_assert(offsetof(TreeNode,Color)==0x18);
static_assert(offsetof(TreeNode,Nil)==0x19);
static_assert(offsetof(TreeNode,Key)==0x20);
struct Tree { TreeNode* Head; std::uint64_t Size; };
static_assert(offsetof(Tree,Head)==0);
static_assert(offsetof(Tree,Size)==8);
struct TreePosition { TreeNode* Parent; std::uint32_t Side; std::uint32_t Padding; std::uint8_t Duplicate; };
static_assert(offsetof(TreePosition,Parent)==0);
static_assert(offsetof(TreePosition,Side)==8);
static_assert(offsetof(TreePosition,Duplicate)==0x10);
String Small_Key(std::uintptr_t va, std::uint64_t size) {
    String s; std::memcpy(s.Buffer,va==0x140818248?"IDC_STORY_RECAP":reimpl::at<void>(va),static_cast<std::size_t>(size));
    s.Buffer[size]=0; s.Size=size; s.Capacity=15; return s;
}
String Heap_Key(std::uintptr_t va, std::uint64_t size) {
    String s; s.Pointer=static_cast<char*>(game_stl::Game_New(32));
    std::memcpy(s.Pointer,reimpl::at<void>(va),static_cast<std::size_t>(size));
    s.Pointer[size]=0; s.Size=size; s.Capacity=31; return s;
}
String Advanced_Heap_Key_QI(std::uintptr_t va,std::uint64_t size) {
    String s;s.Pointer=static_cast<char*>(game_stl::Game_New(32));
    std::memcpy(s.Pointer,engine::ui::Advanced_Video_Options_Text(va),static_cast<std::size_t>(size));
    s.Pointer[size]=0;s.Size=size;s.Capacity=31;return s;
}
const std::string* Std_Key(const String* s) { return reinterpret_cast<const std::string*>(s); }
void Free_Words(Vector<WString>& words) {
    if(words.First) { for(auto* s=words.First;s!=words.Last;++s) game_stl::Tidy(s); game_stl::Free_Storage(&words); }
}
void Wrap_Text(String& key, std::int32_t id, const void* text, Vector<WString>& output) {
    leaf::Wrap_Gadget_Text_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),id,Std_Key(&key),static_cast<const std::wstring*>(text),reinterpret_cast<std::vector<std::wstring>*>(&output));
}
void Add_Text(String& key, std::uintptr_t id_va, WString* text, std::uintptr_t count_va, void* style) {
    auto& count=count_va==0x140a62338?engine::ui::Story_Summary().Lines:*reimpl::at<std::uint32_t>(count_va);
    const auto index=count; ++count;
    leaf::Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),id_va==0x140a12218?engine::ui::Story_Summary().Dialog:*reimpl::at<std::int32_t>(id_va),Std_Key(&key),text,index,style,style,0,0,1,0);
}
} // namespace

namespace leaf {
void Clamp_Graphics_Sliders_QI() {
    // Original shader key length is24 bytes before its terminating NUL.
    for(int pass=0;pass<2;++pass) {
        const auto va=pass==0?0x1408044b8ull:0x1408044a0ull;
        const std::uint64_t length=pass==0?24:23;
        const float scale=pass==0?3.0f:2.0f;
        auto key=Advanced_Heap_Key_QI(va,length);
        float value=Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Advanced_Video_Options().Id,Std_Key(&key));
        game_stl::Tidy(&key);
        value=value*scale; value=value+(0x1p-1f);
        auto setting=_mm_cvttss_si32(_mm_set_ss(value));
        const auto maximum=static_cast<std::int32_t>(leaf::Scan_Global_Word_Table_SD());
        if(setting<0) setting=0; else if(setting>maximum) setting=maximum;
        if(Get_Graphics_Vendor_Id()==0x8086) setting=0;
        const float fraction=static_cast<float>(setting)/scale;
        key=Advanced_Heap_Key_QI(va,length);
        Dispatch_Gadget_Float23_BS(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Advanced_Video_Options().Id,Std_Key(&key),fraction);
        game_stl::Tidy(&key);
    }
}
REIMPL_REPLACE(0x1400811f0,leaf::Clamp_Graphics_Sliders_QI);

void* Find_Tree_Hint_QI(void* self, void* output, void* hint, const void* key_value) {
    auto* tree=static_cast<Tree*>(self); auto* result=static_cast<TreePosition*>(output);
    auto* node=static_cast<TreeNode*>(hint); auto* key=const_cast<String*>(static_cast<const String*>(key_value)); auto* head=tree->Head;
    auto less=[&](String* a,String* b) { return String_Less_Skip_First_IY(self,a,b)!=0; };
    auto set=[&](TreeNode* parent,std::uint32_t side,bool duplicate)->void* { result->Parent=parent; result->Side=side; result->Duplicate=static_cast<std::uint8_t>(duplicate); return output; };
    if(node->Nil) {
        if(head->Parent->Nil || less(&head->Right->Key,key)) return set(head->Right,0,false);
    } else {
        const bool before=less(key,&node->Key);
        if(node==head->Left) { if(before) return set(node,1,false); }
        else if(before) {
            TreeNode* previous=node->Left;
            if(previous->Nil) { auto* child=node; previous=node->Parent; while(!previous->Nil && child==previous->Left) { child=previous; previous=previous->Parent; } if(child->Nil) previous=child; }
            else { while(!previous->Right->Nil) previous=previous->Right; }
            if(less(&previous->Key,key)) return previous->Right->Nil?set(previous,0,false):set(node,1,false);
        } else {
            if(!less(&node->Key,key)) return set(node,0,true);
            auto* next=node;
            auto** incremented=reimpl::original<TreeNode**(*)(TreeNode**)>(0x1400e9390)(&next); next=*incremented;
            if(next->Nil || less(key,&next->Key)) return node->Right->Nil?set(node,0,false):set(next,1,false);
        }
    }
    auto* walk=head->Parent; auto* parent=walk; auto* bound=head; std::uint32_t side=0;
    while(!walk->Nil) {
        parent=walk;
        const auto n=key->Size<walk->Key.Size?key->Size:walk->Key.Size;
        const auto compared=foundation::Compare_Byte_Spans(walk->Key.c_str(),key->c_str(),static_cast<std::size_t>(n));
        if(compared<0 || (compared==0 && walk->Key.Size<key->Size)) { side=0; walk=walk->Right; }
        else { side=1; bound=walk; walk=walk->Left; }
    }
    if(!bound->Nil && !less(key,&bound->Key)) return set(bound,2,true);
    // The original copies the search record including its unused padding dword.
    return set(parent,side,false);
}
REIMPL_REPLACE(0x1400e90a0,leaf::Find_Tree_Hint_QI);

void Append_Story_Text_QI(const void* text) {
    Vector<WString> words{}; auto key=Small_Key(0x140818168,14);
    Wrap_Text(key,*reimpl::at<std::int32_t>(0x140a121f0),text,words); game_stl::Tidy(&key);
    if(words.size()!=0) {
        for(auto* s=words.First;s!=words.Last;++s) { key=Small_Key(0x140818168,14); Add_Text(key,0x140a121f0,s,0x140a62308,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tutorial_Text)); game_stl::Tidy(&key); }
        key=Small_Key(0x140818168,14);
        engine::ui::Reset_Named_Listbox_Scroll(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a121f0),&key);
        game_stl::Tidy(&key);
    }
    Free_Words(words);
}
REIMPL_REPLACE(0x140106360,leaf::Append_Story_Text_QI);
void Append_Story_Recap_QI(const void* input) {
    if(!input) return; auto* texts=static_cast<const Vector<WString>*>(input);
    if(texts->size()==0) return;
    std::uint32_t index=0;
    do {
        Vector<WString> words{}; auto key=Small_Key(0x140818248,15);
        Wrap_Text(key,engine::ui::Story_Summary().Dialog,texts->First+index,words); game_stl::Tidy(&key);
        if(words.size()!=0) for(auto* s=words.First;s!=words.Last;++s) { key=Small_Key(0x140818248,15); Add_Text(key,0x140a12218,s,0x140a62338,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Dialog_Text)); game_stl::Tidy(&key); }
        Free_Words(words); ++index;
    } while(static_cast<std::uint64_t>(index)<texts->size());
}
REIMPL_REPLACE(0x1401093b0,leaf::Append_Story_Recap_QI);
} // namespace leaf

namespace {
// Session state tested by 1400a3560.
struct SessionState {
    std::uint8_t Pad_0[0xc];
    std::int32_t Active;
};
static_assert(offsetof(SessionState,Active)==0xc);
// Player fields read by 1400caa60.
struct PlayerState {
    std::uint8_t Pad_0[0x4c];
    std::int32_t Id;
    std::uint8_t Pad_50[0x12];
    std::uint8_t Connected;
};
static_assert(offsetof(PlayerState,Id)==0x4c);
static_assert(offsetof(PlayerState,Connected)==0x62);
// Terrain fields used by 14012fbe0.
struct TerrainState {
    std::uint8_t Pad_0[0x200];
    float Level;
    std::int32_t Mode;
};
static_assert(offsetof(TerrainState,Level)==0x200);
static_assert(offsetof(TerrainState,Mode)==0x204);
// Culling object, direct field evidence in 14012fbe0.
struct CullObject {
    std::uint8_t Pad_0[0x20];
    TerrainState* Terrain;
    std::uint8_t Pad_28[0x68];
    float Height;
    std::uint8_t AlwaysCheck;
    std::uint8_t Pad_95[0xf];
    float Center[3];
    std::uint8_t Pad_b0[0x18];
    float Extent[3];
    float PlanePoint[3];
    std::uint8_t Pad_e0[0x20];
    std::int32_t CellX;
    std::uint8_t Pad_104[0x4];
    std::int32_t CellY;
};
static_assert(offsetof(CullObject,Terrain)==0x20);
static_assert(offsetof(CullObject,Height)==0x90);
static_assert(offsetof(CullObject,AlwaysCheck)==0x94);
static_assert(offsetof(CullObject,Center)==0xa4);
static_assert(offsetof(CullObject,Extent)==0xc8);
static_assert(offsetof(CullObject,PlanePoint)==0xd4);
static_assert(offsetof(CullObject,CellX)==0x100);
static_assert(offsetof(CullObject,CellY)==0x108);
// View plane and 0x108-byte record copied by 140130720.
struct CullView {
    std::uint8_t Pad_0[0x3c];
    float NearLimit;
    std::uint8_t Pad_40[0x64];
    float Plane[4];
    std::uint8_t Pad_b4[0x40];
    std::uint32_t Planes[66];
};
static_assert(offsetof(CullView,NearLimit)==0x3c);
static_assert(offsetof(CullView,Plane)==0xa4);
static_assert(offsetof(CullView,Planes)==0xf4);
// 140140510 copies dwords around one byte, then two 0x108-byte records.
struct ViewCopy {
    std::uint32_t First[24];
    std::uint8_t Enabled;
    std::uint8_t Pad_61[0x3];
    std::uint32_t Second[36];
    std::uint32_t PlanesA[66];
    std::uint32_t PlanesB[66];
};
static_assert(offsetof(ViewCopy,First)==0x0);
static_assert(offsetof(ViewCopy,Enabled)==0x60);
static_assert(offsetof(ViewCopy,Second)==0x64);
static_assert(offsetof(ViewCopy,PlanesA)==0xf4);
static_assert(offsetof(ViewCopy,PlanesB)==0x1fc);
// Micro-chunk field mapping from 140134850; original class name unknown.
struct SerializedSettings {
    std::uint8_t Pad_0[0x8];
    String Name;
    std::uint32_t TripleA[3];
    std::uint32_t TripleB[3];
    std::uint32_t Value6;
    std::uint32_t Value7;
    std::uint32_t Value8;
    std::uint32_t Value9;
    std::uint8_t Pad_50[0x30];
    std::uint8_t Flag13;
    std::uint8_t Flag18;
    std::uint8_t Flag23;
    std::uint8_t Pad_83[0x1];
    std::uint32_t Value14;
    std::uint8_t Pad_88[0x8];
    String ExtraName;
};
static_assert(offsetof(SerializedSettings,Name)==0x8);
static_assert(offsetof(SerializedSettings,TripleA)==0x28);
static_assert(offsetof(SerializedSettings,TripleB)==0x34);
static_assert(offsetof(SerializedSettings,Value6)==0x40);
static_assert(offsetof(SerializedSettings,Value7)==0x44);
static_assert(offsetof(SerializedSettings,Value8)==0x48);
static_assert(offsetof(SerializedSettings,Value9)==0x4c);
static_assert(offsetof(SerializedSettings,Flag13)==0x80);
static_assert(offsetof(SerializedSettings,Flag18)==0x81);
static_assert(offsetof(SerializedSettings,Flag23)==0x82);
static_assert(offsetof(SerializedSettings,Value14)==0x84);
static_assert(offsetof(SerializedSettings,ExtraName)==0x90);
// 14014f8e0 uses four 3D vertices, a radius, and a disabled flag.
struct QuadObject {
    std::uint8_t Pad_0[0xa4];
    float Center[2];
    std::uint8_t Pad_ac[0x38];
    std::uint8_t Disabled;
    std::uint8_t Pad_e5[0x33];
    float Vertices[4][3];
    std::uint8_t Pad_148[0xe0];
    float Radius;
};
static_assert(offsetof(QuadObject,Center)==0xa4);
static_assert(offsetof(QuadObject,Disabled)==0xe4);
static_assert(offsetof(QuadObject,Vertices)==0x118);
static_assert(offsetof(QuadObject,Radius)==0x228);
struct Triangle { const float* A; const float* B; const float* C; float AB[3]; float AC[3]; };
static_assert(sizeof(Triangle)==0x30);
static_assert(offsetof(Triangle,A)==0);
static_assert(offsetof(Triangle,B)==8);
static_assert(offsetof(Triangle,C)==0x10);
static_assert(offsetof(Triangle,AB)==0x18);
static_assert(offsetof(Triangle,AC)==0x24);
// Settings copied field by field at 140161a08..140161abf; padding stays uninitialized.
struct RenderSettings { std::uint32_t Scalars[9]; std::uint8_t Flag24; std::uint8_t Pad25[3]; std::uint32_t Value28; std::uint8_t Flag2c; std::uint8_t Pad2d[3]; std::uint32_t Tail[5]; std::uint8_t Flag44; std::uint8_t Pad45[3]; };
static_assert(sizeof(RenderSettings)==0x48);
static_assert(offsetof(RenderSettings,Scalars)==0);
static_assert(offsetof(RenderSettings,Flag24)==0x24);
static_assert(offsetof(RenderSettings,Value28)==0x28);
static_assert(offsetof(RenderSettings,Flag2c)==0x2c);
static_assert(offsetof(RenderSettings,Tail)==0x30);
static_assert(offsetof(RenderSettings,Flag44)==0x44);
// Type supplies the settings record at +464.
struct SettingsType {
    std::uint8_t Pad_0[0x464];
    RenderSettings Settings;
};
static_assert(offsetof(SettingsType,Settings)==0x464);
// Owner lazily initializes its settings pointer at +298.
struct SettingsOwner {
    std::uint8_t Pad_0[0x118];
    SettingsType* Type;
    std::uint8_t Pad_120[0x178];
    void* Settings;
};
static_assert(offsetof(SettingsOwner,Type)==0x118);
static_assert(offsetof(SettingsOwner,Settings)==0x298);
struct Record28 { std::uint32_t Values[7]; };
static_assert(sizeof(Record28)==0x1c);
struct SplineRecord { std::uint32_t Prefix[3]; std::int32_t SegmentCount; std::uint32_t Tail[7]; };
static_assert(sizeof(SplineRecord)==0x2c);
static_assert(offsetof(SplineRecord,Prefix)==0);
static_assert(offsetof(SplineRecord,SegmentCount)==0xc);
static_assert(offsetof(SplineRecord,Tail)==0x10);
struct Segment24 { float Values[6]; };
static_assert(sizeof(Segment24)==0x18);
// Spline containers and timing fields from 140158ab0.
struct Spline {
    std::uint8_t Pad_0[0x6c];
    float Lifetime;
    float Speed;
    float Time;
    std::int32_t Current;
    std::uint8_t Pad_7c[0x1c];
    Vector<SplineRecord> Records;
    Vector<float> Values;
    Vector<float> Times;
    Vector<std::uint8_t> Flags;
    Vector<Segment24> Segments;
};
static_assert(offsetof(Spline,Lifetime)==0x6c);
static_assert(offsetof(Spline,Speed)==0x70);
static_assert(offsetof(Spline,Time)==0x74);
static_assert(offsetof(Spline,Current)==0x78);
static_assert(offsetof(Spline,Records)==0x98);
static_assert(offsetof(Spline,Values)==0xb0);
static_assert(offsetof(Spline,Times)==0xc8);
static_assert(offsetof(Spline,Flags)==0xe0);
static_assert(offsetof(Spline,Segments)==0xf8);
template<class T> void Erase_Element(Vector<T>& v,std::int32_t index) {
    auto* at=v.First+index; std::memmove(at,at+1,static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(v.Last)-reinterpret_cast<std::uintptr_t>(at+1))); --v.Last;
}
} // namespace
namespace leaf {
void Restore_Paused_State_QI(std::uint8_t resume, std::uint8_t release) {
    if(resume==1) {
        auto* state=*engine::modes::Manager_Field<SessionState*,0x38>();
        if(state) {
            Set_Movie_Paused_ML(engine::video::Field<void,0x140b306dd>(),0);
            if((state->Active==0 || reimpl::original<bool(*)(void*)>(0x14028b060)(engine::modes::Manager_Field<void,0x0>())) && *engine::ui::Command_Bar_At<std::int32_t,0x140b2a8c8>()!=0 && *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()==1) {
                *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=0; *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0;
            }
        }
    }
    if((resume==1 || release==1) && engine::ui::Ingame_Options().Audio_Paused==1) {
        Release_Pending_Entries(audio::Primary_Audio_Field<void,0x490>()); Resume_Ready_Samples(audio::Primary_Audio_Field<void,0x68>()); Resume_Streams_After_Pause_BW(audio::Primary_Audio_Field<void,0xf40>());
        Decrement_Count_Clamped(audio::Speech_Field<void,0x0>()); Decrement_Count_Clamped(static_cast<void*>(&audio::Weather_Audio())); engine::ui::Ingame_Options().Audio_Paused=0;
    }
    *engine::tutorial::Field<std::uint8_t>(0x42)=engine::ui::Ingame_Options().Saved_Tutorial;
    if(*reimpl::at<std::uint8_t>(0x140a61eb9)!=0) {
        if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) Request_Cursor_Visibility_OS(engine::input::Get_Cursor_Manager(),0);
        Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Ingame_Options().Dialog,1);
        engine::ui::Ingame_Options().Dialog=-1; *reimpl::at<std::uint8_t>(0x140a61eb9)=0;
    }
}
REIMPL_REPLACE(0x1400a3560,leaf::Restore_Paused_State_QI);
void Drain_Remote_Packets_QI() {
    if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return;
    auto* players=::players::Primary_Field<Vector<void*>>(); auto* active=::players::Alternate_Field<Vector<void*>>();
    if(static_cast<std::int32_t>(active->size())!=0) players=active;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(players->size());++i) {
        auto* player=::players::Native_Index_Lookup<PlayerState*(*)(void*,std::int32_t)>()(players,i);
        if(!player || !player->Connected) continue;
        const auto id=player->Id;
        if(id==Current_Pointer_Field_4C(players)) continue;
        auto* connection=net::Manager_By_Id<void>(net::Primary_Connections(),id);
        if(!connection) continue;
        for(;;) {
            void* packet=Pop_Filtered_Packet_PG(connection,net::Packet_Filter(net::PacketFilterId::Kind7));
            if(!packet) packet=reinterpret_cast<void*>(leaf::Pop_Connection_Reliable_Value(connection,net::Packet_Filter(net::PacketFilterId::Kind7)));
            if(!packet) break;
            net::Return_Packet(net::Primary_Packet_Pool(),packet);
        }
    }
}
REIMPL_REPLACE(0x1400caa60,leaf::Drain_Remote_Packets_QI);
bool Check_Model_Visibility_QI(void* self, const void* view) {
    return engine::graphics::Terrain_Shadow_Visible(self,**static_cast<engine::graphics::Camera_Geometry* const*>(view));
}
REIMPL_REPLACE(0x14012fbe0,leaf::Check_Model_Visibility_QI);
std::uint8_t Write_Settings_Chunks_QI(void* self, void* writer) {
    auto* settings=static_cast<SerializedSettings*>(self); auto* out=static_cast<ChunkWriterClass*>(writer); std::uint8_t ok=1;
    auto begin=[&](std::uint8_t id) { ok &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(id)); };
    auto write=[&](const void* value,std::int32_t bytes) { ok &= static_cast<std::uint8_t>(out->Write(value,bytes,nullptr)); };
    auto end=[&]() { ok &= static_cast<std::uint8_t>(out->End_Micro_Chunk()); };
    begin(6); write(&settings->Value6,4); end(); begin(13); write(&settings->Flag13,1); end();
    begin(7); write(&settings->Value7,4); end(); begin(8); write(&settings->Value8,4); end(); begin(9); write(&settings->Value9,4); end();
    begin(10); for(int i=0;i<3;++i) write(&settings->TripleA[i],4); end(); begin(11); for(int i=0;i<3;++i) write(&settings->TripleB[i],4); end();
    begin(12); ok &= static_cast<std::uint8_t>(out->Write_String(settings->Name.c_str(),nullptr)); end();
    begin(19); ok &= static_cast<std::uint8_t>(out->Write_String(settings->ExtraName.c_str(),nullptr)); end();
    begin(18); write(&settings->Flag18,1); end(); begin(35); write(&settings->Flag23,1); end(); begin(20); write(&settings->Value14,4); end(); return ok;
}
REIMPL_REPLACE(0x140134850,leaf::Write_Settings_Chunks_QI);

bool Point_In_Quad_QI(void* self,float* point) {
    auto* quad=static_cast<QuadObject*>(self); if(quad->Disabled) return false;
    point[2]=0; const float y=quad->Center[1]-point[1]; const float x=quad->Center[0]-point[0];
    if(std::sqrt(x*x+y*y)>=quad->Radius) return false;
    Triangle a,b; a.A=quad->Vertices[0]; a.B=quad->Vertices[1]; a.C=quad->Vertices[2]; b.A=quad->Vertices[2]; b.B=quad->Vertices[3]; b.C=quad->Vertices[0];
    for(int i=0;i<3;++i) { a.AB[i]=a.B[i]-a.A[i]; a.AC[i]=a.C[i]-a.A[i]; b.AB[i]=b.B[i]-b.A[i]; b.AC[i]=b.C[i]-b.A[i]; }
    if(Point_On_Triangle_Plane_KX(&a,point)) return true; return Point_On_Triangle_Plane_KX(&b,point);
}
REIMPL_REPLACE(0x14014f8e0,leaf::Point_In_Quad_QI);
void Advance_Spline_Lifetime_QI(void* self,float elapsed) {engine::graphics::Advance_Spline_Lifetime(self,elapsed);}
REIMPL_REPLACE(0x140158ab0,leaf::Advance_Spline_Lifetime_QI);
void Ensure_Render_Settings_QI(void* self) {
    auto* owner=static_cast<SettingsOwner*>(self); if(owner->Settings) return;
    auto* memory=game_stl::Game_New(0x48); void* settings=memory?Initialize_Render_Settings_NA(memory):nullptr; owner->Settings=settings;
    const auto& source=owner->Type->Settings; RenderSettings copy, temporary;
    for(int i=0;i<9;++i) copy.Scalars[i]=source.Scalars[i]; copy.Flag24=source.Flag24; copy.Value28=source.Value28; copy.Flag2c=source.Flag2c;
    for(int i=0;i<5;++i) copy.Tail[i]=source.Tail[i]; copy.Flag44=source.Flag44;
    engine::graphics::Copy_Render_Settings(settings,&temporary,&copy);
    // The temporary settings destructor is a verified RET-only routine; no owned resources.
}
REIMPL_REPLACE(0x1401619b0,leaf::Ensure_Render_Settings_QI);
void Reserve_Records28_QI(void* self,std::uint64_t capacity) {
    auto* v=static_cast<Vector<Record28>*>(self); const auto count=v->Last-v->First;
    if(capacity>UINT64_MAX/28)throw std::bad_array_new_length();
    auto* data=static_cast<Record28*>(game_stl::Allocate_Bytes(capacity*28));
    Copy_Records28_LL(v->First,v->Last,data);
    if(v->First) game_stl::Deallocate_Bytes(v->First,static_cast<std::uint64_t>(v->End-v->First)*28);
    v->First=data; v->Last=data+count; v->End=data+capacity;
}
REIMPL_REPLACE(0x1401708b0,leaf::Reserve_Records28_QI);
} // namespace leaf

namespace {
// alHModel RTTI 140818d90; fields and write boundaries from 14012b080.
struct HModel {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    void* Vtable10;
    std::uint8_t Pad_18[0x8];
    void* Vtable20;
    std::uint8_t Pad_28[0x8];
    std::uint8_t Flags;
    std::uint8_t Pad_31[0x97];
    String Name;
    std::uint64_t Link;
    Vector<void*> Objects;
    std::uint64_t Cache;
    std::uint32_t CacheCount;
    float BoxA[3];
    std::uint32_t BoxFlag;
    std::uint32_t BoxOrigin[2];
    float BoxB[3];
    std::uint8_t Pad_138[0x4];
    float Color[4];
    std::uint8_t Pad_14c[0x4];
    std::uint64_t Owner;
    Vector<void*> Parts;
    std::uint32_t PartCount;
    std::uint8_t Pad_174[0x4];
    std::uint64_t Resource;
    std::uint32_t ResourceCount;
    std::uint8_t Pad_184[0x4];
    std::uint64_t Current;
    std::uint64_t Next;
    std::uint8_t Enabled;
    std::uint8_t Pad_199[0x3];
    float ScaleA;
    float ScaleB;
    float InvalidDistance;
    std::int32_t InvalidIndex;
    std::uint8_t Pad_1ac[0x4];
    void* PassVtable;
    void* PassNext;
    void* PassPrevious;
    std::uint64_t PassData;
    std::uint64_t PassCount;
    std::uint64_t PassState;
    std::uint32_t State0;
    std::uint32_t State1;
    std::int32_t StateMinus999;
    std::uint8_t Pad_1ec[0x4];
    std::uint64_t Tail;
};
static_assert(offsetof(HModel,Vtable)==0x0);
static_assert(offsetof(HModel,Vtable10)==0x10);
static_assert(offsetof(HModel,Vtable20)==0x20);
static_assert(offsetof(HModel,Flags)==0x30);
static_assert(offsetof(HModel,Name)==0xc8);
static_assert(offsetof(HModel,Link)==0xe8);
static_assert(offsetof(HModel,Objects)==0xf0);
static_assert(offsetof(HModel,Cache)==0x108);
static_assert(offsetof(HModel,CacheCount)==0x110);
static_assert(offsetof(HModel,BoxA)==0x114);
static_assert(offsetof(HModel,BoxFlag)==0x120);
static_assert(offsetof(HModel,BoxOrigin)==0x124);
static_assert(offsetof(HModel,BoxB)==0x12c);
static_assert(offsetof(HModel,Color)==0x13c);
static_assert(offsetof(HModel,Owner)==0x150);
static_assert(offsetof(HModel,Parts)==0x158);
static_assert(offsetof(HModel,PartCount)==0x170);
static_assert(offsetof(HModel,Resource)==0x178);
static_assert(offsetof(HModel,ResourceCount)==0x180);
static_assert(offsetof(HModel,Current)==0x188);
static_assert(offsetof(HModel,Next)==0x190);
static_assert(offsetof(HModel,Enabled)==0x198);
static_assert(offsetof(HModel,ScaleA)==0x19c);
static_assert(offsetof(HModel,ScaleB)==0x1a0);
static_assert(offsetof(HModel,InvalidDistance)==0x1a4);
static_assert(offsetof(HModel,InvalidIndex)==0x1a8);
static_assert(offsetof(HModel,PassVtable)==0x1b0);
static_assert(offsetof(HModel,PassNext)==0x1b8);
static_assert(offsetof(HModel,PassPrevious)==0x1c0);
static_assert(offsetof(HModel,PassData)==0x1c8);
static_assert(offsetof(HModel,PassCount)==0x1d0);
static_assert(offsetof(HModel,PassState)==0x1d8);
static_assert(offsetof(HModel,State0)==0x1e0);
static_assert(offsetof(HModel,State1)==0x1e4);
static_assert(offsetof(HModel,StateMinus999)==0x1e8);
static_assert(offsetof(HModel,Tail)==0x1f0);
// alLightSource RTTI 1408196a0; defaults from 14014a0b0.
struct LightSource {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    void* Vtable10;
    std::uint8_t Pad_18[0x8];
    void* Vtable20;
    std::uint8_t Pad_28[0xa0];
    String Name;
    std::uint8_t Enabled;
    std::uint8_t Pad_e9[0x3];
    std::uint32_t Kind;
    float Color[3];
    float Intensity;
    float FarDistance;
    float NearDistance;
    std::uint32_t InnerAngleBits;
    std::uint32_t OuterAngleBits;
    std::uint32_t CosineBits;
    float InverseCosineSpan;
    std::uint64_t Resource;
    std::uint64_t Owner;
    float Range;
    std::uint32_t RangeFlag;
    std::uint64_t Cache;
    float Scale;
};
static_assert(offsetof(LightSource,Vtable)==0x0);
static_assert(offsetof(LightSource,Vtable10)==0x10);
static_assert(offsetof(LightSource,Vtable20)==0x20);
static_assert(offsetof(LightSource,Name)==0xc8);
static_assert(offsetof(LightSource,Enabled)==0xe8);
static_assert(offsetof(LightSource,Kind)==0xec);
static_assert(offsetof(LightSource,Color)==0xf0);
static_assert(offsetof(LightSource,Intensity)==0xfc);
static_assert(offsetof(LightSource,FarDistance)==0x100);
static_assert(offsetof(LightSource,NearDistance)==0x104);
static_assert(offsetof(LightSource,InnerAngleBits)==0x108);
static_assert(offsetof(LightSource,OuterAngleBits)==0x10c);
static_assert(offsetof(LightSource,CosineBits)==0x110);
static_assert(offsetof(LightSource,InverseCosineSpan)==0x114);
static_assert(offsetof(LightSource,Resource)==0x118);
static_assert(offsetof(LightSource,Owner)==0x120);
static_assert(offsetof(LightSource,Range)==0x128);
static_assert(offsetof(LightSource,RangeFlag)==0x12c);
static_assert(offsetof(LightSource,Cache)==0x130);
static_assert(offsetof(LightSource,Scale)==0x138);
// alParticleGroup RTTI 140819b60. Float channels reflect exact contiguous stores.
struct ParticleGroup {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    void* Vtable10;
    std::uint8_t Pad_18[0x8];
    void* Vtable20;
    std::uint8_t Pad_28[0xa0];
    std::uint8_t FlagC8;
    std::uint8_t FlagC9;
    std::uint8_t Pad_ca[0x2];
    std::uint32_t Count;
    Vector<void*> Objects;
    std::int32_t Index;
    char Name[16];
    std::uint8_t Pad_fc[0xf4];
    std::uint64_t Resource;
    Vector<void*> EntriesA;
    Vector<void*> EntriesB;
    std::uint16_t Enabled;
    std::uint8_t Pad_22a[0x2];
    float ChannelA[5];
    float ChannelB[5];
    float ChannelC[7];
    float ChannelD[5];
    float ChannelE[5];
    float Scale[3];
    std::uint16_t ScaleFlags;
    std::uint8_t Pad_2a6[0x2];
    float Curves[3][5];
    float Factors[7];
    float LastCurve[7];
    std::uint8_t Flags;
    std::uint8_t Visible;
    std::uint8_t Flag31e;
    std::uint8_t Pad_31f[0x1];
    std::uint32_t State;
    float Rate;
    float Invalid;
    std::uint32_t TailZeros[2];
    float Offset;
    std::uint8_t Flag338;
};
static_assert(offsetof(ParticleGroup,Vtable)==0x0);
static_assert(offsetof(ParticleGroup,Vtable10)==0x10);
static_assert(offsetof(ParticleGroup,Vtable20)==0x20);
static_assert(offsetof(ParticleGroup,FlagC8)==0xc8);
static_assert(offsetof(ParticleGroup,FlagC9)==0xc9);
static_assert(offsetof(ParticleGroup,Count)==0xcc);
static_assert(offsetof(ParticleGroup,Objects)==0xd0);
static_assert(offsetof(ParticleGroup,Index)==0xe8);
static_assert(offsetof(ParticleGroup,Name)==0xec);
static_assert(offsetof(ParticleGroup,Resource)==0x1f0);
static_assert(offsetof(ParticleGroup,EntriesA)==0x1f8);
static_assert(offsetof(ParticleGroup,EntriesB)==0x210);
static_assert(offsetof(ParticleGroup,Enabled)==0x228);
static_assert(offsetof(ParticleGroup,ChannelA)==0x22c);
static_assert(offsetof(ParticleGroup,ChannelB)==0x240);
static_assert(offsetof(ParticleGroup,ChannelC)==0x254);
static_assert(offsetof(ParticleGroup,ChannelD)==0x270);
static_assert(offsetof(ParticleGroup,ChannelE)==0x284);
static_assert(offsetof(ParticleGroup,Scale)==0x298);
static_assert(offsetof(ParticleGroup,ScaleFlags)==0x2a4);
static_assert(offsetof(ParticleGroup,Curves)==0x2a8);
static_assert(offsetof(ParticleGroup,Factors)==0x2e4);
static_assert(offsetof(ParticleGroup,LastCurve)==0x300);
static_assert(offsetof(ParticleGroup,Flags)==0x31c);
static_assert(offsetof(ParticleGroup,Visible)==0x31d);
static_assert(offsetof(ParticleGroup,Flag31e)==0x31e);
static_assert(offsetof(ParticleGroup,State)==0x320);
static_assert(offsetof(ParticleGroup,Rate)==0x324);
static_assert(offsetof(ParticleGroup,Invalid)==0x328);
static_assert(offsetof(ParticleGroup,TailZeros)==0x32c);
static_assert(offsetof(ParticleGroup,Offset)==0x334);
static_assert(offsetof(ParticleGroup,Flag338)==0x338);
// alD3dEffect RTTI 14081d670 and EffectTex vector RTTI 14081d660.
struct D3dEffect {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    void* Vtable10;
    std::uint8_t Pad_18[0x18];
    void* ResourceVtable;
    std::uint8_t Pad_38[0x10];
    String Name;
    std::uint64_t ResourceA;
    std::uint64_t ResourceB;
    std::uint8_t Pad_78[0x10];
    std::uint64_t Handle;
    std::uint32_t State;
    std::int32_t Index;
    std::uint8_t Pad_98[0x4];
    std::uint32_t State9c;
    std::int32_t IndexA0;
    std::uint32_t StateA4;
    std::uint64_t Cache;
    std::uint8_t Enabled;
    std::uint8_t Pad_b1[0x87];
    Vector<void*> Objects;
    void* TexturesVtable;
    std::uint64_t TextureData;
    std::uint64_t TextureCounts;
    std::int64_t Invalid;
    Vector<void*> Entries;
    String SourceName;
    std::uint64_t Source;
    std::uint32_t SourceCount;
    std::uint8_t Pad_1b4[0x4];
    std::uint64_t Tail[6];
};
static_assert(offsetof(D3dEffect,Vtable)==0x0);
static_assert(offsetof(D3dEffect,Vtable10)==0x10);
static_assert(offsetof(D3dEffect,ResourceVtable)==0x30);
static_assert(offsetof(D3dEffect,Name)==0x48);
static_assert(offsetof(D3dEffect,ResourceA)==0x68);
static_assert(offsetof(D3dEffect,ResourceB)==0x70);
static_assert(offsetof(D3dEffect,Handle)==0x88);
static_assert(offsetof(D3dEffect,State)==0x90);
static_assert(offsetof(D3dEffect,Index)==0x94);
static_assert(offsetof(D3dEffect,State9c)==0x9c);
static_assert(offsetof(D3dEffect,IndexA0)==0xa0);
static_assert(offsetof(D3dEffect,StateA4)==0xa4);
static_assert(offsetof(D3dEffect,Cache)==0xa8);
static_assert(offsetof(D3dEffect,Enabled)==0xb0);
static_assert(offsetof(D3dEffect,Objects)==0x138);
static_assert(offsetof(D3dEffect,TexturesVtable)==0x150);
static_assert(offsetof(D3dEffect,TextureData)==0x158);
static_assert(offsetof(D3dEffect,TextureCounts)==0x160);
static_assert(offsetof(D3dEffect,Invalid)==0x168);
static_assert(offsetof(D3dEffect,Entries)==0x170);
static_assert(offsetof(D3dEffect,SourceName)==0x188);
static_assert(offsetof(D3dEffect,Source)==0x1a8);
static_assert(offsetof(D3dEffect,SourceCount)==0x1b0);
static_assert(offsetof(D3dEffect,Tail)==0x1b8);
#pragma pack(push,4)
// GUIGadgetComboboxClass RTTI 1408504d0. Tail vector is four-byte aligned.
struct Combobox {
    void* Vtable;
    std::uint8_t Pad_8[0x90];
    WString Text;
    float ColorA[4];
    float ColorB[4];
    std::uint32_t Selection;
    std::uint8_t Pad_dc[0x4];
    std::uint64_t Owner;
    std::uint8_t FlagE8;
    std::uint8_t Pad_e9[0x7];
    std::uint8_t TextureA[0x90];
    std::uint8_t TextureB[0x90];
    std::uint8_t TextureC[0x90];
    Vector<void*> ItemsA;
    Vector<void*> ItemsB;
    std::uint8_t DrawText[0xc8];
    std::uint8_t Flag398;
    std::uint8_t Flag399;
    std::uint8_t Pad_39a[0x2];
    Vector<void*> Tail;
};
static_assert(offsetof(Combobox,Vtable)==0x0);
static_assert(offsetof(Combobox,Text)==0x98);
static_assert(offsetof(Combobox,ColorA)==0xb8);
static_assert(offsetof(Combobox,ColorB)==0xc8);
static_assert(offsetof(Combobox,Selection)==0xd8);
static_assert(offsetof(Combobox,Owner)==0xe0);
static_assert(offsetof(Combobox,FlagE8)==0xe8);
static_assert(offsetof(Combobox,TextureA)==0xf0);
static_assert(offsetof(Combobox,TextureB)==0x180);
static_assert(offsetof(Combobox,TextureC)==0x210);
static_assert(offsetof(Combobox,ItemsA)==0x2a0);
static_assert(offsetof(Combobox,ItemsB)==0x2b8);
static_assert(offsetof(Combobox,DrawText)==0x2d0);
static_assert(offsetof(Combobox,Flag398)==0x398);
static_assert(offsetof(Combobox,Flag399)==0x399);
static_assert(offsetof(Combobox,Tail)==0x39c);
#pragma pack(pop)
} // namespace
namespace leaf {
void* Construct_HModel_QI(void* self) {return engine::graphics::Construct_Hierarchy(self);}

void* Construct_Light_Source_QI(void* self) {
 return engine::graphics::Construct_Light(self);
}
void* Construct_Particle_Group_QI(void* self) {
    Construct_Al_Renderable_LK(self); auto* group=static_cast<ParticleGroup*>(self); group->Index=-1; group->Resource=0;
    engine::graphics::Install_Particle_Group_Tables(self); group->Flags|=7;   group->Objects={};
    for(auto& curve:group->Curves) { curve[0]=1; curve[1]=1; curve[2]=0; curve[3]=0.1f; curve[4]=10; }
    for(auto& factor:group->Factors) factor=1;
    group->LastCurve[0]=1; for(int i=1;i<=4;++i) group->LastCurve[i]=0; group->LastCurve[5]=0.1f; group->LastCurve[6]=10;
    alParticleGroup_Clear_PA(self,0);
    group->EntriesA={}; group->EntriesB={};
    const float channel[5]={1,0,0,0,0}; for(int i=0;i<5;++i) group->ChannelA[i]=channel[i]; for(int i=0;i<5;++i) group->ChannelB[i]=channel[i];
    group->ChannelC[0]=1; group->ChannelC[1]=0; group->ChannelC[2]=1; for(int i=3;i<7;++i) group->ChannelC[i]=0;
    for(int i=0;i<5;++i) group->ChannelD[i]=channel[i]; for(int i=0;i<5;++i) group->ChannelE[i]=channel[i];
    for(auto& v:group->Scale) v=1; group->Enabled=1; group->ScaleFlags=0; group->FlagC8=0;
    std::memcpy(group->Name,engine::graphics::Particle_Group_Name(),16); group->Visible=1; group->Flag31e=0; group->State=0;
    group->Invalid=-1; group->TailZeros[0]=0; group->TailZeros[1]=0; group->Offset=-50; group->Rate=0.2f; group->Count=0; group->FlagC9=0; group->Flag338=0; return self;
}
REIMPL_REPLACE(0x140170e10,leaf::Construct_Particle_Group_QI);
void* Construct_Combobox_QI(void* self) {return engine::ui::Construct_Combobox(self);}
REIMPL_REPLACE(0x1401e77b0,leaf::Construct_Combobox_QI);
} // namespace leaf

namespace {
struct Matrix34 { float Row[3][4]; };
static_assert(sizeof(Matrix34)==0x30);
static_assert(offsetof(Matrix34,Row)==0);
// Bone chunk records 204/205/other normalize to the 60-byte newest format.
struct BoneRecord { std::uint32_t Parent; std::uint32_t Enabled; std::uint32_t Kind; Matrix34 Transform; };
static_assert(sizeof(BoneRecord)==0x3c);
static_assert(offsetof(BoneRecord,Parent)==0);
static_assert(offsetof(BoneRecord,Enabled)==4);
static_assert(offsetof(BoneRecord,Kind)==8);
static_assert(offsetof(BoneRecord,Transform)==0xc);
struct Bone204 { std::uint32_t Parent; Matrix34 Transform; };
static_assert(sizeof(Bone204)==0x34);
struct Bone205 { std::uint32_t Parent; std::uint32_t Enabled; Matrix34 Transform; };
static_assert(sizeof(Bone205)==0x38);
struct BoneData {
    std::uint8_t Pad0[0x18]; String* Names;
    std::uint8_t Pad20[0x10]; std::uint16_t* Parents;
    std::uint8_t Pad38[0x10]; float* Lengths;
    std::uint8_t Pad50[0x10]; Matrix34* Transforms;
    std::uint8_t Pad68[0x10]; Matrix34* Cache;
};
static_assert(offsetof(BoneData,Names)==0x18);
static_assert(offsetof(BoneData,Parents)==0x30);
static_assert(offsetof(BoneData,Lengths)==0x48);
static_assert(offsetof(BoneData,Transforms)==0x60);
static_assert(offsetof(BoneData,Cache)==0x78);
struct BoneOwner {
    BoneData* Data; std::uint8_t Pad08[8]; std::uint8_t* Flags;
    std::uint8_t Pad18[0x10]; Matrix34* CacheA;
    std::uint8_t Pad30[0x10]; Matrix34* CacheB;
    std::uint8_t Pad48[0x10]; Matrix34* CacheC;
};
static_assert(offsetof(BoneOwner,Data)==0);
static_assert(offsetof(BoneOwner,Flags)==0x10);
static_assert(offsetof(BoneOwner,CacheA)==0x28);
static_assert(offsetof(BoneOwner,CacheB)==0x40);
static_assert(offsetof(BoneOwner,CacheC)==0x58);
void Identity(Matrix34& matrix) { for(int r=0;r<3;++r) for(int c=0;c<4;++c) matrix.Row[r][c]=(r==c)?1.0f:0.0f; }
struct SortKey { std::uint8_t Pad[0x5c]; std::uint32_t Key; };
static_assert(offsetof(SortKey,Key)==0x5c);
struct SortItem { std::uint8_t Pad[0x18]; SortKey* Info; };
static_assert(offsetof(SortItem,Info)==0x18);
std::uint32_t Key(SortItem* item) { return item->Info->Key; }
void Swap(SortItem** a,SortItem** b) { auto* value=*a; *a=*b; *b=value; }
struct PointerRange { SortItem** First; SortItem** Last; };
static_assert(offsetof(PointerRange,First)==0);
static_assert(offsetof(PointerRange,Last)==8);
struct Vec3 { float X,Y,Z; };
static_assert(sizeof(Vec3)==12);
struct Vec2 { float X,Y; };
static_assert(sizeof(Vec2)==8);
// 0x90 bytes at rsp+20..rsp+b0 in 1401b49c0. The dispatch initializes this entire record.
struct GeneralVertex { Vec3 Position; Vec3 Normal; Vec2 UV; std::uint64_t Defaults[3]; std::uint8_t Rest38[0x38]; std::uint8_t Flag70; std::uint8_t Rest71[0x1f]; };
static_assert(sizeof(GeneralVertex)==0x90);
static_assert(offsetof(GeneralVertex,Position)==0);
static_assert(offsetof(GeneralVertex,Normal)==0xc);
static_assert(offsetof(GeneralVertex,UV)==0x18);
static_assert(offsetof(GeneralVertex,Defaults)==0x20);
static_assert(offsetof(GeneralVertex,Flag70)==0x70);
struct VertexArrays { std::int32_t Count; std::uint8_t Pad4[4]; Vec3* Positions; Vec3* Normals; Vec2* UVs; std::uint8_t* Flags; };
static_assert(offsetof(VertexArrays,Count)==0);
static_assert(offsetof(VertexArrays,Positions)==8);
static_assert(offsetof(VertexArrays,Normals)==0x10);
static_assert(offsetof(VertexArrays,UVs)==0x18);
static_assert(offsetof(VertexArrays,Flags)==0x20);
std::uint64_t Saturated_Bytes(std::int32_t count,std::uint64_t stride) {
    const auto value=static_cast<std::uint64_t>(static_cast<std::int64_t>(count)); return value>UINT64_MAX/stride?UINT64_MAX:value*stride;
}
struct RayBoxQuery { Vec3 Minimum,Maximum,Origin,Direction; float Parameter; std::uint8_t Inside; std::uint8_t Pad35[3]; std::int32_t Axis,Side; };
static_assert(sizeof(RayBoxQuery)==0x40);
static_assert(offsetof(RayBoxQuery,Minimum)==0);
static_assert(offsetof(RayBoxQuery,Maximum)==0xc);
static_assert(offsetof(RayBoxQuery,Origin)==0x18);
static_assert(offsetof(RayBoxQuery,Direction)==0x24);
static_assert(offsetof(RayBoxQuery,Parameter)==0x30);
static_assert(offsetof(RayBoxQuery,Inside)==0x34);
static_assert(offsetof(RayBoxQuery,Axis)==0x38);
static_assert(offsetof(RayBoxQuery,Side)==0x3c);
struct RayResult { std::uint8_t WantPoint; std::uint8_t Inside; std::uint8_t Pad2[2]; float Distance; std::uint32_t Unused8; Vec3 Normal; Vec3 Point; };
static_assert(offsetof(RayResult,WantPoint)==0);
static_assert(offsetof(RayResult,Inside)==1);
static_assert(offsetof(RayResult,Distance)==4);
static_assert(offsetof(RayResult,Normal)==0xc);
static_assert(offsetof(RayResult,Point)==0x18);
Vec3 Transform_Point(const Matrix34& m,const Vec3& v) {
    Vec3 out;
    out.X=((v.X*m.Row[0][0]+v.Y*m.Row[0][1])+v.Z*m.Row[0][2])+m.Row[0][3];
    out.Y=((v.Y*m.Row[1][1]+v.X*m.Row[1][0])+v.Z*m.Row[1][2])+m.Row[1][3];
    out.Z=((v.Y*m.Row[2][1]+v.X*m.Row[2][0])+v.Z*m.Row[2][2])+m.Row[2][3]; return out;
}
Vec3 Transform_Normal(const Matrix34& m,const Vec3& v) {
    return {(v.X*m.Row[0][0]+v.Y*m.Row[0][1])+v.Z*m.Row[0][2],(v.Y*m.Row[1][1]+v.X*m.Row[1][0])+v.Z*m.Row[1][2],(v.Y*m.Row[2][1]+v.X*m.Row[2][0])+v.Z*m.Row[2][2]};
}
// MSVC unordered_map<string,byte>: list nodes and pairs of bucket iterators.
struct HashNode { HashNode* Next; HashNode* Previous; String Key; std::uint8_t Value; std::uint8_t Pad31[7]; };
static_assert(sizeof(HashNode)==0x38);
static_assert(offsetof(HashNode,Next)==0);
static_assert(offsetof(HashNode,Previous)==8);
static_assert(offsetof(HashNode,Key)==0x10);
static_assert(offsetof(HashNode,Value)==0x30);
struct Bucket { HashNode* First; HashNode* Last; };
static_assert(sizeof(Bucket)==0x10);
struct HashMap { std::uint32_t Unknown; float MaxLoad; HashNode* Head; std::uint64_t Size; Bucket* Buckets; void* BucketEnd; void* BucketCapacity; std::uint64_t Mask; std::uint64_t BucketCount; };
static_assert(offsetof(HashMap,MaxLoad)==4);
static_assert(offsetof(HashMap,Head)==8);
static_assert(offsetof(HashMap,Size)==0x10);
static_assert(offsetof(HashMap,Buckets)==0x18);
static_assert(offsetof(HashMap,Mask)==0x30);
static_assert(offsetof(HashMap,BucketCount)==0x38);
struct HashPosition { HashNode* Before; HashNode* Found; };
static_assert(sizeof(HashPosition)==0x10);
static_assert(offsetof(HashPosition,Before)==0);
static_assert(offsetof(HashPosition,Found)==8);
float Unsigned_Float(std::uint64_t value) {
    if(value<0x8000000000000000ull) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1))); return half+half;
}
std::uint8_t* Hash_Insert(HashMap* map,String* key,bool move) {
    const auto hash=static_cast<std::uint64_t>(reimpl::original<std::int64_t(*)(void*,const String*)>(0x14011f9c0)(map,key));
    HashPosition position; leaf::Find_String_Hash_Position_KO(map,&position,key,hash);
    if(position.Found) return &position.Found->Value;
    if(map->Size==0x492492492492492ull) {
        reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x140800768)); __assume(0);
    }
    auto* node=static_cast<HashNode*>(game_stl::Game_New(0x38));
    if(move) {
        node->Key.Pointer=nullptr; node->Key.Size=0; node->Key.Capacity=0;
        std::memcpy(&node->Key,key,16); std::memcpy(&node->Key.Size,&key->Size,16);
        key->Size=0; key->Capacity=15; key->Buffer[0]=0;
    } else leaf::Copy_String_Construct(&node->Key,key);
    node->Value=0;
    auto count=map->Size;
    const float load=Unsigned_Float(count+1)/Unsigned_Float(map->BucketCount);
    if(load>map->MaxLoad) {
        leaf::Grow_String_Nodes_NB(map); HashPosition updated;
        auto* result=static_cast<HashPosition*>(leaf::Find_String_Hash_Position_KO(map,&updated,&node->Key,hash));
        position=*result; count=map->Size;
    }
    auto* before=position.Before; auto* previous=before->Previous;
    map->Size=count+1; node->Next=before; node->Previous=previous; previous->Next=node; before->Previous=node;
    auto& bucket=map->Buckets[map->Mask&hash];
    if(bucket.First==map->Head) { bucket.First=node; bucket.Last=node; }
    else if(bucket.First==before) bucket.First=node;
    else if(bucket.Last==previous) bucket.Last=node;
    return &node->Value;
}
} // namespace
namespace leaf {
void Load_Bone_Record_QI(void* self,std::int32_t index,void* reader) {
    engine::animation::Read_Skeleton_Bone(self,index,reader);
}
// Registration moved to anim/skeleton.cpp.

void Decode_Vertex_Arrays_QI(void* self,const void* vertices,std::int32_t count,std::int32_t format) {engine::graphics::Decode_Mesh_Snapshot(self,vertices,count,format);}
bool Intersect_Transformed_Box_QI(const void* segment,const float* bounds,const void* matrix,void* output) {
    auto* transform=static_cast<const Matrix34*>(matrix); auto* result=static_cast<RayResult*>(output);
    Matrix34 copy=*transform; float local[16]; // original output span is 0x40 bytes before saved xmm11
    Invert_Uniform_Scale_Transform_BW(&copy,local); std::memcpy(&copy,local,sizeof copy);
    Transform_Segment_Length_JO(local,static_cast<const float*>(segment),reinterpret_cast<const float*>(&copy));
    const Vec3 origin{local[0],local[1],local[2]}; const Vec3 direction{local[6],local[7],local[8]};
    RayBoxQuery query; query.Minimum={bounds[0]-bounds[3],bounds[1]-bounds[4],bounds[2]-bounds[5]}; query.Maximum={bounds[0]+bounds[3],bounds[4]+bounds[1],bounds[5]+bounds[2]}; query.Origin=origin; query.Direction=direction;
    if(!Ray_Box_Candidate_CE(&query)) return false;
    if(query.Inside) result->Inside=1;
    else {
        if(!(result->Distance>query.Parameter)) return false;
        result->Distance=query.Parameter;
        // Exact six original axis/side normals, also used by native Query_Ray_Box.
        constexpr Vec3 normals[6]={{-1,0,0},{1,0,0},{0,-1,0},{0,1,0},{0,0,-1},{0,0,1}};
        result->Normal=normals[static_cast<std::int64_t>(query.Side)+static_cast<std::int64_t>(query.Axis)*2];
        if(result->WantPoint && reinterpret_cast<std::uintptr_t>(&result->Point)!=0) {
            result->Point.Z=origin.Z+direction.Z*query.Parameter; result->Point.Y=origin.Y+direction.Y*query.Parameter; result->Point.X=direction.X*query.Parameter+origin.X;
        }
    }
    result->Point=Transform_Point(*transform,result->Point); result->Normal=Transform_Normal(*transform,result->Normal); return true;
}
REIMPL_REPLACE(0x14020c850,leaf::Intersect_Transformed_Box_QI);
std::uint8_t* Hash_Insert_Move_QI(void* self,void* key) { return Hash_Insert(static_cast<HashMap*>(self),static_cast<String*>(key),true); }
REIMPL_REPLACE(0x14021b410,leaf::Hash_Insert_Move_QI);
std::uint8_t* Hash_Insert_Copy_QI(void* self,const void* key) { return Hash_Insert(static_cast<HashMap*>(self),const_cast<String*>(static_cast<const String*>(key)),false); }
REIMPL_REPLACE(0x14021b5b0,leaf::Hash_Insert_Copy_QI);
} // namespace leaf
