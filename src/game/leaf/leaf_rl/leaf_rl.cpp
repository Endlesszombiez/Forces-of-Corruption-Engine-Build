#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/leaf/leaf_am/ability_type_match.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/gui_manager.hpp"
#include "game/gui/texture_configuration.hpp"
#include "game/render/atlas_index.hpp"
// leaf_rl: original names unknown unless identified by existing recovered interfaces.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_rl/leaf_api_rl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_rf/leaf_api_rf.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>

namespace {
using String = game_stl::String;
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
struct EvaluatorRL { std::uint8_t pad[0xa8]; std::uint32_t A, C, B, D; };
FIELD(EvaluatorRL,A,0xa8); FIELD(EvaluatorRL,B,0xb0); FIELD(EvaluatorRL,C,0xac); FIELD(EvaluatorRL,D,0xb4);
struct ColorRL { float R,G,B,A; };
static_assert(sizeof(ColorRL)==16);
struct ColorNodeRL { ColorNodeRL* Next; ColorNodeRL* Prev; std::uint32_t Key, Value; };
FIELD(ColorNodeRL,Key,0x10); FIELD(ColorNodeRL,Value,0x14);
struct ColoredRegionRL { std::uint8_t pad[0x3c]; ColorRL Color; std::uint8_t gap[0xc]; ColorNodeRL* Head; };
FIELD(ColoredRegionRL,Color,0x3c); FIELD(ColoredRegionRL,Head,0x58);
struct ColorMapRL { std::uint32_t Traits; float MaxLoad; ColorNodeRL* Head; std::uint64_t Count; ColorNodeRL** Buckets; void* End; void* Capacity; std::uint64_t Mask, BucketCount; };
FIELD(ColorMapRL,Head,8); FIELD(ColorMapRL,Buckets,0x18); FIELD(ColorMapRL,Mask,0x30);
struct ColorOwnerRL { std::uint8_t pad[0x3a0]; ColoredRegionRL** First; ColoredRegionRL** Last; void* Capacity; ColorMapRL Map; };
FIELD(ColorOwnerRL,First,0x3a0); FIELD(ColorOwnerRL,Last,0x3a8); FIELD(ColorOwnerRL,Map,0x3b8);
struct InsertRL { ColorNodeRL* Node; bool Inserted; };
static_assert(sizeof(InsertRL)==0x10);
std::int32_t TruncateRL(float f) { return _mm_cvttss_si32(_mm_set_ss(f)); }
std::uint32_t PackRL(const ColorRL& c) {
    return (static_cast<std::uint32_t>(TruncateRL(c.B*255.0f))&255) + ((static_cast<std::uint32_t>(TruncateRL(c.G*255.0f))&255)<<8)
        + (static_cast<std::uint32_t>(TruncateRL(c.A*255.0f))<<24) + ((static_cast<std::uint32_t>(TruncateRL(c.R*255.0f))&255)<<16);
}
struct VecRL { float X,Y,Z; };
static_assert(sizeof(VecRL)==12);
struct VecLocalRL { VecRL Value; std::uint32_t Padding; };
static_assert(sizeof(VecLocalRL)==16); // Each original by-address vector occupies a 0x10 stack slot.
struct HeroMotionRL { std::uint8_t pad[0x18]; void* First; void* Second; std::uint8_t gap[0x40]; VecRL End1,End2,Start1,Start2,Angles1,Angles2; std::int32_t BeginFrame,EndFrame; };
FIELD(HeroMotionRL,First,0x18); FIELD(HeroMotionRL,Second,0x20); FIELD(HeroMotionRL,End1,0x68); FIELD(HeroMotionRL,End2,0x74);
FIELD(HeroMotionRL,Start1,0x80); FIELD(HeroMotionRL,Start2,0x8c); FIELD(HeroMotionRL,Angles1,0x98); FIELD(HeroMotionRL,Angles2,0xa4);
FIELD(HeroMotionRL,BeginFrame,0xb0); FIELD(HeroMotionRL,EndFrame,0xb4);
VecRL BlendRL(const VecRL& a,const VecRL& b,float t) { return {(a.X-b.X)*t+b.X,b.Y+(a.Y-b.Y)*t,b.Z+(a.Z-b.Z)*t}; }
struct PlanetEventRL { std::uint8_t pad[0x18]; String Name; std::uint8_t gap[0x17]; std::uint8_t Empty; std::uint8_t gap2[0x328]; game_stl::Vector<String> Planets; };
FIELD(PlanetEventRL,Name,0x18); FIELD(PlanetEventRL,Empty,0x4f); FIELD(PlanetEventRL,Planets,0x378);
void RemovePlanetRL(PlanetEventRL* self,const String* name,bool advanceAfterErase) {
    auto* current=self->Planets.First;
    while(current!=self->Planets.Last) {
        String copy;
        copy.Size=current->Size;
        if(copy.Size<16) { copy.Capacity=15; std::memcpy(copy.Buffer,current->c_str(),16); }
        else { copy.Capacity=(copy.Size|15); if(copy.Capacity>0x7fffffffffffffffULL) copy.Capacity=0x7fffffffffffffffULL;
            copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity+1)); std::memmove(copy.Pointer,current->c_str(),copy.Size+1); }
        if(copy.Size==name->Size && std::memcmp(copy.c_str(),name->c_str(),copy.Size)==0) {
            leaf::Story_Log_Printf_NL("EVENT %s, removing planet %s\015\012",self->Name.c_str(),name->c_str());
            for(auto* next=current+1; next!=self->Planets.Last; ++next) {
                auto* destination=next-1;
                game_stl::Tidy(destination);
                std::memcpy(destination->Buffer,next->Buffer,16); destination->Size=next->Size; destination->Capacity=next->Capacity;
                next->Size=0; next->Capacity=15; next->Buffer[0]=0;
            }
            game_stl::Tidy(self->Planets.Last-1); --self->Planets.Last;
            if(self->Planets.First==self->Planets.Last) { self->Empty=1; game_stl::Tidy(&copy); return; }
            if(advanceAfterErase) ++current;
        } else ++current;
        game_stl::Tidy(&copy);
    }
}
std::uint64_t HashRL(std::uint32_t key) {
    const auto n=(key^0xdeadbeefU)&0x7fffffffU;
    auto h=static_cast<std::int32_t>((n%127773)*16807-(n/127773)*2836);
    if(h<0) h=static_cast<std::int32_t>(static_cast<std::uint32_t>(h)+0x7fffffffU);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(h));
}
struct HashNodeRL { HashNodeRL* Next; HashNodeRL* Prev; std::uint32_t Key; std::uint32_t Extra; std::uint64_t Value; };
FIELD(HashNodeRL,Key,0x10); FIELD(HashNodeRL,Value,0x18); static_assert(sizeof(HashNodeRL)==0x20);
struct HashRLLayout { std::uint32_t Traits; float MaxLoad; HashNodeRL* Head; std::uint64_t Count; HashNodeRL** Buckets; void* End; void* Capacity; std::uint64_t Mask,BucketCount; };
FIELD(HashRLLayout,MaxLoad,4); FIELD(HashRLLayout,Head,8); FIELD(HashRLLayout,Count,0x10); FIELD(HashRLLayout,Buckets,0x18); FIELD(HashRLLayout,Mask,0x30); FIELD(HashRLLayout,BucketCount,0x38);
struct HashValueRL { std::uint32_t Key,Extra; std::uint64_t Value; };
struct HashResultRL { HashNodeRL* Node; bool Inserted; };
static_assert(sizeof(HashResultRL)==0x10);
// Spatial grid records are packed to the observed 0x1c stride.
struct ObstacleRL { std::uint8_t pad[0x3a0]; std::uint8_t Flags; };
FIELD(ObstacleRL,Flags,0x3a0);
struct ObstacleListRL { ObstacleRL** Data; std::uint8_t pad[0x20]; std::int8_t Count; };
FIELD(ObstacleListRL,Data,0); FIELD(ObstacleListRL,Count,0x28);
#pragma pack(push, 1)
struct CellRL { ObstacleListRL* Objects; std::uint8_t pad[0xc]; std::uint8_t Flags; std::uint8_t tail[7]; };
#pragma pack(pop)
static_assert(sizeof(CellRL)==0x1c); FIELD(CellRL,Flags,0x14);
struct BoundsRL { std::uint8_t pad[0x14]; float Radius; }; FIELD(BoundsRL,Radius,0x14);
struct ClearanceTypeRL { std::uint8_t pad[0x1b68]; float Clearance; }; FIELD(ClearanceTypeRL,Clearance,0x1b68);
struct ClearanceObjectRL { std::uint8_t pad[0x298]; ClearanceTypeRL* Type; }; FIELD(ClearanceObjectRL,Type,0x298);
struct ClearanceOwnerRL { std::uint8_t pad[0x28]; ClearanceObjectRL* Object; }; FIELD(ClearanceOwnerRL,Object,0x28);
struct PositionRL { std::uint8_t pad[0x78]; float X,Y; }; FIELD(PositionRL,X,0x78); FIELD(PositionRL,Y,0x7c);
}
namespace leaf {
std::uint32_t Load_Evaluator_Fields_RL(void* object,ChunkReaderClass* reader) {
    auto* self=static_cast<EvaluatorRL*>(object);
    if(reader->Cur_Chunk_Id()!=0x20000) { PlayerPerceptualEvaluatorClass_Load_RF(object,reader); return 1; }
    std::uint32_t result=1;
    while(reader->Open_Micro_Chunk()) {
        std::uint32_t* field=nullptr;
        switch(reader->Cur_Micro_Chunk_Id()) { case 0:field=&self->A;break; case 1:field=&self->B;break; case 2:field=&self->C;break; case 3:field=&self->D;break; default:result=0;break; }
        if(field) reader->Read(field,4,nullptr);
        reader->Close_Micro_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x14066ccd0,leaf::Load_Evaluator_Fields_RL);
void Rebuild_Region_Colors_RL(void* object) {
    auto* self=static_cast<ColorOwnerRL*>(object);
    Clear_Identity_Map_Node18(&self->Map);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(self->Last-self->First);++i) {
        auto* region=self->First[i];
        for(auto* n=region->Head->Next;n!=region->Head;n=n->Next) {
            struct Pair { std::uint32_t Key,Value; } pair{n->Key,PackRL(region->Color)};
            InsertRL insertion;
            Insert_Unsigned_Dword_NG(&self->Map,&insertion,&pair);
            if(!insertion.Inserted) {
                ColorRL color;
                Float4_Set_One(reinterpret_cast<float*>(&color));
                auto* target=insertion.Node;
                Unpack_ARGB_To_Floats(reinterpret_cast<float*>(&color),target->Value);
                ColorRL temporary;
                reimpl::original<float*(*)(float*,float*,const float*)>(0x1401f97b0)(reinterpret_cast<float*>(&color),reinterpret_cast<float*>(&temporary),reinterpret_cast<const float*>(&region->Color));

                target->Value=PackRL(color);

            }
        }
    }
}
REIMPL_REPLACE(0x1403ba8d0,leaf::Rebuild_Region_Colors_RL);
void Advance_Hero_Motion_RL(void* object,std::int32_t frame) {
    auto* self=static_cast<HeroMotionRL*>(object);
    if(frame<self->BeginFrame || frame>self->EndFrame) return;
    const float ratio=static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)-static_cast<std::uint32_t>(self->BeginFrame)))/static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(self->EndFrame)-static_cast<std::uint32_t>(self->BeginFrame)));
    // minss chooses the second operand for NaN, so NaN remains NaN.
    const float t=ratio<0.0f?0.0f:ratio>1.0f?1.0f:ratio;
    VecLocalRL position; position.Value=BlendRL(self->End1,self->Start1,t);
    Set_Position_Refresh(static_cast<GameObjectClass*>(self->First),reinterpret_cast<float*>(&position),0);
    position.Value=BlendRL(self->End2,self->Start2,t);
    Set_Position_Refresh(static_cast<GameObjectClass*>(self->Second),reinterpret_cast<float*>(&position),0);
    VecLocalRL direction,angles,from,to;
    Direction_To_Euler_BV(&direction,&self->End1,&self->End2);
    from.Value=self->Angles1; to.Value=direction.Value;
    Interpolate_Wrapped_Angles_CM(reinterpret_cast<float*>(&angles),reinterpret_cast<float*>(&from),reinterpret_cast<float*>(&to),t);
    Set_Object_Position_Pair(self->First,reinterpret_cast<float*>(&angles));
    Direction_To_Euler_BV(&direction,&self->End2,&self->End1);
    from.Value=self->Angles2; to.Value=direction.Value;
    VecLocalRL output;
    auto* value=Interpolate_Wrapped_Angles_CM(reinterpret_cast<float*>(&output),reinterpret_cast<float*>(&from),reinterpret_cast<float*>(&to),t);
    angles.Value={value[0],value[1],value[2]};
    Set_Object_Position_Pair(self->Second,reinterpret_cast<float*>(&angles));
    if(frame==self->EndFrame) Begin_Hero_Combat_RJ(object);
}
REIMPL_REPLACE(0x1406acfb0,leaf::Advance_Hero_Motion_RL);
void Remove_All_Planet_Matches_RL(void* self,const void* name) { RemovePlanetRL(static_cast<PlanetEventRL*>(self),static_cast<const String*>(name),false); }
REIMPL_REPLACE(0x14045ceb0,leaf::Remove_All_Planet_Matches_RL);
void Remove_Advancing_Planet_Matches_RL(void* self,const void* name) { RemovePlanetRL(static_cast<PlanetEventRL*>(self),static_cast<const String*>(name),true); }
REIMPL_REPLACE(0x14045d800,leaf::Remove_Advancing_Planet_Matches_RL);
void* Insert_Dword_Record_RL(void* object,void* output,const void* value) {
    auto* self=static_cast<HashRLLayout*>(object); auto* result=static_cast<HashResultRL*>(output); auto* source=static_cast<const HashValueRL*>(value);
    const auto key=source->Key; const auto hash=HashRL(key); auto bucket=hash&self->Mask;
    auto* before=self->Head; auto* node=self->Buckets[bucket*2+1];
    if(node!=self->Head) {
        while(key<node->Key) { before=node; if(node==self->Buckets[bucket*2]) goto insert; node=node->Prev; }
        before=node->Next;
        if(key<=node->Key) {result->Node=node; result->Inserted=false;return output;}
    }
insert:
    if(self->Count==0x7ffffffffffffffULL) { reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x140800768)); __assume(0); }
    node=static_cast<HashNodeRL*>(game_stl::Game_New(0x20));
    node->Key=source->Key; node->Extra=source->Extra; node->Value=source->Value;
    auto count=self->Count;
    if(static_cast<float>(count+1)/static_cast<float>(self->BucketCount)>self->MaxLoad) {
        Grow_Dword_Hash_QQ(self); bucket=hash&self->Mask; before=self->Head;
        auto* scan=self->Buckets[bucket*2+1];
        if(scan!=before) {
            before=scan;
            while(node->Key<before->Key) {if(before==self->Buckets[bucket*2]) goto located; before=before->Prev;}
            before=before->Next;
        }
located: count=self->Count;
    }
    auto* previous=before->Prev; self->Count=count+1;
    node->Next=before;node->Prev=previous;previous->Next=node;before->Prev=node;
    bucket=hash&self->Mask;
    auto*& first=self->Buckets[bucket*2]; auto*& last=self->Buckets[bucket*2+1];
    if(first==self->Head) {first=node;last=node;}
    else if(first==before) first=node;
    else if(last==previous) last=node;
    result->Node=node;result->Inserted=true;return output;
}
REIMPL_REPLACE(0x14052cf30,leaf::Insert_Dword_Record_RL);
bool Check_Spatial_Clearance_RL(void* object,const void* position,float radius) {
    if(!position || radius<=0.0f) return false;
    auto* self=static_cast<ClearanceOwnerRL*>(object); auto* p=static_cast<const PositionRL*>(position);
    const float left=p->X-radius,right=radius+p->X,bottom=p->Y-radius,top=radius+p->Y;
    float dx=engine::modes::Terrain_Grid().Cell_Width,dy=engine::modes::Terrain_Grid().Cell_Height; auto width=engine::modes::Terrain_Grid().Width;
    for(float y=bottom;y<=top;y+=dy) for(float x=left;x<=right;x+=dx) {
        const auto ix=TruncateRL((x+engine::modes::Terrain_Grid().Offset_X)/dx),iy=TruncateRL((y+engine::modes::Terrain_Grid().Offset_Y)/dy);
        if(ix<0 || ix>=width || iy<0 || iy>=engine::modes::Terrain_Grid().Height) continue;
        auto* cell=reinterpret_cast<CellRL*>(engine::modes::Terrain_Grid().Cells)+static_cast<std::int32_t>(static_cast<std::uint32_t>(iy)*static_cast<std::uint32_t>(width)+static_cast<std::uint32_t>(ix));
        if(!cell || !(cell->Flags&4) || !cell->Objects) continue;
        auto* list=cell->Objects;
        for(std::int8_t j=0;j<list->Count;++j) if(!(list->Data[j]->Flags&2)) {
            auto get=[&] { return reimpl::original<ObstacleListRL*(*)(CellRL*)>(0x14063be90)(cell); };
            if(get()->Count>0) {
                std::int32_t k=0;
                do { auto* bounds=static_cast<BoundsRL*>(GameObject_Get_Bounds_PA(get()->Data[static_cast<std::int8_t>(k)]));
                    if(bounds->Radius*2.0f>=self->Object->Type->Clearance) return false;
                    ++k;
                } while(k<get()->Count);
                dx=engine::modes::Terrain_Grid().Cell_Width;dy=engine::modes::Terrain_Grid().Cell_Height;width=engine::modes::Terrain_Grid().Width;
            }
            break;
        }
    }
    return true;
}
REIMPL_REPLACE(0x14063bfc0,leaf::Check_Spatial_Clearance_RL);
} // namespace leaf

