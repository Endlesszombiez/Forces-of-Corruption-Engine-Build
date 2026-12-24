#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Tidy_Reference_Vector_MC(void* self); // 0x1400466c0
std::uintptr_t Tidy_Second_Reference_Vector_MC(void* self); // 0x14012ed60
void Update_Terrain_Decals_MC(void* self); // 0x1401371d0
void* Construct_Mesh_Render_Task_MC(void* self, void* context, void* renderable, std::uintptr_t mesh, void* pass, void* transform); // 0x14015e0d0
void* Clear_Engine_Parameters_MC(void* self); // 0x1401af060
void* Construct_GUI_Gadget_Text_MC(void* self); // 0x1401edda0
void Destroy_Reference_List_Range_MC(void* first, void* last); // 0x140259c50
float Get_Type_Scaled_Value_MC(void* self); // 0x140370e60
bool Any_Special_Ability_Accepts_MC(void* self); // 0x14037c520
std::uint32_t Merge_Object_Parameters_MC(void* self, void* destination); // 0x140395c70
bool Is_Type_Or_First_Team_Member_MC(void* self); // 0x140397160
float Get_Object_Pair_Modifier_MC(void* unused, void* options, void* object, void* target); // 0x140397470
float Set_Or_Query_Object_F8_MC(void* self, float value); // 0x1403a8630
float* Project_Component_Offset_MC(void* self, float* output, void* component, float* offset); // 0x1403d13d0
void Evaluate_Active_Story_Events_MC(void* self); // 0x14052e730
std::uint64_t Dispatch_Land_Entry_MC(void* self, std::uint64_t argument, std::uint32_t third, std::uint32_t fourth); // 0x140538200
std::uintptr_t Tidy_Weighted_Lua_References_MC(void* self); // 0x1406a37e0
void* Destroy_Lua_Record_Range_MC(void* first, void* last); // 0x1406bdbf0
void* Mark_Filtered_Objects_MC(void* unused, std::int32_t index); // 0x1406f12a0
bool Check_Ability_Target_MC(void* self, void* object, void* target); // 0x1406f8010
void* Find_Pair_Element_In_Tree_JL(void* self, void* first, void* second); // 0x140471470
}
