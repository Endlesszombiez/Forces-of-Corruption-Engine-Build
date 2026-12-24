#include "game/foundation/memory.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/render/model_hierarchy.hpp"
// Round BZ. Original names unknown except the weather manager operation.
#include "leaf_api_bz.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"
#include "game/core/debug.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <xmmintrin.h>
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"

namespace {
struct KeyBinding { std::int32_t Key, Modifier; };
static_assert(sizeof(KeyBinding)==8);
struct BindingList { void* Vtable; KeyBinding* Items; std::int32_t Count; };
static_assert(offsetof(BindingList,Items)==8);
static_assert(offsetof(BindingList,Count)==0x10);
struct VolumeRamp { float Current, Target, Delta; std::uint8_t Unknown[8]; };
static_assert(sizeof(VolumeRamp)==0x14);
struct AudioOwner {
    std::uint8_t Pad[0xfa0]; VolumeRamp Ramps[4];
    std::uint8_t Pad_ff0[0x10]; float Position[3], Direction[3], Up[3];
};
static_assert(offsetof(AudioOwner,Ramps)==0xfa0);
static_assert(offsetof(AudioOwner,Position)==0x1000);
static_assert(offsetof(AudioOwner,Direction)==0x100c);
static_assert(offsetof(AudioOwner,Up)==0x1018);
struct SampleSlot { void* Sample; std::uint8_t Active; std::uint8_t Pad09[0x27]; std::int32_t Id; std::uint8_t Tail[4]; };
static_assert(sizeof(SampleSlot)==0x38);
// Sample records have a 0x40 stride; only their sample/active/id portion is known.
struct SampleRecord { SampleSlot Slot; std::uint8_t Tail[8]; };
static_assert(sizeof(SampleRecord)==0x40);
static_assert(offsetof(SampleSlot,Id)==0x30);
struct SamplePool { std::uint8_t Pad[0x28]; SampleRecord Records[16]; };
static_assert(offsetof(SamplePool,Records)==0x28);
struct StreamRecord { void* Stream; std::uint8_t Active; std::uint8_t Pad09[0x37]; std::int32_t Id; std::uint8_t Tail[0xc]; };
static_assert(sizeof(StreamRecord)==0x50);
static_assert(offsetof(StreamRecord,Id)==0x40);
struct StreamPool { std::uint8_t Pad[0x14]; std::int32_t Count; std::uint8_t Pad18[8]; StreamRecord Records[1]; };
static_assert(offsetof(StreamPool,Count)==0x14);
static_assert(offsetof(StreamPool,Records)==0x20);
struct ProjectedOwner {
    std::uint8_t Pad[0x68]; void* Projection;
    std::uint8_t Pad70[8]; float Scale[2]; float Extra;
    std::int32_t Bone, LastUpdate; std::uint8_t Pad8c[0x2c]; void* Type;
    std::uint8_t Padc0[4]; std::uint32_t TypeId;
};
static_assert(offsetof(ProjectedOwner,Projection)==0x68);
static_assert(offsetof(ProjectedOwner,Scale)==0x78);
static_assert(offsetof(ProjectedOwner,Extra)==0x80);
static_assert(offsetof(ProjectedOwner,Bone)==0x84);
static_assert(offsetof(ProjectedOwner,LastUpdate)==0x88);
static_assert(offsetof(ProjectedOwner,Type)==0xb8);
static_assert(offsetof(ProjectedOwner,TypeId)==0xc4);
struct Matrix34 { float Rows[3][4]; };
static_assert(sizeof(Matrix34)==0x30);
struct UniqueOwner { std::uint8_t Pad[0x1a8]; DynamicVectorClass<void*> Entries; };
static_assert(offsetof(UniqueOwner,Entries)==0x1a8);
struct OwnerRecord { std::uint32_t Unknown; std::int32_t FirstOwner, SecondOwner; std::uint8_t Tail[0x4c]; };
static_assert(sizeof(OwnerRecord)==0x58);
static_assert(offsetof(OwnerRecord,FirstOwner)==4);
static_assert(offsetof(OwnerRecord,SecondOwner)==8);
struct OwnershipLists { std::uint8_t Pad[0x468]; DynamicVectorClass<OwnerRecord> First, Second; };
static_assert(offsetof(OwnershipLists,First)==0x468);
static_assert(offsetof(OwnershipLists,Second)==0x480);
struct StringSpan { std::string* Begin; std::string* End; std::string* Capacity; };
static_assert(sizeof(StringSpan)==0x18);
struct WeatherEvent { std::string Name; std::uint8_t Pad20[0x38]; StringSpan Samples, Streams, Spatial; };
static_assert(offsetof(WeatherEvent,Samples)==0x58);
static_assert(offsetof(WeatherEvent,Streams)==0x70);
static_assert(offsetof(WeatherEvent,Spatial)==0x88);
struct WeatherManager {
    std::uint8_t Pad[0x30]; std::uint8_t Active; std::uint8_t Pad31[3];
    std::int32_t Index; std::uint32_t Value38; std::uint8_t Pad3c[4];
    WeatherEvent* Event; std::uint64_t Value48, Value50; std::uint32_t Value58;
};
static_assert(offsetof(WeatherManager,Active)==0x30);
static_assert(offsetof(WeatherManager,Index)==0x34);
static_assert(offsetof(WeatherManager,Value38)==0x38);
static_assert(offsetof(WeatherManager,Event)==0x40);
static_assert(offsetof(WeatherManager,Value48)==0x48);
static_assert(offsetof(WeatherManager,Value50)==0x50);
static_assert(offsetof(WeatherManager,Value58)==0x58);
struct Pair { std::int32_t Low, High; };
static_assert(sizeof(Pair)==8);
struct PairOwner { std::uint8_t Pad[0x60]; DynamicVectorClass<Pair> Pairs; };
static_assert(offsetof(PairOwner,Pairs)==0x60);
struct NamedId { std::string Name; std::uint32_t Id; std::uint32_t Unknown; };
static_assert(sizeof(NamedId)==0x28);
static_assert(offsetof(NamedId,Id)==0x20);
struct NamedIdOwner { std::uint8_t Pad[0x2098]; NamedId* Begin; NamedId* End; };
static_assert(offsetof(NamedIdOwner,Begin)==0x2098);
static_assert(offsetof(NamedIdOwner,End)==0x20a0);
struct CategoryEntry { std::uint64_t Unknown; void* Value; std::uint64_t Other; };
static_assert(sizeof(CategoryEntry)==0x18);
static_assert(offsetof(CategoryEntry,Value)==8);
struct CategorySpan { CategoryEntry* Begin; CategoryEntry* End; CategoryEntry* Capacity; };
static_assert(sizeof(CategorySpan)==0x18);
struct CategoryOwner { std::uint8_t Pad[0xad0]; CategorySpan Categories[6]; };
static_assert(offsetof(CategoryOwner,Categories)==0xad0);
template<class T> std::int64_t Count_Bytes(T* begin,T* end,std::int64_t stride) {
    return (reinterpret_cast<std::intptr_t>(end)-reinterpret_cast<std::intptr_t>(begin))/stride;
}
}

