#include "game/simulation/type_index.hpp"
#include "game/modes/threat_cells.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/multi_linked_list_member.hpp"

#include <cstring>

// Unlinks the chain from the front. Each link is removed from its owner's
// ring, so the first node always matches its own owner; the original's
// scan over the rest of the chain never runs.
void MultiLinkedListMember::Unlink_All() {
    while (Chain != nullptr) {
        MultiLinkedListNode* node = Chain;
        if(membership::Before_Unlink)membership::Before_Unlink(node->Owner);
        engine::modes::Threat_Cells::Invalidate(node->Owner);
        engine::simulation::Membership_Changed(node->Owner);
        node->RingPrev->RingNext = node->RingNext;
        node->RingNext->RingPrev = node->RingPrev;
        Chain = node->ChainNext;

        // Owner fields are read through byte offsets because the owner is a
        // separate object type. Its count at +0x30 drops by one, and its word at
        // +0x38 becomes the 0xfffffc19 marker.
        auto* owner = static_cast<unsigned char*>(node->Owner);
        foundation::Deallocate(node);
        std::int32_t count;
        std::memcpy(&count, owner + 0x30, sizeof(count));
        --count;
        std::memcpy(owner + 0x30, &count, sizeof(count));
        const std::uint32_t marker = 0xfffffc19;
        std::memcpy(owner + 0x38, &marker, sizeof(marker));
    }
}
REIMPL_METHOD(0x14020a820, MultiLinkedListMember, Unlink_All);

MultiLinkedListMember::~MultiLinkedListMember() {
    Unlink_All();
}
REIMPL_DELETING_DESTRUCTOR(0x140130990, MultiLinkedListMember);
