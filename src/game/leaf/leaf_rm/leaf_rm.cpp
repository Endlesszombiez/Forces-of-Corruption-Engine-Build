#include "game/ai/selection_cache.hpp"
#include "game/ability/ability_runtime.hpp"
#include <cstdio>
#include <string>
#include "game/simulation/frame_synchronizer.hpp"
#include "game/simulation/motion_prediction.hpp"
#include "game/foundation/math_runtime.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/anim/animation_math.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <emmintrin.h>

namespace {
// Original class names come from virtual_methods.tsv. Fields follow the
// validators' diagnostic strings and their loads/stores in the original.
struct AbilityBase {
    std::uint8_t Reserved00[0x18]; game_stl::String Name;
    std::uint8_t Reserved38[4]; std::int32_t ActivationStyle;
    std::uint8_t Reserved40[0x20]; std::uint64_t ApplicableCategories;
    std::uint8_t Reserved68[0x10]; std::int32_t ApplicableTypeCount;
    std::uint8_t Reserved7c[0xfc];
};
static_assert(offsetof(AbilityBase,Name)==0x18);
static_assert(offsetof(AbilityBase,ActivationStyle)==0x3c);
static_assert(offsetof(AbilityBase,ApplicableCategories)==0x60);
static_assert(offsetof(AbilityBase,ApplicableTypeCount)==0x78);
static_assert(sizeof(AbilityBase)==0x178);
struct DemolitionAbility {
    AbilityBase Base; float MinimumRange, MaximumRange, Reserved180, DamageAmount, DamagePercentage;
    std::uint32_t Reserved18c; void* BombType; std::uint8_t Reserved198[0x18];
    std::int32_t BombSpawnFrame; float BombTimer;
};
static_assert(offsetof(DemolitionAbility,MinimumRange)==0x178);
static_assert(offsetof(DemolitionAbility,MaximumRange)==0x17c);
static_assert(offsetof(DemolitionAbility,DamageAmount)==0x184);
static_assert(offsetof(DemolitionAbility,DamagePercentage)==0x188);
static_assert(offsetof(DemolitionAbility,BombType)==0x190);
static_assert(offsetof(DemolitionAbility,BombSpawnFrame)==0x1b0);
static_assert(offsetof(DemolitionAbility,BombTimer)==0x1b4);
struct LeechShieldsAbility {
    AbilityBase Base; float MinimumRange, MaximumRange, Duration, ShieldDamage, DamageMultiplier;
    std::uint8_t Reserved18c[0x24]; void* BeamBone;
    std::uint8_t Reserved1b8[8]; std::int32_t BeamFrames; float BeamWidth;
    std::uint8_t Reserved1c8[0x10]; void* BeamTexture;
    std::uint8_t Reserved1e0[0x18]; void* BeamEffect;
};
static_assert(offsetof(LeechShieldsAbility,MinimumRange)==0x178);
static_assert(offsetof(LeechShieldsAbility,MaximumRange)==0x17c);
static_assert(offsetof(LeechShieldsAbility,Duration)==0x180);
static_assert(offsetof(LeechShieldsAbility,ShieldDamage)==0x184);
static_assert(offsetof(LeechShieldsAbility,DamageMultiplier)==0x188);
static_assert(offsetof(LeechShieldsAbility,BeamBone)==0x1b0);
static_assert(offsetof(LeechShieldsAbility,BeamFrames)==0x1c0);
static_assert(offsetof(LeechShieldsAbility,BeamWidth)==0x1c4);
static_assert(offsetof(LeechShieldsAbility,BeamTexture)==0x1d8);
static_assert(offsetof(LeechShieldsAbility,BeamEffect)==0x1f8);
struct SystemSpyAbility {
    AbilityBase Base; float Duration;
    std::uint8_t SeePlanet, SeeIncome, SeeIncomeBreakdown, SeeSpecialStructures;
    std::uint8_t SeeFleets, SeePowerfulShip, SeeFleetContents, SeeCompanies;
    std::uint8_t SeeCompanyContents, SeeHeroes, SeePoliticalControl, SeePoliticalBreakdown;
    std::uint8_t SeeStructures, SeeDefenses, SeeCorruption, SeeOther;
    std::uint32_t VisibilityMask;
};
static_assert(offsetof(SystemSpyAbility,Duration)==0x178);
static_assert(offsetof(SystemSpyAbility,SeePlanet)==0x17c);
static_assert(offsetof(SystemSpyAbility,SeeIncome)==0x17d);
static_assert(offsetof(SystemSpyAbility,SeeIncomeBreakdown)==0x17e);
static_assert(offsetof(SystemSpyAbility,SeeSpecialStructures)==0x17f);
static_assert(offsetof(SystemSpyAbility,SeeFleets)==0x180);
static_assert(offsetof(SystemSpyAbility,SeePowerfulShip)==0x181);
static_assert(offsetof(SystemSpyAbility,SeeFleetContents)==0x182);
static_assert(offsetof(SystemSpyAbility,SeeCompanies)==0x183);
static_assert(offsetof(SystemSpyAbility,SeeCompanyContents)==0x184);
static_assert(offsetof(SystemSpyAbility,SeeHeroes)==0x185);
static_assert(offsetof(SystemSpyAbility,SeePoliticalControl)==0x186);
static_assert(offsetof(SystemSpyAbility,SeePoliticalBreakdown)==0x187);
static_assert(offsetof(SystemSpyAbility,SeeStructures)==0x188);
static_assert(offsetof(SystemSpyAbility,SeeDefenses)==0x189);
static_assert(offsetof(SystemSpyAbility,SeeCorruption)==0x18a);
static_assert(offsetof(SystemSpyAbility,SeeOther)==0x18b);
static_assert(offsetof(SystemSpyAbility,VisibilityMask)==0x18c);
template<std::size_t N> void Warn(char (&buffer)[N],AbilityBase& ability,std::uintptr_t format) {
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,reimpl::at<const char>(format),ability.Name.c_str());
    leaf::Log_Warn_Message_Popup(buffer,0,0);
}
// Terrain owner; the map occupies +3b8. Original class name unknown.
struct TerrainColors { std::uint8_t Reserved00[0x338]; void* Terrain; std::uint8_t Reserved340[0x78]; foundation::IdentityMap Colors; };
static_assert(offsetof(TerrainColors,Terrain)==0x338);
static_assert(offsetof(TerrainColors,Colors)==0x3b8);
struct ColorNode { std::uint8_t Reserved00[0x14]; std::uint32_t Color; };
static_assert(offsetof(ColorNode,Color)==0x14);
std::uint32_t Pack_Color(const float* c,bool first) {
    auto byte=[](float f) { return static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(f*255.0f)))&255U; };
    std::uint32_t a,r,g,b;
    if(first) { a=byte(c[3]); r=byte(c[0]); g=byte(c[1]); b=byte(c[2]); }
    else { r=byte(c[0]); a=byte(c[3]); b=byte(c[2]); g=byte(c[1]); }
    return b+(g<<8)+(r<<16)+(a<<24);
}
struct HintEvaluator { std::uint8_t Reserved00[0x88]; game_stl::String Name; foundation::IdentityMap Hints; };
static_assert(offsetof(HintEvaluator,Name)==0x88);
static_assert(offsetof(HintEvaluator,Hints)==0xa8);
struct HintNode { std::uint8_t Reserved00[0x18]; std::uint64_t Value; };
static_assert(offsetof(HintNode,Value)==0x18);
struct RatioRecord { std::uint64_t Key; double Weight; std::uint8_t Category; std::uint8_t Reserved11[7]; };
static_assert(sizeof(RatioRecord)==0x18);
static_assert(offsetof(RatioRecord,Weight)==8);
static_assert(offsetof(RatioRecord,Category)==0x10);
struct ContrastFlags { std::uint8_t Reserved00[0xaa]; std::uint8_t Disabled; };
static_assert(offsetof(ContrastFlags,Disabled)==0xaa);
struct ContrastInstance { std::uint8_t Reserved00[0x4c]; std::uint8_t Accepted; std::uint8_t Reserved4d[3]; ContrastFlags* Flags; std::uint8_t Reserved58[0x148]; std::uint8_t FirstCategory, SecondCategory; };
static_assert(offsetof(ContrastInstance,Accepted)==0x4c);
static_assert(offsetof(ContrastInstance,Flags)==0x50);
static_assert(offsetof(ContrastInstance,FirstCategory)==0x1a0);
static_assert(offsetof(ContrastInstance,SecondCategory)==0x1a1);
}
namespace leaf {
std::uintptr_t DemolitionAbilityClass_Validate_RM(void* self) {
    auto* a=static_cast<DemolitionAbility*>(self); auto result=Validate_Special_Ability_NT(self);
    char message[0x100]; // rsp+20 through rsp+120; saved SIMD registers follow.
    auto warn=[&](std::uintptr_t f) { Warn(message,a->Base,f); result=0; };
    if(!a->Base.ApplicableCategories && a->Base.ApplicableTypeCount<=0) warn(0x1408c5030);
    if(a->MinimumRange<0) { warn(0x1408a3d30); a->MinimumRange=0; }
    if(a->MaximumRange<0) { warn(0x1408a3d70); a->MaximumRange=0; }
    if(a->DamageAmount<0) { warn(0x1408c5118); a->DamageAmount=0; }
    if(a->DamagePercentage>1 || a->DamagePercentage<0) {
        warn(0x1408c6620); const float v=a->DamagePercentage;
        a->DamagePercentage=v<0?0:(1.0f<v?1.0f:v);
    }
    if(!a->BombType) { warn(0x1408c6660); Assign_Registered_String_QE(&a->BombType,reimpl::at<const char>(0x1408c66b0)); }
    if(a->BombSpawnFrame<0) { warn(0x1408c66c0); a->BombSpawnFrame=0; }
    if(a->BombTimer<0) { warn(0x1408c66f8); a->BombTimer=5; }
    return result;
}
REIMPL_REPLACE(0x1406f6870,leaf::DemolitionAbilityClass_Validate_RM);
std::uintptr_t LeechShieldsAbilityClass_Validate_RM(void* self) {
    auto* a=static_cast<LeechShieldsAbility*>(self); auto result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* f) { engine::abilities::Warn(f,a->Base.Name.c_str()); result=0; };
    if(a->MinimumRange<0) { warn("Error: (%s) Activation_Min_Range cannot be less than zero."); a->MinimumRange=0; }
    if(a->MaximumRange<0) { warn("Error: (%s) Activation_Max_Range cannot be less than zero."); a->MaximumRange=0; }
    if(a->Duration<1) { warn("Error: (%s) Duration_In_Secs should have at least one second of time."); a->Duration=1; }
    if(a->ShieldDamage<=0) warn("Error: (%s) Shield_Damage_Per_Second hasn't been set correctly.");
    if(a->DamageMultiplier<=0) warn("Error: (%s) Damage_Multiplier hasn't been set correctly.");
    if(!a->BeamBone) warn("Error: (%s) Beam_Bone_Name has not been set.");
    if(a->BeamFrames<=0) warn("Error: (%s) Beam_Frames hasn't been set correctly.");
    if(a->BeamWidth<=0) warn("Error: (%s) Beam_Width hasn't been set correctly.");
    if(!a->BeamTexture) warn("Error: (%s) Beam_Texture_Name has not been set.");
    if(!a->BeamEffect) warn("Error: (%s) Beam_Effect_Name has not been set.");
    if(!a->Base.ApplicableCategories && a->Base.ApplicableTypeCount<=0) warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate.");
    return result;
}
REIMPL_REPLACE(0x140718790,leaf::LeechShieldsAbilityClass_Validate_RM);
std::uint32_t SystemSpyAbilityClass_Validate_RM(void* self) {
    auto* a=static_cast<SystemSpyAbility*>(self); Validate_Special_Ability_NT(self);
    auto warn=[&](const char* f) { engine::abilities::Warn(f,a->Base.Name.c_str()); };
    if(a->SeePowerfulShip && !a->SeeFleets) { warn("Error: (%s) If you set See_Most_Powerful_Ship to true you must also set See_Num_Fleets to true."); a->SeeFleets=1; }
    if(a->SeeFleetContents && !a->SeeFleets) { warn("Error: (%s) If you set See_Fleet_Contents to true you must also set See_Num_Fleets to true."); a->SeeFleets=1; }
    if(a->SeeCompanyContents && !a->SeeCompanies) { warn("Error: (%s) If you set See_Ground_Company_Contents to true you must also set See_Num_Ground_Companies to true."); a->SeeCompanies=1; }
    if(a->SeePoliticalBreakdown && !a->SeePoliticalControl) { warn("Error: (%s) If you set See_Political_Control_Breakdown to true you must also set See_Political_Control to true."); a->SeePoliticalControl=1; }
    if(a->SeeIncomeBreakdown && !a->SeeIncome) { warn("Error: (%s) If you set See_Credit_Income_Breakdown to true you must also set See_Credit_Income to true."); a->SeeIncome=1; }
    auto durationWarn=[&](const char* f) { const auto size=std::snprintf(nullptr,0,f,a->Base.Name.c_str(),static_cast<double>(a->Duration)); std::string text(static_cast<std::size_t>(size),'\0'); std::snprintf(text.data(),text.size()+1,f,a->Base.Name.c_str(),static_cast<double>(a->Duration)); Log_Warn_Message_Popup("%s",reinterpret_cast<std::uint64_t>(text.c_str())); };
    if(a->Base.ActivationStyle==3) { if(a->Duration>=0) { durationWarn("Error: (%s) is Galactic_Automatic but has a Duration_In_Secs of %g\n(Should be < 0)"); a->Duration=-1; } }
    else if(a->Base.ActivationStyle==6) { if(a->Duration<=0) { durationWarn("Error: (%s) is Ground_Activated but has a Duration_In_Secs of %g\n(Should be > 0)"); a->Duration=30; } }
    else { warn("Error: (%s) Unsupported Activation_Style."); a->Base.ActivationStyle=0; }
    std::uint32_t mask=a->SeePlanet?6U:0U;
    if(a->SeeIncome) mask|=8; if(a->SeeIncomeBreakdown) mask|=0x8000;
    if(a->SeeFleets) mask|=0x30; if(a->SeePowerfulShip) mask|=0x10000;
    if(a->SeeFleetContents) mask|=0x40; if(a->SeeCompanies) mask|=0x80;
    if(a->SeeCompanyContents) mask|=0x100; if(a->SeeHeroes) mask|=0x200;
    if(a->SeePoliticalControl) mask|=0x400; if(a->SeePoliticalBreakdown) mask|=0x800;
    if(a->SeeSpecialStructures) mask|=0x1000; if(a->SeeStructures) mask|=0x2000;
    if(a->SeeDefenses) mask|=0x4000; if(a->SeeCorruption) mask|=0x20000; if(a->SeeOther) mask|=0x40000;
    a->VisibilityMask=mask; return mask;
}
REIMPL_REPLACE(0x14070fd20,leaf::SystemSpyAbilityClass_Validate_RM);
void* Set_Terrain_Color_RM(void* self,std::int32_t x,std::int32_t y,float* color) {
    auto* t=static_cast<TerrainColors*>(self);
    reimpl::original<void(*)(void*,std::int32_t,std::int32_t,std::uint32_t)>(0x140136120)(t->Terrain,x,y,Pack_Color(color,true));
    Update_Terrain_Region_RG(t->Terrain,x,y,x,y,0,0,1);
    const std::uint32_t key=(static_cast<std::uint32_t>(y)<<16)+static_cast<std::uint32_t>(x);
    const auto packed=Pack_Color(color,false);
    alignas(8) std::uint8_t out[0x10]; // rsp+40 to saved xmm6 at +50.
    void* result=Insert_Unsigned_Default_Dword_NG(&t->Colors,out,&key);
    (*static_cast<ColorNode**>(result))->Color=packed;
     // Empty color destructor preserves RAX.
    return result;
}
REIMPL_REPLACE(0x1403bbb60,leaf::Set_Terrain_Color_RM);
std::uint32_t HintPerceptualEvaluatorClass_Load_RM(void* self,void* input) {
    auto* e=static_cast<HintEvaluator*>(self); auto* r=static_cast<ChunkReaderClass*>(input);
    if(r->Cur_Chunk_Id()!=0x10000) return Load_Perceptual_Evaluator_QT(self,input)&0xffffff01U;
    std::uint8_t success=1;
    while(r->Open_Chunk()) {
        switch(r->Cur_Chunk_Id()) {
        case 0: {
            std::uint8_t valid=0;
            if(reinterpret_cast<std::uintptr_t>(self)+0xa8!=0 && r) {
                foundation::clear_identity_map(&e->Hints); valid=1;
                while(r->Open_Chunk()) {
                    std::uint32_t key=0; std::uint64_t value=0;
                    while(r->Open_Micro_Chunk()) {
                        const auto id=r->Cur_Micro_Chunk_Id();
                        if(id==1) r->Read(&key,4,nullptr);
                        else if(id==2) r->Read(&value,8,nullptr);
                        r->Close_Micro_Chunk();
                    }
                    if(valid) { alignas(8) std::uint8_t out[0x10]; auto* p=Insert_Integer_Pointer_QL(&e->Hints,out,&key); (*static_cast<HintNode**>(p))->Value=value; }
                    valid&=static_cast<std::uint8_t>(r->Close_Chunk());
                }
            }
            success&=valid; break;
        }
        case 1:
            while(r->Open_Micro_Chunk()) {
                if(r->Cur_Micro_Chunk_Id()==2) r->Read_String(reinterpret_cast<std::string*>(&e->Name),nullptr);
                else success=0;
                r->Close_Micro_Chunk();
            }
            break;
        default: success=0; break;
        }
        r->Close_Chunk();
    }
    return success&1U;
}
REIMPL_REPLACE(0x1406def90,leaf::HintPerceptualEvaluatorClass_Load_RM);
void ContrastInstantiationMarshallerClass_Filter_RM(void*,void* instance) {
    auto* s=static_cast<ContrastInstance*>(instance);
    auto& a=*engine::ai::Selection_Cache_Buffer<game_stl::Vector<RatioRecord>>(engine::ai::Selection_Buffer::PrimaryWeights);
    auto& b=*engine::ai::Selection_Cache_Buffer<game_stl::Vector<RatioRecord>>(engine::ai::Selection_Buffer::SecondaryWeights);
    if(s->Flags->Disabled || (reinterpret_cast<std::intptr_t>(a.Last)-reinterpret_cast<std::intptr_t>(a.First))/24==0) return;
    auto check=[&](const RatioRecord& v,const RatioRecord& total) {
        if((v.Category?s->SecondCategory:s->FirstCategory) && total.Weight>0 && v.Weight/total.Weight>static_cast<double>(*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance))) s->Accepted=0;
    };
    check(a.First[0],(*engine::ai::Selection_Cache_Buffer<RatioRecord*>(engine::ai::Selection_Buffer::PrimaryValues))[0]);
    if(static_cast<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(a.Last)-reinterpret_cast<std::uintptr_t>(a.First)-24)<24) return;
    if(a.First[1].Category!=a.First[0].Category) check(a.First[1],(*engine::ai::Selection_Cache_Buffer<RatioRecord*>(engine::ai::Selection_Buffer::PrimaryValues))[1]);
    if((reinterpret_cast<std::intptr_t>(b.Last)-reinterpret_cast<std::intptr_t>(b.First))/24!=0) {
        check(b.First[0],(*engine::ai::Selection_Cache_Buffer<RatioRecord*>(engine::ai::Selection_Buffer::SecondaryValues))[0]);
        if(static_cast<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(b.Last)-reinterpret_cast<std::uintptr_t>(b.First)-24)<24) return;
        if(b.First[1].Category!=b.First[0].Category) check(b.First[1],(*engine::ai::Selection_Cache_Buffer<RatioRecord*>(engine::ai::Selection_Buffer::SecondaryValues))[1]);
    }
    auto compare=[&](void* totals,void* weights,std::uint8_t category) {
        s->Accepted&=static_cast<std::uint8_t>(Compare_Weighted_Ratio_OF(totals,weights,*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance),category));
    };
    if(s->SecondCategory) compare(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryWeights),1);
    if(s->FirstCategory) compare(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryWeights),0);
    if(*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special)) {
        if(s->SecondCategory) compare(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryWeights),1);
        if(s->FirstCategory) compare(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues),engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryWeights),0);
    }
}
REIMPL_REPLACE(0x14072af80,leaf::ContrastInstantiationMarshallerClass_Filter_RM);
}

