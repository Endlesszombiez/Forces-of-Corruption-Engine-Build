#include "core/hook.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include <cstddef>
#include <cstdint>
namespace {
struct FlagTableOwner {std::uint8_t Pad[0x370];std::int32_t* Flags;};
struct IndexedObject {std::uint8_t Pad[0x4c];std::int32_t Index;};
static_assert(offsetof(FlagTableOwner,Flags)==0x370&&offsetof(IndexedObject,Index)==0x4c);
bool Flag_Table_Is_Clear_For(FlagTableOwner* owner, IndexedObject* object) {
    return owner->Flags[object->Index] == 0;
}
REIMPL_REPLACE(0x1402823e0, Flag_Table_Is_Clear_For);

struct Owner_Index_Sub {
    std::uint8_t Pad_00[0x6c];
    std::int32_t Index_6c;
    std::uint8_t Pad_70[4];
    std::int32_t Index_74;
};
static_assert(offsetof(Owner_Index_Sub, Index_6c) == 0x6c);
static_assert(offsetof(Owner_Index_Sub, Index_74) == 0x74);

struct Owner_Index_Record {
    std::uint8_t Pad_00[0x58];
    std::int32_t Index_58;
    std::uint8_t Pad_5c[0xb8 - 0x5c];
    Owner_Index_Sub* Sub_b8;
    std::uint8_t Pad_c0[0x335 - 0xc0];
    std::uint8_t Mode_335;
};
static_assert(offsetof(Owner_Index_Record, Index_58) == 0x58);
static_assert(offsetof(Owner_Index_Record, Sub_b8) == 0xb8);
static_assert(offsetof(Owner_Index_Record, Mode_335) == 0x335);

template <bool (*Relation)(void*, void*)>
std::uint8_t Relate_Owner_Pair(Owner_Index_Record* self, std::uintptr_t key, std::uint8_t second_flag) {
    void* manager = ::players::Primary_Field<void>();
    void* first = collision::Find_Owner_By_Index(manager, static_cast<std::int32_t>(key));
    if (first == nullptr) {
        return 0;
    }
    std::int32_t index;
    if (self->Mode_335 == 0xff) {
        index = self->Index_58;
    } else if (second_flag == 0) {
        index = self->Sub_b8->Index_6c;
    } else {
        index = self->Sub_b8->Index_74;
    }
    void* second = collision::Find_Owner_By_Index(manager, index);
    if (second == nullptr) {
        return 0;
    }
    return Relation(first, second) ? 1 : 0;
}

}
namespace leaf { bool Flag_Table_Is_Clear_For_Entry(void* owner, void* object) { return Flag_Table_Is_Clear_For(static_cast<FlagTableOwner*>(owner), static_cast<IndexedObject*>(object)); } }  // 0x1402823e0
namespace leaf {
std::uint8_t Relate_Flag_Owner_Pair_Entry(void* self, std::uintptr_t key, std::uint8_t second_flag) {
    return Relate_Owner_Pair<leaf::Flag_Table_Is_Clear_For_Entry>(static_cast<Owner_Index_Record*>(self), key,
                                                                  second_flag);
}
REIMPL_REPLACE(0x14039a230, leaf::Relate_Flag_Owner_Pair_Entry);

// 0x14039a450: owner pair test through collision::Owners_Related.
std::uint8_t Relate_Related_Owner_Pair_Entry(void* self, std::uintptr_t key, std::uint8_t second_flag) {
    return Relate_Owner_Pair<collision::Owners_Related>(static_cast<Owner_Index_Record*>(self), key, second_flag);
}
REIMPL_REPLACE(0x14039a450, leaf::Relate_Related_Owner_Pair_Entry);

}
