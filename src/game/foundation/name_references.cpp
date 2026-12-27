#include "game/foundation/name_references.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/reference_batch.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <algorithm>
namespace {
struct Registry {foundation::OwnedTrivialVector<void*> Entries,Vectors;Registry(){Entries.IsAllocated=Vectors.IsAllocated=-1;}};
Registry& State(){static Registry state;return state;}
std::int32_t Capacity(std::uint32_t word){return static_cast<std::int32_t>(word<<1)>>1;}
void Register(void* entry){State().Entries.Append(entry);}
void Remove(void* entry){foundation::ReferenceBatch<void>::Remove(State().Entries.Storage(),entry);}
char* Duplicate(const char* source){auto* result=static_cast<char*>(foundation::Allocate(std::strlen(source)+1));auto* out=result;do{*out++=*source;}while(*source++);return result;}
void* Delete_Vector(void* vector,std::uint32_t flags){foundation::Destroy_Name_Reference_Vector(vector);if(flags&1)foundation::Deallocate_Sized(vector,0x18);return vector;}
using Delete=void*(*)(void*,std::uint32_t);Delete Vector_Table[]={Delete_Vector};
void Destroy_Entry_Registry_Vector(void* vector);
void Destroy_Vector_Registry_Vector(void* vector);
void* Delete_Entry_Registry_Vector(void* vector,std::uint32_t flags){Destroy_Entry_Registry_Vector(vector);if(flags&1)foundation::Deallocate_Sized(vector,0x18);return vector;}
void* Delete_Vector_Registry_Vector(void* vector,std::uint32_t flags){Destroy_Vector_Registry_Vector(vector);if(flags&1)foundation::Deallocate_Sized(vector,0x18);return vector;}
Delete Entry_Registry_Table[]={Delete_Entry_Registry_Vector};
Delete Vector_Registry_Table[]={Delete_Vector_Registry_Vector};
void Destroy_Entry_Registry_Vector(void* vector){static_cast<DynamicVectorClass<void*>*>(vector)->VTable=Entry_Registry_Table;foundation::free_dynamic_vector_storage(vector);}
void Destroy_Vector_Registry_Vector(void* vector){static_cast<DynamicVectorClass<void*>*>(vector)->VTable=Vector_Registry_Table;foundation::free_dynamic_vector_storage(vector);}
REIMPL_REPLACE(0x140369b00,Destroy_Entry_Registry_Vector);
REIMPL_REPLACE(0x140365fd0,Delete_Entry_Registry_Vector);
REIMPL_REPLACE(0x140369a90,Destroy_Vector_Registry_Vector);
REIMPL_REPLACE(0x140366010,Delete_Vector_Registry_Vector);
int Initialize(foundation::OwnedTrivialVector<void*>& vector,std::uint32_t capacity,void(*cleanup)()){
    vector.ActiveCount=0;vector.Vector=static_cast<void**>(HeapAlloc(GetProcessHeap(),0,static_cast<SIZE_T>(capacity)*8));vector.VectorMax=capacity;vector.IsAllocated=-1;
    return std::atexit(cleanup);
}
}
namespace foundation {
DynamicVectorClass<void*>* Name_Entry_Registry(){return ReferenceBatch<void>::Expose(State().Entries.Storage());}
DynamicVectorClass<void*>* Name_Vector_Registry(){return ReferenceBatch<void>::Expose(State().Vectors.Storage());}
int Initialize_Name_Entry_Registry(){return Initialize(State().Entries,0x17318,Clear_Name_Entry_Registry);}
int Initialize_Name_Vector_Registry(){return Initialize(State().Vectors,0xb3b0,Clear_Name_Vector_Registry);}
void Clear_Name_Entry_Registry(){State().Entries.Clear();}
void Clear_Name_Vector_Registry(){State().Vectors.Clear();}
void Clear_Name_Reference_Registries(){Clear_Name_Entry_Registry();Clear_Name_Vector_Registry();}
REIMPL_REPLACE(0x140017d10,foundation::Initialize_Name_Entry_Registry);
REIMPL_REPLACE(0x140017c70,foundation::Initialize_Name_Vector_Registry);
REIMPL_REPLACE(0x1407f0200,foundation::Clear_Name_Entry_Registry);
REIMPL_REPLACE(0x1407f0110,foundation::Clear_Name_Vector_Registry);
void Assign_Name_Reference_Text(void* object,const char* text){
    auto* entry=static_cast<Name_Reference*>(object);
    if(!text){if(entry->Name){Deallocate(entry->Name);entry->Name=nullptr;}return;}
    auto* staged=Duplicate(text);
    try{if(!entry->Name)Register(entry);}catch(...){Deallocate(staged);throw;}
    auto* old=entry->Name;entry->Name=staged;Deallocate(old);
}
void* Assign_Name_Reference(void* object,const void* source){
    auto* entry=static_cast<Name_Reference*>(object);const auto* from=static_cast<const Name_Reference*>(source);
    entry->Value=from->Value;const char* text=from->Name;Assign_Name_Reference_Text(entry,text);return object;
}
void* Copy_Name_Reference(void* object,const void* source){
    auto* entry=static_cast<Name_Reference*>(object);const auto* from=static_cast<const Name_Reference*>(source);
    entry->Name=nullptr;entry->Value=from->Value;const char* text=from->Name;Assign_Name_Reference_Text(entry,text);return object;
}
void Destroy_Name_Reference(void* object){
    auto* entry=static_cast<Name_Reference*>(object);if(!entry->Name)return;
    Remove(entry);if(entry->Name){Deallocate(entry->Name);entry->Name=nullptr;}
}
void* Delete_Name_Reference_Array(void* object,std::uint32_t flags){
    auto* entry=static_cast<Name_Reference*>(object);
    if(flags&2){auto* cookie=reinterpret_cast<std::uint64_t*>(entry)-1;auto count=*cookie;auto* end=entry+count;while(count){--end;--count;Destroy_Name_Reference(end);}if(flags&1)Deallocate_Sized(cookie,*cookie*16+8);return cookie;}
    Destroy_Name_Reference(entry);if(flags&1)Deallocate_Sized(entry,16);return object;
}
void Clear_Name_Reference_Vector(void* object){
    auto* vector=static_cast<Name_Reference_Vector*>(object);if(!vector->Entries)return;
    if(vector->CapacityFlags&0x80000000u)HeapFree(GetProcessHeap(),0,vector->Entries);
    else Delete_Name_Reference_Array(vector->Entries,3);
    vector->CapacityFlags&=0x80000000u;vector->Entries=nullptr;vector->Count=0;
}
REIMPL_REPLACE(0x1404c4da0,foundation::Clear_Name_Reference_Vector);
void Destroy_Name_Reference_Vector(void* vector){static_cast<Name_Reference_Vector*>(vector)->Table=Vector_Table;Clear_Name_Reference_Vector(vector);}
REIMPL_REPLACE(0x1404c45d0,foundation::Destroy_Name_Reference_Vector);
REIMPL_REPLACE(0x1404c4b70,Delete_Vector);
void Unregister_Name_Reference_Vector(void* vector){ReferenceBatch<void>::Remove(State().Vectors.Storage(),vector);Destroy_Name_Reference_Vector(vector);}
void* Construct_Name_Reference_Vector(void* object,const void* source,bool copy){
    auto* vector=static_cast<Name_Reference_Vector*>(object);vector->Table=Vector_Table;vector->Entries=nullptr;vector->Count=0;vector->CapacityFlags=0;
    // Until Append succeeds this vector is unpublished. Its entries can already
    // own registered strings even when Count has not yet been committed.
    try{if(copy)Assign_Name_Reference_Vector(vector,source);State().Vectors.Append(vector);}
    catch(...){Destroy_Name_Reference_Vector(vector);throw;}
    if(!copy)vector->PendingClear=0;return object;
}
void Resize_Name_Reference_Vector(void* object,std::uint32_t requested,std::uint8_t activate,std::uint8_t preserve){
    auto* vector=static_cast<Name_Reference_Vector*>(object);
    if(!requested)Clear_Name_Reference_Vector(vector);
    else{
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(requested)));const bool had=vector->Entries!=nullptr;Name_Reference* data;
        if(vector->CapacityFlags&0x80000000u)data=static_cast<Name_Reference*>(had?HeapReAlloc(GetProcessHeap(),0,vector->Entries,count*16):HeapAlloc(GetProcessHeap(),0,count*16));
        else{
            constexpr auto maximum=(std::numeric_limits<std::uint64_t>::max)();auto bytes=count>maximum/16?maximum:count*16;bytes=bytes>maximum-8?maximum:bytes+8;
            auto* cookie=static_cast<std::uint64_t*>(Allocate(static_cast<std::size_t>(bytes)));*cookie=count;data=reinterpret_cast<Name_Reference*>(cookie+1);for(std::uint64_t i=0;i<count;++i)data[i]={};
            try{if(had&&preserve){auto limit=Capacity(vector->CapacityFlags);if(static_cast<std::int32_t>(requested)<limit)limit=static_cast<std::int32_t>(requested);for(int i=0;i<limit;++i)Assign_Name_Reference(data+i,vector->Entries+i);}}catch(...){Delete_Name_Reference_Array(data,3);throw;}if(had)Delete_Name_Reference_Array(vector->Entries,3);
        }
        vector->Entries=data;vector->CapacityFlags=(vector->CapacityFlags&0x80000000u)|(requested&0x7fffffffu);
        if(!had)vector->Count=0;else if(vector->Count>=static_cast<std::int32_t>(requested))vector->Count=static_cast<std::int32_t>(requested);
    }
    if(activate)vector->Count=Capacity(vector->CapacityFlags);
}
void* Assign_Name_Reference_Vector(void* object,const void* source){
    if(object==source)return object;auto* vector=static_cast<Name_Reference_Vector*>(object);const auto* from=static_cast<const Name_Reference_Vector*>(source);
    Clear_Name_Reference_Vector(vector);vector->CapacityFlags=from->CapacityFlags;
    const auto capacity=Capacity(vector->CapacityFlags);if(capacity){Resize_Name_Reference_Vector(vector,static_cast<std::uint32_t>(capacity),0,1);int count=from->Count;for(int i=0;i<count;++i){Assign_Name_Reference(vector->Entries+i,from->Entries+i);count=from->Count;}vector->Count=count;}return object;
}
void Append_Name_Reference_Text(void* object,const char* text){
    auto* vector=static_cast<Name_Reference_Vector*>(object);Name_Reference temporary{};
    struct Cleanup{ Name_Reference* Entry;~Cleanup(){Destroy_Name_Reference(Entry);} } cleanup{&temporary};
    Assign_Name_Reference_Text(&temporary,text);
    if(vector->PendingClear)Clear_Name_Reference_Vector(vector);
    const auto capacity=Capacity(vector->CapacityFlags);if(vector->Count>=capacity)Resize_Name_Reference_Vector(vector,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>((capacity/10<10)?10:capacity/10),0,1);
    auto* destination=vector->Entries+vector->Count;
    Assign_Name_Reference(destination,&temporary);
    ++vector->Count;vector->PendingClear=0;Remove(destination);
}

