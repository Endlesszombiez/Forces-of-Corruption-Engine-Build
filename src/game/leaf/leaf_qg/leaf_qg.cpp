#include "game/ai/hint_fallback.hpp"
#include "game/ai/goal_system.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ability/stun_runtime.hpp"
#include "game/ability/summon_runtime.hpp"
#include "game/ability/blast_runtime.hpp"
#include "game/ability/radioactive_contaminate_runtime.hpp"
#include "game/ability/remote_bomb_runtime.hpp"
#include "game/ability/leech_shields_runtime.hpp"
#include "game/ability/buzz_droids_runtime.hpp"
#include "game/ability/spawn_runtime.hpp"
#include "game/ability/proximity_mines_runtime.hpp"
#include "game/foundation/name_references.hpp"
#include "game/ability/cluster_bomb_runtime.hpp"
#include "game/ability/saber_throw_runtime.hpp"
#include "game/ability/income_mod_runtime.hpp"
#include "game/ability/planet_bonus_runtime.hpp"
#include "game/ability/force_confuse_runtime.hpp"
#include "game/ability/personal_flame_runtime.hpp"
#include "game/ability/super_laser_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
// Recovered leaf_qg routines. RTTI names and layouts checked against native instructions.
#include "core/hook.hpp"
#include "leaf_api_qg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_it/leaf_api_it.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include <new>
#include <cstddef>
#include <cstdint>

namespace {
struct Pair { std::uint64_t First, Second; };
static_assert(sizeof(Pair)==0x10 && offsetof(Pair,First)==0 && offsetof(Pair,Second)==8);
// A string's first eight SSO bytes are cleared; the second eight are preserved.
struct Text { std::uint64_t First, Preserved, Size, Capacity; };
static_assert(sizeof(Text)==0x20);
static_assert(offsetof(Text,First)==0 && offsetof(Text,Size)==0x10 && offsetof(Text,Capacity)==0x18);
struct AbilityBase {
    void* Primary; void* Secondary;
    std::uint8_t Pad10[0x2c]; std::uint32_t Mode;
    std::uint16_t Flags; std::uint8_t Enabled; std::uint8_t Pad43[0x135];
};
static_assert(sizeof(AbilityBase)==0x178);
static_assert(offsetof(AbilityBase,Primary)==0 && offsetof(AbilityBase,Secondary)==8);
static_assert(offsetof(AbilityBase,Mode)==0x3c && offsetof(AbilityBase,Flags)==0x40 && offsetof(AbilityBase,Enabled)==0x42);
void Set_Tables(AbilityBase& base,std::uintptr_t primary,std::uintptr_t secondary) {
    reimpl::use_original_vtable(&base.Primary,primary);
    reimpl::use_original_vtable(&base.Secondary,secondary);
}
void Clear_Text(Text& text) { text.First=0; text.Size=0; text.Capacity=15; }
void Construct_Sound(Pair* sound) {
    // SFXEventReferenceClass has a declared constructor, but no free-function header.
    new (sound) SFXEventReferenceClass;
}
} // namespace

namespace {
// IncomeStreamModAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct IncomeStreamModAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t MultiplierBits;
    std::uint64_t DurationBits;
    Pair Reference;
    std::uint16_t StateFlags;
};
static_assert(offsetof(IncomeStreamModAbilityClassLayout,Base)==0);
static_assert(offsetof(IncomeStreamModAbilityClassLayout,MultiplierBits)==0x178);
static_assert(offsetof(IncomeStreamModAbilityClassLayout,DurationBits)==0x180);
static_assert(offsetof(IncomeStreamModAbilityClassLayout,Reference)==0x188);
static_assert(offsetof(IncomeStreamModAbilityClassLayout,StateFlags)==0x198);
} // namespace
namespace leaf {
void* Construct_IncomeStreamModAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<IncomeStreamModAbilityClassLayout*>(self);
    engine::abilities::Install_Income_Mod_Table(self);
    s->MultiplierBits=0x3f800000;
    s->DurationBits=0x3f800000;
    Clear_Pair16_Base(&s->Reference);
    s->StateFlags=0;
    s->Base.Flags=1;
    s->Base.Mode=2;
    return self;
}
REIMPL_REPLACE(0x140703e70,leaf::Construct_IncomeStreamModAbilityClass_QG);
} // namespace leaf

