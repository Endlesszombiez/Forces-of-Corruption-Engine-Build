#include "game/ai/build_task.hpp"
#include "game/ability/weatherproof_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/ability/income_mod_runtime.hpp"
#include "game/ability/planet_gambling_runtime.hpp"
#include "game/ability/redirect_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/lua/script/signal_wrapper_cache.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
// Partial layouts follow the loads/stores in the assigned functions. RTTI
// identifies the owning classes; no compiled virtual classes are introduced.
struct AbilityPrefix {
    void* Vtable; void* SecondaryVtable; std::uint8_t Pad10[8];
    game_stl::String Name; std::uint8_t Pad38[4]; std::int32_t ActivationStyle;
    std::uint8_t Pad40; std::uint8_t ActivationFlag; std::uint8_t Pad42[0x136];
};
FIELD(AbilityPrefix,Vtable,0); FIELD(AbilityPrefix,SecondaryVtable,8);
FIELD(AbilityPrefix,Name,0x18); FIELD(AbilityPrefix,ActivationStyle,0x3c);
FIELD(AbilityPrefix,ActivationFlag,0x41); static_assert(sizeof(AbilityPrefix)==0x178);
struct Weatherproof { AbilityPrefix Base; std::uint8_t Enabled; };
struct Gambling { AbilityPrefix Base; std::uint64_t State; std::uint64_t Amount; };
struct Redirect { AbilityPrefix Base; std::uint64_t Target; std::uint32_t Count; std::uint8_t Pad184[4]; std::uint8_t Enabled; };
struct Income { AbilityPrefix Base; std::uint64_t State; std::uint64_t Amount; void* Owned; std::uint8_t Pad190[8]; std::uint16_t Flags; };
struct Demolition { AbilityPrefix Base; std::uint32_t State; std::uint32_t Values[4]; std::uint8_t Pad18c[4]; void* Owned; std::uint8_t Pad198[8]; std::uint64_t Count; std::uint64_t Target; std::uint64_t Other; };
struct BaseDestruction { AbilityPrefix Base; std::uint8_t DestroyStarbase; std::uint8_t DestroyLandBase; };
struct ClusterBomb { AbilityPrefix Base; float DetonationTime; std::uint8_t Pad17c[0x14]; std::int32_t NumberOfBombs; };
struct PriceReduction { AbilityPrefix Base; float Percentage; };
FIELD(Weatherproof,Enabled,0x178); FIELD(Gambling,State,0x178); FIELD(Gambling,Amount,0x180);
FIELD(Redirect,Target,0x178); FIELD(Redirect,Count,0x180); FIELD(Redirect,Enabled,0x188);
FIELD(Income,State,0x178); FIELD(Income,Amount,0x180); FIELD(Income,Owned,0x188); FIELD(Income,Flags,0x198);
FIELD(Demolition,State,0x178); FIELD(Demolition,Values,0x17c); FIELD(Demolition,Owned,0x190);
FIELD(Demolition,Count,0x1a0); FIELD(Demolition,Target,0x1a8); FIELD(Demolition,Other,0x1b0);
FIELD(BaseDestruction,DestroyStarbase,0x178); FIELD(BaseDestruction,DestroyLandBase,0x179);
FIELD(ClusterBomb,DetonationTime,0x178); FIELD(ClusterBomb,NumberOfBombs,0x190); FIELD(PriceReduction,Percentage,0x178);
struct BuildTask {
    void* Vtable; std::uint8_t Pad08[0x28]; void* RefVtable; std::uint8_t Pad38[8];
    void* ListenerVtable; std::uint8_t Pad48[8]; void* GeneratorVtable; std::uint8_t Pad58[0x58];
    void* ReferenceB0; void* ReferenceB8; void* OwnedC0; void* BuildC8;
};
FIELD(BuildTask,Vtable,0); FIELD(BuildTask,RefVtable,0x30); FIELD(BuildTask,ListenerVtable,0x40);
FIELD(BuildTask,GeneratorVtable,0x50); FIELD(BuildTask,ReferenceB0,0xb0); FIELD(BuildTask,ReferenceB8,0xb8);
FIELD(BuildTask,OwnedC0,0xc0); FIELD(BuildTask,BuildC8,0xc8);
struct BuildReference { std::uint8_t Pad00[0x10]; void* Vtable; };
FIELD(BuildReference,Vtable,0x10);
struct ForceEvaluator { void* Vtable; std::uint8_t Pad08[0x10]; void* RefVtable; std::uint8_t Pad20[0x68]; void* ListenerVtable; std::uint8_t Pad90[0x18]; std::uint8_t Objects[0x18]; };
FIELD(ForceEvaluator,Vtable,0); FIELD(ForceEvaluator,RefVtable,0x18); FIELD(ForceEvaluator,ListenerVtable,0x88); FIELD(ForceEvaluator,Objects,0xa8);
struct MarkupReferences { std::uint8_t Pad00[0x18]; void** First; void** Last; };
FIELD(MarkupReferences,First,0x18); FIELD(MarkupReferences,Last,0x20);
#pragma pack(push,4)
struct AnimationState { void* Animation; std::uint32_t State; std::int32_t Indices[3]; std::uint32_t Frame; float Rate; std::uint8_t Enabled; std::uint8_t Pad21[3]; std::uint64_t Time; std::uint32_t Flags; };
#pragma pack(pop)
FIELD(AnimationState,Animation,0); FIELD(AnimationState,State,8); FIELD(AnimationState,Indices,0xc);
FIELD(AnimationState,Frame,0x18); FIELD(AnimationState,Rate,0x1c); FIELD(AnimationState,Enabled,0x20);
FIELD(AnimationState,Time,0x24); FIELD(AnimationState,Flags,0x2c); static_assert(sizeof(AnimationState)==0x30);
struct FleetData { std::uint8_t Pad00[8]; std::uint8_t Vector[0x10]; std::int32_t Count; std::uint8_t Pad1c[0x3c]; void* Owned; };
struct FleetObject { std::uint8_t Pad00[0xc0]; FleetData* Fleet; };
FIELD(FleetData,Vector,8); FIELD(FleetData,Count,0x18); FIELD(FleetData,Owned,0x58); FIELD(FleetObject,Fleet,0xc0);
struct DebugNode { DebugNode* Next; std::uint8_t Pad08[0x10]; void* Script; };
FIELD(DebugNode,Next,0); FIELD(DebugNode,Script,0x18);
struct Record40 { std::uint64_t Key; void* Reference; game_stl::Vector<void*> Values; };
FIELD(Record40,Key,0); FIELD(Record40,Reference,8); FIELD(Record40,Values,0x10); static_assert(sizeof(Record40)==0x28);
struct Mode { std::uint8_t Pad00[0x18]; void* Owner; };
FIELD(Mode,Owner,0x18);
struct TimeoutEvent { std::uint8_t Pad00[0x18]; game_stl::String Name; std::uint8_t Pad38[0x328]; float StartTime; std::uint8_t Pad364[4]; float Duration; std::uint8_t Initialized; };
FIELD(TimeoutEvent,Name,0x18); FIELD(TimeoutEvent,StartTime,0x360); FIELD(TimeoutEvent,Duration,0x368); FIELD(TimeoutEvent,Initialized,0x36c);
struct ModeClock { std::uint8_t Pad00[0x10]; std::int32_t Frame; };
FIELD(ModeClock,Frame,0x10);
struct Camera { std::uint8_t Pad00[0xc]; float Position[3]; };
FIELD(Camera,Position,0xc);
struct TargetTimer { std::uint8_t Pad00[0x20]; std::uint32_t Frame; };
struct ObjectClock { std::uint8_t Pad00[0x10]; std::uint32_t Frame; };
struct ObjectContext { std::uint8_t Pad00[0x20]; ObjectClock* Clock; };
struct TargetObject { std::uint8_t Pad00[0xf0]; TargetTimer* Timer; std::uint8_t PadF8[0x1c0]; ObjectContext* Context; };
FIELD(TargetTimer,Frame,0x20); FIELD(ObjectClock,Frame,0x10); FIELD(ObjectContext,Clock,0x20);
FIELD(TargetObject,Timer,0xf0); FIELD(TargetObject,Context,0x2b8);
#undef FIELD

