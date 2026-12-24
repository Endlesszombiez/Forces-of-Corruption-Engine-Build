#include "hero_clash.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "core/hook.hpp"
#include <cstdint>
namespace engine::modes {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Node{Node* Next;Node* Previous;void* Clash;};
struct Manager{const Delete* Table;Node* Head;std::uint64_t Count;};
static_assert(sizeof(Node)==0x18);static_assert(sizeof(Manager)==0x18);
const Delete Table[]={leaf::HeroClashManagerClass_Delete_MI};
}
void* Construct_Hero_Clash_Manager(void* self){
    auto& m=*static_cast<Manager*>(self);m.Table=Table;m.Head=nullptr;m.Count=0;
    auto* head=static_cast<Node*>(foundation::Allocate(0x18));
    head->Next=head;head->Previous=head;m.Head=head;return self;
}
REIMPL_REPLACE(0x14056c2b0,Construct_Hero_Clash_Manager);
}
namespace leaf {
void HeroClashManagerClass_Destroy_MT(void* self){
    auto& m=*static_cast<engine::modes::Manager*>(self);m.Table=engine::modes::Table;
    auto* head=m.Head;
    for(auto* n=head->Next;n!=head;n=n->Next,head=m.Head){
        if(n->Clash)(*static_cast<engine::modes::Delete**>(n->Clash))[0](n->Clash,1);
    }
    head->Previous->Next=nullptr;
    for(auto* n=head->Next;n;){auto* next=n->Next;foundation::Deallocate_Sized(n,0x18);n=next;}
    m.Head->Next=m.Head;m.Head->Previous=m.Head;m.Count=0;
    // Preserve the second teardown and final dangling head as recovered.
    head=m.Head;head->Previous->Next=nullptr;
    for(auto* n=head->Next;n;){auto* next=n->Next;foundation::Deallocate_Sized(n,0x18);n=next;}
    foundation::Deallocate_Sized(m.Head,0x18);
}
REIMPL_REPLACE(0x14056c2f0,HeroClashManagerClass_Destroy_MT);
void* HeroClashManagerClass_Delete_MI(void* self,std::uint32_t flags){
    HeroClashManagerClass_Destroy_MT(self);
    if(flags&1)foundation::Deallocate_Sized(self,0x18);return self;
}
REIMPL_REPLACE(0x14056c3c0,HeroClashManagerClass_Delete_MI);
}
