#pragma once
#include "dialog_styles.hpp"
#include "game/gui/texture_configuration.hpp"
#include "game/render/texture_wrapper.hpp"
namespace engine::ui
{
struct GUI_Name_Value
{
    foundation::String_Hash_Node Node;
    game_stl::String Value;
};
static_assert(sizeof(GUI_Name_Value) == 0x50);
// Retained production ABI. Construction/destruction own every embedded resource;
// primary image storage remains transitional until held consumers are migrated.
struct GUI_Manager
{
    std::uint8_t Loaded = 0, Padding01[7]{};
    game_stl::String Source{}, Defines{}, TextureFile{};
    std::uint64_t SourceTime = 0, TextureTime = 0;
    std::uint32_t LastUpdate = 0, Padding7c = 0;
    game_stl::List Templates{}, Dialogs{};
    atlas::Index Atlas;
    TextureClass *Texture = nullptr;
    ::gui::TextureStorage Textures;
    Dialog_Style Defaults[18]{};
    Dialog_Id_Map_View Ids{};
    foundation::String_Hash_View Names{}, Values{};
    const char *Directory = "data\\Art\\Textures";
    std::uint8_t Layout = 0, Sounds = 0, Padding12f2[6]{};
    void (*Callback)() = nullptr;
    std::int32_t TooltipId = -1;
    std::uint32_t TooltipTime = 0;
    game_stl::String WindowName{}, ControlName{};
    game_stl::WString TooltipText{};
    std::uint8_t TooltipActive = 0, Padding1369[7]{};
    GUI_Manager();
    ~GUI_Manager() noexcept(false);
    GUI_Manager(const GUI_Manager &) = delete;
    GUI_Manager &operator=(const GUI_Manager &) = delete;
};
static_assert(sizeof(GUI_Manager) == 0x1370);
static_assert(offsetof(GUI_Manager, Templates) == 0x80 && offsetof(GUI_Manager, Atlas) == 0xa0);
static_assert(offsetof(GUI_Manager, Textures) == 0xb8 && offsetof(GUI_Manager, Defaults) == 0xbf8);
static_assert(offsetof(GUI_Manager, Ids) == 0x1228 && offsetof(GUI_Manager, Names) == 0x1268);
static_assert(offsetof(GUI_Manager, Values) == 0x12a8 &&
              offsetof(GUI_Manager, Directory) == 0x12e8);
static_assert(offsetof(GUI_Manager, Callback) == 0x12f8 &&
              offsetof(GUI_Manager, TooltipText) == 0x1348);
void *Construct_GUI_Manager(void *);
void Destroy_GUI_Manager(void *);
void Reset_GUI_Manager(void *);
void Clear_GUI_Style_Caches(void *);
// Raw map entries own names/values; font leases are released by cache clear first.
void Clear_GUI_Id_Styles(void *);
void Destroy_GUI_Id_Styles(void *);
void Destroy_GUI_Name_Styles(void *);
void Destroy_GUI_Name_Values(void *);
} // namespace engine::ui