template<class Fn> Fn Slot(void* object, std::size_t index) { return (*static_cast<Fn**>(object))[index]; }
void Delete_If_Requested(void* self, std::uint32_t flags, std::uint64_t size) {
    if (flags & 1) reimpl::call<void>(0x140769c94,self,size);
}
void Ability_Vtables(AbilityPrefix* self, std::uintptr_t primary, std::uintptr_t secondary) {
    reimpl::use_original_vtable(self,primary);
    reimpl::use_original_vtable(&self->SecondaryVtable,secondary);
}
void Ability_Warning(char* buffer, AbilityPrefix* self, std::uintptr_t format) {
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,reimpl::at<const char>(format),self->Name.c_str());
    // CODEX_INDIRECT rule 8: residual R8/R9 and warning RAX are don't-care.
    leaf::Log_Warn_Message_Popup(buffer,0,0);
}
}

namespace leaf {
void* Destroy_Build_Task_Contents_RB(void* self, std::uint32_t flags) {
    auto* s=static_cast<BuildTask*>(self);
    engine::ai::Install_Build_Task_Tables(s);
    // signature from call site 0x140647d38: RCX receiver, EDX=1; slot 1.
    bool called=false;
    if(s->OwnedC0) { Slot<void(*)(void*,std::uint32_t)>(s->OwnedC0,1)(s->OwnedC0,1); called=true; }
    if(s->BuildC8) { Remove_Build_Task_QW(s->BuildC8); called=true; }
    if(s->BuildC8) {
        auto* ref=static_cast<BuildReference*>(s->BuildC8);
        // signature from call site 0x140647d60: RCX adjusted reference; slot 1.
        Slot<void(*)(void*)>(&ref->Vtable,1)(&ref->Vtable);
        s->BuildC8=nullptr;
    }
    // signature from call sites 0x140647d7d/0x140647d8f: RCX reference; slot 1.
    // When earlier members are null, EDX still holds the entry flags.
    if(s->ReferenceB8) {
        if(called) Slot<void(*)(void*)>(s->ReferenceB8,1)(s->ReferenceB8);
        else Slot<void(*)(void*,std::uint32_t)>(s->ReferenceB8,1)(s->ReferenceB8,flags);
        called=true;
    }
    if(s->ReferenceB0) {
        if(called) Slot<void(*)(void*)>(s->ReferenceB0,1)(s->ReferenceB0);
        else Slot<void(*)(void*,std::uint32_t)>(s->ReferenceB0,1)(s->ReferenceB0,flags);
    }
    engine::ai::Destroy_Build_Task_Generator(s);
    engine::ai::Install_Build_Task_Base_Tables(s);
    reinterpret_cast<MultiLinkedListMember*>(&s->ListenerVtable)->MultiLinkedListMember::Unlink_All();
    return self;
}
void* AIBuildTaskClass_Delete_RB(void* self,std::uint32_t flags){return engine::ai::Delete_Build_Task(self,flags);}

REIMPL_REPLACE(0x140647ce0,AIBuildTaskClass_Delete_RB);

std::uintptr_t BaseDestructionAbilityClass_Validate_RB(void* self) {
    auto result=Validate_Special_Ability_NT(self);
    auto* s=static_cast<BaseDestruction*>(self);
    if(!s->DestroyStarbase && !s->DestroyLandBase) {
        char buffer[0x100]; // RSP+0x20 through +0x120 in the original frame.
        Ability_Warning(buffer,&s->Base,0x1408c5330); result=0;
    }
    return result;
}
REIMPL_REPLACE(0x1406ef9f0,BaseDestructionAbilityClass_Validate_RB);

void* WeatherproofAbilityClass_Delete_RB(void* self,std::uint32_t flags) {
    return engine::abilities::Delete_Weatherproof(self,flags);
}
REIMPL_REPLACE(0x1407116d0,WeatherproofAbilityClass_Delete_RB);

std::uintptr_t MarkupBlockStatus_Clear_Reference_RB(void* self,void* target) {
    auto* s=static_cast<MarkupReferences*>(self);
    auto count=static_cast<std::uintptr_t>(s->Last-s->First);
    if(count) { std::uint32_t i=0; do {
        if(s->First[i]==target) s->First[i]=nullptr;
        ++i; count=static_cast<std::uintptr_t>(s->Last-s->First);
        if(static_cast<std::uintptr_t>(i)>=count) break;
    } while(true); }
    return count;
}
REIMPL_REPLACE(0x14069d880,MarkupBlockStatus_Clear_Reference_RB);


std::uintptr_t FleetBehaviorClass_Clear_RB(void*,void* object) {
    auto* s=static_cast<FleetObject*>(object)->Fleet; std::uintptr_t result=0;
    while(s->Count!=0) result=Erase_Pointer_Vector_BP(s->Vector,s->Count-1);
    if(s->Owned) { result=reinterpret_cast<std::uintptr_t>(Delete_Line_Holder_PG(s->Owned,1)); s->Owned=nullptr; }
    return result;
}
REIMPL_REPLACE(0x140435770,FleetBehaviorClass_Clear_RB);

void* PlanetIncomeGamblingAbilityClass_Delete_RB(void* self,std::uint32_t flags) {
    auto* s=static_cast<Gambling*>(self); engine::abilities::Install_Planet_Gambling_Table(self);
    s->State=0; s->Amount=0; game::Destroy_Special_Ability(self);
    if(flags&1)game_stl::Game_Delete(self,0x188); return self;
}
REIMPL_REPLACE(0x140708210,PlanetIncomeGamblingAbilityClass_Delete_RB);

std::uintptr_t Release_Pointer_Range_RB(void*,void** first,void** last) {
    std::uintptr_t result=0; bool entryRegisters=true; void** originalFirst=first;
    for(;first!=last;++first) {
        if(*first) {
            // signature from call site 0x14060df6b: RCX receiver; slot 1.
            // On the first iteration RDX/R8 still hold the range parameters;
            // after any call they are volatile and no longer arguments (rule 6).
            if(entryRegisters) result=Slot<std::uintptr_t(*)(void*,void**,void**)>(*first,1)(*first,originalFirst,last);
            else result=Slot<std::uintptr_t(*)(void*)>(*first,1)(*first);
            entryRegisters=false;
        }
        *first=nullptr;
    }
    return result;
}
REIMPL_REPLACE(0x14060df40,Release_Pointer_Range_RB);

void* RedirectBlasterAbilityClass_Delete_RB(void* self,std::uint32_t flags) {
    auto* s=static_cast<Redirect*>(self); engine::abilities::Install_Redirect_Table(self);
    s->Target=0; s->Count=0; s->Enabled=0; game::Destroy_Special_Ability(self);
    if(flags&1)game_stl::Game_Delete(self,0x190); return self;
}
REIMPL_REPLACE(0x140709c30,RedirectBlasterAbilityClass_Delete_RB);

std::uintptr_t TargetingBehaviorClass_Attach_RB(void* self,void* object) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(object));
    // Both exits of base 0x1404c2f90 explicitly XOR EAX,EAX.
    auto* s=static_cast<TargetObject*>(object); std::uintptr_t result=0;
    if(auto* timer=s->Timer) {
        timer->Frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x20>()+s->Context->Clock->Frame;
        const auto random=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()>>1);
        timer->Frame+=static_cast<std::uint32_t>(random); result=static_cast<std::uint32_t>(random);
    }
    return result;
}
REIMPL_REPLACE(0x1405670b0,TargetingBehaviorClass_Attach_RB);

