#include "menu_text.hpp"
#include "runtime.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
namespace engine::application {
std::uintptr_t Position_Menu_Version_Text(Runtime& state){
 auto* text=state.Menu_Version_Text;if(!text)return 0;
 std::uint32_t width=0,height=0;leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
 const float x=2.0f/static_cast<float>(static_cast<std::int32_t>(width));
 // Existing DrawTextClass slots17(height) and2(position). Its constructor,
 // rasterization and drawable vtable still belong to the remaining text chain.
 using Height=float(*)(void*);const auto textHeight=(*static_cast<Height**>(text))[17](text);
 text=state.Menu_Version_Text;
 const float y=(1.0f-textHeight)-2.0f/static_cast<float>(static_cast<std::int32_t>(height));
 using Position=std::uintptr_t(*)(void*,float,float);return (*static_cast<Position**>(text))[2](text,x,y);
}
std::uintptr_t Position_Menu_Version_Text(){return Position_Menu_Version_Text(Current());}
}
