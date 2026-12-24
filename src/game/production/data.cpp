#include "data.hpp"
#include "game/simulation/random_state.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_au/leaf_api_au.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include <new>
namespace engine::production {
Planet_Build_Task::Planet_Build_Task() noexcept=default;
Planet_Task_List::~Planet_Task_List(){while(Count){void* detached;net::Take_Membership(this,&detached);}}
Planet_Build_Queue::Planet_Build_Queue(std::int32_t category):Category(category){
 Tasks=new Planet_Task_List;
 try{
 const auto upper=static_cast<std::int32_t>(static_cast<float>(*simulation::Synchronizer_Field<std::int32_t,0x20>())+.5f);
 RandomToken=foundation::random_integer(simulation::Random_State_Field<>(),1,upper);
 }catch(...){delete Tasks;Tasks=nullptr;throw;}
}
Planet_Build_Queue::~Planet_Build_Queue(){
 if(Tasks){while(Tasks->Count){void* detached;void* task=net::Take_Membership(Tasks,&detached);if(task)(*static_cast<void*(***)(void*,std::uint32_t)>(task))[0](task,1);}delete Tasks;}
 game_stl::Free_Storage(&Records);
 if(Selected)reinterpret_cast<RefCountClass*>(static_cast<std::uint8_t*>(Selected)+0x30)->Release();
}
void Planet_Build_Queue::Receive_Signal(void* sender,std::int32_t event,void* data){leaf::On_Planet_Build_Event_ZO(this,sender,event,data);}
Modifier_Map::Modifier_Map(){
 // HashMapLayout retains the recovered constructor ABI; own its partial sentinel.
 try{Value.Construct();}catch(...){foundation::Deallocate(Value.Head);throw;}
}
Modifier_Map::~Modifier_Map(){
 for(auto* p=Value.Head->Next;p!=Value.Head;){auto* next=p->Next;modifiers::Destroy_Modifier_Tree(&p->Value);foundation::Deallocate(p);p=next;}
 game_stl::Deallocate_Bytes(Value.BucketsBegin,static_cast<std::uint64_t>(Value.BucketsCapacity-Value.BucketsBegin)*sizeof(*Value.BucketsBegin));foundation::Deallocate(Value.Head);
}
Production_Data::Production_Data(){
 Tasks[0]=new Planet_Build_Queue(0);
 try{Tasks[1]=new Planet_Build_Queue(1);}catch(...){delete Tasks[0];throw;}
}
Production_Data::~Production_Data(){for(unsigned i=0;i<2;++i){Queues[i].Clear();delete Tasks[i];}}
std::uint32_t Production_Data::Save(ChunkWriterClass* writer){return leaf::Save_Task_Lists_ZA(this,writer);}
std::uint32_t Production_Data::Load(void* reader){return leaf::Load_Construction_State_UC(this,reader);}
void* Construct_Task_List(void* p){return ::new(p)Planet_Task_List;}
void* Delete_Task_List(void* p,std::uint32_t flags){auto* list=static_cast<Planet_Task_List*>(p);if(flags&1)delete list;else list->~Planet_Task_List();return p;}
void* Delete_Planet_Task(void* p,std::uint32_t flags){auto* task=static_cast<Planet_Build_Task*>(p);if(flags&1)delete task;else task->~Planet_Build_Task();return p;}
void* Delete_Planet_Task_Reference(void* p,std::uint32_t flags){return Delete_Planet_Task(static_cast<std::uint8_t*>(p)-0x10,flags);}
static_assert(sizeof(Planet_Build_Task)==0x58 && offsetof(Planet_Build_Task,Type)==0x20 && offsetof(Planet_Build_Task,Sentinel)==0x40 && offsetof(Planet_Build_Task,Index)==0x54);
static_assert(sizeof(Planet_Build_Queue)==0x58 && offsetof(Planet_Build_Queue,Tasks)==0x10 && offsetof(Planet_Build_Queue,Selected)==0x18 && offsetof(Planet_Build_Queue,Records)==0x38 && offsetof(Planet_Build_Queue,Category)==0x54);
static_assert(sizeof(Production_Data)==0xc8 && offsetof(Production_Data,Queues)==8 && offsetof(Production_Data,Tasks)==0x38 && offsetof(Production_Data,Maps)==0x48);
}
namespace leaf {
void* Construct_AI_Planet_Build_Queue_KM(void* p,std::int32_t category){return ::new(p)engine::production::Planet_Build_Queue(category);}
void* AIPlanetBuildQueueClass_Delete_MQ(void* p,std::uint32_t flags){auto* queue=static_cast<engine::production::Planet_Build_Queue*>(p);if(flags&1)delete queue;else queue->~Planet_Build_Queue();return p;}
void* ProductionDataPackClass_Construct_OQ(void* p){return ::new(p)engine::production::Production_Data;}
std::uintptr_t Destroy_Production_Data_PN(void* p){static_cast<engine::production::Production_Data*>(p)->~Production_Data();return reinterpret_cast<std::uintptr_t>(p);}
void* Construct_AI_Planet_Build_Task(void* p){return ::new(p)engine::production::Planet_Build_Task;}
}
REIMPL_REPLACE(0x14053b5c0,leaf::Construct_AI_Planet_Build_Queue_KM);
REIMPL_REPLACE(0x14053b720,leaf::AIPlanetBuildQueueClass_Delete_MQ);
REIMPL_REPLACE(0x140559680,leaf::ProductionDataPackClass_Construct_OQ);
REIMPL_REPLACE(0x1405597e0,leaf::Destroy_Production_Data_PN);
REIMPL_REPLACE(0x1406954b0,leaf::Construct_AI_Planet_Build_Task);
REIMPL_REPLACE(0x14053b6a0,engine::production::Delete_Task_List);
REIMPL_REPLACE(0x140695510,engine::production::Delete_Planet_Task);
REIMPL_REPLACE(0x1406954fc,engine::production::Delete_Planet_Task_Reference);