namespace {
// MSVC unordered_map<uint32, qword> node and bucket layout, 14052d1a0.
struct DwordNode { DwordNode* Next; DwordNode* Previous; std::uint32_t Key, Reserved14; std::uint64_t Value; };
static_assert(sizeof(DwordNode)==0x20);
static_assert(offsetof(DwordNode,Next)==0);
static_assert(offsetof(DwordNode,Previous)==8);
static_assert(offsetof(DwordNode,Key)==0x10);
static_assert(offsetof(DwordNode,Value)==0x18);
static_assert(offsetof(DwordNode,Reserved14)==0x14);
struct DwordBucket { DwordNode* First; DwordNode* Last; };
static_assert(offsetof(DwordBucket,First)==0);
static_assert(offsetof(DwordBucket,Last)==8);
struct DwordTable { std::uint32_t Reserved00; float MaximumLoad; DwordNode* Head; std::uint64_t Size; game_stl::Vector<DwordBucket> Buckets; std::uint64_t Mask, BucketCount; };
static_assert(offsetof(DwordTable,MaximumLoad)==4);
static_assert(offsetof(DwordTable,Head)==8);
static_assert(offsetof(DwordTable,Size)==0x10);
static_assert(offsetof(DwordTable,Buckets)==0x18);
static_assert(offsetof(DwordTable,Mask)==0x30);
static_assert(offsetof(DwordTable,BucketCount)==0x38);
float Unsigned_Float(std::uint64_t v) {
    if(v<0x8000000000000000ULL) return static_cast<float>(static_cast<std::int64_t>(v));
    const float half=static_cast<float>(static_cast<std::int64_t>((v>>1)|(v&1))); return half+half;
}
// StoryEventConstructLevelClass / StoryEventDestroyBaseClass share this method.
struct PlanetEvent { std::uint8_t Reserved00[0x18]; game_stl::String Name; std::uint8_t Reserved38[0x17]; std::uint8_t Complete; std::uint8_t Reserved50[0x318]; game_stl::Vector<game_stl::String> Planets; };
static_assert(offsetof(PlanetEvent,Name)==0x18);
static_assert(offsetof(PlanetEvent,Complete)==0x4f);
static_assert(offsetof(PlanetEvent,Planets)==0x368);
}
namespace leaf {
void Insert_Dword_Range_RM(void* self,void* first,void* last) {
    auto* t=static_cast<DwordTable*>(self);
    for(auto* source=static_cast<DwordNode*>(first);source!=last;source=source->Next) {
        const auto seed=(source->Key^0xdeadbeefU)&0x7fffffffU;
        const std::uint32_t raw=(seed%0x1f31dU)*0x41a7U-(seed/0x1f31dU)*0xb14U;
        const auto hash=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(raw&0x80000000U?raw+0x7fffffffU:raw)));
        auto position=[&](std::uint32_t key,bool& found) {
            auto& bucket=t->Buckets.First[hash&t->Mask]; auto* n=bucket.Last;
            found=false; if(n==t->Head) return t->Head;
            while(key<n->Key) { if(n==bucket.First) return n; n=n->Previous; }
            found=n->Key>=key; return n->Next;
        };
        bool found; auto* before=position(source->Key,found); if(found) continue;
        if(t->Size==0x7ffffffffffffffULL) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x140800768));
        auto* n=static_cast<DwordNode*>(game_stl::Game_New(0x20));
        n->Key=source->Key; n->Reserved14=source->Reserved14; n->Value=source->Value;
        if(Unsigned_Float(t->Size+1)/Unsigned_Float(t->BucketCount)>t->MaximumLoad) { Grow_Dword_Hash_QQ(self); before=position(n->Key,found); }
        auto* previous=before->Previous; ++t->Size;
        n->Next=before; n->Previous=previous; previous->Next=n; before->Previous=n;
        auto& bucket=t->Buckets.First[hash&t->Mask];
        if(bucket.First==t->Head) { bucket.First=n; bucket.Last=n; }
        else if(bucket.First==before) bucket.First=n;
        else if(bucket.Last==previous) bucket.Last=n;
    }
}
REIMPL_REPLACE(0x14052d1a0,leaf::Insert_Dword_Range_RM);
void StoryEventConstructLevelClass_Remove_Planet_RM(void* self,const void* planet) {
    auto* e=static_cast<PlanetEvent*>(self); const auto* name=static_cast<const game_stl::String*>(planet);
    for(auto* current=e->Planets.First;current!=e->Planets.Last;++current) {
        game_stl::String copy;
        // The original copy rounds capacity to size|15 (no growth heuristic).
        copy.Size=current->Size; copy.Capacity=0;
        const char* text=current->c_str();
        if(copy.Size<16) { std::memcpy(copy.Buffer,text,16); copy.Capacity=15; }
        else {
            copy.Capacity=copy.Size|15ULL;
            if(copy.Capacity>0x7fffffffffffffffULL) copy.Capacity=0x7fffffffffffffffULL;
            copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity+1));
            std::memcpy(copy.Pointer,text,copy.Size+1);
        }
        if(copy.Size==name->Size && std::memcmp(copy.c_str(),name->c_str(),copy.Size)==0) {
            Story_Log_Printf_NL("EVENT %s, removing planet %s\015\012",e->Name.c_str(),name->c_str());
            for(auto* next=current+1;next!=e->Planets.Last;++next) {
                auto* destination=next-1;
                game_stl::Tidy(destination); std::memcpy(destination,next,sizeof(*next));
                game_stl::Construct_Empty(next);
            }
            game_stl::Tidy(e->Planets.Last-1); --e->Planets.Last;
            if(e->Planets.First==e->Planets.Last) { e->Complete=1; game_stl::Tidy(&copy); return; }
        }
        game_stl::Tidy(&copy);
        // Deliberately advance after erase, matching the original (a duplicate
        // shifted into current is not visited).
    }
}
REIMPL_REPLACE(0x14045d1c0,leaf::StoryEventConstructLevelClass_Remove_Planet_RM);
}

