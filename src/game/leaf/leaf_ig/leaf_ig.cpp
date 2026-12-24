#include "game/modes/movement_coordinator.hpp"
#include "game/config/game_constants.hpp"
// Leaf group ig: small original routines with no direct callers (callback round,
// see CALLBACK_ROUND.txt). The original names are unknown for all of them; the
// names describe what each routine does. Routines whose callees cannot be reached
// from this directory, or that dispatch through vtables of unidentified objects,
// are listed in REPORT.txt and not written here.

#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"

// Recovered in game/leaf/leaf_g/leaf_g.cpp (global namespace, same signature).
namespace leaf {
std::uint64_t Flag_B9_Or_Linked_2C8_Entry(void* self, void* other);  // 0x140375220 (leaf_g)
}  // namespace leaf

namespace leaf_ei {
// Recovered in game/leaf/leaf_ei/leaf_ei_objects.cpp (0x1404e1e10).
double Ratio_Of_Dividend_To_Denominator(const void* self);
}  // namespace leaf_ei

namespace {

// ---- 0x1405d0740 ------------------------------------------------------------
// Original name unknown. std::sort "less" predicate for REFMINIPDB2 pointers
// (the comparator passed by 0x1405d2060). Each argument's element 0 (through
// leaf_h::Pointer_Span_At_Or_Null, index 0) supplies the floats at +0x78 and
// +0x7c. The key is (X - K1) * K + C * (Y - K2), where K1, K2, K and C are float
// globals in .data read at run time. The predicate returns key(a) > key(b).
struct Ranked_Point_Hv {
    std::uint8_t Pad_0[0x78];
    float X_78;
    float Y_7c;
};
static_assert(offsetof(Ranked_Point_Hv, X_78) == 0x78);
static_assert(offsetof(Ranked_Point_Hv, Y_7c) == 0x7c);

float Ranked_Key(void* owner) {
    const float k1 = engine::modes::Formation_Sort_State().Origin[0];
    const float k2 = engine::modes::Formation_Sort_State().Origin[1];
    const float scale = engine::modes::Formation_Sort_State().Direction[0];
    const float weight = engine::modes::Formation_Sort_State().Direction[1];
    // A null element is dereferenced here as in the original (no check).
    auto* point = static_cast<Ranked_Point_Hv*>(
        leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(owner), 0));
    return (point->X_78 - k1) * scale + weight * (point->Y_7c - k2);
}

bool Compare_Ranked_Points(void* a, void* b) {
    const float first = Ranked_Key(a);
    const float second = Ranked_Key(b);
    return first > second;
}
REIMPL_REPLACE(0x1405d0740, Compare_Ranked_Points);

// ---- 0x1405f83c0 ------------------------------------------------------------
// Original name unknown. std::sort "less" predicate for timed entries (the
// comparator passed by 0x1405f7d40). The time of an entry is
// (float)(timeGetTime() - origin) / 1000 - the entry's float at +0x2c, where the
// origin is the dword global at 0x140a7bec0 and timeGetTime comes through the
// import slot 0x1407fd900 (the difference is 32-bit unsigned, widened to 64-bit
// for the float conversion). Times compare as floats; when they are equal (and
// not NaN), the values 0x140370e60 returns for the entries' objects at +0x88 are
// compared instead. Returns a > b.
struct Timed_Entry_Hv {
    std::uint8_t Pad_0[0x2c];
    float Time_2c;
    std::uint8_t Pad_30[0x88 - 0x30];
    void* Object_88;
};
static_assert(offsetof(Timed_Entry_Hv, Time_2c) == 0x2c);
static_assert(offsetof(Timed_Entry_Hv, Object_88) == 0x88);

float Elapsed_Minus_Entry_Time(const Timed_Entry_Hv* entry) {
    using TimeGetTime = std::uint32_t (*)();
    const std::uint32_t now = engine::timing::Clock_Ticks();
    const std::uint32_t origin = engine::timing::Clock_Origin();
    const auto elapsed = static_cast<std::int64_t>(static_cast<std::uint32_t>(now - origin));
    return static_cast<float>(elapsed) / 1000.0f - entry->Time_2c;
}

bool Compare_Timed_Entries(void* a, void* b) {
    const auto* first = static_cast<const Timed_Entry_Hv*>(a);
    const auto* second = static_cast<const Timed_Entry_Hv*>(b);
    const float time_first = Elapsed_Minus_Entry_Time(first);
    const float time_second = Elapsed_Minus_Entry_Time(second);
    if (time_first == time_second) {
        const float value_first = static_cast<float>(leaf::Get_Type_Scaled_Value_MC(first->Object_88));
        const float value_second = static_cast<float>(leaf::Get_Type_Scaled_Value_MC(second->Object_88));
        return value_first > value_second;
    }
    // NaN times take this branch too (the original's jp goes here), and compare false.
    return time_first > time_second;
}
REIMPL_REPLACE(0x1405f83c0, Compare_Timed_Entries);

