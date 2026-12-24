#pragma once
#include "game/datapack/dp_b/hint_data_pack.hpp"
#include "game/foundation/string_case.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/render/multi_linked_list_member.hpp"

namespace engine::lua {
// The tactical registry owns the hint list at +0x408. The first eight
// bytes belong to the list itself, followed by its embedded sentinel.
struct Hint_Registry_View {
    unsigned char Prefix[0x410];
    MultiLinkedListNode Sentinel;
};
static_assert(offsetof(Hint_Registry_View, Sentinel) == 0x410);

// A null name requests a type-only lookup. An empty string passed to
// Find_All_Objects_With_Hint is still an explicit name filter.
template<class Visitor>
void Visit_Hints(void* registry, const char* name, Visitor visit) {
    if (!registry) return;
    auto* head = &static_cast<Hint_Registry_View*>(registry)->Sentinel;
    for (auto* node = head->RingNext; node && node != head; node = node->RingNext) {
        auto* member = static_cast<MultiLinkedListMember*>(node->Reserved18);
        auto* object = static_cast<GameObjectClass*>(member);
        if (!object || (object->Flags3A0 & 2)) continue;
        if (name && (!object->HintData ||
            foundation::Compare_Case_Insensitive(name, object->HintData->Name.c_str()) != 0)) continue;
        if (!visit(object)) break;
    }
}
}
