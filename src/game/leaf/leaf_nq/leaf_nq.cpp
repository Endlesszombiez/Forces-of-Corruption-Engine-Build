#include "game/modes/land_search.hpp"
#include "game/foundation/memory.hpp"
#include <windows.h>
#include <stdexcept>
#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/math_runtime.hpp"
#include "core/hook.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "leaf_api_nq.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/singletons.hpp"
#include <cmath>
#include <cstring>
#include "game/render/model_hierarchy.hpp"
#include <windows.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace {
// Original names unknown: DynamicVectorClass instantiations, fields established
// by the four capacity setters and the shared 0x14001f910 storage release.
template<class T> struct RecordVector { void* VTable; T* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(RecordVector<int>,Data)==8);
static_assert(offsetof(RecordVector<int>,Count)==0x10);
static_assert(offsetof(RecordVector<int>,CapacityFlags)==0x14);
struct Pair32 { std::uint32_t First, Second; };
struct Pair64 { std::uint64_t First, Second; };
struct IndexedRecord { std::int32_t Index; std::uint32_t Padding04; std::uint64_t First, Second; std::int32_t Value; std::uint32_t Padding1c; };
static_assert(sizeof(Pair32)==8 && offsetof(Pair32,Second)==4);
static_assert(sizeof(Pair64)==16 && offsetof(Pair64,Second)==8);
static_assert(sizeof(IndexedRecord)==32 && offsetof(IndexedRecord,Index)==0 && offsetof(IndexedRecord,First)==8 && offsetof(IndexedRecord,Second)==16 && offsetof(IndexedRecord,Value)==24);
void Initialize(Pair32& r) { r.First=0; r.Second=0; }
void Initialize(Pair64& r) { r.First=0; r.Second=0; }
void Initialize(IndexedRecord& r) { r.Index=-1; r.First=0; r.Second=0; r.Value=0; }
struct TaggedPair { std::uint64_t Pointer, Tag; };
static_assert(sizeof(TaggedPair)==16 && offsetof(TaggedPair,Pointer)==0 && offsetof(TaggedPair,Tag)==8);
void Initialize(TaggedPair& r) { r.Pointer=0; r.Tag=~std::uint64_t{0}; }
template<class T> void SetCapacity(void* object, std::int32_t requested, std::uint8_t set_count, std::uint8_t copy_old) {
    auto* self=static_cast<RecordVector<T>*>(object);
    if(requested<0)throw std::length_error("Negative record vector capacity");
    if (!requested) foundation::free_dynamic_vector_storage(self);
    else {
        T* old=self->Data;
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));
        T* fresh;
        if (self->CapacityFlags & 0x80000000u) {
            fresh=static_cast<T*>(old?HeapReAlloc(GetProcessHeap(),0,old,count*sizeof(T)):HeapAlloc(GetProcessHeap(),0,count*sizeof(T)));
            if(!fresh)throw std::bad_alloc();
        } else {
            const auto bytes=count>std::numeric_limits<std::uint64_t>::max()/sizeof(T) ? ~std::uint64_t{0} : count*sizeof(T);
            fresh=static_cast<T*>(foundation::Allocate(bytes));
            if (fresh) for (std::uint64_t i=0;i<count;++i) Initialize(fresh[i]);
            if (old) {
                if (copy_old) {
                    const auto capacity=static_cast<std::int32_t>(self->CapacityFlags<<1)>>1;
                    const auto copied=std::min(requested,capacity);
                    for (std::int32_t i=0;i<copied;++i) fresh[i]=self->Data[i];
                }
                foundation::Deallocate(self->Data);
            }
        }
        self->Data=fresh;
        self->CapacityFlags=(self->CapacityFlags&0x80000000u)|(static_cast<std::uint32_t>(requested)&0x7fffffffu);
        self->Count=old ? std::min(self->Count,requested) : 0;
    }
    if (set_count) self->Count=static_cast<std::int32_t>(self->CapacityFlags<<1)>>1;
}
}
namespace leaf {
void Resize_Pair32_Vector_NQ(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old) { SetCapacity<Pair32>(self,count,set_count,copy_old); }
REIMPL_REPLACE(0x14002d0e0,leaf::Resize_Pair32_Vector_NQ);
void Resize_Pair64_Vector_NQ(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old) { SetCapacity<Pair64>(self,count,set_count,copy_old); }
REIMPL_REPLACE(0x14023ac40,leaf::Resize_Pair64_Vector_NQ);
void Resize_Indexed_Record_Vector_NQ(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old) { SetCapacity<IndexedRecord>(self,count,set_count,copy_old); }
REIMPL_REPLACE(0x140324710,leaf::Resize_Indexed_Record_Vector_NQ);
void Resize_Tagged_Pair_Vector_NQ(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old) { SetCapacity<TaggedPair>(self,count,set_count,copy_old); }
REIMPL_REPLACE(0x1404bba90,leaf::Resize_Tagged_Pair_Vector_NQ);
}

