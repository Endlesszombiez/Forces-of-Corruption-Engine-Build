#include "game/statics/msvc_stl.hpp"
// Lazy GameObjectClass behavior-data creators (recovered). Each row: function ->
// object offset -> allocation size -> data constructor -> behavior that calls it.
// Offsets and sizes were read from the disassembly of each function.
//
// Registered (REIMPL_REPLACE):
//   function   name                                    offset  size   ctor       behavior
//   140390140  Create_Unit_AI_Data                    0x0108  0x098  140550ed0  UnitAIBehaviorClass
//   140390190  Create_Ability_Countdown_Data          0x01e8  0x2c8  140562970  AbilityCountdownBehaviorClass
//   1403901e0  Create_Affected_By_Shield_Data         0x0170  0x020  14053e0f0  AffectedByShieldBehaviorClass
//   140390230  Create_Ambient_SFX_Data                0x0128  0x010  140551b30  AmbientSFXBehaviorClass
//   140390280  Create_Barrage_Area_Data               0x0178  0x010  140562eb0  BarrageAreaBehaviorClass
//   1403902d0  Create_Base_Shield_Data                0x01c8  0x018  140563580  BaseShieldBehaviorClass
//   140390380  Create_Bomb_Data                       0x0190  0x018  140551c90  BombBehaviorClass
//   1403903d0  Create_Buzz_Droids_Data                0x0228  0x040  1405645a0  BuzzDroidsBehaviorClass
//   140390420  Create_Capture_Point_Data              0x01e0  0x010  140562940  CapturePointBehaviorClass
//   140390470  Create_Cash_Point_Data                 0x0198  0x010  140551db0  CashPointBehaviorClass
//   1403904c0  Create_Corrupt_Systems_Data            0x0230  0x018  1405649f0  CorruptSystemsBehaviorClass
//   140390510  Create_Damage_Tracking_Data            0x01a0  0x058  140552220  DamageTrackingBehaviorClass
//   140390560  Create_Death_Data                      0x01d0  0x048  14058bfb0  DeathBehaviorClass
//   1403905b0  Create_Debris_Data                     0x0130  0x018  140552650  DebrisBehaviorClass
//   140390600  Create_Demolition_Data                 0x0188  0x050  140552830  DemolitionBehaviorClass
//   140390650  Create_Deploy_Troopers_Data            0x01f0  0x060  140563060  DeployTroopersBehaviorClass
//   1403906a0  Create_Dynamic_Transform_Data          0x0240  0x060  140564c20  DynamicTransformBehaviorClass
//   1403906f0  Create_Earthquake_Target_Data          0x0168  0x058  140563740  EarthquakeTargetBehaviorClass
//   140390790  Create_Fleet_Data                      0x00c0  0x098  1405528e0  FleetBehaviorClass
//   1403907e0  Create_Set_GUI_Index_Event_Data        0x01b0  0x038  140564ed0  SetGUIIndexEventClass (slot 4, an event, not a behavior)
//   140390830  Create_Garrison_Data                   0x0210  0x038  140563b30  GarrisonUnit/GarrisonVehicle/GarrisonHoverTransport via shared 0x140443690; second caller 0x140444310 unidentified
//   1403908e0  Create_Hint_Data                       0x01c0  0x028  1404ee250  HintBehaviorClass
//   140390930  Create_Idle_Data                       0x00d8  0x060  140553220  IdleBehaviorClass
//   140390980  Create_Infection_Data                  0x0218  0x038  140563ea0  InfectionBehaviorClass
//   1403909d0  Create_Invulnerable_Data               0x01f8  0x010  140565c90  InvulnerableBehaviorClass
//   140390a20  Create_Land_Obstacle_Data              0x0208  0x010  140592490  LandObstacleBehaviorClass
//   140390b20  Create_Lure_Data                       0x01d8  0x020  14058c460  LureBehaviorClass
//   140390b70  Create_Marker_Data                     0x01b8  0x028  1405628b0  MarkerBehaviorClass
//   140390ca0  Create_Production_Data                 0x00d0  0x0c8  140559680  ProductionBehaviorClass
//   140390cf0  Create_Projectile_Data                 0x00e8  0x0b8  14055b4d0  ProjectileBehaviorClass
//   140390d40  Create_Proximity_Mine_Data             0x0220  0x028  140564230  ProximityMineBehaviorClass
//   140390de0  Create_Select_Data                     0x00b0  0x068  14055be30  SelectBehaviorClass
//   140390e30  Create_Spawn_Indigenous_Units_Data     0x0120  0x040  14055c0d0  SpawnIndigenousUnitsBehaviorClass via 0x1405313d0; second caller 0x140531b60 unidentified
//   140390e80  Create_Spawn_Squadron_Data             0x0118  0x068  14055c540  SpawnSquadronBehaviorClass
//   140390ed0  Create_Special_Weapon_Data             0x0158  0x050  140491410  SpecialWeaponBehaviorClass and LobbingSuperweaponBehaviorClass via shared 0x140491c70; GravityControlFieldBehaviorClass via 0x14061bd50
//   140390f20  Create_Squad_Leader_Data               0x00e0  0x028  1405608c0  SquadLeaderBehaviorClass
//   140390f70  Create_Tactical_Build_Objects_Data     0x0150  0x030  140561270  TacticalBuildObjectsBehaviorClass
//   140391010  Create_Tactical_Sell_Data              0x0140  0x010  140561650  TacticalSellBehaviorClass
//   140391060  Create_Tactical_Super_Weapon_Data      0x0148  0x058  140562270  TacticalSuperWeaponBehaviorClass
//   1403910b0  Create_Tactical_Under_Construction_Data 0x0138  0x020  1405617e0  TacticalUnderConstructionBehaviorClass
//   140391100  Create_Team_Data                       0x0110  0x0c8  1404ec680  TeamBehaviorClass
//   140391150  Create_Telekinesis_Target_Data         0x0160  0x058  140561a30  TelekinesisTargetBehaviorClass
//   1403911a0  Create_Transport_Data                  0x00c8  0x0d0  1404ed470  TransportBehaviorClass and TransportLandingBehaviorClass via shared 0x1404f39b0
//   1403911f0  Create_Vehicle_Thief_Data              0x0180  0x018  140562010  VehicleThiefBehaviorClass
//   140390320  Create_Boardable_Data                  0x0238  0x028  inline, vtable 1408661a0  BoardableBehaviorClass (slot 7, tail-jumped)
//   140390880  Create_Hard_Point_Vector_Data          0x02d0  0x018  inline, vtable 140866238  unidentified (caller 0x14039c3a0); DynamicVectorClass<HardPointClass*>
//
// Examined, not registered (open questions in the report):
//   140390740  (unnamed)                              0x00f8  0x038  140379bd0  9 callers (1402a00b0, 1402afdb0, 1402bfdd0, 140379df0, 1404446b0, 140498170, 14063fae0, 140644330, 14070eec0), none virtual
//   140390ad0  (unnamed)                              0x00a8  0x2c0  140553f00  2 owners: TacticalSuperWeaponBehaviorClass (0x14042a0a0) and shared stub 0x140569ee0 used by FleetLocomotor, LandTeamContainerLocomotor, FighterLocomotor
//   140390d90  (unnamed)                              0x0200  0x020  140532990  4 non-virtual callers (140355e00, 140358700, 14035b4d0, 1403a9e30)
//   140390fc0  (unnamed)                              0x00f0  0x1a0  140380540  8 callers: ShieldBehavior, WeaponBehavior, TeamTargeting/Targeting (0x140566160), EnergyPoolBehavior, TurretBehavior, CombatBonusAbility slot 5 (0x1406f4bf0), plus non-virtual 14029bcd0 and 1402b5ad0

