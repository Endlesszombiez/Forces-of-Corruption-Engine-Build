#include "game/players/player_lifetime.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
// Original method names are unknown; class identities follow constructor RTTI.
#include "game/players/registry_access.hpp"
#include "leaf_api_be.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"

namespace {
struct Environment {
    std::uint8_t BeforeIntensity[0x78];
    float LightIntensity[3];
    std::uint8_t BeforeFog[0x74];
    std::uint8_t FogEnabled;
    std::uint8_t AlignFog[3];
    float FogBlend;
    std::uint8_t BeforeExposure[0x38];
    float Exposure;
    std::uint8_t Remaining[0x5c];
};
static_assert(offsetof(Environment, LightIntensity) == 0x78);
static_assert(offsetof(Environment, FogEnabled) == 0xf8);
static_assert(offsetof(Environment, FogBlend) == 0xfc);
static_assert(offsetof(Environment, Exposure) == 0x138);
static_assert(sizeof(Environment) == 0x198);
struct RtsSceneFields {
    std::uint8_t BeforeEnvironments[0x88];
    DynamicVectorClass<Environment> Environments;
    std::int32_t ActiveEnvironment;
    std::uint8_t BeforeExposureCache[0x94];
    std::uint64_t ExposureCache;
};
static_assert(offsetof(RtsSceneFields, Environments) == 0x88);
static_assert(offsetof(RtsSceneFields, ActiveEnvironment) == 0xa0);
static_assert(offsetof(RtsSceneFields, ExposureCache) == 0x138);
struct FrameTiming {
    std::uint32_t Frame;
    std::uint8_t BeforeThrottle[0xb0b1];
    std::uint8_t Throttle;
};
static_assert(offsetof(FrameTiming, Throttle) == 0xb0b5);
struct PlayerFields {
    std::uint8_t BeforeMembership[0x1e0];
    void** Members;
    std::int32_t MemberCount;
    std::uint8_t BeforeObjects[0xd4];
    DynamicVectorClass<void*> Objects;
    std::uint8_t BeforeRelations[0x58];
    DynamicVectorClass<std::int32_t> RelationIds;
    DynamicVectorClass<void*> RelationObjects;
    void* AI;
};
static_assert(offsetof(PlayerFields, Members) == 0x1e0);
static_assert(offsetof(PlayerFields, MemberCount) == 0x1e8);
static_assert(offsetof(PlayerFields, Objects) == 0x2c0);
static_assert(offsetof(PlayerFields, RelationIds) == 0x330);
static_assert(offsetof(PlayerFields, RelationObjects) == 0x348);
static_assert(offsetof(PlayerFields, AI) == 0x360);
struct PlayerCounters {
    std::uint8_t BeforeCounters[0x458];
    std::uint32_t Counters[8];
};
static_assert(offsetof(PlayerCounters, Counters) == 0x458);
struct PlayerReadiness {
    std::uint8_t BeforeCount[0x86c];
    std::int32_t Count;
    std::uint8_t BeforeState[0x30];
    std::int32_t State;
    std::uint8_t BeforeOverride[0x66c];
    std::uint32_t Override;
};
static_assert(offsetof(PlayerReadiness, Count) == 0x86c);
static_assert(offsetof(PlayerReadiness, State) == 0x8a0);
static_assert(offsetof(PlayerReadiness, Override) == 0xf10);
struct BattleContext {
    std::int32_t Unused;
    std::int32_t Attacker;
};
static_assert(offsetof(BattleContext, Attacker) == 4);
struct VoteManagerFields { std::uint8_t Storage[0x50]; };
struct GameModeManagerFields {
    std::uint8_t BeforeNextId[0x80];
    std::int32_t NextObjectId;
    std::uint8_t BeforeDifficulty[0x34];
    std::int32_t Difficulty;
    std::uint8_t BeforeVote[0xc4];
    VoteManagerFields Vote;
};
static_assert(offsetof(GameModeManagerFields, NextObjectId) == 0x80);
static_assert(offsetof(GameModeManagerFields, Difficulty) == 0xb8);
static_assert(offsetof(GameModeManagerFields, Vote) == 0x180);
struct DifficultyPlayer {
    std::uint8_t BeforeHuman[0x62];
    std::uint8_t Human;
    std::uint8_t BeforeAI[0x2fd];
    void* AI;
};
static_assert(offsetof(DifficultyPlayer, Human) == 0x62);
static_assert(offsetof(DifficultyPlayer, AI) == 0x360);
struct PlayerSelection {
    void* Current;
    void* Previous;
    void* Pending;
    DynamicVectorClass<void*> Players;
    std::int32_t State;
};
static_assert(offsetof(PlayerSelection, Players) == 0x18);
static_assert(offsetof(PlayerSelection, State) == 0x30);
static_assert(sizeof(PlayerSelection) == 0x38);
}