namespace {
template<class Fn> Fn Slot(void* self,std::size_t index) { return (*static_cast<Fn**>(self))[index]; }
// Story reward strings, as used by 0x140462170.
struct SlotReward { std::uint8_t Unknown00[0x50]; game_stl::String Planet, SlotName, Enabled; };
static_assert(offsetof(SlotReward,Planet)==0x50 && offsetof(SlotReward,SlotName)==0x70 && offsetof(SlotReward,Enabled)==0x90);
struct ModeOwner { std::uint8_t Unknown00[0x18]; void* Objects; };
static_assert(offsetof(ModeOwner,Objects)==0x18);
// PerceptualEvaluatorClass list nodes and serialized fields, 0x14064f020.
struct EvaluatorNode { EvaluatorNode* Next; EvaluatorNode* Previous; std::int32_t Token; std::uint32_t Padding14; void* Evaluator; };
static_assert(offsetof(EvaluatorNode,Next)==0 && offsetof(EvaluatorNode,Token)==0x10 && offsetof(EvaluatorNode,Evaluator)==0x18);
struct Evaluator { std::uint8_t Unknown00[0x48]; EvaluatorNode* Children; std::uint8_t Unknown50[0x30]; std::uint64_t SavedField; };
static_assert(offsetof(Evaluator,Children)==0x48 && offsetof(Evaluator,SavedField)==0x80);
// GameObjectClass primary fields used by object filtering and force evaluation.
struct ListMemberView { void* VTable; void* Link; };
static_assert(sizeof(ListMemberView)==0x10);
struct PlayerView { std::uint8_t Unknown00[0x48]; std::int32_t Index; };
static_assert(offsetof(PlayerView,Index)==0x48);
struct ObjectView { void* VTable; std::uint8_t Unknown08[0x10]; ListMemberView ListMember; std::uint8_t Unknown28[0x20]; std::int32_t Unknown48; std::uint8_t Unknown4c[4]; std::int32_t ID; std::uint8_t Unknown54[0x24]; float X,Y; std::uint8_t Unknown80[0x218]; void* Type; std::uint8_t Unknown2a0[0x93]; std::uint8_t LocomotorIndex; std::uint8_t Unknown334[3]; std::uint8_t TeamIndex; };
static_assert(offsetof(ObjectView,ListMember)==0x18 && offsetof(ObjectView,ID)==0x50 && offsetof(ObjectView,X)==0x78 && offsetof(ObjectView,Y)==0x7c && offsetof(ObjectView,Type)==0x298 && offsetof(ObjectView,LocomotorIndex)==0x333 && offsetof(ObjectView,TeamIndex)==0x337);
struct ObjectTypeView { std::uint8_t Unknown00[0x1648]; std::uint64_t Categories; };
static_assert(offsetof(ObjectTypeView,Categories)==0x1648);
struct ObjectLink { ObjectLink* Previous; ObjectLink* Next; void* Unknown10; void* Member; };
static_assert(offsetof(ObjectLink,Next)==8 && offsetof(ObjectLink,Member)==0x18);
struct ObjectList { void* Unknown00; ObjectLink Sentinel; };
static_assert(offsetof(ObjectList,Sentinel)==8);
struct ListOwner { std::uint8_t Unknown00[0x88]; ObjectList** Begin; ObjectList** End; };
static_assert(offsetof(ListOwner,Begin)==0x88 && offsetof(ListOwner,End)==0x90);
struct ForceEvaluator { std::uint8_t Unknown00[0x98]; GameObjectClass* Planet; };
static_assert(offsetof(ForceEvaluator,Planet)==0x98);
struct ForceContextOwner { std::uint8_t Unknown00[0x50]; void* Player; };
static_assert(offsetof(ForceContextOwner,Player)==0x50);
struct ForceContext { std::uint8_t Unknown00[0x58]; ForceContextOwner* Owner; };
static_assert(offsetof(ForceContext,Owner)==0x58);
}
namespace leaf {
std::uintptr_t Show_Special_Slot_NQ(void* object) {
    auto* self=static_cast<SlotReward*>(object);
    if (!self->Planet.Size || !self->SlotName.Size) return Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_SPECIAL_SLOT takes two parameters, a planet name and slot type \015\012");
    auto* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),self->Planet.c_str());
    if (!type) return Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_SPECIAL_SLOT failed due to invalid planet %s.\015\012",self->Planet.c_str());
    auto* mode=*engine::modes::Manager_Field<ModeOwner*,0x38>();
    auto* objects=static_cast<RecordVector<void*>*>(Collect_Objects_Of_Type_BQ(mode->Objects,type,nullptr));
    if (!objects->Count) return Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_SPECIAL_SLOT failed due to non-existent planet %s.\015\012",self->Planet.c_str());
    const auto kind=leaf_h::Hashed_Name_Value(self->SlotName.c_str());
    if (!kind) Story_Log_Printf_NL("STORY REWARD - ERROR!  SHOW_SPECIAL_SLOT failed due to non-existent slot type %s.\015\012",self->SlotName.c_str());
    void* planet=objects->Data[0];
    if (self->Enabled.Size) {
        const auto enabled=foundation::Parse_Integer(self->Enabled.c_str());
        if (!enabled) planet=nullptr;
    }
    void** slot=nullptr;std::uintptr_t format=0;
    switch (kind) {
    case 1: slot=engine::tutorial::Field<void*>(0x230); format=0x140870fa0; break;
    case 2: slot=engine::tutorial::Field<void*>(0x228); format=0x140870e30; break;
    case 3: slot=engine::tutorial::Field<void*>(0x238); format=0x140871110; break;
    case 4: slot=engine::tutorial::Field<void*>(0x240); format=0x140871650; break;
    case 5: slot=engine::tutorial::Field<void*>(0x248); format=0x1408716a0; break;
    case 6: slot=engine::tutorial::Field<void*>(0x250); format=0x1408716e0; break;
    case 7: slot=engine::tutorial::Field<void*>(0x258); format=0x140871730; break;
    default: return static_cast<std::uint32_t>(kind-1);
    }
    *slot=planet;
    return Story_Log_Printf_NL(reimpl::at<const char>(format),self->Planet.c_str());
}
REIMPL_REPLACE(0x140462170,leaf::Show_Special_Slot_NQ);

