#include "game/modes/land_pathfinder.hpp"
#include "game/modes/perception_grid_lists.hpp"
#include "game/ui/story_summary.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/render/window_state.hpp"
#include "game/ui/video_options_text.hpp"
#include "game/ui/video_options.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/render/model_link.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/render/lightning.hpp"
#include "game/ability/grenade_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/ui/custom_image.hpp"
#include "game/gui/resource_script.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/multisample_quality.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/callback_queue.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <cstddef>

namespace {
// Original names unknown; fields follow 14061e4b0's loads and returned order flag.
struct PathSource { std::uint8_t Pad[0x78]; std::uint32_t Position[3]; std::uint8_t Pad84[0x24]; void* Available; };
static_assert(offsetof(PathSource, Position)==0x78);
static_assert(offsetof(PathSource, Available)==0xa8);
struct PathOwner { void** Vtable; std::uint8_t Pad08[0x20]; PathSource* Source; };
static_assert(offsetof(PathOwner, Source)==0x28);
struct PathState { game_stl::Vector<leaf_h::ToolTipInfo> Keys; std::uint8_t Pad18[0x18]; std::uint32_t Kind; std::uint8_t Pad34[0x14]; };
static_assert(sizeof(PathState)==0x48);
static_assert(offsetof(PathState, Kind)==0x30);
struct QueuedOrder { std::uint8_t Pad[0x6d]; std::uint8_t Flag; };
static_assert(offsetof(QueuedOrder, Flag)==0x6d);
struct RatioOwner { std::uint8_t Pad[0x40]; std::int32_t Denominator, Numerator; };
static_assert(offsetof(RatioOwner, Denominator)==0x40);
static_assert(offsetof(RatioOwner, Numerator)==0x44);
// GrenadeAttackAbilityClass, vtables 1408c8258 / 1408c8360; destructor 140700750.
struct GrenadeAbility {
    void* Vtable; void* SecondaryVtable; std::uint8_t Pad10[0x168];
    std::uint8_t Interpolator[0x28]; void* Target; std::uint8_t Active;
    std::uint8_t Pad1a9[7]; void* Owned; std::uint8_t Pad1b8[8];
    std::int32_t Index; std::uint32_t State; game_stl::String Name; std::uint32_t Count;
};
static_assert(offsetof(GrenadeAbility, SecondaryVtable)==8);
static_assert(offsetof(GrenadeAbility, Interpolator)==0x178);
static_assert(offsetof(GrenadeAbility, Target)==0x1a0);
static_assert(offsetof(GrenadeAbility, Active)==0x1a8);
static_assert(offsetof(GrenadeAbility, Owned)==0x1b0);
static_assert(offsetof(GrenadeAbility, Index)==0x1c0);
static_assert(offsetof(GrenadeAbility, State)==0x1c4);
static_assert(offsetof(GrenadeAbility, Name)==0x1c8);
static_assert(offsetof(GrenadeAbility, Count)==0x1e8);
struct TargetObject { std::uint8_t Pad[0x298]; void* Owner; };
static_assert(offsetof(TargetObject, Owner)==0x298);
struct TargetSelector { void** Vtable; std::uint8_t Pad08[0x28]; void* SourceOwner; std::uint8_t Pad38[8]; void* TargetOwner; };
static_assert(offsetof(TargetSelector, SourceOwner)==0x30);
static_assert(offsetof(TargetSelector, TargetOwner)==0x40);
// MSVC hash map with signed dword key and pointer value (1404d7610).
struct SettingsNode { SettingsNode* Next; SettingsNode* Prev; std::int32_t Key; std::uint32_t Pad14; void* Value; };
static_assert(offsetof(SettingsNode, Prev)==8);
static_assert(offsetof(SettingsNode, Key)==0x10);
static_assert(offsetof(SettingsNode, Value)==0x18);
struct SettingsBucket { SettingsNode* First; SettingsNode* Last; };
static_assert(sizeof(SettingsBucket)==0x10);
struct SettingsMap { std::uint8_t Pad00[8]; SettingsNode* Head; std::uint8_t Pad10[8]; SettingsBucket* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(SettingsMap, Head)==8);
static_assert(offsetof(SettingsMap, Buckets)==0x18);
static_assert(offsetof(SettingsMap, Mask)==0x30);
struct SettingsOwner { std::uint8_t Pad[0x340]; SettingsMap Map; };
static_assert(offsetof(SettingsOwner, Map)==0x340);
}
namespace leaf {
// 14004df10 ignores the forwarded target's rax; target declaration fixes the signature.
void Append_Global_String_TM(const char* text) { Append_Global_String_TG(text); }
REIMPL_REPLACE(0x14025d7b0, leaf::Append_Global_String_TM);

bool Queue_Path_Order_TM(void* self, const std::uint32_t* direction) {
    auto* owner=static_cast<PathOwner*>(self);
    auto* source=owner->Source;
    if(!source || !source->Available) return false;
    PathState state;
    leaf_h::Init_Default_Record(reinterpret_cast<leaf_h::DefaultRecord*>(&state));
    leaf_h::Record52 key;
    auto* value=leaf_h::Construct_Record52(&key, source->Position, direction);
    if(state.Keys.Last==state.Keys.End) Insert_Record52_SZ(&state,state.Keys.Last,value);
    else { leaf_h::ToolTipInfo_Assign(state.Keys.Last,reinterpret_cast<const leaf_h::ToolTipInfo*>(value)); ++state.Keys.Last; }
    state.Kind=5;
    // signature from call site 14061e535: rcx=self, rdx=the 0x48-byte path state; rax is the order.
    using Queue=QueuedOrder*(*)(void*,PathState*);
    auto* order=reinterpret_cast<Queue>(owner->Vtable[0x190/8])(self,&state);
    order->Flag=1;
    reinterpret_cast<LocomotorSubObject*>(&state)->LocomotorSubObject::~LocomotorSubObject();
    return true;
}
REIMPL_REPLACE(0x14061e4b0, leaf::Queue_Path_Order_TM);

void* Lua_Get_Ratio_TM(void* self) {
    auto* owner=static_cast<RatioOwner*>(self);
    auto* value=static_cast<luascript::LuaNumber*>(game_stl::Game_New(0x18));
    if(!value) return nullptr;
    value->RefCount=0;
    engine::lua::Initialize_Number_Header(value);
    value->Value=static_cast<double>(static_cast<float>(owner->Numerator)/static_cast<float>(owner->Denominator));
    auto* table=luascript::Alloc_Lua_Table();
    // LuaValue<double,4> slots 0/1 are AddRef/Release (1401f92b0 / 1401f92c0).
    luascript::Push(table,value);
    return table;
}
REIMPL_REPLACE(0x14073d760, leaf::Lua_Get_Ratio_TM);

void* Delete_Grenade_Attack_Ability_TM(void* self, std::uint32_t flags) {
    auto* ability=static_cast<GrenadeAbility*>(self);
    ability->Index=-1; ability->Target=nullptr;
    engine::abilities::Install_Grenade_Table(ability);
    ability->Active=0;
    ability->State=0;
    Assign_String_TA(&ability->Name,"",0);
    ability->Count=0; game_stl::Tidy(&ability->Name);
    Release_Owned_Pointer_Base(&ability->Owned);
    Linear_Interpolator_Destroy_JL(ability->Interpolator);
    game::Destroy_Special_Ability(self);
    if(flags&1) game_stl::Game_Delete(self,0x1f0);
    return self;
}
REIMPL_REPLACE(0x140700750, leaf::Delete_Grenade_Attack_Ability_TM);

float Find_Best_Matching_Target_TM(void* self, void* source, void* candidates, void** result) {
    auto* selector=static_cast<TargetSelector*>(self);
    if(!source || static_cast<TargetObject*>(source)->Owner!=selector->SourceOwner) return 0.0f;
    game_stl::Vector<TargetObject*> filtered{};
    auto* input=static_cast<game_stl::Vector<TargetObject*>*>(candidates);
    void* wanted=selector->TargetOwner;
    if(wanted) for(auto** it=input->First; it!=input->Last; ++it) {
        auto* value=*it;
        if(value && value->Owner==wanted) {
            if(filtered.Last==filtered.End) Insert_Qword_Vector_TB(&filtered,filtered.Last,reinterpret_cast<const std::uint64_t*>(&value));
            else *filtered.Last++=value;
        }
    }
    float best=0.0f; void* chosen=nullptr;
    for(auto** it=filtered.First; it!=filtered.Last; ++it) if(*it) {
        // signature from call site 1405e93f6: rcx=self, rdx=source, r8=candidate; xmm0 compared as float.
        using Score=float(*)(void*,void*,void*);
        float score=reinterpret_cast<Score>(selector->Vtable[3])(self,source,*it);
        if(score>best) { best=score; chosen=*it; }
    }
    if(result) *result=chosen;
    if(filtered.First) game_stl::Free_Storage(&filtered);
    return best;
}
REIMPL_REPLACE(0x1405e9300, leaf::Find_Best_Matching_Target_TM);

}

