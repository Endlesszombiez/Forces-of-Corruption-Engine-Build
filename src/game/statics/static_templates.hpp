#include "game/ui/dialog_activity.hpp"
#include "game/statics/allocation.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/gameplay_resources.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/text_gadget.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/ui/listbox.hpp"
#include "game/input/ime_dispatch.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/direction_samples.hpp"
#include "game/render/render_state.hpp"
#include "game/net/network_statistics.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#pragma once
#include "game/foundation/string_records.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
// Compiler-generated code for the game's global objects. In the original
// source these are plain definitions such as
//     static std::wstring Name = L"Player";
//     static std::vector<int> List;
// for which MSVC emits one dynamic initializer per object (run by the CRT
// before main, registering an at-exit destructor with the game's atexit) and
// one at-exit destructor. The globals stay in the executable; these templates
// reproduce those functions for one object each, and
// tools/static_families.py registers every instance whose instructions match
// the template shape exactly.
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <memory>
#include <vector>

#include "core/hook.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/statics/tiny_templates.hpp"

// std::_Throw_bad_array_new_length (0x1400225f0, leaf_ir).
namespace leaf { void Throw_Bad_Array_New_Length_Entry(); }
namespace leaf { void* Take_First_Membership(void* self, void** out); }  // 0x14020ac80 (leaf_is)

namespace statics {

template<std::uintptr_t Address>
void Call_Class_Destructor(void* self) {
    if constexpr(Address==0x14001ec10) foundation::Destroy_Value_String8(self);
    else if constexpr(Address==0x14064c9a0) game::Destroy_Perceptual_Evaluator(self);
    else if constexpr(Address==0x140240640) game::Destroy_Signal_Generator(self);
    else if constexpr(Address==0x1401ede60) engine::ui::Destroy_Text_Gadget(self);
    else reimpl::call<void>(Address,self);
}


// Native storage cleanup for recovered identities used as template arguments.
// Other targets keep their existing implementation and calling convention.
template<std::uintptr_t Address>
void Call_Storage_Destructor(void* self) {
    if constexpr(Address==0x14001ec10) foundation::Destroy_Value_String8(self);
    else if constexpr(Address==0x140066600) foundation::Destroy_String_Records(self);
    else if constexpr(Address==0x1401cb250) engine::ui::Destroy_Listbox_Column(self);
    else if constexpr(Address==0x14007b260) foundation::Destroy_Trivial_Hash_Map32(self);
    else if constexpr(Address==0x1401415b0) foundation::Tidy_Trivial_Vector12(self);
    else if constexpr(Address==0x1404c46c0) foundation::Unregister_Name_Reference_Vector(self);
    else if constexpr(Address==0x1404c4770) foundation::Destroy_Name_Reference(self);
    else if constexpr(Address==0x140249cc0) engine::lua::Tidy_Member_Map(self);
    else reimpl::call<void>(Address,self);
}
template<std::uintptr_t Address>
void Call_Storage_List_Erase(void* allocator,void* head) {
    if constexpr(Address==0x14011f6b0) foundation::Free_String_List38(allocator,head);
    else if constexpr(Address==0x1404f2d80) leaf::Destroy_Persistent_Unit_Nodes_OE(allocator,head);
    else reimpl::call<void>(Address,allocator,head);
}


// The game's own atexit (0x140769ee4): destructors must be registered with
// the executable's CRT, not this DLL's.
inline void Game_Atexit(std::uintptr_t destructor) {
    reimpl::call<int>(0x140769ee4, reimpl::at<void>(destructor));
}

// Dynamic initializer of a global std::wstring: assign the literal (wstring
// assign(ptr, count), 0x1400228a0, not recovered), then register the at-exit
// destructor. The object's empty state is constant-initialized in the image.
template <std::uintptr_t Global, std::uintptr_t Text, std::uint32_t Length, std::uintptr_t Destructor>
void Initialize_Global_WString() {
    leaf::Assign_Wide_Text_TC(reimpl::at<void>(Global), reinterpret_cast<const wchar_t *>(reimpl::at<void>(Text)), std::uint64_t{Length});
    Game_Atexit(Destructor);
}

// At-exit destructor of a global std::wstring: frees a heap buffer and
// leaves the empty small-string state (capacity 7), as ~basic_string does.
template <std::uintptr_t Global>
void Destroy_Global_WString() {
    reimpl::at<std::wstring>(Global)->~basic_string();
}

// Element of the given size; only the vector's storage size depends on it.
template <std::size_t Size>
struct OpaqueElement {
    std::uint8_t Bytes[Size];
};

// At-exit destructor of a global std::vector<T> (sizeof(T) == ElementSize):
// frees the storage and nulls the three pointers, as ~vector does.
template <std::uintptr_t Global, std::size_t ElementSize>
void Destroy_Global_Vector() {
    using Vector = std::vector<OpaqueElement<ElementSize>>;
    reimpl::at<Vector>(Global)->~Vector();
}

// A factory function: `new T` with the game's operator new (0x140769c58),
// then T's constructor (not recovered here) on the new block; null when the
// allocation fails. Returns what the constructor returns (the object).
template <std::size_t Size, std::uintptr_t Constructor>
void* Allocate_And_Construct() {
    void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{Size});
    if (memory == nullptr) return nullptr;
    return reimpl::call<void*>(Constructor, memory);
}

// A script-binding wrapper: forwards to a scripting routine on the script
// system object (Global) with the arguments reordered (a, b, c, d) ->
// (Global, b, c, a, d, false), returning its result.
template <std::uintptr_t Global, std::uintptr_t Target>
std::uint64_t Script_Wrapper(std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    if constexpr(Global==0x140b38c10)return reimpl::call<std::uint64_t>(Target,foundation::Property_Indexes(),b,c,a,d,false);
    else return reimpl::call<std::uint64_t>(Target, reimpl::at<void>(Global), b, c, a, d, false);
}

// Sized engine CRT deletion; the recovered 769c94 wrapper ignores size.
inline void Game_Delete(void* object, std::uint64_t size) {
    foundation::Deallocate_Sized(object,size);
}

// Scalar deleting destructor: the class destructor (not recovered here), then
// operator delete when bit 0 of the flags is set. Returns the object.
template <std::uintptr_t Destructor, std::size_t Size>
void* Scalar_Deleting_Destructor(void* self, std::uint32_t flags) {
    Call_Class_Destructor<Destructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Scalar deleting destructor of a class whose destructor only restores the
// base class vtable (the base destructor is trivial).
template <std::uintptr_t BaseVTable, std::size_t Size>
void* Scalar_Deleting_Destructor_Trivial(void* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, BaseVTable);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// At-exit cleanup of a global owning pointer: `delete Global; Global = nullptr`
// with a non-virtual destructor.
template <std::uintptr_t Global, std::uintptr_t Destructor, std::size_t Size>
void Delete_Global_Pointer() {
    void* object = *reimpl::at<void*>(Global);
    if (object == nullptr) return;
    Call_Storage_Destructor<Destructor>(object);
    Game_Delete(object, Size);
    *reimpl::at<void*>(Global) = nullptr;
}

// At-exit destructor of a global reference-counting pointer: calls virtual
// slot 1 (Release) of the held object, if any.
template <std::uintptr_t Global>
void Release_Global_Pointer() {
    using Release = void (*)(void*);
    void* object = *reimpl::at<void*>(Global);
    if (object != nullptr) (*static_cast<Release**>(object))[1](object);
}

// A script-binding thunk onto the shared dispatcher 0x1405180d0: forwards its
// four register arguments and two stack arguments, inserting the binding's
// descriptor (Descriptor), one of the object's fields and a kind code.
template <std::uintptr_t Descriptor, std::size_t FieldOffset, std::int32_t Kind>
std::uint64_t Script_Dispatch_Thunk(void* self, std::uint64_t b, std::uint64_t c, std::uint64_t d,
                                    std::uint64_t e, bool f) {
    auto field = *reinterpret_cast<std::uint64_t*>(static_cast<std::uint8_t*>(self) + FieldOffset);
    return static_cast<std::uint64_t>(leaf::Parse_Named_Property(self, reinterpret_cast<const void*>(b),
        reinterpret_cast<void*>(c), reinterpret_cast<void*>(d), foundation::Property_Descriptors(Descriptor),
        reinterpret_cast<const void*>(field), Kind, reinterpret_cast<void*>(e), f));
}

// At-exit destructor of a global std::string: frees a heap buffer and leaves
// the empty small-string state (capacity 15).
template <std::uintptr_t Global>
void Destroy_Global_String() {
    reimpl::at<std::string>(Global)->~basic_string();
}

// The game's VectorClass<T> (vtable, element pointer, capacity, and a flags
// word whose top bit marks storage taken from the process heap).
struct VectorClassLayout {
    void* VTable;
    void* Vector;
    std::int32_t VectorMax;
    std::uint32_t Flags;
};
static_assert(sizeof(VectorClassLayout) == 0x18);

inline void Free_Vector_Class_Storage(VectorClassLayout* vector) {
    using GetProcessHeapFn = void* (*)();
    using HeapFreeFn = int (*)(void*, std::uint32_t, void*);
    // The game's import table entries for GetProcessHeap and HeapFree.
    void* heap = (*reimpl::at<GetProcessHeapFn>(reimpl::Import::KERNEL32_GetProcessHeap))();
    (*reimpl::at<HeapFreeFn>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, vector->Vector);
}

// At-exit destructor of a global VectorClass<T> with trivial T: restores the
// VectorClass vtable, frees the storage (process heap or operator delete)
// and clears the pointer and capacity, keeping only the heap flag.
template <std::uintptr_t Global, std::uintptr_t VTable>
void Destroy_Global_Vector_Class() {
    auto* vector = reimpl::at<VectorClassLayout>(Global);
    vector->VTable = reimpl::at<void>(VTable);
    if (vector->Vector == nullptr) return;
    if ((vector->Flags & 0x80000000) != 0) {
        Free_Vector_Class_Storage(vector);
    } else {
        Game_Delete(vector->Vector, 0);  // size argument unused by the game's delete
    }
    vector->Flags &= 0x80000000;
    vector->Vector = nullptr;
    vector->VectorMax = 0;
}

// The same for a VectorClass<T> whose elements have destructors: the
// non-heap storage is released with T's vector deleting destructor (flags 3).
template <std::uintptr_t Global, std::uintptr_t VTable, std::uintptr_t ArrayDelete>
void Destroy_Global_Vector_Class_Array() {
    auto* vector = reimpl::at<VectorClassLayout>(Global);
    vector->VTable = reimpl::at<void>(VTable);
    if (vector->Vector == nullptr) return;
    if ((vector->Flags & 0x80000000) != 0) {
        Free_Vector_Class_Storage(vector);
    } else {
        reimpl::call<void*>(ArrayDelete, vector->Vector, std::uint32_t{3});
    }
    vector->Flags &= 0x80000000;
    vector->Vector = nullptr;
    vector->VectorMax = 0;
}

// At-exit destructor of a global whose destructor destroys one member and
// restores the base class vtable.
template <std::uintptr_t Member, std::uintptr_t MemberDestructor, std::uintptr_t Object, std::uintptr_t BaseVTable>
void Destroy_Global_Member_And_Base() {
    Call_Storage_Destructor<MemberDestructor>(reimpl::at<void>(Member));
    reimpl::use_original_vtable(reimpl::at<void>(Object), BaseVTable);
}

// Scalar deleting destructor whose destructor stores the class vtable, then
// runs the base class destructor.
template <std::uintptr_t VTable, std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_With_Base(void* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// The same for a class with a second base (vtable pointer at SecondOffset).
template <std::uintptr_t VTable, std::size_t SecondOffset, std::uintptr_t SecondVTable,
          std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_With_Two_Bases(void* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(static_cast<std::uint8_t*>(self) + SecondOffset, SecondVTable);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Factory of a small polymorphic wrapper: new {vtable, value}.
template <std::size_t Size, std::uintptr_t VTable>
void* Allocate_Wrapper(void* value) {
    struct Wrapper {
        void* VTable;
        void* Value;
    };
    static_assert(Size == sizeof(Wrapper));
    auto* wrapper = static_cast<Wrapper*>(reimpl::call<void*>(0x140769c58, std::uint64_t{Size}));
    if (wrapper == nullptr) return nullptr;
    wrapper->Value = value;
    wrapper->VTable = reimpl::at<void>(VTable);
    return wrapper;
}

// At-exit release of a global registration: when Registered is set, call
// Unregister(&Owner, Handle, true), then reset the handle to -1 and the flag.
template <std::uintptr_t Registered, std::uintptr_t Owner, std::uintptr_t Handle, std::uintptr_t Unregister>
void Release_Global_Registration() {
    auto* active=[] {
        if constexpr(Registered==0x140a62151) return &engine::ui::Retreat_Dialog().Active;
          else if constexpr(Registered==0x140a61f00) return &engine::ui::Space_Auto_Resolve().Active;
        else if constexpr(Registered==0x140a620c9) return &engine::ui::Planet_Information().Active;
        else return reimpl::at<std::uint8_t>(Registered);
    }();
    auto* handle=[] {
        if constexpr(Handle==0x140a11bc4) return &engine::ui::Retreat_Dialog().Dialog;
          else if constexpr(Handle==0x140a11518) return &engine::ui::Space_Auto_Resolve().Dialog;
        else if constexpr(Handle==0x140a11bb8) return &engine::ui::Planet_Information().Dialog;
        else return reimpl::at<std::int32_t>(Handle);
    }();
    if (*active == 0) return;
    void* owner;
    if constexpr(Owner==0x140a78510)owner=engine::ui::Primary_GUI_Manager();
    else owner=reimpl::at<void>(Owner);
    reimpl::call<void>(Unregister, owner, static_cast<std::uint32_t>(*handle), true);
    *handle = -1;
    *active = 0;
}

// Dynamic initializer of a float global computed from two float constants.
template <std::uintptr_t Global, std::uintptr_t A, std::uintptr_t B>
void Initialize_Global_Float_Product() {
    *reimpl::at<float>(Global) = *reimpl::at<float>(A) * *reimpl::at<float>(B);
}

// Forward to Target on the object held at FieldOffset when it is not null
// (the remaining register arguments pass through).
template <std::size_t FieldOffset, std::uintptr_t Target>
std::uint64_t Forward_To_Field(void* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    void* field = *reinterpret_cast<void**>(static_cast<std::uint8_t*>(self) + FieldOffset);
    if (field == nullptr) return 0;
    return reimpl::call<std::uint64_t>(Target, field, b, c, d);
}

// Argument-reordering thunk: (a, b, c) -> Target(b, c, a, b).
template <std::uintptr_t Target>
std::uint64_t Reorder_Thunk(std::uint64_t a, std::uint64_t b, std::uint64_t c) {
    return reimpl::call<std::uint64_t>(Target, b, c, a, b);
}

// std::allocator<T>::deallocate (sizeof(T) == ElementSize): blocks of 4 KiB
// or more were over-allocated for 32-byte alignment and keep the real block
// pointer just before the user pointer (checked as MSVC's _Adjust_manually_
// vector_aligned does; a corrupt one reports an invalid parameter).
template <std::size_t ElementSize>
void Deallocate(void* /*allocator*/, void* pointer, std::uint64_t count) {
    std::uint64_t bytes = count * ElementSize;
    if (bytes >= 0x1000) {
        void* block = static_cast<void**>(pointer)[-1];
        bytes += 0x27;
        if (static_cast<std::uint64_t>(static_cast<std::uint8_t*>(pointer) - static_cast<std::uint8_t*>(block)) - 8 > 0x1f) {
            ::_invalid_parameter_noinfo_noreturn();
        }
        pointer = block;
    }
    Game_Delete(pointer, bytes);
}

// Destroys the elements [first, last) of Stride bytes each with Destructor
// (std::_Destroy_range).
template <std::uintptr_t Destructor, std::size_t Stride>
void Destroy_Range(void* /*allocator*/, std::uint8_t* first, std::uint8_t* last) {
    for (; first != last; first += Stride) Call_Storage_Destructor<Destructor>(first);
}

// VectorClass<T>::Clear for T with a destructor: frees the storage (process
// heap, or T's vector deleting destructor with flags 3) and clears the
// pointer and capacity, keeping only the heap flag.
template <std::uintptr_t ArrayDelete>
void Clear_Vector_Class(VectorClassLayout* vector) {
    if (vector->Vector == nullptr) return;
    if ((vector->Flags & 0x80000000) != 0) {
        Free_Vector_Class_Storage(vector);
    } else {
        reimpl::call<void*>(ArrayDelete, vector->Vector, std::uint32_t{3});
    }
    vector->Flags &= 0x80000000;
    vector->Vector = nullptr;
    vector->VectorMax = 0;
}

// Factory of a 0x30-byte object holding an empty std::string (capacity 15)
// and a pointer to its owner, which embeds the factory's subobject at +0x18.
template <std::uintptr_t VTable>
void* Allocate_Owned_String_Holder(std::uint8_t* subobject) {
    struct Holder {
        void* VTable;
        char Text[16];       // std::string small buffer
        std::uint64_t Size;
        std::uint64_t Capacity;
        void* Owner;
    };
    static_assert(sizeof(Holder) == 0x30);
    auto* holder = static_cast<Holder*>(reimpl::call<void*>(0x140769c58, std::uint64_t{sizeof(Holder)}));
    if (holder == nullptr) return nullptr;
    *reinterpret_cast<std::uint64_t*>(holder->Text) = 0;
    holder->Owner = subobject - 0x18;
    holder->VTable = reimpl::at<void>(VTable);
    holder->Size = 0;
    holder->Capacity = 0xf;
    return holder;
}

// Constructor: base constructor, own vtable, one 32-bit field set to a
// constant. Returns this.
template <std::uintptr_t BaseConstructor, std::uintptr_t VTable, std::size_t FieldOffset, std::int32_t Value>
void* Construct_With_Field(void* self) {
    reimpl::call<void*>(BaseConstructor, self);
    *reinterpret_cast<std::int32_t*>(static_cast<std::uint8_t*>(self) + FieldOffset) = Value;
    reimpl::use_original_vtable(self, VTable);
    return self;
}

// Factory: new T (Size bytes), T's constructor, then one 32-bit field set
// from the argument. Null when the allocation fails.
template <std::size_t Size, std::uintptr_t Constructor, std::size_t FieldOffset>
void* Allocate_Construct_With_Field(std::int32_t value) {
    void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{Size});
    if (memory == nullptr) return nullptr;
    auto* object = static_cast<std::uint8_t*>(reimpl::call<void*>(Constructor, memory));
    *reinterpret_cast<std::int32_t*>(object + FieldOffset) = value;
    return object;
}

// Factory: new T (Size bytes), T's base constructor, then the three vtable
// pointers of T (at +0, +8, +0x18). Null when the allocation fails.
template <std::size_t Size, std::uintptr_t BaseConstructor, std::uintptr_t VTable0, std::uintptr_t VTable8,
          std::uintptr_t VTable18>
void* Allocate_Construct_Three_Bases(void) {
    auto* object = static_cast<std::uint8_t*>(reimpl::call<void*>(0x140769c58, std::uint64_t{Size}));
    if (object == nullptr) return nullptr;
    reimpl::call<void*>(BaseConstructor, object);
    reimpl::use_original_vtable(object, VTable0);
    reimpl::use_original_vtable(object + 8, VTable8);
    reimpl::use_original_vtable(object + 0x18, VTable18);
    return object;
}


// Dynamic initializer of a global with a constructor taking only this.
template <std::uintptr_t Global, std::uintptr_t Constructor, std::uintptr_t Destructor>
void Initialize_Global_Object() {
    reimpl::call<void*>(Constructor, reimpl::at<void>(Global));
    Game_Atexit(Destructor);
}

// Dynamic initializer of a global std::map/std::set: allocates the sentinel
// head node (left/parent/right point to itself, black, nil) and stores it.
template <std::uintptr_t HeadGlobal, std::size_t NodeSize, std::uintptr_t Destructor>
void Initialize_Global_Tree() {
    struct Head {
        Head* Left;
        Head* Parent;
        Head* Right;
        std::uint8_t Color;
        std::uint8_t IsNil;
    };
    auto* head = static_cast<Head*>(foundation::Allocate(NodeSize));
    head->Left = head;
    head->Parent = head;
    head->Right = head;
    head->Color = 1;
    head->IsNil = 1;
    *reimpl::at<Head*>(HeadGlobal) = head;
    Game_Atexit(Destructor);
}

// Clears a pointer field when it refers to the given object.
template <std::size_t FieldOffset>
void Forget_If_Equal(void* self, void* object) {
    auto& field = *reinterpret_cast<void**>(static_cast<std::uint8_t*>(self) + FieldOffset);
    if (field == object) field = nullptr;
}

// A global registry std::unordered_map<int, Function*> (MSVC layout: list
// sentinel, bucket vector, mask/max index, max load factor), created on
// first use by the registering initializers.
struct HashRegistryLayout {
    std::uint8_t Traits;           // empty hasher/comparer
    float MaxLoadFactor;
    void* ListHead;                // std::list sentinel node (0x20 bytes)
    std::uint64_t ListSize;
    void* BucketsBegin;            // std::vector of list iterators
    void* BucketsEnd;
    void* BucketsCapacity;
    std::uint64_t Mask;
    std::uint64_t MaxIndex;
};
static_assert(sizeof(HashRegistryLayout) == 0x40);

inline HashRegistryLayout* Create_Hash_Registry() {
    auto* map = static_cast<HashRegistryLayout*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x40}));
    if (map == nullptr) return nullptr;
    map->MaxLoadFactor = 0.0f;
    map->Traits = 0;
    map->ListHead = nullptr;
    map->ListSize = 0;
    auto** head = static_cast<void**>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x20}));
    head[0] = head;  // next
    head[1] = head;  // prev
    map->ListHead = head;
    map->BucketsBegin = nullptr;
    map->BucketsEnd = nullptr;
    map->BucketsCapacity = nullptr;
    map->Mask = 7;
    map->MaxIndex = 8;
    map->MaxLoadFactor = 1.0f;
    // Bucket vector assign(16, end()) (0x140048250, not recovered).
    leaf::Assign_Qword_Storage_KO(&map->BucketsBegin, std::uint64_t{0x10}, reinterpret_cast<std::uint64_t>(map->ListHead));
    return map;
}

