#pragma once
#include "gadget.hpp"
#include "game/render/texture_rect.hpp"
#include "game/foundation/identity_map.hpp"
namespace engine::ui {
struct Listbox_Column {game_stl::WString Text;float Foreground[4],Background[4],Position;std::uint32_t Padding44;void* Renderer;};
struct Listbox_Row {std::int32_t Id;std::uint32_t Data;graphics::Texture_Rect Image;game_stl::Vector<Listbox_Column> Columns;};
struct Listbox {
    Gadget Base;std::int32_t FirstVisible,VisibleCount;float RowHeight;std::uint32_t Paddinga4;game_stl::Vector<Listbox_Row*> Rows;
    std::uint8_t Active,SelectedEnabled,Paddingc2[2];std::int32_t Selected;std::uint8_t Flagc8,Flagc9,Paddingca[6];
    void* Combo;void* Scrollbar;std::uint8_t UpdatingScrollbar,Paddinge1[3];float MarginX,MarginY;std::uint32_t Paddingec;
    game_stl::Vector<graphics::Texture_Rect> Tiles;graphics::Draw_Primitive Selection,Hover;
    std::uint8_t WaitForText,Padding189[3];float Rate;std::uint8_t Revealing,Padding191[3];std::int32_t Interval,Count;std::uint32_t Ticks;
    std::uint8_t Flag1a0,Flag1a1,Padding1a2[6];foundation::IdentityMap Identities;
};
static_assert(sizeof(Listbox_Column)==0x50 && offsetof(Listbox_Column,Renderer)==0x48 && sizeof(Listbox_Row)==0xb0);
static_assert(sizeof(Listbox)==0x1e8 && offsetof(Listbox,Rows)==0xa8 && offsetof(Listbox,Combo)==0xd0 && offsetof(Listbox,Scrollbar)==0xd8);
static_assert(offsetof(Listbox,Tiles)==0xf0 && offsetof(Listbox,Selection)==0x108 && offsetof(Listbox,Hover)==0x148);
static_assert(offsetof(Listbox,WaitForText)==0x188 && offsetof(Listbox,Count)==0x198 && offsetof(Listbox,Identities)==0x1a8);
void Add_Listbox_Row(void*,const game_stl::Vector<Listbox_Column>&,std::uint32_t,std::uint32_t,std::uint8_t,std::uint8_t,const char*,bool,const float* =nullptr,const float* =nullptr);
void Initialize_Listbox_Text_Gap() noexcept;
float& Listbox_Text_Gap() noexcept;
void** Listbox_Table();
void* Construct_Listbox(void*);
void* Delete_Listbox(void*,std::uint32_t);
void* Clone_Listbox(void*);
void* Reset_Listbox(void*);
void Destroy_Listbox_Rows(void*);
// Native 0x50-byte column lifetime; names own their text and renderer copies use slot22.
// Construction/copy results are discarded by every migrated caller.
void Construct_Listbox_Column(void*);
void Copy_Listbox_Column(void*,const void*);
void Destroy_Listbox_Column(void*);
void Assign_Listbox_Column_Storage(void*,void*,std::uint64_t,std::uint64_t);
void Rebuild_Listbox(void*);
void Attach_Listbox(void*,void*);
}
