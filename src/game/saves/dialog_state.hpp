#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace engine::saves {
struct Save_Dialog_State {std::int32_t Dialog=-1,Selected=-1,New_Slot=-1,Replace_Slot=-1;std::uint8_t Active=0,Confirmation=0;};
struct Load_Dialog_State {std::int32_t Dialog=-1,Selected=-1;std::uint8_t Active=0,Recordings=0,From_Menu=0,Confirmation=0;};
Save_Dialog_State& Save_Dialog() noexcept;
Load_Dialog_State& Load_Dialog() noexcept;
game_stl::WString& Pending_Title() noexcept;
void Clear_Pending_Title() noexcept;
void Close_Save_Dialog();
void Close_Load_Dialog();
std::uintptr_t Quick_Save_Acknowledged(std::uint32_t button) noexcept;
inline std::uint8_t& Recordings_Available() noexcept {static constinit std::uint8_t value=1;return value;}
const char* Dialog_Text(std::uintptr_t) noexcept;
const wchar_t* Dialog_Wide_Text(std::uintptr_t) noexcept;
}
