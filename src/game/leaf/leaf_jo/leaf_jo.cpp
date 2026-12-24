#include "game/foundation/quaternion_axis_table.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/converter_registry.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group jo: never-assigned routines whose direct callees are all recovered.
// Original names are unknown for all of them; the names here describe the behaviour.
// REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_d/leaf_api_d.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jo/leaf_api_jo.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

// Name hash (0x14011f9c0, leaf_a/string_hash.cpp). Its first argument is unused.
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string* name);

namespace {

// CRT sqrtf, acos and sin/cos (0x140776d48, 0x1407823c8, 0x140776650).
float Crt_Sqrt(float value) {
    return foundation::Square_Root(value);
}

float Crt_Acos(float value) {
    return reimpl::call<float>(0x1407823c8, value);
}

float Crt_Sin(float angle) {
    return foundation::Sine(angle);
}

std::uint32_t Float_Bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}

// The original tests the exponent bits against 0x1d000000 (unsigned): tiny values
// (sin(x) == x to the precision kept) skip the callee.
bool Exponent_Above_Tiny(float value) {
    return 0x1d000000u < (Float_Bits(value) & 0x7f800000u);
}

float Sin_Unless_Tiny(float value) {
    return Exponent_Above_Tiny(value) ? Crt_Sin(value) : value;
}

// ---- Hash container of named nodes ---------------------------------------------
// MSVC unordered_map style container: the node list (sentinel head pointer at +0x08,
// size at +0x10), a bucket array of {first, last} node pairs at +0x18 and the bucket
// mask at +0x30. A node's key string sits at +0x10 and is hashed with Name_Hash_Schrage.
struct Hash_Bucket {
    game_stl::ListNode* First;
    game_stl::ListNode* Last;
};
static_assert(sizeof(Hash_Bucket) == 0x10);

struct Hash_Node_Map {
    std::uint8_t Unknown_00[0x8];
    game_stl::List Nodes;            // +0x08 head sentinel, +0x10 size
    Hash_Bucket* Buckets;            // +0x18
    std::uint8_t Unknown_20[0x10];   // +0x20 bucket vector end and capacity (not read here)
    std::uint64_t Bucket_Mask;       // +0x30
};
static_assert(offsetof(Hash_Node_Map, Nodes) == 0x08);
static_assert(offsetof(Hash_Node_Map, Buckets) == 0x18);
static_assert(offsetof(Hash_Node_Map, Bucket_Mask) == 0x30);

// A node: list link at +0x00, key string at +0x10. Some maps keep one more qword at +0x30.
struct Hash_Node {
    game_stl::ListNode Link;
    game_stl::String Key;
    std::uintptr_t Owner_30;
};
static_assert(offsetof(Hash_Node, Key) == 0x10);
static_assert(offsetof(Hash_Node, Owner_30) == 0x30);
static_assert(sizeof(Hash_Node) == 0x38);

// Bucket of a node: the hash of its key masked by the bucket count.
Hash_Bucket* Bucket_Of(Hash_Node_Map* map, game_stl::ListNode* node) {
    auto* hashed = reinterpret_cast<Hash_Node*>(node);
    const std::uint64_t hash = static_cast<std::uint64_t>(Name_Hash_Schrage(
        static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(map)),
        reinterpret_cast<const std::string*>(&hashed->Key)));
    return &map->Buckets[hash & map->Bucket_Mask];
}

// Erases the nodes in [first, last) from the map and destroys each one through
// erase_one(list, node) (the node destructor of that map). Nodes are unlinked from
// the list, and the bucket ends are rewritten exactly as the original does.
// Returns last.
using Erase_One_Fn = void (*)(void* list, void* node);

