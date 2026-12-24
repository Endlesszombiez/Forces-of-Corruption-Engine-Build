#include "game/audio/speech_database.hpp"
#include <stdexcept>
#include "game/lua/script/member_map.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/signals/map_resources.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_state.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/dynamic_terrain_track.hpp"
#include "game/render/particle_random_scale.hpp"
#include "leaf_api_nd.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/datapack/dp_c/light_effect_data_pack.hpp"
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <emmintrin.h>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
template<class Fn> Fn Slot(void* object, std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
// RefCountClass slots 0/1, implementations 1401f92b0/1401f92c0.
// LuaVar/LuaScriptClass and alTexture inherit these slots unchanged.
std::uint32_t AddRef(void* object) { return Slot<std::uint32_t (*)(void*)>(object, 0)(object); }
std::uint32_t Release(void* object) { return Slot<std::uint32_t (*)(void*)>(object, 1)(object); }
constexpr float Light_Pi_ND = 3.1415927410125732f;
// Exact original readonly distribution coefficient bits.
constexpr float Distribution_Bias_Scale_ND = std::bit_cast<float>(std::uint32_t{0x37800100u});
constexpr float Distribution_Angle_Scale_ND = std::bit_cast<float>(std::uint32_t{0x3949116du});
bool Needs_Trig(float x) { return (std::bit_cast<std::uint32_t>(x) & 0x7f800000u) > 0x1d000000u; }
float Sine(float x) { return Needs_Trig(x) ? foundation::Sine(x) : x; }
float Cosine(float x) { return Needs_Trig(x) ? foundation::Cosine(x) : 1.0f; }
float Minimum(float a, float b) { return a < b ? a : b; } // MINSS: unordered selects second operand.
float Maximum(float a, float b) { return a > b ? a : b; }
struct Matrix34 { float Row[3][4]; };
static_assert(sizeof(Matrix34) == 0x30);
Matrix34 Identity() { return {{{1,0,0,0},{0,1,0,0},{0,0,1,0}}}; }

// ValDynamicTerrainTrack (RTTI 140819930/140819958); texture assigned by
// 140159820 from alAssetManager::texture lookup 1401427f0.
struct TerrainTrack {
    void* Vtable; std::uint8_t Pad08[8]; std::uint8_t Membership[0x10];
    void* Texture; game_stl::String Name; std::uint8_t Pad48[0x50];
    game_stl::Vector<std::uint8_t> Records;
    game_stl::Vector<std::uint32_t> FirstIndices, SecondIndices;
    game_stl::Vector<std::uint8_t> Bytes, FirstPoints, SecondPoints;
};
FIELD(TerrainTrack,Vtable,0); FIELD(TerrainTrack,Membership,0x10); FIELD(TerrainTrack,Texture,0x20);
FIELD(TerrainTrack,Name,0x28); FIELD(TerrainTrack,Records,0x98);
FIELD(TerrainTrack,FirstIndices,0xb0); FIELD(TerrainTrack,SecondIndices,0xc8);
FIELD(TerrainTrack,Bytes,0xe0); FIELD(TerrainTrack,FirstPoints,0xf8); FIELD(TerrainTrack,SecondPoints,0x110);

// Particle position distribution, original class/name unknown. Fields from
// the six-way switch in 1401a5260 (matrix temporaries are exactly 0x30).
struct Distribution {
    std::uint32_t Kind; float Minimum[3], Maximum[3]; float CubeRadius;
    float SphereRadius; std::uint8_t SphereSurface; std::uint8_t Pad25[3];
    float CylinderRadius; std::uint8_t CylinderSurface; std::uint8_t Pad2d[3];
    float Height, Bias; float Fixed[3];
};
FIELD(Distribution,Kind,0); FIELD(Distribution,Minimum,4); FIELD(Distribution,Maximum,0x10);
FIELD(Distribution,CubeRadius,0x1c); FIELD(Distribution,SphereRadius,0x20);
FIELD(Distribution,SphereSurface,0x24); FIELD(Distribution,CylinderRadius,0x28);
FIELD(Distribution,CylinderSurface,0x2c); FIELD(Distribution,Height,0x30);
FIELD(Distribution,Bias,0x34); FIELD(Distribution,Fixed,0x38);
std::uint32_t Random_Step() {
    auto* seed=foundation::Free_Random_State_Field<std::uint32_t>();
    *seed=*seed * (std::uint32_t{0x41c64e6du}) + (std::uint32_t{0xbdfu});
    return (*seed >> 10) & 0x7fff;
}

// MSVC unordered_map node/bucket layouts, integer -> SignalListClass and
// string -> SmartPtr<LuaVar>. The latter is read by LuaVar loader 140255f40.
struct SignalReference { std::uint8_t Pad[0x48]; void* RefVtable; };
FIELD(SignalReference,RefVtable,0x48);
struct SignalValue { std::int32_t Key; std::uint32_t Pad; SignalReference* Value; };
struct StringValue { game_stl::String Key; void* Value; };
template<class T> struct Node { Node* Next; Node* Previous; T Value; };
template<class T> struct Bucket { Node<T>* First; Node<T>* Last; };
template<class T> struct Map {
    std::uint8_t Policy; std::uint8_t PolicyPadding[3]; float MaxLoad; Node<T>* Head; std::uint64_t Size;
    game_stl::Vector<Bucket<T>> Buckets; std::uint64_t Mask, Count;
};
struct Position { void* Before; void* Found; };
struct InsertResult { void* Node; std::uint8_t Inserted; };
FIELD(SignalValue,Key,0); FIELD(SignalValue,Value,8); FIELD(StringValue,Key,0); FIELD(StringValue,Value,0x20);
FIELD(Node<SignalValue>,Next,0); FIELD(Node<SignalValue>,Previous,8); FIELD(Node<SignalValue>,Value,0x10);
FIELD(Node<StringValue>,Next,0); FIELD(Node<StringValue>,Previous,8); FIELD(Node<StringValue>,Value,0x10);
static_assert(sizeof(Node<SignalValue>)==0x20 && sizeof(Node<StringValue>)==0x38);
FIELD(Bucket<SignalValue>,First,0); FIELD(Bucket<SignalValue>,Last,8);
FIELD(Bucket<StringValue>,First,0); FIELD(Bucket<StringValue>,Last,8);
FIELD(Map<SignalValue>,Policy,0); FIELD(Map<SignalValue>,MaxLoad,4); FIELD(Map<SignalValue>,Head,8);
FIELD(Map<SignalValue>,Size,0x10); FIELD(Map<SignalValue>,Buckets,0x18); FIELD(Map<SignalValue>,Mask,0x30); FIELD(Map<SignalValue>,Count,0x38);
static_assert(sizeof(Map<SignalValue>)==0x40 && sizeof(Map<StringValue>)==0x40);
FIELD(Map<StringValue>,MaxLoad,4); FIELD(Map<StringValue>,Head,8); FIELD(Map<StringValue>,Size,0x10);
FIELD(Map<StringValue>,Buckets,0x18); FIELD(Map<StringValue>,Mask,0x30); FIELD(Map<StringValue>,Count,0x38);
FIELD(Position,Before,0); FIELD(Position,Found,8); FIELD(InsertResult,Node,0); FIELD(InsertResult,Inserted,8);
float Unsigned_Float(std::uint64_t value) {
    if (!(value>>63)) return static_cast<float>(static_cast<std::int64_t>(value));
    float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1))); return half+half;
}
[[noreturn]] void Map_Too_Long() { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768)); __assume(0); }
template<class T> void Link(Map<T>* map,Node<T>* node,Node<T>* before,std::uint64_t hash) {
    auto* previous=before->Previous;
    ++map->Size; node->Next=before; node->Previous=previous; previous->Next=node; before->Previous=node;
    auto& bucket=map->Buckets.First[hash&map->Mask];
    if (bucket.First==map->Head) { bucket.First=node; bucket.Last=node; }
    else if (bucket.First==before) bucket.First=node;
    else if (bucket.Last==previous) bucket.Last=node;
}
// LuaExternalFunction, save 140259b00 and destructor 1402592b0.
struct ExternalFunction { std::uint8_t Base[0x28]; std::uint8_t Listener[0x10]; void* Function; void* Script; void* Context; };
FIELD(ExternalFunction,Listener,0x28); FIELD(ExternalFunction,Function,0x38); FIELD(ExternalFunction,Script,0x40); FIELD(ExternalFunction,Context,0x48);

