#include "game/core/frame_profiling.hpp"
#include "game/audio/sample_pool.hpp"
#include "game/net/connection.hpp"
// Leaf group hv: small original routines with no direct callers (callback round,
// see CALLBACK_ROUND.txt). The original names are unknown for all of them; the
// names describe what each routine does. Routines whose callees have unconfirmed
// signatures, or that call through vtables of unidentified objects, are listed in
// REPORT.txt and not written here.

#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"

namespace {

// Audio sample calls used by the sound slot routines (Miles, void results).
using AIL_Sample_Fn = void (*)(void*);

// ---- 0x1401a9df0 ------------------------------------------------------------
// Original name unknown. Three-way compare of two 16-byte sort keys: the dwords
// at +0, +4 and +8 compare unsigned, the dword at +0xc compares signed; the
// compare order is +0, +4, +0xc, +8. Returns 1 when the first key is greater,
// -1 when it is smaller, 0 when all four fields are equal.
struct Sort_Key_Hv {
    std::uint32_t Key0_0;
    std::uint32_t Key1_4;
    std::uint32_t Key2_8;
    std::int32_t Key3_c;
};
static_assert(sizeof(Sort_Key_Hv) == 0x10);
static_assert(offsetof(Sort_Key_Hv, Key1_4) == 0x4);
static_assert(offsetof(Sort_Key_Hv, Key2_8) == 0x8);
static_assert(offsetof(Sort_Key_Hv, Key3_c) == 0xc);



// ---- 0x1401f9a10 ------------------------------------------------------------
// Original name unknown. Resets an owner of a tree: the byte at +0, the dword at
// +4 and the qwords at +8, +0x10, +0x18 are zeroed; the tree whose head pointer
// is at +0x20 is erased (the root is the head's parent link, statics::Erase_Tree
// with 0x14001eb00 destroying each value at offset 0x28 and 0x48-byte nodes);
// then the 0x48-byte head node is freed with the sized operator delete.
struct Tree_Owner_Hv {
    std::uint8_t Flag_0;
    std::uint8_t Pad_1[3];
    std::int32_t Count_4;
    std::uint64_t Field_8;
    std::uint64_t Field_10;
    std::uint64_t Field_18;
    statics::TreeNodeLayout* Head_20;
};
static_assert(offsetof(Tree_Owner_Hv, Count_4) == 0x4);
static_assert(offsetof(Tree_Owner_Hv, Field_8) == 0x8);
static_assert(offsetof(Tree_Owner_Hv, Field_10) == 0x10);
static_assert(offsetof(Tree_Owner_Hv, Field_18) == 0x18);
static_assert(offsetof(Tree_Owner_Hv, Head_20) == 0x20);



// ---- 0x1401fe080 ------------------------------------------------------------
// Original name unknown. Calls the no-op tiny::Do_Nothing (0x1401f9440) once for
// each of 26 elements, stepping down 0x10 bytes from self + 0x1a0. The no-op
// ignores its element address, so the routine has no effect beyond the calls.
void Call_Noop_26_Times(void* self) {
    (void)self;
    for (int i = 0; i < 26; ++i) {
        tiny::Do_Nothing();
    }
}
REIMPL_REPLACE(0x1401fe080, Call_Noop_26_Times);

// ---- 0x1402024b0 ------------------------------------------------------------
// Original name unknown. Decodes a network-order endpoint: the source holds a
// port word at +2 and an address dword at +4. The result is an 8-byte record
// whose address (dword at +0) is ntohl of the source address and whose port
// (word at +4) is ntohs of the source port, both through the game's import
// slots; bytes 6 and 7 are zeroed. Returns the destination.
struct Network_Source_Hv {
    std::uint8_t Pad_0[2];
    std::uint16_t Port_2;
    std::uint32_t Address_4;
};
static_assert(offsetof(Network_Source_Hv, Port_2) == 0x2);
static_assert(offsetof(Network_Source_Hv, Address_4) == 0x4);

struct Network_Endpoint_Hv {
    std::uint32_t Address_0;
    std::uint16_t Port_4;
    std::uint8_t Pad_6[2];
};
static_assert(sizeof(Network_Endpoint_Hv) == 0x8);
static_assert(offsetof(Network_Endpoint_Hv, Port_4) == 0x4);

Network_Endpoint_Hv* Decode_Network_Endpoint(void* out, const void* src) {
    auto* dst = static_cast<Network_Endpoint_Hv*>(out);
    const auto* in = static_cast<const Network_Source_Hv*>(src);
    std::memset(dst, 0, sizeof(*dst));
    dst->Port_4 = (*reimpl::at<std::uint16_t (*)(std::uint16_t)>(reimpl::Import::WS2_32_ntohs))(in->Port_2);
    dst->Address_0 = (*reimpl::at<std::uint32_t (*)(std::uint32_t)>(reimpl::Import::WS2_32_ntohl))(in->Address_4);
    return dst;
}
REIMPL_REPLACE(0x1402024b0, Decode_Network_Endpoint);

// ---- 0x140204840 ------------------------------------------------------------
// Original name unknown. The double-returning reader of a quantized field: the
// same steps as leaf::Read_Quantized_Field (0x140204800), with the float result
// widened to double on return (cvtss2sd).
double Read_Quantized_Field_As_Double(void* stream, std::int32_t field) {
    return leaf::Read_Quantized_Field(stream, field);
}
REIMPL_REPLACE(0x140204840, Read_Quantized_Field_As_Double);

// ---- 0x140204c30 ------------------------------------------------------------
// Original name unknown. Writes a double through the quantized field: the value
// is narrowed to float (cvtsd2ss) and written exactly like
// leaf::Write_Quantized_Field (0x140204bd0). Returns the writer's bool, which the
// original leaves in al through a tail jump.
bool Write_Quantized_Field_From_Double(void* stream, double value, std::int32_t field) {
    return leaf::Write_Quantized_Field(stream, static_cast<float>(value), field);
}
REIMPL_REPLACE(0x140204c30, Write_Quantized_Field_From_Double);

// ---- 0x140207df0 ------------------------------------------------------------
// Original name unknown. Destroys the object at +0x30 when it is set: its
// teardown (0x140209730), a 0x90-byte sized operator delete, and the pointer is
// cleared. Returns true when an object was destroyed, false when there was none.
struct Owned_Object_Hv {
    std::uint8_t Pad_0[0x30];
    void* Object_30;
};
static_assert(offsetof(Owned_Object_Hv, Object_30) == 0x30);

// Entry implemented by game/net/connection_manager.cpp.


// ---- 0x14020a180 ------------------------------------------------------------
// Original name unknown. When the record (second argument) is non-null and the
// check 0x14020a290 (record, first argument) reports true, stores the
// milliseconds since the base time at 0x140a7bec0 (timeGetTime minus that dword)
// in the record's dword at +0x3c and returns true. Otherwise returns false and
// leaves the record untouched.
struct Timed_Record_Hv {
    std::uint8_t Pad_0[0x3c];
    std::int32_t Elapsed_3c;
};
static_assert(offsetof(Timed_Record_Hv, Elapsed_3c) == 0x3c);


// Entry implemented by game/net/connection.cpp.

// ---- 0x1402148a0 ------------------------------------------------------------
// Original name unknown. Seeks the file handle at +0x10 to the signed offset
// (SetFilePointer with no high part, from the start) and writes size bytes from
// data with WriteFile. Returns whether WriteFile succeeded; the count written is
// not reported.
struct File_Handle_Hv {
    std::uint8_t Pad_0[0x10];
    void* Handle_10;
};
static_assert(offsetof(File_Handle_Hv, Handle_10) == 0x10);

bool Write_At_File_Offset(void* self, std::int32_t offset, const void* data, std::uint32_t size) {
    auto* file = static_cast<File_Handle_Hv*>(self);
    using SetFilePointer_Fn = std::uint32_t (*)(void*, std::int32_t, std::int32_t*, std::uint32_t);
    using WriteFile_Fn = std::int32_t (*)(void*, const void*, std::uint32_t, std::uint32_t*, void*);
    (*reimpl::at<SetFilePointer_Fn>(reimpl::Import::KERNEL32_SetFilePointer))(file->Handle_10, offset, nullptr, 0);
    std::uint32_t written = 0;
    const std::int32_t ok =
        (*reimpl::at<WriteFile_Fn>(reimpl::Import::KERNEL32_WriteFile))(file->Handle_10, data, size, &written, nullptr);
    return ok != 0;
}
REIMPL_REPLACE(0x1402148a0, Write_At_File_Offset);

// ---- 0x140215f80 ------------------------------------------------------------
// Original name unknown. Writes the profile tree report to filename: the opening
// tag, the root profile node (global 0x140a7cc28) through 0x140216060 at depth 1,
// the closing tag, then a tail call to leaf::Write_Profile_Output.
void Write_Profile_Tree_Report(const char* filename) {
    leaf::Append_Indented_Format_TX(0, "<Profile_Tree>\012");
    leaf::Write_Profile_Node_XML_VR(engine::profiling::Root_As<void>(), std::uint32_t{1});
    leaf::Append_Indented_Format_TX(0, "</Profile_Tree>\012");
    leaf::Write_Profile_Output(filename);
}
REIMPL_REPLACE(0x140215f80, Write_Profile_Tree_Report);

// ---- 0x14021d160 ------------------------------------------------------------
// Original name unknown. Audio object with the Miles handle at +0xff0. Returns
// the int64 platform property 4 queried through AIL_platform_property (import
// 0x1407fdbc0), or zero when there is no handle, the query fails, or the value is
// zero.
struct Audio_Object_Hv {
    std::uint8_t Pad_0[0xff0];
    void* Handle_ff0;
};
static_assert(offsetof(Audio_Object_Hv, Handle_ff0) == 0xff0);

std::int64_t Query_Audio_Platform_Property(void* self) {
    auto* audio = static_cast<Audio_Object_Hv*>(self);
    if (audio->Handle_ff0 == nullptr) {
        return 0;
    }
    std::int64_t value = 0;
    using AIL_platform_property_Fn = std::int32_t (*)(void*, std::int32_t, void*, void*, void*);
    const std::int32_t ok =
        (*reimpl::at<AIL_platform_property_Fn>(reimpl::Import::mss64_AIL_platform_property))(audio->Handle_ff0, 4, &value, nullptr, nullptr);
    if (ok != 0 && value != 0) {
        return value;
    }
    return 0;
}
REIMPL_REPLACE(0x14021d160, Query_Audio_Platform_Property);

// ---- 0x14021fae0 ------------------------------------------------------------
// Original name unknown. Registry key object with the HKEY at +0. Reads a value
// into data through RegQueryValueExA (import 0x1407fd008) when the key is set.
// The buffer size is read first and the size returned by the query is stored back
// through size (only when the key is set).
struct Registry_Key_Hv {
    void* Key_0;
};
static_assert(offsetof(Registry_Key_Hv, Key_0) == 0x0);

void Query_Registry_Value(void* self, const char* name, std::uint8_t* data, std::uint32_t* size) {
    std::uint32_t local = *size;
    auto* key = static_cast<Registry_Key_Hv*>(self);
    if (key->Key_0 != nullptr) {
        using RegQueryValueExA_Fn =
            std::int32_t (*)(void*, const char*, std::uint32_t*, std::uint32_t*, std::uint8_t*, std::uint32_t*);
        (*reimpl::at<RegQueryValueExA_Fn>(reimpl::Import::ADVAPI32_RegQueryValueExA))(key->Key_0, name, nullptr, nullptr, data, &local);
        *size = local;
    }
}
REIMPL_REPLACE(0x14021fae0, Query_Registry_Value);

// ---- 0x140220fb0 ------------------------------------------------------------
// Original name unknown. Clears a circular list of listeners whose head node
// pointer is at +0x10: every node whose listener pointer (node+0x10) is non-null
// is cleared through leaf::Clear_Signal_Listener_Map, walking the list by its
// next links. Then clear_identity_map runs on the map at +8 (tail call). The map
// is a foundation::IdentityMap, larger than the view here; only its address is
// used, and the head pointer is read before the map is cleared.
struct Listener_Node_Hv {
    Listener_Node_Hv* Next_0;
    std::uint8_t Pad_8[8];
    void* Listener_10;
};
static_assert(offsetof(Listener_Node_Hv, Listener_10) == 0x10);

struct Listener_List_Hv {
    std::uint8_t Pad_0[8];
    std::uint8_t Identity_8[8];
    Listener_Node_Hv* Head_10;
};
static_assert(offsetof(Listener_List_Hv, Head_10) == 0x10);

void Clear_Signal_Listeners_And_Map(void* self) {
    auto* list = static_cast<Listener_List_Hv*>(self);
    Listener_Node_Hv* node = list->Head_10->Next_0;
    if (node != list->Head_10) {
        do {
            void* listener = node->Listener_10;
            Listener_Node_Hv* next = node->Next_0;
            if (listener != nullptr) {
                leaf::Clear_Signal_Listener_Map(listener);
            }
            node = next;
        } while (node != list->Head_10);
    }
    foundation::clear_identity_map(reinterpret_cast<foundation::IdentityMap*>(list->Identity_8));
}
REIMPL_REPLACE(0x140220fb0, Clear_Signal_Listeners_And_Map);


// ---- Sound slot pool ----------------------------------------------------------
// Pool of 16 sample slots, 0x40 bytes each, starting at +0x28 of the owner. Per
// slot: the Miles sample handle at +0x28 (slot offset 0), an active byte at +0x30,
// a stopped byte at +0x31 and a paused byte at +0x54 (slot offset 0x2c, i.e. the
// same slot's paused flag).
struct Sound_Slot_Hv {
    void* Handle_0;
    std::uint8_t Active_8;
    std::uint8_t Stopped_9;
    std::uint8_t Pad_a[0x22];
    std::uint8_t Paused_2c;
    std::uint8_t Pad_2d[0x13];
};
static_assert(sizeof(Sound_Slot_Hv) == 0x40);
static_assert(offsetof(Sound_Slot_Hv, Paused_2c) == 0x2c);

struct Sound_Slot_Pool_Hv {
    std::uint8_t Pad_0[0x28];
    Sound_Slot_Hv Slots[16];
};
static_assert(offsetof(Sound_Slot_Pool_Hv, Slots) == 0x28);

// ---- 0x140228590 ------------------------------------------------------------
// Original name unknown. For each of the 16 slots: when the active byte is 1 and
// the stopped byte is not 1, stops the slot's sample (AIL_stop_sample) and sets the
// stopped byte to 1.
void Stop_Pending_Sample_Slots(void* self) {
    audio::Hold_Samples(self);
}
REIMPL_REPLACE(0x140228590, Stop_Pending_Sample_Slots);

// ---- 0x1402285e0 ------------------------------------------------------------
// Original name unknown. For each of the 16 slots: when the active byte is 1 and
// the stopped byte is nonzero, resumes the sample (AIL_resume_sample) unless the
// paused byte is set, then clears the stopped byte.
void Resume_Stopped_Sample_Slots(void* self) {
    audio::Resume_Held_Samples(self);
}
REIMPL_REPLACE(0x1402285e0, Resume_Stopped_Sample_Slots);

// ---- 0x140228b50 ------------------------------------------------------------
// Original name unknown. Stops the sample of one slot (index, expected 0..15) unless
// its stopped byte is already 1; sets the stopped byte and returns true when it
// stopped the sample, false otherwise.
bool Stop_Sample_Slot_If_Playing(void* self, std::int32_t index) {
    return audio::Hold_Sample_Slot(self,index);
}
REIMPL_REPLACE(0x140228b50, Stop_Sample_Slot_If_Playing);

}  // namespace
