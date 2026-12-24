#pragma once
#include <cstdint>
namespace engine::lua {
struct Result_Pool_Node {Result_Pool_Node* Next;Result_Pool_Node* Previous;void* Table;};
struct Result_Pool {Result_Pool_Node* Head;std::uint64_t Size;};
static_assert(sizeof(Result_Pool_Node)==0x18 && sizeof(Result_Pool)==0x10);
Result_Pool* Result_Table_Pool();
const Result_Pool* Peek_Result_Table_Pool() noexcept;
void Initialize_Result_Table_Pool();
void Destroy_Result_Table_Pool() noexcept;
// Queue only a sole referenced table, preserving capacity while releasing values.
void Queue_Result_Table(void*,std::uintptr_t pass_r8=0,std::uintptr_t pass_r9=0);
// UQ reloads the caller slot after child releases and node allocation.
void Queue_Result_Table_Slot(void** slot,std::uintptr_t pass_r8=0,std::uintptr_t pass_r9=0);
void Refill_Result_Table_Pool();
}
