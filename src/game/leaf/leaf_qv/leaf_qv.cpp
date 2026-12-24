#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Recovered leaf_qv routines. Layout evidence is the assigned disassembly;
// RTTI class names below are from Types/virtual_methods.tsv.
#include "game/leaf/leaf_qv/leaf_api_qv.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include <cstddef>
#include <cstdint>

namespace {
#define FIELD(T, M, O) static_assert(offsetof(T, M) == O)
// LuaScriptClass thread records have a 0x40-byte stride (140255efa..f29).
struct ThreadRecord { std::uint8_t Unknown[0x40]; };
static_assert(sizeof(ThreadRecord)==0x40);
struct Script { std::uint8_t Unknown[0x40]; ThreadRecord* First; ThreadRecord* Last; std::uint8_t Unknown50[0x10]; std::int32_t Current; };
FIELD(Script,First,0x40); FIELD(Script,Last,0x48); FIELD(Script,Current,0x60);
// Game object fields used by the ability eligibility routines.
struct ObjectType { std::uint8_t Unknown[0x41]; std::uint8_t CausesDespawn; };
FIELD(ObjectType,CausesDespawn,0x41);
struct Object {
    std::uint8_t Unknown00[0x38]; std::uint8_t SignalGenerator; std::uint8_t Unknown39[0x17];
    std::int32_t Id; std::uint8_t Unknown54[4]; std::uint32_t OwnerIndex;
    std::uint8_t Unknown5c[0x23c]; ObjectType* Type; void* Planet;
    std::uint8_t Unknown2a8[8]; Object* Parent;
    std::uint8_t Unknown2b8[0x7b]; std::int8_t Behavior333; std::uint8_t Unknown334;
    std::int8_t Behavior335; std::int8_t Behavior336; std::uint8_t Unknown337[3];
    std::int8_t Behavior33a; std::uint8_t Unknown33b[0x79]; std::uint8_t HeroClash;
};
FIELD(Object,SignalGenerator,0x38); FIELD(Object,Id,0x50); FIELD(Object,OwnerIndex,0x58);
FIELD(Object,Type,0x298); FIELD(Object,Planet,0x2a0); FIELD(Object,Parent,0x2b0);
FIELD(Object,Behavior333,0x333); FIELD(Object,Behavior335,0x335); FIELD(Object,Behavior336,0x336);
FIELD(Object,Behavior33a,0x33a); FIELD(Object,HeroClash,0x3b4);
// Context chain used by 140690240 (original names unknown).
struct Context68 { std::uint8_t Unknown[0x68]; void* Value; }; FIELD(Context68,Value,0x68);
struct Context88 { std::uint8_t Unknown[0x88]; Context68* Next; }; FIELD(Context88,Next,0x88);
struct ContextF0 { std::uint8_t Unknown[0xf0]; Context88* Next; }; FIELD(ContextF0,Next,0xf0);
struct ContextA0 { std::uint8_t Unknown[0xa0]; ContextF0* Next; }; FIELD(ContextA0,Next,0xa0);
struct ContextKey { std::uint8_t Unknown[0x18]; void* Value; }; FIELD(ContextKey,Value,0x18);
// StoryEventElapsedClass / StoryEventConquerCountClass fields.
struct StoryEvent {
    std::uint8_t Unknown00[0x18]; game_stl::String Name;
    std::uint8_t Unknown38[0x328]; float StartTime; std::uint8_t Unknown364[4];
    float Duration; std::uint8_t Initialized;
};
FIELD(StoryEvent,Name,0x18); FIELD(StoryEvent,StartTime,0x360); FIELD(StoryEvent,Duration,0x368); FIELD(StoryEvent,Initialized,0x36c);
struct FrameCounter { std::uint8_t Unknown[0x10]; std::int32_t Frame; }; FIELD(FrameCounter,Frame,0x10);
// ProductionBlockStatus listener subobject and its task-force wrapper.
struct ObjectWrapper { std::uint8_t Unknown[0x60]; Object* Value; }; FIELD(ObjectWrapper,Value,0x60);
struct ProductionBlock {
    std::uint8_t Unknown[0x30]; std::uint8_t Listener[0x20]; ObjectWrapper* Wrapper;
};
FIELD(ProductionBlock,Listener,0x30); FIELD(ProductionBlock,Wrapper,0x50);
// ButtonComponentClass / TextButtonComponentClass. The style at +1e8
// includes the dword at +214, hence Style has its internal field named.
struct Style { std::uint8_t Unknown[0x2c]; std::uint32_t Opacity; std::uint8_t Tail[0x20]; };
FIELD(Style,Opacity,0x2c); static_assert(sizeof(Style)==0x50);
struct ButtonType { std::uint8_t Unknown[0x100]; game_stl::String TextureName; }; FIELD(ButtonType,TextureName,0x100);
struct Button {
    std::uint8_t Unknown00[0x80]; ButtonType* Type; std::uint8_t Unknown88[0x24]; float Fade;
    std::uint8_t Unknownb0[4]; std::uint32_t FadeMode; std::uint8_t Unknownb8[8]; std::uint8_t Flags;
    std::uint8_t Unknownc1[0x87]; Style Normal; std::uint8_t Unknown198[0x50]; Style Active;
    std::uint8_t Unknown238[0x4c]; std::uint8_t StateFlags; std::uint8_t Unknown285[0xeb]; Style Alternate;
    std::uint8_t Unknown3c0[0x421]; std::uint8_t TextFlag;
};
FIELD(Button,Type,0x80); FIELD(Button,Fade,0xac); FIELD(Button,FadeMode,0xb4); FIELD(Button,Flags,0xc0);
FIELD(Button,Normal,0x148); FIELD(Button,Active,0x1e8); FIELD(Button,StateFlags,0x284); FIELD(Button,Alternate,0x370); FIELD(Button,TextFlag,0x7e1);
struct LandMode { std::uint8_t Unknown[0x3a0]; void** Hints; void** HintsEnd; };
FIELD(LandMode,Hints,0x3a0); FIELD(LandMode,HintsEnd,0x3a8);
// MovingVsStoppedCollisionClass.
struct Collision {
    std::uint8_t Unknown[0x78]; std::int32_t Mode; std::int32_t ObjectId;
    std::uint8_t Unknown80[4]; std::uint8_t Flag;
};
FIELD(Collision,Mode,0x78); FIELD(Collision,ObjectId,0x7c); FIELD(Collision,Flag,0x84);

std::uintptr_t Refresh_Button(Button* p) {
    if(p->Type && p->Type->TextureName.Size) {
        const char* name=p->Type->TextureName.c_str();
        if(name) {
            const auto result=leaf::Set_Quad_Texture_KY(&p->Active,name,nullptr,1.0f); // .rdata 1407ffaf8 = 1.0f
            p->Active.Opacity=100;
            return result;
        }
    }
    auto* source=(p->StateFlags&4)?&p->Alternate:&p->Normal;
    void* result=leaf::Copy_Component_Style_OQ(&p->Active,source);
    p->Active.Opacity=100;
    return reinterpret_cast<std::uintptr_t>(result);
}
}