// Speech event dispatcher constructor 1403207e0: map at +8 and three
// vectors. The cleared tails cannot call HeapFree or the deletion imports:
// all their pointers were just set to null, with no intervening calls.
struct SpeechDispatcher {
    std::uint8_t Enabled; std::uint8_t Pad01[3]; std::uint32_t State;
    Map<SignalValue> Handlers; game_stl::Vector<void*> Pending, Active;
    void* CallbacksVtable; void* Callbacks; std::uint64_t CallbackCounts;
};
FIELD(SpeechDispatcher,Enabled,0); FIELD(SpeechDispatcher,State,4); FIELD(SpeechDispatcher,Handlers,8);
FIELD(SpeechDispatcher,Pending,0x48); FIELD(SpeechDispatcher,Active,0x60); FIELD(SpeechDispatcher,CallbacksVtable,0x78);
FIELD(SpeechDispatcher,Callbacks,0x80); FIELD(SpeechDispatcher,CallbackCounts,0x88);
}

namespace leaf {
void* ValDynamicTerrainTrack_Destroy_ND(void* self) {return engine::graphics::Destroy_Dynamic_Terrain_Track(self);}
REIMPL_REPLACE(0x140158760,leaf::ValDynamicTerrainTrack_Destroy_ND);

float* Sample_Position_Distribution_ND(void* self,float* out) {
    auto* d=static_cast<Distribution*>(self);
    // Jump table 1401a5864: default, box, cube, sphere, cylinder, biased cylinder.
    switch(d->Kind) {
    case 1: {
        const float unit=engine::graphics::Particle_Random_Unit_Scale;
        const float lowZ=d->Minimum[2], spanZ=d->Maximum[2]-lowZ;
        auto z=Random_Step();
        const float lowY=d->Minimum[1], spanY=d->Maximum[1]-lowY;
        auto y=Random_Step();
        const float lowX=d->Minimum[0], spanX=d->Maximum[0]-lowX;
        auto x=Random_Step();
        out[0]=(static_cast<float>(x)*unit)*spanX+lowX;
        out[1]=(static_cast<float>(y)*unit)*spanY+lowY;
        out[2]=(static_cast<float>(z)*unit)*spanZ+lowZ; break;
    }
    case 2: {
        auto x=Random_Step(); auto y=Random_Step();
        const float rx=d->CubeRadius, ry=d->CubeRadius, rz=d->CubeRadius;
        auto z=Random_Step(); const float scale=engine::graphics::Particle_Random_Offset_Scale;
        out[0]=(static_cast<float>(x)*rx)*scale-rx;
        out[1]=(static_cast<float>(y)*ry)*scale-ry;
        out[2]=(static_cast<float>(z)*rz)*scale-rz; break;
    }
    case 3: {
        const float unit=engine::graphics::Particle_Random_Unit_Scale;
        const float radius=d->SphereSurface ? d->SphereRadius : (static_cast<float>(Random_Step())*unit)*d->SphereRadius;
        const float angle=static_cast<float>(Random_Step())*Distribution_Angle_Scale_ND;
        float polar=static_cast<float>(Random_Step())*unit; polar=(polar+polar)-1.0f;
        polar=foundation::Arc_Cosine(polar);
        Matrix34 matrix=Identity(); Rotate_Matrix_Z_BP(&matrix,polar);
        const float sine=Sine(angle), cosine=Cosine(angle);
        const float z=radius*matrix.Row[2][1]+matrix.Row[2][3];
        const float x=radius*matrix.Row[0][1]+matrix.Row[0][3];
        out[1]=radius*matrix.Row[1][1]+matrix.Row[1][3];
        out[2]=z*cosine-sine*x; out[0]=z*sine+x*cosine; break;
    }
    case 4: {
        const float unit=engine::graphics::Particle_Random_Unit_Scale;
        const float radius=d->CylinderSurface ? d->CylinderRadius : (static_cast<float>(Random_Step())*unit)*d->CylinderRadius;
        Matrix34 matrix=Identity(); const auto angleSample=Random_Step();
        Rotate_Matrix_Z_BP(&matrix,static_cast<float>(angleSample)*Distribution_Angle_Scale_ND);
        const float height=d->Height;
        const auto z=Random_Step();
        out[0]=radius*matrix.Row[0][1]+matrix.Row[0][3]; out[1]=radius*matrix.Row[1][1]+matrix.Row[1][3];
        out[2]=(static_cast<float>(z)*unit)*height; break;
    }
    case 5: {
        const float unit=engine::graphics::Particle_Random_Unit_Scale;
        const auto angleSample=Random_Step(); const auto biasSample=Random_Step(); const auto sideSample=Random_Step();
        float bias=(static_cast<float>(biasSample)*d->Bias)*Distribution_Bias_Scale_ND;
        if(static_cast<float>(sideSample)*unit<0.5f) bias=1.0f-bias;
        const float fourBias=bias*4.0f;
        float radius=((fourBias*bias-fourBias)+1.0f)*d->CylinderRadius;
        if(!d->CylinderSurface) radius=(static_cast<float>(Random_Step())*unit)*radius;
        Matrix34 matrix=Identity(); Rotate_Matrix_Z_BP(&matrix,static_cast<float>(angleSample)*Distribution_Angle_Scale_ND);
        out[2]=bias*d->Height; out[0]=radius*matrix.Row[0][1]+matrix.Row[0][3]; out[1]=radius*matrix.Row[1][1]+matrix.Row[1][3]; break;
    }
    default: out[0]=d->Fixed[0]; out[1]=d->Fixed[1]; out[2]=d->Fixed[2]; break;
    }
    return out;
}
REIMPL_REPLACE(0x1401a5260,leaf::Sample_Position_Distribution_ND);



void* Insert_Signal_List_ND(void* self,void* result,const void* input) {
    return engine::signals::Insert_Signal_List(self,result,input);
}
REIMPL_REPLACE(0x140240f50,leaf::Insert_Signal_List_ND);

void* Copy_Lua_Name_Map_ND(void* self,const void* source) {
    auto* map=static_cast<Map<StringValue>*>(self);const auto* other=static_cast<const Map<StringValue>*>(source);
    std::memcpy(&map->Policy,&other->Policy,8);map->Head=nullptr;map->Size=0;Node<StringValue>* pending=nullptr;bool key_ready=false;bool retained=false;
    try{
        auto* head=static_cast<Node<StringValue>*>(game_stl::Game_New(0x38));head->Next=head;head->Previous=head;map->Head=head;
        map->Buckets={};map->Mask=other->Mask;map->Count=other->Count;
        Assign_Qword_Storage_KO(&map->Buckets,static_cast<std::uint64_t>(other->Buckets.Last-other->Buckets.First)*2,reinterpret_cast<std::uint64_t>(head));
        auto* source_head=other->Head;
        for(auto* entry=source_head->Next;entry!=source_head;entry=entry->Next){
            auto hash=static_cast<std::uint64_t>(engine::lua::Member_Name_Hash(entry->Value.Key));Position position;Find_String_Hash_Position_KO(map,&position,&entry->Value.Key,hash);if(position.Found)continue;
            if(map->Size==0x492492492492492ULL)throw std::length_error("unordered_map/set too long");
            pending=static_cast<Node<StringValue>*>(game_stl::Game_New(0x38));key_ready=false;retained=false;
            leaf::Copy_String_Construct(&pending->Value.Key,&entry->Value.Key);key_ready=true;
            pending->Value.Value=entry->Value.Value;if(pending->Value.Value){AddRef(pending->Value.Value);retained=true;}
            if(Unsigned_Float(map->Size+1)/Unsigned_Float(map->Count)>map->MaxLoad){Grow_String_Table_NB(map);Position replacement;auto* p=static_cast<Position*>(Find_String_Hash_Position_KO(map,&replacement,&pending->Value.Key,hash));position=*p;}
            Link(map,pending,static_cast<Node<StringValue>*>(position.Before),hash);pending=nullptr;
        }
    }catch(...){if(pending){if(retained)Release(pending->Value.Value);if(key_ready)game_stl::Tidy(&pending->Value.Key);game_stl::Game_Delete(pending,0x38);}if(map->Head)engine::lua::Tidy_Member_Map(map);throw;}
    return self;
}
REIMPL_REPLACE(0x140253b10,leaf::Copy_Lua_Name_Map_ND);

std::uint32_t LuaExternalFunction_Load_ND(void* self,void* context,void* input) {
    auto* object=static_cast<ExternalFunction*>(self); auto* reader=static_cast<ChunkReaderClass*>(input); std::uint8_t success=1;
    while(reader->Open_Micro_Chunk()) {
        const auto id=reader->Cur_Micro_Chunk_Id();
        switch(id) {
        case 0: case 1: {
            void** destination=id==0 ? &object->Function : &object->Script;
            if(*destination) { Release(*destination); *destination=nullptr; }
            const auto read=static_cast<std::uint8_t>(reader->Read(destination,8,nullptr));
            if(*destination) Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(destination),0x10,reinterpret_cast<std::uint64_t>(*destination),0,0);
            success&=read&1; break;
        }
        case 2: {
            std::uint64_t identity=0; success&=static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr));
            foundation::register_saved_identity(identity,self ? reinterpret_cast<std::uint64_t>(object->Listener) : 0); break;
        }
        default: success=0; break;
        }
        reader->Close_Micro_Chunk();
    }
    object->Context=context;
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x140258fa0)),self);
    return success;
}
REIMPL_REPLACE(0x140259680,leaf::LuaExternalFunction_Load_ND);

