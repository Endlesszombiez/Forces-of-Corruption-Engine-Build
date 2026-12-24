#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ui/contained_widget_slots.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/render/lightning.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/ui/listbox.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/story/definition_runtime.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/string_case.hpp"
#include "game/xml/document.hpp"
// Leaf group vq: self-recursive routines whose other callees are all recovered
// (CODEX_READY.txt / CODEX_INDIRECT.txt). Original names are unknown unless an RTTI
// class or a message string names them; see REPORT.txt for each address.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vk/leaf_api_vk.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace {

using String = game_stl::String;

// ---- shared helpers ------------------------------------------------------------------

// Slot n of an object's vtable, typed by the caller.
template <class Fn>
Fn Slot_VQ(void* object, std::size_t index) {
    return (*static_cast<Fn* const*>(object))[index];
}

// Byte distance last - first with the low three bits cleared, as the sorts compare it
// (`sub; and rax, -8; cmp` on the signed value).
std::int64_t Span_Bytes_VQ(const void* first, const void* last) {
    return static_cast<std::int64_t>((reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first)) &
                                     ~std::uintptr_t{7});
}

// Empty local string as the parsers build it: first qword, size 0, capacity 15.
void Init_String_VQ(String& text) {
    text.Pointer = nullptr;
    text.Size = 0;
    text.Capacity = 0xf;
}

char* Data_VQ(String& text) { return text.Capacity >= 0x10 ? text.Pointer : text.Buffer; }

// "TBD" value test (`cmp word [p], 0x4254; cmp byte [p+2], 0x44` after the size test).
bool Is_Tbd_VQ(String& value) {
    const char* text = Data_VQ(value);
    return value.Size == 3 && text[0] == 'T' && text[1] == 'B' && text[2] == 'D';
}

// The TBD path clears the value (size 0, first character NUL; the capacity stays).
void Clear_Value_VQ(String& value) {
    value.Size = 0;
    Data_VQ(value)[0] = 0;
}

// Inlined upper-casing of short strings: when the size is below 0x400 the text is
// copied into the 1 KiB stack buffer, _strupr'd (CRT 0x14077fe18) and assigned back
// with string::assign (0x140022730).
void Uppercase_Short_VQ(String& text, char* buffer) {
    if (text.Size >= 0x400) return;
    const char* source = Data_VQ(text);
    std::size_t index = 0;
    char ch;
    do {
        ch = source[index];
        buffer[index] = ch;
        ++index;
    } while (ch != 0);
    foundation::Uppercase(buffer);
    leaf::Assign_String_TA(&text, buffer, std::strlen(buffer));
}

// XML cursor steps (leaf_b/xml_cursor.cpp). Has_Children is compared with 1 (`cmp al, 1`).
std::uint8_t Xml_Has_Children_VQ(void* cursor) {
    return engine_xml::Has_Children(cursor);
}

// Child walk shared by the parsers: when the node has children and the cursor enters
// them (result neither negative nor 1), the depth counter is raised around the recursive
// call and lowered after the exit. Returns the counter value the original tests next.
template <class Recurse>
std::int32_t Parse_Children_VQ(void* cursor, std::uintptr_t counter_va, Recurse recurse) {
    if (Xml_Has_Children_VQ(cursor) == 1) {
        const auto entered = static_cast<std::int32_t>(leaf::Xml_Cursor_Enter_First_Child_KS_Entry(cursor));
        if (entered >= 0 && entered != 1) {
            ++*reimpl::at<std::int32_t>(counter_va);
            recurse();
            leaf::Xml_Cursor_Exit_To_Parent_KS_Entry(cursor);
            const std::int32_t depth = *reimpl::at<std::int32_t>(counter_va) - 1;
            *reimpl::at<std::int32_t>(counter_va) = depth;
            return depth;
        }
    }
    return *reimpl::at<std::int32_t>(counter_va);
}

std::uint64_t Address_VQ(const void* pointer) { return reinterpret_cast<std::uint64_t>(pointer); }

// Depth-0 name attribute: looks up the attribute into a local string (upper-cased when
// asked), assigns it to the object's name string and frees the local.
void Load_Object_Name_VQ(void* cursor, std::uintptr_t key_va, String* name, bool uppercase, char* buffer) {
    String attribute;
    Init_String_VQ(attribute);
    leaf::Lookup_Text_Attribute_BP(cursor, reimpl::at<const char>(key_va), &attribute);
    if (uppercase) Uppercase_Short_VQ(attribute, buffer);
    if (name != &attribute) leaf::Assign_String_TA(name, Data_VQ(attribute), attribute.Size);
    game_stl::Tidy(&attribute);
}

// Inlined string::append(text, count) (0x14004f860 when it does not fit). Returns the
// string the result is moved from (rax).
String* Append_VQ(String* text, const char* source, std::uint64_t count) {
    const std::uint64_t old_size = text->Size;
    if (count > text->Capacity - old_size) {
        return static_cast<String*>(leaf::Grow_String_Append_SW(text, count, 0, source, count));
    }
    text->Size = old_size + count;
    char* data = Data_VQ(*text);
    std::memmove(data + old_size, source, count);
    data[old_size + count] = 0;
    return text;
}

// Move construction: the 0x20 bytes are taken and the source left empty.
void Move_String_VQ(String* to, String* from) {
    std::memcpy(static_cast<void*>(to), from, sizeof(String));
    from->Size = 0;
    from->Capacity = 0xf;
    from->Buffer[0] = 0;
}

// Win32 heap through the game's import slots.
using Get_Process_Heap_Fn_VQ = HANDLE(WINAPI*)();
using Heap_Free_Fn_VQ = BOOL(WINAPI*)(HANDLE, DWORD, LPVOID);
void Heap_Free_VQ(void* block) {
    const HANDLE heap = (*reimpl::at<Get_Process_Heap_Fn_VQ>(reimpl::Import::KERNEL32_GetProcessHeap))();
    (*reimpl::at<Heap_Free_Fn_VQ>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, block);
}

// ---- std::_Sort_unchecked driver ------------------------------------------------------
// Introsort loop shared by the instantiations: ranges of at most 0x100 bytes go to the
// small sort, an exhausted ideal to the heap sort; otherwise the range is partitioned
// (the equal range comes back in a 16-byte pair), ideal becomes ideal/2 + ideal/4, the
// smaller side is sorted recursively and the loop continues on the other one.
template <class T, class Partition, class Recurse, class Small, class Heap>
void Sort_Unchecked_VQ(T* first, T* last, std::int64_t ideal, Partition partition, Recurse recurse, Small small, Heap heap) {
    for (;;) {
        if (Span_Bytes_VQ(first, last) <= 0x100) {
            small(first, last);
            return;
        }
        if (ideal <= 0) {
            heap(first, last);
            return;
        }
        T* middle[2];
        partition(middle, first, last);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (Span_Bytes_VQ(first, middle[0]) < Span_Bytes_VQ(middle[1], last)) {
            recurse(first, middle[0], ideal);
            first = middle[1];
        } else {
            recurse(middle[1], last, ideal);
            last = middle[0];
        }
    }
}

// ---- 8-byte key pairs -----------------------------------------------------------------

