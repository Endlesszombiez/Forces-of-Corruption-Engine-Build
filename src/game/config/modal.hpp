#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::config {
struct Modal_Configuration {float Letterbox_Height=0.0500000007f;};
enum class Modal_Setting {Letterbox_Height};
void Construct_Modal_Configuration(void*);
void Destroy_Modal_Configuration(void*) noexcept;
void Reset_Modal_Setting(void*,Modal_Setting);
void Bind_Modal_Configuration(void*);
void* Modal_Configuration_Owner() noexcept;
const Modal_Configuration& Modal_Configuration_For(void*);
const Modal_Configuration& Current_Modal_Configuration();
bool Apply_Modal_Property(void*,const game_stl::String&,const game_stl::String&);
}
