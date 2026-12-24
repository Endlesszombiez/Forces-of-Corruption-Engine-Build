#include "game/ai/learning_system.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/render/weather.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/ability/force_cloak_runtime.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group jh: sibling clones of recovered routines (see SIBLING_ROUND.txt).
// Each function has the same instruction shape as its sibling; the differences
// are the offsets, sizes and callees noted at each definition.

#include "core/hook.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"

namespace game {
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace {

// Resets a std::map/_Tree head node to the empty tree (parent, left, right all
// point at the head).
void Reset_Tree_Head(statics::TreeNodeLayout* head) {
    head->Parent = head;
    head->Left = head;
    head->Right = head;
}

// std::string::clear() as inlined here: size becomes 0 and the first byte is
// zeroed only for heap buffers (capacity >= 16); small buffers are left alone.
void Clear_String_Like_Original(game_stl::String* text) {
    text->Size = 0;
    if (text->Capacity >= 0x10) text->Pointer[0] = 0;
}

// ---- 0x1404b5420 -----------------------------------------------------------
// Sibling of 0x1404b5450 (Fill_Kind6_Record). Kind 3 instead of 6, and the
// record copy at +0x68 (not +0xd0) goes through 0x1404b3f10, an unrecovered
// copy-assignment that returns its destination. Null info returns; the original
// then returns the caller's rax (unused), so nullptr is returned here.
struct KindRecord3 {
    std::uint8_t Unknown00[0x68];
    std::uint8_t Record_68[0x138 - 0x68];
    std::int32_t Kind_138;
    std::int32_t Value_13c;
    std::int32_t Value_140;
};
static_assert(offsetof(KindRecord3, Record_68) == 0x68);
static_assert(offsetof(KindRecord3, Kind_138) == 0x138);
static_assert(offsetof(KindRecord3, Value_140) == 0x140);

struct SourceWith50 {
    std::uint8_t Unknown00[0x50];
    std::int32_t Value_50;
};
static_assert(offsetof(SourceWith50, Value_50) == 0x50);

void* Fill_Kind3_Record_Copy_68(void* self, void* source, std::int32_t value, void* info) {
    if (info == nullptr) {
        return nullptr;
    }
    auto* record = static_cast<KindRecord3*>(self);
    record->Kind_138 = 3;
    record->Value_13c = static_cast<SourceWith50*>(info)->Value_50;
    record->Value_140 = value;
    return static_cast<void*>(leaf::Assign_Override_Record_UC(static_cast<void*>(record->Record_68), source));
}
REIMPL_REPLACE(0x1404b5420, Fill_Kind3_Record_Copy_68);

// ---- 0x14064f400 -----------------------------------------------------------
// Sibling of 0x140198de0. PerceptualEvaluator base constructor (0x14064c900,
// recovered) followed by a second vtable at +0x18 and a zero qword at +0x88.
struct PerceptualEvaluatorTwoVtables {
    void* VTable00;
    std::uint8_t Unknown08[0x10];
    void* VTable18;
    std::uint8_t Unknown20[0x68];
    std::uint64_t Zero88;
};
static_assert(offsetof(PerceptualEvaluatorTwoVtables, VTable18) == 0x18);
static_assert(offsetof(PerceptualEvaluatorTwoVtables, Zero88) == 0x88);

// GameObjectTypePerceptualEvaluatorClass constructor (RTTI at both vtables).
void* Construct_GameObjectType_Perceptual_Evaluator(void* self) {
    return engine::ai::Construct_Type_Evaluator(self);
}
REIMPL_REPLACE(0x14064f400, Construct_GameObjectType_Perceptual_Evaluator);

// ---- 0x1407147e0 -----------------------------------------------------------
// ForceCloakAbilityClass constructor. Sibling of 0x140592600 (StealthAbility):
// same base constructor (0x14048c780), same float4 at +0x178 set to 1.0 and
// dword at +0x188 cleared; only the vtables differ.
struct ForceCloakAbilityObject {
    void* VTable_00;
    void* VTable_08;
    std::uint8_t Pad_10[0x168];
    float Vector_178[4];
    std::int32_t Dword_188;
};
static_assert(offsetof(ForceCloakAbilityObject, Vector_178) == 0x178);
static_assert(offsetof(ForceCloakAbilityObject, Dword_188) == 0x188);

void* Construct_ForceCloakAbility(void* self) {
    game::Construct_Special_Ability(self);
    auto* obj = static_cast<ForceCloakAbilityObject*>(self);
    engine::abilities::Install_Force_Cloak_Table(self);
    for (float& component : obj->Vector_178) {
        component = 1.0f;
    }
    obj->Dword_188 = 0;
    return self;
}
REIMPL_REPLACE(0x1407147e0, Construct_ForceCloakAbility);

// ---- 0x140479810 -----------------------------------------------------------
// Sibling of 0x140471530 (Clear_Name_And_Two_Maps). The same calls in the same
// order; the layout is different: map B (head at +8, size at +0x10) comes first,
// the string is at +0x18 and map A (head at +0x38, size at +0x40) is last.
struct NameAndTwoMapsB {
    std::uint8_t Flag00;
    std::uint8_t Unknown01[7];
    statics::TreeNodeLayout* Map2Head08;
    std::uint64_t Map2Size10;
    game_stl::String Name18;
    statics::TreeNodeLayout* Map1Head38;
    std::uint64_t Map1Size40;
};
static_assert(sizeof(NameAndTwoMapsB) == 0x48);
static_assert(offsetof(NameAndTwoMapsB, Map2Head08) == 0x8);
static_assert(offsetof(NameAndTwoMapsB, Map2Size10) == 0x10);
static_assert(offsetof(NameAndTwoMapsB, Name18) == 0x18);
static_assert(offsetof(NameAndTwoMapsB, Map1Head38) == 0x38);
static_assert(offsetof(NameAndTwoMapsB, Map1Size40) == 0x40);

// Clears the object: flag zeroed, the name cleared, map A erased (0x50-byte
// nodes, value destructor 0x14001ec10) and its head reset, then map B erased
// (0x30-byte nodes) and its head reset. The heads are kept; only sizes change.
void Clear_Name_And_Two_Maps_B(void* self_void) {
    auto* self = static_cast<NameAndTwoMapsB*>(self_void);
    self->Flag00 = 0;
    Clear_String_Like_Original(&self->Name18);
    statics::Erase_Tree<0x14001ec10, 0x20, 0x50>(&self->Map1Head38, &self->Map1Head38, self->Map1Head38->Parent);
    Reset_Tree_Head(self->Map1Head38);
    self->Map1Size40 = 0;

    statics::TreeNodeLayout* head2 = self->Map2Head08;
    statics::TreeNodeLayout* node = head2->Parent;
    if (node->IsNil == 0) {
        do {
            statics::Erase_Tree_Trivial<0x30>(&self->Map2Head08, &self->Map2Head08, node->Right);
            statics::TreeNodeLayout* left = node->Left;
            game_stl::Game_Delete(node, 0x30);
            node = left;
        } while (node->IsNil == 0);
    }
    Reset_Tree_Head(head2);
    self->Map2Size10 = 0;
}
REIMPL_REPLACE(0x140479810, Clear_Name_And_Two_Maps_B);

// ---- 0x140480480 and 0x140489580 -------------------------------------------
// Siblings of 0x140479210 (Lookup_Uppercase_Name_CA). Same algorithm: an empty
// name or an empty map returns nullptr; otherwise the name is copied unchecked
// into a local buffer, upper-cased through 0x14077fe18, hashed with
// crc32_bytes(text, len, 0) and looked up in the std::map<uint32, void*>. The
// map field sits at +0x28 in one class and +0x30 in the other.
struct NameMapAt28 {
    std::uint8_t Unknown00[0x28];
    std::map<std::uint32_t, void*> Names;
};
static_assert(offsetof(NameMapAt28, Names) == 0x28);

struct NameMapAt30 {
    std::uint8_t Unknown00[0x30];
    std::map<std::uint32_t, void*> Names;
};
static_assert(offsetof(NameMapAt30, Names) == 0x30);

template <typename Map>
void* Lookup_Uppercase_Name_In(Map* o, const std::string* name) {
    if (name->empty() || o->Names.empty()) {
        return nullptr;
    }
    // The original copies the name into an unchecked 256-byte stack buffer.
    char text[256];
    std::strcpy(text, name->c_str());
    foundation::Uppercase(text);
    std::uint32_t crc = game::crc32_bytes(text, static_cast<std::uint32_t>(std::strlen(text)), 0);
    auto it = o->Names.find(crc);
    return it == o->Names.end() ? nullptr : it->second;
}

void* Lookup_Uppercase_Name_At28(void* self, const std::string* name) {return engine::resources::Find_Movie(*static_cast<engine::resources::Movie_Database*>(self),name->c_str());}
REIMPL_REPLACE(0x140480480, Lookup_Uppercase_Name_At28);

void* Lookup_Uppercase_Name_At30(void* self, const std::string* name) {
    return engine::graphics::Find_Weather(*static_cast<engine::graphics::Weather_Database*>(self),name->c_str());
}
REIMPL_REPLACE(0x140489580, Lookup_Uppercase_Name_At30);

// ---- 0x1404746a0 -----------------------------------------------------------
// Sibling of 0x14047add0 (Clear_Entry_List). Same loop with 0x4d0-byte node
// objects (destructor 0x14053ee10), the list head at +0x28 and count at +0x30.
// The tail jumps to 0x140471530 (Clear_Name_And_Two_Maps, recovered in leaf_ik)
// with rcx = this, so the function returns nothing meaningful.
struct ListNodeA {
    std::uint8_t Unknown00[0x28];
    void* Value28;
};
static_assert(offsetof(ListNodeA, Value28) == 0x28);

struct ListHeadA {
    ListNodeA* FirstNode00;
};

struct ListOwnerA {
    std::uint8_t Flag00;
    std::uint8_t Unknown01[0x27];
    ListHeadA* ListHead28;
    std::size_t Count30;
};
static_assert(offsetof(ListOwnerA, ListHead28) == 0x28);
static_assert(offsetof(ListOwnerA, Count30) == 0x30);

void Clear_Entry_List_4d0(void* self_void) {
 engine::resources::Clear_Hardpoint_Manager(*static_cast<engine::resources::Hardpoint_Manager*>(self_void));
}
REIMPL_REPLACE(0x1404746a0, Clear_Entry_List_4d0);

// ---- 0x1404e5070 -----------------------------------------------------------
// Sibling of 0x140257710 (Resize_Hash_Records_CU). Same 64-byte records and
// the same resize logic; the element destructor is 0x1404b12f0, the grow path
// reserves through 0x1404e1010 and the element constructor is 0x1404e1760.
struct HashRecord64Alt {
    std::uint8_t Data[64];
};

template <class T>
struct VectorStorageAlt {
    T* Begin;
    T* End;
    T* Capacity;
};

std::uint64_t Count64_Alt(const void* end, const void* begin) {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(end) -
                                                                 reinterpret_cast<std::uintptr_t>(begin)) >> 6);
}