#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include <windows.h>
#include <cmath>
#include <limits>
namespace {
struct ProductionEntry { std::uint8_t Pad[8]; std::int32_t Reference; std::uint8_t Tail[0xac]; };
static_assert(sizeof(ProductionEntry)==0xb8);
static_assert(offsetof(ProductionEntry, Reference)==8);
struct TeamType { std::uint8_t Pad[0x67]; std::uint8_t IsTeam; };
static_assert(offsetof(TeamType, IsTeam)==0x67);
struct TeamTypeHolder { std::uint8_t Pad[8]; TeamType* Type; };
static_assert(offsetof(TeamTypeHolder, Type)==8);
struct ProductionType { std::uint8_t Pad[0x958]; TeamTypeHolder* Holder; std::int32_t Count; std::uint8_t Pad964[0x14e0]; std::int32_t TeamSize; };
static_assert(offsetof(ProductionType, Holder)==0x958);
static_assert(offsetof(ProductionType, Count)==0x960);
static_assert(offsetof(ProductionType, TeamSize)==0x1e44);
struct ProductionReference { void* Key; ProductionType* Type; std::int32_t Remaining; std::uint32_t Pad; };
static_assert(sizeof(ProductionReference)==0x18);
static_assert(offsetof(ProductionReference, Type)==8);
static_assert(offsetof(ProductionReference, Remaining)==0x10);
struct ProductionOwner { std::uint8_t Pad[0x120]; game_stl::Vector<std::uint32_t> References; std::uint8_t Pad138[0x60]; std::int32_t Field; };
static_assert(offsetof(ProductionOwner, References)==0x120);
static_assert(offsetof(ProductionOwner, Field)==0x198);
struct AttachmentOwner { std::uint8_t Pad[0x38]; std::int32_t First, Second; };
static_assert(offsetof(AttachmentOwner, First)==0x38);
static_assert(offsetof(AttachmentOwner, Second)==0x3c);
struct LinePoint { float X,Y,Distance; };
static_assert(sizeof(LinePoint)==12);
struct DashedLine { std::uint8_t Pad[0xc8]; float Start[3],Finish[3]; std::uint8_t PadE0[0x50]; game_stl::Vector<LinePoint> Points; };
static_assert(offsetof(DashedLine, Start)==0xc8);
static_assert(offsetof(DashedLine, Finish)==0xd4);
static_assert(offsetof(DashedLine, Points)==0x130);
void Copy_Text_TM(game_stl::String* to,const game_stl::String* from) { if(to!=from) leaf::Assign_String_TA(to,from->c_str(),from->Size); }
struct StringArray { void* Vtable; game_stl::String* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(StringArray)==0x18);
static_assert(offsetof(StringArray, Data)==8);
static_assert(offsetof(StringArray, Count)==0x10);
static_assert(offsetof(StringArray, Capacity)==0x14);
struct Description {
    std::uint8_t Pad[0x60]; std::uint32_t Kind; std::uint8_t Pad64[4]; StringArray Names;
    game_stl::String Text80; std::uint32_t ValuesA0[3]; std::uint8_t Flag; std::uint8_t PadAD[3]; StringArray Tags;
    game_stl::String TextC8; std::uint32_t ValuesE8[3]; std::uint8_t PadF4[4];
    game_stl::String TextsF8[4]; std::uint32_t Values178[8];
};
static_assert(offsetof(Description, Kind)==0x60);
static_assert(offsetof(Description, Names)==0x68);
static_assert(offsetof(Description, Text80)==0x80);
static_assert(offsetof(Description, ValuesA0)==0xa0);
static_assert(offsetof(Description, Flag)==0xac);
static_assert(offsetof(Description, Tags)==0xb0);
static_assert(offsetof(Description, TextC8)==0xc8);
static_assert(offsetof(Description, ValuesE8)==0xe8);
static_assert(offsetof(Description, TextsF8)==0xf8);
static_assert(offsetof(Description, Values178)==0x178);

void Append_Strings_TM(StringArray* to,StringArray* from) {
    for(std::int32_t i=0;i<from->Count;++i) {
        auto* source=from->Data+i;
        auto count=to->Count;
        auto capacity=static_cast<std::int32_t>(to->Capacity<<1)>>1;
        if(count>=capacity) {
            auto growth=capacity/10; if(growth<10) growth=10;
            foundation::set_string_vector_capacity(reinterpret_cast<DynamicVectorClass<std::string>*>(to),static_cast<std::uint32_t>(capacity+growth),0,1);
            count=to->Count;
        }
        auto* dest=to->Data+count; to->Count=count+1; Copy_Text_TM(dest,source);
    }
}
struct AmbientEntry { game_stl::String First,Second; std::uint32_t Values[2]; };
static_assert(sizeof(AmbientEntry)==0x48);
static_assert(offsetof(AmbientEntry, Second)==0x20);
static_assert(offsetof(AmbientEntry, Values)==0x40);
struct AmbientVector { void* Vtable; AmbientEntry* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(AmbientVector, Data)==8);
static_assert(offsetof(AmbientVector, Count)==0x10);
static_assert(offsetof(AmbientVector, Capacity)==0x14);
AmbientEntry* Allocate_Ambient_TM(std::uint64_t count) {
    auto bytes=count>UINT64_MAX/0x48 ? UINT64_MAX : count*0x48;
    bytes=bytes>UINT64_MAX-8 ? UINT64_MAX : bytes+8;
    auto* block=reimpl::call<std::uint64_t*>(0x140769c9c,bytes);
    if(!block) return nullptr;
    *block=count;
    auto* entries=reinterpret_cast<AmbientEntry*>(block+1);
    for(std::uint64_t i=0;i<count;++i) {
        // The original clears qwords 0,10,20,30,40 and writes capacities, leaving the other SSO bytes alone.
        entries[i].First.Pointer=nullptr; entries[i].First.Size=0; entries[i].First.Capacity=15;
        entries[i].Second.Pointer=nullptr; entries[i].Second.Size=0; entries[i].Second.Capacity=15;
        entries[i].Values[0]=0; entries[i].Values[1]=0;
    }
    return entries;
}
}
namespace leaf {
void Release_Production_Reference_TM(void*, std::int32_t index, void* self) {
    auto* owner=static_cast<ProductionOwner*>(self);
    const auto ref=(*engine::ai::Selection_Cache_Buffer<ProductionEntry*>(engine::ai::Selection_Buffer::GoalRecords))[index].Reference;
    const auto value=static_cast<std::uint32_t>(ref);
    auto& vector=owner->References;
    if(vector.Last==vector.End) Insert_Dword_Reallocate_TA(&vector,vector.Last,&value); else *vector.Last++=value;
    if(ref==-1) return;
    auto* table=*engine::ai::Selection_Cache_Buffer<ProductionReference*>(engine::ai::Selection_Buffer::ProductionRecords);
    auto* type=table[ref].Type;
    std::int32_t count=1;
    if(type && type->Count) {
        count=type->Count;
        if(type->Holder->Type->IsTeam) {
            if(type->TeamSize==0) count=1;
            else { count=type->Count/type->TeamSize; if(type->Count%type->TeamSize) ++count; }
        }
    }
    if(table[ref].Remaining==count) {
        *engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::ProductionCount)+=static_cast<std::uint32_t>(Field_Pair_By_Index(type,owner->Field));
        table=*engine::ai::Selection_Cache_Buffer<ProductionReference*>(engine::ai::Selection_Buffer::ProductionRecords);
    }
    if(--table[ref].Remaining==0) {
        (*engine::ai::Selection_Cache_Buffer<ProductionReference*>(engine::ai::Selection_Buffer::ProductionRecords))[ref].Key=nullptr;
        (*engine::ai::Selection_Cache_Buffer<ProductionReference*>(engine::ai::Selection_Buffer::ProductionRecords))[ref].Type=nullptr;
    }
}
REIMPL_REPLACE(0x140727b30, leaf::Release_Production_Reference_TM);
bool Get_Attachment_Matrices_TM(void* self,float* position,float* first,float* second) {
    auto* owner=static_cast<AttachmentOwner*>(self);
    void* model=Resolve_Model_Hierarchy_TC(self);
    float a[12], b[12];
    if(!model || !alHModel_Copy_Matrix_NF(model,owner->First,a)) return false;
    if(owner->Second<0) {
        if(position) { position[0]=a[3]; position[1]=a[7]; position[2]=a[11]; }
        if(first) for(int i=0;i<12;++i) first[i]=a[i];
    } else {
        if(!alHModel_Copy_Matrix_NF(model,owner->Second,b)) return false;
        if(position) { position[0]=(b[3]+a[3])*0.5f; position[1]=(b[7]+a[7])*0.5f; position[2]=(b[11]+a[11])*0.5f; }
        if(first) for(int i=0;i<12;++i) first[i]=a[i];
        if(second) for(int i=0;i<12;++i) second[i]=b[i];
    }
    return true;
}
REIMPL_REPLACE(0x140385e70, leaf::Get_Attachment_Matrices_TM);
void Generate_Dashed_Line_TM(void* self,float dash,float gap,float phase) {
    auto* line=static_cast<DashedLine*>(self); auto& points=line->Points;
    if(points.Last-points.First!=0) points.Last=points.First;
    // jae after comparing zero to dash/gap permits NaNs to enter this branch.
    if(0.0f>=dash || 0.0f>=gap) return;
    const float x=line->Start[0]-line->Finish[0],y=line->Start[1]-line->Finish[1],z=line->Start[2]-line->Finish[2];
    const float length=foundation::Square_Root((x*x+y*y)+z*z);
    const float period=dash+gap;
    float offset=0.0f>phase ? 0.0f : (period<phase ? period : phase);
    if(offset==period) offset=0.0f;
    float distance=0.0f, span;
    if(dash>offset) { const float available=dash-offset; span=available<length ? available : length; }
    else {
        const float rest=period-offset;
        if(!(length>rest)) return;
        distance=rest; const float available=length-rest; span=dash<available ? dash : available;
    }
    while(length>distance && span>0.0f) {
        LinePoint a{0,0,distance};
        if(points.Last==points.End) Insert_Triple_Vector_TB(&points,points.Last,&a); else *points.Last++=a;
        LinePoint b{0,0,span+distance};
        if(points.Last==points.End) Insert_Triple_Vector_TB(&points,points.Last,&b); else *points.Last++=b;
        distance=distance+(span+gap);
        const float remaining=length-distance; span=dash<remaining ? dash : remaining;
    }
}
REIMPL_REPLACE(0x140428dc0, leaf::Generate_Dashed_Line_TM);
void Copy_Description_Fields_TM(void* self,void* source) {
    if(!source) return;
    auto* to=static_cast<Description*>(self); auto* from=static_cast<Description*>(source);
    to->Kind=from->Kind;
    for(int i=0;i<4;++i) Copy_Text_TM(&to->TextsF8[i],&from->TextsF8[i]);
    Copy_Text_TM(&to->Text80,&from->Text80);
    for(int i=0;i<3;++i) to->ValuesA0[i]=from->ValuesA0[i];
    for(int i=0;i<4;++i) to->Values178[i]=from->Values178[i];
    to->Flag=from->Flag; Copy_Text_TM(&to->TextC8,&from->TextC8);
    for(int i=0;i<3;++i) to->ValuesE8[i]=from->ValuesE8[i];
    for(int i=4;i<8;++i) to->Values178[i]=from->Values178[i];
    Append_Strings_TM(&to->Names,&from->Names); Append_Strings_TM(&to->Tags,&from->Tags);
}
REIMPL_REPLACE(0x1406b6620, leaf::Copy_Description_Fields_TM);
void Resize_Ambient_Entries_TM(void* self,std::uint32_t capacity,char set_count,char copy_old) {
    audio::Resize_Weather_Audio_Vector(self,0x26,capacity,set_count,copy_old);
}
REIMPL_REPLACE(0x140324460, leaf::Resize_Ambient_Entries_TM);
}

