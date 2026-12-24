#include "game/modes/galactic_pathfinder.hpp"
#include "game/foundation/trigonometry.hpp"
// Leaf group gq: three small routines recovered from their disassembly. Original
// names are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/saves/space_schedules.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"

namespace leaf {
namespace {

std::uint32_t Float_Bits(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}

float Float_From_Bits(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

// ---- 0x1403bdd90 -----------------------------------------------------------
// Original name unknown. Builds the rotated bounds of an object as a Four_Pairs
// record: the pairs are (position +0x78/+0x7c), (collision width, height), (cos,
// sin) and (-sin, cos), where the angle is the heading at +0x8c in degrees.
// The original takes the radian factor as ((pi * 2.0) / 360.0) * heading, with
// the constants read from .rdata (0x40490fdb, 2.0, 360.0). sin and cos come from
// 0x140776650 and 0x140776150 unless the angle's exponent bits are at most
// 0x1d000000, in which case sin is the angle and cos is 1.0. The first argument
// is never read.
struct Heading_Object {
    std::uint8_t Pad_0[0x78];
    float X_78;
    float Y_7c;
    std::uint8_t Pad_80[0x0c];
    float Heading_8c;
};
static_assert(offsetof(Heading_Object, X_78) == 0x78);
static_assert(offsetof(Heading_Object, Y_7c) == 0x7c);
static_assert(offsetof(Heading_Object, Heading_8c) == 0x8c);

void* Build_Rotated_Bounds(void* unused_rcx, void* output, void* object) {
    (void)unused_rcx;
    auto* heading_object = static_cast<Heading_Object*>(object);

    float width = 0.0f;
    float height = 0.0f;
    collision::Collision_Object_Dimensions(object, &width, &height);

    // (pi * 2.0) / 360.0 * heading, in the original's order of operations.
    float angle = (Float_From_Bits(0x40490fdbu) * 2.0f) / 360.0f;
    angle = angle * heading_object->Heading_8c;

    const bool tiny = (Float_Bits(angle) & 0x7f800000u) <= 0x1d000000u;
    const float sine = tiny ? angle : foundation::Sine(angle);
    const float cosine = tiny ? 1.0f : foundation::Cosine(angle);

    const float position[2] = {heading_object->X_78, heading_object->Y_7c};
    const float size[2] = {width, height};
    const float rotation[2] = {cosine, sine};
    const float mirrored[2] = {-sine, cosine};
    return leaf::Construct_Four_Pairs_BS(output, position, size, rotation, mirrored);
}
REIMPL_REPLACE(0x1403bdd90, Build_Rotated_Bounds);

// ---- 0x1403ef2d0 -----------------------------------------------------------
// Original name unknown. Looks `identity` up in the identity map at +0x00. The
// node's value is a 32-bit index into the table at +0x40 (the table elements are
// pointers). That element is a holder whose list (+0x08..+0x10, 16-byte records)
// names further table indices. The function returns true when one of those
// table elements has `member_key` as its first qword. Returns false when either
// argument is zero. Table indices are compared as zero-extended 32-bit values
// against the table count, and an out-of-range index is skipped.
struct Member_Index_Record {
    std::uint32_t Index_0;
    std::uint8_t Pad_4[0x0c];
};
static_assert(sizeof(Member_Index_Record) == 0x10);

struct Index_Holder {
    std::uint8_t Pad_0[8];
    Member_Index_Record* Begin_8;
    Member_Index_Record* End_10;
};
static_assert(offsetof(Index_Holder, Begin_8) == 0x08);
static_assert(offsetof(Index_Holder, End_10) == 0x10);

struct Identity_Table_Owner {
    foundation::IdentityMap Map_0;
    void* const* Table_Begin_40;
    void* const* Table_End_48;
};
static_assert(offsetof(Identity_Table_Owner, Map_0) == 0x00);
static_assert(offsetof(Identity_Table_Owner, Table_Begin_40) == 0x40);
static_assert(offsetof(Identity_Table_Owner, Table_End_48) == 0x48);

bool Identity_Table_Has_Keyed_Member(void* object, std::uint64_t identity, std::uint64_t member_key) {
    if (identity == 0 || member_key == 0) return false;
    auto* owner = static_cast<Identity_Table_Owner*>(object);

    foundation::IdentityNode* node = nullptr;
    foundation::find_identity(&owner->Map_0, &node, &identity);
    if (node == owner->Map_0.sentinel) return false;

    const std::uint64_t table_count =
        static_cast<std::uint64_t>(owner->Table_End_48 - owner->Table_Begin_40);
    // The node value is read as a zero-extended dword (mov r8d, [node+0x18]).
    const std::uint64_t holder_index = static_cast<std::uint32_t>(node->value);
    if (holder_index >= table_count) return false;

    auto* holder = static_cast<Index_Holder*>(owner->Table_Begin_40[holder_index]);
    if (!holder) return false;

    const std::uint64_t record_count = static_cast<std::uint64_t>(holder->End_10 - holder->Begin_8);
    const auto loop_count = static_cast<std::uint32_t>(record_count);
    if (loop_count == 0) return false;

    std::uint32_t i = 0;
    do {
        const std::uint32_t index = (static_cast<std::uint64_t>(i) < record_count)
                                        ? holder->Begin_8[i].Index_0
                                        : 0xffffffffu;
        if (index < table_count) {
            void* element = owner->Table_Begin_40[index];
            if (element && *static_cast<const std::uint64_t*>(element) == member_key) return true;
        }
        ++i;
    } while (i < loop_count);
    return false;
}
REIMPL_REPLACE(0x1403ef2d0, Identity_Table_Has_Keyed_Member);

// ---- 0x140426dc0 -----------------------------------------------------------
// Original name unknown. Saves two dwords and a list of object pointers through
// ChunkWriterClass. Chunk 1 holds micro chunk 2 (the dword at +0x20) and micro
// chunk 3 (the dword at +0x24); then one chunk 0 per list element, filled by the
// element saver 0x1404f7e80. Keep the base writer's return behavior, but
// propagate any failed writes in the optional space schedule extension.
struct Pair_List_Saver {
    std::uint8_t Pad_0[8];
    void* const* Begin_8;
    void* const* End_10;
    std::uint8_t Pad_18[8];
    std::int32_t Value_20;
    std::int32_t Value_24;
};
static_assert(offsetof(Pair_List_Saver, Begin_8) == 0x08);
static_assert(offsetof(Pair_List_Saver, End_10) == 0x10);
static_assert(offsetof(Pair_List_Saver, Value_20) == 0x20);
static_assert(offsetof(Pair_List_Saver, Value_24) == 0x24);

bool Save_Pair_And_Element_List(void* object, void* writer_pointer) {
    auto* saver = static_cast<Pair_List_Saver*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(writer_pointer);

    writer->Begin_Chunk(1);
    writer->Begin_Micro_Chunk(2);
    writer->Write(&saver->Value_20, 4, nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(3);
    writer->Write(&saver->Value_24, 4, nullptr);
    writer->End_Micro_Chunk();
    writer->End_Chunk();

    // The element count is re-read from the list on every pass, as the original does.
    for (std::ptrdiff_t i = 0; i < saver->End_10 - saver->Begin_8; ++i) {
        writer->Begin_Chunk(0);
        static_cast<void>(static_cast<std::uint8_t>(leaf::Save_Object_Collection_PP(saver->Begin_8[i], writer)));
        writer->End_Chunk();
    }
    if (saver->Value_20 == 2 && saver->Begin_8 != saver->End_10)
        return engine::saves::Space_Schedules::Write(*writer, saver->Begin_8,
            saver->End_10 - saver->Begin_8, static_cast<std::uint32_t>(saver->Value_24));
    return true;
}
REIMPL_REPLACE(0x140426dc0, Save_Pair_And_Element_List);

}  // namespace
}  // namespace leaf

namespace engine::modes {
bool Galactic_Pathfinder_Has_Keyed_Member(void* owner,const void* identity,const void* member) {
 return leaf::Identity_Table_Has_Keyed_Member(owner,reinterpret_cast<std::uintptr_t>(identity),reinterpret_cast<std::uintptr_t>(member));
}
}
