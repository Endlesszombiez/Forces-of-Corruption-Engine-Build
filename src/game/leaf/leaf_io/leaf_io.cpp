#include "game/gameobject/reaction_animation.hpp"
#include "game/saves/command_callbacks.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/saves/path_storage.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/notifications.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/editbox.hpp"
#include "game/render/laser_kite.hpp"
#include "game/application/build_version.hpp"
#include "game/input/ime_state.hpp"
#include "game/render/window_state.hpp"
// Leaf group io: 25 small original functions. Most are CRT dynamic initializers
// (global stores, then `lea rcx, [destructor]; jmp atexit`), three are
// callbacks stored in game tables, and the rest are tiny float, pointer and
// flag routines. The original names are unknown; the names here describe what
// each routine does. Constants that live in .rdata are written as literals
// (floats) or copied from the image (text and 16-byte tables); anything in
// writable .data is read at run time.

#include "core/hook.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// Game's atexit (0x140769ee4) returns an int32; CRT initializers return it.
std::int32_t Register_Destructor(std::uintptr_t destructor) {
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(destructor));
}

// ---- CRT initializers that copy two floats (0x1409cf400 / 0x1409cf404 are in
// writable .data, so the values are read at run time) and register an atexit.

// 0x140012120: stores the two data floats at 0x1409cf3ec and 0x1409cf3f0.
std::int32_t Init_Copy_Float_Pair_A() {
    engine::ui::Initialize_Notifications(engine::ui::Notification_Kind::Status);return 0;
}
REIMPL_REPLACE(0x140012120, Init_Copy_Float_Pair_A);

// 0x140012150: stores the two data floats at 0x1409cf37c and 0x1409cf380.
std::int32_t Init_Copy_Float_Pair_B() {
    engine::ui::Initialize_Notifications(engine::ui::Notification_Kind::Chat);return 0;
}
REIMPL_REPLACE(0x140012150, Init_Copy_Float_Pair_B);

// 0x140012460: stores the image addresses of two functions (0x140057600,
// 0x140057850) into the globals 0x140b313d8 and 0x140b313f0 (the original stores
// code addresses; the runtime address of each target is what it keeps).
std::int32_t Init_Store_Two_Function_Pointers() {
    engine::saves::Initialize_Command_Callbacks();
    return Register_Destructor(0x1407e7150);
}
REIMPL_REPLACE(0x140012460, Init_Store_Two_Function_Pointers);

// ---- CRT initializers that construct a global 16-bit buffer with count 1
// (the original calls 0x1401d2180 with rcx = global, edx = 1; its rax is unused).



// 0x140013e40: movss xmm0, [1.0]; divss xmm0, [1024.0]; addss xmm0, xmm0;
// stores the result at 0x140a7bb38. addss x,x is the same as (a / b) + (a / b).
// Pure store; the CRT ignores the result of a void initializer.
void Set_Global_Float_Doubled_Quotient() {engine::ui::Initialize_Edit_Caret_Width();}
REIMPL_REPLACE(0x140013e40, Set_Global_Float_Doubled_Quotient);

// 0x140017230: copies the qword "Recordin" (0x140802720) to 0x140a170d0 and the
// word "gs" (0x140802728) to 0x140a170d8; destructor 0x1407ef060.
std::int32_t Init_Copy_Recordings_Text() {
    return engine::saves::Initialize_Recordings_Path();
}
REIMPL_REPLACE(0x140017230, Init_Copy_Recordings_Text);

// 0x1400178c0: dword 0x140a171f0 = -1; dword 0x140b2b2e0 = 0; qword 0x140b2b2e8
// = 0; destructor 0x1407ef580 (the stores of eax/rax follow the lea in the
// original; they do not change the result).
std::int32_t Init_Reset_Counter_Pair_A() {
    *reinterpret_cast<std::int32_t*>(&audio::SFX_Conversation_Phase()) = -1;
    *audio::SFX_Conversation_Field<std::int32_t,0x0>() = 0;
    *audio::SFX_Conversation_Field<std::uint64_t,0x8>() = 0;
    // The owned SFX conversation performs its own static cleanup.
    return 0;
}
REIMPL_REPLACE(0x1400178c0, Init_Reset_Counter_Pair_A);

