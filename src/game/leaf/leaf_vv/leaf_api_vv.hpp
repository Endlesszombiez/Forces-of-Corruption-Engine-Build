#pragma once
#include <cstdint>
namespace leaf {
void Copy_Render_Settings_VV(void* destination,const void* source); // 0x14014a930
void Clear_Listbox_Control_VV(void* unused,void* control,std::uint8_t refresh); // 0x1401c4120
void* Copy_Record_Tree_VV(void* tree,void* source,void* parent,std::uint8_t flag); // 0x14017aca0
void* Get_Localized_Name_VV(void* object,void* output); // 0x1404af080
void Close_Corruption_Dialog_VV(void* object); // 0x1403ceab0
bool Is_Action_Target_Eligible_VV(void* self,void* source,void* target); // 0x1406f9ca0
void Sort_Objects_By_Distance_VV(void** first,void** last,std::int64_t ideal,const float* origin); // 0x140299c00
void* Find_Shader_By_Name_VV(const char* name); // 0x14018a220
}

namespace leaf {
bool Tree_Values_Less_VV(void* begin,void* end,void* other_begin,void* other_end); // 0x140249550
bool Value_Less_VV(void* first,void* second); // 0x140249f10
void Set_Models_Disabled_VV(void* object,void* target,std::uint8_t disabled); // 0x1403c0020
void Clear_Text_Button_Entries_VV(void* object,std::uint8_t full); // 0x1402f4970
void Clear_Waypoint_Collections_VV(void* object); // 0x140537f00
void Build_Path_Records_VV(void* object,void* input,void* output); // 0x1405a4560
std::uint32_t Load_Node_Collections_VV(void* object,void* input); // 0x1406b4150
void Arm_Modified_Recharge_VV(void* object,std::int32_t ability); // 0x14042fb70
}

namespace leaf {
std::uint32_t Load_Lua_Tuple_State_VV(void* object,void* script,void* input); // 0x14057c8d0
bool Dispatch_Contained_Named_Event_VV(void* owner,void* object,void* argument); // 0x1402e6500
void Collect_GUI_Families_VV(void* owner,void* parent,void* input,std::int32_t start,std::int32_t limit,void* tree,std::int32_t origin,void** special); // 0x1403cac60
void Print_Collision_Diagnostics_VV(void* object); // 0x1405c6300
void Print_Value_Bindings_A_VV(void* owner,void* value); // 0x14064f560
void Print_Value_Bindings_B_VV(void* owner,void* value); // 0x1406d2040
void Print_Value_Bindings_C_VV(void* owner,void* value); // 0x1407321b0
}

namespace leaf {
void Place_Formation_VV(void* unused,void* input,const float* destination,std::uint8_t stop,std::uint8_t skipState); // 0x1402adff0
}

namespace leaf {
void Update_Render_Color_VV(void* viewOwner,void* renderObject); // 0x1403a0c20
// Hierarchy dispatch preserves incoming R8/R9; the color updater consumes RCX/RDX.
void Update_Render_Color_Callback_VV(void*,void*,std::uintptr_t,std::uintptr_t);
}
