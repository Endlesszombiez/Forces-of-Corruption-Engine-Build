#include "game/behaviors/simple_e/energy_pool_behavior.hpp"
#include "game/leaf/leaf_gb/leaf_api_gb.hpp"
#include "game/leaf/leaf_gb/observed_target_position.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/ai/goal_system.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/render/trade_routes.hpp"
#include "game/ui/tooltip.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
// Leaf group gb: small routines on object fields. Original names are unknown
// for all of them; the names describe what each routine does.

#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"

// Recovered logger at 0x14027d370 (leaf_f_objects.cpp): a mask, then
// printf-style arguments.
namespace leaf_f {
void Log_Masked_Formatted(std::uint32_t mask, const char* format, ...);
}  // namespace leaf_f

namespace leaf {
namespace {

// Zeroes the first qword of a string buffer (the original stores 0 there).
void Zero_First_Qword(void* p) {
    std::memset(p, 0, 8);
}

// Bucket index shared by the two hash-map lookups below. The low 32 bits of
// the key are xored with 0xdeadbeef and masked to 31 bits, then reduced
// through 0x1f31d: index = 0x41a7 * remainder - 0xb14 * quotient (32-bit
// wrap). A negative index gets 0x7fffffff added.
std::int32_t Hash_Bucket_Index(std::uint32_t key) {
    const std::uint32_t folded = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = folded / 0x1f31du;
    const std::uint32_t remainder = folded % 0x1f31du;
    auto index = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    if (index < 0) {
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 0x7fffffffu);
    }
    return index;
}

// Two iterators per bucket: First is the stop marker, Start is where the
// search begins.
template <class Node>
struct Hash_Bucket {
    Node* First_0;
    Node* Start_8;
};
static_assert(sizeof(Hash_Bucket<foundation::HashMapNode<std::uint64_t, void*>>) == 0x10);

// ---- 0x140559f70 -----------------------------------------------------------
// Original name unknown. Looks a 64-bit key up in the hash map at +0x48.
// Returns the address of the matching node's value field, or null.
struct Owner_Map64 {
    std::uint8_t Pad_0[0x48];
    foundation::HashMapLayout<std::uint64_t, void*> Map_48;
};
static_assert(offsetof(Owner_Map64, Map_48) == 0x48);

void* Lookup_Value_Address_By_U64(void* self, std::uint64_t key) {
    using Map = foundation::HashMapLayout<std::uint64_t, void*>;
    using Node = Map::Node;
    auto& map = static_cast<Owner_Map64*>(self)->Map_48;
    auto* buckets = reinterpret_cast<Hash_Bucket<Node>*>(map.BucketsBegin);
    const std::uint64_t index = static_cast<std::uint64_t>(Hash_Bucket_Index(static_cast<std::uint32_t>(key)));
    Hash_Bucket<Node>& bucket = buckets[index & map.Mask];
    Node* node = bucket.Start_8;
    if (node == map.Head) {
        return nullptr;
    }
    if (key < node->Key) {
        do {
            if (node == bucket.First_0) {
                return nullptr;
            }
            node = node->Prev;
        } while (key < node->Key);
    }
    if (key > node->Key) {
        return nullptr;
    }
    if (node == nullptr) {
        node = map.Head;
    }
    if (node == map.Head) {
        return nullptr;
    }
    return static_cast<void*>(&node->Value);
}

// ---- 0x1405b4300 -----------------------------------------------------------
// Original name unknown. Same bucket walk as 0x140559f70, but the map is at
// offset 0 and keyed by a signed 32-bit id. Returns the 64-bit value stored in
// the matching node, or 0.
struct Owner_Map32 {
    foundation::HashMapLayout<std::int32_t, std::uint64_t> Map_0;
};
static_assert(offsetof(Owner_Map32, Map_0) == 0);

std::uint64_t Lookup_Value_By_I32(void* self, std::int32_t key) {
    using Map = foundation::HashMapLayout<std::int32_t, std::uint64_t>;
    using Node = Map::Node;
    auto& map = static_cast<Owner_Map32*>(self)->Map_0;
    auto* buckets = reinterpret_cast<Hash_Bucket<Node>*>(map.BucketsBegin);
    const std::uint64_t index = static_cast<std::uint64_t>(Hash_Bucket_Index(static_cast<std::uint32_t>(key)));
    Hash_Bucket<Node>& bucket = buckets[index & map.Mask];
    Node* node = bucket.Start_8;
    if (node == map.Head) {
        return 0;
    }
    if (key < node->Key) {
        do {
            if (node == bucket.First_0) {
                return 0;
            }
            node = node->Prev;
        } while (key < node->Key);
    }
    if (node->Key < key) {
        return 0;
    }
    if (node == map.Head) {
        return 0;
    }
    return node->Value;
}

// ---- 0x14056be20 and 0x14056bee0 -------------------------------------------
// Budget timers. The owner keeps a timer pointer at +0xf0 whose float at +0xf8
// is the remaining budget; the original stores the clamped value there. The
// owner's id (+0x50) is compared with a global, and when equal bit 0 of the
// byte at +0x3a0 is set. The helper object at +0x298 is queried through
// 0x140372320 (float result, called with the owner as second argument).
struct Clamp_Timer {
    std::uint8_t Pad_0[0xf8];
    float Budget_f8;
};
static_assert(offsetof(Clamp_Timer, Budget_f8) == 0xf8);

struct Clamp_Target {
    std::uint8_t Pad_0[0x4b8];
    float Amount_4b8;
};
static_assert(offsetof(Clamp_Target, Amount_4b8) == 0x4b8);

struct Clamp_Owner {
    std::uint8_t Pad_0[0x50];
    std::uint32_t Id_50;
    std::uint8_t Pad_54[0xf0 - 0x54];
    Clamp_Timer* Timer_f0;
    std::uint8_t Pad_f8[0x298 - 0xf8];
    void* Source_298;
    std::uint8_t Pad_2a0[0x3a0 - 0x2a0];
    std::uint8_t Flags_3a0;
};
static_assert(offsetof(Clamp_Owner, Id_50) == 0x50);
static_assert(offsetof(Clamp_Owner, Timer_f0) == 0xf0);
static_assert(offsetof(Clamp_Owner, Source_298) == 0x298);
static_assert(offsetof(Clamp_Owner, Flags_3a0) == 0x3a0);

// Shared tail of both routines. The new budget is 0 when the remaining budget
// is negative, else the smaller of the helper's result and the remainder
// (minss semantics: available < remaining ? available : remaining).
void Store_Clamped_Budget(Clamp_Owner* owner, float remaining) {
    float available = 0.0f;
    if (owner->Source_298 != nullptr) {
        available = static_cast<float>(leaf::Get_Modified_Other_Speed_RJ(owner->Source_298, static_cast<void*>(owner)));
    }
    float clamped;
    if (0.0f > remaining) {
        clamped = 0.0f;
    } else {
        clamped = (available < remaining) ? available : remaining;
    }
    Clamp_Timer* timer = owner->Timer_f0;
    if (timer != nullptr) {
        timer->Budget_f8 = clamped;
        if (owner->Id_50 == *engine::ui::Tooltip_Field<std::uint32_t>()) {
            owner->Flags_3a0 |= 1;
        }
    }
}

bool Clamp_Budget_Scaled(std::uintptr_t, void* owner_v, float amount) {
    if (owner_v == nullptr) {
        return false;
    }
    auto* owner = static_cast<Clamp_Owner*>(owner_v);
    // Fails when 0 >= amount (ordered compare); NaN passes, as in comiss/jae.
    if (0.0f >= amount) {
        return false;
    }
    Clamp_Timer* timer = owner->Timer_f0;
    if (timer == nullptr) {
        return false;
    }
    const float scaled = *engine::config::Game_Constants_Field<float,0x35c>() * amount;
    if (scaled > timer->Budget_f8) {
        return false;
    }
    const float remaining = timer->Budget_f8 - scaled;
    Store_Clamped_Budget(owner, remaining);
    return true;
}

bool Clamp_Budget_From_Target(std::uintptr_t, void* owner_v, void* target_v, std::uint8_t flag) {
    if (owner_v == nullptr || target_v == nullptr) {
        return false;
    }
    auto* owner = static_cast<Clamp_Owner*>(owner_v);
    auto* target = static_cast<Clamp_Target*>(target_v);
    const float amount = target->Amount_4b8;
    // Returns true without changes when amount <= 0 (or NaN).
    if (!(amount > 0.0f)) {
        return true;
    }
    // No null check on the timer: the original dereferences it directly.
    const float max_budget = owner->Timer_f0->Budget_f8;
    if (amount > max_budget) {
        return false;
    }
    if (flag != 0) {
        return true;
    }
    const float remaining = max_budget - amount;
    Store_Clamped_Budget(owner, remaining);
    return true;
}

// ---- 0x140584750 -----------------------------------------------------------
// Original name unknown. When the object's mode (+0x24) is 3 and its target
// (+0x28) is set, reads the target's position through 0x140583150, keeps the
// three dwords at +0x18..+0x20, and logs "FID / OID / TID / position".
struct Fid_Log_Owner {
    std::uint8_t Pad_0[0x18];
    std::uint32_t Pos_18;
    std::uint32_t Pos_1c;
    std::uint32_t Pos_20;
    std::int32_t Mode_24;
    void* Target_28;
};
static_assert(offsetof(Fid_Log_Owner, Mode_24) == 0x24);
static_assert(offsetof(Fid_Log_Owner, Target_28) == 0x28);

struct Fid_Target {
    std::uint8_t Pad_0[0x50];
    std::int32_t Id_50;
};
static_assert(offsetof(Fid_Target, Id_50) == 0x50);

void Log_Last_Observed_Target_Position(void* self, std::uint32_t fid, void* oid_source) {
    auto* owner = static_cast<Fid_Log_Owner*>(self);
    if (owner->Mode_24 != 3 || owner->Target_28 == nullptr) {
        return;
    }
    float scratch[4] = {};
    const float* pos = leaf::Clamp_Position_To_Mode_PT(self, scratch, oid_source);  // r8 passes through
    owner->Pos_18 = std::bit_cast<std::uint32_t>(pos[0]);
    owner->Pos_1c = std::bit_cast<std::uint32_t>(pos[1]);
    owner->Pos_20 = std::bit_cast<std::uint32_t>(pos[2]);
    std::int32_t oid = -1;
    if (oid_source != nullptr) {
        oid = static_cast<Fid_Target*>(oid_source)->Id_50;
    }
    auto* target = static_cast<Fid_Target*>(owner->Target_28);
    leaf_f::Log_Masked_Formatted(0x10,
                                 "FID: %u, OID: %d, TID: %d, LastObservedTargetPosition: %8.8X, %8.8X, %8.8X\n",
                                 fid,
                                 oid,
                                 target->Id_50,
                                 owner->Pos_18,
                                 owner->Pos_1c,
                                 owner->Pos_20);
}

// ---- 0x1405f5080 -----------------------------------------------------------
// Original name unknown. Returns the difference between a level value and the
// sum of two child totals, or 0 when the flag at +0x34 is set.
struct Value_Node {
    std::uint8_t Pad_0[0x4c];
    std::int32_t Value_4c;
};
struct Value_Level {
    std::uint8_t Pad_0[0x28];
    Value_Node* Node_28;
};
struct Child_Ref {
    std::uint8_t Pad_0[0x18];
    void* Value_18;
};
struct Value_Root {
    std::uint8_t Pad_0[0x38];
    void* Object_38;
};
struct Value_Part {
    std::uint8_t Pad_0[0x190];
    std::uint8_t Sub_190[1];
};
struct Value_Owner {
    std::uint8_t Pad_0[0x28];
    Value_Level* Level_28;
    std::uint8_t Pad_30[0x34 - 0x30];
    std::int32_t Flag_34;
    std::uint8_t Pad_38[0x40 - 0x38];
    Value_Part* Part_40;
    std::uint8_t Pad_48[0x50 - 0x48];
    Value_Root* Root_50;
};
static_assert(offsetof(Value_Owner, Flag_34) == 0x34);
static_assert(offsetof(Value_Owner, Part_40) == 0x40);
static_assert(offsetof(Value_Owner, Root_50) == 0x50);

std::int32_t Value_Minus_Child_Totals(void* self) {
    auto* owner = static_cast<Value_Owner*>(self);
    if (owner->Flag_34 != 0) {
        return 0;
    }
    Value_Node* node = owner->Level_28->Node_28;
    auto* child = static_cast<Child_Ref*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    const std::int32_t base = static_cast<std::int32_t>(leaf::Count_Player_Population_OW(child->Value_18, node->Value_4c));
    std::uint32_t sum = 0;
    if (owner->Root_50 != nullptr && owner->Root_50->Object_38 != nullptr) {
        sum = static_cast<std::uint32_t>(static_cast<std::int32_t>(leaf::Sum_List_Object_Values_PB(owner->Root_50->Object_38)));
    }
    if (owner->Part_40 != nullptr) {
        sum += static_cast<std::uint32_t>(leaf::Sum_Level3_Int_1a8_Over_Entries(static_cast<void*>(owner->Part_40->Sub_190)));
    }
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(base) - sum);
}

