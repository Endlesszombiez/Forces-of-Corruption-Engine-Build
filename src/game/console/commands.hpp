#pragma once
#include "storage.hpp"
namespace engine::console {
struct Command {void** Table;game_stl::String Name;};
struct Players_Command {Command Base;std::int32_t Mode;std::uint8_t Padding2c[4];game_stl::Vector<void*> Text;void* Extra;};
static_assert(sizeof(Command)==0x28 && offsetof(Command,Name)==8);
static_assert(sizeof(Players_Command)==0x50 && offsetof(Players_Command,Text)==0x30 && offsetof(Players_Command,Extra)==0x48);
// Actual game services are supplied by the startup adapter. Their implementations
// retain game-state dependencies; owning these tables does not retire that chain.
struct Game_Command_Actions {void (*Refresh_Players)(void*);void (*Switch_Sides)();};
void* Construct_Command(void*,const char*);
void Destroy_Command(void*);
void* Delete_Command(void*,std::uint32_t);
void* Delete_Players_Command(void*,std::uint32_t);
void* Empty_Description(void*,void*);
void* Players_Description(void*,void*);
void* Switch_Description(void*,void*);
void Set_Players_Mode(void*,const char*);
void Update_Players_Command(void*);
void Register_Command(void*,void*);
void Register_Startup_Commands(void*,Game_Command_Actions);
std::uint32_t Execute_Command(void*,const char*);
void List_Commands(void*);
}