void* Construct_Speech_Dispatcher_ND(void* self) {
    audio::Construct_Speech_Manager(*static_cast<audio::Speech_Manager*>(self));return self;
}
REIMPL_REPLACE(0x1403207e0,leaf::Construct_Speech_Dispatcher_ND);
}

namespace {
// LightEffectDataPackClass fields are interpreted as floats by 140392fe0;
// its save/load header deliberately uses dwords for these same bit patterns.
struct LightEffect {
    void* Vtable; std::uint32_t Kind; float First[3], Second[3];
    float Duration, Start; std::int32_t Cycles; void* RetainA; void* RetainB;
};
struct LightOwner { std::uint8_t Pad[0x1a8]; LightEffect* Effect; };
FIELD(LightEffect,Vtable,0); FIELD(LightEffect,Kind,8); FIELD(LightEffect,First,0xc); FIELD(LightEffect,Second,0x18);
FIELD(LightEffect,Duration,0x24); FIELD(LightEffect,Start,0x28); FIELD(LightEffect,Cycles,0x2c);
FIELD(LightEffect,RetainA,0x30); FIELD(LightEffect,RetainB,0x38); FIELD(LightOwner,Effect,0x1a8);
static_assert(sizeof(LightEffect)==0x40);
float Light_Time() {
    return static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())) /
           static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
}
bool Expire_Light(LightOwner* owner,LightEffect* effect) {
    if(effect->RetainA || effect->RetainB) effect->Kind=0;
    else {
        reinterpret_cast<LightEffectDataPackClass*>(effect)->LightEffectDataPackClass::~LightEffectDataPackClass();
        game_stl::Game_Delete(effect,0x40); owner->Effect=nullptr;
    }
    return false;
}