namespace {
// Ability fields identified by the validation diagnostics and serialization calls.
struct BonusAbilityRL { std::uint8_t pad[0x18]; String Name; std::uint8_t gap[0x28]; std::uint64_t Categories; std::uint8_t gap2[0x10]; std::int32_t TypeCount; std::uint8_t gap3[0xfc]; float Health,Damage,Energy,Shield,Speed,Defense,Recharge,Range,BuildTime; std::uint8_t gap4[4]; String FactionName; void* Faction; };
FIELD(BonusAbilityRL,Name,0x18); FIELD(BonusAbilityRL,Categories,0x60); FIELD(BonusAbilityRL,TypeCount,0x78);
FIELD(BonusAbilityRL,Health,0x178); FIELD(BonusAbilityRL,Damage,0x17c); FIELD(BonusAbilityRL,Energy,0x180); FIELD(BonusAbilityRL,Shield,0x184); FIELD(BonusAbilityRL,Speed,0x188); FIELD(BonusAbilityRL,Defense,0x18c); FIELD(BonusAbilityRL,Recharge,0x190); FIELD(BonusAbilityRL,Range,0x194); FIELD(BonusAbilityRL,BuildTime,0x198); FIELD(BonusAbilityRL,FactionName,0x1a0); FIELD(BonusAbilityRL,Faction,0x1c0);
struct SaveNameNodeRL { SaveNameNodeRL* Next; SaveNameNodeRL* Prev; String* Name; std::uint32_t Value; };
FIELD(SaveNameNodeRL,Name,0x10); FIELD(SaveNameNodeRL,Value,0x18);
struct GoalSystemRL { std::uint8_t Base[0x38]; std::uint8_t Goals1[0xa0]; std::uint8_t Goals2[0xa0]; std::uint32_t A,B,C; std::uint8_t Flag; std::uint8_t gap[3]; std::uint32_t D,E; std::uint8_t Child[0x98]; SaveNameNodeRL* Names; };
FIELD(GoalSystemRL,Goals1,0x38); FIELD(GoalSystemRL,Goals2,0xd8); FIELD(GoalSystemRL,A,0x178); FIELD(GoalSystemRL,B,0x17c); FIELD(GoalSystemRL,C,0x180); FIELD(GoalSystemRL,Flag,0x184); FIELD(GoalSystemRL,D,0x188); FIELD(GoalSystemRL,E,0x18c); FIELD(GoalSystemRL,Child,0x190); FIELD(GoalSystemRL,Names,0x228);
void SaveMicroRL(ChunkWriterClass* w,std::uint8_t id,const void* p,std::int32_t size,std::uint8_t& success) {
    success &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(id)); success &= static_cast<std::uint8_t>(w->Write(p,size,nullptr)); success &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
}
}
namespace leaf {
void Validate_Bonus_Ability_RL(void* object) {
    auto* self=static_cast<BonusAbilityRL*>(object);
    Validate_Special_Ability_NT(object);
    auto warning=[&](const char* format) {engine::abilities::Warn(format,self->Name.c_str());};
    if(!self->Categories && self->TypeCount<=0) warning("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't affect any units at all.");
    auto check=[&](float& bonus,const char* format) {if(bonus<=-1.0f) {warning(format);bonus=0.0f;}};
    check(self->Health,"Error: (%s) Health_Bonus_Percentage cannot be -1.0 or less.");check(self->Damage,"Error: (%s) Damage_Bonus_Percentage cannot be -1.0 or less.");check(self->Energy,"Error: (%s) Energy_Pool_Bonus_Percentage cannot be -1.0 or less.");check(self->Shield,"Error: (%s) Shield_Bonus_Percentage cannot be -1.0 or less.");check(self->Speed,"Error: (%s) Movement_Speed_Bonus_Percentage cannot be -1.0 or less.");
    check(self->Recharge,"Error: (%s) Ability_Recharge_Bonus_Percentage cannot be -1.0 or less.");check(self->Range,"Error: (%s) Fire_Range_Bonus_Percentage cannot be -1.0 or less.");check(self->BuildTime,"Error: (%s) Tactical_Build_Time_Bonus_Percentage cannot be -1.0 or less.");
    if(self->Defense>1.0f) {warning("Error: (%s) Defense_Bonus_Percentage cannot be 1.0 or greater.");self->Defense=0.0f;}
    if(self->FactionName.Size) {self->Faction=Find_Named_Element_Entry(&engine::factions::Primary(),&self->FactionName);if(!self->Faction) warning("Error: (%s) Unrecognized faction given for Specific_Faction value.");}
}
REIMPL_REPLACE(0x1406f4ff0,leaf::Validate_Bonus_Ability_RL);
std::uint8_t Save_Goal_System_RL(void* object,ChunkWriterClass* writer,std::uint8_t mode) {
    auto* self=static_cast<GoalSystemRL*>(object);
    std::uint8_t success=ServicedAISystemClass_Save(object,writer);
    success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x20000));success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x20003));
    void* identity=object; SaveMicroRL(writer,7,&identity,8,success);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    SaveMicroRL(writer,0,&self->A,4,success);SaveMicroRL(writer,1,&self->B,4,success);SaveMicroRL(writer,2,&self->C,4,success);
    SaveMicroRL(writer,3,&self->Flag,1,success);SaveMicroRL(writer,4,&self->D,4,success);SaveMicroRL(writer,8,&self->E,4,success);
    success &= static_cast<std::uint8_t>(writer->End_Chunk());success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x20001));
    success &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Categorized_Goals_QM(self->Goals1,writer,mode)));success &= static_cast<std::uint8_t>(writer->End_Chunk());
    success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x20004));success &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Categorized_Goals_QM(self->Goals2,writer,mode)));success &= static_cast<std::uint8_t>(writer->End_Chunk());
    success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x20002));success &= static_cast<std::uint8_t>(Save_Child_Owner_PI(self->Child,writer));success &= static_cast<std::uint8_t>(writer->End_Chunk());
    for(auto* n=self->Names->Next;n!=self->Names;n=n->Next) {
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x20005));success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(5));
        success &= static_cast<std::uint8_t>(writer->Write_String(n->Name->c_str(),nullptr));success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        SaveMicroRL(writer,6,&n->Value,4,success);success &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    success &= static_cast<std::uint8_t>(writer->End_Chunk());return success;
}
REIMPL_REPLACE(0x1406ca9a0,leaf::Save_Goal_System_RL);
}

