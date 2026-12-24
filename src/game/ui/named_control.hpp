#pragma once
#include <cstdint>
#include <string>
namespace engine::ui {
// Borrowed control from the first open matching dialog. A missing name in that
// dialog does not cause a search through later dialogs with the same id.
void* Find_Named_Control(void* manager,std::int32_t id,const std::string* name);
void Set_Named_Control_Active(void* manager,std::int32_t id,const std::string* name,bool active);

// Borrowed names and raw32 dialog IDs; callbacks always target native image actions.
using Named_Custom_Image_Action=void(*)(void*,std::uint32_t,const void*);
using Named_Control_Action=void(*)(void*,std::uint32_t,const void*);
using Named_Control_Value_Action=void(*)(void*,std::uint32_t,const void*,std::uint32_t);
// Native combobox child-row ownership and borrowed wide-text lookup.
void Reset_Named_Combobox_Selection(void*,std::uint32_t,const void*);
void Clear_Named_Combobox_Items(void*,std::uint32_t,const void*);
void Remove_Named_Combobox_Item(void*,std::uint32_t,const void*,std::uint32_t);
void Select_Named_Combobox_Text(void*,std::uint32_t,const void*,const void*);
void Set_Named_Editbox_Filename(void*,std::uint32_t,const void*,std::uint8_t);
void Set_Named_Combobox_Left_Alignment(void*,std::uint32_t,const void*,std::uint8_t);
std::uint32_t Named_Control_Value98(void*,std::uint32_t,const void*);
// Exact recovered eleven-argument row dispatch;names/text/colors/image borrowed.
void Add_Named_Listbox_Text_Row(void*,std::uint32_t,const void*,void*,std::uint32_t,void*,void*,std::uint32_t,std::uint8_t,std::uint8_t,std::uintptr_t);
// First-open dialog flag stores preserve raw bytes;F2 is always set to1.
void Mark_Dialog_Flag_F2(void*,std::uint32_t);
void Set_Dialog_Enabled(void*,std::uint32_t,std::uint8_t);
void Set_Dialog_Dirty(void*,std::uint32_t,std::uint8_t);
// Index is a zero-extended raw dword;the signed source view preserves its bits.
std::uint64_t Named_Control_Selection_Index(void*,std::uint32_t,const void*);
std::int32_t Named_Control_Selection_Index_Signed(void*,std::uint32_t,const void*);
// Clear output before lookup,then load both source words before publishing either.
void* Query_Named_Control_Extent(void*,void*,std::uint32_t,const void*);
template<class T> T* Query_Named_Control_Extent_As(void* manager,T* output,std::uint32_t id,const void* name) {
    return static_cast<T*>(Query_Named_Control_Extent(manager,output,id,name));
}
void Set_Named_Editbox_Scrolling(void*,std::uint32_t,const void*,std::uint8_t);
// Raw limit bits; native slot20 receives a distinct owned copy of current text.
void Set_Named_Control_Text_Limit(void*,std::uint32_t,const void*,std::uint32_t);
// Borrowed lookup retains raw32 IDs and the caller's pointer view.
void* Borrow_Named_Control(void*,std::uint32_t,const void*);
template<class T> T* Borrow_Named_Control_As(void* manager,std::uint32_t id,const void* name) {
    return static_cast<T*>(Borrow_Named_Control(manager,id,name));
}
// Guarded object actions test Style at +0x30 for 11. First argument is unused.
void Refresh_Listbox_If_Kind11(void*,void*,std::uint64_t=0,std::uint64_t=0);
std::uint64_t Reserve_Listbox_If_Kind11(void*,void*,std::uint32_t);
void Reset_Listbox_If_Kind11(void*,void*);
void Set_Named_Progressbar_Progress(void*,std::uint32_t,const void*,float);
// Recovered Boolean ABI views preserve the raw return-byte representation.
// Canonical C++ bool state is 0/1; other bytes are only observed at the ABI boundary.
std::uint8_t Named_Checkbox_State(void*,std::uint32_t,const void*);
bool Named_Checkbox_State_Bool(void*,std::uint32_t,const void*);
std::uint32_t Named_Control_Active_Value(void*,std::uint32_t,const void*);
std::uint8_t Named_Control_Active_Byte(void*,std::uint32_t,const void*);
bool Named_Control_Active_Bool(void*,std::uint32_t,const void*);
// Raw mode/state bytes and step float; progress retains native slot14 message dispatch.
void Set_Named_Slider_Mode(void*,std::uint32_t,const void*,std::uint8_t);
void Set_Named_Slider_Steps(void*,std::uint32_t,const void*,float);
void Set_Named_Slider_Progress(void*,std::uint32_t,const void*,float);
void Set_Named_Checkbox_State(void*,std::uint32_t,const void*,std::uint8_t);
// Borrowed wide-text/name/colors; raw item/data words and exact save byte.
void Add_Named_Combobox_Item(void*,std::uint32_t,const void*,const void*,std::uint32_t,const void*,const void*,std::uint32_t,std::uint8_t);
void Select_Named_Combobox_Item(void*,std::uint32_t,const void*,std::uint32_t);
// Count preserves the raw dword; signed callers use the explicit bit-preserving view.
std::uint32_t Named_Listbox_Row_Count(void*,std::uint32_t,const void*);
std::int32_t Named_Listbox_Row_Count_Signed(void*,std::uint32_t,const void*);
void Remove_Named_Listbox_Row(void*,std::uint32_t,const void*,std::uint32_t,std::uint8_t);
void Select_Named_Listbox_Text(void*,std::uint32_t,const void*,const void*);
void Select_Named_Listbox_Id(void*,std::uint32_t,const void*,std::uint32_t);
void Select_Named_Listbox_Row(void*,std::uint32_t,const void*,std::uint32_t);
void Reset_Named_Listbox_Scroll(void*,std::uint32_t,const void*);
void Set_Named_Listbox_First_Row(void*,std::uint32_t,const void*,std::uint32_t);
void Clear_Named_Listbox_Rows(void*,std::uint32_t,const void*,std::uint8_t);
void Refresh_Named_Listbox(void*,std::uint32_t,const void*);
std::int32_t Selected_Named_Listbox_Row_Id(void*,std::uint32_t,const void*);
void Set_Named_Listbox_Visible_Count(void*,std::uint32_t,const void*,std::uint32_t);
void Set_Named_Control_Active_By_Id(void*,std::uint32_t,const void*,bool);
void Clear_Named_Custom_Image_Tint(void* manager,std::uint32_t id,const void* name);
void Clear_Named_Custom_Image_Border_Color(void* manager,std::uint32_t id,const void* name);
void Hide_Named_Custom_Image_Background(void* manager,std::uint32_t id,const void* name);
void Restore_Named_Custom_Image_Border_Color(void* manager,std::uint32_t id,const void* name);
void Show_Named_Custom_Image_Background(void* manager,std::uint32_t id,const void* name);
void Set_Named_Custom_Image_Caption(void* manager,std::uint32_t id,const void* name,void* value);
void Set_Named_Custom_Image_Name(void* manager,std::uint32_t id,const void* name,void* value);
// Scrolling retains the raw flag byte. Row names/columns/image remain borrowed.
void Set_Named_Custom_Image_Scrolling(void* manager,std::uint32_t id,const void* name,std::uint8_t flag);
void Add_Named_Listbox_Row(void* manager,std::uint32_t id,const void* name,const void* columns,std::uint32_t row,std::uint32_t data,std::uint8_t select,std::uint8_t update,const char* image);
// Borrowed texture/color/name; raw32 ID/blend and the native border flag.
void Set_Named_Custom_Image(void* manager,std::uint32_t id,const void* name,void* texture,const float* color,std::uint32_t blend,std::uint8_t borders);
}