#include "game/gameobject/behavior_data.hpp"

#include "game/datapack/ambient_sfx_data_pack.hpp"
#include "game/datapack/dp_a/ability_countdown_data_pack.hpp"
#include "game/datapack/dp_a/affected_by_shield_data_pack.hpp"
#include "game/datapack/dp_a/ai_data_pack.hpp"
#include "game/datapack/dp_a/barrage_area_data_pack.hpp"
#include "game/datapack/dp_a/base_shield_data_pack.hpp"
#include "game/datapack/dp_a/bomb_data_pack.hpp"
#include "game/datapack/dp_a/buzz_droids_data_pack.hpp"
#include "game/datapack/dp_a/capture_point_data_pack.hpp"
#include "game/datapack/dp_a/cash_point_data_pack.hpp"
#include "game/datapack/dp_a/corrupt_systems_data_pack.hpp"
#include "game/datapack/dp_a/damage_tracking_data_pack.hpp"
#include "game/datapack/dp_a/debris_data_pack.hpp"
#include "game/datapack/dp_a/demolition_data_pack.hpp"
#include "game/datapack/dp_b/death_data_pack.hpp"
#include "game/datapack/dp_b/deploy_troopers_data_pack.hpp"
#include "game/datapack/dp_b/earthquake_data_pack.hpp"
#include "game/datapack/dp_b/garrison_data_pack.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/datapack/dp_b/hint_data_pack.hpp"

