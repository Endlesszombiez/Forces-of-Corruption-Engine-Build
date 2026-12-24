#include "game/ai/galactic_evaluators.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/collision/collision_common.hpp"
#include "game/ability/manager_runtime.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ai/the_ai.hpp"
#include "game/modes/hero_clash_types.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/audio/music_database.hpp"
#include "game/foundation/memory.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/behavior_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/application/build_version.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_active.hpp"
#include "game/text/text_record.hpp"
#include "game/audio/lifecycle.hpp"
#include <memory>
#include "game/audio/sample_cache.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/audio/stream_pool.hpp"
#include "game/audio/sample_pool.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/formatting.hpp"
#include "game/render/terrain_frame.hpp"
#include "game/render/effect_parameters.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/foundation/root_class.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qg/leaf_api_qg.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include <windows.h>
#include <mmsystem.h>
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/net/bit_stream.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// timeGetTime through the game's import slot (0x1407fd900).
std::uint32_t Time_Get_Time_TX() { return engine::timing::Clock_Ticks(); }
// Original names unknown. Layouts follow the fields used by these routines.
struct TLSBlock { std::uint8_t Padding[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(TLSBlock,Epoch)==0xd4);
template<class Init> void Static_Guard_TX(std::uintptr_t guard,std::uintptr_t cleanup,Init init) {
    auto** blocks=reinterpret_cast<TLSBlock**>(__readgsqword(0x58));
    if (*reimpl::at<std::int32_t>(guard)>blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch) {
        reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
        if (*reimpl::at<std::int32_t>(guard)==-1) {
            init();
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(cleanup));
            reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));
        }
    }
}
struct ShieldState { std::uint8_t Pad[8]; std::int32_t State; };
struct ShieldObject { std::uint8_t Pad[0x1c8]; ShieldState* Shield; };
static_assert(offsetof(ShieldState,State)==8);
static_assert(offsetof(ShieldObject,Shield)==0x1c8);
struct PlayerId { std::uint8_t Pad[0x58]; std::int32_t Id; };
static_assert(offsetof(PlayerId,Id)==0x58);
struct GalacticEvaluator { void* Vtable; std::uint8_t Pad08[0x10]; void* PlayerVtable; std::uint8_t Pad20[0x68]; void* EvaluatorVtable; };
static_assert(offsetof(GalacticEvaluator,PlayerVtable)==0x18);
static_assert(offsetof(GalacticEvaluator,EvaluatorVtable)==0x88);
struct NamedPair { game_stl::String First; std::uint64_t FirstValue; game_stl::String Second; std::uint64_t SecondValue; };
static_assert(offsetof(NamedPair,First)==0);
static_assert(offsetof(NamedPair,FirstValue)==0x20);
static_assert(offsetof(NamedPair,Second)==0x28);
static_assert(offsetof(NamedPair,SecondValue)==0x48);
struct RegisteredPair { void* Pointer; std::uint64_t Value; };
struct TripleName { RegisteredPair Values[3]; game_stl::String Name; std::uint64_t Value; };
static_assert(sizeof(RegisteredPair)==0x10);
static_assert(offsetof(TripleName,Values)==0);
static_assert(offsetof(TripleName,Name)==0x30);
static_assert(offsetof(TripleName,Value)==0x50);
struct IdName { std::uint32_t Id; std::uint32_t Pad; game_stl::String Name; };
static_assert(sizeof(IdName)==0x28);
static_assert(offsetof(IdName,Id)==0);
static_assert(offsetof(IdName,Name)==8);
struct WeightedRecord { double Weight; void* Key; RegisteredPair Owned; std::uint64_t Mask; };
static_assert(sizeof(WeightedRecord)==0x28);
static_assert(offsetof(WeightedRecord,Weight)==0);
static_assert(offsetof(WeightedRecord,Key)==8);
static_assert(offsetof(WeightedRecord,Owned)==0x10);
static_assert(offsetof(WeightedRecord,Mask)==0x20);
struct WeightedOwner { std::uint8_t Pad[0x28]; game_stl::Vector<WeightedRecord> Records; };
static_assert(offsetof(WeightedOwner,Records)==0x28);
struct RefOwner { std::uint8_t Pad[0x48]; void* Object; };
static_assert(offsetof(RefOwner,Object)==0x48);
struct RefResult { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Values; };
static_assert(offsetof(RefResult,Values)==0x10);
struct TimedObject { std::uint8_t Pad[0x80]; double Time; };
static_assert(offsetof(TimedObject,Time)==0x80);
struct TimedOwner { std::uint8_t Pad[0x30]; std::uint8_t Listener[0x18]; game_stl::Vector<std::uint64_t> Values; };
static_assert(offsetof(TimedOwner,Listener)==0x30);
static_assert(offsetof(TimedOwner,Values)==0x48);
struct BudgetOwner { std::uint8_t Pad[0x18]; void* Plan; std::uint8_t Pad20[8]; void* Source; };
static_assert(offsetof(BudgetOwner,Plan)==0x18);
static_assert(offsetof(BudgetOwner,Source)==0x28);
struct IdAt4 { std::uint32_t Pad; std::int32_t Id; };
static_assert(offsetof(IdAt4,Id)==4);
struct PlayerBudget { std::uint8_t Pad[0x360]; void* Budget; };
static_assert(offsetof(PlayerBudget,Budget)==0x360);
struct BudgetChild { std::uint8_t Pad[0x40]; struct TimerOwner* Owner; };
struct TimerOwner { std::uint8_t Pad[0x190]; std::uint8_t Timers[1]; };
static_assert(offsetof(BudgetChild,Owner)==0x40);
static_assert(offsetof(TimerOwner,Timers)==0x190);
struct FlagOwner { std::uint8_t Pad[0x82]; std::uint8_t Flag; };
static_assert(offsetof(FlagOwner,Flag)==0x82);
// SpecialAbilityManagerClass, RTTI 0x140865c20; member cleanup in 0x14037b460.
struct AbilityManager { void* Vtable; void* Chain; void* Owner; void* Target; std::uint8_t Active; std::uint8_t Pad21[7]; game_stl::Vector<IdName> Records; };
static_assert(offsetof(AbilityManager,Owner)==0x10);
static_assert(offsetof(AbilityManager,Target)==0x18);
static_assert(offsetof(AbilityManager,Active)==0x20);
static_assert(offsetof(AbilityManager,Records)==0x28);
void Assign_Text_TX(game_stl::String* to,const game_stl::String* from) {
    if(to!=from) leaf::Assign_String_TA(to,from->c_str(),from->Size);
}
void* Append_Text_TX(game_stl::String* self,const char* text,std::uint64_t count) {
    const auto old=self->Size;
    if(count>self->Capacity-old) return leaf::Grow_String_Append_SW(self,count,0,text,count);
    self->Size=old+count;
    char* end=(self->Capacity>=16?self->Pointer:self->Buffer)+old;
    std::memmove(end,text,count);
    end[count]=0;
    return self;
}
}
namespace leaf {
std::uintptr_t Draw_Mesh_Passes_TX(void* mesh,void* passes) {
    return Draw_Mesh_Passes_TS(mesh,passes);
}
REIMPL_REPLACE(0x14013d770,leaf::Draw_Mesh_Passes_TX);
void Set_Shield_Border_TX(void* self,void* object) {
    auto* state=static_cast<ShieldObject*>(object)->Shield;
    if(state) { state->State=2; Apply_Circle_Border_ST(self,object); }
}
REIMPL_REPLACE(0x14056ba00,leaf::Set_Shield_Border_TX);
void Push_Dword_TX(void* self,const std::uint32_t* value) {
    auto* v=static_cast<game_stl::Vector<std::uint32_t>*>(self);
    if(v->Last!=v->End) { *v->Last=*value; ++v->Last; }
    else Insert_Dword_SW(v,v->Last,value);
}
REIMPL_REPLACE(0x14051fa50,leaf::Push_Dword_TX);
std::uint32_t Set_Named_Type_Fraction_TX(const void* text,float fraction) {
    auto* s=static_cast<const game_stl::String*>(text);
    const auto id=crc32_bytes_Entry(s->c_str(),static_cast<std::uint32_t>(s->Size),0);
    return Set_Type_Enabled_Fraction_TL(static_cast<std::int32_t>(id),fraction);
}
REIMPL_REPLACE(0x140531070,leaf::Set_Named_Type_Fraction_TX);
void* Assign_Wide_String_TX(void* self,const void* source) {
    auto* s=static_cast<const game_stl::WString*>(source);
    if(self!=source) Assign_Wide_Text_TC(self,s->c_str(),s->Size);
    return self;
}
REIMPL_REPLACE(0x14007f690,leaf::Assign_Wide_String_TX);
std::uint32_t Copy_Version_String_TX(void* self) {
    const char* text=Format_Version_String_Once();
    Assign_String_TA(self,text,std::strlen(text));
    return engine::build::Current().Build();
}
REIMPL_REPLACE(0x14021e320,leaf::Copy_Version_String_TX);
bool Remove_Current_Player_Selection_TX(void* object) {
    if(object && static_cast<PlayerId*>(object)->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>()))
        return Remove_Selection_TR(engine::ui::HUD_Field<void,0x0>(),object,0);
    return false;
}
REIMPL_REPLACE(0x140038100,leaf::Remove_Current_Player_Selection_TX);
void* Delete_Galactic_Evaluator_TX(void* self,std::uint32_t flags) {
    return engine::ai::Delete_Galactic_Player_Evaluator(self,flags);
}
REIMPL_REPLACE(0x140666010,leaf::Delete_Galactic_Evaluator_TX);
void* Select_Static_Grid_Position_TX(void* self,void* input) {
    Select_Grid_Position_TK(self,input,engine::modes::fighter_cells::Query_Cell(),0);
    return engine::modes::fighter_cells::Query_Cell();
}
REIMPL_REPLACE(0x1404f9c60,leaf::Select_Static_Grid_Position_TX);
void Destroy_Ability_Manager_TX(void* self) {
    auto* s=static_cast<AbilityManager*>(self);
    engine::ability::Install_Manager_Table(s);
    s->Owner=nullptr; s->Target=nullptr;
    statics::Destroy_Range_Strings<0x28>(reinterpret_cast<std::uint8_t*>(s->Records.First),reinterpret_cast<std::uint8_t*>(s->Records.Last));
    s->Records.Last=s->Records.First;
    s->Active=0;
    Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(statics::Signal_Generator()),self);
    if(s->Records.First)game_stl::Free_Storage(&s->Records);
    SignalListenerClass native_base;
    std::memcpy(s,&native_base,sizeof(void*));
    static_cast<MultiLinkedListMember*>(self)->Unlink_All();
}
REIMPL_REPLACE(0x14037b460,leaf::Destroy_Ability_Manager_TX);
void* Assign_Name_Value_Pair_TX(void* self,const void* source) {
    if(self==source)return self;
    auto* d=static_cast<NamedPair*>(self); auto* s=static_cast<const NamedPair*>(source);
    Assign_Text_TX(&d->First,&s->First); d->FirstValue=s->FirstValue;
    audio::Assign_Game_Music_Name(&d->Second,s->Second.c_str(),s->Second.Size); d->SecondValue=s->SecondValue;
    return self;
}
REIMPL_REPLACE(0x1405175b0,leaf::Assign_Name_Value_Pair_TX);
void* Assign_Triple_Name_TX(void* self,const void* source) {
    auto* d=static_cast<TripleName*>(self); auto* s=static_cast<const TripleName*>(source);
    Assign_Registered_Text_KL(&d->Values[0],&s->Values[0]);
    Assign_Registered_Text_KL(&d->Values[1],&s->Values[1]);
    Assign_Registered_Text_KL(&d->Values[2],&s->Values[2]);
    Assign_Text_TX(&d->Name,&s->Name); d->Value=s->Value;
    return self;
}
REIMPL_REPLACE(0x140517630,leaf::Assign_Triple_Name_TX);
void* Copy_Id_Name_Range_TX(const void* first,const void* last,void* destination) {
    auto* d=static_cast<IdName*>(destination);
    for(auto* s=static_cast<const IdName*>(first);s!=last;++s,++d) {
        d->Id=s->Id; Assign_Text_TX(&d->Name,&s->Name);
    }
    return d;
}
REIMPL_REPLACE(0x1403669a0,leaf::Copy_Id_Name_Range_TX);
void* Append_String_TX(void* self,const void* source) {
    auto* s=static_cast<const game_stl::String*>(source);
    return Append_Text_TX(static_cast<game_stl::String*>(self),s->c_str(),s->Size);
}
REIMPL_REPLACE(0x140600b60,leaf::Append_String_TX);
void* Append_C_String_TX(void* self,const char* source) {
    return Append_Text_TX(static_cast<game_stl::String*>(self),source,std::strlen(source));
}
REIMPL_REPLACE(0x1406895a0,leaf::Append_C_String_TX);
std::uint32_t Read_Dword_Vector_TX(void* reader,void* vector) {
    auto* r=static_cast<ChunkReaderClass*>(reader);
    auto* v=static_cast<game_stl::Vector<std::uint32_t>*>(vector);
    v->Last=v->First; std::uint8_t success=1;
    while(r->Open_Micro_Chunk()) {
        if(r->Cur_Micro_Chunk_Id()==3) {
            std::uint32_t value;
            success &= static_cast<std::uint8_t>(r->Read(&value,4,nullptr));
            if(success) {
                if(v->Last==v->End) Insert_Dword_Reallocate_TA(v,v->Last,&value);
                else { *v->Last=value; ++v->Last; }
            }
        }
        r->Close_Micro_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x140652630,leaf::Read_Dword_Vector_TX);
void Append_Weighted_Key_TX(void* self,void* key,double weight) {
    auto* s=static_cast<WeightedOwner*>(self);
    WeightedRecord record; record.Weight=0.0; record.Key=nullptr;
    Clear_Pair16_Base(&record.Owned); record.Mask=0;
    if(s->Records.Last==s->Records.End) Insert_Owned_Record40_SZ(&s->Records,s->Records.Last,&record);
    else {
        auto* d=s->Records.Last; d->Weight=record.Weight; d->Key=record.Key;
        Copy_Registered_String_QE(&d->Owned,&record.Owned); d->Mask=record.Mask;
        ++s->Records.Last;
    }
    Release_Owned_Pointer_Base(&record.Owned.Pointer);
    s->Records.Last[-1].Weight=weight; s->Records.Last[-1].Key=key;
}
REIMPL_REPLACE(0x14068d970,leaf::Append_Weighted_Key_TX);
void* Collect_Referenced_Object_TX(void* self) {
    void* object=static_cast<RefOwner*>(self)->Object;
    if(!object) return nullptr;
    auto* result=reinterpret_cast<RefResult*>(luascript::Alloc_Lua_Table());
    // signature from call site 0x1406af967: rcx is object; other registers are volatile after the factory.
    using RefFn=void(*)(void*);
    (*static_cast<RefFn**>(object))[0](object);
    if(result->Values.Last==result->Values.End) Insert_Ref_Vector_TB(&result->Values,result->Values.Last,&object);
    else {
        *result->Values.Last=object;
        // signature from call site 0x1406af980: rcx object, rdx insertion position remains defined.
        using AddFn=void(*)(void*,void**);
        (*static_cast<AddFn**>(object))[0](object,result->Values.Last);
        ++result->Values.Last;
    }
    // signature from call site 0x1406af99a: rcx object; rdx is vtable scratch.
    (*static_cast<RefFn**>(object))[1](object);
    return result;
}
REIMPL_REPLACE(0x1406af930,leaf::Collect_Referenced_Object_TX);
std::uintptr_t Add_Timed_Object_TX(void*,void* object,float delta,void* owner) {
    // signature from call site 0x14069d020: rcx and rdx both object, xmm2 delta, r9 owner.
    using CloneFn=TimedObject*(*)(void*,void*,float,void*);
    auto* timed=(*static_cast<CloneFn**>(object))[5](object,object,delta,owner);
    timed->Time=static_cast<double>(delta)+timed->Time;
    auto* o=static_cast<TimedOwner*>(owner);
    const auto value=reinterpret_cast<std::uint64_t>(timed);
    if(o->Values.Last==o->Values.End) Insert_Qword_Vector_TB(&o->Values,o->Values.Last,&value);
    else { *o->Values.Last=value; ++o->Values.Last; }
    return Attach_Signal_If_Present_QP(statics::Signal_Generator(),timed,owner?o->Listener:nullptr,0);
}
REIMPL_REPLACE(0x14069d000,leaf::Add_Timed_Object_TX);
bool Spend_Budget_TX(void* self,float amount) {
    auto* s=static_cast<BudgetOwner*>(self);
    if(s->Plan) return Spend_Plan_Budget_QM(s->Plan,amount);
    auto* id=static_cast<IdAt4*>(Get_Cached_Owner_Value_KR(s->Source));
    auto* player=::players::Native_Index_Lookup<PlayerBudget*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id->Id);
    if(!player || !player->Budget) return false;
    auto* child=static_cast<BudgetChild*>(Find_Current_Global_Child_ST(player->Budget,0));
    Decrement_Timers_KT(child->Owner->Timers,nullptr,amount);
    std::uint32_t bits; std::memcpy(&bits,&amount,4); bits^=0x80000000;
    float negative; std::memcpy(&negative,&bits,4);
    Player_Add_Credits_NF(player,negative,0);
    return true;
}
REIMPL_REPLACE(0x14053b900,leaf::Spend_Budget_TX);
std::int64_t Set_AI_Flag_TX(void* self,std::uint8_t value) {
    auto* s=static_cast<FlagOwner*>(self); s->Flag=value;
    return Set_Indexed_Byte_RW(engine::ai::Get_The_AI(),static_cast<std::uint8_t>(s->Flag==0),3);
}
REIMPL_REPLACE(0x14044cd90,leaf::Set_AI_Flag_TX);
} // namespace leaf

