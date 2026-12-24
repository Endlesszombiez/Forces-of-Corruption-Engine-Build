#include "build_task.hpp"
#include "game/signals/generator.hpp"
#include "game/leaf/leaf_abe/leaf_api_abe.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/render/ref_count.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstring>
#include <cstdlib>
#include <exception>
namespace engine::ai {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Primary {Delete Destroy;bool(*Process)(void*,std::int32_t,std::int32_t);};
struct Reference {std::uint32_t(*Add)(void*);std::uint32_t(*Release)(void*);Delete Destroy;void(*Delete)(void*);};
struct Listener {Delete Destroy;void(*Receive)(void*,void*,std::uint32_t,void*);bool(*Enabled)(void*);};
struct Generator {Delete Destroy;};
static_assert(sizeof(Primary)==16&&sizeof(Reference)==32&&sizeof(Listener)==24&&sizeof(Generator)==8);
struct Destruction {void* Self;bool Remove;Destruction* Previous;static thread_local Destruction* Active;Destruction(void* p,bool remove):Self(p),Remove(remove),Previous(Active){Active=this;}~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0xe8);}};
thread_local Destruction* Destruction::Active=nullptr;
struct Delivery {void* Self;bool Destroy=false,Remove=false;Delivery* Previous;static thread_local Delivery* Active;explicit Delivery(void* p):Self(p),Previous(Active){Active=this;}~Delivery(){Active=Previous;}};
thread_local Delivery* Delivery::Active=nullptr;
void Finish(void*,bool);
void Complete_Generator(void* p,bool remove){Finish(static_cast<char*>(p)-0x50,remove);}
void Finish(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->Remove|=remove;return;}
 Delivery* outer=nullptr;for(auto* d=Delivery::Active;d;d=d->Previous)if(d->Self==p)outer=d;
 if(outer){outer->Destroy=true;outer->Remove|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(static_cast<char*>(p)+0x50,Complete_Generator,remove))return;
 Destruction scope(p,remove);leaf::Destroy_Build_Task_Contents_RB(p,remove?1u:0u);
}
template<class F> bool Call(void* p,F&& f){
 bool result=false,destroy=false,remove=false;std::exception_ptr failure;
 {Delivery frame(p);try{result=f();}catch(...){failure=std::current_exception();}destroy=frame.Destroy;remove=frame.Remove;}
 if(destroy)try{Finish(p,remove);}catch(...){if(!failure)failure=std::current_exception();}
 if(failure)std::rethrow_exception(failure);return result;
}
bool Process(void* p,std::int32_t event,std::int32_t state){return Call(p,[&]{return leaf::Process_Build_Task_ABE(p,event,state);});}
void Receive(void* p,void* sender,std::uint32_t signal,void* data){Call(static_cast<char*>(p)-0x40,[&]{leaf::Handle_Build_Task_Signal_ZN(p,sender,signal,data);return true;});}
std::uint32_t Add(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void* Delete_Reference(void* p,std::uint32_t f){return Delete_Build_Task(static_cast<char*>(p)-0x30,f);}
void* Delete_Listener(void* p,std::uint32_t f){return Delete_Build_Task(static_cast<char*>(p)-0x40,f);}
void* Delete_Generator(void* p,std::uint32_t f){return Delete_Build_Task(static_cast<char*>(p)-0x50,f);}
void Delete_Referenced(void* p){Delete_Reference(p,1);}
bool True(void*){return true;}
bool Pure(void*,std::int32_t,std::int32_t){std::abort();}
const Primary primary{Delete_Build_Task,Process},base{Delete_Build_Task,Pure};
const Reference references{Add,Release,Delete_Reference,Delete_Referenced};
const Listener listener{Delete_Listener,Receive,True};
const Generator generator{Delete_Generator};
}
std::uint32_t& Build_Task_Production_Id() noexcept{static std::uint32_t value=0;return value;}
void Install_Build_Task_Tables(void* p) noexcept{auto* b=static_cast<char*>(p);*reinterpret_cast<const Primary**>(b)=&primary;*reinterpret_cast<const Reference**>(b+0x30)=&references;*reinterpret_cast<const Listener**>(b+0x40)=&listener;*reinterpret_cast<const Generator**>(b+0x50)=&generator;}
void Install_Build_Task_Base_Tables(void* p) noexcept{auto* b=static_cast<char*>(p);SignalListenerClass l;RefCountClass r;std::memcpy(b+0x40,&l,sizeof(void*));std::memcpy(b+0x30,&r,sizeof(void*));*reinterpret_cast<const Primary**>(b)=&base;}
void Destroy_Build_Task_Generator(void* p){engine::signals::Destroy_Owner_Generator(static_cast<char*>(p)+0x50,const_cast<Generator*>(&generator),Complete_Generator);}
void* Delete_Build_Task(void* p,std::uint32_t f){Finish(p,(f&1)!=0);return p;}
}