// ---- 0x1406109c0 -----------------------------------------------------------
// AIBudgetClass constructor (vtable 0x1408ac3c0). Builds the hash map at +0x28
// through the shared Construct() and stores the argument at +0x78.
struct Budget_Owner {
    void* Vftable_0;
    std::uint8_t Pad_8[0x28 - 0x8];
    foundation::HashMapLayout<std::uint64_t, std::uint64_t> Map_28;
    std::uint32_t Dword_68;
    std::uint8_t Pad_6c[4];
    std::uint32_t Dword_70;
    std::uint8_t Byte_74;
    std::uint8_t Pad_75[0x78 - 0x75];
    std::uint64_t Arg_78;
    std::uint32_t Dword_80;
    std::uint8_t Byte_84;
    std::uint8_t Pad_85[0x88 - 0x85];
    std::uint64_t Qword_88;
};
static_assert(offsetof(Budget_Owner, Map_28) == 0x28);
static_assert(offsetof(Budget_Owner, Dword_68) == 0x68);
static_assert(offsetof(Budget_Owner, Arg_78) == 0x78);
static_assert(offsetof(Budget_Owner, Qword_88) == 0x88);

void* AIBudget_Ctor(void* self, std::uint64_t arg) {
    leaf::Construct_AIDiagnostics_Object21(self);
    engine::ai::Install_Budget_Table(self);
    auto* budget = static_cast<Budget_Owner*>(self);
    foundation::Initialize_Identity_Map(reinterpret_cast<foundation::IdentityMap*>(&budget->Map_28));
    budget->Dword_68 = 0;
    budget->Dword_70 = 0;
    budget->Byte_74 = 0;
    budget->Arg_78 = arg;
    budget->Dword_80 = 0;
    budget->Byte_84 = 0;
    budget->Qword_88 = 0;
    return self;
}

