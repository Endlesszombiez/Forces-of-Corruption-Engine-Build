#include "game/render/link_emitters.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/foundation/root_class.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace {
// DynamicVectorClass storage: allocation mode is the high capacity bit.
template<class T> struct Vector { void* Vtable; T* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Vector<int>, Data) == 8);
static_assert(offsetof(Vector<int>, Count) == 0x10);
static_assert(offsetof(Vector<int>, Capacity) == 0x14);
// Original record names unknown; initialization/copy evidence: 1403fdf40,
// 1403fe010 (32 bytes), 1402b72d2 / 1402b75dc (48 bytes).
struct Record32 { std::uint32_t Kind; std::uint32_t Padding04; std::uint64_t Object; std::int32_t Index; std::uint32_t Padding14; std::uint64_t State; };
static_assert(sizeof(Record32) == 0x20);
static_assert(offsetof(Record32, Kind) == 0);
static_assert(offsetof(Record32, Object) == 8);
static_assert(offsetof(Record32, Index) == 0x10);
static_assert(offsetof(Record32, State) == 0x18);
struct Record48 { std::uint32_t Kind; std::uint32_t Padding04; std::uint64_t Object; std::int32_t Index; std::uint32_t Values[6]; std::uint8_t Flags[3]; std::uint8_t Padding2f; };
static_assert(sizeof(Record48) == 0x30);
static_assert(offsetof(Record48, Kind) == 0);
static_assert(offsetof(Record48, Object) == 8);
static_assert(offsetof(Record48, Index) == 0x10);
static_assert(offsetof(Record48, Values) == 0x14);
static_assert(offsetof(Record48, Flags) == 0x2c);
void Initialize(std::uint64_t&) {}
void Initialize(Record32& r) { r.Kind=0; r.Object=0; r.Index=-1; r.State=0; }
void Initialize(Record48& r) { r.Kind=0; r.Object=0; r.Index=-1; for(auto& v:r.Values)v=0; for(auto& f:r.Flags)f=0; }
void Copy(std::uint64_t& d,const std::uint64_t& s) { d=s; }
void Copy(Record32& d,const Record32& s) { d=s; }
void Copy(Record48& d,const Record48& s) { d.Kind=s.Kind; d.Object=s.Object; d.Index=s.Index; for(int i=0;i<6;++i)d.Values[i]=s.Values[i]; for(int i=0;i<3;++i)d.Flags[i]=s.Flags[i]; }
HANDLE Heap() { return (*reimpl::at<HANDLE (WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void Heap_Free(void* p) { (*reimpl::at<BOOL (WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(Heap(),0,p); }
void* Heap_Allocate(std::uint64_t n) { return (*reimpl::at<LPVOID (WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(Heap(),0,n); }
void* Heap_Reallocate(void* p,std::uint64_t n) { return (*reimpl::at<LPVOID (WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(Heap(),0,p,n); }
std::int32_t Capacity(std::uint32_t value) { return static_cast<std::int32_t>(value << 1) >> 1; }
template<class T> void Resize(Vector<T>* v,std::uint32_t requested,std::uint8_t set_count,std::uint8_t preserve) {
    const auto count=static_cast<std::int32_t>(requested);
    const auto elements=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    T* old=v->Data;
    if (!requested) {
        if(old) { if(v->Capacity&0x80000000u)Heap_Free(old); else reimpl::call<void>(0x140769c94,old); v->Capacity&=0x80000000u; v->Data=nullptr; v->Count=0; }
    } else {
        T* fresh;
        if(v->Capacity&0x80000000u) {
            fresh=static_cast<T*>(old?Heap_Reallocate(old,elements*sizeof(T)):Heap_Allocate(elements*sizeof(T)));
        } else {
            const auto bytes=elements>std::numeric_limits<std::uint64_t>::max()/sizeof(T)?std::numeric_limits<std::uint64_t>::max():elements*sizeof(T);
            fresh=reimpl::call<T*>(0x140769c9c,bytes);
            if(fresh)for(std::uint64_t i=0;i<elements;++i)Initialize(fresh[i]);
            if(old) {
                if(preserve) { const auto limit=count<Capacity(v->Capacity)?count:Capacity(v->Capacity); for(std::int32_t i=0;i<limit;++i)Copy(fresh[i],v->Data[i]); }
                reimpl::call<void>(0x140769c94,v->Data);
            }
        }
        v->Data=fresh;
        v->Capacity=(v->Capacity&0x80000000u)|(requested&0x7fffffffu);
        v->Count=old?(v->Count<count?v->Count:count):0;
    }
    if(set_count)v->Count=Capacity(v->Capacity);
}
// Terrain color grid: dimensions and embedded DynamicVectorClass<alTerrain::Vert>.
struct ColorGrid { std::uint8_t Padding[0x10]; std::int32_t Width,Height; Vector<std::uint32_t> Colors; };
static_assert(offsetof(ColorGrid,Width)==0x10);
static_assert(offsetof(ColorGrid,Height)==0x14);
static_assert(offsetof(ColorGrid,Colors)==0x18);
}
namespace leaf {
void Resize_Record32_Vector_NU(void* self,std::uint32_t n,std::uint8_t set,std::uint8_t copy) { Resize(static_cast<Vector<Record32>*>(self),n,set,copy); }
REIMPL_REPLACE(0x1403fde60,leaf::Resize_Record32_Vector_NU);
void Resize_Qword_Vector_NU(void* self,std::uint32_t n,std::uint8_t set,std::uint8_t copy) { Resize(static_cast<Vector<std::uint64_t>*>(self),n,set,copy); }
REIMPL_REPLACE(0x1404f5b00,leaf::Resize_Qword_Vector_NU);
void Resize_Record48_Vector_NU(void* self,std::uint32_t n,std::uint8_t set,std::uint8_t copy) {
    if(!n) { foundation::free_dynamic_vector_storage(self); auto* v=static_cast<Vector<Record48>*>(self); if(set)v->Count=Capacity(v->Capacity); }
    else Resize(static_cast<Vector<Record48>*>(self),n,set,copy);
}
REIMPL_REPLACE(0x1402b7230,leaf::Resize_Record48_Vector_NU);
// Original name unknown. Wraps coordinates once, rather than using modulo.
void Shift_Terrain_Colors_NU(void* self,std::int32_t dx,std::int32_t dy) {
    auto* grid=static_cast<ColorGrid*>(self);
    Vector<std::uint32_t> temp;
    temp.Vtable=reimpl::at<void>(0x140818f08);
    temp.Data=nullptr;
    std::uint32_t capacity=0;
    const auto total=static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Width)*static_cast<std::uint32_t>(grid->Height));
    if(total) {
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(total));
        const auto bytes=count>UINT64_MAX/4?UINT64_MAX:count*4;
        temp.Data=reimpl::call<std::uint32_t*>(0x140769c9c,bytes);
        if(temp.Data)for(std::uint64_t i=0;i<count;++i)temp.Data[i]=0xff000000;
        capacity=static_cast<std::uint32_t>(total)&0x7fffffffu;
    }
    temp.Count=Capacity(capacity);
    if(temp.Data) { reimpl::call<void>(0x140769c94,temp.Data); temp.Data=nullptr; temp.Count=0; }
    capacity=grid->Colors.Capacity;
    temp.Capacity=capacity;
    if(Capacity(capacity)) {
        Resize_Color_Vector_NP(&temp,static_cast<std::uint32_t>(Capacity(capacity)),0,1);
        for(std::int32_t i=0;i<grid->Colors.Count;++i)temp.Data[i]=grid->Colors.Data[i];
    }
    auto height=grid->Height;
    if(height>0) {
        auto width=grid->Width;
        for(std::int32_t y=-dy;y+dy<height;++y) {
            const auto sy=y>=height?y-height:(y<0?y+height:y);
            for(std::int32_t x=-dx; x+dx<width; ++x) {
                const auto sx=x>=width?x-width:(x<0?x+width:x);
                grid->Colors.Data[(y+dy)*width+x+dx]=temp.Data[width*sy+sx];
                width=grid->Width;
            }
            height=grid->Height;
        }
    }
    if(temp.Data) { if(capacity&0x80000000u)Heap_Free(temp.Data); else reimpl::call<void>(0x140769c94,temp.Data); }
}
REIMPL_REPLACE(0x140131db0,leaf::Shift_Terrain_Colors_NU);
}

namespace {
// Music stream controller: field accesses established by 14022c030.
struct AudioOwner { std::uint8_t Pad[0xff0]; void* Driver; };
static_assert(offsetof(AudioOwner,Driver)==0xff0);
struct Music {
    AudioOwner* Owner; std::uint8_t Enabled; std::uint8_t Pad09[3]; std::int32_t Paused;
    std::uint8_t Pad10[8]; void* Stream; float Volume,Target,Fade;
    std::uint8_t Stopping,Loop; std::uint8_t Pad2e[2]; std::uint32_t Id;
    std::uint8_t Pad34[4]; void* Previous; float PreviousVolume; std::uint32_t PreviousState;
    float PreviousFade; std::uint8_t PreviousStopping; std::uint8_t Pad4d[3]; std::uint32_t PreviousId;
};
#define CHECK(T,F,O) static_assert(offsetof(T,F)==O)
CHECK(Music,Owner,0); CHECK(Music,Enabled,8); CHECK(Music,Paused,0xc); CHECK(Music,Stream,0x18);
CHECK(Music,Volume,0x20); CHECK(Music,Target,0x24); CHECK(Music,Fade,0x28); CHECK(Music,Stopping,0x2c); CHECK(Music,Loop,0x2d); CHECK(Music,Id,0x30);
CHECK(Music,Previous,0x38); CHECK(Music,PreviousVolume,0x40); CHECK(Music,PreviousState,0x44); CHECK(Music,PreviousFade,0x48); CHECK(Music,PreviousStopping,0x4c); CHECK(Music,PreviousId,0x50);
// PacketClass secondary RefCountClass vtable, installed at +0x60 by 14023bc40.
struct Packet { std::uint8_t Pad[0x50]; void* Membership; std::uint8_t Pad58[8]; void* Reference; };
CHECK(Packet,Membership,0x50); CHECK(Packet,Reference,0x60);
struct PacketPool { std::int32_t Size; std::uint8_t Pad04[4]; std::uint8_t Available[0x48]; std::uint8_t All[0x48]; std::uint8_t* Buffer; CRITICAL_SECTION Lock; };
CHECK(PacketPool,Size,0); CHECK(PacketPool,Available,8); CHECK(PacketPool,All,0x50); CHECK(PacketPool,Buffer,0x98); CHECK(PacketPool,Lock,0xa0);
template<class F> F Slot(void* p,std::size_t i) { return (*static_cast<F**>(p))[i]; }
// Original name unknown. Chunk IDs and exact payload widths from 14034024f..2fb.
struct SavedState {
    std::uint8_t Pad00[0x18]; std::uint32_t Field18,Field1c,Field20,Field24,Field28;
    std::uint8_t Pad2c[4]; Vector<void*> Primary,Secondary;
    std::uint32_t Field60; std::uint8_t Pad64[4]; std::uint32_t Field68,Field6c,Triple70[3];
    std::uint8_t Flag7c,Flag7d,Flag7e,Pad7f; std::uint32_t Field80,Field84;
};
CHECK(SavedState,Field18,0x18); CHECK(SavedState,Field1c,0x1c); CHECK(SavedState,Field20,0x20); CHECK(SavedState,Field24,0x24); CHECK(SavedState,Field28,0x28);
CHECK(SavedState,Primary,0x30); CHECK(SavedState,Secondary,0x48); CHECK(SavedState,Field60,0x60); CHECK(SavedState,Field68,0x68); CHECK(SavedState,Field6c,0x6c); CHECK(SavedState,Triple70,0x70);
CHECK(SavedState,Flag7c,0x7c); CHECK(SavedState,Flag7d,0x7d); CHECK(SavedState,Flag7e,0x7e); CHECK(SavedState,Field80,0x80); CHECK(SavedState,Field84,0x84);
}
namespace leaf {


std::uint32_t Load_Saved_State_NU(void* self,void* input) {
    auto* state=static_cast<SavedState*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    foundation::free_dynamic_vector_storage(&state->Primary);
    foundation::free_dynamic_vector_storage(&state->Secondary);
    std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0) {
            while(reader->Open_Chunk()) {
                Vector<void*>* vector=nullptr;
                const auto child=reader->Cur_Chunk_Id();
                if(child==4)vector=&state->Primary; else if(child==5)vector=&state->Secondary;
                if(vector) {
                    const auto ok=Load_Game_Object_References(reader,vector);
                    if(ok)for(std::int32_t i=0;i<vector->Count;++i)foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&vector->Data[i]),reinterpret_cast<std::uint64_t>(vector->Data[i]),0,0);
                    result&=static_cast<std::uint8_t>(ok);
                }
                reader->Close_Chunk();
            }
        } else if(id==1) {
            while(reader->Open_Micro_Chunk()) {
                void* destination=nullptr; std::int32_t size=4;
                switch(reader->Cur_Micro_Chunk_Id()) {
                    case 0:destination=&state->Field18;break;
                    case 1:destination=&state->Field1c;break;
                    case 2:destination=&state->Field24;break;
                    case 3:destination=&state->Field20;break;
                    case 6:destination=&state->Field60;break;
                    case 7:destination=&state->Field68;break;
                    case 8:destination=&state->Field6c;break;
                    case 9:destination=state->Triple70;size=12;break;
                    case 10:destination=&state->Flag7c;size=1;break;
                    case 11:destination=&state->Flag7e;size=1;break;
                    case 12:destination=&state->Field80;break;
                    case 13:destination=&state->Field84;break;
                    case 14:destination=&state->Flag7d;size=1;break;
                    case 15:destination=&state->Field28;break;
                    default:break;
                }
                if(destination)reader->Read(destination,size,nullptr);
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140340140,leaf::Load_Saved_State_NU);
}

namespace {
struct PositionObject { std::uint8_t Pad[0x78]; float X,Y,Z; };
CHECK(PositionObject,X,0x78); CHECK(PositionObject,Y,0x7c); CHECK(PositionObject,Z,0x80);
struct EmitterLink { void* Object; std::int32_t TargetId; float Length,Progress; std::uint8_t Dirty; std::uint8_t Pad15[3]; };
static_assert(sizeof(EmitterLink)==0x18);
CHECK(EmitterLink,Object,0); CHECK(EmitterLink,TargetId,8); CHECK(EmitterLink,Length,0xc); CHECK(EmitterLink,Progress,0x10); CHECK(EmitterLink,Dirty,0x14);
struct EmitterLinks { std::uint8_t Pad[0x320]; EmitterLink* First; EmitterLink* Last; };
CHECK(EmitterLinks,First,0x320); CHECK(EmitterLinks,Last,0x328);
struct Mode { std::uint8_t Pad[0x18]; void* ObjectManager; };
CHECK(Mode,ObjectManager,0x18);
struct EmitterState { std::uint8_t Pad[0x338]; std::uint8_t Enabled; };
CHECK(EmitterState,Enabled,0x338);
struct Matrix { float Values[12]; };
static_assert(sizeof(Matrix)==0x30);
CHECK(Matrix,Values,0);
}
namespace leaf {
void Update_Emitter_Links_NU(void*,void* origin,void* links) {
    if(!origin || !links)return;
    auto* list=static_cast<EmitterLinks*>(links);
    if(list->First==list->Last)return;
    void* manager=(*engine::modes::Manager_Field<Mode*,0x38>())->ObjectManager;
    const auto* position=static_cast<PositionObject*>(origin);
    const float px=position->X,py=position->Y,pz=position->Z;
    std::uint32_t i=0;
    if(list->Last-list->First==0)return;
    do {
        auto* link=&list->First[i];
        void* emitter=leaf::Find_Object_Emitter_NS(link);
        if(emitter) {
            auto* target=static_cast<PositionObject*>(::collision::Find_Object_By_Id(manager,static_cast<std::uint32_t>(link->TargetId)));
            if(!target)engine::graphics::Set_Link_Emitter_Enabled(emitter,0);
            else {
                if(link->Progress<0 || link->Dirty) {
                    float x=target->X-px,y=target->Y-py,z=target->Z-pz;
                    float tx=(py*0.0f+px)+pz*0.0f+0.0f;
                    float ty=(px*0.0f+py)+pz*0.0f+0.0f;
                    float tz=(px*0.0f+py*0.0f)+pz+0.0f;
                    const auto root=foundation::Square_Root;
                    const float distance=root((x*x+y*y)+z*z);
                    if(distance>0) { const float inverse=1.0f/distance; x*=inverse; y*=inverse; z*=inverse; }
                    float ax=y*(z+1.0f)-z*(y+1.0f);
                    float az=x*(y+1.0f)-y*(x+1.0f);
                    float ay=-(x*(z+1.0f)-(x+1.0f)*z);
                    float length=root((ax*ax+ay*ay)+az*az);
                    if(length>0) { const float inverse=1.0f/length; ax*=inverse; ay*=inverse; az*=inverse; }
                    float bx=z*ay-y*az;
                    float by=-(z*ax-az*x);
                    float bz=y*ax-x*ay;
                    length=root((bx*bx+by*by)+bz*bz);
                    if(length>0) { const float inverse=1.0f/length; bx*=inverse; by*=inverse; bz*=inverse; }
                    const float offset=*engine::config::Game_Constants_Field<float,0x11f54>();
                    tx+=((bx*0.0f+ax*0.0f)+x*offset);
                    ty+=((by*0.0f+ay*0.0f)+y*offset);
                    // Preserve the original reversed order of the two zero products.
                    tz+=((az*0.0f+bz*0.0f)+z*offset);
                    Matrix matrix{{bx,ax,x,tx,by,ay,y,ty,bz,az,z,tz}};
                    link->Length=distance-offset*2.0f;
                    // alEmitter (type descriptor 140a124d8), slot 11; 14013f7c0
                    // reads (this, pointer to twelve float matrix values), no extra args.
                    using SetTransform=void (*)(void*,const Matrix*);
                    Slot<SetTransform>(emitter,11)(emitter,&matrix);
                    link->Dirty=0;
                    if(link->Progress<0)link->Progress=0;
                }
                auto* state=reinterpret_cast<EmitterState*>(::tiny::Get_Qword_Field<0xd0>(emitter));
                if(state) {
                    state->Enabled=1;
                    engine::graphics::Set_Link_Emitter_Poses(state,link->Progress,*engine::config::Game_Constants_Field<float,0x11f50>(),link->Length);
                    if(!(1.0f>link->Progress))link->Progress=1.0f;
                    else link->Progress=1.0f/(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * *engine::config::Game_Constants_Field<float,0x11f58>())+link->Progress;
                }
            }
        }
        ++i;
    } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(list->Last-list->First));
}
REIMPL_REPLACE(0x1403fbfe0,leaf::Update_Emitter_Links_NU);
}

namespace {
// TacticalAIManagerClass members set by 1405f55f0's factories (slots 4..9).
struct AIManager {
    std::uint8_t Pad00[0x30]; std::uint32_t State,Mode;
    void* Perception; void* Goals; void* Planning; void* Execution; void* Learning; void* Templates;
    std::uint8_t Enabled,Initialized;
};
CHECK(AIManager,State,0x30); CHECK(AIManager,Mode,0x34); CHECK(AIManager,Perception,0x38); CHECK(AIManager,Goals,0x40); CHECK(AIManager,Planning,0x48); CHECK(AIManager,Execution,0x50); CHECK(AIManager,Learning,0x58); CHECK(AIManager,Templates,0x60); CHECK(AIManager,Enabled,0x68); CHECK(AIManager,Initialized,0x69);
struct LineReference { void* Line; void* Scene; void* Model; std::uint8_t Pad18[8]; };
CHECK(LineReference,Line,0); CHECK(LineReference,Scene,8); CHECK(LineReference,Model,0x10);
struct RouteStyle { std::uint32_t Kind; float ColorA[4],ColorB[4]; std::uint8_t Pad24[4]; game_stl::String Texture; std::uint8_t Pad48[8]; game_stl::String Name,Material; };
static_assert(sizeof(RouteStyle)==0x90);
CHECK(RouteStyle,ColorA,4); CHECK(RouteStyle,ColorB,0x14); CHECK(RouteStyle,Texture,0x28); CHECK(RouteStyle,Name,0x50); CHECK(RouteStyle,Material,0x70);
struct RouteLine { RouteStyle Styles[6]; game_stl::String Name; std::uint8_t Pad380[8]; game_stl::String Texture; std::uint8_t Pad3a8[8]; LineReference* Render; void* ActiveStyle; };
CHECK(RouteLine,Styles,0); CHECK(RouteLine,Name,0x360); CHECK(RouteLine,Texture,0x388); CHECK(RouteLine,Render,0x3b0); CHECK(RouteLine,ActiveStyle,0x3b8);
// Weather definitions, stride 0x48 (scalar) and 0x50 (triple).
struct ScalarWeather { game_stl::String Weather; float Value; std::uint8_t Pad24[4]; game_stl::String Resource; };
struct TripleWeather { game_stl::String Weather,Resource; float Values[3]; std::uint8_t Pad4c[4]; };
static_assert(sizeof(ScalarWeather)==0x48); static_assert(sizeof(TripleWeather)==0x50);
CHECK(ScalarWeather,Weather,0); CHECK(ScalarWeather,Value,0x20); CHECK(ScalarWeather,Resource,0x28);
CHECK(TripleWeather,Weather,0); CHECK(TripleWeather,Resource,0x20); CHECK(TripleWeather,Values,0x40);
struct WeatherRecord { std::uint32_t Kind; void* Resource; float Values[3]; };
static_assert(sizeof(WeatherRecord)==0x20);
CHECK(WeatherRecord,Kind,0); CHECK(WeatherRecord,Resource,8); CHECK(WeatherRecord,Values,0x10);
struct EnvironmentRecord { game_stl::String Name,Resource; float Values[2]; };
static_assert(sizeof(EnvironmentRecord)==0x48);
CHECK(EnvironmentRecord,Name,0); CHECK(EnvironmentRecord,Resource,0x20); CHECK(EnvironmentRecord,Values,0x40);
struct EnvironmentValue { void* Resource; float Values[2]; };
static_assert(sizeof(EnvironmentValue)==0x10);
CHECK(EnvironmentValue,Resource,0); CHECK(EnvironmentValue,Values,8);
struct WeatherOwner {
    std::uint8_t Pad00[0x60]; Vector<TripleWeather> Triples; Vector<ScalarWeather> Scalars; Vector<EnvironmentRecord> Environments;
    Vector<WeatherRecord> ScalarGroups[5],TripleGroups[5]; EnvironmentValue Environment[8];
};
CHECK(WeatherOwner,Triples,0x60); CHECK(WeatherOwner,Scalars,0x78); CHECK(WeatherOwner,Environments,0x90); CHECK(WeatherOwner,ScalarGroups,0xa8); CHECK(WeatherOwner,TripleGroups,0x120); CHECK(WeatherOwner,Environment,0x198);
int Weather_Index(const game_stl::String& text) {
    // Compare the same bytes and lengths; no locale/case conversion.
    if(text.Size==5 && std::memcmp(text.c_str(),"CLEAR",5)==0)return 0;
    if(text.Size==4 && std::memcmp(text.c_str(),"RAIN",4)==0)return 1;
    if(text.Size==4 && std::memcmp(text.c_str(),"SNOW",4)==0)return 2;
    if(text.Size==9 && std::memcmp(text.c_str(),"SANDSTORM",9)==0)return 3;
    if(text.Size==3 && std::memcmp(text.c_str(),"ASH",3)==0)return 4;
    return -1;
}
void* Weather_Resource(const game_stl::String& text) {
    if(text.Size==4 && std::memcmp(text.c_str(),"None",4)==0)return nullptr;
    return leaf::Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&text);
}
void Append_Weather(Vector<WeatherRecord>* vector,const WeatherRecord& record) {
    const auto capacity=Capacity(vector->Capacity);
    if(capacity<=vector->Count) {
        auto growth=capacity/10; if(growth<10)growth=10;
        leaf::Resize_Indexed_Record_Vector_NQ(vector,capacity+growth,0,1);
    }
    // The original copies the complete stack record, including indeterminate
    // alignment padding. All semantic fields have been assigned before copying.
    std::memcpy(&vector->Data[vector->Count],&record,sizeof record);
    ++vector->Count;
}
}
namespace leaf {
std::uint8_t Save_Tactical_AI_Manager_NU(void* self,void* output,std::uint8_t flag) {
    auto* manager=static_cast<AIManager*>(self); auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t result=static_cast<std::uint8_t>(writer->Begin_Chunk(0))&1;
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)); result&=static_cast<std::uint8_t>(writer->Write(&manager->Initialized,1,nullptr)); result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1)); result&=static_cast<std::uint8_t>(writer->Write(&manager->Mode,4,nullptr)); result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2)); result&=static_cast<std::uint8_t>(writer->Write(&manager->State,4,nullptr)); result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(7)); result&=static_cast<std::uint8_t>(writer->Write(&manager->Enabled,1,nullptr)); result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    result&=static_cast<std::uint8_t>(writer->End_Chunk());
    if(manager->Initialized) {
        // AIPerceptionSystem (Galactic 1404e4110, Land/Space 1406b9840),
        // AIGoalSystem (1406ca9a0), AIPlanningSystem (1406bb440),
        // AIExecutionSystem (140526470), AILearningSystem (14058a9f0),
        // AITemplateSystem (1406bc490): slot 4, (this,writer,byte flag), AL.
        // Planning/Execution/Learning/Template implementations ignore the flag.
        using Save=std::uint8_t (*)(void*,void*,std::uint8_t);
        void** members[]={&manager->Perception,&manager->Goals,&manager->Planning,&manager->Execution,&manager->Learning,&manager->Templates};
        for(std::uint32_t i=0;i<6;++i)if(*members[i]) {
            result&=static_cast<std::uint8_t>(writer->Begin_Chunk(i+1));
            void* child=*members[i];
            result&=Slot<Save>(child,4)(child,writer,flag);
            result&=static_cast<std::uint8_t>(writer->End_Chunk());
        }
    }
    return result;
}
REIMPL_REPLACE(0x1405f5830,leaf::Save_Tactical_AI_Manager_NU);
void Destroy_Trade_Route_Line_NU(void* self) {
    auto* route=static_cast<RouteLine*>(self);
    if(route->Render) Delete_Line_Holder_PG(route->Render,1);
    route->Render=nullptr;
    route->Texture.Size=0;
    const_cast<char*>(route->Texture.c_str())[0]=0;
    route->ActiveStyle=nullptr;
    game_stl::Tidy(&route->Texture);
    game_stl::Tidy(&route->Name);
    for(int i=5;i>=0;--i) {
        auto* style=&route->Styles[i];
        game_stl::Tidy(&style->Material); game_stl::Tidy(&style->Name); game_stl::Tidy(&style->Texture);


    }
}
REIMPL_REPLACE(0x1405c22e0,leaf::Destroy_Trade_Route_Line_NU);
void Rebuild_Weather_Groups_NU(void* self) {
    audio::Weather_Audio_Operation operation;
    auto* owner=static_cast<WeatherOwner*>(self);
    for(int i=0;i<5;++i) {
        foundation::free_dynamic_vector_storage(&owner->ScalarGroups[i]);
        foundation::free_dynamic_vector_storage(&owner->TripleGroups[i]);
    }
    for(auto& environment:owner->Environment) { environment.Resource=nullptr; environment.Values[0]=0; environment.Values[1]=0; }
    const auto scalar_count=owner->Scalars.Count;
    for(std::int32_t i=0;i<scalar_count;++i) {
        auto* source=&owner->Scalars.Data[i]; const auto index=Weather_Index(source->Weather);
        if(index<0)continue;
        WeatherRecord record; record.Kind=0; record.Resource=Weather_Resource(source->Resource);
        record.Values[0]=source->Value; record.Values[1]=0; record.Values[2]=0;
        Append_Weather(&owner->ScalarGroups[index],record);
    }
    const auto triple_count=owner->Triples.Count;
    for(std::int32_t i=0;i<triple_count;++i) {
        auto* source=&owner->Triples.Data[i]; const auto index=Weather_Index(source->Weather);
        if(index<0)continue;
        WeatherRecord record; record.Kind=1; record.Resource=Weather_Resource(source->Resource);
        record.Values[0]=source->Values[0]; record.Values[1]=source->Values[1]; record.Values[2]=source->Values[2];
        Append_Weather(&owner->TripleGroups[index],record);
    }
    const auto environment_count=owner->Environments.Count;
    for(std::int32_t i=0;i<environment_count;++i) {
        auto* source=&owner->Environments.Data[i]; std::uint32_t index=0xffffffffu;
        // EnumConversionClass<MapEnvironmentType>, global set by 1405e8770;
        // slot 4 -> thunk 1401dc260 / 1401dc270: bool(this,String*,uint32*).
        using Convert=bool (*)(void*,const game_stl::String*,std::uint32_t*);
        void* converter=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Map_Environment);
        if(Slot<Convert>(converter,4)(converter,&source->Name,&index) && index<8) {
            void* resource=Weather_Resource(source->Resource);
            owner->Environment[index].Resource=resource;
            owner->Environment[index].Values[0]=source->Values[0]; owner->Environment[index].Values[1]=source->Values[1];
        }
    }
}
REIMPL_REPLACE(0x1403239f0,leaf::Rebuild_Weather_Groups_NU);
}