namespace {
// PersonalFlameThrowerAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct PersonalFlameThrowerAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    std::uint64_t Mask;
    float Scale;
    float Duration;
    float Interval;
    float Intensity;
    Text EffectName;
};
static_assert(offsetof(PersonalFlameThrowerAbilityClassLayout,Base)==0);
static_assert(offsetof(PersonalFlameThrowerAbilityClassLayout,State)==0x178);
static_assert(offsetof(PersonalFlameThrowerAbilityClassLayout,Mask)==0x180);
static_assert(offsetof(PersonalFlameThrowerAbilityClassLayout,Scale)==0x188);
static_assert(offsetof(PersonalFlameThrowerAbilityClassLayout,Duration)==0x18c);
static_assert(offsetof(PersonalFlameThrowerAbilityClassLayout,Interval)==0x190);
static_assert(offsetof(PersonalFlameThrowerAbilityClassLayout,Intensity)==0x194);
static_assert(offsetof(PersonalFlameThrowerAbilityClassLayout,EffectName)==0x198);
} // namespace
namespace leaf {
void* Construct_PersonalFlameThrowerAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<PersonalFlameThrowerAbilityClassLayout*>(self);
    engine::abilities::Install_Personal_Flame_Table(self);
    s->Mask=7;
    Clear_Text(s->EffectName);
    s->State=0;
    s->Base.Flags=1;
    s->Base.Mode=9;
    s->Scale=1.0f;
    s->Duration=2.0f;
    s->Interval=0.2f;
    s->Intensity=1.0f;
    return self;
}
REIMPL_REPLACE(0x140705440,leaf::Construct_PersonalFlameThrowerAbilityClass_QG);
} // namespace leaf

namespace {
// PlanetIncomeBonusAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct PlanetIncomeBonusAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    float Multiplier;
    std::uint8_t Pad184[0x4];
    Text Name;
};
static_assert(offsetof(PlanetIncomeBonusAbilityClassLayout,Base)==0);
static_assert(offsetof(PlanetIncomeBonusAbilityClassLayout,State)==0x178);
static_assert(offsetof(PlanetIncomeBonusAbilityClassLayout,Multiplier)==0x180);
static_assert(offsetof(PlanetIncomeBonusAbilityClassLayout,Name)==0x188);
} // namespace
namespace leaf {
void* Construct_PlanetIncomeBonusAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<PlanetIncomeBonusAbilityClassLayout*>(self);
    engine::abilities::Install_Planet_Bonus_Table(self);
    s->Multiplier=1.0f;
    s->State=0;
    Clear_Text(s->Name);
    s->Base.Flags=1;
    s->Base.Mode=3;
    return self;
}
REIMPL_REPLACE(0x140707a40,leaf::Construct_PlanetIncomeBonusAbilityClass_QG);
} // namespace leaf

namespace {
// StunAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct StunAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    std::uint64_t Target;
    std::uint32_t Counter;
    std::uint8_t Pad18c[0x4];
    Pair Reference;
};
static_assert(offsetof(StunAbilityClassLayout,Base)==0);
static_assert(offsetof(StunAbilityClassLayout,State)==0x178);
static_assert(offsetof(StunAbilityClassLayout,Target)==0x180);
static_assert(offsetof(StunAbilityClassLayout,Counter)==0x188);
static_assert(offsetof(StunAbilityClassLayout,Reference)==0x190);
} // namespace
namespace leaf {
void* Construct_StunAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<StunAbilityClassLayout*>(self);
    engine::abilities::Install_Stun_Table(self);
    s->State=0;
    s->Target=0;
    s->Counter=0;
    Clear_Pair16_Base(&s->Reference);
    s->Base.Flags=1;
    s->Base.Mode=9;
    return self;
}
REIMPL_REPLACE(0x140711b70,leaf::Construct_StunAbilityClass_QG);
} // namespace leaf

namespace {
// ForceConfuseAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct ForceConfuseAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    std::uint64_t Target;
    std::uint32_t Counter;
    std::uint8_t Pad18c[0x4];
    Pair Reference;
};
static_assert(offsetof(ForceConfuseAbilityClassLayout,Base)==0);
static_assert(offsetof(ForceConfuseAbilityClassLayout,State)==0x178);
static_assert(offsetof(ForceConfuseAbilityClassLayout,Target)==0x180);
static_assert(offsetof(ForceConfuseAbilityClassLayout,Counter)==0x188);
static_assert(offsetof(ForceConfuseAbilityClassLayout,Reference)==0x190);
} // namespace
namespace leaf {
void* Construct_ForceConfuseAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<ForceConfuseAbilityClassLayout*>(self);
    engine::abilities::Install_Force_Confuse_Table(self);
    s->State=0;
    s->Target=0;
    s->Counter=0;
    Clear_Pair16_Base(&s->Reference);
    s->Base.Flags=1;
    s->Base.Mode=9;
    return self;
}
REIMPL_REPLACE(0x140716ba0,leaf::Construct_ForceConfuseAbilityClass_QG);
} // namespace leaf