// SpecialAbilityEventClass (RTTI 140876698), fields from Pack and each
// switch arm. Subobjects are sized to the next member, not just read fields.
struct AbilitySource { std::uint8_t Pad[0xf0]; std::uint32_t Id; };
struct AbilityType { std::uint8_t Pad[0xb8]; std::uint32_t Id; };
struct SpecialAbilityEvent {
    std::uint8_t Base[0x48]; AbilitySource* Source; float Value50, Seconds;
    AbilityType* Type; float Value60; std::uint8_t Pad64[4];
    std::uint8_t Pair[0x38]; float ValueA0, ValueA4; std::uint8_t PadA8[0x20];
    std::uint8_t FlagC8, FlagC9, FlagCA; std::uint8_t PadCB[5];
    std::uint8_t Order[0x68]; std::uint32_t Kind, FirstId, SecondId;
    float CommonValue; std::uint32_t ThirdId; float ThirdValue; std::uint8_t Flag150;
};
FIELD(AbilitySource,Id,0xf0); FIELD(AbilityType,Id,0xb8);
FIELD(SpecialAbilityEvent,Source,0x48); FIELD(SpecialAbilityEvent,Value50,0x50); FIELD(SpecialAbilityEvent,Seconds,0x54);
FIELD(SpecialAbilityEvent,Type,0x58); FIELD(SpecialAbilityEvent,Value60,0x60); FIELD(SpecialAbilityEvent,Pair,0x68);
FIELD(SpecialAbilityEvent,ValueA0,0xa0); FIELD(SpecialAbilityEvent,ValueA4,0xa4);
FIELD(SpecialAbilityEvent,FlagC8,0xc8); FIELD(SpecialAbilityEvent,FlagC9,0xc9); FIELD(SpecialAbilityEvent,FlagCA,0xca);
FIELD(SpecialAbilityEvent,Order,0xd0); FIELD(SpecialAbilityEvent,Kind,0x138);
FIELD(SpecialAbilityEvent,FirstId,0x13c); FIELD(SpecialAbilityEvent,SecondId,0x140); FIELD(SpecialAbilityEvent,CommonValue,0x144);
FIELD(SpecialAbilityEvent,ThirdId,0x148); FIELD(SpecialAbilityEvent,ThirdValue,0x14c); FIELD(SpecialAbilityEvent,Flag150,0x150);
struct AbilityPair { AbilitySource* First; AbilitySource* Second; std::uint32_t Id; };
FIELD(AbilityPair,First,0); FIELD(AbilityPair,Second,8); FIELD(AbilityPair,Id,0x10);
}