void Resize_Hash_Records_64_Alt(void* self, std::uint64_t size) {
    auto* vector = static_cast<VectorStorageAlt<HashRecord64Alt>*>(self);
    auto* end = vector->End;
    auto* begin = vector->Begin;
    const auto count = Count64_Alt(end, begin);
    if (size < count) {
        auto* newEnd = begin + size;
        for (auto* cursor = newEnd; cursor != end; ++cursor) {
            leaf::Destroy_Nested_Name_Map_KS(static_cast<void*>(cursor));
        }
        vector->End = newEnd;
        return;
    }
    if (size == count) {
        return;
    }
    if (Count64_Alt(vector->Capacity, begin) < size) {
        leaf::Grow_Name_Hash_Vector_SQ(self, size);
        return;
    }
    for (auto remaining = size - count; remaining; --remaining, ++end) {
        statics::Construct_Hash_Map<0x70>(reinterpret_cast<std::uint8_t*>(end));
    }
    vector->End = end;
}
REIMPL_REPLACE(0x1404e5070, Resize_Hash_Records_64_Alt);

// ---- 0x140586350 -----------------------------------------------------------
// Sibling of 0x140369e90 (Tidy_Owned_Vector_18). Vector of 0x28-byte records;
// each record is destroyed through 0x140586210, then the storage is freed
// (capacity bytes, Free_Storage). Empty vectors return without freeing.
struct Record28 {
    std::uint8_t Unknown00[0x28];
};
static_assert(sizeof(Record28) == 0x28);

