#include "game/ai/hint_fallback.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/ai/adjustment_fallback.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/memory.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/story/event_runtime.hpp"
#include "game/story/subplot_runtime.hpp"
// Ready-retry leaf group kz. Original names are unknown except for RTTI names.
#include "core/hook.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jd/leaf_api_jd.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

std::int64_t Name_Hash_Schrage(std::uint64_t unused, const std::string* name);
namespace {
using game_stl::String;
using game_stl::Vector;
#define KZ_FIELD(T, F, O) static_assert(offsetof(T, F) == O)

// Hash container fields from the inlined MSVC unordered_map constructors/moves.
struct HashMap {
    std::uint8_t Flag, Pad01[3]; float LoadFactor;
    game_stl::ListNode* Head; std::uint64_t Size;
    Vector<std::uint64_t> Buckets;
    std::uint64_t Mask, BucketCount;
};
KZ_FIELD(HashMap, Flag, 0); KZ_FIELD(HashMap, LoadFactor, 4);
KZ_FIELD(HashMap, Head, 8); KZ_FIELD(HashMap, Size, 0x10);
KZ_FIELD(HashMap, Buckets, 0x18); KZ_FIELD(HashMap, Mask, 0x30); KZ_FIELD(HashMap, BucketCount, 0x38);
static_assert(sizeof(HashMap) == 0x40);
void Initialize_Buckets(HashMap* map) {
    leaf::Assign_Qword_Storage_KO(&map->Buckets, 16, reinterpret_cast<std::uint64_t>(map->Head));
}
void Move_Map(HashMap* dst, HashMap* src, std::uint64_t node_size) {
    // Copy all eight bytes, including the comparator's padding, as MOV does.
    std::memcpy(dst, src, 8);
    dst->Head = nullptr; dst->Size = 0; dst->Buckets={}; dst->Mask=7; dst->BucketCount=8;
    auto* head = static_cast<game_stl::ListNode*>(game_stl::Game_New(node_size));
    head->Next = head; head->Prev = head; dst->Head = head;
    dst->Buckets.First = nullptr; dst->Buckets.Last = nullptr; dst->Buckets.End = nullptr;
    try{Initialize_Buckets(dst);}catch(...){if(dst->Buckets.First)game_stl::Free_Storage(&dst->Buckets);game_stl::Game_Delete(dst->Head,node_size);dst->Head=nullptr;dst->Buckets={};throw;}
    std::swap(dst->Head, src->Head); std::swap(dst->Size, src->Size);
    std::swap(dst->Buckets.First, src->Buckets.First);
    std::swap(dst->Buckets.Last, src->Buckets.Last);
    std::swap(dst->Buckets.End, src->Buckets.End);
    const auto mask = src->Mask; src->Mask = 7; dst->Mask = mask;
    const auto buckets = src->BucketCount; src->BucketCount = 8; dst->BucketCount = buckets;
}
std::uint64_t Name_Hash(void* context, const void* name) {
    return static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(context), static_cast<const std::string*>(name)));
}
std::int32_t Thread_Epoch() {
    const auto index = *reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto** tls = reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
    return *reinterpret_cast<std::int32_t*>(tls[index] + 0xd4);
}
template<class Init> void Guard(std::uintptr_t va, std::uintptr_t destructor, Init init) {
    auto* guard = reimpl::at<std::int32_t>(va);
    if (*guard > Thread_Epoch()) {
        reimpl::call<void>(0x14076a054, guard);
        if (*guard == -1) {
            init();
            reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(destructor));
            reimpl::call<void>(0x140769ff4, guard);
        }
    }
}
// StoryEventClass, RTTI vtable 14086d270. The first 0x18 bytes are SignalGeneratorClass.
// String runs and DynamicVector fields follow the stores of 1404501d0.
struct DynamicFields { void* VTable; std::uint64_t Storage, State; };
KZ_FIELD(DynamicFields, VTable, 0); KZ_FIELD(DynamicFields, Storage, 8); KZ_FIELD(DynamicFields, State, 0x10);
struct StoryEvent {
    std::uint8_t SignalBase[0x18]; String Name; std::uint64_t Field38;
    std::uint8_t Pad40[0xc]; std::uint16_t Flags4c; std::uint8_t Pad4e, Flag4f;
    String Strings50[14];
    std::uint64_t Field210, Field218, Field220, Field228;
    String Text230; std::uint8_t Pad250[8]; String Strings258[3];
    std::uint8_t Pad2b8[8]; std::uint64_t Field2c0, Field2c8, Field2d0;
    std::uint32_t Field2d8; float Value2dc; String Text2e0;
    std::uint8_t Flag300, Pad301[3]; float Value304, Value308;
    std::uint8_t Pad30c[4]; DynamicFields Strings, Events, EventPointers;
};
KZ_FIELD(StoryEvent, Name, 0x18); KZ_FIELD(StoryEvent, Field38, 0x38);
KZ_FIELD(StoryEvent, Flags4c, 0x4c); KZ_FIELD(StoryEvent, Flag4f, 0x4f);
KZ_FIELD(StoryEvent, Strings50, 0x50); KZ_FIELD(StoryEvent, Field210, 0x210);
KZ_FIELD(StoryEvent, Field218, 0x218); KZ_FIELD(StoryEvent, Field220, 0x220); KZ_FIELD(StoryEvent, Field228, 0x228);
KZ_FIELD(StoryEvent, Text230, 0x230); KZ_FIELD(StoryEvent, Strings258, 0x258);
KZ_FIELD(StoryEvent, Field2c0, 0x2c0); KZ_FIELD(StoryEvent, Field2c8, 0x2c8); KZ_FIELD(StoryEvent, Field2d0, 0x2d0);
KZ_FIELD(StoryEvent, Field2d8, 0x2d8); KZ_FIELD(StoryEvent, Value2dc, 0x2dc); KZ_FIELD(StoryEvent, Text2e0, 0x2e0);
KZ_FIELD(StoryEvent, Flag300, 0x300); KZ_FIELD(StoryEvent, Value304, 0x304); KZ_FIELD(StoryEvent, Value308, 0x308);
KZ_FIELD(StoryEvent, Strings, 0x310); KZ_FIELD(StoryEvent, Events, 0x328); KZ_FIELD(StoryEvent, EventPointers, 0x340);
void Construct_String_Zero_Qword(String* text) {
    // Constructors zero the entire first qword, not only the terminator.
    text->Pointer = nullptr; text->Size = 0; text->Capacity = 15;
}
struct Tree { statics::TreeNodeLayout* Head; std::uint64_t Size; };
KZ_FIELD(Tree, Head, 0); KZ_FIELD(Tree, Size, 8);
struct ThreeTreesFiveStrings { Tree Trees[3]; String Texts[5]; };
KZ_FIELD(ThreeTreesFiveStrings, Trees, 0); KZ_FIELD(ThreeTreesFiveStrings, Texts, 0x30);
void Destroy_Tree(Tree* tree) {
    auto* node = tree->Head->Parent;
    while (!node->IsNil) {
        statics::Erase_Tree_Trivial<0x28>(tree, tree, node->Right);
        auto* old = node; node = node->Left; game_stl::Game_Delete(old, 0x28);
    }
    game_stl::Game_Delete(tree->Head, 0x28);
}
struct NodeRange { void* First; void* Second; };
KZ_FIELD(NodeRange, First, 0); KZ_FIELD(NodeRange, Second, 8);
struct DatedNode { std::uint8_t Pad00[0x30]; std::uint64_t Date; };
KZ_FIELD(DatedNode, Date, 0x30);
struct Registry { std::uint8_t Pad00[8]; HashMap Entries; };
KZ_FIELD(Registry, Entries, 8);
// AIDiagnosticsManagerClass (1408736e8), root node (140873728).
struct Diagnostics {
    void* VTable; std::uint64_t Field08, Field10; HashMap Map;
    std::uint64_t Field58, Field60, Field68, Field70, Field78;
    String Text80; std::uint8_t Enabled, Pada1[7]; void* Root;
    std::uint64_t Fieldb0; std::uint8_t Flagb8;
};
KZ_FIELD(Diagnostics, VTable, 0); KZ_FIELD(Diagnostics, Field08, 8); KZ_FIELD(Diagnostics, Field10, 0x10);
KZ_FIELD(Diagnostics, Map, 0x18); KZ_FIELD(Diagnostics, Field58, 0x58); KZ_FIELD(Diagnostics, Field60, 0x60);
KZ_FIELD(Diagnostics, Field68, 0x68); KZ_FIELD(Diagnostics, Field70, 0x70); KZ_FIELD(Diagnostics, Field78, 0x78);
KZ_FIELD(Diagnostics, Text80, 0x80); KZ_FIELD(Diagnostics, Enabled, 0xa0); KZ_FIELD(Diagnostics, Root, 0xa8);
KZ_FIELD(Diagnostics, Fieldb0, 0xb0); KZ_FIELD(Diagnostics, Flagb8, 0xb8);
struct ThreeStrings { String Texts[3]; std::uint64_t Field60, Field68; };
KZ_FIELD(ThreeStrings, Texts, 0); KZ_FIELD(ThreeStrings, Field60, 0x60); KZ_FIELD(ThreeStrings, Field68, 0x68);
static_assert(sizeof(ThreeStrings) == 0x70);
struct Cookie { std::uint64_t Count; };
KZ_FIELD(Cookie, Count, 0);
void Tidy_Strings(ThreeStrings* record) {
    game_stl::Tidy(&record->Texts[2]); game_stl::Tidy(&record->Texts[1]); game_stl::Tidy(&record->Texts[0]);
}
void Empty_Text(String* text) {
    text->Size = 0; (text->Capacity >= 16 ? text->Pointer : text->Buffer)[0] = 0;
}
// Keyframes have stride 0x54. Integer frame and interpolation mode are dwords,
// despite Ghidra displaying their bit patterns as denormal floats.
struct Keyframe {
    float Position[3]; std::uint8_t Pad0c[0xc]; float Value18, Value1c;
    std::uint8_t Pad20[4]; std::int32_t Frame; std::uint32_t Mode;
    std::uint8_t Pad2c[0x18]; float Rise, Fall; std::uint8_t Pad4c[8];
};
KZ_FIELD(Keyframe, Position, 0); KZ_FIELD(Keyframe, Value18, 0x18); KZ_FIELD(Keyframe, Value1c, 0x1c);
KZ_FIELD(Keyframe, Frame, 0x24); KZ_FIELD(Keyframe, Mode, 0x28); KZ_FIELD(Keyframe, Rise, 0x44); KZ_FIELD(Keyframe, Fall, 0x48);
static_assert(sizeof(Keyframe) == 0x54);
struct Keyframes { std::uint8_t Pad00[0x80]; Keyframe* Data; std::int32_t Count; };
KZ_FIELD(Keyframes, Data, 0x80); KZ_FIELD(Keyframes, Count, 0x88);
void Copy_Keyframe(Keyframe* key, float* a, float* b, float* position) {
    *a = key->Value18; *b = key->Value1c;
    position[0] = key->Position[0]; position[1] = key->Position[1]; position[2] = key->Position[2];
}
struct Adjustment { String Name; float Values[14]; };
KZ_FIELD(Adjustment, Name, 0); KZ_FIELD(Adjustment, Values, 0x20);
struct AdjustmentOwner { std::uint8_t Pad00[0x30]; void* Owner; std::uint8_t Pad38[0x20]; std::uint32_t Index; };
KZ_FIELD(AdjustmentOwner, Owner, 0x30); KZ_FIELD(AdjustmentOwner, Index, 0x58);
struct ObjectKey { std::uint32_t Id, Pad04; void* Type; std::uint64_t Key; std::uint32_t Extra, Pad1c; };
static_assert(sizeof(ObjectKey) == 0x20);
struct ListRecord { std::int32_t Values[3]; std::uint8_t Pad0c[4]; ObjectKey Object; };
KZ_FIELD(ListRecord, Values, 0); KZ_FIELD(ListRecord, Object, 0x10); static_assert(sizeof(ListRecord) == 0x30);
struct ListRecordNode { ListRecordNode* Next; ListRecordNode* Prev; ListRecord Value; };
KZ_FIELD(ListRecordNode, Next, 0); KZ_FIELD(ListRecordNode, Prev, 8); KZ_FIELD(ListRecordNode, Value, 0x10);
static_assert(sizeof(ListRecordNode) == 0x40);
struct RecordList { ListRecordNode* Head; std::uint64_t Size; };
KZ_FIELD(RecordList, Head, 0); KZ_FIELD(RecordList, Size, 8);
struct RecordTreeNode {
    RecordTreeNode* Left; RecordTreeNode* Parent; RecordTreeNode* Right;
    std::uint8_t Color, IsNil, Pad1a[6]; std::uint32_t Key, Pad24; Vector<ListRecord> Records;
};
KZ_FIELD(RecordTreeNode, Left, 0); KZ_FIELD(RecordTreeNode, Parent, 8); KZ_FIELD(RecordTreeNode, Right, 0x10);
KZ_FIELD(RecordTreeNode, IsNil, 0x19); KZ_FIELD(RecordTreeNode, Key, 0x20); KZ_FIELD(RecordTreeNode, Records, 0x28);
struct RecordTree { RecordTreeNode* Head; };
KZ_FIELD(RecordTree, Head, 0);
struct TypeId { std::uint8_t Pad00[0x11c]; std::uint32_t Id; };
KZ_FIELD(TypeId, Id, 0x11c);
struct NamedRecord { TypeId* Type; String Name; std::uint32_t Hash; std::uint8_t Flag, Pad2d[3]; };
KZ_FIELD(NamedRecord, Type, 0); KZ_FIELD(NamedRecord, Name, 8); KZ_FIELD(NamedRecord, Hash, 0x28); KZ_FIELD(NamedRecord, Flag, 0x2c);
static_assert(sizeof(NamedRecord) == 0x30);
// PerceptionParameterBindingsClass, RTTI 1408683e0.
struct Bindings {
    void* VTable; HashMap Map; std::uint64_t Field48; std::uint32_t Field50;
    std::uint8_t Pad54[4]; void* Context; std::uint64_t Pair60, Pair68, Field70;
};
KZ_FIELD(Bindings, VTable, 0); KZ_FIELD(Bindings, Map, 8); KZ_FIELD(Bindings, Field48, 0x48); KZ_FIELD(Bindings, Field50, 0x50);
KZ_FIELD(Bindings, Context, 0x58); KZ_FIELD(Bindings, Pair60, 0x60); KZ_FIELD(Bindings, Pair68, 0x68); KZ_FIELD(Bindings, Field70, 0x70);
struct CompositeNode {
    CompositeNode* Next; CompositeNode* Prev; std::uint64_t Key; String Name; std::uint8_t Value;
};
KZ_FIELD(CompositeNode, Next, 0); KZ_FIELD(CompositeNode, Prev, 8); KZ_FIELD(CompositeNode, Key, 0x10);
KZ_FIELD(CompositeNode, Name, 0x18); KZ_FIELD(CompositeNode, Value, 0x38);
// Composite key lookup fields follow the loads in 1404dd530.
struct CompositeLookup {
    std::uint8_t Pad00[0x79]; std::uint8_t Comparator, Pad7a[6]; CompositeNode* Head;
    std::uint64_t Size; CompositeNode** Buckets; std::uint8_t Pad98[0x10]; std::uint64_t Mask;
};
KZ_FIELD(CompositeLookup, Comparator, 0x79); KZ_FIELD(CompositeLookup, Head, 0x80);
KZ_FIELD(CompositeLookup, Size, 0x88); KZ_FIELD(CompositeLookup, Buckets, 0x90); KZ_FIELD(CompositeLookup, Mask, 0xa8);
struct NameNode { NameNode* Next; NameNode* Prev; String Name; };
KZ_FIELD(NameNode, Next, 0); KZ_FIELD(NameNode, Prev, 8); KZ_FIELD(NameNode, Name, 0x10);
struct IndexedContext { std::uint8_t Pad00[0x48]; std::int32_t Index; };
KZ_FIELD(IndexedContext, Index, 0x48);
struct NamedMapNode { std::uint8_t Pad00[0x30]; HashMap Value; };
KZ_FIELD(NamedMapNode, Value, 0x30);
void Splice_Before(NameNode* node, NameNode* next, NameNode* target) {
    auto* previous = node->Prev; previous->Next = next;
    auto* tail = next->Prev; tail->Next = target;
    auto* before = target->Prev; before->Next = node;
    target->Prev = tail; next->Prev = previous; node->Prev = before;
}
}

