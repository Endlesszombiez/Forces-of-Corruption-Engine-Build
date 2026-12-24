#include "startup_fonts.hpp"
#include "font_manager.hpp"
#include <array>
#include <cstring>
namespace engine::text {
namespace {
struct Bundle {std::array<void*,3> Fonts{};bool Active=false;};
Bundle& Fonts(){static Bundle fonts;return fonts;}
game_stl::String Borrow(const std::string& text){game_stl::String value{};value.Size=text.size();value.Capacity=15;if(value.Size<16)std::memcpy(value.Buffer,text.c_str(),text.size()+1);else{value.Pointer=const_cast<char*>(text.c_str());value.Capacity=text.size();}return value;}
struct Pending {
 std::array<void*,3> Values{};
 ~Pending(){for(auto* font:Values)if(font)Release_Font(Font_Manager(),font);}
};
}
void* Startup_Font(Startup_Font_Kind kind)noexcept{return Fonts().Fonts[static_cast<unsigned>(kind)];}
bool Initialize_Startup_Fonts(){
 auto& bundle=Fonts();if(bundle.Active)return true;
 const auto& config=Current_Startup_Font_Configuration();Pending pending;
 const std::array<std::string,3> names={"Fixedsys",config.Object_Name,"Arial Black"};const int heights[]={9,config.Size,8};
 for(unsigned i=0;i<3;++i){auto name=Borrow(names[i]);pending.Values[i]=Acquire_Font(Font_Manager(),&name,heights[i],0,0,0,1);if(!pending.Values[i])return false;}
 bundle.Fonts=pending.Values;bundle.Active=true;pending.Values.fill(nullptr);return true;
}
void Shutdown_Startup_Fonts(){
 auto& bundle=Fonts();for(auto*& font:bundle.Fonts)if(font){Release_Font(Font_Manager(),font);font=nullptr;}bundle.Active=false;
}
}