namespace leaf {
std::uint32_t Clear_Other_Lua_Threads_QV(void*,void* script) {
    auto* p=static_cast<Script*>(script);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(p->Last-p->First);++i)
        if(i!=p->Current) Clear_Lua_Thread_Record_PF(script,i);
    return 0;
}
REIMPL_REPLACE(0x140255ef0,leaf::Clear_Other_Lua_Threads_QV);

std::uint32_t Classify_Candidate_Context_QV(void* self,void* candidate,void* context,void* key) {
    auto* p=static_cast<Object*>(candidate);
    void* value=static_cast<ContextA0*>(context)->Next->Next->Next->Value;
    if(static_cast<ContextKey*>(key)->Value!=value) return 2;
    auto* parent=p->Parent;
    if(parent && (parent->Behavior335!=-1 || (parent->Behavior336!=-1 && parent->Parent))) {
        if(!Candidate_Already_Handled_NF(self,candidate)) return 0;
    }
    return 1;
}
REIMPL_REPLACE(0x140690240,leaf::Classify_Candidate_Context_QV);

std::uintptr_t StoryEventElapsedClass_Activate_QV(void* self,std::uintptr_t arg1,std::uintptr_t arg2,std::uintptr_t arg3) {
    auto* p=static_cast<StoryEvent*>(self);
    // Preserve entry argument registers passed through to the first variadic log.
    if(p->Initialized) Story_Log_Printf_NL("\012!!! STORY_ELAPSED is already initialized when activated\015\012",arg1,arg2,arg3);
    auto* clock=*engine::modes::Manager_Field<FrameCounter*,0x38>();
    const std::int32_t frame=clock?clock->Frame:0;
    const float start=static_cast<float>(frame)* *engine::simulation::Synchronizer_Field<float,0x24>();
    p->Initialized=1;
    p->StartTime=start;
    return Story_Log_Printf_NL("STORY_ELAPSED %s starting timer at time %f, end time %f\015\012",p->Name.c_str(),static_cast<double>(p->StartTime),static_cast<double>(p->Duration+p->StartTime));
}
REIMPL_REPLACE(0x1404511f0,leaf::StoryEventElapsedClass_Activate_QV);

