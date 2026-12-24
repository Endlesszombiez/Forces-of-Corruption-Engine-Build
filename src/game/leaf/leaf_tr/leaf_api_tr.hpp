#pragma once
#include <cstdint>
namespace leaf {
void* Delete_Adjusted_Grenade_Ability_TR(void* self, std::uint32_t flags); // 0x140700738
std::uintptr_t Draw_Mesh_Level_Thunk_TR(void* self, std::uint8_t snapshot); // 0x14013d810
void* Delete_Signal_Generator_TR(void* self, std::uint32_t flags); // 0x1402416f0
void* Return_Is_Idle_TR(void* self); // 0x14057bab0
void Initialize_Gadget_Managers_TR(void* self, void* owner); // 0x1403542a0
std::uint8_t Record_Perception_For_Allies_TR(void* self, void* object, void* excluded); // 0x1406fa920
void Advance_Text_Reveal_TR(void* self, float delta); // 0x140278820
}
namespace leaf {
void Initialize_Selection_TR(void* self, void* object); // 0x1400336b0
bool Remove_Selection_TR(void* self, void* object, std::uint8_t notify); // 0x14003ad40
float Measure_Override_Text_TR(void* self, void* text); // 0x1401cdbe0
void Read_Next_Wide_Text_TR(void* unused, void* output, void** iterator); // 0x1401dc730
void Reset_And_Seed_Line_Effect_TR(void* self, std::uint8_t seed); // 0x1405c3360
}
namespace leaf {
void* Clone_Editbox_TR(void* self); // 0x1401e4f10
void* Clone_Combobox_TR(void* self); // 0x1401e7f50
}
namespace leaf {
void Update_Attachment_Transforms_TR(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14012c7c0
void Draw_Path_Widths_TR(void* self, void* widths); // 0x140415720
}
namespace leaf {
void Process_Child_Script_List_TR(void* self, void* peer, void* stream); // 0x14024da80
void Create_Two_Point_Path_TR(void* self, void* output); // 0x14059e700
}
namespace leaf {
void Destroy_Radar_Resources_TR(void* self); // 0x140355900
}
namespace leaf {
void Commit_Streaming_Buffers_TR(void* argument,std::int32_t count24,std::int32_t count36,std::int32_t count_index); // 0x140183e80
}
namespace leaf {
std::uintptr_t Update_Postprocess_TR(float delta); // 0x140181c50
void Update_Tech_Level_Text_TR(); // 0x1400ed760
}
namespace leaf {
void* Format_Mask_Names_TR(void* self,void* result,std::uint64_t mask); // 0x14046e060
}
namespace leaf {
void Resize_Effect_Records_TR(void* self,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve); // 0x1401b15c0
}
namespace leaf {
void Create_Effect_Parameters_TR(void* self,std::uint8_t unique); // 0x14018ba20
}
namespace leaf {
void* Assign_Configuration_TR(void* self,const void* source); // 0x14002c690
}
namespace leaf {
std::uint8_t Load_Widget_Texts_TR(void* self,void* input); // 0x14045a850
}
namespace leaf {
std::int32_t Create_Player_TR(void* self,const void* name,std::uint8_t flag,std::int32_t id,std::uint32_t color,const char* faction,const void* address); // 0x140291a50
}
namespace leaf {
void Populate_Object_Actions_TR(std::uintptr_t pass_rcx,std::uintptr_t pass_rdx,void* self); // 0x1403f5980
}
namespace leaf {
void Rebuild_Frame_Textures_TR(void* self);
void Build_Listbox_Frame_TR(void* self); // Staged native frame body. // 0x1401cc8f0
}
namespace leaf {
void Update_Scrollbar_Pointer_TR(void* self,void* input); // 0x1401d8760
}
namespace leaf {
float* Compute_Obstacle_Steering_TR(void* self,float* output,const float* direction,void* owner); // 0x140509810
}
