#pragma once
#include <cstddef>
namespace engine::ui {
enum class Component_Kind {Base,Shell,Icon,Button,Text,TextButton,Model,Bar,Select};
void** Component_Table(Component_Kind) noexcept;
void Install_Component_Table(void*,Component_Kind) noexcept;
Component_Kind Component_Table_Kind(const void*);
std::size_t Component_Allocation_Size(Component_Kind) noexcept;
}