namespace {
struct Name_Record {std::uint8_t Key[8];Name_Reference_Vector References;};
static_assert(sizeof(Name_Record)==0x28&&offsetof(Name_Record,References)==8);
using Records=game_stl::Vector<Name_Record>;
void Destroy_Records(Name_Record* first,Name_Record* last){for(;first!=last;++first)Unregister_Name_Reference_Vector(&first->References);}
std::uint64_t Record_Capacity(std::uint64_t old,std::uint64_t count){
    constexpr std::uint64_t maximum=0x666666666666666;
    if(count>maximum)throw std::length_error("vector too long");
    return (std::max)(count,old>maximum-(old>>1)?maximum:old+(old>>1));
}
}
void* Construct_Name_Reference_Record(void* record,const void* key,const void* names,bool wide){
    auto* out=static_cast<Name_Record*>(record);std::memcpy(out->Key,key,wide?8:4);
    // Native copy construction leaves PendingClear and padding untouched.
    Construct_Name_Reference_Vector(&out->References,names,true);return record;
}
void* Copy_Name_Reference_Record_Range(void* first,void* last,void* output,bool wide){
    auto* out=static_cast<Name_Record*>(output);auto* begin=out;
    try{for(auto* in=static_cast<Name_Record*>(first);in!=last;++in,++out)Construct_Name_Reference_Record(out,in->Key,&in->References,wide);}
    catch(...){Destroy_Records(begin,out);throw;}return out;
}
void* Initialize_Name_Reference_Record_Range(void* output,std::uint64_t count,bool wide){
    auto* begin=static_cast<Name_Record*>(output);auto* out=begin;const std::uint64_t zero=0;
    try{for(std::uint64_t i=0;i<count;++i,++out){std::memcpy(out->Key,&zero,wide?8:4);Construct_Name_Reference_Vector(&out->References,nullptr,false);}}
    catch(...){Destroy_Records(begin,out);throw;}return out;
}
void Adopt_Name_Reference_Record_Storage(void* vector,void* data,std::uint64_t count,std::uint64_t capacity){
    auto* v=static_cast<Records*>(vector);Destroy_Name_Reference_Record_Vector(v);
    v->First=static_cast<Name_Record*>(data);v->Last=v->First? v->First+count:nullptr;v->End=v->First? v->First+capacity:nullptr;
}
void* Insert_Name_Reference_Record(void* vector,void* position,const void* value,bool wide){
    auto* v=static_cast<Records*>(vector);auto* pos=static_cast<Name_Record*>(position);
    const auto size=v->First?v->size():0,index=v->First?static_cast<std::uint64_t>(pos-v->First):0;
    const auto capacity=Record_Capacity(v->First?v->capacity():0,size+1);
    auto* data=static_cast<Name_Record*>(game_stl::Allocate_Bytes(capacity*sizeof(Name_Record)));auto* inserted=data+index;
    bool live=false,prefix=false;
    try{
        const auto* source=static_cast<const Name_Record*>(value);
        Construct_Name_Reference_Record(inserted,source->Key,&source->References,wide);live=true;
        Copy_Name_Reference_Record_Range(v->First,pos,data,wide);prefix=true;
        Copy_Name_Reference_Record_Range(pos,v->Last,inserted+1,wide);
    }catch(...){if(prefix)Destroy_Records(data,inserted);if(live)Destroy_Records(inserted,inserted+1);game_stl::Deallocate_Bytes(data,capacity*sizeof(Name_Record));throw;}
    Adopt_Name_Reference_Record_Storage(v,data,size+1,capacity);return inserted;
}
void Resize_Name_Reference_Records(void* vector,std::uint64_t count,bool wide){
    auto* v=static_cast<Records*>(vector);const auto size=v->First?v->size():0,capacity=v->First?v->capacity():0;
    if(count<size){auto* end=v->First+count;Destroy_Records(end,v->Last);v->Last=end;}
    else if(count>size){
        if(count<=capacity){v->Last=static_cast<Name_Record*>(Initialize_Name_Reference_Record_Range(v->Last,count-size,wide));return;}
        const auto grown=Record_Capacity(capacity,count);auto* data=static_cast<Name_Record*>(game_stl::Allocate_Bytes(grown*sizeof(Name_Record)));bool tail=false;
        try{Initialize_Name_Reference_Record_Range(data+size,count-size,wide);tail=true;Copy_Name_Reference_Record_Range(v->First,v->Last,data,wide);}
        catch(...){if(tail)Destroy_Records(data+size,data+count);game_stl::Deallocate_Bytes(data,grown*sizeof(Name_Record));throw;}
        Adopt_Name_Reference_Record_Storage(v,data,count,grown);
    }
}

