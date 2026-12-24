#pragma once
namespace engine::ui::main_menu {
// Exact immutable control-name bytes from the shipped executable, including
// the trailing NUL. Every recovered comparison keeps its original length.
inline constexpr char Resume[]="IDC_MAIN_MENU_RESUME_GAME";
static_assert(sizeof(Resume)==26);
inline constexpr char Single_Player[]="IDC_MAIN_MENU_SINGLE_PLAYER_GAMES";
static_assert(sizeof(Single_Player)==34);
inline constexpr char Multiplayer[]="IDC_MAIN_MENU_MULTIPLAYER";
static_assert(sizeof(Multiplayer)==26);
inline constexpr char Tutorial[]="IDC_MAIN_MENU_TUTORIAL";
static_assert(sizeof(Tutorial)==23);
inline constexpr char Petroglyph_Logo[]="IDC_MENU_PETRO_LOGO";
static_assert(sizeof(Petroglyph_Logo)==20);
inline constexpr char Exit[]="IDC_MAIN_MENU_EXIT2";
static_assert(sizeof(Exit)==20);
}
