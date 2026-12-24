#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
inline constexpr char Weather_Modifier_Filename[]="./Data/XML/WeatherModifiers.xml";
struct Weather_Modifier_Node {Weather_Modifier_Node* Left;Weather_Modifier_Node* Parent;Weather_Modifier_Node* Right;std::uint8_t Color,Nil;std::uint8_t Padding[2];std::int32_t Key;float Value;std::uint32_t Tail;};
struct Weather_Modifier_Tree {Weather_Modifier_Node* Head;std::uint64_t Size;};
struct Weather_Modifier_Entry {Weather_Modifier_Tree Accuracy,Speed,Sight;game_stl::String Icon,Display,Class,Description,Objective;};
struct Weather_Modifier_System {
 std::int32_t Selected_Index;std::uint32_t Padding4;Weather_Modifier_Entry* Current;
 Weather_Modifier_Entry Entries[5];void* Pointer420;std::uint64_t Unknown428;void* Pointer430;
 std::int32_t Invalid_Index,Current_Index;void* Renderable;float Enabled;
 std::uint8_t Timer[8];std::uint8_t Flag;std::uint8_t Padding455[3];std::int32_t Timer_Value;std::uint32_t Padding45c;
 game_stl::String Filename;void* Source;
};
static_assert(sizeof(Weather_Modifier_Node)==0x28 && offsetof(Weather_Modifier_Node,Key)==0x1c && offsetof(Weather_Modifier_Node,Value)==0x20);
static_assert(sizeof(Weather_Modifier_Entry)==0xd0 && offsetof(Weather_Modifier_Entry,Icon)==0x30);
static_assert(sizeof(Weather_Modifier_System)==0x488 && offsetof(Weather_Modifier_System,Entries)==0x10 && offsetof(Weather_Modifier_System,Current_Index)==0x43c);
static_assert(offsetof(Weather_Modifier_System,Renderable)==0x440 && offsetof(Weather_Modifier_System,Timer)==0x44c && offsetof(Weather_Modifier_System,Filename)==0x460 && offsetof(Weather_Modifier_System,Source)==0x480);
void Construct_Weather_System(Weather_Modifier_System&);
void Destroy_Weather_System(Weather_Modifier_System&);
Weather_Modifier_System& Weather_System();
const Weather_Modifier_System* Peek_Weather_System() noexcept;
std::int32_t Initialize_Weather_System();
void Shutdown_Weather_System();
int Weather_System_Parse_Depth() noexcept;
void Parse_Weather_Modifier(Weather_Modifier_System&,void* cursor);
bool Load_Weather_Modifiers(Weather_Modifier_System&,const game_stl::String&);
template<class T,std::size_t Offset> T* Weather_System_Field(){static_assert(Offset+sizeof(T)<=sizeof(Weather_Modifier_System));return reinterpret_cast<T*>(reinterpret_cast<char*>(&Weather_System())+Offset);}
}