game_stl::ListNode* Erase_Hash_Node_Range(Hash_Node_Map* map, game_stl::ListNode* first,
                                          game_stl::ListNode* last, Erase_One_Fn erase_one) {
    if (first == last) return last;
    game_stl::List* list = &map->Nodes;
    game_stl::ListNode* const head = list->Head;
    game_stl::ListNode* const before = first->Prev;
    Hash_Bucket* bucket = Bucket_Of(map, first);
    game_stl::ListNode* node = first->Next;
    game_stl::ListNode* const bucket_first = bucket->First;
    game_stl::ListNode* bucket_last = bucket->Last;
    erase_one(list, first);
    --list->Size;
    game_stl::ListNode* current = first;
    game_stl::ListNode* next = nullptr;
    for (;;) {
        next = node;
        if (current == bucket_last) break;
        if (next == last) {
            if (bucket_first == first) bucket->First = next;
            goto unlink_range;
        }
        node = next->Next;
        erase_one(list, next);
        --list->Size;
        current = next;
    }
    {
        game_stl::ListNode* tail = before;
        if (bucket_first == first) {
            bucket->First = head;
            tail = head;
        }
        bucket->Last = tail;
    }
    while (next != last) {
        bucket = Bucket_Of(map, next);
        node = next->Next;
        bucket_last = bucket->Last;
        erase_one(list, next);
        --list->Size;
        current = next;
        for (;;) {
            next = node;
            if (current == bucket_last) break;
            if (next == last) {
                bucket->First = next;
                goto unlink_range;
            }
            node = next->Next;
            erase_one(list, next);
            --list->Size;
            current = next;
        }
        bucket->First = head;
        bucket->Last = head;
    }
unlink_range:
    before->Next = next;
    next->Prev = before;
    return last;
}

// Each map's node destructor is the recovered routine at the erase callee address
// (the first argument is the list and is unused by all four).
game_stl::ListNode* Erase_Range_Named_Object_Map(void* self, void* first, void* last) {
    return Erase_Hash_Node_Range(static_cast<Hash_Node_Map*>(self), static_cast<game_stl::ListNode*>(first),
                                 static_cast<game_stl::ListNode*>(last), leaf::Free_Named_Object_IZ_Entry);
}

game_stl::ListNode* Erase_Range_String_Vector_Map(void* self, void* first, void* last) {
    return Erase_Hash_Node_Range(static_cast<Hash_Node_Map*>(self), static_cast<game_stl::ListNode*>(first),
                                 static_cast<game_stl::ListNode*>(last), leaf::Destroy_String_Vector_Node_Entry);
}

game_stl::ListNode* Erase_Range_String_List_Map(void* self, void* first, void* last) {
    return Erase_Hash_Node_Range(static_cast<Hash_Node_Map*>(self), static_cast<game_stl::ListNode*>(first),
                                 static_cast<game_stl::ListNode*>(last), leaf::Destroy_String_List_Object_40_Entry);
}

game_stl::ListNode* Erase_Range_Node70_Map(void* self, void* first, void* last) {
    return Erase_Hash_Node_Range(static_cast<Hash_Node_Map*>(self), static_cast<game_stl::ListNode*>(first),
                                 static_cast<game_stl::ListNode*>(last), leaf::Destroy_Node70_Entry);
}

// ---- Global named-node map (0x140b09350) ------------------------------------------
// Finds the node whose owner word at +0x30 equals the argument, unlinks it (and fixes
// its bucket), destroys it and returns 1; returns 0 when no node matches.
std::uint64_t Erase_Global_Node_By_Owner(std::uintptr_t owner) {return foundation::Erase_Conversion_Owner(owner);}

// ---- Insertion sorts of object pointers by distance to a centre -------------------
// Sorts the pointer range [first, last) in place with insertion sort by distance(e),
// as the original does: a value below the first element moves to the front with one
// memmove; otherwise it shifts down past every element whose distance is greater. The
// comparisons are written with the same predicates as the original (`jbe` after
// comiss is "not greater", which also takes NaN); a null pointer always sorts first.
template <typename Distance>
void** Insertion_Sort_By_Distance(void** first, void** last, Distance distance) {
    if (first == last) return last;
    if (first + 1 == last) return last;
    for (void** cursor = first + 1; cursor != last; ++cursor) {
        void* const element = *cursor;
        if (element == nullptr || (*first != nullptr && distance(*first) > distance(element))) {
            std::memmove(first + 1, first,
                         static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(cursor) -
                                                  reinterpret_cast<std::uintptr_t>(first)));
            *first = element;
            continue;
        }
        void** slot = cursor;
        void** address = cursor;
        for (;;) {
            void* const previous = address[-1];
            address = address - 1;
            if (previous == nullptr || !(distance(previous) > distance(element))) break;
            *slot = previous;
            slot = address;
        }
        *slot = element;
    }
    return last;
}

// Objects sorted by the 3D distance (x, y, z at +0x78, +0x7c, +0x80).
struct Sort_Object_3D {
    std::uint8_t Unknown_00[0x78];
    float X_78;
    float Y_7c;
    float Z_80;
};
static_assert(offsetof(Sort_Object_3D, Z_80) == 0x80);

