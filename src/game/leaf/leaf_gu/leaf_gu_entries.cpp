#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
// Leaf group gu: three list scans over named entries. Original names are unknown
// for all three; the names describe what each routine does. Each list node holds
// a game string (GameString) and a 32-bit id after it. The routines copy each
// entry, test its id against an inclusive upper bound and an exclusive lower
// bound, and resolve the first match through a routine keyed by a global.

#include "core/hook.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
namespace {

// Entry copy: the game string (0x20 bytes) followed by the id at +0x20.
struct Named_Entry {
    statics::GameString Name_0;
    std::int32_t Id_20;
};
static_assert(sizeof(Named_Entry) == 0x28);
static_assert(offsetof(Named_Entry, Id_20) == 0x20);

// List node; the entry lives at +0x10 (the list's sentinel is also a node).
struct Named_Entry_Node {
    Named_Entry_Node* Next_0;
    Named_Entry_Node* Prev_8;
    Named_Entry Entry_10;
};
static_assert(offsetof(Named_Entry_Node, Entry_10) == 0x10);

// The three owners differ only in where the sentinel pointer (Head) and the
// enabled flag (Enabled, a qword that must be non-zero) sit.
struct Named_List_Owner_A {
    std::uint8_t Pad_0[0x88];
    Named_Entry_Node* Head;
    std::uint64_t Enabled;
};
static_assert(offsetof(Named_List_Owner_A, Head) == 0x88);
static_assert(offsetof(Named_List_Owner_A, Enabled) == 0x90);

struct Named_List_Owner_B {
    std::uint8_t Pad_0[0x68];
    Named_Entry_Node* Head;
    std::uint64_t Enabled;
};
static_assert(offsetof(Named_List_Owner_B, Head) == 0x68);
static_assert(offsetof(Named_List_Owner_B, Enabled) == 0x70);

struct Named_List_Owner_C {
    std::uint8_t Pad_0[0x78];
    Named_Entry_Node* Head;
    std::uint64_t Enabled;
};
static_assert(offsetof(Named_List_Owner_C, Head) == 0x78);
static_assert(offsetof(Named_List_Owner_C, Enabled) == 0x80);

// Shared body. upper is the original's edx (inclusive), lower its r8d
// (exclusive). The original returns 0 when either bound is negative, when the
// enabled flag is zero, or when the list is empty. Each entry is copied with
// the game's string copy (0x1405db3f0) and its temporary string is released
// with the game's allocator after the test. On a match the resolver runs on
// the temporary copy before the release; the result is returned.
template <class Owner, std::uintptr_t Resolver, std::uintptr_t Global, bool ExtraFlag>
std::uint64_t Resolve_First_Entry_In_Id_Range(void* self, std::int32_t upper, std::int32_t lower) {
    if (upper < 0 || lower < 0) {
        return 0;
    }
    auto* owner = static_cast<Owner*>(self);
    if (owner->Enabled == 0) {
        return 0;
    }
    Named_Entry_Node* head = owner->Head;
    Named_Entry_Node* node = head->Next_0;
    if (node == head) {
        return 0;
    }
    do {
        Named_Entry entry;
        leaf::Copy_String_Tag_Entry(&entry, &node->Entry_10);
        if (entry.Id_20 >= 0 && lower < entry.Id_20 && entry.Id_20 <= upper) {
            std::uint64_t result;
            if constexpr (Resolver == 0x1402d4750) {
                result = reinterpret_cast<std::uint64_t>(leaf::Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void>(), &entry));
            } else if constexpr (Resolver == 0x1402d1e50) {
                result = reinterpret_cast<std::uint64_t>(audio::Find_Music_Event(audio::Music_Database(), *reinterpret_cast<const game_stl::String*>(&entry.Name_0)));
            } else if constexpr (Resolver == 0x140320a50) {
                result=reinterpret_cast<std::uint64_t>(audio::Find_Speech_Event(audio::Speech_Database(),*reinterpret_cast<const game_stl::String*>(&entry.Name_0)));
            } else if constexpr (ExtraFlag) {
                result = reimpl::call<std::uint64_t>(Resolver, reimpl::at<void>(Global), &entry,
                                                     std::uint8_t{1});
            } else {
                result = reimpl::call<std::uint64_t>(Resolver, reimpl::at<void>(Global), &entry);
            }
            statics::Tidy_Game_String(&entry.Name_0);
            return result;
        }
        statics::Tidy_Game_String(&entry.Name_0);
        node = node->Next_0;
    } while (node != owner->Head);
    return 0;
}

}  // namespace

// ---- 0x1405dbc40 -----------------------------------------------------------
// Original name unknown. Owner list at +0x88 (flag at +0x90). Resolver:
// 0x1402d1e50 on the global at 0x140b27dc0.
std::uint64_t Resolve_First_Entry_In_Id_Range_A(void* self, std::int32_t upper, std::int32_t lower) {
    return Resolve_First_Entry_In_Id_Range<Named_List_Owner_A, 0x1402d1e50, 0x140b27dc0, false>(
        self, upper, lower);
}
REIMPL_REPLACE(0x1405dbc40, Resolve_First_Entry_In_Id_Range_A);

// ---- 0x1405dbd60 -----------------------------------------------------------
// Original name unknown. Owner list at +0x68 (flag at +0x70). Resolver:
// 0x1402d4750 on the global at 0x140b27e60.
std::uint64_t Resolve_First_Entry_In_Id_Range_B(void* self, std::int32_t upper, std::int32_t lower) {
    return Resolve_First_Entry_In_Id_Range<Named_List_Owner_B, 0x1402d4750, 0, false>(
        self, upper, lower);
}
REIMPL_REPLACE(0x1405dbd60, Resolve_First_Entry_In_Id_Range_B);

// ---- 0x1405dbe70 -----------------------------------------------------------
// Original name unknown. Owner list at +0x78 (flag at +0x80). Resolver:
// 0x140320a50 on the global at 0x140b2b300 with a third argument of 1 (r8b).
std::uint64_t Resolve_First_Entry_In_Id_Range_C(void* self, std::int32_t upper, std::int32_t lower) {
    return Resolve_First_Entry_In_Id_Range<Named_List_Owner_C, 0x140320a50, 0x140b2b300, true>(
        self, upper, lower);
}
REIMPL_REPLACE(0x1405dbe70, Resolve_First_Entry_In_Id_Range_C);

}  // namespace leaf