std::uint32_t PerceptualEvaluatorClass_Save_NQ(void* object,void* writer,std::uint8_t mode) {
    auto* self=static_cast<Evaluator*>(object);
    auto* out=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t ok=static_cast<std::uint8_t>(out->Begin_Chunk(3))&1;
    auto micro=[&](std::uint8_t id,const void* data,std::int32_t bytes) { ok&=static_cast<std::uint8_t>(out->Begin_Micro_Chunk(id)); ok&=static_cast<std::uint8_t>(out->Write(data,bytes,nullptr)); ok&=static_cast<std::uint8_t>(out->End_Micro_Chunk()); };
    void* identity=object;
    micro(1,&identity,8); foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    identity=object;
    micro(3,&identity,8); foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    micro(5,&self->SavedField,8); ok&=static_cast<std::uint8_t>(out->End_Chunk());
    for (auto* node=self->Children->Next;node!=self->Children;node=node->Next) {
        void* child=node->Evaluator;
        if (!child) continue;
        ok&=static_cast<std::uint8_t>(out->Begin_Chunk(0)); ok&=static_cast<std::uint8_t>(out->Begin_Chunk(2)); ok&=static_cast<std::uint8_t>(out->Begin_Micro_Chunk(0));
        auto write_name=[&](std::int32_t token) {
            game_stl::String name;
            auto* registry=*reinterpret_cast<game::EnumConversionClass<std::int32_t>**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
            // EnumConversionClass<PerceptionTokenType>, slot 5, 0x1401dc0c0.
            auto* text=registry->Enum_To_String(&name,token);
            ok&=static_cast<std::uint8_t>(out->Write_String(text->c_str(),nullptr)); game_stl::Tidy(&name);
        };
        write_name(node->Token); ok&=static_cast<std::uint8_t>(out->End_Micro_Chunk()); ok&=static_cast<std::uint8_t>(out->End_Chunk());
        // PerceptualEvaluatorClass slot 3: folded false 14013b7d0,
        // FunctionPerceptualEvaluatorClass true 14017dc70; no parameters beyond this.
        if (Slot<bool(*)(void*)>(child,3)(child)) {
            ok&=static_cast<std::uint8_t>(out->Begin_Chunk(4));
            auto token=reimpl::original<std::int32_t(*)(void*)>(0x1404dd500)(child);
            ok&=static_cast<std::uint8_t>(out->Begin_Micro_Chunk(2)); write_name(token); ok&=static_cast<std::uint8_t>(out->End_Micro_Chunk());
        } else {
            ok&=static_cast<std::uint8_t>(out->Begin_Chunk(1));
            // PerceptualEvaluatorClass slot 5, e.g. 14064ee60 / 1406d8250:
            // (this,ChunkWriterClass*,byte) -> success in AL.
            ok&=Slot<std::uint8_t(*)(void*,void*,std::uint8_t)>(child,5)(child,writer,mode);
        }
        ok&=static_cast<std::uint8_t>(out->End_Chunk()); ok&=static_cast<std::uint8_t>(out->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x14064f020,leaf::PerceptualEvaluatorClass_Save_NQ);

float Fraction_Matching_Unit_AI_NQ(void* object,std::uint64_t categories,void* target,void* source) {
    if (!target) return 0.0f;
    if (target==source) return 1.0f;
    auto* self=static_cast<ListOwner*>(object);
    std::uint32_t tested=0, matched=0;
    auto visit=[&](ObjectList* list) {
        for (auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next) {
            ObjectView* unit=nullptr;
            // Member is the MultiLinkedListMember subobject (+0x18).
            if (node->Member) unit=reinterpret_cast<ObjectView*>(static_cast<std::uint8_t*>(node->Member)-offsetof(ObjectView,ListMember));
            auto* type=unit->TeamIndex==0xff ? reimpl::original<ObjectTypeView*(*)(void*)>(0x140396380)(unit) : static_cast<ObjectTypeView*>(unit->Type);
            if (!(type->Categories&categories)) continue;
            // GameObjectClass primary slot 2, 140395ac0: interface id 0x12.
            void* ai=Slot<void*(*)(void*,std::int32_t)>(unit,2)(unit,0x12);
            if (!ai) continue;
            // UnitAIBehaviorClass slot 20: 14017dc70, folded true.
            if (Slot<bool(*)(void*,void*)>(ai,20)(ai,target)) ++matched;
            ++tested;
        }
    };
    if (source) visit(self->Begin[static_cast<PlayerView*>(source)->Index]);
    else for (std::uint32_t i=0;i<static_cast<std::uint64_t>(self->End-self->Begin);++i)
        if (i!=static_cast<std::uint32_t>(static_cast<PlayerView*>(target)->Index)) visit(self->Begin[i]);
    return static_cast<float>(static_cast<std::int32_t>(matched))/static_cast<float>(static_cast<std::int32_t>(tested));
}
REIMPL_REPLACE(0x140654940,leaf::Fraction_Matching_Unit_AI_NQ);

bool Planet_Force_Ability_Probability_NQ(void* object,void* context,double* output) {
    auto* self=static_cast<ForceEvaluator*>(object);
    if (!self->Planet) return false;
    void* player=static_cast<ForceContext*>(context)->Owner->Player;
    *output=0.0;
    double remaining=1.0; // 140854f30 = 1.0 (double).
    auto add=[&](GameObjectClass* unit) {
        const double chance=static_cast<double>(gameobject::Get_Special_Ability_Value_8C(unit));
        const double value=chance*remaining; remaining=remaining*(1.0-chance); *output=value+*output;
    };
    auto* fleets=static_cast<RecordVector<GameObjectClass*>*>(statics::Field_Subobject_Or_Null<0xb8,0xc0>(self->Planet));
    for (std::int32_t i=0;i<fleets->Count;++i) {
        // PlanetForcePerceptualEvaluatorClass slot 11, enemy 1406de1f0 and
        // friendly 1406de210: (this,object,player) -> bool, via 39a4e0/39a2c0.
        if (!Slot<bool(*)(void*,GameObjectClass*,void*)>(object,11)(object,fleets->Data[i],player)) continue;
        RecordVector<GameObjectClass*> units{reimpl::at<void>(0x140800488),nullptr,0,0};
        Append_Contained_Objects_CF(fleets->Data[i],&units,1);
        for (std::int32_t j=0;j<units.Count;++j) {
            auto* unit=units.Data[j];
            if (reinterpret_cast<ObjectView*>(unit)->TeamIndex==0xff) add(unit);
            else {
                auto* cargo=reinterpret_cast<RecordVector<GameObjectClass*>*>(gameobject::Get_Transport_Objects(unit));
                for (std::int32_t k=0;k<cargo->Count;++k) add(cargo->Data[k]);
            }
        }
        units.VTable=reimpl::at<void>(0x140800488);
        if (units.Data) {
            if (units.CapacityFlags&0x80000000u) {
                const auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
                (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,units.Data);
            } else reimpl::call<void>(0x140769c94,units.Data);
        }
    }
    auto* transports=static_cast<RecordVector<GameObjectClass*>*>(statics::Field_Subobject_Or_Null<0xb8,0xd8>(self->Planet));
    for (std::int32_t i=0;i<transports->Count;++i) {
        auto* cargo=reinterpret_cast<RecordVector<GameObjectClass*>*>(gameobject::Get_Transport_Objects(transports->Data[i]));
        for (std::int32_t j=0;j<cargo->Count;++j) add(cargo->Data[j]);
    }
    return true;
}
REIMPL_REPLACE(0x1406d9180,leaf::Planet_Force_Ability_Probability_NQ);
}

namespace {
// GUIGadgetIMEEditboxClass, constructor 1401f3100: DrawPrimitiveClass
// member at 0x318 is constructed by 14026ed80 (vtable 140859b80).
struct DrawPrimitive { void* VTable; std::uint8_t Unknown08[0x38]; };
static_assert(sizeof(DrawPrimitive)==0x40);
struct WidgetParent { std::uint8_t Unknown00[0xb8]; float X,Y; };
static_assert(offsetof(WidgetParent,X)==0xb8 && offsetof(WidgetParent,Y)==0xbc);
struct Editbox { std::uint8_t Unknown00[0x44]; float X,Y,Width,Height; std::uint8_t Unknown54[0x2c]; WidgetParent* Parent; std::uint8_t Unknown88[0x1f8]; float Inset; std::uint8_t Unknown284[0x14]; std::uint8_t Text[0x2c]; std::int32_t SelectionBegin; std::uint8_t Unknown2c8[4]; std::int32_t SelectionEnd,Scroll; std::uint8_t Unknown2d4[0x44]; DrawPrimitive Selection; };
static_assert(offsetof(Editbox,X)==0x44 && offsetof(Editbox,Y)==0x48 && offsetof(Editbox,Width)==0x4c && offsetof(Editbox,Height)==0x50 && offsetof(Editbox,Parent)==0x80 && offsetof(Editbox,Inset)==0x280 && offsetof(Editbox,Text)==0x298 && offsetof(Editbox,SelectionBegin)==0x2c4 && offsetof(Editbox,SelectionEnd)==0x2cc && offsetof(Editbox,Scroll)==0x2d0 && offsetof(Editbox,Selection)==0x318);
// TeamTargetingBehaviorClass owner +0x28, target state on GameObjectClass +0xf0.
struct TeamState;
struct TeamObject { std::uint8_t Unknown00[0xf0]; TeamState* Targeting; };
static_assert(offsetof(TeamObject,Targeting)==0xf0);
struct SignalObject { std::uint8_t Unknown00[0x38]; std::uint8_t Signal[0x20]; };
static_assert(offsetof(SignalObject,Signal)==0x38);
struct TargetRelation { std::uint8_t Unknown00[0x10]; SignalObject* Target; };
static_assert(offsetof(TargetRelation,Target)==0x10);
struct TeamState { void* Unknown00; SignalObject* Target; TargetRelation* Relation; std::uint8_t Unknown18[0x70]; void* Child; std::uint8_t Unknown90[0x65]; std::uint8_t Active; std::uint8_t Unknownf6[0x52]; SignalObject* SecondaryTarget; std::uint32_t SecondaryCount; std::int32_t SecondaryIndex; };
static_assert(offsetof(TeamState,Target)==8 && offsetof(TeamState,Relation)==0x10 && offsetof(TeamState,Child)==0x88 && offsetof(TeamState,Active)==0xf5 && offsetof(TeamState,SecondaryTarget)==0x148 && offsetof(TeamState,SecondaryCount)==0x150 && offsetof(TeamState,SecondaryIndex)==0x154);
struct TargetBehavior { void* VTable; std::uint8_t Unknown08[0x10]; std::uint8_t Listener[0x10]; TeamObject* Owner; };
static_assert(offsetof(TargetBehavior,Listener)==0x18 && offsetof(TargetBehavior,Owner)==0x28);
struct Waypoint { float X,Y; std::uint8_t Unknown08[0x2c]; };
static_assert(sizeof(Waypoint)==0x34 && offsetof(Waypoint,X)==0 && offsetof(Waypoint,Y)==4);
struct Path { Waypoint* Begin; Waypoint* End; };
static_assert(offsetof(Path,Begin)==0 && offsetof(Path,End)==8);
struct PathOwner { std::uint8_t Unknown00[0x178]; ObjectView** Begin; ObjectView** End; };
static_assert(offsetof(PathOwner,Begin)==0x178 && offsetof(PathOwner,End)==0x180);
void Normalize_Approx(float& x,float& y,bool y_first) {
    float square=y_first ? y*y+x*x : x*x+y*y;
    if (square>0.0f) {
        std::int32_t bits; std::memcpy(&bits,&square,4);
        bits=0x5f375a86-(bits>>1);
        float inverse; std::memcpy(&inverse,&bits,4);
        const float half=square*0.5f; // 1408007c0 = 0.5f; 1408007d0 = 1.5f below.
        inverse=inverse*(1.5f-(half*inverse)*inverse);
        inverse=inverse*(1.5f-(half*inverse)*inverse);
        x=x*inverse; y=inverse*y;
    }
}
}
namespace leaf {
std::uintptr_t Update_IME_Selection_NQ(void* object) {
    auto* self=static_cast<Editbox*>(object);
    if (!self->Parent) return 0;
    // 1407ffaf8 = 1.0f, used for the reciprocal scales below.
    const float width=static_cast<float>(Read_First_Of_Zeroed_Pair());
    const float height=static_cast<float>(Read_Second_Of_Zeroed_Pair());
    std::uint32_t scroll,begin=0,end=0;
    Forward_To_Global_Hook_KW_Entry(self->Text,static_cast<std::uint32_t>(self->Scroll),0,&scroll);
    Forward_To_Global_Hook_KW_Entry(self->Text,static_cast<std::uint32_t>(self->SelectionBegin),0,&begin);
    if (self->SelectionBegin!=self->SelectionEnd) Forward_To_Global_Hook_KW_Entry(self->Text,static_cast<std::uint32_t>(self->SelectionEnd),0,&end);
    else end=begin;
    const float twice=self->Inset+self->Inset;
    const float w=(self->Width-twice)*width, h=(self->Height-twice)*height;
    const float x=((self->Inset+self->X)+self->Parent->X)*width;
    const float y=((self->Inset+self->Y)+self->Parent->Y)*height;
    float color[4];
    void* draw=&self->Selection;
    if (self->SelectionBegin!=self->SelectionEnd) {
        auto b=static_cast<std::int32_t>(begin), e=static_cast<std::int32_t>(end);
        const auto low=std::min(b,e), high=std::max(b,e);
        float left=(x-static_cast<float>(static_cast<std::int32_t>(scroll)))+static_cast<float>(low);
        float rect[4]{};
        const float span=static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(high)-static_cast<std::uint32_t>(low)));
        if (w>0.0f && h>0.0f && span>0.0f) {
            const float right1=w+x, right2=span+left;
            left=left>x ? left : x; // MAXSS chooses second operand for NaN.
            const float right=right1<right2 ? right1 : right2;
            const float bottom=h+y;
            if (right>left && bottom>y) { rect[0]=left; rect[1]=y; rect[2]=right-left; rect[3]=bottom-y; }
        }
        const float ix=1.0f/width, iy=1.0f/height;
        // DrawPrimitiveClass slots 2 (14026f360) and 4 (14026f820):
        // this, float x, float y; RAX is an internal update result, ignored here.
        Slot<std::uintptr_t(*)(void*,float,float)>(draw,2)(draw,ix*rect[0],iy*rect[1]);
        Slot<std::uintptr_t(*)(void*,float,float)>(draw,4)(draw,ix*rect[2],iy*rect[3]);
        engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,100);
    } else engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,128,128,128,0);
    // DrawPrimitiveClass slot 5, 14026f7d0: this, color pointer. Preserve RAX
    // across the empty 1401f9440 destructor as the original does.
    const auto result=Slot<std::uintptr_t(*)(void*,const float*)>(draw,5)(draw,color);

    return result;
}
REIMPL_REPLACE(0x1401f6d30,leaf::Update_IME_Selection_NQ);

