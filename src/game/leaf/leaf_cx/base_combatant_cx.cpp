#include "game/simulation/base_combatant.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include "game/statics/tiny_templates.hpp"
namespace {
struct BaseCombatantCX {void* Primary;void* Secondary;std::uint64_t Field10;void* Listener;std::uint8_t Gap20[0x20];std::uint8_t Mode;std::uint8_t Gap41[3];std::uint32_t Index,Count,Unwritten4c;void* Definition;float Scale;std::uint32_t Zero5c,Zero60,Unwritten64;};
struct CombatInterfaceCX {void** Vtable;std::uint8_t Gap8[0x20];void* Object;};
struct CombatDefinitionCX {std::uint8_t Gap0[0xdec];float Scale;};
static_assert(sizeof(BaseCombatantCX)==0x68 && offsetof(BaseCombatantCX,Mode)==0x40 && offsetof(BaseCombatantCX,Definition)==0x50 && offsetof(BaseCombatantCX,Scale)==0x58);
static_assert(offsetof(CombatInterfaceCX,Object)==0x28 && offsetof(CombatDefinitionCX,Scale)==0xdec);
}
namespace leaf {
void* Construct_Base_Combatant_CX(void* self,void* object,std::uint8_t mode) {
    engine::simulation::Construct_Base_Combatant_Storage(self);
    auto* view=static_cast<BaseCombatantCX*>(self);view->Mode=mode;view->Index=0xffffffff;view->Count=0;view->Definition=nullptr;view->Scale=0;view->Zero5c=0;view->Zero60=0;
    reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(object));
    CombatInterfaceCX* component=nullptr;
    if(object) {
        component=static_cast<CombatInterfaceCX*>(static_cast<GameObjectClass*>(object)->Get_Interface(3));
        if(component)reinterpret_cast<void(*)(void*)>(component->Vtable[0])(component);
    }
    float scale=0;std::uint32_t index;
    if(mode==0) {
        view->Count=static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xb8, 0x148>(component,object));
        auto* definition=reinterpret_cast<CombatDefinitionCX*>(tiny::Get_Qword_Through_Second<0xb8, 0x140>(component,component->Object));view->Definition=definition;if(definition)scale=definition->Scale;
        index=static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xb8, 0x13c>(component,component->Object));
    }else {
        view->Count=static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xb8, 0x130>(component,object));
        auto* definition=reinterpret_cast<CombatDefinitionCX*>(tiny::Get_Qword_Through_Second<0xb8, 0x128>(component,object));view->Definition=definition;if(definition)scale=definition->Scale;
        index=static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xb8, 0x124>(component,component->Object));
    }
    view->Index=index;view->Scale=scale;view->Zero5c=0;view->Zero60=0;
    reinterpret_cast<void(*)(void*)>(component->Vtable[1])(component);return self;
}
REIMPL_REPLACE(0x1406cb700,Construct_Base_Combatant_CX);
}
