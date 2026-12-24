#include "game/render/blob.hpp"
#include "game/render/game_scene.hpp"
#include "game/lua/script/signal_wrapper_cache.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/result_pool.hpp"
#include "game/foundation/converter_registry.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/render/cubic_spline.hpp"
#include "game/net/packet_filter.hpp"
// Ready-retry leaf group lt. Names without RTTI are descriptive; original names unknown.
#include "core/hook.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <new>
#include <string>

std::int64_t Name_Hash_Schrage(std::uint64_t unused, const std::string* key);

namespace {
using game_stl::String;
using game_stl::WString;
using game_stl::Vector;
using game_stl::ListNode;

// alBlob RTTI: 0x140819140, secondary tables +0x10 and +0x20.
struct AlBlob {
    void* Vtable;
    std::uint8_t Unknown08[8];
    void* LinkVtable;
    std::uint8_t Unknown18[8];
    void* CullVtable;
    std::uint8_t Unknown28[0xf4];
    float Color[3];
};
static_assert(offsetof(AlBlob, Vtable) == 0);
static_assert(offsetof(AlBlob, LinkVtable) == 0x10);
static_assert(offsetof(AlBlob, CullVtable) == 0x20);
static_assert(offsetof(AlBlob, Color) == 0x11c);

// 0x1401c0640: list node value begins at +0x10, allocation size 0x88.
struct TextNode { TextNode* Next; TextNode* Previous; std::uint8_t Value[0x78]; };
struct TextList { TextNode* Head; };
static_assert(offsetof(TextNode, Next) == 0);
static_assert(offsetof(TextNode, Previous) == 8);
static_assert(offsetof(TextNode, Value) == 0x10);
static_assert(sizeof(TextNode) == 0x88);
static_assert(offsetof(TextList, Head) == 0);

// 0x1401e3ed0 clears narrow and wide names but retains their allocations.
struct FileState {
    std::uint8_t Unknown00[8];
    std::int32_t Index;
    std::uint8_t Unknown0c[4];
    String Name;
    std::int32_t Status;
    std::uint8_t Unknown34[0x24];
    WString WideName;
    std::uint16_t Flags;
    std::uint8_t Unknown7a[6];
    std::uint64_t Position;
    std::uint64_t Length;
    std::uint16_t Mode;
    std::uint8_t Active;
};
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
FIELD(FileState, Index, 8); FIELD(FileState, Name, 0x10); FIELD(FileState, Status, 0x30);
FIELD(FileState, WideName, 0x58); FIELD(FileState, Flags, 0x78); FIELD(FileState, Position, 0x80);
FIELD(FileState, Length, 0x88); FIELD(FileState, Mode, 0x90); FIELD(FileState, Active, 0x92);

struct NamedNode { ListNode Links; String Name; std::uint8_t Unknown30[0x18]; };
FIELD(NamedNode, Name, 0x10); static_assert(sizeof(NamedNode) == 0x48);

// Hash header verified by 0x140221820 and the two 0x40-byte singleton initializers.
struct HashHeader {
    std::uint8_t Flags;
    std::uint8_t FlagsHigh;
    std::uint8_t Unknown02[2];
    float MaxLoad;
    ListNode* Head;
    std::uint64_t Size;
    Vector<std::uint64_t> Buckets;
    std::uint64_t Mask;
    std::uint64_t BucketCount;
};
FIELD(HashHeader, Flags, 0); FIELD(HashHeader, MaxLoad, 4); FIELD(HashHeader, Head, 8);
FIELD(HashHeader, FlagsHigh, 1);
FIELD(HashHeader, Size, 0x10); FIELD(HashHeader, Buckets, 0x18);
FIELD(HashHeader, Mask, 0x30); FIELD(HashHeader, BucketCount, 0x38);
static_assert(sizeof(HashHeader) == 0x40);
// SignalDispatcherClass, RTTI table 0x140853430.
struct SignalDispatcher { void* Vtable; HashHeader Listeners; Vector<void*> Pending; Vector<void*> Deferred; };
FIELD(SignalDispatcher, Vtable, 0); FIELD(SignalDispatcher, Listeners, 8);
FIELD(SignalDispatcher, Pending, 0x48); FIELD(SignalDispatcher, Deferred, 0x60);

struct OwnedBlock { void* Data; std::uint8_t Unknown08[0x10]; };
struct ValueNode { ValueNode* Next; std::uint8_t Unknown08[0x28]; OwnedBlock* Value; };
struct OwnedMaps { std::uint8_t Unknown00[8]; HashHeader Names; HashHeader Identities; };
FIELD(OwnedBlock, Data, 0); FIELD(ValueNode, Next, 0); FIELD(ValueNode, Value, 0x30);
FIELD(OwnedMaps, Names, 8); FIELD(OwnedMaps, Identities, 0x48);

// 0x14022c3f0 / 0x14022c470: unaligned dword pair at +0xc.
struct ListState {
    std::uint64_t Owner;
    std::uint8_t Active;
    std::uint8_t Unknown09[3];
    std::uint32_t State;
    std::uint32_t Flags;
    std::uint8_t Unknown14[4];
    game_stl::List Entries;
    std::uint64_t Context;
    std::int32_t Index;
    std::uint8_t Unknown34[4];
    std::uint64_t Begin;
    std::uint64_t End;
    std::uint32_t Count;
    float Weight;
    std::uint32_t Reserved;
    std::uint32_t Kind;
    std::uint16_t Modes;
};
FIELD(ListState, Owner, 0); FIELD(ListState, Active, 8); FIELD(ListState, State, 0xc);
FIELD(ListState, Flags, 0x10); FIELD(ListState, Entries, 0x18); FIELD(ListState, Context, 0x28);
FIELD(ListState, Index, 0x30); FIELD(ListState, Begin, 0x38); FIELD(ListState, End, 0x40);
FIELD(ListState, Count, 0x48); FIELD(ListState, Weight, 0x4c); FIELD(ListState, Reserved, 0x50);
FIELD(ListState, Kind, 0x54); FIELD(ListState, Modes, 0x58);
void Reset_List_State(ListState* p) {
    p->Owner = 0; p->Active = 0; p->State = 0; p->Flags = 0;
    p->Context = 0; p->Index = -1; p->Begin = 0; p->End = 0;
    p->Count = 0; p->Weight = 0.5f; p->Reserved = 0; p->Kind = 3; p->Modes = 0;
}

struct FileRecord {
    std::uint64_t Owner;
    std::uint64_t Context;
    std::uint64_t Position;
    std::uint32_t State;
    std::uint8_t Unknown1c[4];
    std::uint64_t Buffer;
    std::uint64_t Length;
    std::uint32_t Flags;
    std::uint16_t Mode;
    std::uint8_t Active;
    std::uint8_t Unknown37;
    String Name;
    alignas(FileClass) std::uint8_t FileStorage[sizeof(FileClass)];
    String Source;
    String Destination;
};
FIELD(FileRecord, Owner, 0); FIELD(FileRecord, Context, 8); FIELD(FileRecord, Position, 0x10);
FIELD(FileRecord, State, 0x18); FIELD(FileRecord, Buffer, 0x20); FIELD(FileRecord, Length, 0x28);
FIELD(FileRecord, Flags, 0x30); FIELD(FileRecord, Mode, 0x34); FIELD(FileRecord, Active, 0x36);
FIELD(FileRecord, Name, 0x38); FIELD(FileRecord, FileStorage, 0x58);
FIELD(FileRecord, Source, 0xe0); FIELD(FileRecord, Destination, 0x100);

// SplineClass RTTI at 0x140854ef8; qword stores leave +0x88 and +0xa8 untouched.
struct Spline {
    void* Vtable;
    std::uint32_t References;
    std::uint8_t Unknown0c[4];
    std::uint64_t Values[15];
    std::uint8_t Unknown88[8];
    Vector<void*> Points;
    std::uint8_t Unknowna8[8];
    Vector<void*> Tangents;
};
FIELD(Spline, Vtable, 0); FIELD(Spline, References, 8); FIELD(Spline, Values, 0x10);
FIELD(Spline, Points, 0x90); FIELD(Spline, Tangents, 0xb0);

struct HashResult { void* Next; ValueNode* Found; };
FIELD(HashResult, Next, 0); FIELD(HashResult, Found, 8);


struct LuaOwner { std::uint8_t Unknown00[0x58]; lua50::lua_State* State; };
struct LuaClosureValue { void* Vtable; std::uint32_t References; std::uint8_t Unknown0c[4]; lua50::Closure* Closure; };
struct LuaUserVar { void* Vtable; std::uint8_t Unknown08[8]; HashHeader* Map; };
FIELD(LuaOwner, State, 0x58); FIELD(LuaClosureValue, Vtable, 0);
FIELD(LuaClosureValue, References, 8); FIELD(LuaClosureValue, Closure, 0x10);
FIELD(LuaUserVar, Vtable, 0); FIELD(LuaUserVar, Map, 0x10);

struct KeyedText { std::uint64_t Key; String Text; };
FIELD(KeyedText, Text, 8); static_assert(sizeof(KeyedText) == 0x28);
struct Camera { void* Vtable; std::uint8_t Unknown08[0x38]; void* Data; };
FIELD(Camera, Vtable, 0); FIELD(Camera, Data, 0x40);

// SceneClass and ReferenceListClass<ModelClass> RTTI 0x140859868 / 0x140859850.
struct Scene {
    void* Vtable;
    std::uint32_t References;
    std::uint8_t Unknown0c[4];
    void* Owner;
    void* ModelsVtable;
    MultiLinkedListNode Sentinel;
    std::uint32_t Count;
    std::uint32_t Enabled;
    std::int32_t Current;
    std::uint8_t Unknown54[4];
    void* Context;
    float NearDistance;
    float FarDistance;
    float ScaleX;
    float ScaleY;
    float ScaleZ;
    std::uint8_t Active;
};
FIELD(Scene, Vtable, 0); FIELD(Scene, References, 8); FIELD(Scene, Owner, 0x10);
FIELD(Scene, ModelsVtable, 0x18); FIELD(Scene, Sentinel, 0x20); FIELD(Scene, Count, 0x48);
FIELD(Scene, Enabled, 0x4c); FIELD(Scene, Current, 0x50); FIELD(Scene, Context, 0x58);
FIELD(Scene, NearDistance, 0x60); FIELD(Scene, FarDistance, 0x64); FIELD(Scene, ScaleX, 0x68);
FIELD(Scene, ScaleY, 0x6c); FIELD(Scene, ScaleZ, 0x70); FIELD(Scene, Active, 0x74);
#undef FIELD

void Initialize_Global_Map(std::uintptr_t address) {
    auto*& global = *reimpl::at<HashHeader*>(address);
    if (global != nullptr) return;
    auto* p = static_cast<HashHeader*>(game_stl::Game_New(0x40));
    if (p) {
        p->MaxLoad = 0; p->Flags = 0; p->FlagsHigh = 0; p->Head = nullptr; p->Size = 0;
        auto* head = static_cast<ListNode*>(game_stl::Game_New(0x28));
        head->Next = head; head->Prev = head; p->Head = head;
        p->Buckets.First = nullptr; p->Buckets.Last = nullptr; p->Buckets.End = nullptr;
        p->Mask = 7; p->BucketCount = 8; p->MaxLoad = 1;
        leaf::Assign_Qword_Storage_KO(&p->Buckets, 0x10, reinterpret_cast<std::uint64_t>(p->Head));
    }
    global = p;
}
} // namespace

