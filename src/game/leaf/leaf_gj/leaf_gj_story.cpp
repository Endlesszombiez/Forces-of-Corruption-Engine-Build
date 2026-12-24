// Leaf group gj: one story-event poster. The original name is unknown; the
// routine posts "STORY - HERO DEFEATED %s". The strings are game strings (MSVC
// std::string layout), copied with the game's copy constructor and released
// with statics::Tidy_Game_String.

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"

namespace leaf {
namespace {

// Holder pointed to by the source's +0x298 field: a flag byte at +0x13 and the
// hero name (game string) at +0xf8.
struct Hero_Holder {
    std::uint8_t Pad_0[0x13];
    std::uint8_t Flag_13;
    std::uint8_t Pad_14[0xf8 - 0x14];
    statics::GameString Name_f8;
};
static_assert(offsetof(Hero_Holder, Flag_13) == 0x13);
static_assert(offsetof(Hero_Holder, Name_f8) == 0xf8);

// Node of the chain headed at the source's +0x2b0 field; next link at +0x2b0 and
// a flag byte at +0x335.
struct Hero_Chain_Node {
    std::uint8_t Pad_0[0x2b0];
    Hero_Chain_Node* Next_2b0;
    std::uint8_t Pad_2b8[0x335 - 0x2b8];
    std::uint8_t Flag_335;
};
static_assert(offsetof(Hero_Chain_Node, Next_2b0) == 0x2b0);
static_assert(offsetof(Hero_Chain_Node, Flag_335) == 0x335);

// Source object of the poster (the second argument).
struct Hero_Source {
    std::uint8_t Pad_0[0x298];
    Hero_Holder* Holder_298;
    std::uint8_t Pad_2a0[0x2b0 - 0x2a0];
    Hero_Chain_Node* Chain_2b0;
};
static_assert(offsetof(Hero_Source, Holder_298) == 0x298);
static_assert(offsetof(Hero_Source, Chain_2b0) == 0x2b0);

// ---- 0x140326f80 -----------------------------------------------------------
// Original name unknown. When the source's holder flag at +0x13 is set and its
// chain yields a node: skip nodes whose byte at +0x335 is 0xff (stop at the end
// of the chain), then post "STORY - HERO DEFEATED %s" with a copy of the holder's
// name and call 0x14032e5f0 with (self, 0x12, 0, &copy, node).
void Post_Hero_Defeated_Story(void* self, Hero_Source* source) {
    if (source == nullptr) return;
    if (source->Holder_298->Flag_13 == 0) return;
    Hero_Chain_Node* node = source->Chain_2b0;
    if (node == nullptr) return;
    while (node->Flag_335 == 0xff) {
        node = node->Next_2b0;
        if (node == nullptr) return;
    }
    statics::GameString name{};
    leaf::Copy_String_Construct(&name, &source->Holder_298->Name_f8);
    leaf::Log_Format_JL("STORY - HERO DEFEATED %s\015\012", name.c_str());
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{0x12}, reinterpret_cast<void *>(std::uintptr_t{0}), &name, node);
    statics::Tidy_Game_String(&name);
}

}  // namespace
}  // namespace leaf

REIMPL_REPLACE(0x140326f80, leaf::Post_Hero_Defeated_Story);
