#include "game/audio/music_database.hpp"
#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
namespace {
int Index_Userdata(lua50::lua_State* L){return static_cast<int>(leaf::Lua_Lookup_Member_WN(L));}
int Call_Userdata(lua50::lua_State* L){return leaf::Lua_Invoke_User_Function_YS(L);}
int Collect_Userdata(lua50::lua_State* L){return static_cast<int>(leaf::Lua_Userdata_Clear_Native_OT(L));}
int Format_Userdata(lua50::lua_State* L){return static_cast<int>(leaf::Push_Formatted_Script_Value_WP(L));}
int Compare_Userdata(lua50::lua_State* L){return static_cast<int>(leaf::Lua_Compare_Values_WK(L));}
}
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet.hpp"
// Ready-retry group kq. Original names are unknown except RTTI PacketClass.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jq/leaf_api_jq.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/net/bit_stream.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace leaf { void Tidy_Two_Game_Strings_JL(void*); }
namespace {
#define KQ_FIELD(type, field, offset) static_assert(offsetof(type, field) == offset)
// SplineClass: point vector and three cubic-coefficient vectors, then durations;
// evidence: 0x14022fe70 indexes points by 12 and coefficients by 16 bytes.
struct Point { float X, Y, Z; };
struct Cubic { float A, B, C, D; };
struct Spline {
    std::uint8_t Unknown00[0x10];
    game_stl::Vector<Point> Points;
    game_stl::Vector<Cubic> X, Y, Z;
    game_stl::Vector<float> Durations;
};
KQ_FIELD(Spline, Points, 0x10); KQ_FIELD(Spline, X, 0x28);
KQ_FIELD(Spline, Y, 0x40); KQ_FIELD(Spline, Z, 0x58);
KQ_FIELD(Spline, Durations, 0x70);
static_assert(sizeof(Point) == 12); static_assert(sizeof(Cubic) == 16);

// 0x140239500: tree node links, nil byte, CRC key, then two strings and values.
struct NameValue {
    game_stl::String First, Second;
    std::uint32_t A, B;
    std::uint8_t Flag;
    std::uint8_t Unknown49[7];
    std::uint64_t Zero;
};
KQ_FIELD(NameValue, First, 0); KQ_FIELD(NameValue, Second, 0x20);
KQ_FIELD(NameValue, A, 0x40); KQ_FIELD(NameValue, B, 0x44);
KQ_FIELD(NameValue, Flag, 0x48); KQ_FIELD(NameValue, Zero, 0x50);
struct NameNode {
    NameNode* Left; NameNode* Parent; NameNode* Right;
    std::uint8_t Color, Nil; std::uint8_t Unknown1a[6];
    std::uint32_t Key; std::uint8_t Unknown24[4];
    game_stl::String First, Second;
    std::uint32_t A, B; std::uint8_t Flag;
    std::uint8_t Unknown71[7]; std::uint32_t C, D;
};
KQ_FIELD(NameNode, Left, 0); KQ_FIELD(NameNode, Parent, 8);
KQ_FIELD(NameNode, Right, 0x10); KQ_FIELD(NameNode, Nil, 0x19);
KQ_FIELD(NameNode, Key, 0x20); KQ_FIELD(NameNode, First, 0x28);
KQ_FIELD(NameNode, Second, 0x48); KQ_FIELD(NameNode, A, 0x68);
KQ_FIELD(NameNode, B, 0x6c); KQ_FIELD(NameNode, Flag, 0x70);
KQ_FIELD(NameNode, C, 0x78); KQ_FIELD(NameNode, D, 0x7c);
struct NameTree { NameNode* Head; };
KQ_FIELD(NameTree, Head, 0);


// 0x14027f9a0: parallel DynamicVectorClass arrays of IDs and pointers.
struct PairOwner {
    std::uint8_t Unknown00[0x330];
    DynamicVectorClass<std::int32_t> Ids;
    DynamicVectorClass<void*> Objects;
};
KQ_FIELD(PairOwner, Ids, 0x330); KQ_FIELD(PairOwner, Objects, 0x348);
struct IdLists { std::uint8_t Unknown00[0x90]; DynamicVectorClass<std::int32_t> Lists[10]; };
KQ_FIELD(IdLists, Lists, 0x90);
struct IdObject {
    std::uint8_t Unknown00[0x50]; std::int32_t Id;
    std::uint8_t Unknown54[0x25c]; IdObject* Related;
    std::uint8_t Unknown2b8[0x79]; std::uint8_t ListIndex;
    std::uint8_t Unknown332[0x16]; std::uint8_t RelatedIndex;
};
KQ_FIELD(IdObject, Id, 0x50); KQ_FIELD(IdObject, Related, 0x2b0);
KQ_FIELD(IdObject, ListIndex, 0x331); KQ_FIELD(IdObject, RelatedIndex, 0x348);
struct KeyRecord {
    std::uint32_t A, B, C, Unknown0c;
    std::uint8_t Key[0x20];
};
static_assert(sizeof(KeyRecord) == 0x30);
KQ_FIELD(KeyRecord, A, 0); KQ_FIELD(KeyRecord, B, 4);
KQ_FIELD(KeyRecord, C, 8); KQ_FIELD(KeyRecord, Key, 0x10);

// Queue owner destroyed at 0x1402c08e0: four dword dynamic vectors and strings.
struct PlayerQueue {
    std::uint8_t Unknown00[0x58];
    foundation::AnyDynamicVector A, B, C, D;
    std::uint8_t UnknownB8[8];
    game_stl::String S0, S1, S2;
    std::uint8_t Unknown120[8]; game_stl::String S3;
    std::uint8_t Unknown148[8]; foundation::AnyDynamicVector Players;
};
KQ_FIELD(PlayerQueue, A, 0x58); KQ_FIELD(PlayerQueue, B, 0x70);
KQ_FIELD(PlayerQueue, C, 0x88); KQ_FIELD(PlayerQueue, D, 0xa0);
KQ_FIELD(PlayerQueue, S0, 0xc0); KQ_FIELD(PlayerQueue, S1, 0xe0);
KQ_FIELD(PlayerQueue, S2, 0x100); KQ_FIELD(PlayerQueue, S3, 0x128);
KQ_FIELD(PlayerQueue, Players, 0x150);
struct MapVectors {
    std::uint8_t Active; std::uint8_t Unknown01[3];
    std::uint32_t Zero, One; std::int32_t MinusOne;
    foundation::IdentityMap Map;
    game_stl::Vector<void*> First, Second;
    std::uint8_t Flag; std::uint8_t Unknown81[7];
    game_stl::Vector<std::uint32_t> Third;
};
KQ_FIELD(MapVectors, Active, 0); KQ_FIELD(MapVectors, Zero, 4);
KQ_FIELD(MapVectors, One, 8); KQ_FIELD(MapVectors, MinusOne, 0xc);
KQ_FIELD(MapVectors, Map, 0x10); KQ_FIELD(MapVectors, First, 0x50);
KQ_FIELD(MapVectors, Second, 0x68); KQ_FIELD(MapVectors, Flag, 0x80);
KQ_FIELD(MapVectors, Third, 0x88);
struct HashNode {
    HashNode* Next; HashNode* Prev;
    std::uint32_t Key, Unknown14; void* Value;
};
KQ_FIELD(HashNode, Prev, 8); KQ_FIELD(HashNode, Key, 0x10); KQ_FIELD(HashNode, Value, 0x18);
struct Bucket { HashNode* First; HashNode* Last; };
KQ_FIELD(Bucket, First, 0); KQ_FIELD(Bucket, Last, 8); static_assert(sizeof(Bucket) == 16);
struct NameHash {
    std::uint8_t Unknown00[0x18]; HashNode* Head; std::uint64_t Count;
    Bucket* Buckets; std::uint8_t Unknown30[0x10]; std::uint64_t Mask;
};
KQ_FIELD(NameHash, Head, 0x18); KQ_FIELD(NameHash, Count, 0x20);
KQ_FIELD(NameHash, Buckets, 0x28); KQ_FIELD(NameHash, Mask, 0x40);
struct NamedSlot {
    void* Object; std::uint8_t Active; std::uint8_t Unknown09[0x1f];
    char Name[0x40];
};
KQ_FIELD(NamedSlot, Object, 0); KQ_FIELD(NamedSlot, Active, 8);
KQ_FIELD(NamedSlot, Name, 0x28); static_assert(sizeof(NamedSlot) == 0x68);
struct NamedSlots { std::uint8_t Unknown00[0x2288]; NamedSlot Slots[10]; };
KQ_FIELD(NamedSlots, Slots, 0x2288);
struct LevelRecord { DynamicVectorClass<void*> Normal, Type2, Type1, Type3, Unknown, Linked; };
static_assert(sizeof(LevelRecord) == 0x90);
KQ_FIELD(LevelRecord, Normal, 0); KQ_FIELD(LevelRecord, Type2, 0x18);
KQ_FIELD(LevelRecord, Type1, 0x30); KQ_FIELD(LevelRecord, Type3, 0x48);
KQ_FIELD(LevelRecord, Linked, 0x78);
struct LevelOwner { std::uint8_t Unknown00[0x680]; LevelRecord Levels[13]; };
KQ_FIELD(LevelOwner, Levels, 0x680);
struct LinkedObject { std::uint8_t Unknown00[0x40]; void* Link; };
KQ_FIELD(LinkedObject, Link, 0x40);
struct NameEntry { game_stl::String* Name; };
KQ_FIELD(NameEntry, Name, 0);
struct NameArray { std::uint8_t Unknown00[0x60]; game_stl::Vector<NameEntry*> Entries; };
KQ_FIELD(NameArray, Entries, 0x60);

// Array-cookie layouts and records at 0x140322bf0/d50/eb0.
struct AmbientEntry { game_stl::String First, Second; std::uint8_t Unknown40[8]; };
struct WeatherIntermittent { game_stl::String First, Second; std::uint8_t Unknown40[0x10]; };
struct WeatherLoop { game_stl::String First; std::uint8_t Unknown20[8]; game_stl::String Second; };
static_assert(sizeof(AmbientEntry) == 0x48); static_assert(sizeof(WeatherIntermittent) == 0x50);
static_assert(sizeof(WeatherLoop) == 0x48);
KQ_FIELD(AmbientEntry, First, 0); KQ_FIELD(AmbientEntry, Second, 0x20);
KQ_FIELD(WeatherIntermittent, First, 0); KQ_FIELD(WeatherIntermittent, Second, 0x20);
KQ_FIELD(WeatherLoop, First, 0); KQ_FIELD(WeatherLoop, Second, 0x28);
template<class T> struct CookieArray { std::uint64_t Count; T Elements[1]; };
static_assert(offsetof(CookieArray<AmbientEntry>, Elements) == 8);
static_assert(offsetof(CookieArray<WeatherIntermittent>, Elements) == 8);
static_assert(offsetof(CookieArray<WeatherLoop>, Elements) == 8);
struct IntermittentEffect {
    std::uint8_t Unknown00[4]; std::int32_t State;
    std::uint8_t Unknown08[0x28]; std::uint8_t Enabled; std::uint8_t Unknown31[3];
    std::uint32_t Kind; float Chance; std::uint8_t Unknown3c[0xc];
    void* Effect; float Minimum, Maximum; std::int32_t Countdown;
};
KQ_FIELD(IntermittentEffect, State, 4); KQ_FIELD(IntermittentEffect, Enabled, 0x30);
KQ_FIELD(IntermittentEffect, Kind, 0x34); KQ_FIELD(IntermittentEffect, Chance, 0x38);
KQ_FIELD(IntermittentEffect, Effect, 0x48); KQ_FIELD(IntermittentEffect, Minimum, 0x50);
KQ_FIELD(IntermittentEffect, Maximum, 0x54); KQ_FIELD(IntermittentEffect, Countdown, 0x58);

void Copy_Upper(char* target, const char* source) {
    char value;
    do { value = *source++; *target++ = value; } while (value != 0);
}
std::uint32_t Upper_CRC(char* buffer) {
    foundation::Uppercase(buffer);
    return leaf::crc32_bytes_Entry(buffer, static_cast<std::uint32_t>(std::strlen(buffer)), 0);
}
void* Append_Pointer(DynamicVectorClass<void*>* v, void* value) {
    const auto capacity = v->VectorMax;
    if (v->ActiveCount >= capacity) {
        const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
        leaf::Resize_Pointer_Vector_BV(v, static_cast<std::uint32_t>(capacity + growth), 0, 1);
    }
    auto* storage = v->Vector;
    storage[v->ActiveCount] = value;
    ++v->ActiveCount;
    return storage;
}
template<class T> void* Delete_Entries(void* object, std::uint32_t flags, void (*tidy)(void*)) {
    auto* first = static_cast<T*>(object);
    if ((flags & 2) == 0) {
        tidy(object);
        if (flags & 1) game_stl::Game_Delete(object, sizeof(T));
        return object;
    }
    // MSVC new[] cookie is exactly one qword before the first element.
    auto* cookie = reinterpret_cast<CookieArray<T>*>(static_cast<std::uint64_t*>(object) - 1);
    auto* end = first + cookie->Count;
    for (std::uint64_t n = cookie->Count; n != 0; --n) {
        --end;
        game_stl::Tidy(&end->Second);
        game_stl::Tidy(&end->First);
    }
    if (flags & 1) game_stl::Game_Delete(cookie,cookie->Count * sizeof(T) + 8);
    return cookie;
}
} // namespace

