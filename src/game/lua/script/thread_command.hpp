#pragma once
namespace lua50 {struct lua_State;}
namespace engine::lua {
void Initialize_Thread_Handler(lua50::lua_State* main,lua50::lua_State* thread);
const void* Thread_Command_Type() noexcept;
void* Construct_Thread_Command(void*);
void* New_Thread_Command();
}
