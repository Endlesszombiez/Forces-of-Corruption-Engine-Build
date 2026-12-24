#include "game/gameobject/type_lifetime.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/modes/action_settings.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ui/notifications.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/ability/slicer_runtime.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/application/runtime.hpp"
#include "game/render/window_platform.hpp"
// leaf_ob: recovered routines; original names unknown except RTTI classes.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox_sort.hpp"
#include "game/leaf/leaf_fl/leaf_api_fl.hpp"
#include "game/leaf/leaf_ob/leaf_api_ob.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include <intrin.h>
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace {
#define OB_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
// DynamicVectorClass layout, evidenced by all the heap-management blocks.
template<class T> struct Dynamic_Vector_OB {
    void* Vtable;
    T* Data;
    std::int32_t Count;
    std::uint32_t Flags;
};
OB_FIELD(Dynamic_Vector_OB<int>, Data, 8);
OB_FIELD(Dynamic_Vector_OB<int>, Count, 0x10);
OB_FIELD(Dynamic_Vector_OB<int>, Flags, 0x14);
std::int32_t Capacity_OB(std::uint32_t flags) {
    return static_cast<std::int32_t>(flags << 1) >> 1;
}
HANDLE Process_Heap_OB() { return GetProcessHeap(); }
void Heap_Free_OB(void* block) {
    HeapFree(Process_Heap_OB(), 0, block);
}
void* Heap_Allocate_OB(std::uint64_t bytes) {
    return HeapAlloc(Process_Heap_OB(), 0, bytes);
}
void* Heap_Reallocate_OB(void* block, std::uint64_t bytes) {
    return HeapReAlloc(Process_Heap_OB(), 0, block, bytes);
}
template<class T> void Clear_Dynamic_OB(Dynamic_Vector_OB<T>& vector) {
    if (!vector.Data) return;
    if (vector.Flags & 0x80000000u) Heap_Free_OB(vector.Data);
    else reimpl::call<void>(0x140769c94, vector.Data);
    vector.Flags &= 0x80000000u;
    vector.Data = nullptr;
    vector.Count = 0;
}
template<class T> void Resize_Dynamic_OB(Dynamic_Vector_OB<T>& vector, std::int32_t capacity) {
    if (capacity == 0) { Clear_Dynamic_OB(vector); return; }
    const auto count = static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
    const auto bytes = count * sizeof(T);
    const auto checked = count > UINT64_MAX / sizeof(T) ? UINT64_MAX : bytes;
    if (!vector.Data) {
        vector.Data = static_cast<T*>((vector.Flags & 0x80000000u) ? Heap_Allocate_OB(bytes) :
            reimpl::call<void*>(0x140769c9c, checked));
        vector.Flags = (vector.Flags & 0x80000000u) | (static_cast<std::uint32_t>(capacity) & 0x7fffffffu);
        vector.Count = 0;
    } else {
        T* buffer;
        if (vector.Flags & 0x80000000u) buffer = static_cast<T*>(Heap_Reallocate_OB(vector.Data, bytes));
        else {
            buffer = static_cast<T*>(reimpl::call<void*>(0x140769c9c, checked));
            const auto copy = (std::min)(capacity, Capacity_OB(vector.Flags));
            for (std::int64_t i = 0; i < copy; ++i) buffer[i] = vector.Data[i];
            reimpl::call<void>(0x140769c94, vector.Data);
        }
        vector.Data = buffer;
        vector.Flags = (vector.Flags & 0x80000000u) | (static_cast<std::uint32_t>(capacity) & 0x7fffffffu);
        vector.Count = (std::min)(vector.Count, capacity);
    }
}
// MSVC map sentinel: constructors at 0x1406942ba..0x140694375.
struct Tree_Node_OB {
    Tree_Node_OB* Left;
    Tree_Node_OB* Parent;
    Tree_Node_OB* Right;
    std::uint16_t Color_And_Nil;
};
OB_FIELD(Tree_Node_OB, Left, 0);
OB_FIELD(Tree_Node_OB, Parent, 8);
OB_FIELD(Tree_Node_OB, Right, 0x10);
OB_FIELD(Tree_Node_OB, Color_And_Nil, 0x18);
struct Tree_OB { Tree_Node_OB* Head; std::uint64_t Size; };
OB_FIELD(Tree_OB, Head, 0); OB_FIELD(Tree_OB, Size, 8);
void Construct_Tree_OB(Tree_OB& tree, std::uint64_t bytes) {
    tree.Head = nullptr; tree.Size = 0;
    auto* node = static_cast<Tree_Node_OB*>(game_stl::Game_New(bytes));
    node->Left = node; node->Parent = node; node->Right = node;
    node->Color_And_Nil = 0x101;
    tree.Head = node;
}
// Original name unknown: record initialized by 0x140694270.
struct Mask_Record_OB {
    std::uint64_t Source_Value;
    std::uint32_t Mask;
    std::int32_t Index;
    std::uint32_t State;
    std::uint8_t Pad14[4];
    Tree_OB Tree18;
    std::uint64_t Value28;
    std::uint16_t Flags30;
    std::uint8_t Pad32[6];
    Tree_OB Tree38;
    std::uint64_t Value48;
    std::uint16_t Flags50;
    std::uint8_t Pad52[6];
    std::uint32_t Value58;
    std::uint8_t Pad5c[4];
    Tree_OB Tree60;
    std::uint64_t Value70;
    std::uint16_t Flags78;
    std::uint8_t Pad7a[6];
    std::int32_t Index80;
    std::uint32_t Value84;
    std::uint32_t Value88;
    std::uint8_t Pad8c[4];
    Tree_OB Tree90;
    Dynamic_Vector_OB<std::uint32_t> VectorA0;
    Dynamic_Vector_OB<std::uint32_t> VectorB8;
};
OB_FIELD(Mask_Record_OB, Source_Value, 0x0);
OB_FIELD(Mask_Record_OB, Mask, 0x8);
OB_FIELD(Mask_Record_OB, Index, 0xc);
OB_FIELD(Mask_Record_OB, State, 0x10);
OB_FIELD(Mask_Record_OB, Tree18, 0x18);
OB_FIELD(Mask_Record_OB, Value28, 0x28);
OB_FIELD(Mask_Record_OB, Flags30, 0x30);
OB_FIELD(Mask_Record_OB, Tree38, 0x38);
OB_FIELD(Mask_Record_OB, Value48, 0x48);
OB_FIELD(Mask_Record_OB, Flags50, 0x50);
OB_FIELD(Mask_Record_OB, Value58, 0x58);
OB_FIELD(Mask_Record_OB, Tree60, 0x60);
OB_FIELD(Mask_Record_OB, Value70, 0x70);
OB_FIELD(Mask_Record_OB, Flags78, 0x78);
OB_FIELD(Mask_Record_OB, Index80, 0x80);
OB_FIELD(Mask_Record_OB, Value84, 0x84);
OB_FIELD(Mask_Record_OB, Value88, 0x88);
OB_FIELD(Mask_Record_OB, Tree90, 0x90);
OB_FIELD(Mask_Record_OB, VectorA0, 0xa0);
OB_FIELD(Mask_Record_OB, VectorB8, 0xb8);
struct Mask_Source_OB {
    std::uint8_t Pad00[0x50]; std::uint32_t Mask;
    std::uint8_t Pad54[4]; std::int32_t Index;
    std::uint8_t Pad5c[0x23c]; std::uint64_t Value;
};
OB_FIELD(Mask_Source_OB, Mask, 0x50); OB_FIELD(Mask_Source_OB, Index, 0x58); OB_FIELD(Mask_Source_OB, Value, 0x298);
std::int32_t Table_Count_OB() {
    return static_cast<std::int32_t>(static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>() -
        *::players::Primary_Field<std::uintptr_t>()) >> 3);
}
// SlicerAbilityClass (RTTI 0x1408acbe8): interpolator fields match 0x1402c7170.
struct Interpolator_OB {
    void* Vtable; std::uint8_t Active; std::uint8_t Pad09[7];
    void* First; void* Last; void* End;
};
OB_FIELD(Interpolator_OB, Active, 8); OB_FIELD(Interpolator_OB, First, 0x10);
OB_FIELD(Interpolator_OB, Last, 0x18); OB_FIELD(Interpolator_OB, End, 0x20);
struct Slicer_OB {
    void* Vtable; void* Secondary_Vtable; std::uint8_t Pad10[0x168];
    Dynamic_Vector_OB<float> Vector178;
    Dynamic_Vector_OB<float> Vector190;
    Interpolator_OB Interp1a8; Interpolator_OB Interp1d0; Interpolator_OB Interp1f8;
    std::uint64_t Value220;
};
OB_FIELD(Slicer_OB, Secondary_Vtable, 8); OB_FIELD(Slicer_OB, Vector178, 0x178);
OB_FIELD(Slicer_OB, Vector190, 0x190); OB_FIELD(Slicer_OB, Interp1a8, 0x1a8);
OB_FIELD(Slicer_OB, Interp1d0, 0x1d0); OB_FIELD(Slicer_OB, Interp1f8, 0x1f8); OB_FIELD(Slicer_OB, Value220, 0x220);
// BlackMarketItemClass (RTTI 0x1408a3b18), fields from destructor stores.
struct Black_Market_OB {
    void* Vtable; game_stl::String Name; std::uint8_t Pad28[8];
    std::uint8_t Registry_Member[0x30];
    Dynamic_Vector_OB<game_stl::String> Strings60;
    Dynamic_Vector_OB<std::uint32_t> Values78;
    std::uint8_t Pad90[8]; game_stl::String Text98;
    std::uint8_t Padb8[8]; game_stl::String TextC0; game_stl::String TextE0;
    std::uint8_t Strings100[0x18];
};
OB_FIELD(Black_Market_OB, Name, 8); OB_FIELD(Black_Market_OB, Registry_Member, 0x30);
OB_FIELD(Black_Market_OB, Strings60, 0x60); OB_FIELD(Black_Market_OB, Values78, 0x78);
OB_FIELD(Black_Market_OB, Text98, 0x98); OB_FIELD(Black_Market_OB, TextC0, 0xc0);
OB_FIELD(Black_Market_OB, TextE0, 0xe0); OB_FIELD(Black_Market_OB, Strings100, 0x100);
void Clear_Strings_OB(Dynamic_Vector_OB<game_stl::String>& v) {
    if (!v.Data) return;
    if (v.Flags & 0x80000000u) Heap_Free_OB(v.Data);
    else leaf::Delete_Strings_KO(v.Data, 3);
    v.Flags &= 0x80000000u; v.Data = nullptr; v.Count = 0;
}
// alParticles (constructed with 0x1408199c0 at 0x14015e2f4).
struct Particle_Type_OB { std::uint8_t Pad00[0x410]; std::int32_t Priority; };
OB_FIELD(Particle_Type_OB, Priority, 0x410);
struct Particle_OB { void* Vtable; std::uint8_t Pad08[0x110]; Particle_Type_OB* Type; };
OB_FIELD(Particle_OB, Type, 0x118);
// alParticles / RefCountClass slots 0 and 1: 0x1401f92b0 / 0x1401f92c0,
// both self-only and EAX reference count, also shared by subclasses.
void Assign_Particle_OB(Particle_OB*& destination, Particle_OB* const* source) {
    Particle_OB* value = *source;
    if (destination == value) return;
    if (destination) {
        auto* old = destination;
        (*reinterpret_cast<std::uint32_t (**const*)(void*)>(old))[1](old);
        value = *source;
    }
    destination = value;
    if (value) (*reinterpret_cast<std::uint32_t (**const*)(void*)>(value))[0](value);
}
// List node and owner from 0x1404baa20..0x1404bab45. The embedded
// record is destroyed by 0x1404ad530; the sentinel allocation is 0x40.
struct Record_Node_OB {
    Record_Node_OB* Next; Record_Node_OB* Prev;
    std::uint8_t Pad10[0x10]; std::uint8_t Key_Record[0x20];
};
OB_FIELD(Record_Node_OB, Next, 0); OB_FIELD(Record_Node_OB, Prev, 8);
OB_FIELD(Record_Node_OB, Key_Record, 0x20); static_assert(sizeof(Record_Node_OB) == 0x40);
struct Record_List_OB {
    Record_Node_OB* Head; std::uint64_t Size;
    std::uint64_t Value10; std::uint16_t Flags18;
    std::uint8_t Pad1a[6];
};
OB_FIELD(Record_List_OB, Head, 0); OB_FIELD(Record_List_OB, Size, 8);
OB_FIELD(Record_List_OB, Value10, 0x10); OB_FIELD(Record_List_OB, Flags18, 0x18);
static_assert(sizeof(Record_List_OB) == 0x20);
struct Record_List_Owner_OB {
    std::uint8_t Pad00[0x1b0]; Dynamic_Vector_OB<Record_List_OB*> Lists;
};
OB_FIELD(Record_List_Owner_OB, Lists, 0x1b0);
// 0x140123c70, supplied through 0x1401c4b90 -> 0x1401d1c90,
// confirms the global comparator ABI: two element pointers, signed EAX.
using Compare_OB = std::int32_t (*)(void*, void*);
std::int32_t Compare_Elements_OB(void* a, void* b) {
    return engine::ui::Listbox_Sort_Comparator()(a, b);
}
struct Partition_OB { void** First; void** Last; };
OB_FIELD(Partition_OB, First, 0); OB_FIELD(Partition_OB, Last, 8);
// Timed chat text (DrawTextClass from 0x140049810 -> 0x14025b070),
// optional TextureRectClass icon (0x14025ff10); record stride 0x40.
struct Timed_Text_Record_OB {
    void* Text; std::uint32_t Expires; float X; float Y;
    std::uint8_t Pad14[4]; void* Icon;
    float Icon_X; float Icon_Y; float Icon_Width; float Icon_Height;
    std::uint8_t Pad30[0x10];
};
OB_FIELD(Timed_Text_Record_OB, Text, 0); OB_FIELD(Timed_Text_Record_OB, Expires, 8);
OB_FIELD(Timed_Text_Record_OB, X, 0xc); OB_FIELD(Timed_Text_Record_OB, Y, 0x10);
OB_FIELD(Timed_Text_Record_OB, Icon, 0x18); OB_FIELD(Timed_Text_Record_OB, Icon_X, 0x20);
OB_FIELD(Timed_Text_Record_OB, Icon_Y, 0x24); OB_FIELD(Timed_Text_Record_OB, Icon_Height, 0x2c);
static_assert(sizeof(Timed_Text_Record_OB) == 0x40);
struct Timed_Text_Owner_OB {
    std::uint8_t Pad00[0x28]; void* Font;
    Dynamic_Vector_OB<Timed_Text_Record_OB> Records;
    float X; float Y; float Previous_X; float Previous_Y;
    std::uint8_t Reverse; std::uint8_t Fade; std::uint8_t Pad5a[2];
    float Interpolation; float Snap_Scale;
};
OB_FIELD(Timed_Text_Owner_OB, Font, 0x28); OB_FIELD(Timed_Text_Owner_OB, Records, 0x30);
OB_FIELD(Timed_Text_Owner_OB, X, 0x48); OB_FIELD(Timed_Text_Owner_OB, Y, 0x4c);
OB_FIELD(Timed_Text_Owner_OB, Previous_X, 0x50); OB_FIELD(Timed_Text_Owner_OB, Previous_Y, 0x54);
OB_FIELD(Timed_Text_Owner_OB, Reverse, 0x58); OB_FIELD(Timed_Text_Owner_OB, Fade, 0x59);
OB_FIELD(Timed_Text_Owner_OB, Interpolation, 0x5c); OB_FIELD(Timed_Text_Owner_OB, Snap_Scale, 0x60);
// DrawTextClass / TextureRectClass primary slots 2 (position) and 5 (color).
// Confirmed implementations: 0x14025bab0 / 0x14026f360, and
// 0x14025bbd0 / 0x14026f7d0. Return registers are unused by this caller.
void Set_Primitive_Position_OB(void* object, float x, float y) {
    using Fn = void (*)(void*, float, float);
    (*reinterpret_cast<Fn* const*>(object))[2](object, x, y);
}
void Set_Primitive_Color_OB(void* object, const float* color) {
    using Fn = void (*)(void*, const float*);
    (*reinterpret_cast<Fn* const*>(object))[5](object, color);
}
void Delete_Primitive_OB(void* object) {
    // Both classes' slot 0 is a scalar deleting destructor returning this:
    // 0x14025b4e0 / 0x1401cb4a0.
    using Fn = void* (*)(void*, std::uint32_t);
    (*reinterpret_cast<Fn* const*>(object))[0](object, 1);
}
// SceneClass's ReferenceListClass<ModelClass> holds MultiLinkedListMember
// subobjects at ModelClass +0x10 (RTTI 0x140859718 / secondary vtable).
struct Scene_Link_OB {
    void* Previous; Scene_Link_OB* Next; void* List; void* Member;
};
OB_FIELD(Scene_Link_OB, Next, 8); OB_FIELD(Scene_Link_OB, Member, 0x18);
struct Model_Link_Layout_OB {
    void* Vtable; std::uint64_t Refcount_And_Padding;
    std::uint8_t Link_Member[0x10];
};
OB_FIELD(Model_Link_Layout_OB, Link_Member, 0x10);
struct Scene_OB {
    void* Vtable; std::uint8_t Pad08[8]; void* Camera;
    std::uint8_t Pad18[8]; Scene_Link_OB Sentinel;
};
OB_FIELD(Scene_OB, Camera, 0x10); OB_FIELD(Scene_OB, Sentinel, 0x20);
struct Matrix_OB { float Rows[3][4]; };
static_assert(sizeof(Matrix_OB) == 0x30);
// The function at 0x14031acd0 works with BaseComponentClass controls.
// Component table entries are looked up by 0x140347b50; +0x88/+0xa0 are
// the attached model and its subobject index, used by both model helpers.
struct Component_OB {
    void* Vtable; std::uint8_t Pad08[0x80]; void* Model;
    std::uint8_t Pad90[0x10]; std::int32_t Subobject_Index;
};
OB_FIELD(Component_OB, Model, 0x88); OB_FIELD(Component_OB, Subobject_Index, 0xa0);
struct UI_Owner_OB {
    std::uint8_t Pad00[0x2040]; std::uint8_t Locked; std::uint8_t Available;
    std::uint8_t Pad2042[0xe]; void* Related_Control;
    std::uint8_t Pad2058[0xc4]; std::int32_t Mode;
    std::uint8_t Pad2120[0x580]; std::int32_t Counter;
    std::uint8_t Pad26a4[0x84]; game_stl::String Player_Name;
};
OB_FIELD(UI_Owner_OB, Locked, 0x2040); OB_FIELD(UI_Owner_OB, Available, 0x2041);
OB_FIELD(UI_Owner_OB, Related_Control, 0x2050); OB_FIELD(UI_Owner_OB, Mode, 0x211c);
OB_FIELD(UI_Owner_OB, Counter, 0x26a0); OB_FIELD(UI_Owner_OB, Player_Name, 0x2728);
struct Player_OB { std::uint8_t Pad00[0x68]; game_stl::String* Name; };
OB_FIELD(Player_OB, Name, 0x68);
struct Game_Manager_OB { std::uint8_t Pad00[0x18]; void* Objects; };
OB_FIELD(Game_Manager_OB, Objects, 0x18);
struct Object_Query_OB { void* Vtable; void** Objects; std::int32_t Count; };
OB_FIELD(Object_Query_OB, Objects, 8); OB_FIELD(Object_Query_OB, Count, 0x10);
// BaseComponentClass slots 15/16 (hidden/disabled flags): 0x14034cda0,
// 0x14034b7c0; Button/TextButton slot 16 override 0x14034b7e0 also reads DL.
void Component_Flag_OB(void* object, std::size_t slot, std::uint8_t value) {
    using Fn = void (*)(void*, std::uint8_t);
    (*reinterpret_cast<Fn* const*>(object))[slot](object, value);
}
} // namespace

