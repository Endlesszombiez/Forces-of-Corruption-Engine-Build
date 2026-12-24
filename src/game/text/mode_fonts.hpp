#pragma once
#include <cstdint>
namespace engine::text {
enum class Mode_Font_Kind {Context,Win_Lose,Battle_Pending};
// Accessors use the last successful explicit binding. Destroying that owner
// unbinds the getters; an earlier instance is never selected implicitly.
void* Mode_Font(Mode_Font_Kind) noexcept;
void* Current_Mode_Context_Font() noexcept;
bool Initialize_Mode_Fonts(void* manager,std::uint32_t mode,void* context_font);
// Mode destruction precedes releasing auxiliary fonts; context remains bound.
void Release_Mode_Auxiliary_Fonts(void* manager) noexcept;
void Shutdown_Mode_Fonts(void* manager) noexcept;
void Shutdown_All_Mode_Fonts() noexcept;
}
