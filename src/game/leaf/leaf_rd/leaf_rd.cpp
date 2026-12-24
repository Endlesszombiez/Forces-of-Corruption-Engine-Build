#include "game/statics/tiny_templates.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/ability/bounty_on_faction_runtime.hpp"
#include "game/ability/system_spy_runtime.hpp"
#include "game/ability/galactic_stealth_runtime.hpp"
#include "game/render/ref_count.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_context.hpp"
#include "game/io/logging.hpp"
#include "leaf_api_rd.hpp"
#include "core/hook.hpp"
#include "game/application/debug_window_manager.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
template<class F> F Slot(void* p, std::size_t slot) { return (*static_cast<F**>(p))[slot]; }
// Local layouts follow the loads/stores at the assigned addresses; original
// names are unknown except for the RTTI classes named at their entry points.
struct Shell { std::uint8_t Unknown00[0xc8]; void* Track; };
static_assert(offsetof(Shell,Track)==0xc8);
struct Ability {
    void* Vtable; void* RefVtable; std::uint8_t Unknown10[0x168];
    union { std::uint32_t State; std::uint64_t State64; };
    game_stl::Vector<game_stl::String> Names;
    std::uint8_t Active;
};
static_assert(offsetof(Ability,Vtable)==0);
static_assert(offsetof(Ability,RefVtable)==8);
static_assert(offsetof(Ability,State)==0x178);
static_assert(offsetof(Ability,Names)==0x180);
static_assert(offsetof(Ability,Active)==0x198);
struct MainLog { void* Vtable; std::uint32_t State; };
static_assert(offsetof(MainLog,State)==8);
struct MembershipOwner { std::uint8_t Unknown00[0x1360]; std::uint8_t Members[0x30]; std::int32_t Count; };
static_assert(offsetof(MembershipOwner,Members)==0x1360);
static_assert(offsetof(MembershipOwner,Count)==0x1390);
struct MembershipObject { void* Vtable; std::uint64_t Unknown08; std::uint8_t Membership[0x10]; };
static_assert(offsetof(MembershipObject,Membership)==0x10);
struct Window { void* Vtable; std::uint8_t Unknown08[0x28]; HWND Handle; };
static_assert(offsetof(Window,Handle)==0x30);
struct DebugManager { void* Vtable; Window* Child; std::uint8_t Unknown10[0x28]; std::uint8_t Enabled; };
static_assert(offsetof(DebugManager,Child)==8);
static_assert(offsetof(DebugManager,Enabled)==0x38);
struct MovementManager { void* Vtable; std::uint8_t Map[0x40]; };
static_assert(offsetof(MovementManager,Map)==8);
// Texture: alTexture reference (RefCountClass).
struct TextureRecord { void* Texture; std::uint64_t Unknown08; void* Reference; };
static_assert(offsetof(TextureRecord,Texture)==0);
static_assert(offsetof(TextureRecord,Reference)==0x10);
static_assert(sizeof(TextureRecord)==0x18);
struct LocomotorState { std::uint8_t Unknown00[8]; std::uint32_t Position[3]; std::uint8_t Unknown14[0x24]; std::uint32_t Angles[3]; std::uint8_t Unknown44[4]; std::uint32_t Mode; };
static_assert(offsetof(LocomotorState,Position)==8);
static_assert(offsetof(LocomotorState,Angles)==0x38);
static_assert(offsetof(LocomotorState,Mode)==0x48);
struct Object {
    std::uint8_t Unknown00[0x78]; std::uint32_t Position[3];
    std::uint8_t Unknown84[0x24]; LocomotorState* Locomotor;
    std::uint8_t Unknownb0[0x1e8]; void* Movement;
    std::uint8_t Unknown2a0[0x10]; Object* Parent;
};
static_assert(offsetof(Object,Position)==0x78);
static_assert(offsetof(Object,Locomotor)==0xa8);
static_assert(offsetof(Object,Movement)==0x298);
static_assert(offsetof(Object,Parent)==0x2b0);
struct Behavior { std::uint8_t Unknown00[0x28]; Object* Owner; };
static_assert(offsetof(Behavior,Owner)==0x28);
struct Dialog { std::int32_t Id; std::uint8_t Unknown04[0xdc]; std::uint8_t Disabled; };
static_assert(offsetof(Dialog,Id)==0);
static_assert(offsetof(Dialog,Disabled)==0xe0);
struct DialogNode { DialogNode* Next; void* Previous; Dialog* Value; };
static_assert(offsetof(DialogNode,Next)==0);
static_assert(offsetof(DialogNode,Value)==0x10);
struct DialogOwner { std::uint8_t Unknown00[0x90]; DialogNode* Head; std::uint64_t Count; };
static_assert(offsetof(DialogOwner,Head)==0x90);
static_assert(offsetof(DialogOwner,Count)==0x98);
struct SteamContext { std::uint8_t Unknown00[0x20]; void* Matchmaking; std::uint8_t Unknown28[0x18]; void* Friends; };
static_assert(offsetof(SteamContext,Matchmaking)==0x20);
static_assert(offsetof(SteamContext,Friends)==0x40);
struct JoinResult { std::uint32_t Result; std::uint32_t Unknown04; std::uint64_t Lobby; };
static_assert(offsetof(JoinResult,Result)==0);
static_assert(offsetof(JoinResult,Lobby)==8);
struct LobbyOwner { std::uint8_t Unknown00[0x160]; std::uint64_t Lobby, Owner; std::uint8_t Unknown170[0xe4]; std::uint32_t State; };
static_assert(offsetof(LobbyOwner,Lobby)==0x160);
static_assert(offsetof(LobbyOwner,Owner)==0x168);
static_assert(offsetof(LobbyOwner,State)==0x254);
struct Child { void* Object; std::uint64_t Unknown08; };
static_assert(sizeof(Child)==0x10);
static_assert(offsetof(Child,Object)==0);
struct Renderable { std::uint8_t Unknown00[0xf0]; Child* Children; };
static_assert(offsetof(Renderable,Children)==0xf0);
struct Evaluator { void* Vtable; std::uint8_t Unknown08[0x10]; void* ListenerVtable; std::uint8_t Unknown20[0x90]; MultiLinkedListMember Listener; };
static_assert(offsetof(Evaluator,ListenerVtable)==0x18);
static_assert(offsetof(Evaluator,Listener)==0xb0);
struct RenderHolder { std::uint8_t Unknown00[0x48]; void* Renderable; };
static_assert(offsetof(RenderHolder,Renderable)==0x48);
struct Descriptor { void* Unknown00; Descriptor* Base; };
static_assert(offsetof(Descriptor,Base)==8);
struct AbilityStatus { void* Vtable; std::uint64_t Unknown08; std::uint32_t References; };
static_assert(offsetof(AbilityStatus,References)==0x10);
struct Record { void* Reference; std::uint64_t Unknown08; game_stl::Vector<std::uint32_t> Values; };
static_assert(offsetof(Record,Reference)==0);
static_assert(offsetof(Record,Values)==0x10);
struct RangeAbility { std::uint8_t Unknown00[0x18]; game_stl::String Name; std::uint8_t Unknown38[0x140]; float Minimum, Maximum; };
static_assert(offsetof(RangeAbility,Name)==0x18);
static_assert(offsetof(RangeAbility,Minimum)==0x178);
static_assert(offsetof(RangeAbility,Maximum)==0x17c);
SteamContext* Steam_Context() {
    return engine::steam::Context_Call<SteamContext*(*)(void*)>();
}
std::uintptr_t Close_Debug_Child(DebugManager* manager) {
    if (!manager->Child) return 0;
    std::uintptr_t result=0;
    if (manager->Child->Handle)
        result=static_cast<std::uintptr_t>((*reimpl::at<LRESULT(WINAPI*)(HWND,UINT,WPARAM,LPARAM)>(reimpl::Import::USER32_SendMessageA))(manager->Child->Handle,0x10,0,0));
    if (manager->Child) {
        // signature from call site 0x14047fba7 / 0x14047fdcb: rcx loaded
        // after SendMessageA; no other argument register is defined.
        result=Slot<std::uintptr_t(*)(void*)>(manager->Child,1)(manager->Child);
        manager->Child=nullptr;
    }
    return result;
}
void Delete_If_Requested(void* self,std::uint32_t flags,std::uint64_t size) {
    if (flags&1) reimpl::call<void>(0x140769c94,self,size);
}
}
namespace leaf {
std::uintptr_t ShellComponent_Release_Track_RD(void* self) {
    auto* shell=static_cast<Shell*>(self);
    std::uintptr_t result=0;
    // A retained Shell reference keeps the model alive while every possible
    // scene membership is retired. Detach is idempotent after partial failure.
    if(shell->Track){auto* bar=engine::ui::Command_Bar();for(unsigned offset:{0xfb8u,0xfc8u,0xfd8u}){
        void* scene=*reinterpret_cast<void**>(static_cast<unsigned char*>(bar)+offset);
        if(scene)result=Slot<std::uintptr_t(*)(void*,void*)>(scene,6)(scene,shell->Track);
    }}
    if (shell->Track) {
        // signature from call site 0x140354f16: rcx reloaded after dispatch;
        // return rax passes through the subsequent null store (rule 5).
        result=engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(shell->Track));
        shell->Track=nullptr;
    }
    return result;
}
void* GalacticStealthAbility_Delete_RD(void* self,std::uint32_t flags) {
    auto* ability=static_cast<Ability*>(self);
    ability->State=0;
    engine::abilities::Install_Galactic_Stealth_Table(self);
    game::Destroy_Special_Ability(self);
    if(flags&1)game_stl::Game_Delete(self,0x180); return self;
}
void* MainLogWindow_Delete_RD(void* self,std::uint32_t flags) {
    reimpl::use_original_vtable(self,0x140890bf8);
    static_cast<MainLog*>(self)->State=0;
    engine::logging::Set_Output_Callback(nullptr);
    *reimpl::at<void*>(0x140b39080)=nullptr;
    reimpl::original<void(*)(void*)>(0x140530aa0)(self);
    Delete_If_Requested(self,flags,0xa0); return self;
}
std::uintptr_t Drain_Membership_Objects_RD(void* self) {
    auto* owner=static_cast<MembershipOwner*>(self);
    std::uintptr_t result=0;
    while(owner->Count>0) {
        void* detached; // original rsp+30..38 is an eight-byte output slot.
        auto* member=static_cast<std::uint8_t*>(Take_First_Membership(owner->Members,&detached));
        result=reinterpret_cast<std::uintptr_t>(member);
        if(member) {
            auto* object=reinterpret_cast<MembershipObject*>(reinterpret_cast<std::uintptr_t>(member) - offsetof(MembershipObject,Membership));
            if(object) {
                // signature from call site 0x14019dbf2: rcx is the containing
                // object, volatile arguments from Take_First_Membership are dead.
                result=Slot<std::uintptr_t(*)(void*)>(object,1)(object);
            }
        }
    }
    return result;
}
std::uintptr_t DebugWindowManager_Close_RD(void* self) {
    auto* manager=static_cast<DebugManager*>(self); manager->Enabled=0;
    return Close_Debug_Child(manager);
}
void* MovementClassManager_Delete_RD(void* self,std::uint32_t flags) {
    return foundation::Destroy_Movement_Class_Manager(self,flags);
}
void Destroy_Texture_Records_RD(void*,void* first,void* last) {
    auto* end=static_cast<TextureRecord*>(last);
    for(auto* record=static_cast<TextureRecord*>(first);record!=end;++record) {
        if(record->Reference) {
            // signature from call site 0x14014ec21: rcx receiver; rdx and r8
            // still contain the incoming range on the first iteration. The
            // reference operation has no result consumed by this routine.
            Slot<void(*)(void*,void*,void*)>(record->Reference,1)(record->Reference,first,last);
        }
        // Record +0 is an alTexture reference (RefCountClass slot 1 =
        // Release, 0x1401f92c0); call site 0x14014ec2f passes only rcx.
        if(record->Texture) Slot<void(*)(void*)>(record->Texture,1)(record->Texture);
    }
}
std::uint32_t FighterLocomotor_Attach_RD(void* self,void* object) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(object));
    auto* state=static_cast<Object*>(object)->Locomotor;
    tiny::Set_Dword_Field<0x48>(state,0x1c);
    auto* owner=static_cast<Behavior*>(self)->Owner;
    auto* source=owner->Parent ? owner->Parent : owner;
    state->Position[0]=source->Position[0]; state->Position[1]=source->Position[1];
    return state->Position[2]=source->Position[2];
}
void* SystemSpyAbility_Delete_RD(void* self,std::uint32_t flags) {
    auto* ability=static_cast<Ability*>(self);
    engine::abilities::Install_System_Spy_Table(self);
    ability->State64=0; ability->Names.First=nullptr; ability->Names.Last=nullptr;
    game::Destroy_Special_Ability(self);
    if(flags&1)game_stl::Game_Delete(self,0x190); return self;
}
float SimpleSpace_Movement_Factor_RD(void* self) {
    auto* behavior=static_cast<Behavior*>(self);
    auto* owner=behavior->Owner; if(!owner) return 0.0f;
    void* movement=owner->Movement;
    float value=Movement_Scaled_Factor_PT(movement,owner);
    if(value==0.0f) return collision::Collision_Type_Speed(movement,behavior->Owner);
    return value;
}
std::uintptr_t Invoke_Named_Control_Slot12_RD(void* self,std::int32_t id,const std::string* name) {
    auto* owner=static_cast<DialogOwner*>(self);
    if(!owner->Count) return 0;
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        auto* dialog=node->Value;
        if(!dialog->Disabled && dialog->Id==id) {
            if(!dialog) return 0;
            void* control=Find_Entry_By_Name(dialog,name); if(!control) return 0;
            void* table=*static_cast<void**>(control);
            // signature from call site 0x1401c2a2f: rcx receiver, rdx holds
            // the loaded vtable; tail return uses uintptr_t under rule 5.
            return Slot<std::uintptr_t(*)(void*,void*)>(control,12)(control,table);
        }
    }
    return 0;
}
std::uintptr_t SteamFriends_Set_Played_With_RD(std::uintptr_t initial,const std::uint64_t* id) {
    return engine::steam::Accept_Steam_Peer(*id);
}
bool FighterLocomotor_Set_Direction_RD(void* self,const void* direction) {
    auto* state=static_cast<Behavior*>(self)->Owner->Locomotor;
    if(state->Mode!=0x1f) return false;
    float origin[3]={0,0,0};
    float result[5]; // rsp+2c..40: 20 bytes, helper writes the first 12.
    auto* angles=static_cast<std::uint32_t*>(Direction_To_Euler_BV(result,origin,direction));
    state->Angles[0]=angles[0]; state->Angles[1]=angles[1]; state->Angles[2]=angles[2];
    return true;
}
void Replace_Render_Child_RD(void* self,std::int32_t index,void* object) {
    auto* child=static_cast<Renderable*>(self)->Children+index;
    if(child->Object!=object) {
        if(child->Object) {
            // signature from call site 0x14014d333: rcx old receiver,
            // edx incoming index, r8 incoming replacement.
            Slot<void(*)(void*,std::int32_t,void*)>(child->Object,1)(child->Object,index,object);
        }
        child->Object=object;
        if(object) {
            // signature from call site 0x14014d344: rcx replacement; no
            // result used. This is the reference object's slot 0 retain.
            Slot<void(*)(void*)>(object,0)(object);
        }
    }
    // Rule 7: xref.py finds no callers or data references to this wrapper;
    // recovered direct tail callee is void, so no return contract uses rax.
    Aggregate_Renderable_Bounds_CN(self);
}
void* FoggedPlanetUnitEvaluator_Delete_RD(void* self,std::uint32_t flags) {
    auto* evaluator=static_cast<Evaluator*>(self);
    reimpl::use_original_vtable(self,0x1408b4638);
    evaluator->ListenerVtable=reimpl::at<void>(0x1408b46a0);
    reimpl::use_original_vtable(&evaluator->Listener,0x140857a30);
    evaluator->Listener.MultiLinkedListMember::Unlink_All();
    reimpl::use_original_vtable(self,0x1408b45b8);
    evaluator->ListenerVtable=reimpl::at<void>(0x1408b4620);
    Destroy_Visible_Planet_Evaluator_QF(self);
    Delete_If_Requested(self,flags,0xe0); return self;
}
std::uintptr_t AbilityBlockStatus_Detach_RD(void* self,void* sender) {
    auto* status=static_cast<AbilityStatus*>(self); --status->References;
    // The original tests this-0x30 but forwards the unadjusted secondary
    // this pointer, except for the original's special this==0x30 case.
    void* listener=reinterpret_cast<std::uintptr_t>(self)==0x30 ? nullptr : self;
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),sender,listener,0x29);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),sender,listener,0x10);
    return Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),sender,listener,0xb);
}
std::uintptr_t Steam_Lobby_Joined_RD(void* self,const void* result,std::uint8_t failed) {
    auto* owner=static_cast<LobbyOwner*>(self); auto* join=static_cast<const JoinResult*>(result);
    if(owner->State!=3 || join->Result!=1 || failed) { owner->State=2; return 0; }
    owner->State=4; owner->Lobby=join->Lobby;
    auto* context=Steam_Context(); void* matchmaking=context->Matchmaking;
    std::uint64_t output; // original rsp+30..38: exactly eight bytes.
    // signature from call site 0x140072bb5: rcx interface, rdx output
    // address, r8 lobby ID. Full rax is dereferenced as an output pointer.
    auto* value=Slot<const std::uint64_t*(*)(void*,std::uint64_t*,std::uint64_t)>(matchmaking,35)(matchmaking,&output,join->Lobby);
    owner->Owner=*value;
    return reinterpret_cast<std::uintptr_t>(value);
}
void* DebugWindowManager_Delete_RD(void* self,std::uint32_t flags) {
    engine::application::Install_Debug_Manager_Table(self);
    Close_Debug_Child(static_cast<DebugManager*>(self));
    if(flags&1)foundation::Deallocate_Sized(self,0x40); return self;
}
std::uintptr_t Destroy_Marshaller_Record_RD(void* self) {
    auto* record=static_cast<Record*>(self);
    if(record->Values.First) {
        game_stl::Deallocate_Bytes(record->Values.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(record->Values.End)-reinterpret_cast<std::uintptr_t>(record->Values.First))&~std::uint64_t{3});
        record->Values.First=nullptr; record->Values.Last=nullptr; record->Values.End=nullptr;
    }
    if(!record->Reference) return 0;
    // signature from call site 0x140729531: rcx reference, tail rax
    // forwarded as uintptr_t under rule 5; no class identity required.
    return Slot<std::uintptr_t(*)(void*)>(record->Reference,1)(record->Reference);
}
std::uintptr_t Validate_Activation_Ranges_RD(void* self) {
    auto result=Validate_Special_Ability_NT(self);
    auto* ability=static_cast<RangeAbility*>(self);
    if(ability->Minimum<0.0f) {
        engine::abilities::Warn("Error: (%s) Activation_Min_Range cannot be less than zero.",ability->Name.c_str());
        ability->Minimum=0.0f; result=0;
    }
    if(ability->Maximum<0.0f) {
        engine::abilities::Warn("Error: (%s) Activation_Max_Range cannot be less than zero.",ability->Name.c_str());
        ability->Maximum=0.0f; result=0;
    }
    return result;
}
void* BountyOnFactionAbility_Delete_RD(void* self,std::uint32_t flags) {
    auto* ability=static_cast<Ability*>(self);
    engine::abilities::Install_Bounty_On_Faction_Table(self);
    ability->State64=0;
    for(auto* name=ability->Names.First;name!=ability->Names.Last;++name) game_stl::Tidy(name);
    ability->Names.Last=ability->Names.First; ability->Active=0;
    game_stl::Free_Storage(&ability->Names);
    game::Destroy_Special_Ability(self);
    if(flags&1)game_stl::Game_Delete(self,0x1a0); return self;
}
} // namespace leaf

