#pragma once
#include "game/input/ime_reading.hpp"
#include "game/input/ime_dispatch.hpp"
#include "game/text/mutable_text.hpp"
#include <cstddef>
#include <type_traits>
namespace engine::ime {
struct Composition_Input {
    std::uint32_t Cursor=0;
    std::int32_t Clause=0;
    std::uint8_t Attributes[256]{};
};
struct Candidate_State {
    text::Buffer Text{};
    std::int32_t Selection_Start=0,Selection_Length=0;
    std::uint32_t Count=0,Selected=0,Page_Size=0;
    std::int32_t Joined_Error=0;
    std::uint8_t Visible=0,Padding[3]{};
    RECT Bounds{};
};
struct Composition_State {text::Buffer Text{};float X=0,Y=0;};
struct State_Data {
    void* Borrowed_Context=nullptr;
    void* Window=nullptr;
    HKL Layout=nullptr;
    std::uint8_t Candidate_Vertical=0,Reading_Visible=0,Reading_Horizontal=0,Chinese=0;
    std::uint32_t Status=0;
    HMODULE Reading_Module=nullptr;
    FARPROC Reading_String=nullptr,Show_Reading_Window=nullptr;
    Composition_Input Input;
    // Include a terminator cell beyond the1024-byte IMM clause payload.
    std::uint32_t Clauses[257]{};
    wchar_t Joined[32]{};
    Reading_Row Rows[10]{};
    Candidate_State Candidates;
    Composition_State Composition;
    std::uint8_t Korean=1,Enabled=1,Highlight_Composition=0,Completing=0;
    std::uint8_t Recolor_Candidates=1;float Caret_Pixels=2.f;
    std::uint64_t Alt_State=0x80000000ull,Control_State=0x80000000ull,Shift_State=0x80000000ull;
};
class State_Owner:public State_Data {
public:
    State_Owner();
    ~State_Owner();
    State_Owner(const State_Owner&)=delete;
    State_Owner& operator=(const State_Owner&)=delete;
    void Initialize_Candidates();
    void Initialize_Composition();
    void Destroy_Candidates();
    void Destroy_Composition();
    void Shutdown();
private:
    bool candidates_live_=false,composition_live_=false;
};
State_Owner& Shared_State();
State_View Dispatch_View(State_Owner&);
Reading_View Reading_State_View(State_Owner&);
// Legacy UI records are overlapping prefixes of the owned fields. No image lookup.
template<class T,class Field> T* State_Alias(Field& field) {
    if constexpr(!std::is_void_v<T>)static_assert(sizeof(T)<=sizeof(Field));
    return reinterpret_cast<T*>(&field);
}
std::int32_t Initialize_Shared_Candidates();
std::int32_t Initialize_Shared_Composition();
void Destroy_Shared_Candidates();
void Destroy_Shared_Composition();
void Set_Shared_Window(void*);
using Composition_Query=std::int32_t(*)(void*,std::uint32_t,void*,std::uint32_t);
bool Read_Clauses(State_Owner&,void* context,Composition_Query = &Composition_String);
using Reading_Mapping=std::uintptr_t(*)(HKL,std::uint32_t,std::uint8_t&);
void Publish_Composition_Reading(State_Owner&,Reading_Mapping);
void Set_Composition_Cursor(State_Owner&,std::int32_t);
}