namespace {
// Serialized records: original member names unknown. Payload names identify
// the micro-chunk ids that carry them; fields and widths are from disassembly.
struct TypeId { std::uint8_t Reserved00[0x20]; std::uint32_t Id; };
static_assert(offsetof(TypeId,Id)==0x20);
struct TypeOwner { std::uint8_t Reserved00[0x20]; TypeId* Type; };
static_assert(offsetof(TypeOwner,Type)==0x20);
struct SaveMicro {
    ChunkWriterClass* Writer; std::uint8_t Success=1;
    void Begin(std::uint32_t id) { Success&=static_cast<std::uint8_t>(Writer->Begin_Chunk(id)); }
    void End() { Success&=static_cast<std::uint8_t>(Writer->End_Chunk()); }
    void Micro(std::uint8_t id,const void* data,std::int32_t size) {
        Success&=static_cast<std::uint8_t>(Writer->Begin_Micro_Chunk(id));
        Success&=static_cast<std::uint8_t>(Writer->Write(data,size,nullptr));
        Success&=static_cast<std::uint8_t>(Writer->End_Micro_Chunk());
    }
    void Text(std::uint8_t id,const char* text) {
        Success&=static_cast<std::uint8_t>(Writer->Begin_Micro_Chunk(id));
        Success&=static_cast<std::uint8_t>(Writer->Write_String(text,nullptr));
        Success&=static_cast<std::uint8_t>(Writer->End_Micro_Chunk());
    }
};
using Triple = engine::simulation::Prediction_Vector;
static_assert(sizeof(Triple)==12);
static_assert(offsetof(Triple,X)==0);
static_assert(offsetof(Triple,Y)==4);
static_assert(offsetof(Triple,Z)==8);
struct TacticalCombatantDataPack {
    std::uint8_t Reserved0[0x8];
    std::uint64_t Payload00;
    TypeOwner* Unit;
    std::uint32_t Payload07;
    std::uint32_t Payload02;
    std::uint32_t Payload03;
    std::uint32_t Payload04;
    std::uint32_t Payload05;
    std::uint32_t Payload06;
    Triple Position;
    std::uint8_t Payload18;
    std::uint8_t Payload1a;
    std::uint8_t Reserved3e[0x2];
    std::uint32_t Payload08;
    std::uint32_t Payload09;
    Triple Payload0b;
    Triple Payload0c;
    Triple Payload0d;
    std::uint8_t Reserved6c[0x84];
    std::uint32_t Payload14;
    std::uint8_t Reservedf4[0x1];
    std::uint8_t Payload01;
    std::uint8_t Payload0a;
    std::uint8_t Reservedf7[0x1];
    std::uint32_t Payload0f;
    std::uint32_t Payload10;
    std::uint32_t Payload1e;
    std::uint32_t Payload1f;
    std::uint32_t Payload20;
    std::uint32_t Payload24;
    std::uint32_t Payload27;
    std::uint32_t Payload2e;
    std::uint32_t Payload2d;
    std::uint8_t Reserved11c[0x14];
    std::uint8_t Payload11;
    std::uint8_t Payload12;
    std::uint8_t Payload25;
    std::uint8_t Reserved133[0x5];
    void* Extension;
    std::uint8_t Payload1b;
    std::uint8_t Reserved141[0x7];
    std::uint64_t Payload1c;
    std::uint32_t Payload1d;
    std::uint32_t Payload26;
    std::uint32_t Payload21;
    std::uint8_t Reserved15c[0x4];
    game_stl::String* OptionalName;
    game_stl::String Name;
    std::uint32_t Payload2a;
    std::uint32_t Payload2b;
    std::uint32_t Payload2c;
    std::uint32_t Payload28;
    std::uint32_t Payload2f;
    std::uint32_t Payload30;
};
static_assert(offsetof(TacticalCombatantDataPack,Payload00)==0x8);
static_assert(offsetof(TacticalCombatantDataPack,Payload01)==0xf5);
static_assert(offsetof(TacticalCombatantDataPack,Payload02)==0x1c);
static_assert(offsetof(TacticalCombatantDataPack,Payload03)==0x20);
static_assert(offsetof(TacticalCombatantDataPack,Payload04)==0x24);
static_assert(offsetof(TacticalCombatantDataPack,Payload05)==0x28);
static_assert(offsetof(TacticalCombatantDataPack,Payload06)==0x2c);
static_assert(offsetof(TacticalCombatantDataPack,Payload07)==0x18);
static_assert(offsetof(TacticalCombatantDataPack,Payload08)==0x40);
static_assert(offsetof(TacticalCombatantDataPack,Payload09)==0x44);
static_assert(offsetof(TacticalCombatantDataPack,Payload0a)==0xf6);
static_assert(offsetof(TacticalCombatantDataPack,Payload14)==0xf0);
static_assert(offsetof(TacticalCombatantDataPack,Payload0b)==0x48);
static_assert(offsetof(TacticalCombatantDataPack,Payload0c)==0x54);
static_assert(offsetof(TacticalCombatantDataPack,Payload0d)==0x60);
static_assert(offsetof(TacticalCombatantDataPack,Payload0f)==0xf8);
static_assert(offsetof(TacticalCombatantDataPack,Payload10)==0xfc);
static_assert(offsetof(TacticalCombatantDataPack,Payload1e)==0x100);
static_assert(offsetof(TacticalCombatantDataPack,Payload1f)==0x104);
static_assert(offsetof(TacticalCombatantDataPack,Payload24)==0x10c);
static_assert(offsetof(TacticalCombatantDataPack,Payload27)==0x110);
static_assert(offsetof(TacticalCombatantDataPack,Payload28)==0x194);
static_assert(offsetof(TacticalCombatantDataPack,Payload2e)==0x114);
static_assert(offsetof(TacticalCombatantDataPack,Payload2d)==0x118);
static_assert(offsetof(TacticalCombatantDataPack,Payload20)==0x108);
static_assert(offsetof(TacticalCombatantDataPack,Payload11)==0x130);
static_assert(offsetof(TacticalCombatantDataPack,Payload12)==0x131);
static_assert(offsetof(TacticalCombatantDataPack,Payload18)==0x3c);
static_assert(offsetof(TacticalCombatantDataPack,Payload1a)==0x3d);
static_assert(offsetof(TacticalCombatantDataPack,Payload1b)==0x140);
static_assert(offsetof(TacticalCombatantDataPack,Payload1c)==0x148);
static_assert(offsetof(TacticalCombatantDataPack,Payload1d)==0x150);
static_assert(offsetof(TacticalCombatantDataPack,Payload26)==0x154);
static_assert(offsetof(TacticalCombatantDataPack,Payload21)==0x158);
static_assert(offsetof(TacticalCombatantDataPack,Payload25)==0x132);
static_assert(offsetof(TacticalCombatantDataPack,Payload2a)==0x188);
static_assert(offsetof(TacticalCombatantDataPack,Payload2b)==0x18c);
static_assert(offsetof(TacticalCombatantDataPack,Payload2c)==0x190);
static_assert(offsetof(TacticalCombatantDataPack,Payload2f)==0x198);
static_assert(offsetof(TacticalCombatantDataPack,Payload30)==0x19c);
static_assert(offsetof(TacticalCombatantDataPack,Unit)==0x10);
static_assert(offsetof(TacticalCombatantDataPack,Position)==0x30);
static_assert(offsetof(TacticalCombatantDataPack,Extension)==0x138);
static_assert(offsetof(TacticalCombatantDataPack,OptionalName)==0x160);
static_assert(offsetof(TacticalCombatantDataPack,Name)==0x168);
struct ModeValueSave {
    std::uint8_t Reserved0[0x10];
    std::uint64_t Payload00;
    std::uint8_t Reserved18[0x10];
    float CurrentValue;
    std::uint8_t Reserved2c[0x14];
    std::uint64_t Payload02;
    TypeOwner* Unit;
    std::uint64_t Payload04;
    std::uint32_t Payload05;
    std::uint32_t Payload06;
    std::uint32_t Payload07;
    std::uint32_t Payload0a;
    std::uint32_t Payload11;
    std::uint8_t Payload09;
    std::uint8_t Payload0b;
    std::uint8_t Reserved6e[0x52];
    std::uint64_t Payload10;
    std::uint32_t Payload12;
    std::uint32_t Payload13;
};
static_assert(offsetof(ModeValueSave,Payload00)==0x10);
static_assert(offsetof(ModeValueSave,Payload02)==0x40);
static_assert(offsetof(ModeValueSave,Payload10)==0xc0);
static_assert(offsetof(ModeValueSave,Payload12)==0xc8);
static_assert(offsetof(ModeValueSave,Payload13)==0xcc);
static_assert(offsetof(ModeValueSave,Payload04)==0x50);
static_assert(offsetof(ModeValueSave,Payload05)==0x58);
static_assert(offsetof(ModeValueSave,Payload06)==0x5c);
static_assert(offsetof(ModeValueSave,Payload07)==0x60);
static_assert(offsetof(ModeValueSave,Payload0a)==0x64);
static_assert(offsetof(ModeValueSave,Payload11)==0x68);
static_assert(offsetof(ModeValueSave,Payload09)==0x6c);
static_assert(offsetof(ModeValueSave,Payload0b)==0x6d);
static_assert(offsetof(ModeValueSave,CurrentValue)==0x28);
static_assert(offsetof(ModeValueSave,Unit)==0x48);
}
namespace leaf {
std::uint32_t TacticalCombatantDataPackClass_Save_RM(void* self,void* output) {
    auto* s=static_cast<TacticalCombatantDataPack*>(self); SaveMicro w{static_cast<ChunkWriterClass*>(output)};
    w.Begin(0);
    w.Micro(0x0,&s->Payload00,8);
    w.Micro(0x1,&s->Payload01,1);
    w.Micro(0x2,&s->Payload02,4);
    w.Micro(0x3,&s->Payload03,4);
    w.Micro(0x4,&s->Payload04,4);
    w.Micro(0x5,&s->Payload05,4);
    w.Micro(0x6,&s->Payload06,4);
    w.Micro(0x7,&s->Payload07,4);
    w.Micro(0x8,&s->Payload08,4);
    w.Micro(0x9,&s->Payload09,4);
    w.Micro(0xa,&s->Payload0a,1);
    w.Micro(0x14,&s->Payload14,4);
    w.Micro(0xb,&s->Payload0b,12);
    w.Micro(0xc,&s->Payload0c,12);
    w.Micro(0xd,&s->Payload0d,12);
    if(s->Unit) { std::uint32_t id=s->Unit->Type->Id; w.Micro(0x13,&id,4); }
    w.Micro(0xf,&s->Payload0f,4);
    w.Micro(0x10,&s->Payload10,4);
    w.Micro(0x1e,&s->Payload1e,4);
    w.Micro(0x1f,&s->Payload1f,4);
    w.Micro(0x24,&s->Payload24,4);
    w.Micro(0x27,&s->Payload27,4);
    w.Micro(0x28,&s->Payload28,4);
    w.Micro(0x2e,&s->Payload2e,4);
    w.Micro(0x2d,&s->Payload2d,4);
    w.Micro(0x20,&s->Payload20,4);
    w.Micro(0x11,&s->Payload11,1);
    w.Micro(0x12,&s->Payload12,1);
    w.Micro(0x18,&s->Payload18,1);
    w.Success&=static_cast<std::uint8_t>(w.Writer->Begin_Micro_Chunk(0x19));
    w.Success&=static_cast<std::uint8_t>(w.Writer->Write(&s->Position.X,4,nullptr));
    w.Success&=static_cast<std::uint8_t>(w.Writer->Write(&s->Position.Y,4,nullptr));
    w.Success&=static_cast<std::uint8_t>(w.Writer->Write(&s->Position.Z,4,nullptr));
    w.Success&=static_cast<std::uint8_t>(w.Writer->End_Micro_Chunk());
    w.Micro(0x1a,&s->Payload1a,1);
    w.Micro(0x1b,&s->Payload1b,1);
    w.Micro(0x1c,&s->Payload1c,8);
    w.Micro(0x1d,&s->Payload1d,4);
    w.Micro(0x26,&s->Payload26,4);
    w.Micro(0x21,&s->Payload21,4);
    if(s->OptionalName) w.Text(0x22,s->OptionalName->c_str());
    w.Micro(0x25,&s->Payload25,1); w.Text(0x29,s->Name.c_str());
    w.Micro(0x2a,&s->Payload2a,4);
    w.Micro(0x2b,&s->Payload2b,4);
    w.Micro(0x2c,&s->Payload2c,4);
    w.Micro(0x2f,&s->Payload2f,4);
    w.Micro(0x30,&s->Payload30,4);
    w.End();
    if(s->Extension) { w.Begin(1); w.Success&=static_cast<std::uint8_t>(Save_Timed_Maps_MV(s->Extension,output)); w.End(); }
    return w.Success;
}
REIMPL_REPLACE(0x140381170,leaf::TacticalCombatantDataPackClass_Save_RM);
std::uint32_t Save_Mode_Value_RM(void* self,void* output) {
    auto* s=static_cast<ModeValueSave*>(self); const float maximum=Get_Modified_Mode_Value_RI(self);
    float fraction=0;
    // MINSS selects the second operand for unordered inputs, unlike std::min.
    if(!(0.0f>=maximum)) {
        s->CurrentValue=s->CurrentValue<maximum?s->CurrentValue:maximum;
        const float ratio=s->CurrentValue/maximum;
        if(!(0.0f>ratio)) fraction=1.0f<ratio?1.0f:ratio;
    }
    SaveMicro w{static_cast<ChunkWriterClass*>(output)};
    w.Micro(0,&s->Payload00,8); w.Micro(1,&fraction,4);
    w.Micro(0x2,&s->Payload02,8);
    w.Micro(0x10,&s->Payload10,8);
    w.Micro(0x12,&s->Payload12,4);
    w.Micro(0x13,&s->Payload13,4);
    std::uint32_t id=s->Unit?s->Unit->Type->Id:0; w.Micro(3,&id,4);
    w.Micro(0x4,&s->Payload04,8);
    w.Micro(0x5,&s->Payload05,4);
    w.Micro(0x6,&s->Payload06,4);
    w.Micro(0x7,&s->Payload07,4);
    w.Micro(0xa,&s->Payload0a,4);
    w.Micro(0x11,&s->Payload11,4);
    w.Micro(0x9,&s->Payload09,1);
    w.Micro(0xb,&s->Payload0b,1);
    std::uint64_t identity=reinterpret_cast<std::uintptr_t>(self); w.Micro(8,&identity,8); foundation::note_saved_identity(identity);
    identity=reinterpret_cast<std::uintptr_t>(self); w.Micro(0xc,&identity,8); foundation::note_saved_identity(identity);
    return w.Success;
}
REIMPL_REPLACE(0x140386c50,leaf::Save_Mode_Value_RM);
}