void Destroy_Name_Reference_Record_Map(void* map){if(*reinterpret_cast<void**>(static_cast<std::uint8_t*>(map)+8))statics::Tidy_Hash_Map<0x140369c40>(static_cast<std::uint8_t*>(map));}
void Destroy_Name_Reference_Record_Vector(void* vector){statics::Tidy_Vector_Member_Destroying<8,0x1404c46c0,0x28>(static_cast<std::uint8_t**>(vector));}
void Destroy_Name_Entry_Record_Vector(void* vector){statics::Tidy_Vector_Member_Destroying<0x10,0x1404c4770,0x28>(static_cast<std::uint8_t**>(vector));}
void Resolve_Name_Reference(void* object,void* context,Name_Lookup lookup){
    auto* entry=static_cast<Name_Reference*>(object);if(!entry->Name)return;
    if(Compare_Case_Insensitive(entry->Name,"None")==0)entry->Value=nullptr;else entry->Value=lookup(context,entry->Name);
}
void Resolve_Name_Reference_Vector(void* object,void* context,Name_Lookup lookup){
    auto* vector=static_cast<Name_Reference_Vector*>(object);for(int i=0;i<vector->Count;++i)Resolve_Name_Reference(vector->Entries+i,context,lookup);
}
void Resolve_Name_Reference_Registries(void* context,Name_Lookup lookup){
    auto* singles=Name_Entry_Registry();const auto count=singles->ActiveCount;for(int i=0;i<count;++i)Resolve_Name_Reference(singles->Vector[i],context,lookup);
    auto* vectors=Name_Vector_Registry();const auto vectorCount=vectors->ActiveCount;for(int i=0;i<vectorCount;++i)Resolve_Name_Reference_Vector(vectors->Vector[i],context,lookup);
}
}