// ---- 0x140638b40 ------------------------------------------------------------
// Original name unknown. Predicate on an object: false when its byte at +0x3b is
// set, or when either leaf_c::Bit_Test_Table bit 8 or bit 0xc (table -1) is set.
// Otherwise true when any of the floats at +0xdec, +0xdcc, +0xdd4, +0xdf0 is
// greater than zero (a NaN never counts as greater).
struct Flagged_Object_Hv {
    std::uint8_t Pad_0[0x3b];
    std::uint8_t Flag_3b;
    std::uint8_t Pad_3c[0xdcc - 0x3c];
    float F_dcc;
    std::uint8_t Pad_dd0[0xdd4 - 0xdd0];
    float F_dd4;
    std::uint8_t Pad_dd8[0xdec - 0xdd8];
    float F_dec;
    float F_df0;
};
static_assert(offsetof(Flagged_Object_Hv, Flag_3b) == 0x3b);
static_assert(offsetof(Flagged_Object_Hv, F_dcc) == 0xdcc);
static_assert(offsetof(Flagged_Object_Hv, F_dd4) == 0xdd4);
static_assert(offsetof(Flagged_Object_Hv, F_dec) == 0xdec);
static_assert(offsetof(Flagged_Object_Hv, F_df0) == 0xdf0);

bool Any_Positive_Field_After_Bit_Checks(void* self) {
    auto* unit = static_cast<Flagged_Object_Hv*>(self);
    if (unit->Flag_3b != 0) {
        return false;
    }
    auto* owner = static_cast<leaf_c::BitTableOwner*>(self);
    if (leaf_c::Bit_Test_Table(owner, 8, -1)) {
        return false;
    }
    if (leaf_c::Bit_Test_Table(owner, 0xc, -1)) {
        return false;
    }
    return unit->F_dec > 0.0f || unit->F_dcc > 0.0f || unit->F_dd4 > 0.0f || unit->F_df0 > 0.0f;
}
REIMPL_REPLACE(0x140638b40, Any_Positive_Field_After_Bit_Checks);

// Query family: the owner's pointer at +0x98 names a query object whose index
// is the dword at +0x58 and whose pointer at +0x298 is the first argument of the
// statics::Field_Of_Object_Or_Own readers. The second pointer at +0xa0 is passed
// to leaf_ei::Ratio_Of_Dividend_To_Denominator. Each routine returns false (and
// leaves *out alone) when the object at +0x98 is null.
struct Query_Object_Hv {
    std::uint8_t Pad_0[0x58];
    std::int32_t Id_58;
    std::uint8_t Pad_5c[0x298 - 0x5c];
    void* Ptr_298;
};
static_assert(offsetof(Query_Object_Hv, Id_58) == 0x58);
static_assert(offsetof(Query_Object_Hv, Ptr_298) == 0x298);

struct Query_Owner_Hv {
    std::uint8_t Pad_0[0x98];
    Query_Object_Hv* Object_98;
    void* Arg_a0;
};
static_assert(offsetof(Query_Owner_Hv, Object_98) == 0x98);
static_assert(offsetof(Query_Owner_Hv, Arg_a0) == 0xa0);

// ---- 0x14065e290 ------------------------------------------------------------
// Original name unknown. Looks up the owner whose index is the query object's
// dword at +0x58 (collision::Find_Owner_By_Index on the global manager at
// 0x140a16fd0). *out is 0.0 when no owner exists or the owner's byte at +0x62 is
// clear, and 1.0 otherwise. The original performs the lookup twice; the second
// one re-reads the object and its index and tests the flag of that result.
struct Indexed_Owner_Hv {
    std::uint8_t Pad_0[0x62];
    std::uint8_t Flag_62;
};
static_assert(offsetof(Indexed_Owner_Hv, Flag_62) == 0x62);

bool Get_Indexed_Owner_Flag_As_Double(void* self, std::uintptr_t /*unused_rdx*/, double* out) {
    auto* query = static_cast<Query_Owner_Hv*>(self);
    if (query->Object_98 == nullptr) {
        return false;
    }
    if (collision::Find_Owner_By_Index(collision::Owner_Manager(), query->Object_98->Id_58) == nullptr) {
        *out = 0.0;
        return true;
    }
    auto* owner = static_cast<Indexed_Owner_Hv*>(
        collision::Find_Owner_By_Index(collision::Owner_Manager(), query->Object_98->Id_58));
    *out = owner->Flag_62 != 0 ? 1.0 : 0.0;
    return true;
}
REIMPL_REPLACE(0x14065e290, Get_Indexed_Owner_Flag_As_Double);