// Record of the 8-byte sorts: a 32-bit payload and the float key at +4.
struct Key_Pair_VQ {
    std::uint32_t Value_00;
    float Key_04;
};
static_assert(sizeof(Key_Pair_VQ) == 8);
static_assert(offsetof(Key_Pair_VQ, Key_04) == 4);

// Inlined insertion sort: a value that goes before the first element moves the whole
// prefix up one (memmove); otherwise it walks down while `shift` holds.
template <class Front, class Shift>
void Insertion_Sort_Keys_VQ(Key_Pair_VQ* first, Key_Pair_VQ* last, Front front, Shift shift) {
    if (first == last) return;
    for (Key_Pair_VQ* next = first + 1; next != last; ++next) {
        const Key_Pair_VQ value = *next;
        if (front(value, *first)) {
            std::memmove(first + 1, first, static_cast<std::size_t>(reinterpret_cast<std::uint8_t*>(next) -
                                                                    reinterpret_cast<std::uint8_t*>(first)));
            *first = value;
        } else {
            Key_Pair_VQ* hole = next;
            while (shift(value, hole[-1])) {
                *hole = hole[-1];
                --hole;
            }
            *hole = value;
        }
    }
}

// Inlined heap adjust: the hole moves to the child `take_left` picks down to the bottom,
// then the value rises while `rises(value, parent)` holds.
template <class TakeLeft, class Rises>
void Adjust_Key_Heap_VQ(Key_Pair_VQ* first, std::int64_t hole, std::int64_t length, Key_Pair_VQ value, TakeLeft take_left,
                        Rises rises) {
    const std::int64_t top = hole;
    const std::int64_t bottom = (length - 1) >> 1;
    while (hole < bottom) {
        const std::int64_t left = hole * 2 + 1;
        const std::int64_t child = take_left(first[left], first[left + 1]) ? left : left + 1;
        first[hole] = first[child];
        hole = child;
    }
    if (hole == bottom && (length & 1) == 0) {
        first[hole] = first[length - 1];
        hole = length - 1;
    }
    while (top < hole) {
        const std::int64_t parent = (hole - 1) >> 1;
        if (!rises(value, first[parent])) break;
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = value;
}

template <class TakeLeft, class Rises>
void Make_Key_Heap_VQ(Key_Pair_VQ* first, Key_Pair_VQ* last, TakeLeft take_left, Rises rises) {
    const std::int64_t length = last - first;
    for (std::int64_t start = length >> 1; start > 0;) {
        --start;
        Adjust_Key_Heap_VQ(first, start, length, first[start], take_left, rises);
    }
}

// Inlined sort-heap phase: the last element is swapped out for the root and the heap is
// re-adjusted from the root, while at least two elements remain.
template <class TakeLeft, class Rises>
void Sort_Key_Heap_VQ(Key_Pair_VQ* first, Key_Pair_VQ* last, TakeLeft take_left, Rises rises) {
    if (last - first < 2) return;
    for (Key_Pair_VQ* position = last - 1;;) {
        const Key_Pair_VQ value = *position;
        *position = *first;
        Adjust_Key_Heap_VQ(first, 0, position - first, value, take_left, rises);
        --position;
        if (Span_Bytes_VQ(first, position + 1) < 0x10) break;
    }
}

// ---- GUIGadgetListboxClass ------------------------------------------------------------

// GUIGadgetListboxClass (vtable 0x14084ed68, 0x1e8 bytes): the fields its deleting
// destructor writes or passes to member destructors.
struct Gui_Gadget_Listbox_VQ {
    void* VTable_00;
    std::uint8_t Unknown_08[0x90];
    std::uint64_t Field_98;
    std::uint32_t Field_a0;
    std::uint8_t Pad_a4[4];
    std::uint8_t* Items_First_a8;  // vector of 8-byte items (first, last, end)
    std::uint8_t* Items_Last_b0;
    std::uint8_t* Items_End_b8;
    std::uint16_t Field_c0;
    std::uint8_t Pad_c2[2];
    std::int32_t Field_c4;
    std::uint16_t Field_c8;
    std::uint8_t Pad_ca[6];
    std::uint64_t Field_d0;
    std::uint64_t Field_d8;
    std::uint8_t Field_e0;
    std::uint8_t Pad_e1[0xf];
    std::uint8_t Rectangles_f0[0x18];   // 0x1401cb190
    std::uint8_t Primitive_108[0x40];   // 0x14026edd0
    std::uint8_t Primitive_148[0x48];   // 0x14026edd0
    std::uint8_t Field_190;
    std::uint8_t Pad_191[7];
    std::uint32_t Field_198;
    std::uint8_t Pad_19c[4];
    std::uint8_t Field_1a0;
    std::uint8_t Pad_1a1[7];
    std::uint8_t Table_1a8[0x40];       // 0x14007b260
};
static_assert(sizeof(Gui_Gadget_Listbox_VQ) == 0x1e8);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_98) == 0x98);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_a0) == 0xa0);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Items_First_a8) == 0xa8);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Items_End_b8) == 0xb8);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_c0) == 0xc0);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_c4) == 0xc4);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_c8) == 0xc8);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_d0) == 0xd0);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_d8) == 0xd8);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_e0) == 0xe0);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Rectangles_f0) == 0xf0);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Primitive_108) == 0x108);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Primitive_148) == 0x148);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_190) == 0x190);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_198) == 0x198);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Field_1a0) == 0x1a0);
static_assert(offsetof(Gui_Gadget_Listbox_VQ, Table_1a8) == 0x1a8);

// ---- region tree ----------------------------------------------------------------------

struct Region_Rect_VQ {
    float X;
    float Y;
    float Width;
    float Height;
};
static_assert(sizeof(Region_Rect_VQ) == 0x10);

// Moving entry of a region leaf: bounds at +0x28, start position +0x38, size +0x40, end
// position +0x48, object id +0x58.
struct Region_Entry_VQ {
    std::uint8_t Unknown_00[0x28];
    Region_Rect_VQ Bounds_28;
    float Start_X_38;
    float Start_Y_3c;
    float Width_40;
    float Height_44;
    float End_X_48;
    float End_Y_4c;
    std::uint8_t Unknown_50[8];
    std::uint32_t Object_Id_58;
};
static_assert(offsetof(Region_Entry_VQ, Bounds_28) == 0x28);
static_assert(offsetof(Region_Entry_VQ, Start_X_38) == 0x38);
static_assert(offsetof(Region_Entry_VQ, Width_40) == 0x40);
static_assert(offsetof(Region_Entry_VQ, End_X_48) == 0x48);
static_assert(offsetof(Region_Entry_VQ, End_Y_4c) == 0x4c);
static_assert(offsetof(Region_Entry_VQ, Object_Id_58) == 0x58);

// Region tree node: bounds, two children (inner nodes) or an entry (leaves).
struct Region_Node_VQ {
    Region_Rect_VQ Bounds_00;
    Region_Node_VQ* Child_10;
    Region_Node_VQ* Child_18;
    Region_Entry_VQ* Entry_20;
};
static_assert(offsetof(Region_Node_VQ, Child_10) == 0x10);
static_assert(offsetof(Region_Node_VQ, Child_18) == 0x18);
static_assert(offsetof(Region_Node_VQ, Entry_20) == 0x20);