namespace {
// RadioactiveContaminateAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct RadioactiveContaminateAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    std::uint32_t Counter;
    std::uint8_t Pad184[0x4];
    Text Name;
    Text EffectName;
    Pair Sound;
};
static_assert(offsetof(RadioactiveContaminateAbilityClassLayout,Base)==0);
static_assert(offsetof(RadioactiveContaminateAbilityClassLayout,State)==0x178);
static_assert(offsetof(RadioactiveContaminateAbilityClassLayout,Counter)==0x180);
static_assert(offsetof(RadioactiveContaminateAbilityClassLayout,Name)==0x188);
static_assert(offsetof(RadioactiveContaminateAbilityClassLayout,EffectName)==0x1a8);
static_assert(offsetof(RadioactiveContaminateAbilityClassLayout,Sound)==0x1c8);
} // namespace
namespace leaf {
void* Construct_RadioactiveContaminateAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<RadioactiveContaminateAbilityClassLayout*>(self);
    engine::abilities::Install_Radioactive_Contaminate_Table(self);
    s->Name.Capacity=15;
    s->State=0;
    s->Counter=0;
    s->Name.First=0;
    s->Name.Size=0;
    Clear_Text(s->EffectName);
    try { Construct_Sound(&s->Sound); }
    catch(...) {
        // The failed sound constructor has not published a reference.
        game_stl::Tidy(reinterpret_cast<game_stl::String*>(&s->EffectName));
        game_stl::Tidy(reinterpret_cast<game_stl::String*>(&s->Name));
        game::Destroy_Special_Ability(self);
        throw;
    }
    s->Base.Enabled=1;
    return self;
}
REIMPL_REPLACE(0x140712450,leaf::Construct_RadioactiveContaminateAbilityClass_QG);
} // namespace leaf

namespace {
// SaberThrowAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct SaberThrowAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    std::uint32_t Counter;
    std::uint8_t Pad184[0x4];
    Text Name;
};
static_assert(offsetof(SaberThrowAbilityClassLayout,Base)==0);
static_assert(offsetof(SaberThrowAbilityClassLayout,State)==0x178);
static_assert(offsetof(SaberThrowAbilityClassLayout,Counter)==0x180);
static_assert(offsetof(SaberThrowAbilityClassLayout,Name)==0x188);
} // namespace
namespace leaf {
void* Construct_SaberThrowAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<SaberThrowAbilityClassLayout*>(self);
    engine::abilities::Install_Saber_Throw_Table(self);
    s->State=0;
    s->Counter=0;
    Clear_Text(s->Name);
    return self;
}
REIMPL_REPLACE(0x140713ee0,leaf::Construct_SaberThrowAbilityClass_QG);
} // namespace leaf

namespace {
// SuperLaserAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct SuperLaserAbilityClassLayout {
    AbilityBase Base;
    std::uint32_t State;
    std::uint32_t ZeroValues[4];
    std::uint8_t Pad18c[0x4];
    Text Name;
    std::uint8_t Pad1b0[0x8];
    float Color[4];
    std::uint8_t Active;
    std::uint8_t Pad1c9[0x3];
    float Duration;
    std::uint64_t RangeBits;
    std::uint32_t Counter;
};
static_assert(offsetof(SuperLaserAbilityClassLayout,Base)==0);
static_assert(offsetof(SuperLaserAbilityClassLayout,State)==0x178);
static_assert(offsetof(SuperLaserAbilityClassLayout,ZeroValues)==0x17c);
static_assert(offsetof(SuperLaserAbilityClassLayout,Name)==0x190);
static_assert(offsetof(SuperLaserAbilityClassLayout,Color)==0x1b8);
static_assert(offsetof(SuperLaserAbilityClassLayout,Active)==0x1c8);
static_assert(offsetof(SuperLaserAbilityClassLayout,Duration)==0x1cc);
static_assert(offsetof(SuperLaserAbilityClassLayout,RangeBits)==0x1d0);
static_assert(offsetof(SuperLaserAbilityClassLayout,Counter)==0x1d8);
} // namespace
namespace leaf {
void* Construct_SuperLaserAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<SuperLaserAbilityClassLayout*>(self);
    engine::abilities::Install_Super_Laser_Table(self);
    Clear_Text(s->Name);
    Float4_Set_One(s->Color);
    s->Base.Flags=1;
    s->Base.Mode=9;
    for(auto& value:s->ZeroValues) value=0;
    s->State=0;
    s->Active=0;
    s->Duration=10.0f;
    s->RangeBits=0x42340000;
    s->Counter=0;
    return self;
}
REIMPL_REPLACE(0x140714e30,leaf::Construct_SuperLaserAbilityClass_QG);
} // namespace leaf