// 0x140017910: dword 0x140a17250 = -1; dword 0x140b2b398 = 0; qword 0x140b2b3a0
// = 0; destructor 0x1407ef6a0.
std::int32_t Init_Reset_Counter_Pair_B() {
    *reinterpret_cast<std::int32_t*>(&audio::Speech_Conversation_Phase()) = -1;
    *audio::Speech_Conversation_Field<std::int32_t,0x0>() = 0;
    *audio::Speech_Conversation_Field<std::uint64_t,0x8>() = 0;
    // The shared speech owner performs conversation exit cleanup.
    return 0;
}
REIMPL_REPLACE(0x140017910, Init_Reset_Counter_Pair_B);

// 0x14001b860: movss xmm0, [1.0]; divss xmm0, [30.0]; mulss xmm0, [12.0];
// movss [0x140b39930], xmm0. Operation order is (1.0 / 30.0) * 12.0.
void Set_Global_Float_Scaled_Ratio() {
    gameobject::Reaction_Animation_Blend() = gameobject::Reaction_Blend_Time;
}
REIMPL_REPLACE(0x14001b860, Set_Global_Float_Scaled_Ratio);

// 0x14001d7e0: three 16-byte .rdata constants copied into .data: 0x1408fca40 to
// 0x140b3cc50, 0x1408fca50 to 0x140b3cc60, 0x1408fca60 to 0x140b3cc70. Only the
// sources' contents matter (the original is three movaps/movups pairs).
void Copy_Three_Constant_Vectors() {
    engine::graphics::Reset_Laser_Beam_UV();
}
REIMPL_REPLACE(0x14001d7e0, Copy_Three_Constant_Vectors);

// 0x14001d820: two 16-byte .rdata constants copied into .data: 0x1408fcb60 to
// 0x140b3cca8 and 0x1408fcb70 to 0x140b3ccb8.
void Copy_Two_Constant_Vectors() {
    engine::graphics::Reset_Laser_Kite_UV();
}
REIMPL_REPLACE(0x14001d820, Copy_Two_Constant_Vectors);

// 0x14001e760: default constructor of a std::wstring in place (small buffer,
// size 0, capacity 7): mov [rcx+0x18], 7; mov [rcx], 0; mov [rcx+0x10], 0;
// returns this. The original is an element constructor passed as a pointer in
// FUN_1401fb600.
void* Construct_Empty_WString(void* self) {
    auto* text = static_cast<game_stl::WString*>(self);
    text->Capacity = 7;
    text->Pointer = nullptr;  // zeroes the first qword of the small buffer
    text->Size = 0;
    return self;
}
REIMPL_REPLACE(0x14001e760, Construct_Empty_WString);

// ---- Callbacks ----------------------------------------------------------

// Object whose +0x160 qword is compared with the qword at the key pointer; the
// dword at +0x254 is set to 2 when they are equal.
struct KeyedStateObject {
    std::uint8_t Pad_0[0x160];
    std::uint64_t Key_160;
    std::uint8_t Pad_168[0x254 - 0x168];
    std::int32_t State_254;
};
static_assert(offsetof(KeyedStateObject, Key_160) == 0x160);
static_assert(offsetof(KeyedStateObject, State_254) == 0x254);

// 0x140072550: callback stored at +0x18 of a 0x20-byte entry in FUN_14006ca10
// (the entry's back pointer at +0x10 is the owner). rax holds the qword loaded
// from the key on both paths, so it is returned.

// 0x140107ed0: sets the byte at 0x140a12221 to 1; when the byte at 0x140a62320
// was non-zero before, resets the text object at 0x140b27f60 (the original tail
// jumps to Reset_Text_And_Flags with rcx = that object). Callback: its address
// is stored in a stack slot and passed by pointer to registration call
// 0x140046fc0 in FUN_14004b250.
void Set_Flag_Reset_Text_Object() {
    const bool was_set = *reimpl::at<std::uint8_t>(0x140a62320) != 0;
    audio::Speech_Completion_Flag() = 1;
    if (was_set) leaf::Reset_Text_And_Flags_Entry(engine::ui::Command_Bar_At<void,0x140b27f60>());
}
REIMPL_REPLACE(0x140107ed0, Set_Flag_Reset_Text_Object);

// 0x140181bb0: when the object pointer at 0x140a6fde0 is non-null, stores the
// float argument at +0x34 of it (tail jump into Set_Float_Field<0x34>). Found
// no reference in the image (reached only through a table or dead code).

// 0x14021d7a0 and 0x14021d7c0: call leaf::Init_Version_String_Globals, then
// return the dword that the pointer at 0x140a7e0d8 (resp. 0x140a7e0e0) points to.
// mov eax, [rax] is zero-extended, so the result is uint32. No direct caller
// found in the image.
std::uint32_t Read_Version_Dword_A() {
    return engine::build::Current().Major();
}
REIMPL_REPLACE(0x14021d7a0, Read_Version_Dword_A);