namespace leaf {
bool Evaluate_Spline_KQ(void* object, float distance, float* output, std::int32_t* previous, std::int32_t* current) {
    auto* spline = static_cast<Spline*>(object);
    if (output == nullptr) return false;
    const auto count = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(spline->Points.Last) -
        reinterpret_cast<std::uintptr_t>(spline->Points.First)) / 12;
    if (static_cast<std::uint64_t>(count) < 1) return false;
    const auto segments = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1);
    if (segments <= 0) return false;
    float total = 0.0f;
    auto* durations = spline->Durations.First;
    const auto duration_count = static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(spline->Durations.Last) -
        reinterpret_cast<std::intptr_t>(durations)) >> 2);
    for (std::int32_t i = 0; i < segments; ++i) {
        if (i >= duration_count) continue;
        const float length = durations[i];
        if (total + length > distance) {
            const float t = (distance - total) / durations[i];
            const Cubic x = spline->X.First[i], y = spline->Y.First[i], z = spline->Z.First[i];
            const float ox = ((t * x.D + x.C) * t + x.B) * t + x.A;
            const float oy = ((t * y.D + y.C) * t + y.B) * t + y.A;
            const float oz = ((t * z.D + z.C) * t + z.B) * t + z.A;
            output[0] = ox; output[1] = oy; output[2] = oz;
            if (previous) *previous = i - 1;
            if (current) *current = i;
            return true;
        }
        total = total + length;
    }
    return false;
}
REIMPL_REPLACE(0x14022fe70, leaf::Evaluate_Spline_KQ);





