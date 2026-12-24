#include "game/ai/planet_evaluator.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/ability/tactical_bribe_runtime.hpp"
#include "game/ability/galactic_sabotage_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/ability/tech_price_runtime.hpp"
#include "game/ability/battlefield_modifier_runtime.hpp"
#include "game/ability/arc_runtime.hpp"
#include "game/text/font_manager.hpp"
#include "leaf_api_ra.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original member names unknown; offsets follow the assigned disassembly.
struct Collision {
    std::uint8_t Pad_0[0x78];
    std::int32_t State;
    std::int32_t ObjectId;
};
static_assert(offsetof(Collision, State) == 0x78);
static_assert(offsetof(Collision, ObjectId) == 0x7c);

// Original member names unknown; offsets follow the assigned disassembly.
struct IdentifiedObject {
    std::uint8_t Pad_0[0x50];
    std::int32_t Id;
};
static_assert(offsetof(IdentifiedObject, Id) == 0x50);

// Original member names unknown; offsets follow the assigned disassembly.
struct ConnectionOwner {
    std::uint8_t Pad_0[0x18];
    void* Member;
    void* Storage;
    std::uint8_t OwnsMember;
};
static_assert(offsetof(ConnectionOwner, Member) == 0x18);
static_assert(offsetof(ConnectionOwner, Storage) == 0x20);
static_assert(offsetof(ConnectionOwner, OwnsMember) == 0x28);

// Original member names unknown; offsets follow the assigned disassembly.
struct TextComponent {
    std::uint8_t Pad_0[0xd0];
    void* Text;
    std::uint8_t Pad_d8[0x90];
    void* Raster;
};
static_assert(offsetof(TextComponent, Text) == 0xd0);
static_assert(offsetof(TextComponent, Raster) == 0x168);

// Original member names unknown; offsets follow the assigned disassembly.
struct GadgetText {
    std::uint8_t Pad_0[0x98];
    std::uint8_t DrawTexts[0x18];
    std::uint8_t Pad_b0[0x8];
    game_stl::WString Text;
};
static_assert(offsetof(GadgetText, DrawTexts) == 0x98);
static_assert(offsetof(GadgetText, Text) == 0xb8);

// Original member names unknown; offsets follow the assigned disassembly.
struct Evaluator {
    void* Vtable;
    std::uint8_t Pad_8[0x10];
    void* ListenerVtable;
    std::uint8_t Pad_20[0x68];
    void* EvaluatorVtable;
    std::uint8_t Pad_90[0x30];
    std::uint8_t Objects[0x18];
};
static_assert(offsetof(Evaluator, Vtable) == 0x0);
static_assert(offsetof(Evaluator, ListenerVtable) == 0x18);
static_assert(offsetof(Evaluator, EvaluatorVtable) == 0x88);
static_assert(offsetof(Evaluator, Objects) == 0xc0);

// Original member names unknown; offsets follow the assigned disassembly.
struct DrawLine {
    void* Vtable;
    std::uint8_t Pad_8[0x30];
    void* Registry;
    void* ListenerVtable;
};
static_assert(offsetof(DrawLine, Vtable) == 0x0);
static_assert(offsetof(DrawLine, Registry) == 0x38);
static_assert(offsetof(DrawLine, ListenerVtable) == 0x40);

// Original member names unknown; offsets follow the assigned disassembly.
struct Ability {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad_10[0x8];
    game_stl::String Name;
    std::uint8_t Pad_38[0x140];
    float Amount;
    float SecondaryAmount;
    std::uint64_t FirstFaction;
    std::uint64_t LastFaction;
};
static_assert(offsetof(Ability, Vtable) == 0x0);
static_assert(offsetof(Ability, SecondaryVtable) == 0x8);
static_assert(offsetof(Ability, Name) == 0x18);
static_assert(offsetof(Ability, Amount) == 0x178);
static_assert(offsetof(Ability, SecondaryAmount) == 0x17c);
static_assert(offsetof(Ability, FirstFaction) == 0x180);
static_assert(offsetof(Ability, LastFaction) == 0x188);

// Original member names unknown; offsets follow the assigned disassembly.
struct PriceAbility {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad_10[0x168];
    std::uint32_t Reduction;
};
static_assert(offsetof(PriceAbility, Vtable) == 0x0);
static_assert(offsetof(PriceAbility, SecondaryVtable) == 0x8);
static_assert(offsetof(PriceAbility, Reduction) == 0x178);

