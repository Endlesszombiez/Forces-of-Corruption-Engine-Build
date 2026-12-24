#pragma once
#include <cstdint>
namespace leaf {
void Register_No_Units_Remaining_UI(); // 0x14001b1e0
void Register_Space_Conflict_End_UI(); // 0x14001c600
std::uint32_t Evaluate_Composite_Flag_UI(void* self,void* context,double* output); // 0x14065eb10
void Set_Attack_Target_UI(void* self,void* target,std::uintptr_t data,std::uint32_t first,std::uint32_t second); // 0x1405688f0
void Set_Story_Object_Parameter_UI(void* self,std::int32_t index,void* parameters); // 0x140465b80
void Recompute_Interpolated_Values_UI(void* self); // 0x140156930
void Set_Story_Planet_Parameters_UI(void* self,std::int32_t index,void* parameters); // 0x140464760
void Update_AI_Plan_UI(void* self,void* plan); // 0x14072bee0
}
namespace leaf {
bool Handle_Text_Button_Key_UI(void* self,std::uint32_t key,std::int32_t state); // 0x14034cad0
void Parse_Shadow_Blob_Entry_UI(void* self,const void* key,const void* value,void* record); // 0x1404274f0
void* Describe_Named_Vector_UI(void* self,void* output); // 0x1404dda70
}
namespace leaf {
bool Evaluate_Research_Type_UI(void* self,void* context,double* output); // 0x140668ab0
void Set_Text_And_Image_UI(void* self,const void* text,void* source,std::uint8_t image,std::uint8_t flag); // 0x14025bcc0
void Cache_Draw_Text_UI(void* self,const void* text,std::int32_t x,std::int32_t y,float* color); // 0x140052460
void Set_Story_Spawn_Parameters_UI(void* self,std::int32_t index,void* parameters); // 0x140465380
}
namespace leaf {
void* Construct_Bar_Component_UI(void* self,void* owner); // 0x1403480e0
bool Execute_Console_Line_UI(void* self,const void* text,void* error); // 0x140244a00
void Split_Normalized_Path_UI(const void* text,void* directory,void* filename); // 0x14023f240
}
namespace leaf {
bool Insert_Edit_Control_Character_UI(void* self,char character); // 0x1401e6880
void Update_Playable_Bounds_UI(void* self); // 0x1403b98a0
std::uint32_t Update_Timed_Entries_UI(void* self,void* object,std::int32_t frame); // 0x14058bd80
}
namespace leaf {
void Append_Path_Record_UI(void* self,const void* record); // 0x140420f70
bool Evaluate_Object_Type_Mask_UI(void* self,void* context,double* output); // 0x1406da7d0
}
namespace leaf {
void Build_Movement_Boundaries_UI(void* self,void* map); // 0x140676ec0
}
namespace leaf {
void Load_Named_Script_Objects_UI(void* self,void* record); // 0x140688820
}
namespace leaf {
void Update_Object_Shadow_UI(void* self,void* object); // 0x1406fc3d0
}
namespace leaf {
void Apply_Best_Target_Effect_UI(void* self,void* object); // 0x1406fb360
}
namespace leaf {
void Populate_Battle_Loss_Lists_UI(void* input); // 0x1400853b0
}