namespace leaf {
bool Update_Light_Effect_ND(void* self,float* output) {
    auto* owner=static_cast<LightOwner*>(self); auto* effect=owner->Effect;
    if(!effect || effect->Kind>6 || effect->Kind==0) return false;
    // Table 14039354c: inactive, linear RGB, triangular RGB, sine RGB,
    // bipolar sine RGB, repeating cosine RGB, linear scalar at output+0xc.
    const auto kind=effect->Kind;
    const float time=Light_Time()-effect->Start;
    if(kind!=5 && (0.0f>time || effect->Start==0.0f || time>=effect->Duration)) return Expire_Light(owner,effect);
    if(kind==6) {
        const float first=effect->First[0]; const float difference=output[0]-first;
        output[3]=difference*(time/effect->Duration)+first; return true;
    }
    if(kind==1) {
        const float x=effect->First[0], y=effect->First[1], z=effect->First[2];
        const float ratio=time/effect->Duration;
        const float dx=output[0]-x, dy=output[1]-y;
        output[0]=dx*ratio+x; const float dz=output[2]-z;
        output[1]=dy*ratio+y; output[2]=dz*ratio+z; return true;
    }
    if(kind==2 || kind==3) {
        const float x=effect->First[0], y=effect->First[1], z=effect->First[2];
        const float period=effect->Duration/static_cast<float>(effect->Cycles);
        const float periods=time/period;
        const auto whole=_mm_cvttss_si32(_mm_set_ss(periods));
        float ratio=(time-static_cast<float>(whole)*period)/period;
        if(kind==2) { if(!(0.5f>ratio)) ratio=1.0f-ratio; ratio=ratio*2.0f; }
        else ratio=Sine(ratio*Light_Pi_ND);
        float amount=Minimum(1.0f,Maximum(0.0f,ratio));
        const float dx=x-output[0], dy=y-output[1], dz=z-output[2];
        output[0]=dx*amount+output[0]; output[1]=dy*amount+output[1]; output[2]=dz*amount+output[2]; return true;
    }
    if(kind==4) {
        float x=effect->First[0], y=effect->First[1], z=effect->First[2];
        const float bx=effect->Second[0], by=effect->Second[1], bz=effect->Second[2];
        const float period=effect->Duration/static_cast<float>(effect->Cycles);
        const auto whole=_mm_cvttss_si32(_mm_set_ss(time/period));
        const float phase=(time-static_cast<float>(whole)*period)/period;
        const float angle=(Light_Pi_ND*2.0f)*phase;
        const float ratio=Minimum(1.0f,Maximum(-1.0f,Sine(angle)));
        float amount=ratio;
        // COMISS jae treats unordered as false, taking the sign-flip arm.
        if(!(ratio>=0.0f)) { amount=std::bit_cast<float>(std::bit_cast<std::uint32_t>(ratio)^0x80000000u); x=bx; y=by; z=bz; }
        const float ox=output[0], oy=output[1], oz=output[2];
        output[0]=(x-ox)*amount+ox; output[1]=(y-oy)*amount+oy; output[2]=(z-oz)*amount+oz; return true;
    }
    const float x=effect->First[0], y=effect->First[1], z=effect->First[2];
    float phase=time/effect->Duration;
    const float whole=std::floor(phase);
    phase=((phase-whole)*2.0f)*Light_Pi_ND;
    const float cosine=Cosine(phase);
    const float ratio=Minimum(1.0f,Maximum(0.0f,(cosine+1.0f)/2.0f));
    const float dx=output[0]-x, dy=output[1]-y;
    output[0]=dx*ratio+x; const float dz=output[2]-z;
    output[1]=dy*ratio+y; output[2]=dz*ratio+z; return true;
}
REIMPL_REPLACE(0x140392fe0,leaf::Update_Light_Effect_ND);

std::uint32_t SpecialAbilityEventClass_Pack_ND(void* self,void* output) {
    if(!output) return 0;
    auto* event=static_cast<SpecialAbilityEvent*>(self); auto* stream=static_cast<BitStreamClass*>(output);
    std::uint8_t success=static_cast<std::uint8_t>(reinterpret_cast<ScheduledEventClass*>(self)->ScheduledEventClass::Pack(stream));
    auto bits=[&](std::uint32_t value,std::int32_t count) { success&=static_cast<std::uint8_t>(stream->Write_Bits(value,count)); };
    auto quantized=[&](float value,std::int32_t field) { success&=static_cast<std::uint8_t>(Write_Quantized_Field(output,value,field)); };
    bits(event->Kind,3);
    // Jump table 1404b4d54 maps kinds 1..7 to these arms.
    switch(event->Kind) {
    case 1: bits(event->FirstId,32); bits(event->SecondId,32); break;
    case 2:
        bits(event->FirstId,32); bits(event->SecondId,32); bits(event->Source->Id,16);
        quantized(event->Value50,8); quantized(event->Seconds*1000.0f,5);
        quantized(event->CommonValue,5); bits(event->Flag150,1); break;
    case 3: {
        auto* pair=reinterpret_cast<AbilityPair*>(event->Pair);
        bits(event->FirstId,32); bits(event->SecondId,32); bits(pair->Id,32);
        bits(pair->First->Id,16); bits(pair->Second->Id,16);
        quantized(Sum_Clamped_Float_List_BX(event->Pair),8);
        quantized(event->ValueA0,5); quantized(event->ValueA4,5);
        bits(event->FlagC8,1); bits(event->FlagC9,1); bits(event->FlagCA,1); break;
    }
    case 4:
        bits(event->FirstId,32); bits(event->SecondId,32); bits(event->Type->Id,32);
        quantized(event->Value60,8); quantized(event->CommonValue,5); bits(event->Flag150,1); break;
    case 5:
        bits(event->FirstId,32); bits(event->SecondId,32); bits(event->ThirdId,32);
        quantized(event->ThirdValue,8); quantized(event->CommonValue,5); break;
    case 6:
        bits(event->FirstId,32); bits(event->SecondId,32); success&=Save_Object_Order_LA(event->Order,output); break;
    case 7:
        bits(event->FirstId,32); bits(event->SecondId,32); quantized(event->ThirdValue,8); break;
    default: break;
    }
    return success;
}
REIMPL_REPLACE(0x1404b4990,leaf::SpecialAbilityEventClass_Pack_ND);
}