void* PlanetForcePerceptualEvaluatorClass_Delete_RB(void* self,std::uint32_t flags) {
    auto* s=static_cast<ForceEvaluator*>(self);
    reimpl::use_original_vtable(s,0x1408c12c8); reimpl::use_original_vtable(&s->RefVtable,0x1408c1358);
    reimpl::use_original_vtable(&s->ListenerVtable,0x1408c1370);
    // Recovered template instantiation has no callable header declaration.
    reimpl::original<void(*)(void*)>(0x140046490)(s->Objects);
    Destroy_GameObjectPerceptualEvaluator_LN_Entry(self);
    Delete_If_Requested(self,flags,0xc0); return self;
}
REIMPL_REPLACE(0x1406d86a0,PlanetForcePerceptualEvaluatorClass_Delete_RB);

void Reset_Lua_Debugger_RB() {
    Ensure_Global_List_LT();
    auto* head=*engine::lua::Instance_Registry_Field<DebugNode*,0x8>(); auto* node=head->Next;
    void* debugger=engine::lua::Script_Debug_Observer();
    while(node!=head) {
        if(debugger) {
            // signature from call site 0x140248c0d: RCX debugger, RDX script; slot 7.
            Slot<void(*)(void*,void*)>(debugger,7)(debugger,node->Script);
            head=*engine::lua::Instance_Registry_Field<DebugNode*,0x8>(); debugger=engine::lua::Script_Debug_Observer();
        }
        node=node->Next;
    }
    foundation::clear_identity_map(engine::lua::Instance_Registry_Field<foundation::IdentityMap>());
    engine::lua::Next_Script_ID()=1; *engine::lua::Debugger_Field<std::uint8_t,0x140b09d30>()=1;
    Ensure_Global_Map_A_LT();
    // Tail callee is void; callers use this for teardown and ignore the result.
    Ensure_Global_Map_B_LT();
}
REIMPL_REPLACE(0x140248be0,Reset_Lua_Debugger_RB);