namespace {
// LeechShieldsAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct LeechShieldsAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    std::uint64_t Target;
    std::uint32_t Counter;
    float Color[4];
    std::uint8_t Pad19c[0x4];
    Text Name;
    std::uint64_t Handle;
    Text EffectName;
    Text OtherName;
    Pair Reference;
};
static_assert(offsetof(LeechShieldsAbilityClassLayout,Base)==0);
static_assert(offsetof(LeechShieldsAbilityClassLayout,State)==0x178);
static_assert(offsetof(LeechShieldsAbilityClassLayout,Target)==0x180);
static_assert(offsetof(LeechShieldsAbilityClassLayout,Counter)==0x188);
static_assert(offsetof(LeechShieldsAbilityClassLayout,Color)==0x18c);
static_assert(offsetof(LeechShieldsAbilityClassLayout,Name)==0x1a0);
static_assert(offsetof(LeechShieldsAbilityClassLayout,Handle)==0x1c0);
static_assert(offsetof(LeechShieldsAbilityClassLayout,EffectName)==0x1c8);
static_assert(offsetof(LeechShieldsAbilityClassLayout,OtherName)==0x1e8);
static_assert(offsetof(LeechShieldsAbilityClassLayout,Reference)==0x208);
} // namespace
namespace leaf {
void* Construct_LeechShieldsAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<LeechShieldsAbilityClassLayout*>(self);
    engine::abilities::Install_Leech_Shields_Table(self);
    s->State=0;
    s->Target=0;
    s->Counter=0;
    engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(s->Color,0,0,0,255);
    Clear_Text(s->Name);
    s->Handle=0;
    Clear_Text(s->EffectName);
    Clear_Text(s->OtherName);
    Clear_Pair16_Base(&s->Reference);
    s->Base.Flags=1;
    s->Base.Mode=9;
    return self;
}
REIMPL_REPLACE(0x140717530,leaf::Construct_LeechShieldsAbilityClass_QG);
} // namespace leaf

namespace {
// ClusterBombAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct ClusterBombAbilityClassLayout {
    AbilityBase Base;
    float Scale;
    std::uint8_t Pad17c[0x4];
    Pair Reference;
    std::uint32_t Count;
};
static_assert(offsetof(ClusterBombAbilityClassLayout,Base)==0);
static_assert(offsetof(ClusterBombAbilityClassLayout,Scale)==0x178);
static_assert(offsetof(ClusterBombAbilityClassLayout,Reference)==0x180);
static_assert(offsetof(ClusterBombAbilityClassLayout,Count)==0x190);
} // namespace
namespace leaf {
void* Construct_ClusterBombAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<ClusterBombAbilityClassLayout*>(self);
    engine::abilities::Install_Cluster_Bomb_Table(self);
    s->Scale=1.0f;
    Clear_Pair16_Base(&s->Reference);
    s->Count=1;
    return self;
}
REIMPL_REPLACE(0x140718a10,leaf::Construct_ClusterBombAbilityClass_QG);
} // namespace leaf

namespace {
// SensorJammingAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct SensorJammingAbilityClassLayout {
    AbilityBase Base;
    std::uint32_t State;
    std::uint8_t Pad17c[0x4];
    Text Name;
    float Color[4];
    std::uint8_t Active;
};
static_assert(offsetof(SensorJammingAbilityClassLayout,Base)==0);
static_assert(offsetof(SensorJammingAbilityClassLayout,State)==0x178);
static_assert(offsetof(SensorJammingAbilityClassLayout,Name)==0x180);
static_assert(offsetof(SensorJammingAbilityClassLayout,Color)==0x1a0);
static_assert(offsetof(SensorJammingAbilityClassLayout,Active)==0x1b0);
} // namespace
namespace leaf {
void* Construct_SensorJammingAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<SensorJammingAbilityClassLayout*>(self);
    engine::abilities::Install_Sensor_Table(self);
    s->Name.Capacity=15;
    s->State=0;
    s->Name.First=0;
    s->Name.Size=0;
    Float4_Set_One(s->Color);
    s->Active=0;
    return self;
}
REIMPL_REPLACE(0x140718ed0,leaf::Construct_SensorJammingAbilityClass_QG);
} // namespace leaf

