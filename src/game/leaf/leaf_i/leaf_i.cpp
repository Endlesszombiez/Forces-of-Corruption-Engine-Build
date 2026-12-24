#include "game/ui/menu_background.hpp"
#include "game/net/connection.hpp"
// Leaf group leaf_i: small original routines. Original class names are
// unknown unless noted; each struct declares only the fields the disassembly
// touches, at the offsets the original uses.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"

namespace {

// ---- 0x140047170 ----------------------------------------------------------
// DynamicVectorClass<T>::Add for an 8-byte element (pointer-sized T). When
// ActiveCount >= VectorMax the buffer grows to VectorMax + max(VectorMax / 10,
// 10) through 0x140047aa0 (the vector's set-capacity routine). Then the
// element is stored at the end and ActiveCount is bumped. Always returns true.
bool Dynamic_Vector_Add_Pointer(void* vector, void* const* element) {
    auto* self = static_cast<DynamicVectorClass<void*>*>(vector);
    if (self->ActiveCount >= self->VectorMax) {
        int step = self->VectorMax / 10;
        if (step < 10) {
            step = 10;
        }
        leaf::Resize_Pointer_Vector_BV(self, self->VectorMax + step, char{0}, char{1});
    }
    self->Vector[self->ActiveCount] = *element;
    self->ActiveCount += 1;
    return true;
}
REIMPL_REPLACE(0x140047170, Dynamic_Vector_Add_Pointer);

// ---- 0x1400c6e30 ----------------------------------------------------------
// Vtable slot 0 of a polymorphic object is its scalar deleting destructor;
// flags 1 means "delete the storage too".
struct Deletable_Object {
    virtual void Scalar_Deleting_Destruct(std::uint32_t flags) = 0;
};

// Deletes the object held in the global 0x140a61fd0 (if any) and clears it.
void Release_Global_A61FD0() {engine::ui::Release_Menu_Background();}
REIMPL_REPLACE(0x1400c6e30, Release_Global_A61FD0);

// ---- 0x14013ce10 ----------------------------------------------------------
// Forwards its first four arguments unchanged to 0x140178060 (rcx, rdx, r8
// and r9 are not touched, so they are passed full width) with the fifth argument
// as given and a zero sixth argument. Returns the callee's full rax.
std::uint64_t Forward_With_Zero_Word(std::uintptr_t a, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d,
                                     std::uint8_t e) {
    return static_cast<std::uint64_t>(leaf::Begin_Render_Frame_ZO(reinterpret_cast<void*>(a), reinterpret_cast<void*>(b), static_cast<std::uint8_t>(c),
                                                                  static_cast<std::uint8_t>(d), e, std::uint32_t{0}));
}
REIMPL_REPLACE(0x14013ce10, Forward_With_Zero_Word);

// ---- 0x14006deb0 ----------------------------------------------------------
// Owner layout: a 64-bit span [Start_2d0, End_2d8) and a second one
// [Start_2b8, End_2c0). The result stored at +0x224 is the sum of the two
// spans divided by 472 (truncating signed division, as the compiler's magic
// multiply computes it), each truncated to 32 bits before the add. Only runs
// while the byte at +0x344 is nonzero; it then sets the byte at +0x346.
struct Span_Sum_Owner {
    std::uint8_t Pad_0[0x224];
    std::int32_t Sum_224;
    std::uint8_t Pad_228[0x2b8 - 0x228];
    std::uint64_t Start_2b8;
    std::uint64_t End_2c0;
    std::uint8_t Pad_2c8[0x2d0 - 0x2c8];
    std::uint64_t Start_2d0;
    std::uint64_t End_2d8;
    std::uint8_t Pad_2e0[0x344 - 0x2e0];
    std::uint8_t Flag_344;
    std::uint8_t Pad_345;
    std::uint8_t Flag_346;
};
static_assert(offsetof(Span_Sum_Owner, Sum_224) == 0x224);
static_assert(offsetof(Span_Sum_Owner, Start_2b8) == 0x2b8);
static_assert(offsetof(Span_Sum_Owner, End_2c0) == 0x2c0);
static_assert(offsetof(Span_Sum_Owner, Start_2d0) == 0x2d0);
static_assert(offsetof(Span_Sum_Owner, End_2d8) == 0x2d8);
static_assert(offsetof(Span_Sum_Owner, Flag_344) == 0x344);
static_assert(offsetof(Span_Sum_Owner, Flag_346) == 0x346);

void Update_Sum_Of_Spans_Div_472(void* object) {
    auto* self = static_cast<Span_Sum_Owner*>(object);
    if (self->Flag_344 == 0) {
        return;
    }
    self->Flag_346 = 1;
    const auto span1 = static_cast<std::int64_t>(self->End_2d8 - self->Start_2d0);
    const auto span2 = static_cast<std::int64_t>(self->End_2c0 - self->Start_2b8);
    const auto quotient1 = static_cast<std::uint32_t>(span1 / 472);
    const auto quotient2 = static_cast<std::uint32_t>(span2 / 472);
    self->Sum_224 = static_cast<std::int32_t>(quotient1 + quotient2);
}
REIMPL_REPLACE(0x14006deb0, Update_Sum_Of_Spans_Div_472);

// ---- Intrusive entry list shared by 0x1401c0cd0, 0x1401c0ee0, 0x1401c1e00 ---
// The owner keeps a sentinel node pointer at +0x90 and a node count at +0x98.
// Each node holds its next pointer at +0 and the entry pointer at +0x10. An
// entry has a 32-bit id at +0 and a disabled flag byte at +0xe0.
struct Entry_List_Node {
    Entry_List_Node* Next_0;
    std::uint8_t Pad_8[8];
    struct Slot_Entry* Value_10;
};
static_assert(offsetof(Entry_List_Node, Value_10) == 0x10);

struct Entry_List_Owner {
    std::uint8_t Pad_0[0x90];
    Entry_List_Node* Head_90;
    std::uint64_t Count_98;
};
static_assert(offsetof(Entry_List_Owner, Head_90) == 0x90);
static_assert(offsetof(Entry_List_Owner, Count_98) == 0x98);

struct Slot_Entry {
    std::int32_t Id_0;
    std::uint8_t Pad_4[0xdc];
    std::uint8_t Flag_E0;
};
static_assert(offsetof(Slot_Entry, Flag_E0) == 0xe0);

// Object returned by leaf::Find_Entry_By_Name; the byte at +0x98 is read.
struct Found_Entry {
    std::uint8_t Pad_0[0x98];
    std::uint8_t Byte_98;
};
static_assert(offsetof(Found_Entry, Byte_98) == 0x98);

// ---- 0x1401c0cd0 ----------------------------------------------------------
// Walks the list for the first entry whose flag is clear and whose id equals
// `id`. If one is found, returns the byte at +0x98 of what
// leaf::Find_Entry_By_Name gives for that entry and `key`. Otherwise returns
// 0 (the original clears only al here, so the caller reads a byte).
std::uint8_t Find_Byte98_By_Id(void* owner_object, std::int32_t id, const std::string* key) {
    auto* owner = static_cast<Entry_List_Owner*>(owner_object);
    if (owner->Count_98 != 0) {
        Entry_List_Node* head = owner->Head_90;
        for (Entry_List_Node* node = head->Next_0; node != head; node = node->Next_0) {
            Slot_Entry* entry = node->Value_10;
            if (entry->Flag_E0 == 0 && entry->Id_0 == id) {
                auto* found = static_cast<Found_Entry*>(leaf::Find_Entry_By_Name(entry, key));
                if (found != nullptr) {
                    return found->Byte_98;
                }
                break;
            }
        }
    }
    return 0;
}
REIMPL_REPLACE(0x1401c0cd0, Find_Byte98_By_Id);

// ---- 0x1401c0ee0 ----------------------------------------------------------
// Same lookup as 0x1401c0cd0. When the entry is found, calls 0x1401e7a60 on
// it with the remaining arguments (p4 in rdx, p5 in r8d, p6 in r9, then
// p7, p8 and p9 on the stack). Nothing happens otherwise.
void Dispatch_To_Found_Entry(void* owner_object, std::int32_t id, const std::string* key, void* p4,
                             std::int32_t p5, void* p6, void* p7, std::int32_t p8, std::uint8_t p9) {
    auto* owner = static_cast<Entry_List_Owner*>(owner_object);
    if (owner->Count_98 == 0) {
        return;
    }
    Entry_List_Node* head = owner->Head_90;
    for (Entry_List_Node* node = head->Next_0; node != head; node = node->Next_0) {
        Slot_Entry* entry = node->Value_10;
        if (entry->Flag_E0 == 0 && entry->Id_0 == id) {
            void* found = leaf::Find_Entry_By_Name(entry, key);
            if (found != nullptr) {
                leaf::Set_Label_Content_WN(found, p4, p5, p6, p7, p8, p9);
            }
            return;
        }
    }
}
REIMPL_REPLACE(0x1401c0ee0, Dispatch_To_Found_Entry);



// ---- 0x140202430 ----------------------------------------------------------
// Formats a packed IPv4-style value and a 16-bit port as "a.b.c.d:port" into
// the global buffer 0x140a7c1b0 and returns that buffer.
struct Address_Port_Pair {
    std::uint32_t Address_0;
    std::uint16_t Port_4;
};
static_assert(offsetof(Address_Port_Pair, Port_4) == 4);

char* Format_Address_Port_String(const void* object) {
    const auto* self = static_cast<const Address_Port_Pair*>(object);
    const std::uint32_t address = self->Address_0;
    static_cast<int>(leaf::Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140a7c1b0), "%d.%d.%d.%d:%u",
                      address >> 24, (address >> 16) & 0xffu, (address >> 8) & 0xffu, address & 0xffu,
                      static_cast<std::uint32_t>(self->Port_4)));
    return reimpl::at<char>(0x140a7c1b0);
}
REIMPL_REPLACE(0x140202430, Format_Address_Port_String);

