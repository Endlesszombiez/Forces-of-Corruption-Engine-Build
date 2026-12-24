#include "game/ai/perception_manager.hpp"
#include <exception>
#include <cstdio>
#include <stdexcept>
#include "perception_runtime.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/application/runtime.hpp"
#include "game/io/archive_manager.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_rk/leaf_api_rk.hpp"
#include "game/leaf/leaf_nh/leaf_api_nh.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "core/imports.hpp"
namespace leaf {std::uint64_t Lookup_Perception_Local_GB(void*,std::int32_t);}
namespace engine::ai {
namespace {
void Release(Perception_Evaluator_Map& map){
 std::exception_ptr failure;
 if(map.Head){for(auto* n=map.Head->Next;n!=map.Head;){auto* next=n->Next;void* p=reinterpret_cast<void*>(n->Value);n->Value=0;
  if(p)try{(*static_cast<void*(***)(void*,std::uint32_t)>(p))[0](p,1);}catch(...){if(!failure)failure=std::current_exception();}
  game_stl::Game_Delete(n,0x20);n=next;}map.Head->Next=map.Head->Prev=map.Head;}
 map.Size=0;if(map.BucketsBegin)for(auto* p=map.BucketsBegin;p!=map.BucketsEnd;++p)*p=map.Head;
 if(failure)std::rethrow_exception(failure);
}
void Destroy(Perception_Evaluator_Map& map){
 std::exception_ptr failure;try{Release(map);}catch(...){failure=std::current_exception();}
 if(map.BucketsBegin)game_stl::Deallocate_Bytes(map.BucketsBegin,(map.BucketsCapacity-map.BucketsBegin)*8);game_stl::Game_Delete(map.Head,0x20);map={};
 if(failure)std::rethrow_exception(failure);
}
struct Owner{Perception_Evaluator_Map Map{};bool Active=false,Busy=false;~Owner(){if(Active){Busy=true;try{Destroy(Map);}catch(...){std::fputs("Perception evaluator fallback cleanup callback failed.\n",stderr);}}}};
Owner& State(){static Owner owner;return owner;}
bool Alias(Perception_Context* context,std::int32_t key,std::int32_t source){return leaf::Insert_Evaluator_Alias_QQ(context,key,source)!=0;}
bool Evaluate(const Perception_Context* context,Perception_Evaluation_State& state,double& output){return static_cast<std::uint8_t>(leaf::Evaluate_Owned_Token_RZ(const_cast<Perception_Context*>(context),&state,&output))!=0;}
void Hash(const Perception_Context& context,const Perception_Function& function){(void)leaf::Update_Linked_Context_Hash_RK(const_cast<Perception_Context*>(&context),const_cast<Perception_Function*>(&function));}
bool Check(const std::string& name){return leaf::Check_Cached_File_Date_NH(&name);}
void Cache(const std::string& name){leaf::Cache_File_Modification_Time_QO(&name);}
const Perception_Conversion* Conversion(const std::string& name){return reinterpret_cast<const Perception_Conversion*>(leaf::Find_Global_Named_Value_SC(&name));}
}
Perception_Evaluator_Map& Global_Perception_Evaluators(){
 auto& owner=State();if(owner.Busy)throw std::logic_error("Reentrant perception evaluator access");
 if(!owner.Active){owner.Busy=true;try{owner.Map.Construct();owner.Active=true;owner.Busy=false;}catch(...){Destroy(owner.Map);owner.Busy=false;throw;}}return owner.Map;
}
void Clear_Perception_Evaluators(){auto& owner=State();if(owner.Active&&!owner.Busy){owner.Busy=true;try{Release(owner.Map);owner.Busy=false;}catch(...){owner.Busy=false;throw;}}}
void Shutdown_Perception_Evaluators(){auto& owner=State();if(owner.Active&&!owner.Busy){owner.Busy=true;try{Destroy(owner.Map);owner.Active=false;owner.Busy=false;}catch(...){owner.Active=false;owner.Busy=false;throw;}}}
std::uint64_t Lookup_Perception_Local(void* map,std::uint32_t key){return leaf::Lookup_Perception_Local_GB(map,static_cast<std::int32_t>(key));}
std::uint64_t Lookup_Perception_Value(void* owner,std::uint32_t key){
 auto& map=*reinterpret_cast<Perception_Evaluator_Map*>(static_cast<char*>(owner)+0x38);
 const auto folded=(key^0xdeadbeefU)&0x7fffffffU;
 const auto step=static_cast<std::int32_t>((folded%0x1f31dU)*0x41a7U-(folded/0x1f31dU)*0xb14U);
 const auto hash=static_cast<std::int32_t>(static_cast<std::uint32_t>(step)+(step<0?0x7fffffffU:0));
 auto** bucket=map.BucketsBegin+2*(static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&map.Mask);
 auto* n=bucket[1];const auto signedKey=static_cast<std::int32_t>(key);
 if(n!=map.Head){while(signedKey<n->Key){if(n==bucket[0]){n=map.Head;break;}n=n->Prev;}if(n!=map.Head&&n->Key==signedKey)return n->Value;}
 return Lookup_Perception_Local(&Global_Perception_Evaluators(),key);
}
bool Perception_Evaluation_State::Add(std::int32_t key,double payload){return leaf::Add_Weighted_Lua_Value_TT(this,static_cast<std::uint32_t>(key),payload);}
void Perception_Evaluation_State::Clear(){(void)leaf::Clear_Planner_Resources_WH(this);}
void Bind_Perception_Callbacks(Perception_Initialize initialize){
 static_assert(sizeof(engine::application::Current().Quit)==sizeof(bool));
 initialize(foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token),Alias,Evaluate,Hash,foundation::random_range_global,nullptr,Check,Cache,Conversion,&Perception_Evaluation_State::Add,&Perception_Evaluation_State::Clear,The_Archive_Manager(),&engine::application::Current().Quit,FileClass::Priority_Data_Roots());
}
void Bind_Perception_Runtime(){Bind_Perception_Callbacks(engine::ai::Initialize_Native_Perception);}
}