namespace leaf {
std::int32_t Find_Key_Binding_BZ(void* self,std::int32_t key) {
    auto* owner=static_cast<BindingList*>(self);
    const bool shift=statics::Is_Key_Down<0x10>();
    const std::int32_t control=statics::Is_Key_Down<0x11>()?2:0;
    const std::int32_t alt=statics::Is_Key_Down<0x12>()?3:0;
    for(std::int32_t i=0;i<owner->Count;++i) {
        const auto& entry=owner->Items[i]; if(entry.Key!=key) continue;
        if((entry.Modifier==0 && !shift && control==0 && alt==0) ||
           (entry.Modifier==1 && shift) || (entry.Modifier==2 && (control==2 || alt==2)) ||
           (entry.Modifier==3 && alt==3)) return i;
    }
    return -1;
}
REIMPL_REPLACE(0x1402127f0,Find_Key_Binding_BZ);

void Set_Audio_Volume_Ramp_BZ(void* self,std::uint32_t index,float target,float duration) {
    if(index>3) return;
    auto* owner=static_cast<AudioOwner*>(self); auto& ramp=owner->Ramps[index];
    // SSE's second operand wins on NaN and ties, including signed zero.
    const float bounded=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f),_mm_max_ss(_mm_setzero_ps(),_mm_set_ss(target))));
    ramp.Target=bounded; ramp.Delta=bounded-ramp.Current;
    if(duration>0.0f) ramp.Delta=ramp.Delta/duration;
    ramp.Delta=ramp.Delta/1000.0f; // 0x1408007f8
    if(ramp.Delta==0.0f || duration==0.0f) ramp.Current=bounded;
    using TimeFn=std::uint32_t(*)();
    const auto now=engine::timing::Clock_Ticks();
    leaf::Update_Audio_Listener_VX(owner,now-engine::timing::Clock_Origin(),owner->Position,owner->Direction,owner->Up);
}
REIMPL_REPLACE(0x14021ce30,Set_Audio_Volume_Ramp_BZ);