namespace {
struct Deque2 { std::uint64_t Pad; std::uint64_t** Map; std::uint64_t MapSize,Offset,Size; };
static_assert(offsetof(Deque2,Map)==8); static_assert(offsetof(Deque2,MapSize)==0x10);
static_assert(offsetof(Deque2,Offset)==0x18); static_assert(offsetof(Deque2,Size)==0x20);
struct Record104 { std::uint8_t Storage[0x68]; }; static_assert(sizeof(Record104)==0x68);
struct Record24 { std::uint64_t Words[3]; }; static_assert(sizeof(Record24)==0x18);
struct DynamicNames { void* Vtable; game_stl::String* Data; std::int32_t Count; std::uint32_t Capacity; };
struct DynamicIdNames { void* Vtable; IdName* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(DynamicNames,Data)==8); static_assert(offsetof(DynamicNames,Count)==0x10); static_assert(offsetof(DynamicNames,Capacity)==0x14);
static_assert(offsetof(DynamicIdNames,Data)==8); static_assert(offsetof(DynamicIdNames,Count)==0x10); static_assert(offsetof(DynamicIdNames,Capacity)==0x14);
struct NamesOwner { std::uint8_t Pad[0x268]; DynamicNames Names; }; static_assert(offsetof(NamesOwner,Names)==0x268);
struct PositionOwner { std::uint8_t Pad[0x84]; float Position[3]; std::uint8_t Pad90[0x208]; void* Type; };
static_assert(offsetof(PositionOwner,Position)==0x84); static_assert(offsetof(PositionOwner,Type)==0x298);
struct NamedSlot { std::uint8_t Pad[0x20]; game_stl::String Name; std::uint8_t Pad40[0xe0]; float Scale,X,Y; std::uint8_t Pad12c[0x6c]; };
static_assert(sizeof(NamedSlot)==0x198); static_assert(offsetof(NamedSlot,Name)==0x20);
static_assert(offsetof(NamedSlot,Scale)==0x120); static_assert(offsetof(NamedSlot,X)==0x124); static_assert(offsetof(NamedSlot,Y)==0x128);
struct SlotsOwner { std::uint8_t Pad[0x90]; NamedSlot* Slots; std::uint8_t Pad98[8]; std::int32_t Index; };
static_assert(offsetof(SlotsOwner,Slots)==0x90); static_assert(offsetof(SlotsOwner,Index)==0xa0);
struct LineEffect { std::uint8_t Pad[0xc8]; float Start[3],End[3]; std::uint8_t PadE0[0x30]; float Color[4]; void* Reference; std::uint32_t Mode; std::uint8_t Pad12c[4]; game_stl::Vector<float[3]> Points; };
static_assert(offsetof(LineEffect,Start)==0xc8); static_assert(offsetof(LineEffect,End)==0xd4); static_assert(offsetof(LineEffect,Color)==0x110);
static_assert(offsetof(LineEffect,Reference)==0x120); static_assert(offsetof(LineEffect,Mode)==0x128); static_assert(offsetof(LineEffect,Points)==0x130);
struct SearchItem { std::uint64_t Tag; void* Object; }; static_assert(sizeof(SearchItem)==0x10); static_assert(offsetof(SearchItem,Object)==8);
struct SearchOwner { std::uint8_t Pad[0xf0]; game_stl::Vector<SearchItem> Items; }; static_assert(offsetof(SearchOwner,Items)==0xf0);
struct PacketOwner { std::uint8_t Pad[0x218]; std::uint32_t Sequence,Id; };
static_assert(offsetof(PacketOwner,Sequence)==0x218); static_assert(offsetof(PacketOwner,Id)==0x21c);
struct Packet { void* Vtable; std::uint8_t Pad[0x70]; std::uint32_t Kind; std::uint8_t Pad7c[4]; std::uint32_t Sequence; };
static_assert(offsetof(Packet,Kind)==0x78); static_assert(offsetof(Packet,Sequence)==0x80);
struct NetworkRecord { std::uint8_t Pad[0x70]; std::uint8_t Key[6]; std::uint8_t Pad76[0x1e]; std::uint8_t Flag; };
static_assert(offsetof(NetworkRecord,Key)==0x70); static_assert(offsetof(NetworkRecord,Flag)==0x94);
struct DisplayName { std::uint8_t Pad[0x20]; game_stl::WString Name; }; static_assert(offsetof(DisplayName,Name)==0x20);
struct DisplayType { std::uint8_t Pad[0x140]; game_stl::WString Name; }; static_assert(offsetof(DisplayType,Name)==0x140);
struct DisplayOwner { std::uint8_t Pad[0xc0]; DisplayName* Override; DisplayName* Alternate; std::uint8_t PadD0[0x1c8]; DisplayType* Type; };
static_assert(offsetof(DisplayOwner,Override)==0xc0); static_assert(offsetof(DisplayOwner,Alternate)==0xc8); static_assert(offsetof(DisplayOwner,Type)==0x298);
struct NameNode { NameNode* Next; NameNode* Previous; game_stl::String Text; }; static_assert(offsetof(NameNode,Text)==0x10);
struct NameList { std::uint8_t Pad[0x10]; NameNode* Head; }; static_assert(offsetof(NameList,Head)==0x10);
struct ResetState { std::uint8_t Pad[0x1300]; std::int32_t Id,Count; game_stl::String Name,Value; game_stl::WString Wide; std::uint8_t Active; std::uint8_t Pad1369[7]; std::uintptr_t (*Callback)(); };
static_assert(offsetof(ResetState,Id)==0x1300); static_assert(offsetof(ResetState,Count)==0x1304); static_assert(offsetof(ResetState,Name)==0x1308);
static_assert(offsetof(ResetState,Value)==0x1328); static_assert(offsetof(ResetState,Wide)==0x1348); static_assert(offsetof(ResetState,Active)==0x1368); static_assert(offsetof(ResetState,Callback)==0x1370);
}
namespace leaf {

void* Copy_Line_Effect_TX(void* self) {
    auto* s=static_cast<LineEffect*>(self);
    void* storage=game_stl::Game_New(0x148);
    auto* d=static_cast<LineEffect*>(storage?Construct_Waypoint_Line_LU(storage):nullptr);
    Initialize_Line_Effect_TS(d,s->Start,s->End,nullptr,s->Color,s->Mode);
    if(d->Reference!=s->Reference) {
        if(d->Reference) {
            // signature from call site 0x140428818: rcx/rdx both old reference.
            using Release=void(*)(void*,void*);
            (*static_cast<Release**>(d->Reference))[1](d->Reference,d->Reference);
        }
        d->Reference=s->Reference;
        if(d->Reference) {
            // signature from call site 0x140428831: rcx new reference; rdx is volatile or zero.
            using AddRef=void(*)(void*,std::uintptr_t);
            (*static_cast<AddRef**>(d->Reference))[0](d->Reference,0);
        }
    }
    if(&d->Points!=&s->Points) Assign_Triples_SN(&d->Points,s->Points.First,s->Points.Last);
    return d;
}
REIMPL_REPLACE(0x1404287a0,leaf::Copy_Line_Effect_TX);
void Deque_Push_Qword_TX(void* self,const std::uint64_t* value) {
    auto* d=static_cast<Deque2*>(self);
    if(((d->Size+d->Offset)&1)==0 && d->MapSize<=(d->Size+2)/2) Grow_Deque_Map_TC(d,1);
    d->Offset &= d->MapSize*2-1;
    const auto position=d->Offset+d->Size;
    const auto block=(position>>1)&(d->MapSize-1);
    if(!d->Map[block]) d->Map[block]=static_cast<std::uint64_t*>(game_stl::Game_New(0x10));
    d->Map[block][position&1]=*value; ++d->Size;
}
REIMPL_REPLACE(0x1406b6070,leaf::Deque_Push_Qword_TX);
void Set_Ground_Position_TX(void* self,const float* position,float angle) {
    auto* s=static_cast<PositionOwner*>(self);
    float p[4]={position[0],position[1],position[2],0};
    float height=0,slope_a=0,slope_b=0;
    float orientation[4]={s->Position[0],s->Position[1],angle,0};
    if(Compute_Ground_Height_And_Slopes_TO(p,&height,&slope_a,&slope_b,angle,s->Type)) {
        p[2]=height; orientation[0]=slope_b; orientation[1]=slope_a;
    }
    Set_Object_Position_Pair(self,orientation);
    leaf::Set_Secondary_Orientation_AA(self,s->Position);
    Set_Position_Refresh(static_cast<GameObjectClass*>(self),p,1);
}
REIMPL_REPLACE(0x1403bff00,leaf::Set_Ground_Position_TX);
void Resize_Record104_Vector_TX(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Record104>*>(self);
    auto size=v->size();
    if(count<size) v->Last=v->First+count;
    else if(count>size) {
        if(count>v->capacity()) { const std::uint8_t unused=0; Grow_Record104_Vector_TB(v,count,&unused); return; }
        v->Last=static_cast<Record104*>(Init_Record68_Array(v,v->Last,count-size));
    }
}
REIMPL_REPLACE(0x140425c30,leaf::Resize_Record104_Vector_TX);
void Send_Record_Packet_TX(void* self,void* record) {
    void* sender=net::Primary_Handler_As<void>();
    if(!sender || !record) return;
    auto* p=static_cast<Packet*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));
    if(!p) return;
    // signature from call site 0x140334b33: rcx packet, rdx vtable scratch.
    using Reset=void(*)(void*); (*reinterpret_cast<Reset**>(p))[0](p);
    p->Kind=1; auto* owner=static_cast<PacketOwner*>(self);
    const auto sequence=owner->Sequence++; p->Sequence=sequence;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),p);
    auto* bits=reinterpret_cast<BitStreamClass*>(p);
    bits->Write_Bits(owner->Id,32); bits->Write_Bits(16,8);
    auto* r=static_cast<NetworkRecord*>(record);
    bits->Write_Bits(Hash_Six_Byte_Key_RY(r->Key),32); bits->Write_Bits(r->Flag,8);
    Broadcast_And_Remove_Packet_TC(self,p,sender);
}
REIMPL_REPLACE(0x140334ae0,leaf::Send_Record_Packet_TX);
void Copy_Owner_Names_TX(void* self,const void* source) {
    auto* d=&static_cast<NamesOwner*>(self)->Names;
    auto* s=static_cast<const DynamicNames*>(source);
    if(d==s) return;
    foundation::clear_string_vector(reinterpret_cast<DynamicVectorClass<std::string>*>(d));
    d->Capacity ^= (d->Capacity^s->Capacity)&0x7fffffff;
    d->Capacity=((d->Capacity^s->Capacity)&0x7fffffff)^s->Capacity;
    const auto capacity=static_cast<std::int32_t>(d->Capacity<<1)>>1;
    if(capacity) {
        foundation::set_string_vector_capacity(reinterpret_cast<DynamicVectorClass<std::string>*>(d),static_cast<std::uint32_t>(capacity),0,1);
        for(std::int32_t i=0;i<s->Count;++i) Assign_Text_TX(&d->Data[i],&s->Data[i]);
        d->Count=s->Count;
    }
}
REIMPL_REPLACE(0x14028d690,leaf::Copy_Owner_Names_TX);
// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.
void* Copy_Dynamic_Id_Names_TX(void* self,const void* source) {
    auto* d=static_cast<DynamicIdNames*>(self); auto* s=static_cast<const DynamicIdNames*>(source);
    if(d!=s) {
        statics::Clear_Vector_Class<0x14001f160>(reinterpret_cast<statics::VectorClassLayout*>(d));
        d->Capacity ^= (d->Capacity^s->Capacity)&0x7fffffff;
        d->Capacity=((d->Capacity^s->Capacity)&0x7fffffff)^s->Capacity;
        auto capacity=static_cast<std::int32_t>(d->Capacity<<1)>>1;
        if(capacity) {
            Resize_Key_Name_Array_TJ(d,capacity,0,1);
            for(std::int32_t i=0;i<s->Count;++i) { d->Data[i].Id=s->Data[i].Id; Assign_Text_TX(&d->Data[i].Name,&s->Data[i].Name); }
            d->Count=s->Count;
        }
    }
    return self;
}
REIMPL_REPLACE(0x14002c480,leaf::Copy_Dynamic_Id_Names_TX);
void Resize_Reference_Vector_TX(void* self,std::uint64_t count,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* v=static_cast<game_stl::Vector<void*>*>(self); const auto size=v->size();
    if(count<size) {
        void** end=v->Last; void** cut=v->First+count;auto pass_rdx=reinterpret_cast<std::uintptr_t>(v->First);
        for(auto** p=cut;p!=end;++p) if(*p) {
            // signature from call site 0x140048e3b: first release rcx object, rdx vector begin, untouched r8/r9 entry values. After a release these argument registers are volatile.
            using Release=void(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); (*static_cast<Release**>(*p))[1](*p,pass_rdx,pass_r8,pass_r9);pass_rdx=0;pass_r8=0;pass_r9=0;
        }
        v->Last=cut;
    } else if(count>size) {
        if(count>v->capacity()) { Grow_Reference_Vector_TC(v,count); return; }
        std::memset(v->Last,0,(count-size)*8); v->Last+=count-size;
    }
}
REIMPL_REPLACE(0x140048df0,leaf::Resize_Reference_Vector_TX);
bool Set_Slot_Name_TX(void* self,void* text,std::int32_t index) {
    auto* s=static_cast<SlotsOwner*>(self); auto* name=static_cast<game_stl::String*>(text);
    if(index<0) index=s->Index;
    auto* d=&s->Slots[index].Name; d->Size=0; (d->Capacity>=16?d->Pointer:d->Buffer)[0]=0;
    Assign_Text_TX(&s->Slots[index].Name,name);
    if(name->Size==0) { s->Slots[index].Scale=1.0f; s->Slots[index].X=0; s->Slots[index].Y=0; }
    game_stl::Tidy(name); return true;
}
REIMPL_REPLACE(0x140276b30,leaf::Set_Slot_Name_TX);
std::uint32_t Find_Matching_Item_Indices_TX(void* self,const char* pattern,void* output) {
    auto* s=static_cast<SearchOwner*>(self); auto* v=static_cast<game_stl::Vector<std::uint32_t>*>(output); v->Last=v->First;
    std::uintptr_t name_rdx=reinterpret_cast<std::uintptr_t>(pattern);
    auto name_r8=reinterpret_cast<std::uintptr_t>(v->First);auto name_r9=name_r8;
    if(pattern) for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Items.size());++i) {
        void* o=s->Items.First[i].Object;
        // signature from call site 0x14012d63e: rcx receiver; first iteration rdx pattern, r8/r9 output begin. Later fast appends leave rdx at the insertion position.
        using Name=const char*(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); const char* name=(*static_cast<Name**>(o))[6](o,name_rdx,name_r8,name_r9);
        name_rdx=0;name_r8=0;name_r9=0;
        if(Find_Text_TQ(name,pattern,1,1)!=-1) {
            const auto index=static_cast<std::uint32_t>(i);
            if(v->Last==v->End) Insert_Dword_Reallocate_TA(v,v->Last,&index);
            else {name_rdx=reinterpret_cast<std::uintptr_t>(v->Last); *v->Last=index; ++v->Last; }
        }
    }
    return static_cast<std::uint32_t>(v->size());
}
REIMPL_REPLACE(0x14012d5d0,leaf::Find_Matching_Item_Indices_TX);
void Resize_Record24_Vector_TX(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Record24>*>(self); auto size=v->size();
    if(count<size) {
        auto* cut=v->First+count;
        Free_Pointer_Vector_Range_Entry(cut,v->Last); v->Last=cut;
    } else if(count>size) {
        if(count>v->capacity()) { Grow_Triple_Storage_SV(v,count); return; }
        auto* end=v->Last; for(auto n=count-size;n;--n,++end) { end->Words[0]=0; end->Words[1]=0; end->Words[2]=0; }
        Free_Pointer_Vector_Range_Entry(end,end); v->Last=end;
    }
}
REIMPL_REPLACE(0x1403c1850,leaf::Resize_Record24_Vector_TX);
void* Get_Display_Name_TX(void* self) {
    Static_Guard_TX(0x140b2c414,0x1407f0510,[]{}); Static_Guard_TX(0x140b2c418,0x1407f05a0,[]{});
    auto* s=static_cast<DisplayOwner*>(self); const game_stl::WString* name;
    if(s->Override) { name=&s->Override->Name; if(name->Size==0) return const_cast<game_stl::WString*>(name); }
    else if(s->Alternate) return &s->Alternate->Name;
    else name=&s->Type->Name;
    auto* result=reimpl::at<game_stl::WString>(0x140a286b8);
    if(result!=name) Assign_Wide_Text_TC(result,name->c_str(),name->Size);
    return result;
}
REIMPL_REPLACE(0x140398160,leaf::Get_Display_Name_TX);
std::uint32_t Write_Wide_Text_TX(void* self,const void* text) {
    auto* src=static_cast<const game_stl::WString*>(text);
    game_stl::WString copy{}; copy.Capacity=7;
    const wchar_t* chars=src->c_str(); std::size_t length=0; while(chars[length]) ++length;
    Assign_Wide_Text_TC(&copy,chars,length);
    auto* bits=static_cast<BitStreamClass*>(self); bool success=false;
    const wchar_t* p=copy.c_str();
    if(p) {
        length=0; while(p[length]) ++length;
        const auto count=static_cast<std::uint32_t>(length);
        if(static_cast<std::int32_t>(bits->Write_Limit-bits->Write_Position)>=static_cast<std::int32_t>(count*16+8)) {
            if(bits->Write_Bits(count&0xff,8)) {
                for(std::uint32_t i=0;i<count;++i) bits->Write_Bits(static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(p[i]))),16);
                success=true;
            }
        }
    }
    game_stl::Tidy(&copy); return success?1u:0u;
}
REIMPL_REPLACE(0x140204fb0,leaf::Write_Wide_Text_TX);
void* Find_List_Text_TX(void* self,const char* pattern,std::uint8_t search) {
    Static_Guard_TX(0x140b31158,0x1407f22d0,[]{});
    auto* empty=reimpl::at<game_stl::String>(0x140a2a100); empty->Size=0; (empty->Capacity>=16?empty->Pointer:empty->Buffer)[0]=0;
    auto* list=static_cast<NameList*>(self);
    for(auto* n=list->Head->Next;n!=list->Head;n=n->Next) {
        game_stl::String query{}; game_stl::Construct_Empty(&query); Assign_String_TA(&query,pattern,std::strlen(pattern));
        auto result=reimpl::original<std::int32_t(*)(void*,void*,std::uint8_t,std::uint8_t)>(0x140200da0)(&n->Text,&query,1,search);
        game_stl::Tidy(&query); if(result!=-1) return &n->Text;
    }
    return empty;
}
REIMPL_REPLACE(0x140474c50,leaf::Find_List_Text_TX);
std::uintptr_t Reset_Text_State_TX(void* self) {
    auto* s=static_cast<ResetState*>(self); s->Id=-1;
    Assign_String_TA(&s->Name,"",0);
    Assign_String_TA(&s->Value,"",0);
    Assign_Wide_Text_TC(&s->Wide,L"",0);
    // Only extended nonprimary receivers contain the legacy trailing slot.
    // The original primary's adjacent callback has its own native owner.
    const bool primary=self==engine::ui::Peek_Primary_GUI_Manager();
    const auto primary_callback=primary?engine::ui::Encyclopedia_Help_Callback():nullptr;
    const auto extended_callback=primary?nullptr:s->Callback;
    s->Active=0; s->Count=0;
    // Snapshot precedes the clears; invoke afterward with no arguments.
    // The registered primary callback returns a zero-extended uint32 0/1.
    if(primary)return primary_callback?static_cast<std::uintptr_t>(primary_callback()):0;
    return extended_callback?extended_callback():0;
}
REIMPL_REPLACE(0x1401c0e60,leaf::Reset_Text_State_TX);
}