// Original member names unknown; offsets follow the assigned disassembly.
struct SabotageAbility {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad_10[0x168];
    std::uint32_t State;
    std::uint8_t Active;
    std::uint8_t Pad_17d[0x3];
    std::uint32_t Target;
};
static_assert(offsetof(SabotageAbility, Vtable) == 0x0);
static_assert(offsetof(SabotageAbility, SecondaryVtable) == 0x8);
static_assert(offsetof(SabotageAbility, State) == 0x178);
static_assert(offsetof(SabotageAbility, Active) == 0x17c);
static_assert(offsetof(SabotageAbility, Target) == 0x180);

#pragma pack(push, 1)
// Original member names unknown; offsets follow the assigned disassembly.
struct AssassinAbility {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad_10[0x168];
    std::uint16_t Flags;
    std::uint8_t Active;
    std::uint8_t Pad_17b[0x1];
    std::uint64_t Target;
};
static_assert(offsetof(AssassinAbility, Vtable) == 0x0);
static_assert(offsetof(AssassinAbility, SecondaryVtable) == 0x8);
static_assert(offsetof(AssassinAbility, Flags) == 0x178);
static_assert(offsetof(AssassinAbility, Active) == 0x17a);
static_assert(offsetof(AssassinAbility, Target) == 0x17c);

// Original member names unknown; offsets follow the assigned disassembly.
struct SweepAbility {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad_10[0x168];
    std::uint64_t First;
    std::uint64_t Last;
    std::uint32_t Count;
    std::uint64_t TargetIds;
    std::uint32_t State;
    std::int32_t TargetId;
    std::uint64_t Origin;
    std::uint64_t Destination;
    std::uint32_t Progress;
    std::uint8_t Active;
};
static_assert(offsetof(SweepAbility, Vtable) == 0x0);
static_assert(offsetof(SweepAbility, SecondaryVtable) == 0x8);
static_assert(offsetof(SweepAbility, First) == 0x178);
static_assert(offsetof(SweepAbility, Last) == 0x180);
static_assert(offsetof(SweepAbility, Count) == 0x188);
static_assert(offsetof(SweepAbility, TargetIds) == 0x18c);
static_assert(offsetof(SweepAbility, State) == 0x194);
static_assert(offsetof(SweepAbility, TargetId) == 0x198);
static_assert(offsetof(SweepAbility, Origin) == 0x19c);
static_assert(offsetof(SweepAbility, Destination) == 0x1a4);
static_assert(offsetof(SweepAbility, Progress) == 0x1ac);
static_assert(offsetof(SweepAbility, Active) == 0x1b0);

// Original member names unknown; offsets follow the assigned disassembly.
struct ModifierAbility {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad_10[0x168];
    std::uint64_t First;
    std::uint64_t Last;
    std::uint64_t End;
    std::uint32_t Count;
    std::uint8_t Active;
    std::uint16_t Flags;
};
static_assert(offsetof(ModifierAbility, Vtable) == 0x0);
static_assert(offsetof(ModifierAbility, SecondaryVtable) == 0x8);
static_assert(offsetof(ModifierAbility, First) == 0x178);
static_assert(offsetof(ModifierAbility, Last) == 0x180);
static_assert(offsetof(ModifierAbility, End) == 0x188);
static_assert(offsetof(ModifierAbility, Count) == 0x190);
static_assert(offsetof(ModifierAbility, Active) == 0x194);
static_assert(offsetof(ModifierAbility, Flags) == 0x195);

#pragma pack(pop)
// Original member names unknown; offsets follow the assigned disassembly.
struct BribeAbility {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad_10[0x170];
    void* FirstReference[2];
    void* SecondReference[2];
    std::uint8_t Pad_1a0[0x8];
    SFXEventReferenceClass FirstSound;
    SFXEventReferenceClass SecondSound;
};
static_assert(offsetof(BribeAbility, Vtable) == 0x0);
static_assert(offsetof(BribeAbility, SecondaryVtable) == 0x8);
static_assert(offsetof(BribeAbility, FirstReference) == 0x180);
static_assert(offsetof(BribeAbility, SecondReference) == 0x190);
static_assert(offsetof(BribeAbility, FirstSound) == 0x1a8);
static_assert(offsetof(BribeAbility, SecondSound) == 0x1b8);

