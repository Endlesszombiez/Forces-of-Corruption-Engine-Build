#pragma once
#include "text_gadget.hpp"
namespace engine::ui {
void** IME_Locale_Indicator_Table();
void* Construct_IME_Locale_Indicator(void*);
void* Clone_IME_Locale_Indicator(void*);
void* Delete_IME_Locale_Indicator(void*,std::uint32_t);
std::uint32_t Attach_IME_Locale_Indicator(void*,void*);
void Set_IME_Locale_Text(void*);
void Rebuild_IME_Locale_Text(void*,std::uintptr_t,const float*,const float*);
void Refresh_IME_Locale_Text(void*);
}
