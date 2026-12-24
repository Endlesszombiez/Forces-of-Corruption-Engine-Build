#include "game/net/float_quantizer.hpp"
// Leaf group leaf_jb: small original routines from leaf_jb/ASSIGNMENT.txt that
// earlier workers skipped. Every direct callee is recovered and called through its
// recovered routine (statics templates, leaf:: entry points, ChunkReaderClass::Read),
// or through reimpl::call when it is still original code. Original names are unknown
// for most of them; the names describe what each routine does.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/statics/static_templates.hpp"

namespace {

// ---- 0x140238a70 ------------------------------------------------------------
// Original name unknown. Constructs an owner of a node chain: two zeroed words,
// then one 0x80-byte sentinel node (self-linked, flag bytes 1 and 1 at +0x18 and
// +0x19) becomes the head, the chain release (0x140239660) runs on it (a no-op for
// a flagged node), the node is re-linked to itself, and the count is zeroed again.
struct Sentinel_Node_80 {
    Sentinel_Node_80* Next_00;
    Sentinel_Node_80* Prev_08;
    Sentinel_Node_80* Child_10;
    std::uint8_t Flag_18;
    std::uint8_t Flag_19;
    std::uint8_t Pad_1a[0x66];
};
static_assert(sizeof(Sentinel_Node_80) == 0x80);
static_assert(offsetof(Sentinel_Node_80, Child_10) == 0x10);
static_assert(offsetof(Sentinel_Node_80, Flag_19) == 0x19);

struct Node_Chain_Owner {
    Sentinel_Node_80* Head_00;
    std::uint64_t Count_08;
};
static_assert(sizeof(Node_Chain_Owner) == 0x10);



// Range setup reviewed against 0x1402418b0; its CRT dependency was ceil.
void Init_Float_Range_Quantizer(void* self, float minimum, float maximum, float step) {
    net::Initialize_Float_Range(self, minimum, maximum, step);
}
REIMPL_REPLACE(0x1402418b0, Init_Float_Range_Quantizer);

// ---- 0x140241b30 ------------------------------------------------------------
// Original name unknown. Destroys the 0x40-byte object in rdx (rcx is unused) whose list head (at +0x30) is
// released through the list template, then its game string at +0x10 is tidied and
// the object is freed with the sized delete (0x40).
struct String_List_Object_40 {
    std::uint8_t Pad_00[0x10];
    statics::GameString Text_10;
    void* List_30;
    std::uint8_t Pad_38[0x8];
};
static_assert(sizeof(String_List_Object_40) == 0x40);
static_assert(offsetof(String_List_Object_40, Text_10) == 0x10);
static_assert(offsetof(String_List_Object_40, List_30) == 0x30);

void Destroy_String_List_Object_40(void* /*rcx: unused*/, String_List_Object_40* self) {
    statics::Destroy_List_Releasing<0x10, 0x18>(&self->List_30);
    statics::Tidy_Game_String(&self->Text_10);
    statics::Game_Delete(self, 0x40);
}
REIMPL_REPLACE(0x140241b30, Destroy_String_List_Object_40);

// ---- 0x140246f10 ------------------------------------------------------------
// Original name unknown. Reads a one-byte flag from the chunk reader at +0xc8 into
// the byte at +0xe0 and reports the count read through out (sign-extended to 64
// bits). Returns the address of the flag byte when the count is nonzero, else null.
// The original zero-initializes the count, calls ChunkReaderClass::Read(dst, 1, &count)
// (non-virtual, 0x140220730) and fails with a null result when the read fails.
struct Read_Gate_Owner {
    std::uint8_t Pad_00[0xc8];
    ChunkReaderClass* Reader_C8;
    std::uint8_t Pad_d0[0x10];
    std::uint8_t Value_E0;
};
static_assert(offsetof(Read_Gate_Owner, Reader_C8) == 0xc8);
static_assert(offsetof(Read_Gate_Owner, Value_E0) == 0xe0);

void* Read_One_Byte_Gate(void* /*rcx: overwritten before use*/, Read_Gate_Owner* self, std::int64_t* out) {
    std::int32_t count = 0;
    if (!self->Reader_C8->ChunkReaderClass::Read(&self->Value_E0, 1, &count)) {
        return nullptr;
    }
    *out = static_cast<std::int64_t>(count);
    return count != 0 ? &self->Value_E0 : nullptr;
}
REIMPL_REPLACE(0x140246f10, Read_One_Byte_Gate);

// ---- 0x140250620 ------------------------------------------------------------
// Original name unknown. Initializes count 0x50-byte records at base: each holds
// two empty game strings (at +0x08 and +0x30), everything else zero. Then runs the
// range destroy 0x14024c6c0 over the empty range [end, end) and returns end.
struct Two_String_Record_50 {
    std::uint8_t Pad_00[0x8];
    statics::GameString Text_08;
    std::uint8_t Pad_28[0x8];
    statics::GameString Text_30;
};
static_assert(sizeof(Two_String_Record_50) == 0x50);
static_assert(offsetof(Two_String_Record_50, Text_30) == 0x30);

Two_String_Record_50* Init_Two_String_Records(void* /*rcx: passed as the unused third argument*/,
                                              Two_String_Record_50* base, std::uintptr_t count) {
    Two_String_Record_50* end = base;
    for (; count != 0; --count, ++end) {
        std::memset(end, 0, sizeof(*end));
        end->Text_08.Capacity = 0xf;
        end->Text_30.Capacity = 0xf;
    }
    auto* first = reinterpret_cast<std::uint8_t*>(end);
    statics::Destroy_Range_Two_Strings<0x30, 0x8, 0x50>(first, first);
    return end;
}
REIMPL_REPLACE(0x140250620, Init_Two_String_Records);

// ---- 0x14025b880 ------------------------------------------------------------
// Original name unknown. Returns a float ratio: the object's int at +0xc, plus (when
// either flag is set) a 600-scaled rounded probe value, divided by a second probe
// value. Both probes are the no-argument int routine 0x14025e930. A null object
// returns 0.0f.
struct Probe_Ratio_Owner {
    std::uint8_t Pad_00[0xc];
    std::int32_t Value_0c;
};
static_assert(offsetof(Probe_Ratio_Owner, Value_0c) == 0xc);

}  // namespace


namespace leaf { void Destroy_String_List_Object_40_Entry(void* list, void* node) { Destroy_String_List_Object_40(list, static_cast<String_List_Object_40*>(node)); } }  // 0x140241b30
