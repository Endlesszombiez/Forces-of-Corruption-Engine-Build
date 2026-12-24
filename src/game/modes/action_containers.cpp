#include "action_settings.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include <stdexcept>
namespace engine::modes {
void Append_Action(void* self,std::uint32_t kind,std::uint32_t expiry,std::uint32_t crc,const void* key){
    auto& list=*static_cast<ActionList*>(self);if(list.Size==0x3ffffffffffffffULL)throw std::length_error("list<T> too long");
    auto* node=static_cast<ActionNode*>(game_stl::Game_New(0x40));node->Kind=kind;node->Expiry=expiry;node->Crc=crc;
    leaf::Copy_Object_Key_Record_Entry(&node->Key,key);++list.Size;auto* head=list.Head;
    node->Prev=head->Prev;node->Next=head;head->Prev=node;node->Prev->Next=node;
}
void Destroy_Action_List_Storage(void* self){
    auto& list=*static_cast<ActionList*>(self);auto* head=list.Head;head->Prev->Next=nullptr;
    for(auto* node=head->Next;node;){auto* next=node->Next;leaf::Clear_Object_Key_Record(&node->Key);game_stl::Game_Delete(node,0x40);node=next;}
    game_stl::Game_Delete(head,0x40);
}
}
REIMPL_REPLACE(0x14027eb70,engine::modes::Destroy_Action_List_Storage);
void leaf::Clear_Node_List(void* self){
    auto& list=*static_cast<engine::modes::ActionList*>(self);auto* head=list.Head;head->Prev->Next=nullptr;
    for(auto* node=head->Next;node;){auto* next=node->Next;leaf::Clear_Object_Key_Record(&node->Key);game_stl::Game_Delete(node,0x40);node=next;}
    head->Next=head;head->Prev=head;list.Size=0;
}
REIMPL_REPLACE(0x140285dc0,leaf::Clear_Node_List);
void leaf::Destroy_Key_List_LU(void* self){leaf::Clear_Node_List(self);engine::modes::Destroy_Action_List_Storage(self);}
REIMPL_REPLACE(0x14027ea70,leaf::Destroy_Key_List_LU);
REIMPL_REPLACE(0x14027eaf0,leaf::Destroy_Key_List_LU);
void leaf::Erase_Nested_Map_WH(void* self,void* allocator,void* node){
    auto* current=static_cast<engine::modes::NestedNode*>(node);
    while(!current->Nil){leaf::Erase_Nested_Map_WH(self,allocator,current->Right);auto* victim=current;current=current->Left;
        engine::modifiers::Destroy_Modifier_Tree(&victim->Values);game_stl::Game_Delete(victim,0x48);}
}
REIMPL_REPLACE(0x1405267b0,leaf::Erase_Nested_Map_WH);
