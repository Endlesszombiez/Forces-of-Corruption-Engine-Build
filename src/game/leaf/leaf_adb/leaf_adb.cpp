#include "game/ai/task_force.hpp"
#include "game/production/estimate_scratch.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/property_lists.hpp"
#include "game/ai/adjustment_fallback.hpp"
#include "game/players/ship_names.hpp"
#include "game/video/playback.hpp"
#include "game/render/light_database.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/ui/tooltip.hpp"
#include "game/ui/control_images.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/type_tag_registry.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/foundation/type_directory_lifetime.hpp"
#include "game/foundation/type_directory_records.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/random_state.hpp"
#include "game/input/ime_dispatch.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Group adb. Original names unknown except the RTTI names noted below.
#include "game/ui/gui_manager_runtime.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_adb/leaf_api_adb.hpp"
#include "game/leaf/leaf_ha/leaf_api_ha.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Tree header and node fields evidenced by the exit handlers' +8/+10/+19
// loads. The payload at +28 is used only by the named-reference tree.
struct Tree_Node_ADB {
    Tree_Node_ADB* Left;
    Tree_Node_ADB* Parent;
    Tree_Node_ADB* Right;
    std::uint8_t Color;
    std::uint8_t Nil;
    std::uint8_t Padding[6];
    std::uint64_t Key;
    void* Value;
};
static_assert(offsetof(Tree_Node_ADB, Left) == 0);
static_assert(offsetof(Tree_Node_ADB, Parent) == 8);
static_assert(offsetof(Tree_Node_ADB, Right) == 0x10);
static_assert(offsetof(Tree_Node_ADB, Nil) == 0x19);
static_assert(offsetof(Tree_Node_ADB, Key) == 0x20);
static_assert(offsetof(Tree_Node_ADB, Value) == 0x28);
struct Tree_ADB { Tree_Node_ADB* Head; std::uint64_t Size; };
static_assert(offsetof(Tree_ADB, Head) == 0);
static_assert(offsetof(Tree_ADB, Size) == 8);

// Destroy the root's right subtree, then the root, repeatedly following left.
// All three arguments of the original erase helpers are retained.
template<std::uintptr_t Erase, std::uint64_t Bytes>
void Destroy_Tree_ADB(Tree_ADB* tree) {
    auto* node = tree->Head->Parent;
    while (!node->Nil) {
        reimpl::original<void (*)(void*, void*, void*)>(Erase)(tree, tree, node->Right);
        auto* next = node->Left;
        game_stl::Game_Delete(node, Bytes);
        node = next;
    }
    game_stl::Game_Delete(tree->Head, Bytes);
}

// Opaque records have no inspected members: only their element stride matters.
struct List_Record_ADB { std::uint8_t Storage[0x68]; };
struct Record144_ADB { std::uint8_t Storage[0x90]; };
static_assert(sizeof(List_Record_ADB) == 0x68);
static_assert(sizeof(Record144_ADB) == 0x90);
using Pointer_Vector_ADB = game_stl::Vector<void*>;
static_assert(offsetof(Pointer_Vector_ADB, First) == 0);
static_assert(offsetof(Pointer_Vector_ADB, Last) == 8);
static_assert(offsetof(Pointer_Vector_ADB, End) == 0x10);

// Hash tables use the vector's Last, rather than End, to size their bucket block.
struct Hash_ADB { game_stl::List List; Pointer_Vector_ADB Buckets; };
static_assert(offsetof(Hash_ADB, List) == 0);
static_assert(offsetof(Hash_ADB, Buckets) == 0x10);
void Free_Buckets_ADB(Hash_ADB* hash) {
    auto& buckets = hash->Buckets;
    game_stl::Deallocate_Bytes(buckets.First,
        (reinterpret_cast<std::uintptr_t>(buckets.Last) - reinterpret_cast<std::uintptr_t>(buckets.First)) & ~std::uint64_t{7});
    buckets.First = nullptr;
    buckets.Last = nullptr;
    buckets.End = nullptr;
}
template<std::size_t Count>
void Destroy_Pointer_Vector_Array_ADB(Pointer_Vector_ADB (&vectors)[Count]) {
    for (std::size_t i = Count; i != 0;) {
        auto& vector = vectors[--i];
        if (vector.First) game_stl::Free_Storage(&vector);
    }
}