// Flags of the object found by id (its pointer at +0x298): three bytes that exclude it.
struct Region_Object_Flags_VQ {
    std::uint8_t Unknown_00[0x54];
    std::uint8_t Flag_54;
    std::uint8_t Unknown_55;
    std::uint8_t Flag_56;
    std::uint8_t Flag_57;
};
static_assert(offsetof(Region_Object_Flags_VQ, Flag_54) == 0x54);
static_assert(offsetof(Region_Object_Flags_VQ, Flag_56) == 0x56);
static_assert(offsetof(Region_Object_Flags_VQ, Flag_57) == 0x57);

struct Region_Object_VQ {
    std::uint8_t Unknown_000[0x298];
    Region_Object_Flags_VQ* Flags_298;
};
static_assert(offsetof(Region_Object_VQ, Flags_298) == 0x298);

// Game object at 0x140b15418: object registry at +0x18.
struct Game_Registry_Owner_VQ {
    std::uint8_t Unknown_00[0x18];
    void* Registry_18;
};
static_assert(offsetof(Game_Registry_Owner_VQ, Registry_18) == 0x18);

// Strict overlap of the query rectangle with a child's bounds (four `sum > edge` tests).
bool Rect_Overlaps_Child_VQ(const float* rect, const Region_Node_VQ* child) {
    return (rect[0] + rect[2]) > child->Bounds_00.X && (rect[3] + rect[1]) > child->Bounds_00.Y &&
           (child->Bounds_00.Width + child->Bounds_00.X) > rect[0] && (child->Bounds_00.Height + child->Bounds_00.Y) > rect[1];
}

// ---- parser owners --------------------------------------------------------------------

// Parse owners whose name string is at +0 (CommandBarComponentClass, BinkMovieClass,
// MusicEventClass).
struct Named_Object_VQ {
    String Name_00;
};
static_assert(offsetof(Named_Object_VQ, Name_00) == 0);

// Parse owners whose name string is at +0x30 (LightningTypeManagerClass,
// GraphicDetailSettingClass).
struct Named_Object_30_VQ {
    std::uint8_t Unknown_00[0x30];
    String Name_30;
};
static_assert(offsetof(Named_Object_30_VQ, Name_30) == 0x30);

// DynamicVectorClass<std::string> (0x18 bytes): vtable, element array, active count and
// the 31-bit capacity with the heap flag in bit 31.
struct String_Dynamic_Vector_VQ {
    void* VTable_00;
    String* Vector_08;
    std::int32_t Active_Count_10;
    std::uint32_t Capacity_Flags_14;
};
static_assert(sizeof(String_Dynamic_Vector_VQ) == 0x18);
static_assert(offsetof(String_Dynamic_Vector_VQ, Vector_08) == 0x08);
static_assert(offsetof(String_Dynamic_Vector_VQ, Active_Count_10) == 0x10);
static_assert(offsetof(String_Dynamic_Vector_VQ, Capacity_Flags_14) == 0x14);

// DynamicVectorClass of string vectors at +0x318 of the command bar owner.
struct String_Group_Vector_VQ {
    void* VTable_00;
    String_Dynamic_Vector_VQ* Vector_08;
    std::int32_t Active_Count_10;
    std::uint32_t Capacity_Flags_14;
};
static_assert(sizeof(String_Group_Vector_VQ) == 0x18);

// Command bar owner of 0x14045c5d0: name at +0, pending std::vector<std::string> at
// +0x300, finished groups at +0x318.
struct Command_Bar_Groups_VQ {
    String Name_00;
    std::uint8_t Unknown_20[0x2e0];
    game_stl::Vector<String> Pending_300;
    String_Group_Vector_VQ Groups_318;
};
static_assert(offsetof(Command_Bar_Groups_VQ, Pending_300) == 0x300);
static_assert(offsetof(Command_Bar_Groups_VQ, Groups_318) == 0x318);

// Capacity field of a DynamicVectorClass word: the low 31 bits, sign-extended
// (`lea r, [x + x]; sar r, 1`).
std::int32_t Capacity_Of_VQ(std::uint32_t capacity_flags) {
    return static_cast<std::int32_t>(capacity_flags << 1) >> 1;
}

// Growth step of the inlined DynamicVectorClass::Add: capacity / 10, at least 10.
std::int32_t Growth_Step_VQ(std::int32_t capacity) {
    const std::int32_t step = capacity / 10;
    return step < 10 ? 10 : step;
}

// new[] of empty strings with the count cookie (0x140769c9c, size checked for overflow).
String* New_String_Array_VQ(std::int64_t count) {
    const auto n = static_cast<std::uint64_t>(count);
    std::uint64_t bytes = n > (~std::uint64_t{0} / 0x20) ? ~std::uint64_t{0} : n * 0x20;
    bytes = bytes + 8 < bytes ? ~std::uint64_t{0} : bytes + 8;
    auto* block = static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c, bytes));
    if (block == nullptr) return nullptr;
    block[0] = n;
    auto* strings = reinterpret_cast<String*>(block + 1);
    for (std::uint64_t index = 0; index < n; ++index) {
        strings[index].Pointer = nullptr;
        strings[index].Size = 0;
        strings[index].Capacity = 0xf;
    }
    return strings;
}

// Inlined delete[] of such an array: tidies the strings from the last one down, then
// sized delete[] (0x140769ca4) of the block with its cookie.
void Delete_String_Array_VQ(String* strings) {
    auto* block = reinterpret_cast<std::uint64_t*>(strings) - 1;
    const std::uint64_t count = block[0];
    for (std::uint64_t index = count; index != 0;) {
        --index;
        game_stl::Tidy(&strings[index]);
    }
    reimpl::call<void>(0x140769ca4, static_cast<void*>(block), (block[0] << 5) + 8);
}

// ---- surface FX ----------------------------------------------------------------------

// SurfaceFX owner: trigger index at +0x1290; 18 surface entries of 0x108 bytes from +0.
struct Surface_Fx_Owner_VQ {
    std::uint8_t Entries_0000[0x1290];
    std::int32_t Trigger_1290;
};
static_assert(offsetof(Surface_Fx_Owner_VQ, Trigger_1290) == 0x1290);

// Trigger table at 0x140b31060: highest valid index at +0x88.
struct Surface_Trigger_Table_VQ {
    std::uint8_t Unknown_00[0x88];
    std::int32_t Last_Index_88;
};
static_assert(offsetof(Surface_Trigger_Table_VQ, Last_Index_88) == 0x88);

// ---- GUI slot assignment --------------------------------------------------------------

// DynamicVectorClass<GameObjectClass*> (vtable 0x140800488) built on the stack.
struct Object_Vector_VQ {
    void* VTable_00;
    void** Vector_08;
    std::int32_t Active_Count_10;
    std::uint32_t Capacity_Flags_14;
};
static_assert(sizeof(Object_Vector_VQ) == 0x18);
static_assert(offsetof(Object_Vector_VQ, Active_Count_10) == 0x10);
static_assert(offsetof(Object_Vector_VQ, Capacity_Flags_14) == 0x14);

