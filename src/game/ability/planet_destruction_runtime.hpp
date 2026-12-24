#pragma once
namespace engine::abilities {
void Install_Planet_Destruction_Table(void*) noexcept;
void* Construct_Planet_Destruction(void*);
void* New_Planet_Destruction();
void* Delete_Planet_Destruction(void*,unsigned flags);
void* Delete_Planet_Destruction_Adjusted(void*,unsigned flags);
}