void Tidy_Record28_Vector(game_stl::Vector<Record28>* vector) {
    if (vector->First == nullptr) {
        return;
    }
    for (Record28* record = vector->First; record != vector->Last; ++record) {
        leaf::Destroy_Reference_Record_RB(static_cast<void*>(record));
    }
    game_stl::Free_Storage(vector);
}
REIMPL_REPLACE(0x140586350, Tidy_Record28_Vector);

// ---- 0x1406b0d90 -----------------------------------------------------------
// Sibling of 0x1405d79a0. Calls the unrecovered 0x1406b1a10 (clears the first
// object, the element records) and then tidies the byte vector at +0 (first,
// last, end) with the size rounded down to a multiple of 8. The original ends
// with xor eax, eax on every path, so the return value is always 0.
struct ByteVectorOwner {
    std::uint8_t* First;
    std::uint8_t* Last;
    std::uint8_t* End;
};
static_assert(sizeof(ByteVectorOwner) == 0x18);

std::uint64_t Clear_Then_Tidy_Byte_Vector(void* self_void) {
    leaf::Clear_Node_Tree_And_Entries_UQ(self_void);
    auto* vector = static_cast<ByteVectorOwner*>(self_void);
    if (vector->First != nullptr) {
        const std::uint64_t bytes = static_cast<std::uint64_t>(vector->End - vector->First) & 0xfffffffffffffff8ULL;
        game_stl::Deallocate_Bytes(vector->First, bytes);
    }
    vector->First = nullptr;
    vector->Last = nullptr;
    vector->End = nullptr;
    return 0;
}
REIMPL_REPLACE(0x1406b0d90, Clear_Then_Tidy_Byte_Vector);

}  // namespace

namespace leaf {
void Clear_Name_And_Two_Maps_B_Entry(void* self) { Clear_Name_And_Two_Maps_B(self); }  // 0x140479810
std::uint64_t Clear_Then_Tidy_Byte_Vector_Entry(void* self) { return Clear_Then_Tidy_Byte_Vector(self); }  // 0x1406b0d90
}  // namespace leaf

namespace engine::abilities {
void* Construct_Force_Cloak(void* self){return ::Construct_ForceCloakAbility(self);}
}

namespace engine::ai {
void Tidy_Learning_Record_Vector(void* p){::Tidy_Record28_Vector(static_cast<game_stl::Vector<Record28>*>(p));}
}

namespace leaf {void Resize_Player_Hint_Maps_JH(void* self,std::uint64_t count){::Resize_Hash_Records_64_Alt(self,count);}}

namespace leaf {void* Construct_Player_Hint_Map_JH(void* self){return statics::Construct_Hash_Map<0x70>(static_cast<std::uint8_t*>(self));}}
