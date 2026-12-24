#include "game/modes/path_fallback.hpp"
#include "game/foundation/name_references.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Small leaf routines: a global registry, an object-key record, a name-keyed
// map lookup, a 0x34-byte entry vector, a node list and a pair clear.
// Original names are unknown; names are by use.
#include <xmmintrin.h>

#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"

namespace game {
// Recovered in game/crc32.cpp (0x140215a30); same semantics.
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace leaf_d {
namespace {

// Object pointed to by the global at 0x140b15418 (the registry, by name in
// reinforcement_point_behavior). Only the int at +0x10 is used here.
struct RegistryRecord {
    std::uint8_t Unknown00[0x10];
    std::int32_t Value10;  // +0x10
};
static_assert(offsetof(RegistryRecord, Value10) == 0x10);

RegistryRecord* Registry() { return *engine::modes::Manager_Field<RegistryRecord*,0x38>(); }

// Record filled by 0x1404ad4c0 from a GameObjectClass: its id (the object's
// +0x50, 0x3fffff for none), its Type (+0x298), a 64-bit key and an int.
// Copy and clear work field by field, so the 4 padding bytes are not copied.
struct ObjectKeyRecord {
    std::int32_t ObjectId;  // +0x00
    std::uint32_t Pad04;    // +0x04 (not copied)
    void* Type;             // +0x08
    std::uint64_t Key;      // +0x10
    std::int32_t Extra;     // +0x18
};
static_assert(offsetof(ObjectKeyRecord, ObjectId) == 0x00);
static_assert(offsetof(ObjectKeyRecord, Type) == 0x08);
static_assert(offsetof(ObjectKeyRecord, Key) == 0x10);
static_assert(offsetof(ObjectKeyRecord, Extra) == 0x18);

// Owner of a std::string at +0x18 (MSVC layout: buffer at +0x18, size +0x28,
// capacity +0x30). The string text is the name hashed by CRC-32.
struct NamedTextHolder {
    std::uint8_t Unknown00[0x18];
    std::string Name;  // +0x18
};
static_assert(offsetof(NamedTextHolder, Name) == 0x18);

// Element of a 0x34-byte array (fields unknown).
struct Entry52 {
    std::uint8_t Bytes[0x34];
};

// Begin/end pair of a vector of Entry52 at +0x00 and +0x08.
struct Entry52Array {
    Entry52* Begin;
    Entry52* End;
};

// Owner holding a std::map-like header at +0x48 keyed by CRC-32 of a name.
struct CrcMapOwner {
    std::uint8_t Unknown00[0x48];
    std::uint64_t CrcMap[3];  // +0x48; map header passed by address
};
static_assert(offsetof(CrcMapOwner, CrcMap) == 0x48);

// Map node: the lookup returns the address of its payload at +0x18.
struct CrcMapNode {
    std::uint8_t Header[0x18];
    std::uint64_t Payload;  // +0x18
};
static_assert(offsetof(CrcMapNode, Payload) == 0x18);


}  // namespace

// 1404c2030. Int at +0x10 of the registry, or 0 when there is no registry.
std::int32_t Get_Registry_Value10() {
    RegistryRecord* registry = Registry();
    if (registry == nullptr) return 0;
    return registry->Value10;
}

// 1404ad3a0. out[0] = registry Value10 (0 without a registry). out[1] = the
// int32 global at 0x140b0a340, converted to float, times `scale`, truncated
// to int32 (cvttss2si: 0x80000000 when out of range).
void Set_Registry_Value_And_Scaled(std::int32_t* out, float scale) {
    RegistryRecord* registry = Registry();
    out[0] = registry != nullptr ? registry->Value10 : 0;
    const float rate = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    out[1] = _mm_cvttss_si32(_mm_set_ss(rate * scale));
}

// 1404c3df0. Zeroes a 16-byte pair; returns it.
struct Pair16 {
    std::uint64_t First;
    std::uint64_t Second;
};
static_assert(sizeof(Pair16) == 0x10);

Pair16* Clear_Pair16(Pair16* pair) {
    pair->First = 0;
    pair->Second = 0;
    return pair;
}

// 1404c4770. If the owned pointer is set, passes its slot to 0x1400474a0 with
// the global at 0x140a28570. If the pointer is still set afterwards, it is
// deleted (operator delete 0x140769c94) and cleared.
void Release_Owned_Pointer(void** slot) {
    foundation::Destroy_Name_Reference(slot);
}

// 1404ec820. Returns the first link of the node at Head when Count is nonzero,
// else null.


// 14054fe50. Element `index` of a vector of 0x34-byte entries. An index past
// the end gives the last element; an empty vector gives the static dummy at
// 0x140b39350. The count is a signed division of the byte span by 0x34.
Entry52* Get_Entry_Clamped(Entry52Array* entries, std::uint32_t index) {
    const std::ptrdiff_t count = entries->End - entries->Begin;
    if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count)) return entries->Begin + index;
    if (count != 0) return entries->Begin + (count - 1);
    return reinterpret_cast<Entry52*>(&engine::modes::Empty_Path_Point);
}

