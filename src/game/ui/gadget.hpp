#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::ui {
// Shared GUIGadgetClass ABI. The base is abstract: clone/event table slots fail
// through the native CRT purecall path. Links are borrowed, never owned children.
struct Gadget {
 void** Vtable;std::int32_t Id;std::uint8_t Padding0c[4];game_stl::String Name;
 std::int32_t Style;std::int32_t Pixels[4];float Geometry[4];std::uint8_t Padding54[4];
 game_stl::WString Text;std::uint8_t Active,Enabled,Padding7a[6];void* Parent;
 std::uint64_t Link;std::uint16_t State;std::uint8_t Flag92,Padding93[5];
};
static_assert(sizeof(Gadget)==0x98 && offsetof(Gadget,Name)==0x10 && offsetof(Gadget,Pixels)==0x34);
static_assert(offsetof(Gadget,Geometry)==0x44 && offsetof(Gadget,Text)==0x58 && offsetof(Gadget,Active)==0x78);
static_assert(offsetof(Gadget,Parent)==0x80 && offsetof(Gadget,Link)==0x88 && offsetof(Gadget,State)==0x90);
void** Gadget_Base_Table() noexcept;
void Set_Gadget_Enabled(void*,std::uint8_t);
// Copies only persistent fields used by the actual derived clone paths. Runtime
// flags, links, destination table and holes are retained. Assignment may partially
// publish fields on allocation failure; the caller owns clone rollback.
void Copy_Gadget_Fields(void* destination,const void* source);
}