#include "game/mega/mega_file.hpp"
#include "game/core/thread_lock.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include <cstring>
namespace {
struct ArchiveManager { std::uint8_t Pad[0x28]; ThreadLockMutexClass Mutex; };
static_assert(offsetof(ArchiveManager, Mutex)==0x28);
struct MountedArchive { std::uint8_t Pad[0x28]; MegaFileClass Archive; };
static_assert(offsetof(MountedArchive, Archive)==0x28);
struct ReinforcementReward { std::uint8_t Pad[0x50]; game_stl::String Enabled,Faction; };
static_assert(offsetof(ReinforcementReward, Enabled)==0x50);
static_assert(offsetof(ReinforcementReward, Faction)==0x70);
struct ReinforcementPlayer { std::uint8_t Pad[0x4c]; std::uint32_t Id; std::uint8_t Pad50[0x34c]; std::uint8_t Enabled; };
static_assert(offsetof(ReinforcementPlayer, Id)==0x4c);
static_assert(offsetof(ReinforcementPlayer, Enabled)==0x39c);
struct IdObject { std::uint8_t Pad[0x50]; std::int32_t Id; };
static_assert(offsetof(IdObject, Id)==0x50);
struct IdRecord { std::uint8_t Pad[0x38]; std::uint32_t Id; };
static_assert(offsetof(IdRecord, Id)==0x38);
struct IdNode { IdNode* Next; IdNode* Prev; std::int32_t Key; std::uint32_t Pad; game_stl::Vector<std::uint32_t> Values; };
static_assert(offsetof(IdNode, Prev)==8);
static_assert(offsetof(IdNode, Key)==0x10);
static_assert(offsetof(IdNode, Values)==0x18);
struct IdBucket { IdNode* First; IdNode* Last; };
struct IdMap { std::uint8_t Pad00[8]; IdNode* Head; std::uint8_t Pad10[8]; IdBucket* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(IdMap, Head)==8);
static_assert(offsetof(IdMap, Buckets)==0x18);
static_assert(offsetof(IdMap, Mask)==0x30);
struct IdOwner { std::uint8_t Pad[0x78]; IdMap Map; };
static_assert(offsetof(IdOwner, Map)==0x78);
struct IdPair { std::int32_t Key; std::uint32_t Pad; game_stl::Vector<std::uint32_t> Values; };
static_assert(offsetof(IdPair, Values)==8);
}
namespace leaf {
void* Load_Archive_Member_TM(void* self,std::int32_t archive_id,const std::string* name,std::uint32_t* size,std::int32_t* index) {
    *size=0; *index=-1;
    auto* entry=static_cast<MountedArchive*>(Find_Locked_Id_SZ(self,archive_id));
    if(!entry) return nullptr;
    auto* lock=&static_cast<ArchiveManager*>(self)->Mutex;
    if(lock) {
        if(WaitForSingleObject(lock->Mutex,10000)==0) lock->Owner=nullptr;
        else Debug_Printf("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012",lock->Owner?lock->Owner:"Unknown");
    } else lock=reinterpret_cast<ThreadLockMutexClass*>(index);
    auto* archive=&entry->Archive;
    *index=archive->Find_Member(*name);
    void* value=nullptr;
    if(*index!=-1) {
        if(archive->Mode==1) value=archive->Map_Member(*index);
        else if(archive->Mode==0) value=archive->Load_Member(*index);
        if(value) *size=archive->Member_Size(*index);
    }
    if(lock) {
        auto* owner=lock->Owner; lock->Owner=nullptr;
        if(!ReleaseMutex(lock->Mutex)) Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",GetLastError(),"RunDebugBuild",owner);
    }
    return value;
}
REIMPL_REPLACE(0x140217b00, leaf::Load_Archive_Member_TM);
void Set_Loading_Image_TM(const char* name) {
    float color[4]; Copy_Float4(color,static_cast<const float*>(engine::graphics::Palette_Color(1))); color[3]=1.0f;
    game_stl::String image,key;
    game_stl::Construct_Empty(&image); Assign_String_TA(&image,name,std::strlen(name));
    game_stl::Construct_Empty(&key); std::memcpy(key.Buffer,"IDC_IMAGE",9); key.Buffer[9]=0; key.Size=9;
    Set_Gadget_Image_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Story_Summary().Dialog,reinterpret_cast<const std::string*>(&key),reinterpret_cast<const std::string*>(&image),color,2,1);
    game_stl::Tidy(&key); game_stl::Tidy(&image);
    std::memcpy(key.Buffer,"IDC_IMAGE",9); key.Buffer[9]=0; key.Size=9; key.Capacity=15;
    engine::ui::Custom_Image_Action<engine::ui::Show_Custom_Image_Background>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),engine::ui::Story_Summary().Dialog,reinterpret_cast<const std::string*>(&key));
    game_stl::Tidy(&key); tiny::Do_Nothing();
}
REIMPL_REPLACE(0x1401099f0, leaf::Set_Loading_Image_TM);
void Reward_Reinforcements_TM(void* self) {
    auto* reward=static_cast<ReinforcementReward*>(self);
    if(!reward->Enabled.Size) return;
    bool enabled=foundation::Parse_Integer(reward->Enabled.c_str())==0;
    auto apply=[enabled](void* p) {
        auto* player=static_cast<ReinforcementPlayer*>(p); player->Enabled=enabled;
        Story_Log_Printf_NL("STORY REWARD - Reinforcements %s for player id %d\015\012",enabled ? "ENABLED" : "DISABLED",player->Id);
    };
    if(!reward->Faction.Size) {
        const auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
        for(std::int32_t i=0;i<count;++i) {
            auto* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
            if(player) apply(player);
        }
    } else {
        game_stl::String name; game_stl::Construct_Empty(&name); const char* text=reward->Faction.c_str(); Assign_String_TA(&name,text,std::strlen(text));
        void* faction=Find_Named_Element_Entry((&engine::factions::Primary()),&name); game_stl::Tidy(&name);
        void* player=nullptr;
        if(faction) player=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),faction);
        if(player) apply(player);
        else Story_Log_Printf_NL("STORY REWARD ERROR!  Unable to %s reinforcements for player of faction %s\015\012",reimpl::at<const char>(enabled?0x140865e8c:0x140865e98),reward->Faction.c_str());
    }
}
REIMPL_REPLACE(0x14045eca0, leaf::Reward_Reinforcements_TM);
void Add_Object_Record_Id_TM(void* self,void* object,void* record) {
    if(!object || !record) return;
    const auto key=static_cast<IdObject*>(object)->Id;
    const auto value=static_cast<IdRecord*>(record)->Id;
    auto& map=static_cast<IdOwner*>(self)->Map;
    const auto seed=(static_cast<std::uint32_t>(key)^0xdeadbeefu)&0x7fffffffu;
    const auto raw=(seed%0x1f31du)*0x41a7u-(seed/0x1f31du)*0xb14u;
    const auto hash=static_cast<std::int32_t>(raw)<0 ? raw+0x7fffffffu : raw;
    const auto& bucket=map.Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(hash)))&map.Mask];
    auto* node=bucket.Last;
    if(node!=map.Head) {
        while(node->Key>key) { if(node==bucket.First) goto create; node=node->Prev; }
        if(node->Key>=key) {
            if(!node) node=map.Head;
            if(node!=map.Head) { auto& v=node->Values; if(v.Last==v.End) Insert_Dword_Reallocate_TA(&v,v.Last,&value); else *v.Last++=value; return; }
        }
    }
create:
    game_stl::Vector<std::uint32_t> values{};
    Insert_Dword_Reallocate_TA(&values,nullptr,&value);
    IdPair pair; pair.Key=key; pair.Values={};
    if(values.First!=values.Last) {
        auto count=static_cast<std::uint64_t>(values.Last-values.First);
        pair.Values.First=static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(&pair.Values,count));
        pair.Values.End=pair.Values.First+count;
        std::memmove(pair.Values.First,values.First,count*4); pair.Values.Last=pair.Values.End;
    }
    void* result[2]; Insert_Integer_Vector_QO(&map,result,&pair);
    if(pair.Values.First) game_stl::Free_Storage(&pair.Values);
    if(values.First) game_stl::Free_Storage(&values);
}
REIMPL_REPLACE(0x140504c90, leaf::Add_Object_Record_Id_TM);
}

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include <intrin.h>
namespace {
struct EffectCollection { std::uint8_t Pad[0x2a8]; std::uint8_t Map[0x10]; };
static_assert(offsetof(EffectCollection, Map)==0x2a8);
struct EffectTarget { std::uint8_t Pad[0xb8]; EffectCollection* Collection; std::uint8_t PadC0[0x275]; std::uint8_t Kind; };
static_assert(offsetof(EffectTarget, Collection)==0xb8);
static_assert(offsetof(EffectTarget, Kind)==0x335);
struct EffectOwner { std::uint8_t Pad[0x17c]; std::int32_t Key; };
static_assert(offsetof(EffectOwner, Key)==0x17c);
struct EffectRecord { std::uint8_t Prefix[0x10]; leaf_h::RecordKey Key; };
static_assert(sizeof(EffectRecord)==0x30);
static_assert(offsetof(EffectRecord, Key)==0x10);
}
namespace leaf {
bool Remove_Matching_Object_Effects_TM(void* self,void* source,void* target) {
    auto* t=static_cast<EffectTarget*>(target);
    if(!source || !target || t->Kind==0xff || !t->Collection) return false;
    leaf_h::RecordKey temporary;
    auto* key=static_cast<leaf_h::RecordKey*>(Init_Object_Key_From_Name(self,&temporary,source,0));
    auto* values=static_cast<game_stl::Vector<EffectRecord>*>(Tree_Vector_Value_TA(t->Collection->Map,&static_cast<EffectOwner*>(self)->Key));
    std::int32_t removed=0;
    for(auto* it=values->First;it!=values->Last;) {
        if(!leaf_h::Record_Key_Equal(&it->Key,key)) { ++it; continue; }
        for(auto* src=it+1;src!=values->Last;++src) std::memcpy(src-1,src,sizeof(EffectRecord));
        Clear_Object_Key_Record(&values->Last[-1].Key); --values->Last; ++removed;
    }
    Clear_Object_Key_Record(&temporary); Remove_Named_Object_Effect(self,source,target,0);
    return removed>0;
}
REIMPL_REPLACE(0x140703600, leaf::Remove_Matching_Object_Effects_TM);
std::uint32_t Read_Define_List_TM(void*,const char* filename,void* self) {
    return engine::gui::script::Read_Defines(filename,*static_cast<engine::gui::script::Define_List*>(self));
}
REIMPL_REPLACE(0x1401df960, leaf::Read_Define_List_TM);
}

#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
namespace {
void Append_Text_TM(game_stl::String* text,const char* value,std::uint64_t count) {
    if(text->Capacity-text->Size<count) leaf::Grow_String_Append_SW(text,count,0,value,count);
    else {
        auto* data=const_cast<char*>(text->c_str()); auto old=text->Size; text->Size=old+count;
        std::memmove(data+old,value,count); data[old+count]=0;
    }
}

}
namespace leaf {

}

