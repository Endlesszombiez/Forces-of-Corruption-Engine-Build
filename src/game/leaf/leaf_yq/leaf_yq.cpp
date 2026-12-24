#include "game/lua/script/named_pool.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/leaf/leaf_gl/leaf_api_gl.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/script/diagnostics.hpp"
#include <bit>
#include "game/foundation/save_load_state.hpp"
#include "game/signals/runtime.hpp"
// Group yq. Original routine names unknown; names describe their behavior.
#include "core/hook.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_writer.hpp"
#include <cstddef>
#include <cstdint>
#include <string>

namespace {
using luascript::LuaVar;
using luascript::LuaVarTypeInfo;
// LuaScriptClass fields established by 140243640, 1402488e0 and 1402479a0.
struct Script_YQ {
    std::uint8_t Prefix[0x28];
    std::uint8_t Signal_Object[0x18];
    game_stl::Vector<std::uint8_t> Reference_Records;
    lua50::lua_State* State;
    std::uint8_t Unknown60[8];
    game_stl::String Key;
    game_stl::String Name;
    std::uint8_t UnknownA8[0x30];
    LuaVar* Owned;
    std::uint8_t UnknownE0[0x41];
    std::uint8_t Closing;
    std::uint8_t Flag122;
    std::uint8_t Active;
    std::uint8_t Flush;
    std::uint8_t Unknown125[7];
    std::int32_t Generation;
    std::uint32_t Registry_Key;
};
#define YQ_FIELD(t,f,o) static_assert(offsetof(t,f)==o)
YQ_FIELD(Script_YQ,Signal_Object,0x28);
YQ_FIELD(Script_YQ,Reference_Records,0x40);
YQ_FIELD(Script_YQ,State,0x58);
YQ_FIELD(Script_YQ,Key,0x68);
YQ_FIELD(Script_YQ,Name,0x88);
YQ_FIELD(Script_YQ,Owned,0xd8);
YQ_FIELD(Script_YQ,Closing,0x121);
YQ_FIELD(Script_YQ,Flag122,0x122);
YQ_FIELD(Script_YQ,Active,0x123);
YQ_FIELD(Script_YQ,Flush,0x124);
YQ_FIELD(Script_YQ,Generation,0x12c);
YQ_FIELD(Script_YQ,Registry_Key,0x130);
// std::list<SmartPtr<LuaScriptClass>> inside the string-keyed registry node.
struct Script_Link_YQ { Script_Link_YQ* Next; Script_Link_YQ* Previous; Script_YQ* Script; };
YQ_FIELD(Script_Link_YQ,Next,0);
YQ_FIELD(Script_Link_YQ,Previous,8);
YQ_FIELD(Script_Link_YQ,Script,0x10);
static_assert(sizeof(Script_Link_YQ)==0x18);
struct Script_Registry_Node_YQ { std::uint8_t Prefix[0x30]; Script_Link_YQ* Head; std::uint64_t Size; };
YQ_FIELD(Script_Registry_Node_YQ,Head,0x30);
YQ_FIELD(Script_Registry_Node_YQ,Size,0x38);
struct Lookup_YQ { void* Next; Script_Registry_Node_YQ* Found; };
YQ_FIELD(Lookup_YQ,Found,8);
static_assert(sizeof(Lookup_YQ)==0x10);
// MSVC map node used by LuaMap's ordered SmartPtr pairs (14024ba90).
struct Value_Node_YQ {
    Value_Node_YQ* Left; Value_Node_YQ* Parent; Value_Node_YQ* Right;
    std::uint8_t Color; std::uint8_t Nil; std::uint8_t Padding[6];
    LuaVar* Key; LuaVar* Value;
};
YQ_FIELD(Value_Node_YQ,Left,0);
YQ_FIELD(Value_Node_YQ,Parent,8);
YQ_FIELD(Value_Node_YQ,Right,0x10);
YQ_FIELD(Value_Node_YQ,Nil,0x19);
YQ_FIELD(Value_Node_YQ,Key,0x20);
YQ_FIELD(Value_Node_YQ,Value,0x28);
static_assert(sizeof(Value_Node_YQ)==0x30);
// Shared LuaVar slot 4 (Get_Type_Info), with the game's parent-chain test.
bool Is_Value_YQ(LuaVar* value,std::uintptr_t type) {
    if (!value) return false;
    for (auto* info=value->Get_Type_Info();info;info=info->Parent)
        if (engine::lua::Type_Matches(info,type)) return true;
    return false;
}
}

