#pragma once
#include <cstdint>

namespace leaf {
std::uint32_t InvasionBlockStatus_Load(void* self, void* context, void* reader); // 0x140511ad0
std::uint8_t InvasionBlockStatus_Save(void* self, void* context, void* writer); // 0x140511d90
std::uint32_t LandExecutionPathFinderClass_Edge_Cost(void* self, std::int32_t from, std::int32_t to); // 0x140694010
void* LandModeClass_Find_Path_Node(void* self, std::uint32_t low, std::uint32_t high); // 0x1403b7c10
std::uint8_t LandMovementBlockStatus_Save(void* self, void* context, void* writer); // 0x14073d340
bool LaserDefenseAbilityClass_Activate(void* self, void* object); // 0x1407161b0
void* LeechShieldsAbilityClass_Delete(void* self, std::uint32_t flags); // 0x140717610
float LineSubClass_Get_Bounds(void* self, float* bounds); // 0x14037f5d0
std::uint8_t LuaExternalFunction_Save(void* self, void* context, void* writer); // 0x140259b00
std::uint8_t LuaFOWCellsClass_Save(void* self, void* context, void* writer); // 0x1406a5bf0
void* LuaMemberFunctionWrapper_LuaUserVar_Delete(void* self, std::uint32_t flags); // 0x14024a120
std::uint8_t LuaScriptWrapper_Save(void* self, void* context, void* writer); // 0x140258b00
void* LuaUserVar_Delete(void* self, std::uint32_t flags); // 0x14024a1e0
void* LuaValue_String_Delete(void* self, std::uint32_t flags); // 0x140242b90
std::uint8_t MarkupBlockStatus_Save(void* self, void* context, void* writer); // 0x14069d8d0
bool MostExtreme_Float_Compare(void* self, const float* first, const float* second); // 0x14035b0c0
void* MoveActionClass_Delete(void* self, std::uint32_t flags); // 0x1405e9bb0
std::uint8_t MoveToPositionFacingEventClass_Unpack(void* self, void* stream); // 0x1403ade20
std::uint8_t MoveToPositionFacingEventClass_Pack(void* self, void* stream); // 0x1403adf70
std::uint32_t Walk_Chunks_With_Callback_LG_Entry(void* self, void* context, void* reader); // 0x1407d8fa0
bool Map_Contains_Composed_U32_Key_Entry(void* self, std::uint32_t low, std::uint32_t high); // 0x1405a9a30
}
