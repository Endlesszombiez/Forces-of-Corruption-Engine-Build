#include "game/anim/clip_storage.hpp"
#include "game/anim/animation_records.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <bit>
#include <new>
#include <stdexcept>
#include <windows.h>
namespace engine::animation {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
void* Delete_Sample(void* self,std::uint32_t flags){Clear_Raw_Sample(*static_cast<AnimationSampleStorage*>(self));if(flags&1)foundation::Deallocate(self);return self;}
Delete vector3_table[]={Delete_Sample},quaternion_table[]={Delete_Sample},raw_records_table[]={Delete_Raw_Record_Vector};
void Initialize_Sample(AnimationSampleStorage& s,bool rotation){s={reinterpret_cast<std::uint64_t>(rotation?quaternion_table:vector3_table),nullptr,0,0};}
}
void* Raw_Record_Table() noexcept{return raw_records_table;}
void Clear_Raw_Sample(AnimationSampleStorage& s) noexcept {
 if(s.Backing){if(s.Flags&0x80000000u)HeapFree(GetProcessHeap(),0,s.Backing);else foundation::Deallocate(s.Backing);}
 s.Backing=nullptr;s.Count=0;s.Flags&=0x80000000u;
}
void* Construct_Raw_Record(void* self){auto* r=::new(self) RawAnimationRecord{};for(unsigned i=0;i<3;++i)Initialize_Sample(r->Samples[i],i==2);return self;}
REIMPL_REPLACE(0x14019ec30,engine::animation::Construct_Raw_Record);
void Destroy_Raw_Record(void* self){auto& r=*static_cast<RawAnimationRecord*>(self);clear_animation_auxiliary_storage(&r.Aux80);clear_animation_auxiliary_storage(&r.Aux70);for(unsigned i=3;i;--i)Clear_Raw_Sample(r.Samples[i-1]);r.~RawAnimationRecord();}
REIMPL_REPLACE(0x14019ecb0,engine::animation::Destroy_Raw_Record);
void* Construct_Quantized_Record(void* self){auto* r=::new(self) QuantizedAnimationRecord{};for(auto& x:r->Scale34)x=1;const auto one=std::bit_cast<std::uint32_t>(1.f);r->Word50=r->Word54=r->Word58=one;r->TranslationIndex=r->ScaleIndex=r->RotationIndex=0xffff;r->DefaultRotation[3]=32767;return self;}
REIMPL_REPLACE(0x1401a0e30,engine::animation::Construct_Quantized_Record);
void Clear_Quantized_Records(void* self){
 auto& v=*static_cast<game_stl::Vector<QuantizedAnimationRecord>*>(self);
 if(v.First){for(auto* p=v.First;p!=v.Last;++p){clear_animation_auxiliary_storage(&p->Aux78);clear_animation_auxiliary_storage(&p->Aux68);p->~QuantizedAnimationRecord();}game_stl::Free_Storage(&v);}v={};
}
REIMPL_REPLACE(0x1401a1ba0,engine::animation::Clear_Quantized_Records);
void* Delete_Raw_Record_Vector(void* self,std::uint32_t flags){auto& v=*static_cast<RawRecordVector*>(self);v.VTable=Raw_Record_Table();clear_raw_animation_records(&v);if(flags&1)foundation::Deallocate(self);return self;}
REIMPL_REPLACE(0x14019f200,engine::animation::Delete_Raw_Record_Vector);
void Allocate_Raw_Records(RawRecordVector& v,std::size_t n){
 if(v.Data)throw std::logic_error("Raw record destination is not empty");
 if(n>0x7fffffffu||n>(SIZE_MAX-8)/sizeof(RawAnimationRecord))throw std::length_error("Raw animation tracks");
 if(!n)return;
 auto* block=static_cast<std::uint64_t*>(foundation::Allocate(n*sizeof(RawAnimationRecord)+8));*block=n;auto* data=reinterpret_cast<RawAnimationRecord*>(block+1);std::size_t built=0;
 try{for(;built<n;++built)Construct_Raw_Record(data+built);}catch(...){while(built)Destroy_Raw_Record(data+--built);foundation::Deallocate(block);throw;}
 v.Data=data;v.Count=static_cast<std::int32_t>(n);v.Flags=static_cast<std::uint32_t>(n);v.VTable=Raw_Record_Table();
}
void Allocate_Quantized_Records(QuantizedAnimation& clip,std::size_t n){
 if(clip.RecordBegin)throw std::logic_error("Quantized record destination is not empty");
 if(n>static_cast<std::size_t>(INT_MAX)/sizeof(QuantizedAnimationRecord))throw std::length_error("Quantized animation tracks");
 if(!n)return;
 auto* data=static_cast<QuantizedAnimationRecord*>(game_stl::Allocate_Bytes(n*sizeof(QuantizedAnimationRecord)));clip.RecordBegin=clip.RecordEnd=data;clip.RecordCap=data+n;
 for(std::size_t i=0;i<n;++i){Construct_Quantized_Record(clip.RecordEnd);++clip.RecordEnd;}
}
}
