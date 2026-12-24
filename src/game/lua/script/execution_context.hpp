#pragma once
namespace engine::lua {
// The context published in the shared Lua file-hook record.
void* Execution_Context(void* state);
void Remove_Thread_Root(void* script,void* thread);
}