#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
namespace {
struct VideoSettings { std::uint8_t Pad[0x24]; std::int32_t Width,Height,AntiAlias; };
static_assert(offsetof(VideoSettings, Width)==0x24);
static_assert(offsetof(VideoSettings, Height)==0x28);
static_assert(offsetof(VideoSettings, AntiAlias)==0x2c);
game_stl::String Video_Key_TM(std::uintptr_t va,std::uint64_t size,bool preallocated) {
    game_stl::String key;
    if(preallocated) {
        key.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); key.Size=size; key.Capacity=31;
        std::memcpy(key.Pointer,engine::ui::Video_Options_Text(va),size); key.Pointer[size]=0;
    } else { game_stl::Construct_Empty(&key); leaf::Assign_String_TA(&key,engine::ui::Video_Options_Text(va),size); }
    return key;
}
void Video_Float_TM(std::uintptr_t name,std::uint64_t size,float value,bool limit,bool preallocated) {
    auto key=Video_Key_TM(name,size,preallocated);
    auto* manager=engine::ui::Primary_GUI_Field<void,0>(); auto id=engine::ui::Video_Options().Id;
    if(limit) engine::ui::Set_Named_Slider_Steps(manager,id,reinterpret_cast<const std::string*>(&key),value);
    else leaf::Dispatch_Gadget_Float23_BS(manager,id,reinterpret_cast<const std::string*>(&key),value);
    game_stl::Tidy(&key);
}
void Video_Flag_TM(std::uintptr_t name,std::uint8_t flag) {
    auto key=Video_Key_TM(name,17,false);
    leaf::Dispatch_Gadget_Flag22_BS(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,reinterpret_cast<const std::string*>(&key),flag);
    game_stl::Tidy(&key);
}
void Video_Resolution_TM(std::uint32_t selection) {
    auto key=Video_Key_TM(0x140818bf0,19,false);
    statics::Dialog_Control_Action_With<0x1401d1370>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),engine::ui::Video_Options().Id,reinterpret_cast<const std::string*>(&key),static_cast<std::int32_t>(selection));
    game_stl::Tidy(&key);
}
}
namespace leaf {
std::uintptr_t Populate_Video_Options_TM(std::int32_t detail,void* settings,std::uint8_t defaults) {
    auto* mode=static_cast<VideoSettings*>(settings);
    const auto levels=engine::graphics::Multisample_Quality_Levels();
    Video_Float_TM(0x140818ba8,21,static_cast<float>(levels),true,true);
    Video_Float_TM(0x140818ba8,21,levels>1?static_cast<float>(mode->AntiAlias)/static_cast<float>(levels-1):0.0f,false,true);
    const float detail_value=static_cast<float>(detail)/3.0f; // 1408007d8
    Video_Float_TM(0x140818bc0,23,4.0f,true,true); // 1408007e0
    Video_Float_TM(0x140818bc0,23,detail_value,false,true);
    Video_Float_TM(0x140818bd8,16,100.0f,true,true); // 1408007f0
    if(defaults) {
        Video_Float_TM(0x140818bd8,16,(1.0f-0.25f)/(1.75f-0.25f),false,true);
        Apply_Gamma_Slider_CW();
        Video_Flag_TM(0x140818b50,0); Video_Flag_TM(0x140818b68,0);
        Video_Resolution_TM(Closest_Int_Triple_LH(mode->Width,mode->Height,60));
    } else {
        auto key=Video_Key_TM(0x140818bd8,16,false);
        float gamma=player_profile::Gamma();
        gamma=(gamma-0.25f)/(1.75f-0.25f);
        float value=0.0f;
        if(!(0.0f>gamma)) value=1.0f<gamma?1.0f:gamma;
        Dispatch_Gadget_Float23_BS(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,reinterpret_cast<const std::string*>(&key),value); game_stl::Tidy(&key);
        // Each getter runs after constructing its key, matching the original call order.
        key=Video_Key_TM(0x140818b50,17,false);
        auto windowed=leaf::Is_Render_Windowed();
        Dispatch_Gadget_Flag22_BS(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,reinterpret_cast<const std::string*>(&key),windowed); game_stl::Tidy(&key);
        key=Video_Key_TM(0x140818b68,17,false);
        auto vsync=engine::graphics::Vsync_Enabled();
        Dispatch_Gadget_Flag22_BS(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,reinterpret_cast<const std::string*>(&key),vsync); game_stl::Tidy(&key);
        std::int32_t width,height,frequency;
        leaf::Get_Render_Dimensions_LL(reinterpret_cast<std::uint32_t*>(&width),reinterpret_cast<std::uint32_t*>(&height),reinterpret_cast<std::uint32_t*>(&frequency));
        Video_Resolution_TM(Closest_Int_Triple_LH(width,height,frequency));
    }
    const bool windowed=static_cast<bool>(leaf::Is_Render_Windowed());
    const std::uintptr_t names[]={0x140818bd8,0x140818c08,0x140818c20,0x140818c38};
    const std::uint64_t sizes[]={16,22,20,21};
    for(int i=0;i<4;++i) {
        auto key=Video_Key_TM(names[i],sizes[i],false);
        if(windowed) Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,reinterpret_cast<const std::string*>(&key));
        else Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,reinterpret_cast<const std::string*>(&key));
        game_stl::Tidy(&key);
    }
    return Refresh_Cursor_PS(engine::input::Get_Cursor_Manager());
}
REIMPL_REPLACE(0x140129470, leaf::Populate_Video_Options_TM);
}