namespace {
// RemoteBombAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct RemoteBombAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    Pair Reference;
    std::uint32_t Index;
    std::uint32_t Counter;
    Text Name;
};
static_assert(offsetof(RemoteBombAbilityClassLayout,Base)==0);
static_assert(offsetof(RemoteBombAbilityClassLayout,State)==0x178);
static_assert(offsetof(RemoteBombAbilityClassLayout,Reference)==0x180);
static_assert(offsetof(RemoteBombAbilityClassLayout,Index)==0x190);
static_assert(offsetof(RemoteBombAbilityClassLayout,Counter)==0x194);
static_assert(offsetof(RemoteBombAbilityClassLayout,Name)==0x198);
} // namespace
namespace leaf {
void* Construct_RemoteBombAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<RemoteBombAbilityClassLayout*>(self);
    engine::abilities::Install_Remote_Bomb_Table(self);
    s->State=0;
    Clear_Pair16_Base(&s->Reference);
    s->Index=0xffffffff;
    s->Counter=0;
    Clear_Text(s->Name);
    return self;
}
REIMPL_REPLACE(0x140719b50,leaf::Construct_RemoteBombAbilityClass_QG);
} // namespace leaf

namespace {
// ProximityMinesAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct ProximityMinesAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    std::uint32_t Counter;
    std::uint8_t Pad184[0x4];
    Pair Reference;
    std::uint32_t Count;
    std::uint8_t Pad19c[0x4];
    Pair Sound;
};
static_assert(offsetof(ProximityMinesAbilityClassLayout,Base)==0);
static_assert(offsetof(ProximityMinesAbilityClassLayout,State)==0x178);
static_assert(offsetof(ProximityMinesAbilityClassLayout,Counter)==0x180);
static_assert(offsetof(ProximityMinesAbilityClassLayout,Reference)==0x188);
static_assert(offsetof(ProximityMinesAbilityClassLayout,Count)==0x198);
static_assert(offsetof(ProximityMinesAbilityClassLayout,Sound)==0x1a0);
} // namespace
namespace leaf {
void* Construct_ProximityMinesAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<ProximityMinesAbilityClassLayout*>(self);
    engine::abilities::Install_Proximity_Mines_Table(self);
    s->State=0;
    s->Counter=0;
    Clear_Pair16_Base(&s->Reference);
    s->Count=0;
    try {Construct_Sound(&s->Sound);}
    catch(...) {foundation::Destroy_Name_Reference(&s->Reference);game::Destroy_Special_Ability(self);throw;}
    return self;
}
REIMPL_REPLACE(0x14071a3f0,leaf::Construct_ProximityMinesAbilityClass_QG);
} // namespace leaf

namespace {
// BlastAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct BlastAbilityClassLayout {
    AbilityBase Base;
    std::uint32_t State;
    float Scale;
    Pair Reference;
    Pair OtherReference;
};
static_assert(offsetof(BlastAbilityClassLayout,Base)==0);
static_assert(offsetof(BlastAbilityClassLayout,State)==0x178);
static_assert(offsetof(BlastAbilityClassLayout,Scale)==0x17c);
static_assert(offsetof(BlastAbilityClassLayout,Reference)==0x180);
static_assert(offsetof(BlastAbilityClassLayout,OtherReference)==0x190);
} // namespace
namespace leaf {
void* Construct_BlastAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<BlastAbilityClassLayout*>(self);
    engine::abilities::Install_Blast_Table(self);
    s->State=0;
    s->Scale=1.0f;
    Clear_Pair16_Base(&s->Reference);
    Clear_Pair16_Base(&s->OtherReference);
    return self;
}
REIMPL_REPLACE(0x14071bfd0,leaf::Construct_BlastAbilityClass_QG);
} // namespace leaf

namespace {
// BuzzDroidsAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct BuzzDroidsAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    std::uint64_t Target;
    std::uint64_t Handle;
    std::uint32_t Counter;
    std::uint8_t Pad194[0x4];
    Pair Reference;
    Pair Sound;
};
static_assert(offsetof(BuzzDroidsAbilityClassLayout,Base)==0);
static_assert(offsetof(BuzzDroidsAbilityClassLayout,State)==0x178);
static_assert(offsetof(BuzzDroidsAbilityClassLayout,Target)==0x180);
static_assert(offsetof(BuzzDroidsAbilityClassLayout,Handle)==0x188);
static_assert(offsetof(BuzzDroidsAbilityClassLayout,Counter)==0x190);
static_assert(offsetof(BuzzDroidsAbilityClassLayout,Reference)==0x198);
static_assert(offsetof(BuzzDroidsAbilityClassLayout,Sound)==0x1a8);
} // namespace
namespace leaf {
void* Construct_BuzzDroidsAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<BuzzDroidsAbilityClassLayout*>(self);
    engine::abilities::Install_Buzz_Droids_Table(self);
    s->State=0;
    s->Target=0;
    s->Handle=0;
    s->Counter=0;
    Clear_Pair16_Base(&s->Reference);
    try {Construct_Sound(&s->Sound);}
    catch(...) {foundation::Destroy_Name_Reference(&s->Reference);game::Destroy_Special_Ability(self);throw;}
    return self;
}
REIMPL_REPLACE(0x14071c350,leaf::Construct_BuzzDroidsAbilityClass_QG);
} // namespace leaf

