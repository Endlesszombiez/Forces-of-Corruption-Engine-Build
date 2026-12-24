#pragma once
namespace engine::abilities {
void Install_Reduce_Price_Table(void*) noexcept;
void* New_Reduce_Price();
void* Delete_Reduce_Price(void*,unsigned flags);
void* Delete_Reduce_Price_Adjusted(void*,unsigned flags);
}
