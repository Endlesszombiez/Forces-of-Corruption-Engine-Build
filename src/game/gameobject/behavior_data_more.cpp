#include "game/production/data.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/gameobject/hardpoint_vector.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/datapack/dp_e/team_data_pack.hpp"
#include "game/datapack/dp_e/transport_data_pack.hpp"

#include "game/datapack/dp_b/infection_data_pack.hpp"
#include "game/datapack/dp_b/idle_data_pack.hpp"
#include "game/datapack/dp_b/invulnerable_data_pack.hpp"
#include "game/datapack/dp_b/land_obstacle_data_pack.hpp"
#include "game/datapack/dp_b/marker_data_pack.hpp"
#include "game/datapack/dp_c/lure_data_pack.hpp"
#include "game/datapack/dp_c/selection_data_pack.hpp"
#include "game/datapack/dp_c/spawn_indigenous_units_data_pack.hpp"
#include "game/datapack/dp_c/squad_leader_data_pack.hpp"
#include "game/datapack/dp_d/special_weapon_data_pack.hpp"
#include "game/datapack/dp_d/tactical_sell_data_pack.hpp"
#include "game/datapack/dp_d/tactical_super_weapon_data_pack.hpp"
#include "game/datapack/dp_d/tactical_under_construction_data_pack.hpp"
#include "game/datapack/dp_d/telekinesis_data_pack.hpp"
#include "game/datapack/dp_d/vehicle_thief_data_pack.hpp"

#include <cstdint>
#include <new>
#include "game/foundation/memory.hpp"

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_ab/leaf_api_ab.hpp"

namespace gameobject {

// 0x140390930: IdleBehaviorClass. Object +0xd8, 0x60 bytes, data constructor 0x140553220.
void* Create_Idle_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0xd8);
    if (*slot == nullptr) {
        void* memory = foundation::Allocate(0x60);
        try {
            *slot = ::new (memory) IdleDataPackClass();
        } catch (...) {
            foundation::Deallocate_Sized(memory, 0x60);
            throw;
        }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390930, Create_Idle_Data);

// 0x140390980: InfectionBehaviorClass. Object +0x218, 0x38 bytes, data constructor 0x140563ea0.
void* Create_Infection_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x218);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x38);
        if (memory != nullptr) {
            *slot = ::new (memory) InfectionDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390980, Create_Infection_Data);

// 0x1403909d0: InvulnerableBehaviorClass. Object +0x1f8, 0x10 bytes, data constructor 0x140565c90.
void* Create_Invulnerable_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1f8);
    if (*slot == nullptr) {
        void* memory=foundation::Allocate(sizeof(InvulnerableDataPackClass));
        try{*slot=::new(memory)InvulnerableDataPackClass;}catch(...){foundation::Deallocate(memory);throw;}
    }
    return *slot;
}
REIMPL_REPLACE(0x1403909d0, Create_Invulnerable_Data);

// 0x140390a20: LandObstacleBehaviorClass. Object +0x208, 0x10 bytes, data constructor 0x140592490.
void* Create_Land_Obstacle_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x208);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x10);
        if (memory != nullptr) {
            *slot = ::new (memory) LandObstacleDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390a20, Create_Land_Obstacle_Data);

// 0x140390b20: LureBehaviorClass. Object +0x1d8, 0x20 bytes, data constructor 0x14058c460.
void* Create_Lure_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1d8);
    if (*slot == nullptr) {
        void* memory = foundation::Allocate(sizeof(LureDataPackClass));
        try {
            *slot = ::new (memory) LureDataPackClass();
        } catch (...) {
            foundation::Deallocate_Sized(memory, sizeof(LureDataPackClass));
            throw;
        }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390b20, Create_Lure_Data);

// 0x140390b70: MarkerBehaviorClass. Object +0x1b8, 0x28 bytes, data constructor 0x1405628b0.
void* Create_Marker_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x1b8);
    if (*slot == nullptr) {
        void* memory = foundation::Allocate(sizeof(MarkerDataPackClass));
        try {
            *slot = ::new (memory) MarkerDataPackClass();
        } catch (...) {
            foundation::Deallocate_Sized(memory, sizeof(MarkerDataPackClass));
            throw;
        }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390b70, Create_Marker_Data);

// 0x140390ca0: ProductionBehaviorClass. Object +0xd0, 0xc8 bytes, data constructor 0x140559680.
void* Create_Production_Data(GameObjectClass* object) {
    auto** slot=reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object)+0xd0);
    if(!*slot)*slot=new engine::production::Production_Data;
    return *slot;
}
REIMPL_REPLACE(0x140390ca0, Create_Production_Data);

