#include "game/leaf/leaf_eq/debug_access.hpp"
#include "game/text/font_manager.hpp"
#include "diagnostics.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/leaf/leaf_jd/leaf_api_jd.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <cstring>
#include <stdexcept>
namespace engine::ai {
namespace {
using Delete=void*(*)(void*,unsigned);
struct Base_Table {Delete Destroy;void*(*MakeNode)(void*);};
void* Null_Node(void*){return nullptr;}
const Base_Table base{leaf::Destroy_Diagnostics_WV,Null_Node};
Delete manager_table[]={Delete_Diagnostics_Manager};
void* Delete_Node(void* p,unsigned flags);
struct Descriptor {std::uint64_t Id;void* Parent;};
constinit Descriptor node_descriptor{};
void* Global_Diagnostics(void*){return Diagnostics_Node_Descriptor();}
void* Root_Text(void*,void* out){auto* text=static_cast<game_stl::String*>(out);game_stl::Construct_Empty(text);std::memcpy(text->Buffer,"Root Diagnostic",16);text->Size=15;return out;}
[[noreturn]] void Pure(){std::abort();}
void* Pure_Name(void*,void*){Pure();}
struct Node_Table {void*(*Global)(void*);Delete Destroy;void(*Text)();void(*Children)();void*(*Name)(void*,void*);};
const Node_Table node_base{Global_Diagnostics,Delete_Node,Pure,Pure,Pure_Name};
const Node_Table root_table{Global_Diagnostics,Delete_Node,leaf::Print_AI_Diagnostics_Title_VA,leaf::Print_All_Player_Diagnostics_WG,Root_Text};
void* Delete_Node(void* p,unsigned flags){return Delete_Diagnostics_Node(p,flags,8);}
struct Holder_Table {void(*Release)(void*);Delete Destroy;};
struct Holder {const Holder_Table* Table;void* Instance;};
void Release(void*);
void* Delete_Holder(void* p,unsigned flags);
const Holder_Table holder_table{Release,Delete_Holder};
constinit Holder holder{&holder_table,nullptr};
bool exit_registered=false;
void* Delete_Holder(void* p,unsigned flags){static_cast<Holder*>(p)->Table=&holder_table;if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;}
void Release(void* p){auto* h=static_cast<Holder*>(p);if(!h->Instance)return;foundation::Remove_Singleton_Holder(h);Delete_Diagnostics_Manager(h->Instance,1);h->Instance=nullptr;}
}
void* Delete_Diagnostics_Node(void* p,unsigned flags,std::uint64_t size){*static_cast<const Node_Table**>(p)=&node_base;if(flags&1)foundation::Deallocate_Sized(p,size);return p;}
void* Diagnostics_Node_Descriptor() noexcept{return &node_descriptor;}
void Install_Diagnostics_Table(void* p) noexcept{*static_cast<const Base_Table**>(p)=&base;}
void* Construct_Diagnostics_Manager(void* p){auto* m=static_cast<Diagnostics_Manager*>(p);m->Table=manager_table;m->RenderLists=m->Field10=nullptr;
 foundation::Initialize_Identity_Map(&m->Identities);
 m->Lines={};m->Field70=m->Field78=nullptr;game_stl::Construct_Empty(&m->Text);m->Enabled=1;m->Root=nullptr;m->Pending=nullptr;m->Active=0;
 void* root=nullptr;void* payload=nullptr;
 try{root=foundation::Allocate(0x28);payload=foundation::Allocate(8);*static_cast<const Node_Table**>(payload)=&root_table;m->Root=static_cast<Diagnostics*>(leaf::Construct_AIDiagnostics_Two_Extras(root,nullptr,payload));}
 catch(...){if(payload)foundation::Deallocate_Sized(payload,8);if(root)foundation::Deallocate_Sized(root,0x28);foundation::Destroy_Identity_Map(&m->Identities);throw;}
 return p;
}
void* Delete_Diagnostics_Manager(void* p,unsigned flags){auto* m=static_cast<Diagnostics_Manager*>(p);m->Table=manager_table;leaf_eq::Release_Diagnostics_Font(p);
 if(m->Root){leaf::Destroy_Diagnostics_WV(m->Root,1);m->Root=nullptr;}game_stl::Tidy(&m->Text);game_stl::Free_Storage(&m->Lines);foundation::Destroy_Identity_Map(&m->Identities);if(flags&1)foundation::Deallocate_Sized(p,0xc0);return p;
}
void* Get_Diagnostics_Manager(){if(holder.Instance)return holder.Instance;
 engine::text::Font_Manager();foundation::Singleton_Registry();if(!exit_registered){if(std::atexit(Destroy_Diagnostics_Manager))throw std::runtime_error("AI diagnostics exit registration failed");exit_registered=true;}
 void* p=foundation::Allocate(0xc0);try{Construct_Diagnostics_Manager(p);}catch(...){foundation::Deallocate_Sized(p,0xc0);throw;}
 holder.Instance=p;try{foundation::Append_Singleton_Holder(&holder);}catch(...){Delete_Diagnostics_Manager(p,1);holder.Instance=nullptr;throw;}return p;
}
void* Peek_Diagnostics_Manager() noexcept{return holder.Instance;}
void Destroy_Diagnostics_Manager(){Release(&holder);}
void* Diagnostics_Holder() noexcept{return &holder;}
void Reset_Diagnostics_Holder() noexcept{holder.Table=&holder_table;}
int Initialize_Diagnostics_Holder(){return std::atexit(Reset_Diagnostics_Holder);}
}
