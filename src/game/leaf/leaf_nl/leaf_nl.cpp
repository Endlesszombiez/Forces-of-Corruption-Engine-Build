#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/players/index_lookup.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/control_notification.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/io/story_log.hpp"
#include "game/render/ref_count.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/behavior_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/formatting.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Indirect-call recovery group nl. Original routine names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <xmmintrin.h>
#include <cstdarg>
#include <malloc.h>

namespace {
// RefCountClass slots 0/1: 1401f92b0 reads rcx only, returns new count;
// 1401f92c0 reads rcx only and returns the remaining count in eax.
void Add_Ref(void* object) {
    using Fn=std::uint32_t (*)(void*);
    (*static_cast<Fn**>(object))[0](object);
}
void Release_Ref(void* object) {
    using Fn=std::uint32_t (*)(void*);
    (*static_cast<Fn**>(object))[1](object);
}
struct Matrix { float Values[12]; };
static_assert(sizeof(Matrix)==0x30);
// GameModeClass: interaction owner +28, selected index +1f8.
struct Mode_State {
    void* VTable; std::uint8_t Pad08[0x20]; void* Interaction;
    std::uint8_t Pad30[0x1c8]; std::int32_t Selected;
};
static_assert(offsetof(Mode_State,Interaction)==0x28);
static_assert(offsetof(Mode_State,Selected)==0x1f8);
struct Key_State { std::uint8_t Pad[0x8e0]; std::uint8_t Held[4]; };
static_assert(offsetof(Key_State,Held)==0x8e0);
// Animation clock and texture transform, from 1401540f0.
struct Clock { std::uint8_t Pad[0x2e0]; float Time; };
static_assert(offsetof(Clock,Time)==0x2e0);
struct UV_State {
    std::uint8_t Pad00[0xf0]; Clock* ClockObject; float Start;
    std::uint8_t Padfc[0xec]; float USpeed; float VSpeed; Matrix Transform;
};
static_assert(offsetof(UV_State,ClockObject)==0xf0);
static_assert(offsetof(UV_State,Start)==0xf8);
static_assert(offsetof(UV_State,USpeed)==0x1e8);
static_assert(offsetof(UV_State,VSpeed)==0x1ec);
static_assert(offsetof(UV_State,Transform)==0x1f0);
bool Render_Thread_Disabled() {
    using Fn=std::uint32_t (*)();
    return (*reimpl::at<Fn>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>()
        && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()!=0;
}
float Wrapped_Fraction(float value) {
    const auto integer=_mm_cvtt_ss2si(_mm_set_ss(value));
    float floor=value;
    if(integer!=INT32_MIN && static_cast<float>(integer)!=value)
        floor=static_cast<float>(integer-static_cast<std::int32_t>(_mm_movemask_ps(_mm_set1_ps(value))&1));
    return value-floor;
}
struct Corner_State {
    std::uint8_t Pad00[0xa0]; float Scale;
    std::uint8_t Pada4[0x3d4]; float Corners[4][3]; float Center[3];
};
static_assert(offsetof(Corner_State,Scale)==0xa0);
static_assert(offsetof(Corner_State,Corners)==0x478);
static_assert(offsetof(Corner_State,Center)==0x4a8);
// LuaVar slot 4 returns a static type record; LuaValue holds its value at +10.
struct Type_Info { void* Unused; Type_Info* Parent; };
static_assert(offsetof(Type_Info,Parent)==8);
struct Lua_Value { void* VTable; std::uint64_t Count; std::uint64_t Value; };
static_assert(offsetof(Lua_Value,Value)==0x10);
struct Hash_Node { Hash_Node* Next; Hash_Node* Previous; std::int32_t Key; std::uint32_t Pad; void* Value; };
static_assert(offsetof(Hash_Node,Previous)==8);
static_assert(offsetof(Hash_Node,Key)==0x10);
static_assert(offsetof(Hash_Node,Value)==0x18);
struct Bucket { Hash_Node* First; Hash_Node* Last; };
static_assert(offsetof(Bucket,First)==0);
static_assert(offsetof(Bucket,Last)==8);
static_assert(sizeof(Bucket)==0x10);
struct Hash_Map {
    std::uint8_t Pad00[0x10]; Hash_Node* Sentinel; std::uint64_t Size;
    Bucket* Buckets; std::uint8_t Pad28[0x10]; std::uint64_t Mask;
};
static_assert(offsetof(Hash_Map,Sentinel)==0x10);
static_assert(offsetof(Hash_Map,Buckets)==0x20);
static_assert(offsetof(Hash_Map,Mask)==0x38);
std::uint64_t Hash_Key(std::uint32_t key) {
    const auto seed=(key^0xdeadbeefU)&0x7fffffffU;
    const auto step=static_cast<std::int32_t>((seed%0x1f31dU)*0x41a7U-(seed/0x1f31dU)*0xb14U);
    const auto hash=step<0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(step)+0x7fffffffU) : step;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(hash));
}
Hash_Node* Find_Node(Hash_Map* map,std::uint32_t key) {
    const auto& bucket=map->Buckets[Hash_Key(key)&map->Mask];
    auto* node=bucket.Last;
    if(node==map->Sentinel)return nullptr;
    const auto signed_key=static_cast<std::int32_t>(key);
    while(signed_key<node->Key) {
        if(node==bucket.First)return nullptr;
        node=node->Previous;
    }
    if(node->Key<signed_key)return nullptr;
    if(node==nullptr)node=map->Sentinel;
    return node==map->Sentinel ? nullptr : node;
}
bool Lua_Value_Of_Type(void* object,std::uint32_t key,std::uintptr_t type,std::uint64_t& value) {
    auto* node=Find_Node(static_cast<Hash_Map*>(object),key);
    if(node==nullptr || node->Value==nullptr)return false;
    auto* var=static_cast<Lua_Value*>(node->Value);
    // LuaVar slot 4 Get_Type_Info; LuaVoidPtr 140855b08, LuaNumber 1407ff930.
    using Fn=Type_Info* (*)(void*);
    for(auto* info=(*static_cast<Fn**>(node->Value))[4](node->Value);info;info=info->Parent) {
        if(engine::lua::Type_Matches(info,type)) { value=var->Value; return true; }
    }
    return false;
}
// Refcounted owning record from 1407293e0; padding remains untouched.
struct Owned_Record {
    void* Object; std::uint64_t Tag; game_stl::Vector<std::uint32_t> Indices;
    std::uint32_t Kind; std::uint32_t Pad2c; std::uint64_t Data;
    std::uint8_t Enabled; std::uint8_t Flag; std::uint8_t Pad3a[6];
    std::uint64_t Extra; std::uint32_t Count; std::uint32_t Limit;
};
static_assert(sizeof(Owned_Record)==0x50);
static_assert(offsetof(Owned_Record,Object)==0);
static_assert(offsetof(Owned_Record,Tag)==8);
static_assert(offsetof(Owned_Record,Indices)==0x10);
static_assert(offsetof(Owned_Record,Kind)==0x28);
static_assert(offsetof(Owned_Record,Data)==0x30);
static_assert(offsetof(Owned_Record,Enabled)==0x38);
static_assert(offsetof(Owned_Record,Flag)==0x39);
static_assert(offsetof(Owned_Record,Extra)==0x40);
static_assert(offsetof(Owned_Record,Count)==0x48);
static_assert(offsetof(Owned_Record,Limit)==0x4c);
struct Map_Owner { std::uint8_t Pad[0x38]; Hash_Map Map; };
static_assert(offsetof(Map_Owner,Map)==0x38);
// Copy range record: SmartPtr at +40, flag at +48 (140355240).
struct Copy_Record {
    std::uint64_t Tag; std::uint32_t Values[12]; std::uint8_t Flags[4];
    std::uint8_t Pad3c[4]; void* Object; std::uint8_t Enabled; std::uint8_t Pad49[7];
};
static_assert(sizeof(Copy_Record)==0x50);
static_assert(offsetof(Copy_Record,Tag)==0);
static_assert(offsetof(Copy_Record,Values)==8);
static_assert(offsetof(Copy_Record,Flags)==0x38);
static_assert(offsetof(Copy_Record,Object)==0x40);
static_assert(offsetof(Copy_Record,Enabled)==0x48);
// Three game strings and a retained reference (1405eb6c0).
struct Named_Reference {
    game_stl::String Name; std::uint64_t Unknown20;
    game_stl::String Type; std::uint64_t Unknown48;
    game_stl::String Context; std::uint8_t Pad70[0x10]; void* Object;
};
static_assert(offsetof(Named_Reference,Name)==0);
static_assert(offsetof(Named_Reference,Type)==0x28);
static_assert(offsetof(Named_Reference,Context)==0x50);
static_assert(offsetof(Named_Reference,Object)==0x80);
// SpacePathFinderClass search records; constructor 140596850 sets hash callback.
struct Search_Record {
    std::uint32_t Position[3]; float Values[4]; float Cost; std::uint8_t Closed;
    std::uint8_t Pad21[7]; Search_Record* Next;
};
static_assert(sizeof(Search_Record)==0x30);
static_assert(offsetof(Search_Record,Position)==0);
static_assert(offsetof(Search_Record,Values)==0xc);
static_assert(offsetof(Search_Record,Cost)==0x1c);
static_assert(offsetof(Search_Record,Closed)==0x20);
static_assert(offsetof(Search_Record,Next)==0x28);
struct Search_Bucket { std::uint32_t Epoch; std::uint32_t Pad; Search_Record* Head; };
static_assert(sizeof(Search_Bucket)==0x10);
static_assert(offsetof(Search_Bucket,Epoch)==0);
static_assert(offsetof(Search_Bucket,Head)==8);
using Hash_Position_Fn=foundation::Words3_Hash;
struct Pathfinder {
    std::uint8_t Pad00[0x68]; game_stl::Vector<Search_Bucket> Buckets;
    game_stl::Vector<Search_Record> Records; Hash_Position_Fn Hash;
    std::uint32_t Epoch; std::uint32_t Used; std::uint32_t BucketCount;
    std::uint32_t Unknownac; std::uint32_t Count;
};
static_assert(offsetof(Pathfinder,Buckets)==0x68);
static_assert(offsetof(Pathfinder,Records)==0x80);
static_assert(offsetof(Pathfinder,Hash)==0x98);
static_assert(offsetof(Pathfinder,Epoch)==0xa0);
static_assert(offsetof(Pathfinder,Used)==0xa4);
static_assert(offsetof(Pathfinder,BucketCount)==0xa8);
static_assert(offsetof(Pathfinder,Count)==0xb0);
// alParticleGroup's attached alRenderable and cached matrix (140175e40).
struct Particle_Transform {
    std::uint8_t Pad00[0x1f0]; void* Attached;
    std::uint8_t Pad1f8[0x34]; Matrix Cached;
};
static_assert(offsetof(Particle_Transform,Attached)==0x1f0);
static_assert(offsetof(Particle_Transform,Cached)==0x22c);
// alRenderable primary object and embedded partition payload at +20.
struct Renderable {
    void* VTable; std::uint8_t Pad08[0x18]; std::uint8_t Payload[0x11]; std::uint8_t Flags;
};
static_assert(offsetof(Renderable,Payload)==0x20);
static_assert(offsetof(Renderable,Flags)==0x31);
struct Query { std::uint8_t Pad[0x18]; std::uint8_t Bounds[0x18]; };
static_assert(offsetof(Query,Bounds)==0x18);
// GameObjectClass: id at +58; owner supplies a dynamic object vector.
struct Object_Id { std::uint8_t Pad[0x58]; std::int32_t Id; };
static_assert(offsetof(Object_Id,Id)==0x58);
struct Object_List {
    std::uint8_t Pad[0xc8]; void** Objects; std::int32_t Count;
};
static_assert(offsetof(Object_List,Objects)==0xc8);
static_assert(offsetof(Object_List,Count)==0xd0);
struct List_Owner { std::uint8_t Pad[0xb8]; Object_List* List; };
static_assert(offsetof(List_Owner,List)==0xb8);
struct Behavior_Owner { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(Behavior_Owner,Owner)==0x28);
// Factory table at 140a2ac90: name, constructor and two auxiliary qwords.
struct Factory { const char* Name; void* (*Create)(); std::uint64_t Auxiliary[2]; };
static_assert(sizeof(Factory)==0x20);
static_assert(offsetof(Factory,Name)==0);
static_assert(offsetof(Factory,Create)==8);
struct Behavior_Header {
    std::uint8_t Pad00[8]; void* RefVTable; std::uint32_t RefCount;
    std::uint8_t Pad14[0x24]; std::uint32_t NameHash;
};
static_assert(offsetof(Behavior_Header,RefVTable)==8);
static_assert(offsetof(Behavior_Header,RefCount)==0x10);
static_assert(offsetof(Behavior_Header,NameHash)==0x38);
// GUIGadgetListboxClass: first row, visible rows, disabled flag, item count.
struct Listbox {
    void* VTable; std::uint8_t Pad08[0x90]; std::int32_t FirstRow; std::int32_t Visible;
    std::uint8_t Pada0[0x40]; std::uint8_t Disabled;
    std::uint8_t Pade1[0xb7]; std::int32_t Items;
};
static_assert(offsetof(Listbox,FirstRow)==0x98);
static_assert(offsetof(Listbox,Visible)==0x9c);
static_assert(offsetof(Listbox,Disabled)==0xe0);
static_assert(offsetof(Listbox,Items)==0x198);
#pragma pack(push,4)
struct GUI_Event {
    std::int32_t Id; std::uint64_t Coordinates; std::uint8_t Flag; std::uint8_t Pad0d[3];
    std::uint64_t Data; std::uint32_t Value; std::uint32_t Pad1c; game_stl::WString Text;
};
#pragma pack(pop)
static_assert(sizeof(GUI_Event)==0x40);
static_assert(offsetof(GUI_Event,Id)==0);
static_assert(offsetof(GUI_Event,Coordinates)==4);
static_assert(offsetof(GUI_Event,Flag)==0xc);
static_assert(offsetof(GUI_Event,Data)==0x10);
static_assert(offsetof(GUI_Event,Value)==0x18);
static_assert(offsetof(GUI_Event,Text)==0x20);
// Galactic object station model array and rotation state (1403e7840).
struct Station_State {
    std::uint8_t Pad00[0x1040]; void* Models[16];
    std::uint8_t Active; std::uint8_t Pad10c1[3]; std::int32_t ModelIndex;
    float Angle; std::int32_t BoneIndex; float Position[3];
    std::uint8_t Pad10dc[0x1040]; std::int32_t Mode;
    std::uint8_t Pad2120[0x30]; void* Station;
};
static_assert(offsetof(Station_State,Models)==0x1040);
static_assert(offsetof(Station_State,Active)==0x10c0);
static_assert(offsetof(Station_State,ModelIndex)==0x10c4);
static_assert(offsetof(Station_State,Angle)==0x10c8);
static_assert(offsetof(Station_State,BoneIndex)==0x10cc);
static_assert(offsetof(Station_State,Position)==0x10d0);
static_assert(offsetof(Station_State,Mode)==0x211c);
static_assert(offsetof(Station_State,Station)==0x2150);
struct Campaign_State { std::uint8_t Pad[0x44]; std::int32_t Mode; };
static_assert(offsetof(Campaign_State,Mode)==0x44);
} // namespace