namespace leaf {
void Fit_Text_To_Current_Width(void* text, float width, void* font, std::uint8_t extra, void* lines) {
    const auto viewport = leaf::Read_First_Of_Zeroed_Pair();
    leaf::Wrap_Wide_Text_UB(text, width, viewport, font, extra, lines);
}
REIMPL_REPLACE(0x14026ec10, Fit_Text_To_Current_Width);

void Flush_Queued_Render_Regions() {
    engine::graphics::Flush_Draw_Queue(engine::graphics::Shader_Quality());
}
REIMPL_REPLACE(0x14026eef0, Flush_Queued_Render_Regions);

std::uint32_t RtsScene_Get_Fog_Enabled(void* self, std::int32_t index) {
    auto* scene = static_cast<RtsSceneFields*>(self);
    if (index < 0) index = scene->ActiveEnvironment;
    return scene->Environments[index].FogEnabled;
}
REIMPL_REPLACE(0x140273160, RtsScene_Get_Fog_Enabled);
float RtsScene_Get_Light_Intensity(void* self, std::int32_t light, std::int32_t index) {
    auto* scene = static_cast<RtsSceneFields*>(self);
    if (index < 0) index = scene->ActiveEnvironment;
    return scene->Environments[index].LightIntensity[light];
}
REIMPL_REPLACE(0x1402733a0, RtsScene_Get_Light_Intensity);
void RtsScene_Set_Fog_Blend(void* self, float blend, std::int32_t index) {
    auto* scene = static_cast<RtsSceneFields*>(self);
    if (index < 0) index = scene->ActiveEnvironment;
    scene->Environments[index].FogBlend = blend;
}
REIMPL_REPLACE(0x140276d50, RtsScene_Set_Fog_Blend);
std::uint32_t RtsScene_Set_Exposure(void* self, float exposure, std::int32_t index) {
    auto* scene = static_cast<RtsSceneFields*>(self);
    if (index < 0) index = scene->ActiveEnvironment;
    scene->Environments[index].Exposure = exposure;
    scene->ExposureCache = 0; // The original clears both dwords at +0x138.
    return 0;
}
REIMPL_REPLACE(0x140276fc0, RtsScene_Set_Exposure);
std::uint64_t RtsScene_Select_Environment(void* self, std::int32_t index) {
    auto* scene = static_cast<RtsSceneFields*>(self);
    const auto nonnegative = index < 0 ? 0 : index;
    const auto count = scene->Environments.ActiveCount;
    scene->ActiveEnvironment = nonnegative < count ? nonnegative :
        static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1u);
    leaf::Refresh_Light_Directions_LU(self);
    // Tail jump to 0x140277830, whose rax is a leftover of its last call
    // (0x1401a20b0); recovered as void, so this returns 0.
    leaf::Apply_Animated_Lighting_SW(self);
    return 0;
}
REIMPL_REPLACE(0x140276ff0, RtsScene_Select_Environment);