namespace {
// SummonAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct SummonAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    Pair Reference;
    std::uint32_t Counter;
    std::uint8_t Pad194[0x4];
    Pair Sound;
};
static_assert(offsetof(SummonAbilityClassLayout,Base)==0);
static_assert(offsetof(SummonAbilityClassLayout,State)==0x178);
static_assert(offsetof(SummonAbilityClassLayout,Reference)==0x180);
static_assert(offsetof(SummonAbilityClassLayout,Counter)==0x190);
static_assert(offsetof(SummonAbilityClassLayout,Sound)==0x198);
} // namespace
namespace leaf {
void* Construct_SummonAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<SummonAbilityClassLayout*>(self);
    engine::abilities::Install_Summon_Table(self);
    s->State=0;
    Clear_Pair16_Base(&s->Reference);
    s->Counter=0;
    try {Construct_Sound(&s->Sound);}
    catch(...) {foundation::Destroy_Name_Reference(&s->Reference);game::Destroy_Special_Ability(self);throw;}
    return self;
}
REIMPL_REPLACE(0x14071cd00,leaf::Construct_SummonAbilityClass_QG);
} // namespace leaf

namespace {
// SpawnAbilityClass: RTTI-confirmed; fields follow the constructor stores.
struct SpawnAbilityClassLayout {
    AbilityBase Base;
    std::uint64_t State;
    Pair Reference;
    std::uint32_t Counter;
    float Scale;
    Text Name;
    float Duration;
    std::uint8_t Pad1bc[0x4];
    Pair OtherReference;
};
static_assert(offsetof(SpawnAbilityClassLayout,Base)==0);
static_assert(offsetof(SpawnAbilityClassLayout,State)==0x178);
static_assert(offsetof(SpawnAbilityClassLayout,Reference)==0x180);
static_assert(offsetof(SpawnAbilityClassLayout,Counter)==0x190);
static_assert(offsetof(SpawnAbilityClassLayout,Scale)==0x194);
static_assert(offsetof(SpawnAbilityClassLayout,Name)==0x198);
static_assert(offsetof(SpawnAbilityClassLayout,Duration)==0x1b8);
static_assert(offsetof(SpawnAbilityClassLayout,OtherReference)==0x1c0);
} // namespace
namespace leaf {
void* Construct_SpawnAbilityClass_QG(void* self) {
    game::Construct_Special_Ability(self);
    auto* s=static_cast<SpawnAbilityClassLayout*>(self);
    engine::abilities::Install_Spawn_Table(self);
    s->State=0;
    Clear_Pair16_Base(&s->Reference);
    s->Counter=0;
    s->Scale=1.0f;
    Clear_Text(s->Name);
    s->Duration=10.0f;
    Clear_Pair16_Base(&s->OtherReference);
    return self;
}
REIMPL_REPLACE(0x14071d9e0,leaf::Construct_SpawnAbilityClass_QG);
} // namespace leaf