// ---- 0x140208290 ----------------------------------------------------------
// Element of a pointer vector whose +0x18 field equals the key; null when no
// element matches. Vector layout is DynamicVectorClass (Vector at +8, count
// at +0x10).
struct Key18_Entry {
    std::uint8_t Pad_0[0x18];
    std::int32_t Key_18;
};
static_assert(offsetof(Key18_Entry, Key_18) == 0x18);

// Entry implemented by game/net/connection_manager.cpp.


// ---- 0x140209ef0 ----------------------------------------------------------
// An object whose type field at +0 is 4 and whose target at +0x20 is not
// null. The target is queried with the key through 0x14023c9a0, which writes
// a byte. That byte is copied to *out when out is not null. False when the
// key is null or the object does not qualify (out is then untouched).
struct Typed_Ref {
    std::int32_t Type_0;
    std::uint8_t Pad_4[0x1c];
    void* Target_20;
};
static_assert(offsetof(Typed_Ref, Target_20) == 0x20);


// Entry implemented by game/net/connection.cpp.

// ---- 0x14020a980 ----------------------------------------------------------
// Searches the list whose first node is at +8 of the owner (nodes link
// through +0x10, value at +0x20) for a node whose value equals `value`.
struct Value_Node {
    std::uint8_t Pad_0[0x10];
    Value_Node* Next_10;
    std::uint8_t Pad_18[8];
    const void* Value_20;
};
static_assert(offsetof(Value_Node, Next_10) == 0x10);
static_assert(offsetof(Value_Node, Value_20) == 0x20);

