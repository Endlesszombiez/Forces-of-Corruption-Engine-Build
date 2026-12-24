#include "plan_behavior.hpp"
#include "diagnostics.hpp"
#include "player_lifetime.hpp"
#include "game/leaf/leaf_acr/leaf_api_acr.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/render/ref_count.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/statics/msvc_stl.hpp"
#include <exception>
namespace engine::ai {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Listener_Table {Delete Destroy;void(*Receive)(void*,void*,std::int32_t,void*);bool(*Enabled)(void*);};
struct Reference_Table {std::uint32_t(*Add)(void*);std::uint32_t(*Release)(void*);Delete Destroy;void(*Delete)(void*);};
struct Diagnostics_Table {Delete Destroy;void*(*Node)(void*);};
struct Node {const void* Table;void* Owner;};
struct Node_Table {void*(*Type)(void*);Delete Destroy;void(*Text)(void*);void(*Children)(void*);void*(*Name)(void*,void*);};
static_assert(sizeof(Listener_Table)==24&&sizeof(Reference_Table)==32&&sizeof(Diagnostics_Table)==16&&sizeof(Node)==16&&sizeof(Node_Table)==40);
struct Destruction {void* Self;bool Remove;Destruction* Previous;static thread_local Destruction* Active;Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0xb0);}};
thread_local Destruction* Destruction::Active=nullptr;
struct Delivery {void* Self;bool Destroy=false,Remove=false;Delivery* Previous;static thread_local Delivery* Active;explicit Delivery(void* p):Self(p),Previous(Active){Active=this;}~Delivery(){Active=Previous;}};
thread_local Delivery* Delivery::Active=nullptr;
void Finish(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=remove;return;}
 Delivery* outer=nullptr;for(auto* d=Delivery::Active;d;d=d->Previous)if(d->Self==p)outer=d;
 if(outer){outer->Destroy=true;outer->Remove|=remove;return;}
 Destruction scope(p,remove);leaf::Destroy_Plan_Behavior_Contents_YY(p);
}
void Receive(void* p,void* source,std::int32_t signal,void* data){
 bool destroy=false,remove=false;std::exception_ptr failure;
 {Delivery delivery(p);try{leaf::PlanBehaviorClass_Receive_Signal_ACR(p,source,signal,data);}catch(...){failure=std::current_exception();}destroy=delivery.Destroy;remove=delivery.Remove;}
 if(destroy)try{Finish(p,remove);}catch(...){if(!failure)failure=std::current_exception();}
 if(failure)std::rethrow_exception(failure);
}
bool True(void*){return true;}
std::uint32_t Add(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void* Delete_Reference(void* p,std::uint32_t flags){return Delete_Plan_Behavior(static_cast<unsigned char*>(p)-0x10,flags);}
void* Delete_Diagnostics(void* p,std::uint32_t flags){return Delete_Plan_Behavior(static_cast<unsigned char*>(p)-0x20,flags);}
void Delete_Referenced(void* p){Delete_Reference(p,1);}
const Listener_Table listener{Delete_Plan_Behavior,Receive,True};
const Reference_Table references{Add,Release,Delete_Reference,Delete_Referenced};
const Diagnostics_Table diagnostics{Delete_Diagnostics,New_Plan_Behavior_Diagnostic};
const Node_Table node{Plan_Behavior_Diagnostic_Type,Delete_AIPlayer_Diagnostic,leaf::Print_Diagnostic_Node_WD,leaf::Print_Owner_Diagnostics_WG,leaf::Get_Plan_Name_TT};
}
void* Plan_Behavior_Diagnostic_Type(void*){struct Type {std::uint64_t Unused;void* Parent;};static Type type{0,Diagnostics_Node_Descriptor()};return &type;}
void Install_Plan_Behavior_Tables(void* p) noexcept{auto* b=static_cast<unsigned char*>(p);*reinterpret_cast<const Listener_Table**>(b)=&listener;*reinterpret_cast<const Reference_Table**>(b+0x10)=&references;*reinterpret_cast<const Diagnostics_Table**>(b+0x20)=&diagnostics;}
void Install_Plan_Behavior_Base_Tables(void* p) noexcept{SignalListenerClass base_listener;RefCountClass base_reference;auto* b=static_cast<unsigned char*>(p);std::memcpy(b,&base_listener,sizeof(void*));std::memcpy(b+0x10,&base_reference,sizeof(void*));}
void* Delete_Plan_Behavior(void* p,std::uint32_t flags){Finish(p,(flags&1)!=0);return p;}
void* New_Plan_Behavior_Diagnostic(void* p){auto* value=static_cast<Node*>(game_stl::Game_New(sizeof(Node)));value->Table=&node;value->Owner=static_cast<unsigned char*>(p)-0x20;return value;}
}
