#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "budget_category.hpp"
#include "diagnostics.hpp"
#include "player_lifetime.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
namespace engine::ai {
namespace {
struct Category_Table {void*(*Delete)(void*,unsigned);void*(*Diagnostic)(void*);};
const Category_Table budget_goal_table{Delete_Budget_Goal,New_Budget_Goal_Diagnostic};
const Category_Table category_table{leaf::Delete_Budget_Category_WN,New_Budget_Category_Diagnostic};
struct Node {const void* Table;void* Category;};
static_assert(sizeof(Node)==0x10);
void* Descriptor(void*){return Diagnostics_Node_Descriptor();}
struct Node_Table {void*(*Type)(void*);void*(*Delete)(void*,unsigned);void(*Text)(void*);void(*Children)(void*);void*(*Name)(void*,void*);};
static_assert(sizeof(Category_Table)==2*sizeof(void*) && sizeof(Node_Table)==5*sizeof(void*));
void No_Children(void*){}
const Node_Table budget_goal_node{Descriptor,Delete_AIPlayer_Diagnostic,leaf::Print_Budget_Resources_UX,No_Children,leaf::Describe_Name_And_Scope_TG};
const Node_Table node_table{Descriptor,Delete_AIPlayer_Diagnostic,leaf::Print_Economic_Evaluator_UV,leaf::Print_Diagnostic_Items_WE,leaf::Format_Goal_Category_TJ};
}
void Install_Budget_Goal_Table(void* p) noexcept{*static_cast<const Category_Table**>(p)=&budget_goal_table;}
void* New_Budget_Goal_Diagnostic(void* record){auto* node=static_cast<Node*>(foundation::Allocate(sizeof(Node)));node->Table=&budget_goal_node;node->Category=record;return node;}
void* Delete_Budget_Goal(void* p,std::uint32_t flags){
 auto** goal=reinterpret_cast<void**>(static_cast<unsigned char*>(p)+0x48);
 // A rejected AI owner can destroy this record before the saved goals
 // are resolved. Retire its pending write and AddRef together.
 if(!*goal)foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(goal),sizeof *goal);
 else (*static_cast<void(***)(void*)>(*goal))[1](*goal);
 leaf::Destroy_AI_Diagnostics_WG(p,0,0,0);
 if(flags&1)foundation::Deallocate_Sized(p,0x50);return p;
}
void Install_Budget_Category_Table(void* p) noexcept{*static_cast<const Category_Table**>(p)=&category_table;}
void* New_Budget_Category_Diagnostic(void* category){
 auto* node=static_cast<Node*>(foundation::Allocate(0x10));
 if(!node)return nullptr;
 node->Category=category;node->Table=&node_table;return node;
}
}