namespace leaf {
void* Destroy_Al_Blob_LT(void* self) {
    auto* p = static_cast<AlBlob*>(self);
    engine::graphics::Install_Blob_Tables(self);
    auto* vector = engine::graphics::Blob_Queue<Vector<void*>>();
    for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(
            static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(vector->Last) -
                                      reinterpret_cast<std::uintptr_t>(vector->First)) >> 3); ++i)
        vector->First[i] = nullptr;
    vector->Last = vector->First;
    tiny::Do_Nothing(); // 0x1401f9440: trivial Color3 destructor at +0x11c.
    return Destroy_Al_Renderable_LK(self);
}
REIMPL_REPLACE(0x14013a3c0, leaf::Destroy_Al_Blob_LT);

void Destroy_Text_List_LT(void* self) {
    auto* p = static_cast<TextList*>(self);
    auto* head = p->Head;
    head->Previous->Next = nullptr;
    for (auto* node = head->Next; node;) {
        auto* next = node->Next;
        Destroy_Text_Record_LL(p, &node->Value);
        game_stl::Game_Delete(node, 0x88);
        node = next;
    }
    game_stl::Game_Delete(p->Head, 0x88);
}
REIMPL_REPLACE(0x1401c0640, leaf::Destroy_Text_List_LT);



