// Leaf group fx: story-event posters. Original names are unknown; the names
#include "game/leaf/leaf_fx/leaf_api_fx.hpp"
// describe what each routine posts. The strings are game strings (MSVC
// std::string layout), copied with the game's copy constructor and released
// with statics::Tidy_Game_String.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"

namespace leaf_fx {
namespace {

// Object at +0xf8 of the holder pointed to by the source's +0x298 field.
struct Story_Name_Holder {
    std::uint8_t Pad_0[0xf8];
    statics::GameString Name_f8;
};
static_assert(offsetof(Story_Name_Holder, Name_f8) == 0xf8);

// Node of the chain headed at the source's +0x2b0 field; next link at +0x2b0.
struct Story_Chain_Node {
    std::uint8_t Pad_0[0x2b0];
    Story_Chain_Node* Next_2b0;
    std::uint8_t Pad_2b8[0x335 - 0x2b8];
    std::uint8_t Flag_335;
};
static_assert(offsetof(Story_Chain_Node, Next_2b0) == 0x2b0);
static_assert(offsetof(Story_Chain_Node, Flag_335) == 0x335);

// Source object of the story posters (the second argument).
struct Story_Source {
    std::uint8_t Pad_0[0x58];
    std::int32_t Index_58;
    std::uint8_t Pad_5c[0x298 - 0x5c];
    Story_Name_Holder* Holder_298;
    std::uint8_t Pad_2a0[0x2b0 - 0x2a0];
    Story_Chain_Node* Chain_2b0;
};
static_assert(offsetof(Story_Source, Index_58) == 0x58);
static_assert(offsetof(Story_Source, Holder_298) == 0x298);
static_assert(offsetof(Story_Source, Chain_2b0) == 0x2b0);

struct Story_Name_Guard {
    statics::GameString* Name;
    ~Story_Name_Guard() { statics::Tidy_Game_String(Name); }
};

// ---- 0x140326c00 -----------------------------------------------------------
// Original name unknown. Posts "STORY - PLANET CONQUERED %s" with a copy of the
// holder's name (the +0xf8 game string). Then it calls 0x14032e5f0 with
// (self, 3, 0, &copy, source) and (self, 0xf, 0, source, 0), and releases the copy.
void Post_Planet_Conquered_Story(void* self, Story_Source* source) {
    statics::GameString name{};
    leaf::Copy_String_Construct(&name, &source->Holder_298->Name_f8);
    Story_Name_Guard owned{&name};
    leaf::Log_Format_JL("STORY - PLANET CONQUERED %s\015\012", name.c_str());
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{3}, reinterpret_cast<void *>(std::uintptr_t{0}), &name, source);
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{0xf}, reinterpret_cast<void *>(std::uintptr_t{0}), source, nullptr);
}

// ---- 0x14032a840 -----------------------------------------------------------
// Original name unknown. Posts "STORY - POLITICAL CONTROL %s" for the owner that
// the source's dword at +0x58 names (0x140294bc0 is collision::Find_Owner_By_Index
// on the player list at 0x140a16fd0), with a copy of the holder's name. The
// third argument is passed to 0x14032e5f0 by address, as the original's stack copy.
void Post_Political_Control_Story(void* self, Story_Source* source, std::int32_t value) {
    void* owner = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), source->Index_58);
    statics::GameString name{};
    leaf::Copy_String_Construct(&name, &source->Holder_298->Name_f8);
    Story_Name_Guard owned{&name};
    leaf::Log_Format_JL("STORY - POLITICAL CONTROL %s\015\012", name.c_str());
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{0xb}, owner, source, &value);
}

// ---- 0x140327070 -----------------------------------------------------------
// Original name unknown. Walks the chain at the source's +0x2b0 past nodes whose
// byte at +0x335 is 0xff, and posts kind 6 for the source's +0x298 object with
// that node. Then it posts the same for the object 0x1403973b0(source) returns,
// unless that object equals the first one.
void Post_Chain_Story_Events(void* self, Story_Source* source) {
    Story_Chain_Node* node = source->Chain_2b0;
    if (node == nullptr) {
        return;
    }
    while (node->Flag_335 == 0xff) {
        node = node->Next_2b0;
        if (node == nullptr) {
            return;
        }
    }
    void* first = source->Holder_298;
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{6}, reinterpret_cast<void *>(std::uintptr_t{0}), first, node);
    void* second = static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(source));
    if (second != first) {
        leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{6}, reinterpret_cast<void *>(std::uintptr_t{0}), second, node);
    }
}

}  // namespace

void Post_Planet_Conquered_Story_Entry(void* self, void* source) {
    Post_Planet_Conquered_Story(self, static_cast<Story_Source*>(source));
}
void Post_Political_Control_Story_Entry(void* self, void* source, std::int32_t value) {
    Post_Political_Control_Story(self, static_cast<Story_Source*>(source), value);
}
}  // namespace leaf_fx

REIMPL_REPLACE(0x140326c00, leaf_fx::Post_Planet_Conquered_Story);
REIMPL_REPLACE(0x14032a840, leaf_fx::Post_Political_Control_Story);
REIMPL_REPLACE(0x140327070, leaf_fx::Post_Chain_Story_Events);
