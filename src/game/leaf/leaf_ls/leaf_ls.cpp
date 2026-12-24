#include "game/foundation/story_flags.hpp"
#include "game/foundation/name_references.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/render/graphics_startup.hpp"
// Original names unknown. Layouts and call order follow the assigned disassemblies.
#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/dword_pair_chunk.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_id/leaf_api_id.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jv/leaf_api_jv.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/memory.hpp"
#include <memory>
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
struct Tree_Node {
    Tree_Node* Left; Tree_Node* Parent; Tree_Node* Right;
    std::uint8_t Color; std::uint8_t Is_Nil; std::uint8_t Pad[6];
    std::uint64_t Key; std::uint64_t Value;
};
FIELD(Tree_Node, Left, 0); FIELD(Tree_Node, Parent, 8); FIELD(Tree_Node, Right, 0x10);
FIELD(Tree_Node, Is_Nil, 0x19); FIELD(Tree_Node, Key, 0x20);
struct Tree { Tree_Node* Head; std::uint64_t Size; };
FIELD(Tree, Head, 0); FIELD(Tree, Size, 8);
Tree_Node* Next(Tree_Node* node) {
    if (!node->Right->Is_Nil) {
        node = node->Right;
        while (!node->Left->Is_Nil) node = node->Left;
        return node;
    }
    auto* parent = node->Parent;
    while (!parent->Is_Nil && node == parent->Right) { node = parent; parent = parent->Parent; }
    return parent;
}
struct Hash_Node { Hash_Node* Next; Hash_Node* Prev; std::uint32_t Key; };
FIELD(Hash_Node, Next, 0); FIELD(Hash_Node, Prev, 8); FIELD(Hash_Node, Key, 0x10);
struct Bucket { Hash_Node* First; Hash_Node* Last; };
FIELD(Bucket, First, 0); FIELD(Bucket, Last, 8);
struct Hash_Map {
    std::uint32_t Traits; float Max_Load; Hash_Node* Head; std::uint64_t Size;
    Bucket* Buckets; Bucket* Buckets_Last; Bucket* Buckets_End;
    std::uint64_t Mask; std::uint64_t Bucket_Count;
};
FIELD(Hash_Map, Traits, 0); FIELD(Hash_Map, Max_Load, 4); FIELD(Hash_Map, Head, 8);
FIELD(Hash_Map, Size, 0x10); FIELD(Hash_Map, Buckets, 0x18);
FIELD(Hash_Map, Mask, 0x30); FIELD(Hash_Map, Bucket_Count, 0x38);
struct Insert_Result { Hash_Node* Node; bool Inserted; };
FIELD(Insert_Result, Node, 0); FIELD(Insert_Result, Inserted, 8);
struct Zero_Node { Hash_Node* Next; Hash_Node* Prev; std::uint32_t Key; std::uint8_t Zero_Value[0x24]; };
FIELD(Zero_Node, Key, 0x10); FIELD(Zero_Node, Zero_Value, 0x14); static_assert(sizeof(Zero_Node)==0x38);
struct List_Node { Hash_Node* Next; Hash_Node* Prev; std::uint32_t Key; std::uint32_t Pad; game_stl::List List; std::uint32_t Flag; };
FIELD(List_Node, Key, 0x10); FIELD(List_Node, List, 0x18); FIELD(List_Node, Flag, 0x28); static_assert(sizeof(List_Node)==0x30);
struct Vector_Node { Hash_Node* Next; Hash_Node* Prev; std::uint32_t Key; std::uint32_t Pad; game_stl::Vector<void*> Value; };
FIELD(Vector_Node, Key, 0x10); FIELD(Vector_Node, Value, 0x18); static_assert(sizeof(Vector_Node)==0x30);
struct Vector_Value { std::uint32_t Key; std::uint32_t Pad; game_stl::Vector<void*> Value; };
FIELD(Vector_Value, Key, 0); FIELD(Vector_Value, Value, 8);
struct Dword_Node { Hash_Node* Next; Hash_Node* Prev; std::uint32_t Values[4]; };
FIELD(Dword_Node, Values, 0x10); static_assert(sizeof(Dword_Node)==0x20);
std::uint64_t Hash_Key(std::uint32_t key) {
    const auto seed = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t bits = (seed % 0x1f31d) * 0x41a7 - (seed / 0x1f31d) * 0xb14;
    const auto value = static_cast<std::int32_t>(bits);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(value < 0 ? static_cast<std::int32_t>(bits + 0x7fffffff) : value));
}
template<bool Unsigned> bool Key_Less(std::uint32_t a, std::uint32_t b) {
    if constexpr(Unsigned) return a < b;
    else return static_cast<std::int32_t>(a) < static_cast<std::int32_t>(b);
}
template<bool Unsigned>
Hash_Node* Find_Position(Hash_Map* map, std::uint64_t hash, std::uint32_t key, Hash_Node*& found) {
    auto& bucket = map->Buckets[hash & map->Mask];
    Hash_Node* position = map->Head;
    auto* node = bucket.Last;
    found = nullptr;
    if (node != map->Head) {
        while (Key_Less<Unsigned>(key, node->Key)) {
            position = node;
            if (node == bucket.First) return position;
            node = node->Prev;
        }
        position = node->Next;
        if (!Key_Less<Unsigned>(node->Key, key)) found = node;
    }
    return position;
}
float Unsigned_Float(std::uint64_t value) {
    if (static_cast<std::int64_t>(value) >= 0) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half = static_cast<float>(static_cast<std::int64_t>((value >> 1) | (value & 1)));
    return half + half;
}
std::uint64_t Growth(Hash_Map* map, std::uint64_t count) {
    float value = std::ceil(Unsigned_Float(count) / map->Max_Load);
    std::uint64_t adjustment = 0;
    if (value >= 9223372036854775808.0f) {
        value -= 9223372036854775808.0f;
        if (!(value >= 9223372036854775808.0f)) adjustment = 0x8000000000000000ull;
    }
    const auto converted = static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(value))) + adjustment;
    const auto target = std::max(std::uint64_t{8}, converted);
    auto current = map->Bucket_Count;
    if (current < target) { if (current < 0x200) current *= 8; if (current < target || map->Bucket_Count >= 0x200) current = target; }
    return current;
}
template<int Kind>
void* Insert(Hash_Map* map, Insert_Result* out, const void* value) {
    const auto key = *static_cast<const std::uint32_t*>(value);
    const auto hash = Hash_Key(key);
    Hash_Node* found;
    auto* position = Find_Position<Kind==0>(map, hash, key, found);
    if (found) { out->Node = found; out->Inserted = false; return out; }
    constexpr std::uint64_t bytes = Kind==0 ? 0x38 : Kind==3 ? 0x20 : 0x30;
    if (map->Size == 0xffffffffffffffffull / bytes) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800768)); __assume(0);
    }
    auto* node = static_cast<Hash_Node*>(game_stl::Game_New(bytes));
    auto release_zero=[](Hash_Node* p){if constexpr(Kind==0)foundation::Deallocate_Sized(p,0x38);};
    std::unique_ptr<Hash_Node,decltype(release_zero)> pending(node,release_zero);
    node->Key = *static_cast<const std::uint32_t*>(value);
    if constexpr(Kind==0) {
        std::memset(reinterpret_cast<Zero_Node*>(node)->Zero_Value, 0, 0x24);
    } else if constexpr(Kind==1) {
        auto* n = reinterpret_cast<List_Node*>(node);
        n->List.Head = nullptr; n->List.Size = 0;
        auto* head = static_cast<game_stl::ListNode*>(game_stl::Game_New(0x40));
        head->Next = head; head->Prev = head; n->List.Head = head; n->Flag = 0;
    } else if constexpr(Kind==2) {
        leaf::Copy_Construct_Pointer_Vector_JL(&reinterpret_cast<Vector_Node*>(node)->Value, &static_cast<const Vector_Value*>(value)->Value);
    } else {
        auto* dst = reinterpret_cast<Dword_Node*>(node);
        auto* src = static_cast<const std::uint32_t*>(value);
        dst->Values[1] = src[1]; dst->Values[2] = src[2]; dst->Values[3] = src[3];
    }
    const auto count = map->Size + 1;
    if (Unsigned_Float(count) / Unsigned_Float(map->Bucket_Count) > map->Max_Load) {
        if constexpr(Kind==0) leaf::Rehash_Dword_Map_KY(map, Growth(map,count));
        else if constexpr(Kind==1) leaf::Rehash_Bucketed_Node_Map_Entry(map, Growth(map,count));
        else leaf::Rehash_Integer_Table_KU(map, leaf::Bucket_Count_For_Size_JL(map,count));
        position = Find_Position<Kind==0>(map, hash, node->Key, found);
    }
    auto* previous = position->Prev;
    ++map->Size;
    node->Next = position; node->Prev = previous; previous->Next = node; position->Prev = node;
    auto& bucket = map->Buckets[hash & map->Mask];
    if (bucket.First == map->Head) { bucket.First = node; bucket.Last = node; }
    else if (bucket.First == position) bucket.First = node;
    else if (bucket.Last == previous) bucket.Last = node;
    pending.release();
    out->Node = node; out->Inserted = true; return out;
}
bool Micro(ChunkWriterClass* writer, std::uint8_t id, const void* data, std::int32_t bytes) {
    bool ok = writer->Begin_Micro_Chunk(id);
    ok = writer->Write(data,bytes,nullptr) & ok;
    return writer->End_Micro_Chunk() & ok;
}
struct Reference_Settings {
    std::uint8_t Pad00[0x18]; std::uint32_t Value18, Value1c, Value20, Value24, Value28;
    std::uint8_t Pad2c[4]; DynamicVectorClass<std::uint64_t> First;
    DynamicVectorClass<std::uint64_t> Second; std::uint32_t Value60, Pad64, Value68, Value6c;
    float Triple70[3]; std::uint8_t Flag7c, Flag7d, Flag7e, Pad7f; std::uint32_t Value80, Value84;
};
FIELD(Reference_Settings, Value18,0x18); FIELD(Reference_Settings, Value1c,0x1c);
FIELD(Reference_Settings, Value20,0x20); FIELD(Reference_Settings, Value24,0x24); FIELD(Reference_Settings, Value28,0x28);
FIELD(Reference_Settings, First,0x30); FIELD(Reference_Settings, Second,0x48);
FIELD(Reference_Settings, Value60,0x60); FIELD(Reference_Settings, Value68,0x68); FIELD(Reference_Settings, Value6c,0x6c);
FIELD(Reference_Settings, Triple70,0x70); FIELD(Reference_Settings, Flag7c,0x7c); FIELD(Reference_Settings, Flag7d,0x7d);
FIELD(Reference_Settings, Flag7e,0x7e); FIELD(Reference_Settings, Value80,0x80); FIELD(Reference_Settings, Value84,0x84);
struct Named_Record { std::uint8_t Data[0x30]; }; static_assert(sizeof(Named_Record)==0x30);
struct Named_Settings {
    void* Pad00; game_stl::Vector<Named_Record> Records;
    std::uint8_t Flag20; std::uint8_t Pad21[3]; std::uint32_t Value24;
    Named_Record Default; std::uint32_t Value58, Value5c;
    DynamicVectorClass<std::uint64_t> References; std::uint8_t Flag78;
};
FIELD(Named_Settings, Records,8); FIELD(Named_Settings, Flag20,0x20); FIELD(Named_Settings, Value24,0x24);
FIELD(Named_Settings, Default,0x28); FIELD(Named_Settings, Value58,0x58); FIELD(Named_Settings, Value5c,0x5c);
FIELD(Named_Settings, References,0x60); FIELD(Named_Settings, Flag78,0x78);
bool Save_References(ChunkWriterClass* w, DynamicVectorClass<std::uint64_t>* list, std::uint32_t id, std::int32_t count) {
    bool ok = w->Begin_Chunk(id);
    for(std::int32_t i=0; i<count; ++i) ok = Micro(w,4,&list->Vector[i],8) & ok;
    return w->End_Chunk() & ok;
}
}

