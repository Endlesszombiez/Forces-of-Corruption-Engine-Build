#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Update_Postprocess_Forward_TZ(float delta); // 0x14013ebd0
void* Construct_Wide_Text_TZ(void* self,const wchar_t* text); // 0x14008c720
void* Concatenate_Moved_Text_TZ(void* output,void* left,void* right); // 0x1405b43a0
void* Set_Referenced_Object_Name_TZ(void* self,void* object,const char* name); // 0x1401364c0
std::uintptr_t Get_Referenced_Object_Name_TZ(void* self,void** object,void* name); // 0x140136540
void Append_Object_Qword_TZ(void* self,std::uint64_t value); // 0x1401b03a0
void* Construct_Object_Key_TZ(void* output,void* object); // 0x1404dc3a0
void* Get_Byte_Singleton_TZ(); // 0x14004fb30
void Resize_Matrices_TZ(void* self,std::uint64_t count); // 0x140148af0
void Resize_Words_TZ(void* self,std::uint64_t count); // 0x140153b50
void Resize_Qwords_TZ(void* self,std::uint64_t count); // 0x140170d60
void Mark_Grid_Circle_TZ(void* self,const float* center,float radius); // 0x1404c18f0
void Set_Optional_Global_Text_TZ(void* self); // 0x1401f8430
std::uintptr_t Add_Weight_And_Attach_TZ(void* unused,void* object,float weight,void* owner); // 0x14069ca70
}
namespace leaf {
bool Get_Active_Event_TZ(void* self,std::uint32_t* kind,std::uint32_t* value,void* ids,void* name); // 0x1402c10f0
void* Assign_Triple_Record_Owner_TZ(void* self,const void* source); // 0x1402c71f0
void Add_Tactical_Manager_TZ(void* self,void* object); // 0x1404b0950
void Destroy_Triple_Vector_Pairs_TZ(void* self); // 0x1401414d0
std::uint32_t Add_Copied_Record_TZ(void* self,const void* source); // 0x140674110
void* Clone_Named_Text_Crawl_TZ(void* self,const void* name); // 0x140489c40
void Set_Event_Name_Flag_TZ(void* self,const char* name,std::uint8_t flag); // 0x14052ee40
void Collect_Matching_Mask_Ids_TZ(void* self,std::uint32_t mask,void* output); // 0x140537e60
bool Remove_Matching_Keys_TZ(void* self,const void* key,const std::int32_t* index); // 0x1403fda70
void Set_Name_And_Player_Records_TZ(void* self,const char* name); // 0x1404907c0
}
namespace leaf {
void Destroy_Editbox_TZ(void* self); // 0x1401e4190
void* Construct_Custom_Image_TZ(void* self); // 0x1401e9a80
std::uintptr_t Enable_Ime_TZ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1401f42d0
void Reallocate_Pair64_Vector_TZ(void* self,std::uint64_t capacity); // 0x140619ee0
void Assign_String_Range_TZ(void* self,const void* first,const void* last); // 0x14025cbc0
void* Construct_Game_Object_Type_Key_TZ(void* self,void* output); // 0x140373120
}
namespace leaf {
void* Trim_Thread_Local_Text_TZ(const void* text); // 0x1402005e0
void Set_Named_Reference_TZ(void* self,const char* name,void* object); // 0x14024be40
void Append_Owned_Value_TZ(void* self,void* name,double value); // 0x14068d7b0
void Join_Opposite_Objects_TZ(void* self); // 0x14060cdb0
std::uintptr_t Remove_Matching_Object_References_TZ(void* self,void* object); // 0x1406b96f0
}
namespace leaf {
std::uintptr_t Render_Identity_Object_TZ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140300980
void* Copy_Wide_Owned_Records_TZ(void* first,void* last,void* output); // 0x1401c9ca0
void* Prepend_And_Move_Text_TZ(void* output,const void* prefix,void* text); // 0x140057a50
void* Construct_Short_Map_Name_TZ(void* output,const wchar_t* path,std::int32_t limit); // 0x1400fb7e0
bool Find_Localized_Text_TZ(void* self,std::uint32_t key,void* output); // 0x1401fb4f0
void Destroy_Fogged_Model_Tree_TZ(void* self); // 0x1404eab50
}
namespace leaf {
void* Construct_Positioned_Draw_Text_TZ(void* self,const void* text,float x,float y,float* color,void* source,std::uint8_t image,std::uint8_t flag); // 0x14025b070
void Initialize_Display_TZ(void* window,std::uint8_t fullscreen,std::uint32_t width,std::uint32_t height,std::uint32_t format,void* monitor,std::uint32_t processor_mhz); // 0x14025ea50
void Append_Player_Value_TZ(void* self,std::uint64_t value); // 0x14027fad0
}
namespace leaf {
std::uint32_t Format_Wide_String_TZ(void* self,const wchar_t* format,...); // 0x140200c00
void Set_Currency_Component_Text_TZ(void* unused,std::int32_t amount); // 0x1403e6dc0
void Reset_Text_Crawl_Defaults_TZ(void* self); // 0x1406b6c90
}
namespace leaf {
void* Construct_Persistent_Surface_Key_TZ(void* self,void* output,const void* source,std::int32_t value); // 0x1405efa20
void* Get_Account_Display_Name_TZ(void* self,std::int32_t kind,const void* fallback); // 0x140071f80
void* Collect_Filtered_Objects_TZ(void* self,std::int32_t player,std::int32_t group,std::int32_t excluded,const float* point,float radius,std::uint32_t maximum); // 0x1402a8580
}
namespace leaf {
void Set_Default_View_TZ(); // 0x1401b1a00
bool Queue_Speech_Event_TZ(void* self,const void* name); // 0x140320f80
}
namespace leaf {
void Update_Light_Terrain_Shadow_TZ(void* self); // 0x14014b660
void Draw_Formation_Object_Bounds_TZ(void* self); // 0x140415b60
}
namespace leaf {
void* Construct_Key_List_Copy_TZ(void* self,const void* source); // 0x1404b3b90
}

namespace leaf {
bool Apply_Line_Transition_TZ(void* self,void* receiver,const float* start,const float* end,std::int32_t index); // 0x1405c2590
void Log_To_File_TZ(const char* filename,const char* format,...); // 0x140214a70
}

namespace leaf {
void Build_Formation_Path_Widths_TZ(void* self,void* output); // 0x140412210
}

namespace leaf { void Bind_Custom_Image_Production_Sound(); }