#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/foundation/hash_map_layout.hpp"
namespace {
struct OverlayTypeRL { std::uint8_t pad[0x1688]; std::int32_t Override; std::uint8_t gap[0xc]; std::uint32_t Value; };
FIELD(OverlayTypeRL,Override,0x1688); FIELD(OverlayTypeRL,Value,0x1698);
struct OverlayObjectRL { std::uint8_t pad[0x18]; std::uint8_t Link; std::uint8_t gap[0x27f]; OverlayTypeRL* Type; }; FIELD(OverlayObjectRL,Link,0x18);FIELD(OverlayObjectRL,Type,0x298);
struct OverlayNodeRL { std::uint8_t pad[0x18]; std::uint8_t* Link; }; FIELD(OverlayNodeRL,Link,0x18);
struct OverlayEntryRL { std::uint8_t pad[8]; OverlayNodeRL* Head; OverlayNodeRL* Current; std::uint8_t gap[0x18]; std::int32_t Count; }; FIELD(OverlayEntryRL,Head,8);FIELD(OverlayEntryRL,Current,0x10);FIELD(OverlayEntryRL,Count,0x30);
struct OverlayGlobalRL { std::uint8_t pad[0x18]; leaf_c::Entry72Owner* Entries; }; FIELD(OverlayGlobalRL,Entries,0x18);
struct OverlayTextureRL { std::uint8_t pad[0xa8]; float A,B,C,D; }; FIELD(OverlayTextureRL,A,0xa8);FIELD(OverlayTextureRL,B,0xac);FIELD(OverlayTextureRL,C,0xb0);FIELD(OverlayTextureRL,D,0xb4);
struct OverlayOwnerRL { std::uint8_t pad[0x338]; OverlayTextureRL* Texture; std::int32_t Mode; std::uint8_t gap[0x74]; ColorMapRL Map; };FIELD(OverlayOwnerRL,Texture,0x338);FIELD(OverlayOwnerRL,Mode,0x340);FIELD(OverlayOwnerRL,Map,0x3b8);
struct RasterListRL { game_stl::ListNode* Head; std::uint64_t Count; };
static_assert(sizeof(RasterListRL)==16);
struct RasterCacheRL {
    std::uint8_t Enabled; std::uint8_t gap[7]; String Name1,Name2,Name3;
    std::uint64_t Value68,Value70; std::uint32_t Value78; std::uint8_t gap2[4]; RasterListRL List1,List2;
    std::uint8_t Tree[0x10]; std::uint64_t ValueB0;
    foundation::HashMapLayout<std::uint64_t,std::uint64_t> Map;
    String Names[88]; std::uint8_t Records[0x630];
    foundation::HashMapLayout<std::uint64_t,std::uint64_t> LargeMap,MediumMap,SmallMap;
    const char* TexturePath; std::uint8_t gap3; std::uint8_t Flag12f1; std::uint8_t gap4[0xe]; std::int32_t Index; std::uint32_t Value1304;
    String Text1,Text2; game_stl::WString Wide; std::uint8_t Flag1368;
};
FIELD(RasterCacheRL,Name1,8);FIELD(RasterCacheRL,Name2,0x28);FIELD(RasterCacheRL,Name3,0x48);FIELD(RasterCacheRL,Value68,0x68);FIELD(RasterCacheRL,Value70,0x70);FIELD(RasterCacheRL,Value78,0x78);
FIELD(RasterCacheRL,List1,0x80);FIELD(RasterCacheRL,List2,0x90);FIELD(RasterCacheRL,Tree,0xa0);FIELD(RasterCacheRL,ValueB0,0xb0);FIELD(RasterCacheRL,Map,0xb8);
FIELD(RasterCacheRL,Names,0xf8);FIELD(RasterCacheRL,Records,0xbf8);FIELD(RasterCacheRL,LargeMap,0x1228);FIELD(RasterCacheRL,MediumMap,0x1268);FIELD(RasterCacheRL,SmallMap,0x12a8);
FIELD(RasterCacheRL,TexturePath,0x12e8);FIELD(RasterCacheRL,Flag12f1,0x12f1);FIELD(RasterCacheRL,Index,0x1300);FIELD(RasterCacheRL,Value1304,0x1304);FIELD(RasterCacheRL,Text1,0x1308);FIELD(RasterCacheRL,Text2,0x1328);FIELD(RasterCacheRL,Wide,0x1348);FIELD(RasterCacheRL,Flag1368,0x1368);
void ConstructRasterMapRL(foundation::HashMapLayout<std::uint64_t,std::uint64_t>& map,std::uint64_t nodeSize) {
    map.MaxLoadFactor=0;map.Traits=0;map.Head=nullptr;map.Size=0;
    auto* head=static_cast<foundation::HashMapNode<std::uint64_t,std::uint64_t>*>(game_stl::Game_New(nodeSize));
    head->Next=head;head->Prev=head;map.Head=head;
    map.BucketsBegin=nullptr;map.BucketsEnd=nullptr;map.BucketsCapacity=nullptr;map.Mask=7;map.MaxIndex=8;map.MaxLoadFactor=1.0f;
    leaf::Assign_Qword_Storage_KO(&map.BucketsBegin,16,reinterpret_cast<std::uint64_t>(head));
}
void InitializeRasterStringRL(String& s) {std::memset(s.Buffer,0,8);s.Size=0;s.Capacity=15;}
void ConstructRasterListRL(RasterListRL& list) {list.Head=nullptr;list.Count=0;list.Head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x18));list.Head->Next=list.Head;list.Head->Prev=list.Head;}
void ClearRasterListRL(RasterListRL& list) {
    list.Head->Prev->Next=nullptr;
    auto* n=list.Head->Next;
    while(n) {auto* next=n->Next;game_stl::Game_Delete(n,0x18);n=next;}
    list.Head->Next=list.Head;list.Head->Prev=list.Head;list.Count=0;
}
}
namespace leaf {
// Direct caller 0x1403bc78f ignores RAX (overwrites it at 0x1403bc794); both final callees are void.
void Set_Terrain_Overlay_Mode_RL(void* object,std::int32_t mode) {
    auto* self=static_cast<OverlayOwnerRL*>(object);self->Mode=mode;
    if(!mode) {Set_Terrain_Cell_Storage_Enabled(self->Texture,0);return;}
    Set_Terrain_Cell_Storage_Enabled(self->Texture,1);
    auto* selected=static_cast<leaf_c::IntAt4cObject*>(Current_Pointer(::players::Primary_Field<void>()));
    auto* entry=reinterpret_cast<OverlayEntryRL*>(leaf_c::Entry72_At((*engine::modes::Manager_Field<OverlayGlobalRL*,0x38>())->Entries,selected->Field_4c));
    if(!entry || entry->Count<=0) engine::modes::Collision_Grid().Layer=engine::modes::Collision_Grid().Override=0;
    else if(entry->Current!=reinterpret_cast<OverlayNodeRL*>(&entry->Head)) {
        auto* link=entry->Current->Link;
        if(link) {
            // The intrusive link is the subobject at object+0x18.
            auto* target=reinterpret_cast<OverlayObjectRL*>(link - offsetof(OverlayObjectRL,Link));
            engine::modes::Collision_Grid().Layer=target->Type->Value;
            if(target->Type->Override!=-1) engine::modes::Collision_Grid().Override=target->Type->Override;
        }
    }
    const auto width=engine::modes::Terrain_Grid().Width,height=engine::modes::Terrain_Grid().Height;
    for(std::int32_t x=0;x<width;++x) for(std::int32_t y=0;y<height;++y) {
        std::uint32_t color;
        switch(self->Mode) {
        case 1:color=Terrain_Cell_Color_CI(object,x,y);break;
        case 2:color=reimpl::original<std::uint32_t(*)(void*,std::int32_t,std::int32_t)>(0x14050e8c0)(&engine::modes::Collision_Grid(),x,y);break;
        case 3:color=reimpl::original<std::uint32_t(*)(void*,std::int32_t,std::int32_t)>(0x14050e9c0)(&engine::modes::Collision_Grid(),x,y);break;
        case 4:color=reimpl::original<std::uint32_t(*)(void*,std::int32_t,std::int32_t)>(0x14050eb90)(&engine::modes::Collision_Grid(),x,y);break;
        case 5: {
            const auto key=static_cast<std::uint32_t>(y)*0x10000+static_cast<std::uint32_t>(x);auto& map=self->Map;
            const auto bucket=HashRL(key)&map.Mask;auto* node=map.Buckets[bucket*2+1];color=0xff000000;
            if(node!=map.Head) {
                while(key<node->Key) {if(node==map.Buckets[bucket*2]) goto foundColor;node=node->Prev;}
                if(key<=node->Key && node && node!=map.Head) color=node->Value;
            }
foundColor: break;
        }
        default:color=0xffffffff;break;
        }
        reimpl::original<void(*)(void*,std::int32_t,std::int32_t,std::int32_t)>(0x140136120)(self->Texture,x,y,static_cast<std::int32_t>(color));
    }
    self->Texture->A=1.0f;self->Texture->B=0.5f;self->Texture->C=1.0f;self->Texture->D=1.0f;
    Update_Terrain_Region_RG(self->Texture,0,0,width,height,0,0,1);
}
REIMPL_REPLACE(0x1403bb870,leaf::Set_Terrain_Overlay_Mode_RL);
void* Construct_Raster_Cache_RL(void* object) {
    return engine::ui::Construct_GUI_Manager(object);
}
REIMPL_REPLACE(0x1401bfb50,leaf::Construct_Raster_Cache_RL);
}