float Squared_Distance_3D(const Sort_Object_3D* object, const float* centre) {
    const float dx = object->X_78 - centre[0];
    const float dy = object->Y_7c - centre[1];
    const float dz = object->Z_80 - centre[2];
    return dx * dx + dy * dy + dz * dz;
}

// Objects sorted by the 2D distance (x, y at +0x08, +0x0c); the centre's z enters
// as the constant (0 - z)^2 in every comparison.
struct Sort_Object_2D {
    std::uint8_t Unknown_00[0x8];
    float X_08;
    float Y_0c;
};
static_assert(offsetof(Sort_Object_2D, Y_0c) == 0x0c);

float Squared_Distance_2D(const Sort_Object_2D* object, const float* centre) {
    const float dx = object->X_08 - centre[0];
    const float dy = object->Y_0c - centre[1];
    const float negated_z = 0.0f - centre[2];
    return dx * dx + dy * dy + negated_z * negated_z;
}

void** Sort_Objects_By_Centre_3D(void** first, void** last, const float* centre) {
    return Insertion_Sort_By_Distance(first, last, [centre](void* element) {
        return Squared_Distance_3D(static_cast<const Sort_Object_3D*>(element), centre);
    });
}

void** Sort_Objects_By_Centre_2D(void** first, void** last, const float* centre) {
    return Insertion_Sort_By_Distance(first, last, [centre](void* element) {
        return Squared_Distance_2D(static_cast<const Sort_Object_2D*>(element), centre);
    });
}

// ---- Box edges against a plane ----------------------------------------------------
struct Point3 {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Point3) == 0x0c);

// Eight corners at +0x90 with stride 0xc (corner i at 0x90 + 0xc * i).
struct Box_Corner_Set {
    std::uint8_t Unknown_00[0x90];
    Point3 Corner[8];
};
static_assert(offsetof(Box_Corner_Set, Corner) == 0x90);

// The eight cube edges, in the order the original tests them.
constexpr int kEdgeStart[8] = {0, 1, 2, 3, 0, 1, 4, 5};
constexpr int kEdgeEnd[8] = {4, 5, 6, 7, 2, 3, 6, 7};

// Tests all eight edges against the plane (every call is made); the hit point and the
// fraction of each edge are stored, and the result is true when every edge hits.
std::uint8_t Box_Edges_Hit_Plane(const Box_Corner_Set* box, const float* plane, Point3* hits, float* fractions) {
    bool all_hit = true;
    for (int edge = 0; edge < 8; ++edge) {
        const bool hit = leaf::Intersect_Plane_Line_CO(plane, reinterpret_cast<const float*>(&box->Corner[kEdgeStart[edge]]),
                                                       reinterpret_cast<const float*>(&box->Corner[kEdgeEnd[edge]]),
                                                       reinterpret_cast<float*>(&hits[edge]), &fractions[edge]);
        all_hit = all_hit && hit;
    }
    return all_hit ? 1 : 0;
}

// ---- Vector-pair copy construction ------------------------------------------------
// Two std::vectors: 8-byte elements at +0x00 and 4-byte elements at +0x18.
struct Qword_Dword_Vectors {
    game_stl::Vector<std::uint64_t> Qwords;
    game_stl::Vector<std::uint32_t> Dwords;
};
static_assert(sizeof(Qword_Dword_Vectors) == 0x30);
static_assert(offsetof(Qword_Dword_Vectors, Dwords) == 0x18);

// std::vector copy constructor body: clears the destination, then copies the source
// storage into a block sized to the element count. The count is the signed byte span
// shifted by log2(sizeof(T)), checked against the largest allowed count.
template <typename T>
void Copy_Vector_Storage(game_stl::Vector<T>* destination, const game_stl::Vector<T>* source) {
    static_assert(sizeof(T) == 8 || sizeof(T) == 4);
    constexpr int kShift = sizeof(T) == 8 ? 3 : 2;
    destination->First = nullptr;
    destination->Last = nullptr;
    destination->End = nullptr;
    if (source->First == source->Last) return;
    const std::int64_t span = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(source->Last) -
                                                       reinterpret_cast<std::uintptr_t>(source->First));
    const std::uint64_t count = static_cast<std::uint64_t>(span >> kShift);
    if (count > (~std::uint64_t{0} >> kShift)) leaf::Throw_Bad_Array_New_Length_Entry();
    T* storage = static_cast<T*>(game_stl::Allocate_Bytes(count * sizeof(T)));
    destination->First = storage;
    destination->Last = storage;
    destination->End = storage + count;
    std::memmove(storage, source->First, static_cast<std::size_t>(span));
    destination->Last = storage + count;
}