int Set_Wrapper_Metatable_KQ(void* object) {
    auto* L = static_cast<lua50::lua_State*>(object);
    if (lua_getmetatable(L, -1) == 0) {
        lua_pushlstring(L, "LuaWrapperMetaTable", 19);
        lua_gettable(L, -10001);
        if (lua_type(L, -1) != 5) {
            lua_settop(L, -2);
            lua_pushlstring(L, "LuaWrapperMetaTable", 19);
            lua_newtable(L);
            const char* keys[] = {"__index", "__call", "__gc", "__tostring", "__eq"};
            const std::size_t lengths[] = {7, 6, 4, 10, 4};
            const lua50::lua_CFunction callbacks[] = {Index_Userdata, Call_Userdata, Collect_Userdata, Format_Userdata, Compare_Userdata};
            for (std::size_t i = 0; i != 5; ++i) {
                lua_pushlstring(L, keys[i], lengths[i]);
                lua_pushcclosure(L, callbacks[i], 0);
                lua_rawset(L, -3);
            }
            lua_settable(L, -10001);
            lua_pushlstring(L, "LuaWrapperMetaTable", 19);
            lua_gettable(L, -10001);
        }
    }
    return lua_setmetatable(L, -2);
}
REIMPL_REPLACE(0x14024bfb0, leaf::Set_Wrapper_Metatable_KQ);