namespace {
// Camera controller, original name unknown. Offsets and clamp axes from
// 1402d0820. The referenced view has three separate extents at f0/f4/f8.
struct CameraExtents { std::uint8_t Pad[0xf0]; float X,Y,Z; };
struct CameraController {
    std::uint8_t Pad00[0x10]; float Pitch,Yaw; float Position[3]; std::uint8_t Pad24[0xc]; float Speed;
    std::uint8_t Pad34[0xda]; std::uint8_t UseViewBounds,Clamp;
    float Center[3],HalfSize[3],ViewCenter[3],ViewHalfSize[3]; std::uint8_t Pad140[8]; CameraExtents* View;
};
FIELD(CameraExtents,X,0xf0); FIELD(CameraExtents,Y,0xf4); FIELD(CameraExtents,Z,0xf8);
FIELD(CameraController,Pitch,0x10); FIELD(CameraController,Yaw,0x14); FIELD(CameraController,Position,0x18);
FIELD(CameraController,Speed,0x30); FIELD(CameraController,UseViewBounds,0x10e); FIELD(CameraController,Clamp,0x10f);
FIELD(CameraController,Center,0x110); FIELD(CameraController,HalfSize,0x11c); FIELD(CameraController,ViewCenter,0x128);
FIELD(CameraController,ViewHalfSize,0x134); FIELD(CameraController,View,0x148);

// SpaceLocationPerceptualEvaluatorClass (1408c0918); optional location
// token at +f0. Geometry bounds buffer occupies rsp+50..70, 0x20 bytes.
struct LocationPoint { std::uint8_t Pad[0x30]; float X,Y; };
struct LocationEvaluator {
    std::uint8_t Base[0x98]; float X,Y,Width,Height; std::uint8_t PadA8[0x48]; LocationPoint* Point;
};
struct PlayerId { std::uint8_t Pad[0x4c]; std::int32_t Id; };
struct EvaluationAgent { std::uint8_t Pad[0x50]; PlayerId* Player; };
struct EvaluationContext { std::uint8_t Pad[0x58]; EvaluationAgent* Agent; };
struct ActiveMode { void* Vtable; std::uint8_t Pad08[0x10]; void* Objects; };
struct BoundsBuffer { float Center[3], Extents[3]; std::uint8_t Pad18[8]; };
struct EvaluationObject { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x214]; void* Type; };
struct ObjectResults { void* Vtable; EvaluationObject** Objects; std::int32_t Count; };
FIELD(LocationPoint,X,0x30); FIELD(LocationPoint,Y,0x34);
FIELD(LocationEvaluator,X,0x98); FIELD(LocationEvaluator,Y,0x9c); FIELD(LocationEvaluator,Width,0xa0);
FIELD(LocationEvaluator,Height,0xa4); FIELD(LocationEvaluator,Point,0xf0);
FIELD(PlayerId,Id,0x4c); FIELD(EvaluationAgent,Player,0x50); FIELD(EvaluationContext,Agent,0x58);
FIELD(ActiveMode,Vtable,0); FIELD(ActiveMode,Objects,0x18); FIELD(BoundsBuffer,Extents,0xc);
static_assert(sizeof(BoundsBuffer)==0x20);
FIELD(EvaluationObject,Position,0x78); FIELD(EvaluationObject,Type,0x298);
FIELD(ObjectResults,Objects,8); FIELD(ObjectResults,Count,0x10);
#undef FIELD
}