namespace leaf {
std::uint64_t Erase_Qword_Key_LS(void* self, const std::uint64_t* key) {
    auto* tree = static_cast<Tree*>(self); auto* head = tree->Head;
    auto* lower = head; auto* upper = head; auto* node = head->Parent;
    while(!node->Is_Nil) {
        if(node->Key < *key) node = node->Right;
        else { if(upper->Is_Nil && *key < node->Key) upper=node; lower=node; node=node->Left; }
    }
    node = upper->Is_Nil ? head->Parent : upper->Left;
    while(!node->Is_Nil) {
        if(*key < node->Key) { upper=node; node=node->Left; } else node=node->Right;
    }
    std::uint64_t count=0;
    for(node=lower; node!=upper; node=Next(node)) ++count;
    if(lower==head->Left && upper->Is_Nil) statics::Clear_Tree<0x14006c2e0,0x30>(static_cast<void**>(self));
    else while(lower!=upper) { auto* next=Next(lower); game_stl::Game_Delete(Extract_Tree_Node_LH(self,lower),0x30); lower=next; }
    return count;
}
REIMPL_REPLACE(0x140320330,leaf::Erase_Qword_Key_LS);
void* Insert_Unsigned_Zero_Record_LS(void* self,void* out,const void* key) { story::Operation operation(self);return Insert<0>(static_cast<Hash_Map*>(self),static_cast<Insert_Result*>(out),key); }
REIMPL_REPLACE(0x140325a40,leaf::Insert_Unsigned_Zero_Record_LS);
void* Insert_Empty_List_LS(void* self,void* out,const void* key) { return Insert<1>(static_cast<Hash_Map*>(self),static_cast<Insert_Result*>(out),key); }
REIMPL_REPLACE(0x140388370,leaf::Insert_Empty_List_LS);
void* Insert_Pointer_Vector_LS(void* self,void* out,const void* key) { return Insert<2>(static_cast<Hash_Map*>(self),static_cast<Insert_Result*>(out),key); }
REIMPL_REPLACE(0x14040c020,leaf::Insert_Pointer_Vector_LS);
void* Insert_Four_Dwords_LS(void* self,void* out,const void* key) { return Insert<3>(static_cast<Hash_Map*>(self),static_cast<Insert_Result*>(out),key); }
REIMPL_REPLACE(0x14040c2a0,leaf::Insert_Four_Dwords_LS);
bool Save_Reference_Settings_LS(void* self,void* writer) {
    auto* p=static_cast<Reference_Settings*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    bool ok=w->Begin_Chunk(1);
    ok=Micro(w,0,&p->Value18,4)&ok; ok=Micro(w,1,&p->Value1c,4)&ok;
    ok=Micro(w,2,&p->Value24,4)&ok; ok=Micro(w,15,&p->Value28,4)&ok;
    ok=Micro(w,3,&p->Value20,4)&ok; ok=Micro(w,6,&p->Value60,4)&ok;
    ok=Micro(w,8,&p->Value6c,4)&ok; ok=Micro(w,7,&p->Value68,4)&ok;
    ok=Micro(w,9,p->Triple70,12)&ok; ok=Micro(w,10,&p->Flag7c,1)&ok;
    ok=Micro(w,11,&p->Flag7e,1)&ok; ok=Micro(w,12,&p->Value80,4)&ok;
    ok=Micro(w,13,&p->Value84,4)&ok; ok=Micro(w,14,&p->Flag7d,1)&ok;
    ok=w->End_Chunk()&ok; ok=w->Begin_Chunk(0)&ok;
    auto count=p->First.ActiveCount; ok=Save_References(w,&p->First,4,count)&ok;
    count=p->Second.ActiveCount; ok=Save_References(w,&p->Second,5,count)&ok;
    return w->End_Chunk()&ok;
}
REIMPL_REPLACE(0x140340b00,leaf::Save_Reference_Settings_LS);
bool Save_Named_Record_Settings_LS(void* self,void* writer) {
    auto* p=static_cast<Named_Settings*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    bool ok=true; const auto count=static_cast<std::uint32_t>(p->Records.Last-p->Records.First);
    for(std::uint64_t i=0;i<count;++i) {
        ok=w->Begin_Chunk(4)&ok; ok=Write_Chunk_Record_Names_LS_Entry(&p->Records.First[i],w)&ok; ok=w->End_Chunk()&ok;
    }
    ok=w->Begin_Chunk(0x16)&ok; ok=Write_Chunk_Record_Names_LS_Entry(&p->Default,w)&ok; ok=w->End_Chunk()&ok;
    ok=w->Begin_Chunk(9)&ok; ok=Micro(w,2,&p->Flag20,1)&ok; ok=Micro(w,5,&p->Value24,4)&ok;
    ok=Micro(w,6,&p->Value58,4)&ok; ok=Micro(w,7,&p->Value5c,4)&ok; ok=Micro(w,0x15,&p->Flag78,1)&ok;
    ok=w->End_Chunk()&ok;
    return Save_References(w,&p->References,12,p->References.ActiveCount)&ok;
}
REIMPL_REPLACE(0x140344430,leaf::Save_Named_Record_Settings_LS);
}

