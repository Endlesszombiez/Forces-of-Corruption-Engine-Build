#pragma once
#include <cstdint>

namespace leaf {
void BarComponentClass_Set_Color(void* self, const float* color); // 0x140351600
void BarComponentClass_Set_Depth(void* self, float depth); // 0x140354570
void BarComponentClass_Set_Layer(void* self, std::uint32_t layer); // 0x140354880
void BarComponentClass_Update_Fades(void* self, float elapsed); // 0x14034fd80
std::uint8_t AITemplateSystemClass_Save(void* self, void* output); // 0x1406bc490
std::uint8_t AbilityBlockStatus_Save(void* self, void* context, void* output); // 0x1406ae2d0
std::uint8_t BombingBlockStatus_Save(void* self, void* context, void* output); // 0x14073d820
std::uint8_t BaseBlockStatus_Save(void* self, void* context, void* output); // 0x14069acd0
std::uint8_t BudgetBlockStatus_Save(void* self, void* context, void* output); // 0x1406bd610
std::uint32_t AbilityBlockStatus_Load(void* self, void* context, void* input); // 0x1406ae3d0
std::uint32_t BombingBlockStatus_Load(void* self, void* context, void* input); // 0x14073d980
std::uint32_t BaseBlockStatus_Load(void* self, void* context, void* input); // 0x14069aba0
std::uint32_t BudgetBlockStatus_Load(void* self, void* context, void* input); // 0x1406bd410
void* AIExecutionPathFinderClass_Delete(void* self, std::uint32_t flags); // 0x140690e40
void* AIHintZoneClass_Delete(void* self, std::uint32_t flags); // 0x1405a8e20
void* ActionClass_Delete(void* self, std::uint32_t flags); // 0x1405e9080
void* AttackActionClass_Delete(void* self, std::uint32_t flags); // 0x14071e900
std::uint32_t AutoResolveClass_Begin(void* self); // 0x14060d040
std::uint8_t BountyOnFactionAbilityClass_Remove(void* self, void* target, void* other); // 0x1406f1fb0
} // namespace leaf