namespace leaf {
std::uintptr_t Move_Camera_Plane_ND(void* self,float horizontal,float vertical) {
    auto* camera=static_cast<CameraController*>(self);
    const float pi=std::bit_cast<float>(std::uint32_t{0x40490fdb}), two=std::bit_cast<float>(std::uint32_t{0x40000000}), degrees=std::bit_cast<float>(std::uint32_t{0x43b40000});
    const float radians=((pi*two)/degrees)*(-camera->Yaw);
    const float sine=Sine(radians), cosine=Cosine(radians), zero=0.0f;
    const float a=(cosine*zero+sine)*horizontal;
    const float b=(cosine-sine*zero)*vertical;
    const float c=(cosine*zero-sine)*vertical;
    const float d=(sine*zero+cosine)*horizontal;
    const float z=(cosine*zero-sine*zero)*vertical+(cosine*zero+sine*zero)*horizontal;
    const float scale=camera->Speed*std::bit_cast<float>(std::uint32_t{0x3c23d70a});
    const float xMove=(b+a)+zero*zero;
    const float yMove=(c+d)+zero*zero;
    const float zMove=z+zero;
    camera->Position[1]=camera->Position[1]-scale*xMove;
    camera->Position[0]=camera->Position[0]-yMove*scale;
    camera->Position[2]=camera->Position[2]-scale*zMove;
    if(camera->Clamp) {
        const float x=camera->Position[0],y=camera->Position[1],height=camera->Position[2];
        Matrix34 matrix=Identity();
        matrix.Row[0][3]=((y*zero+x)+height*zero)+zero;
        matrix.Row[1][3]=((x*zero+y)+height*zero)+zero;
        matrix.Row[2][3]=((x*zero+y*zero)+height)+zero;
        Rotate_Transform_X_BW(&matrix,((pi*two)/degrees)*std::bit_cast<float>(std::uint32_t{0x42b40000}));
        Rotate_Matrix_Y_BT(&matrix,((pi*two)/degrees)*(-camera->Yaw));
        Rotate_Transform_X_BW(&matrix,(-camera->Pitch)*((pi*two)/degrees));
        if(camera->UseViewBounds) {
            auto* view=camera->View;
            float limit=(camera->ViewHalfSize[0]+camera->ViewCenter[0])-view->X;
            if(camera->Position[0]>limit) camera->Position[0]=(camera->ViewHalfSize[0]+camera->ViewCenter[0])-view->X;
            else {
                limit=(camera->ViewCenter[0]-camera->ViewHalfSize[0])+view->X;
                if(limit>camera->Position[0]) camera->Position[0]=(camera->ViewCenter[0]-camera->ViewHalfSize[0])+view->X;
            }
            limit=(camera->ViewHalfSize[1]+camera->ViewCenter[1])-view->Y;
            if(camera->Position[1]>limit) camera->Position[1]=(camera->ViewHalfSize[1]+camera->ViewCenter[1])-view->Y;
            else {
                limit=(camera->ViewCenter[1]-camera->ViewHalfSize[1])+view->Z;
                if(limit>camera->Position[1]) camera->Position[1]=(camera->ViewCenter[1]-camera->ViewHalfSize[1])+view->Z;
            }
        } else {
            float limit=camera->HalfSize[0]+camera->Center[0];
            if(camera->Position[0]>limit) camera->Position[0]=camera->HalfSize[0]+camera->Center[0];
            else { limit=camera->Center[0]-camera->HalfSize[0]; if(limit>camera->Position[0]) camera->Position[0]=camera->Center[0]-camera->HalfSize[0]; }
            limit=camera->HalfSize[1]+camera->Center[1];
            if(camera->Position[1]>limit) camera->Position[1]=camera->HalfSize[1]+camera->Center[1];
            else { limit=camera->Center[1]-camera->HalfSize[1]; if(limit>camera->Position[1]) camera->Position[1]=camera->Center[1]-camera->HalfSize[1]; }
        }
    }
    if(std::fabs(horizontal)>std::bit_cast<float>(std::uint32_t{0x3a83126f}) || std::fabs(vertical)>std::bit_cast<float>(std::uint32_t{0x3a83126f})) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        // GameModeClass slot 83: LandModeClass 1403b8780 -> 140137870
        // reads only self and returns eax; base/space/galactic 14001fa90
        // leave residual rax. CODEX_INDIRECT rule 5 retains it as uintptr_t.
        if(mode) return Slot<std::uintptr_t (*)(void*)>(mode,83)(mode);
    }
    return 0;
}
REIMPL_REPLACE(0x1402d0820,leaf::Move_Camera_Plane_ND);

