#include "game/modes/manager.hpp"
#include "game/text/font_manager.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group ep: string and holder routines. Original names are unknown for
// all of them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"

namespace leaf_ep {
namespace {

// MSVC std::string layout as the game uses it (the same layout as
// statics::GameString): 16 bytes of inline buffer or a pointer, then the size
// and the capacity. A capacity of 16 or more means the pointer is in use.
struct GameText {
    union {
        char Buffer[16];
        char* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
};
static_assert(sizeof(GameText) == 0x20);
static_assert(offsetof(GameText, Size) == 0x10);
static_assert(offsetof(GameText, Capacity) == 0x18);

// Converts the string to upper case in place. The text is copied (with its
// terminator) into a 1024-byte buffer when its size is below 0x400, upper-cased
// by the CRT routine 0x14077fe18 (_strupr) and assigned back through
// string::assign(ptr, length) with the length found by scanning for the NUL.
// Strings of 0x400 bytes or more are left unchanged.
void Uppercase_String_In_Place(void* self_void) {
    auto* self = static_cast<GameText*>(self_void);
    if (self->Size >= 0x400) {
        return;
    }
    char local[0x400];
    const char* source = self->Capacity >= 16 ? self->Pointer : self->Buffer;
    std::size_t index = 0;
    char c;
    do {
        c = source[index];
        local[index] = c;
        ++index;
    } while (c != '\0');
    foundation::Uppercase(local);
    std::size_t length = 0;
    while (local[length] != '\0') {
        ++length;
    }
    leaf::Assign_String_TA(self_void, reinterpret_cast<const char *>(static_cast<void*>(local)), std::uint64_t{length});
}

// Holder of a font entry: the created handle is stored at +0x10.
struct FontEntryHolder {
    std::uint8_t Unknown00[0x10];
    void* Pointer10;
};
static_assert(offsetof(FontEntryHolder, Pointer10) == 0x10);

// Creates the "Fixedsys" entry in the global manager at 0x140b0a130 (the name
// is passed as a stack std::string) with 9 as the third argument, a zero fourth argument, two zero
// byte arguments on the stack and the float 1.0 (.rdata 0x1407ffaf8) as the
// seventh. Returns whether the call produced a handle. The created handle is
// stored even when it is null.
bool Create_Fixedsys_Entry(void* self_void) {
    auto* self = static_cast<FontEntryHolder*>(self_void);
    // A stack std::string "Fixedsys" (inline buffer: size 8, capacity 15); it
    // never owns heap memory, so the original's tidy afterwards frees nothing.
    GameText name{};
    std::memcpy(name.Buffer, "Fixedsys", 9);
    name.Size = 8;
    name.Capacity = 15;
    void* created = static_cast<void*>(leaf::Find_Or_Load_Font_VS(engine::text::Font_Manager(),
                                        static_cast<void*>(&name), std::uint32_t{9},
                                        std::uint32_t{0}, std::uint8_t{0}, std::uint8_t{0}, 1.0f));
    if(self->Pointer10)engine::text::Release_Font(engine::text::Font_Manager(),self->Pointer10);
    self->Pointer10 = created;
    return created != nullptr;
}

// Clears the text at +0x80 (size zero, first character zero) and exchanges its
// 32 bytes with the text passed in. When the global at 0x140b15418 is set,
// 0x1405f67c0 runs first on the pointer at +0x58 of the second argument. The
// flag at +0xa0 is false while the exchange runs.
struct NameSwapOwner {
    std::uint8_t Unknown00[0x80];
    GameText Name80;
    std::uint8_t Flag_A0;
};
static_assert(offsetof(NameSwapOwner, Name80) == 0x80);
static_assert(offsetof(NameSwapOwner, Flag_A0) == 0xa0);

struct NameSwapOther {
    std::uint8_t Unknown00[0x58];
    void* Pointer58;
};
static_assert(offsetof(NameSwapOther, Pointer58) == 0x58);

void Clear_Name_And_Swap_Text(void* self_void, void* other_void, void* text_void) {
    auto* self = static_cast<NameSwapOwner*>(self_void);
    auto* other = static_cast<NameSwapOther*>(other_void);
    auto* text = static_cast<GameText*>(text_void);
    self->Flag_A0 = 0;
    self->Name80.Size = 0;
    char* first = self->Name80.Capacity >= 16 ? self->Name80.Pointer : self->Name80.Buffer;
    first[0] = '\0';
    if (*engine::modes::Manager_Field<std::uint64_t,0x38>() != 0) {
        leaf::AIDiagnosticsClass_Refresh_Text_OI(other->Pointer58);
    }
    GameText saved = self->Name80;
    self->Name80 = *text;
    *text = saved;
    self->Flag_A0 = 1;
}

}  // namespace

}  // namespace leaf_ep

REIMPL_REPLACE(0x140469200, leaf_ep::Uppercase_String_In_Place);
REIMPL_REPLACE(0x1404766a0, leaf_ep::Create_Fixedsys_Entry);
REIMPL_REPLACE(0x140476600, leaf_ep::Clear_Name_And_Swap_Text);
namespace leaf { void Uppercase_String_In_Place_Entry(void* self) { leaf_ep::Uppercase_String_In_Place(self); } }  // 0x140469200

namespace leaf_ep {bool Initialize_Diagnostics_Font(void* p){return Create_Fixedsys_Entry(p);}}
