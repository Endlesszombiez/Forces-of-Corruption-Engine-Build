#include "game/gameobject/object_search.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/audio/music_database.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/sfx_database.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group ay: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown; the names here describe what the
// routine does. Routines that could not be reproduced exactly are listed in the
// group report, not written here.
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"

// Recovered at 0x14011f9c0 in leaf_a/string_hash.cpp; called directly.
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string* name);

namespace {

// ---- layouts ----------------------------------------------------------------

// Vector-like owner of a table of 32-bit counters at +0x20.
struct CounterTableOwner {
    std::uint8_t Pad0[0x20];
    std::uint32_t* Table_20;
};
static_assert(offsetof(CounterTableOwner, Table_20) == 0x20);

// 16-byte value: qword at +0, dwords at +8 and +0xc.
struct Triple16 {
    std::uint64_t Qword_0;
    std::uint32_t Dword_8;
    std::uint32_t Dword_c;
};
static_assert(sizeof(Triple16) == 0x10);

// Object with a 16-byte value at +0x48, a mode and two keys at +0x138..+0x140,
// a float at +0x144 and a flag byte at +0x150.
struct PairFieldsObject {
    std::uint8_t Pad0[0x48];
    Triple16 Triple_48;
    std::uint8_t Pad58[0xe0];
    std::int32_t Mode_138;
    std::uint32_t Value_13c;
    std::uint32_t Value_140;
    float Float_144;
    std::uint8_t Pad148[0x8];
    std::uint8_t Flag_150;
};
static_assert(offsetof(PairFieldsObject, Triple_48) == 0x48);
static_assert(offsetof(PairFieldsObject, Mode_138) == 0x138);
static_assert(offsetof(PairFieldsObject, Value_13c) == 0x13c);
static_assert(offsetof(PairFieldsObject, Value_140) == 0x140);
static_assert(offsetof(PairFieldsObject, Float_144) == 0x144);
static_assert(offsetof(PairFieldsObject, Flag_150) == 0x150);

// Object whose field at +0x50 is read by PairFieldsObject setters.
struct Keyed50 {
    std::uint8_t Pad0[0x50];
    std::uint32_t Key_50;
};
static_assert(offsetof(Keyed50, Key_50) == 0x50);

// Object with two flag bytes, two dwords at +0x2e8, a key at +0x2f4 and a
// value at +0x2f8.
struct ScaledCounterObject {
    std::uint8_t Pad0[0x2e2];
    std::uint8_t Flag_2e2;
    std::uint8_t Flag_2e3;
    std::uint8_t Pad2e4[0x4];
    std::int32_t Value_2e8;
    std::int32_t Value_2ec;
    std::uint8_t Pad2f0[0x4];
    std::int32_t Key_2f4;
    std::int32_t Value_2f8;
};
static_assert(offsetof(ScaledCounterObject, Flag_2e2) == 0x2e2);
static_assert(offsetof(ScaledCounterObject, Flag_2e3) == 0x2e3);
static_assert(offsetof(ScaledCounterObject, Value_2e8) == 0x2e8);
static_assert(offsetof(ScaledCounterObject, Value_2ec) == 0x2ec);
static_assert(offsetof(ScaledCounterObject, Key_2f4) == 0x2f4);
static_assert(offsetof(ScaledCounterObject, Value_2f8) == 0x2f8);

// Global object at 0x140b15418 whose int32 at +0x10 is read.
struct GlobalWithInt10 {
    std::uint8_t Pad0[0x10];
    std::int32_t Value_10;
};
static_assert(offsetof(GlobalWithInt10, Value_10) == 0x10);

// Table of 16-byte records; the first qword of the record at index is returned.
struct Pair16 {
    std::uint64_t First_0;
    std::uint64_t Second_8;
};
static_assert(sizeof(Pair16) == 0x10);

struct Pair16Owner {
    std::uint8_t Pad0[0x28];
    Pair16* Items_28;
};
static_assert(offsetof(Pair16Owner, Items_28) == 0x28);

// Entry whose key is a qword at +0x298 (an object pointer's key field).
struct Keyed298 {
    std::uint8_t Pad0[0x298];
    std::uintptr_t Key_298;
};
static_assert(offsetof(Keyed298, Key_298) == 0x298);

// Owner with two arrays of Keyed298 pointers, each with an int count.
struct TwoListOwner {
    std::uint8_t Pad0[0x158];
    Keyed298** First_158;
    std::int32_t Count_160;
    std::uint8_t Pad164[0xc];
    Keyed298** Second_170;
    std::int32_t Count_178;
};
static_assert(offsetof(TwoListOwner, First_158) == 0x158);
static_assert(offsetof(TwoListOwner, Count_160) == 0x160);
static_assert(offsetof(TwoListOwner, Second_170) == 0x170);
static_assert(offsetof(TwoListOwner, Count_178) == 0x178);

// Owner with an array of qword values at +0x110 and its int32 count at +0x118.
struct ValueArrayOwner {
    std::uint8_t Pad0[0x110];
    std::uintptr_t* Values_110;
    std::int32_t Count_118;
};
static_assert(offsetof(ValueArrayOwner, Values_110) == 0x110);
static_assert(offsetof(ValueArrayOwner, Count_118) == 0x118);

// Object of 0x80-byte-or-larger with a buffer triple at +0..+0x10, a qword at
// +0x18, a dword at +0x20, a block cleared at +0x2c..+0x43, a dword -1 at
// +0x48 and a flag byte at +0x50.
struct BufferedRecord {
    void* Buffer_0;
    void* Buffer_8;
    void* Buffer_10;
    std::uint64_t Qword_18;
    std::int32_t Int_20;
    std::uint8_t Pad24[0x8];
    std::uint32_t Cleared_2c[6];
    std::uint8_t Pad44[0x4];
    std::int32_t Int_48;
    std::uint8_t Pad4c[0x4];
    std::uint8_t Flag_50;
};
static_assert(offsetof(BufferedRecord, Buffer_10) == 0x10);
static_assert(offsetof(BufferedRecord, Qword_18) == 0x18);
static_assert(offsetof(BufferedRecord, Int_20) == 0x20);
static_assert(offsetof(BufferedRecord, Cleared_2c) == 0x2c);
static_assert(offsetof(BufferedRecord, Int_48) == 0x48);
static_assert(offsetof(BufferedRecord, Flag_50) == 0x50);

// Named record: a std::string-like text (inline at +0 when the capacity is
// below 16, otherwise the heap pointer at +0), its size at +0x10 and capacity
// at +0x18, and a qword result at +0x20.
struct NamedRecord {
    union {
        char* Heap_0;
        char Inline_0[0x10];
    };
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
    std::uint64_t Value_20;
};
static_assert(offsetof(NamedRecord, Size_10) == 0x10);
static_assert(offsetof(NamedRecord, Capacity_18) == 0x18);
static_assert(offsetof(NamedRecord, Value_20) == 0x20);

// Record of a qword result at +0 and a C string pointer at +8.
struct NamePointerRecord {
    std::uint64_t Value_0;
    const char* Name_8;
};
static_assert(offsetof(NamePointerRecord, Name_8) == 0x8);

// Intrusive list node: next pointer at +0 and a stored object pointer at +0x18.
struct ObjectListNode {
    ObjectListNode* Next_0;
    std::uint8_t Pad8[0x10];
    void* Object_18;
};
static_assert(offsetof(ObjectListNode, Object_18) == 0x18);

// List header whose sentinel pointer is at +8.
struct ObjectListHeader {
    std::uint8_t Pad0[0x8];
    ObjectListNode* Head_8;
};
static_assert(offsetof(ObjectListHeader, Head_8) == 0x8);

struct ObjectListOwner348 {
    std::uint8_t Pad0[0x340];
    ObjectListHeader List_340;
};
static_assert(offsetof(ObjectListOwner348, List_340) == 0x340);

// Intrusive list node with a stored object pointer at +0x30.
struct ObjectListNodeF0 {
    ObjectListNodeF0* Next_0;
    std::uint8_t Pad8[0x28];
    void* Object_30;
};
static_assert(offsetof(ObjectListNodeF0, Object_30) == 0x30);

struct ObjectListHeaderF0 {
    std::uint8_t Pad0[0x8];
    ObjectListNodeF0* Head_8;
};
static_assert(offsetof(ObjectListHeaderF0, Head_8) == 0x8);

struct ObjectListOwnerF0 {
    std::uint8_t Pad0[0x8];
    ObjectListHeaderF0 List_8;
};
static_assert(offsetof(ObjectListOwnerF0, List_8) == 0x8);

// Owner whose tree header lives at +8 (passed by address) and whose sentinel
// pointer is at +0x10.
struct MapLookupOwner {
    std::uint8_t Pad0[0x8];
    std::uint8_t Tree_8[0x8];
    void* Head_10;
};
static_assert(offsetof(MapLookupOwner, Head_10) == 0x10);

// Result of the tree search helper: the found node pointer at +8.
struct MapSearchResult {
    std::uint8_t Pad0[0x8];
    void* Node_8;
};
static_assert(offsetof(MapSearchResult, Node_8) == 0x8);

// Tree node with a qword value at +0x30.
struct MapNodeValue {
    std::uint8_t Pad0[0x30];
    std::uint64_t Value_30;
};
static_assert(offsetof(MapNodeValue, Value_30) == 0x30);

// ---- helpers ----------------------------------------------------------------

// cvttss2si with a 64-bit destination: NaN and out-of-range values produce the
// "integer indefinite" value 0x8000000000000000.
std::int64_t Truncate_Float_To_Int64(float value) {
    if (value >= -9223372036854775808.0f && value < 9223372036854775808.0f) {
        return static_cast<std::int64_t>(value);
    }
    return std::numeric_limits<std::int64_t>::min();
}

// ---- 0x1404b3ad0 -----------------------------------------------------------
// Original name unknown. Increments the counter at index in the table at +0x20
// when the table pointer is set; index is a signed int32.
void Increment_Counter_Table_Entry(void* self, std::int32_t index) {
    events::Increment_Counter(self,index);
}
// Registration lives in events/queue.cpp.

// ---- 0x1404b3af0 -----------------------------------------------------------
// Original name unknown. Returns the counter at index, or 0 when the table
// pointer at +0x20 is null.
std::uint32_t Get_Counter_Table_Entry_Or_Zero(void* self, std::int32_t index) {
    return events::Event_Count(self,index);
}
// Registration lives in events/queue.cpp.

// ---- 0x1404b5320 -----------------------------------------------------------
// Original name unknown. When both pointer arguments are non-null, sets mode 1
// and copies the +0x50 key of the third argument to +0x13c and of the second
// argument to +0x140.
void Set_Mode_And_Keys_From_Pair(void* self, void* second, void* third) {
    auto* object = static_cast<PairFieldsObject*>(self);
    if (second != nullptr && third != nullptr) {
        object->Mode_138 = 1;
        object->Value_13c = static_cast<Keyed50*>(third)->Key_50;
        object->Value_140 = static_cast<Keyed50*>(second)->Key_50;
    }
}
REIMPL_REPLACE(0x1404b5320, Set_Mode_And_Keys_From_Pair);

// ---- 0x1404bdf40 -----------------------------------------------------------
// Copies a 16-byte value (qword, dword, dword) and returns the destination.
void* Copy_Triple16(void* dst, const void* src) {
    *static_cast<Triple16*>(dst) = *static_cast<const Triple16*>(src);
    return dst;
}
REIMPL_REPLACE(0x1404bdf40, Copy_Triple16);

// ---- 0x1404b5480 -----------------------------------------------------------
// Original name unknown. When the record at +0x48 gets source (its qword at +0
// must be non-zero) and third is non-null: mode 2, key of third to +0x13c,
// the 4th argument to +0x140, copy source to +0x48, the float to +0x144 and
// the byte to +0x150. The float is the 5th argument (stack slot), the object
// pointer the 6th.
void Set_Mode2_Record_And_Copy_Source(void* self, const Triple16* source, std::uint8_t flag,
                                      std::uint32_t value, float scale, void* keyed) {
    auto* object = static_cast<PairFieldsObject*>(self);
    if (keyed != nullptr && source->Qword_0 != 0) {
        object->Mode_138 = 2;
        object->Value_13c = static_cast<Keyed50*>(keyed)->Key_50;
        object->Value_140 = value;
        Copy_Triple16(&object->Triple_48, source);
        object->Float_144 = scale;
        object->Flag_150 = flag;
    }
}
REIMPL_REPLACE(0x1404b5480, Set_Mode2_Record_And_Copy_Source);

// ---- 0x1404b6c50 -----------------------------------------------------------
// Original name unknown. Clears the two flag bytes, the qword at +0x2e8 and
// sets the dword at +0x2f8 to -1.
void Reset_Scaled_Counter_State(void* self) {
    auto* object = static_cast<ScaledCounterObject*>(self);
    object->Flag_2e2 = 0;
    object->Flag_2e3 = 0;
    object->Value_2e8 = 0;
    object->Value_2ec = 0;
    object->Value_2f8 = -1;
}
REIMPL_REPLACE(0x1404b6c50, Reset_Scaled_Counter_State);

// ---- 0x1404b72e0 -----------------------------------------------------------
// Original name unknown. When neither flag byte is 1 and the key is -1: sets
// flag 2e2, stores value at +0x2f8, reads the int at +0x10 of the global at
// 0x140b15418 (0 when the global is null) into +0x2e8, and stores
// base + (int)(float(global int at 0x140b0a340) * scale) into +0x2ec. Returns
// true when it ran.
bool Try_Begin_Scaled_Counter(void* self, float scale, std::uint32_t value) {
    auto* object = static_cast<ScaledCounterObject*>(self);
    if (object->Flag_2e2 == 1 || object->Flag_2e3 == 1 || object->Key_2f4 != -1) {
        return false;
    }
    object->Flag_2e2 = 1;
    object->Value_2f8 = static_cast<std::int32_t>(value);
    auto* global = *engine::modes::Manager_Field<GlobalWithInt10*,0x38>();
    std::int32_t base = (global != nullptr) ? global->Value_10 : 0;
    object->Value_2e8 = base;
    float product = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * scale;
    std::int64_t truncated = Truncate_Float_To_Int64(product);
    object->Value_2ec = static_cast<std::int32_t>(static_cast<std::uint32_t>(truncated) +
                                                  static_cast<std::uint32_t>(base));
    return true;
}
REIMPL_REPLACE(0x1404b72e0, Try_Begin_Scaled_Counter);

// ---- 0x1404b80b0 -----------------------------------------------------------
// Original name unknown. Returns the first qword of the 16-byte record at index
// in the table at +0x28.
std::uint64_t Get_Record16_First_Qword(void* self, std::int32_t index) {
    auto* owner = static_cast<Pair16Owner*>(self);
    return owner->Items_28[static_cast<std::ptrdiff_t>(index)].First_0;
}
REIMPL_REPLACE(0x1404b80b0, Get_Record16_First_Qword);

// ---- 0x1404b82c0 -----------------------------------------------------------
// Original name unknown. Counts the entries of both pointer arrays (at +0x158
// with count +0x160, and at +0x170 with count +0x178) whose object has the key
// qword at +0x298 equal to key. Returns true when the total count is positive.
bool Has_Two_Lists_Containing_Key(void* self, std::uintptr_t key) {
    auto* owner = static_cast<TwoListOwner*>(self);
    std::int32_t matches = 0;
    for (std::int32_t i = 0; i < owner->Count_160; ++i) {
        Keyed298* entry = owner->First_158[i];
        if (entry != nullptr && entry->Key_298 == key) {
            ++matches;
        }
    }
    for (std::int32_t i = 0; i < owner->Count_178; ++i) {
        Keyed298* entry = owner->Second_170[i];
        if (entry != nullptr && entry->Key_298 == key) {
            ++matches;
        }
    }
    return matches > 0;
}
REIMPL_REPLACE(0x1404b82c0, Has_Two_Lists_Containing_Key);

// ---- 0x1404b83d0 -----------------------------------------------------------
// Original name unknown. Returns true when value is one of the count (+0x118)
// qwords in the array at +0x110.
bool Pointer_Array_Contains(void* self, std::uintptr_t value) {
    auto* owner = static_cast<ValueArrayOwner*>(self);
    for (std::int32_t i = 0; i < owner->Count_118; ++i) {
        if (owner->Values_110[i] == value) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1404b83d0, Pointer_Array_Contains);

// ---- 0x1404c0ac0 -----------------------------------------------------------
// Original name unknown. Frees the three buffers at +0, +8 and +0x10 (each
// pointer is cleared after its free) and resets the remaining fields.


// ---- 0x1404c0ec0 -----------------------------------------------------------
// Original name unknown. Calls 0x1404c1000 with the two floats in order: when
// p3 > p4 the call receives p3 with flags (false, true, false, true), otherwise
// it receives p4 with flags (false, true, true, true). The 5th argument passes
// through as the 4th argument of the callee.


// ---- 0x1404c5620 -----------------------------------------------------------
// Original name unknown. For each record in the global array (count at
// 0x140a2bb70, pointers at 0x140a2bb68) with a non-empty name: if the name is
// "None" the qword at +0x20 is cleared, otherwise it is set to the result of
// 0x1402d1e50 on the global at 0x140b27dc0 and the record.
void Resolve_Named_Records_1402d1e50() {
    audio::Resolve_Music_References(&audio::Music_Database(), audio::Find_Music_Event_Text);
}
REIMPL_REPLACE(0x1404c5620, Resolve_Named_Records_1402d1e50);

// ---- 0x1404c56c0 -----------------------------------------------------------
// Original name unknown. For each record in the global array (count at
// 0x140a2bb40, pointers at 0x140a2bb38) with a name at +8: "None" clears the
// qword at +0, otherwise +0 becomes the result of 0x1402d48e0 on the global at
// 0x140b27e60 and the name.
void Resolve_Name_Pointer_Records_1402d48e0() {
    audio::Resolve_SFX_References(*audio::Primary_Sound_Manager_Field<audio::SoundManagerStorage,0x0>());
}
REIMPL_REPLACE(0x1404c56c0, Resolve_Name_Pointer_Records_1402d48e0);

// ---- 0x1404c5750 -----------------------------------------------------------
// Original name unknown. Same walk as 0x1404c5620 over the global array at
// 0x140a2bb58 (count) and 0x140a2bb50 (pointers), resolving through 0x140320a50
// on the global at 0x140b2b300 with flag 1.
void Resolve_Named_Records_140320a50() {
    foundation::Resolve_Primary_Speech_References();
}
REIMPL_REPLACE(0x1404c5750, Resolve_Named_Records_140320a50);

// ---- 0x1404d74c0 -----------------------------------------------------------
// Original name unknown. Walks the object list at +0x340 (sentinel at +0x348).
// Each node's object is destroyed (0x140526d00, then a 0x2f8-byte delete) and
// the node's pointer cleared. Then the identity map at the list header is
// cleared (recovered as foundation::clear_identity_map). Declared void: the
// original tail-jumps to that routine, whose return value is unused.

// ---- 0x1404e9a60 -----------------------------------------------------------
// Original name unknown. The key is a std::string; its Schrage hash (the first
// argument of the hash is unused) is passed to 0x14011f570, which searches the
// tree at +8. Returns the qword at +0x30 of the found node, or 0 when the lookup
// yields the sentinel at +0x10.
std::uint64_t Map_Find_Value_Or_Zero(void* self,const std::string* key) {return reinterpret_cast<std::uint64_t>(engine::ai::Find_Personality(self,reinterpret_cast<const game_stl::String*>(key)));}
REIMPL_REPLACE(0x1404e9a60, Map_Find_Value_Or_Zero);

// ---- 0x1404ea310 -----------------------------------------------------------
// Original name unknown. Walks the object list whose header is at +8 (sentinel
// pointer at +0x10). Each node's object at +0x30 is destroyed (0x14060f160,
// then a 0xf0-byte delete). The list is then tidied through 0x140145610, which
// is recovered as statics::Clear_Hash_Map. Declared void: the original
// tail-jumps to that routine, whose return value is unused.
void Destroy_Object_List_0xf0(void* self) {engine::ai::Clear_Personality_Manager(self);}
REIMPL_REPLACE(0x1404ea310, Destroy_Object_List_0xf0);

}  // namespace

namespace leaf {
bool Try_Begin_Scaled_Counter(void* self, float scale, std::uint32_t value) { return ::Try_Begin_Scaled_Counter(self, scale, value); }
}
namespace leaf { bool Has_Two_Lists_Containing_Key_Entry(void* self, std::uintptr_t key) { return Has_Two_Lists_Containing_Key(self, key); } }  // 0x1404b82c0

void audio::Resolve_Primary_Music_References() { Resolve_Named_Records_1402d1e50(); }

namespace leaf { bool Planet_Type_List_Contains(void* owner,void* value) {
    return Pointer_Array_Contains(owner,reinterpret_cast<std::uintptr_t>(value));
} }
