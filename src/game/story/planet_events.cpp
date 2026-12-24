#include "planet_events.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
namespace engine::story {
namespace {
void Planet_Event(void* self,unsigned char* planet,const char* format,std::int32_t kind){
 if(!planet)return;auto* type=*reinterpret_cast<const unsigned char* const*>(planet+0x298);
 leaf::Log_Format_JL(format,reinterpret_cast<const game_stl::String*>(type+0xf8)->c_str());
 leaf::Dispatch_Or_Queue_Story_Event_TY(self,kind,nullptr,planet,nullptr);
}
}
void Tutorial_Planet_Selected(void* self,unsigned char* planet){Planet_Event(self,planet,"TUTORIAL - Clicked on planet %s\r\n",26);}
void Tutorial_Planet_Ground(void* self,unsigned char* planet){Planet_Event(self,planet,"TUTORIAL - Zoomed in on planet %s\r\n",27);}
void Tutorial_Planet_Space(void* self,unsigned char* planet){Planet_Event(self,planet,"TUTORIAL - Zoomed out of planet %s\r\n",28);}
}