Qword_Dword_Vectors* Copy_Qword_Dword_Vectors(Qword_Dword_Vectors* destination,
                                              const Qword_Dword_Vectors* source) {
    Copy_Vector_Storage(&destination->Qwords, &source->Qwords);
    Copy_Vector_Storage(&destination->Dwords, &source->Dwords);
    return destination;
}

// ---- Matrix to quaternion, slerp, transformed segment -----------------------------

// Row-major 3x3 matrix (stride 3) to a quaternion (x, y, z, w). The branch on the trace
// picks the largest diagonal term when the trace is not positive.
void Matrix3_To_Quaternion(float* quaternion, const float* matrix) {
    // Next-axis table (1, 2, 0) of the original.
    const std::int32_t* next_axis = foundation::Quaternion_Next_Axes();
    const float trace = matrix[0] + matrix[4] + matrix[8];
    if (trace <= 0.0f) {
        std::uint32_t i = (matrix[0] <= matrix[4] && matrix[4] != matrix[0]) ? 1u : 0u;
        std::uint32_t largest = i;
        if (matrix[i * 4] <= matrix[8] && matrix[8] != matrix[i * 4]) largest = 2u;
        const std::int64_t j = next_axis[largest];
        const std::int64_t k = next_axis[j];
        float root = Crt_Sqrt((matrix[largest * 4] - (matrix[k * 4] + matrix[j * 4])) + 1.0f);
        quaternion[largest] = root * 0.5f;
        if (root != 0.0f) root = 0.5f / root;
        quaternion[3] = (matrix[j + k * 3] - matrix[j * 3 + k]) * root;
        quaternion[j] = (matrix[largest + j * 3] + matrix[largest * 3 + j]) * root;
        quaternion[k] = (matrix[largest + k * 3] + matrix[largest * 3 + k]) * root;
        return;
    }
    float root = Crt_Sqrt(trace + 1.0f);
    const float scale = 0.5f / root;
    quaternion[3] = root * 0.5f;
    quaternion[0] = (matrix[7] - matrix[5]) * scale;
    quaternion[1] = (matrix[2] - matrix[6]) * scale;
    quaternion[2] = (matrix[3] - matrix[1]) * scale;
}

// Spherical interpolation of two quaternions with parameter t (the third argument is
// passed in xmm2). The weights are sin((1 - t) theta) / sin(theta) and sin(t theta) /
// sin(theta); nearly parallel inputs use a linear blend. A negative dot product flips
// the second weight.
void Slerp_Quaternions(const float* from, const float* to, float t, float* out) {
    float dot = to[1] * from[1] + from[0] * to[0] + to[2] * from[2] + to[3] * from[3];
    float absolute_dot = dot;
    if (dot < 0.0f) absolute_dot = -dot;
    // The original squares the 1e-4 epsilon at run time (mulss xmm0, xmm0).
    constexpr float kSlerpEpsilon = 9.999999747378752e-05f;
    const float epsilon_squared = kSlerpEpsilon * kSlerpEpsilon;
    float weight_from;
    float weight_to = t;
    if (epsilon_squared <= 1.0f - absolute_dot) {
        const float theta = Crt_Acos(absolute_dot);
        const float sin_theta = Sin_Unless_Tiny(theta);
        weight_from = theta - theta * t;
        weight_from = Sin_Unless_Tiny(weight_from);
        weight_from = weight_from * (1.0f / sin_theta);
        weight_to = theta * t;
        weight_to = Sin_Unless_Tiny(weight_to);
        weight_to = weight_to * (1.0f / sin_theta);
    } else {
        weight_from = 1.0f - t;
    }
    if (dot < 0.0f) weight_to = -weight_to;
    out[0] = weight_from * from[0] + weight_to * to[0];
    out[1] = weight_to * to[1] + weight_from * from[1];
    out[2] = weight_to * to[2] + weight_from * from[2];
    out[3] = weight_to * to[3] + weight_from * from[3];
}