namespace {
struct HeapArray { void* Data; std::int32_t Count; std::uint32_t Capacity; std::uint8_t Pad[8]; };
static_assert(sizeof(HeapArray)==0x18); static_assert(offsetof(HeapArray,Data)==0); static_assert(offsetof(HeapArray,Count)==8); static_assert(offsetof(HeapArray,Capacity)==0xc);
struct BufferOwner { std::uint8_t Pad[0x60]; HeapArray Arrays[3]; void* Fourth; std::int32_t FourthCount; std::uint32_t FourthCapacity; std::int32_t Count; std::uint8_t Active,Changed; std::uint8_t PadBE[2]; game_stl::String Name; };
static_assert(offsetof(BufferOwner,Arrays)==0x60); static_assert(offsetof(BufferOwner,Fourth)==0xa8); static_assert(offsetof(BufferOwner,FourthCount)==0xb0);
static_assert(offsetof(BufferOwner,FourthCapacity)==0xb4); static_assert(offsetof(BufferOwner,Count)==0xb8); static_assert(offsetof(BufferOwner,Active)==0xbc); static_assert(offsetof(BufferOwner,Changed)==0xbd); static_assert(offsetof(BufferOwner,Name)==0xc0);
struct ParseNode { ParseNode* Next; void* Prev; std::int32_t Kind; std::uint32_t Pad; game_stl::String Text; std::int32_t Value; std::uint8_t Flag; };
static_assert(offsetof(ParseNode,Text)==0x18); static_assert(offsetof(ParseNode,Value)==0x38);
struct PoolRecord { void* Reference; std::uint64_t Pad08; std::uint32_t Kind,Id; std::uint64_t Value; game_stl::WString Name; std::uint8_t FlagA,FlagB; std::uint8_t Pad42[6]; std::int32_t Count; };
static_assert(offsetof(PoolRecord,Reference)==0); static_assert(offsetof(PoolRecord,Kind)==0x10); static_assert(offsetof(PoolRecord,Id)==0x14); static_assert(offsetof(PoolRecord,Value)==0x18); static_assert(offsetof(PoolRecord,Name)==0x20); static_assert(offsetof(PoolRecord,FlagA)==0x40); static_assert(offsetof(PoolRecord,FlagB)==0x41); static_assert(offsetof(PoolRecord,Count)==0x48);
struct PointerPool { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(PointerPool,Data)==8); static_assert(offsetof(PointerPool,Count)==0x10); static_assert(offsetof(PointerPool,Capacity)==0x14);
struct ScreenScene { std::uint8_t Pad[0x90]; void* Camera; }; static_assert(offsetof(ScreenScene,Camera)==0x90);
struct StreamRange { std::uint8_t Pad[0x10]; std::int32_t Count; }; static_assert(offsetof(StreamRange,Count)==0x10);
struct StreamBuffer { void* Device; std::uint8_t Pad[8]; std::int32_t Count; }; static_assert(offsetof(StreamBuffer,Device)==0); static_assert(offsetof(StreamBuffer,Count)==0x10);
struct Playback { void* Target; std::uint32_t Start,Active,Current,Flags; std::int32_t Index; std::uint8_t Pad1c[4]; void* Previous; std::int32_t PreviousKind; std::uint8_t Pad2c[4]; };
static_assert(sizeof(Playback)==0x30); static_assert(offsetof(Playback,Target)==0); static_assert(offsetof(Playback,Start)==8); static_assert(offsetof(Playback,Active)==0xc); static_assert(offsetof(Playback,Current)==0x10); static_assert(offsetof(Playback,Flags)==0x14); static_assert(offsetof(Playback,Index)==0x18); static_assert(offsetof(Playback,Previous)==0x20); static_assert(offsetof(Playback,PreviousKind)==0x28);
struct PlaybackOwner { std::uint8_t Pad[0xc]; std::int32_t Kind; std::uint8_t Pad10[0x58]; game_stl::Vector<Playback*> Entries; std::uint8_t Locked; };
static_assert(offsetof(PlaybackOwner,Kind)==0xc); static_assert(offsetof(PlaybackOwner,Entries)==0x68); static_assert(offsetof(PlaybackOwner,Locked)==0x80);
struct PlaybackTarget { std::uint8_t Pad[0x20]; game_stl::Vector<game_stl::String> Values; }; static_assert(offsetof(PlaybackTarget,Values)==0x20);
struct ConnectionPlayer { std::uint8_t Pad[0x62]; std::uint8_t Connected; std::uint8_t Pad63[0x11d]; std::uint8_t Human; }; static_assert(offsetof(ConnectionPlayer,Connected)==0x62); static_assert(offsetof(ConnectionPlayer,Human)==0x180);
struct ActivityTime { std::uint8_t Pad[0x70]; std::uint32_t Time; }; static_assert(offsetof(ActivityTime,Time)==0x70);
struct Connection { std::uint8_t Pad[0x20]; ActivityTime* Activity; std::uint8_t Pad28[0x14]; std::uint32_t Time; }; static_assert(offsetof(Connection,Activity)==0x20); static_assert(offsetof(Connection,Time)==0x3c);
struct ReadState { std::uint8_t Pad[0x38]; std::uint32_t Id; std::uint8_t Pad3c[4]; game_stl::Vector<std::uint64_t> References; std::uint32_t Position[3]; std::uint32_t A,B,C,D; };
static_assert(offsetof(ReadState,Id)==0x38); static_assert(offsetof(ReadState,References)==0x40); static_assert(offsetof(ReadState,Position)==0x58); static_assert(offsetof(ReadState,A)==0x64); static_assert(offsetof(ReadState,B)==0x68); static_assert(offsetof(ReadState,C)==0x6c); static_assert(offsetof(ReadState,D)==0x70);
struct TreeNodeTX { TreeNodeTX *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; std::int32_t Key; };
static_assert(offsetof(TreeNodeTX,Left)==0); static_assert(offsetof(TreeNodeTX,Parent)==8); static_assert(offsetof(TreeNodeTX,Right)==0x10); static_assert(offsetof(TreeNodeTX,Nil)==0x19); static_assert(offsetof(TreeNodeTX,Key)==0x20);
struct TreeTX { TreeNodeTX* Head; }; static_assert(offsetof(TreeTX,Head)==0);
struct KeyRecord48 { std::uint8_t Prefix[0x10]; std::uint8_t Key[0x20]; }; static_assert(sizeof(KeyRecord48)==0x30); static_assert(offsetof(KeyRecord48,Key)==0x10);
TreeNodeTX* Successor_TX(TreeNodeTX* node) {
    if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil) node=node->Left;return node;}
    auto* p=node->Parent;while(!p->Nil && node==p->Right) {node=p;p=p->Parent;} return p;
}
}
namespace leaf {
void Rename_And_Clear_Buffers_TX(void* self,const void* text) {
    auto* s=static_cast<BufferOwner*>(self); s->Changed=1; Assign_Text_TX(&s->Name,static_cast<const game_stl::String*>(text));
    for(auto& a:s->Arrays) if(a.Data) { if(a.Capacity&0x80000000) HeapFree(GetProcessHeap(),0,a.Data); else game_stl::Game_Delete(a.Data,0); a.Capacity&=0x80000000; a.Data=nullptr; a.Count=0; }
    if(s->Fourth) { if(s->FourthCapacity&0x80000000) HeapFree(GetProcessHeap(),0,s->Fourth); else game_stl::Game_Delete(s->Fourth,0); s->FourthCapacity&=0x80000000; s->Fourth=nullptr; s->FourthCount=0; }
    s->Active=0; s->Count=0;
}
REIMPL_REPLACE(0x1402c0af0,leaf::Rename_And_Clear_Buffers_TX);
void Parse_Rectangle_TX(void*,std::int32_t* pixels,float* normalized,void* iterator,std::uint8_t centered) {
    auto** it=static_cast<ParseNode**>(iterator); game_stl::String copy{}; game_stl::Construct_Empty(&copy);
    for(int i=0;i<4;++i) { auto* n=*it; Assign_Text_TX(&copy,&n->Text); pixels[i]=n->Value; if(i!=3) *it=(*it)->Next; }
    normalized[2]=static_cast<float>(pixels[2])/1024.0f; normalized[3]=static_cast<float>(pixels[3])/768.0f;
    if(centered==1) { normalized[0]=(1.0f-normalized[2])*0.5f; normalized[1]=(1.0f-normalized[3])*0.5f; }
    else { normalized[0]=static_cast<float>(pixels[0])/1024.0f; normalized[1]=static_cast<float>(pixels[1])/768.0f; }
    *it=(*it)->Next; game_stl::Tidy(&copy);
}
REIMPL_REPLACE(0x1401df720,leaf::Parse_Rectangle_TX);
void* Assign_Pooled_Record_TX(void* self,const void* source) {
    return engine::text::Assign_Text_Record(self,source);
}
REIMPL_REPLACE(0x14026cf90,leaf::Assign_Pooled_Record_TX);
float* Screen_To_Ground_TX(void*,float* output,const float* screen) {
    output[0]=0; output[1]=0; output[2]=0;
    auto scene=[] {return *engine::modes::Manager_Field<void*,0x38>();};
    auto mode=[&] {void* s=scene(); if(!s) return *engine::modes::Manager_Field<std::int32_t,0x1c>();
        // signature from call sites 0x14004414a/18c: rcx scene; no additional defined arguments.
        using Fn=std::int32_t(*)(void*); return (*static_cast<Fn**>(s))[28](s);};
    void* s=scene(); if(!s) return output;
    // signature from call site 0x140044123: rcx scene, rdx output, r8 screen remain entry values.
    using Enabled=bool(*)(void*,float*,const float*);
    if(!(*static_cast<Enabled**>(s))[30](s,output,screen)) return output;
    if(mode()==1) {if(scene()) Screen_Terrain_Point_TA(scene(),_mm_cvtt_ss2si(_mm_load_ss(screen)),_mm_cvtt_ss2si(_mm_load_ss(screen+1)),output);}
    else if(mode()==2) {
        float origin[4],direction[4]; Camera_Pixel_Ray_RY(static_cast<ScreenScene*>(scene())->Camera,_mm_cvtt_ss2si(_mm_load_ss(screen)),_mm_cvtt_ss2si(_mm_load_ss(screen+1)),origin,direction);
        output[2]=0; output[0]=(((origin[0]+direction[0])-origin[0])/((direction[2]+origin[2])-origin[2]))*(0.0f-origin[2])+origin[0];
        output[1]=(((direction[1]+origin[1])-origin[1])/((direction[2]+origin[2])-origin[2]))*(0.0f-origin[2])+origin[1];
    }
    return output;
}
REIMPL_REPLACE(0x1400440f0,leaf::Screen_To_Ground_TX);
void Cache_Effect_Parameters_TX(void* self) {
    (void)engine::graphics::Cache_Effect_Parameters(self);
}
// Registered by render/effect_parameters.cpp.
bool Queue_Playback_TX(void* self,void* target,std::int32_t kind,std::uint8_t preserve,std::uint8_t force) {
    auto& owner=*static_cast<audio::Music_Manager*>(self);
    if(!target || !*audio::Primary_Audio_Field<std::uint8_t,0>()) return false;
    if(owner.Kind==13 && owner.Suspended==1 && !force) return false;
    auto* first=(owner.Playbacks.First==owner.Playbacks.Last)?nullptr:*owner.Playbacks.First;
    if(!force && first && first->Event==target) return false;
    auto* record=static_cast<audio::Music_Playback*>(foundation::Allocate(sizeof(audio::Music_Playback)));
    // Stage both allocations before replacing the borrowed queue.
    audio::Music_Playback** buffer=nullptr;
    try {
        if(!owner.Playbacks.First) buffer=static_cast<audio::Music_Playback**>(foundation::Allocate(sizeof(record)));
        const auto now=Time_Get_Time_TX()-engine::timing::Clock_Origin();
        std::memset(record,0,sizeof *record);
        record->Event=static_cast<audio::Music_Event*>(target);record->Started=record->Updated=now;record->State=1;record->Track=-1;
        record->Previous=preserve==1 && first?first->Event:nullptr;record->PreviousKind=preserve==1 && first?owner.Kind:-1;
        const auto count=static_cast<std::int32_t>(record->Event->Files.size());
        if(count>0) record->Track=foundation::random_integer(&foundation::Free_Random_State(),0,count-1);
    } catch(...) {if(buffer)foundation::Deallocate(buffer);foundation::Deallocate(record);throw;}
    audio::Clear_Music_Playback(owner,false);
    if(buffer){owner.Playbacks.First=buffer;owner.Playbacks.Last=buffer;owner.Playbacks.End=buffer+1;}
    *owner.Playbacks.Last++=record;owner.Kind=kind;return true;
}
REIMPL_REPLACE(0x1402d21f0,leaf::Queue_Playback_TX);
void Update_Connection_Quality_TX() {
    const auto now=Time_Get_Time_TX()-engine::timing::Clock_Origin();
    auto count=reimpl::original<std::int32_t(*)(void*)>(0x140294b80)(::players::Primary_Field<void>())-1;
    auto** labels=reimpl::at<const char*>(0x140a11320);
    for(std::int32_t i=0;i<count;++i) {
        auto id=(*reimpl::at<std::int32_t*>(0x140a61e80))[i];
        if(id==-1 || id==Current_Pointer_Field_4C(::players::Primary_Field<void>())) continue;
        auto* player=::players::Native_Index_Lookup<ConnectionPlayer*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);
        if(player && player->Human && player->Connected) {
            auto* c=net::Manager_By_Id<Connection>(net::Primary_Connections(),id);
            if(c) {
                auto stamp=c->Activity?(c->Activity->Time<c->Time?c->Time:c->Activity->Time):0;
                auto elapsed=now-stamp; if(elapsed>15000) elapsed=15000;
                const float value=1.0f-static_cast<float>(elapsed)/15000.0f;
                game_stl::String text{}; game_stl::Construct_Empty(&text); Assign_String_TA(&text,*labels,std::strlen(*labels));
                engine::ui::Set_Named_Progressbar_Progress(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a112c0),&text,value);
                game_stl::Tidy(&text);
            }
        }
        ++labels;
    }
}
REIMPL_REPLACE(0x14009c540,leaf::Update_Connection_Quality_TX);
bool Read_Reference_State_TX(void* self,void* reader,std::uint8_t* overall) {
    auto* s=static_cast<ReadState*>(self); auto* r=static_cast<ChunkReaderClass*>(reader); std::uint8_t success=1;
    const auto chunk_id=r->Cur_Chunk_Id();
    if(chunk_id==0) {
        while(r->Open_Micro_Chunk()) {
            switch(r->Cur_Micro_Chunk_Id()) {
            case 0:r->Read(&s->Id,4,nullptr);break;
            case 1:{std::uint64_t saved=0;success&=static_cast<std::uint8_t>(r->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));break;}
            case 2:for(int i=0;i<3;++i) success&=static_cast<std::uint8_t>(r->Read(&s->Position[i],4,nullptr));break;
            case 3:r->Read(&s->A,4,nullptr);break;case 4:r->Read(&s->B,4,nullptr);break;case 5:r->Read(&s->C,4,nullptr);break;case 6:r->Read(&s->D,4,nullptr);break;default:break;
            }
            r->Close_Micro_Chunk();
        }
    } else if(chunk_id==1) {
        s->References.Last=s->References.First;
        while(r->Open_Micro_Chunk()) {
            if(r->Cur_Micro_Chunk_Id()==3) {
                std::uint64_t saved; success&=static_cast<std::uint8_t>(r->Read(&saved,8,nullptr));
                if(success) {if(s->References.Last==s->References.End) Insert_Qword_SV(&s->References,s->References.Last,&saved);else {*s->References.Last=saved;++s->References.Last;}}
            }
            r->Close_Micro_Chunk();
        }
        if(success) for(std::uint32_t i=0;i<s->References.size();++i) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&s->References.First[i]),s->References.First[i],0,0);
    } else return false;
    *overall &= success;return true;
}
REIMPL_REPLACE(0x1405c7930,leaf::Read_Reference_State_TX);
std::uint32_t Erase_Matching_Key_Records_TX(void* self,const void* key) {
    auto* tree=static_cast<TreeTX*>(self); bool erased=false;
    for(auto* node=tree->Head->Left;node!=tree->Head;node=Successor_TX(node)) {
        auto* v=static_cast<game_stl::Vector<KeyRecord48>*>(Tree_Vector_Value_TA(self,&node->Key));
        std::int32_t removed=0;
        for(auto* p=v->First;p!=v->Last;) {
            if(leaf_h::Record_Key_Equal_Raw(p->Key,key)) {
                for(auto* src=p+1;src!=v->Last;++src) {
                    std::memcpy(src[-1].Prefix,src->Prefix,16);std::memcpy(src[-1].Key,src->Key,16);std::memcpy(src[-1].Key+16,src->Key+16,16);
                }
                Clear_Object_Key_Record(v->Last[-1].Key); --v->Last;++removed;
            } else ++p;
        }
        erased|=removed>0;
    }
    return erased?1u:0u;
}
REIMPL_REPLACE(0x1405efc90,leaf::Erase_Matching_Key_Records_TX);
}

