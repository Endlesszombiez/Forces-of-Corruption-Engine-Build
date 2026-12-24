#include "modifier_records.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include <algorithm>
#include <stdexcept>
namespace {
using engine::modifiers::ObjectKeyRecord;
using engine::modifiers::KeyedIntTriple;
// 1404ad4a0. Copies an ObjectKeyRecord field by field; returns `destination`.
ObjectKeyRecord* Copy_Object_Key_Record(ObjectKeyRecord* destination, const ObjectKeyRecord* source) {
    destination->ObjectId = source->ObjectId;
    destination->Type = source->Type;
    destination->Key = source->Key;
    destination->Extra = source->Extra;
    return destination;
}

void* Reset_Key_Record_Vector(void* self, void* first, std::uint64_t count, std::uint64_t capacity_count) {
    auto* vector = static_cast<game_stl::Vector<KeyedIntTriple>*>(self);
    if (vector->First != nullptr) {
        KeyedIntTriple* const last = vector->Last;
        for (KeyedIntTriple* element = vector->First; element != last; ++element) {
            leaf::Clear_Object_Key_Record(&element->Record);
        }
        // The byte count is the capacity rounded down to whole elements.
        const std::uint64_t bytes = static_cast<std::uint64_t>(
            reinterpret_cast<std::uint8_t*>(vector->End) - reinterpret_cast<std::uint8_t*>(vector->First)) / 0x30 * 0x30;
        game_stl::Deallocate_Bytes(vector->First, bytes);
    }
    auto* storage = static_cast<KeyedIntTriple*>(first);
    vector->First = storage;
    vector->Last = storage + count;
    vector->End = storage + capacity_count;
    return vector->End;
}


struct KeyTriple48 {std::uint32_t Values[3];std::uint8_t Pad[4];std::uint8_t Key[0x20];};
static_assert(sizeof(KeyTriple48)==0x30 && offsetof(KeyTriple48,Key)==0x10);
void Copy_Record_TE(KeyTriple48* out,const KeyTriple48* in){for(unsigned i=0;i<3;++i)out->Values[i]=in->Values[i];leaf::Copy_Object_Key_Record_Entry(out->Key,in->Key);}
}
namespace engine::modifiers {
void* Copy_Records(void*,const void* first,const void* last,void* destination){
    auto* in=static_cast<const KeyedIntTriple*>(first);auto* end=static_cast<const KeyedIntTriple*>(last);auto* out=static_cast<KeyedIntTriple*>(destination);
    for(;in!=end;++in,++out){out->A=in->A;out->B=in->B;out->C=in->C;Copy_Object_Key_Record(&out->Record,&in->Record);}return out;
}
}
REIMPL_REPLACE(0x1402892a0,engine::modifiers::Copy_Records);
namespace leaf {
void* Copy_Object_Key_Record_Entry(void* destination,const void* source){return Copy_Object_Key_Record(static_cast<ObjectKeyRecord*>(destination),static_cast<const ObjectKeyRecord*>(source));}
void* Allocate_Record30_Storage_KQ_Entry(std::uintptr_t,std::uint64_t count){if(count>=0x555555555555556ULL)throw std::bad_array_new_length();return game_stl::Allocate_Bytes(count*0x30);}
void* Reset_Key_Record_Vector_KQ_Entry(void* self,void* storage,std::uint64_t count,std::uint64_t capacity){return Reset_Key_Record_Vector(self,storage,count,capacity);}
void* Insert_Key_Triple_TE(void* self,void* position,const void* value) {
    auto* vector=static_cast<game_stl::Vector<KeyTriple48>*>(self);
    auto* at=static_cast<KeyTriple48*>(position);
    const auto index=vector->First?at-vector->First:0;
    const auto size=vector->First?vector->size():0;
    if(size==0x555555555555555ULL) throw std::length_error("vector<T> too long");
    const auto oldcap=vector->First?vector->capacity():0;
    constexpr std::uint64_t maximum=0x555555555555555ULL;
    const auto capacity=oldcap>maximum-(oldcap>>1)?maximum:(std::max)(size+1,oldcap+(oldcap>>1));
    auto* storage=static_cast<KeyTriple48*>(Allocate_Record30_Storage_KQ_Entry(reinterpret_cast<std::uintptr_t>(self),capacity));
    auto* result=storage+index;
    auto* cleanup_first=result+1;
    auto* cleanup_last=result+1;
    // Handler 0x1407e39e0 destroys [cleanup_first, cleanup_last),
    // then deallocates the new capacity through 0x14009f290.
    try {
        Copy_Record_TE(result,static_cast<const KeyTriple48*>(value));
        cleanup_first=result;
        if(at==vector->Last) {
            auto* output=storage;
            try {
                for(auto* source=vector->First,*end=vector->Last;source!=end;++source,++output) Copy_Record_TE(output,source);
            } catch(...) {
                for(auto* p=storage;p!=output;++p) Clear_Object_Key_Record(p->Key);
                throw;
            }
        } else {
            engine::modifiers::Copy_Records(self,vector->First,at,storage);
            cleanup_first=storage;
            engine::modifiers::Copy_Records(self,at,vector->Last,result+1);
        }
    } catch(...) {
        for(auto* p=cleanup_first;p!=cleanup_last;++p) Clear_Object_Key_Record(p->Key);
        game_stl::Deallocate_Bytes(storage,capacity*0x30);
        throw;
    }
    Reset_Key_Record_Vector_KQ_Entry(self,storage,size+1,capacity);
    return result;
}
REIMPL_REPLACE(0x14027da40,leaf::Insert_Key_Triple_TE);
}
REIMPL_REPLACE(0x1404ad4a0,leaf::Copy_Object_Key_Record_Entry);
REIMPL_REPLACE(0x140148a80,leaf::Allocate_Record30_Storage_KQ_Entry);
REIMPL_REPLACE(0x140289070,leaf::Reset_Key_Record_Vector_KQ_Entry);
