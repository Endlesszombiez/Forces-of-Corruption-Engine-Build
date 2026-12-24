#pragma once
#include "renderable.hpp"
#include "list_type.hpp"
namespace engine::graphics {
class Generic_Object_List {
public:
 Generic_Object_List() noexcept;
 virtual const void* Type_Identity() const noexcept;
 virtual ~Generic_Object_List()=default; // Original generic base teardown is vptr-only.
 Generic_Object_List(const Generic_Object_List&)=delete;
 Generic_Object_List& operator=(const Generic_Object_List&)=delete;
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 MultiLinkedListNode Sentinel;
 std::uint32_t Count,Growth;std::int32_t Cache;std::uint32_t Padding;void* Tail;
};
class Scene_Object_List:public Generic_Object_List {
public:
 ~Scene_Object_List() override;
 bool Add(Renderable*,bool unique=true);
 bool Remove(Renderable*) noexcept;
 Renderable* First() const noexcept;
 void Clear();
};
class Scene_Reference_List final:public Scene_Object_List {
public:
 ~Scene_Reference_List() override;
 bool Add(Renderable*,bool unique=true);
 bool Remove(Renderable*);
 void Clear();
};
static_assert(sizeof(Generic_Object_List)==0x48&&sizeof(Scene_Object_List)==0x48&&sizeof(Scene_Reference_List)==0x48);
static_assert(offsetof(Generic_Object_List,Sentinel)==8&&offsetof(Generic_Object_List,Count)==0x30&&offsetof(Generic_Object_List,Cache)==0x38);
void* Construct_Scene_Object_List(void*);
void* Construct_Scene_Reference_List(void*);
void* Install_Generic_Object_List_Table(void*);
void* Delete_Generic_Object_List(void*,std::uint32_t);
void* Delete_Scene_Object_List(void*,std::uint32_t);
void* Delete_Scene_Reference_List(void*,std::uint32_t);
// Borrowed scene/list lifetime, as in alSimpleSceneIterator. External removal of
// the current node invalidates the iterator; Remove_Current advances first.
class Scene_Object_Iterator final {
public:
 explicit Scene_Object_Iterator(void* scene) noexcept;
 virtual ~Scene_Object_Iterator()=default;
 virtual void* Reset() noexcept;
 virtual void* Next() noexcept;
 virtual void* Previous() noexcept;
 virtual bool Done() const noexcept;
 virtual Renderable* Current() const noexcept;
 virtual std::uintptr_t Remove_Current();
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 void* Scene;Generic_Object_List* List;MultiLinkedListNode* Node;
};
static_assert(sizeof(Scene_Object_Iterator)==0x20&&offsetof(Scene_Object_Iterator,Scene)==8&&offsetof(Scene_Object_Iterator,List)==0x10&&offsetof(Scene_Object_Iterator,Node)==0x18);
void* Create_Scene_Object_Iterator(void*);
void* Delete_Scene_Object_Iterator(void*,std::uint32_t);
void* Delete_Scene_Iterator_Argument(void*,void*);
}