#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include <xmmintrin.h>
#include <bit>
namespace {
struct ShadowTransform {
    std::uint8_t Pad[0x30]; float Matrix[3][4]; float Inverse[12]; std::uint8_t Pad90[8];
    float Size[2],Angle,Position[3],Opacity; std::uint8_t PadB4[0x14];
    float Extents[3],Center[3]; std::uint8_t PadE0[0x38]; float Corners[4][3];
};
static_assert(offsetof(ShadowTransform,Matrix)==0x30);
static_assert(offsetof(ShadowTransform,Inverse)==0x60);
static_assert(offsetof(ShadowTransform,Size)==0x98);
static_assert(offsetof(ShadowTransform,Angle)==0xa0);
static_assert(offsetof(ShadowTransform,Position)==0xa4);
static_assert(offsetof(ShadowTransform,Opacity)==0xb0);
static_assert(offsetof(ShadowTransform,Extents)==0xc8);
static_assert(offsetof(ShadowTransform,Center)==0xd4);
static_assert(offsetof(ShadowTransform,Corners)==0x118);
float Sse_Min_TM(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Sse_Max_TM(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
bool Unordered_Equal_TM(float a,float b) { return a==b || std::isnan(a) || std::isnan(b); }
struct TradeTarget { std::uint8_t Pad[0x1820]; game_stl::String Name; };
static_assert(offsetof(TradeTarget, Name)==0x1820);
struct TradeNode { TradeNode* Next; TradeNode* Prev; float Value; std::uint32_t Field14,Field18,Pad1c; leaf_h::RecordKey Key; };
static_assert(sizeof(TradeNode)==0x40);
static_assert(offsetof(TradeNode, Prev)==8);
static_assert(offsetof(TradeNode, Value)==0x10);
static_assert(offsetof(TradeNode, Field14)==0x14);
static_assert(offsetof(TradeNode, Field18)==0x18);
static_assert(offsetof(TradeNode, Key)==0x20);
struct TradeCollection { std::uint8_t Pad[0x268]; TradeNode* Head; };
static_assert(offsetof(TradeCollection, Head)==0x268);
struct TradeOwner { void** Vtable; std::uint8_t Pad08[0xb0]; TradeCollection* Collection; };
static_assert(offsetof(TradeOwner, Collection)==0xb8);
struct TradeComponent { std::uint8_t Pad[0x28]; void* Target; };
static_assert(offsetof(TradeComponent, Target)==0x28);
struct TradeSummary { std::uint8_t Pad[0x34]; std::int32_t Income,Modifier,Total,Count; std::uint8_t Pad44[4]; game_stl::String Name; };
static_assert(offsetof(TradeSummary, Income)==0x34);
static_assert(offsetof(TradeSummary, Modifier)==0x38);
static_assert(offsetof(TradeSummary, Total)==0x3c);
static_assert(offsetof(TradeSummary, Count)==0x40);
static_assert(offsetof(TradeSummary, Name)==0x48);
}
namespace leaf {
void Update_Terrain_Shadow_Transform_TM(void* self,const float* position,float angle,const float* size,float opacity) {static_cast<engine::graphics::Terrain_Shadow_Blob*>(self)->Set_Transform(position,angle,size,opacity);}
// Native implementation registered by terrain_shadow.cpp.
void Collect_Trade_Route_Summary_TM(void* self,void* output) {
    auto* owner=static_cast<TradeOwner*>(self); auto* summary=static_cast<TradeSummary*>(output);
    auto* collection=owner->Collection;
    // signature from call site 14010a910: rcx=self, edx=3; returned rax is the component.
    using Component=TradeComponent*(*)(void*,std::uint32_t);
    auto* component=reinterpret_cast<Component>(owner->Vtable[2])(self,3);
    float amount=reimpl::original<float(*)(void*,void*)>(0x1403f8a60)(component,component->Target);
    summary->Income=Round_Float_To_Int(amount);
    summary->Modifier=Round_Float_To_Int(Aggregate_Trade_Route_Modifiers_SZ(component,component->Target,nullptr,0));
    summary->Count=0;
    auto* head=static_cast<TradeNode*>(game_stl::Game_New(0x40)); head->Next=head; head->Prev=head;
    std::uint64_t count=0;
    for(auto* src=collection->Head->Next;src!=collection->Head;src=src->Next) {
        if(count==0x3ffffffffffffff) reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0));
        auto* node=static_cast<TradeNode*>(game_stl::Game_New(0x40)); node->Value=src->Value; node->Field14=src->Field14; node->Field18=src->Field18;
        Copy_Object_Key_Record_Entry(&node->Key,&src->Key);
        auto* last=head->Prev; ++count; node->Next=head; node->Prev=last; head->Prev=node; last->Next=node;
    }
    summary->Total=0;
    for(auto* node=head->Next;node!=head;node=node->Next) {
        if(!Unordered_Equal_TM(node->Value,0.0f) && node->Key.Ptr_8 && leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(node->Key.Ptr_8),0x5f,-1)) {
            summary->Total+=Round_Float_To_Int(node->Value); ++summary->Count;
            if(summary->Count==1) {
                game_stl::String name; Copy_String_Construct(&name,&reinterpret_cast<TradeTarget*>(node->Key.Ptr_8)->Name);
                Copy_Text_TM(&summary->Name,&name); game_stl::Tidy(&name);
            }
        }
    }
    head->Prev->Next=nullptr;
    for(auto* node=head->Next;node;) { auto* next=node->Next; Clear_Object_Key_Record(&node->Key); game_stl::Game_Delete(node,0x40); node=next; }
    game_stl::Game_Delete(head,0x40);
}
REIMPL_REPLACE(0x14010a8e0, leaf::Collect_Trade_Route_Summary_TM);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
namespace {
struct StoryFields {
    std::uint8_t Pad[0x3c]; std::uint32_t Value3c; std::uint8_t Pad40[0xc]; std::uint8_t Flag4c,Flag4d,Pad4e,Flag4f;
    game_stl::String Texts[16]; std::uint8_t Pad250[0x70]; game_stl::Vector<game_stl::WString> Wide;
    std::uint8_t Pad2d8[0x2c]; std::uint32_t Value304; std::uint8_t Pad308[0x58]; std::uint32_t Value360,Value364;
    std::uint8_t Pad368[4]; std::uint8_t Flag36c; std::uint8_t Pad36d[3]; game_stl::String Text370;
};
static_assert(offsetof(StoryFields,Value3c)==0x3c);
static_assert(offsetof(StoryFields,Flag4c)==0x4c);
static_assert(offsetof(StoryFields,Flag4d)==0x4d);
static_assert(offsetof(StoryFields,Flag4f)==0x4f);
static_assert(offsetof(StoryFields,Texts)==0x50);
static_assert(offsetof(StoryFields,Wide)==0x2c0);
static_assert(offsetof(StoryFields,Value304)==0x304);
static_assert(offsetof(StoryFields,Value360)==0x360);
static_assert(offsetof(StoryFields,Value364)==0x364);
static_assert(offsetof(StoryFields,Flag36c)==0x36c);
static_assert(offsetof(StoryFields,Text370)==0x370);
void Copy_Wide_Construct_TM(game_stl::WString* to,const game_stl::WString* from) {
    to->Pointer=nullptr; to->Size=0; to->Capacity=0;
    auto* text=from->c_str(); const auto count=from->Size; std::uint64_t capacity;
    if(count<8) { std::memcpy(to->Buffer,text,16); capacity=7; }
    else {
        capacity=count|7; if(capacity>0x7ffffffffffffffe) capacity=0x7ffffffffffffffe;
        to->Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(to,capacity+1));
        std::memmove(to->Pointer,text,count*2+2);
    }
    to->Size=count; to->Capacity=capacity;
}
// MultiLinkedListClass<GameObjectClass>, vtable written at 14073b770.
struct MultiObjectList {
    void* Vtable; void* Head; void* Links; void* Last; void* Count;
    void* Unknown28; std::uint32_t Unknown30,Enabled,Sentinel; std::uint32_t Pad3c; void* Unknown40;
};
static_assert(sizeof(MultiObjectList)==0x48);
static_assert(offsetof(MultiObjectList, Head)==8);
static_assert(offsetof(MultiObjectList, Links)==0x10);
static_assert(offsetof(MultiObjectList, Last)==0x18);
static_assert(offsetof(MultiObjectList, Count)==0x20);
static_assert(offsetof(MultiObjectList, Unknown28)==0x28);
static_assert(offsetof(MultiObjectList, Unknown30)==0x30);
static_assert(offsetof(MultiObjectList, Enabled)==0x34);
static_assert(offsetof(MultiObjectList, Sentinel)==0x38);
static_assert(offsetof(MultiObjectList, Unknown40)==0x40);
struct MultiReferenceOwner { std::uint8_t Pad[0x30]; std::uint8_t Identity[0x10]; MultiObjectList* List; };
static_assert(offsetof(MultiReferenceOwner, Identity)==0x30);
static_assert(offsetof(MultiReferenceOwner, List)==0x40);
struct MultiFixup { game_stl::Vector<std::uint64_t> Objects; MultiObjectList* List; };
static_assert(offsetof(MultiFixup, List)==0x18);
}
namespace leaf {
std::uint32_t Load_Story_Event_Fields_TM(void* self,void* input) {
    auto* s=static_cast<StoryFields*>(self); auto* reader=static_cast<ChunkReaderClass*>(input); std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        auto id=reader->Cur_Chunk_Id();
        if(id==0x19) {
            auto* end=s->Wide.Last;
            for(auto* it=s->Wide.First;it!=end;++it) Tidy_WString_Member_Entry(it);
            s->Wide.Last=s->Wide.First;
            std::int32_t index=0; std::uint64_t identity=0; game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
            std::uint8_t ok=1;
            // Jump table decoded from 14045c188 (byte selector) and 14045c15c (RVA targets).
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0x13: reader->Read(&s->Flag4c,1,nullptr); break;
                case 0x14: reader->Read(&s->Flag4d,1,nullptr); break;
                case 0x1b: { std::uint64_t saved=0; ok&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr)); foundation::register_saved_identity(saved,reinterpret_cast<std::uintptr_t>(self)); break; }
                case 0x20:
                    ok&=static_cast<std::uint8_t>(reader->Read_WString(reinterpret_cast<std::wstring*>(&text),nullptr));
                    if(s->Wide.Last==s->Wide.End) Insert_Wide_String_TC(&s->Wide,s->Wide.Last,&text);
                    else { Copy_Wide_Construct_TM(s->Wide.Last,&text); ++s->Wide.Last; }
                    break;
                case 0x21: reader->Read(&identity,8,nullptr); break;
                case 0x22: ok&=static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&s->Texts[index]),nullptr)); ++index; break;
                case 0x23: reader->Read(&s->Value3c,4,nullptr); break;
                case 0x24: reader->Read_String(reinterpret_cast<std::string*>(&s->Texts[15]),nullptr); break;
                case 0x2d: reader->Read(&s->Value304,4,nullptr); break;
                case 0x38: reader->Read(&s->Flag4f,1,nullptr); break;
                }
                reader->Close_Micro_Chunk();
            }
            if(identity) foundation::register_saved_identity(identity,reinterpret_cast<std::uintptr_t>(&s->Wide));
            game_stl::Tidy(&text); result&=ok;
        } else if(id==0x1a) {
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0x17: reader->Read(&s->Value360,4,nullptr); break;
                case 0x18: reader->Read(&s->Flag36c,1,nullptr); break;
                case 0x2a: reader->Read(&s->Value364,4,nullptr); break;
                case 0x30: reader->Read_String(reinterpret_cast<std::string*>(&s->Text370),nullptr); break;
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x14045bd80, leaf::Load_Story_Event_Fields_TM);
std::uint8_t Load_Multi_Object_References_TM(void* self,void* context,void* input) {
    auto* owner=static_cast<MultiReferenceOwner*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: result&=static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self,context,reader)); break;
        case 1:
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==2) {
                    std::uint64_t saved=0; result&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,self?reinterpret_cast<std::uintptr_t>(owner->Identity):0);
                } else result=0;
                reader->Close_Micro_Chunk();
            }
            break;
        case 3: {
            std::int32_t count=0,index=0; MultiFixup* fixup=nullptr; std::uint8_t ok=1;
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 5: {
                    std::uint64_t saved=0; ok&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(fixup->Objects.First+index),saved,0,0); ++index; break;
                }
                case 6: {
                    ok&=static_cast<std::uint8_t>(reader->Read(&count,4,nullptr));
                    if(!owner->List) {
                        // Use the same owned list as a newly created tactical build status.
                        owner->List=static_cast<MultiObjectList*>(engine::modes::New_Perception_List(
                            engine::modes::Perception_List_Kind::Objects));
                    } else {
                        while(statics::List_First_Or_Null<0x8,0x18>(reinterpret_cast<std::uint8_t*>(owner->List))) {
                            void* out[2]; Take_First_Membership(owner->List,out);
                        }
                    }
                    fixup=static_cast<MultiFixup*>(game_stl::Game_New(0x20));
                    if(fixup) { fixup->List=nullptr; fixup->Objects={}; }
                    fixup->List=owner->List;
                    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x1404f97d0)),fixup);
                    const auto size=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
                    const auto previous=fixup->Objects.size();
                    if(size<previous) fixup->Objects.Last=fixup->Objects.First+size;
                    else if(size>previous) {
                        if(size<=fixup->Objects.capacity()) {
                            std::memset(fixup->Objects.Last,0,(size-previous)*8); fixup->Objects.Last+=size-previous;
                        } else Grow_Qwords_Zero_TA(fixup,size);
                    }
                    break;
                }
                }
                reader->Close_Micro_Chunk();
            }
            result&=ok; break;
        }
        default: result=0; break;
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x14073b650, leaf::Load_Multi_Object_References_TM);
}

