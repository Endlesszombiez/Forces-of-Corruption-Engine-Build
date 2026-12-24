#pragma once
#include <cstdint>
namespace leaf {
// 0x1401a5890: sample the existing shared free stream, or return the fixed value.
float Random_Between_Or_Fixed_FK(void* self);
void Forward_Scene_Cell_Size_FK(void* self,std::uintptr_t rdx,std::uintptr_t r8,std::uintptr_t r9,float value); // 0x1401b3be0
}