REIMPL_REPLACE(0x140354ee0,leaf::ShellComponent_Release_Track_RD);
REIMPL_REPLACE(0x1406ff200,leaf::GalacticStealthAbility_Delete_RD);
REIMPL_REPLACE(0x140530c10,leaf::MainLogWindow_Delete_RD);
REIMPL_REPLACE(0x14019dbb0,leaf::Drain_Membership_Objects_RD);
REIMPL_REPLACE(0x14047fd90,leaf::DebugWindowManager_Close_RD);
REIMPL_REPLACE(0x140477980,leaf::MovementClassManager_Delete_RD);
REIMPL_REPLACE(0x14014ec00,leaf::Destroy_Texture_Records_RD);
REIMPL_REPLACE(0x1405cafc0,leaf::FighterLocomotor_Attach_RD);
REIMPL_REPLACE(0x14070f440,leaf::SystemSpyAbility_Delete_RD);
REIMPL_REPLACE(0x140625040,leaf::SimpleSpace_Movement_Factor_RD);
REIMPL_REPLACE(0x1401c29e0,leaf::Invoke_Named_Control_Slot12_RD);
REIMPL_REPLACE(0x14006c5d0,leaf::SteamFriends_Set_Played_With_RD);
REIMPL_REPLACE(0x1405cb490,leaf::FighterLocomotor_Set_Direction_RD);
REIMPL_REPLACE(0x14014d300,leaf::Replace_Render_Child_RD);
REIMPL_REPLACE(0x140659f00,leaf::FoggedPlanetUnitEvaluator_Delete_RD);
REIMPL_REPLACE(0x140265fd0,leaf::Query_Gated_Renderable_RD);
REIMPL_REPLACE(0x1406ae4f0,leaf::AbilityBlockStatus_Detach_RD);
REIMPL_REPLACE(0x140072b60,leaf::Steam_Lobby_Joined_RD);
REIMPL_REPLACE(0x14047fb60,leaf::DebugWindowManager_Delete_RD);
REIMPL_REPLACE(0x1407294d0,leaf::Destroy_Marshaller_Record_RD);
REIMPL_REPLACE(0x1405b1070,leaf::Validate_Activation_Ranges_RD);
REIMPL_REPLACE(0x1406f1a20,leaf::BountyOnFactionAbility_Delete_RD);
