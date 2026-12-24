#include "player_lifetime.hpp"
#include "diagnostics.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
namespace leaf {void* Create_AIPlayer_Tail(void*);}
namespace engine::ai {
namespace {
struct Player_Table {void*(*Delete)(void*,unsigned);void*(*Diagnostic)(void*);};
const Player_Table player_table{leaf::Delete_AI_Player_WR,New_AIPlayer_Diagnostic};
struct Node {const void* Table;void* Player;};
void* Descriptor(void*){return Diagnostics_Node_Descriptor();}
struct Node_Table {void*(*Type)(void*);void*(*Delete)(void*,unsigned);void(*Text)(void*);void(*Children)(void*);void*(*Name)(void*,void*);};
const Node_Table node_table{Descriptor,Delete_AIPlayer_Diagnostic,leaf::Print_AI_Player_Diagnostics_VA,leaf::Print_Owned_Diagnostic_Items_WH,leaf::Format_AI_Name_TW};
}
void Install_AIPlayer_Table(void* p) noexcept{*static_cast<const Player_Table**>(p)=&player_table;}
void* New_AIPlayer(void* player){return leaf::Create_AIPlayer_Tail(player);}
void* New_AIPlayer_Diagnostic(void* p){auto* node=static_cast<Node*>(foundation::Allocate(0x10));node->Table=&node_table;node->Player=p;return node;}
void* Delete_AIPlayer_Diagnostic(void* p,unsigned flags){return Delete_Diagnostics_Node(p,flags,0x10);}
}
