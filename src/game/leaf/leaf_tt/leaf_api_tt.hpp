#pragma once
#include <cstdint>
namespace leaf {
// Same matrix algorithm, operating on native owned ABI-compatible storage.
void Build_Name_Weight_Storage_TT(void* storage);

void* Delete_Trackbar_Slider_TT(void* self, std::uint32_t flags); // 0x1401d4bd0
bool Add_Weighted_Lua_Value_TT(void* self, std::uint32_t key, double payload); // 0x140474ac0
void* Return_False_TT(); // 0x1402586d0
void* Return_Empty_List_TT(void* self); // 0x14073b3f0
void Replace_Story_Strings_TT(void* self, const void* oldText, const void* newText); // 0x14045e360
void* Get_Plan_Name_TT(void* self, void* result); // 0x1405f6e60
bool Remove_Matching_Effects_TT(void* self, void* source, void* target); // 0x1407099e0
void* Initialize_Object_Matrices_TT(void* self, void* owner); // 0x140693e20
void* Assign_Story_Entries_TT(void* self, const void* source); // 0x1404704c0
}
namespace leaf {
bool Find_Timed_Name_TT(void* self, std::int32_t upper, std::int32_t lower, void* output); // 0x1405dba50
void* Collect_Effect_Categories_TT(void* self,void* result,void* source,void* target); // 0x1405b1e60
std::uint32_t Accept_Combatant_TT(void* self,void** object,std::uint8_t force,std::uintptr_t pass_r9); // 0x140609070
std::uint32_t Parse_Xml_Text_TT(void* self,void* node,std::uint8_t* saved); // 0x14023a4b0
void* Copy_Effect_Settings_TT(void* self,const void* source); // 0x1405c1de0
void Post_UI_Ability_Event_TT(void* self,void* slots); // 0x1403cf2e0
}
namespace leaf {
void Build_Name_Weight_Matrix_TT(void* self); // 0x1402c7520
void* Construct_Pixel_Texture_Rect_TT(void* self,float x,float y,float width,float height,const char* name); // 0x1402601d0
bool Check_Goal_Reservations_TT(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1406c45e0
void Collect_Goal_Categories_TT(void* unused,void* goal); // 0x140729550
void Populate_Goal_Type_Lists_TT(void* unused,void* goal); // 0x140729cc0
}
namespace leaf {
void Set_Loading_Image_TT(const char* image); // 0x140105fd0
void Collect_Newer_Source_Files_TT(const char* source,const char* sourceExtension,const char* destination,const char* destinationExtension,void* output); // 0x1401bc070
}
namespace leaf {
float Reduce_Key_Modifiers_TT(void* self,void* object,std::uint64_t key); // 0x14055a010
}
namespace leaf {
void* Insert_Named_String_List_TT(void* self,void* result,const void* source); // 0x1401bf7e0
}
namespace leaf {
void Cluster_Nearby_Objects_TT(void* unused,void* input,float limit,void* output); // 0x14029cfc0
}
namespace leaf {
bool Set_Component_Texture_TT(void* self,const char* name,const float* color); // 0x140352d80
}
namespace leaf {
bool Formatted_Packet_Callback_TT(void* self,void* input); // 0x14020a290
}
namespace leaf {
void Select_Production_Group_TT(void* unused,void* message); // 0x14031fea0
}
namespace leaf {
void Copy_Formation_Movement_TT(void* self,const void* source); // 0x14040f1a0
}
namespace leaf {
void Rebuild_Planet_Travel_Weights_TT(void* self); // 0x140662c90
}
namespace leaf {
void* Collect_Common_Force_Indices_TT(); // 0x1400ba4d0
}
namespace leaf {
void Refresh_Auto_Resolve_Forces_TT(); // 0x1400840b0
}

namespace leaf {
void Build_Movement_Preview_TT(void* self,void* output,float time); // 0x140505fe0
}
