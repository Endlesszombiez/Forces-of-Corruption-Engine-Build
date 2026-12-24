#include "queue.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
namespace events {
namespace {const Queue_Table outgoing_table{Clear_Queue,leaf::Add_Outgoing_Event_SL};}
void* Outgoing_Storage(){return Acquire_Outgoing(&outgoing_table);}
}
