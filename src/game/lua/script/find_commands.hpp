#pragma once
namespace engine::lua {
enum class Find_Command {Planet,Target,StageArea};
const void* Find_Command_Type(Find_Command) noexcept;
void* Construct_Find_Command(void*,Find_Command);
void* New_Find_Command(Find_Command);
void Publish_Find_Command(void* script,Find_Command,const char* name);
}
