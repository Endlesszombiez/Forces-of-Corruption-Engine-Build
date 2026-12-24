#include "game/story/queued_events.hpp"
#include "game/ui/command_bar_runtime.hpp"
// Leaf group fi: story event posting, object-list forwarding and text events.
// Original names are unknown for all of them; the names describe what each
// routine does.

#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"

namespace leaf_ea {
// 0x14052ef70 (leaf_ea_objects.cpp): sets the flag byte of the object named by text.
void Set_Flag4F_By_Name(void* self, const char* text, std::uint8_t value);
}  // namespace leaf_ea

namespace leaf_fi {
namespace {

// MSVC std::string layout (x64): the inline buffer or the heap pointer at +0,
// the size at +0x10 and the capacity at +0x18.
struct StringLayout {
    union {
        char Inline_00[16];
        char* Heap_00;
    };
    std::size_t Size_10;
    std::size_t Capacity_18;
};
static_assert(sizeof(StringLayout) == 0x20);
static_assert(offsetof(StringLayout, Size_10) == 0x10);
static_assert(offsetof(StringLayout, Capacity_18) == 0x18);

// Text pointer of a string: the inline buffer when the capacity is below 16,
// the heap pointer otherwise (the original's `cmp cap, 0x10` test).
const char* String_Chars(const StringLayout* text) {
    return text->Capacity_18 < 0x10 ? text->Inline_00 : text->Heap_00;
}

// 0x14032e5f0: queues a story event as (this, type, arg3, arg4, arg5). Type
// 0x1e copies arg4 as a string; other types keep the pointer, so the caller's
// buffer must outlive the event.
// Returns 0x14032e5f0's rax: the posting routines leave it as their result
// (review fix; their null paths leave the caller's rax, 0 here).
std::uint64_t Post_Event(void* self, std::int32_t type, std::uintptr_t arg3, const void* arg4, std::uintptr_t arg5) {
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, type, reinterpret_cast<void *>(arg3), const_cast<void *>(arg4), reinterpret_cast<void *>(arg5));  // void (its rax is a log call's leftover)
    return 0;
}

// Listed objects are the values of a foundation::IdentityMap at +0x60 of the
// owner: the map's sentinel is at +0x08 (the original reads it at +0x68) and
// each node's value at +0x18 is an object pointer. Clearing the map is
// 0x1400db9f0 (foundation::clear_identity_map).
struct ListedObjectOwner {
    std::uint8_t Unknown00[0x60];
    foundation::IdentityMap Map_60;
};
static_assert(offsetof(ListedObjectOwner, Map_60) == 0x60);

// Visits each listed object in list order: first node after the sentinel, stop
// when the walk returns to the sentinel (the original's do/while on +0x68).
template <class Fn>
void For_Each_Listed_Object(void* self, Fn visit) {
    auto* map = &static_cast<ListedObjectOwner*>(self)->Map_60;
    for (foundation::IdentityNode* node = map->sentinel->next; node != map->sentinel; node = node->next) {
        visit(reinterpret_cast<void*>(node->value));
    }
}

// Planet objects keep their name in a sub-object at +0x298; the name string is
// at +0xf8 of that sub-object.
struct PlanetNameSub {
    std::uint8_t Unknown00[0xf8];
    StringLayout Name_F8;
};
static_assert(offsetof(PlanetNameSub, Name_F8) == 0xf8);

struct PlanetObject {
    std::uint8_t Unknown00[0x298];
    PlanetNameSub* Sub_298;
};
static_assert(offsetof(PlanetObject, Sub_298) == 0x298);

// ---- 0x1403268f0 -----------------------------------------------------------
// Original name unknown. Posts event 0x38 whose text is the std::string argument
// (its text pointer, not a copy).
std::uint64_t Post_Event_38_Text(void* self, const StringLayout* text) {
    return Post_Event(self, 0x38, 0, String_Chars(text), 0);
}

// ---- 0x140326e80 / 0x140327c30 ---------------------------------------------
// Original names unknown. For a non-null planet, copies its name into a
// temporary std::string and posts event 0x3c (0x39 for the second) with the
// copy's text pointer. The copy is destroyed when the routine returns, so the
// event keeps a dead pointer unless it copies the text (only 0x1e does); the
// original behaves the same way.
void Post_Planet_Name_Event(void* self, PlanetObject* planet, std::int32_t type) {
    if (planet == nullptr) {
        return;
    }
    // The copy is made and freed by the game (0x14001e680, game allocator),
    // not by a DLL std::string (review fix).
    statics::GameString copy{};
    leaf::Copy_String_Construct(&copy, &planet->Sub_298->Name_F8);
    Post_Event(self, type, 0, copy.c_str(), 0);
    statics::Tidy_Game_String(&copy);
}

void Post_Event_3C_Planet_Name(void* self, void* planet) {
    Post_Planet_Name_Event(self, static_cast<PlanetObject*>(planet), 0x3c);
}

void Post_Event_39_Planet_Name(void* self, void* planet) {
    Post_Planet_Name_Event(self, static_cast<PlanetObject*>(planet), 0x39);
}

// ---- 0x140327170 -----------------------------------------------------------
// Original name unknown. Calls leaf_ea::Set_Flag4F_By_Name (0x14052ef70) for
// every listed object, passing the text pointer and the flag byte through.
void Set_Flag4F_For_Each_Listed(void* self, const char* text, std::uint8_t flag) {
    For_Each_Listed_Object(self, [&](void* object) { leaf_ea::Set_Flag4F_By_Name(object, text, flag); });
}

// ---- 0x14032aa00 -----------------------------------------------------------
// Original name unknown. Forwards its qword argument to 0x14052fa90 for every
// listed object.
// 0x14032e960 (added in review; callee now exported). Original name unknown.
// Calls 0x140530770 (object, text) for every listed object; the list end is
// read again on every step.
void Lookup_On_Listed_Objects(void* self, const char* text) {
    For_Each_Listed_Object(self, [&](void* object) { static_cast<void>(leaf::Lookup_Then_Call_Zero_Args(object, text)); });
}

// rax is the last 0x14052fa90 result, or the list sentinel when the list is
// empty (a caller tail-jumps here; review fix).
std::uint64_t Forward_Arg_To_Listed_Objects_52fa90(void* self, std::uintptr_t arg) {
    auto result = reinterpret_cast<std::uint64_t>(static_cast<ListedObjectOwner*>(self)->Map_60.sentinel);
    For_Each_Listed_Object(self, [&](void* object) { result = static_cast<std::uint64_t>(leaf::Reload_Matching_Script_AAJ(object, reinterpret_cast<const void*>(arg))); });
    return result;
}

// ---- 0x14032ae50 -----------------------------------------------------------
// Original name unknown. Forwards two qword arguments to 0x14052fba0 for every
// listed object.
void Forward_Two_Args_To_Listed_Objects(void* self, std::uintptr_t first, std::uintptr_t second) {
    For_Each_Listed_Object(self, [&](void* object) { leaf::StorySubPlot_Replace_Event_Parameter_NM(object, reinterpret_cast<void*>(first), reinterpret_cast<void*>(second)); });
}

// ---- 0x14032acc0 -----------------------------------------------------------
// Original name unknown. For each listed object that is not null, calls its
// vtable slot 0 with flag 1 (the deleting destructor), then clears the map with
// clear_identity_map (a tail call in the original).
void Destroy_Listed_Objects(void* self) {
    For_Each_Listed_Object(self, [](void* object) {
        if (object != nullptr) {
            void** vtable = *static_cast<void***>(object);
            reinterpret_cast<void (*)(void*, std::int32_t)>(vtable[0])(object, 1);
        }
    });
    foundation::clear_identity_map(&static_cast<ListedObjectOwner*>(self)->Map_60);
}

// ---- 0x14032a310 -----------------------------------------------------------
// Original name unknown. Posts event 0x2d with two object pointers when both are
// non-null.
std::uint64_t Post_Event_2D_Two_Objects(void* self, void* first, void* second) {
    if (first != nullptr && second != nullptr) {
        return Post_Event(self, 0x2d, 0, first, reinterpret_cast<std::uintptr_t>(second));
    }
    return 0;
}

// ---- 0x140327cd0 / 0x1403286f0 ---------------------------------------------
// Original names unknown. Post event 0x37 (0x33 for the second) with the object
// pointer for a non-null object.
std::uint64_t Post_Event_37_Object(void* self, void* object) {
    if (object != nullptr) {
        return Post_Event(self, 0x37, 0, object, 0);
    }
    return 0;
}

std::uint64_t Post_Event_33_Object(void* self, void* object) {
    if (object != nullptr) {
        return Post_Event(self, 0x33, 0, object, 0);
    }
    return 0;
}

// ---- 0x14032a7a0 -----------------------------------------------------------
// Original name unknown. Logs "STORY EVENT - Planet %s destroyed" with the
// planet's name, posts event 0x17 with the planet, then calls 0x14052fa40 for
// every listed object with the address of the planet's name string.
void Planet_Destroyed_Event(void* self, void* planet_void) {
    auto* planet = static_cast<PlanetObject*>(planet_void);
    const StringLayout& name = planet->Sub_298->Name_F8;
    leaf::Log_Format_JL("STORY EVENT - Planet %s destroyed\015\012", String_Chars(&name));
    Post_Event(self, 0x17, 0, planet, 0);
    // The original reads the sub-object pointer again after the event.
    const void* name_address = &planet->Sub_298->Name_F8;
    For_Each_Listed_Object(self, [&](void* object) { leaf::Notify_Planet_Listeners_RA(object, const_cast<void*>(name_address)); });
}

// ---- 0x14032b330 -----------------------------------------------------------
// Original name unknown. For a non-null object: logs "STORY - Player/AI
// retreated" (the object is still in rdx for the log call) and posts event 0x15.
std::uint64_t Post_Event_15_Retreat(void* self, void* object) {
    if (object == nullptr) {
        return 0;
    }
    leaf::Log_Format_JL("STORY - Player/AI retreated\015\012", object);
    return Post_Event(self, 0x15, 0, object, 0);
}

// ---- 0x14032e7a0 -----------------------------------------------------------
// Original name unknown. Posts event 0x35 with the object, and the qword at +0x68
// of the source object as arg5, when both pointers are non-null.
struct SourceWithValue68 {
    std::uint8_t Unknown00[0x68];
    std::uintptr_t Value_68;
};
static_assert(offsetof(SourceWithValue68, Value_68) == 0x68);

std::uint64_t Post_Event_35_Object_Value68(void* self, void* object, void* source) {
    if (object == nullptr || source == nullptr) {
        return 0;
    }
    return Post_Event(self, 0x35, 0, object, static_cast<SourceWithValue68*>(source)->Value_68);
}

// ---- 0x14032e8c0 -----------------------------------------------------------
// Original name unknown. Logs "STORY - TECH LEVEL %d", then posts event 0x0a
// with arg3 and a pointer to a copy of the level (the original points at the
// int parameter's home slot; the native queue now owns a typed copy).
std::uint64_t Post_Event_0A_Tech_Level(void* self, std::int32_t level, std::uintptr_t arg3) {
    leaf::Log_Format_JL("STORY - TECH LEVEL %d\015\012", level, arg3);
    std::int32_t level_value = level;
    return Post_Event(self, 0x0a, arg3, &level_value, 0);
}

// ---- 0x14032ed60 -----------------------------------------------------------
// Original name unknown. Logs the tutorial load, copies the trigger name
// "Continue_Tutorial" into a local 256-byte buffer, logs it, and posts event
// 0x21 with the buffer pointer (not copied, so it dangles after return, as in
// the original).
std::uint64_t Load_Next_Tutorial(void* self) {
    leaf::Log_Format_JL("STORY EVENT - Load next tutorial\015\012");
    const char* trigger = reimpl::at<const char>(0x14085e348);
    char buffer[256];
    std::size_t index = 0;
    char c = 0;
    do {
        c = trigger[index];
        buffer[index] = c;
        ++index;
    } while (c != '\0');
    leaf::Log_Format_JL("TUTORIAL - Generic string based trigger - %s\015\012", trigger);
    return Post_Event(self, 0x21, 0, buffer, 0);
}

// ---- 0x14032f270 -----------------------------------------------------------
// Original name unknown. For a non-null speech name: copies it into a local
// 256-byte buffer (no length bound, as the original), logs "- Speech done - %s",
// posts event 0x1e (which copies the text), formats "TEXT_SPEECH_%s" into a
// 128-byte key buffer and calls 0x1402ff290 with the text manager global and
// that key.
// Returns 0x1402ff290's rax (a caller tail-jumps here; review fix).
std::uint64_t Speech_Done_Event(void* self, const char* speech) {
    if (speech == nullptr) {
        return 0;
    }
    char text[256];
    std::size_t index = 0;
    char c = 0;
    do {
        c = speech[index];
        text[index] = c;
        ++index;
    } while (c != '\0');
    leaf::Story_Log_Printf_NL("- Speech done - %s\015\012", speech);
    Post_Event(self, 0x1e, 0, text, 0);
    char key[128];
    leaf::Format_Narrow_Unbounded_Flagged_IY(key, "TEXT_SPEECH_%s", speech);
    leaf::Remove_Named_Text_VT(engine::ui::Command_Bar_At<void,0x140b27f60>(), key);
    return 0;  // void tail callee
}

}  // namespace
}  // namespace leaf_fi

