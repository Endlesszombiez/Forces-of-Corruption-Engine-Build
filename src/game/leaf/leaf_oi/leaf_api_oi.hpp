#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Clear_Selection_Drag_OI(void* object); // 0x140039330
void* Destroy_Selection_Overlay_OI(void* object); // 0x140039930
std::uintptr_t Steam_Activate_Overlay_OI(void*, const void* value); // 0x140071f40
std::uint32_t alD3dTexture2D_Set_Texture_OI(void* self, void* texture); // 0x14018df20
std::uint32_t alD3dTextureCube_Set_Texture_OI(void* self, void* texture); // 0x1401993b0
std::uintptr_t alSimpleSceneIterator_Remove_Current_OI(void* object); // 0x1401b4960
std::uintptr_t Send_Key_Press_OI(std::uint8_t key); // 0x1401d4130
std::uintptr_t GUIGadgetCustomImageClass_Reset_Colors_OI(void* object); // 0x1401ea940
std::uintptr_t GUIGadgetCheckboxClass_Reset_Colors_OI(void* object); // 0x1401f0b40
std::uintptr_t GUIGadgetCheckboxClass_Set_Depth_OI(void* object, float value); // 0x1401f1040
std::uintptr_t GUIGadgetRadiobuttonClass_Set_Depth_OI(void* object, float value); // 0x1401f1f70
void Miles_Close_File_OI(void* object); // 0x14021d6b0
void* WinsockAsyncSocketImpl_Destroy_OI(void* object); // 0x140227160
std::int32_t Lua_Close_File_OI(void*, void* object); // 0x140245a10
std::uint32_t Lua_Peek_File_Byte_OI(void*, void* object); // 0x140245ae0
std::uintptr_t SceneClass_Advance_OI(void* object, float elapsed); // 0x140267d80
bool GameObjectClass_Is_Locomotor_State24_OI(void* object); // 0x14039a400
bool GameObjectClass_Has_Active_Orders_OI(void* object); // 0x14039ade0
bool GameObjectClass_Is_Locomotor_State26_OI(void* object); // 0x14039b2a0
std::uintptr_t Disable_Menu_Components_OI(); // 0x1403d26e0
std::uintptr_t Clear_Targeting_OI(void*, void* object); // 0x14048cee0
std::uintptr_t AIDiagnosticsClass_Refresh_Children_OI(void* self); // 0x1405f6620
std::uintptr_t AIDiagnosticsClass_Refresh_Text_OI(void* self); // 0x1405f67c0
std::uintptr_t BasePowerAbilityClass_Reset_OI(void* self, void* object); // 0x1406eff30
std::uintptr_t TextButtonComponentClass_Notify_Text_Changed_OI(void* object); // 0x14034da30
} // namespace leaf
