#pragma once
#include "dialog_storage.hpp"
#include "pushbutton.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cstring>
#include <stdexcept>
namespace engine::ui {
// Use before assigning a recovered message's strings, including on allocation failure.
class Control_Message_Guard {
    game_stl::String& Name;game_stl::WString& Text;
public:
    Control_Message_Guard(game_stl::String& name,game_stl::WString& text):Name(name),Text(text){game_stl::Construct_Empty(&Name);Text={};Text.Capacity=7;}
    ~Control_Message_Guard(){game_stl::Tidy(&Text);game_stl::Tidy(&Name);}
    Control_Message_Guard(const Control_Message_Guard&)=delete;
};
class Control_Wide_Guard {game_stl::WString& Text;public:explicit Control_Wide_Guard(game_stl::WString& text):Text(text){}~Control_Wide_Guard(){game_stl::Tidy(&Text);}Control_Wide_Guard(const Control_Wide_Guard&)=delete;};
inline void Notify_Control(void* dialog,void* message){reinterpret_cast<void(*)(void*)>(static_cast<Dialog*>(dialog)->Callback)(message);}
inline void Play_Control_Sound(const char* name){
    const auto service=Pushbutton_Sound_Service();if(!service)throw std::logic_error("Control sound service is not bound");
    game_stl::String text;game_stl::WString unused;Control_Message_Guard owned(text,unused);
    leaf::Assign_String_TA(&text,name,std::strlen(name));service(text,0);
}
}