#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
namespace {
// Original names unknown; pointer chains and flags from 140726410.
struct TeamFlags { std::uint8_t Pad[0x13]; std::uint8_t Ground; std::uint8_t Pad14[10]; std::uint8_t Space; std::uint8_t Pad1f[14]; std::uint8_t Excluded; };
static_assert(offsetof(TeamFlags,Ground)==0x13);
static_assert(offsetof(TeamFlags,Space)==0x1e);
static_assert(offsetof(TeamFlags,Excluded)==0x2d);
struct TeamRecord { std::uint8_t Pad[0x10]; void* Object; };
static_assert(offsetof(TeamRecord,Object)==0x10);
struct TeamLink68 { std::uint8_t Pad[0x68]; void* Value; };
static_assert(offsetof(TeamLink68,Value)==0x68);
struct TeamLink28 { std::uint8_t Pad[0x28]; TeamLink68* Link; };
static_assert(offsetof(TeamLink28,Link)==0x28);
struct TeamLeaf08 { std::uint8_t Pad[8]; TeamRecord* Value; };
static_assert(offsetof(TeamLeaf08,Value)==8);
struct TeamLink40 { std::uint8_t Pad[0x40]; TeamLeaf08* Link; };
static_assert(offsetof(TeamLink40,Link)==0x40);
struct TeamLink38 { std::uint8_t Pad[0x38]; TeamLink40* Link; };
static_assert(offsetof(TeamLink38,Link)==0x38);
struct TeamLink50 { std::uint8_t Pad[0x50]; TeamLink38* Link; };
static_assert(offsetof(TeamLink50,Link)==0x50);
struct TeamLink28b { std::uint8_t Pad[0x28]; TeamLink50* Link; };
static_assert(offsetof(TeamLink28b,Link)==0x28);
struct TeamLink90 { std::uint8_t Pad[0x90]; TeamLink28b* Link; };
static_assert(offsetof(TeamLink90,Link)==0x90);
struct ProductionTeams { std::uint8_t Pad[0x20]; TeamLink90* Context; TeamLink28* Owner; std::uint8_t Pad30[0x168]; std::int32_t Mode; };
static_assert(offsetof(ProductionTeams,Context)==0x20);
static_assert(offsetof(ProductionTeams,Owner)==0x28);
static_assert(offsetof(ProductionTeams,Mode)==0x198);
struct TeamTriple { void* First; void* Object; void* Third; };
static_assert(sizeof(TeamTriple)==0x18);
struct TargetPosition { std::uint8_t Pad[0x28]; float Position[3]; };
static_assert(offsetof(TargetPosition,Position)==0x28);
struct PositionObject { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x84]; TargetPosition* Target; };
static_assert(offsetof(PositionObject,Position)==0x78);
static_assert(offsetof(PositionObject,Target)==0x108);
struct PositionOwner { std::uint8_t Pad[0x28]; PositionObject* Object; };
static_assert(offsetof(PositionOwner,Object)==0x28);
struct PathType { std::uint8_t Pad[0x1688]; std::int32_t Mask; };
static_assert(offsetof(PathType,Mask)==0x1688);
bool Check_Position_TM(void* finder,const float* from,const float* to,std::int32_t mask,float* distance) {
    return reimpl::original<bool(*)(void*,const float*,const float*,std::int32_t,float*)>(0x1405a4c10)(finder,from,to,mask,distance);
}
}
namespace leaf {
void Populate_Production_Teams_TM(void*,void* object) {
    auto* s=static_cast<ProductionTeams*>(object);
    auto* ground=engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag526); auto* space=engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag527);
    if(!*ground && !*space) return;
    auto* exclude=s->Context->Link->Link->Link->Link;
    auto* teams=engine::ai::Selection_Cache_Buffer<game_stl::Vector<TeamRecord*>>(engine::ai::Selection_Buffer::Candidates);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(teams->size());++i) {
        auto* record=teams->First[i]; if(record==exclude->Link->Value) continue;
        auto* type=Resolve_Object_Type_BX(record->Object);
        auto* flags=static_cast<TeamFlags*>(Resolve_Target_Or_Self_Entry(type));
        if(!flags) continue;
        if(!flags->Ground && !flags->Space && !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(flags),0x37,1)) continue;
        if(!*ground && flags->Ground) continue;
        if(!*space && (flags->Space || !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(flags),0x37,1))) continue;
        Register_Goal_Type_TJ(s,type);
    }
    auto* triples=engine::ai::Selection_Cache_Buffer<game_stl::Vector<TeamTriple>>(engine::ai::Selection_Buffer::ProductionRecords);
    for(std::uint32_t i=0;i<triples->size();++i) {
        auto* type=triples->First[i].Object;
        if(type) { auto* flags=static_cast<TeamFlags*>(Resolve_Target_Or_Self_Entry(type)); if(flags && !flags->Excluded && flags->Ground) Register_Goal_Type_TJ(s,type); }
    }
    if(!*ground) return;
    const auto add=[&](const char* name) { auto* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name); if(List_Contains_Pointer(type,s->Owner->Link->Value)) Register_Goal_Type_TJ(s,type); };
    if(s->Mode!=2) { add("Field_Com_Rebel_Team"); add("Field_Com_Empire_Team"); }
    if(s->Mode!=1) { add("Fleet_Com_Rebel_Team"); add("Fleet_Com_Empire_Team"); }
}
REIMPL_REPLACE(0x140726410, leaf::Populate_Production_Teams_TM);
void Adjust_Target_Position_TM(void* self,const float* origin) {
    auto* s=static_cast<PositionOwner*>(self); auto* target=s->Object->Target;
    auto* mode=*engine::modes::Manager_Field<void***,0x38>(); std::int32_t value;
    // signature from call site 1404f48d3: rcx=mode; rdx=entry origin remains defined; eax is read.
    if(mode) value=reinterpret_cast<std::int32_t(*)(void*,const float*)>((*mode)[0xe0/8])(mode,origin);
    else value=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(value!=1) return;
    auto* position=target->Position;
    auto* type=static_cast<PathType*>(GameObject_Get_Effective_Type_OV(s->Object));
    auto* finder=reimpl::original<void*(*)()>(0x1403b7cb0)();
    float distance[2];
    bool valid=Check_Position_TM(finder,origin,position,type->Mask,distance);
    float x=position[0]-origin[0],y=position[1]-origin[1],z=position[2]-origin[2];
    float length=foundation::Square_Root((x*x+y*y)+z*z);
    if(length>0.0f) { float inv=1.0f/length; x*=inv; y*=inv; z*=inv; }
    if(!valid) { float a=x*distance[0]+origin[0],b=y*distance[0]+origin[1],c=z*distance[0]+origin[2]; position[2]=c; position[1]=b; position[0]=a; }
    type=static_cast<PathType*>(GameObject_Get_Effective_Type_OV(s->Object));
    auto* object=s->Object;
    finder=reimpl::original<void*(*)()>(0x1403b7cb0)();
    valid=Check_Position_TM(finder,object->Position,position,type->Mask,distance);
    float traveled=0.0f;
    while(!valid && length>traveled) {
        position[0]-=x*30.0f; position[1]-=y*30.0f; position[2]-=z*30.0f;
        auto* singleton=engine::modes::Land_Pathfinder();
        traveled+=30.0f; finder=singleton;
        type=static_cast<PathType*>(GameObject_Get_Effective_Type_OV(s->Object));
        valid=Check_Position_TM(finder,s->Object->Position,position,type->Mask,distance);
    }
}
REIMPL_REPLACE(0x1404f48a0, leaf::Adjust_Target_Position_TM);
}

#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
namespace {
// Texture request fields from 140198ec0; original class name unknown.
struct TextureRequest { void** Vtable; std::uint8_t Pad08[0x18]; game_stl::String Name; std::uint8_t Pad40[8]; game_stl::String Tga; std::uint8_t Pad68[0x10]; void*** Resource; };
static_assert(offsetof(TextureRequest,Name)==0x20);
static_assert(offsetof(TextureRequest,Tga)==0x48);
static_assert(offsetof(TextureRequest,Resource)==0x78);
}
namespace leaf {
// Sole caller 14013ded7 discards rax; queued helper 14013cad0 is void.
}

#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
namespace {
struct LineEffect { void* Line; void* Scene; void* Model; std::uint8_t Attached; std::uint8_t Pad19[7]; };
static_assert(sizeof(LineEffect)==0x20);
static_assert(offsetof(LineEffect,Line)==0);
static_assert(offsetof(LineEffect,Scene)==8);
static_assert(offsetof(LineEffect,Model)==0x10);
static_assert(offsetof(LineEffect,Attached)==0x18);
struct LineMode { void** Vtable; std::uint8_t Pad08[0x330]; void* Terrain; };
static_assert(offsetof(LineMode,Terrain)==0x338);
struct GalaxyData { std::uint8_t Pad[0x360]; LineEffect* Line; void* Template; };
static_assert(offsetof(GalaxyData,Line)==0x360);
static_assert(offsetof(GalaxyData,Template)==0x368);
struct GalaxyObject { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x7c]; GalaxyData* Data; std::uint8_t Pad108[0x198]; void* Model; };
static_assert(offsetof(GalaxyObject,Position)==0x78);
static_assert(offsetof(GalaxyObject,Data)==0x100);
static_assert(offsetof(GalaxyObject,Model)==0x2a0);
struct GalaxyStyle { std::uint8_t Pad[0x18c]; float Color[4]; std::uint8_t Pad19c[4]; game_stl::String Bone; std::int32_t Value; float Width; game_stl::String Texture,Template; };
static_assert(offsetof(GalaxyStyle,Color)==0x18c);
static_assert(offsetof(GalaxyStyle,Bone)==0x1a0);
static_assert(offsetof(GalaxyStyle,Value)==0x1c0);
static_assert(offsetof(GalaxyStyle,Width)==0x1c4);
static_assert(offsetof(GalaxyStyle,Texture)==0x1c8);
static_assert(offsetof(GalaxyStyle,Template)==0x1e8);
template<class F> F Line_Slot_TM(void* object,std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
LineEffect* New_Line_Effect_TM() {
    auto* effect=static_cast<LineEffect*>(game_stl::Game_New(0x20));
    if(effect) {
        effect->Line=nullptr; effect->Model=nullptr; effect->Attached=0; effect->Scene=nullptr;
        auto* storage=game_stl::Game_New(0x990); auto* line=storage?leaf::Construct_Line_Sub_NB(storage,0):nullptr;
        if(effect->Line!=line) {
            // signature from call sites 14040fee8 / 1407183e1: slot 1, only rcx defined after construction.
            if(effect->Line) Line_Slot_TM<void(*)(void*)>(effect->Line,1)(effect->Line);
            effect->Line=line;
            // signature from call sites 14040fef9 / 1407183f2: slot 0, rcx=line, no other defined arguments.
            if(line) Line_Slot_TM<void(*)(void*)>(line,0)(line);
        }
    }
    return effect;
}
void Update_Line_Effect_TM(LineEffect* effect,void* scene,const float* from,const float* to,const char* texture,const float* color,float width,const char* alternate) {
    auto* old=effect->Scene;
    // signature from call sites 14040ff39 / 1407185ed: slot 6, rcx=old scene, rdx=model.
    if(old && old!=scene && effect->Model) Line_Slot_TM<void(*)(void*,void*)>(old,6)(old,effect->Model);
    effect->Scene=scene;
    if(leaf::Create_Line_SI(effect->Line,from,to,texture,color,width,alternate,1) && (!effect->Attached || old!=effect->Scene)) {
        effect->Attached=1;
        auto* storage=game_stl::Game_New(0x150); auto* model=storage?leaf::ModelClass_Construct_RO(storage):nullptr;
        if(effect->Model!=model) {
            // signature from call sites 14040ffba / 140718669: slot 1, only rcx=old model defined.
            if(effect->Model) Line_Slot_TM<void(*)(void*)>(effect->Model,1)(effect->Model);
            effect->Model=model;
            // signature from call sites 14040ffcc / 14071867b: slot 0, only rcx=new model defined.
            if(model) Line_Slot_TM<void(*)(void*)>(model,0)(model);
        }
        engine::graphics::Set_Model_Renderable(effect->Model,nullptr);
        engine::graphics::Set_Model_Renderable(effect->Model,effect->Line);
        // signature from call sites 14040fff0 / 14071869f: slot 5, rcx=scene, rdx=model.
        Line_Slot_TM<void(*)(void*,void*)>(effect->Scene,5)(effect->Scene,effect->Model);
    }
}
}
namespace leaf {
void Create_Terrain_Line_Effects_TM(const float* from,const float* to,const float* color,void* output) {
    auto* mode=*engine::modes::Manager_Field<LineMode*,0x38>();
    // signature from call site 14040fc81: rcx=mode, entry rdx=to, r8=color, r9=output remain defined; eax read.
    if(Line_Slot_TM<std::int32_t(*)(void*,const float*,const float*,void*)>(mode,28)(mode,to,color,output)!=1) return;
    auto* terrain=mode->Terrain; if(!terrain) return;
    // signature from call site 14040fcc7: rcx=mode only; rax is the returned scene.
    auto* scene=Line_Slot_TM<void*(*)(void*)>(mode,32)(mode);
    float direction[3]={to[0]-from[0],to[1]-from[1],to[2]-from[2]}; Normalize_Vector3_Fast_BP(direction);
    float x=from[0]-to[0],y=from[1]-to[1],z=from[2]-to[2];
    float length=foundation::Square_Root((x*x+y*y)+z*z);
    float distance=0.0f,rgba[4]; Copy_Float4(rgba,color);
    while(length>distance) {
        float start[3]={direction[0]*distance+from[0],direction[1]*distance+from[1],direction[2]*distance+from[2]};
        float next=distance+20.0f; next=next<length?next:length; // minss chooses its second operand for unordered inputs.
        float end[3]={direction[0]*next+from[0],direction[1]*next+from[1],direction[2]*next+from[2]};
        start[2]=Terrain_Bilinear_Height_CE(terrain,start[0],start[1])+1.0f;
        end[2]=Terrain_Bilinear_Height_CE(terrain,end[0],end[1])+1.0f;
        auto* effect=New_Line_Effect_TM();
        auto* texture=engine::config::Game_Constants_Field<game_stl::String,0x70>();
        Update_Line_Effect_TM(effect,scene,start,end,texture->c_str(),rgba,2.0f,nullptr);
        auto* list=static_cast<game_stl::Vector<LineEffect*>*>(output);
        if(list->Last==list->End) Insert_Qword_Vector_TB(list,list->Last,reinterpret_cast<const std::uint64_t*>(&effect)); else *list->Last++=effect;
        distance=next;
    }

}
REIMPL_REPLACE(0x14040fc50, leaf::Create_Terrain_Line_Effects_TM);
void Update_Galaxy_Connection_TM(void* self,void* source,void* target) {
    auto* style=static_cast<GalaxyStyle*>(self); auto* object=static_cast<GalaxyObject*>(source); auto* data=object->Data;
    auto* mode=*engine::modes::Manager_Field<LineMode*,0x38>();
    if(!data || !mode) return;
    // signature from call site 140718319: rcx=mode, entry rdx=source and r8=target remain defined; rax read.
    auto* scene=Line_Slot_TM<void*(*)(void*,void*,void*)>(mode,32)(mode,source,target); if(!scene) return;
    float color[4]; Float4_Set_One(color); std::memcpy(color,style->Color,16);
    const auto value=style->Value; const auto width=style->Width;
    auto* effect=data->Line;
    if(!effect) {
        effect=New_Line_Effect_TM(); data->Line=effect;
        float dim[4]; Scale_And_Clamp_Color_BV(color,dim,0.7f);
        // Constants at 1408a5e78/7c/80, 140819920, 140819104.
        if(effect->Line) {
            float size[2]={3.5f,3.5f}; Append_Line_Segment_SX(effect->Line,-0.45f,50.0f,size,dim);
            if(effect->Line) { size[0]=3.5f; size[1]=3.5f; Append_Line_Segment_SX(effect->Line,-0.7f,50.0f,size,dim);
                if(effect->Line) { size[0]=3.5f; size[1]=3.5f; Append_Line_Segment_SX(effect->Line,-0.5f,50.0f,size,dim);
                    if(effect->Line) { size[0]=3.5f; size[1]=3.5f; Append_Line_Segment_SX(effect->Line,-0.89f,50.0f,size,dim);
                        if(effect->Line) reimpl::original<void(*)(void*,std::int32_t)>(0x14037e910)(effect->Line,value);
                    }
                }
            }
        }
         effect=data->Line;
    }
    float from[3]; std::memcpy(from,object->Position,12);
    if(object->Model) {
        auto* hierarchy=game::Get_Hierarchy_Model(object->Model);
        if(hierarchy) { auto index=Find_Owner_String_Index_RW(hierarchy,style->Bone.c_str()); float matrix[12];
            if(index>=0 && alHModel_Copy_Matrix_NF(hierarchy,index,matrix)) { from[0]=matrix[3]; from[1]=matrix[7]; from[2]=matrix[11]; }
        }
    }
    float to[3]; gameobject::Get_Position_With_Type_Offset(static_cast<GameObjectClass*>(target),to);
    if(effect) Update_Line_Effect_TM(effect,scene,from,to,style->Texture.c_str(),color,width,"w_galaxy_dot.tga");
    if(!data->Template) {
        float first[3],second[3]; std::memcpy(first,from,12); std::memcpy(second,to,12);
        auto* spawned=Spawn_Template_SV(&engine::graphics::Lightning_Templates(),first,second,&style->Template,0);
        if(spawned) {
            // signature from call site 14071871c: rcx=scene; rdx is vtable scratch; rax read.
            auto* container=Line_Slot_TM<void*(*)(void*)>(scene,15)(scene);
            // signature from call site 14071872d: rcx=container, rdx=spawned; r8 is vtable scratch.
            if(container) Line_Slot_TM<void(*)(void*,void*)>(container,21)(container,spawned);
            data->Template=spawned;
        }
    } else { float first[3],second[3]; std::memcpy(first,from,12); std::memcpy(second,to,12); Set_Corners_And_Notify_Children(data->Template,first,second); }

}
REIMPL_REPLACE(0x1407182d0, leaf::Update_Galaxy_Connection_TM);
}