std::uintptr_t Read_Optional_Interface_Buffer_RB(void* self) {
    if(!self) return 0;
    std::uint32_t size[8]; size[0]=0; // original RSP+0x1030, in the 0x20-byte home local.
    // signature from call site 0x140178cee: RCX receiver, EDX zero, R8 size; slot 4.
    auto result=Slot<std::uintptr_t(*)(void*,std::uint32_t,std::uint32_t*)>(self,4)(self,0,size);
    if(size[0]<0x1000) {
        std::uint8_t buffer[0x1000]; std::memset(buffer,0,sizeof(buffer));
        // signature from call site 0x140178d23: RCX receiver, RDX buffer, R8 size; slot 4.
        result=Slot<std::uintptr_t(*)(void*,void*,std::uint32_t*)>(self,4)(self,buffer,size);
    }
    return result;
}
REIMPL_REPLACE(0x140178cc0,Read_Optional_Interface_Buffer_RB);

void* IncomeStreamModAbilityClass_Delete_RB(void* self,std::uint32_t flags) {
    auto* s=static_cast<Income*>(self); engine::abilities::Install_Income_Mod_Table(self);
    s->State=0; s->Amount=0; s->Flags=0; Release_Owned_Pointer_Base(&s->Owned);
    game::Destroy_Special_Ability(self); if(flags&1)game_stl::Game_Delete(self,0x1a0); return self;
}
REIMPL_REPLACE(0x140703ee0,IncomeStreamModAbilityClass_Delete_RB);

