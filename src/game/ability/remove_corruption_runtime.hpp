#pragma once
namespace leaf_dj {void* Construct_Remove_Corruption(void*);}
namespace engine::abilities {
void Install_Remove_Corruption_Table(void*) noexcept;
void* New_Remove_Corruption();
void* Delete_Remove_Corruption(void*,unsigned flags);
void* Delete_Remove_Corruption_Adjusted(void*,unsigned flags);
}
