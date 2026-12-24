#include "game/ui/command_bar_runtime.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/application/build_version.hpp"
#include "game/net/packet.hpp"
// Leaf group ip: never-assigned small routines (CRT dynamic initializers, sort
// predicates, a qsort comparator, an EnumDisplayMonitors callback, a toupper
// helper and a few tiny getters; see ASSIGNMENT.txt and REPORT.txt). Original
// names are unknown for all of them; the names here describe the behaviour.

#include "core/hook.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/statics/static_templates.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// The game's atexit (0x140769ee4) returns an int32. The CRT initializers below
// tail-jump to it, so they return that result unchanged.
std::int32_t Register_At_Exit(std::uintptr_t destructor) {
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(destructor));
}

// ---- 0x140012350: copy of a 7-byte .rdata literal ----------------------------
// The original copies the literal "Network" (dword, word and byte moves: 4 + 2 +
// 1 bytes, no terminator) into the global buffer. The at-exit destructor is
// 0x1407e6e90.
template <std::uintptr_t Literal, std::uintptr_t Global, std::size_t Length, std::uintptr_t Destructor>
std::int32_t Copy_Literal_To_Global() {
    std::memcpy(reimpl::at<char>(Global), reimpl::at<const char>(Literal), Length);
    return Register_At_Exit(Destructor);
}

// ---- 0x140015160: bit count to byte count ------------------------------------
// The recovered initializer derived 8 bytes from the initialized 57-bit header.
// All production consumers now use the same native compile-time value.
std::int32_t Bits_To_Bytes_Round_Up() {
    return net::kPacketHeaderBytes;
}

// ---- 0x140015240: Lua package path template globals --------------------------
// Copies the 8-byte literal "./?.lua;" (one movsd) to 0x140a15750, the dword
// "./?." to 0x140a15758 and the word "lc" to 0x140a1575c. These are the parts of
// Lua's default package path template. Native storage now supplies the same
// metadata/content and registers the owned path cleanup with the native CRT.
std::int32_t Copy_Lua_Path_Template_Globals() {
    return engine::lua::Initialize_Search_Path();
}

// ---- 0x140019fa0, 0x140019fd0: element tables ---------------------------------
// Allocates Bytes bytes with operator new (0x140769c9c), stores the pointer at
// Global and the element count (0x3d090 = 250000) as a dword at Global + 8.
template <std::uintptr_t Global, std::uint64_t Bytes, std::int32_t Count, std::uintptr_t Destructor>
std::int32_t Allocate_Element_Table_Global() {
    void* table = reimpl::call<void*>(0x140769c9c, std::uint64_t{Bytes});
    *reimpl::at<void*>(Global) = table;
    *reimpl::at<std::int32_t>(Global + 8) = Count;
    return Register_At_Exit(Destructor);
}

// ---- 0x14002beb0: kick players of one category --------------------------------
// Calls the lazily created singleton (0x140025770, Get_Lazy_Singleton) and then
// tail-jumps to Kick_Players_By_Category_CN (0x140070720) with the category.
// Original name unknown.
void Kick_Players_Of_Category_On_Singleton(std::int32_t category) {
    void* lobby = static_cast<void*>(engine::steam::Get_Lobby());
    leaf::Kick_Players_By_Category_CN(lobby, category);
}

// ---- 0x140084be0: object lookup by the id of an item ----------------------------
// Manager object at global 0x140b15418 (registry pointer at +0x18). Takes the
// item from the registry (0x1402ad0e0), reads its first dword as an object id
// and returns Find_Object_By_Id (0x1402aca60) on the registry. The manager and
// registry are read again for the lookup, as the original does.
struct Manager_Ip {
    std::uint8_t pad_0000[0x18];
    void* Registry_18;
};
static_assert(offsetof(Manager_Ip, Registry_18) == 0x18);