void Delete_Named_Node_LT(void*, void* node) {
    auto* p = static_cast<NamedNode*>(node);
    game_stl::Tidy(&p->Name);
    game_stl::Game_Delete(p, 0x48);
}
REIMPL_REPLACE(0x14021b3a0, leaf::Delete_Named_Node_LT);

void* Construct_Signal_Dispatcher_LT(void* self) {
    return engine::signals::Construct_Dispatcher(self);
}
REIMPL_REPLACE(0x140221820, leaf::Construct_Signal_Dispatcher_LT);





void* Construct_File_Record_LT(void* self, std::uint64_t owner, std::uint64_t context) {
    auto* p = static_cast<FileRecord*>(self);
    p->Owner = owner; p->Position = 0; p->State = 0; p->Buffer = 0; p->Length = 0;
    p->Flags = 0; p->Mode = 0; p->Active = 0;
    p->Name.Pointer = nullptr; p->Name.Size = 0; p->Context = context; p->Name.Capacity = 15;
    ::new (p->FileStorage) FileClass;
    p->Source.Pointer = nullptr; p->Source.Size = 0; p->Source.Capacity = 15;
    p->Destination.Pointer = nullptr; p->Destination.Size = 0; p->Destination.Capacity = 15;
    return self;
}
REIMPL_REPLACE(0x14022eca0, leaf::Construct_File_Record_LT);

