#include "game/modes/galactic_pathfinder.hpp"
#include "galactic_pathfinder.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
namespace engine::modes {
namespace {
struct Holder_Table {void(*Release)(void*);void*(*Delete)(void*,std::uint32_t);};
struct Holder {const Holder_Table* Table;void* Instance;};
static_assert(sizeof(Holder)==0x10&&offsetof(Holder,Instance)==8);
const Holder_Table table{Release_Galactic_Pathfinder_Holder,Delete_Galactic_Pathfinder_Holder};
constinit Holder holder{&table,nullptr};
void* const search_fallback_scale{};
}
void* Galactic_Search_Fallback_Scale() noexcept{return search_fallback_scale;}
void Destroy_Galactic_Pathfinder(void* self) noexcept {
 leaf::Destroy_Container_Owner_LH(self);
}
void* Get_Galactic_Pathfinder(){
 if(holder.Instance)return holder.Instance;
 void* memory=game_stl::Game_New(0x138);
 holder.Instance=memory?leaf::Construct_Registry_Owner_KY(memory):nullptr;
 auto& registry=foundation::Singleton_Registry();
 if(registry.Last!=registry.End)*registry.Last++=&holder;
 else foundation::Append_Singleton_Holder(&holder);
 return holder.Instance;
}
void* Peek_Galactic_Pathfinder() noexcept{return holder.Instance;}
void* Galactic_Pathfinder_Holder() noexcept{return &holder;}
void Release_Galactic_Pathfinder_Holder(void* self){
 auto* value=static_cast<Holder*>(self);if(!value->Instance)return;
 foundation::Remove_Singleton_Holder(value);
 if(void* object=value->Instance){Destroy_Galactic_Pathfinder(object);game_stl::Game_Delete(object,0x138);}
 value->Instance=nullptr;
}
void* Delete_Galactic_Pathfinder_Holder(void* self,std::uint32_t flags){
 static_cast<Holder*>(self)->Table=&table;if(flags&1)game_stl::Game_Delete(self,0x10);return self;
}
void Reset_Galactic_Pathfinder_Holder() noexcept{holder.Table=&table;}
}
