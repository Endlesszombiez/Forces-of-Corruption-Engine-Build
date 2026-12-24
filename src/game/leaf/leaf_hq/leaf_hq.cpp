#include "game/foundation/last_formation_order.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_hq/leaf_api_hq.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group hq: small original routines that no code calls directly; they are
// reached through pointers (callbacks and tables). Original names are unknown
// for all of them; the names describe what each routine does. Routines that
// could not be reproduced exactly are listed in REPORT.txt, not written here.

#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/render/model_hierarchy.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"

namespace {

// ---- 0x140420790 ------------------------------------------------------------
// Original name unknown. Compares two records by a weighted score: each record
// has floats a at +0x78 and b at +0x7c. The score is a * w + f * b, with the
// weight w read from 0x140b2f108 and the factor f from 0x140b2f10c (both are
// writable data, read at run time). Returns score(first) > score(second);
// comiss + seta, so an unordered (NaN) compare is false.
struct Weighted_Pair_Record_hq {
    std::uint8_t pad_0[0x78];
    float A_78;
    float B_7c;
};
static_assert(offsetof(Weighted_Pair_Record_hq, A_78) == 0x78);
static_assert(offsetof(Weighted_Pair_Record_hq, B_7c) == 0x7c);

float Weighted_Pair_Score_hq(const Weighted_Pair_Record_hq* record, float weight, float factor) {
    return record->A_78 * weight + factor * record->B_7c;
}

bool Compare_Weighted_Pair_Greater(const Weighted_Pair_Record_hq* first,
                                   const Weighted_Pair_Record_hq* second) {
    const float weight = foundation::Formation_Sort_Direction()[0];
    const float factor = foundation::Formation_Sort_Direction()[1];
    return Weighted_Pair_Score_hq(first, weight, factor) >
           Weighted_Pair_Score_hq(second, weight, factor);
}
REIMPL_REPLACE(0x140420790, Compare_Weighted_Pair_Greater);

// ---- 0x14065b7d0 ------------------------------------------------------------
// Original name unknown. Getter: if the object at +0x98 is set, follows
// +0x98 -> +0x298 and stores the float at +0x800 of that record, widened to
// double, into *out and returns true. Returns false when +0x98 is null.
struct Stats_Record_hq {
    std::uint8_t pad_0[0x800];
    float Float_800;
    std::uint8_t pad_804[0x2120 - 0x804];
    std::int32_t Int_2120;
};
static_assert(offsetof(Stats_Record_hq, Float_800) == 0x800);
static_assert(offsetof(Stats_Record_hq, Int_2120) == 0x2120);

struct Flags_Record_hq {
    std::uint8_t pad_0[0x2e2];
    std::uint8_t Flag_2e2;
    std::uint8_t Flag_2e3;
};
static_assert(offsetof(Flags_Record_hq, Flag_2e2) == 0x2e2);
static_assert(offsetof(Flags_Record_hq, Flag_2e3) == 0x2e3);

struct Mid_Record_hq {
    std::uint8_t pad_0[0xb8];
    Flags_Record_hq* Flags_b8;
    std::uint8_t pad_c0[0x298 - 0xc0];
    Stats_Record_hq* Stats_298;
};
static_assert(offsetof(Mid_Record_hq, Flags_b8) == 0xb8);
static_assert(offsetof(Mid_Record_hq, Stats_298) == 0x298);

struct Outer_Record_hq {
    std::uint8_t pad_0[0x98];
    Mid_Record_hq* Mid_98;
};
static_assert(offsetof(Outer_Record_hq, Mid_98) == 0x98);

bool Read_Float_800_As_Double(Outer_Record_hq* self, double* out) {
    if (self->Mid_98 == nullptr) {
        return false;
    }
    *out = static_cast<double>(self->Mid_98->Stats_298->Float_800);
    return true;
}
REIMPL_REPLACE(0x14065b7d0, Read_Float_800_As_Double);

// ---- 0x14065e050 ------------------------------------------------------------
// Original name unknown. Returns true when the object at +0x98 is set (false
// otherwise). When set, writes 1.0 to *out if the byte at +0x2e2 or +0x2e3 of
// the record at +0xb8 is nonzero; otherwise *out is left alone.
bool Flag_Pair_To_Unit_Double(Outer_Record_hq* self, double* out) {
    if (self->Mid_98 == nullptr) {
        return false;
    }
    const Flags_Record_hq* flags = self->Mid_98->Flags_b8;
    if (flags->Flag_2e2 != 0 || flags->Flag_2e3 != 0) {
        *out = 1.0;
    }
    return true;
}
REIMPL_REPLACE(0x14065e050, Flag_Pair_To_Unit_Double);

// ---- 0x140730dc0 ------------------------------------------------------------
// Original name unknown. Same chain as 0x14065b7d0 (+0x98 -> +0x298), but the
// value is the signed int32 at +0x2120 of that record, converted to double.
bool Read_Int_2120_As_Double(Outer_Record_hq* self, void* unused_context, double* out) {
    static_cast<void>(unused_context);
    if (self->Mid_98 == nullptr) {
        return false;
    }
    *out = static_cast<double>(self->Mid_98->Stats_298->Int_2120);
    return true;
}
REIMPL_REPLACE(0x140730dc0, Read_Int_2120_As_Double);

// ---- 0x1405dac10 ------------------------------------------------------------
// Original name unknown. If the pointer at +0x68 is set, takes the object that
// 0x1402648b0 returns for it (a link lookup) and sets four floats there at
// +0x13c, +0x140, +0x144 and +0x148 to 1.0f.
struct Unit_Float_Target_hq {
    std::uint8_t pad_0[0x13c];
    float F_13c;
    float F_140;
    float F_144;
    float F_148;
};
static_assert(offsetof(Unit_Float_Target_hq, F_13c) == 0x13c);
static_assert(offsetof(Unit_Float_Target_hq, F_148) == 0x148);

struct Unit_Float_Source_hq {
    std::uint8_t pad_0[0x68];
    void* Link_68;
};
static_assert(offsetof(Unit_Float_Source_hq, Link_68) == 0x68);

void Set_Linked_Unit_Floats(Unit_Float_Source_hq* self) {
    if (self->Link_68 == nullptr) {
        return;
    }
    auto* target = static_cast<Unit_Float_Target_hq*>(
        game::Get_Hierarchy_Model(self->Link_68));
    target->F_13c = 1.0f;
    target->F_140 = 1.0f;
    target->F_144 = 1.0f;
    target->F_148 = 1.0f;
}
REIMPL_REPLACE(0x1405dac10, Set_Linked_Unit_Floats);

// ---- 0x1406e8a70 ------------------------------------------------------------
// Original name unknown. Follows +0xf0 -> +0x88 -> +0x68 and, when that target
// is set, passes it to Notify_Active_Goal_CX (0x1406c24e0). Returns 0.
struct Notify_Target_hq {
    std::uint8_t pad_0[0x68];
    void* Target_68;
};
static_assert(offsetof(Notify_Target_hq, Target_68) == 0x68);

struct Notify_Link_hq {
    std::uint8_t pad_0[0x88];
    Notify_Target_hq* Target_88;
};
static_assert(offsetof(Notify_Link_hq, Target_88) == 0x88);

struct Notify_Owner_hq {
    std::uint8_t pad_0[0xf0];
    Notify_Link_hq* Link_f0;
};
static_assert(offsetof(Notify_Owner_hq, Link_f0) == 0xf0);

std::int32_t Notify_Linked_Goal_If_Present(Notify_Owner_hq* self) {
    void* target = self->Link_f0->Target_88->Target_68;
    if (target != nullptr) {
        leaf::Notify_Active_Goal_CX(target);
    }
    return 0;
}
REIMPL_REPLACE(0x1406e8a70, Notify_Linked_Goal_If_Present);

// ---- 0x1402e41d0 ------------------------------------------------------------
// Original name unknown. While the state dword at +0x2968 is 1: if the global
// Kind object at 0x140b153e0 fails leaf_c::Kind_Is_1_2_Or_4, sets the global
// byte at 0x140b153d5 to 1 and moves the state to 2.
struct State_2968_hq {
    std::uint8_t pad_0[0x2968];
    std::int32_t State_2968;
};
static_assert(offsetof(State_2968_hq, State_2968) == 0x2968);

void Advance_State_If_Kind_Fails(State_2968_hq* self) {
    if (self->State_2968 != 1) {
        return;
    }
    if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        return;
    }
    *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>() = 1;
    self->State_2968 = 2;
}
REIMPL_REPLACE(0x1402e41d0, Advance_State_If_Kind_Fails);
extern "C" void* Owned_Named_Method_1402e41d0() noexcept {return reinterpret_cast<void*>(&Advance_State_If_Kind_Fails);}