namespace leaf {
void* Construct_StoryEvent_KZ(void* self) {
    game::Construct_Signal_Generator(self);
    auto* p = static_cast<StoryEvent*>(self);
    engine::story::Install_Event_Table(self);
    Construct_String_Zero_Qword(&p->Name); p->Field38 = 0; p->Flags4c = 0; p->Flag4f = 0;
    for (auto& text : p->Strings50) Construct_String_Zero_Qword(&text);
    p->Field210 = 0; p->Field218 = 0; p->Field220 = 0; p->Field228 = 0;
    Construct_String_Zero_Qword(&p->Text230);
    for (auto& text : p->Strings258) Construct_String_Zero_Qword(&text);
    engine::story::Install_Event_Nested_Vector(&p->Strings,false);
    p->Field2c0 = 0; p->Field2c8 = 0; p->Field2d0 = 0; p->Field2d8 = 0; p->Value2dc = -1.0f;
    Construct_String_Zero_Qword(&p->Text2e0); p->Flag300 = 0; p->Value304 = -1.0f; p->Value308 = -1.0f;
    p->Strings.Storage = 0; p->Strings.State = 0;
    engine::story::Install_Event_Nested_Vector(&p->Events,true); p->Events.Storage = 0; p->Events.State = 0;
    engine::story::Install_Event_Vector(&p->EventPointers); p->EventPointers.Storage = 0; p->EventPointers.State = 0;
    return self;
}
REIMPL_REPLACE(0x1404501d0, leaf::Construct_StoryEvent_KZ);
void Destroy_Trees_And_Strings_KZ(void* self) {
    auto* p = static_cast<ThreeTreesFiveStrings*>(self);
    for (int i = 4; i >= 0; --i) game_stl::Tidy(&p->Texts[i]);
    Destroy_Tree(&p->Trees[2]); Destroy_Tree(&p->Trees[1]); Destroy_Tree(&p->Trees[0]);
}
REIMPL_REPLACE(0x140468030, leaf::Destroy_Trees_And_Strings_KZ);
std::uint32_t Registry_File_Date_Matches_KZ(void* self, const void* name) {
    auto* map = &static_cast<Registry*>(self)->Entries;
    const auto hash = Name_Hash(map, name);
    NodeRange range;
    auto* result = static_cast<NodeRange*>(Find_String_Hash_Position_KO(map, &range, name, hash));
    void* node = result->Second ? result->Second : map->Head;
    if (node == map->Head) return false;
    const auto date = static_cast<DatedNode*>(node)->Date;
    FileClass file(*static_cast<const std::string*>(name));
    bool same=true;
    if(file.FileClass::Open(0,false)){const auto actual=file.FileClass::Get_Date_Time();file.FileClass::Close();same=actual==date;}
    return same;
}
REIMPL_REPLACE(0x140475080, leaf::Registry_File_Date_Matches_KZ);
void* Construct_AIDiagnostics_Manager_KZ(void* self) {return engine::ai::Construct_Diagnostics_Manager(self);}
REIMPL_REPLACE(0x140475660, leaf::Construct_AIDiagnostics_Manager_KZ);
void* Delete_Cleared_Three_Strings_KZ(void* self, std::uint32_t flags) {
    auto* records = static_cast<ThreeStrings*>(self);
    if (!(flags & 2)) {
        Clear_Three_Strings_KZ_Entry(self); if (flags & 1) game_stl::Game_Delete(self, 0x70); return self;
    }
    auto* cookie = reinterpret_cast<Cookie*>(records) - 1;
    auto count = cookie->Count; auto* end = records + count;
    while (count) {
        --end; --count; end->Field60 = 0; end->Field68 = 0;
        Empty_Text(&end->Texts[0]); Empty_Text(&end->Texts[1]); Empty_Text(&end->Texts[2]); Tidy_Strings(end);
    }
    if (flags & 1) foundation::Deallocate_Sized(cookie, cookie->Count * 0x70 + 8);
    return cookie;
}
REIMPL_REPLACE(0x140478d90, leaf::Delete_Cleared_Three_Strings_KZ);
void* Delete_Three_Strings_KZ(void* self, std::uint32_t flags) {
    auto* records = static_cast<ThreeStrings*>(self);
    if (!(flags & 2)) {
        Tidy_Three_Strings_KZ_Entry(self); if (flags & 1) game_stl::Game_Delete(self, 0x70); return self;
    }
    auto* cookie = reinterpret_cast<Cookie*>(records) - 1;
    auto count = cookie->Count; auto* end = records + count;
    while (count) { --end; --count; Tidy_Strings(end); }
    if (flags & 1) foundation::Deallocate_Sized(cookie, cookie->Count * 0x70 + 8);
    return cookie;
}
REIMPL_REPLACE(0x14047d820, leaf::Delete_Three_Strings_KZ);
bool Interpolate_Keyframes_KZ(void* self, std::int32_t frame, float* a, float* b, float* position) {
    auto* p = static_cast<Keyframes*>(self); const auto count = p->Count;
    if (count == 0) return false;
    auto* data = p->Data;
    if (count == 1) { Copy_Keyframe(data, a, b, position); return frame >= data->Frame; }
    std::int32_t index = 1;
    while (data[index].Frame <= frame) {
        ++index;
        if (static_cast<std::int64_t>(index) == count) { Copy_Keyframe(data + count - 1, a, b, position); return true; }
    }
    auto* next = data + index; auto* previous = next - 1;
    const auto span = static_cast<std::int32_t>(static_cast<std::uint32_t>(next->Frame) - static_cast<std::uint32_t>(previous->Frame));
    const auto elapsed = static_cast<std::int32_t>(static_cast<std::uint32_t>(frame) - static_cast<std::uint32_t>(previous->Frame));
    const float weight = Integrated_Ramp_CA(reinterpret_cast<std::uintptr_t>(self), static_cast<float>(elapsed) / static_cast<float>(span), previous->Rise, next->Fall);
    if (previous->Mode == 2) Copy_Keyframe(previous, a, b, position);
    else if (previous->Mode == 0 || previous->Mode == 1 || previous->Mode == 3) {
        *a = (next->Value18 - previous->Value18) * weight + previous->Value18;
        *b = (next->Value1c - previous->Value1c) * weight + previous->Value1c;
        const float z = (next->Position[2] - previous->Position[2]) * weight + previous->Position[2];
        const float y = (next->Position[1] - previous->Position[1]) * weight + previous->Position[1];
        const float x = (next->Position[0] - previous->Position[0]) * weight + previous->Position[0];
        position[2] = z; position[1] = y; position[0] = x;
    }
    return true;
}
REIMPL_REPLACE(0x14049d420, leaf::Interpolate_Keyframes_KZ);
void* Get_Adjustment_KZ(void* self) {
    auto* dummy=engine::ai::Player_Adjustment_Dummy();
    auto* p=static_cast<AdjustmentOwner*>(self);
    return p->Owner?Get_Adjustment_Or_Dummy_KT(p->Owner,p->Index):dummy;
}
REIMPL_REPLACE(0x1404b0500, leaf::Get_Adjustment_KZ);

std::uint32_t Load_Record_List_KZ(void* self, ChunkReaderClass* reader) {
    if (!reader) return 0;
    auto* list = static_cast<RecordList*>(self);
    std::uint8_t ok = 1;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0) {
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 1) {
                    ListRecord value; value.Values[0] = 0; value.Values[1] = 0; value.Values[2] = 0;
                    Init_Key_Record_Mask_3fffff_Entry(&value.Object);
                    std::uint8_t valid = 1;
                    while (reader->Open_Chunk()) {
                        const auto id = reader->Cur_Chunk_Id();
                        if (id == 0) {
                            while (reader->Open_Micro_Chunk()) {
                                const auto micro = reader->Cur_Micro_Chunk_Id();
                                // The original deliberately ignores Read's return here.
                                if (micro <= 2) reader->Read(&value.Values[micro], 4, nullptr);
                                valid &= static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
                            }
                        } else if (id == 1) valid &= static_cast<std::uint8_t>(Load_Object_Key_Record_CC(&value.Object, reader));
                        valid &= static_cast<std::uint8_t>(reader->Close_Chunk());
                    }
                    if (valid) {
                        auto* head = list->Head;
                        if (list->Size == 0x3ffffffffffffffULL) {
                            reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x1408182b0)); __assume(0);
                        }
                        auto* node = static_cast<ListRecordNode*>(game_stl::Game_New(0x40));
                        node->Value.Values[0] = value.Values[0]; node->Value.Values[1] = value.Values[1]; node->Value.Values[2] = value.Values[2];
                        Copy_Object_Key_Record_Entry(&node->Value.Object, &value.Object);
                        ++list->Size;
                        auto* tail = head->Prev; node->Next = head; node->Prev = tail; head->Prev = node; tail->Next = node;
                    } else ok = 0;
                    Clear_Object_Key_Record(&value.Object);
                }
                ok &= static_cast<std::uint8_t>(reader->Close_Chunk());
            }
        }
        ok &= static_cast<std::uint8_t>(reader->Close_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x1404b8a40, leaf::Load_Record_List_KZ);