void Update_Projected_Position_BZ(void* self,const float* position,float angle,std::int32_t frame,std::uint8_t force) {
    auto* owner=static_cast<ProjectedOwner*>(self);
    if(frame==owner->LastUpdate && force!=1) return;
    owner->LastUpdate=frame; if(!owner->Projection) return;
    float out[3]; float scale[2];
    if(owner->Bone>0 && Is_Projected_Scene_Type(owner->Type?owner->TypeId:0xffffffffu)) {
        auto* render=game::Get_Hierarchy_Model(owner); Matrix34 transform;
        static_cast<bool>(leaf::alHModel_Copy_Matrix_NF(render,owner->Bone,&transform));
        scale[0]=owner->Scale[0]; scale[1]=owner->Scale[1];
        out[0]=transform.Rows[0][3]; out[1]=transform.Rows[1][3]; out[2]=transform.Rows[2][3];
    } else {
        scale[0]=owner->Scale[0]; scale[1]=owner->Scale[1];
        out[0]=position[0]; out[1]=position[1]; out[2]=position[2];
    }
    leaf::Update_Terrain_Shadow_Transform_TM(owner->Projection,out,angle,scale,owner->Extra);
}
REIMPL_REPLACE(0x140266340,Update_Projected_Position_BZ);

void Add_Unique_Owner_Entry_BZ(void* self,void* entry) {
    auto& entries=static_cast<UniqueOwner*>(self)->Entries;
    for(std::int32_t i=0;i<entries.ActiveCount;++i) if(entries.Vector[i]==entry) return;
    if(entries.ActiveCount>=entries.VectorMax) {
        const auto increment=entries.VectorMax/10<10?10:entries.VectorMax/10;
        Resize_Pointer_Vector_BV(&entries,static_cast<std::uint32_t>(entries.VectorMax+increment),0,1);
    }
    entries.Vector[entries.ActiveCount]=entry; ++entries.ActiveCount;
}
REIMPL_REPLACE(0x14027f860,Add_Unique_Owner_Entry_BZ);

bool Has_Current_Owner_Record_BZ(void* self) {
    const auto ownerId=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* owner=static_cast<OwnershipLists*>(self);
    for(std::int32_t i=0;i<owner->First.ActiveCount;++i) {
        const auto& r=owner->First.Vector[i]; if(r.SecondOwner==ownerId || r.FirstOwner==ownerId) return true;
    }
    for(std::int32_t i=0;i<owner->Second.ActiveCount;++i) {
        const auto& r=owner->Second.Vector[i]; if(r.SecondOwner==ownerId || r.FirstOwner==ownerId) return true;
    }
    return false;
}
REIMPL_REPLACE(0x1402b0350,Has_Current_Owner_Record_BZ);