// 0x140390cf0: ProjectileBehaviorClass. Object +0xe8, 0xb8 bytes, data constructor 0x14055b4d0.
void* Create_Projectile_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0xe8);
    if (*slot == nullptr) {
        void* memory = ::operator new(0xb8);
        if (memory != nullptr) {
            *slot = static_cast<void*>(leaf::Construct_ProjectileDataPack(memory));
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390cf0, Create_Projectile_Data);

// 0x140390d40: ProximityMineBehaviorClass. Object +0x220, 0x28 bytes, data constructor 0x140564230.
void* Create_Proximity_Mine_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x220);
    if (*slot == nullptr) {
        void* memory = foundation::Allocate(0x28);
        if (memory != nullptr) {
            *slot = static_cast<void*>(leaf::Construct_ProximityMineDataPack(memory));
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390d40, Create_Proximity_Mine_Data);

// 0x140390de0: SelectBehaviorClass. Object +0xb0, 0x68 bytes, data constructor 0x14055be30.
void* Create_Select_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0xb0);
    if (*slot == nullptr) {
        // The owner destroys the concrete pack, then Game_Delete(..., 0x68).
        void* memory = foundation::Allocate(0x68);
        if (memory == nullptr) return nullptr;
        try { *slot = ::new (memory) SelectionDataPackClass(); }
        catch (...) { foundation::Deallocate_Sized(memory, 0x68); throw; }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390de0, Create_Select_Data);

// 0x140390e30: SpawnIndigenousUnitsBehaviorClass via 0x1405313d0; second caller 0x140531b60 unidentified. Object +0x120, 0x40 bytes, data constructor 0x14055c0d0.
void* Create_Spawn_Indigenous_Units_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x120);
    if (*slot == nullptr) {
        void* memory = game_stl::Game_New(0x40);
        if (memory != nullptr) {
            *slot = ::new (memory) SpawnIndigenousUnitsDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390e30, Create_Spawn_Indigenous_Units_Data);

// 0x140390e80: SpawnSquadronBehaviorClass. Object +0x118, 0x68 bytes, data constructor 0x14055c540.
void* Create_Spawn_Squadron_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x118);
    if (*slot == nullptr) {
        void* memory = game_stl::Game_New(0x68);
        if (memory != nullptr) {
            try { *slot = leaf::Construct_SpawnSquadronDataPack(memory); }
            catch (...) { game_stl::Game_Delete(memory, 0x68); throw; }
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390e80, Create_Spawn_Squadron_Data);

// 0x140390ed0: SpecialWeaponBehaviorClass and LobbingSuperweaponBehaviorClass via shared 0x140491c70; GravityControlFieldBehaviorClass via 0x14061bd50. Object +0x158, 0x50 bytes, data constructor 0x140491410.
void* Create_Special_Weapon_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x158);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x50);
        if (memory != nullptr) {
            *slot = ::new (memory) SpecialWeaponDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390ed0, Create_Special_Weapon_Data);

// 0x140390f20: SquadLeaderBehaviorClass. Object +0xe0, 0x28 bytes, data constructor 0x1405608c0.
void* Create_Squad_Leader_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0xe0);
    if (*slot == nullptr) {
        void* memory = foundation::Allocate(0x28);
        if (memory == nullptr) return nullptr;
        try { *slot = ::new (memory) SquadLeaderDataPackClass(); }
        catch (...) { foundation::Deallocate_Sized(memory, 0x28); throw; }
    }
    return *slot;
}
REIMPL_REPLACE(0x140390f20, Create_Squad_Leader_Data);

// 0x140390f70: TacticalBuildObjectsBehaviorClass. Object +0x150, 0x30 bytes, data constructor 0x140561270.
void* Create_Tactical_Build_Objects_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x150);
    if (*slot == nullptr) {
        void* memory = foundation::Allocate(0x30);
        if (memory != nullptr) {
            *slot = static_cast<void*>(leaf::Construct_TacticalBuildObjectsDataPack(memory));
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390f70, Create_Tactical_Build_Objects_Data);

// 0x140391010: TacticalSellBehaviorClass. Object +0x140, 0x10 bytes, data constructor 0x140561650.
void* Create_Tactical_Sell_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x140);
    if (*slot == nullptr) {
        void* memory=foundation::Allocate(sizeof(TacticalSellDataPackClass));
        try{*slot=::new(memory)TacticalSellDataPackClass;}catch(...){foundation::Deallocate(memory);throw;}
    }
    return *slot;
}
REIMPL_REPLACE(0x140391010, Create_Tactical_Sell_Data);

// 0x140391060: TacticalSuperWeaponBehaviorClass. Object +0x148, 0x58 bytes, data constructor 0x140562270.
void* Create_Tactical_Super_Weapon_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x148);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x58);
        if (memory != nullptr) {
            *slot = ::new (memory) TacticalSuperWeaponDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140391060, Create_Tactical_Super_Weapon_Data);