namespace leaf {
bool Handle_Mode_Key_NL(void* self,std::int32_t key) {
    if(*engine::modes::Manager_Field<std::uint8_t,0x1e4>())return false;
    auto* mode=*engine::modes::Manager_Field<Mode_State*,0x38>();
    if(!mode)return false;
    if(mode->Interaction && leaf::Counts_Clear_And_Flag20_Set_R(mode->Interaction))return false;
    const auto binding=Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),key);
    auto* state=static_cast<Key_State*>(self);
    switch(binding) {
    case 0x45: state->Held[0]=1; return true;
    case 0x46: state->Held[1]=1; return true;
    case 0x47: state->Held[2]=1; return true;
    case 0x48: state->Held[3]=1; return true;
    default: break;
    }
    if(state->Held[3] || state->Held[2] || state->Held[1] || state->Held[0]) {
        mode=*engine::modes::Manager_Field<Mode_State*,0x38>();
        // GameModeClass slot 30: Galactic 14013b7d0, Land/Space 14017dc70.
        if(mode && reinterpret_cast<game::GameModeClass*>(mode)->Is_Tactical()) {
            *engine::camera::Motion_Field<std::uint8_t,0x349>()=0; mode->Selected=-1;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140033460,leaf::Handle_Mode_Key_NL);
void Update_UV_Animation_NL(void* self) {
    engine::graphics::Update_Terrain_Spline_UV(self);
}
REIMPL_REPLACE(0x1401540f0,leaf::Update_UV_Animation_NL);
std::uintptr_t Set_Viewport_Corners_NL(void* self,const float* a,const float* b,const float* c,const float* d) {
    if(Render_Thread_Disabled())return 0;
    auto* state=static_cast<Corner_State*>(self);
    float x0=a[0],y0=a[1];
    state->Corners[0][1]=y0; state->Corners[0][0]=x0; state->Corners[0][2]=0;
    x0=b[0]; y0=b[1];
    state->Corners[1][1]=y0; state->Corners[1][0]=x0; state->Corners[1][2]=0;
    x0=c[0]; y0=c[1];
    state->Corners[2][1]=y0; state->Corners[2][0]=x0; state->Corners[2][2]=0;
    x0=d[0]; y0=d[1];
    state->Corners[3][1]=y0; state->Corners[3][0]=x0; state->Corners[3][2]=0;
    const float x=((a[0]+b[0])+c[0])+d[0];
    const float y=((a[1]+b[1])+c[1])+d[1];
    state->Center[2]=(((a[2]+b[2])+c[2])+d[2])*0.25f;
    state->Center[0]=x*0.25f; state->Center[1]=y*0.25f;
    if(state->Scale!=1.0f && !std::isnan(state->Scale))return Update_Viewport_Coordinates_MY(self);
    return 0; // No defined result on paths that do not call the updater.
}
REIMPL_REPLACE(0x14026a310,leaf::Set_Viewport_Corners_NL);
void* Copy_Reference_Records_NL(void*,void* begin,void* end,void* destination) {
    auto* first=static_cast<Copy_Record*>(begin); auto* last=static_cast<Copy_Record*>(end);
    auto* out=static_cast<Copy_Record*>(destination);
    while(first!=last) {
        out->Tag=first->Tag;
        for(int i=0;i<12;++i)out->Values[i]=first->Values[i];
        for(int i=0;i<4;++i)out->Flags[i]=first->Flags[i];
        out->Object=first->Object; if(out->Object)Add_Ref(out->Object);
        out->Enabled=first->Enabled; ++out; ++first;
    }
    return out;
}
REIMPL_REPLACE(0x140355240,leaf::Copy_Reference_Records_NL);
void Add_Pathfinder_Record_NL(void* self,const void* position,float cost) {
    auto* state=static_cast<Pathfinder*>(self);
    Search_Record record; // The original frame reserves 0x30 bytes.
    std::memcpy(record.Position,position,12);
    for(auto& v:record.Values)v=0;
    record.Cost=cost; record.Closed=0;
    // Constructor 140596850 stores 14059d110: uint32 hash(const record*), rcx only.
    const auto hash=state->Hash(&record);
    auto* bucket=state->Buckets.First+hash%state->BucketCount;
    if(bucket->Epoch!=state->Epoch) { bucket->Epoch=state->Epoch; bucket->Head=nullptr; }
    const auto used=state->Used; const auto next=used+1U;
    if(static_cast<std::uint64_t>(next)<state->Records.size()) {
        state->Used=next; auto* out=state->Records.First+used;
        if(out) {
            std::memcpy(out->Position,record.Position,12);
            for(int i=0;i<4;++i)out->Values[i]=record.Values[i];
            out->Cost=record.Cost; out->Closed=record.Closed;
            out->Next=bucket->Head; bucket->Head=out; ++state->Count;
        }
    }
}
REIMPL_REPLACE(0x14059ea90,leaf::Add_Pathfinder_Record_NL);
void Destroy_Named_Reference_NL(void* self) {
    auto* record=static_cast<Named_Reference*>(self);
    if(record->Object)Release_Ref(record->Object);
    record->Object=nullptr;
    game_stl::Tidy(&record->Context); game_stl::Tidy(&record->Type); game_stl::Tidy(&record->Name);
}
REIMPL_REPLACE(0x1405eb6c0,leaf::Destroy_Named_Reference_NL);
bool Lookup_Lua_Dword_NL(void* self,std::uint32_t key,std::uint32_t* result) {
    std::uint64_t value; if(!Lua_Value_Of_Type(self,key,0x140a157f0,value))return false;
    *result=static_cast<std::uint32_t>(value); return true;
}
REIMPL_REPLACE(0x1405f3f00,leaf::Lookup_Lua_Dword_NL);
bool Lookup_Lua_Number_Bits_NL(void* self,std::uint32_t key,std::uint64_t* result) {
    std::uint64_t value; if(!Lua_Value_Of_Type(self,key,0x140a157c0,value))return false;
    *result=value; return true;
}
REIMPL_REPLACE(0x1405f3ff0,leaf::Lookup_Lua_Number_Bits_NL);
bool Lookup_Lua_Pointer_Bits_NL(void* self,std::uint32_t key,std::uint64_t* result) {
    std::uint64_t value; if(!Lua_Value_Of_Type(self,key,0x140a157f0,value))return false;
    *result=value; return true;
}
REIMPL_REPLACE(0x1405f4780,leaf::Lookup_Lua_Pointer_Bits_NL);
void** Lookup_Reference_Element_NL(void* self,void** result,std::uint32_t key,std::uint32_t index) {
    auto* node=Find_Node(&static_cast<Map_Owner*>(self)->Map,key);
    if(node && node->Value) {
        auto* values=static_cast<game_stl::Vector<void*>*>(node->Value);
        if(static_cast<std::uint64_t>(index)<values->size()) {
            *result=values->First[index]; if(*result)Add_Ref(*result); return result;
        }
    }
    *result=nullptr; return result;
}
REIMPL_REPLACE(0x140721d90,leaf::Lookup_Reference_Element_NL);
void* Copy_Owned_Record_NL(void* destination,const void* source) {
    auto* out=static_cast<Owned_Record*>(destination); auto* in=static_cast<const Owned_Record*>(source);
    out->Object=in->Object; if(out->Object)Add_Ref(out->Object);
    out->Tag=in->Tag; out->Indices={nullptr,nullptr,nullptr};
    auto* first=in->Indices.First; auto* last=in->Indices.Last;
    if(first!=last) {
        const auto count=static_cast<std::uint64_t>(last-first);
        auto* buffer=static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(&out->Indices,count));
        out->Indices.First=buffer; out->Indices.Last=buffer; out->Indices.End=buffer+count;
        auto* saved=out->Indices.First; std::memmove(saved,first,count*4); out->Indices.Last=saved+count;
    }
    out->Kind=in->Kind; out->Data=in->Data; out->Enabled=in->Enabled; out->Flag=in->Flag;
    out->Extra=in->Extra; out->Count=in->Count; out->Limit=in->Limit; return out;
}
REIMPL_REPLACE(0x1407293e0,leaf::Copy_Owned_Record_NL);
void* Get_Particle_Transform_NL(void* self,void* result) {
    auto* state=static_cast<Particle_Transform*>(self);
    const Matrix* matrix=&state->Cached;
    if(state->Attached) {
        // alRenderable slot 12: 14013f890, shared by all renderable subclasses.
        using Fn=const Matrix* (*)(void*);
        matrix=(*static_cast<Fn**>(state->Attached))[12](state->Attached);
    }
    auto* out=static_cast<Matrix*>(result);
    for(int i=0;i<12;++i)out->Values[i]=matrix->Values[i];
    return result;
}
REIMPL_REPLACE(0x140175e40,leaf::Get_Particle_Transform_NL);
std::uint32_t Query_Renderable_Objects_NL(void*,void* partition,void* query) {return engine::graphics::Intersect_Cull_Ray_Objects(nullptr,partition,query);}
std::uint32_t Choose_Unused_Object_Mode_NL(void*,void* owner,void* object,std::uint32_t preferred) {
    auto* list=static_cast<List_Owner*>(owner)->List;
    const std::uint32_t candidates[4]={preferred,1,2,0};
    for(auto candidate:candidates) {
        if(candidate>2)continue;
        bool conflict=false;
        for(std::int32_t i=0;i<list->Count;++i) {
            auto* other=list->Objects[i];
            if(other==object)continue;
            // GameObjectClass primary slot 2 Get_Interface: 140395ac0,
            // (this, int32 id), pointer result. Secondary +8 vtable is not used.
            using Fn=void* (*)(void*,std::int32_t);
            auto* behavior=(*static_cast<Fn**>(other))[2](other,4);
            auto* context=static_cast<Behavior_Owner*>(behavior)->Owner;
            const auto mode=reimpl::original<std::uint32_t (*)(void*,void*)>(0x1404327b0)(behavior,context);
            if(mode!=candidate)continue;
            using Lookup_Fn=void* (*)(void*,std::int32_t);
            const auto lookup=::players::Native_Index_Lookup<Lookup_Fn>();
            auto* a=lookup(::players::Primary_Field<void>(),static_cast<Object_Id*>(object)->Id);
            auto* b=lookup(::players::Primary_Field<void>(),static_cast<Object_Id*>(other)->Id);
            if(a==b) { conflict=true; break; }
        }
        if(!conflict)return candidate;
    }
    return 0;
}
REIMPL_REPLACE(0x1403f7d70,leaf::Choose_Unused_Object_Mode_NL);
void* Create_Named_Behavior_NL(void* name) {
    auto* text=static_cast<game_stl::String*>(name);
    if(text->Size-1>=0xff)return nullptr;
    char uppercase[256];
    const auto* source=text->c_str();
    std::size_t i=0;
    do { uppercase[i]=source[i]; } while(source[i++]!=0);
    foundation::Uppercase(uppercase);
    auto* first=foundation::Behavior_Registrations().data();
    const auto* last=first+116;
    for(auto* entry=first;entry<last;++entry) {
        if(entry->Name && std::strcmp(entry->Name,uppercase)==0) {
            // All 116 non-null table targets start with game operator new,
            // read no incoming parameters, return allocated object/null in RAX.
            // Examples 1403c1c60, 1404c21b0, 140647100.
            auto* object=static_cast<Behavior_Header*>(foundation::Create_Registered_Behavior(*entry));
            reinterpret_cast<RefCountClass*>(&object->RefVTable)->RefCountClass::AddRef();
            object->NameHash=crc32_bytes_Entry(text->c_str(),static_cast<std::uint32_t>(text->Size),0);
            return object;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1404c3520,leaf::Create_Named_Behavior_NL);
std::uint32_t Read_Named_Reference_NL(void*,void* stream,void* name,void** reference,void* value) {
    auto* reader=static_cast<ChunkReaderClass*>(stream);
    std::uint8_t result=1;
    while(reader->Open_Micro_Chunk()) {
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 0: reader->Read_String(static_cast<std::string*>(name),nullptr); break;
        case 1: {
            if(*reference) { Release_Ref(*reference); *reference=nullptr; }
            const auto read=static_cast<std::uint8_t>(reader->Read(reference,8,nullptr));
            if(*reference)Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(reference),0x10,reinterpret_cast<std::uint64_t>(*reference),0,0);
            result&=read&1; break;
        }
        case 2: reader->Read(value,8,nullptr); break;
        default: result=0; break;
        }
        reader->Close_Micro_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140589c80,leaf::Read_Named_Reference_NL);
void Set_Listbox_Scroll_Fraction_NL(void* self,float fraction) {
    auto* state=static_cast<Listbox*>(self);
    if(state->Disabled==1)return;
    // MAXSS selects its second operand for unordered; COMISS then caps at one.
    if(!(fraction>0.0f))fraction=0.0f;
    if(fraction>=1.0f)fraction=1.0f;
    const auto difference=static_cast<std::int32_t>(static_cast<std::uint32_t>(state->Items)-static_cast<std::uint32_t>(state->Visible));
    auto range=static_cast<std::int32_t>(static_cast<std::uint32_t>(difference)+1U);
    if(range<0)range=0;
    auto row=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(range)*fraction));
    state->FirstRow=row;
    if(state->Visible<=state->Items) { if(row>=difference)row=difference; state->FirstRow=row; }
    GUI_Event event{};
    event.Id=0xe; event.Coordinates=0; event.Flag=0; event.Data=0; event.Value=0;
    std::memset(event.Text.Buffer,0,8); event.Text.Size=0; event.Text.Capacity=7;engine::ui::Control_Wide_Guard owned(event.Text);
    // GUIGadgetListboxClass slot 14, 1401ceca0: (this, GUI_Event*), no result.
    using Fn=void (*)(void*,GUI_Event*);
    (*reinterpret_cast<Fn**>(state))[14](state,&event);
    event.Coordinates=0; event.Flag=0; event.Data=0; event.Value=0;
    event.Text.Size=0; event.Id=-1;
    auto* buffer=event.Text.Capacity>7 ? event.Text.Pointer : event.Text.Buffer;
    *buffer=0;

}
REIMPL_REPLACE(0x1401d00b0,leaf::Set_Listbox_Scroll_Fraction_NL);
std::uintptr_t Update_Station_Rotation_NL(void* self,float delta,std::uint8_t force) {
    auto* state=static_cast<Station_State*>(self);
    if(state->Mode!=1)return 0;
    if((engine::graphics::Galactic_Camera<Campaign_State>())->Mode!=3)return 0;
    if(!state->Active || state->BoneIndex==-1 || !state->Station)return 0;
    if(delta==0.0f && !force)return 0;
    Matrix transform{{1,0,0,0,0,1,0,0,0,0,1,0}};
    const float angle=delta * *engine::config::Game_Constants_Field<float,0x5fc>()+state->Angle;
    state->Angle=angle;
    const float y=state->Position[1],x=state->Position[0],z=state->Position[2];
    transform.Values[3]=((y*0.0f+x)+z*0.0f)+0.0f;
    transform.Values[7]=((x*0.0f+y)+z*0.0f)+0.0f;
    transform.Values[11]=((x*0.0f+y*0.0f)+z)+0.0f;
    Rotate_Matrix_Z_BP(&transform,angle);
    auto* model=state->Models[state->ModelIndex];
    // ModelClass slot 5 (140265fb0) forwards (this, Matrix*) to alRenderable
    // slot 11. Read 14013f7c0, 14012c6a0 and 14019a5d0: all integer RAX
    // or residual RAX, never XMM0. Keep the forwarded RAX (INDIRECT rule 5).
    using Fn=std::uintptr_t (*)(void*,const Matrix*);
    return (*static_cast<Fn**>(model))[5](model,&transform);
}
REIMPL_REPLACE(0x1403e7840,leaf::Update_Station_Rotation_NL);
std::uintptr_t Story_Log_Printf_NL(const char* format,...) {
    std::uint64_t length=0;
    while(format[length])++length; // Deliberately before the null check.
    auto* output=engine::story_log::Scratch();
    if(static_cast<std::int32_t>(length)>0x100) {
        const auto triple=static_cast<std::int32_t>(static_cast<std::uint32_t>(length)*3U);
        const auto size=triple<0x10000 ? triple : 0x10000;
        const auto extended=static_cast<std::uint64_t>(static_cast<std::int64_t>(size));
        auto bytes=extended+15;
        if(bytes<=extended)bytes=0x0ffffffffffffff0ULL;
        output=static_cast<char*>(_alloca(bytes&~std::uint64_t{15}));
    }
    std::uintptr_t result=length;
    if(format) {
        std::va_list args;
        va_start(args,format);
        const auto options=*(&foundation::formatting::Printf_Options());
        result=static_cast<std::uint32_t>(foundation::formatting::Narrow(options|1,output,~std::uint64_t{0},format,nullptr,args));
        va_end(args);
        if(engine::story_log::Published()) {
            std::uint64_t used=0;
            while(output[used])++used;
            // Native append returns the pre-clamp oldest index in EAX.
            result=engine::story_log::Append(output,static_cast<std::int32_t>(used));
        }
        result=engine::story_log::Finish_Print(result);
    }
    return result;
}
REIMPL_REPLACE(0x140467540,leaf::Story_Log_Printf_NL);
} // namespace leaf