std::uintptr_t TeamTargetingBehaviorClass_Clear_Targets_NQ(void* object,std::uint8_t all) {
    auto* self=static_cast<TargetBehavior*>(object);
    if (!self->Owner || !self->Owner->Targeting) return 0;
    auto* state=self->Owner->Targeting;
    std::uintptr_t result=0;
    auto disconnect=[&](SignalObject*& field) {
        result=Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),field->Signal,self->Listener,0x28);
        auto* signal=field ? field->Signal : nullptr;
        result=Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signal,self->Listener,1);
    };
    if (state->Target && (state->Target!=state->SecondaryTarget || all)) disconnect(state->Target);
    auto* relation=state->Relation;
    if (relation && relation->Target==state->Target) { state->Relation=nullptr; relation=nullptr; }
    state->Target=nullptr; state->Active=0;
    if (all) {
        if (state->SecondaryTarget) { disconnect(state->SecondaryTarget); relation=state->Relation; }
        if (relation && relation->Target==state->SecondaryTarget) state->Relation=nullptr;
        state->SecondaryTarget=nullptr; state->SecondaryCount=0; state->SecondaryIndex=-1;
    }
    // TeamTargetingBehaviorClass slots 32 (14062f4c0: byte) and
    // 31 (14062f550: int32); both preserve an integer/pointer update RAX.
    Slot<std::uintptr_t(*)(void*,std::uint8_t)>(object,32)(object,0);
    result=Slot<std::uintptr_t(*)(void*,std::int32_t)>(object,31)(object,0);
    // Existing leaf_in implementation of 6319d0 inverts its final branch;
    // flag it in REPORT.txt, but preserve this call and its original signature.
    if (state->Child) result=reimpl::original<std::uint32_t(*)(void*,std::uint8_t)>(0x1406319d0)(state->Child,1);
    auto* owner=reinterpret_cast<ObjectView*>(self->Owner);
    if (owner->LocomotorIndex==0xff) return result;
    // GameObjectClass slot 2 (140395ac0), id 1 = LocomotorInterfaceClass.
    void* locomotor=Slot<void*(*)(void*,std::int32_t)>(owner,2)(owner,1);
    // LocomotorInterfaceClass primary slot 76, 14042d0f0, 1405cb580,
    // 140630140, 14063d2e0, 1406418f0, 1406463f0: (this,target,position).
    // Fleet's folded false 14013b7d0 ignores arguments; all results use RAX.
    return Slot<std::uintptr_t(*)(void*,void*,void*)>(locomotor,76)(locomotor,nullptr,nullptr);
}
REIMPL_REPLACE(0x140565f90,leaf::TeamTargetingBehaviorClass_Clear_Targets_NQ);