// ---- 0x1406e2140 ------------------------------------------------------------
// Original name unknown. Reads the global pointer at 0x140b15418, takes the
// dword at its +0x9c (tiny::Get_Dword_Field<0> through 0x140490480), converts
// it as a signed int to double and stores it in *out. Returns true. The
// first two parameters are not read (rcx is overwritten by the global load).
struct Dword_Holder_hq {
    std::uint8_t pad_0[0x9c];
    std::int32_t Value_9c;
};
static_assert(offsetof(Dword_Holder_hq, Value_9c) == 0x9c);

bool Read_Global_Dword_As_Double(std::uintptr_t, std::uintptr_t, double* out) {
    Dword_Holder_hq* holder = *engine::modes::Manager_Field<Dword_Holder_hq*,0x38>();
    *out = static_cast<double>(holder->Value_9c);
    return true;
}
REIMPL_REPLACE(0x1406e2140, Read_Global_Dword_As_Double);

// ---- 0x140246f80 ------------------------------------------------------------
// Original name unknown. Writes a payload through the chunk writer stored at
// +0xd0 of the object in r9 when both the source (rdx) and the byte count (r8)
// are nonzero; the call passes no bytes_written pointer. Returns 0.
struct Writer_Owner_hq {
    std::uint8_t pad_0[0xd0];
    ChunkWriterClass* Writer_d0;
};
static_assert(offsetof(Writer_Owner_hq, Writer_d0) == 0xd0);