#include <cstdint>
#include <new>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"

namespace gameobject {

// 0x140390140: UnitAIBehaviorClass. Object +0x108, 0x98 bytes, data constructor 0x140550ed0.
void* Create_Unit_AI_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x108);
    if (*slot == nullptr) {
        // The owner destroys the concrete pack, then Game_Delete(..., 0x98).
        void* memory = foundation::Allocate(0x98);
        if (memory == nullptr) return nullptr;
        try { *slot = ::new (memory) AIDataPackClass(); }
        catch (...) { foundation::Deallocate_Sized(memory, 0x98); throw; }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390140, Create_Unit_AI_Data);

// 0x140390190: AbilityCountdownBehaviorClass. Object +0x1e8, 0x2c8 bytes, data constructor 0x140562970.
void* Create_Ability_Countdown_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1e8);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x2c8);
        if (memory != nullptr) {
            *slot = ::new (memory) AbilityCountdownDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390190, Create_Ability_Countdown_Data);

// 0x1403901e0: AffectedByShieldBehaviorClass. Object +0x170, 0x20 bytes, data constructor 0x14053e0f0.
void* Create_Affected_By_Shield_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x170);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x20);
        if (memory != nullptr) {
            *slot = ::new (memory) AffectedByShieldDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x1403901e0, Create_Affected_By_Shield_Data);

// 0x140390230: AmbientSFXBehaviorClass. Object +0x128, 0x10 bytes, data constructor 0x140551b30.
void* Create_Ambient_SFX_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x128);
    if (*slot == nullptr) {
        // The owner destroys the concrete pack, then Game_Delete(..., 0x10).
        void* memory = foundation::Allocate(0x10);
        if (memory == nullptr) return nullptr;
        try { *slot = ::new (memory) AmbientSFXDataPackClass(); }
        catch (...) { foundation::Deallocate_Sized(memory, 0x10); throw; }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390230, Create_Ambient_SFX_Data);

// 0x140390280: BarrageAreaBehaviorClass. Object +0x178, 0x10 bytes, data constructor 0x140562eb0.
void* Create_Barrage_Area_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x178);
    if (*slot == nullptr) {
        // Matched with the owner's concrete destructor and Game_Delete(..., 0x10).
        void* memory = foundation::Allocate(0x10);
        if (memory == nullptr) return nullptr;
        try { *slot = ::new (memory) BarrageAreaDataPackClass(); }
        catch (...) { foundation::Deallocate_Sized(memory, 0x10); throw; }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390280, Create_Barrage_Area_Data);

// 0x1403902d0: BaseShieldBehaviorClass. Object +0x1c8, 0x18 bytes, data constructor 0x140563580.
void* Create_Base_Shield_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1c8);
    if (*slot == nullptr) {
        void* memory = foundation::Allocate(0x18);
        if (memory != nullptr) {
            *slot = ::new (memory) BaseShieldDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x1403902d0, Create_Base_Shield_Data);

// 0x140390380: BombBehaviorClass. Object +0x190, 0x18 bytes, data constructor 0x140551c90.
void* Create_Bomb_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x190);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x18);
        if (memory != nullptr) {
            *slot = ::new (memory) BombDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390380, Create_Bomb_Data);

// 0x1403903d0: BuzzDroidsBehaviorClass. Object +0x228, 0x40 bytes, data constructor 0x1405645a0.
void* Create_Buzz_Droids_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x228);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x40);
        if (memory != nullptr) {
            *slot = ::new (memory) BuzzDroidsDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x1403903d0, Create_Buzz_Droids_Data);

// 0x140390420: CapturePointBehaviorClass. Object +0x1e0, 0x10 bytes, data constructor 0x140562940.
void* Create_Capture_Point_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1e0);
    if (*slot == nullptr) {
        void* memory = foundation::Allocate(sizeof(CapturePointDataPackClass));
        try { *slot = ::new (memory) CapturePointDataPackClass(); }
        catch (...) { foundation::Deallocate_Sized(memory,sizeof(CapturePointDataPackClass));throw; }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390420, Create_Capture_Point_Data);

// 0x140390470: CashPointBehaviorClass. Object +0x198, 0x10 bytes, data constructor 0x140551db0.
void* Create_Cash_Point_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x198);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x10);
        if (memory != nullptr) {
            *slot = ::new (memory) CashPointDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390470, Create_Cash_Point_Data);

