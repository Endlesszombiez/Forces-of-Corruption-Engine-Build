#pragma once
#include <cstdint>

namespace leaf {
void Destroy_Nested_Vector_Table_ADC(); // 0x1407ee8d0
void Destroy_Name_Color_Vector_ADC(); // 0x1407e84c0
void Destroy_Released_Pointer_Vector_ADC(); // 0x1407e9560
void Destroy_Qword_Pair_Vector_ADC(); // 0x1407ea440
void Destroy_Two_Pointer_Vectors_ADC(); // 0x1407f55d0
void Destroy_Eleven_Strings_ADC(); // 0x1407ecce0
void Destroy_Two_String_Record_Vector_ADC(); // 0x1407edfd0
void Destroy_Record260_Vector_ADC(); // 0x1407ec040
void Destroy_TLS_String_ADC(); // 0x1407ece00
void Destroy_Wide_Global_Name_ADC(); // 0x1407e8fa0
void Destroy_Wide_Thread_Name_ADC(); // 0x1407eda50
void Destroy_Parser_String_ADC(); // 0x1407f3000
void Destroy_Parser_Tree_And_Name_ADC(); // 0x1407f2df0
void Destroy_Tree28_ADC(); // 0x1407f19f0
void Destroy_String_Tree_ADC(); // 0x1407f2aa0
void Destroy_Resource_Tree_ADC(); // 0x1407ea4e0
void Destroy_List24_ADC(); // 0x1407eeb40
void Destroy_Hash_And_Buckets_ADC(); // 0x1407edbe0
void Destroy_Map_Buffer_Owner_ADC(); // 0x1407ef5b0
void Destroy_Releasing_Tree_Owner_ADC(); // 0x1407f2eb0
void Destroy_Tree_Strings_Owner_ADC(); // 0x1407f2b20
void Destroy_Buffer_Name_Vector_ADC(); // 0x1407f31b0
void Destroy_RefCounted_Name_ADC(); // 0x1407f4580
void Destroy_Owned_Table_ADC(); // 0x1407f8ad0
void Destroy_Interpolator_Pair_ADC(); // 0x1407f2870
void Destroy_RAM_File_Cache_ADC(); // 0x1407eeba0
void Release_Global_Interface_ADC(void* /*unused rcx*/,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1407edcf0
void Run_Decoded_Exit_Callbacks_ADC(); // 0x1407fc170
void Destroy_Critical_Section_ADC(); // 0x1407ed1f0
void Destroy_Player_Queue_Global_ADC(); // 0x1407ef0d0
void Destroy_RGBA_Vector_Global_ADC(); // 0x1407eeea0
void Reset_Steam_Lobby_Singleton_ADC(); // 0x1407e6590
void Reset_Database_Conversion_Singleton_ADC(); // 0x1407e6b90
void Reset_Signal_Dispatcher_Singleton_ADC(); // 0x1407e7140
void Reset_Fighter_Occupation_Singleton_ADC(); // 0x1407eef70
void Reset_Land_Pathfinder_Singleton_ADC(); // 0x1407f4080
void Reset_Instantiation_Marshaller_A_ADC(); // 0x1407f9350
void Reset_Instantiation_Marshaller_B_ADC(); // 0x1407f93a0
void Get_Cable_Bounds_ADC(const void* self,float* output); // 0x1407e0f00
void Rotate_Cable_Nodes_ADC(void* self,float elapsed); // 0x1407e07a0
}
