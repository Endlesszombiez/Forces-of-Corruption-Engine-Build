#include "learning_system.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include <array>
#include <stdexcept>
namespace engine::ai {
namespace {
void* Delete_Secondary(void* p,unsigned flags){return Delete_Learning_System(static_cast<char*>(p)-0x38,flags);}
REIMPL_REPLACE(0x1405864ac,Delete_Secondary);
template<std::size_t N>auto Resolve(const std::array<std::uintptr_t,N>& ids){std::array<void*,N> out{};for(std::size_t i=0;i<N;++i){for(auto* e=reimpl::replacements();e;e=e->next)if(e->va==ids[i]){out[i]=e->target;break;}if(!out[i])throw std::logic_error("Unregistered native LearningSystem virtual method");}return out;}
struct Tables{std::array<void*,8> Primary;std::array<void*,3> Secondary;};
const Tables& Methods(){static const Tables t{Resolve(std::array<std::uintptr_t,8>{0x1405864c0,0x140588550,0x14058b410,0x1404de260,0x14058a9f0,0x140588c30,0x14001fa90,0x14001fa90}),Resolve(std::array<std::uintptr_t,3>{0x1405864ac,0x14058a180,0x14017dc70})};return t;}
struct Node{Node* Next;Node* Previous;};
// Preserve the original bucket-before-ring order and cached-next callbacks.
// Reference maps own +18; composite maps own the RB record at +10.
void Destroy_Map(void* p,bool composite){
 auto* b=static_cast<unsigned char*>(p);auto* buckets=reinterpret_cast<game_stl::Vector<std::uint64_t>*>(b+0x18);
 const auto bytes=reinterpret_cast<std::uintptr_t>(buckets->Last)-reinterpret_cast<std::uintptr_t>(buckets->First);
 game_stl::Deallocate_Bytes(buckets->First,bytes);*buckets={};
 auto* head=*reinterpret_cast<Node**>(b+8);head->Previous->Next=nullptr;
 for(auto* n=head->Next;n;){auto* next=n->Next;
  if(composite)leaf::Destroy_Reference_Record_RB(reinterpret_cast<unsigned char*>(n)+0x10);
  else{void* ref=*reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(n)+0x18);if(ref)(*static_cast<void(***)(void*)>(ref))[1](ref);}
  game_stl::Game_Delete(n,composite?0x38:0x28);n=next;
 }game_stl::Game_Delete(head,composite?0x38:0x28);
}
void** Listener_Base_Table(){static SignalListenerClass base;return *reinterpret_cast<void***>(&base);}
}
void Install_Learning_Tables(void* p){const auto& t=Methods();*static_cast<void* const**>(p)=t.Primary.data();*reinterpret_cast<void* const**>(static_cast<char*>(p)+0x38)=t.Secondary.data();}
void* Delete_Learning_System(void* p,unsigned flags){
 Install_Learning_Tables(p);auto* b=static_cast<unsigned char*>(p);
 Tidy_Learning_Record_Vector(b+0x2a8);Tidy_Learning_Record_Vector(b+0x290);Tidy_Learning_Record_Vector(b+0x278);
 leaf::Destroy_Record_References_RI(b+0x260);leaf::Destroy_Record_References_RI(b+0x248);
 statics::Destroy_Hash_Map_Trivial<0x20>(b+0x208);Destroy_Map(b+0x1c8,true);Destroy_Map(b+0x188,true);Destroy_Map(b+0x148,true);
 statics::Destroy_Hash_Map_Trivial<0x20>(b+0x108);Destroy_Map(b+0xc8,false);statics::Destroy_Hash_Map_Trivial<0x20>(b+0x88);Destroy_Map(b+0x48,false);
 *reinterpret_cast<void***>(b+0x38)=Listener_Base_Table();reinterpret_cast<MultiLinkedListMember*>(b+0x38)->Unlink_All();
 leaf::Destroy_Serviced_AI_System_WL(p,0,0,0);if(flags&1)game_stl::Game_Delete(p,0x2c0);return p;
}
}