// Original member names unknown; offsets follow the assigned disassembly.
struct ListenerNode {
    ListenerNode* Next;
    std::uint8_t Pad_8[0x10];
    void* Listener;
};
static_assert(offsetof(ListenerNode, Next) == 0x0);
static_assert(offsetof(ListenerNode, Listener) == 0x18);

// Original member names unknown; offsets follow the assigned disassembly.
struct ListenerOwner {
    std::uint8_t Pad_0[0x20];
    ListenerNode* Head;
};
static_assert(offsetof(ListenerOwner, Head) == 0x20);

// Original member names unknown; offsets follow the assigned disassembly.
struct NamedEntry {
    std::int32_t Id;
    std::uint8_t Pad_4[0xdc];
    std::uint8_t Disabled;
};
static_assert(offsetof(NamedEntry, Id) == 0x0);
static_assert(offsetof(NamedEntry, Disabled) == 0xe0);

// Original member names unknown; offsets follow the assigned disassembly.
struct NamedNode {
    NamedNode* Next;
    std::uint8_t Pad_8[0x8];
    NamedEntry* Entry;
};
static_assert(offsetof(NamedNode, Next) == 0x0);
static_assert(offsetof(NamedNode, Entry) == 0x10);

// Original member names unknown; offsets follow the assigned disassembly.
struct NamedOwner {
    std::uint8_t Pad_0[0x90];
    NamedNode* Head;
    std::uint64_t Count;
};
static_assert(offsetof(NamedOwner, Head) == 0x90);
static_assert(offsetof(NamedOwner, Count) == 0x98);

// Original member names unknown; offsets follow the assigned disassembly.
struct TextureRecord {
    void* Texture;
    std::uint32_t Value;
    std::uint8_t Pad_c[0x4];
    void* Resource;
};
static_assert(offsetof(TextureRecord, Texture) == 0x0);
static_assert(offsetof(TextureRecord, Value) == 0x8);
static_assert(offsetof(TextureRecord, Resource) == 0x10);

static_assert(sizeof(TextureRecord) == 0x18);

template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
void Delete(void* object, std::uint64_t size) { reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(object,size); }
void AbilityVtables(void* self, void** secondary, std::uintptr_t first, std::uintptr_t second) {
    reimpl::use_original_vtable(self,first); *secondary=reimpl::at<void>(second);
}
} // namespace