std::uint8_t SpaceLocationPerceptualEvaluatorClass_Evaluate_ND(void* self,void* input,double* out) {
    auto* evaluator=static_cast<LocationEvaluator*>(self); auto* context=static_cast<EvaluationContext*>(input);
    auto* mode=*engine::modes::Manager_Field<ActiveMode*,0x38>();
    // Original point local is 0x10 bytes (rsp+40..50); all three floats zero.
    float point[4]={0,0,0,0};
    auto* objects=static_cast<ObjectResults*>(Filter_Objects_KX(mode->Objects,0x11,-1,-1,point,0.0f,0x7fffffff,-1));
    if(!objects) return 0;
    auto* manager=engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>();
    if(!leaf_c::Item_After_Match(manager,*engine::modes::Manager_Field<void*,0x38>())) {
        // TacticalLocationPerceptualEvaluatorClass slot 12, 14072e0f0
        // (also the Land/Space tables): self, context, double*; returns al.
        auto result=Slot<std::uint8_t (*)(void*,void*,double*)>(self,12)(self,input,out);
        *out=(0x1p+0)-*out; return result;
    }
    const bool attacker=reimpl::original<bool (*)(void*,std::int32_t)>(0x14028aec0)(manager,context->Agent->Player->Id);
    const char* name=attacker ? "ATTACKER ENTRY POSITION" : "DEFENDING FORCES POSITION";
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name);
    if(!type) return 0;
    *out=0;
    float y,x;
    if(evaluator->Point) { y=evaluator->Point->Y; x=evaluator->Point->X; }
    else { y=evaluator->Height/2.0f+evaluator->Y; x=evaluator->Width/2.0f+evaluator->X; }
    mode=*engine::modes::Manager_Field<ActiveMode*,0x38>(); BoundsBuffer buffer;
    // GameModeClass slot 63, Get_Bounds: 14035e390, land 1403b8020,
    // space 1404d7780. All take self + output and fill six floats.
    auto* bounds=static_cast<BoundsBuffer*>(Slot<void* (*)(void*,void*)>(mode,63)(mode,&buffer));
    const float xx=bounds->Extents[0]*bounds->Extents[0];
    const float yy=bounds->Extents[1]*bounds->Extents[1];
    const double diameter=static_cast<double>(foundation::Square_Root(xx+yy))* (2.0);
    for(std::int32_t i=0;i<objects->Count;++i) {
        auto* object=objects->Objects[i];
        if(object && object->Type==type) {
            const float dy=object->Position[1]-y,dx=object->Position[0]-x;
            const float distance=foundation::Square_Root(dy*dy+dx*dx);
            const double score=(1.0)-static_cast<double>(distance)/diameter;
            *out=*out>score ? *out : score; // MAXSD chooses score when unordered/equal.
        }
    }
    return 1;
}
REIMPL_REPLACE(0x14072de80,leaf::SpaceLocationPerceptualEvaluatorClass_Evaluate_ND);
}
