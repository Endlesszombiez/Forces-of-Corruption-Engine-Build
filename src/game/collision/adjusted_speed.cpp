#include "game/collision/collision_common.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p,std::size_t n) { return (*static_cast<F**>(p))[n]; }
// Collision type and GameObjectClass fields read by 140376990.
struct SpeedType { std::uint8_t Gap[0x1fe8]; std::int32_t Kind; std::uint8_t Gap1fec[0x54]; float FlagMultiplier; };
FIELD(SpeedType,Kind,0x1fe8); FIELD(SpeedType,FlagMultiplier,0x2040);
struct SpeedComponent { std::uint8_t Gap[0xd0]; std::uint8_t Active; std::uint8_t GapD1[0x1cb]; std::uint8_t Override; };
FIELD(SpeedComponent,Active,0xd0); FIELD(SpeedComponent,Override,0x29c);
struct ModifierOwner { std::uint8_t Gap[0x138]; struct ModifierSet* Modifiers; }; FIELD(ModifierOwner,Modifiers,0x138);
struct ModifierSet { std::uint8_t Gap[0xa0]; std::uint8_t List[0x10]; }; FIELD(ModifierSet,List,0xa0);
struct SpeedObject { std::uint8_t Gap[0x50]; std::int32_t Id; std::uint8_t Gap54[4]; std::int32_t OwnerId; std::uint8_t Gap5c[0x4c]; SpeedComponent* Component; std::uint8_t GapB0[0x40]; ModifierOwner* ModifierOwnerPtr; std::uint8_t GapF8[0x78]; void* Behavior; std::uint8_t Gap178[0x1c2]; std::uint8_t Kind; std::uint8_t Gap33b[0x66]; std::uint8_t Flags; };
FIELD(SpeedObject,Id,0x50); FIELD(SpeedObject,OwnerId,0x58); FIELD(SpeedObject,Component,0xa8); FIELD(SpeedObject,ModifierOwnerPtr,0xf0); FIELD(SpeedObject,Behavior,0x170); FIELD(SpeedObject,Kind,0x33a); FIELD(SpeedObject,Flags,0x3a1);
struct SpeedMode { void* VTable; std::uint8_t Gap08[0x28]; void* Session; std::uint8_t Gap38[0x1f8]; float Scale; };
FIELD(SpeedMode,VTable,0); FIELD(SpeedMode,Session,0x30); FIELD(SpeedMode,Scale,0x230);
struct PlayerMultipliers { std::uint8_t Gap[0x20b4]; float Space; std::uint8_t Gap20b8[0xdc]; float Land; };
FIELD(PlayerMultipliers,Space,0x20b4); FIELD(PlayerMultipliers,Land,0x2194);
struct SpeedPlayer { std::uint8_t Gap[0x68]; PlayerMultipliers* Type; }; FIELD(SpeedPlayer,Type,0x68);
SpeedMode* Mode() { return *engine::modes::Manager_Field<SpeedMode*,0x38>(); }
// GameModeClass slot 30: AL bool(this), Land/Space=14017dc70,
// Galactic=14013b7d0. Slot 28: int32(this), 14018ceb0/14018cec0/14017d070.
bool Tactical(SpeedMode* mode) { return Slot<bool(*)(void*)>(mode,30)(mode); }
std::int32_t Mode_Kind(SpeedMode* mode) { return Slot<std::int32_t(*)(void*)>(mode,28)(mode); }
#undef FIELD
}
namespace leaf {
float Adjust_Movement_Speed_PO(void* type,void* object,float speed) {
    if(!object) return speed; auto* self=static_cast<SpeedType*>(type); auto* obj=static_cast<SpeedObject*>(object);
    if(obj->Component && obj->Component->Override) speed=collision::Object_Component_Speed(object);
    const auto kind=obj->Kind;
    if(kind==0xff || self->Kind==1) { auto* mode=Mode(); speed=speed*(mode ? mode->Scale : 1.0f); }
    if(collision::Object_Component_State_Is_Seven(object)) speed=speed * engine::config::Fleeing_Infantry_Speed_Bonus();
    if(kind==0xff) speed=speed*collision::Object_Behavior_Factor(object,6);
    else if(static_cast<std::uint32_t>(self->Kind)-1u>2u && self->Kind!=9) return speed;
    float factor=1.0f; if(obj->Component && !obj->Component->Active) factor=engine::config::Engines_Disabled_Speed_Modifier(); speed=speed*factor;
    auto* mode=Mode();
    if(kind==0xff && mode && Tactical(mode)) {
        auto* session=Mode()->Session;
        if(session && collision::Session_Has_Owner(session)) {
            auto* player=collision::Find_Session_Owner(session);
            if(player) {
                auto* owner=collision::Find_Owner_By_Index(collision::Owner_Manager(),obj->OwnerId);
                auto* flagged=collision::Find_Flagged_Owner(collision::Owner_Manager());
                if(owner!=flagged && collision::Find_Owner_By_Index(collision::Owner_Manager(),obj->OwnerId)!=player) {
                    mode=Mode(); const auto modeKind=mode ? Mode_Kind(mode) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
                    if(modeKind==2) {
                        if(!collision::Session_Contains_Object_Id(session,obj->Id)) {
                            auto* value=static_cast<SpeedPlayer*>(collision::Find_Owner_By_Index(collision::Owner_Manager(),obj->OwnerId));
                            // Preserve original null-owner path: it reads absolute address +20b4.
                            auto* multipliers=value ? value->Type : nullptr; speed=speed*multipliers->Space;
                        }
                    } else {
                        mode=Mode(); const auto again=mode ? Mode_Kind(mode) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
                        if(again==1 && !collision::Session_Contains_Object_Id(session,obj->Id)) {
                            auto* value=static_cast<SpeedPlayer*>(collision::Find_Owner_By_Index(collision::Owner_Manager(),obj->OwnerId));
                            auto* multipliers=value ? value->Type : nullptr; speed=speed*multipliers->Land;
                        }
                    }
                }
            }
        }
    }
    auto* modifiers=obj->ModifierOwnerPtr; mode=Mode();
    if(modifiers && mode && Tactical(mode) && modifiers->Modifiers) {
        const auto extra=engine::modifiers::Sum_Maxima(modifiers->Modifiers->List); speed=speed*(extra+1.0f);
    }
    auto* behavior=obj->Behavior; mode=Mode();
    if(behavior && mode && Tactical(mode) && collision::Behavior_Has_Assigned_Object(behavior)) speed=speed * engine::config::Base_Shield_Speed_Modifier();
    if(obj->Flags&2) speed=speed*self->FlagMultiplier; return speed;
}
REIMPL_REPLACE(0x140376990,leaf::Adjust_Movement_Speed_PO);
}