bool GalacticModeClass_Is_Paused_RB(void* self) {
    if(*engine::modes::Manager_Field<std::int32_t,0x2c>()>0) return true;
    if(!*engine::modes::Manager_Field<std::uint8_t,0xf0>()) {
        const auto bytes=*audio::Speech_Field<std::intptr_t,0x68>()-*audio::Speech_Field<std::intptr_t,0x60>();
        if(static_cast<std::uint32_t>(bytes>>3)==0) return false;
    }
    if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return false;
    return Has_Current_Owner_Record_BZ(static_cast<Mode*>(self)->Owner);
}
REIMPL_REPLACE(0x1404b2360,GalacticModeClass_Is_Paused_RB);

void* DemolitionAbilityClass_Delete_RB(void* self,std::uint32_t flags) {
    auto* s=static_cast<Demolition*>(self); s->Count=1;
    Ability_Vtables(&s->Base,0x1408c64f8,0x1408c6600);
    s->Values[0]=0; s->Values[1]=0; s->State=0; s->Values[2]=0; s->Values[3]=0;
    s->Target=0; s->Other=0; Release_Owned_Pointer_Base(&s->Owned);
    game::Destroy_Special_Ability(self); Delete_If_Requested(self,flags,0x1b8); return self;
}
REIMPL_REPLACE(0x1406f6590,DemolitionAbilityClass_Delete_RB);