// 14048e1e0. Builds an ObjectKeyRecord for `object` keyed by the CRC-32 of the
// holder's text (seed 0, the signed result sign-extended to 64 bits), with
// `extra` as the int. Returns `out`.
ObjectKeyRecord* Init_Object_Key_From_Name(NamedTextHolder* holder, ObjectKeyRecord* out, GameObjectClass* object,
                                           std::int32_t extra) {
    const auto key = static_cast<std::int32_t>(
        game::crc32_bytes(holder->Name.data(), static_cast<std::uint32_t>(holder->Name.size()), 0));
    leaf::Key_Init_From_Source(out, object, static_cast<std::uint64_t>(static_cast<std::int64_t>(key)), extra);
    return out;
}

// 14055e330. CRC-32 of `name` (seed 0, as int) is the key for the map at +0x48;
// returns the address of the payload (+0x18) of the node the lookup gives.
void* Find_Crc_Keyed_Entry(CrcMapOwner* owner, const std::string& name) {
    const auto key = static_cast<std::int32_t>(
        game::crc32_bytes(name.data(), static_cast<std::uint32_t>(name.size()), 0));
    std::uint64_t scratch[2];
    void** node_slot = static_cast<void**>(leaf::Insert_Dword_List_QM(owner->CrcMap, scratch, &key));
    auto* node = static_cast<CrcMapNode*>(*node_slot);
    return &node->Payload;
}

// Not recovered here: 1404b06d0 (its id argument goes to 0x14028a950, which
// leaf/leaf_b registers, so a forward would be flagged); 140583150 and 1405f6fb0
// (virtual calls on the registry object, vtable slots 0x208 and 0xe0, class unknown).

}  // namespace leaf_d




REIMPL_REPLACE(0x1404c2030, leaf_d::Get_Registry_Value10);

REIMPL_REPLACE(0x1404ad3a0, leaf_d::Set_Registry_Value_And_Scaled);
REIMPL_REPLACE(0x1404c3df0, leaf_d::Clear_Pair16);
REIMPL_REPLACE(0x1404c4770, leaf_d::Release_Owned_Pointer);
REIMPL_REPLACE(0x14048e1e0, leaf_d::Init_Object_Key_From_Name);
REIMPL_REPLACE(0x14054fe50, leaf_d::Get_Entry_Clamped);
REIMPL_REPLACE(0x14055e330, leaf_d::Find_Crc_Keyed_Entry);

// Entry point for other groups (leaf_api.hpp).
std::int32_t leaf::Get_Registry_Value10() {
    return leaf_d::Get_Registry_Value10();
}

// Entry point for other groups (leaf_api.hpp).
void leaf::Set_Registry_Value_And_Scaled(void* out, float scale) {
    leaf_d::Set_Registry_Value_And_Scaled(static_cast<std::int32_t*>(out), scale);
}

void* leaf::Get_Entry_Clamped(void* entries, std::uint32_t index) {
    return leaf_d::Get_Entry_Clamped(static_cast<leaf_d::Entry52Array*>(entries), index);
}

void* leaf::Find_Crc_Keyed_Entry(void* owner, const std::string& name) {
    return leaf_d::Find_Crc_Keyed_Entry(static_cast<leaf_d::CrcMapOwner*>(owner),name);
}

namespace leaf { void* Clear_Pair16_Base(void* self) { return leaf_d::Clear_Pair16(static_cast<leaf_d::Pair16*>(self)); } }

namespace leaf { void* Init_Object_Key_From_Name(void* holder,void* out,void* object,std::int32_t extra) { return leaf_d::Init_Object_Key_From_Name(static_cast<leaf_d::NamedTextHolder*>(holder),static_cast<leaf_d::ObjectKeyRecord*>(out),static_cast<GameObjectClass*>(object),extra); } }

namespace leaf { void Release_Owned_Pointer_Base(void** self) { leaf_d::Release_Owned_Pointer(self); } }