struct Value_List_Owner {
    std::uint8_t Pad_0[8];
    Value_Node* First_8;
};
static_assert(offsetof(Value_List_Owner, First_8) == 8);

bool Value_List_Contains(const void* value, const void* owner_object) {
    const auto* owner = static_cast<const Value_List_Owner*>(owner_object);
    for (Value_Node* node = owner->First_8; node != nullptr; node = node->Next_10) {
        if (node->Value_20 == value) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14020a980, Value_List_Contains);

// ---- 0x14020b710 ----------------------------------------------------------
// Wraps an angle in degrees into [0, 360) with float steps: while the value
// is at least 360 subtract 360, while it is below zero add 360. NaN passes
// through unchanged, as the comparisons are false for it. The result is
// returned in xmm0.
float Wrap_Degrees_To_0_360(float angle) {
    const float full = 360.0f;
    while (full <= angle) {
        angle -= full;
    }
    while (0.0f > angle) {
        angle += full;
    }
    return angle;
}
REIMPL_REPLACE(0x14020b710, Wrap_Degrees_To_0_360);

}  // namespace

// Untyped entry point for other groups (leaf_api.hpp).
bool leaf::Value_List_Contains(const void* value, const void* owner_object) {
    return ::Value_List_Contains(value, owner_object);
}

// Entry point for other groups (leaf_api.hpp).
bool leaf::Dynamic_Vector_Add_Pointer(void* vector, const void* element) {
    return ::Dynamic_Vector_Add_Pointer(vector, static_cast<void* const*>(element));
}

void leaf::Update_Sum_Of_Spans_Div_472(void* object) {
    ::Update_Sum_Of_Spans_Div_472(object);
}

float leaf::Wrap_Degrees_To_0_360(float angle) { return ::Wrap_Degrees_To_0_360(angle); }

namespace engine::ui {
static_assert(sizeof(bool)==sizeof(std::uint8_t));
std::uint8_t Named_Checkbox_State(void* manager,std::uint32_t id,const void* name) {
    return ::Find_Byte98_By_Id(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
bool Named_Checkbox_State_Bool(void* manager,std::uint32_t id,const void* name) {
    return std::bit_cast<bool>(Named_Checkbox_State(manager,id,name));
}
}
