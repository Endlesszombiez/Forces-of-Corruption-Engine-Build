#pragma once
#include "game/statics/msvc_stl.hpp"
#include <string>
namespace engine::ui {
// Constructors stage the shared indexed-name mutation until all allocations succeed.
class Component_Font_Selection {
 game_stl::String* Shared=nullptr;
 game_stl::String Pending{};
 bool Changed=false;
public:
 explicit Component_Font_Selection(void*);
 ~Component_Font_Selection();
 Component_Font_Selection(const Component_Font_Selection&)=delete;
 const game_stl::String* Name() const noexcept;
 const char* CStr() const noexcept;
 void Commit() noexcept;
};
class Component_Fallback_Lease {
 void* Pending=nullptr;
 void* Font=nullptr;
public:
 Component_Fallback_Lease(const void* name,int height);
 ~Component_Fallback_Lease();
 Component_Fallback_Lease(const Component_Fallback_Lease&)=delete;
 void* Get() const noexcept{return Font;}
 void Commit() noexcept;
};
const char* Indexed_Component_Font_Name(void*);
float Scaled_Component_Text_Width(const std::wstring*,void*,float);
}
