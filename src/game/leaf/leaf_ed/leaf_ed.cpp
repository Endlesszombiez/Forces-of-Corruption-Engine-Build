#include "game/video/playback.hpp"
#include "game/leaf/leaf_ed/leaf_api_ed.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/lua/script/production_command.hpp"
#include "game/modes/manager.hpp"
// Leaf group ed: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original
// method names are unknown, so each function is named <Class>_<What it does>.
// Untouched argument registers that flow into a call or a tail jump are passed
// through as parameters, so the callee sees the same values as in the original.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"

namespace leaf_ed {

// Object fields touched by these methods. The class of the object is not
// recovered; only the offsets read here are named.

struct Object335Fields {
    std::uint8_t Pad_00[0x335];
    std::uint8_t Byte_335;  // 0xff marks an object with no owner entry
};
static_assert(offsetof(Object335Fields, Byte_335) == 0x335);

struct Object58Fields {
    std::uint8_t Pad_00[0x58];
    std::int32_t Int_58;
};
static_assert(offsetof(Object58Fields, Int_58) == 0x58);

// The record returned by 0x1403956c0 (per-thread lookup of an object's info).
struct OwnerInfoFields {
    std::uint8_t Pad_00[4];
    std::int32_t Int_04;
};
static_assert(offsetof(OwnerInfoFields, Int_04) == 0x4);

// ---- LuaStartCinematicMode --------------------------------------------------

// 0x140544ac0: LuaStartCinematicMode slot 10. Original name unknown. `this` is
// not used. It calls 0x1402cca80 with the address of the global object at
// 0x140b27a10 and edx = 0, then returns null (xor eax, eax: no Lua result).
void* LuaStartCinematicMode_Call_Cursor_Update_Zero(void* /*self*/) {
    leaf::Start_Cinematic_AAP(engine::camera::Motion_Field<void,0x0>(), std::uint32_t{0});
    return nullptr;
}
REIMPL_REPLACE(0x140544ac0, leaf_ed::LuaStartCinematicMode_Call_Cursor_Update_Zero);

// ---- LuaStopBinkMovie -------------------------------------------------------

// 0x140544e90: LuaStopBinkMovie slot 10. Original name unknown. When the global
// pointer at 0x140b30690 is non-null, calls 0x14044f130 with the string at
// 0x140b306dd. Always returns null (xor eax, eax: no Lua result).
void* LuaStopBinkMovie_Call_Bink_Close_If_Started(void* /*self*/) {
    if (*engine::video::Field<std::uintptr_t,0x140b30690>() != 0) {
        leaf::Stop_Movie_Rendering_RN();  // 0x14044f130 ignores rcx
    }
    return nullptr;
}
REIMPL_REPLACE(0x140544e90, leaf_ed::LuaStopBinkMovie_Call_Bink_Close_If_Started);

// ---- NeutralizeHeroAbilityClass ---------------------------------------------

// 0x1406166d0: NeutralizeHeroAbilityClass slot 5. Original name unknown. Returns
// true when rdx is null; false when r8 is null or the byte at r8+0x335 is 0xff.
// Otherwise returns true only when 0x14061b610(r8) returns null.
bool NeutralizeHeroAbilityClass_Owner_Lookup_Is_Null(void* /*self*/, void* rdx, void* r8) {
    if (rdx == nullptr) {
        return true;
    }
    if (r8 == nullptr || static_cast<Object335Fields*>(r8)->Byte_335 == 0xff) {
        return false;
    }
    return leaf::Find_Special_Contained_Object_PG(r8) == nullptr;
}
REIMPL_REPLACE(0x1406166d0, leaf_ed::NeutralizeHeroAbilityClass_Owner_Lookup_Is_Null);

// ---- PermanentWeaponSwapAbilityClass ----------------------------------------

struct PermanentWeaponSwapFields {
    std::uint8_t Pad_00[0x178];
    std::int32_t Int_178;
};
static_assert(offsetof(PermanentWeaponSwapFields, Int_178) == 0x178);

// The second object (class unknown) has flags at +0x348 and +0x38f and a
// counter at +0x324.
struct SwapTargetFields {
    std::uint8_t Pad_00[0x324];
    std::int32_t Int_324;
    std::uint8_t Pad_328[0x348 - 0x328];
    std::uint8_t Byte_348;
    std::uint8_t Pad_349[0x38f - 0x349];
    std::uint8_t Byte_38f;
};
static_assert(offsetof(SwapTargetFields, Int_324) == 0x324);
static_assert(offsetof(SwapTargetFields, Byte_348) == 0x348);
static_assert(offsetof(SwapTargetFields, Byte_38f) == 0x38f);

// 0x14071e7b0: PermanentWeaponSwapAbilityClass slot 30. Original name unknown.
// Returns false unless the other object's bytes at +0x348 and +0x38f are both
// 0xff. Then 0x14039b0b0(other, this) must accept the pair. On success it copies
// this+0x178 into other+0x324. Every path returns true (mov al, 1 at the join).
bool PermanentWeaponSwapAbilityClass_Copy_Int_178_If_Helper_Accepts(void* self, void* other) {
    if (other == nullptr) {
        return true;
    }
    auto* target = static_cast<SwapTargetFields*>(other);
    if (target->Byte_348 != 0xff || target->Byte_38f != 0xff) {
        return true;
    }
    if (static_cast<std::uint8_t>(leaf::Is_Faction_Compatible_PJ(other, self)) == 0) {
        return true;
    }
    target->Int_324 = static_cast<PermanentWeaponSwapFields*>(self)->Int_178;
    return true;
}
REIMPL_REPLACE(0x14071e7b0, leaf_ed::PermanentWeaponSwapAbilityClass_Copy_Int_178_If_Helper_Accepts);

// ---- PlanetFriendlyForcePerceptualEvaluatorClass ----------------------------

// 0x1406de210: PlanetFriendlyForcePerceptualEvaluatorClass slot 11. Original
// name unknown. Tail-forwards to 0x14039a2c0 with the two object arguments
// (rdx, r8) and a zero byte in r8, returning the callee's rax unchanged.
std::uint64_t PlanetFriendlyForcePerceptualEvaluatorClass_Forward_Args_To_Helper(
    void* /*self*/, void* rdx, void* r8) {
    return leaf::Child_Id_Lookup_Then_Flag_Clear(rdx, r8, std::uint8_t{0});
}
REIMPL_REPLACE(0x1406de210,
               leaf_ed::PlanetFriendlyForcePerceptualEvaluatorClass_Forward_Args_To_Helper);

// ---- PoliticalControlBonusAbilityClass --------------------------------------

// 0x140708dd0: PoliticalControlBonusAbilityClass slot 5. Original name unknown.
// False when either object argument is null or r8+0x335 is 0xff. Otherwise
// compares rdx+0x58 with the int at +0x4 of the record 0x1403956c0(r8) returns.
bool PoliticalControlBonusAbilityClass_Owner_Int_Matches(void* /*self*/, void* rdx, void* r8) {
    if (rdx == nullptr || r8 == nullptr) {
        return false;
    }
    if (static_cast<Object335Fields*>(r8)->Byte_335 == 0xff) {
        return false;
    }
    auto* info = static_cast<OwnerInfoFields*>(static_cast<void*>(leaf::Get_Cached_Owner_Value_KR(r8)));
    return info->Int_04 == static_cast<Object58Fields*>(rdx)->Int_58;
}
REIMPL_REPLACE(0x140708dd0, leaf_ed::PoliticalControlBonusAbilityClass_Owner_Int_Matches);

// ---- ProximityMinesAbilityClass ---------------------------------------------

struct ManagerFields {
    std::uint8_t Pad_00[0x18];
    void* Target_18;
};
static_assert(offsetof(ManagerFields, Target_18) == 0x18);

// 0x14071a980: ProximityMinesAbilityClass slot 31. Original name unknown. rdx
// is overwritten before the call and is not a parameter. Calls 0x1402a64f0 with
// the object at +0x18 of the global manager (pointer at 0x140b15418) and r8,
// then returns true.
bool ProximityMinesAbilityClass_Forward_Arg_To_Manager_Target(void* /*self*/, void* /*rdx*/,
                                                              void* r8) {
    auto* manager = static_cast<ManagerFields*>(*engine::modes::Manager_Field<void*,0x38>());
    leaf::Queue_Object_Removal_ZJ(manager->Target_18, r8);
    return true;
}
REIMPL_REPLACE(0x14071a980, leaf_ed::ProximityMinesAbilityClass_Forward_Arg_To_Manager_Target);

// ---- Chunk-writing wrappers -------------------------------------------------

// These three save a field in a micro chunk: Begin_Micro_Chunk, Write, then
// End_Micro_Chunk. All three calls always run (no short circuit), and the
// result is the AND of the three return values. rdx is overwritten before
// the calls, so the writer is the third parameter.

struct PlayerWrapperFields {
    std::uint8_t Pad_00[0x28];
    std::uint8_t Bytes_28[8];
};
static_assert(offsetof(PlayerWrapperFields, Bytes_28) == 0x28);

// 0x140604970: PlayerWrapper slot 14. Original name unknown. Writes the 8 bytes
// at this+0x28 inside micro chunk 0.
bool PlayerWrapper_Save_Qword_28_In_Micro_Chunk(void* self, void* /*rdx*/,
                                                ChunkWriterClass* writer) {
    auto* f = static_cast<PlayerWrapperFields*>(self);
    bool began = writer->Begin_Micro_Chunk(0);
    bool wrote = writer->Write(f->Bytes_28, 8, nullptr);
    bool ended = writer->End_Micro_Chunk();
    return began && wrote && ended;
}
REIMPL_REPLACE(0x140604970, leaf_ed::PlayerWrapper_Save_Qword_28_In_Micro_Chunk);

struct PositionWrapperFields {
    std::uint8_t Pad_00[0x28];
    std::uint8_t Bytes_28[0xc];
};
static_assert(offsetof(PositionWrapperFields, Bytes_28) == 0x28);

// 0x14060f100: PositionWrapper slot 14. Original name unknown. Writes the 12
// bytes at this+0x28 inside micro chunk 0.
bool PositionWrapper_Save_Bytes_28_12_In_Micro_Chunk(void* self, void* /*rdx*/,
                                                     ChunkWriterClass* writer) {
    auto* f = static_cast<PositionWrapperFields*>(self);
    bool began = writer->Begin_Micro_Chunk(0);
    bool wrote = writer->Write(f->Bytes_28, 0xc, nullptr);
    bool ended = writer->End_Micro_Chunk();
    return began && wrote && ended;
}
REIMPL_REPLACE(0x14060f100, leaf_ed::PositionWrapper_Save_Bytes_28_12_In_Micro_Chunk);

// 0x140696580: ProduceObjectClass slot 14. Original name unknown. Writes the
// 4-byte global at 0x140a44488 inside micro chunk 7. `this` is not used.
bool ProduceObjectClass_Save_Global_Dword_In_Micro_Chunk(void* /*self*/, void* /*rdx*/,
                                                         ChunkWriterClass* writer) {
    bool began = writer->Begin_Micro_Chunk(7);
    bool wrote = writer->Write(&engine::lua::Next_Production_Request(), 4, nullptr);
    bool ended = writer->End_Micro_Chunk();
    return began && wrote && ended;
}
REIMPL_REPLACE(0x140696580, leaf_ed::ProduceObjectClass_Save_Global_Dword_In_Micro_Chunk);

// ---- Orchestrator additions (review of round 22) ----------------------------

// 0x1406de1f0: PlanetEnemyForcePerceptualEvaluatorClass slot 11. Original name
// unknown. Tail-forwards (rdx, r8, r8d = 0) to 0x14039a4e0.
bool PlanetEnemyForcePerceptualEvaluatorClass_Forward_Args_To_Check(void* /*self*/, void* rdx, void* r8) {
    return leaf::Child_Id_Lookup_Then_Check(rdx, r8, 0);
}
REIMPL_REPLACE(0x1406de1f0, leaf_ed::PlanetEnemyForcePerceptualEvaluatorClass_Forward_Args_To_Check);

// 0x140709450: PoliticalControlProtectionAbilityClass slot 5. Original name
// unknown. The pair test 0x14048e0c0 with the same arguments, normalized to 0/1.
bool PoliticalControlProtectionAbilityClass_Pair_Matches(void* self, void* a, void* b) {
    return leaf::Entry58_Matches_Info_C(self, a, b);
}
REIMPL_REPLACE(0x140709450, leaf_ed::PoliticalControlProtectionAbilityClass_Pair_Matches);

struct ReducePriceAbilityFields {
    std::uint8_t Pad_00[0x180];
    std::uint8_t Flag_180;  // 1: an unowned (0xff) target is rejected
};
static_assert(offsetof(ReducePriceAbilityFields, Flag_180) == 0x180);

struct ReducePriceTargetFields {
    std::uint8_t Pad_00[0xb8];
    void* Owner_b8;
    std::uint8_t Pad_c0[0x335 - 0xc0];
    std::uint8_t Byte_335;
};
static_assert(offsetof(ReducePriceTargetFields, Owner_b8) == 0xb8);
static_assert(offsetof(ReducePriceTargetFields, Byte_335) == 0x335);

struct ReducePriceOwnerFields {
    std::uint8_t Pad_00[0x2c8];
    std::uint8_t Byte_2c8;
};
static_assert(offsetof(ReducePriceOwnerFields, Byte_2c8) == 0x2c8);

// 0x14070a910: ReduceProductionPriceAbilityClass slot 5. Original name unknown.
// False for a null argument. True when a is owned (+0x335 not 0xff) and a == b.
// When Flag_180 is 1, an unowned a is rejected. An owner (+0xb8) whose byte at
// +0x2c8 is 1 is rejected; otherwise the pair test 0x14048e0c0 decides.
bool ReduceProductionPriceAbilityClass_Pair_Is_Valid(void* self, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    auto* target = static_cast<ReducePriceTargetFields*>(a);
    const std::uint8_t tag = target->Byte_335;
    if (tag != 0xff && a == b) {
        return true;
    }
    if (static_cast<ReducePriceAbilityFields*>(self)->Flag_180 == 1 && tag == 0xff) {
        return false;
    }
    auto* owner = static_cast<ReducePriceOwnerFields*>(target->Owner_b8);
    if (owner != nullptr && owner->Byte_2c8 == 1) {
        return false;
    }
    return leaf::Entry58_Matches_Info_C(self, a, b);
}
REIMPL_REPLACE(0x14070a910, leaf_ed::ReduceProductionPriceAbilityClass_Pair_Is_Valid);

}  // namespace leaf_ed