// Initialised as the original does: vtable, null array, the count/capacity qword zero.
void Init_Object_Vector_VQ(Object_Vector_VQ& list) {
    engine::modes::Install_Vector_Table(&list,engine::modes::Vector_Kind::Object_Pointers);
    list.Vector_08 = nullptr;
    list.Active_Count_10 = 0;
    list.Capacity_Flags_14 = 0;
}

// Inlined destructor: heap arrays (bit 31) go to HeapFree, others to operator delete.
void Release_Object_Vector_Storage_VQ(Object_Vector_VQ& list) {
    if ((list.Capacity_Flags_14 & 0x80000000u) != 0) {
        Heap_Free_VQ(list.Vector_08);
    } else {
        game_stl::Game_Delete(list.Vector_08, 0);  // rdx is a leftover; ignored (rule 8)
    }
}

// Owner of the GUI slots: the object at +0xdf0 holds the manager pointer.
struct Gui_Slot_Owner_VQ {
    std::uint8_t Unknown_000[0xdf0];
    void** Manager_Holder_df0;
};
static_assert(offsetof(Gui_Slot_Owner_VQ, Manager_Holder_df0) == 0xdf0);

// GUI state of an object: index at +8, shown flag at +0x32.
struct Gui_State_VQ {
    std::uint8_t Unknown_00[8];
    std::int32_t Gui_Index_08;
    std::uint8_t Unknown_0c[0x26];
    std::uint8_t Shown_32;
};
static_assert(offsetof(Gui_State_VQ, Gui_Index_08) == 0x08);
static_assert(offsetof(Gui_State_VQ, Shown_32) == 0x32);

struct Gui_Object_VQ {
    std::uint8_t Unknown_000[0x50];
    std::uint32_t Id_50;
    std::uint8_t Unknown_054[0x15c];
    Gui_State_VQ* Gui_State_1b0;
};
static_assert(offsetof(Gui_Object_VQ, Id_50) == 0x50);
static_assert(offsetof(Gui_Object_VQ, Gui_State_1b0) == 0x1b0);

// Cached owner value (0x1403956c0): player id at +4.
struct Owner_Value_VQ {
    std::uint8_t Unknown_00[4];
    std::int32_t Player_04;
};
static_assert(offsetof(Owner_Value_VQ, Player_04) == 4);

// ---- script value printer ------------------------------------------------------------

// Script value: kind from slot 5; children vector, number, integer or string at +0x10.
struct Script_Value_VQ {
    void* VTable_00;
    std::uint8_t Unknown_08[8];
    union {
        struct {
            void** First;
            void** Last;
        } Children_10;
        String Text_10;
        double Number_10;
        std::int32_t Integer_10;
    };
};
static_assert(offsetof(Script_Value_VQ, Children_10) == 0x10);
static_assert(offsetof(Script_Value_VQ, Text_10) == 0x10);

using Print_Value_Fn_VQ = void (*)(void*, std::uint32_t, void*);

// Line "<name>: <value>" for kinds 4 (double, "%f"), 10 (int, "%d") and 6 (string), written
// to the console (AIDiagnosticsManager 0x14004faa0, Print 0x140475c90); kind 2 recurses
// over the children between AddRef / Release.
template <std::uintptr_t Buffer, Print_Value_Fn_VQ Recurse>
void Print_Script_Value_VQ(void* self, std::uint32_t key, void* raw) {
    auto* value = static_cast<Script_Value_VQ*>(raw);
    // Signature from call site 1406e0fb8: RCX value, RDX key and R8 value are this
    // function's parameters left untouched; the kind is read as EAX.
    const std::uint32_t kind = Slot_VQ<std::uint32_t (*)(void*, std::uint32_t, void*)>(raw, 5)(raw, key, raw);
    if (kind == 2) {
        // Slots 0 / 1 (AddRef / Release) with RCX only (1406e15fc, 1406e1647).
        Slot_VQ<void (*)(void*)>(raw, 0)(raw);
        std::uint32_t index = 0;
        if ((value->Children_10.Last - value->Children_10.First) != 0) {
            do {
                void* child = value->Children_10.First[index];
                if (child != nullptr) Recurse(self, key, child);
                ++index;
            } while (static_cast<std::uint64_t>(index) <
                     static_cast<std::uint64_t>(value->Children_10.Last - value->Children_10.First));
        }
        Slot_VQ<void (*)(void*)>(raw, 1)(raw);
        return;
    }
    if (kind != 4 && kind != 6 && kind != 10) return;

    void* symbols = *reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    // Signature from call sites 1406e1059 / 1406e121a / 1406e146e: RCX symbols, RDX the
    // name's return buffer, R8D key; the name string comes back in RAX.
    using Name_Fn = void* (*)(void*, void*, std::uint32_t);

    if (kind == 6) {
        String separator;
        separator.Pointer = nullptr;
        separator.Buffer[0] = ':';
        separator.Buffer[1] = ' ';
        separator.Capacity = 0xf;
        separator.Size = 2;
        separator.Buffer[2] = 0;
        String name;
        void* name_text = Slot_VQ<Name_Fn>(symbols, 5)(symbols, &name, key);
        String prefix;
        // RDX is an uninitialised home byte (unused allocator argument): 0.
        leaf::Concatenate_Moved_Strings_SV(&prefix, 0, name_text, &separator);
        String* joined = Append_VQ(&prefix, Data_VQ(value->Text_10), value->Text_10.Size);
        String line;
        Move_String_VQ(&line, joined);
        leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(), &line);
        game_stl::Tidy(&line);
        game_stl::Tidy(&prefix);
        game_stl::Tidy(&name);
        game_stl::Tidy(&separator);
        return;
    }

    char* buffer = reimpl::at<char>(Buffer);
    if (kind == 10) {
        leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, "%d", value->Integer_10);
    } else {
        leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, "%f", value->Number_10);
    }
    String number;
    Init_String_VQ(number);
    leaf::Assign_String_TA(&number, buffer, std::strlen(buffer));
    String separator;
    separator.Pointer = nullptr;
    separator.Buffer[0] = ':';
    separator.Buffer[1] = ' ';
    separator.Capacity = 0xf;
    separator.Size = 2;
    separator.Buffer[2] = 0;
    String name;
    void* name_text = Slot_VQ<Name_Fn>(symbols, 5)(symbols, &name, key);
    String prefix;
    leaf::Concatenate_Moved_Strings_SV(&prefix, 0, name_text, &separator);
    String line;
    leaf::Concatenate_Moved_Strings_SV(&line, 0, &prefix, &number);
    leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(), &line);
    game_stl::Tidy(&line);
    game_stl::Tidy(&prefix);
    game_stl::Tidy(&name);
    game_stl::Tidy(&separator);
    game_stl::Tidy(&number);
}

}  // namespace

