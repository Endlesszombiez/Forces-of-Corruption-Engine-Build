#include "target_location_reference.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_rf/leaf_api_rf.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include <exception>
namespace engine::ai {
namespace {
struct Reference {
 const void* Table;std::uint32_t Count;std::uint8_t UnwrittenC[4];void* Owner;
 const void* Listener;MultiLinkedListNode* Links;void* Target;std::uint32_t Id;std::int32_t Index;
};
static_assert(sizeof(Reference)==0x38&&offsetof(Reference,Count)==8&&offsetof(Reference,Owner)==0x10&&offsetof(Reference,Listener)==0x18&&offsetof(Reference,Links)==0x20&&offsetof(Reference,Target)==0x28&&offsetof(Reference,Id)==0x30&&offsetof(Reference,Index)==0x34);
struct Table {
 std::uint32_t(*AddRef)(void*);std::uint32_t(*Release)(void*);void*(*Delete)(void*,std::uint32_t);void(*Destroy)(void*);
 bool(*Matches)(void*,std::uint32_t,void*);std::uint64_t(*Evaluator)(void*);void*(*Target)(void*);void*(*Null7)(void*);void*(*Null8)(void*);
 std::uint32_t(*Id)(void*);void*(*Name)(void*,void*);std::uint8_t(*Save)(void*,void*);std::uint32_t(*Load)(void*,void*);void*(*Position)(void*);float*(*Rectangle)(void*,float*);
};
struct Listener_Table {void*(*Delete)(void*,std::uint32_t);std::uintptr_t(*Disconnect)(void*);bool(*Enabled)(void*);};
static_assert(sizeof(Table)==15*8&&sizeof(Listener_Table)==3*8);
struct Destruction {
 Reference* Self;bool Remove;Destruction* Previous;
 static thread_local Destruction* Active;
 Destruction(Reference* self,bool remove):Self(self),Remove(remove),Previous(Active){Active=this;}
 ~Destruction(){Active=Previous;if(Remove)game_stl::Game_Delete(Self,0x38);}
};
thread_local Destruction* Destruction::Active=nullptr;
struct Notification {
 Reference* Self;bool Destroy,Remove;Notification* Previous;
 static thread_local Notification* Active;
};
thread_local Notification* Notification::Active=nullptr;
void Finish(Reference*,bool);
bool Destroying(void* p){for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p)return true;return false;}
std::uint32_t Add_Reference(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release_Reference(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy_Reference(void* p){if(p)Delete_Target_Location_Reference(p,1);}
void* Get_Target(void* p){return static_cast<Reference*>(p)->Target;}
void* Null(void*){return nullptr;}
std::uint32_t Get_Id(void* p){return static_cast<Reference*>(p)->Id;}
void* Get_Position(void* p){return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(static_cast<Reference*>(p)->Target)+0x78);}
bool True(void*){return true;}
std::uintptr_t Disconnect(void* listener){
 // Release of Target can synchronously notify this listener during destruction.
 // The outer cleanup owns that reference and unlinks every membership afterward.
 if(Destroying(static_cast<unsigned char*>(listener)-0x18))return 0;
 Notification frame{reinterpret_cast<Reference*>(static_cast<unsigned char*>(listener)-0x18),false,false,Notification::Active};
 Notification::Active=&frame;std::exception_ptr failure;std::uintptr_t result=0;
 try{result=leaf::TacticalUnitAITargetLocation_Disconnect_MS(listener);}catch(...){failure=std::current_exception();}
 Notification::Active=frame.Previous;
 if(frame.Destroy)try{Finish(frame.Self,frame.Remove);}catch(...){if(!failure)failure=std::current_exception();}
 if(failure)std::rethrow_exception(failure);
 return result;
}
const Table reference_table{Add_Reference,Release_Reference,Delete_Target_Location_Reference,Destroy_Reference,leaf::TacticalUnitAITargetLocationClass_Matches_RF,leaf::Find_Owner_Evaluator_SG,Get_Target,Null,Null,Get_Id,leaf::PlanetAITargetLocationClass_Get_Name,leaf::TacticalUnitAITargetLocationClass_Save,leaf::TacticalUnitAITargetLocationClass_Load_MJ,Get_Position,leaf::Get_Object_Screen_Rect_WK};
const Listener_Table listener_table{Delete_Target_Location_Listener,Disconnect,True};
const Listener_Table unlinked_listener{Delete_Target_Location_Listener,Disconnect,True};
void Finish(Reference* object,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==object){d->Remove|=remove;return;}
 Notification* pending=nullptr;
 for(auto* n=Notification::Active;n;n=n->Previous)if(n->Self==object)pending=n;
 if(pending){pending->Destroy=true;pending->Remove|=remove;return;}
 Destruction scope(object,remove);std::exception_ptr failure;
 auto protect=[&](auto action){try{action();}catch(...){if(!failure)failure=std::current_exception();}};
 // Keep the target visible through Release, matching the original ordering.
 if(object->Target)protect([&]{(*static_cast<std::uint32_t(***)(void*)>(object->Target))[1](object->Target);});
 object->Target=nullptr;object->Listener=&unlinked_listener;
 protect([&]{reinterpret_cast<MultiLinkedListMember*>(&object->Listener)->Unlink_All();});
 RefCountClass base;object->Table=*reinterpret_cast<void**>(&base);
 if(failure)std::rethrow_exception(failure);
}
}
void* Construct_Target_Location_Reference(void* p,void* owner){
 auto* object=static_cast<Reference*>(p);object->Table=&reference_table;object->Count=0;object->Owner=owner;
 object->Listener=&listener_table;object->Links=nullptr;object->Target=nullptr;object->Id=0x3fffff;object->Index=-1;return p;
}
void* New_Target_Location_Reference(void* owner,void* target){
 if(!target)return nullptr;
 void* p=game_stl::Game_New(0x38);Construct_Target_Location_Reference(p,owner);
 try{leaf::Set_Listener_Target_UT(p,target);}catch(...){auto failure=std::current_exception();try{Delete_Target_Location_Reference(p,1);}catch(...){}std::rethrow_exception(failure);}
 return p;
}
void* Delete_Target_Location_Reference(void* p,std::uint32_t flags){Finish(static_cast<Reference*>(p),(flags&1)!=0);return p;}
void* Delete_Target_Location_Listener(void* p,std::uint32_t flags){return Delete_Target_Location_Reference(static_cast<unsigned char*>(p)-0x18,flags);}
}
REIMPL_REPLACE(0x140724b90,engine::ai::Construct_Target_Location_Reference);
REIMPL_REPLACE(0x140724c40,engine::ai::New_Target_Location_Reference);
REIMPL_REPLACE(0x140724be0,engine::ai::Delete_Target_Location_Reference);
REIMPL_REPLACE(0x140724bcc,engine::ai::Delete_Target_Location_Listener);