void* Find_Object_By_First_Item_Id() {
    auto* manager = *engine::modes::Manager_Field<Manager_Ip*,0x38>();
    void* item = leaf::Get_Item_470_If_Count_Positive_Entry(manager->Registry_18);
    const std::uint32_t id = *static_cast<std::uint32_t*>(item);
    auto* manager_again = *engine::modes::Manager_Field<Manager_Ip*,0x38>();
    return collision::Find_Object_By_Id(manager_again->Registry_18, id);
}

// ---- 0x14010c0a0 family: sort predicates over 0x1a8-byte records --------------
// FUN_14010a250 passes these to the sort helper 0x14010dcf0 (records are 0x1a8
// bytes). Two field groups are compared: the sum of the int32 fields at 0x34,
// 0x38 and 0x3c, and the sum of those at 0x120, 0x130 and 0x140 (32-bit wrapping
// adds, signed compares). The 64-bit pair at 0xd8/0xe0 gives a span whose size is
// the difference divided by 32 (sar 5) and is compared unsigned. Field names are
// unknown.
struct Sort_Record_Ip {
    std::uint8_t pad_0000[0x34];
    std::int32_t Field_34;
    std::int32_t Field_38;
    std::int32_t Field_3c;
    std::uint8_t pad_0040[0xd8 - 0x40];
    std::uint64_t Field_d8;
    std::uint64_t Field_e0;
    std::uint8_t pad_00e8[0x120 - 0xe8];
    std::int32_t Field_120;
    std::uint8_t pad_0124[0x130 - 0x124];
    std::int32_t Field_130;
    std::uint8_t pad_0134[0x140 - 0x134];
    std::int32_t Field_140;
    std::uint8_t pad_0144[0x1a8 - 0x144];
};
static_assert(offsetof(Sort_Record_Ip, Field_34) == 0x34);
static_assert(offsetof(Sort_Record_Ip, Field_3c) == 0x3c);
static_assert(offsetof(Sort_Record_Ip, Field_d8) == 0xd8);
static_assert(offsetof(Sort_Record_Ip, Field_e0) == 0xe0);
static_assert(offsetof(Sort_Record_Ip, Field_120) == 0x120);
static_assert(offsetof(Sort_Record_Ip, Field_130) == 0x130);
static_assert(offsetof(Sort_Record_Ip, Field_140) == 0x140);
static_assert(sizeof(Sort_Record_Ip) == 0x1a8);

std::int32_t Sum_34_38_3c(const Sort_Record_Ip* record) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(record->Field_3c) +
                                     static_cast<std::uint32_t>(record->Field_38) +
                                     static_cast<std::uint32_t>(record->Field_34));
}

std::int32_t Sum_120_130_140(const Sort_Record_Ip* record) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(record->Field_140) +
                                     static_cast<std::uint32_t>(record->Field_130) +
                                     static_cast<std::uint32_t>(record->Field_120));
}

std::int64_t Span_Units_D8_E0(const Sort_Record_Ip* record) {
    return static_cast<std::int64_t>(record->Field_e0 - record->Field_d8) >> 5;
}

bool Sum_34_38_3c_Greater(const void* a, const void* b) {
    return Sum_34_38_3c(static_cast<const Sort_Record_Ip*>(a)) >
           Sum_34_38_3c(static_cast<const Sort_Record_Ip*>(b));  // 0x14010c0a0 (setg)
}

bool Sum_34_38_3c_Less(const void* a, const void* b) {
    return Sum_34_38_3c(static_cast<const Sort_Record_Ip*>(a)) <
           Sum_34_38_3c(static_cast<const Sort_Record_Ip*>(b));  // 0x14010c220 (setl)
}

bool Sum_120_130_140_Greater(const void* a, const void* b) {
    return Sum_120_130_140(static_cast<const Sort_Record_Ip*>(a)) >
           Sum_120_130_140(static_cast<const Sort_Record_Ip*>(b));  // 0x14010c170 (setg)
}

bool Sum_120_130_140_Less(const void* a, const void* b) {
    return Sum_120_130_140(static_cast<const Sort_Record_Ip*>(a)) <
           Sum_120_130_140(static_cast<const Sort_Record_Ip*>(b));  // 0x14010c2f0 (setl)
}