std::uintptr_t ProductionBlockStatus_Attach_Signals_QV(void* self) {
    auto* p=static_cast<ProductionBlock*>(self);
    auto* object=p->Wrapper->Value;
    void* generator=object?&object->SignalGenerator:nullptr;
    void* listener=p?p->Listener:nullptr;
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator,listener,2);
    object=p->Wrapper->Value;
    generator=object?&object->SignalGenerator:nullptr;
    return Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator,p->Listener,4);
}
REIMPL_REPLACE(0x140696b80,leaf::ProductionBlockStatus_Attach_Signals_QV);

std::uintptr_t ButtonComponentClass_Set_Fade_QV(void* self,std::uintptr_t,std::uint8_t enabled,float fade,std::uint32_t mode) {
    auto* p=static_cast<Button*>(self);
    p->Flags&=0xef;
    p->Flags|=static_cast<std::uint8_t>(enabled<<4);
    if(!enabled) { p->FadeMode=mode; p->Fade=fade; }
    return Refresh_Button(p);
}
REIMPL_REPLACE(0x14034bac0,leaf::ButtonComponentClass_Set_Fade_QV);

std::uintptr_t TextButtonComponentClass_Set_Fade_QV(void* self,std::uint8_t textFlag,std::uint8_t enabled,float fade,std::uint32_t mode) {
    auto* p=static_cast<Button*>(self);
    p->Flags&=0xef;
    p->Flags|=static_cast<std::uint8_t>(enabled<<4);
    p->TextFlag=textFlag;
    if(!enabled) { p->FadeMode=mode; p->Fade=fade; }
    return Refresh_Button(p);
}
REIMPL_REPLACE(0x14034bc60,leaf::TextButtonComponentClass_Set_Fade_QV);

std::uint8_t StoryEventConquerCountClass_Save_QV(void* self,void* writer) {
    auto* p=static_cast<StoryEvent*>(self);
    auto* out=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t result=static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Chunk(0x19))&1;
    result&=StoryEventClass_Save(self,writer); // direct base call, never virtual dispatch
    result&=static_cast<std::uint8_t>(out->ChunkWriterClass::End_Chunk());
    result&=static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Chunk(0x1a));
    result&=static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Micro_Chunk(0x16));
    result&=static_cast<std::uint8_t>(out->ChunkWriterClass::Write(&p->StartTime,4,nullptr));
    result&=static_cast<std::uint8_t>(out->ChunkWriterClass::End_Micro_Chunk());
    result&=static_cast<std::uint8_t>(out->ChunkWriterClass::End_Chunk());
    return result;
}
REIMPL_REPLACE(0x140463260,leaf::StoryEventConquerCountClass_Save_QV);

