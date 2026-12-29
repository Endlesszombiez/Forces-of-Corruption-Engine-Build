#include "planet_target.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_re/leaf_api_re.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include <cstddef>
#include <cstring>
namespace engine::ai {
namespace {
struct Planet_Target {
 const void* Table;std::uint32_t References;std::uint8_t UnwrittenC[4];void* Owner;
 const void* Listener;void* Links;void* Planet;void* Reachability;
};
static_assert(sizeof(Planet_Target)==0x38&&offsetof(Planet_Target,Owner)==0x10&&offsetof(Planet_Target,Listener)==0x18&&offsetof(Planet_Target,Planet)==0x28&&offsetof(Planet_Target,Reachability)==0x30);
struct Target_Table {
 std::uint32_t(*AddRef)(void*);std::uint32_t(*Release)(void*);void*(*Delete)(void*,std::uint32_t);void(*Destroy)(void*);
 std::uint32_t(*Matches)(void*,std::uint32_t,void*);std::uint64_t(*Evaluator)(void*);void*(*Planet)(void*);void*(*Reachability)(void*);void*(*Null)(void*);
 std::uint32_t(*Id)(void*);void*(*Name)(void*,void*);std::uint8_t(*Save)(void*,void*);std::uint32_t(*Load)(void*,void*);void*(*Position)(void*);void*(*ClearPair)(void*,void*);
};
struct Listener_Table {void*(*Delete)(void*,std::uint32_t);std::uintptr_t(*Disconnect)(void*);bool(*Enabled)(void*);};
struct Reachability_Table {
 std::uint32_t(*AddRef)(void*);std::uint32_t(*Release)(void*);void*(*Delete)(void*,std::uint32_t);void(*Destroy)(void*);
 void*(*DefaultData)(void*);bool(*Contains)(void*,void*,std::uint32_t,std::uint8_t);
 void*(*Filtered)(void*,std::uint32_t,std::uintptr_t,void*,void*);float(*Threshold)(void*,void*,std::int32_t);
};
static_assert(sizeof(Target_Table)==15*8&&sizeof(Listener_Table)==3*8&&sizeof(Reachability_Table)==8*8);
std::uint32_t Add_Reference(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release_Reference(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy_Target(void* p){if(p)leaf::PlanetAITargetLocationClass_Delete_ME(p,1);}
void Destroy_Reachability(void* p){if(p)leaf::PlanetReachabilityClass_Delete(p,1);}
void* Planet(void* p){return static_cast<Planet_Target*>(p)->Planet;}
void* Reachability(void* p){return static_cast<Planet_Target*>(p)->Reachability;}
void* Null(void*){return nullptr;}
std::uint32_t Id(void*){return 0x3fffff;}
void* Position(void* p){return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(static_cast<Planet_Target*>(p)->Planet)+0x78);}
void* Clear_Pair(void*,void* out){const std::uint64_t empty[2]{};std::memcpy(out,empty,sizeof empty);return out;}
bool True(void*){return true;}
void* Default_Reachability_Data(void*){
 // Preserve this unverified original global boundary if slot4 is reached.
 // No fabricated empty collection or readiness value is substituted.
 return reimpl::at<void>(0x140a44378);
}
const Target_Table target_table{Add_Reference,Release_Reference,leaf::PlanetAITargetLocationClass_Delete_ME,Destroy_Target,leaf::Evaluate_Player_Relation_WW,leaf::PlanetAITargetLocationClass_Find_Evaluator_QW,Planet,Reachability,Null,Id,leaf::PlanetAITargetLocationClass_Get_Name,leaf::PlanetAITargetLocation_Save_RE,leaf::Load_Planet_Reachability_UM,Position,Clear_Pair};
const Listener_Table listener_table{Delete_Planet_Target_Listener,leaf::PlanetAITargetLocation_Disconnect_MS,True};
const Reachability_Table reachability_table{Add_Reference,Release_Reference,leaf::PlanetReachabilityClass_Delete,Destroy_Reachability,Default_Reachability_Data,leaf::Is_Perception_Member_YO,leaf::Find_Filtered_Perception_YM,leaf::Evaluate_Path_Threshold_UJ};
}
std::uint32_t Trace_Planet_Id(const void* target) noexcept {
    if (!target) return UINT32_MAX;
    const void* table;
    std::memcpy(&table,target,sizeof table);
    if (table != &target_table) return UINT32_MAX-1;
    const auto* planet=static_cast<const Planet_Target*>(target)->Planet;
    std::uint32_t id=0x3fffff;
    if (planet) std::memcpy(&id,static_cast<const std::uint8_t*>(planet)+0x50,sizeof id);
    return id;
}
void* Find_Planet_Target(void* const* first,void* const* last,const void* planet) noexcept {
    if (!planet) return nullptr;
    for (; first != last; ++first) {
        auto* target = static_cast<Planet_Target*>(*first);
        if (target && target->Planet == planet) return target;
    }
    return nullptr;
}
void Install_Planet_Target_Tables(void* p) noexcept {auto* object=static_cast<Planet_Target*>(p);object->Table=&target_table;object->Listener=&listener_table;}
void Install_Planet_Reachability_Table(void* p) noexcept {const void* table=&reachability_table;std::memcpy(p,&table,sizeof table);}
void* Construct_Planet_Target_Header(void* p,void* owner){
 auto* object=static_cast<Planet_Target*>(p);Install_Planet_Target_Tables(p);object->References=0;object->Owner=owner;
 object->Links=nullptr;object->Planet=nullptr;object->Reachability=nullptr;return p;
}
void* Delete_Planet_Target_Listener(void* p,std::uint32_t flags){return leaf::PlanetAITargetLocationClass_Delete_ME(static_cast<unsigned char*>(p)-0x18,flags);}
}
