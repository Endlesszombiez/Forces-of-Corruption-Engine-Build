#include "scene_object_lists.hpp"
#include "particle_constants.hpp"
#include "game/foundation/memory.hpp"
namespace engine::graphics {
Generic_Object_List::Generic_Object_List() noexcept:Sentinel{},Count(0),Growth(1),Cache(-999),Tail(nullptr){Sentinel.RingPrev=Sentinel.RingNext=&Sentinel;}
const void* Generic_Object_List::Type_Identity() const noexcept{return Particle_List_Type_Identity();}
void* Generic_Object_List::operator new(std::size_t size){return foundation::Allocate(size);}
void Generic_Object_List::operator delete(void* p) noexcept{foundation::Deallocate(p);}
void* Install_Generic_Object_List_Table(void* p){static Generic_Object_List source;auto* table=*reinterpret_cast<void**>(&source);*static_cast<void**>(p)=table;return table;}
void* Delete_Generic_Object_List(void* p,std::uint32_t flags){Install_Generic_Object_List_Table(p);if(flags&1)foundation::Deallocate(p);return p;}
}
