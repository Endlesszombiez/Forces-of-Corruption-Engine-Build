#include "scheduled_queue.hpp"
#include "game/ai/decision_trace.hpp"
#include "queue.hpp"
#include "event.hpp"
#include "ev_c/fleet_management_event.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/net/internet_player.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/players/registry_access.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include <bit>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
namespace events {
namespace {
using UInt_Vector=foundation::OwnedTrivialVector<std::uint32_t>;
class Owned_Players {
public:
 virtual ~Owned_Players(){if(Vector){if(IsAllocated)HeapFree(GetProcessHeap(),0,Vector);else engine::net::Delete_Internet_Player(Vector,3);Vector=nullptr;Count=Max=0;}}
 engine::net::Internet_Player* Vector=nullptr;int Count=0;int Max:31=0;int IsAllocated:1=0;
};
static_assert(sizeof(Owned_Players)==0x18);
struct Layout {
 Event_Queue Base;Event_List Replay,Recorded;UInt_Vector Samples[4];std::uint32_t Key_Index;std::uint8_t Suppress_Keys,Recording,Replaying,PadBF;
 game_stl::String Text[3];std::byte Pad120[8];game_stl::String Recording_Name;std::uint32_t Mode;std::uint8_t Execute_Pending;std::byte Pad14D[3];Owned_Players Players;std::uint8_t Players_Flag;std::byte Tail[7];
};
static_assert(sizeof(Layout)==kScheduledQueueBytes && offsetof(Layout,Replay)==0x28 && offsetof(Layout,Recorded)==0x40 && offsetof(Layout,Samples)==0x58 && offsetof(Layout,Key_Index)==0xb8 && offsetof(Layout,Text)==0xc0 && offsetof(Layout,Recording_Name)==0x128 && offsetof(Layout,Players)==0x150 && offsetof(Layout,Players_Flag)==0x168);
const Queue_Table table{Clear_Scheduled_Queue,Append_Event};
alignas(Layout) std::byte storage[kScheduledQueueBytes]{};bool initialized=false,exit_registered=false;
Layout& Q(void* p){return *static_cast<Layout*>(p);}
void Clear_Text(game_stl::String& t){if(t.Capacity>=16)t.Pointer[0]=0;else t.Buffer[0]=0;t.Size=0;}
void Empty_Text(game_stl::String& t){std::memset(t.Buffer,0,8);t.Size=0;t.Capacity=15;}
void Unlink(Event_List& list,EventClass* e){if(e->Next)e->Next->Previous=e->Previous;if(e->Previous)e->Previous->Next=e->Next;if(list.First==e)list.First=e->Next;if(list.Last==e)list.Last=e->Previous;--list.Count;e->Next=e->Previous=nullptr;}
void Drain(Event_List& list){while(list.First){auto* e=list.First;Unlink(list,e);e->Release();}}
void Reserve_One(UInt_Vector& v){if(v.Count()>=v.VectorMax){const auto cap=static_cast<unsigned>(v.VectorMax);foundation::resize_trivial_vector(v.Storage(),cap+(std::max)(cap/10,10u),false,true);}}
void Execute_And_Release(Layout& q,EventClass* event,EventClass* next,std::int32_t original_frame,bool replay=false){
 try{
  if(engine::ai::Trace_Decisions()){
   std::fprintf(stderr,"AI trace event=%d player=%d scheduled=%d",event->Type,event->PlayerID,original_frame);
   if(original_frame!=-1){
    const auto& targets=static_cast<ScheduledEventClass*>(event)->Targets;
    for(int i=0;i<targets.Count();++i)std::fprintf(stderr," %d",targets.Vector[i]);
   }
   if(event->Type==FleetManagementEventClass::kEventType){
    const auto* fleet=static_cast<FleetManagementEventClass*>(event);
    std::fprintf(stderr," op=%d ids=%d,%d,%d,%d",fleet->Operation,fleet->Unknown_0x48,fleet->Unknown_0x4c,fleet->Unknown_0x50,fleet->Unknown_0x54);
   }
   std::fputc('\n',stderr);
  }
  if(q.Recording)Record_Event(&q,event);
  if(replay){
   if(std::bit_cast<std::int32_t>(q.Key_Index)<q.Samples[2].Count())++q.Key_Index;
  }else if(engine::development::Background()&&engine::development::Environment("EAW_FORK_MOVE_FLEET")=="1"&&(event->Type==0||event->Type==10)){
   std::fprintf(stderr,"Fork command execute: type=%d player=%d frame=%d\n",event->Type,event->PlayerID,static_cast<ScheduledEventClass*>(event)->ExecuteFrame);
   std::fflush(stderr);
  }
  // Keep both events in the recording. Match their original frames before
  // the network synchronizer rounds the first one to its execution frame.
  if(!FleetManagementEventClass::Defer_Landing(event,next,original_frame))event->Execute();
 }catch(...){event->Release();throw;}
 event->Release();
}
}
void* Construct_Scheduled_Queue(void* p){auto& q=Q(p);Construct_Queue(&q.Base);q.Base.Table=&table;q.Replay.First=q.Replay.Last=q.Recorded.First=q.Recorded.Last=nullptr;q.Replay.Count=q.Recorded.Count=0;for(auto& v:q.Samples){new(&v)UInt_Vector;v.IsAllocated=-1;}q.Key_Index=0;q.Suppress_Keys=q.Recording=q.Replaying=0;for(auto& text:q.Text)Empty_Text(text);Empty_Text(q.Recording_Name);q.Mode=0;q.Execute_Pending=0;new(&q.Players)Owned_Players;q.Players_Flag=0;return p;}
std::uintptr_t Clear_Scheduled_Queue(void* p){auto& q=Q(p);Drain(q.Replay);Drain(q.Recorded);q.Recording=q.Replaying=0;Clear_Text(q.Text[0]);for(auto& v:q.Samples)v.Clear();q.Key_Index=0;q.Suppress_Keys=0;Clear_Text(q.Text[2]);Clear_Text(q.Recording_Name);return Clear_Queue(&q.Base);}
REIMPL_REPLACE(0x1402c1e30,Clear_Scheduled_Queue);
void Destroy_Scheduled_Queue(void* p){auto& q=Q(p);Drain(q.Replay);Drain(q.Recorded);Clear_Queue(&q.Base);q.Players.~Owned_Players();game_stl::Tidy(&q.Recording_Name);for(unsigned i=3;i>0;--i)game_stl::Tidy(&q.Text[i-1]);for(unsigned i=4;i>0;--i)q.Samples[i-1].~UInt_Vector();Destroy_Queue(&q.Base);}
REIMPL_REPLACE(0x1402c08e0,Destroy_Scheduled_Queue);
void* Scheduled_Storage(){if(!initialized){Construct_Scheduled_Queue(storage);if(!exit_registered){if(std::atexit(Shutdown_Scheduled_Queue)){Destroy_Scheduled_Queue(storage);throw std::runtime_error("Could not register scheduled queue shutdown");}exit_registered=true;}initialized=true;}return storage;}
void Shutdown_Scheduled_Queue(){if(initialized){Destroy_Scheduled_Queue(storage);initialized=false;}}
REIMPL_REPLACE(0x1407ef0d0,Shutdown_Scheduled_Queue);
void* Normalize_Scheduled_Instance(void* p,const void* original){return p==original?Scheduled_Storage():p;}
void Record_Event(void* p,void* value){auto* e=static_cast<EventClass*>(value);if(!e || !e->Unknown_Slot_7())return;auto& q=Q(p);if(e->Next || e->Previous || q.Recorded.First==e || q.Recorded.Last==e)throw std::logic_error("Recording requires a detached event");
 // Reserve both samples before publishing the event. A failed second reserve may
 // grow capacity, but does not publish a reference or a partial sample pair.
 Reserve_One(q.Samples[0]);Reserve_One(q.Samples[1]);e->Previous=q.Recorded.Last;if(q.Recorded.Last)q.Recorded.Last->Next=e;else q.Recorded.First=e;e->Next=nullptr;q.Recorded.Last=e;++q.Recorded.Count;e->AddRef();q.Samples[0].Append(*engine::simulation::Synchronizer_Field<std::uint32_t,0xb0a8>());q.Samples[1].Append(*engine::simulation::Synchronizer_Field<std::uint32_t,0xb0ac>());}
REIMPL_REPLACE(0x1402c1cf0,Record_Event);
void Process_Frame_Events(void* p,std::int32_t frame,const Schedule_Services& services){auto& q=Q(p);
 if(q.Replaying)for(auto* event=q.Replay.First;event;){auto* next=event->Next;if(static_cast<ScheduledEventClass*>(event)->ExecuteFrame>frame)break;Unlink(q.Replay,event);
  // Original key query27cef0 is a pure lookup with discarded result. Retain the
  // key cursor advance, without its original executable call.
  Execute_And_Release(q,event,next,static_cast<ScheduledEventClass*>(event)->ExecuteFrame,true);
  event=next;
 }
 if(q.Replaying && !q.Execute_Pending)return;
 const auto count=players::Primary_Count();for(int i=0;i<count;++i){auto* player=collision::Find_Owner_By_Index(players::Primary_Storage(),i);if(!player)continue;std::int32_t id;std::memcpy(&id,static_cast<std::byte*>(player)+0x4c,4);
  for(auto* event=q.Base.First;event;){auto* next=event->Next;auto next_frame=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(frame)+1);bool process=true;std::int32_t original_frame=-1;
   if(event->Unknown_Slot_7()){auto* scheduled=static_cast<ScheduledEventClass*>(event);original_frame=scheduled->ExecuteFrame;if(scheduled->ExecuteFrame<=frame){next_frame=services.Snap_Frame(scheduled->ExecuteFrame);scheduled->ExecuteFrame=next_frame;if(next_frame<frame){services.Network_Mode();goto ready;}}if(next_frame>frame && services.Network_Mode())process=false;}
ready:if(process && event->PlayerID==id){Detach_Event(&q.Base,event);if(q.Recording || (q.Replaying && q.Execute_Pending))q.Recording=1;Execute_And_Release(q,event,next,original_frame);}event=next;}
 }
}
void Drain_Local_Events(void* outgoing,void* scheduled){auto& source=*static_cast<Event_Queue*>(outgoing);while(source.Count>0){auto* e=Take_First(outgoing);if(!e)throw std::logic_error("Outgoing queue count disagrees with links");try{if(e->Unknown_Slot_7())static_cast<ScheduledEventClass*>(e)->ExecuteFrame=*engine::simulation::Synchronizer_Field<std::uint32_t,0>();Append_Event(scheduled,e);}catch(...){e->Release();throw;}e->Release();}}
}