void Weather_Fade_Out_Active_Loop_BZ(void* self) {
    auto* owner=static_cast<WeatherManager*>(self); if(!owner->Active) return;
    auto* event=owner->Event;
    if(event) {
        const auto n=static_cast<std::uint32_t>(Count_Bytes(event->Samples.Begin,event->Samples.End,32))+
            static_cast<std::uint32_t>(Count_Bytes(event->Streams.Begin,event->Streams.End,32))+
            static_cast<std::uint32_t>(Count_Bytes(event->Spatial.Begin,event->Spatial.End,32));
        if(static_cast<std::int32_t>(n)>0) {
            Debug_Printf("WeatherAudioManagerClass::Fade_Out_Active_Loop(): %s\n",event->Name.c_str());
            static_cast<bool>(leaf::Remove_Or_Fade_Audio_UC(audio::Primary_Sound_Manager_Field<void,0x0>(),event,5.0f));
        }
    }
    owner->Value38=0; owner->Event=nullptr; owner->Value48=0; owner->Value50=0; owner->Value58=0;
    owner->Active=0; owner->Index=-1;
}
REIMPL_REPLACE(0x140323660,Weather_Fade_Out_Active_Loop_BZ);

void Add_Unique_Pair_BZ(void* self,std::int32_t high,std::int32_t low) {
    auto& pairs=static_cast<PairOwner*>(self)->Pairs;
    for(std::int32_t i=0;i<pairs.ActiveCount;++i) if(pairs.Vector[i].High==high && pairs.Vector[i].Low==low) return;
    if(pairs.ActiveCount>=pairs.VectorMax) {
        const auto increment=pairs.VectorMax/10<10?10:pairs.VectorMax/10;
        Resize_Pointer_Vector_BV(&pairs,static_cast<std::uint32_t>(pairs.VectorMax+increment),0,1);
    }
    pairs.Vector[pairs.ActiveCount]={low,high}; ++pairs.ActiveCount;
}
REIMPL_REPLACE(0x140341f40,Add_Unique_Pair_BZ);

void Assign_Owned_Cstr_Reusing_BZ(void* self,const char* source) {
    auto** destination=static_cast<char**>(self);char* buffer=*destination;
    if(!source){foundation::Deallocate(buffer);*destination=nullptr;return;}
    const auto length=std::strlen(source);
    if(!buffer || std::strlen(buffer)<length){
        auto* incoming=static_cast<char*>(foundation::Allocate(length+1));
        std::memcpy(incoming,source,length+1);
        foundation::Deallocate(buffer);*destination=incoming;return;
    }
    // Retain native forward-copy behavior for in-place reuse/interior sources.
    char value;do{value=*source++;*buffer++=value;}while(value);
}
REIMPL_REPLACE(0x1403547c0,Assign_Owned_Cstr_Reusing_BZ);

std::uint32_t Find_Named_Id_Case_Insensitive_BZ(void* self,const std::string* name) {
    if(!name) return 0xffff;
    auto* owner=static_cast<NamedIdOwner*>(self); std::uint32_t i=0;
    if(Count_Bytes(owner->Begin,owner->End,40)==0) return 0xffff;
    do {
        if(foundation::Compare_Case_Insensitive(owner->Begin[i].Name.c_str(),name->c_str())==0) return owner->Begin[i].Id;
        ++i;
    } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(Count_Bytes(owner->Begin,owner->End,40)));
    return 0xffff;
}
REIMPL_REPLACE(0x140371070,Find_Named_Id_Case_Insensitive_BZ);

void* Category_Value_With_Fallback_BZ(void* self,std::uint32_t category,std::int32_t index) {
    if(category>5) return nullptr;
    auto* owner=static_cast<CategoryOwner*>(self);
    for(auto c=static_cast<std::int32_t>(category);c>=0;--c) {
        auto& list=owner->Categories[c]; const auto count=Count_Bytes(list.Begin,list.End,24);
        if(count==0) continue;
        if(index<0 || index>=static_cast<std::int32_t>(count)) return nullptr;
        return list.Begin[index].Value;
    }
    return nullptr;
}
REIMPL_REPLACE(0x140373e30,Category_Value_With_Fallback_BZ);

bool Angles_Equal_Within_Tolerance_BZ(const float* first,const float* second) {
    for(std::int32_t i=0;i<3;++i) {
        float a=first[i],b=second[i];
        if(a<0.0f) a=a+360.0f; if(b<0.0f) b=b+360.0f; // 0x1408007f4
        // 0x140815de4 is the nearest binary32 to 0.0001.
        if(!(a-b<0.0001f) || !(b-a<0.0001f)) return false;
    }
    return true;
}
REIMPL_REPLACE(0x140386170,Angles_Equal_Within_Tolerance_BZ);
}