namespace {
// PlanetPerceptualEvaluatorClass callback installed by 14065f7b0.
struct PlanetEvaluator { std::uint8_t Pad[0x98]; IRootClass* Planet; };
CHECK(PlanetEvaluator,Planet,0x98);
// Evaluation context -> AIPlayerClass -> AIPerceptionSystemClass. The same
// ownership chain is used by RootLookupPerceptualEvaluator (1406df800).
struct EvaluationManager { std::uint8_t Pad[0x40]; void* Perception; };
struct EvaluationContext { std::uint8_t Pad[0x58]; EvaluationManager* Manager; };
CHECK(EvaluationManager,Perception,0x40); CHECK(EvaluationContext,Manager,0x58);
struct TargetVector { void** First; void** Last; };
CHECK(TargetVector,First,0); CHECK(TargetVector,Last,8);
}
namespace leaf {
bool Evaluate_Planet_Relative_Value_NU(void* self,void* input,double* output) {
    auto* evaluator=static_cast<PlanetEvaluator*>(self);
    // GameObjectClass IRootClass slot 2, 140395ac0:
    // (this, int32 interface id) -> pointer. Query 3 is PlanetaryBehavior.
    void* behavior=evaluator->Planet->Get_Interface(3);
    if(!behavior)return false;
    using Value=std::int32_t (*)(void*,void*);
    const auto get_value=reimpl::original<Value>(0x1403f95f0);
    const auto value=get_value(behavior,evaluator->Planet);
    if(!value) { *output=0; return true; }
    void* perception=static_cast<EvaluationContext*>(input)->Manager->Perception;
    if(!perception)return false;
    // AIPerceptionSystemClass slot 8: Galactic 1404e1e00 and Land/Space
    // 1406b9130 all return the target vector; no further parameters.
    using Targets=TargetVector* (*)(void*);
    auto* targets=Slot<Targets>(perception,8)(perception);
    std::int32_t maximum=0;
    std::uint32_t index=0;
    if(targets->Last-targets->First) {
        do {
            // AITargetLocationClass slot 6: Planet/TacticalUnit 1406021a0
            // returns GameObjectClass*; TacticalRegion 14017d070 returns null.
            using Object=IRootClass* (*)(void*);
            void* target=targets->First[index];
            auto* object=Slot<Object>(target,6)(target);
            void* other_behavior=object->Get_Interface(3);
            target=targets->First[index];
            auto* other_object=Slot<Object>(target,6)(target);
            const auto other=get_value(other_behavior,other_object);
            if(other>maximum)maximum=other;
            ++index;
        } while(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(targets->Last-targets->First));
    }
    *output=maximum?static_cast<double>(value)/static_cast<double>(maximum):0;
    return true;
}
REIMPL_REPLACE(0x14065f200,leaf::Evaluate_Planet_Relative_Value_NU);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65f200(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Planet_Relative_Value_NU(self,context,const_cast<double*>(output)))!=0;}
}