bool Is_Projected_Scene_Type(std::uint32_t type) {
    switch (type) {
    case 7: case 9: case 10: case 11: case 32: case 36: case 41: case 58: case 62: return true;
    default: return false;
    }
}
REIMPL_REPLACE(0x140278fa0, Is_Projected_Scene_Type);
bool Is_Special_Surface_Type(std::uint32_t type) {
    return type == 0x43 || type == 0x47 || type == 0x48 || type == 0x49;
}
REIMPL_REPLACE(0x14027b570, Is_Special_Surface_Type);
bool FrameTiming_Should_Update(void* self) {
    const auto* timing = static_cast<FrameTiming*>(self);
    return timing->Throttle == 0 || (timing->Frame & 3u) == 0;
}
REIMPL_REPLACE(0x14027d800, FrameTiming_Should_Update);
void Player_Increment_Type_Counter(void* self, std::uint32_t type) {
    if (type < 8) ++static_cast<PlayerCounters*>(self)->Counters[type];
}
REIMPL_REPLACE(0x1402820a0, Player_Increment_Type_Counter);
bool Player_Is_Ready(void* self) {
    auto* player = static_cast<PlayerReadiness*>(self);
    if (player->Count <= 0) return false;
    if (player->Override != 0) return true;
    return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(self), 0x5c, -1) && player->State == 1;
}
REIMPL_REPLACE(0x140282400, Player_Is_Ready);
std::uint32_t Player_Contains_Member(void* self, void* member) {
    const auto* player = static_cast<PlayerFields*>(self);
    if (player->Members) {
        for (std::int32_t i = 0; i < player->MemberCount; ++i)
            if (player->Members[i] == member) return 1;
    }
    return 0;
}
REIMPL_REPLACE(0x140282510, Player_Contains_Member);
bool Player_Remove_Relation(void* self, std::int32_t id, void* object) {
    auto* player = static_cast<PlayerFields*>(self);
    for (std::int32_t i = 0; i < player->RelationIds.ActiveCount; ++i) {
        if (player->RelationIds[i] == id && player->RelationObjects[i] == object) {
            static_cast<bool>(leaf::Erase_Dword_Vector_BP(&player->RelationIds, i));
            static_cast<bool>(leaf::Erase_Pointer_Vector_BP(&player->RelationObjects, i));
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1402861f0, Player_Remove_Relation);
bool Player_Remove_Object_Slot(void* self, std::int32_t index) {
    auto* player = static_cast<PlayerFields*>(self);
    if (!player->AI) return static_cast<bool>(leaf::Erase_Pointer_Vector_BP(&player->Objects, index));
    if (!player->Objects[index]) return false;
    player->Objects[index] = nullptr; // AI players retain indices instead of compacting.
    return true;
}
REIMPL_REPLACE(0x140286270, Player_Remove_Object_Slot);
std::uint64_t GameMode_Initialize_Vote(void* self, const char* dialog) {
    Debug_Printf("Initializing GameModeManager vote manager for dialog %s\012", dialog);
    leaf::Set_Name_And_Player_Records_TZ(&static_cast<GameModeManagerFields*>(self)->Vote, dialog);  // void; its rax is a leftover
    return 0;
}
REIMPL_REPLACE(0x14028adb0, GameMode_Initialize_Vote);
bool GameMode_Is_Attacker(void* self, std::int32_t player) {
    if (player == -1) return false;
    auto* battle = static_cast<BattleContext*>(leaf::Next_Mode_Record_PA(self));
    return battle && battle->Attacker != -1 && battle->Attacker == player;
}
REIMPL_REPLACE(0x14028adf0, GameMode_Is_Attacker);
void GameMode_Reserve_Object_Id(void* self, std::int32_t id) {
    auto* manager = static_cast<GameModeManagerFields*>(self);
    if (id >= manager->NextObjectId)
        manager->NextObjectId = static_cast<std::int32_t>(static_cast<std::uint32_t>(id) + 1u);
}
REIMPL_REPLACE(0x14028c4e0, GameMode_Reserve_Object_Id);
void GameMode_Set_Difficulty(void* self, std::int32_t difficulty) {
    static_cast<GameModeManagerFields*>(self)->Difficulty = difficulty;
    auto* registry = ::players::Primary_Field<void>();
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(leaf::Count_Active_Players_BT(registry)); ++i) {
        auto* player = static_cast<DifficultyPlayer*>(collision::Find_Owner_By_Index(registry, i));
        if (player && static_cast<bool>(tiny::Qword_Field_Nonzero<0x360>(player)) && player->Human == 0)
            leaf::Change_Player_Adjustment_AAA(player->AI, difficulty);
    }
}
REIMPL_REPLACE(0x14028d760, GameMode_Set_Difficulty);
void* Initialize_Player_Selection(void* self) {
    auto* selection = static_cast<PlayerSelection*>(self);
    selection->Current = nullptr;
    selection->Previous = nullptr;
    selection->Pending = nullptr;
    selection->Players.VTable = engine::players::Player_Vector_Table(0x1408159c8);
    selection->Players.Vector = nullptr;
    selection->Players.ActiveCount = 0;
    selection->Players.VectorMax = 0;
    selection->Players.IsAllocated = 0;
    selection->State = 0;
    return self;
}
REIMPL_REPLACE(0x1402918d0, Initialize_Player_Selection);
}
