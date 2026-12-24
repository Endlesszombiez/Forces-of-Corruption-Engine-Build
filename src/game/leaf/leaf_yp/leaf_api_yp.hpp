#pragma once
#include <cstdint>
namespace leaf {
void* Load_Model_Animations_YP(const char* filename, const char* animation_name); // 0x14025ec10
void* Construct_Shell_Component_YP(void* self, void* owner); // 0x140349570
void* Create_Component_YP(void* owner); // 0x14034b3e0
void* Clone_Component_YP(void* self, std::uint8_t enabled, void* first, void* second); // 0x14034b350
void Load_Type_Assets_YP(void* self, std::int32_t mode); // 0x140375380
void* Get_Type_Model_YP(void* self, std::int32_t mode, void* object); // 0x1403729f0
}