// Polyline node: next/previous at +0/+8, Vector3 at +10, allocation 20.
struct Vector3_ADB { float X; float Y; float Z; };
static_assert(sizeof(Vector3_ADB) == 12);
static_assert(offsetof(Vector3_ADB, X) == 0);
static_assert(offsetof(Vector3_ADB, Y) == 4);
static_assert(offsetof(Vector3_ADB, Z) == 8);
struct Polyline_Node_ADB {
    Polyline_Node_ADB* Next;
    Polyline_Node_ADB* Previous;
    Vector3_ADB Position;
    std::uint32_t Padding;
};
static_assert(sizeof(Polyline_Node_ADB) == 0x20);
static_assert(offsetof(Polyline_Node_ADB, Next) == 0);
static_assert(offsetof(Polyline_Node_ADB, Previous) == 8);
static_assert(offsetof(Polyline_Node_ADB, Position) == 0x10);
struct Polyline_ADB {
    std::uint8_t Padding0[0x244];
    float Minimum_Displacement;
    std::uint8_t Padding248[0x3a0 - 0x248];
    Polyline_Node_ADB* Tail;
    std::uint32_t Count;
};
static_assert(offsetof(Polyline_ADB, Minimum_Displacement) == 0x244);
static_assert(offsetof(Polyline_ADB, Tail) == 0x3a0);
static_assert(offsetof(Polyline_ADB, Count) == 0x3a8);
struct Polyline_Iterator_ADB { void* Owner; Polyline_Node_ADB* Node; };
static_assert(offsetof(Polyline_Iterator_ADB, Owner) == 0);
static_assert(offsetof(Polyline_Iterator_ADB, Node) == 8);

// Smart member adjusted to its release interface at +40.
struct Release_Interface_ADB { void** VTable; };
struct Reference_Object_ADB { std::uint8_t Padding[0x40]; Release_Interface_ADB Reference; };
struct Reference_Record_ADB { std::uint64_t Key; Reference_Object_ADB* Object; };
static_assert(offsetof(Reference_Object_ADB, Reference) == 0x40);
static_assert(offsetof(Release_Interface_ADB, VTable) == 0);
static_assert(offsetof(Reference_Record_ADB, Object) == 8);
static_assert(sizeof(Reference_Record_ADB) == 0x10);

struct Record24_ADB { std::uint32_t Values[6]; };
static_assert(sizeof(Record24_ADB) == 0x18);
static_assert(offsetof(Record24_ADB, Values) == 0);

struct TLS_ADB { std::uint8_t Padding[0x88]; game_stl::String Text; };
static_assert(offsetof(TLS_ADB, Text) == 0x88);

// LogWindowItem (RTTI 140890ba0), with members used by 1407f4ef0.
struct Log_Item_ADB {
    void* VTable;
    std::uint32_t State;
    std::uint8_t Padding[0x68 - 0xc];
    Pointer_Vector_ADB Lines;
    game_stl::String Text;
};
static_assert(offsetof(Log_Item_ADB, VTable) == 0);
static_assert(offsetof(Log_Item_ADB, State) == 8);
static_assert(offsetof(Log_Item_ADB, Lines) == 0x68);
static_assert(offsetof(Log_Item_ADB, Text) == 0x80);
} // namespace