// ---- 0x1405c3620 -----------------------------------------------------------
// Original name unknown. Constructor: an empty name string, two 0x10-byte
// sub-objects, the string "DEFAULT" at +0x58, an optional init call, and a
// registry lookup of the name stored at +0x78.
struct Named_Entry_Owner {
    std::uint8_t Name_Buf_0[0x10];
    std::uint64_t Name_Size_10;
    std::uint64_t Name_Res_18;
    std::uint32_t Dword_20;
    std::uint8_t Pad_24[4];
    std::uint8_t Sub_28[0x10];
    std::uint8_t Sub_38[0x10];
    std::uint32_t Dword_48;
    float Float_4c;
    std::uint64_t Float_50_Bits;
    std::uint8_t Label_58[0x10];
    std::uint64_t Label_Size_68;
    std::uint64_t Label_Res_70;
    std::uint64_t Result_78;
};
static_assert(sizeof(Named_Entry_Owner) == 0x80);
static_assert(offsetof(Named_Entry_Owner, Sub_28) == 0x28);
static_assert(offsetof(Named_Entry_Owner, Sub_38) == 0x38);
static_assert(offsetof(Named_Entry_Owner, Dword_48) == 0x48);
static_assert(offsetof(Named_Entry_Owner, Float_4c) == 0x4c);
static_assert(offsetof(Named_Entry_Owner, Float_50_Bits) == 0x50);
static_assert(offsetof(Named_Entry_Owner, Label_58) == 0x58);
static_assert(offsetof(Named_Entry_Owner, Result_78) == 0x78);