namespace leaf {

// ---- 0x1401cb360 ----------------------------------------------------------------------
// GUIGadgetListboxClass scalar deleting destructor: member teardown, then the base
// GUIGadgetClass destructor (0x1401e3cb0); frees the 0x1e8 bytes when flags bit 0 is set.
void* Delete_Gui_Gadget_Listbox_VQ(void* self, std::uint32_t flags) {return engine::ui::Delete_Listbox(self,flags);}
REIMPL_REPLACE(0x1401cb360, leaf::Delete_Gui_Gadget_Listbox_VQ);

// ---- 0x14016eb70 ----------------------------------------------------------------------
// std::_Sort_unchecked of (payload, float key) pairs ascending by key (empty predicate in
// r9b). Partition 0x14016da70; heap pops through 0x14016dfd0; insertion sort and
// make-heap inlined. Comparisons keep the original's NaN directions.
void Sort_Ascending_Key_Pairs_VQ(void* first, void* last, std::int64_t ideal, std::uint8_t pred) {
    const auto take_left = [](const Key_Pair_VQ& left, const Key_Pair_VQ& right) { return left.Key_04 > right.Key_04; };
    const auto rises = [](const Key_Pair_VQ& value, const Key_Pair_VQ& parent) { return value.Key_04 > parent.Key_04; };
    Sort_Unchecked_VQ(
        static_cast<Key_Pair_VQ*>(first), static_cast<Key_Pair_VQ*>(last), ideal,
        [](Key_Pair_VQ** middle, Key_Pair_VQ* a, Key_Pair_VQ* b) { leaf::Partition_Ascending_Float_Pairs_LI(middle, a, b); },
        [pred](Key_Pair_VQ* a, Key_Pair_VQ* b, std::int64_t next) { Sort_Ascending_Key_Pairs_VQ(a, b, next, pred); },
        [](Key_Pair_VQ* a, Key_Pair_VQ* b) {
            Insertion_Sort_Keys_VQ(
                a, b, [](const Key_Pair_VQ& value, const Key_Pair_VQ& head) { return !(value.Key_04 >= head.Key_04); },
                [](const Key_Pair_VQ& value, const Key_Pair_VQ& previous) { return !(value.Key_04 >= previous.Key_04); });
        },
        [&](Key_Pair_VQ* a, Key_Pair_VQ* b) {
            Make_Key_Heap_VQ(a, b, take_left, rises);
            if (b - a < 2) return;
            for (Key_Pair_VQ* position = b - 1;;) {
                Key_Pair_VQ value = *position;
                *position = *a;
                const std::int64_t bytes = reinterpret_cast<std::uint8_t*>(position) - reinterpret_cast<std::uint8_t*>(a);
                reimpl::original<void (*)(void*, std::int64_t, std::int64_t, const void*)>(0x14016dfd0)(a, 0, bytes >> 3,
                                                                                                         &value);
                --position;
                if ((bytes & ~std::int64_t{7}) < 0x10) break;
            }
        });
}
REIMPL_REPLACE(0x14016eb70, leaf::Sort_Ascending_Key_Pairs_VQ);

// ---- 0x14016e1c0 ----------------------------------------------------------------------
// std::_Sort_unchecked of key pairs descending by key. Partition 0x14016cbf0; insertion
// sort, make-heap and sort-heap all inlined.
// ---- 0x1405aabf0 ----------------------------------------------------------------------
// std::_Sort_unchecked of (payload, float) pairs descending by the second float.
// Partition 0x1405aa4d0; the rest inlined. The heap's rise test is `parent > value`.
void Sort_Descending_Second_Floats_VQ(void* first, void* last, std::int64_t ideal, std::uint8_t pred) {
    const auto take_left = [](const Key_Pair_VQ& left, const Key_Pair_VQ& right) { return right.Key_04 > left.Key_04; };
    const auto rises = [](const Key_Pair_VQ& value, const Key_Pair_VQ& parent) { return parent.Key_04 > value.Key_04; };
    Sort_Unchecked_VQ(
        static_cast<Key_Pair_VQ*>(first), static_cast<Key_Pair_VQ*>(last), ideal,
        [](Key_Pair_VQ** middle, Key_Pair_VQ* a, Key_Pair_VQ* b) { leaf::Partition_Second_Float_OF(middle, a, b); },
        [pred](Key_Pair_VQ* a, Key_Pair_VQ* b, std::int64_t next) { Sort_Descending_Second_Floats_VQ(a, b, next, pred); },
        [](Key_Pair_VQ* a, Key_Pair_VQ* b) {
            Insertion_Sort_Keys_VQ(
                a, b, [](const Key_Pair_VQ& value, const Key_Pair_VQ& head) { return value.Key_04 > head.Key_04; },
                [](const Key_Pair_VQ& value, const Key_Pair_VQ& previous) { return value.Key_04 > previous.Key_04; });
        },
        [&](Key_Pair_VQ* a, Key_Pair_VQ* b) {
            Make_Key_Heap_VQ(a, b, take_left, rises);
            Sort_Key_Heap_VQ(a, b, take_left, rises);
        });
}
REIMPL_REPLACE(0x1405aabf0, leaf::Sort_Descending_Second_Floats_VQ);

// ---- 0x140720eb0 ----------------------------------------------------------------------
// std::_Sort_unchecked of InstantiatedGoalClass smart pointers (RefCountClass: slot 0
// AddRef 0x1401f92b0, slot 1 Release 0x1401f92c0; RCX only, result ignored). The heap
// pop moves the last element out with a reference, assigns the root into its place and
// re-adjusts (0x140720cf0), then drops the moved reference.
void Sort_Instantiated_Goals_VQ(void** first, void** last, std::int64_t ideal, bool (*compare)(void**, void**)) {
    Sort_Unchecked_VQ(
        first, last, ideal,
        [compare](void*** middle, void** a, void** b) {
            leaf::Partition_Instantiated_Goals_PW(reinterpret_cast<void***>(middle), a, b, compare);
        },
        [compare](void** a, void** b, std::int64_t next) { Sort_Instantiated_Goals_VQ(a, b, next, compare); },
        [compare](void** a, void** b) { leaf::Insertion_Sort_Goals_OO(a, b, compare); },
        [compare](void** a, void** b) {
            leaf::Make_Goal_Heap_OO(a, b, compare);
            if (Span_Bytes_VQ(a, b) < 0x10) return;
            for (void** position = b - 1;;) {
                void* value = *position;
                if (value != nullptr) Slot_VQ<void (*)(void*)>(value, 0)(value);
                void* current = *position;
                if (current != *a) {
                    if (current != nullptr) Slot_VQ<void (*)(void*)>(current, 1)(current);
                    void* root = *a;
                    *position = root;
                    if (root != nullptr) Slot_VQ<void (*)(void*)>(root, 0)(root);
                }
                leaf::Adjust_Goal_Heap_OO(a, 0, static_cast<std::uint64_t>(position - a), &value, compare);
                if (value != nullptr) Slot_VQ<void (*)(void*)>(value, 1)(value);
                --position;
                if (Span_Bytes_VQ(a, position + 1) < 0x10) break;
            }
        });
}
REIMPL_REPLACE(0x140720eb0, leaf::Sort_Instantiated_Goals_VQ);

// ---- 0x1406b1b20 ----------------------------------------------------------------------
// Region tree query: an inner node tests both children whose bounds overlap the query
// rectangle (the first hit returns true). A leaf skips entries whose object id is one of
// the two skipped ids or whose object (registry lookup) has one of its three exclusion
// flags set; otherwise its moving bounds at the clamped fraction (start + (end - start) *
// t, t in [0, 1]) must overlap the rectangle strictly.
bool Region_Tree_Overlaps_VQ(void* raw, const float* rect, float fraction, std::int32_t skip_a, std::int32_t skip_b) {
    auto* node = static_cast<Region_Node_VQ*>(raw);
    if (node->Entry_20 == nullptr) {
        Region_Node_VQ* first = node->Child_10;
        if (Rect_Overlaps_Child_VQ(rect, first) && Region_Tree_Overlaps_VQ(first, rect, fraction, skip_a, skip_b)) {
            return true;
        }
        Region_Node_VQ* second = node->Child_18;
        if (Rect_Overlaps_Child_VQ(rect, second)) return Region_Tree_Overlaps_VQ(second, rect, fraction, skip_a, skip_b);
        return false;
    }
    const std::uint32_t id = node->Entry_20->Object_Id_58;
    if (static_cast<std::int32_t>(id) == skip_a || static_cast<std::int32_t>(id) == skip_b) return false;
    auto* game = *engine::modes::Manager_Field<Game_Registry_Owner_VQ*,0x38>();
    auto* object = static_cast<Region_Object_VQ*>(collision::Find_Object_By_Id(game->Registry_18, id));
    if (object != nullptr) {
        Region_Object_Flags_VQ* flags = object->Flags_298;
        if (flags != nullptr && (flags->Flag_54 != 0 || flags->Flag_56 != 0 || flags->Flag_57 != 0)) return false;
    }
    Region_Entry_VQ* entry = node->Entry_20;
    if (!reimpl::original<bool (*)(const float*, const float*)>(0x1406b4100)(rect, &entry->Bounds_28.X)) return false;
    float t;
    if (0.0f > fraction) {
        t = 0.0f;
    } else {
        t = 1.0f < fraction ? 1.0f : fraction;  // minss 1.0 (0x1407ffaf8), fraction
    }
    const float x = (entry->End_X_48 - entry->Start_X_38) * t + entry->Start_X_38;
    const float y = (entry->End_Y_4c - entry->Start_Y_3c) * t + entry->Start_Y_3c;
    if (!((x + entry->Width_40) > rect[0])) return false;
    if (!((y + entry->Height_44) > rect[1])) return false;
    if (!((rect[2] + rect[0]) > x)) return false;
    if (!((rect[3] + rect[1]) > y)) return false;
    return true;
}
REIMPL_REPLACE(0x1406b1b20, leaf::Region_Tree_Overlaps_VQ);

// ---- 0x140445450 ----------------------------------------------------------------------
// AudioConstantsClass::Parse_Database_Entry walk: for each node, name and text; a "TBD"
// value is reported and cleared, any other non-empty value goes to the property table
// (0x140517d10 on 0x140b38c10) and is reported when unprocessed. Children are parsed at
// depth + 1 (counter 0x140b30340); at depth 0 only the first node is parsed.
void Parse_Audio_Constants_Entries_VQ(void* self, void* cursor) {
    if (cursor) audio::Parse_Audio_Constants(*static_cast<audio::AudioConstants*>(self), *static_cast<engine_xml::Document*>(cursor));
}
REIMPL_REPLACE(0x140445450, leaf::Parse_Audio_Constants_Entries_VQ);

// ---- 0x14034d5a0 ----------------------------------------------------------------------
// CommandBarComponentClass::Parse_Database_Entry walk. At depth 0 (counter 0x140b2bca8)
// the "Name" attribute becomes the component's name; then as 0x140445450 with property
// table 0x1405182a0 and the component name in the messages.
void Parse_Command_Bar_Component_Entries_VQ(void* self, void* cursor) {
    if (!cursor) return;
    auto& document=*static_cast<engine_xml::Document*>(cursor);
    auto* selected=document.Selected;
    auto* owner=static_cast<Named_Object_VQ*>(self);
    struct Text {
        String Value;
        Text(){Init_String_VQ(Value);}
        ~Text(){game_stl::Tidy(&Value);}
    };
    // Depth belongs to this walk, including reentrant parses. Restore the caller's
    // selection on failure; constructor rollback retires all accumulated settings.
    try {
        std::string attribute;
        leaf::Lookup_Text_Attribute_BP(cursor,"Name",&attribute);
        leaf::Assign_String_TA(&owner->Name_00,attribute.data(),attribute.size());
        auto walk=[&](auto&& recurse,unsigned depth)->void {
            for (;;) {
                Text name,value;
                std::string nativeName,nativeValue;
                leaf::Xml_Cursor_Get_Name(cursor,&nativeName);
                leaf::Xml_Cursor_Get_Text(cursor,&nativeValue);
                leaf::Assign_String_TA(&name.Value,nativeName.data(),nativeName.size());
                leaf::Assign_String_TA(&value.Value,nativeValue.data(),nativeValue.size());
                if(value.Value.Size) {
                    if(Is_Tbd_VQ(value.Value)) {
                        Debug_Printf("Warning: CommandBarComponentClass::Parse_Database_Entry() - %s key %s value is TBD.\012",Data_VQ(owner->Name_00),Data_VQ(name.Value));
                        Clear_Value_VQ(value.Value);
                    } else if(!static_cast<std::uint8_t>(statics::Script_Dispatch_Thunk<0x140a38dd0,0x50,103>(
                        static_cast<void*>(foundation::Property_Indexes()),Address_VQ(&name.Value),Address_VQ(&value.Value),Address_VQ(self),Address_VQ(cursor),false))) {
                        Debug_Printf("Warning: CommandBarComponentClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\012",Data_VQ(name.Value),Data_VQ(owner->Name_00));
                    }
                }
                if(engine_xml::Has_Children(cursor)) {
                    auto entered=static_cast<std::int32_t>(leaf::Xml_Cursor_Enter_First_Child_KS_Entry(cursor));
                    if(entered>=0 && entered!=1) {
                        recurse(recurse,depth+1);
                        leaf::Xml_Cursor_Exit_To_Parent_KS_Entry(cursor);
                    }
                }
                if(!depth || leaf::Xml_Cursor_Next_Sibling(cursor)!=0)return;
            }
        };
        walk(walk,0);
    } catch(...) {document.Selected=selected;throw;}
}
REIMPL_REPLACE(0x14034d5a0, leaf::Parse_Command_Bar_Component_Entries_VQ);

// Parse walk with upper-cased name attribute, entry names and values (0x1405dbf90,
// 0x140481eb0): the object name is the string `Name`.
template <std::uintptr_t CounterVa, std::uintptr_t KeyVa, std::uintptr_t TbdVa, std::uintptr_t UnprocessedVa,
          class Dispatch, class Recurse>
void Parse_Uppercase_Entries_VQ(void* self, void* cursor, String* object_name, Dispatch dispatch, Recurse recurse) {
    char buffer[0x400];
    if (*reimpl::at<std::int32_t>(CounterVa) == 0) {
        Load_Object_Name_VQ(cursor, KeyVa, object_name, true, buffer);
    }
    for (;;) {
        String name;
        Init_String_VQ(name);
        leaf::Xml_Cursor_Get_Name(cursor, reinterpret_cast<std::string*>(&name));
        Uppercase_Short_VQ(name, buffer);
        String value;
        Init_String_VQ(value);
        leaf::Xml_Cursor_Get_Text(cursor, reinterpret_cast<std::string*>(&value));
        Uppercase_Short_VQ(value, buffer);
        if (value.Size != 0) {
            if (Is_Tbd_VQ(value)) {
                Debug_Printf(reimpl::at<const char>(TbdVa), Data_VQ(name));
                Clear_Value_VQ(value);
            } else if (static_cast<std::uint8_t>(dispatch(&name, &value)) == 0) {
                Debug_Printf(reimpl::at<const char>(UnprocessedVa), Data_VQ(name), Data_VQ(*object_name));
            }
        }
        const std::int32_t depth = Parse_Children_VQ(cursor, CounterVa, [&] { recurse(self, cursor); });
        if (depth <= 0) {
            game_stl::Tidy(&value);
            game_stl::Tidy(&name);
            return;
        }
        const std::uint32_t next = leaf::Xml_Cursor_Next_Sibling(cursor);
        game_stl::Tidy(&value);
        game_stl::Tidy(&name);
        if (next != 0) return;
    }
}

// ---- 0x1405dbf90 ----------------------------------------------------------------------
// BinkMovieClass::Parse_Database_Entry walk (counter 0x140b3967c, "Name", name at +0,
// property table 0x140517e50).
void Parse_Bink_Movie_Entries_VQ(void* self, void* cursor) {engine::resources::Parse_Movie_Definition(self,cursor);}
REIMPL_REPLACE(0x1405dbf90, leaf::Parse_Bink_Movie_Entries_VQ);

// ---- 0x140481eb0 ----------------------------------------------------------------------
// LightningTypeManagerClass::Parse_Database_Entry walk (counter 0x140b3126c, "name", name
// at +0x30, property table 0x1405191f0).
void Parse_Lightning_Type_Entries_VQ(void* self, void* cursor) {engine::graphics::Parse_Lightning_Template(self,cursor);}
REIMPL_REPLACE(0x140481eb0, leaf::Parse_Lightning_Type_Entries_VQ);

// ---- 0x140521c40 ----------------------------------------------------------------------
// MusicEventClass::Parse_Database_Entry walk (counter 0x140b39048, "Name" at depth 0).
// The TBD test has no separate empty test. A node with children whose "SubObjectList"
// attribute is "Yes" goes to the property table under its own name (name passed as the
// value too) instead of being descended into.
void Parse_Music_Event_Entries_VQ(void* self, void* cursor) {
    audio::Parse_Music_Event(*static_cast<audio::Music_Event*>(self), cursor);
}
REIMPL_REPLACE(0x140521c40, leaf::Parse_Music_Event_Entries_VQ);

// ---- 0x14045c5d0 ----------------------------------------------------------------------
// CommandBarComponentClass (group variant) Parse_Database_Entry walk (counter 0x140b30738,
// "Name" at depth 0, property table 0x140519d80). After each processed value the pending
// std::vector<std::string> at +0x300 is copied into a new DynamicVectorClass<std::string>
// (the original's inlined Add: growth max(capacity / 10, 10), new[] with count cookie),
// that vector is appended to the groups at +0x318 (operator= into the new element), and
// the pending vector is cleared. The local vector starts with capacity word 0 and no path
// sets its heap bit, so its HeapAlloc / HeapReAlloc / HeapFree branches never run; its
// capacity only grows from 0 by at least 10, so the "new capacity 0" branch never runs.
void Parse_Command_Bar_Group_Entries_VQ(void* self,void* cursor) {
 if(!cursor)return;
 auto* owner=static_cast<Command_Bar_Groups_VQ*>(self);auto& depth=engine::story::Definition_Parse_Depth();
 // XML cursor getters construct host-CRT strings; retain that allocator for
 // their local lifetime, exposing the native layout only to property dispatch.
 struct Text {std::string Storage;String& Value;Text():Value(*reinterpret_cast<String*>(&Storage)){} };
 if(!depth){Text attribute;leaf::Lookup_Text_Attribute_BP(cursor,"Name",&attribute.Value);leaf::Assign_String_TA(&owner->Name_00,attribute.Value.c_str(),attribute.Value.Size);}
 for(;;){
  Text name,value;leaf::Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(&name.Value));leaf::Xml_Cursor_Get_Text(cursor,reinterpret_cast<std::string*>(&value.Value));
  if(value.Value.Size){
   if(Is_Tbd_VQ(value.Value)){Debug_Printf("Warning: CommandBarComponentClass::Parse_Database_Entry() - %s key %s value is TBD.\015\012",Data_VQ(owner->Name_00),Data_VQ(name.Value));Clear_Value_VQ(value.Value);}
   else{
    if(!static_cast<std::uint8_t>(statics::Script_Dispatch_Thunk<0x140a3faf0,0x220,39>(foundation::Property_Indexes(),Address_VQ(&name.Value),Address_VQ(&value.Value),Address_VQ(self),Address_VQ(cursor),false)))Debug_Printf("Warning: CommandBarComponentClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\015\012",Data_VQ(name.Value),Data_VQ(owner->Name_00));
    auto& pending=owner->Pending_300;
    if(pending.First!=pending.Last){engine::story::Append_String_Group(*reinterpret_cast<engine::story::String_Groups*>(&owner->Groups_318),pending.First,static_cast<std::int32_t>(pending.Last-pending.First));for(auto* p=pending.First;p!=pending.Last;++p)game_stl::Tidy(p);pending.Last=pending.First;}
   }
  }
  if(engine_xml::Has_Children(cursor)){
   const auto entered=static_cast<std::int32_t>(leaf::Xml_Cursor_Enter_First_Child_KS_Entry(cursor));
   if(entered>=0&&entered!=1){++depth;struct Leave{void* Cursor;std::int32_t& Depth;~Leave(){leaf::Xml_Cursor_Exit_To_Parent_KS_Entry(Cursor);--Depth;}}leave{cursor,depth};Parse_Command_Bar_Group_Entries_VQ(self,cursor);}
  }
  if(depth<=0||leaf::Xml_Cursor_Next_Sibling(cursor)!=0)return;
 }
}
REIMPL_REPLACE(0x14045c5d0, leaf::Parse_Command_Bar_Group_Entries_VQ);

