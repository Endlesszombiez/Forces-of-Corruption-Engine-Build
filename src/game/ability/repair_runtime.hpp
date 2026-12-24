#pragma once
namespace engine::abilities {
void Install_Repair_Table(void*) noexcept;
void* New_Repair();
const char* Repair_Name(void*);
bool Repair_Property(void*,void*,void*,void*);
}
namespace leaf_gg {void* Construct_Repair_Zaps_CX(void*);}
