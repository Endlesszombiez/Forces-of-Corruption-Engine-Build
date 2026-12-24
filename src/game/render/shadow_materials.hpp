#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Shadow_Material {
 game_stl::String Name;
 std::uint32_t Kind=0,Padding=0;
 game_stl::String Shader,Texture,Secondary;
 std::int32_t Index=0;
};
struct Shadow_Material_Node {
 Shadow_Material_Node *Left,*Parent,*Right;
 std::uint8_t Color,Nil,Padding[6];
 std::uint32_t Key,Padding24;
 Shadow_Material* Value;
};
struct Shadow_Material_Registry {
 Shadow_Material_Node* Head=nullptr;
 std::uint64_t Count=0;
 game_stl::Vector<Shadow_Material*> Records{};
 std::uint16_t Flags=0;
 std::uint8_t Padding[6]{};
 game_stl::String Name;
};
static_assert(sizeof(Shadow_Material)==0x90&&offsetof(Shadow_Material,Index)==0x88);
static_assert(offsetof(Shadow_Material,Kind)==0x20&&offsetof(Shadow_Material,Shader)==0x28&&offsetof(Shadow_Material,Texture)==0x48&&offsetof(Shadow_Material,Secondary)==0x68);
static_assert(sizeof(Shadow_Material_Node)==0x30&&offsetof(Shadow_Material_Node,Key)==0x20&&offsetof(Shadow_Material_Node,Value)==0x28);
static_assert(sizeof(Shadow_Material_Registry)==0x50&&offsetof(Shadow_Material_Registry,Records)==0x10&&offsetof(Shadow_Material_Registry,Flags)==0x28&&offsetof(Shadow_Material_Registry,Name)==0x30);
// Vector owns all records, including duplicate hashes. Tree borrows first match.
Shadow_Material_Registry* Shadow_Materials();
void Construct_Shadow_Materials(Shadow_Material_Registry&);
void Clear_Shadow_Materials(Shadow_Material_Registry&);
void Destroy_Shadow_Materials(Shadow_Material_Registry&);
void Destroy_Shadow_Material(void*) noexcept;
// Transfer ownership only on success; no partially published record on failure.
void Insert_Shadow_Material(Shadow_Material_Registry&,Shadow_Material*,std::uint32_t);
std::int32_t& Shadow_Material_Parse_Depth() noexcept;
}
