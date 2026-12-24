#pragma once
#include "game/foundation/memory.hpp"
#include <cstddef>
#include <cstdint>
#include <new>
#include <stdexcept>
namespace engine::ui {
inline unsigned& Preview_Readers(){static unsigned count=0;return count;}
inline bool& Preview_Mutating(){static bool busy=false;return busy;}
struct Preview_Mutation {
 Preview_Mutation(){if(Preview_Readers()||Preview_Mutating())throw std::logic_error("Preview list mutation reentry");Preview_Mutating()=true;}
 ~Preview_Mutation(){Preview_Mutating()=false;}
};
struct Preview_Traversal {
 Preview_Traversal(){if(Preview_Mutating())throw std::logic_error("Preview traversal during mutation");++Preview_Readers();}
 ~Preview_Traversal(){--Preview_Readers();}
};
// Two independent non-owning preview registries. Nodes own links, not previews.
struct Preview_Link { Preview_Link* Next; Preview_Link* Previous; void* Value; };
struct Preview_Registry {
 Preview_Link* Head=nullptr;
 std::uint64_t Size=0;
 void Ensure(){if(!Head){Preview_Mutation guard;auto* p=new(foundation::Allocate(sizeof(Preview_Link))) Preview_Link{};p->Next=p->Previous=p;Head=p;}}
 void Clear() noexcept {
  if(!Head)return;
  auto* node=Head->Next;
  while(node!=Head){auto* next=node->Next;foundation::Deallocate(node);node=next;}
  foundation::Deallocate(Head);Head=nullptr;Size=0;
 }
 ~Preview_Registry(){Clear();}
 Preview_Registry()=default;
 Preview_Registry(const Preview_Registry&)=delete;
 Preview_Registry& operator=(const Preview_Registry&)=delete;
};
static_assert(sizeof(Preview_Link)==0x18 && offsetof(Preview_Link,Value)==0x10);
static_assert(offsetof(Preview_Registry,Size)==8 && sizeof(Preview_Registry)==0x10);
inline Preview_Registry& Preview_Storage(bool alternate){static Preview_Registry lists[2];return lists[alternate?1:0];}
// Existing recovered callers have layout-equivalent node views.
template<class T=Preview_Registry> T* Preview_List(bool alternate){auto& list=Preview_Storage(alternate);list.Ensure();return reinterpret_cast<T*>(&list);}
template<class T=Preview_Link> T** Preview_Head(bool alternate){return reinterpret_cast<T**>(&Preview_List(alternate)->Head);}
inline void Initialize_Primary_Previews(){Preview_List(false);}
inline void Initialize_Secondary_Previews(){Preview_List(true);}
inline void Shutdown_Previews(bool alternate) {Preview_Mutation guard;Preview_Storage(alternate).Clear();}
}