std::uint8_t Save_Record_Tree_KZ(void* self, ChunkWriterClass* writer) {
    if (!writer) return 0;
    auto* tree = static_cast<RecordTree*>(self);
    std::uint8_t ok = writer->Begin_Chunk(0);
    auto* node = tree->Head->Left;
    while (node != tree->Head) {
        if (node->Records.First != node->Records.Last) {
            ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(1)); ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(2));
            ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)); ok &= static_cast<std::uint8_t>(writer->Write(&node->Key, 4, nullptr));
            ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk()); ok &= static_cast<std::uint8_t>(writer->End_Chunk());
            for (auto* record = node->Records.First; record != node->Records.Last; ++record) {
                ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));
                std::uint8_t valid = static_cast<std::uint8_t>(writer->Begin_Chunk(0)) & 1;
                valid &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)); valid &= static_cast<std::uint8_t>(writer->Write(&record->Values[0], 4, nullptr)); valid &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
                valid &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1)); valid &= static_cast<std::uint8_t>(writer->Write(&record->Values[1], 4, nullptr)); valid &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
                valid &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2)); valid &= static_cast<std::uint8_t>(writer->Write(&record->Values[2], 4, nullptr)); valid &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
                valid &= static_cast<std::uint8_t>(writer->End_Chunk()); valid &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
                valid &= static_cast<std::uint8_t>(Save_Timed_Type_CA(&record->Object, writer));
                valid &= static_cast<std::uint8_t>(writer->End_Chunk()); valid &= static_cast<std::uint8_t>(writer->End_Chunk()); ok &= valid;
            }
            ok &= static_cast<std::uint8_t>(writer->End_Chunk());
        }
        if (!node->Right->IsNil) {
            node = node->Right;
            while (!node->Left->IsNil) node = node->Left;
        } else {
            auto* parent = node->Parent;
            while (!parent->IsNil && node == parent->Right) { node = parent; parent = parent->Parent; }
            node = parent;
        }
    }
    const auto last = writer->End_Chunk(); return static_cast<std::uint8_t>(last) & ok;
}
REIMPL_REPLACE(0x1404bbc70, leaf::Save_Record_Tree_KZ);
void* Find_Named_Record_KZ(void* self, void* output, void* type, const void* name) {
    auto* records = static_cast<Vector<NamedRecord>*>(self); auto** out = static_cast<NamedRecord**>(output);
    // Casualty notifications query overrides for each surviving object.
    // Only normalize/hash the name if this type has any override at all.
    auto* current = records->First;
    auto* last = records->Last;
    if (type) {
        while (current != last && current->Type != type) ++current;
    }
    if (!type || current == last) { *out = last; return output; }
    String lower; Copy_String_Construct(&lower, name);
    char* begin = lower.Capacity >= 16 ? lower.Pointer : lower.Buffer;
    char* end = begin + lower.Size;
    for (char* current = begin; current != end; ++current) {
        *current = static_cast<char>(foundation::Lowercase_Character(static_cast<int>(static_cast<signed char>(*current))));
    }
    const auto hash = crc32_bytes_Entry(lower.c_str(), static_cast<std::uint32_t>(lower.Size), 0);
    while (current != last) {
        if (current->Type == type && current->Hash == hash) break;
        ++current;
    }
    *out = current;
    // Only the temporary's heap storage is released; its fields are not reset.
    if (lower.Capacity >= 16) game_stl::Deallocate_Bytes(lower.Pointer, lower.Capacity + 1);
    return output;
}
REIMPL_REPLACE(0x1404c5bd0, leaf::Find_Named_Record_KZ);
std::uint8_t Save_Named_Records_KZ(void* self, ChunkWriterClass* writer) {
    if (!writer) return 0;
    auto* records = static_cast<Vector<NamedRecord>*>(self);
    std::uint8_t ok = static_cast<std::uint8_t>(writer->Begin_Chunk(0)) & 1;
    ok &= static_cast<std::uint8_t>(writer->End_Chunk()); ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(1)); ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(2));
    for (auto* record = records->First; record != records->Last; ++record) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));
        const auto id = record->Type->Id;
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)); ok &= static_cast<std::uint8_t>(writer->Write(&id, 4, nullptr)); ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1)); ok &= static_cast<std::uint8_t>(writer->Write_String(record->Name.c_str(), nullptr)); ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2)); ok &= static_cast<std::uint8_t>(writer->Write(&record->Hash, 4, nullptr)); ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3)); ok &= static_cast<std::uint8_t>(writer->Write(&record->Flag, 1, nullptr)); ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    ok &= static_cast<std::uint8_t>(writer->End_Chunk()); const auto last = writer->End_Chunk(); return static_cast<std::uint8_t>(last) & ok;
}
REIMPL_REPLACE(0x1404c6120, leaf::Save_Named_Records_KZ);
void* Move_Small_Hash_Map_KZ(void* self, void* source) {
    Move_Map(static_cast<HashMap*>(self), static_cast<HashMap*>(source), 0x20); return self;
}
REIMPL_REPLACE(0x1404dac90, leaf::Move_Small_Hash_Map_KZ);
void* Construct_Perception_Bindings_KZ(void* self, void* context, const std::uint64_t* pair) {
    auto* p = static_cast<Bindings*>(self);
    engine::ai::Install_Parameter_Bindings_Table(p);
    p->Map.LoadFactor = 0; p->Map.Flag = 0; p->Map.Head = nullptr; p->Map.Size = 0;
    auto* head = static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));
    head->Next = head; head->Prev = head; p->Map.Head = head;
    p->Map.Buckets = {nullptr, nullptr, nullptr}; p->Map.Mask = 7; p->Map.BucketCount = 8; p->Map.LoadFactor = 1.0f;
    Initialize_Buckets(&p->Map);
    p->Field48 = 0; p->Field50 = 0; p->Context = context; p->Pair60 = pair[0]; p->Pair68 = pair[1]; p->Field70 = 0;
    return self;
}
REIMPL_REPLACE(0x1404dae40, leaf::Construct_Perception_Bindings_KZ);
std::uint32_t Lookup_Composite_Flag_KZ(void* self, const void* name, std::uint64_t key) {
    auto* p = static_cast<CompositeLookup*>(self);
    String copy; Copy_String_Construct(&copy, name);
    std::uint64_t hash = 0xcbf29ce484222325ULL;
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(copy.c_str());
    for (std::uint64_t i = 0; i < copy.Size; ++i) hash = (hash ^ bytes[i]) * 0x100000001b3ULL;
    const auto bucket = ((key ^ 0xdeadbeefULL) + hash) & p->Mask;
    auto* node = p->Buckets[bucket * 2 + 1];
    auto* head = p->Head;
    if (node != head) {
        auto* first = p->Buckets[bucket * 2];
        for (;;) {
            const auto node_key = node->Key;
            if (key >= node_key) {
                if (key != node_key) { node = head; break; }
                if (!(String_Less_Skip_First_IY(&p->Comparator, &copy, &node->Name) & 0xff)) {
                    if (node_key < key || (String_Less_Skip_First_IY(&p->Comparator, &node->Name, &copy) & 0xff) || !node) node = head;
                    break;
                }
            }
            if (node == first) { node = head; break; }
            node = node->Prev;
        }
    }
    if (copy.Capacity >= 16) game_stl::Deallocate_Bytes(copy.Pointer, copy.Capacity + 1);
    return node == p->Head ? 0 : node->Value;
}
REIMPL_REPLACE(0x1404dd530, leaf::Lookup_Composite_Flag_KZ);
void Rehash_Name_Map_KZ(void* self, std::uint64_t count) {
    auto* map = static_cast<HashMap*>(self);
    if (count > (std::uint64_t{1} << 59)) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800788)); __assume(0);
    }
    const auto bits = (count - 1) | 1;
    unsigned long highest;
    _BitScanReverse64(&highest, bits);
    const auto buckets = std::uint64_t{1} << ((highest + 1) & 63);
    auto* head = reinterpret_cast<NameNode*>(map->Head);
    Assign_Qword_Storage_KO(&map->Buckets, buckets * 2, reinterpret_cast<std::uint64_t>(head));
    map->Mask = buckets - 1; map->BucketCount = buckets;
    auto* node = reinterpret_cast<NameNode*>(map->Head)->Next;
    while (node != head) {
        auto* next = node->Next;
        const auto hash = Name_Hash(map, &node->Name);
        auto** bucket = reinterpret_cast<NameNode**>(map->Buckets.First) + (hash & map->Mask) * 2;
        auto* first = bucket[0];
        if (first == head) { bucket[0] = node; bucket[1] = node; }
        else {
            auto* last = bucket[1];
            const bool less = (String_Less_Skip_First_IY(map, &node->Name, &last->Name) & 0xff) != 0;
            if (!less) {
                auto* target = last->Next;
                if (target != node) Splice_Before(node, next, target);
                bucket[1] = node;
            } else {
                bool at_first = last == first;
                while (!at_first) {
                    last = last->Prev;
                    if (!(String_Less_Skip_First_IY(map, &node->Name, &last->Name) & 0xff)) break;
                    at_first = last == first;
                }
                if (at_first) { Splice_Before(node, next, last); bucket[0] = node; }
                else Splice_Before(node, next, last->Next);
            }
        }
        node = next;
    }
}
REIMPL_REPLACE(0x1404e04d0, leaf::Rehash_Name_Map_KZ);
std::uint64_t Move_Large_Hash_Map_KZ(void* unused, void* destination, void* source) {
    (void)unused;
    Move_Map(static_cast<HashMap*>(destination), static_cast<HashMap*>(source), 0x70);
    // RAX is the source's old bucket count, not the destination address.
    return static_cast<HashMap*>(destination)->BucketCount;
}
REIMPL_REPLACE(0x1404e1420, leaf::Move_Large_Hash_Map_KZ);
void* Find_Context_Name_Map_KZ(const void* name, void* context) {
    void* fallback=engine::ai::Empty_Player_Hint_Map();
    if (context) {
        const auto index = static_cast<IndexedContext*>(context)->Index;
        auto* table = static_cast<Vector<HashMap>*>(engine::ai::Player_Hint_Maps_Vector());
        const auto count = static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(table->Last) - reinterpret_cast<std::intptr_t>(table->First)) >> 6);
        if (index < count) {
            auto* map = table->First + index;
            const auto hash = Name_Hash(map, name);
            NodeRange range;
            auto* found = static_cast<NodeRange*>(Find_String_Bucket_Range_KZ_Entry(map, &range, name, hash));
            void* node = found->Second ? found->Second : map->Head;
            if (node != map->Head) return &static_cast<NamedMapNode*>(node)->Value;
        }
    }
    return fallback;
}
REIMPL_REPLACE(0x1404e1e50, leaf::Find_Context_Name_Map_KZ);
void Reset_Name_Map_Vector_KZ(void* self, void* storage, std::uint64_t count, std::uint64_t capacity) {
    auto* vector = static_cast<Vector<HashMap>*>(self);
    auto* first = vector->First;
    if (first) {
        auto* last = vector->Last;
        for (auto* current = first; current != last; ++current) Destroy_Nested_Name_Map_KS(current);
        first = vector->First;
        const auto bytes = (reinterpret_cast<std::uint64_t>(vector->End) - reinterpret_cast<std::uint64_t>(first)) & ~std::uint64_t{0x3f};
        game_stl::Deallocate_Bytes(first, bytes);
    }
    auto* buffer = static_cast<HashMap*>(storage);
    vector->First = buffer; vector->Last = buffer + count; vector->End = buffer + capacity;
}
REIMPL_REPLACE(0x1404e4ec0, leaf::Reset_Name_Map_Vector_KZ);
} // namespace leaf
