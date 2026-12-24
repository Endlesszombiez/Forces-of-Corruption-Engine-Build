#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group kc: ready-retry routines whose direct callees are recovered.
// Original names are unknown for all of them; the names here describe the behaviour.
// REPORT.txt lists every assigned address and whether it was done or skipped.

#include "core/hook.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>

// Recovered at 0x140215a30 (game/crc32.cpp).
namespace game {
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace {

// ---- 0x1402725b0: releases five std::string members, 0x178 first ----------------
struct Five_String_Record {
    game_stl::String Text_00;
    game_stl::String Text_20;
    game_stl::String Text_40;
    std::uint8_t Unknown_60[0xe8];
    game_stl::String Text_148;
    std::uint8_t Unknown_168[0x10];
    game_stl::String Text_178;
};
static_assert(offsetof(Five_String_Record, Text_20) == 0x20);
static_assert(offsetof(Five_String_Record, Text_40) == 0x40);
static_assert(offsetof(Five_String_Record, Text_148) == 0x148);
static_assert(offsetof(Five_String_Record, Text_178) == 0x178);
static_assert(sizeof(Five_String_Record) == 0x198);

void Tidy_Five_Strings(Five_String_Record* self) {
    game_stl::Tidy(&self->Text_178);
    game_stl::Tidy(&self->Text_148);
    game_stl::Tidy(&self->Text_40);
    game_stl::Tidy(&self->Text_20);
    game_stl::Tidy(&self->Text_00);
}

// ---- 0x1404272c0: releases four std::string members, 0x68 first ------------------
struct Four_String_Record {
    game_stl::String Text_00;
    std::uint8_t Unknown_20[8];
    game_stl::String Text_28;
    game_stl::String Text_48;
    game_stl::String Text_68;
};
static_assert(offsetof(Four_String_Record, Text_28) == 0x28);
static_assert(offsetof(Four_String_Record, Text_48) == 0x48);
static_assert(offsetof(Four_String_Record, Text_68) == 0x68);
static_assert(sizeof(Four_String_Record) == 0x88);

void Tidy_Four_Strings(Four_String_Record* self) {
    game_stl::Tidy(&self->Text_68);
    game_stl::Tidy(&self->Text_48);
    game_stl::Tidy(&self->Text_28);
    game_stl::Tidy(&self->Text_00);
}

// ---- 0x140478020: empties three std::string members and clears two qwords ------
struct Three_String_Record {
    game_stl::String Text_00;
    game_stl::String Text_20;
    game_stl::String Text_40;
    std::uint64_t Field_60;
    std::uint64_t Field_68;
};
static_assert(offsetof(Three_String_Record, Text_20) == 0x20);
static_assert(offsetof(Three_String_Record, Text_40) == 0x40);
static_assert(offsetof(Three_String_Record, Field_60) == 0x60);
static_assert(offsetof(Three_String_Record, Field_68) == 0x68);
static_assert(sizeof(Three_String_Record) == 0x70);

// std::string::_Eos: size 0 and a NUL at the data pointer (heap block or small buffer);
// the capacity is kept.
void Eos_String(game_stl::String* text) {
    text->Size = 0;
    char* data = text->Capacity >= 0x10 ? text->Pointer : text->Buffer;
    data[0] = '\0';
}

void Clear_Three_Strings(Three_String_Record* self) {
    self->Field_60 = 0;
    self->Field_68 = 0;
    Eos_String(&self->Text_00);
    Eos_String(&self->Text_20);
    Eos_String(&self->Text_40);
    game_stl::Tidy(&self->Text_40);
    game_stl::Tidy(&self->Text_20);
    game_stl::Tidy(&self->Text_00);
}

// ---- 0x1403b5380: clears a record vector (0x28-byte records, string first) and an
// id vector (qwords) owned by the object at +0x18 and +0x30 -------------------------
struct Named_Record_40 {
    game_stl::String Name_00;
    std::uint8_t Unknown_20[8];
};
static_assert(sizeof(Named_Record_40) == 0x28);

struct Record_Vectors_Owner {
    std::uint8_t Unknown_00[0x18];
    game_stl::Vector<Named_Record_40> Records_18;
    game_stl::Vector<std::uint64_t> Ids_30;
};
static_assert(offsetof(Record_Vectors_Owner, Records_18) == 0x18);
static_assert(offsetof(Record_Vectors_Owner, Ids_30) == 0x30);

void Clear_Record_Vectors(Record_Vectors_Owner* self) {
    // Each vector is released only when it has storage; the records are tidied first.
    if (self->Ids_30.First != nullptr) {
        game_stl::Free_Storage(&self->Ids_30);
    }
    if (self->Records_18.First != nullptr) {
        for (Named_Record_40* record = self->Records_18.First; record != self->Records_18.Last; ++record) {
            game_stl::Tidy(&record->Name_00);
        }
        game_stl::Free_Storage(&self->Records_18);
    }
}

// ---- 0x14042b4e0: steers the owner's heading toward a registered target object ----
struct Steer_Order {  // owner->+0x148
    std::uint8_t Unknown_00[0x4c];
    std::uint32_t Target_Id_4c;
    float Limit_50;
    std::uint8_t Enabled_54;
};
static_assert(offsetof(Steer_Order, Target_Id_4c) == 0x4c);
static_assert(offsetof(Steer_Order, Limit_50) == 0x50);
static_assert(offsetof(Steer_Order, Enabled_54) == 0x54);

struct Steer_Owner {  // this->+0x28; the heading object of leaf_ka
    std::uint8_t Unknown_00[0x78];
    float Origin_78[3];
    std::uint8_t Unknown_84[0x148 - 0x84];
    Steer_Order* Order_148;
};
static_assert(offsetof(Steer_Owner, Origin_78) == 0x78);
static_assert(offsetof(Steer_Owner, Order_148) == 0x148);

struct Steer_Holder {
    std::uint8_t Unknown_00[0x28];
    Steer_Owner* Owner_28;
};
static_assert(offsetof(Steer_Holder, Owner_28) == 0x28);

struct Steer_Target {  // object found in the registry: origin at +0x78
    std::uint8_t Unknown_00[0x78];
    float Origin_78[3];
};
static_assert(offsetof(Steer_Target, Origin_78) == 0x78);

struct Game_Manager {  // *(0x140b15418)
    std::uint8_t Unknown_00[0x18];
    void* Object_Registry_18;
};
static_assert(offsetof(Game_Manager, Object_Registry_18) == 0x18);

bool Steer_Toward_Registered_Target(Steer_Holder* self) {
    Steer_Owner* owner = self->Owner_28;
    Steer_Order* order = owner->Order_148;
    const std::uint32_t target_id = order->Target_Id_4c;
    if (target_id != 0x3fffffu && order->Enabled_54 != 0) {
        auto* manager = static_cast<Game_Manager*>(*engine::modes::Manager_Field<void*,0x38>());
        auto* target = static_cast<Steer_Target*>(collision::Find_Object_By_Id(manager->Object_Registry_18, target_id));
        if (target != nullptr) {
            // Direction from the owner's origin to the target, then the heading clamp
            // toward that direction (enable_z set, enable_y clear).
            float direction[3];
            leaf::Direction_To_Euler_BV(direction, owner->Origin_78, target->Origin_78);
            leaf::Clamp_Heading_Toward_Source_Entry(owner, direction, order->Limit_50, true, false);
        }
    }
    return true;  // the original always leaves al = 1
}

// ---- Name lookups in a bucket map keyed by the CRC32 of the upper-cased name ------
// Node: next at +0x8, key (uint32) at +0x10, value at +0x18. Bucket: head at +0, first
// node at +8. The three lookups below differ only in the map layout and in the checks
// they make before hashing.
struct Name_Node {
    std::uint8_t Unknown_00[8];
    Name_Node* Next_08;
    std::uint32_t Key_10;
    std::uint8_t Unknown_14[4];
    void* Value_18;
};
static_assert(offsetof(Name_Node, Next_08) == 0x08);
static_assert(offsetof(Name_Node, Key_10) == 0x10);
static_assert(offsetof(Name_Node, Value_18) == 0x18);
static_assert(sizeof(Name_Node) == 0x20);

struct Name_Bucket {
    Name_Node* Head_00;
    Name_Node* First_08;
};
static_assert(sizeof(Name_Bucket) == 0x10);

// Map with the sentinel at +0x18, count at +0x20, buckets at +0x28, mask at +0x40.
struct Name_Map_Sentinel18 {
    std::uint8_t Unknown_00[0x18];
    Name_Node* Sentinel_18;
    std::uint64_t Count_20;
    Name_Bucket* Buckets_28;
    std::uint8_t Unknown_30[0x10];
    std::uint64_t Mask_40;
};
static_assert(offsetof(Name_Map_Sentinel18, Sentinel_18) == 0x18);
static_assert(offsetof(Name_Map_Sentinel18, Count_20) == 0x20);
static_assert(offsetof(Name_Map_Sentinel18, Buckets_28) == 0x28);
static_assert(offsetof(Name_Map_Sentinel18, Mask_40) == 0x40);

// Map with the sentinel at +0x10, count at +0x18, buckets at +0x20, mask at +0x38.
struct Name_Map_Sentinel10 {
    std::uint8_t Unknown_00[0x10];
    Name_Node* Sentinel_10;
    std::uint64_t Count_18;
    Name_Bucket* Buckets_20;
    std::uint8_t Unknown_28[0x10];
    std::uint64_t Mask_38;
};
static_assert(offsetof(Name_Map_Sentinel10, Sentinel_10) == 0x10);
static_assert(offsetof(Name_Map_Sentinel10, Count_18) == 0x18);
static_assert(offsetof(Name_Map_Sentinel10, Buckets_20) == 0x20);
static_assert(offsetof(Name_Map_Sentinel10, Mask_38) == 0x38);

// Bucket slot of a name CRC: the registry's Lehmer-style fold of (crc ^ 0xdeadbeef) with
// bit 31 cleared. The quotient is the original's shift-and-multiply estimate, not an
// exact division, so it is reproduced as written. A negative fold gets 0x7fffffff added.
std::int32_t Name_Crc_Slot(std::uint32_t crc) {
    const std::uint32_t value = (crc ^ 0xdeadbeefu) & 0x7fffffffu;
    const auto high = static_cast<std::uint32_t>((std::uint64_t{0x69c16bdu} * value) >> 32);
    std::uint32_t quotient = ((value - high) >> 1) + high;
    quotient >>= 16;
    const std::uint32_t remainder = value - quotient * 0x1f31du;
    std::uint32_t folded = remainder * 0x41a7u - quotient * 0xb14u;
    if (static_cast<std::int32_t>(folded) < 0) folded += 0x7fffffffu;
    return static_cast<std::int32_t>(folded);
}

// Chain search of the bucket for `crc`. Within a bucket the walk starts only when the
// first key is above the target (unsigned); it stops at the bucket head. A match needs
// key == crc at the node reached.
Name_Node* Find_Name_Node(Name_Node* sentinel, Name_Bucket* buckets, std::uint64_t mask, std::uint32_t crc) {
    const auto slot = static_cast<std::int64_t>(Name_Crc_Slot(crc));
    const std::uint64_t index = static_cast<std::uint64_t>(slot) & mask;
    Name_Bucket* bucket = buckets + index;
    Name_Node* head = bucket->Head_00;
    Name_Node* node = bucket->First_08;
    if (node == sentinel) return nullptr;
    if (node->Key_10 > crc) {
        for (;;) {
            if (node == head) return nullptr;
            node = node->Next_08;
            if (!(crc < node->Key_10)) break;
        }
    }
    if (node->Key_10 < crc) return nullptr;
    if (node == sentinel) return nullptr;
    return node;
}

// Copies the key text (up to its NUL) into a local buffer, upper-cases it with the CRT
// _strupr (0x14077fe18) and returns the CRC32 of the text, seeded with 0.
std::uint32_t Upper_Name_Crc(const game_stl::String* key) {
    char buffer[0x100];
    const char* source = key->Capacity >= 0x10 ? key->Pointer : key->Buffer;
    std::size_t index = 0;
    do {
        buffer[index] = source[index];
    } while (source[index++] != '\0');
    foundation::Uppercase(buffer);
    std::uint32_t length = 0;
    while (buffer[length] != '\0') ++length;
    return game::crc32_bytes(buffer, length, 0u);
}

// 0x1402d1e50: value for a name; an empty key or an empty map gives null.
void* Find_Name_Value_Sentinel18_Typed(Name_Map_Sentinel18* map, const game_stl::String* key) {
    if (key->Size == 0) return nullptr;
    if (map->Count_20 == 0) return nullptr;
    const std::uint32_t crc = Upper_Name_Crc(key);
    Name_Node* node = Find_Name_Node(map->Sentinel_18, map->Buckets_28, map->Mask_40, crc);
    return node != nullptr ? node->Value_18 : nullptr;
}

// 0x1402d4750: as 0x1402d1e50, but the key is rejected by a null text pointer instead of
// an empty size.
void* Find_Name_Value_Sentinel18_Pointer(Name_Map_Sentinel18* map, const game_stl::String* key) {
    const void* text = key->Capacity >= 0x10 ? static_cast<const void*>(key->Pointer) : static_cast<const void*>(key->Buffer);
    if (text == nullptr) return nullptr;
    if (map->Count_20 == 0) return nullptr;
    const std::uint32_t crc = Upper_Name_Crc(key);
    Name_Node* node = Find_Name_Node(map->Sentinel_18, map->Buckets_28, map->Mask_40, crc);
    return node != nullptr ? node->Value_18 : nullptr;
}

// 0x140320a50: the same search on the second map layout (sentinel at +0x10).
void* Find_Name_Value_Sentinel10_Typed(Name_Map_Sentinel10* map, const game_stl::String* key) {
    if (key->Size == 0) return nullptr;
    if (map->Count_18 == 0) return nullptr;
    const std::uint32_t crc = Upper_Name_Crc(key);
    Name_Node* node = Find_Name_Node(map->Sentinel_10, map->Buckets_20, map->Mask_38, crc);
    return node != nullptr ? node->Value_18 : nullptr;
}

}  // namespace

namespace leaf {

// Entries used by other groups' callers (the originals are called through reimpl::call
// there): untyped map and key pointers, cast to the layouts above.
void* Find_Name_Value_Sentinel18(void* map, const void* key) {
    return audio::Find_Music_Event(*static_cast<audio::Music_Manager*>(map), *static_cast<const game_stl::String*>(key));
}

void* Find_Name_Value_Sentinel10(void* map, const void* key) {
    return audio::Find_Speech_Event(*static_cast<audio::Speech_Manager*>(map),*static_cast<const game_stl::String*>(key));
}

}  // namespace leaf

REIMPL_REPLACE(0x1402725b0, Tidy_Five_Strings);
REIMPL_REPLACE(0x1404272c0, Tidy_Four_Strings);
REIMPL_REPLACE(0x140478020, Clear_Three_Strings);
REIMPL_REPLACE(0x1403b5380, Clear_Record_Vectors);
REIMPL_REPLACE(0x14042b4e0, Steer_Toward_Registered_Target);
REIMPL_REPLACE(0x1402d1e50, leaf::Find_Name_Value_Sentinel18);
REIMPL_REPLACE(0x1402d4750, Find_Name_Value_Sentinel18_Pointer);
REIMPL_REPLACE(0x140320a50, leaf::Find_Name_Value_Sentinel10);
namespace leaf { void* Find_Name_Value_Sentinel18_Pointer_Entry(void* map, const void* key) { return ::Find_Name_Value_Sentinel18_Pointer(static_cast<Name_Map_Sentinel18*>(map), static_cast<const game_stl::String*>(key)); } }  // 0x1402d4750

namespace leaf { void Clear_Three_Strings_KZ_Entry(void* self) { Clear_Three_Strings(static_cast<Three_String_Record*>(self)); } }  // 0x140478020

namespace leaf { void Tidy_Five_Strings_LR_Entry(void* self) { ::Tidy_Five_Strings(static_cast<Five_String_Record*>(self)); } } // 0x1402725b0
namespace leaf { void Clear_Record_Vectors_LS_Entry(void* self) { Clear_Record_Vectors(static_cast<Record_Vectors_Owner*>(self)); } } // 0x1403b5380

namespace leaf {void Tidy_Shadow_Material_Strings(void* self) noexcept {Tidy_Four_Strings(static_cast<Four_String_Record*>(self));}}