namespace {
// Strings and vectors destroyed by 14034a8d0; the untouched gaps contain scalars.
struct String_Settings {
    game_stl::String Text00, Text20;
    game_stl::Vector<game_stl::String> Names40, Names58;
    game_stl::String Text70;
    game_stl::Vector<game_stl::String> Names90, NamesA8;
    game_stl::String TextC0, TextE0, Text100;
    game_stl::Vector<game_stl::String> Names120, Names138;
    game_stl::String Text150, Text170;
    game_stl::Vector<game_stl::String> Names190, Names1a8, Names1c0, Names1d8;
    game_stl::String Text1f0;
    game_stl::Vector<game_stl::String> Names210, Names228;
    game_stl::String Text240, Text260, Text280, Text2a0, Text2c0;
    std::uint8_t Pad2e0[0x78]; float Colors[4][4];
    std::uint8_t Pad398[0x28]; game_stl::String Text3c0;
};
FIELD(String_Settings,Text00,0); FIELD(String_Settings,Text20,0x20);
FIELD(String_Settings,Names40,0x40); FIELD(String_Settings,Names58,0x58); FIELD(String_Settings,Text70,0x70);
FIELD(String_Settings,Names90,0x90); FIELD(String_Settings,NamesA8,0xa8); FIELD(String_Settings,TextC0,0xc0);
FIELD(String_Settings,TextE0,0xe0); FIELD(String_Settings,Text100,0x100); FIELD(String_Settings,Names120,0x120);
FIELD(String_Settings,Names138,0x138); FIELD(String_Settings,Text150,0x150); FIELD(String_Settings,Text170,0x170);
FIELD(String_Settings,Names190,0x190); FIELD(String_Settings,Names1a8,0x1a8); FIELD(String_Settings,Names1c0,0x1c0);
FIELD(String_Settings,Names1d8,0x1d8); FIELD(String_Settings,Text1f0,0x1f0); FIELD(String_Settings,Names210,0x210);
FIELD(String_Settings,Names228,0x228); FIELD(String_Settings,Text240,0x240); FIELD(String_Settings,Text260,0x260);
FIELD(String_Settings,Text280,0x280); FIELD(String_Settings,Text2a0,0x2a0); FIELD(String_Settings,Text2c0,0x2c0);
FIELD(String_Settings,Colors,0x358); FIELD(String_Settings,Text3c0,0x3c0);
struct Vec3 { float X,Y,Z; }; static_assert(sizeof(Vec3)==12);
struct Bounds_Flag { std::uint8_t Pad[0x87]; std::uint8_t Enabled; }; FIELD(Bounds_Flag,Enabled,0x87);
struct Bounds_Owner {
    std::uint8_t Pad00[0x78]; Vec3 Position; std::uint8_t Pad84[0x214]; Bounds_Flag* Type;
};
FIELD(Bounds_Owner,Position,0x78); FIELD(Bounds_Owner,Type,0x298);
struct Bounds_Block { float Values[16]; }; static_assert(sizeof(Bounds_Block)==0x40);

struct NameRef_Node {
    NameRef_Node* Next; NameRef_Node* Prev; std::uint32_t Key; std::uint32_t Pad;
    std::uint8_t NameRef[0x20];
};
FIELD(NameRef_Node,Next,0); FIELD(NameRef_Node,Prev,8); FIELD(NameRef_Node,Key,0x10); FIELD(NameRef_Node,NameRef,0x18);
static_assert(sizeof(NameRef_Node)==0x38);
struct Record24 { std::uint8_t Data[0x18]; }; static_assert(sizeof(Record24)==0x18);
struct Record16 { std::uint8_t Data[0x10]; }; static_assert(sizeof(Record16)==0x10);
struct Owned_Vector { void* Pad; game_stl::Vector<Record16> Records; };
FIELD(Owned_Vector,Records,8); static_assert(sizeof(Owned_Vector)==0x20);
struct Container_Owner {
    void* Pad00; game_stl::List List;
    game_stl::Vector<void*> Buckets;
    std::uint8_t Pad30[0x10]; game_stl::Vector<Owned_Vector*> Owned;
    game_stl::Vector<Record24> Records58;
    std::uint8_t Pad70[8]; game_stl::Vector<void*> Values78;
    std::uint8_t Pad90[8]; game_stl::Vector<Record24> Records98;
    std::uint8_t PadB0[8]; game_stl::Vector<std::uint32_t> DwordsB8,DwordsD0;
    std::uint8_t PadE8[8]; game_stl::Vector<std::uint32_t> DwordsF0;
    std::uint8_t Nested108[0x48];
};
FIELD(Container_Owner,List,8); FIELD(Container_Owner,Buckets,0x18); FIELD(Container_Owner,Owned,0x40);
FIELD(Container_Owner,Records58,0x58); FIELD(Container_Owner,Values78,0x78); FIELD(Container_Owner,Records98,0x98);
FIELD(Container_Owner,DwordsB8,0xb8); FIELD(Container_Owner,DwordsD0,0xd0); FIELD(Container_Owner,DwordsF0,0xf0);
FIELD(Container_Owner,Nested108,0x108);
template<class T> void Free_If_Present(game_stl::Vector<T>* vector) { if(vector->First) game_stl::Free_Storage(vector); }
struct Saved_Node { Saved_Node* Next; Saved_Node* Prev; std::uint64_t Reference; std::uint32_t Value; };
FIELD(Saved_Node,Next,0); FIELD(Saved_Node,Reference,0x10); FIELD(Saved_Node,Value,0x18);
struct Reference_Groups {
    std::uint8_t Pad00[0x20]; std::int32_t Pair[2]; std::uint8_t Pad28[8];
    std::uint8_t Flag30,Flag31; std::uint8_t Pad32[3]; std::uint8_t Flag35,Flag36;
    std::uint8_t Pad37[0x21]; game_stl::Vector<game_stl::Vector<void*>> Groups;
    std::uint8_t Pad70[8]; Saved_Node* Head;
};
FIELD(Reference_Groups,Pair,0x20); FIELD(Reference_Groups,Flag30,0x30); FIELD(Reference_Groups,Flag31,0x31);
FIELD(Reference_Groups,Flag35,0x35); FIELD(Reference_Groups,Flag36,0x36);
FIELD(Reference_Groups,Groups,0x58); FIELD(Reference_Groups,Head,0x78);
}
namespace leaf {
void Destroy_String_Settings_LS(void* self) {
    auto* p=static_cast<String_Settings*>(self);
    game_stl::Tidy(&p->Text3c0);
    for(int i=3;i>=0;--i) tiny::Do_Nothing(); // Color destructors 1401f9440.
    game_stl::Tidy(&p->Text2c0); game_stl::Tidy(&p->Text2a0); game_stl::Tidy(&p->Text280);
    game_stl::Tidy(&p->Text260); game_stl::Tidy(&p->Text240);
    Tidy_Vector_Of_Strings_IY(&p->Names228); Tidy_Vector_Of_Strings_IY(&p->Names210);
    game_stl::Tidy(&p->Text1f0);
    Tidy_Vector_Of_Strings_IY(&p->Names1d8); Tidy_Vector_Of_Strings_IY(&p->Names1c0);
    Tidy_Vector_Of_Strings_IY(&p->Names1a8); Tidy_Vector_Of_Strings_IY(&p->Names190);
    game_stl::Tidy(&p->Text170); game_stl::Tidy(&p->Text150);
    Tidy_Vector_Of_Strings_IY(&p->Names138); Tidy_Vector_Of_Strings_IY(&p->Names120);
    game_stl::Tidy(&p->Text100); game_stl::Tidy(&p->TextE0); game_stl::Tidy(&p->TextC0);
    Tidy_Vector_Of_Strings_IY(&p->NamesA8); Tidy_Vector_Of_Strings_IY(&p->Names90);
    game_stl::Tidy(&p->Text70);
    Tidy_Vector_Of_Strings_IY(&p->Names58); Tidy_Vector_Of_Strings_IY(&p->Names40);
    game_stl::Tidy(&p->Text20); game_stl::Tidy(&p->Text00);
}
REIMPL_REPLACE(0x14034a8d0,leaf::Destroy_String_Settings_LS);
std::uint32_t Consume_Surface_Name_LS(void* text) {
    auto* s=static_cast<game_stl::String*>(text);
    const char* data=s->c_str(); const auto size=s->Size;
    // These tokens are encoded as immediate character comparisons in the original.
    const char* names[]={"DEFAULT","GRASS","DIRT","SNOW","WATER","CONCRETE","SPACE","MUD","ICE","LAVA","GOOD_GROUND","HIGH_GROUND","SLOW_GROUND","DAMAGE_GROUND"};
    constexpr std::uint32_t codes[]={0,1,2,3,4,5,18,6,7,8,12,13,14,15};
    std::uint32_t result=0xffffffffu;
    for(std::size_t i=0;i<14;++i) if(size==std::strlen(names[i]) && std::memcmp(data,names[i],static_cast<std::size_t>(size))==0) { result=codes[i]; break; }
    // The final comparison includes the terminating NUL (15 bytes).
    if(result==0xffffffffu && size==15 && std::memcmp(data,"INFANTRY_GROUND",15)==0) result=16;
    game_stl::Tidy(s); return result;
}
REIMPL_REPLACE(0x140356f60,leaf::Consume_Surface_Name_LS);

void Assign_NameRef_Hash_List_LS(void* self,const void* source) {
    auto* map=static_cast<Hash_Map*>(self);auto* src=static_cast<const Hash_Map*>(source);
    if(map==src)return;
    // Stage a complete owning map: no live keys or bucket links change on failure.
    struct Pending_Map {
        Hash_Map Value{};
        ~Pending_Map(){
            auto& v=Value;
            if(v.Head){auto* head=reinterpret_cast<NameRef_Node*>(v.Head);auto* n=head->Next;while(n!=head){auto* next=n->Next;foundation::Unregister_Name_Reference_Vector(n->NameRef);game_stl::Game_Delete(n,0x38);n=next;}game_stl::Game_Delete(head,0x38);}
            if(v.Buckets)game_stl::Deallocate_Bytes(v.Buckets,reinterpret_cast<std::uintptr_t>(v.Buckets_End)-reinterpret_cast<std::uintptr_t>(v.Buckets));
        }
    } pending;
    auto& stage=pending.Value;stage.Traits=src->Traits;stage.Max_Load=src->Max_Load;stage.Bucket_Count=map->Bucket_Count;
    auto* head=static_cast<NameRef_Node*>(game_stl::Game_New(0x38));head->Next=head->Prev=head;stage.Head=reinterpret_cast<Hash_Node*>(head);
    Rehash_Integer_Table_KU(&stage,Growth(&stage,src->Size));
    auto* source_head=reinterpret_cast<NameRef_Node*>(src->Head);
    for(auto* from=source_head->Next;from!=source_head;from=from->Next){
        auto* node=static_cast<NameRef_Node*>(game_stl::Game_New(0x38));
        node->Key=from->Key;
        try{foundation::Construct_Name_Reference_Vector(node->NameRef,nullptr,false);}catch(...){game_stl::Game_Delete(node,0x38);throw;}
        node->Prev=head->Prev;node->Next=head;head->Prev->Next=node;head->Prev=node;++stage.Size;
        foundation::Assign_Name_Reference_Vector(node->NameRef,from->NameRef);
        // Native marks reused nodes by ordinal; new copies had an undefined byte.
        // The owned default constructor gives new copies deterministic append semantics.
        reinterpret_cast<foundation::Name_Reference_Vector*>(node->NameRef)->PendingClear=stage.Size<=map->Size?1:0;
    }
    Rehash_Integer_Table_KU(&stage,stage.Bucket_Count);
    std::swap(*map,stage); // Pending_Map retires only the previous published owner.
}
REIMPL_REPLACE(0x140379890,leaf::Assign_NameRef_Hash_List_LS);
void Destroy_Container_Owner_LS(void* self) {
    auto* p=static_cast<Container_Owner*>(self);
    Clear_Record_Vectors_LS_Entry(p->Nested108);
    Free_If_Present(&p->DwordsF0); Free_If_Present(&p->DwordsD0); Free_If_Present(&p->DwordsB8);
    Free_If_Present(&p->Records98); Free_If_Present(&p->Values78); Free_If_Present(&p->Records58);
    for(std::uint32_t i=0;i<p->Owned.size();++i) {
        auto* entry=p->Owned.First[i];
        if(entry) { Free_If_Present(&entry->Records); game_stl::Game_Delete(entry,0x20); }
    }
    p->Owned.Last=p->Owned.First; Free_If_Present(&p->Owned);
    // This bucket array is released even when null, using last rather than capacity.
    game_stl::Deallocate_Bytes(p->Buckets.First,static_cast<std::uint64_t>(p->Buckets.Last-p->Buckets.First)*8);
    p->Buckets.First=nullptr; p->Buckets.Last=nullptr; p->Buckets.End=nullptr;
    auto* head=p->List.Head;
    head->Prev->Next=nullptr;
    auto* node=head->Next;
    while(node) { auto* next=node->Next; game_stl::Game_Delete(node,0x20); node=next; }
    game_stl::Game_Delete(p->List.Head,0x20);
}
REIMPL_REPLACE(0x1403b54d0,leaf::Destroy_Container_Owner_LS);
bool Save_Reference_Groups_LS(void* self,void* writer) {
    auto* p=static_cast<Reference_Groups*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    std::int32_t count=static_cast<std::int32_t>(p->Groups.size());
    bool ok=w->Begin_Chunk(0); void* identity=self;
    ok=Micro(w,4,&identity,8)&ok; foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    identity=self; ok=Micro(w,5,&identity,8)&ok; foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok=foundation::save_dword_pair(p->Pair,w,11)&ok;
    ok=Micro(w,2,&p->Flag30,1)&ok; ok=Micro(w,3,&p->Flag31,1)&ok;
    ok=Micro(w,6,&p->Flag35,1)&ok; ok=Micro(w,7,&p->Flag36,1)&ok;
    ok=Micro(w,8,&count,4)&ok; ok=w->End_Chunk()&ok;
    for(std::int32_t i=0;i<count;++i) {
        auto* group=&p->Groups.First[i];
        const auto entries=static_cast<std::uint32_t>(group->size());
        bool part=w->Begin_Chunk(9);
        for(std::uint64_t j=0;j<entries;++j) {
            if(group->First[j]) tiny::Do_Nothing(); // 1401fed10(0,0,entry).
            part=Micro(w,3,&group->First[j],8)&part;
        }
        part=w->End_Chunk()&part; ok=part&ok;
    }
    if(reinterpret_cast<std::uintptr_t>(self)==std::uintptr_t{0}-0x70 || !writer) return false;
    bool part=w->Begin_Chunk(10);
    for(auto* node=p->Head->Next;node!=p->Head;node=node->Next) {
        bool record=w->Begin_Chunk(0); record=Micro(w,1,&node->Reference,8)&record;
        record=Micro(w,2,&node->Value,4)&record; record=w->End_Chunk()&record;
        part=record&part;
    }
    return w->End_Chunk()&part&ok;
}
REIMPL_REPLACE(0x1403bf740,leaf::Save_Reference_Groups_LS);
}