#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
namespace {
struct TripleVectorRL { void* Vtable; VecRL* Data; std::int32_t Count; std::uint32_t Capacity; };static_assert(sizeof(TripleVectorRL)==0x18);FIELD(TripleVectorRL,Data,8);FIELD(TripleVectorRL,Count,0x10);FIELD(TripleVectorRL,Capacity,0x14);
struct FloatVectorRL { void* Vtable; float* Data; std::int32_t Count; std::uint32_t Capacity; };static_assert(sizeof(FloatVectorRL)==0x18);FIELD(FloatVectorRL,Data,8);
struct SmootherRL { std::uint8_t pad[0x1bc]; std::uint8_t Enabled; std::uint8_t gap[3]; std::int32_t LastFrame; VecRL Result; float PredictionTime,SmoothingTime; std::int32_t HistoryLength; std::uint8_t gap2[4]; TripleVectorRL Raw,Smoothed,Velocity,Acceleration; FloatVectorRL Weights,WeightSums; };
FIELD(SmootherRL,Enabled,0x1bc);FIELD(SmootherRL,LastFrame,0x1c0);FIELD(SmootherRL,Result,0x1c4);FIELD(SmootherRL,PredictionTime,0x1d0);FIELD(SmootherRL,SmoothingTime,0x1d4);FIELD(SmootherRL,HistoryLength,0x1d8);FIELD(SmootherRL,Raw,0x1e0);FIELD(SmootherRL,Smoothed,0x1f8);FIELD(SmootherRL,Velocity,0x210);FIELD(SmootherRL,Acceleration,0x228);FIELD(SmootherRL,Weights,0x240);FIELD(SmootherRL,WeightSums,0x258);
void DropHistoryRL(TripleVectorRL& vector,std::int32_t length) {
    const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(length)-1);
    if(index>=0 && index<vector.Count) {leaf::Relocate_Triples_QK(&vector,index,length,vector.Count-index-1);--vector.Count;}
}
void PrependVectorRL(TripleVectorRL& vector,const VecRL& value) {
    const auto capacity=static_cast<std::int32_t>(vector.Capacity<<1)>>1;
    if(vector.Count>=capacity) {const auto growth=capacity/10<10?10:capacity/10;leaf::Resize_Vector3_Vector_CE(&vector,capacity+growth,false,true);}
    if(vector.Count>0) leaf::Relocate_Triples_QK(&vector,1,0,vector.Count);
    vector.Data[0]=value;++vector.Count;
}
VecRL DifferenceRL(const VecRL& a,const VecRL& b) {return {a.X-b.X,a.Y-b.Y,a.Z-b.Z};}
}
namespace leaf {
float* Smooth_Predicted_Position_RL(void* object,float* output,std::int32_t frame,const float* input,std::uint8_t passthrough) {
    auto* self=static_cast<SmootherRL*>(object);
    auto copy=[&](const float* p) {output[0]=p[0];output[1]=p[1];output[2]=p[2];return output;};
    if(!self->Enabled) return copy(input);
    if(frame<=self->LastFrame) return copy(passthrough?input:reinterpret_cast<float*>(&self->Result));
    self->LastFrame=frame;
    VecRL average{input[0],input[1],input[2]};
    const float rate=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const auto samples=TruncateRL(rate*self->SmoothingTime),prediction=TruncateRL(rate*self->PredictionTime);
    if(samples!=0) {
        const auto n=static_cast<std::int32_t>(static_cast<std::uint32_t>(samples)-1);
        for(std::int64_t i=0;i<n;++i) {average.X+=self->Raw.Data[i].X;average.Y+=self->Raw.Data[i].Y;average.Z+=self->Raw.Data[i].Z;}
        const float inverse=1.0f/static_cast<float>(samples);average.X*=inverse;average.Y*=inverse;average.Z*=inverse;
    }
    DropHistoryRL(self->Raw,self->HistoryLength);DropHistoryRL(self->Smoothed,self->HistoryLength);DropHistoryRL(self->Velocity,self->HistoryLength);DropHistoryRL(self->Acceleration,self->HistoryLength);
    Prepend_Triple_QQ(&self->Raw,input);PrependVectorRL(self->Smoothed,average);
    const auto velocity=DifferenceRL(self->Smoothed.Data[0],self->Smoothed.Data[1]);PrependVectorRL(self->Velocity,velocity);
    const auto acceleration=DifferenceRL(self->Velocity.Data[0],self->Velocity.Data[1]);PrependVectorRL(self->Acceleration,acceleration);
    VecRL v{0,0,0},a{0,0,0};
    for(std::int64_t i=0;i<prediction;++i) {
        const auto w=self->Weights.Data[i];
        v.X=v.X+w*self->Velocity.Data[i].X;v.Y=v.Y+w*self->Velocity.Data[i].Y;v.Z=v.Z+w*self->Velocity.Data[i].Z;
        a.X=a.X+w*self->Acceleration.Data[i].X;a.Y=a.Y+w*self->Acceleration.Data[i].Y;a.Z=a.Z+w*self->Acceleration.Data[i].Z;
    }
    float inverse=0.0f;if(prediction>0) inverse=1.0f/self->WeightSums.Data[static_cast<std::int64_t>(prediction)-1];
    const float time=self->SmoothingTime/2.0f+self->PredictionTime;
    const auto& baseline=self->Smoothed.Data[static_cast<std::int64_t>(prediction)];
    // Keep the original's grouping: X adds acceleration last; Y/Z add it to (velocity + baseline).
    self->Result.X=v.X*inverse*time*rate+baseline.X+a.X*inverse;
    self->Result.Y=a.Y*inverse+(v.Y*inverse*time*rate+baseline.Y);
    self->Result.Z=a.Z*inverse+(v.Z*inverse*time*rate+baseline.Z);
    return copy(passthrough?input:reinterpret_cast<float*>(&self->Result));
}
REIMPL_REPLACE(0x1404a96d0,leaf::Smooth_Predicted_Position_RL);
}

