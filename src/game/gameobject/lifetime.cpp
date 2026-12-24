#include "lifetime.hpp"
#include "game_object.hpp"
#include "game/signals/generator.hpp"
#include "game/statics/msvc_stl.hpp"
namespace leaf_dt {void* GameObjectClass_Lookup_Slot_Object_Or_Self(void*,std::int32_t);}
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include <cstdlib>
namespace leaf {void Destroy_Game_Object_Body_AAT(void*);}
namespace gameobject {
namespace {
std::uint32_t Add(void* p){return static_cast<GameObjectClass*>(p)->RootClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<GameObjectClass*>(p)->RootClass::Release();}
std::uint32_t Add_Reference(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release_Reference(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void* Delete_Reference(void* p,std::uint32_t f){return Delete_Object(static_cast<char*>(p)-8,f);}
void* Delete_Member(void* p,std::uint32_t f){return Delete_Object(static_cast<char*>(p)-0x18,f);}
void* Delete_Cull(void* p,std::uint32_t f){return Delete_Object(static_cast<char*>(p)-0x28,f);}
void* Delete_Signal(void* p,std::uint32_t f){return Delete_Object(static_cast<char*>(p)-0x38,f);}
void* const primary[]={reinterpret_cast<void*>(Add),reinterpret_cast<void*>(Release),reinterpret_cast<void*>(leaf_dt::GameObjectClass_Lookup_Slot_Object_Or_Self)};
void* const reference[]={reinterpret_cast<void*>(Add_Reference),reinterpret_cast<void*>(Release_Reference),reinterpret_cast<void*>(Delete_Reference),reinterpret_cast<void*>(leaf::GameObjectClass_Delete_From_Refcount_LX)};
void* const member[]={reinterpret_cast<void*>(Delete_Member)};
void* const cull[]={reinterpret_cast<void*>(Delete_Cull),reinterpret_cast<void*>(leaf::GameObject_Get_Bounds_From_Cull_RV)};
void* const signal[]={reinterpret_cast<void*>(Delete_Signal)};
void* Delete_Base_Cull(void* p,std::uint32_t f){if(f&1)game_stl::Game_Delete(p,0x10);return p;}
void* const baseCull[]={reinterpret_cast<void*>(Delete_Base_Cull),reinterpret_cast<void*>(&_purecall)};
struct Destruction {
 GameObjectClass* Object;bool Delete;bool Complete=false;Destruction* Previous;
 static thread_local Destruction* Active;
 Destruction(GameObjectClass* object,bool remove):Object(object),Delete(remove),Previous(Active){Active=this;}
 ~Destruction(){Active=Previous;if(Delete&&Complete)game_stl::Game_Delete(Object,0x8a0);}
};
thread_local Destruction* Destruction::Active=nullptr;
void Finish(void* generator,bool remove){Delete_Object(static_cast<char*>(generator)-0x38,remove?1:0);}
}
void Initialize_Base_Tables(GameObjectClass* p){
 static RootClass root;
 *reinterpret_cast<void***>(static_cast<IRootClass*>(p))=*reinterpret_cast<void***>(static_cast<IRootClass*>(&root));
 *reinterpret_cast<void***>(static_cast<RefCountClass*>(p))=*reinterpret_cast<void***>(static_cast<RefCountClass*>(&root));
 ::new(static_cast<MultiLinkedListMember*>(p))MultiLinkedListMember;
 *reinterpret_cast<void***>(static_cast<CullObjectClass*>(p))=const_cast<void**>(baseCull);
}
void Install_Tables(GameObjectClass* p){
 *reinterpret_cast<void***>(static_cast<IRootClass*>(p))=const_cast<void**>(primary);
 *reinterpret_cast<void***>(static_cast<RefCountClass*>(p))=const_cast<void**>(reference);
 *reinterpret_cast<void***>(static_cast<MultiLinkedListMember*>(p))=const_cast<void**>(member);
 *reinterpret_cast<void***>(static_cast<CullObjectClass*>(p))=const_cast<void**>(cull);
 *reinterpret_cast<void***>(static_cast<SignalGeneratorClass*>(p))=const_cast<void**>(signal);
}
void Install_Destructed_Base_Tables(GameObjectClass* p){
 *reinterpret_cast<void***>(static_cast<CullObjectClass*>(p))=const_cast<void**>(baseCull);
 p->MultiLinkedListMember::~MultiLinkedListMember();
 p->RefCountClass::~RefCountClass();
}
void* Delete_Object(void* object,std::uint32_t flags){
 auto* p=static_cast<GameObjectClass*>(object);const bool remove=(flags&1)!=0;
 for(auto* scope=Destruction::Active;scope;scope=scope->Previous)if(scope->Object==p){scope->Delete|=remove;return object;}
 if(engine::signals::Defer_Owner_Destruction(static_cast<SignalGeneratorClass*>(p),Finish,remove))return object;
 Destruction scope(p,remove);leaf::Destroy_Game_Object_Body_AAT(p);scope.Complete=true;return object;
}
void Destroy_Owner_Signals(GameObjectClass* p){engine::signals::Destroy_Owner_Generator(static_cast<SignalGeneratorClass*>(p),const_cast<void**>(signal),Finish);}
}
REIMPL_REPLACE(0x14038a310,gameobject::Delete_Object);
REIMPL_REPLACE(0x14038a250,gameobject::Delete_Reference);
REIMPL_REPLACE(0x14038a25c,gameobject::Delete_Member);
REIMPL_REPLACE(0x14038a268,gameobject::Delete_Cull);
REIMPL_REPLACE(0x14038a274,gameobject::Delete_Signal);