void* Named_Entry_Ctor(void* self, std::uint64_t param) {
    auto* entry = static_cast<Named_Entry_Owner*>(self);
    entry->Name_Res_18 = 0xf;
    Zero_First_Qword(entry->Name_Buf_0);
    entry->Name_Size_10 = 0;
    entry->Dword_20 = 0;
    leaf::Clear_Pair16_Base(static_cast<void*>(entry->Sub_28));
    leaf::Clear_Pair16_Base(static_cast<void*>(entry->Sub_38));
    entry->Dword_48 = 0;
    entry->Float_4c = 1.0f;
    entry->Float_50_Bits = 0x3f800000u;
    Zero_First_Qword(entry->Label_58);
    entry->Label_Res_70 = 0xf;
    entry->Label_Size_68 = 7;
    foundation::Move_Bytes( entry->Label_58, "DEFAULT", std::uint64_t{7});
    entry->Label_58[7] = 0;
    entry->Name_Size_10 = 0;
    try {
        if (param != 0) leaf::Parse_Trade_Route_WJ(self, reinterpret_cast<void*>(param));
        entry->Result_78 = reinterpret_cast<std::uint64_t>(leaf::Clone_Named_Line_SU(&engine::graphics::Trade_Line_Database(), entry->Label_58));
    } catch (...) {
        // +78 has not been published. Clean the completed prefix, never a poisoned line pointer.
        game_stl::Tidy(reinterpret_cast<game_stl::String*>(entry->Label_58));
        leaf::Release_Owned_Pointer_Base(reinterpret_cast<void**>(entry->Sub_38));
        leaf::Release_Owned_Pointer_Base(reinterpret_cast<void**>(entry->Sub_28));
        game_stl::Tidy(reinterpret_cast<game_stl::String*>(entry->Name_Buf_0));
        throw;
    }
    return self;
}

