#pragma once
#include "game/text/line_wrap.hpp"
#include <cstddef>
#include <cstdint>

namespace engine::console {
// Recovered0xd0 console layout. Padding, +88 and font measurements are not
// initialized by the original constructor. Holder release cleans resources;
// raw member destruction retains the recovered separate-shutdown contract.
struct State {
    std::uint16_t OpenFlags;
    std::uint8_t Pad02[6]; void* Font;
    std::uint8_t FontReady, Pad11[7];
    game_stl::Vector<game_stl::WString> Text;
    game_stl::Vector<void*> Commands;
    game_stl::WString Input;
    engine::text::Owned_Wide_Lines History;
    std::int32_t HistoryPosition;
    std::uint8_t Editing, Pad85[7];
    std::int32_t LastTick;
    std::uint32_t CursorInterval;
    std::int32_t Columns, Rows;
    std::uint8_t Pad9c[4];
    game_stl::Vector<void*> Lines;
    float LineHeight, CharacterWidth;
    void* Background;
    std::uint8_t Recalled, Padc9[7];
    State(std::int32_t columns,std::int32_t rows);
    ~State();
    State(const State&)=delete;
    State& operator=(const State&)=delete;
};
static_assert(sizeof(State)==0xd0);
static_assert(offsetof(State,Text)==0x18 && offsetof(State,Commands)==0x30);
static_assert(offsetof(State,Input)==0x48 && offsetof(State,History)==0x68);
static_assert(offsetof(State,HistoryPosition)==0x80 && offsetof(State,Editing)==0x84);
static_assert(offsetof(State,LastTick)==0x8c && offsetof(State,Columns)==0x94);
static_assert(offsetof(State,Lines)==0xa0 && offsetof(State,Background)==0xc0);
struct Holder;
struct Holder_Table {
    void (*Release)(Holder*);
    Holder* (*Delete)(Holder*,std::uint32_t);
};
struct Holder {const Holder_Table* Table; State* Instance;};
static_assert(sizeof(Holder)==0x10);
Holder& Global_Holder() noexcept;
void* Get();
void* Peek() noexcept;
void Release() noexcept;
// The resource module installs native cleanup without coupling storage-only
// users to renderer/font libraries. Raw Destroy_Storage retains its member ABI.
void Install_Lifetime_Cleanup(void(*)(State&)) noexcept;
// A token identifies one lifetime even when a later allocation reuses its address.
struct Acquisition {void* Instance=nullptr;std::uint64_t Generation=0;};
Acquisition Acquire_For_Startup();
bool Release_If(Acquisition acquired) noexcept;
void* Construct(void* storage,std::int32_t columns,std::int32_t rows);
void Destroy_Storage(void* state) noexcept;
void Release_Holder(Holder*) noexcept;
Holder* Delete_Holder(Holder*,std::uint32_t flags) noexcept;
void* Restore_Holder_Table() noexcept;
int Initialize_Holder_Exit();
}  // namespace engine::console