// b is a 3x4 row-major matrix. out[0..2] and out[3..5] are b applied to the points
// (a[0..2], 1) and (a[3..5], 1); out[6..8] is their difference, out[12] its squared
// length, out[13] its length and out[9..11] the unit difference. Every store happens
// in the original order so aliasing between out and the inputs is kept.
float* Transform_Segment_Length(float* out, const float* a, const float* b) {
    float x = a[0] * b[0] + b[1] * a[1] + a[2] * b[2] + b[3];
    out[0] = x;
    float y = b[5] * a[1] + a[0] * b[4] + b[6] * a[2] + b[7];
    out[1] = y;
    float z = b[9] * a[1] + a[0] * b[8] + b[10] * a[2] + b[11];
    out[2] = z;
    out[3] = a[3] * b[0] + b[1] * a[4] + a[5] * b[2] + b[3];
    out[4] = b[5] * a[4] + b[4] * a[3] + b[6] * a[5] + b[7];
    const float b9 = b[9];
    const float a4 = a[4];
    const float b8 = b[8];
    const float a3 = a[3];
    const float b10 = b[10];
    const float a5 = a[5];
    const float b11 = b[11];
    out[5] = b9 * a4 + b8 * a3 + b10 * a5 + b11;
    x = out[3] - x;
    z = out[5] - z;
    y = out[4] - y;
    out[6] = x;
    out[7] = y;
    out[8] = z;
    out[12] = x * x + y * y + z * z;
    const float length = Crt_Sqrt(out[12]);
    const float inverse = 1.0f / length;
    out[13] = length;
    out[10] = inverse * out[7];
    out[11] = inverse * out[8];
    out[9] = inverse * out[6];
    return out;
}

// ---- Keyed point records -----------------------------------------------------------
// Records of 0x18 bytes: id at +0, point (x, y) at +4 and +8, value at +0x14.
struct Keyed_Point_Record {
    std::int32_t Id;
    float X;
    float Y;
    std::uint8_t Unknown_0c[0x8];
    std::int32_t Value_14;
};
static_assert(sizeof(Keyed_Point_Record) == 0x18);
static_assert(offsetof(Keyed_Point_Record, Value_14) == 0x14);

struct Keyed_Point_Table {
    std::uint8_t Unknown_00[0x10];
    Keyed_Point_Record* Records;   // +0x10
    std::int32_t Count;            // +0x18
};
static_assert(offsetof(Keyed_Point_Table, Records) == 0x10);
static_assert(offsetof(Keyed_Point_Table, Count) == 0x18);

// Returns the record id's object (leaf_bx Find_Record_By_Id_BX on the global table) of the
// LAST record whose point equals (key[0], key[1]); the record's value goes to *value_out
// when that pointer is set. Returns null when the count is below one or nothing matches.
void* Find_Keyed_Point_Record(const Keyed_Point_Table* table, const float* key, std::int32_t* value_out) {
    const std::int32_t count = table->Count;
    if (count < 1) return nullptr;
    const float key_x = key[0];
    const float key_y = key[1];
    std::int32_t found = -1;
    for (std::int32_t index = 0; index < count; ++index) {
        const Keyed_Point_Record& record = table->Records[index];
        if (record.X == key_x && record.Y == key_y) found = index;
    }
    if (found == -1) return nullptr;
    void* object = leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),
                                              static_cast<std::uint32_t>(table->Records[found].Id));
    if (value_out != nullptr) *value_out = table->Records[found].Value_14;
    return object;
}

// ---- Distance walk along a polyline ------------------------------------------------
// Entries are 0x34-byte records whose first three floats are a point. The walk spends
// `distance` along the segments from the current index (+0x60) toward index 0; +0x64
// holds the fraction of the current segment that is left.
struct Polyline_Walk {
    std::uint8_t Unknown_00[0x18];
    game_stl::Vector<std::uint8_t> Entries;   // +0x18 begin, +0x20 end
    std::uint8_t Unknown_30[0x30];
    std::int32_t Segment_Index;               // +0x60
    float Remaining;                          // +0x64
};
static_assert(offsetof(Polyline_Walk, Entries) == 0x18);
static_assert(offsetof(Polyline_Walk, Segment_Index) == 0x60);
static_assert(offsetof(Polyline_Walk, Remaining) == 0x64);