// ---- 0x1405c1fd0 -----------------------------------------------------------
// Original name unknown. Constructor: six 0x90-byte sub-objects, two empty
// strings (buffers at +0x360 and +0x388), an optional init call, and a
// 0x20-byte node built with 0x140046350 that is stored at +0x3b0.
struct Multi_Part_Block {
    std::uint8_t Pad_0[0x90];
};
struct Multi_Owner {
    Multi_Part_Block Parts_0[6];
    std::uint8_t Buf_360[0x10];
    std::uint64_t Size_370;
    std::uint64_t Res_378;
    std::uint64_t Gap_380;
    std::uint8_t Buf_388[0x10];
    std::uint64_t Size_398;
    std::uint64_t Res_3a0;
    std::uint32_t Count_3a8;
    std::uint8_t Pad_3ac[4];
    void* Ptr_3b0;
    std::uint64_t Qword_3b8;
    std::uint32_t Dword_3c0;
    std::uint8_t Byte_3c4;
};
static_assert(offsetof(Multi_Owner, Buf_360) == 0x360);
static_assert(offsetof(Multi_Owner, Buf_388) == 0x388);
static_assert(offsetof(Multi_Owner, Count_3a8) == 0x3a8);
static_assert(offsetof(Multi_Owner, Ptr_3b0) == 0x3b0);
static_assert(offsetof(Multi_Owner, Dword_3c0) == 0x3c0);

void* Multi_Part_Ctor(void* self, void* param) {
    return engine::graphics::Construct_Trade_Line(self,param);
}

// ---- 0x1405e8ee0 -----------------------------------------------------------
// LinearInterpolator copy constructor (vtable 0x14085c0f8). Copies the byte at
// +8 and the 8-byte-element vector at +0x10..+0x20 from the source.
struct Interp_Owner {
    void* Vftable_0;
    std::uint8_t Flag_8;
    std::uint8_t Pad_9[0x10 - 0x9];
    std::uint8_t* Begin_10;
    std::uint8_t* End_18;
    std::uint8_t* Cap_20;
};
static_assert(offsetof(Interp_Owner, Begin_10) == 0x10);
static_assert(offsetof(Interp_Owner, End_18) == 0x18);

void* Linear_Interpolator_Copy_Ctor(void* self, const void* source) {
    auto* dst = static_cast<Interp_Owner*>(self);
    const auto* src = static_cast<const Interp_Owner*>(source);
    dst->Begin_10 = nullptr;
    dst->End_18 = nullptr;
    dst->Cap_20 = nullptr;
    reimpl::use_original_vtable(self, 0x14085c0f8);
    dst->Flag_8 = src->Flag_8;
    if (static_cast<const void*>(&dst->Begin_10) != static_cast<const void*>(&src->Begin_10)) {
        const std::uint8_t* src_begin = src->Begin_10;
        const std::uint8_t* src_end = src->End_18;
        const auto bytes = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(src_end) -
                                                     reinterpret_cast<std::uintptr_t>(src_begin));
        if ((bytes >> 3) != 0) {
            leaf::Reset_Qword_Capacity_SW(&dst->Begin_10, static_cast<std::uint64_t>(bytes >> 3));
        }
        std::uint8_t* dst_begin = dst->Begin_10;
        foundation::Move_Bytes( dst_begin, src_begin, static_cast<std::uint64_t>(bytes));
        dst->End_18 = dst_begin + bytes;
    }
    return self;
}

