#pragma once
#include <cstdint>
namespace leaf {
bool Check_Enabled_Plots_QE(void* self,void* a,void* b); // 0x140326ab0
void* RetreatCoordinator_Destroy_QE(void* self); // 0x14033fa20
void* RetreatCoordinator_Delete_QE(void* self,std::uint32_t flags); // 0x14033fab0
void Toggle_Mode_Interface_Timer_QE(); // 0x140346b50
void* GalacticCamera_Construct_QE(void* self); // 0x1403c2b20
void Reset_Owner_And_Storage_QE(void* self); // 0x140448dc0
void* Movement_Manager_Construct_QE(void* self); // 0x140477900
void Erase_Registered_Name_QE(const char* text); // 0x14047ee20
void Destroy_Owned_Block_And_String_QE(void* self); // 0x140490670
void* SpecialAbilityEvent_Construct_QE(void* self); // 0x1404b4210
void* Copy_Registered_String_QE(void* self,const void* source); // 0x1404c3d60
void Assign_Registered_String_QE(void* self,const char* text); // 0x1404c5400
void* AIPerceptionSystem_Construct_QE(void* self,void* context); // 0x1404dad80
void* Guarded_Indexed_Record_QE(void* self); // 0x1404e1fc0
void* AIPlayerType_Manager_Construct_QE(void* self); // 0x1404e9940
void* Copy_Dword_Vector_QE(void* self,const void* source); // 0x140504550
void Destroy_String_Member_QE(void* self); // 0x140516c60
void* Clear_List32_QE(void* self); // 0x14051f530
void* Append_String_Int_List_QE(void* self,const void* value); // 0x14051f610
void Ensure_Global_Hash_QE(); // 0x14057ad00
void* Construct_Hash38_QE(void* self); // 0x140585bf0
void* Copy_Qword_Vector_QE(void* self,const void* source); // 0x140585c70
}
