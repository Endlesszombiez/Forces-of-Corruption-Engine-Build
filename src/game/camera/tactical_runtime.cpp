#include "tactical_runtime.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include "game/foundation/property_registry.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/core/debug.hpp"
#include "game/xml/document.hpp"
#include <windows.h>

namespace engine::camera {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Cubic_Table {
    Delete Destroy;
    void(*Append)(void*,float,float);
    float(*Evaluate)(void*,float);
    void(*Bounds)(void*,std::uint32_t*,std::uint32_t*);
};
void* Delete_Interpolator(void* p,std::uint32_t flags);
const Cubic_Table base_curve_table{Delete_Interpolator,
    +[](void*,float,float){std::abort();},+[](void*,float)->float{std::abort();},
    +[](void*,std::uint32_t*,std::uint32_t*){std::abort();}};
const Cubic_Table curve_table{Delete_Cubic_Interpolator,leaf::Append_Point_SU,leaf::Evaluate_Spline_WH,leaf::Get_Spline_Bounds_WR};
void* Delete_Interpolator(void* p,std::uint32_t flags){*static_cast<const void**>(p)=&base_curve_table;if(flags&1)foundation::Deallocate_Sized(p,8);return p;}
Tactical_Options Defaults() noexcept {
    Tactical_Options s{};
    s.PitchDefault=45;s.PitchMin=34;s.PitchMax=80;s.PitchPerMouse=-1.5f;s.NearFraction=-1;
    s.YawMin=-360;s.YawMax=360;s.YawPerMouse=1.5f;
    s.FovDefault=30;s.FovMin=10;s.FovMax=30;s.FovPerMouse=.1f;s.FovSmooth=.1f;
    s.DistanceDefault=900;s.DistanceMin=300;s.DistanceMax=900;s.DistancePerMouse=100;s.DistanceSmooth=.1f;
    s.PitchCurve.Table=&curve_table;s.DistanceCurve.Table=&curve_table;s.SplineSmooth=.1f;s.SplineSteps=10;
    s.OverviewDistance=900;s.OverviewPitch=62;s.OverviewFov=55;s.OverviewClicks=99;
    s.OverviewDistance2=1800;s.OverviewPitch2=90;s.OverviewFov2=70;
    s.HeightUpSmooth=.1f;s.HeightDownSmooth=.1f;s.MinHeight=10;s.NearClip=70;
    s.FarClip=7000;s.FadeBegin=7000;s.FadeEnd=7000;
    return s;
}
struct Settings_State {
    Tactical_Options Values[3]{Defaults(),Defaults(),Defaults()};
    bool Live[3]{true,true,true};
    Tactical_Database_Status Database{};
    Settings_State(){game_stl::Construct_Empty(&Database.Filename);}
    ~Settings_State(){for(unsigned i=0;i<3;++i)if(Live[i]){Delete_Cubic_Interpolator(&Values[i].DistanceCurve,0);Delete_Cubic_Interpolator(&Values[i].PitchCurve,0);}game_stl::Tidy(&Database.Filename);}
};
Settings_State& Settings() noexcept {static Settings_State state;return state;}
template<class T>T& At(void* p,std::size_t offset){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+offset);}
struct Ref_Table {std::uint32_t(*Add)(void*);std::uint32_t(*Release)(void*);Delete Destroy;void(*Dispose)(void*);};
std::uint32_t Add(void* p){return ++At<std::uint32_t>(p,8);}
std::uint32_t Release(void* p){const auto count=--At<std::uint32_t>(p,8);if(!count)(*static_cast<const Ref_Table**>(p))->Dispose(p);return count;}
void Dispose(void* p){(*static_cast<const Ref_Table**>(p))->Destroy(p,1);}
void* Delete_Ref(void* p,std::uint32_t flags);
const Ref_Table base_table{Add,Release,Delete_Ref,Dispose};
const Ref_Table controller_table{Add,Release,Delete_Tactical_Controller,Dispose};
void* Delete_Ref(void* p,std::uint32_t flags){*static_cast<const Ref_Table**>(p)=&base_table;if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;}
struct Vertices {const Delete* Table;void* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Vertices)==0x18);
const Delete vertices_table[]{Delete_Tactical_Vertices};
}
Tactical_Options* Tactical_Settings(Tactical_Kind kind) noexcept {
    auto& state=Settings();const auto i=static_cast<unsigned>(kind);
    if(!state.Live[i]){state.Values[i]=Defaults();state.Live[i]=true;}
    return &state.Values[i];
}
void Destroy_Tactical_Settings(Tactical_Kind kind) noexcept {
    auto& state=Settings();const auto i=static_cast<unsigned>(kind);if(!state.Live[i])return;
    Delete_Cubic_Interpolator(&state.Values[i].DistanceCurve,0);Delete_Cubic_Interpolator(&state.Values[i].PitchCurve,0);state.Live[i]=false;
}
void Install_Cubic_Interpolator_Table(void* p) noexcept {*static_cast<const void**>(p)=&curve_table;}
void* Delete_Cubic_Interpolator(void* p,std::uint32_t flags){
    auto* curve=static_cast<Cubic_Interpolator*>(p);curve->Table=&curve_table;
    if(curve->Points.First)game_stl::Free_Storage(&curve->Points);
    curve->Table=&base_curve_table;if(flags&1)foundation::Deallocate_Sized(p,0x28);return p;
}
REIMPL_REPLACE(0x1402c72c0,Delete_Cubic_Interpolator);
void* Create_Tactical_Controller(){
 auto* raw=foundation::Allocate(0x168);
 try{leaf::Construct_Tactical_Camera_KY(raw);}catch(...){foundation::Deallocate_Sized(raw,0x168);throw;}
 static_cast<RefCountClass*>(raw)->AddRef();return raw;
}
void* Replace_Tactical_Controller(void* previous,Controller_Initializer initialize,void* context){
 auto* candidate=Create_Tactical_Controller();
 try{if(initialize)initialize(candidate,context);if(previous)graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(previous));}
 catch(...){Delete_Tactical_Controller(candidate,1);throw;}
 return candidate;
}
void Install_Tactical_Controller(void* p) noexcept {*static_cast<const Ref_Table**>(p)=&controller_table;}
void Install_Tactical_Vertices(void* p) noexcept {static_cast<Vertices*>(p)->Table=vertices_table;}
void Destroy_Tactical_Vertices(void* p) noexcept {
    auto* v=static_cast<Vertices*>(p);Install_Tactical_Vertices(p);if(!v->Data)return;
    if(v->Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,v->Data);else foundation::Deallocate(v->Data);
    v->Data=nullptr;v->Count=0;v->Capacity&=0x80000000u;
}
REIMPL_REPLACE(0x1402ce320,Destroy_Tactical_Vertices);
void* Delete_Tactical_Vertices(void* p,std::uint32_t flags){Destroy_Tactical_Vertices(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
REIMPL_REPLACE(0x1402ce390,Delete_Tactical_Vertices);
void* Delete_Tactical_Controller(void* p,std::uint32_t flags){
    Destroy_Tactical_Vertices(static_cast<unsigned char*>(p)+0x150);*static_cast<const Ref_Table**>(p)=&base_table;
    if(flags&1)foundation::Deallocate_Sized(p,0x168);return p;
}
REIMPL_REPLACE(0x1402ce3d0,Delete_Tactical_Controller);
}

namespace engine::camera {

namespace {
void Copy_Curve_Points(Cubic_Interpolator& to,const Cubic_Interpolator& from){
 if(!from.Points.First)return;const auto count=from.Points.Last-from.Points.First;const auto capacity=from.Points.End-from.Points.First;
 auto* memory=static_cast<Interpolation_Point*>(foundation::Allocate(capacity*sizeof(Interpolation_Point)));
 if(count)std::memcpy(memory,from.Points.First,count*sizeof(Interpolation_Point));to.Points={memory,memory+count,memory+capacity};
}
struct Settings_Stage {
 Tactical_Options Values[3]{};
 Settings_Stage(){try{for(unsigned i=0;i<3;++i){const auto& from=*Tactical_Settings(static_cast<Tactical_Kind>(i));auto& to=Values[i];to=from;to.PitchCurve.Points={};to.DistanceCurve.Points={};Copy_Curve_Points(to.PitchCurve,from.PitchCurve);Copy_Curve_Points(to.DistanceCurve,from.DistanceCurve);}}catch(...){Clear();throw;}}
 void Clear()noexcept{for(auto& p:Values){Delete_Cubic_Interpolator(&p.DistanceCurve,0);Delete_Cubic_Interpolator(&p.PitchCurve,0);}}
 ~Settings_Stage(){Clear();}
};
struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Text{game_stl::String Value;Text(const std::string& s){game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,s.data(),s.size());}~Text(){game_stl::Tidy(&Value);}};
}
Tactical_Database_Status& Tactical_Database()noexcept{return Settings().Database;}
std::int32_t Initialize_Tactical_Database()noexcept{(void)Settings();return 0;}
std::uint8_t Tactical_Database_Loaded()noexcept{return Tactical_Database().Loaded;}
void Shutdown_Tactical_Database()noexcept{for(unsigned i=0;i<3;++i)Destroy_Tactical_Settings(static_cast<Tactical_Kind>(i));auto& p=Tactical_Database();game_stl::Tidy(&p.Filename);p.Loaded=0;p.Generation=0;}
void Parse_Tactical_Properties(void* context,void* cursor){if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);struct Restore{engine_xml::Document& Doc;engine_xml::Node* Start;bool Done=false;~Restore(){if(!Done)Doc.Selected=Start;}} restore{doc,doc.Selected};
 do{std::string name,text;engine_xml::Name(cursor,&name);engine_xml::Text(cursor,&text);if(!text.empty()){auto* indexes=static_cast<void**>(foundation::Property_Indexes());if(!leaf::Parse_Named_Property(indexes,&name,&text,context,foundation::Property_Tables()[69].Data,indexes[69],45,cursor,false))Debug_Printf("Warning: TacticalCameraConstantsClass::Parse_Database_Entry() - Unprocessed entry '%s'.\n",name.c_str());}}while(!engine_xml::Next(cursor));restore.Done=true;
}
bool Load_Tactical_Database(const char* filename){
 // Snapshot the stored c_str too: hot reload passes our own filename storage.
 const std::string path(filename);Document doc;if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,path,true))<0)return false;
 Settings_Stage stage;Text name(path);
 for(int i=0;i<doc.Value.Root->Children.ActiveCount;++i){auto* node=doc.Value.Root->Children.Vector[i];doc.Value.Selected=node;std::string tag,mode;engine_xml::Name(&doc.Value,&tag);engine_xml::Lookup(&doc.Value,"Name",&mode);if(tag!="TacticalCamera" || !engine_xml::Has_Children(&doc.Value))continue;
  Tactical_Options* target=nullptr;if(mode=="Land_Mode")target=&stage.Values[static_cast<unsigned>(Tactical_Kind::Land)];else if(mode=="Space_Mode")target=&stage.Values[static_cast<unsigned>(Tactical_Kind::Space)];else if(mode=="Unlocked")target=&stage.Values[static_cast<unsigned>(Tactical_Kind::Unlocked)];
  if(target){engine_xml::Enter(&doc.Value);Parse_Tactical_Properties(target,&doc.Value);doc.Value.Selected=node;}
 }
 // Commit is allocation-free; controllers keep borrowing the same options.
 for(unsigned i=0;i<3;++i)std::swap(*Tactical_Settings(static_cast<Tactical_Kind>(i)),stage.Values[i]);
 auto& metadata=Tactical_Database();std::swap(metadata.Filename,name.Value);++metadata.Generation;metadata.Loaded=1;return true;
}
std::uint64_t Reload_Tactical_Database(){const auto& p=Tactical_Database();if(!p.Loaded || !p.Filename.Size)return 0;Debug_Printf("Hot reloading tactical camera constants - %s\n",p.Filename.c_str());return Load_Tactical_Database(p.Filename.c_str());}
}
