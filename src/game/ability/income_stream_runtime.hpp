#pragma once
namespace engine::abilities {
void Install_Income_Stream_Table(void*) noexcept;
void* New_Income_Stream();
void* Delete_Income_Stream_Adjusted(void*,unsigned flags);
}
