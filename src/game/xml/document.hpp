#pragma once
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
#include <cstdint>
#include <string>

namespace engine_xml {
constexpr std::uint32_t NoDocument=0x80640001u, NoNode=0x80640002u,
    Invalid=0x80640003u, NoChildren=0x80640006u;
struct Attribute {const char* Key; const char* Value;};
struct Node {
    Node* Parent;
    std::int32_t SiblingIndex;
    std::uint32_t Padding;
    const char* Name;
    const char* Text;
    DynamicVectorClass<Attribute> Attributes;
    DynamicVectorClass<Node*> Children;
};
// Prefix-compatible with recovered stack/heap document initializers. Names,
// values and text borrow the one foundation-owned Buffer, never reader memory.
struct Document {
    Node* Selected=nullptr;
    Node* Root=nullptr;
    std::string Filename;
    char* Buffer=nullptr;
    char* Cursor=nullptr;
    char* End=nullptr;
    std::uint32_t Line=1,Column=0;
    std::uint8_t Trim=0;
};
static_assert(sizeof(Node)==0x50 && offsetof(Node,Children)==0x38);
static_assert(sizeof(Document)==0x58 && offsetof(Document,Buffer)==0x30);
static_assert(offsetof(Document,Trim)==0x50);
// Strong failure guarantee: an invalid input or allocation exception preserves
// the published document and cursor. The recovered loader requires a root child.
std::uint32_t Parse(Document&,const void* bytes,std::size_t size,bool trim);
std::uint32_t Load(Document&,const std::string& filename,bool trim);
void Delete_Node(Node*,bool free_storage=true) noexcept;
void Clear(Document&) noexcept;
std::uint32_t Name(void*,std::string*);
std::uint32_t Text(void*,std::string*);
std::uint32_t Enter(void*);
std::uint32_t Leave(void*);
std::uint32_t Next(void*);
bool Has_Children(void*);
bool Lookup(void*,const char*,void*);
}