namespace leaf {
void** Invoke_Script_Callback_YQ(void* self,void** result,void* callback,void* arguments,std::uint8_t map) {
    auto* script=static_cast<Script_YQ*>(self);
    LuaVar* value=nullptr;
    if (script->State) {
      bool callback_error=false;
      engine::lua::With_Target_Recovery(script->State,[&]{
        const auto top=lua_gettop(script->State);
        Push_Script_Value_WF(script->State,callback);
        std::int64_t count=0;
        if (arguments) {
            auto* table=static_cast<luascript::LuaTable*>(arguments);
            std::int32_t i=0;
            while (i<static_cast<std::int32_t>(table->Value.Last-table->Value.First)) {
                Push_Script_Value_WF(script->State,table->Value.First[i]);
                ++i;
            }
            count=table->Value.Last-table->Value.First;
        }
        if (lua_pcall(script->State,static_cast<int>(count),1,0)!=0) {
            Report_Lua_Errors_WC(script->State);
            *result=nullptr;
            callback_error=true;return;
        }
        if (lua_gettop(script->State)!=top) {
            value=static_cast<LuaVar*>(Read_Lua_Value_YJ(script->State,map,1,0));
            if (value) {
                value->AddRef(); // LuaVar / RefCountClass slot 0.
                for (auto* info=value->Get_Type_Info();info;info=info->Parent) {
                    if (engine::lua::Type_Matches(info,0x140a15800)) {
                        if (!static_cast<luascript::LuaPointer*>(value)->Value) {
                            value->Release(); // slot 1.
                            *result=nullptr;
                            callback_error=true;return;
                        }
                        break;
                    }
                }
            }
        }
      });
      if(callback_error)return result;
    }
    *result=value;
    if (value) { value->AddRef(); value->Release(); }
    return result;
}
REIMPL_REPLACE(0x140243640,leaf::Invoke_Script_Callback_YQ);

void Shutdown_Script_YQ(void* self) {
    auto* script=static_cast<Script_YQ*>(self);
    if (!script->State) return;
    bool flushed=false;
    // Protect setup/Flush while the VM is live. Closing the VM stays outside
    // this scope because luaD_pcall must never restore a freed lua_State.
    engine::lua::With_Target_Recovery(script->State,[&]{
    script->Closing=1;
    Resize_Reference_String_Records_CU(&script->Reference_Records,0);
    // RIP targets checked against image bytes: LuaThreadTable, Flush_G, Base_Definitions.
    lua_pushlstring(script->State,"LuaThreadTable",14);
    lua_pushnil(script->State);
    lua_settable(script->State,-10001);
    void* dispatcher=engine::signals::Get_Dispatcher();
    Dispatch_Optional_Signal_UB(dispatcher,&script->Signal_Object,0x2f,0);
    if (script->Flush) {
        for (const auto* name : {"Flush_G","Base_Definitions"}) {
            auto* state=script->State;
            lua_pushstring(state,name);
            lua_gettable(state,-10001);
            auto* callback=static_cast<LuaVar*>(Read_Lua_Value_YJ(state,0,1,0));
            if(callback)callback->AddRef();
            LuaVar* result=nullptr;
            engine::lua::With_Reference(result,[&]{
                engine::lua::With_Reference(callback,[&]{
                    if(Is_Value_YQ(callback,0x140a15820)){
                        void* returned=nullptr;Invoke_Script_Callback_YQ(script,&returned,callback,nullptr,0);
                        result=static_cast<LuaVar*>(returned);
                    }
                }); // Preserve callback-before-result destruction.
            });
        }
        const auto top=lua_gettop(script->State);
        lua_settop(script->State,-1-top);
        script->Flag122=0;
        script->Active=0;
        Release_Slot_Objects(script);
        flushed=true;
    }
    });
    if(flushed)return;
    // Signature from call site 140248b46: RCX is the selected string buffer;
    // no other argument register holds a defined value after the preceding call.
    const auto notify=engine::lua::Callbacks().Shutdown;
    if (notify) notify(script->Name.c_str());
    if (script->Owned) { script->Owned->Release(); script->Owned=nullptr; }
    if (script->State) lua_close(script->State);
    script->State=nullptr;
    void* node;
    auto* registry=engine::lua::Instance_Registry_Field<void>();
    Find_Node_By_Dword_Key_JK(registry,&node,&script->Registry_Key);
    if (node!=*engine::lua::Instance_Registry_Field<void*,0x8>()) {
        auto* observer=engine::lua::Script_Debug_Observer();
        if (observer) {
            // Signature from call site 140248bab: RCX observer, RDX script,
            // both explicitly loaded; slot 7, return ignored.
            using Notify=void(*)(void*,void*);
            (*reinterpret_cast<Notify**>(observer))[7](observer,script);
        }
        Erase_Integer_Pointer_GL(registry,&node,node);
    }
}
REIMPL_REPLACE(0x1402488e0,leaf::Shutdown_Script_YQ);

void Purge_Stale_Scripts_YQ(void* self) {
    auto* script=static_cast<Script_YQ*>(self);
    if (script->Generation==std::bit_cast<std::int32_t>(foundation::save_load_generation())) return;
    Release_Slot_Objects(script);
    script->Generation=std::bit_cast<std::int32_t>(foundation::save_load_generation());
    if(!engine::lua::Peek_Named_Script_Pool())return;
    auto* registry=engine::lua::Named_Script_Pool_Field<void>();
    const auto hash=engine::lua::Script_Pool_Name_Hash(script->Key);
    Lookup_YQ result;
    auto* position=static_cast<Lookup_YQ*>(Find_String_Hash_Position_KO(registry,&result,&script->Key,static_cast<std::uint64_t>(hash)));
    auto* node=position->Found;
    if (!node || node==*engine::lua::Named_Script_Pool_Field<Script_Registry_Node_YQ*,8>()) return;
    auto* link=node->Head->Next;
    while (link!=node->Head) {
        if (!link->Script->Active) {
            link->Script->Flush=0;
            Shutdown_Script_YQ(link->Script);
            auto* next=link->Next;
            link->Previous->Next=next;
            link->Next->Previous=link->Previous;
            --node->Size;
            if (link->Script) reinterpret_cast<LuaVar*>(link->Script)->Release(); // RefCountClass slot 1.
            game_stl::Game_Delete(link,0x18);
            link=next;
        } else link=link->Next;
    }
}
REIMPL_REPLACE(0x1402479a0,leaf::Purge_Stale_Scripts_YQ);

std::uint32_t Save_Script_Value_YQ(void* writer,void* value,void* script) {
    auto* output=static_cast<ChunkWriterClass*>(writer);
    auto* variable=static_cast<LuaVar*>(value);
    std::int32_t mode=variable?(2-static_cast<int>(Is_Registered_Key_KP(reinterpret_cast<std::uint64_t>(variable)))):3;
    std::uint8_t good=static_cast<std::uint8_t>(output->Begin_Chunk(6)) & 1;
    good &= static_cast<std::uint8_t>(output->Write(&mode,4,nullptr));
    good &= static_cast<std::uint8_t>(output->Write(&variable,8,nullptr));
    good &= static_cast<std::uint8_t>(output->End_Chunk());
    if (mode==3) return good;
    variable->Get_Var_Type(); // LuaVar slot 5: deliberate first, ignored query.
    if (mode==1) return good;
    const auto type=variable->Get_Var_Type();
    const auto chunk=variable->Get_Var_Type();
    good &= static_cast<std::uint8_t>(output->Begin_Chunk(static_cast<std::uint32_t>(chunk)));
    // Jump table 14024bb50 decoded from the image: cases 1..10.
    switch (type) {
    case 1: {
        auto* map=Is_Value_YQ(variable,0x140a157e0)?static_cast<luascript::LuaMap*>(variable):nullptr;
        foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(map));
        auto count=static_cast<std::int32_t>(map->Size);
        good &= static_cast<std::uint8_t>(output->Begin_Chunk(1));
        good &= static_cast<std::uint8_t>(output->Write(&count,4,nullptr));
        good &= static_cast<std::uint8_t>(output->End_Chunk());
        auto* head=static_cast<Value_Node_YQ*>(map->Head);
        auto* node=head->Left;
        while (node!=map->Head) {
            good &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,node->Key,script));
            good &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,node->Value,script));
            if (!node->Right->Nil) {
                node=node->Right;
                while (!node->Left->Nil) node=node->Left;
            } else {
                auto* parent=node->Parent;
                while (!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; }
                node=parent;
            }
        }
        break;
    }
    case 2: {
        auto* table=Is_Value_YQ(variable,0x140a15790)?static_cast<luascript::LuaTable*>(variable):nullptr;
        foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(table));
        auto count=static_cast<std::int32_t>(table->Value.Last-table->Value.First);
        good &= static_cast<std::uint8_t>(output->Begin_Chunk(2));
        good &= static_cast<std::uint8_t>(output->Write(&count,4,nullptr));
        good &= static_cast<std::uint8_t>(output->End_Chunk());
        for (std::int32_t i=0;i<count;++i)
            good &= static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,table->Value.First[i],script));
        break;
    }
    case 3: case 7: break;
    case 4: {
        auto* number=Is_Value_YQ(variable,0x140a157c0)?static_cast<luascript::LuaNumber*>(variable):nullptr;
        good &= static_cast<std::uint8_t>(output->Write(&number->Value,8,nullptr));
        break;
    }
    case 5: {
        auto* boolean=Is_Value_YQ(variable,0x140a157b0)?static_cast<luascript::LuaBool*>(variable):nullptr;
        good &= static_cast<std::uint8_t>(output->Write(&boolean->Value,1,nullptr));
        break;
    }
    case 6: {
        auto* text=Is_Value_YQ(variable,0x140a157d0)?static_cast<luascript::LuaString*>(variable):nullptr;
        auto count=static_cast<std::int32_t>(text->Value.Size);
        good &= static_cast<std::uint8_t>(output->Write(&count,4,nullptr));
        good &= static_cast<std::uint8_t>(output->Write(text->Value.c_str(),count,nullptr));
        break;
    }
    case 8: {
        void* owner=script;
        auto key=Get_Closure_Registry_Key_RZ(script,variable);
        good &= static_cast<std::uint8_t>(output->Write(&key,4,nullptr));
        good &= static_cast<std::uint8_t>(output->Write(&owner,8,nullptr));
        mode=0;
        break;
    }
    case 9: {
        if (script) Purge_Stale_Scripts_YQ(script);
        auto* user=Is_Value_YQ(variable,0x140a157a0)?variable:nullptr;
        Save_Lua_User_Variable_MU(writer,script,user); // Return intentionally ignored.
        break;
    }
    case 10: {
        auto* pointer=Is_Value_YQ(variable,0x140a157f0)?static_cast<luascript::LuaPointer*>(variable):nullptr;
        good &= static_cast<std::uint8_t>(output->Write(&pointer->Value,8,nullptr));
        break;
    }
    default: break;
    }
    good &= static_cast<std::uint8_t>(output->End_Chunk());
    if (mode==2) foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(variable));
    return good;
}
REIMPL_REPLACE(0x14024b650,leaf::Save_Script_Value_YQ);
} // namespace leaf