namespace {
// AIGoalSystemClass: embedded goal map pairs, budget and hash maps.
struct GoalMaps { std::uint8_t Maps[0x80]; void* Owner; std::uint8_t Tail[0x18]; };
static_assert(sizeof(GoalMaps)==0xa0 && offsetof(GoalMaps,Owner)==0x80);
struct GoalSystem {
    void* Table; std::uint8_t Base[0x30]; GoalMaps First; GoalMaps Second;
    std::uint64_t State; std::uint32_t Count; std::uint8_t Active; std::uint8_t Pad185[3];
    std::uint64_t Handle; std::uint8_t Budget[0x90]; std::uint8_t FirstMap[0x40];
    std::uint8_t SecondMap[0x40]; void* Begin; void* End; void* Capacity;
};
static_assert(offsetof(GoalSystem,Table)==0);
static_assert(offsetof(GoalSystem,First)==0x38 && offsetof(GoalSystem,Second)==0xd8);
static_assert(offsetof(GoalSystem,State)==0x178 && offsetof(GoalSystem,Count)==0x180);
static_assert(offsetof(GoalSystem,Active)==0x184 && offsetof(GoalSystem,Handle)==0x188);
static_assert(offsetof(GoalSystem,Budget)==0x190 && offsetof(GoalSystem,FirstMap)==0x220);
static_assert(offsetof(GoalSystem,SecondMap)==0x260 && offsetof(GoalSystem,Begin)==0x2a0);
static_assert(offsetof(GoalSystem,End)==0x2a8 && offsetof(GoalSystem,Capacity)==0x2b0);
// VisiblePerceptualEvaluatorClass<PlanetForcePerceptualEvaluatorClass>.
struct VisibleEvaluator {
    void* Primary; std::uint8_t Pad08[0x10]; void* Secondary;
    std::uint8_t Pad20[0x80]; statics::TreeNodeLayout* Head;
};
static_assert(offsetof(VisibleEvaluator,Primary)==0 && offsetof(VisibleEvaluator,Secondary)==0x18);
static_assert(offsetof(VisibleEvaluator,Head)==0xa0);
struct ListNode { ListNode* Next; ListNode* Prev; std::uint8_t Value[0x10]; };
static_assert(sizeof(ListNode)==0x20 && offsetof(ListNode,Next)==0 && offsetof(ListNode,Prev)==8);
struct Buckets { std::uint64_t* First; std::uint64_t* Last; std::uint64_t* End; };
static_assert(sizeof(Buckets)==0x18);
static_assert(offsetof(Buckets,First)==0 && offsetof(Buckets,Last)==8 && offsetof(Buckets,End)==0x10);
// HintPerceptualEvaluatorClass: string at 0x88 and unordered_map at 0xa8.
struct HintEvaluator {
    void* Primary; std::uint8_t Pad08[0x10]; void* Secondary; std::uint8_t Pad20[0x68];
    Text Name; std::uint8_t MapFlag; std::uint8_t PadA9[3]; float LoadFactor;
    ListNode* Head; std::uint64_t Count; Buckets Storage; std::uint64_t Mask; std::uint64_t BucketCount;
};
static_assert(offsetof(HintEvaluator,Primary)==0 && offsetof(HintEvaluator,Secondary)==0x18);
static_assert(offsetof(HintEvaluator,Name)==0x88 && offsetof(HintEvaluator,MapFlag)==0xa8);
static_assert(offsetof(HintEvaluator,LoadFactor)==0xac && offsetof(HintEvaluator,Head)==0xb0);
static_assert(offsetof(HintEvaluator,Count)==0xb8 && offsetof(HintEvaluator,Storage)==0xc0);
static_assert(offsetof(HintEvaluator,Mask)==0xd8 && offsetof(HintEvaluator,BucketCount)==0xe0);
// PlayerPerceptualEvaluatorClass has a SignalListenerClass subobject at 0x88.
struct PlayerEvaluator {
    void* Primary; std::uint8_t Pad08[0x10]; void* Secondary; std::uint8_t Pad20[0x68];
    void* ListenerTable; void* ListenerLinks; void* Player;
};
static_assert(offsetof(PlayerEvaluator,Primary)==0 && offsetof(PlayerEvaluator,Secondary)==0x18);
static_assert(offsetof(PlayerEvaluator,ListenerTable)==0x88 && offsetof(PlayerEvaluator,Player)==0x98);
static_assert(offsetof(PlayerEvaluator,ListenerLinks)==0x90);
// The evaluation context's owner (+0x58) supplies the player (+0x50).
struct ContextOwner { std::uint8_t Pad00[0x50]; void* Player; };
struct EvaluationContext { std::uint8_t Pad00[0x58]; ContextOwner* Owner; };
static_assert(offsetof(ContextOwner,Player)==0x50 && offsetof(EvaluationContext,Owner)==0x58);
struct GoalWeights { std::uint8_t Pad00[0x190]; std::uint8_t Weights; };
struct GoalManager { std::uint8_t Pad00[0x40]; GoalWeights* Goals; };
struct AIContext { std::uint8_t Pad00[0x28]; GoalManager* Manager; };
struct GoalEvaluator { std::uint8_t Pad00[0x98]; void* Player; AIContext* AI; };
static_assert(offsetof(GoalWeights,Weights)==0x190 && offsetof(GoalManager,Goals)==0x40);
static_assert(offsetof(AIContext,Manager)==0x28 && offsetof(GoalEvaluator,Player)==0x98);
static_assert(offsetof(GoalEvaluator,AI)==0xa0);
struct EffectiveType { std::uint8_t Pad00[0x6b]; std::uint8_t Enabled; std::uint8_t Pad6c[0x15dc]; std::uint64_t Categories; };
static_assert(offsetof(EffectiveType,Enabled)==0x6b && offsetof(EffectiveType,Categories)==0x1648);
} // namespace
namespace leaf {
void* Construct_AIGoalSystemClass_QG(void* self,void* context) {
    return engine::ai::Construct_Goal_System(self,context);
}
REIMPL_REPLACE(0x1406c7970,leaf::Construct_AIGoalSystemClass_QG);
void Destroy_VisiblePlanetForceEvaluator_QG(void* self) {
    auto* s=static_cast<VisibleEvaluator*>(self);
    reimpl::use_original_vtable(&s->Primary,0x1408c1520);
    reimpl::use_original_vtable(&s->Secondary,0x1408c1570);
    statics::Erase_Tree<0x1403ef220,0x28,0x80>(&s->Head,&s->Head,s->Head->Parent);
    reimpl::call<void>(0x140769c94,s->Head,std::uint64_t{0x80});
    game::Destroy_Perceptual_Evaluator(self);
}
REIMPL_REPLACE(0x1406d84e0,leaf::Destroy_VisiblePlanetForceEvaluator_QG);
void* Construct_HintPerceptualEvaluatorClass_QG(void* self) {
    return engine::ai::Construct_Hint_Evaluator(self);
}
REIMPL_REPLACE(0x1406de5f0,leaf::Construct_HintPerceptualEvaluatorClass_QG);
void Destroy_PlayerPerceptualEvaluatorClass_QG(void* self) {
    engine::ai::Delete_Player_Evaluator(self,0);
}
REIMPL_REPLACE(0x1406dfb20,leaf::Destroy_PlayerPerceptualEvaluatorClass_QG);
// Callback installed by 0x1406e09c0.
bool Evaluate_Player_Goal_Weight_QG(void* self,void* context,double* result) {
    auto* s=static_cast<GoalEvaluator*>(self);
    if(s->Player!=static_cast<EvaluationContext*>(context)->Owner->Player) return false;
    std::uint64_t key=~std::uint64_t{0};
    Lookup_Lua_Pointer_Bits_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&key);
    *result=static_cast<double>(Query_Goal_Record_Weight_CX(&s->AI->Manager->Goals->Weights,static_cast<std::uint32_t>(key)));
    return true;
}
REIMPL_REPLACE(0x1406e0560,leaf::Evaluate_Player_Goal_Weight_QG);
// Callbacks installed by 0x1406e68a0 and 0x1406ead30 respectively.
bool Check_Enabled_Type_QG(void* object,std::uintptr_t playerVA,std::uintptr_t maskVA) {
    auto* type=static_cast<EffectiveType*>(GameObject_Get_Effective_Type_OV(object));
    if(!type->Enabled) return false;
    if(Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),*reimpl::at<std::int32_t>(playerVA),object,1)) return false;
    type=static_cast<EffectiveType*>(GameObject_Get_Effective_Type_OV(object));
    return (type->Categories & *reimpl::at<std::uint64_t>(maskVA))!=0;
}
bool Check_First_Enabled_Type_QG(void* object) { return Check_Enabled_Type_QG(object,0x140a44a58,0x140a44a50); }
REIMPL_REPLACE(0x1406e65e0,leaf::Check_First_Enabled_Type_QG);
bool Check_Second_Enabled_Type_QG(void* object) { return Check_Enabled_Type_QG(object,0x140a44a78,0x140a44a70); }
REIMPL_REPLACE(0x1406ea9c0,leaf::Check_Second_Enabled_Type_QG);
// Callback installed by the Lua evaluator binding at 0x140738010.
bool Evaluate_Unit_AI_Fraction_QG(void*,void* context,double* result) {
    void* player=static_cast<EvaluationContext*>(context)->Owner->Player;
    if(!player) return false;
    std::uint64_t categories=~std::uint64_t{0};
    Lookup_Lua_Pointer_Bits_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&categories);
    *result=0.0;
    void* manager=*engine::modes::Tactical_Perception_Grid_Field<void*>();
    if(manager) *result=static_cast<double>(Fraction_Matching_Unit_AI_NQ(manager,categories,player,nullptr));
    return true;
}
REIMPL_REPLACE(0x140737f80,leaf::Evaluate_Unit_AI_Fraction_QG);
} // namespace leaf