void* Construct_String_At_KQ(void*, void* destination, const void* source) {
    auto* dst = static_cast<game_stl::String*>(destination);
    const auto* src = static_cast<const game_stl::String*>(source);
    dst->Pointer = nullptr; dst->Size = 0; dst->Capacity = 0;
    const auto count = src->Size;
    const char* data = src->c_str();
    if (count < 16) {
        std::memcpy(dst->Buffer, data, 16);
        dst->Size = count; dst->Capacity = 15;
        return nullptr; // xor eax,eax survives the short-string path.
    }
    auto capacity = count | 15;
    if (capacity > 0x7fffffffffffffffull) capacity = 0x7fffffffffffffffull;
    dst->Pointer = static_cast<char*>(game_stl::Allocate_Bytes(capacity + 1));
    void* result = std::memmove(dst->Pointer, data, static_cast<std::size_t>(count + 1));
    dst->Size = count; dst->Capacity = capacity;
    return result;
}
REIMPL_REPLACE(0x14024ce00, leaf::Construct_String_At_KQ);

bool Add_Unique_Pair_KQ(void* object, std::int32_t id, void* value) {
    auto* p = static_cast<PairOwner*>(object);
    const auto count = p->Ids.ActiveCount;
    auto* ids = p->Ids.Vector;
    for (std::int32_t i = 0; i < count; ++i)
        if (ids[i] == id && p->Objects.Vector[i] == value) return false;
    const auto capacity = p->Ids.VectorMax;
    if (p->Ids.ActiveCount >= capacity) {
        const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
        foundation::set_dword_vector_capacity(&p->Ids, static_cast<std::uint32_t>(capacity + growth), 0, 1);
    }
    p->Ids.Vector[p->Ids.ActiveCount] = id; ++p->Ids.ActiveCount;
    Append_Pointer(&p->Objects, value);
    return true;
}
REIMPL_REPLACE(0x14027f9a0, leaf::Add_Unique_Pair_KQ);