std::uint32_t Read_Version_Dword_B() {
    return engine::build::Current().Minor();
}
REIMPL_REPLACE(0x14021d7c0, Read_Version_Dword_B);

// 0x140245a50: the first argument (rcx) is not read. When the second argument
// is non-null, returns null (xor eax, eax); when it is null, returns the address
// of the image constant at 0x1407ff8a8. Callback stored with lea rax in a
// stack table built in FUN_1402457f0 (that table is passed to 0x1407cead0).

// ---- Callbacks that write to the double output at r8 -------------------

struct PropertyHolder {
    std::uint8_t Pad_0[0x84];
    std::int32_t Int_84;
};
static_assert(offsetof(PropertyHolder, Int_84) == 0x84);

struct PropertyObject {
    std::uint8_t Pad_0[0x98];
    PropertyHolder* Holder_98;
};
static_assert(offsetof(PropertyObject, Holder_98) == 0x98);

// 0x1406e09a0: stored (lea rax) at +0x88 of a 0xb0-byte object built in
// FUN_1406e09c0. Converts the int32 at Holder->+0x84 to double (cvtdq2pd, exact),
// stores it to *out and returns true (mov al, 1). rdx is not read.
bool Get_Int_Field_As_Double(void* self, std::uintptr_t /*rdx: not read*/, double* out) {
    auto* object = static_cast<PropertyObject*>(self);
    *out = static_cast<double>(object->Holder_98->Int_84);
    return true;
}
REIMPL_REPLACE(0x1406e09a0, Get_Int_Field_As_Double);

// 0x1406e1f00: stored with lea in FUN_1406e2170 (a getter-like callback). Writes
// the int32 global at 0x140a2a4d8 (writable .data, read at run time) as a double
// to *out and returns true. rcx and rdx are not read.
bool Get_Global_Int_As_Double(void* /*rcx: not read*/, void* /*rdx: not read*/, double* out) {
    *out = static_cast<double>(engine::story::Dialog_Records_State().Count);
    return true;
}
REIMPL_REPLACE(0x1406e1f00, Get_Global_Int_As_Double);

// ---- Callbacks that set a byte flag at +0x660 of a target --------------

struct FlagTarget {
    std::uint8_t Pad_0[0x660];
    std::uint8_t Flag_660;
};
static_assert(offsetof(FlagTarget, Flag_660) == 0x660);

struct FlagHolder {
    std::uint8_t Pad_0[0x38];
    FlagTarget* Target_38;
};
static_assert(offsetof(FlagHolder, Target_38) == 0x38);

// 0x1407243a0: stores 1 at +0x660 of the target at +0x38 (when non-null) and
// returns 0. Callback passed on the stack to 0x140249c20 in FUN_140724120 (the
// 0x48-byte object built there keeps the holder at +0x38).
} // namespace

std::uint32_t Set_Holder_Flag_660_True(void* self) {
    auto* holder = static_cast<FlagHolder*>(self);
    if (holder->Target_38 != nullptr) holder->Target_38->Flag_660 = 1;
    return 0;
}
REIMPL_REPLACE(0x1407243a0, Set_Holder_Flag_660_True);

// 0x1407247a0: stores 0 at +0x660 of the target at +0x38 (when non-null) and
// returns 0. Callback passed on the stack to 0x140249c20 in FUN_140724120 (the
// 0x48-byte object built there keeps the holder at +0x38).
std::uint32_t Set_Holder_Flag_660_False(void* self) {
    auto* holder = static_cast<FlagHolder*>(self);
    if (holder->Target_38 != nullptr) holder->Target_38->Flag_660 = 0;
    return 0;
}
REIMPL_REPLACE(0x1407247a0, Set_Holder_Flag_660_False);

namespace {

}  // namespace

namespace leaf { void* Construct_Empty_WString_IO(void* self) { return ::Construct_Empty_WString(self); } }
namespace leaf {void Speech_Finished_IO(void*){Set_Flag_Reset_Text_Object();}}
namespace leaf {bool Player_Property_As_Double_IO(void* p,void* in,double* out){return ::Get_Int_Field_As_Double(p,reinterpret_cast<std::uintptr_t>(in),out);}}
namespace leaf { bool Game_Global_Count_IO(void* p,void* in,double* out) { return ::Get_Global_Int_As_Double(p,in,out); } }
