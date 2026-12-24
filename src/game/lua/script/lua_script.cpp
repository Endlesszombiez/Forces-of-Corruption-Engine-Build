#include "game/lua/script/result_pool.hpp"
#include "game/lua/script/value_lifetime.hpp"
// Core helpers of the Lua script-variable layer (lua_script.hpp): the pool of
// result tables and LuaUserVar::Return_Variable, which almost every script
// method uses to return its result.
#include "game/lua/script/lua_script.hpp"

#include "game/gameobject/game_object.hpp"

namespace luascript {
namespace {

// std::list<SmartPtr<LuaTable>> node.
struct TableListNode {
    TableListNode* Next;            // +0x00
    TableListNode* Prev;            // +0x08
    LuaTable* Table;                // +0x10 (one reference)
};
static_assert(sizeof(TableListNode) == 0x18);

// std::list header {sentinel, size}; the global at 0x140b09e10 points to it.
struct TableList {
    TableListNode* Head;            // +0x00 sentinel
    std::uint64_t Size;             // +0x08
};

TableList* Table_Pool() { return reinterpret_cast<TableList*>(engine::lua::Result_Table_Pool()); }

}  // namespace

// 0x14024a250: reuse the first pooled table if the pool holds the only other
// reference to it (the count is reset to 0 for the caller), else drop the
// pool's reference and allocate a fresh empty table.
LuaTable* Alloc_Lua_Table() {
    if (Table_Pool()->Size != 0) {
        LuaTable* table = Table_Pool()->Head->Next->Table;
        Add_Ref(table);
        TableList* pool = Table_Pool();
        TableListNode* node = pool->Head->Next;
        TableListNode* next = node->Next;
        --pool->Size;
        node->Prev->Next = next;
        next->Prev = node->Prev;
        if (node->Table != nullptr) Release(node->Table);
        game_stl::Game_Delete(node, sizeof(TableListNode));
        if (table->RefCount == 1) {
            table->RefCount = 0;
            return table;
        }
        Release(table);
    }
    auto* table = static_cast<LuaTable*>(game_stl::Game_New(sizeof(LuaTable)));
    if (table == nullptr) return nullptr;
    table->RefCount = 0;
    engine::lua::Initialize_Table_Header(table);
    table->Value.First = nullptr;
    table->Value.Last = nullptr;
    table->Value.End = nullptr;
    return table;
}

// 0x140256d40.
LuaTable* Return_Variable(LuaUserVar*, LuaVar* var) {
    if (var == nullptr) return nullptr;
    LuaTable* table=nullptr;
    try{table=Alloc_Lua_Table();}
    catch(...){if(var->RefCount==0)var->Destroy();throw;}
    try{Push(table,var);}
    catch(...){engine::lua::Delete_Table_Value(table,1);throw;}
    return table;
}

// Two script methods as examples of the binding shape (BINDING_ROUND.txt).

// GameObjectWrapper::Get_Object_ID (0x1405791f0): the object's id as a
// number; no result for a dead object or the "no id" value 0x3fffff.
LuaTable* GameObjectWrapper_Get_Object_ID(GameObjectWrapper* self, LuaScriptClass*, LuaTable*) {
    if (self->Object == nullptr) return nullptr;
    const std::int32_t id = self->Object->Unknown50;
    if (id == 0x3fffff) return nullptr;
    return Return_Variable(self, New_Number(static_cast<double>(id)));
}

// PlayerWrapper::Is_Valid (0x1406024d0): true when the wrapper holds a player.
LuaTable* PlayerWrapper_Is_Valid(PlayerWrapper* self, LuaScriptClass*, LuaTable*) {
    LuaBool* valid = New_Bool(self->Player != nullptr);
    if (valid == nullptr) return nullptr;
    return Return_Variable(self, valid);
}

}  // namespace luascript

REIMPL_REPLACE(0x1405791f0, luascript::GameObjectWrapper_Get_Object_ID);
REIMPL_REPLACE(0x1406024d0, luascript::PlayerWrapper_Is_Valid);
REIMPL_REPLACE(0x14024a250, luascript::Alloc_Lua_Table);
REIMPL_REPLACE(0x140256d40, luascript::Return_Variable);