namespace {
struct Matrix34 { float Row[3][4]; };
static_assert(sizeof(Matrix34)==0x30);
static_assert(offsetof(Matrix34,Row)==0);
struct PreviousTransform { std::uint8_t Reserved00[0x164]; Matrix34 Transform; };
static_assert(offsetof(PreviousTransform,Transform)==0x164);
// Object name unknown; current transform and prior owner from 140393b70.
struct MotionObject { std::uint8_t Reserved00[0x78]; Triple Position; std::uint8_t Reserved84[0x24]; PreviousTransform* Previous; std::uint8_t Reservedb0[0x198]; Matrix34 Transform; };
static_assert(offsetof(MotionObject,Position)==0x78);
static_assert(offsetof(MotionObject,Previous)==0xa8);
static_assert(offsetof(MotionObject,Transform)==0x248);
}
namespace leaf {
void Reflect_Transform_RM(float* self,const float* plane) {
    const float distance=plane[3];
    const float x=-(distance*plane[0]), y=-(distance*plane[1]), z=-(distance*plane[2]);
    float normal[3]={0,0,1}; Matrix34 rotation;
    // RDX still holds the input plane at 14022da1b. XMM1=1 is incidental:
    // Build_Vector_Rotation reads the pointer in RDX, not XMM1.
    Build_Vector_Rotation_LQ(&rotation.Row[0][0],plane,normal);
    float transformed[16];
    for(int i=0;i<3;++i) {
        for(int j=0;j<3;++j) transformed[i*4+j]=rotation.Row[i][j];
        transformed[i*4+3]=rotation.Row[i][3]+((rotation.Row[i][1]*y+x*rotation.Row[i][0])+rotation.Row[i][2]*z);
    }
    transformed[12]=0; transformed[13]=0; transformed[14]=0; transformed[15]=1;
    // The inverse writes 0x40 bytes; its dead fourth row overlaps later spills.
    struct Matrix44 { float Row[4][4]; } inverse; Invert_Matrix_QP(transformed,&inverse);
    for(int i=0;i<3;++i) inverse.Row[i][2]*=-1.0f;
    const float tx=transformed[3],ty=transformed[7],tz=transformed[11];
    for(int i=0;i<3;++i) {
        const float a=inverse.Row[i][0],b=inverse.Row[i][1],c=inverse.Row[i][2];
        transformed[4*i]=(rotation.Row[1][0]*b+rotation.Row[0][0]*a)+rotation.Row[2][0]*c;
        transformed[4*i+1]=(rotation.Row[1][1]*b+rotation.Row[0][1]*a)+rotation.Row[2][1]*c;
        transformed[4*i+2]=(rotation.Row[1][2]*b+rotation.Row[0][2]*a)+rotation.Row[2][2]*c;
        transformed[4*i+3]=((tx*a+ty*b)+tz*c)+inverse.Row[i][3];
    }
    float original[12]; std::memcpy(original,self,sizeof original);
    // Direct caller 1403ba400 ignores RAX; the final helper is declared void.
    multiply_resource_transforms(transformed,original,self);
}
REIMPL_REPLACE(0x14022d990,leaf::Reflect_Transform_RM);
void* Predict_Position_RM(void* self,float time) {
    auto* s=static_cast<MotionObject*>(self);
    auto* previous=s->Previous?&s->Previous->Transform:&s->Transform;
    const bool rotate=engine::simulation::Prediction_Rotation_Flag()!=0;
    const float steps=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*time;
    auto* linear=&engine::simulation::Linear_Prediction_Result();
    linear->X=(s->Transform.Row[0][3]-previous->Row[0][3])*steps;
    linear->Y=(s->Transform.Row[1][3]-previous->Row[1][3])*steps;
    linear->Z=(s->Transform.Row[2][3]-previous->Row[2][3])*steps;
    linear->X=linear->X+s->Position.X; linear->Y=linear->Y+s->Position.Y; linear->Z=linear->Z+s->Position.Z;
    if(!rotate) return linear;
    previous=s->Previous?&s->Previous->Transform:&s->Transform;
    Matrix34 current=s->Transform,old=*previous,inverse;
    Invert_Affine_Matrix_RC(&old,&inverse);
    const float dx=current.Row[0][3]-old.Row[0][3],dy=current.Row[1][3]-old.Row[1][3],dz=current.Row[2][3]-old.Row[2][3];
    float translation[3];
    for(int i=0;i<3;++i) translation[i]=(inverse.Row[i][1]*dy+dx*inverse.Row[i][0])+inverse.Row[i][2]*dz;
    Matrix34 delta;
    for(int i=0;i<3;++i) {
        const float a=current.Row[i][0],b=current.Row[i][1],c=current.Row[i][2];
        for(int j=0;j<3;++j) delta.Row[i][j]=(b*inverse.Row[1][j]+a*inverse.Row[0][j])+c*inverse.Row[2][j];
        delta.Row[i][3]=((inverse.Row[1][3]*b+inverse.Row[0][3]*a)+inverse.Row[2][3]*c)+current.Row[i][3];
    }
    const float count=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*time;
    if(count>0) {
        std::int32_t i=0;
        do {
            for(int row=0;row<3;++row) current.Row[row][3]=current.Row[row][3]+((translation[1]*current.Row[row][1]+translation[0]*current.Row[row][0])+translation[2]*current.Row[row][2]);
            Matrix34 next;
            for(int row=0;row<3;++row) {
                const float a=current.Row[row][0],b=current.Row[row][1],c=current.Row[row][2];
                for(int col=0;col<3;++col) next.Row[row][col]=(delta.Row[0][col]*a+delta.Row[1][col]*b)+delta.Row[2][col]*c;
                next.Row[row][3]=((b*0.0f+a*0.0f)+c*0.0f)+current.Row[row][3];
            }
            current=next; ++i;
            if(!(count>static_cast<float>(i))) break;
        } while(true);
    }
    auto* predicted=&engine::simulation::Angular_Prediction_Result();
    predicted->Y=current.Row[1][3]; const float ey=predicted->Y-linear->Y;
    predicted->X=current.Row[0][3]; const float ex=predicted->X-linear->X;
    predicted->Z=current.Row[2][3]; const float ez=predicted->Z-linear->Z;
    foundation::Square_Root((ey*ey+ex*ex)+ez*ez);
    return predicted;
}
REIMPL_REPLACE(0x140393b70,leaf::Predict_Position_RM);
}

