#pragma once
#include "game/statics/msvc_stl.hpp"
namespace foundation {
// Borrowed ABI views for the recovered ordered-bucket string maps. Values start
// after this node prefix. This module does not construct, insert or own map nodes.
struct String_Hash_Node {String_Hash_Node* Next;String_Hash_Node* Previous;game_stl::String Key;};
struct String_Hash_Bucket {String_Hash_Node* First;String_Hash_Node* Last;};
struct String_Hash_View {
 std::uint32_t Policy;float MaximumLoad;String_Hash_Node* Head;std::uint64_t Count;
 String_Hash_Bucket* Buckets;String_Hash_Bucket* End;String_Hash_Bucket* Capacity;
 std::uint64_t Mask,BucketCount;
};
struct String_Hash_Position {String_Hash_Node* Next;String_Hash_Node* Found;};
static_assert(sizeof(String_Hash_Node)==0x30 && sizeof(String_Hash_View)==0x40);
static_assert(offsetof(String_Hash_View,Head)==8 && offsetof(String_Hash_View,Buckets)==0x18 && offsetof(String_Hash_View,Mask)==0x30);
static_assert(sizeof(String_Hash_Position)==0x10);
}
