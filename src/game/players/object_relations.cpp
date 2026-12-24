#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
namespace {
struct ChildIdSub {
    std::uint8_t Pad0[0x6c];
    std::int32_t Value_6c;
    std::uint8_t Pad70[0x4];
    std::int32_t Value_74;
};
static_assert(offsetof(ChildIdSub, Value_6c) == 0x6c);
static_assert(offsetof(ChildIdSub, Value_74) == 0x74);

struct ChildIdOwner {
    std::uint8_t Pad0[0x58];
    std::int32_t Value_58;
    std::uint8_t Pad5c[0xb8 - 0x5c];
    ChildIdSub* Sub_b8;
    std::uint8_t Pad_c0[0x335 - 0xc0];
    std::uint8_t Flag_335;
};
static_assert(offsetof(ChildIdOwner, Value_58) == 0x58);
static_assert(offsetof(ChildIdOwner, Flag_335) == 0x335);
static_assert(offsetof(ChildIdOwner, Sub_b8) == 0xb8);

}
namespace leaf {
bool Child_Id_Lookup_Then_Check(void* self, void* obj, std::uint8_t use_74) {
    auto* owner = static_cast<ChildIdOwner*>(self);
    std::int32_t id;
    if (owner->Flag_335 == 0xff) {
        id = owner->Value_58;
    } else {
        ChildIdSub* sub = owner->Sub_b8;
        id = (use_74 != 0) ? sub->Value_74 : sub->Value_6c;
    }
    // 0x140294bc0 and 0x1402824f0 are recovered as collision::Find_Owner_By_Index
    // and collision::Owners_Related (same arguments and results).
    void* found = collision::Find_Owner_By_Index(collision::Owner_Manager(), id);
    if (obj == nullptr || found == nullptr) {
        return false;
    }
    return collision::Owners_Related(obj, found);
}
REIMPL_REPLACE(0x14039a4e0, Child_Id_Lookup_Then_Check);
}