// Dynamic initializer that registers a function in a global registry:
// Registry[Key] = &Function (operator[] is 0x140253fe0; the node's value is
// at +0x18), then registers the at-exit destructor.
template <std::uintptr_t Registry, std::int32_t Key, std::uintptr_t Function, std::uintptr_t Destructor>
void Register_In_Global_Hash_Map() {
    auto*& map = *reimpl::at<HashRegistryLayout*>(Registry);
    if (map == nullptr) map = Create_Hash_Registry();
    std::int32_t key = Key;
    void* result[2];
    auto** position = static_cast<void**>(leaf::Insert_Signed_Zero_QP(map, result, &key));
    *reinterpret_cast<void**>(static_cast<std::uint8_t*>(*position) + 0x18) = reimpl::at<void>(Function);
    Game_Atexit(Destructor);
}

// Dynamic initializer of a global std::unordered_map stored inline (the
// element count is already zero in the image, so it is not written).
template <std::uintptr_t Global, std::uintptr_t Destructor, std::size_t ListNodeSize>
void Initialize_Global_Hash_Map() {
    auto* map = reimpl::at<HashRegistryLayout>(Global);
    map->Traits = 0;
    auto** head = static_cast<void**>(reimpl::call<void*>(0x140769c58, std::uint64_t{ListNodeSize}));
    head[0] = head;
    head[1] = head;
    map->BucketsEnd = nullptr;
    map->BucketsCapacity = nullptr;
    map->MaxLoadFactor = 1.0f;
    map->ListHead = head;
    map->BucketsBegin = nullptr;
    map->Mask = 7;
    map->MaxIndex = 8;
    leaf::Assign_Qword_Storage_KO(&map->BucketsBegin, std::uint64_t{0x10}, reinterpret_cast<std::uint64_t>(map->ListHead));
    Game_Atexit(Destructor);
}

// Dynamic initializer run by _initterm_e: a constructor on a global, then
// success (0).
template <std::uintptr_t Global, std::uintptr_t Constructor>
int Initialize_Global_Checked() {
    reimpl::call<void*>(Constructor, reimpl::at<void>(Global));
    return 0;
}

// A const method returning a std::string literal by value (e.g. a console
// command's description): constructs the empty string in the caller's
// return slot, then assign(Text, Length) (0x140022730).
template <std::uintptr_t Text, std::uint32_t Length>
void* Return_String_Literal(const void* /*self*/, void* result) {
    struct StringLayout {
        char Buffer[16];
        std::uint64_t Size;
        std::uint64_t Capacity;
    };
    auto* text = static_cast<StringLayout*>(result);
    text->Capacity = 0xf;
    *reinterpret_cast<std::uint64_t*>(text->Buffer) = 0;
    text->Size = 0;
    static_cast<void*>(leaf::Assign_String_TA(text, reinterpret_cast<const char *>(reimpl::at<void>(Text)), std::uint64_t{Length}));
    return text;
}

// Scalar deleting destructor whose destructor destroys one member and
// restores the base class vtable.
template <std::size_t MemberOffset, std::uintptr_t MemberDestructor, std::uintptr_t BaseVTable, std::size_t Size>
void* Scalar_Deleting_Destructor_With_Member(void* self, std::uint32_t flags) {
    Call_Storage_Destructor<MemberDestructor>(static_cast<std::uint8_t*>(self) + MemberOffset);
    reimpl::use_original_vtable(self, BaseVTable);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// A const method returning a std::string literal short enough for the small
// buffer (Length < 16): memcpy (0x14076bd80) and terminator, no assign.
template <std::uintptr_t Text, std::uint32_t Length>
void* Return_Short_String_Literal(const void* /*self*/, void* result) {
    static_assert(Length < 16);
    struct StringLayout {
        char Buffer[16];
        std::uint64_t Size;
        std::uint64_t Capacity;
    };
    auto* text = static_cast<StringLayout*>(result);
    *reinterpret_cast<std::uint64_t*>(text->Buffer) = 0;
    text->Capacity = 0xf;
    text->Size = Length;
    foundation::Move_Bytes( text->Buffer, reimpl::at<void>(Text), std::uint64_t{Length});
    text->Buffer[Length] = 0;
    return text;
}

// Lazily created singleton: on first use `Instance = new T` (Size bytes,
// T's constructor; null when the allocation fails), and the holder object
// that owns Instance (8 bytes before it, presumably its vtable) is appended
// to a global std::vector<void*> of singleton holders (push_back, with the
// reallocating insert 0x14001ded0 when full). Returns the instance.
template <std::uintptr_t Instance, std::size_t Size, std::uintptr_t Constructor, std::uintptr_t Registry>
void* Get_Lazy_Singleton() {
    static_assert(Registry == 0x140a7bc08, "Unexpected singleton registry tag");
    if constexpr(Instance==0x140a16df0)return engine::ai::Get_Personality_Manager();
    auto*& instance = *reimpl::at<void*>(Instance);
    if (instance != nullptr) return instance;
    void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{Size});
    instance = memory != nullptr ? reimpl::call<void*>(Constructor, memory) : nullptr;
    auto* registry = &foundation::Singleton_Registry();
    void* holder = reimpl::at<void>(Instance - 8);
    if (registry->Last != registry->End) {
        *registry->Last = holder;
        ++registry->Last;
    } else {
        static_cast<void*>(foundation::Append_Singleton_Holder(holder));
    }
    return instance;
}

// Address of a subobject of the object held at FieldOffset, or null.
template <std::size_t FieldOffset, std::size_t SubobjectOffset>
void* Field_Subobject_Or_Null(const void* self) {
    auto* field = *reinterpret_cast<std::uint8_t* const*>(static_cast<const std::uint8_t*>(self) + FieldOffset);
    return field != nullptr ? field + SubobjectOffset : nullptr;
}

// Scalar deleting destructor of a list-owning class: stores the class
// vtable, removes entries (Pop(this, &entry)) until the list sentinel at +8
// is alone, then runs the base destructor.
template <std::uintptr_t VTable, std::uintptr_t Pop, std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_Draining_List(void* self, std::uint32_t flags) {
    auto* bytes = static_cast<std::uint8_t*>(self);
    reimpl::use_original_vtable(self, VTable);
    void* sentinel = bytes + 8;
    while (*reinterpret_cast<void**>(bytes + 0x10) != sentinel) {
        void* entry;
        reimpl::call<void*>(Pop, self, &entry);
    }
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// At-exit destructor of a global std::vector<std::string>: destroys every
// string, frees the storage and nulls the three pointers, as ~vector does.
template <std::uintptr_t Global>
void Destroy_Global_String_Vector() {
    using Vector = std::vector<std::string>;
    reimpl::at<Vector>(Global)->~Vector();
}

// if (handle) Import(handle, ...): a guarded tail call through the game's
// import table (Miles Sound System sample functions with integer arguments).
template <reimpl::Import ImportSlot>
std::uint64_t Call_Import_If_Not_Null(void* handle, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    using Fn = std::uint64_t (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t);
    if (handle == nullptr) return 0;
    return (*reimpl::at<Fn>(ImportSlot))(handle, b, c, d);
}

// Bounds-checked element address: 0 <= index < count ? &array[index] : null.
template <std::size_t CountOffset, std::size_t ArrayOffset, std::size_t ElementSize>
void* Element_Or_Null(const void* self, std::int32_t index) {
    auto* bytes = static_cast<const std::uint8_t*>(self);
    if (index < 0 || index >= *reinterpret_cast<const std::int32_t*>(bytes + CountOffset)) return nullptr;
    return *reinterpret_cast<std::uint8_t* const*>(bytes + ArrayOffset) + static_cast<std::int64_t>(index) * ElementSize;
}

// Factory: new T(argument) (Size bytes); null when the allocation fails.
template <std::size_t Size, std::uintptr_t Constructor>
void* Allocate_And_Construct_With(void* argument) {
    void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{Size});
    if (memory == nullptr) return nullptr;
    return reimpl::call<void*>(Constructor, memory, argument);
}

// True when value is among the first count pointers of an array field.
template <std::size_t DataOffset, std::size_t CountOffset>
bool Contains_Pointer(const void* self, const void* value) {
    auto* bytes = static_cast<const std::uint8_t*>(self);
    const std::int64_t count = *reinterpret_cast<const std::int32_t*>(bytes + CountOffset);
    auto* data = *reinterpret_cast<void* const* const*>(bytes + DataOffset);
    for (std::int64_t i = 0; i < count; ++i) {
        if (data[i] == value) return true;
    }
    return false;
}

// Constructor: base constructor, vtables at +0 and +8, a 16-bit constant at
// +0x40 and a 32-bit constant at +0x3c. Returns this.
template <std::uintptr_t BaseConstructor, std::uintptr_t VTable, std::uintptr_t SecondVTable,
          std::uint16_t Word40, std::int32_t Dword3C>
void* Construct_Two_VTables_With_Constants(void* self) {
    auto* bytes = static_cast<std::uint8_t*>(self);
    reimpl::call<void*>(BaseConstructor, self);
    *reinterpret_cast<std::uint16_t*>(bytes + 0x40) = Word40;
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(bytes + 8, SecondVTable);
    *reinterpret_cast<std::int32_t*>(bytes + 0x3c) = Dword3C;
    return self;
}

