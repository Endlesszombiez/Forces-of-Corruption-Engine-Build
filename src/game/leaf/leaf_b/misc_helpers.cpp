// Small helpers recovered from leaf group b. Original names are unknown unless
// noted.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"

namespace {

// Object with a flag byte at +0x30 (original class name unknown).
struct FlagHolder {
    std::uint8_t Pad[0x30];
    std::uint8_t Flags;  // +0x30; bit 0 is the bit this group writes
};
static_assert(offsetof(FlagHolder, Flags) == 0x30);

// Owner of a FlagHolder at +0x48 and a second object at +0x68 (names unknown).
struct FlagSetOwner {
    std::uint8_t Pad0[0x48];
    FlagHolder* Holder;  // +0x48
    std::uint8_t Pad1[0x68 - 0x50];
    void* Other;         // +0x68
};
static_assert(offsetof(FlagSetOwner, Holder) == 0x48);
static_assert(offsetof(FlagSetOwner, Other) == 0x68);

// Owner of a 32-bit table at +0x370 (original class name unknown).
struct FlagTableOwner {
    std::uint8_t Pad[0x370];
    std::int32_t* Flags;  // +0x370
};
static_assert(offsetof(FlagTableOwner, Flags) == 0x370);

// Object whose int index at +0x4c selects a table row (original name unknown).
struct IndexedObject {
    std::uint8_t Pad[0x4c];
    std::int32_t Index;  // +0x4c
};
static_assert(offsetof(IndexedObject, Index) == 0x4c);

// Owner of a child array at +0x48 with its count at +0x50 (original name unknown).
struct ChildListOwner {
    std::uint8_t Pad[0x48];
    void** Children;         // +0x48
    std::int32_t ChildCount; // +0x50
};
static_assert(offsetof(ChildListOwner, Children) == 0x48);
static_assert(offsetof(ChildListOwner, ChildCount) == 0x50);

}  // namespace

// Wraps an angle in degrees into [-180, 180). The result is returned in xmm0.
float Wrap_Degrees_180(float angle) {
    while (angle > 180.0f) {
        angle -= 360.0f;
    }
    while (angle <= -180.0f) {
        angle += 360.0f;
    }
    return angle;
}
REIMPL_REPLACE(0x14020b6d0, Wrap_Degrees_180);

// Rounds half away from zero. NaN takes the negative branch, as the original's
// unordered comiss does.
std::int32_t leaf::Round_Float_To_Int(float value) {
    if (0.0f <= value) {
        return static_cast<int>(value + 0.5f);
    }
    return static_cast<int>(value - 0.5f);
}
REIMPL_REPLACE(0x14022f9c0, leaf::Round_Float_To_Int);

// Appends a message to _warn_message_popup.txt and then a newline, through
// the game's printf-style debug file writer 0x140214a70(file, format, ...).
// The text is the format; the original leaves r8/r9 untouched, so callers'
// first two varargs reach the writer: they are passed through here.
void leaf::Log_Warn_Message_Popup(const char* text, std::uint64_t arg1, std::uint64_t arg2) {
    const char* file = "_warn_message_popup.txt";  // "_warn_message_popup.txt"
    leaf::Log_To_File_TZ(file, text, arg1, arg2);
    leaf::Log_To_File_TZ(file, "\012");  // newline string
}
REIMPL_REPLACE(0x1402149d0, leaf::Log_Warn_Message_Popup);

// Sets bit 0 of the Holder's flag byte to `flag`, and calls 0x14012fba0 on the
// Other object with the inverted flag. The original tail-jumps to 0x14012fba0.
void leaf::Set_Flag_Pair(void* owner_object, std::uint8_t flag) {
    auto* owner = static_cast<FlagSetOwner*>(owner_object);
    FlagHolder* holder = owner->Holder;
    if (holder != nullptr) {
        holder->Flags = static_cast<std::uint8_t>((holder->Flags & 0xfe) | flag);
    }
    void* other = owner->Other;
    if (other != nullptr) {
        leaf::Set_Byte_2c_Unless_Owner_Thread(other, static_cast<std::uint8_t>(flag ^ 1));
    }
}
REIMPL_REPLACE(0x140264c80, leaf::Set_Flag_Pair);

// True when the table entry at `index` is zero. An index of -1 is never clear.
bool leaf::Flag_Table_Is_Clear(void* owner_object, std::int32_t index) {
    auto* owner = static_cast<FlagTableOwner*>(owner_object);
    if (index == -1) {
        return false;
    }
    return owner->Flags[index] == 0;
}
REIMPL_REPLACE(0x1402823c0, leaf::Flag_Table_Is_Clear);

// True when the table entry at the object's index is zero.
// Returns the first child whose id matches, or null. The id is read through
// virtual slot 28 (vtable +0xe0) of each child. That slot takes no arguments and
// returns int, as the disassembly shows. The child's class is unknown, so the
// vtable is read directly with the same slot.
void* Find_Child_By_Id(ChildListOwner* owner, std::int32_t id) {
    for (std::int32_t i = 0; i < owner->ChildCount; ++i) {
        void* child = owner->Children[i];
        void** vtable = *reinterpret_cast<void***>(child);
        auto get_id = reinterpret_cast<std::int32_t (*)(void*)>(vtable[28]);
        if (get_id(child) == id) {
            return owner->Children[i];
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14028a950, Find_Child_By_Id);

// Untyped entry point for other groups (leaf_api.hpp).
void* leaf::Find_Child_By_Id(void* owner, std::int32_t id) {
    return ::Find_Child_By_Id(static_cast<ChildListOwner*>(owner), id);
}