namespace leaf {

// MovingVsMovingCollisionClass slot 10. Original stack locals occupy 0x18,
// 8, 8, 8 and 8 bytes respectively; the callee writes only scalar outputs.
bool MovingVsMovingCollision_Has_Action_RA(void* self) {
    if (static_cast<Collision*>(self)->State != 0) return false;
    std::uint32_t reason[6];
    std::int32_t first[2], second[2];
    std::uint32_t action[2];
    std::uint8_t allow[8];
    action[0]=0;
    Resolve_Movement_Conflict_QT(self,reason,first,second,action,allow);
    return action[0]!=0;
}
REIMPL_REPLACE(0x1406811c0,leaf::MovingVsMovingCollision_Has_Action_RA);

// ReduceTechnologyPriceAbilityClass (RTTI 0x1408ca600), scalar deleting destructor.
void* ReduceTechnologyPriceAbility_Destroy_RA(void* self,std::uint32_t flags) {
    auto* a=static_cast<PriceAbility*>(self);
    a->Reduction=0;
    engine::abilities::Install_Tech_Price_Table(self);
    game::Destroy_Special_Ability(self);
    if(flags&1) game_stl::Game_Delete(self,0x180);
    return self;
}
REIMPL_REPLACE(0x14070bd50,leaf::ReduceTechnologyPriceAbility_Destroy_RA);

// StoppedVsStoppedCollisionClass slot 7: explicit hidden result pointer in RDX.
float* StoppedVsStoppedCollision_Separation_RA(void* self,float* result,void* object,std::uint64_t context) {
    auto* c=static_cast<Collision*>(self);
    if(c->State==1 && static_cast<IdentifiedObject*>(object)->Id==c->ObjectId) {
        Two_Object_Separation_CM(self,result,object,context,1.0f); // 0x1407ffaf8
    } else {
        std::memset(result,0,12);
    }
    return result;
}
REIMPL_REPLACE(0x140686f80,leaf::StoppedVsStoppedCollision_Separation_RA);

// Rule 7: sole direct caller 0x1407ed1e0 is the CRT exit-destructor thunk;
// its atexit invocation ignores RAX. The final vector destructor returns void.
// Entry implemented by game/net/connection_manager.cpp.


// TextComponent slot 0 is a cleanup method, not a scalar deleting destructor.
void TextComponent_Clear_RA(void* self) {
    auto* t=static_cast<TextComponent*>(self);
    if(t->Raster) Release_Cached_Raster_QJ(engine::text::Font_Manager(),t->Raster);
    void* text=t->Text;
    t->Raster=nullptr;
    if(text) { Destroy_Text_Record_OZ(text); Delete(text,0x50); t->Text=nullptr; }
}
REIMPL_REPLACE(0x140355020,leaf::TextComponent_Clear_RA);

// GalacticSabotageAbilityClass (RTTI 0x1408a3fb8).
void* GalacticSabotageAbility_Destroy_RA(void* self,std::uint32_t flags) {
    auto* a=static_cast<SabotageAbility*>(self);
    a->State=0;
    engine::abilities::Install_Galactic_Sabotage_Table(self);
    a->Active=0;
    a->Target=0;
    game::Destroy_Special_Ability(self);
    if(flags&1) game_stl::Game_Delete(self,0x190);
    return self;
}
REIMPL_REPLACE(0x1405b18b0,leaf::GalacticSabotageAbility_Destroy_RA);

std::uintptr_t Notify_Planet_Listeners_RA(void* self,void* name) {
    auto* owner=static_cast<ListenerOwner*>(self);
    auto* node=owner->Head->Next;
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(owner->Head);
    while(node!=owner->Head) {
        if(node->Listener) {
            // signature from call site 0x14052fa70: RCX receiver, RDX saved name;
            // slot 5. Call result passes through RAX (rule 5).
            result=Slot<std::uintptr_t(*)(void*,void*)>(node->Listener,5)(node->Listener,name);
        }
        node=node->Next;
    }
    return result;
}
REIMPL_REPLACE(0x14052fa40,leaf::Notify_Planet_Listeners_RA);

// HeroAssassinAbilityClass (RTTI 0x1408c8598).
void* HeroAssassinAbility_Destroy_RA(void* self,std::uint32_t flags) {
    auto* a=static_cast<AssassinAbility*>(self);
    a->Flags=0;
    reimpl::use_original_vtable(self,0x1408c8598);
    a->Active=0;
    a->SecondaryVtable=reimpl::at<void>(0x1408c86a0);
    a->Target=0;
    game::Destroy_Special_Ability(self);
    if(flags&1) Delete(self,0x188);
    return self;
}
REIMPL_REPLACE(0x140702250,leaf::HeroAssassinAbility_Destroy_RA);

// GUIGadgetTextClass (RTTI 0x140850760).


// PlanetPerceptualEvaluatorClass (RTTI 0x1408b44b8).
void* PlanetPerceptualEvaluator_Destroy_RA(void* self,std::uint32_t flags) {
    return engine::ai::Delete_Planet_Evaluator(self,flags);
}
REIMPL_REPLACE(0x140659fc0,leaf::PlanetPerceptualEvaluator_Destroy_RA);

std::uintptr_t Named_Control_Slot11_RA(void* self,std::int32_t id,const std::string* name) {
    auto* owner=static_cast<NamedOwner*>(self);
    if(!owner->Count) return 0; // untouched incoming RAX (rule 5)
    auto* head=owner->Head;
    for(auto* node=head->Next;node!=head;node=node->Next) {
        auto* entry=node->Entry;
        if(!entry->Disabled && entry->Id==id) {
            if(!entry) return reinterpret_cast<std::uintptr_t>(node);
            void* control=Find_Entry_By_Name(entry,name);
            if(!control) return 0;
            void** table=*static_cast<void***>(control);
            // signature from call site 0x1401c2a8f: RCX control, RDX loaded
            // vtable; tail-forward slot 11 returns RAX (rule 5).
            return Slot<std::uintptr_t(*)(void*,void**)>(control,11)(control,table);
        }
    }
    return reinterpret_cast<std::uintptr_t>(head);
}
REIMPL_REPLACE(0x1401c2a40,leaf::Named_Control_Slot11_RA);

std::uintptr_t Query_Small_Interface_Data_RA(void* self) {
    if(!self) return 0;
    // Buffer rsp+0x20..0x1020 = 0x1000 bytes. Count at rsp+0x1030
    // is an 8-byte home slot, separate from that buffer.
    std::uint32_t count[2]; count[0]=0;
    // signature from call site 0x140178c6e: RCX self, EDX=0,
    // R8=count; slot 4; RAX returned when count >= 0x1000.
    auto result=Slot<std::uintptr_t(*)(void*,std::uint32_t,std::uint32_t*)>(self,4)(self,0,count);
    if(count[0]<0x1000) {
        std::uint8_t buffer[0x1000];
        foundation::Fill_Bytes(buffer,0,0x1000);
        // signature from call site 0x140178ca3: RCX self, RDX buffer,
        // R8=count; slot 4, return forwarded per rule 5.
        result=Slot<std::uintptr_t(*)(void*,void*,std::uint32_t*)>(self,4)(self,buffer,count);
    }
    return result;
}
REIMPL_REPLACE(0x140178c40,leaf::Query_Small_Interface_Data_RA);

// BattlefieldModifierAbilityClass (RTTI 0x1408c5550).
void* BattlefieldModifierAbility_Destroy_RA(void* self,std::uint32_t flags) {
    auto* a=static_cast<ModifierAbility*>(self);
    engine::abilities::Install_Battlefield_Modifier_Table(self);
    a->First=0; a->Last=0; a->End=0; a->Count=0; a->Flags=0; a->Active=0;
    game::Destroy_Special_Ability(self);
    if(flags&1) game_stl::Game_Delete(self,0x198);
    return self;
}
REIMPL_REPLACE(0x1406f0240,leaf::BattlefieldModifierAbility_Destroy_RA);

// DrawLineSegmentClass (RTTI 0x14085a090).
void* DrawLineSegment_Destroy_RA(void* self,std::uint32_t flags) {
    auto* line=static_cast<DrawLine*>(self);
    reimpl::use_original_vtable(self,0x14085a090);
    line->ListenerVtable=reimpl::at<void>(0x14085a148);
    if(line->Registry) Remove_From_Six_Render_Lists_CE(line->Registry,self);
    line->ListenerVtable=reimpl::at<void>(0x1407ff8b8);
    Destroy_Draw_Primitive_LU(self);
    if(flags&1) Delete(self,0x70);
    return self;
}
REIMPL_REPLACE(0x140277dd0,leaf::DrawLineSegment_Destroy_RA);

// TacticalBribeAbilityClass (RTTI 0x1408a3c08).
void* TacticalBribeAbility_Destroy_RA(void* self,std::uint32_t flags) {
    auto* a=static_cast<BribeAbility*>(self);
    engine::abilities::Install_Tactical_Bribe_Table(self);
    a->SecondSound.SFXEventReferenceClass::~SFXEventReferenceClass();
    a->FirstSound.SFXEventReferenceClass::~SFXEventReferenceClass();
    Release_Owned_Pointer_Base(a->SecondReference);
    Release_Owned_Pointer_Base(a->FirstReference);
    game::Destroy_Special_Ability(self);
    if(flags&1) game_stl::Game_Delete(self,0x1c8);
    return self;
}
REIMPL_REPLACE(0x1405b0740,leaf::TacticalBribeAbility_Destroy_RA);

std::uint32_t Read_Registered_Reference_RA(void* self,void** out) {
    if(*out) {
        // signature from call site 0x14058480b: RCX old pointer,
        // RDX entry out pointer remains defined; release slot 1, result ignored.
        Slot<void(*)(void*,void**)>(*out,1)(*out,out);
        *out=nullptr;
    }
    bool ok=static_cast<ChunkReaderClass*>(self)->ChunkReaderClass::Read(out,8,nullptr);
    const std::uint32_t result=static_cast<std::uint32_t>(ok)&1;
    if(*out) Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(out),0x10,reinterpret_cast<std::uint64_t>(*out),0,0);
    return result;
}
REIMPL_REPLACE(0x1405847f0,leaf::Read_Registered_Reference_RA);