void Prune_Path_Objects_NQ(void* object,void* path_object) {
    auto* path=static_cast<Path*>(path_object);
    auto count=static_cast<std::uint32_t>(path->End-path->Begin);
    if (count<2) return;
    auto* last=static_cast<Waypoint*>(Get_Entry_Clamped(path,count-1));
    const float x=last->X,y=last->Y;
    float dx=x-engine::pathfinding::Query().Start[0],dy=y-engine::pathfinding::Query().Start[1];
    Normalize_Approx(dx,dy,false);
    auto* previous=static_cast<Waypoint*>(Get_Entry_Clamped(path,static_cast<std::uint32_t>(path->End-path->Begin)-2));
    float px=x-previous->X,py=y-previous->Y;
    Normalize_Approx(px,py,true); dx=dx+px; dy=dy+py;
    Normalize_Approx(dx,dy,true);
    const float length=foundation::Square_Root(dx*dx+dy*dy);
    if (static_cast<double>(length)>0.0) { const float inv=1.0f/length; dx=inv*dx;dy=inv*dy; }
    auto* self=static_cast<PathOwner*>(object);
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(self->End-self->Begin);++i) {
        auto* unit=self->Begin[i]; if (!unit) continue;
        // GameObjectClass slot 2 (140395ac0): locomotor interface, id 1.
        void* locomotor=Slot<void*(*)(void*,std::int32_t)>(unit,2)(unit,1);
        bool retained=false;
        if (locomotor) {
            // LocomotorInterfaceClass slots 53/54: 14042cc60/14042cd30,
            // FleetLocomotor's 14013b7d0 is folded false. Both return AL.
            retained=Slot<bool(*)(void*)>(locomotor,53)(locomotor);
            if (!retained) retained=Slot<bool(*)(void*)>(locomotor,54)(locomotor);
        }
        const float projection=(unit->Y-y)*dy+dx*(unit->X-x);
        if (static_cast<double>(projection)<-0.001 || !retained) // 140869970 = -0.001 (double).
            reimpl::original<void(*)(void*,std::int32_t)>(0x14054e6d0)(path,unit->ID);
    }
}
REIMPL_REPLACE(0x1406744a0,leaf::Prune_Path_Objects_NQ);
}