namespace {
// PlanetaryDataPackClass (vtable 140876760). Serialized field meanings that
// have no diagnostic names are identified by their storage and chunk use.
struct PlanetType { std::uint8_t Reserved00[0x11c]; std::uint32_t Id; };
static_assert(offsetof(PlanetType,Id)==0x11c);
struct PlanetRecord24 { std::uint32_t Kind; Triple Position; std::uint32_t Value, Flags; };
static_assert(sizeof(PlanetRecord24)==0x18);
static_assert(offsetof(PlanetRecord24,Position)==4);
static_assert(offsetof(PlanetRecord24,Value)==0x10);
static_assert(offsetof(PlanetRecord24,Flags)==0x14);
struct PlanetRecord16 { PlanetType* Type; std::uint32_t Value, Flags; };
static_assert(sizeof(PlanetRecord16)==0x10);
static_assert(offsetof(PlanetRecord16,Type)==0);
static_assert(offsetof(PlanetRecord16,Value)==8);
static_assert(offsetof(PlanetRecord16,Flags)==0xc);
struct PlanetRecord32 { std::uint32_t Value; std::uint8_t Reserved04[0x14]; struct RecordId* Type; };
struct RecordId { std::uint8_t Reserved00[0x50]; std::uint32_t Id; };
static_assert(sizeof(PlanetRecord32)==0x20);
static_assert(offsetof(PlanetRecord32,Value)==0);
static_assert(offsetof(PlanetRecord32,Type)==0x18);
static_assert(offsetof(RecordId,Id)==0x50);
struct IdentityMember { std::uint8_t Reserved00[0x18]; std::uint64_t Identity; };
static_assert(offsetof(IdentityMember,Identity)==0x18);
struct TimedPayload { std::uint8_t Storage[0x30]; };
struct PlanetListNode { PlanetListNode* Next; PlanetListNode* Previous; std::uint32_t Key, Value, Flags, Reserved1c; TimedPayload Timed; };
static_assert(offsetof(PlanetListNode,Next)==0);
static_assert(offsetof(PlanetListNode,Key)==0x10);
static_assert(offsetof(PlanetListNode,Value)==0x14);
static_assert(offsetof(PlanetListNode,Flags)==0x18);
static_assert(offsetof(PlanetListNode,Timed)==0x20);
struct PlanetList { PlanetListNode* Head; std::uint64_t Size; };
static_assert(offsetof(PlanetList,Head)==0);
struct PlanetTypeNode { PlanetTypeNode* Next; PlanetTypeNode* Previous; std::uint32_t Value, Flags; PlanetType* Type; std::uint32_t Count, Extra; };
static_assert(offsetof(PlanetTypeNode,Next)==0);
static_assert(offsetof(PlanetTypeNode,Value)==0x10);
static_assert(offsetof(PlanetTypeNode,Flags)==0x14);
static_assert(offsetof(PlanetTypeNode,Type)==0x18);
static_assert(offsetof(PlanetTypeNode,Count)==0x20);
static_assert(offsetof(PlanetTypeNode,Extra)==0x24);
struct TimedListNode { TimedListNode* Next; TimedListNode* Previous; TimedPayload Timed; };
static_assert(offsetof(TimedListNode,Next)==0);
static_assert(offsetof(TimedListNode,Timed)==0x10);
struct TimedTreeNode { TimedTreeNode* Left; TimedTreeNode* Parent; TimedTreeNode* Right; std::uint8_t Color, Nil; std::uint8_t Reserved1a[6]; std::uint32_t Key; std::uint32_t Reserved24; game_stl::Vector<TimedPayload> Values; };
static_assert(offsetof(TimedTreeNode,Left)==0);
static_assert(offsetof(TimedTreeNode,Parent)==8);
static_assert(offsetof(TimedTreeNode,Right)==0x10);
static_assert(offsetof(TimedTreeNode,Nil)==0x19);
static_assert(offsetof(TimedTreeNode,Key)==0x20);
static_assert(offsetof(TimedTreeNode,Values)==0x28);
struct ValueTreeNode { ValueTreeNode* Left; ValueTreeNode* Parent; ValueTreeNode* Right; std::uint8_t Color, Nil; std::uint8_t Reserved1a[2]; std::uint32_t Key, Value; };
static_assert(offsetof(ValueTreeNode,Left)==0);
static_assert(offsetof(ValueTreeNode,Parent)==8);
static_assert(offsetof(ValueTreeNode,Right)==0x10);
static_assert(offsetof(ValueTreeNode,Nil)==0x19);
static_assert(offsetof(ValueTreeNode,Key)==0x1c);
static_assert(offsetof(ValueTreeNode,Value)==0x20);
struct PlanetRecordTree { std::uint8_t Storage[0x10]; };
struct FlagKeyList { std::uint8_t Storage[0x18]; };
struct SavedRecord24 { std::uint64_t Key; std::uint32_t Value, Flags, Extra, Reserved14; };
static_assert(sizeof(SavedRecord24)==0x18);
static_assert(offsetof(SavedRecord24,Key)==0);
static_assert(offsetof(SavedRecord24,Value)==8);
static_assert(offsetof(SavedRecord24,Flags)==0xc);
static_assert(offsetof(SavedRecord24,Extra)==0x10);
struct SavedRecord16 { std::uint64_t Key; std::uint32_t Value, Reserved0c; };
static_assert(sizeof(SavedRecord16)==0x10);
static_assert(offsetof(SavedRecord16,Value)==8);
template<class Node> Node* Tree_Next(Node* n) {
    if(!n->Right->Nil) { n=n->Right; while(!n->Left->Nil) n=n->Left; }
    else { auto* parent=n->Parent; while(!parent->Nil && n==parent->Right) { n=parent; parent=parent->Parent; } n=parent; }
    return n;
}
struct PlanetaryDataPack {
    std::uint8_t Reserved0[0x10];
    PlanetRecord24* Records;
    std::int32_t RecordCount;
    std::uint8_t Reserved1c[0xc];
    PlanetRecord16* Types;
    std::int32_t TypeCount;
    std::uint8_t Reserved34[0x24];
    PlanetRecord32* Units;
    std::int32_t UnitCount;
    std::uint8_t Reserved64[0x4];
    std::uint32_t Value68;
    std::uint32_t Value6c;
    std::uint32_t Value70;
    std::uint32_t Value74;
    std::uint8_t Reserved78[0x20];
    std::uint32_t Chunk12Value;
    std::uint32_t Chunk14Value;
    PlanetRecordTree RecordTree;
    std::uint8_t Reservedb0[0x18];
    std::uint64_t* ArrayA;
    std::int32_t ArrayACount;
    std::uint8_t Reservedd4[0xc];
    std::uint64_t* ArrayB;
    std::int32_t ArrayBCount;
    std::uint8_t Reservedec[0xc];
    std::uint64_t* ArrayC;
    std::int32_t ArrayCCount;
    std::uint8_t Reserved104[0xc];
    std::uint64_t* ArrayF;
    std::int32_t ArrayFCount;
    std::uint8_t Reserved11c[0x4];
    std::uint32_t Chunk8Value;
    std::uint32_t Chunk9Value;
    PlanetType* Primary;
    std::int32_t PrimaryCount;
    std::uint8_t Reserved134[0x4];
    std::uint32_t ChunkDValue;
    std::uint32_t ChunkEValue;
    PlanetType* Secondary;
    std::int32_t SecondaryCount;
    std::uint8_t Reserved14c[0xc];
    std::uint64_t* ArrayE;
    std::int32_t ArrayECount;
    std::uint8_t Reserved164[0xc];
    std::uint64_t* ArrayD;
    std::int32_t ArrayDCount;
    std::uint8_t Reserved17c[0x2c];
    std::uint32_t Chunk15Value;
    std::uint8_t Reserved1ac[0xc];
    PlanetList** Lists;
    std::int32_t ListCount;
    std::uint8_t Reserved1c4[0x5];
    std::uint8_t Chunk11Value;
    std::uint8_t Reserved1ca[0x6];
    IdentityMember* IdentityOwner;
    std::uint32_t Chunk1CValue;
    std::uint8_t Reserved1dc[0x4];
    game_stl::String Name;
    std::uint32_t Chunk1EValue;
    std::uint32_t Chunk1FValue;
    std::uint32_t Chunk4DValue;
    std::uint32_t Chunk4EValue;
    std::uint8_t Chunk35Value;
    std::uint8_t Reserved211[0x7];
    PlanetType* FirstType;
    PlanetType* SecondType;
    std::uint32_t Chunk21Value;
    std::uint32_t Chunk22Value;
    std::uint32_t Chunk30Value;
    std::uint32_t Chunk31Value;
    std::uint32_t Chunk25Value;
    std::uint8_t Reserved23c[0x4];
    PlanetTypeNode* TypeHead;
    std::uint8_t Reserved248[0x8];
    FlagKeyList FirstFlags;
    TimedListNode* TimedHead;
    std::uint8_t Reserved270[0x18];
    FlagKeyList SecondFlags;
    std::uint32_t Chunk36Value;
    std::uint32_t Chunk6BValue;
    TimedTreeNode* TimedTree;
    std::uint8_t Reserved2b0[0x18];
    std::uint8_t Chunk2FValue;
    std::uint8_t Chunk3CValue;
    std::uint8_t Reserved2ca[0x6];
    ValueTreeNode* ValueTree;
    std::uint8_t Reserved2d8[0x8];
    std::uint8_t Chunk4CValue;
    std::uint8_t Chunk6CValue;
    std::uint8_t Chunk51Value;
    std::uint8_t Chunk52Value;
    std::uint8_t Chunk6AValue;
    std::uint8_t Reserved2e5[0x3];
    std::uint32_t Chunk53Value;
    std::uint32_t Chunk54Value;
    std::uint32_t Chunk65Value;
    std::uint32_t Chunk67Value;
    std::uint32_t Chunk68Value;
    std::uint8_t Reserved2fc[0x4];
    std::uint64_t Chunk57Value;
    std::uint32_t Chunk58Value;
    std::uint32_t Chunk59Value;
    std::uint32_t Chunk5AValue;
    std::uint32_t Chunk5ASecondValue;
    std::uint32_t Chunk5CValue;
    std::uint32_t Chunk5DValue;
    game_stl::Vector<SavedRecord24> SavedRecords;
    game_stl::Vector<SavedRecord16> SavedValues;
    std::uint32_t Chunk66Value;
};
static_assert(offsetof(PlanetaryDataPack,Records)==0x10);
static_assert(offsetof(PlanetaryDataPack,RecordCount)==0x18);
static_assert(offsetof(PlanetaryDataPack,Types)==0x28);
static_assert(offsetof(PlanetaryDataPack,TypeCount)==0x30);
static_assert(offsetof(PlanetaryDataPack,Units)==0x58);
static_assert(offsetof(PlanetaryDataPack,UnitCount)==0x60);
static_assert(offsetof(PlanetaryDataPack,Value68)==0x68);
static_assert(offsetof(PlanetaryDataPack,Value6c)==0x6c);
static_assert(offsetof(PlanetaryDataPack,Value70)==0x70);
static_assert(offsetof(PlanetaryDataPack,Value74)==0x74);
static_assert(offsetof(PlanetaryDataPack,Chunk12Value)==0x98);
static_assert(offsetof(PlanetaryDataPack,Chunk14Value)==0x9c);
static_assert(offsetof(PlanetaryDataPack,RecordTree)==0xa0);
static_assert(offsetof(PlanetaryDataPack,ArrayA)==0xc8);
static_assert(offsetof(PlanetaryDataPack,ArrayACount)==0xd0);
static_assert(offsetof(PlanetaryDataPack,ArrayB)==0xe0);
static_assert(offsetof(PlanetaryDataPack,ArrayBCount)==0xe8);
static_assert(offsetof(PlanetaryDataPack,ArrayC)==0xf8);
static_assert(offsetof(PlanetaryDataPack,ArrayCCount)==0x100);
static_assert(offsetof(PlanetaryDataPack,ArrayF)==0x110);
static_assert(offsetof(PlanetaryDataPack,ArrayFCount)==0x118);
static_assert(offsetof(PlanetaryDataPack,Chunk8Value)==0x120);
static_assert(offsetof(PlanetaryDataPack,Chunk9Value)==0x124);
static_assert(offsetof(PlanetaryDataPack,Primary)==0x128);
static_assert(offsetof(PlanetaryDataPack,PrimaryCount)==0x130);
static_assert(offsetof(PlanetaryDataPack,ChunkDValue)==0x138);
static_assert(offsetof(PlanetaryDataPack,ChunkEValue)==0x13c);
static_assert(offsetof(PlanetaryDataPack,Secondary)==0x140);
static_assert(offsetof(PlanetaryDataPack,SecondaryCount)==0x148);
static_assert(offsetof(PlanetaryDataPack,ArrayE)==0x158);
static_assert(offsetof(PlanetaryDataPack,ArrayECount)==0x160);
static_assert(offsetof(PlanetaryDataPack,ArrayD)==0x170);
static_assert(offsetof(PlanetaryDataPack,ArrayDCount)==0x178);
static_assert(offsetof(PlanetaryDataPack,Chunk15Value)==0x1a8);
static_assert(offsetof(PlanetaryDataPack,Lists)==0x1b8);
static_assert(offsetof(PlanetaryDataPack,ListCount)==0x1c0);
static_assert(offsetof(PlanetaryDataPack,Chunk11Value)==0x1c9);
static_assert(offsetof(PlanetaryDataPack,IdentityOwner)==0x1d0);
static_assert(offsetof(PlanetaryDataPack,Chunk1CValue)==0x1d8);
static_assert(offsetof(PlanetaryDataPack,Name)==0x1e0);
static_assert(offsetof(PlanetaryDataPack,Chunk1EValue)==0x200);
static_assert(offsetof(PlanetaryDataPack,Chunk1FValue)==0x204);
static_assert(offsetof(PlanetaryDataPack,Chunk4DValue)==0x208);
static_assert(offsetof(PlanetaryDataPack,Chunk4EValue)==0x20c);
static_assert(offsetof(PlanetaryDataPack,Chunk35Value)==0x210);
static_assert(offsetof(PlanetaryDataPack,FirstType)==0x218);
static_assert(offsetof(PlanetaryDataPack,SecondType)==0x220);
static_assert(offsetof(PlanetaryDataPack,Chunk21Value)==0x228);
static_assert(offsetof(PlanetaryDataPack,Chunk22Value)==0x22c);
static_assert(offsetof(PlanetaryDataPack,Chunk30Value)==0x230);
static_assert(offsetof(PlanetaryDataPack,Chunk31Value)==0x234);
static_assert(offsetof(PlanetaryDataPack,Chunk25Value)==0x238);
static_assert(offsetof(PlanetaryDataPack,TypeHead)==0x240);
static_assert(offsetof(PlanetaryDataPack,FirstFlags)==0x250);
static_assert(offsetof(PlanetaryDataPack,TimedHead)==0x268);
static_assert(offsetof(PlanetaryDataPack,SecondFlags)==0x288);
static_assert(offsetof(PlanetaryDataPack,Chunk36Value)==0x2a0);
static_assert(offsetof(PlanetaryDataPack,Chunk6BValue)==0x2a4);
static_assert(offsetof(PlanetaryDataPack,TimedTree)==0x2a8);
static_assert(offsetof(PlanetaryDataPack,Chunk2FValue)==0x2c8);
static_assert(offsetof(PlanetaryDataPack,Chunk3CValue)==0x2c9);
static_assert(offsetof(PlanetaryDataPack,ValueTree)==0x2d0);
static_assert(offsetof(PlanetaryDataPack,Chunk4CValue)==0x2e0);
static_assert(offsetof(PlanetaryDataPack,Chunk6CValue)==0x2e1);
static_assert(offsetof(PlanetaryDataPack,Chunk51Value)==0x2e2);
static_assert(offsetof(PlanetaryDataPack,Chunk52Value)==0x2e3);
static_assert(offsetof(PlanetaryDataPack,Chunk6AValue)==0x2e4);
static_assert(offsetof(PlanetaryDataPack,Chunk53Value)==0x2e8);
static_assert(offsetof(PlanetaryDataPack,Chunk54Value)==0x2ec);
static_assert(offsetof(PlanetaryDataPack,Chunk65Value)==0x2f0);
static_assert(offsetof(PlanetaryDataPack,Chunk67Value)==0x2f4);
static_assert(offsetof(PlanetaryDataPack,Chunk68Value)==0x2f8);
static_assert(offsetof(PlanetaryDataPack,Chunk57Value)==0x300);
static_assert(offsetof(PlanetaryDataPack,Chunk58Value)==0x308);
static_assert(offsetof(PlanetaryDataPack,Chunk59Value)==0x30c);
static_assert(offsetof(PlanetaryDataPack,Chunk5AValue)==0x310);
static_assert(offsetof(PlanetaryDataPack,Chunk5ASecondValue)==0x314);
static_assert(offsetof(PlanetaryDataPack,Chunk5CValue)==0x318);
static_assert(offsetof(PlanetaryDataPack,Chunk5DValue)==0x31c);
static_assert(offsetof(PlanetaryDataPack,SavedRecords)==0x320);
static_assert(offsetof(PlanetaryDataPack,SavedValues)==0x338);
static_assert(offsetof(PlanetaryDataPack,Chunk66Value)==0x350);
}
namespace leaf {
std::uint32_t PlanetaryDataPackClass_Save_RM(void* self,void* output) {
    auto* s=static_cast<PlanetaryDataPack*>(self); auto* writer=static_cast<ChunkWriterClass*>(output); SaveMicro w{writer};
    std::uint32_t value6c=s->Value6c,value68=s->Value68,value70=s->Value70,value74=s->Value74;
    std::uint32_t primary=s->PrimaryCount>0 && s->Primary?s->Primary->Id:0;
    std::uint32_t secondary=s->SecondaryCount>0 && s->Secondary?s->Secondary->Id:0;
    w.Begin(0);
    { const auto count=s->ArrayACount; w.Begin(0x5); for(std::int32_t i=0;i<count;++i) w.Micro(4,s->ArrayA+i,8); w.End(); }
    { const auto count=s->ArrayBCount; w.Begin(0x6); for(std::int32_t i=0;i<count;++i) w.Micro(4,s->ArrayB+i,8); w.End(); }
    { const auto count=s->ArrayCCount; w.Begin(0x13); for(std::int32_t i=0;i<count;++i) w.Micro(4,s->ArrayC+i,8); w.End(); }
    { const auto count=s->ArrayDCount; w.Begin(0x2b); for(std::int32_t i=0;i<count;++i) w.Micro(4,s->ArrayD+i,8); w.End(); }
    { const auto count=s->ArrayECount; w.Begin(0x2c); for(std::int32_t i=0;i<count;++i) w.Micro(4,s->ArrayE+i,8); w.End(); }
    w.End(); w.Begin(1);
    for(std::int32_t i=0;i<s->ArrayFCount;++i) {
        auto* type=reinterpret_cast<PlanetType*>(s->ArrayF[i]); std::uint32_t id=type?type->Id:0; w.Micro(0x42,&id,4);
    }
    w.Micro(0x2,&value68,4);
    w.Micro(0x3,&value70,4);
    w.Micro(0x26,&value6c,4);
    w.Micro(0x27,&value74,4);
    w.Micro(0x11,&s->Chunk11Value,1);
    w.Micro(0x15,&s->Chunk15Value,4);
    w.Text(0x1d,s->Name.c_str());
    w.Micro(0x1e,&s->Chunk1EValue,4);
    w.Micro(0x1f,&s->Chunk1FValue,4);
    w.Micro(0x4d,&s->Chunk4DValue,4);
    w.Micro(0x4e,&s->Chunk4EValue,4);
    w.Micro(0x35,&s->Chunk35Value,1);
    w.Micro(0x2f,&s->Chunk2FValue,1);
    w.Micro(0x36,&s->Chunk36Value,4);
    w.Micro(0x3c,&s->Chunk3CValue,1);
    w.Micro(0x6b,&s->Chunk6BValue,4);
    std::uint64_t identity=s->IdentityOwner?reinterpret_cast<std::uintptr_t>(&s->IdentityOwner->Identity):0;
    w.Micro(0x1b,&identity,8);
    foundation::note_saved_identity(identity);
    std::uint32_t firstType=s->FirstType?s->FirstType->Id:0;
    w.Micro(0x3e,&firstType,4);
    std::uint32_t secondType=s->SecondType?s->SecondType->Id:0;
    w.Micro(0x3f,&secondType,4);
    w.Micro(0x21,&s->Chunk21Value,4);
    w.Micro(0x22,&s->Chunk22Value,4);
    w.Micro(0x30,&s->Chunk30Value,4);
    w.Micro(0x31,&s->Chunk31Value,4);
    w.Micro(0x25,&s->Chunk25Value,4);
    w.Micro(0x7,&s->PrimaryCount,4);
    w.Micro(0x8,&s->Chunk8Value,4);
    w.Micro(0x9,&s->Chunk9Value,4);
    w.Micro(0x19,&primary,4);
    w.Micro(0xc,&s->SecondaryCount,4);
    w.Micro(0xd,&s->ChunkDValue,4);
    w.Micro(0xe,&s->ChunkEValue,4);
    w.Micro(0x1a,&secondary,4);
    std::int32_t countSnapshot=s->RecordCount;
    w.Micro(0x3b,&countSnapshot,4);
    countSnapshot=s->TypeCount;
    w.Micro(0x48,&countSnapshot,4);
    w.Micro(0x12,&s->Chunk12Value,4);
    w.Micro(0x14,&s->Chunk14Value,4);
    w.Micro(0x1c,&s->Chunk1CValue,4);
    w.Micro(0x4c,&s->Chunk4CValue,1);
    w.Micro(0x6c,&s->Chunk6CValue,1);
    w.Micro(0x51,&s->Chunk51Value,1);
    w.Micro(0x52,&s->Chunk52Value,1);
    w.Micro(0x6a,&s->Chunk6AValue,1);
    w.Micro(0x53,&s->Chunk53Value,4);
    w.Micro(0x54,&s->Chunk54Value,4);
    w.Micro(0x67,&s->Chunk67Value,4);
    w.Micro(0x68,&s->Chunk68Value,4);
    w.Micro(0x57,&s->Chunk57Value,8);
    w.Micro(0x58,&s->Chunk58Value,4);
    w.Micro(0x59,&s->Chunk59Value,4);
    w.Micro(0x5a,&s->Chunk5AValue,4);
    w.Micro(0x5a,&s->Chunk5ASecondValue,4);
    w.Micro(0x5c,&s->Chunk5CValue,4);
    w.Micro(0x5d,&s->Chunk5DValue,4);
    w.Micro(0x65,&s->Chunk65Value,4);
    w.Micro(0x66,&s->Chunk66Value,4);
    w.End();
    w.Begin(2);
    std::int32_t unitCount=s->UnitCount; w.Micro(0x16,&unitCount,4);
    for(std::int32_t i=0;i<unitCount;++i) {
        std::uint32_t id=s->Units[i].Type->Id; w.Micro(0x18,&id,4);
        std::uint32_t value=s->Units[i].Value; w.Micro(0x17,&value,4);
    }
    w.End(); w.Begin(3); w.Success&=Save_Record_Tree_KZ(&s->RecordTree,writer); w.End(); w.Begin(4);
    for(std::int32_t i=0;i<s->ListCount;++i) {
        w.Begin(6); auto* list=s->Lists[i];
        if(!writer) w.Success=0;
        else {
            w.Begin(0);
            for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
                w.Begin(1); w.Begin(0); w.Micro(0,&node->Key,4); w.Micro(1,&node->Value,4); w.Micro(2,&node->Flags,4); w.End();
                w.Begin(1); w.Success&=static_cast<std::uint8_t>(Save_Timed_Type_CA(&node->Timed,writer)); w.End(); w.End();
            }
            w.End();
        }
        w.End();
    }
    w.End(); w.Begin(7);
    for(auto* node=s->TypeHead->Next;node!=s->TypeHead;node=node->Next) {
        w.Begin(8); std::uint32_t id=node->Type->Id; w.Micro(0x28,&id,4);
        w.Micro(0x29,&node->Value,4); w.Micro(0x50,&node->Flags,4); w.Micro(0x2a,&node->Count,4); w.Micro(0x69,&node->Extra,4); w.End();
    }
    w.End(); w.Begin(9); w.Success&=static_cast<std::uint8_t>(Save_Flag_Key_List_KX(&s->FirstFlags,writer)); w.End();
    w.Begin(10); w.Success&=static_cast<std::uint8_t>(Save_Flag_Key_List_KX(&s->SecondFlags,writer)); w.End();
    w.Begin(0xb);
    if(!writer) w.Success=0;
    else {
        w.Begin(0);
        for(auto* node=s->TimedHead->Next;node!=s->TimedHead;node=node->Next) {
            w.Begin(1); w.Success&=Save_Timed_Record_CO(&node->Timed,writer); w.End();
        }
        w.End();
    }
    w.End(); w.Begin(0xc);
    if(!writer) w.Success=0;
    else {
        w.Begin(0);
        for(auto* node=s->TimedTree->Left;node!=s->TimedTree;node=Tree_Next(node)) {
            if(node->Values.First!=node->Values.Last) {
                w.Begin(1); w.Begin(2); w.Micro(0,&node->Key,4); w.End();
                for(auto* value=node->Values.First;value!=node->Values.Last;++value) {
                    w.Begin(3); w.Success&=Save_Timed_Record_CO(value,writer); w.End();
                }
                w.End();
            }
        }
        w.End();
    }
    w.End();
    for(std::int32_t i=0;i<s->RecordCount;++i) {
        w.Begin(0xd); auto* record=s->Records+i;
        w.Micro(0x37,&record->Kind,4);
        w.Success&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0x38));
        w.Success&=static_cast<std::uint8_t>(writer->Write(&record->Position.X,4,nullptr));
        w.Success&=static_cast<std::uint8_t>(writer->Write(&record->Position.Y,4,nullptr));
        w.Success&=static_cast<std::uint8_t>(writer->Write(&record->Position.Z,4,nullptr));
        w.Success&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        w.Micro(0x39,&record->Value,4); w.Micro(0x3a,&record->Flags,4); w.End();
    }
    for(std::int32_t i=0;i<s->TypeCount;++i) {
        w.Begin(0x10);
        if(!writer) w.Success=0;
        else {
            auto* record=s->Types+i; std::uint32_t id=record->Type?record->Type->Id:0;
            w.Micro(0x49,&id,4); w.Micro(0x4b,&record->Value,4); w.Micro(0x4f,&record->Flags,4);
        }
        w.End();
    }
    w.Begin(0xe);
    for(auto* node=s->ValueTree->Left;node!=s->ValueTree;node=Tree_Next(node)) {
        w.Begin(0xf); w.Micro(0x43,&node->Key,4); w.Micro(0x44,&node->Value,4); w.End();
    }
    w.End(); w.Begin(0x5e);
    std::int32_t count=static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(s->SavedValues.Last)-reinterpret_cast<std::intptr_t>(s->SavedValues.First))>>4);
    w.Micro(0x5f,&count,4);
    for(std::int32_t i=0;i<count;++i) { std::uint32_t value=s->SavedValues.First[i].Value; w.Micro(0x60,&value,4); }
    w.End();
    if((reinterpret_cast<std::intptr_t>(s->SavedRecords.Last)-reinterpret_cast<std::intptr_t>(s->SavedRecords.First))/24!=0) {
        std::uint32_t i=0;
        do {
            w.Begin(0x11); auto* record=s->SavedRecords.First+i;
            w.Micro(0x61,&record->Key,8); w.Micro(0x62,&record->Value,4); w.Micro(0x63,&record->Flags,4); w.Micro(0x64,&record->Extra,4); w.End();
            ++i;
        } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(s->SavedRecords.Last)-reinterpret_cast<std::intptr_t>(s->SavedRecords.First))/24));
    }
    return w.Success;
}
REIMPL_REPLACE(0x1404bbef0,leaf::PlanetaryDataPackClass_Save_RM);
}