std::uint32_t LandModeClass_Save_Hints_QV(void* self,void* writer) {
    auto* p=static_cast<LandMode*>(self);
    auto* out=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t result=1;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(p->HintsEnd-p->Hints);++i) {
        result&=static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Chunk(0));
        result&=Save_Hints_OF(p->Hints[i],writer);
        result&=static_cast<std::uint8_t>(out->ChunkWriterClass::End_Chunk());
    }
    return result; // movzx eax,bl, not an AL-only return
}
REIMPL_REPLACE(0x1403baf20,leaf::LandModeClass_Save_Hints_QV);

bool Can_Affect_Planet_QV(void* self,void* owner,void* target) {
    auto* a=static_cast<Object*>(owner); auto* b=static_cast<Object*>(target);
    if(!a || !b || !Relate_Related_Owner_Pair_Entry(b,a->OwnerIndex,0)) return false;
    if(!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),b) || !b->Planet) return false;
    if((a->HeroClash==1 || b->HeroClash==1) && !GameObject_Shares_Hero_Clash_OT(a,b)) return false;
    return true;
}
REIMPL_REPLACE(0x1406fd610,leaf::Can_Affect_Planet_QV);

bool Can_Affect_Despawning_Planet_QV(void* self,void* owner,void* target) {
    auto* a=static_cast<Object*>(owner); auto* b=static_cast<Object*>(target);
    if(!a || !b || !Relate_Related_Owner_Pair_Entry(b,a->OwnerIndex,0)) return false;
    if(!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),b) || !b->Type->CausesDespawn) return false;
    if((a->HeroClash==1 || b->HeroClash==1) && !GameObject_Shares_Hero_Clash_OT(a,b)) return false;
    return b->Planet!=nullptr;
}
REIMPL_REPLACE(0x140705cd0,leaf::Can_Affect_Despawning_Planet_QV);

bool Can_Affect_Enemy_Planet_QV(void* self,void* owner,void* target) {
    auto* a=static_cast<Object*>(owner); auto* b=static_cast<Object*>(target);
    if(!a || !b || !Relate_Related_Owner_Pair_Entry(b,a->OwnerIndex,0)) return false;
    if(b->Behavior33a!=-1 || b->Behavior333==-1) return false;
    if(!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),b) || !b->Planet) return false;
    if((a->HeroClash!=0 || b->HeroClash!=0) && !GameObject_Shares_Hero_Clash_OT(a,b)) return false;
    return true;
}
REIMPL_REPLACE(0x140712ef0,leaf::Can_Affect_Enemy_Planet_QV);

float MovingVsStoppedCollisionClass_Speed_QV(void* self,void* object,std::uint8_t* flag) {
    auto* p=static_cast<Collision*>(self); auto* obj=static_cast<Object*>(object);
    *flag=p->Flag;
    if(!obj) return 0.0f;
    const float speed=collision::Collision_Type_Speed(obj->Type,object);
    if(obj->Id==p->ObjectId) {
        void* peer=collision::Collision_Select_Peer(self,object);
        // Recovered private callee has no shared header declaration.
        if(peer && !reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(object,peer)) {
            if(p->Mode==7) return 0.0f;
            if(p->Mode==1) return Path_Adjusted_Speed_OW(self,object);
        }
    }
    return speed;
}
REIMPL_REPLACE(0x140684660,leaf::MovingVsStoppedCollisionClass_Speed_QV);
} // namespace leaf