#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
namespace {
// Graph nodes/adjacency and parallel component vectors, original names unknown.
struct ComponentNode { std::uint32_t RequiredMask; std::uint8_t Pad04[0x10]; std::uint8_t Visited; std::uint8_t Pad15[3]; };
static_assert(sizeof(ComponentNode)==0x18);
static_assert(offsetof(ComponentNode,RequiredMask)==0);
static_assert(offsetof(ComponentNode,Visited)==0x14);
struct ComponentGraph { std::uint8_t Pad[0x10]; ComponentNode* Nodes; std::uint32_t Count; std::uint8_t Pad1c[4]; std::uint32_t** Adjacency; };
static_assert(offsetof(ComponentGraph,Nodes)==0x10);
static_assert(offsetof(ComponentGraph,Count)==0x18);
static_assert(offsetof(ComponentGraph,Adjacency)==0x20);
struct MaskListNode { MaskListNode* Next; void* Previous; std::uint32_t Key; };
static_assert(offsetof(MaskListNode,Next)==0);
static_assert(offsetof(MaskListNode,Key)==0x10);
struct MaskRegistry { std::uint8_t Pad[0x10]; MaskListNode* Head; };
static_assert(offsetof(MaskRegistry,Head)==0x10);
struct ComponentOwner { std::uint8_t Pad[0x48]; game_stl::Vector<ComponentGraph*> Graphs; game_stl::Vector<game_stl::Vector<std::uint32_t>*> Components; };
static_assert(offsetof(ComponentOwner,Graphs)==0x48);
static_assert(offsetof(ComponentOwner,Components)==0x60);
struct ComponentDeque { void** Proxy; std::uint32_t** Map; std::uint64_t MapSize,Offset,Size; };
static_assert(offsetof(ComponentDeque,Proxy)==0);
static_assert(offsetof(ComponentDeque,Map)==8);
static_assert(offsetof(ComponentDeque,MapSize)==0x10);
static_assert(offsetof(ComponentDeque,Offset)==0x18);
static_assert(offsetof(ComponentDeque,Size)==0x20);
void Push_Component_TM(ComponentDeque* q,std::uint32_t node) {
    if(((q->Offset+q->Size)&3)==0 && q->MapSize<=((q->Size+4)>>2)) leaf::Grow_Deque_Map_SJ(q,1);
    q->Offset&=q->MapSize*4-1;
    auto position=q->Size+q->Offset; auto index=(q->MapSize-1)&(position>>2);
    if(!q->Map[index]) q->Map[index]=static_cast<std::uint32_t*>(game_stl::Game_New(0x10));
    q->Map[index][position&3]=node; ++q->Size;
}
}
namespace leaf {
void Build_Graph_Components_TM(void* self) {
    auto* s=static_cast<ComponentOwner*>(self);
    game_stl::Vector<std::uint32_t> keys{};
    auto* registry=static_cast<MaskRegistry*>(foundation::Movement_Class_Enum_Slot());
    for(auto* node=registry->Head->Next;node!=registry->Head;node=node->Next) {
        if(keys.Last==keys.End) Insert_Dword_SW(&keys,keys.Last,&node->Key); else *keys.Last++=node->Key;
    }
    const auto masks=keys.size();
    for(std::uint32_t graphIndex=0;graphIndex<s->Graphs.size();++graphIndex) {
        auto* graph=s->Graphs.First[graphIndex];
        for(std::uint32_t maskIndex=0;maskIndex<masks;++maskIndex) {
            void* movement_instance=foundation::Get_Movement_Class_Manager();auto** manager=&movement_instance;
            auto mask=Find_I32_Value_By_Key_JL(*manager,maskIndex);
            auto* components=&s->Components.First[graphIndex][maskIndex];
            auto size=static_cast<std::uint64_t>(graph->Count);
            if(size<components->size()) components->Last=components->First+size;
            else if(size>components->size()) {
                if(size<=components->capacity()) { std::memset(components->Last,0,(size-components->size())*4); components->Last=components->First+size; }
                else Grow_Zero_Dword_Vector_TB(components,size);
            }
            for(std::uint32_t i=0;i<graph->Count;++i) graph->Nodes[i].Visited=0;
            std::uint32_t component=1;
            for(std::uint32_t i=0;i<graph->Count;++i) {
                auto* node=&graph->Nodes[i]; if(node->Visited) continue; node->Visited=1;
                if((node->RequiredMask&mask)!=node->RequiredMask) { components->First[i]=0; continue; }
                components->First[i]=component;
                ComponentDeque queue{}; queue.Proxy=static_cast<void**>(game_stl::Game_New(0x10)); queue.Proxy[1]=nullptr; queue.Proxy[0]=&queue;
                Push_Component_TM(&queue,i);
                while(queue.Size) {
                    auto position=queue.Offset+queue.Size-1;
                    auto current=queue.Map[(position>>2)&(queue.MapSize-1)][position&3];
                    if(--queue.Size==0) queue.Offset=0;
                    auto* adjacency=graph->Adjacency[current]; auto count=*adjacency++;
                    for(std::uint32_t j=0;j<count;++j) {
                        auto neighbor=*adjacency++; auto* next=&graph->Nodes[neighbor];
                        if(!next->Visited && (next->RequiredMask&mask)==next->RequiredMask) {
                            next->Visited=1; components->First[neighbor]=component; Push_Component_TM(&queue,neighbor);
                        }
                    }
                }
                ++component;
                for(auto n=queue.MapSize;n;--n) if(queue.Map[n-1]) game_stl::Game_Delete(queue.Map[n-1],0x10);
                if(queue.Map) game_stl::Deallocate_Bytes(queue.Map,queue.MapSize*8);
                auto* proxy=queue.Proxy; queue.Proxy=nullptr; queue.Map=nullptr; queue.MapSize=0; game_stl::Game_Delete(proxy,0x10);
            }
        }
    }
    game_stl::Free_Storage(&keys);
}
REIMPL_REPLACE(0x14050da90, leaf::Build_Graph_Components_TM);
}