void Remove_Object_Ids_KQ(void* object, void* value) {
    if (value == nullptr) return;
    auto* p = static_cast<IdObject*>(value);
    auto* owner = static_cast<IdLists*>(object);
    auto remove = [&](IdObject* target) {
        for (auto& list : owner->Lists) {
            auto* data = list.Vector;
            const auto count = list.ActiveCount;
            if (data == nullptr) continue;
            for (std::int32_t i = 0; i < count; ++i) {
                if (data[i] == target->Id) { Erase_Dword_Vector_BP(&list, i); break; }
            }
        }
    };
    remove(p);
    auto* related = p->Related;
    if (related != nullptr && related->RelatedIndex != 0xff) remove(related);
    if (object == Current_Pointer(::players::Primary_Field<void>())) p->ListIndex = 0xff;
}
REIMPL_REPLACE(0x140285f80, leaf::Remove_Object_Ids_KQ);

void* Rebuild_Key_Vector_KQ(void* object, std::uint64_t capacity) {
    auto* v = static_cast<game_stl::Vector<KeyRecord>*>(object);
    const auto count = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(v->Last) -
        reinterpret_cast<std::uintptr_t>(v->First)) / 0x30;
    auto* buffer = static_cast<KeyRecord*>(Allocate_Record30_Storage_KQ_Entry(reinterpret_cast<std::uintptr_t>(object), capacity));
    auto* last = v->Last;
    auto* output = buffer;
    for (auto* input = v->First; input != last; ++input, ++output) {
        output->A = input->A; output->B = input->B; output->C = input->C;
        Copy_Object_Key_Record_Entry(output->Key, input->Key);
    }
    return Reset_Key_Record_Vector_KQ_Entry(object, buffer, static_cast<std::uint64_t>(count), capacity);
}
REIMPL_REPLACE(0x140289190, leaf::Rebuild_Key_Vector_KQ);

void Destroy_Player_Queue_KQ(void* object) {
    events::Destroy_Scheduled_Queue(object);
}
// Registration lives in events/scheduled_queue.cpp.

void Reset_Map_Vectors_KQ(void* object) {
    audio::Destroy_Music_Manager(*static_cast<audio::Music_Manager*>(object));
}
REIMPL_REPLACE(0x1402d1cf0, leaf::Reset_Map_Vectors_KQ);


void Clear_Named_Slot_KQ(void* object, const char* name) {
    auto* owner = static_cast<NamedSlots*>(object);
    for (auto& slot : owner->Slots) {
        if (!slot.Active) continue;
        if (name == nullptr ? slot.Name[0] != 0 : std::strcmp(slot.Name, name) != 0) continue;
        if (reinterpret_cast<std::uintptr_t>(&slot) != 0) {
            Set_Flag_Pair(slot.Object, 1);
            slot.Active = 0; slot.Name[0] = 0;
        }
        return;
    }
}
REIMPL_REPLACE(0x1402f8dd0, leaf::Clear_Named_Slot_KQ);

// Callers ignore this result; preserve AL, including the pointer byte on the inline append path.
std::uint8_t Add_Object_By_Level_KQ(void* object, void* value, std::int32_t level, std::int32_t type) {
    if (level < 0) level = 0;
    if (level > 12) level = 12;
    auto& record = static_cast<LevelOwner*>(object)->Levels[level];
    if (type == 0) {
        auto* vector = static_cast<LinkedObject*>(value)->Link == nullptr ? &record.Normal : &record.Linked;
        void* copy = value;
        return static_cast<std::uint8_t>(Dynamic_Vector_Add_Pointer(vector, &copy));
    }
    DynamicVectorClass<void*>* vector;
    switch (type) {
        case 1: vector = &record.Type1; break;
        case 2: vector = &record.Type2; break;
        case 3: vector = &record.Type3; break;
        default: return 12; // EAX still contains the clamp constant on this exit.
    }
    return static_cast<std::uint8_t>(reinterpret_cast<std::uintptr_t>(Append_Pointer(vector, value)));
}
REIMPL_REPLACE(0x14030aca0, leaf::Add_Object_By_Level_KQ);

