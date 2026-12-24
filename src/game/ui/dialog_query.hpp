#pragma once
namespace engine::ui {
// Queries the existing manager ABI's dialog-list count, including closed entries
// still owned by the list. Manager lifetime/relocation is a separate operation.
bool Has_Dialogs(const void* manager) noexcept;
}