// ---- 0x14065e320 ------------------------------------------------------------
// Original name unknown. *out = 1.0 when the flag reader 0x140375220 (recovered
// as Flag_B9_Or_Linked_2C8, called with the query's +0x298 pointer and the query
// object) returns a nonzero low byte, else 0.0. Its rax is tested through al.
bool Get_Flag_Query_As_Double(void* self, std::uintptr_t /*unused_rdx*/, double* out) {
    auto* query = static_cast<Query_Owner_Hv*>(self);
    Query_Object_Hv* object = query->Object_98;
    if (object == nullptr) {
        return false;
    }
    const std::uint64_t result = leaf::Flag_B9_Or_Linked_2C8_Entry(object->Ptr_298, object);
    *out = static_cast<std::uint8_t>(result) != 0 ? 1.0 : 0.0;
    return true;
}
REIMPL_REPLACE(0x14065e320, Get_Flag_Query_As_Double);

// ---- 0x14065e490 ------------------------------------------------------------
// Original name unknown. *out = (double)(uint32)Field<0x238,0x668>(object) /
// (double)(uint32 global at 0x140b158f4). The quotient is not checked for a zero
// divisor (the original divides regardless). The field value is read unsigned.
bool Get_Uint_Ratio_Query_As_Double(void* self, std::uintptr_t /*unused_rdx*/, double* out) {
    auto* query = static_cast<Query_Owner_Hv*>(self);
    Query_Object_Hv* object = query->Object_98;
    if (object == nullptr) {
        return false;
    }
    const auto value = static_cast<std::uint32_t>(statics::Field_Of_Object_Or_Own<0x238, 0x668>(
        static_cast<const std::uint8_t*>(object->Ptr_298), reinterpret_cast<const std::uint8_t*>(object)));
    const auto divisor = *engine::config::Game_Constants_Field<std::uint32_t,0xf4>();
    *out = static_cast<double>(value) / static_cast<double>(divisor);
    return true;
}
REIMPL_REPLACE(0x14065e490, Get_Uint_Ratio_Query_As_Double);

// ---- 0x14065e540 ------------------------------------------------------------
// Original name unknown. *out = (double)(uint32)Field<0x230,0x92c>(object) /
// (double)(uint32 global at 0x140b158fc). A zero divisor makes the routine
// return false and leave *out alone.
bool Get_Int_Ratio_Query_As_Double(void* self, std::uintptr_t /*unused_rdx*/, double* out) {
    auto* query = static_cast<Query_Owner_Hv*>(self);
    Query_Object_Hv* object = query->Object_98;
    if (object == nullptr) {
        return false;
    }
    const auto value = static_cast<std::uint32_t>(statics::Field_Of_Object_Or_Own<0x230, 0x92c>(
        static_cast<const std::uint8_t*>(object->Ptr_298), reinterpret_cast<const std::uint8_t*>(object)));
    const auto divisor = *engine::config::Game_Constants_Field<std::uint32_t,0xfc>();
    if (divisor == 0) {
        return false;
    }
    *out = static_cast<double>(value) / static_cast<double>(divisor);
    return true;
}
REIMPL_REPLACE(0x14065e540, Get_Int_Ratio_Query_As_Double);

// ---- 0x14066b9a0 ------------------------------------------------------------
// Original name unknown. Second argument's link at +0x58 points at a record whose
// pointer at +0x50 is compared with the query object. When they differ, *out is
// 0.0; when they match, *out is leaf_ei::Ratio_Of_Dividend_To_Denominator(query
// +0xa0). Returns false when the query object is null.
struct Link_Target_Hv {
    std::uint8_t Pad_0[0x50];
    void* Target_50;
};
static_assert(offsetof(Link_Target_Hv, Target_50) == 0x50);

struct Link_Source_Hv {
    std::uint8_t Pad_0[0x58];
    Link_Target_Hv* Link_58;
};
static_assert(offsetof(Link_Source_Hv, Link_58) == 0x58);

bool Get_Ratio_If_Owner_Matches(void* self, void* other, double* out) {
    auto* query = static_cast<Query_Owner_Hv*>(self);
    if (query->Object_98 == nullptr) {
        return false;
    }
    Link_Target_Hv* target = static_cast<Link_Source_Hv*>(other)->Link_58;
    if (static_cast<void*>(query->Object_98) != target->Target_50) {
        *out = 0.0;
        return true;
    }
    *out = leaf_ei::Ratio_Of_Dividend_To_Denominator(query->Arg_a0);
    return true;
}
REIMPL_REPLACE(0x14066b9a0, Get_Ratio_If_Owner_Matches);

}  // namespace

namespace foundation {bool Automatic_Starship_Combatant(void* self){return Any_Positive_Field_After_Bit_Checks(self);}}

namespace engine::modes {bool Compare_Formation_Projection(const void* a,const void* b) {return ::Compare_Ranked_Points(const_cast<void*>(a),const_cast<void*>(b));}}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65e290(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Get_Indexed_Owner_Flag_As_Double(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65e320(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Get_Flag_Query_As_Double(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65e490(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Get_Uint_Ratio_Query_As_Double(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65e540(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Get_Int_Ratio_Query_As_Double(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_66b9a0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Get_Ratio_If_Owner_Matches(p,in,const_cast<double*>(out)))!=0;}
}