std::uintptr_t Copy_Reference_Records_RB(void*,void* begin,void* end,void* output) {
    auto* source=static_cast<Record40*>(begin); auto* last=static_cast<Record40*>(end);
    auto* destination=static_cast<Record40*>(output); bool entryRegisters=true;
    for(;source!=last;++source,++destination) {
        destination->Key=source->Key; destination->Reference=source->Reference;
        if(destination->Reference) {
            // signature from call site 0x14058b6fb: RCX reference; slot 0.
            // Initial RDX/R8/R9 still hold begin/end/output until the first call.
            if(entryRegisters) Slot<void(*)(void*,void*,void*,void*)>(destination->Reference,0)(destination->Reference,begin,end,output);
            else Slot<void(*)(void*)>(destination->Reference,0)(destination->Reference);
        }
        Copy_Qword_Vector_QE(&destination->Values,&source->Values); entryRegisters=false;
    }
    // Nonempty loop ends with LEA RAX of the source end; empty incoming RAX is don't-care.
    return begin==end ? 0 : reinterpret_cast<std::uintptr_t>(end);
}
REIMPL_REPLACE(0x14058b6c0,Copy_Reference_Records_RB);

std::uintptr_t StoryEventObjectiveTimeoutClass_Activate_RB(void* self) {
    auto* s=static_cast<TimeoutEvent*>(self);
    if(s->Initialized) Story_Log_Printf_NL("\012!!! STORY_ELAPSED is already initialized when activated\015\012");
    auto* clock=*engine::modes::Manager_Field<ModeClock*,0x38>();
    s->Initialized=1; s->StartTime=static_cast<float>(clock?clock->Frame:0)**engine::simulation::Synchronizer_Field<float,0x24>();
    const float end=s->Duration+s->StartTime;
    // Varargs deliberately duplicate the doubles in XMM2/XMM3 and R8/R9.
    return Story_Log_Printf_NL("STORY_OBJECTIVE_TIMEOUT %s starting timer at time %f, end time %f\015\012",s->Name.c_str(),static_cast<double>(s->StartTime),static_cast<double>(end));
}
REIMPL_REPLACE(0x140451290,StoryEventObjectiveTimeoutClass_Activate_RB);