bool Save_Name_Hashes_KQ(void* object, void* writer_object) {
    if (writer_object == nullptr) return false;
    auto* owner = static_cast<NameArray*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(writer_object);
    auto count = static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(owner->Entries.Last) -
        reinterpret_cast<std::intptr_t>(owner->Entries.First)) >> 3);
    bool result = writer->Begin_Chunk(1);
    result = writer->Begin_Micro_Chunk(0) & result;
    result = writer->Write(&count, 4, nullptr) & result;
    result = writer->End_Micro_Chunk() & result;
    for (std::int32_t i = 0; i < count; ++i) {
        auto* entry = owner->Entries.First[i];
        if (entry == nullptr) continue;
        char buffer[256]; Copy_Upper(buffer, entry->Name->c_str());
        auto hash = Upper_CRC(buffer);
        result = writer->Begin_Micro_Chunk(1) & result;
        result = writer->Write(&hash, 4, nullptr) & result;
        result = writer->End_Micro_Chunk() & result;
    }
    return writer->End_Chunk() & result;
}
REIMPL_REPLACE(0x1403212b0, leaf::Save_Name_Hashes_KQ);

void* Delete_Ambient_Entries_KQ(void* object, std::uint32_t flags) {
    return Delete_Entries<AmbientEntry>(object, flags, Tidy_String_Pair_KQ_Entry);
}
REIMPL_REPLACE(0x140322bf0, leaf::Delete_Ambient_Entries_KQ);
void* Delete_Weather_Intermittent_KQ(void* object, std::uint32_t flags) {
    return Delete_Entries<WeatherIntermittent>(object, flags, Tidy_String_Pair_KQ_Entry);
}
REIMPL_REPLACE(0x140322d50, leaf::Delete_Weather_Intermittent_KQ);
void* Delete_Weather_Loop_KQ(void* object, std::uint32_t flags) {
    return Delete_Entries<WeatherLoop>(object, flags, Tidy_Two_Game_Strings_JL);
}
REIMPL_REPLACE(0x140322eb0, leaf::Delete_Weather_Loop_KQ);

void Update_Intermittent_Effect_KQ(void* object) {
    auto* p = static_cast<IntermittentEffect*>(object);
    if (!p->Enabled || p->State > 0 || p->Kind > 4) return;
    // COMISS/JA permits unordered values at both bounds, including NaN.
    if (0.0f > p->Chance || p->Chance > 1.0f) return;
    if (p->Countdown <= 0) return;
    --p->Countdown;
    if (p->Countdown > 0) return;
    auto* random = foundation::Free_Random_State_Field<std::uint32_t>();
    if (p->Effect != nullptr) {
        float position[3] = {*audio::Primary_Audio_Field<float,0x1000>(), *audio::Primary_Audio_Field<float,0x1004>(), *audio::Primary_Audio_Field<float,0x1008>()};
        float sine = foundation::random_range(random, 0.0f, 6.283185482025146484375f); // 0x140819b3c
        std::uint32_t bits; std::memcpy(&bits, &sine, 4);
        float cosine = 1.0f;
        if ((bits & 0x7f800000u) > 0x1d000000u) cosine = foundation::Cosine(sine);
        if ((bits & 0x7f800000u) > 0x1d000000u) sine = foundation::Sine(sine);
        const float y = sine * 50.0f + cosine * 0.0f;
        const float x = cosine * 50.0f - sine * 0.0f;
        position[0] = position[0] + x; position[1] = position[1] + y; position[2] = position[2] + 0.0f;
        Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(), p->Effect, position, nullptr, 0, 0);
    }
    const float next = foundation::random_range(random, p->Minimum, p->Maximum);
    p->Countdown = _mm_cvttss_si32(_mm_set_ss(next * static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())));
}
REIMPL_REPLACE(0x140325190, leaf::Update_Intermittent_Effect_KQ);
} // namespace leaf