// ArcSweepAttackAbilityClass (RTTI 0x1408c4f00).
void* ArcSweepAttackAbility_Destroy_RA(void* self,std::uint32_t flags) {
    auto* a=static_cast<SweepAbility*>(self);
    a->TargetIds=~std::uint64_t{0};
    engine::abilities::Install_Arc_Table(self);
    a->TargetId=-1;
    a->First=0; a->Last=0; a->Count=0; a->State=0;
    a->Origin=0; a->Destination=0; a->Progress=0; a->Active=0;
    game::Destroy_Special_Ability(self);
    if(flags&1) game_stl::Game_Delete(self,0x1b8);
    return self;
}
REIMPL_REPLACE(0x1406eeba0,leaf::ArcSweepAttackAbility_Destroy_RA);

std::uintptr_t BountyOnFactionAbility_Validate_RA(void* self) {
    auto* a=static_cast<Ability*>(self);
    Validate_Special_Ability_NT(self);
    if(a->Amount<0.0f) { // COMISS/JBE skips NaN
        engine::abilities::Warn("Error: (%s) Bounty_Percentage cannot be less than zero.",a->Name.c_str());
        a->Amount=0.0f;
    }
    const auto last=a->LastFaction;
    if(a->FirstFaction==last) {
        engine::abilities::Warn("Warning: (%s) You must specify at least one faction for Target_Factions.",a->Name.c_str());
        return 0; // rule 8: popup RAX is don't-care
    }
    return static_cast<std::uintptr_t>(last);
}
REIMPL_REPLACE(0x1406f2250,leaf::BountyOnFactionAbility_Validate_RA);