namespace leaf {
bool Create_Main_Window_OB(void* instance, std::int32_t show) {
    return engine::application::Create_Engine_Window(instance,show);
}
REIMPL_REPLACE(0x140060a50, leaf::Create_Main_Window_OB);

void Reset_Color_Vector_OB(void* self) {
    auto& v = *static_cast<Dynamic_Vector_OB<std::uint32_t>*>(self);
    const auto capacity = Capacity_OB(v.Flags);
    Clear_Dynamic_OB(v);
    if (capacity != 0) {
        const auto n = static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
        if (v.Flags & 0x80000000u) v.Data = static_cast<std::uint32_t*>(Heap_Allocate_OB(n * 4));
        else {
            v.Data = static_cast<std::uint32_t*>(reimpl::call<void*>(0x140769c9c, n > UINT64_MAX / 4 ? UINT64_MAX : n * 4));
            if (v.Data) for (std::uint64_t i = 0; i != n; ++i) v.Data[i] = 0xff000000u;
        }
        v.Flags = (v.Flags & 0x80000000u) | (static_cast<std::uint32_t>(capacity) & 0x7fffffffu);
        v.Count = 0;
    }
}
REIMPL_REPLACE(0x140139350, leaf::Reset_Color_Vector_OB);

void Adjust_Particle_Heap_OB(void* array, std::int64_t top, std::uint64_t length, void* value) {
    auto** first = static_cast<Particle_OB**>(array);
    auto* const* saved = static_cast<Particle_OB* const*>(value);
    const auto last_parent = static_cast<std::int64_t>(length - 1) >> 1;
    auto hole = top;
    while (hole < last_parent) {
        auto child = hole * 2 + 1;
        if (first[child]->Type->Priority <= first[child + 1]->Type->Priority) ++child;
        Assign_Particle_OB(first[hole], first + child);
        hole = child;
    }
    if (hole == last_parent && (length & 1) == 0) {
        Assign_Particle_OB(first[hole], first + length - 1);
        hole = static_cast<std::int64_t>(length - 1);
    }
    while (top < hole) {
        const auto parent = (hole - 1) >> 1;
        if ((*saved)->Type->Priority <= first[parent]->Type->Priority) break;
        Assign_Particle_OB(first[hole], first + parent);
        hole = parent;
    }
    Assign_Particle_OB(first[hole], saved);
}
REIMPL_REPLACE(0x140175960, leaf::Adjust_Particle_Heap_OB);

void BlackMarketItemClass_Destroy_OB(void* self) {
    engine::resources::Destroy_Black_Market_Item(self);
}
REIMPL_REPLACE(0x1405afdd0, leaf::BlackMarketItemClass_Destroy_OB);

void SlicerAbilityClass_Destroy_OB(void* self) {
    auto* ability = static_cast<Slicer_OB*>(self);
    engine::abilities::Install_Slicer_Table(ability);
    foundation::free_dynamic_vector_storage(&ability->Vector178); foundation::free_dynamic_vector_storage(&ability->Vector190);
    ability->Interp1a8.Last = ability->Interp1a8.First;
    ability->Interp1d0.Last = ability->Interp1d0.First;
    ability->Interp1f8.Last = ability->Interp1f8.First;
    ability->Interp1a8.Active = 0; ability->Interp1d0.Active = 0; ability->Interp1f8.Active = 0;
    ability->Value220 = 0;
    Linear_Interpolator_Destroy_JL(&ability->Interp1f8);
    Linear_Interpolator_Destroy_JL(&ability->Interp1d0);
    Linear_Interpolator_Destroy_JL(&ability->Interp1a8);
    gameobject::Install_Type_Vector_Table(&ability->Vector190,gameobject::Type_Vector_Kind::Floats);
    foundation::free_dynamic_vector_storage(&ability->Vector190);
    gameobject::Install_Type_Vector_Table(&ability->Vector178,gameobject::Type_Vector_Kind::Floats);
    foundation::free_dynamic_vector_storage(&ability->Vector178);
    game::Destroy_Special_Ability(ability);
}
REIMPL_REPLACE(0x140618550, leaf::SlicerAbilityClass_Destroy_OB);

void* Construct_Mask_Record_OB(void* self, const void* source) {
    auto* record = static_cast<Mask_Record_OB*>(self);
    record->Mask = 0x3fffff; record->Source_Value = 0; record->State = 0; record->Index = -1;
    Construct_Tree_OB(record->Tree18, 0x40);
    record->Value28 = 0; record->Flags30 = 0;
    Construct_Tree_OB(record->Tree38, 0x40);
    record->Value48 = 0; record->Flags50 = 0; record->Value58 = 0;
    Construct_Tree_OB(record->Tree60, 0x40);
    record->Value70 = 0; record->Flags78 = 0;
    record->Index80 = -1; record->Value84 = 0; record->Value88 = 0;
    Construct_Tree_OB(record->Tree90, 0x20);
    gameobject::Install_Type_Vector_Table(&record->VectorA0, gameobject::Type_Vector_Kind::Floats);
    record->VectorA0.Data = nullptr; record->VectorA0.Count = 0; record->VectorA0.Flags = 0x80000000u;
    gameobject::Install_Type_Vector_Table(&record->VectorB8, gameobject::Type_Vector_Kind::Floats);
    record->VectorB8.Data = nullptr; record->VectorB8.Count = 0; record->VectorB8.Flags = 0x80000000u;
    if (source) {
        auto* src = static_cast<const Mask_Source_OB*>(source);
        record->Source_Value = src->Value; record->Mask = src->Mask; record->Index = src->Index;
    }
    Resize_Dynamic_OB(record->VectorB8, Table_Count_OB());
    record->VectorB8.Count = Capacity_OB(record->VectorB8.Flags);
    Resize_Dynamic_OB(record->VectorA0, Table_Count_OB());
    record->VectorA0.Count = Capacity_OB(record->VectorA0.Flags);
    for (std::int32_t i = 0; i < Table_Count_OB(); ++i) {
        record->VectorB8.Data[i] = 0; record->VectorA0.Data[i] = 0;
    }
    return record;
}
REIMPL_REPLACE(0x140694270, leaf::Construct_Mask_Record_OB);

std::uint32_t Load_Record_Lists_OB(void* self, ChunkReaderClass* reader) {
    auto& lists = static_cast<Record_List_Owner_OB*>(self)->Lists;
    for (std::int32_t i = 0; i < lists.Count; ++i) {
        auto* list = lists.Data[i];
        if (!list) continue;
        list->Head->Prev->Next = nullptr;
        auto* node = list->Head->Next;
        while (node) {
            auto* next = node->Next;
            Clear_Object_Key_Record(&node->Key_Record);
            game_stl::Game_Delete(node, 0x40);
            node = next;
        }
        list->Head->Next = list->Head;
        list->Head->Prev = list->Head;
        list->Size = 0;
        ::engine::modes::Destroy_Action_List_Storage(list);
        game_stl::Game_Delete(list, 0x20);
    }
    Clear_Dynamic_OB(lists);
    std::uint8_t ok = 1;
    while (reader->Open_Chunk()) {
        auto* list = static_cast<Record_List_OB*>(game_stl::Game_New(0x20));
        if (list) {
            list->Head = nullptr; list->Size = 0;
            auto* head = static_cast<Record_Node_OB*>(game_stl::Game_New(0x40));
            head->Next = head; head->Prev = head; list->Head = head;
            list->Value10 = 0; list->Flags18 = 0;
        }
        ok &= static_cast<std::uint8_t>(Load_Record_List_KZ(list, reader));
        const auto capacity = Capacity_OB(lists.Flags);
        if (lists.Count >= capacity) {
            const auto growth = (std::max)(capacity / 10, 10);
            Resize_Dynamic_OB(lists, static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth)));
        }
        lists.Data[lists.Count] = list;
        ++lists.Count;
        ok &= static_cast<std::uint8_t>(reader->Close_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x1404ba9d0, leaf::Load_Record_Lists_OB);

void* Partition_Element_Slots_OB(void* result, void** first, void** last, std::uint8_t /*unused*/) {
    auto* out = static_cast<Partition_OB*>(result);
    void** pivot = first + ((last - first) >> 1);
    void** end = last - 1;
    const auto span = end - first;
    auto median = [](void** a, void** b, void** c) {
        leaf_fl::Sort_Three_Element_Slots_Entry(a, b, c);
    };
    if (span > 40) {
        const auto step = (span + 1) >> 3;
        median(first, first + step, first + 2 * step);
        median(pivot - step, pivot, pivot + step);
        median(end - 2 * step, end - step, end);
        median(first + step, pivot, end - step);
    } else median(first, pivot, end);
    void** equal_end = pivot + 1;
    while (first < pivot) {
        void** previous = pivot - 1;
        if (Compare_Elements_OB(*previous, *pivot) < 0) break;
        if (Compare_Elements_OB(*pivot, *previous) < 0) break;
        pivot = previous;
    }
    while (equal_end < last) {
        if (Compare_Elements_OB(*equal_end, *pivot) < 0) break;
        if (Compare_Elements_OB(*pivot, *equal_end) < 0) break;
        ++equal_end;
    }
    auto* scan_right = equal_end;
    auto* scan_left = pivot;
    for (;;) {
        while (scan_right < last) {
            if (Compare_Elements_OB(*pivot, *scan_right) < 0) { ++scan_right; continue; }
            if (Compare_Elements_OB(*scan_right, *pivot) < 0) break;
            if (equal_end != scan_right) std::swap(*equal_end, *scan_right);
            ++equal_end; ++scan_right;
        }
        while (scan_left > first) {
            void** previous = scan_left - 1;
            if (Compare_Elements_OB(*previous, *pivot) >= 0) {
                if (Compare_Elements_OB(*pivot, *previous) < 0) break;
                --pivot;
                if (pivot != previous) std::swap(*pivot, *previous);
            }
            --scan_left;
        }
        if (scan_left == first) {
            if (scan_right == last) { out->Last = equal_end; out->First = pivot; return out; }
            if (equal_end != scan_right) std::swap(*pivot, *equal_end);
            std::swap(*pivot, *scan_right);
            ++equal_end; ++pivot; ++scan_right;
        } else {
            --scan_left;
            if (scan_right == last) {
                --pivot;
                if (scan_left == pivot) {
                    std::swap(*pivot, equal_end[-1]); --equal_end;
                } else {
                    void* saved = *scan_left;
                    --equal_end;
                    *scan_left = *pivot; *pivot = saved;
                    *pivot = *equal_end; *equal_end = saved;
                }
            } else {
                std::swap(*scan_right, *scan_left); ++scan_right;
            }
        }
    }
}
REIMPL_REPLACE(0x1401ca130, leaf::Partition_Element_Slots_OB);

void Update_Timed_Text_OB(void* self, std::uint32_t now) {
    engine::ui::Update_Notifications(*static_cast<engine::ui::Notification_Owner*>(self),now);
}
REIMPL_REPLACE(0x1400493f0, leaf::Update_Timed_Text_OB);

void* SceneClass_Models_In_Rectangle_OB(void* self, const float* minimum, const float* maximum,
    void* camera, std::uint8_t (*predicate)(void*)) {
    auto* scene = static_cast<Scene_OB*>(self);
    if (!camera) camera = scene->Camera;
    // Slot 14 returns borrowed model pointers valid until the next query.
    // Retain capacity across drags. The fork owns the storage and its lifetime.
    static thread_local foundation::OwnedTrivialVector<void*> result;
    result.ActiveCount = 0;
    for (auto* node = scene->Sentinel.Next; node != &scene->Sentinel; node = node->Next) {
        void* model = node->Member ? static_cast<std::uint8_t*>(node->Member) - offsetof(Model_Link_Layout_OB, Link_Member) : nullptr;
        if (!model) continue;
        if ((+[](void* self)->std::uint8_t{return static_cast<std::uint8_t>(::leaf::Target48_Flag30_Or_True_J_Entry(self));})(model)) continue;
        if (predicate && !predicate(model)) continue;
        // ModelClass slot 7, 0x140264a60: self-only, RAX points to its 3x4
        // transform (or the identity). No ModelClass subclasses override it.
        using Transform_Fn = const Matrix_OB* (*)(void*);
        const auto* matrix = (*reinterpret_cast<Transform_Fn* const*>(model))[7](model);
        // Original point local: rsp+0x38 through rsp+0x50 (24 bytes).
        float point[6]; point[0] = matrix->Rows[0][3]; point[1] = matrix->Rows[1][3]; point[2] = matrix->Rows[2][3];
        float x[2], y[2]; // Original output locals each have eight bytes.
        if (!Project_World_Point_BW(camera, point, x, y, nullptr)) continue;
        // COMISS JB rejects unordered at the lower bound, while JAE at the
        // upper bound permits unordered (the preceding lower check excludes it).
        if (!(x[0] >= minimum[0]) || x[0] >= maximum[0]) continue;
        if (!(y[0] >= minimum[1]) || y[0] >= maximum[1]) continue;
        result.Append(model);
    }
    return result.Storage();
}
REIMPL_REPLACE(0x140267680, leaf::SceneClass_Models_In_Rectangle_OB);

void Update_Special_Control_OB(void* self) {
    auto* owner = static_cast<UI_Owner_OB*>(self);
    auto* control = reinterpret_cast<Component_OB*>(leaf_c::Global_Table72_Value(0x107));
    void* model = control->Model;
    const auto index = control->Subobject_Index;
    if (owner->Mode == 2) {
        auto* player = static_cast<Player_OB*>(Current_Pointer(::players::Primary_Field<void>()));
        const bool same_name = player->Name->Size == owner->Player_Name.Size &&
            std::memcmp(player->Name->c_str(), owner->Player_Name.c_str(), player->Name->Size) == 0;
        float point[4]{}; // rsp+0x40 through next local at rsp+0x50.
        auto* manager = *engine::modes::Manager_Field<Game_Manager_OB*,0x38>();
        auto* query = static_cast<Object_Query_OB*>(Filter_Objects_KX(manager->Objects, 0x2c, -1, -1, point, 0.0f, 0x7fffffff, -1));
        if (query->Count > 0 && owner->Counter <= 0 && same_name) {
            void* object = query->Objects[0]; owner->Available = 1;
            // GameObjectClass primary slot 2 (0x140395ac0), Get_Behavior:
            // self, int32 behavior ID; returns the behavior pointer in RAX.
            using Behavior_Fn = void* (*)(void*, std::int32_t);
            void* behavior = (*reinterpret_cast<Behavior_Fn* const*>(object))[2](object, 0x2c);
            Component_Flag_OB(control, 15, 0);
            const bool is_four = Is_Inner_Value_Four_Entry(behavior);
            std::uint8_t disabled = 1;
            if (!owner->Locked) {
                // BaseComponentClass slot 20 is the empty 0x14013b7d0;
                // Icon/Button/TextButton override 0x140352d80 reads self,
                // const char* texture and a full-width third argument.
                using Texture_Fn = void (*)(void*, const char*, std::uintptr_t);
                const auto fn = (*reinterpret_cast<Texture_Fn* const*>(control))[20];
                const char* texture;
                if (is_four) {
                    texture = statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(control), 0);
                    disabled = 0;
                } else texture = ::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(control));
                fn(control, texture, 0);
            }
            Component_Flag_OB(control, 16, disabled);
            const float matrix[12] = {1,0,0,0, 0,1,0,0, 0,0,1,8}; // 8.0 at 0x14080457c
            leaf::Forward_Index_Flag_To_Sub_C8_Entry(model, index, 1);
            // The original caller ignores RAX;both native helpers have void contracts.
            leaf::Store_Record_Via_Field_C8_R(model,index,matrix);return;
        }
    }
    if (owner->Related_Control) Component_Flag_OB(owner->Related_Control, 15, 1);
    owner->Available = 0;
    Component_Flag_OB(control, 15, 1);
    leaf::Forward_Index_Flag_To_Sub_C8_Entry(model,index,0);
}
REIMPL_REPLACE(0x14031acd0, leaf::Update_Special_Control_OB);
} // namespace leaf
