#pragma once
#include "modifier_reduction.hpp"
namespace engine::modifiers {
struct ObjectKeyRecord {std::int32_t ObjectId;std::uint32_t Pad04;void* Type;std::uint64_t Key;std::int32_t Extra;};
struct KeyedIntTriple {std::int32_t A,B,C;std::uint32_t Pad0C;ObjectKeyRecord Record;};
static_assert(sizeof(ObjectKeyRecord)==0x20 && offsetof(ObjectKeyRecord,Type)==8 && offsetof(ObjectKeyRecord,Key)==0x10 && offsetof(ObjectKeyRecord,Extra)==0x18);
static_assert(sizeof(KeyedIntTriple)==0x30 && offsetof(KeyedIntTriple,Record)==0x10);
void* Copy_Records(void* allocator,const void* first,const void* last,void* destination);
}
