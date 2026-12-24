#pragma once
#include <cstddef>
#include <cstdint>
#include <type_traits>
namespace engine::graphics {
// Complete shared blocks. Typed views must retain aliasing across callers.
// Zero initialization matches the image's BSS before renderer startup.
struct alignas(8) Window_State {
    alignas(8) unsigned char Main[0x38]{}; // HWND, device HWND, outer/client RECTs, chain
    void* Current=nullptr;
    void* Saved_Selection=nullptr;
    void* Default_Surface=nullptr;
    alignas(8) unsigned char Display[0xe0]{}; // selection sources and D3DPRESENT_PARAMETERS
    // Enumeration +0x30 is the same depth-enable byte used by presentation.
    alignas(8) unsigned char Enumeration[0x40]{};
    std::uint8_t& Depth_Enabled=Enumeration[0x30];
    Window_State() noexcept=default;
    Window_State(const Window_State&)=delete;
    Window_State& operator=(const Window_State&)=delete;
};
Window_State& Windows() noexcept;
void Set_Vsync_Enabled(std::uint8_t enabled) noexcept;
bool Vsync_Enabled() noexcept;
template<class T,std::size_t Offset=0> T* Display_Field() noexcept {
    static_assert(Offset<0xe0);
    if constexpr(!std::is_void_v<T>) static_assert(Offset+sizeof(T)<=0xe0);
    return reinterpret_cast<T*>(Windows().Display+Offset);
}
template<class T=std::uint8_t> T* Depth_Enabled_Field() noexcept {static_assert(sizeof(T)==1);return reinterpret_cast<T*>(&Windows().Depth_Enabled);}
template<class T,std::size_t Offset=0> T* Window_Main_Field() noexcept {
    static_assert(Offset<0x38);
    if constexpr(!std::is_void_v<T>) static_assert(Offset+sizeof(T)<=0x38);
    return reinterpret_cast<T*>(Windows().Main+Offset);
}
template<class T,std::size_t Offset=0> T* Presentation_Field() noexcept {
    static_assert(Offset<0x40);
    if constexpr(!std::is_void_v<T>) static_assert(Offset+sizeof(T)<=0x40);
    return reinterpret_cast<T*>(Windows().Display+0xa0+Offset);
}
template<class T,std::size_t Offset=0> T* Fullscreen_Field() noexcept {
    static_assert(Offset<0x10);
    if constexpr(!std::is_void_v<T>) static_assert(Offset+sizeof(T)<=0x10);
    return reinterpret_cast<T*>(Windows().Display+0x68+Offset);
}
template<class T> T* Current_Window_Field() noexcept {static_assert(sizeof(T)==sizeof(void*));return reinterpret_cast<T*>(&Windows().Current);}
template<class T> T* Saved_Window_Field() noexcept {static_assert(sizeof(T)==sizeof(void*));return reinterpret_cast<T*>(&Windows().Saved_Selection);}
template<class T> T* Default_Surface_Field() noexcept {static_assert(sizeof(T)==sizeof(void*));return reinterpret_cast<T*>(&Windows().Default_Surface);}
template<class T=std::uint8_t> T* Windowed_Field() noexcept {static_assert(sizeof(T)==1);return reinterpret_cast<T*>(Windows().Display+0x90);}
}
namespace leaf {std::uint8_t Is_Render_Windowed();}
