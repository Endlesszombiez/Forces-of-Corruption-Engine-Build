#pragma once
#include <cstdint>
namespace leaf {
void Erase_Name_Tree_VN(void* tree, void* allocator, void* node); // 0x1402608d0
void* Copy_Object_Key_Tree_VN(void* tree, void* source, void* parent, std::uint8_t mode); // 0x140084c10
std::uint32_t Sum_Object_Value_VN(void* object); // 0x1403972c0
void Set_Resource_Prefix_Visibility_VN(void* object, const char* prefix, std::uint8_t visible); // 0x140266790
void* Delete_XML_Node_VN(void* object, std::uint32_t flags); // 0x1401c0b50
std::uint32_t Load_Binary_Tree_VN(void* object, void* reader); // 0x1406b4590
void Print_Script_Value_A_VN(void* owner, std::uint32_t key, void* value); // 0x14072fbb0
void Print_Script_Value_B_VN(void* owner, std::uint32_t key, void* value); // 0x1406d2b30
void Print_Script_Value_C_VN(void* owner, std::uint32_t key, void* value); // 0x140650210
std::uint32_t Checksum_XML_Subtree_VN(void* owner, void* cursor, std::uint32_t sum); // 0x140370360
void Parse_Shadow_Blob_XML_VN(void* owner, void* cursor, void* record); // 0x1404279a0
void Parse_Speech_Event_XML_VN(void* object, void* cursor); // 0x14052cb50
void Parse_Weather_Pattern_XML_VN(void* object, void* cursor); // 0x1406b6e90
bool Object_Or_Children_In_Region_VN(void* object); // 0x14039a840
void Flatten_Bounds_Tree_VN(void* object); // 0x14020f600
void Delete_Texture_Files_Recursive_VN(const char* path); // 0x1401be6e0
void Copy_Newer_Files_Recursive_VN(const char* source, const char* destination, std::uint8_t recursive, std::uint8_t queue); // 0x1401be250
std::uint32_t Ensure_Runtime_Text_Data_VN(void* owner, const char* filename, const void* directory, std::uint8_t sort, std::uint8_t unused); // 0x1401f9c40
// Optional first veto for the scheduled ion refresh. Propagate the original
// rejecting member through aggregate checks without querying it again.
struct Action_Veto_VN { const void* Object=nullptr; const char* Reason=nullptr; };
bool Check_Object_Action_VN(void* object, std::int32_t action, std::uint8_t abilities, std::uint8_t state_check, Action_Veto_VN* veto);
bool Can_Perform_Object_Action_VN(void* object, std::int32_t action, std::uint8_t abilities, std::uint8_t state_check); // 0x14039b480
void* Create_Random_Story_Reward_VN(void* object, std::int32_t trigger, std::uint8_t exclude_unique); // 0x1404be420
void Assign_GUI_Grid_Recursive_VN(void* owner, void* tree, void* objects, std::int32_t count, std::int32_t origin, std::int32_t pass); // 0x1403cc040
}