// 0x1403910b0: TacticalUnderConstructionBehaviorClass. Object +0x138, 0x20 bytes, data constructor 0x1405617e0.
void* Create_Tactical_Under_Construction_Data(GameObjectClass* object) {
    auto** slot=reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object)+0x138);
    if(!*slot){void* memory=game_stl::Game_New(sizeof(TacticalUnderConstructionDataPackClass));
        try{*slot=::new(memory)TacticalUnderConstructionDataPackClass;}catch(...){game_stl::Game_Delete(memory,sizeof(TacticalUnderConstructionDataPackClass));throw;}}
    return *slot;
}
REIMPL_REPLACE(0x1403910b0, Create_Tactical_Under_Construction_Data);

// 0x140391100: TeamBehaviorClass. Object +0x110, 0xc8 bytes, data constructor 0x1404ec680.
void* Create_Team_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x110);
    if (*slot == nullptr) {
        void* memory = foundation::Allocate(0xc8);
        try {
            *slot = ::new (memory) TeamDataPackClass();
        } catch (...) {
            foundation::Deallocate_Sized(memory,0xc8);
            throw;
        }
    }
    return *slot;
}
REIMPL_REPLACE(0x140391100, Create_Team_Data);

// 0x140391150: TelekinesisTargetBehaviorClass. Object +0x160, 0x58 bytes, data constructor 0x140561a30.
void* Create_Telekinesis_Target_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x160);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x58);
        if (memory != nullptr) {
            *slot = ::new (memory) TelekinesisDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x140391150, Create_Telekinesis_Target_Data);

// 0x1403911a0: TransportBehaviorClass and TransportLandingBehaviorClass via shared 0x1404f39b0. Object +0xc8, 0xd0 bytes, data constructor 0x1404ed470.
void* Create_Transport_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0xc8);
    if (!*slot) {
        void* memory=foundation::Allocate(sizeof(TransportDataPackClass));
        try{*slot=::new(memory)TransportDataPackClass;}catch(...){foundation::Deallocate(memory);throw;}
    }
    return *slot;
}
REIMPL_REPLACE(0x1403911a0, Create_Transport_Data);

// 0x1403911f0: VehicleThiefBehaviorClass. Object +0x180, 0x18 bytes, data constructor 0x140562010.
void* Create_Vehicle_Thief_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x180);
    if (*slot == nullptr) {
        void* memory = ::operator new(0x18);
        if (memory != nullptr) {
            *slot = ::new (memory) VehicleThiefDataPackClass();
            return *slot;
        }
        *slot = nullptr;
    }
    return *slot;
}
REIMPL_REPLACE(0x1403911f0, Create_Vehicle_Thief_Data);

// 0x140390320: BoardableBehaviorClass (slot 7, tail-jumped). Object +0x238, 0x28 bytes. Inline
// BoardableDataPackClass setup (no separate constructor): the vtable is the
// BoardableDataPackClass vtable 0x1408661a0, then four zeroed words. Returns the
// block, or the existing block when one is already set.
void* Create_Boardable_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x238);
    if (*slot != nullptr) return *slot;
    void* memory = ::operator new(0x28);
    if (memory != nullptr) {
        reimpl::use_original_vtable(memory, 0x1408661a0);
        auto** words = static_cast<void**>(memory);
        words[1] = nullptr;
        words[2] = nullptr;
        words[3] = nullptr;
        words[4] = nullptr;
        *slot = memory;
        return memory;
    }
    *slot = nullptr;
    return nullptr;
}
REIMPL_REPLACE(0x140390320, Create_Boardable_Data);

// 0x140390880: unidentified (caller 0x14039c3a0); DynamicVectorClass<HardPointClass*>. Object +0x2d0, 0x18 bytes. Inline
// DynamicVectorClass<HardPointClass*> setup: vtable 0x140866238, data and
// capacity words zeroed. The original returns nothing; callers ignore it.
void* Create_Hard_Point_Vector_Data(GameObjectClass* object) {
    auto** slot = reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x2d0);
    if (*slot == nullptr) {
        // Match the scalar deleting slot's foundation allocation family.
        auto* vector = static_cast<DynamicVectorClass<void*>*>(foundation::Allocate(0x18));
        Install_Hardpoint_Vector_Table(vector);
        vector->Vector = nullptr;
        vector->ActiveCount = 0;
        vector->VectorMax = 0;
        vector->IsAllocated = 0;
        *slot = vector;
    }
    return *slot;
}
REIMPL_REPLACE(0x140390880, Create_Hard_Point_Vector_Data);

}  // namespace gameobject
