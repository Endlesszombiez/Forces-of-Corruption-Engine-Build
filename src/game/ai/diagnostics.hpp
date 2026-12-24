#pragma once
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
struct Diagnostics {void* Table;void* Parent;void* Node;void* Scene;unsigned char Dirty;};
struct Diagnostics_Manager {
 void* Table;void* RenderLists;void* Field10;foundation::IdentityMap Identities;
 game_stl::Vector<void*> Lines;void* Field70;void* Field78;game_stl::String Text;
 unsigned char Enabled;unsigned char Padding[7];Diagnostics* Root;Diagnostics* Pending;unsigned char Active;
};
static_assert(offsetof(Diagnostics,Dirty)==0x20 && sizeof(Diagnostics)==0x28);
static_assert(offsetof(Diagnostics_Manager,Root)==0xa8 && offsetof(Diagnostics_Manager,Pending)==0xb0 && sizeof(Diagnostics_Manager)==0xc0);
void* Delete_Diagnostics_Node(void*,unsigned,std::uint64_t);
void* Diagnostics_Node_Descriptor() noexcept;
void Install_Diagnostics_Table(void*) noexcept;
void* Construct_Diagnostics_Manager(void*);
void* Delete_Diagnostics_Manager(void*,unsigned);
void* Get_Diagnostics_Manager();
void* Peek_Diagnostics_Manager() noexcept;
void Destroy_Diagnostics_Manager();
void* Diagnostics_Holder() noexcept;
void Reset_Diagnostics_Holder() noexcept;
int Initialize_Diagnostics_Holder();
}
