#pragma once
namespace engine::abilities {
void Install_Force_Whirlwind_Table(void*) noexcept;
void* New_Force_Whirlwind();
void* Delete_Force_Whirlwind(void*,unsigned flags);
void* Delete_Force_Whirlwind_Adjusted(void*,unsigned flags);
}