REIMPL_REPLACE(0x1403268f0, leaf_fi::Post_Event_38_Text);
REIMPL_REPLACE(0x140326e80, leaf_fi::Post_Event_3C_Planet_Name);
REIMPL_REPLACE(0x140327170, leaf_fi::Set_Flag4F_For_Each_Listed);
REIMPL_REPLACE(0x140327c30, leaf_fi::Post_Event_39_Planet_Name);
REIMPL_REPLACE(0x140327cd0, leaf_fi::Post_Event_37_Object);
REIMPL_REPLACE(0x1403286f0, leaf_fi::Post_Event_33_Object);
REIMPL_REPLACE(0x14032a310, leaf_fi::Post_Event_2D_Two_Objects);
REIMPL_REPLACE(0x14032a7a0, leaf_fi::Planet_Destroyed_Event);
REIMPL_REPLACE(0x14032aa00, leaf_fi::Forward_Arg_To_Listed_Objects_52fa90);
REIMPL_REPLACE(0x14032acc0, leaf_fi::Destroy_Listed_Objects);
REIMPL_REPLACE(0x14032ae50, leaf_fi::Forward_Two_Args_To_Listed_Objects);
REIMPL_REPLACE(0x14032b330, leaf_fi::Post_Event_15_Retreat);
REIMPL_REPLACE(0x14032e7a0, leaf_fi::Post_Event_35_Object_Value68);
REIMPL_REPLACE(0x14032e8c0, leaf_fi::Post_Event_0A_Tech_Level);
REIMPL_REPLACE(0x14032ed60, leaf_fi::Load_Next_Tutorial);
REIMPL_REPLACE(0x14032f270, leaf_fi::Speech_Done_Event);
REIMPL_REPLACE(0x14032e960, leaf_fi::Lookup_On_Listed_Objects);

namespace leaf {
void Destroy_Listed_Story_Objects_FI(void* self) {
    leaf_fi::Destroy_Listed_Objects(self);
}
void Post_Technology_Story_Event_FI(void* self,std::int32_t level,void* player) {
    leaf_fi::Post_Event_0A_Tech_Level(self,level,reinterpret_cast<std::uintptr_t>(player));
}
}