void Advance_Polyline_Walk(Polyline_Walk* self, float distance) {
    if (!(0.0f < distance)) return;
    std::int32_t index = self->Segment_Index;
    do {
        if (index == 0 && self->Remaining <= 0.0f) return;
        const std::int64_t span = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(self->Entries.Last) -
                                                           reinterpret_cast<std::uintptr_t>(self->Entries.First));
        const std::uint32_t count = static_cast<std::uint32_t>(span / 0x34);
        if (count <= static_cast<std::uint32_t>(index) + 1u) return;
        const auto* first = static_cast<const Point3*>(
            leaf::Get_Entry_Clamped(&self->Entries, static_cast<std::uint32_t>(index)));
        const auto* second = static_cast<const Point3*>(
            leaf::Get_Entry_Clamped(&self->Entries, static_cast<std::uint32_t>(index) + 1u));
        const float dx = second->X - first->X;
        const float dy = second->Y - first->Y;
        const float dz = second->Z - first->Z;
        const float squared = dx * dx + dy * dy + dz * dz;
        float length = Crt_Sqrt(squared);
        if (length != 0.0f) {
            length = length * self->Remaining;
            if (distance < length) {
                const float segment_length = Crt_Sqrt(squared);
                self->Remaining = self->Remaining - distance / segment_length;
                return;
            }
            distance = distance - length;
        }
        float next_remaining = 0.0f;
        if (self->Segment_Index == 0) {
            index = 0;
        } else {
            index = self->Segment_Index - 1;
            next_remaining = 1.0f;
            self->Segment_Index = index;
        }
        self->Remaining = next_remaining;
    } while (0.0f < distance);
}

// ---- Named faction lookups ---------------------------------------------------------
// Looks up "Rebel", then "Empire" when the object is not the Rebel entry, then
// "Neutral" (its result is unused). The lookups have no effect beyond the comparisons.
void Set_Small_Key(game_stl::String* key, const char* text, std::uint64_t length) {
    game_stl::Construct_Empty(key);
    std::memcpy(key->Buffer, text, static_cast<std::size_t>(length));
    key->Buffer[length] = 0;
    key->Size = length;
}

void Check_Faction_Named_Entries(void* /*rcx: unused by the original*/, void* object) {
    if (object == nullptr) return;
    void* table = (&engine::factions::Primary());
    game_stl::String key;
    Set_Small_Key(&key, "Rebel", 5);
    void* found = leaf::Find_Named_Element_Entry(table, &key);
    game_stl::Tidy(&key);
    if (object != found) {
        Set_Small_Key(&key, "Empire", 6);
        found = leaf::Find_Named_Element_Entry(table, &key);
        game_stl::Tidy(&key);
        if (object != found) {
            Set_Small_Key(&key, "Neutral", 7);
            leaf::Find_Named_Element_Entry(table, &key);
            game_stl::Tidy(&key);
        }
    }
}

}  // namespace

// ---- Registrations -------------------------------------------------------------------

REIMPL_REPLACE(0x140145470, Erase_Range_Named_Object_Map);
REIMPL_REPLACE(0x1401c9520, Erase_Range_String_Vector_Map);
REIMPL_REPLACE(0x140248e80, Erase_Range_String_List_Map);
REIMPL_REPLACE(0x1404e0740, Erase_Range_Node70_Map);
REIMPL_REPLACE(0x14023b170, Erase_Global_Node_By_Owner);
REIMPL_REPLACE(0x1402989b0, Sort_Objects_By_Centre_3D);
REIMPL_REPLACE(0x1403c4e80, Sort_Objects_By_Centre_2D);
REIMPL_REPLACE(0x1402330f0, Box_Edges_Hit_Plane);
REIMPL_REPLACE(0x1406479e0, Copy_Qword_Dword_Vectors);
REIMPL_REPLACE(0x140234180, Matrix3_To_Quaternion);
REIMPL_REPLACE(0x140235570, Slerp_Quaternions);
REIMPL_REPLACE(0x14020cb80, Transform_Segment_Length);
REIMPL_REPLACE(0x1404b7c00, Find_Keyed_Point_Record);
REIMPL_REPLACE(0x1403f4db0, Check_Faction_Named_Entries);
REIMPL_REPLACE(0x1405c4930, Advance_Polyline_Walk);

namespace leaf {void* Erase_String_List_Map_Range_JO(void* map,void* first,void* last){return Erase_Range_String_List_Map(map,first,last);}}

namespace leaf {void Check_Faction_Named_Entries_JO(void* self,void* object){::Check_Faction_Named_Entries(self,object);}}

namespace leaf {float* Transform_Segment_Length_JO(float* output,const float* segment,const float* matrix){return ::Transform_Segment_Length(output,segment,matrix);}}