std::int32_t Write_Payload_If_Present(std::uintptr_t, const void* source, std::uintptr_t bytes,
                                      Writer_Owner_hq* self) {
    if (source != nullptr && bytes != 0) {
        self->Writer_d0->Write(source, static_cast<std::int32_t>(bytes), nullptr);
    }
    return 0;
}
REIMPL_REPLACE(0x140246f80, Write_Payload_If_Present);

// ---- 0x14025a920 ------------------------------------------------------------
// Original name unknown. Calls 0x14025aed0 with a count of 0 on two
// 24-byte containers at +0x28 and +0x40 (in that order); returns 0.
struct Two_Containers_hq {
    std::uint8_t pad_0[0x28];
    std::uint8_t Container_28[0x18];
    std::uint8_t Container_40[0x18];
};
static_assert(offsetof(Two_Containers_hq, Container_28) == 0x28);
static_assert(offsetof(Two_Containers_hq, Container_40) == 0x40);

std::int32_t Reset_Two_Containers(Two_Containers_hq* self) {
    leaf::Resize_Reference_Lists_UC(static_cast<void*>(self->Container_28), std::uintptr_t{0});
    leaf::Resize_Reference_Lists_UC(static_cast<void*>(self->Container_40), std::uintptr_t{0});
    return 0;
}
REIMPL_REPLACE(0x14025a920, Reset_Two_Containers);

}  // namespace
namespace leaf {bool Tactical_Object_Type_Count_HQ(void* p,void* in,double* out){return ::Read_Int_2120_As_Double(static_cast<Outer_Record_hq*>(p),in,out);}}
namespace leaf { bool Game_Mode_Count_HQ(void* p,void* in,double* out) { return ::Read_Global_Dword_As_Double(reinterpret_cast<std::uintptr_t>(p),reinterpret_cast<std::uintptr_t>(in),out); } }

namespace foundation {bool Compare_Formation_Weighted_Positions(const void* a,const void* b){return ::Compare_Weighted_Pair_Greater(static_cast<const Weighted_Pair_Record_hq*>(a),static_cast<const Weighted_Pair_Record_hq*>(b));}}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65b7d0(void* self,void* context,const double* output,std::uint32_t){(void)context;return static_cast<std::uint8_t>(::Read_Float_800_As_Double(static_cast<Outer_Record_hq*>(self),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65e050(void* self,void* context,const double* output,std::uint32_t){(void)context;return static_cast<std::uint8_t>(::Flag_Pair_To_Unit_Double(static_cast<Outer_Record_hq*>(self),const_cast<double*>(output)))!=0;}
}

namespace leaf {void* Script_Save_Writer_Callback_HQ() noexcept {return reinterpret_cast<void*>(&Write_Payload_If_Present);}}
