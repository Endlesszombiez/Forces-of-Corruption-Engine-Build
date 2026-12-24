#pragma once
namespace engine::ai {
// ReferenceListClass<AIBuildTaskClass>: identity/delete slots over the existing
// 0x48-byte intrusive list. Items retain their member+0x40/reference+0x30 ABI.
void Install_Build_Task_Reference_List_Table(void*) noexcept;
}