#include "game/core/thread_lock.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include <cstdarg>
#include <malloc.h>
namespace {
struct AttachmentTypeTX { std::uint8_t Pad[0x738]; game_stl::String* Names; std::int32_t Count; };
static_assert(offsetof(AttachmentTypeTX,Names)==0x738); static_assert(offsetof(AttachmentTypeTX,Count)==0x740);
struct AttachmentObjectTX { void* Vtable; std::uint8_t Pad[0x290]; AttachmentTypeTX* Type; };
static_assert(offsetof(AttachmentObjectTX,Type)==0x298);
struct AttachmentRuleTX { const char* Name; void* Other; bool(*Predicate)(std::uint32_t); void* Other2; };
static_assert(sizeof(AttachmentRuleTX)==0x20); static_assert(offsetof(AttachmentRuleTX,Predicate)==0x10);
struct ArchiveRecordTX { game_stl::String Name; std::int32_t Id; std::uint32_t Pad; std::uint8_t Archive[0x120]; };
static_assert(offsetof(ArchiveRecordTX,Id)==0x20); static_assert(offsetof(ArchiveRecordTX,Archive)==0x28); static_assert(sizeof(ArchiveRecordTX)==0x148);
struct ArchiveNodeTX { ArchiveNodeTX *Next,*Previous; ArchiveRecordTX* Archive; };
static_assert(offsetof(ArchiveNodeTX,Archive)==0x10);
struct ArchiveOwnerTX { ArchiveNodeTX* Head; std::uint64_t Size; std::uint8_t Pad[0x18]; ThreadLockMutexClass Mutex; };
static_assert(offsetof(ArchiveOwnerTX,Size)==8); static_assert(offsetof(ArchiveOwnerTX,Mutex)==0x28);
}
namespace leaf {

void Remove_Incompatible_Attachments_TX(void* self) {
    auto* s=static_cast<AttachmentObjectTX*>(self);auto* type=s->Type;if(!type)return;
    for(std::int32_t n=0;n<type->Count;++n) {
        auto* rule=foundation::Behavior_Registrations().data();
        for(;rule->Name;++rule) if(foundation::Compare_Case_Insensitive(rule->Name,type->Names[n].c_str())==0) {
            for(std::uint32_t i=0;i<106;++i) {
                // signature from call site 0x1403a0622: ecx index; all other argument registers volatile after string comparison.
                if(rule->Accepts && rule->Accepts(i) && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(s->Type),static_cast<std::int32_t>(i),-1)) {
                    // signature from call site 0x1403a0651: rcx self, edx index; full rax pointer consumed.
                    using Get=void*(*)(void*,std::uint32_t);auto* attachment=(*static_cast<Get**>(self))[2](self,i);
                    if(attachment)Remove_Object_Attachment_TC(self,attachment);break;
                }
            }
            break;
        }
    }
}
REIMPL_REPLACE(0x1403a0580,leaf::Remove_Incompatible_Attachments_TX);
void Append_Indented_Format_TX(std::int32_t indent,const char* format,...) {
    auto length=static_cast<std::int32_t>(std::strlen(format));char* buffer=reimpl::at<char>(0x140a7cc50);
    if(length>256) {auto bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(length)*3u);if(bytes>65536)bytes=65536;buffer=static_cast<char*>(_alloca((static_cast<std::int64_t>(bytes)+15)&~std::int64_t(15)));}
    char* start=buffer;if(indent>0) {std::memset(buffer,9,static_cast<std::size_t>(indent));start+=indent;}
    va_list args;va_start(args,format);
    auto* options=(&foundation::formatting::Printf_Options());
    foundation::formatting::Narrow(*options|1,start,~std::uint64_t(0),format,nullptr,args);
    va_end(args);Append_Text_TX(reimpl::at<game_stl::String>(0x140a15130),buffer,std::strlen(buffer));
}
REIMPL_REPLACE(0x140216150,leaf::Append_Indented_Format_TX);
// Native implementation in game/io/archive_manager.cpp.
}