#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
namespace {
struct StateInnerNodeRL { StateInnerNodeRL* Next; StateInnerNodeRL* Prev; std::uint8_t Flag; std::uint8_t gap[3]; std::uint32_t A,B; std::uint8_t gap2[4]; std::uint8_t TimedType; };
FIELD(StateInnerNodeRL,Flag,0x10);FIELD(StateInnerNodeRL,A,0x14);FIELD(StateInnerNodeRL,B,0x18);FIELD(StateInnerNodeRL,TimedType,0x20);
struct StateOuterNodeRL { StateOuterNodeRL* Next; StateOuterNodeRL* Prev; std::int32_t Key; std::uint8_t gap[4]; StateInnerNodeRL* Head; };
FIELD(StateOuterNodeRL,Key,0x10);FIELD(StateOuterNodeRL,Head,0x18);
struct StateIdNodeRL { StateIdNodeRL* Next; StateIdNodeRL* Prev; std::int32_t Value; };
FIELD(StateIdNodeRL,Value,0x10);
struct StateFilterNodeRL { StateFilterNodeRL* Next; StateFilterNodeRL* Prev; std::int32_t Key; std::uint8_t gap[4]; StateIdNodeRL* Head; };
FIELD(StateFilterNodeRL,Key,0x10);FIELD(StateFilterNodeRL,Head,0x18);
struct StateBaseRL { std::uint8_t pad[0x10]; void* Owner; std::uint8_t tail[0x30]; };static_assert(sizeof(StateBaseRL)==0x48);FIELD(StateBaseRL,Owner,0x10);
// Fields are named by their serialized micro-chunk IDs; the file format fixes their widths.
struct SavedStateRL {
    std::uint64_t Opaque;
    StateBaseRL NamedRecords;
    StateFilterNodeRL* Filters;
    std::uint8_t Pad_58[0x30];
    std::uint32_t Chunk_00;
    std::uint32_t Chunk_01;
    std::uint32_t Chunk_03;
    std::uint32_t Chunk_04;
    std::uint8_t Chunk_02;
    std::uint8_t Chunk_05;
    std::uint8_t Chunk_06;
    std::uint8_t Pad_9b[0xd];
    StateOuterNodeRL* Groups;
    std::uint8_t Pad_b0[0x30];
    std::uint32_t Chunk_07;
    std::uint32_t Chunk_08;
    std::uint8_t Chunk_09;
    std::uint8_t Pad_e9[0x7];
    game_stl::Vector<std::uint32_t> Ids;
    std::uint32_t Chunk_2d;
    std::uint32_t Chunk_2e;
    std::uint8_t Chunk_2f;
    std::uint8_t Pad_111[0x7];
    game_stl::Vector<std::uint32_t> Types;
    std::uint32_t Chunk_28;
    std::uint32_t Chunk_29;
    std::uint32_t Chunk_0b;
    std::uint32_t Chunk_0c;
    std::uint32_t Chunk_0d;
    std::uint8_t Pad_144[0x4];
    void* Optional;
    std::uint8_t Pad_150[0x4];
    std::uint32_t Chunk_18;
    std::uint8_t Pad_158[0x44];
    std::uint32_t Chunk_1e;
    std::uint32_t Chunk_1d;
    std::uint8_t Pad_1a4[0x24];
    std::uint64_t* Identities;
    std::int32_t IdentityCount;
    std::uint8_t Pad_1d4[0x34];
    std::uint64_t Chunk_0e;
    std::uint8_t Chunk_0f;
    std::uint8_t Chunk_10;
    std::uint8_t Chunk_11;
    std::uint8_t Chunk_12;
    std::uint32_t Chunk_14;
    std::uint32_t Chunk_13;
    std::uint8_t Chunk_1c;
    std::uint8_t Pad_21d[0x3];
    std::uint64_t Chunk_17;
    std::uint8_t Chunk_16;
    std::uint8_t Chunk_15;
    std::uint8_t Pad_22a[0x2];
    std::uint32_t Chunk_19;
    std::uint8_t Chunk_1a;
    std::uint8_t Pad_231[0x27];
    std::uint32_t Chunk_1f;
    std::uint8_t Pad_25c[0x14];
    std::uint64_t Chunk_21;
    std::uint32_t Chunk_25;
    std::uint8_t Pad_27c[0x4];
    std::uint64_t Chunk_22;
    std::uint32_t Chunk_26;
    std::uint8_t Chunk_27;
    std::uint8_t Pad_28d[0x3];
    std::uint8_t Chunk_2a[0x14];
    std::uint8_t Chunk_2b;
    std::uint8_t Pad_2a5[0x3];
    std::uint8_t Chunk_2c[0x10];
    std::uint32_t Chunk_39;
    std::uint32_t Chunk_43;
    std::uint32_t Chunk_31;
    std::uint32_t Chunk_32;
    std::uint32_t Chunk_33;
    std::uint32_t Chunk_34;
    std::uint32_t Chunk_35;
    std::uint8_t Chunk_4d;
    std::uint8_t Pad_2d5[0x3];
    std::uint8_t Chunk_36[0xc];
    std::uint32_t Chunk_37;
    std::uint32_t Chunk_38;
    std::uint8_t Pad_2ec[0x2c];
    std::uint32_t Chunk_3a;
    std::uint32_t Chunk_3b;
    std::uint8_t Chunk_3c[0xc];
    std::uint8_t Pad_32c[0x10];
    std::uint32_t Chunk_3d;
    std::uint32_t Chunk_3e;
    std::uint8_t Chunk_3f;
    std::uint8_t Pad_345[0x3];
    game_stl::Vector<std::uint32_t> Categories;
    std::uint8_t Pad_360[0x10];
    std::uint32_t Chunk_41;
    std::uint32_t Chunk_44;
    std::uint32_t Chunk_42;
    std::uint8_t Pad_37c[0x14];
    std::uint32_t Chunk_45;
    std::uint32_t Chunk_46;
    std::uint32_t Chunk_47;
    std::uint32_t Chunk_48;
    std::uint32_t Chunk_49;
    std::uint8_t Chunk_4a[0xc];
    std::uint32_t Chunk_4b;
    std::uint32_t Chunk_4c;
};
FIELD(SavedStateRL,Opaque,0x0);
FIELD(SavedStateRL,NamedRecords,0x8);
FIELD(SavedStateRL,Filters,0x50);
FIELD(SavedStateRL,Chunk_00,0x88);
FIELD(SavedStateRL,Chunk_01,0x8c);
FIELD(SavedStateRL,Chunk_03,0x90);
FIELD(SavedStateRL,Chunk_04,0x94);
FIELD(SavedStateRL,Chunk_02,0x98);
FIELD(SavedStateRL,Chunk_05,0x99);
FIELD(SavedStateRL,Chunk_06,0x9a);
FIELD(SavedStateRL,Groups,0xa8);
FIELD(SavedStateRL,Chunk_07,0xe0);
FIELD(SavedStateRL,Chunk_08,0xe4);
FIELD(SavedStateRL,Chunk_09,0xe8);
FIELD(SavedStateRL,Ids,0xf0);
FIELD(SavedStateRL,Chunk_2d,0x108);
FIELD(SavedStateRL,Chunk_2e,0x10c);
FIELD(SavedStateRL,Chunk_2f,0x110);
FIELD(SavedStateRL,Types,0x118);
FIELD(SavedStateRL,Chunk_28,0x130);
FIELD(SavedStateRL,Chunk_29,0x134);
FIELD(SavedStateRL,Chunk_0b,0x138);
FIELD(SavedStateRL,Chunk_0c,0x13c);
FIELD(SavedStateRL,Chunk_0d,0x140);
FIELD(SavedStateRL,Optional,0x148);
FIELD(SavedStateRL,Chunk_18,0x154);
FIELD(SavedStateRL,Chunk_1e,0x19c);
FIELD(SavedStateRL,Chunk_1d,0x1a0);
FIELD(SavedStateRL,Identities,0x1c8);
FIELD(SavedStateRL,IdentityCount,0x1d0);
FIELD(SavedStateRL,Chunk_0e,0x208);
FIELD(SavedStateRL,Chunk_0f,0x210);
FIELD(SavedStateRL,Chunk_10,0x211);
FIELD(SavedStateRL,Chunk_11,0x212);
FIELD(SavedStateRL,Chunk_12,0x213);
FIELD(SavedStateRL,Chunk_14,0x214);
FIELD(SavedStateRL,Chunk_13,0x218);
FIELD(SavedStateRL,Chunk_1c,0x21c);
FIELD(SavedStateRL,Chunk_17,0x220);
FIELD(SavedStateRL,Chunk_16,0x228);
FIELD(SavedStateRL,Chunk_15,0x229);
FIELD(SavedStateRL,Chunk_19,0x22c);
FIELD(SavedStateRL,Chunk_1a,0x230);
FIELD(SavedStateRL,Chunk_1f,0x258);
FIELD(SavedStateRL,Chunk_21,0x270);
FIELD(SavedStateRL,Chunk_25,0x278);
FIELD(SavedStateRL,Chunk_22,0x280);
FIELD(SavedStateRL,Chunk_26,0x288);
FIELD(SavedStateRL,Chunk_27,0x28c);
FIELD(SavedStateRL,Chunk_2a,0x290);
FIELD(SavedStateRL,Chunk_2b,0x2a4);
FIELD(SavedStateRL,Chunk_2c,0x2a8);
FIELD(SavedStateRL,Chunk_39,0x2b8);
FIELD(SavedStateRL,Chunk_43,0x2bc);
FIELD(SavedStateRL,Chunk_31,0x2c0);
FIELD(SavedStateRL,Chunk_32,0x2c4);
FIELD(SavedStateRL,Chunk_33,0x2c8);
FIELD(SavedStateRL,Chunk_34,0x2cc);
FIELD(SavedStateRL,Chunk_35,0x2d0);
FIELD(SavedStateRL,Chunk_4d,0x2d4);
FIELD(SavedStateRL,Chunk_36,0x2d8);
FIELD(SavedStateRL,Chunk_37,0x2e4);
FIELD(SavedStateRL,Chunk_38,0x2e8);
FIELD(SavedStateRL,Chunk_3a,0x318);
FIELD(SavedStateRL,Chunk_3b,0x31c);
FIELD(SavedStateRL,Chunk_3c,0x320);
FIELD(SavedStateRL,Chunk_3d,0x33c);
FIELD(SavedStateRL,Chunk_3e,0x340);
FIELD(SavedStateRL,Chunk_3f,0x344);
FIELD(SavedStateRL,Categories,0x348);
FIELD(SavedStateRL,Chunk_41,0x370);
FIELD(SavedStateRL,Chunk_44,0x374);
FIELD(SavedStateRL,Chunk_42,0x378);
FIELD(SavedStateRL,Chunk_45,0x390);
FIELD(SavedStateRL,Chunk_46,0x394);
FIELD(SavedStateRL,Chunk_47,0x398);
FIELD(SavedStateRL,Chunk_48,0x39c);
FIELD(SavedStateRL,Chunk_49,0x3a0);
FIELD(SavedStateRL,Chunk_4a,0x3a4);
FIELD(SavedStateRL,Chunk_4b,0x3b0);
FIELD(SavedStateRL,Chunk_4c,0x3b4);

}
namespace leaf {
std::uint8_t Save_State_Records_RL(void* object,ChunkWriterClass* writer) {
    if(!writer) return 0;
    auto* self=static_cast<SavedStateRL*>(object);
    std::uint8_t success=static_cast<std::uint8_t>(writer->Begin_Chunk(1))&1;
    success &= static_cast<std::uint8_t>(Save_Named_Records_KR(&self->NamedRecords,writer,0));success &= static_cast<std::uint8_t>(writer->End_Chunk());
    success &= static_cast<std::uint8_t>(writer->Begin_Chunk(2));
    for(auto* p=self->Ids.First;p!=self->Ids.Last;++p) SaveMicroRL(writer,10,p,4,success);
    success &= static_cast<std::uint8_t>(writer->End_Chunk());success &= static_cast<std::uint8_t>(writer->Begin_Chunk(11));
    for(auto* p=self->Types.First;p!=self->Types.Last;++p) SaveMicroRL(writer,0x30,p,4,success);
    success &= static_cast<std::uint8_t>(writer->End_Chunk());success &= static_cast<std::uint8_t>(writer->Begin_Chunk(12));
    for(auto* p=self->Categories.First;p!=self->Categories.Last;++p) SaveMicroRL(writer,0x40,p,4,success);
    success &= static_cast<std::uint8_t>(writer->End_Chunk());success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0));
    SaveMicroRL(writer,0x0,&self->Chunk_00,0x4,success);
    SaveMicroRL(writer,0x1,&self->Chunk_01,0x4,success);
    SaveMicroRL(writer,0x2,&self->Chunk_02,0x1,success);
    SaveMicroRL(writer,0x3,&self->Chunk_03,0x4,success);
    SaveMicroRL(writer,0x4,&self->Chunk_04,0x4,success);
    SaveMicroRL(writer,0x5,&self->Chunk_05,0x1,success);
    SaveMicroRL(writer,0x6,&self->Chunk_06,0x1,success);
    SaveMicroRL(writer,0x7,&self->Chunk_07,0x4,success);
    SaveMicroRL(writer,0x8,&self->Chunk_08,0x4,success);
    SaveMicroRL(writer,0x9,&self->Chunk_09,0x1,success);
    SaveMicroRL(writer,0x2d,&self->Chunk_2d,0x4,success);
    SaveMicroRL(writer,0x2e,&self->Chunk_2e,0x4,success);
    SaveMicroRL(writer,0x2f,&self->Chunk_2f,0x1,success);
    SaveMicroRL(writer,0xb,&self->Chunk_0b,0x4,success);
    SaveMicroRL(writer,0xc,&self->Chunk_0c,0x4,success);
    SaveMicroRL(writer,0xd,&self->Chunk_0d,0x4,success);
    SaveMicroRL(writer,0x18,&self->Chunk_18,0x4,success);
    SaveMicroRL(writer,0xe,&self->Chunk_0e,0x8,success);
    SaveMicroRL(writer,0xf,&self->Chunk_0f,0x1,success);
    SaveMicroRL(writer,0x10,&self->Chunk_10,0x1,success);
    SaveMicroRL(writer,0x11,&self->Chunk_11,0x1,success);
    SaveMicroRL(writer,0x12,&self->Chunk_12,0x1,success);
    SaveMicroRL(writer,0x13,&self->Chunk_13,0x4,success);
    SaveMicroRL(writer,0x14,&self->Chunk_14,0x4,success);
    SaveMicroRL(writer,0x15,&self->Chunk_15,0x1,success);
    SaveMicroRL(writer,0x16,&self->Chunk_16,0x1,success);
    SaveMicroRL(writer,0x17,&self->Chunk_17,0x8,success);
    SaveMicroRL(writer,0x19,&self->Chunk_19,0x4,success);
    SaveMicroRL(writer,0x1a,&self->Chunk_1a,0x1,success);
    SaveMicroRL(writer,0x1c,&self->Chunk_1c,0x1,success);
    SaveMicroRL(writer,0x1d,&self->Chunk_1d,0x4,success);
    SaveMicroRL(writer,0x1e,&self->Chunk_1e,0x4,success);
    SaveMicroRL(writer,0x1f,&self->Chunk_1f,0x4,success);
    SaveMicroRL(writer,0x21,&self->Chunk_21,0x8,success);
    SaveMicroRL(writer,0x22,&self->Chunk_22,0x8,success);
    SaveMicroRL(writer,0x25,&self->Chunk_25,0x4,success);
    SaveMicroRL(writer,0x26,&self->Chunk_26,0x4,success);
    SaveMicroRL(writer,0x27,&self->Chunk_27,0x1,success);
    SaveMicroRL(writer,0x28,&self->Chunk_28,0x4,success);
    SaveMicroRL(writer,0x29,&self->Chunk_29,0x4,success);
    SaveMicroRL(writer,0x2a,&self->Chunk_2a,0x14,success);
    SaveMicroRL(writer,0x2b,&self->Chunk_2b,0x1,success);
    SaveMicroRL(writer,0x2c,&self->Chunk_2c,0x10,success);
    SaveMicroRL(writer,0x31,&self->Chunk_31,0x4,success);
    SaveMicroRL(writer,0x32,&self->Chunk_32,0x4,success);
    SaveMicroRL(writer,0x33,&self->Chunk_33,0x4,success);
    SaveMicroRL(writer,0x34,&self->Chunk_34,0x4,success);
    SaveMicroRL(writer,0x35,&self->Chunk_35,0x4,success);
    SaveMicroRL(writer,0x4d,&self->Chunk_4d,0x1,success);
    SaveMicroRL(writer,0x36,&self->Chunk_36,0xc,success);
    SaveMicroRL(writer,0x37,&self->Chunk_37,0x4,success);
    SaveMicroRL(writer,0x38,&self->Chunk_38,0x4,success);
    SaveMicroRL(writer,0x39,&self->Chunk_39,0x4,success);
    SaveMicroRL(writer,0x43,&self->Chunk_43,0x4,success);
    SaveMicroRL(writer,0x3a,&self->Chunk_3a,0x4,success);
    SaveMicroRL(writer,0x3b,&self->Chunk_3b,0x4,success);
    SaveMicroRL(writer,0x3c,&self->Chunk_3c,0xc,success);
    SaveMicroRL(writer,0x3d,&self->Chunk_3d,0x4,success);
    SaveMicroRL(writer,0x3e,&self->Chunk_3e,0x4,success);
    SaveMicroRL(writer,0x3f,&self->Chunk_3f,0x1,success);
    SaveMicroRL(writer,0x41,&self->Chunk_41,0x4,success);
    SaveMicroRL(writer,0x44,&self->Chunk_44,0x4,success);
    SaveMicroRL(writer,0x42,&self->Chunk_42,0x4,success);
    SaveMicroRL(writer,0x45,&self->Chunk_45,0x4,success);
    SaveMicroRL(writer,0x46,&self->Chunk_46,0x4,success);
    SaveMicroRL(writer,0x47,&self->Chunk_47,0x4,success);
    SaveMicroRL(writer,0x48,&self->Chunk_48,0x4,success);
    SaveMicroRL(writer,0x49,&self->Chunk_49,0x4,success);
    SaveMicroRL(writer,0x4a,&self->Chunk_4a,0xc,success);
    SaveMicroRL(writer,0x4b,&self->Chunk_4b,0x4,success);
    SaveMicroRL(writer,0x4c,&self->Chunk_4c,0x4,success);

    success &= static_cast<std::uint8_t>(writer->End_Chunk());
    if(self->Optional) {
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));
        success &= static_cast<std::uint8_t>(reimpl::original<std::uint8_t(*)(void*,ChunkWriterClass*)>(0x1407b0590)(self->Optional,writer));
        success &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    for(auto* group=self->Groups->Next;group!=self->Groups;group=group->Next) {
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(4));success &= static_cast<std::uint8_t>(writer->Begin_Chunk(5));
        SaveMicroRL(writer,0x1b,&group->Key,4,success);success &= static_cast<std::uint8_t>(writer->End_Chunk());success &= static_cast<std::uint8_t>(writer->Begin_Chunk(6));
        std::uint8_t inner=static_cast<std::uint8_t>(writer->Begin_Chunk(0))&1;
        for(auto* item=group->Head->Next;item!=group->Head;item=item->Next) {
            inner &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
            std::uint8_t itemSuccess=static_cast<std::uint8_t>(writer->Begin_Chunk(0))&1;
            SaveMicroRL(writer,0,&item->Flag,1,itemSuccess);SaveMicroRL(writer,1,&item->A,4,itemSuccess);SaveMicroRL(writer,2,&item->B,4,itemSuccess);
            itemSuccess &= static_cast<std::uint8_t>(writer->End_Chunk());itemSuccess &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
            itemSuccess &= static_cast<std::uint8_t>(Save_Timed_Type_CA(&item->TimedType,writer));
            itemSuccess &= static_cast<std::uint8_t>(writer->End_Chunk());itemSuccess &= static_cast<std::uint8_t>(writer->End_Chunk());inner &= static_cast<std::uint8_t>(itemSuccess);
        }
        inner &= static_cast<std::uint8_t>(writer->End_Chunk());inner &= static_cast<std::uint8_t>(writer->End_Chunk());success &= static_cast<std::uint8_t>(inner);success &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    for(auto* filter=self->Filters->Next;filter!=self->Filters;filter=filter->Next) {
        void* entry=Find_Entry_By_Id_38(&self->NamedRecords,filter->Key);
        if(entry) {
            const auto owner=self->NamedRecords.Owner;
            if( ::leaf::Ability_Type_Matches(entry,owner,9) ||  ::leaf::Ability_Type_Matches(entry,owner,11)) {
                success &= static_cast<std::uint8_t>(writer->Begin_Chunk(7));success &= static_cast<std::uint8_t>(writer->Begin_Chunk(8));
                SaveMicroRL(writer,0x23,&filter->Key,4,success);success &= static_cast<std::uint8_t>(writer->End_Chunk());success &= static_cast<std::uint8_t>(writer->Begin_Chunk(9));
                for(auto* item=filter->Head->Next;item!=filter->Head;item=item->Next) SaveMicroRL(writer,0x24,&item->Value,4,success);
                success &= static_cast<std::uint8_t>(writer->End_Chunk());success &= static_cast<std::uint8_t>(writer->End_Chunk());
            }
        }
    }
    const auto count=static_cast<std::int64_t>(self->IdentityCount);
    std::uint8_t tail=static_cast<std::uint8_t>(writer->Begin_Chunk(10))&1;
    for(std::int64_t i=0;i<count;++i) SaveMicroRL(writer,4,self->Identities+static_cast<std::int32_t>(i),8,tail);
    tail &= static_cast<std::uint8_t>(writer->End_Chunk());return success&tail;
}
REIMPL_REPLACE(0x14055f1c0,leaf::Save_State_Records_RL);
}

