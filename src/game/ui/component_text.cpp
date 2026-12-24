#include "component_text.hpp"
#include "command_bar_runtime.hpp"
#include "game/text/font_manager.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include <utility>
namespace engine::ui {
Component_Font_Selection::Component_Font_Selection(void* raw){
 game_stl::Construct_Empty(&Pending);auto* p=static_cast<unsigned char*>(raw);auto* settings=*reinterpret_cast<unsigned char**>(p+0x80);if(!settings)return;
 Shared=reinterpret_cast<game_stl::String*>(settings+0x1f0);auto& names=*reinterpret_cast<game_stl::Vector<game_stl::String>*>(settings+0x210);const auto index=*reinterpret_cast<std::int32_t*>(p+0xb8);
 if(index>=0 && static_cast<std::uint64_t>(index)<names.size() && &names.First[index]!=Shared){const auto& source=names.First[index];leaf::Assign_String_TA(&Pending,source.c_str(),source.Size);Changed=true;}
}
Component_Font_Selection::~Component_Font_Selection(){game_stl::Tidy(&Pending);}
const game_stl::String* Component_Font_Selection::Name() const noexcept{return Changed?&Pending:Shared;}
const char* Component_Font_Selection::CStr() const noexcept{auto* value=Name();return value && value->Size?value->c_str():nullptr;}
void Component_Font_Selection::Commit() noexcept{if(Changed){std::swap(*Shared,Pending);Changed=false;}}
const char* Indexed_Component_Font_Name(void* p){Component_Font_Selection selection(p);selection.Commit();return selection.CStr();}
Component_Fallback_Lease::Component_Fallback_Lease(const void* name,int height){Font=engine::text::Component_Fallback_Font();if(!Font){Pending=engine::text::Acquire_Font(engine::text::Font_Manager(),name,height,1,0,0,1);Font=Pending;}}
Component_Fallback_Lease::~Component_Fallback_Lease(){if(Pending)engine::text::Release_Font(engine::text::Font_Manager(),Pending);}
void Component_Fallback_Lease::Commit() noexcept{if(Pending){engine::text::Adopt_Component_Fallback_Font(Pending);Pending=nullptr;}}
float Scaled_Component_Text_Width(const std::wstring* text,void* font,float scale){
 const float first=leaf_f::Measure_Text_Width_Ratio(text,font,0);const auto count=leaf::Read_First_Of_Zeroed_Pair();float factor=static_cast<float>(count);factor=factor * *Command_Bar_Field<float,0x1000>();factor=factor * scale;return first * factor;
}
}