namespace {
// ModelClass (vtable 140859718), used by the save record. 264840/264820
// read attachment indices; 2648b0 reads its +0x48 hierarchy model.
struct MatrixRows { std::uint32_t Rows[3][4]; };
static_assert(sizeof(MatrixRows)==0x30);
struct ModelView { void* VTable; std::uint8_t Unknown08[0x50]; std::uint32_t X,Y,Z; };
static_assert(offsetof(ModelView,X)==0x58 && offsetof(ModelView,Y)==0x5c && offsetof(ModelView,Z)==0x60);
struct ModelHierarchy { std::uint8_t Unknown00[0xc4]; std::uint32_t ID; };
static_assert(offsetof(ModelHierarchy,ID)==0xc4);
struct SavedType { std::uint8_t Unknown00[0x11c]; std::uint32_t ID; };
static_assert(offsetof(SavedType,ID)==0x11c);
struct Position { std::uint32_t X,Y,Z; };
static_assert(sizeof(Position)==12 && offsetof(Position,X)==0 && offsetof(Position,Y)==4 && offsetof(Position,Z)==8);
struct ModelRecord { ModelView* Model; void* PositionVTable; Position* Positions; std::int32_t Count; std::uint32_t Capacity; std::uint32_t Value; std::uint32_t Padding24; SavedType* Type; std::uint32_t Flags; std::uint8_t Enabled; };
static_assert(offsetof(ModelRecord,Model)==0 && offsetof(ModelRecord,Positions)==0x10 && offsetof(ModelRecord,Count)==0x18 && offsetof(ModelRecord,Value)==0x20 && offsetof(ModelRecord,Type)==0x28 && offsetof(ModelRecord,Flags)==0x30 && offsetof(ModelRecord,Enabled)==0x34);
struct ModelNode { ModelNode* Left; ModelNode* Parent; ModelNode* Right; std::uint8_t Color,IsNil; std::uint8_t Padding1a[0xe]; ModelRecord* Record; };
static_assert(offsetof(ModelNode,Left)==0 && offsetof(ModelNode,Parent)==8 && offsetof(ModelNode,Right)==0x10 && offsetof(ModelNode,IsNil)==0x19 && offsetof(ModelNode,Record)==0x28);
struct ModelMap { ModelNode* Head; };
static_assert(offsetof(ModelMap,Head)==0);
}
namespace leaf {
std::uint8_t Save_Model_Records_NQ(void* object,void* writer,std::uint8_t mode) {
    if (!writer) return 0;
    if (mode==1) return 1;
    auto* self=static_cast<ModelMap*>(object);
    auto* out=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t ok=out->Begin_Chunk(0); ok&=static_cast<std::uint8_t>(out->Begin_Chunk(1));
    auto write=[&](const void* data,std::int32_t bytes) { ok&=static_cast<std::uint8_t>(out->Write(data,bytes,nullptr)); };
    auto micro=[&](std::uint8_t id,const void* data,std::int32_t bytes) { ok&=static_cast<std::uint8_t>(out->Begin_Micro_Chunk(id)); write(data,bytes); ok&=static_cast<std::uint8_t>(out->End_Micro_Chunk()); };
    auto* node=self->Head->Left;
    while (node!=self->Head) {
        auto* record=node->Record;
        if (record) {
            ok&=static_cast<std::uint8_t>(out->Begin_Chunk(2)); ok&=static_cast<std::uint8_t>(out->Begin_Chunk(3));
            micro(0,&record->Value,4);
            std::uint32_t type_id=record->Type ? record->Type->ID : 0;
            micro(1,&type_id,4); micro(2,&record->Enabled,1); micro(3,&record->Flags,4);
            ok&=static_cast<std::uint8_t>(out->End_Chunk());
            if (record->Model) {
                ok&=static_cast<std::uint8_t>(out->Begin_Chunk(4)); ok&=static_cast<std::uint8_t>(out->Begin_Micro_Chunk(4));
                // ModelClass slot 7, implementation 140264a60: (this)->Matrix3D*.
                // Three independent calls, as hierarchy transforms may be updated.
                for (std::size_t i=0;i<3;++i) {
                    auto* matrix=Slot<MatrixRows*(*)(void*)>(record->Model,7)(record->Model);
                    write(matrix->Rows[i],16);
                }
                ok&=static_cast<std::uint8_t>(out->End_Micro_Chunk()); ok&=static_cast<std::uint8_t>(out->Begin_Micro_Chunk(5));
                write(&record->Model->X,4); write(&record->Model->Y,4); write(&record->Model->Z,4);
                ok&=static_cast<std::uint8_t>(out->End_Micro_Chunk());
                auto* hierarchy=static_cast<ModelHierarchy*>(game::Get_Hierarchy_Model(record->Model));
                if (hierarchy) { std::uint32_t id=hierarchy->ID; micro(6,&id,4); }
                const auto first=statics::Field_If_Attached_Or_Minus_One<0xc4>(reinterpret_cast<const std::uint8_t*>(record->Model));
                const auto second=reimpl::original<std::int32_t(*)(void*)>(0x140264820)(record->Model);
                micro(8,&first,4); micro(9,&second,4); ok&=static_cast<std::uint8_t>(out->End_Chunk());
            }
            if (record->Count>0) {
                ok&=static_cast<std::uint8_t>(out->Begin_Chunk(5));
                for (std::int32_t i=0;i<record->Count;++i) {
                    Position position=record->Positions[i];
                    ok&=static_cast<std::uint8_t>(out->Begin_Micro_Chunk(7)); write(&position.X,4); write(&position.Y,4); write(&position.Z,4); ok&=static_cast<std::uint8_t>(out->End_Micro_Chunk());
                }
                ok&=static_cast<std::uint8_t>(out->End_Chunk());
            }
            ok&=static_cast<std::uint8_t>(out->End_Chunk());
        }
        if (!node->Right->IsNil) { node=node->Right; while (!node->Left->IsNil) node=node->Left; }
        else { auto* parent=node->Parent; while (!parent->IsNil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    }
    ok&=static_cast<std::uint8_t>(out->End_Chunk()); ok&=static_cast<std::uint8_t>(out->End_Chunk()); return ok;
}
REIMPL_REPLACE(0x1404ebe00,leaf::Save_Model_Records_NQ);
}

namespace engine::ai {
bool Planet_Callback_6d9180(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Planet_Force_Ability_Probability_NQ(self,context,const_cast<double*>(output)))!=0;}
}