#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include <cmath>
namespace {
struct CameraParametersTX { std::uint8_t Pad[0x44]; float Minimum,Maximum,Speed; std::uint8_t Pad50[0x6c]; std::int32_t Threshold; };
static_assert(offsetof(CameraParametersTX,Minimum)==0x44);static_assert(offsetof(CameraParametersTX,Maximum)==0x48);static_assert(offsetof(CameraParametersTX,Speed)==0x4c);static_assert(offsetof(CameraParametersTX,Threshold)==0xbc);
struct ScrollCameraTX { std::uint8_t Pad[0x30]; float Current,Desired; std::uint8_t Pad38[0x50]; std::int32_t Mode; std::uint32_t Pad8c; std::int32_t Counter,Stamp,Other,Action,ActionA0,ActionA4; std::uint8_t PadA8[8]; float Target; std::uint8_t PadB4[0x5a]; std::uint8_t Custom; std::uint8_t Pad10f[0x39]; CameraParametersTX* Parameters; };
static_assert(offsetof(ScrollCameraTX,Current)==0x30);static_assert(offsetof(ScrollCameraTX,Desired)==0x34);static_assert(offsetof(ScrollCameraTX,Mode)==0x88);static_assert(offsetof(ScrollCameraTX,Counter)==0x90);static_assert(offsetof(ScrollCameraTX,Stamp)==0x94);static_assert(offsetof(ScrollCameraTX,Other)==0x98);static_assert(offsetof(ScrollCameraTX,Action)==0x9c);static_assert(offsetof(ScrollCameraTX,ActionA0)==0xa0);static_assert(offsetof(ScrollCameraTX,ActionA4)==0xa4);static_assert(offsetof(ScrollCameraTX,Target)==0xb0);static_assert(offsetof(ScrollCameraTX,Custom)==0x10e);static_assert(offsetof(ScrollCameraTX,Parameters)==0x148);
struct PathNodeTX { std::uint64_t Key,Extra; }; static_assert(sizeof(PathNodeTX)==0x10);
struct PathGraphTX { void* Vtable;game_stl::Vector<PathNodeTX> Nodes;std::uint64_t Pad20;std::int32_t *Costs,*Next;game_stl::Vector<std::uint64_t> Path;game_stl::Vector<std::uint32_t> Weights;foundation::IdentityMap Identities; };
static_assert(offsetof(PathGraphTX,Nodes)==8);static_assert(offsetof(PathGraphTX,Costs)==0x28);static_assert(offsetof(PathGraphTX,Next)==0x30);static_assert(offsetof(PathGraphTX,Path)==0x38);static_assert(offsetof(PathGraphTX,Weights)==0x50);static_assert(offsetof(PathGraphTX,Identities)==0x68);
struct ScriptTypeTX { void* Unknown; ScriptTypeTX* Next; };static_assert(offsetof(ScriptTypeTX,Next)==8);
struct ScriptValueTX { void* Vtable;std::uint64_t Pad;game_stl::String Text; };
static_assert(offsetof(ScriptValueTX,Text)==0x10);
struct ScriptTableTX { void* Vtable;std::uint64_t Pad;game_stl::Vector<ScriptValueTX*> Children; };static_assert(offsetof(ScriptTableTX,Children)==0x10);
struct ScriptMapNodeTX { ScriptMapNodeTX *Next,*Previous;std::int32_t Key;std::uint32_t Pad;ScriptValueTX* Value; };
static_assert(offsetof(ScriptMapNodeTX,Previous)==8);static_assert(offsetof(ScriptMapNodeTX,Key)==0x10);static_assert(offsetof(ScriptMapNodeTX,Value)==0x18);
struct ScriptBucketTX { ScriptMapNodeTX *First,*Last; };static_assert(sizeof(ScriptBucketTX)==0x10);
struct ScriptMapTX { std::uint8_t Pad[0x10];ScriptMapNodeTX* Sentinel;std::uint64_t Count;ScriptBucketTX* Buckets;std::uint8_t Pad28[0x10];std::uint64_t Mask; };
static_assert(offsetof(ScriptMapTX,Sentinel)==0x10);static_assert(offsetof(ScriptMapTX,Buckets)==0x20);static_assert(offsetof(ScriptMapTX,Mask)==0x38);
struct TripleTX { float X,Y,Z; };static_assert(sizeof(TripleTX)==12);
struct OutlinePointTX { float X,Y,Z;std::uint32_t Marked;float OffsetX,OffsetY,OffsetZ;std::uint8_t Pad[0x10]; };
static_assert(sizeof(OutlinePointTX)==0x2c);static_assert(offsetof(OutlinePointTX,Marked)==0xc);static_assert(offsetof(OutlinePointTX,OffsetX)==0x10);static_assert(offsetof(OutlinePointTX,OffsetY)==0x14);static_assert(offsetof(OutlinePointTX,OffsetZ)==0x18);
struct TerrainOutlineTX { std::uint8_t Pad[0x50];void* Terrain;std::uint32_t Pad58;float Width;std::uint8_t Pad60[0x38];game_stl::Vector<OutlinePointTX> Points;std::uint8_t PadB0[0x48];game_stl::Vector<TripleTX> Positions,Normals; };
static_assert(offsetof(TerrainOutlineTX,Terrain)==0x50);static_assert(offsetof(TerrainOutlineTX,Width)==0x5c);static_assert(offsetof(TerrainOutlineTX,Points)==0x98);static_assert(offsetof(TerrainOutlineTX,Positions)==0xf8);static_assert(offsetof(TerrainOutlineTX,Normals)==0x110);
}
namespace leaf {
void Scroll_Camera_TX(void* self,float delta) {
    auto* s=static_cast<ScrollCameraTX*>(self);auto* p=s->Custom?s->Parameters:engine::camera::Tactical_Settings_As<CameraParametersTX>(engine::camera::Tactical_Kind::Unlocked);
    if(s->Action || s->ActionA4 || s->ActionA0)return;
    if(s->Mode==0) {
        if(delta>0.0f && s->Current>=p->Maximum-0.5f) { // 0x1408007c0 = 0.5
            auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(s->Stamp));
            if(elapsed<=25) {s->Counter=0;s->Other=0;}else s->Counter=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Counter)+static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(delta))));
            if(s->Counter<p->Threshold)return;s->Counter=0;s->Stamp=0;s->Action=2;
        } else {
            s->Desired=delta*p->Speed+s->Desired;
            s->Desired=p->Minimum>s->Desired?p->Minimum:(p->Maximum<s->Desired?p->Maximum:s->Desired);
            if(delta>0.0f) {s->Counter=0;s->Other=0;s->Stamp=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();}return;
        }
    } else if(s->Mode==1) {
        bool negative=delta<0.0f;if(negative) {s->Target=p->Maximum;s->ActionA4=2;}
        if(delta>0.0f && s->Current>=p->Maximum-0.5f) {
            s->Counter=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Counter)+static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(delta))));
            if(s->Counter>=p->Threshold) {s->ActionA0=2;s->Counter=0;}else if(!negative)return;
        } else if(!negative)return;
    } else if(s->Mode==2) {if(!(delta<0.0f))return;s->Target=p->Maximum;s->Action=2;}else return;
    Set_Global_Mode_RV(2);Set_Object_Float34_TF(0.25f); // 0x1408054d0
}
REIMPL_REPLACE(0x1402ce520,leaf::Scroll_Camera_TX);
void* Reconstruct_Path_TX(void* self,std::uint64_t from,std::uint64_t to) {
    auto* s=static_cast<PathGraphTX*>(self);auto node_count=static_cast<std::uint32_t>(s->Nodes.size());
    if(s->Path.size())s->Path.Last=s->Path.First;if(s->Weights.size())s->Weights.Last=s->Weights.First;
    auto append=[&](const std::uint64_t* key) {if(s->Path.Last==s->Path.End)Insert_Qword_SV(&s->Path,s->Path.Last,key);else {*s->Path.Last=*key;++s->Path.Last;}};
    if(from==to) {append(&from);append(&to);std::uint32_t zero=0;if(s->Weights.End-s->Weights.First<2)Grow_Filled_Dwords_ST(&s->Weights,2,&zero);else {std::memset(s->Weights.First,0,8);s->Weights.Last=s->Weights.First+2;}return &s->Path;}
    foundation::IdentityNode* node;foundation::find_identity(&s->Identities,&node,&from);auto* sentinel=s->Identities.sentinel;if(node==sentinel)return &s->Path;
    auto source=static_cast<std::uint32_t>(node->value);foundation::find_identity(&s->Identities,&node,&to);if(node==sentinel)return &s->Path;
    auto target=static_cast<std::uint32_t>(node->value);auto row=node_count*source;
    auto next=s->Next[static_cast<std::int32_t>(row+target)];
    while(next>=0) {
        auto* key=&s->Nodes.First[static_cast<std::uint32_t>(next)].Key;
        if(s->Path.Last==s->Path.End)Insert_Qword_SV(&s->Path,s->Path.First,key);
        else {auto value=*key;auto* first=s->Path.First;auto* last=s->Path.Last;if(first==last) {*last=value;++s->Path.Last;}else {*last=last[-1];++s->Path.Last;std::memmove(first+1,first,static_cast<std::size_t>(last-first-1)*8);*first=value;}}
        auto* cost=reinterpret_cast<std::uint32_t*>(&s->Costs[static_cast<std::int32_t>(static_cast<std::uint32_t>(next)*node_count+target)]);
        if(s->Weights.Last==s->Weights.End)Insert_Dword_Reallocate_TA(&s->Weights,s->Weights.First,cost);
        else {auto value=*cost;auto* first=s->Weights.First;auto* last=s->Weights.Last;if(first==last) {*last=value;++s->Weights.Last;}else {*last=last[-1];++s->Weights.Last;std::memmove(first+1,first,static_cast<std::size_t>(last-first-1)*4);*first=value;}}
        target=static_cast<std::uint32_t>(next);next=s->Next[static_cast<std::int32_t>(row+target)];
    }
    if(s->Path.size()) {append(&to);std::uint32_t zero=0;if(s->Weights.Last==s->Weights.End)Insert_Dword_Reallocate_TA(&s->Weights,s->Weights.Last,&zero);else {*s->Weights.Last=0;++s->Weights.Last;}}
    return &s->Path;
}
REIMPL_REPLACE(0x140690f10,leaf::Reconstruct_Path_TX);
bool Gather_Script_Strings_TX(void* self,std::int32_t key,void* output) {
    auto* s=static_cast<ScriptMapTX*>(self);auto* out=static_cast<game_stl::Vector<game_stl::String>*>(output);
    auto seed=(static_cast<std::uint32_t>(key)^0xdeadbeef)&0x7fffffff;auto hash=static_cast<std::int32_t>((seed%127773)*16807-(seed/127773)*2836);if(hash<0)hash+=0x7fffffff;
    auto bucket=s->Buckets[static_cast<std::uint64_t>(hash)&s->Mask];auto* node=bucket.Last;if(node==s->Sentinel)return false;
    while(node->Key>key) {if(node==bucket.First)return false;node=node->Previous;}if(node->Key<key || !node || node==s->Sentinel)return false;
    auto is_type=[](ScriptValueTX* value,std::uintptr_t type,std::uintptr_t arg_rdx=0,std::uintptr_t arg_r8=0,std::uintptr_t arg_r9=0) {
        if(!value)return false;
        // signature from call sites 0x1405f43d3/4407/448f: rcx object; first call edx multiply-high, r8d key, r9d quotient; child calls rdx children begin; second call has only rcx defined.
        using Type=ScriptTypeTX*(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);for(auto* p=(*static_cast<Type**>(static_cast<void*>(value)))[4](value,arg_rdx,arg_r8,arg_r9);p;p=p->Next)if(engine::lua::Type_Matches(p,type))return true;return false;
    };
    auto append=[&](ScriptValueTX* value) {if(out->Last==out->End)Insert_String_Copy_Reallocate_TD(out,out->Last,&value->Text);else {Copy_String_Construct(out->Last,&value->Text);++out->Last;}};
    auto* value=node->Value;bool string=is_type(value,0x140a157d0,static_cast<std::uint32_t>((std::uint64_t(0x69c16bd)*seed)>>32),static_cast<std::uint32_t>(key),seed/127773);
    if(is_type(value,0x140a15790)) {auto* table=reinterpret_cast<ScriptTableTX*>(value);bool added=false;for(std::uint32_t i=0;i<table->Children.size();++i)if(is_type(table->Children.First[i],0x140a157d0,reinterpret_cast<std::uintptr_t>(table->Children.First))) {append(table->Children.First[i]);added=true;}return added;}
    if(string) {append(value);return true;}return false;
}
REIMPL_REPLACE(0x1405f42f0,leaf::Gather_Script_Strings_TX);
void Append_Outline_Edge_TX(void* self,std::int32_t index) {engine::graphics::Append_Spline_Path_Edge(self,index);}
REIMPL_REPLACE(0x14015a2d0,leaf::Append_Outline_Edge_TX);
std::uint32_t Stop_Owner_Key_Sounds_TX(void* self,void* owner,void* key,float fade) {
 return audio::Stop_Attached_SFX(*static_cast<audio::SoundManagerStorage*>(self),owner,key,fade,*engine::simulation::Synchronizer_Field<std::int32_t,0x20>(),audio::Primary_Audio());
}
REIMPL_REPLACE(0x1402d5c00,leaf::Stop_Owner_Key_Sounds_TX);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
namespace {
struct AnimationRecordTX { std::uint32_t A,B,C,D,E;std::uint8_t Flag,Other;std::uint8_t Pad[2];game_stl::Vector<game_stl::String> Names; };
static_assert(sizeof(AnimationRecordTX)==0x30);static_assert(offsetof(AnimationRecordTX,A)==0);static_assert(offsetof(AnimationRecordTX,B)==4);static_assert(offsetof(AnimationRecordTX,C)==8);static_assert(offsetof(AnimationRecordTX,D)==0xc);static_assert(offsetof(AnimationRecordTX,E)==0x10);static_assert(offsetof(AnimationRecordTX,Flag)==0x14);static_assert(offsetof(AnimationRecordTX,Other)==0x15);static_assert(offsetof(AnimationRecordTX,Names)==0x18);
struct AnimationStateTX { void* Vtable;game_stl::Vector<AnimationRecordTX> Records;std::uint8_t Flag;std::uint8_t Pad21[3];std::int32_t Mode;AnimationRecordTX Current;std::int32_t Field58,Field5c;std::uint64_t Pad60;std::uint64_t* Values;std::int32_t Count;std::uint32_t Capacity;std::uint8_t Flag78; };
static_assert(offsetof(AnimationStateTX,Records)==8);static_assert(offsetof(AnimationStateTX,Flag)==0x20);static_assert(offsetof(AnimationStateTX,Mode)==0x24);static_assert(offsetof(AnimationStateTX,Current)==0x28);static_assert(offsetof(AnimationStateTX,Field58)==0x58);static_assert(offsetof(AnimationStateTX,Field5c)==0x5c);static_assert(offsetof(AnimationStateTX,Values)==0x68);static_assert(offsetof(AnimationStateTX,Count)==0x70);static_assert(offsetof(AnimationStateTX,Capacity)==0x74);static_assert(offsetof(AnimationStateTX,Flag78)==0x78);
void Append_Animation_Value_TX(AnimationStateTX* s,std::uint64_t value) {
    auto cap=static_cast<std::int32_t>(s->Capacity<<1)>>1;
    if(s->Count>=cap) {
        auto growth=cap/10;if(growth<10)growth=10;auto size=static_cast<std::int32_t>(static_cast<std::uint32_t>(cap)+static_cast<std::uint32_t>(growth));
        if(!size) {if(s->Values) {if(s->Capacity&0x80000000)HeapFree(GetProcessHeap(),0,s->Values);else game_stl::Game_Delete(s->Values,0);s->Capacity&=0x80000000;s->Values=nullptr;s->Count=0;}}
        else {
            auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(size))*8;
            if(!s->Values) {
                s->Values=static_cast<std::uint64_t*>(s->Capacity&0x80000000?HeapAlloc(GetProcessHeap(),0,bytes):reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(size<0?~std::uint64_t(0):bytes));
                s->Capacity=(s->Capacity&0x80000000)|(static_cast<std::uint32_t>(size)&0x7fffffff);s->Count=0;
            } else {
                std::uint64_t* data;
                if(s->Capacity&0x80000000)data=static_cast<std::uint64_t*>(HeapReAlloc(GetProcessHeap(),0,s->Values,bytes));
                else {data=static_cast<std::uint64_t*>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(size<0?~std::uint64_t(0):bytes));auto copy=size<cap?size:cap;for(std::int32_t i=0;i<copy;++i)data[i]=s->Values[i];game_stl::Game_Delete(s->Values,0);}
                s->Values=data;s->Capacity=(s->Capacity&0x80000000)|(static_cast<std::uint32_t>(size)&0x7fffffff);if(s->Count>=size)s->Count=size;
            }
        }
    }
    s->Values[s->Count]=value;++s->Count;
}
}
namespace leaf {
std::uint32_t Load_Animation_State_TX(void* self,void* reader) {
    auto* s=static_cast<AnimationStateTX*>(self);auto* r=static_cast<ChunkReaderClass*>(reader);std::uint8_t success=1;
    for(auto* record=s->Records.First;record!=s->Records.Last;++record)Tidy_Vector_Of_Strings_IY(&record->Names);s->Records.Last=s->Records.First;
    if(s->Values) {if(s->Capacity&0x80000000)HeapFree(GetProcessHeap(),0,s->Values);else game_stl::Game_Delete(s->Values,0);s->Capacity&=0x80000000;s->Values=nullptr;s->Count=0;}
    s->Current.A=0xffffffff;s->Current.B=0xffffffff;s->Current.C=0;s->Current.D=0;s->Current.E=0;s->Current.Flag=0;
    if(s->Current.Names.size()) {reimpl::original<void(*)(void*,void*,void*)>(0x140025180)(s->Current.Names.First,s->Current.Names.Last,&s->Current.Names);s->Current.Names.Last=s->Current.Names.First;}
    while(r->Open_Chunk()) {
        switch(r->Cur_Chunk_Id()) {
        case 4: {
            AnimationRecordTX record;record.A=0xffffffff;record.B=0xffffffff;record.C=0;record.D=0;record.E=0;record.Flag=0;record.Other=0;record.Names={};
            success&=static_cast<std::uint8_t>(Load_Animation_Fields_TS(&record,r));
            if(s->Records.Last==s->Records.End)Insert_String_Vector_Record_TB(&s->Records,s->Records.Last,&record);
            else {
                auto* out=s->Records.Last;out->A=record.A;out->B=record.B;out->C=record.C;out->D=record.D;out->E=record.E;out->Flag=record.Flag;out->Other=record.Other;out->Names={};
                if(record.Names.First!=record.Names.Last) {
                    auto count=record.Names.size();out->Names.First=static_cast<game_stl::String*>(Allocate_Count_Records_32_IY(&out->Names,count));out->Names.Last=out->Names.First;out->Names.End=out->Names.First+count;
                    for(auto* name=record.Names.First;name!=record.Names.Last;++name) {Copy_String_Construct(out->Names.Last,name);++out->Names.Last;}
                }
                ++s->Records.Last;
            }
            if(record.Names.First) {for(auto* name=record.Names.First;name!=record.Names.Last;++name)game_stl::Tidy(name);game_stl::Deallocate_Bytes(record.Names.First,static_cast<std::uint64_t>(record.Names.End-record.Names.First)*32);}
            break;
        }
        case 9: {
            std::uint8_t chunk_success=1;
            while(r->Open_Micro_Chunk()) {
                switch(r->Cur_Micro_Chunk_Id()) {
                case 2:r->Read(&s->Flag,1,nullptr);break;
                case 5:r->Read(&s->Mode,4,nullptr);break;
                case 6:r->Read(&s->Field58,4,nullptr);break;
                case 7:r->Read(&s->Field5c,4,nullptr);break;
                case 8:{std::uint64_t value;chunk_success&=static_cast<std::uint8_t>(r->Read(&value,8,nullptr));Append_Animation_Value_TX(s,value);break;}
                case 21:r->Read(&s->Flag78,1,nullptr);break;
                default:break;
                }
                r->Close_Micro_Chunk();
            }
            success&=chunk_success;break;
        }
        case 12: {
            std::uint8_t chunk_success=1;
            while(r->Open_Micro_Chunk()) {if(r->Cur_Micro_Chunk_Id()==4) {std::uint64_t value;chunk_success&=static_cast<std::uint8_t>(r->Read(&value,8,nullptr));if(chunk_success)Append_Animation_Value_TX(s,value);}r->Close_Micro_Chunk();}
            success&=chunk_success;break;
        }
        case 22:success&=static_cast<std::uint8_t>(Load_Animation_Fields_TS(&s->Current,r));break;
        default:success=0;break;
        }
        r->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x140343030,leaf::Load_Animation_State_TX);
}

namespace {
struct ProximityRuleTX { std::uint8_t Pad[0x24];std::int32_t Kind;float Radius;std::uint8_t Pad2c[0x64];void* TypeA;std::uint8_t Pad98[0x18];void* TypeB; };
static_assert(offsetof(ProximityRuleTX,Kind)==0x24);static_assert(offsetof(ProximityRuleTX,Radius)==0x28);static_assert(offsetof(ProximityRuleTX,TypeA)==0x90);static_assert(offsetof(ProximityRuleTX,TypeB)==0xb0);
struct ProximityObjectTX { std::uint8_t Pad[0x78];TripleTX Position;std::uint8_t Pad84[0x2c4];std::uint8_t Container;std::uint8_t Pad349[0x6b];std::uint8_t Busy; };
static_assert(offsetof(ProximityObjectTX,Position)==0x78);static_assert(offsetof(ProximityObjectTX,Container)==0x348);static_assert(offsetof(ProximityObjectTX,Busy)==0x3b4);
struct TaskNodeTX { TaskNodeTX *Next,*Previous;void* Task; };static_assert(sizeof(TaskNodeTX)==0x18);static_assert(offsetof(TaskNodeTX,Task)==0x10);
struct TaskOwnerTX { void* Vtable;TaskNodeTX* Head;std::uint64_t Count; };
static_assert(offsetof(TaskOwnerTX,Head)==8);static_assert(offsetof(TaskOwnerTX,Count)==0x10);
}
namespace leaf {
void Match_Proximity_Rules_TX(void* self,std::int32_t tick) {
    if(tick%15)return;auto* s=static_cast<TaskOwnerTX*>(self);
    auto free_vector=[](game_stl::Vector<void*>& v) {if(v.First)game_stl::Deallocate_Bytes(v.First,v.capacity()*8);};
    for(auto** rule_it=reinterpret_cast<ProximityRuleTX**>(engine::modes::Hero_Clash_Types()->Types.First);rule_it!=reinterpret_cast<ProximityRuleTX**>(engine::modes::Hero_Clash_Types()->Types.Last);++rule_it) {
        auto* rule=*rule_it;if(!rule)continue;game_stl::Vector<void*> a{},b{};
        Collect_Eligible_Objects_TS(reinterpret_cast<std::uintptr_t>(self),rule->TypeA,&a,rule->TypeB);
        if(a.First==a.Last) {free_vector(a);continue;}
        Collect_Eligible_Objects_TS(reinterpret_cast<std::uintptr_t>(self),rule->TypeB,&b,rule->TypeA);
        if(b.First==b.Last) {free_vector(b);free_vector(a);continue;}
        auto radius=rule->Radius*rule->Radius;auto** b_end=b.Last;
        for(auto** ai=a.First;ai!=a.Last;++ai) {
            auto* first=static_cast<ProximityObjectTX*>(*ai);if(!first)continue;
            for(auto** bi=b.First;bi!=b_end;++bi) {
                auto* second=static_cast<ProximityObjectTX*>(*bi);if(!second)continue;
                auto dy=first->Position.Y-second->Position.Y,dx=first->Position.X-second->Position.X,dz=first->Position.Z-second->Position.Z;
                if((dy*dy+dx*dx)+dz*dz>radius)continue;
                game_stl::Vector<void*> members{};
                auto add=[&](void* object,bool initial) {
                    if(initial)Insert_Qword_Vector_TB(&members,members.Last,reinterpret_cast<const std::uint64_t*>(&object));
                    else if(members.Last==members.End)Insert_Qword_Vector_TB(&members,members.Last,reinterpret_cast<const std::uint64_t*>(&object));
                    else {*members.Last=object;++members.Last;}
                };
                auto expand=[&](ProximityObjectTX* object,bool initial) {
                    if(object->Container==0xff)add(object,initial);
                    else {
                        // GameObjectClass / IRootClass slot 2 Get_Interface, declared in root_class.hpp. This fixes edx as the interface id despite the arithmetic scratch left in xmm1.
                        auto* container=static_cast<IRootClass*>(static_cast<void*>(object))->Get_Interface(0x16);
                        auto count=collision::Interface_Member_Count(container);
                        for(std::int32_t i=0;i<count;++i) {auto* child=collision::Interface_Member_At(container,i);add(child,false);count=collision::Interface_Member_Count(container);}
                    }
                };
                expand(first,true);expand(second,false);
                bool usable=members.First!=members.Last;for(auto** p=members.First;usable && p!=members.Last;++p)if(!*p || static_cast<ProximityObjectTX*>(*p)->Busy==1)usable=false;
                bool matched=false;
                if(usable && (rule->Kind==0 || rule->Kind==1)) {
                    void* task=game_stl::Game_New(rule->Kind?0x50:0xc0);
                    if(task)task=rule->Kind?reimpl::original<void*(*)(void*,void*,void*)>(0x1406aacc0)(task,rule,self):reimpl::original<void*(*)(void*,void*,void*)>(0x1406ab920)(task,rule,self);
                    if(task) {
                        // signature from call site 0x14056cb99: rcx task, rdx members; al tested.
                        using Start=bool(*)(void*,void*);matched=(*static_cast<Start**>(task))[1](task,&members);
                        if(matched) {
                            auto* head=s->Head;
                            if(s->Count==0xaaaaaaaaaaaaaaaULL)reimpl::original<void(*)(const char*)>(0x1407408dc)("list too long");
                            auto* node=static_cast<TaskNodeTX*>(game_stl::Game_New(0x18));node->Task=task;++s->Count;node->Previous=head->Previous;node->Next=head;head->Previous=node;node->Previous->Next=node;
                            std::memmove(bi,bi+1,static_cast<std::size_t>(b_end-(bi+1))*8);--b_end;
                        } else {
                            // signature from call site 0x14056cbaf: rcx task, edx deleting flags 1; return ignored.
                            using Delete=void*(*)(void*,std::uint32_t);(*static_cast<Delete**>(task))[0](task,1);
                        }
                    }
                }
                free_vector(members);if(matched)break;
            }
        }
        free_vector(b);free_vector(a);
    }
}
REIMPL_REPLACE(0x14056c790,leaf::Match_Proximity_Rules_TX);
}
