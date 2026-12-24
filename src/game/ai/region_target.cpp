#include "game/leaf/leaf_lp/leaf_api_lp.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "region_target.hpp"
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_om/leaf_api_om.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"
namespace leaf_dv {bool TacticalRegionAITargetLocationClass_Get_Bit9_Unless_Bit4(void*,std::uint32_t);}
namespace engine::ai {
namespace {
struct Region_Target {
 const void* Table;std::uint32_t Count;std::uint8_t UnwrittenC[4];void* Owner;
 std::int32_t Id;std::uint32_t Position[3];void* Source;void* Reachability;
};
static_assert(sizeof(Region_Target)==0x38&&offsetof(Region_Target,Count)==8&&offsetof(Region_Target,Owner)==0x10&&offsetof(Region_Target,Id)==0x18&&offsetof(Region_Target,Position)==0x1c&&offsetof(Region_Target,Source)==0x28&&offsetof(Region_Target,Reachability)==0x30);
struct Table {
 std::uint32_t(*AddRef)(void*);std::uint32_t(*Release)(void*);void*(*Delete)(void*,std::uint32_t);void(*Destroy)(void*);
 bool(*Matches)(void*,std::uint32_t);std::uint64_t(*Evaluator)(void*);void*(*Target)(void*);void*(*Reachability)(void*);void*(*Source)(void*);
 std::uint32_t(*Token)(void*);void*(*Name)(void*,void*);std::uint32_t(*Save)(void*,void*);std::uint32_t(*Load)(void*,ChunkReaderClass*);void*(*Position)(void*);float*(*Bounds)(void*,float*);
};
static_assert(sizeof(Table)==15*8&&offsetof(Table,Token)==0x48&&offsetof(Table,Position)==0x68);
std::uint32_t Add_Reference(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release_Reference(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy_Region(void* p){if(p)Delete_Region_Target(p,1);}
void* Null(void*){return nullptr;}
void* Get_Reachability(void* p){return static_cast<Region_Target*>(p)->Reachability;}
void* Get_Source(void* p){return static_cast<Region_Target*>(p)->Source;}
std::uint32_t Get_Token(void*){return 0x3fffff;}
void* Get_Position(void* p){return static_cast<Region_Target*>(p)->Position;}
struct Zone_Table {
 std::uint32_t(*AddRef)(void*);
 std::uint32_t(*Release)(void*);
 void*(*Delete)(void*,std::uint32_t);
 void(*Destroy)(void*);
 void*(*DefaultData)(void*);
 decltype(&leaf::Zone_Is_Reachable_RG) Contains;
 decltype(&leaf::Find_Filtered_Cached_Object_SS) Filtered;
 decltype(&leaf::Query_Path_Range_UE) Range;
};
static_assert(sizeof(Zone_Table)==8*sizeof(void*));
void Destroy_Zone(void* p){if(p)leaf::ZoneReachabilityClass_Delete_LP(p,1);}
void* Zone_Default_Data(void* p){
 // Retain the registered boundary until the default data type is established.
 return reimpl::original<void*(*)(void*)>(0x14073f700)(p);
}
const Zone_Table zone_table{Add_Reference,Release_Reference,leaf::ZoneReachabilityClass_Delete_LP,
    Destroy_Zone,Zone_Default_Data,leaf::Zone_Is_Reachable_RG,leaf::Find_Filtered_Cached_Object_SS,leaf::Query_Path_Range_UE};
const Table region_table{Add_Reference,Release_Reference,Delete_Region_Target,Destroy_Region,leaf_dv::TacticalRegionAITargetLocationClass_Get_Bit9_Unless_Bit4,leaf::Lookup_Owner_Evaluator_RV,Null,Get_Reachability,Get_Source,Get_Token,leaf::TacticalRegionAITargetLocationClass_Get_Token_Name_LY,leaf::TacticalRegionAITargetLocationClass_Save_OM,leaf::TacticalRegionAITargetLocationClass_Load_NI,Get_Position,leaf::TacticalRegionAITargetLocationClass_Get_Bounds_ME};
}
void Install_Zone_Reachability_Table(void* p) noexcept{*static_cast<const Zone_Table**>(p)=&zone_table;}
void Install_Region_Target_Table(void* p) noexcept{static_cast<Region_Target*>(p)->Table=&region_table;}
void* Construct_Region_Target(void* p,void* owner){
 auto* object=static_cast<Region_Target*>(p);object->Owner=owner;object->Count=0;Install_Region_Target_Table(p);
 object->Id=-1;object->Source=nullptr;object->Reachability=nullptr;return p;
}
void* New_Region_Target(void* owner,const std::uint32_t* position,std::int32_t region){
 if(region==-1)return nullptr;
 void* p=game_stl::Game_New(0x38);Construct_Region_Target(p,owner);auto* object=static_cast<Region_Target*>(p);
 object->Position[0]=position[0];object->Position[1]=position[1];object->Position[2]=position[2];object->Id=region;return p;
}
void* Delete_Region_Target(void* p,std::uint32_t flags){
 // The folded original 4c1b30 destructor only restores the RefCount base and
 // optionally frees 0x38 bytes. It does not destroy the pointers at +28/+30.
 RefCountClass base;static_cast<Region_Target*>(p)->Table=*reinterpret_cast<void**>(&base);
 if(flags&1)game_stl::Game_Delete(p,0x38);return p;
}
}
REIMPL_REPLACE(0x140725310,engine::ai::Construct_Region_Target);
REIMPL_REPLACE(0x140725340,engine::ai::New_Region_Target);