// 0x1403904c0: CorruptSystemsBehaviorClass. Object +0x230, 0x18 bytes, data constructor 0x1405649f0.
void* Create_Corrupt_Systems_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x230);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x18);
        if (memory != nullptr) {
            *slot = ::new (memory) CorruptSystemsDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x1403904c0, Create_Corrupt_Systems_Data);

// 0x140390510: DamageTrackingBehaviorClass. Object +0x1a0, 0x58 bytes, data constructor 0x140552220.
void* Create_Damage_Tracking_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1a0);
    if (*slot == nullptr) {
        void* memory = game_stl::Game_New(0x58);
        try {
            *slot = ::new (memory) DamageTrackingDataPackClass();
        } catch (...) {
            game_stl::Game_Delete(memory, 0x58);
            throw;
        }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390510, Create_Damage_Tracking_Data);

// 0x140390560: DeathBehaviorClass. Object +0x1d0, 0x48 bytes, data constructor 0x14058bfb0.
void* Create_Death_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1d0);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x48);
        if (memory != nullptr) {
            *slot = ::new (memory) DeathDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390560, Create_Death_Data);

// 0x1403905b0: DebrisBehaviorClass. Object +0x130, 0x18 bytes, data constructor 0x140552650.
void* Create_Debris_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x130);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x18);
        if (memory != nullptr) {
            *slot = ::new (memory) DebrisDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x1403905b0, Create_Debris_Data);

// 0x140390600: DemolitionBehaviorClass. Object +0x188, 0x50 bytes, data constructor 0x140552830.
void* Create_Demolition_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x188);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x50);
        if (memory != nullptr) {
            *slot = ::new (memory) DemolitionDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390600, Create_Demolition_Data);

// 0x140390650: DeployTroopersBehaviorClass. Object +0x1f0, 0x60 bytes, data constructor 0x140563060.
void* Create_Deploy_Troopers_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1f0);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x60);
        if (memory != nullptr) {
            *slot = ::new (memory) DeployTroopersDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390650, Create_Deploy_Troopers_Data);

// 0x1403906a0: DynamicTransformBehaviorClass. Object +0x240, 0x60 bytes, data constructor 0x140564c20.
void* Create_Dynamic_Transform_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x240);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x60);
        if (memory != nullptr) {
            *slot = static_cast<void*>(leaf::Construct_Dynamic_Transform_XQ(memory));
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x1403906a0, Create_Dynamic_Transform_Data);

// 0x1403906f0: EarthquakeTargetBehaviorClass. Object +0x168, 0x58 bytes, data constructor 0x140563740.
void* Create_Earthquake_Target_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x168);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x58);
        if (memory != nullptr) {
            *slot = ::new (memory) EarthquakeDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x1403906f0, Create_Earthquake_Target_Data);

// 0x140390790: FleetBehaviorClass. Object +0xc0, 0x98 bytes, data constructor 0x1405528e0.
void* Create_Fleet_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0xc0);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x98);
        if (memory != nullptr) {
            *slot = static_cast<void*>(leaf::Construct_FleetDataPack(memory));
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390790, Create_Fleet_Data);

// 0x1403907e0: SetGUIIndexEventClass (slot 4, an event, not a behavior). Object +0x1b0, 0x38 bytes, data constructor 0x140564ed0.
void* Create_Set_GUI_Index_Event_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1b0);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x38);
        if (memory != nullptr) {
            *slot = ::new (memory) GUIDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x1403907e0, Create_Set_GUI_Index_Event_Data);

// 0x140390830: GarrisonUnit/GarrisonVehicle/GarrisonHoverTransport via shared 0x140443690; second caller 0x140444310 unidentified. Object +0x210, 0x38 bytes, data constructor 0x140563b30.
void* Create_Garrison_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x210);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x38);
        if (memory != nullptr) {
            *slot = ::new (memory) GarrisonDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390830, Create_Garrison_Data);

// 0x1403908e0: HintBehaviorClass. Object +0x1c0, 0x28 bytes, data constructor 0x1404ee250.
void* Create_Hint_Data(GameObjectClass* object) {
    auto** slot=reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object)+0x1c0);
    if(!*slot){
        void* memory=game_stl::Game_New(sizeof(HintDataPackClass));
        try{*slot=::new(memory)HintDataPackClass;}catch(...){game_stl::Game_Delete(memory,sizeof(HintDataPackClass));throw;}
    }
    return *slot;
}
REIMPL_REPLACE(0x1403908e0, Create_Hint_Data);

}  // namespace gameobject
