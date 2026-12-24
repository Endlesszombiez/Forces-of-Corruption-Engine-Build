#include "modifier_records.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_api.hpp"
#include <stdexcept>
namespace {
struct Key_Record_TO { std::uint32_t Triple[3]; std::uint8_t Pad[4]; std::uint8_t Key[0x20]; };
static_assert(offsetof(Key_Record_TO, Triple) == 0);
static_assert(offsetof(Key_Record_TO, Key) == 0x10);
static_assert(sizeof(Key_Record_TO) == 0x30);
// MSVC map node layout observed in 0x140536330 and 0x140481a00.
struct Tree_Node_TO {
    Tree_Node_TO* Left; Tree_Node_TO* Parent; Tree_Node_TO* Right;
    std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; std::int32_t Key;
    std::uint8_t Gap[4]; game_stl::Vector<Key_Record_TO> Records;
};
static_assert(offsetof(Tree_Node_TO, Left) == 0);
static_assert(offsetof(Tree_Node_TO, Parent) == 8);
static_assert(offsetof(Tree_Node_TO, Right) == 0x10);
static_assert(offsetof(Tree_Node_TO, Color) == 0x18);
static_assert(offsetof(Tree_Node_TO, Nil) == 0x19);
static_assert(offsetof(Tree_Node_TO, Key) == 0x20);
static_assert(offsetof(Tree_Node_TO, Records) == 0x28);
static_assert(sizeof(Tree_Node_TO) == 0x40);
struct Key_Map_TO {
    Tree_Node_TO* Head; std::uint64_t Size; float Maximum; float Minimum; std::uint8_t HasMaximum; std::uint8_t HasMinimum;
};
static_assert(offsetof(Key_Map_TO, Head) == 0);
static_assert(offsetof(Key_Map_TO, Size) == 8);
static_assert(offsetof(Key_Map_TO, Maximum) == 0x10);
static_assert(offsetof(Key_Map_TO, Minimum) == 0x14);
static_assert(offsetof(Key_Map_TO, HasMaximum) == 0x18);
static_assert(offsetof(Key_Map_TO, HasMinimum) == 0x19);
struct Tree_Location_TO { Tree_Node_TO* Parent; std::uint32_t Left; std::uint8_t Pad[4]; };
static_assert(offsetof(Tree_Location_TO, Parent) == 0);
static_assert(offsetof(Tree_Location_TO, Left) == 8);
Tree_Node_TO* Next_Tree_Node_TO(Tree_Node_TO* node) {
    if (!node->Right->Nil) {
        node = node->Right;
        while (!node->Left->Nil) node = node->Left;
    } else {
        auto* parent = node->Parent;
        while (!parent->Nil && node == parent->Right) { node = parent; parent = parent->Parent; }
        node = parent;
    }
    return node;
}
struct ParameterGroupCS {std::uint8_t Data[0x20];};
struct ParameterGroupsCS {ParameterGroupCS Groups[11];};
}
namespace leaf {
void* Merge_Key_Record_Maps_TO(void* self, void* input) {
    auto* destination = static_cast<Key_Map_TO*>(self);
    auto* source = static_cast<Key_Map_TO*>(input);
    for (auto* node = source->Head->Left; node != source->Head; node = Next_Tree_Node_TO(node)) {
        for (auto* record = node->Records.First; record != node->Records.Last; ++record) {
            auto* head = destination->Head;
            Tree_Location_TO location; location.Parent = head->Parent; location.Left = 0;
            auto* found = head;
            auto* cursor = head->Parent;
            while (!cursor->Nil) {
                location.Parent = cursor;
                const bool left = node->Key <= cursor->Key;
                location.Left = left;
                if (left) { found = cursor; cursor = cursor->Left; }
                else cursor = cursor->Right;
            }
            if (found->Nil || node->Key < found->Key) {
                if (destination->Size == 0x3ffffffffffffffULL) throw std::length_error("map/set too long");
                auto* created = static_cast<Tree_Node_TO*>(game_stl::Game_New(0x40));
                created->Key = node->Key; created->Records = {};
                created->Left = created->Parent = created->Right = head;
                created->Color = created->Nil = 0;
                found = static_cast<Tree_Node_TO*>(Insert_Tree_Node_QI(destination,&location,created));
            }
            if (found->Records.Last == found->Records.End) Insert_Key_Triple_TE(&found->Records,found->Records.Last,record);
            else {
                auto* result = found->Records.Last;
                result->Triple[0] = record->Triple[0]; result->Triple[1] = record->Triple[1]; result->Triple[2] = record->Triple[2];
                Copy_Object_Key_Record_Entry(result->Key,record->Key);
                ++found->Records.Last;
            }
        }
    }
    if (!destination->HasMaximum) {
        if (source->HasMaximum) { destination->Maximum=source->Maximum; destination->HasMaximum=1; }
    } else if (source->HasMaximum) {
        // MAXSS chooses source bits on equal or unordered inputs.
        destination->Maximum = destination->Maximum > source->Maximum ? destination->Maximum : source->Maximum;
    }
    if (!destination->HasMinimum) {
        if (source->HasMinimum) { destination->Minimum=source->Minimum; destination->HasMinimum=1; }
    } else if (source->HasMinimum) {
        // MINSS chooses source bits on equal or unordered inputs.
        destination->Minimum = destination->Minimum < source->Minimum ? destination->Minimum : source->Minimum;
    }
    return self;
}
REIMPL_REPLACE(0x140536330, leaf::Merge_Key_Record_Maps_TO);
void* Merge_Eleven_Parameter_Groups_CS(void* object,void* source) {
    auto* self=static_cast<ParameterGroupsCS*>(object);
    auto* other=static_cast<ParameterGroupsCS*>(source);
    for (std::size_t index=0;index<11;++index) static_cast<void*>(leaf::Merge_Key_Record_Maps_TO(&self->Groups[index],&other->Groups[index]));
    return object;
}
REIMPL_REPLACE(0x140536570,Merge_Eleven_Parameter_Groups_CS);
}