namespace {
struct Camera_State {
    std::uint8_t Pad00[0xc]; Vec3 Start; void* Camera;
    std::uint8_t Pad20[8]; Vec3 Target; float Scale;
    std::uint8_t Pad38[4]; float Progress; std::uint32_t Pad40; std::uint32_t Mode;
    std::uint32_t Pad48; float Height; float Angle;
};
FIELD(Camera_State,Start,0xc); FIELD(Camera_State,Camera,0x18); FIELD(Camera_State,Target,0x28);
FIELD(Camera_State,Scale,0x34); FIELD(Camera_State,Progress,0x3c); FIELD(Camera_State,Mode,0x44);
FIELD(Camera_State,Height,0x4c); FIELD(Camera_State,Angle,0x50);
struct Mode_Data { std::uint8_t Pad[0x618]; std::uint32_t Mode; }; FIELD(Mode_Data,Mode,0x618);
struct Mode_Manager { std::uint8_t Pad[0x18]; Mode_Data* Data; }; FIELD(Mode_Manager,Data,0x18);
struct Camera_Globals { float Angle,End_Angle,Height,Height_Factor,X_Factor,Y_Factor,Z_Factor; };
FIELD(Camera_Globals,Angle,0); FIELD(Camera_Globals,End_Angle,4); FIELD(Camera_Globals,Height,8);
FIELD(Camera_Globals,Height_Factor,12); FIELD(Camera_Globals,X_Factor,16); FIELD(Camera_Globals,Y_Factor,20); FIELD(Camera_Globals,Z_Factor,24);
struct Matrix34 { float M[3][4]; }; static_assert(sizeof(Matrix34)==0x30);
void Set_Translation(Matrix34* m,float x,float y,float z) {
    m->M[0][3]=((y*0.0f+x)+z*0.0f)+0.0f;
    m->M[1][3]=((x*0.0f+y)+z*0.0f)+0.0f;
    m->M[2][3]=((y*0.0f+x*0.0f)+z)+0.0f;
}
struct Distance_Node { std::uint8_t Pad[8]; float X,Y; };
FIELD(Distance_Node,X,8); FIELD(Distance_Node,Y,12);
float Distance(const Distance_Node* node,const float* point) {
    const float x=node->X-point[0], y=node->Y-point[1], z=0.0f-point[2];
    return (x*x+y*y)+z*z;
}
bool Distance_Less(const Distance_Node* a,const Distance_Node* b,const float* point) {
    return !a || (b && Distance(a,point)<Distance(b,point));
}
struct Partition_Result { Distance_Node** First; Distance_Node** Last; };
FIELD(Partition_Result,First,0); FIELD(Partition_Result,Last,8);
}
namespace leaf {
void Update_Camera_Transform_LS(void* self) {
    auto* p=static_cast<Camera_State*>(self);
    if(!p->Camera) return;
    Matrix34 m{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};
    auto* globals=engine::config::Game_Constants_Field<Camera_Globals,0x19c>();
    // .rdata: pi 1408007dc, 2 1408007d4, 360 1408007f4, 90 1408007ec.
    const float radians=(3.1415927410125732f*2.0f)/360.0f;
    float height;
    if(p->Mode-1u>2u) {
        Set_Translation(&m,p->Start.X,p->Start.Y,p->Start.Z);
        Rotate_Transform_X_BW(&m,radians*90.0f);
        auto* manager=*engine::modes::Manager_Field<Mode_Manager*,0x38>();
        if(manager && manager->Data->Mode-2u<=1u) {
            Rotate_Transform_X_BW(&m,radians*p->Angle); height=p->Height;
        } else {
            Rotate_Transform_X_BW(&m,radians*globals->Angle); height=globals->Height;
        }
    } else {
        float t=p->Progress;
        if(p->Mode==2) t=1.0f-t;
        float eased;
        if(0.0f>t) eased=0.0f;
        else {
            t=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f),_mm_set_ss(t)));
            if(0.0f>=t) eased=0.0f;
            else if(t>=1.0f) eased=1.0f;
            else { const float ratio=(t-0.0f)/(1.0f-0.0f); eased=(3.0f-ratio*2.0f)*(ratio*ratio); }
        }
        const float scale=p->Scale;
        const float x=((scale*globals->X_Factor+p->Target.X)-p->Start.X)*eased+p->Start.X;
        const float y=((scale*globals->Y_Factor+p->Target.Y)-p->Start.Y)*eased+p->Start.Y;
        const float z=((scale*globals->Z_Factor+p->Target.Z)-p->Start.Z)*eased+p->Start.Z;
        const float angle=(globals->End_Angle-globals->Angle)*eased+globals->Angle;
        height=(globals->Height_Factor*p->Scale-globals->Height)*eased+globals->Height;
        Set_Translation(&m,x,y,z);
        Rotate_Transform_X_BW(&m,radians*90.0f);
        Rotate_Transform_X_BW(&m,radians*angle);
    }
    for(auto& row:m.M) row[3]=row[3]+((row[0]*0.0f+row[1]*0.0f)+row[2]*height);
    Copy_Block48_LS_Entry(p->Camera,reinterpret_cast<const std::uint32_t*>(&m));
    std::uint32_t value;
    Read_Sub_Words_48_4c_Entry(p->Camera,&value,nullptr);
    const float second=engine::graphics::Graphics_Aspect();
    Set_Sub_Floats_LS_Entry(p->Camera,std::bit_cast<float>(value),second);
}
REIMPL_REPLACE(0x1403c3590,leaf::Update_Camera_Transform_LS);
void* Partition_By_Distance_LS(void* result,void* first,void* last,const float* point) {
    auto* out=static_cast<Partition_Result*>(result);
    auto* begin=static_cast<Distance_Node**>(first); auto* end=static_cast<Distance_Node**>(last);
    auto* middle=begin+((end-begin)>>1); auto* back=end-1;
    if(back-begin>40) {
        const auto step=(back-begin+1)>>3;
        Sort_Three_By_Distance_LS_Entry(begin,begin+step,begin+step*2,point);
        Sort_Three_By_Distance_LS_Entry(middle-step,middle,middle+step,point);
        Sort_Three_By_Distance_LS_Entry(back-step*2,back-step,back,point);
        Sort_Three_By_Distance_LS_Entry(begin+step,middle,back-step,point);
    } else Sort_Three_By_Distance_LS_Entry(begin,middle,back,point);
    auto* equal_first=middle; auto* equal_last=middle+1;
    while(begin<equal_first && !Distance_Less(equal_first[-1],*equal_first,point) && !Distance_Less(*equal_first,equal_first[-1],point)) --equal_first;
    while(equal_last<end && !Distance_Less(*equal_last,*equal_first,point) && !Distance_Less(*equal_first,*equal_last,point)) ++equal_last;
    auto* scan_left=equal_first; auto* scan_right=equal_last;
    for(;;) {
        for(;scan_right<end;++scan_right) {
            if(Distance_Less(*equal_first,*scan_right,point)) continue;
            if(Distance_Less(*scan_right,*equal_first,point)) break;
            if(equal_last!=scan_right) std::swap(*equal_last,*scan_right);
            ++equal_last;
        }
        for(;begin<scan_left;--scan_left) {
            auto* candidate=scan_left-1;
            if(Distance_Less(*candidate,*equal_first,point)) continue;
            if(Distance_Less(*equal_first,*candidate,point)) break;
            --equal_first;
            if(equal_first!=candidate) std::swap(*equal_first,*candidate);
        }
        if(scan_left==begin) {
            if(scan_right==end) { out->First=equal_first; out->Last=equal_last; return out; }
            if(equal_last!=scan_right) std::swap(*equal_first,*equal_last);
            ++equal_last;
            std::swap(*equal_first,*scan_right); ++equal_first; ++scan_right;
        } else {
            --scan_left;
            if(scan_right==end) {
                --equal_first;
                if(scan_left==equal_first) { --equal_last; std::swap(*equal_first,*equal_last); }
                else {
                    --equal_last;
                    auto* saved=*scan_left;
                    *scan_left=*equal_first; *equal_first=saved;
                    *equal_first=*equal_last; *equal_last=saved;
                }
            } else { std::swap(*scan_right,*scan_left); ++scan_right; }
        }
    }
}
REIMPL_REPLACE(0x1403c5390,leaf::Partition_By_Distance_LS);
}