// Scalar deleting destructor of a class (vtables at +0 and +0x18) owning a
// std::map at +0xa0: the class vtables, the tree erase (Erase(&map, &map,
// root), 0x... per value type), the head node freed (NodeSize), the base
// destructor, then delete.
template <std::uintptr_t VTable, std::uintptr_t SecondVTable, std::uintptr_t Erase, std::size_t NodeSize,
          std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_With_Map(void* self, std::uint32_t flags) {
    struct TreeNode {
        TreeNode* Left;
        TreeNode* Parent;
    };
    auto* bytes = static_cast<std::uint8_t*>(self);
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(bytes + 0x18, SecondVTable);
    auto* map = bytes + 0xa0;
    auto* head = *reinterpret_cast<TreeNode**>(map);
    reimpl::call<void>(Erase, map, map, head->Parent);
    Game_Delete(*reinterpret_cast<TreeNode**>(map), NodeSize);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// std::_Tree::_Erase: frees a subtree (right side recursively, then along
// the left), destroying each value (at ValueOffset in the node) first.
struct TreeNodeLayout {
    TreeNodeLayout* Left;
    TreeNodeLayout* Parent;
    TreeNodeLayout* Right;
    std::uint8_t Color;
    std::uint8_t IsNil;
};

template <std::uintptr_t ValueDestructor, std::size_t ValueOffset, std::size_t NodeSize>
void Erase_Tree(void* tree, void* allocator, TreeNodeLayout* node) {
    if constexpr(ValueDestructor==0x14001ec10) {
        foundation::Erase_String_Tree_Storage(node,ValueOffset,NodeSize); return;
    } else {
    while (node->IsNil == 0) {
        Erase_Tree<ValueDestructor, ValueOffset, NodeSize>(tree, allocator, node->Right);
        TreeNodeLayout* left = node->Left;
        Call_Storage_Destructor<ValueDestructor>(reinterpret_cast<std::uint8_t*>(node) + ValueOffset);
        Game_Delete(node, NodeSize);
        node = left;
    }
    }
}

// Gets a value with Getter(this, other), then calls virtual slot 20 of the
// object at other+0x68 with (this's field +8, value, 0x40).
template <std::uintptr_t Getter>
std::uint64_t Forward_Getter_To_Slot20(std::uint8_t* self, std::uint8_t* other) {
    using Slot = std::uint64_t (*)(void*, void*, void*, std::uint32_t);
    void* value = reimpl::call<void*>(Getter, self, other);
    void* target = *reinterpret_cast<void**>(other + 0x68);
    auto slot = (*static_cast<Slot**>(target))[20];
    return slot(target, *reinterpret_cast<void**>(self + 8), value, 0x40);
}

// Get_Behavior_Interface of a behavior: itself for its own type id.
template <std::int32_t TypeId>
void* Self_If_Type(void* self, std::int32_t id) {
    return id == TypeId ? self : nullptr;
}

// Scalar deleting destructor of a behavior (vtables at +0, +8, +0x18) whose
// own destructor only restores them before the base destructor runs.
template <std::uintptr_t VTable, std::uintptr_t VTable8, std::uintptr_t VTable18, std::uintptr_t BaseDestructor,
          std::size_t Size>
void* Scalar_Deleting_Destructor_Three_VTables(void* self, std::uint32_t flags) {
    auto* bytes = static_cast<std::uint8_t*>(self);
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(bytes + 8, VTable8);
    reimpl::use_original_vtable(bytes + 0x18, VTable18);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// std::list<T> destructor (the list object holds the sentinel pointer):
// breaks the ring, destroys each value (at node+ValueOffset) with
// ValueDestructor, frees every node and finally the sentinel.
template <std::uintptr_t ValueDestructor, std::size_t NodeSize, std::size_t ValueOffset = 0x10>
void Destroy_List(void** list) {
    struct Node {
        Node* Next;
        Node* Prev;
    };
    auto* head = static_cast<Node*>(*list);
    head->Prev->Next = nullptr;
    for (Node* node = head->Next; node != nullptr;) {
        Node* next = node->Next;
        Call_Storage_Destructor<ValueDestructor>(reinterpret_cast<std::uint8_t*>(node) + ValueOffset);
        if constexpr(ValueDestructor==0x14001ec10) foundation::Deallocate_Sized(node,NodeSize);
        else Game_Delete(node, NodeSize);
        node = next;
    }
    if constexpr(ValueDestructor==0x14001ec10) foundation::Deallocate_Sized(*list,NodeSize);
    else Game_Delete(*list, NodeSize);
}

// std::unordered_map tidy: frees the bucket vector (pointers at +0x18..+0x28,
// 8-byte elements) and nulls it, then tidies the element list at +8 (ListTidy).
template <std::uintptr_t ListTidy>
void Tidy_Hash_Map(std::uint8_t* self) {
    auto** first = reinterpret_cast<void**>(self + 0x18);
    auto** end = reinterpret_cast<void**>(self + 0x20);
    const std::uint64_t count = static_cast<std::uint64_t>(
        static_cast<std::uint8_t*>(*end) - static_cast<std::uint8_t*>(*first)) / 8;
    Deallocate<8>(nullptr, *first, count);
    *first = nullptr;
    *end = nullptr;
    *reinterpret_cast<void**>(self + 0x28) = nullptr;
    if constexpr(ListTidy==0x140369c40) Destroy_List<0x1404c46c0,0x38,0x18>(reinterpret_cast<void**>(self+8));
    else if constexpr(ListTidy==0x140249d20) engine::lua::Destroy_Member_List(self+8);
    else reimpl::call<void>(ListTidy, self + 8);
}

// std::unordered_map destructor: frees the bucket vector (+0x18..+0x20,
// 8-byte elements) and nulls it, erases the element list at +8
// (ListErase(&list, sentinel)), then frees the sentinel (NodeSize bytes).
template <std::uintptr_t ListErase, std::size_t NodeSize>
void Destroy_Hash_Map(std::uint8_t* self) {
    auto** first = reinterpret_cast<void**>(self + 0x18);
    auto** end = reinterpret_cast<void**>(self + 0x20);
    const std::uint64_t count = static_cast<std::uint64_t>(
        static_cast<std::uint8_t*>(*end) - static_cast<std::uint8_t*>(*first)) / 8;
    Deallocate<8>(nullptr, *first, count);
    *first = nullptr;
    *end = nullptr;
    *reinterpret_cast<void**>(self + 0x28) = nullptr;
    auto** list = reinterpret_cast<void**>(self + 8);
    Call_Storage_List_Erase<ListErase>(list, *list);
    Game_Delete(*list, NodeSize);
}

// std::vector<T> destructor (sizeof(T) == ElementSize) for T with a
// destructor: destroys the elements (DestroyRange(first, last, &vector)),
// frees the storage and nulls the three pointers.
template <std::uintptr_t DestroyRange, std::size_t ElementSize>
void Destroy_Vector(std::uint8_t** vector) {
    if (vector[0] == nullptr) return;
    reimpl::call<void>(DestroyRange, vector[0], vector[1], vector);
    const std::uint64_t count = static_cast<std::uint64_t>(vector[2] - vector[0]) / ElementSize;
    Deallocate<ElementSize>(nullptr, vector[0], count);
    vector[0] = nullptr;
    vector[1] = nullptr;
    vector[2] = nullptr;
}

// AIDiagnosticsManagerClass: lazy singleton (getter 0x14004faa0, 0xc0
// bytes, constructor 0x140475660); Print(const std::string&) is 0x140475c90
// (appends a line to the diagnostics log or display).
inline void* AI_Diagnostics_Manager() {
    return engine::ai::Get_Diagnostics_Manager();
}

inline void AI_Diagnostics_Print(const std::string& text) {
    leaf::Append_Console_Line_UT(AI_Diagnostics_Manager(), &text);
}

// In-order successor in a std::map/set tree (std::_Tree iterator ++).
inline TreeNodeLayout* Tree_Next(TreeNodeLayout* node) {
    if (node->Right->IsNil == 0) {
        node = node->Right;
        while (node->Left->IsNil == 0) node = node->Left;
        return node;
    }
    TreeNodeLayout* parent = node->Parent;
    while (parent->IsNil == 0 && node == parent->Right) {
        node = parent;
        parent = parent->Parent;
    }
    return parent;
}

// AI perception function debug dump: the evaluator at +0x28 holds a
// std::map of parameter bindings at +0xa0 (8-byte key, value at node +0x28).
// Prints a notice when the map is empty, else DumpBinding(this, &value)
// for each entry in order.
template <std::uintptr_t DumpBinding>
void Dump_Perception_Bindings(std::uint8_t* self) {
    auto* evaluator = *reinterpret_cast<std::uint8_t**>(self + 0x28);
    auto** head = reinterpret_cast<TreeNodeLayout**>(evaluator + 0xa0);
    if (*reinterpret_cast<std::uint64_t*>(evaluator + 0xa8) == 0) {
        AI_Diagnostics_Print("No value available: perception has not been invoked by data");
        return;
    }
    for (TreeNodeLayout* node = (*head)->Left; node != *head; node = Tree_Next(node)) {
        reimpl::call<void>(DumpBinding, self, reinterpret_cast<std::uint8_t*>(node) + 0x28);
    }
}

// std::unordered_map::clear (list head at +8, size +0x10, bucket vector
// +0x18..+0x28, bucket count +0x38): with few elements for the bucket count
// erases them one by one (_Unchecked_erase(begin, end)), otherwise frees all
// list nodes (FreeNodes(&list, head)), empties the list and points every
// bucket at the head again.
template <std::uintptr_t UncheckedErase, std::uintptr_t FreeNodes>
void Clear_Hash_Map(std::uint8_t* self) {
    struct ListNode {
        ListNode* Next;
        ListNode* Prev;
    };
    auto*& head = *reinterpret_cast<ListNode**>(self + 8);
    auto& size = *reinterpret_cast<std::uint64_t*>(self + 0x10);
    if (size == 0) return;
    if ((*reinterpret_cast<std::uint64_t*>(self + 0x38) >> 3) > size) {
        reimpl::call<void*>(UncheckedErase, self, head->Next, head);
        return;
    }
    Call_Storage_List_Erase<FreeNodes>(self + 8, head);
    head->Next = head;
    head->Prev = head;
    size = 0;
    auto** first = *reinterpret_cast<ListNode***>(self + 0x18);
    auto** last = *reinterpret_cast<ListNode***>(self + 0x20);
    for (; first < last; ++first) *first = head;
}

// ~DatabaseObjectManagerClass<T>: each managed object (value of the name
// map, unordered_map<std::string, T*> at +8, node +0x30) that is not null
// is released through virtual slot 3 (this, object); then the map is
// cleared and destroyed, and
// ~DatabaseUIntConversionClass (0x14023af60) runs.
inline void Release_Database_Objects(std::uint8_t* self) {
    using Release = void (*)(void*, void*);
    auto** head = reinterpret_cast<std::uint8_t**>(self + 0x10);
    for (auto* node = *reinterpret_cast<std::uint8_t**>(*head); node != *head;
         node = *reinterpret_cast<std::uint8_t**>(node)) {
        void* object = *reinterpret_cast<void**>(node + 0x30);
        if (object != nullptr) (*reinterpret_cast<Release**>(self))[3](self, object);
    }
    Clear_Hash_Map<0x140145470, 0x14011f6b0>(self + 8);      // 0x140145610
}

template <std::uintptr_t VTable>
void Destroy_Database_Object_Manager(std::uint8_t* self) {
    reimpl::use_original_vtable(self, VTable);
    Release_Database_Objects(self);
    Destroy_Hash_Map<0x14011f6b0, 0x38>(self + 8);          // 0x1401450b0
    leaf::Unregister_DatabaseUInt_JK(self);
}

// Scalar deleting destructor of a class derived from a
// DatabaseObjectManagerClass<T> (0x48 bytes): its destructor releases the
// objects and clears the map, then the base destructor runs.
template <std::uintptr_t VTable, std::uintptr_t BaseDestructor>
void* Database_Object_Manager_Deleting_Destructor(std::uint8_t* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    Release_Database_Objects(self);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, 0x48);
    return self;
}

// Dialog manager (global at 0x140a78510): finds the open dialog with the
// given id in its list (+0x90, size +0x98; dialog: id at +0, closed flag
// at +0xe0), then its control by name (0x1401e1ef0, case-insensitive), and
// applies Action(control) when both exist.
template <std::uintptr_t Action>
void Dialog_Control_Action(std::uint8_t* self, std::int32_t dialog_id, const std::string* name) {
    if constexpr(Action==0x1401e9860) {
        engine::ui::Reset_Named_Combobox_Selection(self,static_cast<std::uint32_t>(dialog_id),name);
    } else if constexpr(Action==0x1401e94d0) {
        engine::ui::Clear_Named_Combobox_Items(self,static_cast<std::uint32_t>(dialog_id),name);
    } else if constexpr(Action==0x1401ce3e0) {
        engine::ui::Refresh_Named_Listbox(self,static_cast<std::uint32_t>(dialog_id),name);
    } else if constexpr(Action==0x1401d1690) {
        engine::ui::Reset_Named_Listbox_Scroll(self,static_cast<std::uint32_t>(dialog_id),name);
    } else {
    struct ListNode {
        ListNode* Next;
        ListNode* Prev;
        std::uint8_t* Dialog;
    };
    if (*reinterpret_cast<std::uint64_t*>(self + 0x98) == 0) return;
    auto* head = *reinterpret_cast<ListNode**>(self + 0x90);
    std::uint8_t* dialog = nullptr;
    for (ListNode* node = head->Next; node != head; node = node->Next) {
        if (node->Dialog[0xe0] == 0 && *reinterpret_cast<std::int32_t*>(node->Dialog) == dialog_id) {
            dialog = node->Dialog;
            break;
        }
    }
    if (dialog == nullptr) return;
    void* control = static_cast<void*>(leaf::Find_Entry_By_Name(dialog, name));
    if (control != nullptr) reimpl::call<void>(Action, control);
    }
}

// qsort comparator of two objects by their wide name (std::wstring* at
// +0x98): both names are narrowed (0x140200710, WideCharToMultiByte into a
// new std::string) and compared with _stricmp (0x140775fec).
inline std::int32_t Compare_Wide_Names_No_Case(const std::uint8_t* left, const std::uint8_t* right) {
    struct WideString {
        union {
            wchar_t Buffer[8];
            wchar_t* Pointer;
        };
        std::uint64_t Size;
        std::uint64_t Capacity;
        const wchar_t* c_str() const { return Capacity >= 8 ? Pointer : Buffer; }
    };
    alignas(std::string) std::uint8_t left_storage[sizeof(std::string)];
    alignas(std::string) std::uint8_t right_storage[sizeof(std::string)];
    auto* left_name = static_cast<std::string*>(static_cast<void*>(leaf::Construct_Utf8_From_Wide_BV(left_storage, (*reinterpret_cast<WideString* const*>(left + 0x98))->c_str())));
    auto* right_name = static_cast<std::string*>(static_cast<void*>(leaf::Construct_Utf8_From_Wide_BV(right_storage, (*reinterpret_cast<WideString* const*>(right + 0x98))->c_str())));
    const auto result = foundation::Compare_Case_Insensitive(left_name->c_str(), right_name->c_str());
    std::destroy_at(right_name);
    std::destroy_at(left_name);
    return result;
}

// DynamicVectorClass<T>(bool use_heap, int size) (sizeof(T) == ElementSize):
// empty vector with the allocation flag; with a size, the element array comes
// from HeapAlloc on the process heap (flag set) or operator new[]
// (0x140769c9c; an overflowing byte count requests SIZE_MAX), and the
// capacity is the size's low 31 bits.
template <std::uintptr_t VTable, std::size_t ElementSize>
DynamicVectorClass<void*>* Construct_Dynamic_Vector(DynamicVectorClass<void*>* self, bool use_heap, std::int32_t size) {
    reimpl::use_original_vtable(self, VTable);
    self->Vector = nullptr;
    self->ActiveCount = 0;
    self->VectorMax = 0;
    self->IsAllocated = use_heap ? 1 : 0;
    if (size == 0) return self;
    const auto count = static_cast<std::uint64_t>(static_cast<std::int64_t>(size));
    if (use_heap) {
        self->Vector = static_cast<void**>(HeapAlloc(GetProcessHeap(), 0, count * ElementSize));
    } else {
        const std::uint64_t bytes = count > UINT64_MAX / ElementSize ? UINT64_MAX : count * ElementSize;
        self->Vector = static_cast<void**>(reimpl::call<void*>(0x140769c9c, bytes));
    }
    self->VectorMax = size & 0x7fffffff;
    self->ActiveCount = 0;
    return self;
}

// std::vector<T>::_Tidy for trivially destructible T (sizeof(T) ==
// ElementSize): frees the storage and nulls the three pointers.
template <std::size_t ElementSize>
void Tidy_Vector(std::uint8_t** vector) {
    if constexpr(ElementSize==12) { foundation::Tidy_Trivial_Vector12(vector); return; } else {
    if (vector[0] == nullptr) return;
    const std::uint64_t count = static_cast<std::uint64_t>(vector[2] - vector[0]) / ElementSize;
    Deallocate<ElementSize>(nullptr, vector[0], count);
    vector[0] = nullptr;
    vector[1] = nullptr;
    vector[2] = nullptr;
    }
}

// Factory of a 0x10-byte diagnostics node {vtable, owner}, called on a
// secondary base OwnerOffset bytes into the owner. Returns the node (null if
// the allocation failed).
template <std::uintptr_t VTable, std::size_t OwnerOffset>
void* Allocate_Owner_Node(std::uint8_t* subobject) {
    struct Node {
        void* VTable;
        void* Owner;
    };
    auto* node = static_cast<Node*>(reimpl::call<void*>(0x140769c58, std::uint64_t{sizeof(Node)}));
    if (node == nullptr) return nullptr;
    node->VTable = reimpl::at<void>(VTable);
    node->Owner = subobject - OwnerOffset;
    return node;
}

// Dialog_Control_Action with one more argument passed to the action.
template <std::uintptr_t Action>
void Dialog_Control_Action_With(std::uint8_t* self, std::int32_t dialog_id, const std::string* name,
                                std::int32_t value) {
    if constexpr(Action==0x1401e9540) {
        engine::ui::Remove_Named_Combobox_Item(self,static_cast<std::uint32_t>(dialog_id),name,static_cast<std::uint32_t>(value));
    } else if constexpr(Action==0x1401e74b0) {
        engine::ui::Set_Named_Control_Text_Limit(self,static_cast<std::uint32_t>(dialog_id),name,static_cast<std::uint32_t>(value));
    } else if constexpr(Action==0x1401e96e0) {
        engine::ui::Select_Named_Combobox_Item(self,static_cast<std::uint32_t>(dialog_id),name,static_cast<std::uint32_t>(value));
    } else if constexpr(Action==0x1401d1370) {
        engine::ui::Select_Named_Listbox_Id(self,static_cast<std::uint32_t>(dialog_id),name,static_cast<std::uint32_t>(value));
    } else if constexpr(Action==0x1401d1420) {
        engine::ui::Select_Named_Listbox_Row(self,static_cast<std::uint32_t>(dialog_id),name,static_cast<std::uint32_t>(value));
    } else if constexpr(Action==0x1401d1760) {
        engine::ui::Set_Named_Listbox_First_Row(self,static_cast<std::uint32_t>(dialog_id),name,static_cast<std::uint32_t>(value));
    } else {
    struct ListNode {
        ListNode* Next;
        ListNode* Prev;
        std::uint8_t* Dialog;
    };
    if (*reinterpret_cast<std::uint64_t*>(self + 0x98) == 0) return;
    auto* head = *reinterpret_cast<ListNode**>(self + 0x90);
    std::uint8_t* dialog = nullptr;
    for (ListNode* node = head->Next; node != head; node = node->Next) {
        if (node->Dialog[0xe0] == 0 && *reinterpret_cast<std::int32_t*>(node->Dialog) == dialog_id) {
            dialog = node->Dialog;
            break;
        }
    }
    if (dialog == nullptr) return;
    void* control = static_cast<void*>(leaf::Find_Entry_By_Name(dialog, name));
    if (control != nullptr) reimpl::call<void>(Action, control, value);
    }
}

// Constructor that only runs the base constructor (with the constructor's
// own arguments, passed through) and installs its vtable.
template <std::uintptr_t BaseConstructor, std::uintptr_t VTable>
void* Construct_Derived(void* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    reimpl::call<void*>(BaseConstructor, self, b, c, d);
    reimpl::use_original_vtable(self, VTable);
    return self;
}

// std::vector<T>::size() for the vector whose first pointer is at
// FirstOffset (sizeof(T) == 1 << Shift).
template <std::size_t FirstOffset, unsigned Shift>
std::int64_t Vector_Size(const std::uint8_t* self) {
    const auto first = *reinterpret_cast<const std::int64_t*>(self + FirstOffset);
    const auto last = *reinterpret_cast<const std::int64_t*>(self + FirstOffset + 8);
    return (last - first) >> Shift;
}

// std::vector<T>::_Tidy for T with a destructor (sizeof(T) == ElementSize, a
// power of two): destroys each element, frees the storage and nulls the
// three pointers.
template <std::uintptr_t ElementDestructor, std::size_t ElementSize>
void Tidy_Vector_Destroying(std::uint8_t** vector) {
    if (vector[0] == nullptr) return;
    for (std::uint8_t* element = vector[0]; element != vector[1]; element += ElementSize) {
        Call_Storage_Destructor<ElementDestructor>(element);
    }
    const std::uint64_t count = static_cast<std::uint64_t>(vector[2] - vector[0]) / ElementSize;
    Deallocate<ElementSize>(nullptr, vector[0], count);
    vector[0] = nullptr;
    vector[1] = nullptr;
    vector[2] = nullptr;
}

// First entry of the intrusive list whose sentinel is at SentinelOffset
// (entry pointer at node +0x18, adjusted to the owning object), or null.
template <std::size_t SentinelOffset, std::size_t Adjust>
void* List_First_Or_Null(std::uint8_t* self) {
    auto* sentinel = self + SentinelOffset;
    auto* node = *reinterpret_cast<std::uint8_t**>(self + SentinelOffset + 8);
    if (node == sentinel) return nullptr;
    auto* entry = *reinterpret_cast<std::uint8_t**>(node + 0x18);
    return entry == nullptr ? nullptr : entry - Adjust;
}

// Scalar deleting destructor of a ReferenceListClass<T> (0x48 bytes): pops
// every entry (First, Pop_Head 0x14020ac80) and releases the
// referenced object (virtual slot 1 of the object 0x10 bytes before the
// entry), then ~GenericMultiLinkedList (0x14020a960).
template <std::uintptr_t VTable>
void* Reference_List_Deleting_Destructor(void* self, std::uint32_t flags) {
    using Release = void (*)(void*);
    reimpl::use_original_vtable(self, VTable);
    while (List_First_Or_Null<0x8, 0x10>(static_cast<std::uint8_t*>(self)) != nullptr) {  // 0x14012ef50
        void* node;
        auto* entry = static_cast<std::uint8_t*>(leaf::Take_First_Membership(self, &node));
        // (entry - 0x10 is null-checked as well, as the original does)
        if (entry != nullptr && reinterpret_cast<std::uintptr_t>(entry) != 0x10) {
            void* object = entry - 0x10;
            (*static_cast<Release**>(object))[1](object);
        }
    }
    leaf::Set_Generic_Multi_Linked_List_Vtable_RW(self);
    if ((flags & 1) != 0) Game_Delete(self, 0x48);
    return self;
}

// std::unordered_map default constructor (node size NodeSize): max load
// factor 1, empty list with a new sentinel node, 8 buckets (mask 7) all
// pointing at the sentinel (vector assign 0x140048250, 16 entries).
template <std::size_t NodeSize>
void* Construct_Hash_Map(std::uint8_t* self) {
    struct ListNode {
        ListNode* Next;
        ListNode* Prev;
    };
    self[0] = 0;
    *reinterpret_cast<float*>(self + 4) = 0.0f;
    *reinterpret_cast<void**>(self + 8) = nullptr;
    *reinterpret_cast<std::uint64_t*>(self + 0x10) = 0;
    auto* head = static_cast<ListNode*>(foundation::Allocate(NodeSize));
    head->Next = head;
    head->Prev = head;
    *reinterpret_cast<ListNode**>(self + 8) = head;
    auto** buckets = reinterpret_cast<void**>(self + 0x18);
    buckets[0] = nullptr;
    buckets[1] = nullptr;
    buckets[2] = nullptr;
    *reinterpret_cast<std::uint64_t*>(self + 0x30) = 7;
    *reinterpret_cast<std::uint64_t*>(self + 0x38) = 8;
    *reinterpret_cast<float*>(self + 4) = 1.0f;
    leaf::Assign_Qword_Storage_KO(buckets, std::uint64_t{0x10}, reinterpret_cast<std::uint64_t>(head));
    return self;
}

// std::_Tree::_Erase for trivially destructible values (node NodeSize
// bytes): frees the right subtree recursively, then walks left.
template <std::size_t NodeSize>
void Erase_Tree_Trivial(void* tree, void* allocator, TreeNodeLayout* node) {
    (void)tree;(void)allocator;
    foundation::Erase_Trivial_Tree_Storage(node,NodeSize);
}

// Load override (ChunkReaderClass*): reads its own chunk when the current
// chunk id is ChunkId and leaves every other chunk to the base class's Load.
template <std::uint32_t ChunkId, std::uintptr_t BaseLoad, std::uintptr_t LoadOwn>
bool Load_Own_Chunk_Or_Base(void* self, ChunkReaderClass* reader) {
    if (reader->Cur_Chunk_Id() == ChunkId) {
        return (reimpl::call<std::uint8_t>(LoadOwn, self, reader) & 1) != 0;
    }
    return (reimpl::call<std::uint8_t>(BaseLoad, self, reader) & 1) != 0;
}

// Scalar deleting destructor: releases the object held at MemberOffset
// (virtual slot 1) when there is one, then the base destructor.
template <std::size_t MemberOffset, std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_Releasing(std::uint8_t* self, std::uint32_t flags) {
    using Release = void (*)(void*);
    void* member = *reinterpret_cast<void**>(self + MemberOffset);
    if (member != nullptr) (*static_cast<Release**>(member))[1](member);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Setter of a global reference-counted pointer: releases the old object
// (virtual slot 1) and adds a reference to the new one (slot 0).
template <std::uintptr_t Global>
void Assign_Global_Reference(void* object) {
    using Method = void (*)(void*);
    auto& current = *reimpl::at<void*>(Global);
    if (current == object) return;
    if (current != nullptr) (*static_cast<Method**>(current))[1](current);
    current = object;
    if (object != nullptr) (*static_cast<Method**>(object))[0](object);
}

// Singleton holder release: unregisters the holder from the singleton
// registry (0x140022470), then deletes the instance at +8 (Destructor, Size
// bytes) and nulls it.
template <std::uintptr_t Destructor, std::size_t Size>
void Release_Singleton_Holder(std::uint8_t* self) {
    auto& instance = *reinterpret_cast<void**>(self + 8);
    if (instance == nullptr) return;
    leaf::Onexit_Table_Remove(self);
    if (void* object = instance; object != nullptr) {
        Call_Storage_Destructor<Destructor>(object);
        Game_Delete(object, Size);
    }
    instance = nullptr;
}

// Constructor: base constructor (arguments passed through), own vtable and
// two 32-bit fields set to constants. Returns this.
template <std::uintptr_t BaseConstructor, std::uintptr_t VTable, std::size_t Offset1, std::uint32_t Value1,
          std::size_t Offset2, std::uint32_t Value2>
void* Construct_With_Two_Fields(std::uint8_t* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    reimpl::call<void*>(BaseConstructor, self, b, c, d);
    *reinterpret_cast<std::uint32_t*>(self + Offset1) = Value1;
    *reinterpret_cast<std::uint32_t*>(self + Offset2) = Value2;
    reimpl::use_original_vtable(self, VTable);
    return self;
}

// Callback adapter that ignores its first argument: Target(b, c, d), then
// returns 0.
template <std::uintptr_t Target>
std::int64_t Forward_Without_Self_Return_Zero(void* /*self*/, std::uint32_t b, std::uint64_t c, std::uint32_t d) {
    if constexpr (Target == 0x140177860)
        leaf::Cache_Vertex_Shader_Constants(b, reinterpret_cast<const void*>(c), d);
    else
        reimpl::call<void>(Target, b, c, d);
    return 0;
}

// Address of a field of a model slot record (0x198 bytes each, array at
// +0x90); a negative index selects the current slot (+0xa0).
template <std::size_t FieldOffset>
std::uint8_t* Model_Slot_Field(std::uint8_t* self, std::int32_t index) {
    if (index < 0) index = *reinterpret_cast<std::int32_t*>(self + 0xa0);
    return *reinterpret_cast<std::uint8_t**>(self + 0x90) + FieldOffset + static_cast<std::int64_t>(index) * 0x198;
}

// Byte flag of one of 77 inline 0x30-byte records; 0 for an index out of
// range.
template <std::size_t FieldOffset>
std::uint8_t Record_Flag_Or_Zero(const std::uint8_t* self, std::uint32_t index) {
    if (index > 0x4c) return 0;
    return self[static_cast<std::int64_t>(static_cast<std::int32_t>(index)) * 0x30 + FieldOffset];
}

// Dynamic initializer of a global constructed with two integers
// (Constructor(&Global, A, B)) and its at-exit destructor.
template <std::uintptr_t Global, std::uintptr_t Constructor, std::int32_t A, std::int32_t B, std::uintptr_t Destructor>
void Initialize_Global_With_Two_Ints() {
    reimpl::call<void*>(Constructor, reimpl::at<void>(Global), A, B);
    Game_Atexit(Destructor);
}

// Whether a virtual key is held down (GetKeyState high bit).
template <int VirtualKey>
bool Is_Key_Down() {
    return (static_cast<std::uint16_t>(GetKeyState(VirtualKey)) >> 15) != 0;
}

// Forwards (a, b, c) to Target with two global 32-bit settings as the
// fourth and fifth arguments.
template <std::uintptr_t Target, std::uintptr_t Fourth, std::uintptr_t Fifth>
std::uint64_t Forward_With_Two_Globals(std::uint64_t a, std::uint64_t b, std::uint64_t c) {
    return reimpl::call<std::uint64_t>(Target, a, b, c, *reimpl::at<std::uint32_t>(Fourth),
                                       *reimpl::at<std::uint32_t>(Fifth));
}

// Double dispatch: other->virtual slot Slot(other, self, 1).
template <std::size_t Slot>
std::uint64_t Call_Other_Slot(void* self, void* other) {
    using Method = std::uint64_t (*)(void*, void*, std::uint32_t);
    return (*static_cast<Method**>(other))[Slot](other, self, 1);
}

// std::vector<T>::_Change_array for trivially destructible T (sizeof(T) ==
// ElementSize): frees the old storage and adopts new_first with the given
// size and capacity.
template <std::size_t ElementSize>
void Change_Vector_Array(std::uint8_t** vector, std::uint8_t* new_first, std::uint64_t size, std::uint64_t capacity) {
    if (vector[0] != nullptr) {
        const std::uint64_t count = static_cast<std::uint64_t>(vector[2] - vector[0]) / ElementSize;
        Deallocate<ElementSize>(nullptr, vector[0], count);
    }
    vector[0] = new_first;
    vector[1] = new_first + size * ElementSize;
    vector[2] = new_first + capacity * ElementSize;
}

// std::unordered_map destructor for trivially destructible elements (node
// NodeSize bytes): frees the bucket vector, then every list node and the
// sentinel.
template <std::size_t NodeSize>
void Destroy_Hash_Map_Trivial(std::uint8_t* self) {
    struct ListNode {
        ListNode* Next;
        ListNode* Prev;
    };
    auto** first = reinterpret_cast<void**>(self + 0x18);
    auto** end = reinterpret_cast<void**>(self + 0x20);
    const std::uint64_t count = (reinterpret_cast<std::uintptr_t>(*end) -
        reinterpret_cast<std::uintptr_t>(*first)) / 8;
    Deallocate<8>(nullptr, *first, count);
    *first = nullptr;
    *end = nullptr;
    *reinterpret_cast<void**>(self + 0x28) = nullptr;
    auto* head = *reinterpret_cast<ListNode**>(self + 8);
    head->Prev->Next = nullptr;
    for (ListNode* node = head->Next; node != nullptr;) {
        ListNode* next = node->Next;
        Game_Delete(node, NodeSize);
        node = next;
    }
    Game_Delete(head, NodeSize);
}

// DatabaseObjectManagerClass<T>-derived constructor (argument passed through
// to DatabaseUIntConversionClass's constructor 0x14023ae90): the manager's
// vtable, its name map (unordered_map at +8, 0x38-byte nodes), then the
// derived vtable.
template <std::uintptr_t ManagerVTable, std::uintptr_t VTable>
void* Construct_Database_Object_Manager(std::uint8_t* self, std::uint64_t argument) {
    leaf::Construct_UInt_Conversion_QP(self, reinterpret_cast<const void*>(argument));
    reimpl::use_original_vtable(self, ManagerVTable);
    Construct_Hash_Map<0x38>(self + 8);
    reimpl::use_original_vtable(self, VTable);
    return self;
}

// If the check 0x14048df60(a, b, c) succeeds: Apply(a, b, c); returns
// whether the check succeeded. (The original then calls 0x14013b7d0 with the
// same arguments, a folded `return false` stub with no effect.)
template <std::uintptr_t Apply>
bool Check_Then_Apply(std::uint64_t a, std::uint64_t b, std::uint64_t c) {
    if (!static_cast<bool>(leaf::Named_List_Contains_Object_UB(reinterpret_cast<void *>(a), reinterpret_cast<void *>(b), reinterpret_cast<void *>(c)))) return false;
    reimpl::call<void>(Apply, a, b, c);
    return true;
}

// Scalar deleting destructor: destroys two members (in this order), then
// the base class.
template <std::size_t Offset1, std::uintptr_t Destructor1, std::size_t Offset2, std::uintptr_t Destructor2,
          std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_Two_Members(std::uint8_t* self, std::uint32_t flags) {
    if constexpr (Destructor1 == 0x1404c47c0)
        reinterpret_cast<SFXEventReferenceClass*>(self + Offset1)->~SFXEventReferenceClass();
    else reimpl::call<void>(Destructor1, self + Offset1);
    reimpl::call<void>(Destructor2, self + Offset2);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// The same for a class with a second vtable pointer at +8.
template <std::uintptr_t VTable, std::uintptr_t SecondVTable, std::size_t Offset1, std::uintptr_t Destructor1,
          std::size_t Offset2, std::uintptr_t Destructor2, std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_Two_VTables_Two_Members(std::uint8_t* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(self + 8, SecondVTable);
    return Scalar_Deleting_Destructor_Two_Members<Offset1, Destructor1, Offset2, Destructor2, BaseDestructor, Size>(
        self, flags);
}

// Scalar deleting destructor: destroys one member, then the base class.
template <std::size_t Offset, std::uintptr_t Destructor, std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_Member_Then_Base(std::uint8_t* self, std::uint32_t flags) {
    Call_Storage_Destructor<Destructor>(self + Offset);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Setter of a reference-counted member pointer: releases the old object
// (virtual slot 1) and adds a reference to the new one (slot 0).
template <std::size_t Offset>
void Assign_Member_Reference(std::uint8_t* self, void* object) {
    using Method = void (*)(void*);
    auto& current = *reinterpret_cast<void**>(self + Offset);
    if (current == object) return;
    if (current != nullptr) (*static_cast<Method**>(current))[1](current);
    current = object;
    if (object != nullptr) (*static_cast<Method**>(object))[0](object);
}

// MSVC std::string layout, for accessors on game-owned strings.
struct GameString {
    union {
        char Buffer[16];
        char* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
    const char* c_str() const { return Capacity >= 16 ? Pointer : Buffer; }
};
static_assert(sizeof(GameString) == 0x20);

// Text of element index of the std::vector<std::string> at VectorOffset in
// the record held at +0x80; null when there is no record, the index is out
// of range or the string is empty.
template <std::size_t VectorOffset>
const char* String_Element_Or_Null(const std::uint8_t* self, std::uint32_t index) {
    const auto* record = *reinterpret_cast<const std::uint8_t* const*>(self + 0x80);
    if (record == nullptr) return nullptr;
    const auto* first = *reinterpret_cast<const GameString* const*>(record + VectorOffset);
    const auto* last = *reinterpret_cast<const GameString* const*>(record + VectorOffset + 8);
    if (index >= static_cast<std::uint64_t>(last - first)) return nullptr;
    if (first[index].Size == 0) return nullptr;
    return first[index].c_str();
}

// Text of the std::string at StringOffset in the record held at +0x80; null
// when there is no record or the string is empty.
template <std::size_t StringOffset>
const char* String_Field_Or_Null(const std::uint8_t* self) {
    const auto* record = *reinterpret_cast<const std::uint8_t* const*>(self + 0x80);
    if (record == nullptr) return nullptr;
    const auto* text = reinterpret_cast<const GameString*>(record + StringOffset);
    if (text->Size == 0) return nullptr;
    return text->c_str();
}

// At-exit destructor of a global DynamicVectorClass<T> with trivial T
// (VectorField = address of its element pointer): frees the array (HeapFree
// when the allocation flag is set, else operator delete), keeps only the
// flag and clears the pointer and count.
template <std::uintptr_t VectorField>
void Destroy_Global_Dynamic_Vector() {
    auto* vector = reimpl::at<DynamicVectorClass<void*>>(VectorField - 8);
    if (vector->Vector == nullptr) return;
    if (vector->IsAllocated != 0) {
        HeapFree(GetProcessHeap(), 0, vector->Vector);
    } else {
        reimpl::call<void>(0x140769c94, vector->Vector);
    }
    vector->VectorMax = 0;
    vector->Vector = nullptr;
    vector->ActiveCount = 0;
}

// std::_Destroy_range over elements of Stride bytes whose only member with
// a destructor sits at MemberOffset.
template <std::size_t MemberOffset, std::uintptr_t MemberDestructor, std::size_t Stride>
void Destroy_Range_Member(void* /*allocator*/, std::uint8_t* first, std::uint8_t* last) {
    for (; first != last; first += Stride) Call_Storage_Destructor<MemberDestructor>(first + MemberOffset);
}

// Pointer stored for one of three ids (+0x2464, +0x2608, +0x27a8; -1 never
// matches), or null.
template <std::size_t Value1, std::size_t Value2, std::size_t Value3>
void* Value_For_Id_Of_Three(const std::uint8_t* self, std::int32_t id) {
    if (id == -1) return nullptr;
    if (id == *reinterpret_cast<const std::int32_t*>(self + 0x2464)) return *reinterpret_cast<void* const*>(self + Value1);
    if (id == *reinterpret_cast<const std::int32_t*>(self + 0x2608)) return *reinterpret_cast<void* const*>(self + Value2);
    if (id == *reinterpret_cast<const std::int32_t*>(self + 0x27a8)) return *reinterpret_cast<void* const*>(self + Value3);
    return nullptr;
}

// Element (0x20 bytes) of one of 13 inline lists of 0x18-byte headers
// {elements, count} at ListsOffset, or a shared default element.
template <std::size_t ListsOffset>
void* List_Element_Or_Default(std::uint8_t* self, std::uint32_t list, std::int32_t index) {
    if (list <= 0xc && index >= 0) {
        auto* header = self + ListsOffset + static_cast<std::int64_t>(static_cast<std::int32_t>(list)) * 0x18;
        if (index < *reinterpret_cast<std::int32_t*>(header + 8)) {
            return *reinterpret_cast<std::uint8_t**>(header) + static_cast<std::int64_t>(index) * 0x20;
        }
    }
    return engine::ui::Empty_Gameplay_Texture_Name();
}

// Two floats scaled by a third when a flag bit is set, else (0, 0); written
// to the caller's result.
template <std::size_t FlagOffset, std::uint8_t Mask, std::size_t XOffset, std::size_t ScaleOffset>
float* Scaled_Pair_If_Flag(const std::uint8_t* self, float* result) {
    if ((self[FlagOffset] & Mask) == 0) {
        *reinterpret_cast<std::uint64_t*>(result) = 0;
        return result;
    }
    const float scale = *reinterpret_cast<const float*>(self + ScaleOffset);
    result[1] = *reinterpret_cast<const float*>(self + XOffset + 4) * scale;
    result[0] = *reinterpret_cast<const float*>(self + XOffset) * scale;
    return result;
}

// Returns a copy (CopyConstruct(result, field)) of the member at Offset.
template <std::size_t Offset, std::uintptr_t CopyConstruct>
void* Return_Member_Copy(std::uint8_t* self, void* result) {
    if constexpr(CopyConstruct==0x14001e680) leaf::Copy_String_Construct(result,self+Offset);
    else reimpl::call<void*>(CopyConstruct, result, self + Offset);
    return result;
}

// Element of a pointer array (ArrayOffset, count at ArrayOffset + 8) or
// null for an index out of range.
template <std::size_t ArrayOffset>
void* Pointer_Element_Or_Null(const std::uint8_t* self, std::int32_t index) {
    if (index < 0 || index >= *reinterpret_cast<const std::int32_t*>(self + ArrayOffset + 8)) return nullptr;
    return (*reinterpret_cast<void* const* const*>(self + ArrayOffset))[index];
}

// Element of a float array (ArrayOffset, count at ArrayOffset + 8), or the
// constant at Default for an index out of range.
template <std::size_t ArrayOffset, std::uintptr_t Default>
float Float_Element_Or_Default(const std::uint8_t* self, std::int32_t index) {
    if (index < 0 || index >= *reinterpret_cast<const std::int32_t*>(self + ArrayOffset + 8)) {
        if constexpr (Default == 0x1407ffaf8)
            return ::engine::constants::Scalar_One;
        else
            return *reimpl::at<float>(Default);
    }
    return (*reinterpret_cast<const float* const*>(self + ArrayOffset))[index];
}

// object->First->Second, null when either link is null (self unused).
template <std::size_t First, std::size_t Second>
void* Field_Of_Field_Or_Null(const void* /*self*/, const std::uint8_t* object) {
    if (object == nullptr) return nullptr;
    const auto* inner = *reinterpret_cast<const std::uint8_t* const*>(object + First);
    if (inner == nullptr) return nullptr;
    return *reinterpret_cast<void* const*>(inner + Second);
}

// Count of one of 13 inline lists (header {elements, count} of 0x18 bytes,
// count at CountOffset), 0 for a list number out of range.
template <std::size_t CountOffset>
std::int32_t List_Count_Or_Zero(const std::uint8_t* self, std::uint32_t list) {
    if (list > 0xc) return 0;
    return *reinterpret_cast<const std::int32_t*>(self + CountOffset +
                                                  static_cast<std::int64_t>(static_cast<std::int32_t>(list)) * 0x18);
}

// Forwards a float setting to the record held at +0x80, if any:
// Target(record, this, value).
template <std::uintptr_t Target>
void Forward_Float_To_Record(std::uint8_t* self, float value) {
    void* record = *reinterpret_cast<void**>(self + 0x80);
    if (record != nullptr) reimpl::call<void>(Target, record, self, value);
}

// Forwards (a, b, c) to virtual slot Slot of the object held in Global.
template <std::uintptr_t Global, std::size_t Slot>
std::uint64_t Forward_To_Global_Slot(std::uint32_t a, std::uint64_t b, std::uint32_t c) {
    using Method = std::uint64_t (*)(void*, std::uint32_t, std::uint64_t, std::uint32_t);
    void* object = *reimpl::at<void*>(Global);
    return (*static_cast<Method**>(object))[Slot](object, a, b, c);
}

// Setter of a one-bit flag (bit Bit of the byte at Offset).
template <std::size_t Offset, unsigned Bit>
void Set_Bit_Flag(std::uint8_t* self, std::uint8_t value) {
    self[Offset] = static_cast<std::uint8_t>((self[Offset] & ~(1u << Bit)) | static_cast<std::uint8_t>(value << Bit));
}

// Dynamic initializer of a global float: Numerator / Denominator.
template <std::uintptr_t Global, std::uintptr_t Numerator, std::uintptr_t Denominator>
void Initialize_Global_Quotient() {
    *reimpl::at<float>(Global) = *reimpl::at<float>(Numerator) / *reimpl::at<float>(Denominator);
}

// Sort predicate: a's 32-bit field at Offset is greater than b's.
template <std::size_t Offset>
bool Field_Greater(const std::uint8_t* a, const std::uint8_t* b) {
    return *reinterpret_cast<const std::int32_t*>(a + Offset) > *reinterpret_cast<const std::int32_t*>(b + Offset);
}


// First(this, b, c, d) (arguments passed through), then Second(this).
template <std::uintptr_t First, std::uintptr_t Second>
void* Call_Then_Call(void* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    reimpl::call<void>(First, self, b, c, d);
    return reimpl::call<void*>(Second, self);
}

// SteamFriends() (context of SteamInternal_ContextInit, steam_api64 import
// 0x1407fdc70, interface pointer at +0x10), virtual slot Slot with a
// literal argument (ActivateGameOverlay-style calls).
template <std::size_t Slot, std::uintptr_t Text>
void Steam_Friends_Call() {
    using ContextInit = std::uint8_t* (*)(void*);
    using Method = void (*)(void*, const char*);
    auto* context = engine::steam::Context_Call<ContextInit>();
    void* friends = *reinterpret_cast<void**>(context + 0x10);
    (*static_cast<Method**>(friends))[Slot](friends, reimpl::at<const char>(Text));
}

// Frees a game-owned std::string's heap buffer and leaves it empty (the
// inlined ~basic_string / _Tidy_deallocate).
inline void Tidy_Game_String(GameString* text) {
    if (text->Capacity >= 16) Deallocate<1>(nullptr, text->Pointer, text->Capacity + 1);
    text->Size = 0;
    text->Capacity = 0xf;
    text->Buffer[0] = 0;
}

// std::vector<T*>::_Tidy where each element is released through the
// interface at SubobjectOffset (its virtual slot 1).
template <std::size_t SubobjectOffset>
void Tidy_Pointer_Vector_Releasing(std::uint8_t*** vector) {
    using Release = void (*)(void*);
    if (vector[0] == nullptr) return;
    for (std::uint8_t** element = vector[0]; element != vector[1]; ++element) {
        if (*element == nullptr) continue;
        void* face = *element + SubobjectOffset;
        (*static_cast<Release**>(face))[1](face);
    }
    const std::uint64_t count = static_cast<std::uint64_t>(vector[2] - vector[0]);
    Deallocate<8>(nullptr, vector[0], count);
    vector[0] = nullptr;
    vector[1] = nullptr;
    vector[2] = nullptr;
}

// std::list<T>::_Free_non_head for T holding a std::string at StringOffset
// in the node (NodeSize bytes): unlinks the ring and frees every node.
template <std::size_t StringOffset, std::size_t NodeSize>
void Free_List_Nodes_With_String(void* /*allocator*/, void** head) {
    if constexpr(StringOffset==0x10 && NodeSize==0x38) {
        foundation::Free_String_List38(nullptr,head); return;
    } else {
    *static_cast<void**>(head[1]) = nullptr;
    for (auto* node = static_cast<std::uint8_t*>(head[0]); node != nullptr;) {
        auto* next = *reinterpret_cast<std::uint8_t**>(node);
        Tidy_Game_String(reinterpret_cast<GameString*>(node + StringOffset));
        Game_Delete(node, NodeSize);
        node = next;
    }
    }
}

// Scalar deleting destructor of a class with a second vtable at +8 whose
// own destructor only destroys a std::string member, then the base class.
template <std::uintptr_t VTable, std::uintptr_t SecondVTable, std::size_t StringOffset, std::uintptr_t BaseDestructor,
          std::size_t Size>
void* Scalar_Deleting_Destructor_Two_VTables_String(std::uint8_t* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(self + 8, SecondVTable);
    Tidy_Game_String(reinterpret_cast<GameString*>(self + StringOffset));
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Creates an object (Size bytes, Constructor), initializes it with
// Initialize(object, b, c) and on success hands it to Assign(c, object);
// on failure destroys it (virtual slot 2, flags 1). Returns success.
template <std::size_t Size, std::uintptr_t Constructor, std::uintptr_t Initialize, std::uintptr_t Assign>
bool Create_Initialize_Assign(void* /*unused*/, std::uint64_t b, std::uint64_t c) {
    using Destroy = void* (*)(void*, std::uint32_t);
    void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{Size});
    void* object = memory == nullptr ? nullptr : reimpl::call<void*>(Constructor, memory);
    if (reimpl::call<bool>(Initialize, object, b, c)) {
        reimpl::call<void>(Assign, c, object);
        return true;
    }
    if (object != nullptr) (*static_cast<Destroy**>(object))[2](object, 1);
    return false;
}

// Under the table lock (0x140a7e2a0): the 32-bit field at FieldOffset of
// the first entry (0x28 bytes each; array 0x140a15350, count 0x140a15358)
// whose key matches (0x140202490), else 0.
template <std::size_t FieldOffset>
std::int32_t Locked_Table_Field(const void* key) {
    static_assert(FieldOffset>=8 && FieldOffset<=0x20 && FieldOffset%4==0);
    return net::Primary_Network_Statistics().Field(key,(FieldOffset-8)/4);
}

// Adds a reference-counted object (AddRef, virtual slot 0) to the
// DynamicVectorClass<T*> at VectorOffset, growing it by max(capacity / 10,
// 10) when full (Resize 0x1401399c0). Null is ignored.
template <std::size_t VectorOffset>
void Add_Reference_To_Vector(std::uint8_t* self, void* object) {
    using AddRef = void (*)(void*);
    if (object == nullptr) return;
    (*static_cast<AddRef**>(object))[0](object);
    auto* vector = reinterpret_cast<DynamicVectorClass<void*>*>(self + VectorOffset);
    const std::int32_t capacity = vector->VectorMax;
    if (vector->ActiveCount >= capacity) {
        std::int32_t grow = capacity / 10;
        if (grow < 10) grow = 10;
        leaf::Resize_Reference_Vector_BV(vector, static_cast<std::uint32_t>(capacity + grow), false, true);
    }
    vector->Vector[vector->ActiveCount] = object;
    ++vector->ActiveCount;
}

// Whether other is a Kind (virtual slot 4 returns its type descriptor; the
// chain of parents is linked at +8) whose pointer field at Offset equals
// this one's. other is referenced (slot 0) and released (slot 1) around the
// comparison.
template <std::uintptr_t Kind, std::size_t Offset>
bool Field_Equal_If_Kind_Of(const std::uint8_t* self, std::uint8_t* other) {
    using Method = void (*)(void*);
    using TypeOf = const std::uint8_t* (*)(void*);
    if (other == nullptr) return false;
    const auto* type = (*reinterpret_cast<TypeOf**>(other))[4](other);
    const auto* kind = reimpl::at<std::uint8_t>(Kind);
    while (type != nullptr && type != kind) type = *reinterpret_cast<const std::uint8_t* const*>(type + 8);
    if (type == nullptr) return false;
    (*reinterpret_cast<Method**>(other))[0](other);
    const bool same = *reinterpret_cast<void* const*>(other + Offset) == *reinterpret_cast<void* const*>(self + Offset);
    (*reinterpret_cast<Method**>(other))[1](other);
    return same;
}

// Converts a wide string to the ANSI code page into a buffer of `size`
// bytes (always terminated): S_OK, E_FAIL when the conversion fails,
// E_INVALIDARG for a null buffer or string or a size below 1.
inline std::int32_t Wide_To_Ansi(char* buffer, const wchar_t* text, std::int32_t size) {
    if (buffer == nullptr || text == nullptr || size < 1) return static_cast<std::int32_t>(0x80070057);
    const int result = WideCharToMultiByte(CP_ACP, 0, text, -1, buffer, size, nullptr, nullptr);
    buffer[static_cast<std::int64_t>(size) - 1] = 0;
    return result == 0 ? static_cast<std::int32_t>(0x80004005) : 0;
}

// Calls Function(element, b, c) for every element of the std::vector<T*> at
// +0x78; returns 0.
template <std::uintptr_t Function>
std::int64_t For_Each_Element_0x78(std::uint8_t* self, std::uint64_t b, std::uint64_t c) {
    auto** vector = reinterpret_cast<void***>(self + 0x78);
    for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(vector[1] - vector[0]); ++i) {
        reimpl::call<void>(Function, vector[0][i], b, c);
    }
    return 0;
}

// Loads the animation bit set at Offset from a chunk: resizes it to
// bit_count bits, then reads its bytes (ChunkReaderClass::Read).
template <std::size_t Offset>
bool Read_Animation_Bits(std::uint8_t* self, ChunkReaderClass* reader, std::int32_t bit_count) {
    auto* bits = reinterpret_cast<AnimationBits*>(self + Offset);
    resize_animation_bits(bits, bit_count);
    void* data = animation_bits_data(bits);
    return reader->Read(data, animation_bits_bytes(bits), nullptr);
}

// Scalar deleting destructor: two vtables (the second at SecondOffset), one
// member destructor, then the base class.
template <std::uintptr_t VTable, std::size_t SecondOffset, std::uintptr_t SecondVTable, std::size_t MemberOffset,
          std::uintptr_t MemberDestructor, std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_Two_VTables_Member(std::uint8_t* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(self + SecondOffset, SecondVTable);
    Call_Storage_Destructor<MemberDestructor>(self + MemberOffset);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Scalar deleting destructor: two vtables (second at +8), clears a pointer
// at ClearOffset and, by ExtraBytes (0, 1 or 4), the field after it, then
// the base class 0x14048c8d0.
template <std::uintptr_t VTable, std::uintptr_t SecondVTable, std::size_t ClearOffset, std::size_t ExtraBytes,
          std::size_t Size>
void* Scalar_Deleting_Destructor_Two_VTables_Clear(std::uint8_t* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(self + 8, SecondVTable);
    *reinterpret_cast<void**>(self + ClearOffset) = nullptr;
    if constexpr (ExtraBytes == 4) *reinterpret_cast<std::uint32_t*>(self + ClearOffset + 8) = 0;
    if constexpr (ExtraBytes == 1) self[ClearOffset + 8] = 0;
    game::Destroy_Special_Ability(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Dynamic initializer of a global DynamicVectorClass<T> with a fixed
// HeapAlloc'd array of Capacity elements (Bytes bytes), done once (Guard);
// its at-exit destructor is registered every time.
template <std::uintptr_t Guard, std::uintptr_t VectorField, std::uint32_t Bytes, std::uint32_t Capacity,
          std::uintptr_t Destructor>
void Initialize_Global_Heap_Vector() {
    if (*reimpl::at<std::uint8_t>(Guard) == 0) {
        auto& data = *reimpl::at<void*>(VectorField);
        auto& count = *reimpl::at<std::int32_t>(VectorField + 8);
        auto& word = *reimpl::at<std::uint32_t>(VectorField + 0xc);
        data = nullptr;
        count = 0;
        word = 0x80000000u;
        data = HeapAlloc(GetProcessHeap(), 0, Bytes);
        const std::uint32_t value = (word & (0x80000000u | Capacity)) | Capacity;
        count = 0;
        *reimpl::at<std::uint8_t>(Guard) = 1;
        word = value;
    }
    Game_Atexit(Destructor);
}

// Scalar deleting destructor: own vtable, one member destructor, then the
// base class's vtable (trivial base destructor).
template <std::uintptr_t VTable, std::size_t MemberOffset, std::uintptr_t MemberDestructor, std::uintptr_t BaseVTable,
          std::size_t Size>
void* Scalar_Deleting_Destructor_VTable_Member_Base(std::uint8_t* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    Call_Storage_Destructor<MemberDestructor>(self + MemberOffset);
    reimpl::use_original_vtable(self, BaseVTable);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Pointer field of the one of two inline records (0xb8 bytes at +0x80, id
// at +0) with the given id, or null.
template <std::size_t FieldOffset>
void* Field_Of_Record_With_Id(std::uint8_t* self, std::int32_t id) {
    for (std::int32_t i = 0; i < 2; ++i) {
        std::uint8_t* record = self + 0x80 + static_cast<std::int64_t>(i) * 0xb8;
        if (*reinterpret_cast<std::int32_t*>(record) == id) {
            return *reinterpret_cast<void**>(record + FieldOffset);
        }
    }
    return nullptr;
}

// Releases every non-null object in [first, last) through the interface at
// SubobjectOffset (virtual slot 1).
template <std::size_t SubobjectOffset>
void Release_Range(void* /*allocator*/, std::uint8_t** first, std::uint8_t** last) {
    using Release = void (*)(void*);
    for (; first != last; ++first) {
        if (*first == nullptr) continue;
        void* face = *first + SubobjectOffset;
        (*static_cast<Release**>(face))[1](face);
    }
}

// Scalar deleting destructor: own vtable, Cleanup(this), base destructor.
template <std::uintptr_t VTable, std::uintptr_t Cleanup, std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_VTable_Call_Base(void* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    if constexpr (Cleanup == 0x1401d4900) engine::ime::Remove(self);
    else reimpl::call<void>(Cleanup, self);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Releases two held objects (through the given virtual slots) and nulls
// the pointers.
template <std::size_t Offset1, std::size_t Slot1, std::size_t Offset2, std::size_t Slot2>
void Release_Two_Members(std::uint8_t* self) {
    using Method = void (*)(void*);
    if (void* first = *reinterpret_cast<void**>(self + Offset1); first != nullptr) {
        (*static_cast<Method**>(first))[Slot1](first);
        *reinterpret_cast<void**>(self + Offset1) = nullptr;
    }
    if (void* second = *reinterpret_cast<void**>(self + Offset2); second != nullptr) {
        (*static_cast<Method**>(second))[Slot2](second);
        *reinterpret_cast<void**>(self + Offset2) = nullptr;
    }
}

// Copy constructor of a std::exception-derived class: std::exception's
// vtable (0x1407ff7f8), __std_exception_copy of the message data
// (0x14076af54), then the class's vtable.
template <std::uintptr_t VTable>
void* Copy_Construct_Exception(std::uint8_t* self, const std::uint8_t* source) {
    reimpl::use_original_vtable(self, 0x1407ff7f8);
    *reinterpret_cast<std::uint64_t*>(self + 8) = 0;
    *reinterpret_cast<std::uint64_t*>(self + 0x10) = 0;
    reimpl::call<void>(0x14076af54, source + 8, self + 8);
    reimpl::use_original_vtable(self, VTable);
    return self;
}

// Address of the block stored for one of three ids (+0x2464, +0x2608,
// +0x27a8; -1 never matches), or null.
template <std::size_t Block1, std::size_t Block2, std::size_t Block3>
void* Address_For_Id_Of_Three(std::uint8_t* self, std::int32_t id) {
    if (id == -1) return nullptr;
    if (id == *reinterpret_cast<std::int32_t*>(self + 0x2464)) return self + Block1;
    if (id == *reinterpret_cast<std::int32_t*>(self + 0x2608)) return self + Block2;
    if (id == *reinterpret_cast<std::int32_t*>(self + 0x27a8)) return self + Block3;
    return nullptr;
}

// First pointer of a 16-byte record of the array at ArrayOffset (count at
// ArrayOffset + 8), or null for an index out of range.
template <std::size_t ArrayOffset>
void* Pair_First_Or_Null(const std::uint8_t* self, std::int32_t index) {
    const std::int32_t count = *reinterpret_cast<const std::int32_t*>(self + ArrayOffset + 8);
    if (index < 0 || index >= count || count == 0) return nullptr;
    return (*reinterpret_cast<void* const* const*>(self + ArrayOffset))[static_cast<std::int64_t>(index) * 2];
}

// Constructor: base constructor (arguments passed through), then three
// vtables (primary and two secondary bases).
template <std::uintptr_t BaseConstructor, std::uintptr_t VTable, std::size_t Offset2, std::uintptr_t VTable2,
          std::size_t Offset3, std::uintptr_t VTable3>
void* Construct_Derived_Three_VTables(std::uint8_t* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    reimpl::call<void*>(BaseConstructor, self, b, c, d);
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(self + Offset2, VTable2);
    reimpl::use_original_vtable(self + Offset3, VTable3);
    return self;
}

// Copies six 32-bit fields starting at Offset to the caller's buffer.
template <std::size_t Offset>
void Copy_Six_Ints(const std::uint8_t* self, std::uint32_t* out) {
    for (int i = 0; i < 6; ++i) out[i] = reinterpret_cast<const std::uint32_t*>(self + Offset)[i];
}

// Stores a 4-float value (color) into two globals.
template <std::uintptr_t First, std::uintptr_t Second>
void Set_Two_Global_Float4(const float* value) {
    if constexpr ((First == 0x140a12b70 && Second == 0x140a701e0) ||
                  (First == 0x140a12b80 && Second == 0x140a700a8)) {
        float* first;
        if constexpr (First == 0x140a12b70) first = engine::graphics::Fog_Texture_U_Storage();
        else first = engine::graphics::Fog_Texture_V_Storage();
        float* second = engine::graphics::Lighting_Field<float, Second>();
        // Match the original interleaved source loads/CPU stores, then use
        // those same four loaded values for the rendering-side stores.
        const float x = value[0]; first[0] = x;
        const float y = value[1]; first[1] = y;
        const float z = value[2]; first[2] = z;
        const float w = value[3]; first[3] = w;
        second[3] = w;
        second[0] = x;
        second[1] = y;
        second[2] = z;
    } else {
        float* first = reimpl::at<float>(First);
        float* second = []{if constexpr(Second>=0x140a70058 && Second<0x140a70560)return engine::graphics::Lighting_Field<float,Second>();else return reimpl::at<float>(Second);}();
        first[0] = value[0];
        first[1] = value[1];
        first[2] = value[2];
        first[3] = value[3];
        second[3] = value[3];
        second[0] = value[0];
        second[1] = value[1];
        second[2] = value[2];
    }
}

// Dynamic initializer of a global std::string from a global C string
// (assign 0x140022730), and its at-exit destructor.
template <std::uintptr_t Global, std::uintptr_t Source, std::uintptr_t Destructor>
void Initialize_Global_String_From_Pointer() {
    const char* text = *reimpl::at<const char*>(Source);
    std::uint64_t length = 0;
    while (text[length] != 0) ++length;
    static_cast<void*>(leaf::Assign_String_TA(reimpl::at<void>(Global), text, length));
    Game_Atexit(Destructor);
}

// Dynamic initializer of a global std::list: its sentinel node (0x18
// bytes, linked to itself), and its at-exit destructor.
template <std::uintptr_t HeadField, std::uintptr_t Destructor>
void Initialize_Global_List_Head() {
    auto** head = static_cast<void**>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x18}));
    head[0] = head;
    head[1] = head;
    *reimpl::at<void*>(HeadField) = head;
    Game_Atexit(Destructor);
}

// Float field of a model slot record (see Model_Slot_Field).
template <std::size_t FieldOffset>
float Model_Slot_Float(const std::uint8_t* self, std::int32_t index) {
    if (index < 0) index = *reinterpret_cast<const std::int32_t*>(self + 0xa0);
    const auto* records = *reinterpret_cast<const std::uint8_t* const*>(self + 0x90);
    return *reinterpret_cast<const float*>(records + static_cast<std::int64_t>(index) * 0x198 + FieldOffset);
}

// The same, multiplied by the constant at Scale.
template <std::size_t FieldOffset, std::uintptr_t Scale>
float Model_Slot_Float_Scaled(const std::uint8_t* self, std::int32_t index) {
    return Model_Slot_Float<FieldOffset>(self, index) * *reimpl::at<float>(Scale);
}

// First(field at FieldOffset, b, c, d) (arguments passed through), then
// Second(this).
template <std::size_t FieldOffset, std::uintptr_t First, std::uintptr_t Second>
std::uint64_t Call_Field_Then_Self(std::uint8_t* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    reimpl::call<void>(First, *reinterpret_cast<void**>(self + FieldOffset), b, c, d);
    return reimpl::call<std::uint64_t>(Second, self);
}

// Dynamic initializer: Initialize(&Global, Value, Pointer), and the at-exit
// destructor.
template <std::uintptr_t Global, std::uintptr_t Initialize, std::int32_t Value, std::uintptr_t Pointer,
          std::uintptr_t Destructor>
void Initialize_Global_With_Int_And_Pointer() {
    reimpl::call<void*>(Initialize, reimpl::at<void>(Global), Value, reimpl::at<void>(Pointer));
    Game_Atexit(Destructor);
}

// Float from the record held at +0x80 (Target(record, this)), 0 without a
// record.
template <std::uintptr_t Target>
float Float_From_Record(std::uint8_t* self) {
    void* record = *reinterpret_cast<void**>(self + 0x80);
    if (record == nullptr) return 0.0f;
    return reimpl::call<float>(Target, record, self);
}

// Dynamic initializer of a global critical section (with spin count), and
// its at-exit destructor.
template <std::uintptr_t Global, std::uint32_t SpinCount, std::uintptr_t Destructor>
void Initialize_Global_Critical_Section() {
    InitializeCriticalSectionAndSpinCount(reimpl::at<CRITICAL_SECTION>(Global), SpinCount);
    Game_Atexit(Destructor);
}

// other's object at +0x68: virtual slot Slot(object, this's +8, this + 0x18,
// Constant).
template <std::size_t Slot, std::uint32_t Constant>
std::uint64_t Forward_To_Other_Slot_Const(std::uint8_t* self, std::uint8_t* other) {
    using Method = std::uint64_t (*)(void*, void*, void*, std::uint32_t);
    void* target = *reinterpret_cast<void**>(other + 0x68);
    return (*static_cast<Method**>(target))[Slot](target, *reinterpret_cast<void**>(self + 8), self + 0x18, Constant);
}

// other's object at +0x68: virtual slot Slot(object, this's +8, &Global).
template <std::size_t Slot, std::uintptr_t Global>
std::uint64_t Forward_To_Other_Slot_Global(std::uint8_t* self, std::uint8_t* other) {
    using Method = std::uint64_t (*)(void*, void*, void*);
    void* target = *reinterpret_cast<void**>(other + 0x68);
    return (*static_cast<Method**>(target))[Slot](target, *reinterpret_cast<void**>(self + 8), []{if constexpr(Global>=0x140a70058 && Global<0x140a70560)return engine::graphics::Lighting_Field<void,Global>();else return reimpl::at<void>(Global);}());
}

// Copies three 32-bit values into the fields at Offset.
template <std::size_t Offset>
void Set_Three_Ints(std::uint8_t* self, const std::uint32_t* value) {
    auto* field = reinterpret_cast<std::uint32_t*>(self + Offset);
    field[0] = value[0];
    field[1] = value[1];
    field[2] = value[2];
}

// 32-bit field of an object, 0 for null.
template <std::size_t Offset>
std::int32_t Field_Or_Zero(const std::uint8_t* object) {
    return object == nullptr ? 0 : *reinterpret_cast<const std::int32_t*>(object + Offset);
}

// 32-bit field of the object held at MemberOffset, 0 without one.
template <std::size_t MemberOffset, std::size_t FieldOffset>
std::int32_t Field_Of_Member_Or_Zero(const std::uint8_t* self) {
    const auto* member = *reinterpret_cast<const std::uint8_t* const*>(self + MemberOffset);
    return member == nullptr ? 0 : *reinterpret_cast<const std::int32_t*>(member + FieldOffset);
}

// Target(a, b, this + Offset).
template <std::size_t Offset, std::uintptr_t Target>
std::uint64_t Forward_With_Own_Field(std::uint8_t* self, std::uint64_t a, std::uint64_t b) {
    return reimpl::call<std::uint64_t>(Target, a, b, self + Offset);
}

// Text of the std::string at Offset.
template <std::size_t Offset>
const char* String_Text(const std::uint8_t* self) {
    return reinterpret_cast<const GameString*>(self + Offset)->c_str();
}

// When the global flag is set: Field = Value, flag cleared.
template <std::uintptr_t Flag, std::uintptr_t Field, std::int32_t Value>
void Reset_Global_If_Set() {
    if (*reimpl::at<std::uint8_t>(Flag) == 0) return;
    *reimpl::at<std::int32_t>(Field) = Value;
    *reimpl::at<std::uint8_t>(Flag) = 0;
}

// Target(&Global, a, flag).
template <std::uintptr_t Global, std::uintptr_t Target>
std::uint64_t Forward_With_Global_First(void* a, bool flag) {
    return reimpl::call<std::uint64_t>(Target, reimpl::at<void>(Global), a, flag);
}

// Element of the pointer array held at Offset (no bounds check).
template <std::size_t Offset>
void* Array_Element(const std::uint8_t* self, std::int32_t index) {
    return (*reinterpret_cast<void* const* const*>(self + Offset))[index];
}

// Target(Global) when the global pointer is set.
template <std::uintptr_t Global, std::uintptr_t Target>
void Call_With_Global_If_Set() {
    void* value = *reimpl::at<void*>(Global);
    if (value != nullptr) reimpl::call<void>(Target, value);
}

// Sort predicate: a's 32-bit field at Offset is less than b's.
template <std::size_t Offset>
bool Field_Less(const std::uint8_t* a, const std::uint8_t* b) {
    return *reinterpret_cast<const std::int32_t*>(a + Offset) < *reinterpret_cast<const std::int32_t*>(b + Offset);
}

// std::_Destroy_range over elements of Stride bytes holding two std::string
// members (destroyed at OffsetA, then OffsetB).
template <std::size_t OffsetA, std::size_t OffsetB, std::size_t Stride>
void Destroy_Range_Two_Strings(std::uint8_t* first, std::uint8_t* last) {
    for (; first != last; first += Stride) {
        Tidy_Game_String(reinterpret_cast<GameString*>(first + OffsetA));
        Tidy_Game_String(reinterpret_cast<GameString*>(first + OffsetB));
    }
}

// std::vector<T>::_Tidy for T whose only member with a destructor sits at
// MemberOffset (sizeof(T) == ElementSize).
template <std::size_t MemberOffset, std::uintptr_t MemberDestructor, std::size_t ElementSize>
void Tidy_Vector_Member_Destroying(std::uint8_t** vector) {
    if (vector[0] == nullptr) return;
    for (std::uint8_t* element = vector[0]; element != vector[1]; element += ElementSize) {
        Call_Storage_Destructor<MemberDestructor>(element + MemberOffset);
    }
    const std::uint64_t count = static_cast<std::uint64_t>(vector[2] - vector[0]) / ElementSize;
    Deallocate<ElementSize>(nullptr, vector[0], count);
    vector[0] = nullptr;
    vector[1] = nullptr;
    vector[2] = nullptr;
}

// For the entries First..Last-1 of a table of 32-byte names (Table is the
// address of entry 0): dialog manager 0x140a78510, call 0x1401c24e0 with
// the dialog id in IdGlobal, the name as a std::string and three true flags.
template <std::int32_t First, std::int32_t Last, std::uintptr_t Table, std::uintptr_t IdGlobal>
void Register_Dialog_Table_Names() {
    for (std::int32_t i = First; i < Last; ++i) {
        const char* text = reimpl::at<const char>(Table) + static_cast<std::int64_t>(i) * 32;
        GameString name{};
        name.Size = 0;
        name.Capacity = 0xf;
        std::uint64_t length = 0;
        while (text[length] != 0) ++length;
        static_cast<void*>(leaf::Assign_String_TA(&name, text, length));
        leaf::Dispatch_Gadget_Flag28_BS(engine::ui::Primary_GUI_Manager(), *reimpl::at<std::int32_t>(IdGlobal), reinterpret_cast<const std::string*>(&name), true,
                           true, true);
        Tidy_Game_String(&name);
    }
}

// std::_Tree::clear: frees every node (Erase(tree, tree, right subtree),
// then along the left; NodeSize bytes each), relinks the sentinel to
// itself and zeroes the size.
template <std::uintptr_t Erase, std::size_t NodeSize>
void Clear_Tree(void** self) {
    auto* head = static_cast<TreeNodeLayout*>(self[0]);
    for (TreeNodeLayout* node = head->Parent; node->IsNil == 0;) {
        reimpl::call<void>(Erase, self, self, node->Right);
        TreeNodeLayout* left = node->Left;
        Game_Delete(node, NodeSize);
        node = left;
    }
    head->Parent = head;
    head->Left = head;
    head->Right = head;
    self[1] = nullptr;
}

// std::vector<T>::clear: destroys every element (Stride bytes each).
template <std::uintptr_t ElementDestructor, std::size_t Stride>
void Clear_Vector_Destroying(std::uint8_t** vector) {
    for (std::uint8_t* element = vector[0]; element != vector[1]; element += Stride) {
        Call_Storage_Destructor<ElementDestructor>(element);
    }
    vector[1] = vector[0];
}

// Destructor of a record holding a std::string at +0 and a member with a
// destructor at MemberOffset (destroyed first).
template <std::size_t MemberOffset, std::uintptr_t MemberDestructor>
void Destroy_String_And_Member(std::uint8_t* self) {
    Call_Storage_Destructor<MemberDestructor>(self + MemberOffset);
    Tidy_Game_String(reinterpret_cast<GameString*>(self));
}

// Destructor whose only work is the std::string member at Offset.
template <std::size_t Offset>
void Destroy_String_Member(std::uint8_t* self) {
    if constexpr(Offset==8) { foundation::Destroy_Value_String8(self); return; } else {
    Tidy_Game_String(reinterpret_cast<GameString*>(self + Offset));
    }
}

// Value (+0x48) of the first 0x50-byte record of the std::vector at
// VectorOffset whose key (+0x40) matches, or null.
template <std::size_t VectorOffset>
void* Find_Record_Value(const std::uint8_t* self, const void* key) {
    const auto* first = *reinterpret_cast<const std::uint8_t* const*>(self + VectorOffset);
    const auto* last = *reinterpret_cast<const std::uint8_t* const*>(self + VectorOffset + 8);
    const auto count = static_cast<std::uint64_t>((last - first) / 0x50);
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto* record = first + static_cast<std::uint64_t>(i) * 0x50;
        if (*reinterpret_cast<const void* const*>(record + 0x40) == key) {
            return *reinterpret_cast<void* const*>(record + 0x48);
        }
    }
    return nullptr;
}

// Dialog_Control_Action with a pointer argument for the action.
template <std::uintptr_t Action>
void Dialog_Control_Action_Pointer(std::uint8_t* self, std::int32_t dialog_id, const std::string* name, void* value) {
    if constexpr(Action==0x1401e9610) {
        engine::ui::Select_Named_Combobox_Text(self,static_cast<std::uint32_t>(dialog_id),name,value);
    } else if constexpr(Action==0x1401d1270) {
        engine::ui::Select_Named_Listbox_Text(self,static_cast<std::uint32_t>(dialog_id),name,value);
    } else {
    struct ListNode {
        ListNode* Next;
        ListNode* Prev;
        std::uint8_t* Dialog;
    };
    if (*reinterpret_cast<std::uint64_t*>(self + 0x98) == 0) return;
    auto* head = *reinterpret_cast<ListNode**>(self + 0x90);
    std::uint8_t* dialog = nullptr;
    for (ListNode* node = head->Next; node != head; node = node->Next) {
        if (node->Dialog[0xe0] == 0 && *reinterpret_cast<std::int32_t*>(node->Dialog) == dialog_id) {
            dialog = node->Dialog;
            break;
        }
    }
    if (dialog == nullptr) return;
    void* control = static_cast<void*>(leaf::Find_Entry_By_Name(dialog, name));
    if (control != nullptr) reimpl::call<void>(Action, control, value);
    }
}

// Dialog_Control_Action with a bool argument for the action.
template <std::uintptr_t Action>
void Dialog_Control_Action_Flag(std::uint8_t* self, std::int32_t dialog_id, const std::string* name, bool value) {
    if constexpr(Action==0x1401e74a0)engine::ui::Set_Named_Editbox_Filename(self,static_cast<std::uint32_t>(dialog_id),name,std::bit_cast<std::uint8_t>(value));
    else if constexpr(Action==0x1401e73c0)engine::ui::Set_Named_Editbox_Scrolling(self,static_cast<std::uint32_t>(dialog_id),name,std::bit_cast<std::uint8_t>(value));
    else if constexpr(Action==0x1401d11d0)engine::ui::Set_Named_Control_Active(self,dialog_id,name,value);
    else if constexpr(Action==0x1401cdd60)engine::ui::Clear_Named_Listbox_Rows(self,static_cast<std::uint32_t>(dialog_id),name,static_cast<std::uint8_t>(value));
    else Dialog_Control_Action_Pointer<Action>(self, dialog_id, name, reinterpret_cast<void*>(static_cast<std::uintptr_t>(value)));
}

// Copy_Six_Ints that returns the caller's buffer.
template <std::size_t Offset>
std::uint32_t* Copy_Six_Ints_Return(const std::uint8_t* self, std::uint32_t* out) {
    Copy_Six_Ints<Offset>(self, out);
    return out;
}

// Deletes an object (Destructor, then Size bytes) unless null.
template <std::uintptr_t Destructor, std::size_t Size>
void Delete_Object(void* /*self*/, void* object) {
    if (object == nullptr) return;
    Call_Storage_Destructor<Destructor>(object);
    Game_Delete(object, Size);
}

// First(this, b, c, d) (arguments passed through), then Second(this, b).
template <std::uintptr_t First, std::uintptr_t Second>
std::uint64_t Call_Both_With_Argument(void* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    if constexpr (First == 0x1401d4060)
        leaf::Register_UI_Object(self);
    else
        reimpl::call<void>(First, self, b, c, d);
    return reimpl::call<std::uint64_t>(Second, self, b);
}

// For index -1..7: the first (index -1) or second float of the pair held
// at Offset; otherwise the constant at 0x1407ffaf8.
template <std::size_t Offset>
float Float_Pair_Select(const std::uint8_t* self, std::int32_t index) {
    if (static_cast<std::uint32_t>(index) + 1u > 8) return ::engine::constants::Scalar_One;
    const auto* pair = *reinterpret_cast<const float* const*>(self + Offset);
    return index == -1 ? pair[0] : pair[1];
}

// Target(this, EventId, 0, object, &value) when object is not null.
template <std::int32_t EventId, std::uintptr_t Target>
void Forward_Event_With_Int(void* self, void* object, std::int32_t value) {
    if (object == nullptr) return;
    reimpl::call<void>(Target, self, EventId, 0, object, &value);
}

// operator= of the string member at Offset (Assign(ptr, count); Small is the
// small-buffer capacity: 16 for std::string, 8 for std::wstring).
template <std::size_t Offset, std::uintptr_t Assign, std::uint64_t Small>
void* Assign_String_Member(std::uint8_t* self, const std::uint8_t* source) {
    std::uint8_t* target = self + Offset;
    if (target == source) return target;
    const void* text = *reinterpret_cast<const std::uint64_t*>(source + 0x18) >= Small
                           ? *reinterpret_cast<const void* const*>(source)
                           : source;
    if constexpr(Assign==0x140022730) return leaf::Assign_String_TA(target,static_cast<const char*>(text),*reinterpret_cast<const std::uint64_t*>(source+0x10));
    else return reimpl::call<void*>(Assign, target, text, *reinterpret_cast<const std::uint64_t*>(source + 0x10));
}

// Lazily built lookup tables (flag 0x140a7e3b0, builder 0x140231e70): entry
// index (12 bytes each) of Table.
template <std::uintptr_t Table>
void* Lookup_Table_Entry(std::uint8_t index) {
    return engine::graphics::Direction_Sample(engine::graphics::Direction_Table_Kind<Table>(),index);
}

// The same tables: Target(value, Table) after making sure they exist.
template <std::uintptr_t Table, std::uintptr_t Target>
std::uint64_t Lookup_Table_Forward(void* value) {
    static_assert(Target==0x140231de0);
    return engine::graphics::Encode_Direction(engine::graphics::Direction_Table_Kind<Table>(),static_cast<float*>(value));
}

// The global float, or 0 while 0x1402cd0c0(0x140b27a10) reports 1.
template <std::uintptr_t Global>
float Float_Global_Unless_Paused() {
    if (static_cast<std::uint8_t>(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) == 1) return 0.0f;
    return *reimpl::at<float>(Global);
}

// std::vector<T>::size() for sizeof(T) == ElementSize (not a power of two).
template <std::size_t FirstOffset, std::size_t ElementSize>
std::int64_t Vector_Size_Divided(const std::uint8_t* self) {
    const auto first = *reinterpret_cast<const std::int64_t*>(self + FirstOffset);
    const auto last = *reinterpret_cast<const std::int64_t*>(self + FirstOffset + 8);
    return (last - first) / static_cast<std::int64_t>(ElementSize);
}

// (int)(global frame rate (0x140b0a340) * field of the record returned by
// 0x1404b0500 for this's +0x28 +0x28 object).
template <std::size_t FieldOffset>
std::int32_t Scaled_Global_Field(const std::uint8_t* self) {
    const auto* owner = *reinterpret_cast<const std::uint8_t* const*>(self + 0x28);
    auto* record = static_cast<std::uint8_t*>(leaf::Get_Adjustment_KZ(*reinterpret_cast<void* const*>(owner + 0x28)));
    const float rate = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    return static_cast<std::int32_t>(rate * *reinterpret_cast<float*>(record + FieldOffset));
}

// 1-based element of a pointer array (count at ArrayOffset + 8); null for 0
// or an index above the count.
template <std::size_t ArrayOffset>
void* One_Based_Element_Or_Null(const std::uint8_t* self, std::int32_t index) {
    if (index == 0 || index > *reinterpret_cast<const std::int32_t*>(self + ArrayOffset + 8)) return nullptr;
    return (*reinterpret_cast<void* const* const*>(self + ArrayOffset))[static_cast<std::int64_t>(index) - 1];
}

// object->+0xb8 record's 32-bit field, or this's own field when there is no
// object or record.
template <std::size_t RecordField, std::size_t OwnField>
std::int32_t Field_Of_Object_Or_Own(const std::uint8_t* self, const std::uint8_t* object) {
    if (object != nullptr) {
        const auto* record = *reinterpret_cast<const std::uint8_t* const*>(object + 0xb8);
        if (record != nullptr) return *reinterpret_cast<const std::int32_t*>(record + RecordField);
    }
    return *reinterpret_cast<const std::int32_t*>(self + OwnField);
}

// Destroys the part at Offset (First), then this (Second).
template <std::size_t Offset, std::uintptr_t First, std::uintptr_t Second>
void Destroy_Two_Parts(std::uint8_t* self) {
    reimpl::call<void>(First, self + Offset);
    reimpl::call<void>(Second, self);
}

// Last 0x68-byte element of the std::vector at FirstOffset, or the shared
// default element.
template <std::size_t FirstOffset, std::uintptr_t Default>
void* Last_Element_Or_Default(std::uint8_t* self) {
    auto* first = *reinterpret_cast<std::uint8_t**>(self + FirstOffset);
    auto* last = *reinterpret_cast<std::uint8_t**>(self + FirstOffset + 8);
    const std::int64_t count = (last - first) / 0x68;
    if (count == 0) return reimpl::at<void>(Default);
    return first + (count - 1) * 0x68;
}

// When the flag is set, whether the dialog manager (0x140a78510) reports
// the dialog in IdGlobal (0x1401c1e40).
template <std::uintptr_t Flag, std::uintptr_t IdGlobal>
bool Dialog_Check_If_Flag() {
    if (*reimpl::at<std::uint8_t>(Flag) == 0) return false;
    return static_cast<bool>(leaf::Entry_Float_Is_One(engine::ui::Primary_GUI_Manager(), *reimpl::at<std::int32_t>(IdGlobal)));
}

// Destructor: own vtables (second at +0x10), unlinks the list member at +0x10,
// then the base vtable 0x1407ff8b8.
template <std::uintptr_t VTable, std::uintptr_t SecondVTable>
void Destroy_Two_VTables_List(std::uint8_t* self) {
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(self + 0x10, SecondVTable);
    reinterpret_cast<MultiLinkedListMember*>(self + 0x10)->Unlink_All();  // 0x14020a820
    reimpl::use_original_vtable(self, 0x1407ff8b8);
}

// low + (high - low) * Fraction(this), with low/high at Offset/Offset + 4.
template <std::size_t Offset, std::uintptr_t Fraction>
float Lerp_Fields(std::uint8_t* self) {
    const float t = reimpl::call<float>(Fraction, self);
    const float low = *reinterpret_cast<float*>(self + Offset);
    const float high = *reinterpret_cast<float*>(self + Offset + 4);
    return (high - low) * t + low;
}

// Whether this's +0x28 object's +0xa8 record exists and has kind Kind (+0x48).
template <std::int32_t Kind>
bool Record_Kind_Is(const std::uint8_t* self) {
    const auto* owner = *reinterpret_cast<const std::uint8_t* const*>(self + 0x28);
    const auto* record = *reinterpret_cast<const std::uint8_t* const*>(owner + 0xa8);
    return record != nullptr && *reinterpret_cast<const std::int32_t*>(record + 0x48) == Kind;
}

// Element of a pointer array (count at ArrayOffset + 8) below the count,
// else null (negative indexes are not checked).
template <std::size_t ArrayOffset>
void* Pointer_Element_Below_Count(const std::uint8_t* self, std::int32_t index) {
    if (index >= *reinterpret_cast<const std::int32_t*>(self + ArrayOffset + 8)) return nullptr;
    return (*reinterpret_cast<void* const* const*>(self + ArrayOffset))[index];
}

// Target(this, result, c, d) (arguments passed through); returns result.
template <std::uintptr_t Target>
void* Call_Return_Argument(void* self, void* result, std::uint64_t c, std::uint64_t d) {
    reimpl::call<void>(Target, self, result, c, d);
    return result;
}

// Bit Bit of the byte at ByteOffset in the record held at +0x80; 0 without
// a record.
template <std::size_t ByteOffset, unsigned Bit>
std::uint64_t Record_Bit_Or_Zero(const std::uint8_t* self) {
    const auto* record = *reinterpret_cast<const std::uint8_t* const*>(self + 0x80);
    if (record == nullptr) return 0;
    return static_cast<std::uint8_t>((record[ByteOffset] >> Bit) & 1);
}

// Target(this + Offset, &functor) with a stateless functor object whose
// vtable is FunctorVTable; returns Target's bool.
template <std::size_t Offset, std::uintptr_t FunctorVTable, std::uintptr_t Target>
bool Apply_Functor_At(std::uint8_t* self) {
    void* functor = reimpl::at<void>(FunctorVTable);
    return reimpl::call<bool>(Target, self + Offset, &functor);
}

// true unless both pointers at +0xa0 and +0xa8 are set; then the byte flag
// at Offset.
template <std::size_t Offset>
std::uint8_t Flag_Unless_Both_Set(const std::uint8_t* self) {
    if (*reinterpret_cast<void* const*>(self + 0xa0) == nullptr || *reinterpret_cast<void* const*>(self + 0xa8) == nullptr) {
        return 1;
    }
    return self[Offset];
}

// Target(this, First, Second, 0); returns 1.
template <std::uintptr_t First, std::uintptr_t Second, std::uintptr_t Target>
std::int32_t Forward_Two_Constants_Return_One(void* self) {
    reimpl::call<void>(Target, self, reimpl::at<void>(First), reimpl::at<void>(Second), nullptr);
    return 1;
}

// At-exit release of a global heap block (operator delete), nulling it.
template <std::uintptr_t Global>
void Delete_Global_Block() {
    void*& block = *reimpl::at<void*>(Global);
    if (block == nullptr) return;
    reimpl::call<void>(0x140769c94, block);
    block = nullptr;
}

// Dynamic initializer copying a 13-byte constant (double, int, byte at
// 0x140802d28) into a global, and its at-exit destructor.
template <std::uintptr_t Global, std::uintptr_t Destructor>
void Initialize_Global_From_Constant13() {
    *reimpl::at<std::int32_t>(Global + 8) = *reimpl::at<std::int32_t>(0x140802d30);
    *reimpl::at<std::uint8_t>(Global + 0xc) = *reimpl::at<std::uint8_t>(0x140802d34);
    *reimpl::at<double>(Global) = *reimpl::at<double>(0x140802d28);
    Game_Atexit(Destructor);
}

// Callback adapter that ignores its first argument: Target(b, c), returns 0.
template <std::uintptr_t Target>
std::int64_t Forward_Two_Without_Self_Return_Zero(void* /*self*/, std::uint32_t b, std::uint64_t c) {
    reimpl::call<void>(Target, b, c);
    return 0;
}

// Callback adapter: Target(b), returns 0.
template <std::uintptr_t Target>
std::int64_t Forward_One_Without_Self_Return_Zero(void* /*self*/, std::uint64_t b) {
    reimpl::call<void>(Target, b);
    return 0;
}

// Target(&Global, &self): passes the address of its own argument.
template <std::uintptr_t Global, std::uintptr_t Target>
std::uint64_t Forward_Argument_Address(void* self) {
    if constexpr (Target == 0x1400474a0)
        return leaf::Remove_First_Vector_Pointer_BV(reimpl::at<void>(Global), &self);
    else return reimpl::call<std::uint64_t>(Target, reimpl::at<void>(Global), &self);
}

// value = Source(this, 0); then Target(&0x140b27f60, value).
template <std::uintptr_t Source, std::uintptr_t Target>
std::uint64_t Forward_Value_To_Manager(void* self) {
    const auto value = reimpl::call<std::uint32_t>(Source, self, 0);
    return reimpl::call<std::uint64_t>(Target, engine::ui::Command_Bar_At<void,0x140b27f60>(), value);
}

// object->(pointer at Member)->(byte at Field) = Value, when both exist.
template <std::size_t Member, std::size_t Field, std::uint8_t Value>
void Set_Byte_Of_Member(void* /*self*/, std::uint8_t* object) {
    if (object == nullptr) return;
    auto* member = *reinterpret_cast<std::uint8_t**>(object + Member);
    if (member != nullptr) member[Field] = Value;
}

// Target(member at Offset, b, c, d) when the member exists, else false.
template <std::size_t Offset, std::uintptr_t Target>
std::uint64_t Forward_To_Member_Or_False(std::uint8_t* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    void* member = *reinterpret_cast<void**>(self + Offset);
    if (member == nullptr) return 0;
    return reimpl::call<std::uint64_t>(Target, member, b, c, d);
}

// this->+0x28->(object at Member)->(pointer at Field) = value, when the
// object exists.
template <std::size_t Member, std::size_t Field>
void Set_Nested_Pointer(std::uint8_t* self, void* value) {
    auto* owner = *reinterpret_cast<std::uint8_t**>(self + 0x28);
    auto* object = *reinterpret_cast<std::uint8_t**>(owner + Member);
    if (object != nullptr) *reinterpret_cast<void**>(object + Field) = value;
}

// Clears a pointer-sized field and a flag, and copies one pointer field to
// another.
template <std::size_t Cleared, std::size_t Flag, std::size_t Source, std::size_t Target>
void Reset_And_Copy(std::uint8_t* self) {
    *reinterpret_cast<std::uint64_t*>(self + Cleared) = 0;
    self[Flag] = 0;
    *reinterpret_cast<std::uint64_t*>(self + Target) = *reinterpret_cast<std::uint64_t*>(self + Source);
}

// Stores min(low, high) at MinOffset and max at MaxOffset (minss/maxss
// semantics).
template <std::size_t MinOffset, std::size_t MaxOffset>
void Set_Min_Max(std::uint8_t* self, float low, float high) {
    *reinterpret_cast<float*>(self + MaxOffset) = low > high ? low : high;
    *reinterpret_cast<float*>(self + MinOffset) = low < high ? low : high;
}

// Installs two function pointers into globals.
template <std::uintptr_t Global1, std::uintptr_t Function1, std::uintptr_t Global2, std::uintptr_t Function2>
void Set_Two_Global_Functions() {
    *reimpl::at<void*>(Global1) = reimpl::at<void>(Function1);
    *reimpl::at<void*>(Global2) = reimpl::at<void>(Function2);
}

// Address of entry index (16 bytes each) of a global table.
template <std::uintptr_t Table>
void* Global_Table_Entry16(std::int32_t index) {
    return reimpl::at<std::uint8_t>(Table) + static_cast<std::int64_t>(index) * 16;
}

// The 32-bit field at Field, or -1 while the pointer at +0xb8 is null.
template <std::size_t Field>
std::int32_t Field_If_Attached_Or_Minus_One(const std::uint8_t* self) {
    if (*reinterpret_cast<void* const*>(self + 0xb8) == nullptr) return -1;
    return *reinterpret_cast<const std::int32_t*>(self + Field);
}

// Target(member at Offset, b, c, d) when the member exists, else Default.
template <std::size_t Offset, std::uintptr_t Target, std::int32_t Default>
std::uint64_t Forward_To_Member_Or_Value(std::uint8_t* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    void* member = *reinterpret_cast<void**>(self + Offset);
    if (member == nullptr) return static_cast<std::uint32_t>(Default);
    return reimpl::call<std::uint64_t>(Target, member, b, c, d);
}

// Whether the field at Offset is First or First + 1.
template <std::size_t Offset, std::uint32_t First>
bool Field_Is_One_Of_Two(const std::uint8_t* self) {
    return *reinterpret_cast<const std::uint32_t*>(self + Offset) - First <= 1;
}

// Pointer field of record index (0x28 bytes each) of the array at +0x28.
template <std::size_t Field>
void* Record28_Field(const std::uint8_t* self, std::int32_t index) {
    const auto* records = *reinterpret_cast<const std::uint8_t* const*>(self + 0x28);
    return *reinterpret_cast<void* const*>(records + static_cast<std::int64_t>(index) * 0x28 + Field);
}

// Appends a tagged value {Tag, value} (16 bytes) at the write cursor (+0x10);
// returns the slot written.
template <std::int32_t Tag>
std::uint8_t* Push_Tagged_Value(std::uint8_t* self, std::uint64_t value) {
    auto*& cursor = *reinterpret_cast<std::uint8_t**>(self + 0x10);
    std::uint8_t* slot = cursor;
    *reinterpret_cast<std::int32_t*>(slot) = Tag;
    *reinterpret_cast<std::uint64_t*>(slot + 8) = value;
    cursor += 0x10;
    return slot;
}

// Target(object, b, c, d) for a non-null object, else false.
template <std::uintptr_t Target>
std::uint64_t Forward_If_Not_Null(void* object, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    if (object == nullptr) return 0;
    return reimpl::call<std::uint64_t>(Target, object, b, c, d);
}

// this->+0x28->(object at Member)->(32-bit field at Field).
template <std::size_t Member, std::size_t Field>
std::int32_t Nested_Field(const std::uint8_t* self) {
    const auto* owner = *reinterpret_cast<const std::uint8_t* const*>(self + 0x28);
    const auto* object = *reinterpret_cast<const std::uint8_t* const*>(owner + Member);
    return *reinterpret_cast<const std::int32_t*>(object + Field);
}

// this->+0x28->(object at Member)->(byte at Field) = value.
template <std::size_t Member, std::size_t Field>
void Set_Nested_Byte(std::uint8_t* self, std::uint8_t value) {
    auto* owner = *reinterpret_cast<std::uint8_t**>(self + 0x28);
    auto* object = *reinterpret_cast<std::uint8_t**>(owner + Member);
    object[Field] = value;
}

// Creates an object (Size bytes, Constructor), sets its id (+0x20) and
// initializes it through virtual slot 19 (object, a, b). Returns it.
template <std::size_t Size, std::uintptr_t Constructor, std::int32_t Id>
void* Create_With_Id(std::uint64_t a, std::uint64_t b) {
    using Initialize = void (*)(void*, std::uint64_t, std::uint64_t);
    void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{Size});
    auto* object = static_cast<std::uint8_t*>(memory == nullptr ? nullptr : reimpl::call<void*>(Constructor, memory));
    *reinterpret_cast<std::int32_t*>(object + 0x20) = Id;
    (*reinterpret_cast<Initialize**>(object))[19](object, a, b);
    return object;
}

// Scalar deleting destructor: two vtables (second at +8), clears a pointer
// pair and a count at ClearOffset, destroys the member at MemberOffset, then
// the base class 0x14048c8d0.
template <std::uintptr_t VTable, std::uintptr_t SecondVTable, std::size_t ClearOffset, std::size_t MemberOffset,
          std::uintptr_t MemberDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_Two_VTables_Clear3_Member(std::uint8_t* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    reimpl::use_original_vtable(self + 8, SecondVTable);
    *reinterpret_cast<std::uint64_t*>(self + ClearOffset) = 0;
    *reinterpret_cast<std::uint64_t*>(self + ClearOffset + 8) = 0;
    *reinterpret_cast<std::uint32_t*>(self + ClearOffset + 0x10) = 0;
    Call_Storage_Destructor<MemberDestructor>(self + MemberOffset);
    game::Destroy_Special_Ability(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Removes a pointer from the DynamicVectorClass<T*> at VectorOffset
// (DynamicVectorClass::Delete(index), 0x1400475e0); false when absent.
template <std::size_t VectorOffset>
bool Remove_From_Vector(std::uint8_t* self, void* item) {
    auto* vector = reinterpret_cast<DynamicVectorClass<void*>*>(self + VectorOffset);
    if (vector->Vector == nullptr) return false;
    for (std::int32_t i = 0; i < vector->ActiveCount; ++i) {
        if (vector->Vector[i] == item) return static_cast<bool>(leaf::Erase_Pointer_Vector_BP(vector, i));
    }
    return false;
}

// Tutorial planet event: logs Format with the planet type's name (type at
// +0x298, name std::string at +0xf8; 0x140327b10) and raises EventId
// (0x14032e5f0(this, EventId, 0, planet, nullptr)).
template <std::uintptr_t Format, std::int32_t EventId>
void Tutorial_Planet_Event(void* self, std::uint8_t* planet) {
    if (planet == nullptr) return;
    const auto* type = *reinterpret_cast<const std::uint8_t* const*>(planet + 0x298);
    leaf::Log_Format_JL(reimpl::at<const char>(Format), reinterpret_cast<const GameString*>(type + 0xf8)->c_str());
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, EventId, 0, planet, nullptr);
}

// Scalar deleting destructor of Destroy_Two_VTables_List classes.
template <std::uintptr_t VTable, std::uintptr_t SecondVTable, std::size_t Size>
void* Destroy_Two_VTables_List_Deleting(std::uint8_t* self, std::uint32_t flags) {
    Destroy_Two_VTables_List<VTable, SecondVTable>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Scalar deleting destructor: own vtable, one member destructor, then the
// base class's destructor.
template <std::uintptr_t VTable, std::size_t MemberOffset, std::uintptr_t MemberDestructor, std::uintptr_t BaseDestructor,
          std::size_t Size>
void* Scalar_Deleting_Destructor_VTable_Member_Then_Base(std::uint8_t* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    Call_Storage_Destructor<MemberDestructor>(self + MemberOffset);
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Scalar deleting destructor of a singleton-like class: own vtable, clears
// its +8 field and the global instance pointer, then the base destructor.
template <std::uintptr_t VTable, std::uintptr_t Instance, std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_Clear_Instance(std::uint8_t* self, std::uint32_t flags) {
    reimpl::use_original_vtable(self, VTable);
    *reinterpret_cast<std::uint32_t*>(self + 8) = 0;
    *reimpl::at<void*>(Instance) = nullptr;
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// Releases (virtual slot 1) the object pointer at PointerOffset of every
// Stride-byte element in [first, last).
template <std::size_t PointerOffset, std::size_t Stride>
void Release_Range_Strided(void* /*allocator*/, std::uint8_t* first, std::uint8_t* last) {
    using Release = void (*)(void*);
    for (; first != last; first += Stride) {
        void* object = *reinterpret_cast<void**>(first + PointerOffset);
        if (object != nullptr) (*static_cast<Release**>(object))[1](object);
    }
}

// std::_Destroy_range over elements of Stride bytes that start with a
// std::string (the only member with a destructor).
template <std::size_t Stride>
void Destroy_Range_Strings(std::uint8_t* first, std::uint8_t* last) {
    for (; first != last; first += Stride) Tidy_Game_String(reinterpret_cast<GameString*>(first));
}

// std::vector<T> destructor whose range destructor takes the vector first:
// DestroyRange(&vector, first, last), then frees the storage
// (sizeof(T) == ElementSize).
template <std::uintptr_t DestroyRange, std::size_t ElementSize>
void Destroy_Vector_Self_First(std::uint8_t** vector) {
    if (vector[0] == nullptr) return;
    reimpl::call<void>(DestroyRange, vector, vector[0], vector[1]);
    const std::uint64_t count = static_cast<std::uint64_t>(vector[2] - vector[0]) / ElementSize;
    Deallocate<ElementSize>(nullptr, vector[0], count);
    vector[0] = nullptr;
    vector[1] = nullptr;
    vector[2] = nullptr;
}

// Appends a child to the DynamicVectorClass<T*> at VectorOffset (growing by
// max(capacity / 10, 10), Resize 0x1401399c0) and sets the child's owner
// (+0x38). Null is ignored.
template <std::size_t VectorOffset>
void Add_Child_To_Vector(std::uint8_t* self, std::uint8_t* child) {
    if (child == nullptr) return;
    auto* vector = reinterpret_cast<DynamicVectorClass<void*>*>(self + VectorOffset);
    const std::int32_t capacity = vector->VectorMax;
    if (vector->ActiveCount >= capacity) {
        std::int32_t grow = capacity / 10;
        if (grow < 10) grow = 10;
        leaf::Resize_Reference_Vector_BV(vector, static_cast<std::uint32_t>(capacity + grow), false, true);
    }
    vector->Vector[vector->ActiveCount] = child;
    ++vector->ActiveCount;
    *reinterpret_cast<std::uint8_t**>(child + 0x38) = self;
}

// Scalar deleting destructor: destroys a std::string member, then the base
// class.
template <std::size_t StringOffset, std::uintptr_t BaseDestructor, std::size_t Size>
void* Scalar_Deleting_Destructor_String_Base(std::uint8_t* self, std::uint32_t flags) {
    Tidy_Game_String(reinterpret_cast<GameString*>(self + StringOffset));
    Call_Class_Destructor<BaseDestructor>(self);
    if ((flags & 1) != 0) Game_Delete(self, Size);
    return self;
}

// std::list destructor for values holding a reference-counted pointer at
// ValueOffset in the node (released through virtual slot 1).
template <std::size_t ValueOffset, std::size_t NodeSize>
void Destroy_List_Releasing(void** list) {
    using Release = void (*)(void*);
    struct Node {
        Node* Next;
        Node* Prev;
    };
    auto* head = static_cast<Node*>(*list);
    head->Prev->Next = nullptr;
    for (Node* node = head->Next; node != nullptr;) {
        Node* next = node->Next;
        void* object = *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(node) + ValueOffset);
        if (object != nullptr) (*static_cast<Release**>(object))[1](object);
        Game_Delete(node, NodeSize);
        node = next;
    }
    Game_Delete(*list, NodeSize);
}

// Factory for a non-null argument: new (0xb8 bytes) via Constructor(memory,
// argument), the class's three vtables (+0, +0x18, +0x88), then virtual
// slot 8. Null for a null argument.
template <std::uintptr_t Constructor, std::uintptr_t VTable, std::uintptr_t VTable2, std::uintptr_t VTable3>
void* Create_Three_VTables_Initialized(void* argument) {
    using Initialize = void (*)(void*);
    if (argument == nullptr) return nullptr;
    void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{0xb8});
    std::uint8_t* object = nullptr;
    if (memory != nullptr) {
        reimpl::call<void*>(Constructor, memory, argument);
        object = static_cast<std::uint8_t*>(memory);
        reimpl::use_original_vtable(object, VTable);
        reimpl::use_original_vtable(object + 0x18, VTable2);
        reimpl::use_original_vtable(object + 0x88, VTable3);
    }
    (*reinterpret_cast<Initialize**>(object))[8](object);
    return object;
}

// Appends a line to the ring buffer log held in Global (32-byte strings at
// +0x68, write index +0x60, capacity +0x5c, oldest index +0x64).
template <std::uintptr_t Global>
void Log_Ring_Append(const char* text, std::int32_t length) {
    auto* log = *reimpl::at<std::uint8_t*>(Global);
    if (log == nullptr) return;
    auto& write = *reinterpret_cast<std::int32_t*>(log + 0x60);
    auto& oldest = *reinterpret_cast<std::int32_t*>(log + 0x64);
    const std::int32_t index = write;
    write = index + 1;
    auto* line = *reinterpret_cast<std::uint8_t**>(log + 0x68) + static_cast<std::int64_t>(index) * 0x20;
    static_cast<void*>(leaf::Assign_String_TA(line, text, static_cast<std::int64_t>(length)));
    const std::int32_t capacity = *reinterpret_cast<std::int32_t*>(log + 0x5c);
    if (write >= capacity) write = 0;
    if (write == oldest) {
        oldest = oldest + 1;
        if (oldest >= capacity) oldest = 0;
    }
}

}  // namespace statics