namespace leaf {

// Recursive midpoint displacement. GetCurrentThreadId import 1407fd358.
// Rule 15: the routine returns no deliberate integer value.
void Subdivide_Polyline_ADB(void* self, const void* start_value, const void* end_value,
                            const void* displacement_value, const void* iterator_value) {
    auto* line = static_cast<Polyline_ADB*>(self);
    auto* start = static_cast<const Vector3_ADB*>(start_value);
    auto* end = static_cast<const Vector3_ADB*>(end_value);
    auto* displacement = static_cast<const Vector3_ADB*>(displacement_value);
    auto* iterator = static_cast<const Polyline_Iterator_ADB*>(iterator_value);
    if ((*reimpl::at<DWORD (WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))() == *engine::threading::Main_Id_Field<DWORD>() &&
        *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    // Constants verified from their image bytes: epsilon 140815de4,
    // negative half 140819920, half 1408007c0, random scale 140819b28.
    const float x = displacement->X;
    if (!(std::fabs(x) > 0.0001f) && !(std::fabs(displacement->Y) > 0.0001f) &&
        !(std::fabs(displacement->Z) > 0.0001f)) return;
    const float minimum = line->Minimum_Displacement;
    // The first jae is false for NaN; the following ja is also false for NaN.
    if (!(x >= minimum) && minimum > displacement->Y && minimum > displacement->Z) return;
    const auto multiplier = (std::uint32_t{1103515245});
    const auto increment = (std::uint32_t{3039});
    const std::uint32_t random_z = *foundation::Free_Random_State_Field<std::uint32_t>() * multiplier + increment;
    const std::uint32_t random_y = random_z * multiplier + increment;
    const std::uint32_t random_x = random_y * multiplier + increment;
    *foundation::Free_Random_State_Field<std::uint32_t>() = random_x;
    const float low_x = x * -0.5f;
    const float low_y = displacement->Y * -0.5f;
    const float low_z = displacement->Z * -0.5f;
    const float scale = 3.0518509447574615e-05f;
    const float middle_x = (static_cast<float>((random_x >> 10) & 0x7fff) * scale) *
        (x * 0.5f - low_x) + low_x + (end->X + start->X) * 0.5f;
    const float middle_y = (static_cast<float>((random_y >> 10) & 0x7fff) * scale) *
        (displacement->Y * 0.5f - low_y) + low_y + (start->Y + end->Y) * 0.5f;
    const float middle_z = (static_cast<float>((random_z >> 10) & 0x7fff) * scale) *
        (displacement->Z * 0.5f - low_z) + low_z + (start->Z + end->Z) * 0.5f;
    auto* node = static_cast<Polyline_Node_ADB*>(game_stl::Game_New(0x20));
    Polyline_Node_ADB* anchor;
    if (node) {
        node->Position.X = middle_x;
        node->Next = nullptr;
        node->Previous = nullptr;
        node->Position.Y = middle_y;
        node->Position.Z = middle_z;
        anchor = iterator->Node;
        if (anchor) {
            auto* next = anchor->Next;
            anchor->Next = node;
            node->Previous = anchor;
            node->Next = next;
            if (next) next->Previous = node;
            if (line->Tail == anchor) line->Tail = node;
            ++line->Count;
            anchor = iterator->Node;
        }
    } else {
        anchor = iterator->Node;
    }
    // Preserve the original's null dereference if a successful allocation had
    // a null anchor; neither allocation failure nor null anchors are repaired.
    void* owner = iterator->Owner;
    auto* next = anchor->Next;
    Vector3_ADB half{displacement->X * 0.5f, displacement->Y * 0.5f, displacement->Z * 0.5f};
    Vector3_ADB first{start->X, start->Y, start->Z};
    Vector3_ADB middle{middle_x, middle_y, middle_z};
    Polyline_Iterator_ADB cursor{owner, anchor};
    Subdivide_Polyline_ADB(line, &first, &middle, &half, &cursor);
    half = {displacement->X * 0.5f, displacement->Y * 0.5f, displacement->Z * 0.5f};
    Vector3_ADB last{end->X, end->Y, end->Z};
    middle = {middle_x, middle_y, middle_z};
    cursor = {owner, next};
    Subdivide_Polyline_ADB(line, &middle, &last, &half, &cursor);
}
REIMPL_REPLACE(0x1407e12f0, leaf::Subdivide_Polyline_ADB);


void Destroy_Shadow_Registry_ADB() {
    engine::graphics::Destroy_Shadow_Materials(*engine::graphics::Shadow_Materials());
}
REIMPL_REPLACE(0x1407f1180, leaf::Destroy_Shadow_Registry_ADB);


void Destroy_Two_Map_Registry_ADB() {engine::resources::Destroy_Campaigns();}
REIMPL_REPLACE(0x1407f2440, leaf::Destroy_Two_Map_Registry_ADB);

void Destroy_Type_Registry_ADB() {
    foundation::Destroy_Type_Directory();
}
REIMPL_REPLACE(0x1407f1060, leaf::Destroy_Type_Registry_ADB);

void Destroy_List_Record_Vector_ADB() {
    auto* vector = reimpl::at<game_stl::Vector<List_Record_ADB>>(0x140a620b0);
    if (!vector->First) return;
    auto* end = vector->Last;
    for (auto* item = vector->First; item != end; ++item) Destroy_List_Record_KL(item);
    game_stl::Free_Storage(vector);
}
REIMPL_REPLACE(0x1407e9940, leaf::Destroy_List_Record_Vector_ADB);

void Destroy_Reference_Vector_ADB(){engine::ui::Destroy_Control_Images();}
REIMPL_REPLACE(0x1407ea700, leaf::Destroy_Reference_Vector_ADB);

void Destroy_Pointer_Vector_Array14_ADB() {
    Destroy_Pointer_Vector_Array_ADB(*reimpl::at<Pointer_Vector_ADB[14]>(0x140a6fef0));
}
REIMPL_REPLACE(0x1407ebb90, leaf::Destroy_Pointer_Vector_Array14_ADB);
void Destroy_Pointer_Vector_Array2_ADB() {
    engine::production::Clear_Estimate_Tables();
}
REIMPL_REPLACE(0x1407f7070, leaf::Destroy_Pointer_Vector_Array2_ADB);
void Destroy_Wide_String_Array_ADB() {
    auto* strings = reimpl::at<game_stl::WString[11]>(0x140a14030);
    for (std::size_t i = 11; i != 0;) game_stl::Tidy(&(*strings)[--i]);
}
REIMPL_REPLACE(0x1407ecd70, leaf::Destroy_Wide_String_Array_ADB);
void Destroy_Owned_Pointer_Vector_ADB() {engine::ai::Reset_Task_Event_Names();}

REIMPL_REPLACE(0x1407f8050, leaf::Destroy_Owned_Pointer_Vector_ADB);
void Destroy_Record144_Vector_ADB() {
    engine::ime::Clear_Layouts();
}

void Destroy_Log_Window_Item_ADB() {
    auto* item = reimpl::at<Log_Item_ADB>(0x140b39140);
    item->State = 0;
    *reimpl::at<void*>(0x140b39088) = nullptr;
    reimpl::use_original_vtable(item, 0x140890ba0);
    game_stl::Tidy(&item->Text);
    Tidy_Vector_Of_Strings_IY(&item->Lines);
    // Rule 15: the original tail calls this destructor; its residual rax is ignored.
    Destroy_Debug_Tree_Item_OD(item);
}
REIMPL_REPLACE(0x1407f4ef0, leaf::Destroy_Log_Window_Item_ADB);
void Destroy_TLS_String_ADB() {
    auto** blocks = reinterpret_cast<TLS_ADB**>(__readgsqword(0x58));
    auto* block = blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
    game_stl::Tidy(&block->Text);
}
REIMPL_REPLACE(0x1407ece80, leaf::Destroy_TLS_String_ADB);

void* Copy_Records24_ADB(void*, const void* first_value, const void* last_value, void* output_value) {
    auto* first = static_cast<const Record24_ADB*>(first_value);
    auto* last = static_cast<const Record24_ADB*>(last_value);
    auto* output = static_cast<Record24_ADB*>(output_value);
    while (first != last) {
        // Keep the six sequential dword loads/stores, including overlap behavior.
        for (std::size_t i = 0; i < 6; ++i) output->Values[i] = first->Values[i];
        ++output;
        ++first;
    }
    return output;
}
REIMPL_REPLACE(0x1407e00b0, leaf::Copy_Records24_ADB);

void Destroy_String_Tree48_ADB() {foundation::Destroy_Type_Tags();}
REIMPL_REPLACE(0x1407f0180, leaf::Destroy_String_Tree48_ADB);
void Destroy_String_Hash_ADB() {engine::ui::Shutdown_Tech_Tree_Map();}
REIMPL_REPLACE(0x1407eab80, leaf::Destroy_String_Hash_ADB);
void Destroy_Nested_Hash_ADB() {engine::ai::Shutdown_Hint_Sets();}
REIMPL_REPLACE(0x1407f3720, leaf::Destroy_Nested_Hash_ADB);
void Destroy_Wide_Text_A_ADB() { game_stl::Tidy(reimpl::at<game_stl::WString>(0x140a11430)); }
REIMPL_REPLACE(0x1407e86e0, leaf::Destroy_Wide_Text_A_ADB);
void Destroy_Wide_Text_B_ADB() { game_stl::Tidy(reimpl::at<game_stl::WString>(0x140a121f8)); }
REIMPL_REPLACE(0x1407ea910, leaf::Destroy_Wide_Text_B_ADB);


void Destroy_Releasing_Hash_ADB(){engine::graphics::Shutdown_Light_Types();}
REIMPL_REPLACE(0x1407f2d10, leaf::Destroy_Releasing_Hash_ADB);
void Destroy_Narrow_Text_ADB() {engine::ai::Shutdown_Personality_Adjustment_Dummy();}
REIMPL_REPLACE(0x1407f6100, leaf::Destroy_Narrow_Text_ADB);
void Destroy_List24_ADB() {engine::video::Destroy_Subtitle_List();}
REIMPL_REPLACE(0x1407f1780, leaf::Destroy_List24_ADB);

void Destroy_Type_Selection_ADB() {
    Clear_Type_Selection_PU(reimpl::at<void>(0x140b379e0));
    Destroy_List_Record_KL(reimpl::at<void>(0x140b37978));
    *reimpl::at<std::uint64_t>(0x140b37968) = 0;
    *reimpl::at<float>(0x140b37970) = 0.0f;
    *reimpl::at<std::uint8_t>(0x140b37974) = 0;
    Clear_Qword_Pair_RV(reimpl::at<void>(0x140b37958));
    ::engine::modes::Destroy_Indices(reimpl::at<void>(0x140b37940));
    reimpl::use_original_vtable(reimpl::at<void>(0x140b37910), 0x1407ff8b8); // RefCountClass.
}
REIMPL_REPLACE(0x1407f4b50, leaf::Destroy_Type_Selection_ADB);
// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.
void Destroy_Pathfinder_Vectors_ADB() {engine::ui::Shutdown_Tooltip();}

REIMPL_REPLACE(0x1407f0870, leaf::Destroy_Pathfinder_Vectors_ADB);
void Destroy_String_Tree64_ADB() {
    auto* tree = reimpl::at<Tree_ADB>(0x140a621b0);
    Erase_String_Tree40_VL(reinterpret_cast<std::uintptr_t>(tree), reinterpret_cast<std::uintptr_t>(tree), tree->Head->Parent);
    game_stl::Game_Delete(tree->Head, 0x40);
}
REIMPL_REPLACE(0x1407e9e50, leaf::Destroy_String_Tree64_ADB);
void Destroy_Record28_Array_ADB() {
    auto* array = *reimpl::at<std::uint64_t*>(0x140b31cd0);
    if (array) reimpl::original<void (*)(void*, std::uint64_t)>(0x140769ca4)(array - 1, array[-1] * 0x1c + 8);
}
REIMPL_REPLACE(0x1407f4350, leaf::Destroy_Record28_Array_ADB);
void Destroy_Owned_Pointer_Table_ADB() {
    reimpl::original<void (*)(void*)>(0x1406b5fb0)(reimpl::at<void>(0x140b3a4b0));
    void* value = *reimpl::at<void*>(0x140b3a4b0);
    *reimpl::at<void*>(0x140b3a4b0) = nullptr;
    game_stl::Game_Delete(value, 0x10);
}
REIMPL_REPLACE(0x1407f8b90, leaf::Destroy_Owned_Pointer_Table_ADB);


// These exit callbacks only restore a vtable; rax was used by the store,
// rather than deliberately returned (rule 15). All RTTI names checked.
void Reset_AI_Diagnostics_Singleton_ADB() { engine::ai::Reset_Diagnostics_Holder(); }
REIMPL_REPLACE(0x1407e6b80, leaf::Reset_AI_Diagnostics_Singleton_ADB);
void Reset_Movement_Singleton_ADB() { foundation::Reset_Movement_Class_Holder(); }
REIMPL_REPLACE(0x1407e6bd0, leaf::Reset_Movement_Singleton_ADB);
void Reset_Ship_Names_Singleton_ADB() {
    ::players::ship_names::Reset_Holder();
}
REIMPL_REPLACE(0x1407eeda0, leaf::Reset_Ship_Names_Singleton_ADB);
void Reset_Pathfinder_Singleton_ADB() { reimpl::use_original_vtable(reimpl::at<void>(0x140a28808), 0x140867370); }
REIMPL_REPLACE(0x1407f08e0, leaf::Reset_Pathfinder_Singleton_ADB);
void Reset_Marshaller_A_ADB() { engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::FreeStore); }
REIMPL_REPLACE(0x1407f9340, leaf::Reset_Marshaller_A_ADB);
void Reset_Marshaller_B_ADB() { engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::Survival); }
REIMPL_REPLACE(0x1407f9390, leaf::Reset_Marshaller_B_ADB);

void Destroy_Mode_Manager_ADB() { Destroy_Mode_Manager_QJ(engine::modes::Manager_Field<void,0x0>()); } // Rule 15.
REIMPL_REPLACE(0x1407eee90, leaf::Destroy_Mode_Manager_ADB);
} // namespace leaf