// Unsigned compare (seta / setb) of the two spans: a > b and a < b.
bool Span_D8_E0_Greater(const void* a, const void* b) {
    return static_cast<std::uint64_t>(Span_Units_D8_E0(static_cast<const Sort_Record_Ip*>(a))) >
           static_cast<std::uint64_t>(Span_Units_D8_E0(static_cast<const Sort_Record_Ip*>(b)));  // 0x14010c130
}

bool Span_D8_E0_Less(const void* a, const void* b) {
    return static_cast<std::uint64_t>(Span_Units_D8_E0(static_cast<const Sort_Record_Ip*>(a))) <
           static_cast<std::uint64_t>(Span_Units_D8_E0(static_cast<const Sort_Record_Ip*>(b)));  // 0x14010c2b0
}

// ---- 0x1401fd260: qsort comparator on the dword at +4 ---------------------------
// Unsigned compare of the dword at +4 of both records: 1 when a > b, -1 when
// a < b, 0 when equal (sbb eax,eax). Passed as the comparator in 0x1401fb370.
struct Key_Record_Ip {
    std::uint8_t pad_0000[4];
    std::uint32_t Key_4;
};
static_assert(offsetof(Key_Record_Ip, Key_4) == 4);

std::int32_t Compare_Key_At_4(const void* a, const void* b) {
    const std::uint32_t left = static_cast<const Key_Record_Ip*>(a)->Key_4;
    const std::uint32_t right = static_cast<const Key_Record_Ip*>(b)->Key_4;
    if (left > right) {
        return 1;
    }
    return left < right ? -1 : 0;
}

// ---- 0x140201410: uppercases one char in place --------------------------------
// Calls the CRT toupper (0x140785dc4) with the sign-extended char, stores the low
// byte of the result back and returns the full int result (rax at the ret).
std::int32_t Uppercase_Char_In_Place(char* text) {
    const std::int32_t upper = reimpl::call<std::int32_t>(0x140785dc4, static_cast<std::int32_t>(*text));
    *text = static_cast<char>(upper);
    return upper;
}

// ---- 0x14021dbb0: qword global or the GUID text --------------------------------
// Calls the qword reader (0x140216870) and, when it is non-zero, returns the
// result of a second call. Otherwise returns the address of the .rdata GUID text
// "{0FC0F8BD-6DC5-48fa-B8FB-7B7B7B82AFB1} I..." (0x140852e90). The return type
// is the raw 64-bit register value; the callers are unknown.
std::uintptr_t Qword_Global_Or_Guid_Text() {
    return reinterpret_cast<std::uintptr_t>(&engine::build::Current().Effective_Source());
}

// ---- 0x1402fb120: reset callback ------------------------------------------------
// Removes the item at 0x140b28d30 from the render lists of the object at
// 0x140b28f50 (0x14025c490, leaf_ce) and clears the two byte flags at 0x140b2a611
// and 0x140b2a638. Passed to 0x14044d920 as a no-argument callback.
void Reset_Render_Item_And_Flags() {
    leaf::Remove_From_Six_Render_Lists_CE(*engine::ui::Command_Bar_At<void*,0x140b28f50>(), *engine::ui::Command_Bar_At<void*,0x140b28d30>());
    *engine::ui::Command_Bar_At<std::uint8_t,0x140b2a611>() = 0;
    *engine::ui::Command_Bar_At<std::uint8_t,0x140b2a638>() = 0;
}

// ---- 0x140668990, 0x1406689c0: getters writing 0.0 or 1.0 -----------------------
// Written to a vtable-style getter slot (called with the object in rcx, rdx
// unused and the out pointer in r8). The original sets al = 1 before the branch,
// so it always returns true. The double is 0.0 when the dword sentinel is -1
// (0xffffffff), otherwise 1.0 (0x140854f30).
struct Sentinel_Record_Ip {
    std::uint8_t pad_0000[0xa8];
    std::int32_t Index_A8;
    std::int32_t Index_AC;
};
static_assert(offsetof(Sentinel_Record_Ip, Index_A8) == 0xa8);
static_assert(offsetof(Sentinel_Record_Ip, Index_AC) == 0xac);