void* Construct_Spline_LT(void* self) {return engine::graphics::Construct_Cubic_Spline(self);}
REIMPL_REPLACE(0x14022fa30, leaf::Construct_Spline_LT);

std::uint64_t Find_Global_Named_Value_LT(const void* key) {
    void* map = static_cast<void*>(foundation::Conversion_Names());
    const auto hash = Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(map), static_cast<const std::string*>(key));
    HashResult storage;
    auto* result = static_cast<HashResult*>(Find_String_Hash_Position_KO(map, &storage, key, hash));
    auto* node = result->Found;
    if (!node || node == reinterpret_cast<ValueNode*>(foundation::Conversion_Names()->Head)) return 0;
    return reinterpret_cast<std::uint64_t>(node->Value);
}
REIMPL_REPLACE(0x14023b030, leaf::Find_Global_Named_Value_LT);



void* Make_Lua_Closure_Value_LT(void* self, std::uint32_t index) {
    auto* closure = Petroglyph_Closure_From_Proto_Index(static_cast<LuaOwner*>(self)->State, index);
    if (!closure) return nullptr;
    auto* p = static_cast<LuaClosureValue*>(game_stl::Game_New(0x18));
    if (!p) return nullptr;
    p->References = 0;
    engine::lua::Initialize_Pointer_Header(p,engine::lua::Pointer_Kind::Function);
    p->Closure = closure;
    return p;
}
REIMPL_REPLACE(0x1402456a0, leaf::Make_Lua_Closure_Value_LT);

void* Destroy_Lua_User_Var_LT(void* self) {
    return engine::lua::Destroy_User_Base(self);
}
REIMPL_REPLACE(0x140249eb0, leaf::Destroy_Lua_User_Var_LT);

void Ensure_Global_List_LT() {engine::lua::Initialize_Result_Table_Pool();}
REIMPL_REPLACE(0x14024aab0, leaf::Ensure_Global_List_LT);

void Destroy_Keyed_Text_Range_LT(void* first, void* last) {
    auto* p = static_cast<KeyedText*>(first);
    auto* end = static_cast<KeyedText*>(last);
    for (; p != end; ++p) game_stl::Tidy(&p->Text);
}
REIMPL_REPLACE(0x14024c630, leaf::Destroy_Keyed_Text_Range_LT);
void Ensure_Global_Map_A_LT() { engine::lua::Script_Proxy_Cache(); }
REIMPL_REPLACE(0x140258550, leaf::Ensure_Global_Map_A_LT);
void Ensure_Global_Map_B_LT() { engine::lua::Signal_Wrapper_Cache(); }
REIMPL_REPLACE(0x140259560, leaf::Ensure_Global_Map_B_LT);



void* Allocate_Vector32_LT(void* self, std::uint64_t count) {
    auto* vector = static_cast<Vector<String>*>(self);
    if (count > 0x7ffffffffffffffULL) Throw_Bad_Array_New_Length_Entry();
    auto* first = static_cast<String*>(game_stl::Allocate_Bytes(count * 0x20));
    vector->First = first; vector->Last = first;
    auto* end = reinterpret_cast<String*>(reinterpret_cast<std::uintptr_t>(first) + count * 0x20);
    vector->End = end;
    return end;
}
REIMPL_REPLACE(0x14025fdf0, leaf::Allocate_Vector32_LT);



void* Construct_Scene_LT(void* self) {
    return engine::graphics::Construct_Game_Scene(self);
}
REIMPL_REPLACE(0x1402668c0, leaf::Construct_Scene_LT);
} // namespace leaf