std::uintptr_t Copy_Texture_Records_RA(void*,void* begin,void* end,void* output) {
    auto* first=static_cast<TextureRecord*>(begin);
    auto* last=static_cast<TextureRecord*>(end);
    auto* dest=static_cast<TextureRecord*>(output);
    if(first==last) return 0; // untouched incoming RAX (rule 5)
    bool firstCall=true;
    do {
        dest->Texture=first->Texture;
        if(dest->Texture) {
            // signature from call site 0x14014ed12: RCX texture, and on
            // the first call entry RDX/R8/R9 source/end/output are still defined.
            // Later calls have only RCX defined. Slot 0 is a reference increment.
            if(firstCall) Slot<void(*)(void*,void*,void*,void*)>(dest->Texture,0)(dest->Texture,begin,end,output);
            else Slot<void(*)(void*)>(dest->Texture,0)(dest->Texture);
            firstCall=false;
        }
        dest->Value=first->Value;
        dest->Resource=first->Resource;
        if(dest->Resource) {
            // signature from call site 0x14014ed2a: RCX resource; entry
            // RDX/R8/R9 also remain defined if no earlier indirect call ran.
            if(firstCall) Slot<void(*)(void*,void*,void*,void*)>(dest->Resource,0)(dest->Resource,begin,end,output);
            else Slot<void(*)(void*)>(dest->Resource,0)(dest->Resource);
            firstCall=false;
        }
        ++first; ++dest;
    } while(first!=last);
    return reinterpret_cast<std::uintptr_t>(last);
}
REIMPL_REPLACE(0x14014ece0,leaf::Copy_Texture_Records_RA);

// ShieldFlareAbilityClass slot 29. Both popup return values are don't-care (rule 8).
std::uintptr_t ShieldFlareAbility_Validate_RA(void* self) {
    auto* a=static_cast<Ability*>(self);
    const auto baseResult=Validate_Special_Ability_NT(self);
    auto result=baseResult;
    if(0.0f>=a->Amount) { // COMISS/JB skips positive values and NaNs
        engine::abilities::Warn("Error: (%s) Max_Damage_Per_Victim must be greater than zero.",a->Name.c_str());
        a->Amount=100.0f;
        result=0;
    }
    if(0.0f>=a->SecondaryAmount) {
        engine::abilities::Warn("Error: (%s) Damage_Radius must be greater than zero.",a->Name.c_str());
        a->SecondaryAmount=100.0f;
        result=0;
    }
    return result;
}
REIMPL_REPLACE(0x14071cc50,leaf::ShieldFlareAbility_Validate_RA);
} // namespace leaf