// ---- 0x140606780 ----------------------------------------------------------------------
// GraphicDetailSettingClass::Parse_Database_Entry walk (counter 0x140b397e4, upper-cased
// "name" attribute into the name at +0x30, names and values upper-cased). A BASED_ON
// entry copies the named setting (crc32 of the value, map lookup 0x14025e6c0 into the
// object) and pops up a warning when it does not exist; other entries go to the property
// table 0x140518d90.


// ---- 0x1405ed430 ----------------------------------------------------------------------
// SurfaceFXEventClass::Parse_Database_Entry walk (counter 0x140b39690). At depth 0 the
// upper-cased "name" attribute selects the trigger through the table at 0x140b31060
// (slot 3) into +0x1290, with a popup for an unsupported trigger, and the current surface
// entry (0x140b39688) is cleared. A SURFACE_SETTINGS node selects the entry of its named
// surface type (0x140356f60 takes a string copy by value; 18 entries of 0x108 bytes);
// other nodes go to the current entry (0x1405ec2e0).
void Parse_Surface_Fx_Entries_VQ(void* self, void* cursor) {engine::graphics::Parse_Surface_FX(self,cursor);}
REIMPL_REPLACE(0x1405ed430, leaf::Parse_Surface_Fx_Entries_VQ);

// ---- 0x1403cb630 ----------------------------------------------------------------------
// Assigns a GUI slot to an object. The manager (self+0xdf0) gives the objects of `kind`;
// the contained objects of those owned by the current player mark their slots in a
// 128-entry table (0x1403ca290). The requested slot is taken when free (or the object's
// own) or held by an object of the same owner; otherwise the nearest free slot below,
// then above (up to the kind's limit) is taken; failing that, unless no_retry, all slots
// are cleared and the assignment is retried once. Each assignment posts a SetGuiIndex
// event when the index is the special value or the object is shown, and sets the index;
// a direct assignment also moves the other contained objects of the same owner.
std::int32_t Assign_Gui_Slot_VQ(void* self, void* raw, std::int32_t kind, std::int32_t slot, std::uint8_t no_retry) {
    if (!self || !raw || kind<0 || kind>=3 || slot<0 || slot>=128) return -1;
    auto* owner = static_cast<Gui_Slot_Owner_VQ*>(self);
    auto* object = static_cast<Gui_Object_VQ*>(raw);
    if (!owner->Manager_Holder_df0 || !*owner->Manager_Holder_df0) return -1;
    void* manager = *owner->Manager_Holder_df0;
    // Signature from call site 1403cb68a: RCX manager, EDX 3; R8D kind and R9D slot are
    // this function's parameters left untouched. The result (RAX) is the source object.
    void* source = Slot_VQ<void* (*)(void*, std::uint32_t, std::int32_t, std::int32_t)>(manager, 2)(manager, 3, kind, slot);
    Object_Vector_VQ objects;
    Init_Object_Vector_VQ(objects);
    leaf::Collect_Objects_By_Tag_BU(source, manager, kind, &objects);
    std::int32_t result;
    if (objects.Active_Count_10 == 0) {
        result = -1;
    } else {
        const std::int32_t player = leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
        const std::int32_t category = engine::ui::Contained_Widget_Bases[kind];
        const auto available = Owned_Named_Category_Count(category);
        const std::int32_t limit = available>128 ? 128 : available;
        Object_Vector_VQ contained;
        Init_Object_Vector_VQ(contained);
        void* object_owner = leaf::Tail_To_1403973b0_If_Nonnull(self, raw);
        std::uint64_t slots[0x80];
        std::memset(slots, 0, sizeof slots);
        for (std::int32_t index = 0; index < objects.Active_Count_10; ++index) {
            auto* value = static_cast<Owner_Value_VQ*>(leaf::Get_Cached_Owner_Value_KR(objects.Vector_08[index]));
            if (value->Player_04 == player) leaf::Append_Contained_Objects_CF(objects.Vector_08[index], &contained, 1);
        }
        for (std::int32_t index = 0; index < contained.Active_Count_10; ++index) {
            auto* other = static_cast<Gui_Object_VQ*>(contained.Vector_08[index]);
            if (!other || other == object) continue;
            Gui_State_VQ* state = other->Gui_State_1b0;
            if (state == nullptr) continue;
            const std::int32_t taken = state->Gui_Index_08;
            if (taken < 0 || taken == *engine::config::Game_Constants_Field<std::int32_t,0x120b0>()) continue;
            leaf::Place_Grid_Texture_KY(self, other, slots, taken, category, 1);
        }

        bool direct = false;
        const auto occupant = static_cast<std::uintptr_t>(slots[slot]);
        if (occupant == 0 || occupant == reinterpret_cast<std::uintptr_t>(raw)) {
            if (leaf::Place_Grid_Texture_KY(self, object, slots, slot, category, 1)) direct = true;
        } else if (occupant != 1 &&
                   leaf::Tail_To_1403973b0_If_Nonnull(self, reinterpret_cast<void*>(occupant)) == object_owner) {
            direct = true;
        }

        if (direct) {
            Dispatch_GUI_Index_AD(object, slot);
            for (std::int32_t index = 0; index < contained.Active_Count_10; ++index) {
                if (contained.Vector_08[index] == raw) continue;
                if (leaf::Tail_To_1403973b0_If_Nonnull(self, contained.Vector_08[index]) != object_owner) continue;
                auto* other = static_cast<Gui_Object_VQ*>(contained.Vector_08[index]);
                Dispatch_GUI_Index_AD(other, slot);
            }
            result = slot;
        } else {
            std::int32_t found = -1;
            bool placed = false;
            for (std::int32_t index = slot - 1; index >= 0; --index) {
                if (leaf::Place_Grid_Texture_KY(self, object, slots, index, category, 1)) {
                    found = index;
                    placed = true;
                    break;
                }
            }
            if (!placed) {
                for (std::int32_t index = slot + 1; index < limit; ++index) {
                    if (leaf::Place_Grid_Texture_KY(self, object, slots, index, category, 1)) {
                        found = index;
                        placed = true;
                        break;
                    }
                }
            }
            if (placed) {
                Dispatch_GUI_Index_AD(object, found);
                result = found;
            } else if (no_retry != 0) {
                result = -1;
            } else {
                for (std::int32_t index = 0; index < objects.Active_Count_10; ++index) {
                    leaf::Clear_Contained_GUI_Indices_SZ(self, objects.Vector_08[index]);
                }
                result = Assign_Gui_Slot_VQ(self, raw, kind, slot, 1);
            }
        }

        if (contained.Vector_08 != nullptr) {
            Release_Object_Vector_Storage_VQ(contained);
            contained.Capacity_Flags_14 &= 0x80000000u;
            contained.Vector_08 = nullptr;
            contained.Active_Count_10 = 0;
        }
    }
    if (objects.Vector_08 != nullptr) Release_Object_Vector_Storage_VQ(objects);
    return result;
}
REIMPL_REPLACE(0x1403cb630, leaf::Assign_Gui_Slot_VQ);

// ---- 0x1406dd5b0 / 0x1406e0f90 ------------------------------------------------------
// Script value printers of one family (siblings 0x14064e620 and others): identical code
// with their own format buffers (0x140b3ac20, 0x140b3acb0).
void Print_Script_Value_A_VQ(void* self, std::uint32_t key, void* value) {
    Print_Script_Value_VQ<0x140b3ac20, &Print_Script_Value_A_VQ>(self, key, value);
}
REIMPL_REPLACE(0x1406dd5b0, leaf::Print_Script_Value_A_VQ);

void Print_Script_Value_B_VQ(void* self, std::uint32_t key, void* value) {
    Print_Script_Value_VQ<0x140b3acb0, &Print_Script_Value_B_VQ>(self, key, value);
}
REIMPL_REPLACE(0x1406e0f90, leaf::Print_Script_Value_B_VQ);

}  // namespace leaf
