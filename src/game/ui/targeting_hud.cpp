#include "gameplay_resources.hpp"
#include "targeting_hud.hpp"
#include "command_bar_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/render/texture_references.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <cstring>
#include <stdexcept>
namespace engine::ui {
namespace {
alignas(8) unsigned char storage[kTargetingHUDBytes]{};
bool live=false;
using Delete=void*(*)(void*,std::uint32_t);
template<HUD_Vector Kind>void* Delete_Vector(void* p,std::uint32_t flags){
 Install_HUD_Vector(p,Kind);
 if constexpr(Kind==HUD_Vector::Reticles)leaf::Tidy_Targeting_Reticles_OU(p);
 else foundation::free_dynamic_vector_storage(p);
 if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;
}
const Delete tables[][1]={{Delete_Vector<HUD_Vector::Draw>},{Delete_Vector<HUD_Vector::Lines>},{Delete_Vector<HUD_Vector::Reticles>}};
}
void Install_HUD_Vector(void* p,HUD_Vector kind) noexcept {
 if(kind==HUD_Vector::Textures)engine::graphics::Install_Texture_Reference_Table(p);
 else if(kind==HUD_Vector::Objects)engine::modes::Install_Vector_Table(p,engine::modes::Vector_Kind::Object_Pointers);
 else *static_cast<const Delete**>(p)=tables[kind==HUD_Vector::Draw?0:kind==HUD_Vector::Lines?1:2];
}
void Destroy_HUD_Hash(void* p){
 auto* b=static_cast<unsigned char*>(p);
 auto** buckets=reinterpret_cast<void**>(b+0x18);
 foundation::Deallocate(*buckets);*buckets=nullptr;*reinterpret_cast<void**>(b+0x20)=nullptr;*reinterpret_cast<void**>(b+0x28)=nullptr;
 struct Node{Node* Next;Node* Prev;void* Key;void* Value;};
 auto*& head=*reinterpret_cast<Node**>(b+8);
 if(head){for(auto* node=head->Next;node!=head;){auto* next=node->Next;if(node->Value)(*reinterpret_cast<void(***)(void*)>(node->Value))[1](node->Value);foundation::Deallocate_Sized(node,0x20);node=next;}foundation::Deallocate_Sized(head,0x20);head=nullptr;}
 *reinterpret_cast<std::uint64_t*>(b+0x10)=0;
}
int Initialize_Targeting_HUD(){
 if(live)return 0;
 // Destructor publishes to CommandBar; keep it alive through HUD automatic exit.
 (void)Command_Bar();Prime_Gameplay_Resources();
 static const bool registered=[] {if(std::atexit(Shutdown_Targeting_HUD))throw std::runtime_error("Targeting HUD exit registration failed");return true;}();(void)registered;
 std::memset(storage,0,sizeof storage);
 try{leaf::Construct_Targeting_HUD_OX(storage);}catch(...){std::memset(storage,0,sizeof storage);throw;}
 live=true;return 0;
}
REIMPL_REPLACE(0x140011f20,Initialize_Targeting_HUD);
REIMPL_REPLACE(0x1407e6a40,Shutdown_Targeting_HUD);
void* Targeting_HUD(){Initialize_Targeting_HUD();return storage;}
void* Peek_Targeting_HUD() noexcept{return live?storage:nullptr;}
void Shutdown_Targeting_HUD() noexcept{if(live){Unregister_Gameplay_Removal_Callback();live=false;leaf::Destroy_Tactical_HUD_UW(storage,0,0,0);std::memset(storage,0,sizeof storage);}}
void Set_Input_Mode(void* p,std::uint8_t suppress){
 auto* b=static_cast<std::uint8_t*>(p);
 if(!suppress){b[0x120]=1;b[0x121]=0;*Command_Bar_Field<std::uint8_t,0x21ab>()=0;}
 else if(b[0x120]==1){b[0x120]=0;b[0x121]=1;*Command_Bar_Field<std::uint8_t,0x21ab>()=1;}
}
}