// ---- 0x1405d7500 -----------------------------------------------------------
// Original name unknown. Stores the item pointer in the owner's sub-object
// (+0x138 -> +8), creates the shared singleton on first use and registers its
// vtable address in the static vector at 0x140a7bc08, then copies the item's
// 0x28-byte record into the caller block at +0x18.
struct Registry_Sub {
    std::uint8_t Pad_0[8];
    void* Item_8;
};
template <std::size_t SubOffset>
struct Registry_Owner {
    std::uint8_t Pad_0[SubOffset];
    Registry_Sub* Sub;
};
struct Registry_Caller {
    std::uint8_t Pad_0[0x18];
    std::uint8_t Block_18[0x28];
};
struct Registry_Item {
    std::uint8_t Pad_0[0x38];
    std::uint8_t Record_38[0x28];
};
struct Registry_Vector {
    void* First_0;
    void** Last_8;
    void** End_10;
};
static_assert(offsetof(Registry_Vector, Last_8) == 0x8);
static_assert(offsetof(Registry_Vector, End_10) == 0x10);

template <std::size_t SubOffset>
void Register_Item_Record(void* caller_v, void* owner_v, void* item_v) {
    if (owner_v == nullptr || item_v == nullptr) {
        return;
    }
    auto* owner = static_cast<Registry_Owner<SubOffset>*>(owner_v);
    owner->Sub->Item_8 = item_v;
    auto* caller = static_cast<Registry_Caller*>(caller_v);
    void* dest = caller != nullptr ? static_cast<void*>(caller->Block_18) : nullptr;
    void* singleton_slot=engine::signals::Get_Dispatcher();
    auto* item = static_cast<Registry_Item*>(item_v);
    leaf::Attach_Signal_If_Present_QP(singleton_slot, static_cast<void*>(item->Record_38), dest,
                       std::uint64_t{0x28});
}

}  // namespace
std::uint64_t Lookup_Perception_Local_GB(void* self,std::int32_t key){return Lookup_Value_By_I32(self,key);}
}  // namespace leaf

namespace engine::resources {
void* Construct_Trade_Route(void* self,void* cursor){return leaf::Named_Entry_Ctor(self,reinterpret_cast<std::uint64_t>(cursor));}
}

REIMPL_REPLACE(0x140559f70, leaf::Lookup_Value_Address_By_U64);
REIMPL_REPLACE(0x1405b4300, leaf::Lookup_Value_By_I32);
REIMPL_REPLACE(0x14056be20, leaf::Clamp_Budget_Scaled);
REIMPL_REPLACE(0x14056bee0, leaf::Clamp_Budget_From_Target);
// 0x140584750 is not registered: with this replacement the skirmish start
// crashed in 0x14035f470 (HideWhenFogged attach); cause not found yet.
// REIMPL_REPLACE(0x140584750, leaf::Log_Last_Observed_Target_Position);
REIMPL_REPLACE(0x1405f5080, leaf::Value_Minus_Child_Totals);
REIMPL_REPLACE(0x1406109c0, leaf::AIBudget_Ctor);
REIMPL_REPLACE(0x1405c3620, leaf::Named_Entry_Ctor);
REIMPL_REPLACE(0x1405c1fd0, leaf::Multi_Part_Ctor);
REIMPL_REPLACE(0x1405e8ee0, leaf::Linear_Interpolator_Copy_Ctor);
REIMPL_REPLACE(0x1405d7500, leaf::Register_Item_Record<0x138>);
// 0x140524b30: the same routine with the owner's sub-object at +0x140.
REIMPL_REPLACE(0x140524b30, leaf::Register_Item_Record<0x140>);

// Narrow facade for the existing constructor with translation-unit ownership.
namespace engine::ai {
void* Construct_Budget(void* p,std::uint64_t context){return leaf::AIBudget_Ctor(p,context);}
}

namespace leaf { void Update_Last_Observed_Target_Position_GB(void* self,std::uint32_t fid,void* oid_source) { Log_Last_Observed_Target_Position(self,fid,oid_source); } }

namespace leaf {
std::int32_t Value_Minus_Child_Totals_GB(void* self) { return Value_Minus_Child_Totals(self); }
}

bool behaviors::Check_Projectile_Energy(std::uintptr_t receiver,void* object,void* projectile,std::uint8_t check_only) {
 return leaf::Clamp_Budget_From_Target(receiver,object,projectile,check_only);
}

namespace leaf {
bool Consume_Shield_Regeneration_Energy_GB(std::uintptr_t behavior,void* object,float amount) {
 return Clamp_Budget_Scaled(behavior,object,amount);
}
}

namespace leaf {
void* Lookup_Value_Address_By_U64_GB(void* self,std::uint64_t key) {
    return Lookup_Value_Address_By_U64(self,key);
}
}