bool Store_Zero_Or_One_Unless_A8_Is_Minus_One(const void* self, std::uintptr_t /*rdx: unused*/, double* out) {
    *out = static_cast<const Sentinel_Record_Ip*>(self)->Index_A8 == -1 ? 0.0 : 1.0;
    return true;
}

bool Store_Zero_Or_One_Unless_AC_Is_Minus_One(const void* self, std::uintptr_t /*rdx: unused*/, double* out) {
    *out = static_cast<const Sentinel_Record_Ip*>(self)->Index_AC == -1 ? 0.0 : 1.0;
    return true;
}

// ---- 0x1406e2060: getter writing 1.0 or 0.0 by a global ---------------------------
// Both rcx and rdx are unused; the out pointer is r8. Writes 1.0 when the dword
// at 0x140b15400 equals 4, otherwise 0.0, and returns true (al = 1 before the
// branch).
bool Store_One_If_Global_Is_4(std::uintptr_t /*rcx: unused*/, std::uintptr_t /*rdx: unused*/, double* out) {
    *out = *engine::modes::Manager_Field<std::int32_t,0x20>() == 4 ? 1.0 : 0.0;
    return true;
}

}  // namespace

// CRT initializers (each returns the atexit result).
REIMPL_REPLACE(0x140015240, Copy_Lua_Path_Template_Globals);
REIMPL_REPLACE(0x140019fa0, (Allocate_Element_Table_Global<0x140b31d00, 2000000, 250000, 0x1407f4310>));
REIMPL_REPLACE(0x140019fd0, (Allocate_Element_Table_Global<0x140b31d18, 1000000, 250000, 0x1407f4330>));

// Plain routines (no direct callers were found; see REPORT.txt).
REIMPL_REPLACE(0x140015160, Bits_To_Bytes_Round_Up);
REIMPL_REPLACE(0x14002beb0, Kick_Players_Of_Category_On_Singleton);
REIMPL_REPLACE(0x140084be0, Find_Object_By_First_Item_Id);
REIMPL_REPLACE(0x14010c0a0, Sum_34_38_3c_Greater);
REIMPL_REPLACE(0x14010c130, Span_D8_E0_Greater);
REIMPL_REPLACE(0x14010c170, Sum_120_130_140_Greater);
REIMPL_REPLACE(0x14010c220, Sum_34_38_3c_Less);
REIMPL_REPLACE(0x14010c2b0, Span_D8_E0_Less);
REIMPL_REPLACE(0x14010c2f0, Sum_120_130_140_Less);
REIMPL_REPLACE(0x1401fd260, Compare_Key_At_4);
REIMPL_REPLACE(0x140201410, Uppercase_Char_In_Place);
REIMPL_REPLACE(0x14021dbb0, Qword_Global_Or_Guid_Text);
REIMPL_REPLACE(0x1402fb120, Reset_Render_Item_And_Flags);
REIMPL_REPLACE(0x140668990, Store_Zero_Or_One_Unless_A8_Is_Minus_One);
REIMPL_REPLACE(0x1406689c0, Store_Zero_Or_One_Unless_AC_Is_Minus_One);
REIMPL_REPLACE(0x1406e2060, Store_One_If_Global_Is_4);
namespace leaf { bool Game_Global_Mode_IP(void* p,void* in,double* out) { return ::Store_One_If_Global_Is_4(reinterpret_cast<std::uintptr_t>(p),reinterpret_cast<std::uintptr_t>(in),out); } }

namespace engine::ai {
bool Galactic_Player_Callback_668990(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Store_Zero_Or_One_Unless_A8_Is_Minus_One(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_6689c0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Store_Zero_Or_One_Unless_AC_Is_Minus_One(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out)))!=0;}
}
