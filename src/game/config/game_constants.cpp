#include <windows.h>
#include "game_constants.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/name_references.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace engine::config {
namespace {
struct Owner;
Owner* current=nullptr;
struct Owner {
 alignas(16) unsigned char Storage[Game_Constants_Extent]{};
 bool Active=false;
 Owner(){foundation::Name_Entry_Registry();foundation::Name_Vector_Registry();leaf::Construct_Game_Constants_UQ(Storage);Active=true;current=this;}
 ~Owner(){current=nullptr;if(Active)try{leaf::Destroy_Game_Constants_UR(Storage);}catch(...){OutputDebugStringA("GameConstants exit reset failed;member cleanup completed.\n");}}
};
Owner& State(){static Owner owner;return owner;}
struct Filename {
 game_stl::String Text{};bool Active=false;
 Filename(){Text.Capacity=15;}
 ~Filename(){game_stl::Tidy(&Text);}
};
Filename& Name(){static Filename name;return name;}
}
void* Peek_Game_Constants() noexcept{return current&&current->Active?current->Storage:nullptr;}
void* Game_Constants(){auto& s=State();if(!s.Active){leaf::Construct_Game_Constants_UQ(s.Storage);s.Active=true;}return s.Storage;}
namespace {
struct Empty_Splash {game_stl::String Text{};Empty_Splash(){game_stl::Construct_Empty(&Text);}~Empty_Splash(){game_stl::Tidy(&Text);}};
Empty_Splash& Empty_Splash_State(){static Empty_Splash value;return value;}
}
const game_stl::String& Splash_Name(void* constants,std::uint32_t locale,std::int32_t region){
 auto* base=static_cast<unsigned char*>(constants);
 if(region==1)return *reinterpret_cast<game_stl::String*>(base+0x11ca8);
 if(locale<11){auto& text=*reinterpret_cast<game_stl::String*>(base+0x11b48+locale*0x20);if(text.Size)return text;}
 return Empty_Splash_State().Text;
}
void Destroy_Empty_Splash_Name(){game_stl::Tidy(&Empty_Splash_State().Text);}
void Initialize_Game_Constants(){(void)Game_Constants();}
void Shutdown_Game_Constants(){auto& s=State();if(s.Active){s.Active=false;leaf::Destroy_Game_Constants_UR(s.Storage);}}
game_stl::String& Game_Constants_Filename(){auto& n=Name();if(!n.Active){leaf::Assign_String_TA(&n.Text,".\\Data\\XML\\GameConstants.xml",28);n.Active=true;}return n.Text;}
void Initialize_Game_Constants_Filename(){(void)Game_Constants_Filename();}
void Destroy_Game_Constants_Filename(){auto& n=Name();game_stl::Tidy(&n.Text);n.Active=false;}
void Construct_Constants_Hash(void* p){foundation::Initialize_Identity_Map(static_cast<foundation::IdentityMap*>(p));}
void Destroy_Constants_Hash(void* p) noexcept {auto* map=static_cast<foundation::IdentityMap*>(p);if(map->sentinel)foundation::Destroy_Identity_Map(map);*map={};}
}
