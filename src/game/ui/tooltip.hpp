#pragma once
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
namespace engine::ui {
struct Tooltip_Grid {std::int32_t X,Y;};
struct Tooltip_Row {void* Header;void* Text;void* Icon;void* Footer;float Width,Height;};
struct Tooltip_State {
 std::int32_t Object_Id=0x3fffff;std::uint8_t Padding04[4]{};void* Context=nullptr;
 void* Border=nullptr;void* Background=nullptr;DynamicVectorClass<void*> Text{};DynamicVectorClass<float> Offsets{};
 DynamicVectorClass<void*> Icons{};DynamicVectorClass<Tooltip_Grid> Coordinates{};DynamicVectorClass<Tooltip_Row*> Rows{};
 float Column_Width=0;std::uint8_t Padding9c[4]{};void* Scene=nullptr;std::uint32_t State=0;
 float Width=0,Height=0,Cell_Width=0,Cell_Height=0;std::uint8_t Paddingbc[4]{};void* Font=nullptr;void* Small_Font=nullptr;
};
static_assert(sizeof(Tooltip_State)==0xd0 && offsetof(Tooltip_State,Text)==0x20 && offsetof(Tooltip_State,Scene)==0xa0 && offsetof(Tooltip_State,Font)==0xc0);
static_assert(sizeof(Tooltip_Row)==0x28);
void* Tooltip_Storage();
template<class T=void,std::size_t Offset=0>T* Tooltip_Field(){static_assert(Offset<sizeof(Tooltip_State));return reinterpret_cast<T*>(static_cast<unsigned char*>(Tooltip_Storage())+Offset);}
int Initialize_Tooltip();
struct Tooltip_Font_Acquisition {void* Font=nullptr;void* Small_Font=nullptr;std::uint64_t Generation=0;bool Active=false;};
Tooltip_Font_Acquisition Acquire_Tooltip_Fonts();
void Commit_Tooltip_Fonts(Tooltip_Font_Acquisition&);
void Rollback_Tooltip_Fonts(Tooltip_Font_Acquisition&);
void Initialize_Tooltip_Fonts(void*);
void Release_Tooltip_Fonts(void*);
void Shutdown_Tooltip();
}