namespace {
FIELD(ColorRL,R,0);FIELD(ColorRL,G,4);FIELD(ColorRL,B,8);FIELD(ColorRL,A,12);
FIELD(ColorNodeRL,Next,0);FIELD(ColorNodeRL,Prev,8);
FIELD(ColorMapRL,MaxLoad,4);FIELD(ColorMapRL,Count,0x10);FIELD(ColorMapRL,BucketCount,0x38);
FIELD(HashNodeRL,Next,0);FIELD(HashNodeRL,Prev,8);FIELD(HashNodeRL,Extra,0x14);
FIELD(HashValueRL,Key,0);FIELD(HashValueRL,Extra,4);FIELD(HashValueRL,Value,8);
FIELD(HashResultRL,Node,0);FIELD(HashResultRL,Inserted,8);FIELD(InsertRL,Node,0);FIELD(InsertRL,Inserted,8);
FIELD(CellRL,Objects,0);FIELD(VecRL,X,0);FIELD(VecRL,Y,4);FIELD(VecRL,Z,8);FIELD(VecLocalRL,Value,0);
FIELD(SaveNameNodeRL,Next,0);FIELD(StateOuterNodeRL,Next,0);FIELD(StateInnerNodeRL,Next,0);FIELD(StateIdNodeRL,Next,0);FIELD(StateFilterNodeRL,Next,0);
FIELD(RasterListRL,Head,0);FIELD(RasterListRL,Count,8);
FIELD(FloatVectorRL,Count,0x10);FIELD(FloatVectorRL,Capacity,0x14);
}
