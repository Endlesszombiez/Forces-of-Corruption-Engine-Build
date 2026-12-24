#include "game/lua/script/result_pool.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include <cstdlib>
#include <stdexcept>
namespace {
constinit engine::lua::Result_Pool* pool{};
constinit bool constructing{};
using Table=luascript::LuaTable;
struct Held_Table {Table* Value;explicit Held_Table(Table* p):Value(p){if(p)p->AddRef();}~Held_Table(){if(Value)Value->Release();}};
}
engine::lua::Result_Pool* engine::lua::Result_Table_Pool(){Initialize_Result_Table_Pool();return pool;}
const engine::lua::Result_Pool* engine::lua::Peek_Result_Table_Pool() noexcept{return pool;}
void engine::lua::Initialize_Result_Table_Pool(){
    if(pool)return;
    if(constructing)throw std::logic_error("Recursive Lua result pool initialization");
    constructing=true;Result_Pool* pending=nullptr;Result_Pool_Node* head=nullptr;
    try{
        pending=static_cast<Result_Pool*>(game_stl::Game_New(sizeof(Result_Pool)));pending->Head=nullptr;pending->Size=0;
        head=static_cast<Result_Pool_Node*>(game_stl::Game_New(sizeof(Result_Pool_Node)));head->Next=head;head->Previous=head;pending->Head=head;
        if(std::atexit(Destroy_Result_Table_Pool))throw std::runtime_error("Lua result pool exit registration failed");
        pool=pending;constructing=false;
    }catch(...){if(head)game_stl::Game_Delete(head,sizeof(Result_Pool_Node));if(pending)game_stl::Game_Delete(pending,sizeof(Result_Pool));constructing=false;throw;}
}
void engine::lua::Destroy_Result_Table_Pool() noexcept{
    auto* list=pool;if(!list)return;
    auto* head=list->Head;head->Previous->Next=nullptr;auto* node=head->Next;
    while(node){auto* next=node->Next;if(node->Table)static_cast<Table*>(node->Table)->Release();game_stl::Game_Delete(node,sizeof(Result_Pool_Node));node=next;}
    game_stl::Game_Delete(head,sizeof(Result_Pool_Node));game_stl::Game_Delete(list,sizeof(Result_Pool));pool=nullptr;
}
void engine::lua::Queue_Result_Table(void* raw,std::uintptr_t pass_r8,std::uintptr_t pass_r9){
    Queue_Result_Table_Slot(&raw,pass_r8,pass_r9);
}
void engine::lua::Queue_Result_Table_Slot(void** slot,std::uintptr_t pass_r8,std::uintptr_t pass_r9){
    auto* value=static_cast<Table*>(*slot);if(!value || value->RefCount!=1)return;
    leaf::Resize_Reference_Vector_TX(&value->Value,0,pass_r8,pass_r9);
    auto* list=Result_Table_Pool();auto* head=list->Head;
    if(list->Size==0xaaaaaaaaaaaaaaaull)throw std::length_error("list too long");
    auto* node=static_cast<Result_Pool_Node*>(game_stl::Game_New(sizeof(Result_Pool_Node)));node->Table=*slot;if(node->Table)static_cast<Table*>(node->Table)->AddRef();++list->Size;
    node->Next=head;node->Previous=head->Previous;head->Previous=node;node->Previous->Next=node;
}
void engine::lua::Refill_Result_Table_Pool(){
    auto* list=Result_Table_Pool();if(list->Size>=0x100)return;
    const auto count=0x200-static_cast<std::int32_t>(list->Size);
    for(int i=0;i<count;++i){
        auto* value=static_cast<Table*>(game_stl::Game_New(sizeof(Table)));Initialize_Table_Header(value);value->Value={};Held_Table held(value);
        leaf::Reserve_Lua_References_OQ(&value->Value,8);
        Queue_Result_Table(value);
    }
}