std::uintptr_t ClusterBombAbilityClass_Validate_RB(void* self) {
    auto result=Validate_Special_Ability_NT(self); auto* s=static_cast<ClusterBomb*>(self);
    if(s->DetonationTime<=0.0f) { engine::abilities::Warn("Error: (%s) Detonation_Time_In_Secs must be greater than zero! Defaulting to 1 second.",s->Base.Name.c_str()); s->DetonationTime=1.0f; result=0; }
    if(s->NumberOfBombs<=0) { engine::abilities::Warn("Error: (%s) Number_Of_Bombs must be greater than zero! Defaulting to 1.",s->Base.Name.c_str()); s->NumberOfBombs=1; result=0; }
    return result;
}
REIMPL_REPLACE(0x140718e30,ClusterBombAbilityClass_Validate_RB);

std::uintptr_t ReduceTechnologyPriceAbilityClass_Validate_RB(void* self) {
    auto result=Validate_Special_Ability_NT(self); auto* s=static_cast<PriceReduction*>(self);
    if(s->Base.ActivationStyle!=3) { engine::abilities::Warn("Error: (%s) The only currently supported Activation_Style is Galactic_Automatic.",s->Base.Name.c_str()); s->Base.ActivationStyle=3; s->Base.ActivationFlag=0; result=0; }
    // COMISS/JB excludes unordered values, matching >= rather than !(<).
    if(s->Percentage>=1.0f) { engine::abilities::Warn("Error: (%s) Price_Reduction_Percentage must be < 1.0",s->Base.Name.c_str()); s->Percentage=1.0f; result=0; }
    return result;
}
REIMPL_REPLACE(0x14070c260,ReduceTechnologyPriceAbilityClass_Validate_RB);

std::uintptr_t Destroy_Reference_Record_RB(void* self) {
    auto* s=static_cast<Record40*>(self);
    if(s->Values.First) {
        const auto bytes=(reinterpret_cast<std::uintptr_t>(s->Values.End)-reinterpret_cast<std::uintptr_t>(s->Values.First))&~std::uintptr_t{7};
        game_stl::Deallocate_Bytes(s->Values.First,bytes);
        s->Values.First=nullptr; s->Values.Last=nullptr; s->Values.End=nullptr;
    }
    // signature from call site 0x140586272: RCX reference; slot 1; tail RAX forwarded.
    if(s->Reference) return Slot<std::uintptr_t(*)(void*)>(s->Reference,1)(s->Reference);
    return 0;
}
REIMPL_REPLACE(0x140586210,Destroy_Reference_Record_RB);

void Set_Mode_Camera_Position_RB(void*,const float* point) {
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x140448c38: RCX mode, RDX point (entry parameter); slot 28; EAX tested.
    if(mode && Slot<std::int32_t(*)(void*,const float*)>(mode,28)(mode,point)==0) {
        auto* camera=engine::graphics::Galactic_Camera<Camera>();
        camera->Position[0]=point[0]; camera->Position[1]=point[1]; camera->Position[2]=point[2];
        reimpl::original<void(*)(void*)>(0x1403c2be0)(camera);
        Update_Camera_Transform_LS(engine::graphics::Galactic_Camera<void>());
    } else {
        // Original also dereferences a null mode on this path; preserve it.
        mode=*engine::modes::Manager_Field<void*,0x38>();
        float pair[2]={point[0],point[1]}; // original local is RSP+0x40..+0x48.
        // signature from call site 0x140448c8f: RCX mode, XMM1 point[1];
        // slot 61; RAX camera pointer. RDX is volatile after slot 28.
        // The null-mode path faults at the vptr load before reaching this call.
        auto* camera=Slot<void*(*)(void*,float)>(mode,61)(mode,pair[1]);
        reimpl::original<void(*)(void*,const float*)>(0x1402d03d0)(camera,pair);
    }
    // Rule 7: the direct callers ignore the void callees' RAX (call sites
    // 2f5678,2f6649,2fbb91,30cf3a,3cd295,3d1397,3d23ea,3d671c,
    // 3d6b56,3dd00c,3dd436,3de66a,461281, all with image prefix 0x140).
}
REIMPL_REPLACE(0x140448c20,Set_Mode_Camera_Position_RB);
}