#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
namespace {
struct OverlayRecord {
    void* Font; void* Text; float Position[3]; std::uint32_t Style[9]; float Scale; std::uint32_t Other; std::int32_t Frame; std::uint8_t Flag; std::uint8_t Padding[3];
};
static_assert(sizeof(OverlayRecord)==0x50);
static_assert(offsetof(OverlayRecord,Font)==0);
static_assert(offsetof(OverlayRecord,Text)==8);
static_assert(offsetof(OverlayRecord,Position)==0x10);
static_assert(offsetof(OverlayRecord,Style)==0x1c);
static_assert(offsetof(OverlayRecord,Scale)==0x40);
static_assert(offsetof(OverlayRecord,Other)==0x44);
static_assert(offsetof(OverlayRecord,Frame)==0x48);
static_assert(offsetof(OverlayRecord,Flag)==0x4c);
struct OverlayParent { std::uint8_t Pad[0x39c]; float BlinkPeriod; std::uint8_t Pad3a0[0x41]; std::uint8_t Flags1,Flags2,Flags3,Pad3e4; std::int8_t Flags5; };
static_assert(offsetof(OverlayParent,BlinkPeriod)==0x39c);
static_assert(offsetof(OverlayParent,Flags1)==0x3e1);
static_assert(offsetof(OverlayParent,Flags2)==0x3e2);
static_assert(offsetof(OverlayParent,Flags3)==0x3e3);
static_assert(offsetof(OverlayParent,Flags5)==0x3e5);
struct OverlayAttachment { std::uint8_t Pad[0xc8]; void* Model; };
static_assert(offsetof(OverlayAttachment,Model)==0xc8);
// TextButtonComponentClass, RTTI vtable 140864180; field evidence from 14034f160.
struct OverlayControl {
    void** Vtable; std::uint8_t Pad08[0x28]; float Screen[2],Offset[3]; std::uint8_t Pad44[0x3c]; OverlayParent* Parent; OverlayAttachment* Attachment;
    std::uint8_t Pad90[0x10]; std::int32_t Bone; std::uint8_t PadA4[8]; float ThirdEnabled; std::uint8_t PadB0[0xc]; std::int32_t Level; std::uint8_t Flags; std::uint8_t PadC1[0x87];
    OverlayRecord Secondary; std::uint8_t Pad198[0xa4]; float BlinkTime; std::uint8_t Pad240[0x30]; std::uint8_t Flags270; std::uint8_t Pad271[7]; float ParentOffset[3]; std::uint8_t Flags284; std::uint8_t Pad285[0x4b]; OverlayRecord Primary;
    std::uint8_t Pad320[0x2d0]; std::int32_t Kind; std::uint8_t Pad5f4[0xc]; OverlayControl* Child; std::uint8_t Pad608[0x60]; OverlayRecord First,Second,Third;
    std::uint8_t Pad758[0x58]; std::int32_t RenderLevel; float FirstOffset[2],SecondOffset[2]; std::uint8_t Pad7c4[0x19]; std::uint8_t Suppress,ShowChild,AlignRight,AlignCenter;
};
static_assert(offsetof(OverlayControl,Screen)==0x30);
static_assert(offsetof(OverlayControl,Offset)==0x38);
static_assert(offsetof(OverlayControl,Parent)==0x80);
static_assert(offsetof(OverlayControl,Attachment)==0x88);
static_assert(offsetof(OverlayControl,Bone)==0xa0);
static_assert(offsetof(OverlayControl,ThirdEnabled)==0xac);
static_assert(offsetof(OverlayControl,Level)==0xbc);
static_assert(offsetof(OverlayControl,Flags)==0xc0);
static_assert(offsetof(OverlayControl,Secondary)==0x148);
static_assert(offsetof(OverlayControl,BlinkTime)==0x23c);
static_assert(offsetof(OverlayControl,Flags270)==0x270);
static_assert(offsetof(OverlayControl,ParentOffset)==0x278);
static_assert(offsetof(OverlayControl,Flags284)==0x284);
static_assert(offsetof(OverlayControl,Primary)==0x2d0);
static_assert(offsetof(OverlayControl,Kind)==0x5f0);
static_assert(offsetof(OverlayControl,Child)==0x600);
static_assert(offsetof(OverlayControl,First)==0x668);
static_assert(offsetof(OverlayControl,Second)==0x6b8);
static_assert(offsetof(OverlayControl,Third)==0x708);
static_assert(offsetof(OverlayControl,RenderLevel)==0x7b0);
static_assert(offsetof(OverlayControl,FirstOffset)==0x7b4);
static_assert(offsetof(OverlayControl,SecondOffset)==0x7bc);
static_assert(offsetof(OverlayControl,Suppress)==0x7dd);
static_assert(offsetof(OverlayControl,ShowChild)==0x7de);
static_assert(offsetof(OverlayControl,AlignRight)==0x7df);
static_assert(offsetof(OverlayControl,AlignCenter)==0x7e0);
void Copy_Overlay_Record_TM(OverlayRecord* to,const OverlayRecord* from) {
    to->Font=from->Font; to->Text=from->Text;
    std::memcpy(to->Position,from->Position,12); std::memcpy(to->Style,from->Style,36);
    to->Scale=from->Scale; to->Other=from->Other; to->Frame=from->Frame; to->Flag=from->Flag;
}
}
namespace leaf {
void Render_Text_Button_Overlay_TM(void* self) {
    auto* s=static_cast<OverlayControl*>(self); Render_Text_Control_TI(self);
    if(s->Flags&2) return;
    if(s->Attachment && leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(s->Attachment))) return;
    if(s->Flags270&4) {
        float period=s->Parent?s->Parent->BlinkPeriod:0.0f;
        auto phase=_mm_cvttss_si32(_mm_set_ss(s->BlinkTime/period));
        if((phase&1) && (!s->Parent || !(s->Parent->Flags3&0x10))) return;
    }
    if(!s->First.Text && !s->Second.Text && (!s->Parent || !(s->Parent->Flags2&8) || !s->ShowChild)) return;
    if(*engine::ui::Command_Bar_At<std::int32_t,0x140b2a8cc>()!=s->First.Frame) {
        // TextButtonComponentClass slot 42; signature from call site 14034f240: only rcx=self defined after earlier calls, result ignored.
        Line_Slot_TM<void(*)(void*)>(self,42)(self);
    }
    s->RenderLevel=s->Level;
    bool projected=(s->Kind==5 && (!s->Parent || s->Parent->Flags5<0)) || (s->Parent && static_cast<std::int8_t>(s->Parent->Flags2)<0);
    float matrix[12];
    if(projected) {
        auto* camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>();
        if(camera) {
            // signature from call site 14034f2c5: slot 0, only rcx=camera defined; return ignored.
            Line_Slot_TM<void(*)(void*)>(camera,0)(camera);
            // signature from call site 14034f2cd: slot 1, only rcx=camera defined after slot 0.
            Line_Slot_TM<void(*)(void*)>(camera,1)(camera);
        }
        float direction[4]; Camera_Pixel_Ray_RY(camera,_mm_cvttss_si32(_mm_set_ss(s->Screen[0])),_mm_cvttss_si32(_mm_set_ss(s->Screen[1])),s->First.Position,direction);
        if(!(s->Flags&1)) { s->First.Position[0]+=s->Offset[0]; s->First.Position[1]=s->Offset[1]+s->First.Position[1]; s->First.Position[2]=s->Offset[2]+s->First.Position[2]; }
        s->First.Position[2]=0.0f;
    } else if(s->Attachment) {
        auto bone=s->Bone; if(bone==-1) return;
        auto* model=game::Get_Hierarchy_Model(s->Attachment->Model); alHModel_Copy_Matrix_NF(model,bone,matrix);
        s->First.Position[0]=matrix[3]; s->First.Position[2]=matrix[11]; s->First.Position[1]=matrix[7];
    }
    if(s->Parent && (s->Parent->Flags3&4)) { s->First.Position[0]+=s->ParentOffset[0]; s->First.Position[1]=s->ParentOffset[1]+s->First.Position[1]; s->First.Position[2]=s->ParentOffset[2]+s->First.Position[2]; }
    std::memcpy(s->Second.Position,s->First.Position,12);
    s->First.Position[1]=s->FirstOffset[1]+s->First.Position[1]; s->First.Position[0]=s->FirstOffset[0]+s->First.Position[0];
    s->Second.Position[1]=s->SecondOffset[1]+s->Second.Position[1]; s->Second.Position[0]=s->SecondOffset[0]+s->Second.Position[0];
    auto* renderer=engine::ui::Command_Bar_At<void,0x140b27f60>();
    if(s->AlignRight) {
        auto width=leaf::Count_Times_Scale_Fraction(renderer,&s->First); s->First.Position[0]=width/2.0f+s->First.Position[0];
        width=leaf::Count_Times_Scale_Fraction(renderer,&s->Second); s->Second.Position[0]=width/2.0f+s->Second.Position[0];
    } else if(s->AlignCenter) {
        auto width=leaf::Count_Times_Scale_Fraction(renderer,&s->First); s->First.Position[0]-=width/2.0f;
        width=leaf::Count_Times_Scale_Fraction(renderer,&s->Second); s->Second.Position[0]-=width/2.0f;
    }
    s->First.Flag=(s->Flags>>5)&1; s->Second.Flag=s->First.Flag;
    const bool hide=s->Kind==5 && (!s->Parent || s->Parent->Flags5<0) && !s->Suppress && s->Parent && (s->Parent->Flags1&0x10);
    if(!hide) {
        if(s->Kind==5) {
            if(s->First.Text) { auto level=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->RenderLevel)+3); Append_Indexed_Pointer_CV(renderer,&s->First,level<6?level:6); }
            if(s->Second.Text) { auto level=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->RenderLevel)+3); Append_Indexed_Pointer_CV(renderer,&s->Second,level<6?level:6); }
        } else {
            if(s->First.Text) Append_Indexed_Pointer_CV(renderer,&s->First,s->RenderLevel);
            if(s->Second.Text) Append_Indexed_Pointer_CV(renderer,&s->Second,s->RenderLevel);
            if(s->ThirdEnabled!=0.0f && s->Third.Text) { Copy_Overlay_Record_TM(&s->Third,&s->First); s->Third.Other=1; Append_Indexed_Pointer_CV(renderer,&s->Third,s->RenderLevel); }
        }
    }
    if(!s->Suppress && s->Parent && (s->Parent->Flags2&8) && s->ShowChild) {
        auto bone=s->Bone; auto level=s->Level; if(bone==-1) return;
        auto* model=game::Get_Hierarchy_Model(s->Attachment->Model); alHModel_Copy_Matrix_NF(model,bone,matrix);
        float position[3]={matrix[3],matrix[7],matrix[11]}; auto* child=s->Child;
        if(child->Flags284&1) { std::memcpy(child->Primary.Position,position,12); Add_Object_By_Level_KQ(renderer,&s->Child->Primary,level,2); child=s->Child; }
        if(child->Flags270&1) { std::memcpy(child->Secondary.Position,position,12); Add_Object_By_Level_KQ(renderer,&s->Child->Secondary,level,2); child=s->Child; }
        std::memcpy(child->First.Position,position,12);
        child=s->Child; child->First.Position[0]=child->FirstOffset[0]+child->First.Position[0];
        child=s->Child; child->First.Position[1]=child->FirstOffset[1]+child->First.Position[1];
        Append_Indexed_Pointer_CV(renderer,&s->Child->First,static_cast<std::int32_t>(static_cast<std::uint32_t>(level)+2));
    }
}
REIMPL_REPLACE(0x14034f160, leaf::Render_Text_Button_Overlay_TM);
}
