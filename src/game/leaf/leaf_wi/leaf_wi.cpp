#include "game/application/space_restore_trace.hpp"
#include "game/application/development_session.hpp"
#include "game/gameobject/aim_query.hpp"
#include "game/simulation/work_profile.hpp"
#include <bit>
#include "game/modes/terrain_grid.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/players/index_lookup.hpp"
#include "game/video/playback.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/lua/cleanup.hpp"
#include "game/render/lightning.hpp"
#include "game/audio/music_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/queue.hpp"
#include "game/signals/generator.hpp"
#include "game/console/storage.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "game/text/text_record.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/terrain_queries.hpp"
#include "game/render/mesh_collision.hpp"
#include "game/render/mesh_object.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include <windows.h>
#include <d3d9.h>
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdarg>
#include "game/leaf/leaf_api.hpp"

namespace {
// LuaUserVar (vtable RTTI 0x140856020), constructor stores.
struct Lua_User_WI {
    void* Vtable;
    std::uint32_t References;
    std::uint8_t Pad0c[4];
    void* Members;
    void* Context;
    std::uint32_t Type;
    std::uint8_t Pad24[4];
    void* Callback;
    void* Owner;
    std::uint8_t Bound;
};
static_assert(offsetof(Lua_User_WI, References)==8);
static_assert(offsetof(Lua_User_WI, Members)==0x10);
static_assert(offsetof(Lua_User_WI, Context)==0x18);
static_assert(offsetof(Lua_User_WI, Type)==0x20);
static_assert(offsetof(Lua_User_WI, Callback)==0x28);
static_assert(offsetof(Lua_User_WI, Owner)==0x30);
static_assert(offsetof(Lua_User_WI, Bound)==0x38);
struct Command_WI { void* Vtable; game_stl::String Prefix; };
static_assert(offsetof(Command_WI, Prefix)==8);
struct Evaluator_WI { std::uint8_t Pad[0xa0]; void* Source; };
static_assert(offsetof(Evaluator_WI, Source)==0xa0);
struct Ability_Object_WI { std::uint8_t Pad[0x378]; std::int8_t Ability; };
static_assert(offsetof(Ability_Object_WI, Ability)==0x378);
struct Button_Owner_WI {
    std::uint8_t Pad[0x5e0]; void** Buttons; std::int32_t Count;
    std::uint32_t Capacity; void* First; void* Second; void* Third;
};
static_assert(offsetof(Button_Owner_WI, Buttons)==0x5e0);
static_assert(offsetof(Button_Owner_WI, Count)==0x5e8);
static_assert(offsetof(Button_Owner_WI, Capacity)==0x5ec);
static_assert(offsetof(Button_Owner_WI, First)==0x5f0);
static_assert(offsetof(Button_Owner_WI, Second)==0x5f8);
static_assert(offsetof(Button_Owner_WI, Third)==0x600);
// MSVC map node: Lua smart-pointer key at +0x20, mapped pointer +0x28.
struct Lua_Map_Node_WI {
    Lua_Map_Node_WI* Left; Lua_Map_Node_WI* Parent; Lua_Map_Node_WI* Right;
    std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6];
    void* Key; void* Value;
};
static_assert(offsetof(Lua_Map_Node_WI, Left)==0);
static_assert(offsetof(Lua_Map_Node_WI, Parent)==8);
static_assert(offsetof(Lua_Map_Node_WI, Right)==0x10);
static_assert(offsetof(Lua_Map_Node_WI, Color)==0x18);
static_assert(offsetof(Lua_Map_Node_WI, Nil)==0x19);
static_assert(offsetof(Lua_Map_Node_WI, Key)==0x20);
static_assert(offsetof(Lua_Map_Node_WI, Value)==0x28);
static_assert(sizeof(Lua_Map_Node_WI)==0x30);
struct Lua_Map_WI { Lua_Map_Node_WI* Head; std::uint64_t Size; };
static_assert(offsetof(Lua_Map_WI, Head)==0);
static_assert(offsetof(Lua_Map_WI, Size)==8);
struct Tree_Position_WI { Lua_Map_Node_WI* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(sizeof(Tree_Position_WI)==0x10);
}
namespace leaf {
bool Evaluate_Contained_Default_WI(void* self,void* input,double* output) {
    return Evaluate_Contained_Objects_WA(self,input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d0c>(),output);
}
REIMPL_REPLACE(0x1406e3a00,leaf::Evaluate_Contained_Default_WI);
bool Average_Enemy_Default_WI(void* self,void* input,double* output) {
    return Average_Enemy_Entries_VZ(self,input,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43cd4>());
}
REIMPL_REPLACE(0x140666af0,leaf::Average_Enemy_Default_WI);
void Format_Command_WI(void* self,const char* format,...) {
    va_list arguments; va_start(arguments,format);
    const char* prefix=static_cast<Command_WI*>(self)->Prefix.c_str();
    void* manager=engine::console::Get();
    Format_Command_Message_VT(manager,prefix,format,arguments);
    va_end(arguments);
}
REIMPL_REPLACE(0x14001da40,leaf::Format_Command_WI);
void* Construct_Lua_User_WI(void* self,std::uint32_t type,std::uint8_t pool_safe) {
    auto* user=static_cast<Lua_User_WI*>(self);
    user->References=0;
    engine::lua::Install_User_Table(user);
    user->Members=nullptr; user->Context=nullptr; user->Type=type;
    if(pool_safe) {
        auto* wrapper=static_cast<Lua_User_WI*>(game_stl::Game_New(0x40));
        if(wrapper) {
            Construct_Lua_User_WI(wrapper,0,0);
            wrapper->Owner=user;
            engine::lua::Install_User_Table(wrapper,true);
            wrapper->Callback=reinterpret_cast<void*>(&Lua_Is_Pool_Safe_RX);
            wrapper->Bound=0;
        }
        try {Set_Named_Reference_TZ(user,"Is_Pool_Safe",wrapper);}
        catch(...){if(wrapper)engine::lua::Destroy_User_Value(wrapper,1,0x40);engine::lua::Destroy_User_Base(user);throw;}
    }
    return self;
}
REIMPL_REPLACE(0x140249c20,leaf::Construct_Lua_User_WI);
bool Average_Matching_Evaluations_WI(void* self,void* input,double* output) {
    if(!Count_Matching_Evaluations_WB(self,input,output)) return false;
    void* source=static_cast<Evaluator_WI*>(self)->Source;
    // signature from call site 0x14066af1e: rcx=source; other registers volatile.
    using Get=game_stl::Vector<void*>* (*)(void*);
    auto* values=(*static_cast<Get**>(source))[8](source);
    auto count=static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(values->Last)-reinterpret_cast<std::intptr_t>(values->First))>>3);
    if(count) *output/=static_cast<double>(count);
    return true;
}
REIMPL_REPLACE(0x14066aef0,leaf::Average_Matching_Evaluations_WI);
void Refresh_Object_Ability_WI(void* self,std::int32_t ability,std::uint8_t reset) {
    if(static_cast<Ability_Object_WI*>(self)->Ability==-1) return;
    // signature from call site 0x1403a9801: rcx=self, edx=0x46; r8 is incoming flag.
    using Get=void* (*)(void*,std::uint32_t,std::uint8_t);
    void* behavior=(*static_cast<Get**>(self))[2](self,0x46,reset);
    if(!behavior) return;
    // Both direct callees return void; callers 0x14038a350/0x1403a2240/0x140707010 ignore rax.
    if(reset) reimpl::original<void (*)(void*,std::int32_t)>(0x14042fde0)(behavior,ability);
    else Refresh_Recharge_Preserving_Fraction_VX(behavior,ability);
}
REIMPL_REPLACE(0x1403a97e0,leaf::Refresh_Object_Ability_WI);
void Destroy_Owned_Text_Buttons_WI(void* self) {
    auto* owner=static_cast<Button_Owner_WI*>(self);
    for(std::int32_t i=0;i<owner->Count;++i) {
        void* button=owner->Buttons[i];
        if(button) { Destroy_Text_Button_VM(button); game_stl::Game_Delete(button,0x7e8); }
    }
    if(owner->Buttons) {
        if(owner->Capacity&0x80000000u) {
            using Heap=HANDLE (WINAPI*)(); using Free=BOOL (WINAPI*)(HANDLE,DWORD,LPVOID);
            (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,owner->Buttons);
        } else game_stl::Game_Delete(owner->Buttons,0); // sized delete ignores rdx.
        owner->Capacity &=0x80000000u; owner->Buttons=nullptr; owner->Count=0;
    }
    if(owner->First) { Destroy_Text_Button_VM(owner->First); game_stl::Game_Delete(owner->First,0x7e8); owner->First=nullptr; }
    if(owner->Second) { Destroy_Text_Button_VM(owner->Second); game_stl::Game_Delete(owner->Second,0x7e8); owner->Second=nullptr; }
    if(owner->Third) { Destroy_Text_Button_VM(owner->Third); game_stl::Game_Delete(owner->Third,0x7e8); owner->Third=nullptr; }
}
REIMPL_REPLACE(0x1402f4b50,leaf::Destroy_Owned_Text_Buttons_WI);
void* Lua_Map_Subscript_WI(void* self,void* key) {
    auto* map=static_cast<Lua_Map_WI*>(self);
    auto* candidate=map->Head;
    auto* node=candidate->Parent;
    Tree_Position_WI position{node,0,0};
    while(!node->Nil) {
        position.Parent=node;
        if(Compare_Lua_Values_WA(self,&node->Key,key)) { node=node->Right; position.Left=0; }
        else { candidate=node; node=node->Left; position.Left=1; }
    }
    if(candidate->Nil || Compare_Lua_Values_WA(self,key,&candidate->Key)) {
        if(map->Size==0x555555555555555ull) Throw_Vector_Too_Long_RZ();
        auto* head=map->Head;
        node=static_cast<Lua_Map_Node_WI*>(game_stl::Game_New(0x30));
        node->Key=*static_cast<void**>(key);
        if(node->Key) {
            // signature from call site 0x14048541e: only rcx=key is defined (rdx is vtable scratch).
            using Add=void (*)(void*);
            (*static_cast<Add**>(node->Key))[0](node->Key);
        }
        node->Value=nullptr; node->Left=head; node->Parent=head; node->Right=head; node->Color=0; node->Nil=0;
        candidate=static_cast<Lua_Map_Node_WI*>(Insert_Tree_Node_QI(map,&position,node));
    }
    return &candidate->Value;
}
REIMPL_REPLACE(0x140485360,leaf::Lua_Map_Subscript_WI);
}
#include "game/leaf/leaf_jd/leaf_api_jd.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/identity_map.hpp"
#include <cstdarg>
namespace {
struct Diagnostic_Node_WI { void* Vtable; void* Owner; };
static_assert(offsetof(Diagnostic_Node_WI, Owner)==8);
struct Diagnostic_Owner_WI { void* Vtable; void* Owner; void* Nodes[5]; };
static_assert(offsetof(Diagnostic_Owner_WI, Owner)==8);
static_assert(offsetof(Diagnostic_Owner_WI, Nodes)==0x10);
struct Diagnostic_List_WI { std::uint8_t Pad[0x40]; game_stl::ListNode* Head; };
static_assert(offsetof(Diagnostic_List_WI, Head)==0x40);
struct Diagnostic_Listener_WI { void* Vtable; Diagnostic_List_WI* List; };
static_assert(offsetof(Diagnostic_Listener_WI, List)==8);
struct Diagnostic_Printable_WI { std::uint8_t Pad[0x10]; std::uint8_t Child; };
static_assert(offsetof(Diagnostic_Printable_WI,Child)==0x10);
struct Diagnostic_Entry_WI { game_stl::ListNode Links; std::uint64_t Key; Diagnostic_Node_WI* Object; };
static_assert(offsetof(Diagnostic_Entry_WI, Object)==0x18);
struct Symbol_WI { std::uint8_t Pad[8]; float X; float Y; };
static_assert(offsetof(Symbol_WI, X)==8);
static_assert(offsetof(Symbol_WI, Y)==0xc);
struct Symbol_List_WI { void* Vtable; void** Items; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Symbol_List_WI, Items)==8);
static_assert(offsetof(Symbol_List_WI, Count)==0x10);
static_assert(offsetof(Symbol_List_WI, Capacity)==0x14);
struct Serialized_Block_WI {
    std::uint8_t Pad[0x30]; std::uint8_t Identity[0x10]; std::uint8_t Flag40; std::uint8_t Flag41;
    std::uint8_t Pad42[6]; void* First; void* Second; std::uint64_t Reference;
};
static_assert(offsetof(Serialized_Block_WI, Identity)==0x30);
static_assert(offsetof(Serialized_Block_WI, Flag40)==0x40);
static_assert(offsetof(Serialized_Block_WI, Flag41)==0x41);
static_assert(offsetof(Serialized_Block_WI, First)==0x48);
static_assert(offsetof(Serialized_Block_WI, Second)==0x50);
static_assert(offsetof(Serialized_Block_WI, Reference)==0x58);
}
namespace leaf {
void Ensure_Learning_Diagnostics_WI(void* self) {
    auto* owner=static_cast<Diagnostic_Owner_WI*>(self);
    constexpr std::uintptr_t tables[]={0x1408a24b0,0x1408a2518,0x1408a2578,0x1408a2610,0x1408a2658};
    for(unsigned i=0;i<5;++i) {
        if(owner->Nodes[i]) continue;
        void* wrapper=game_stl::Game_New(0x28);
        if(wrapper) {
            auto* node=static_cast<Diagnostic_Node_WI*>(game_stl::Game_New(0x10));
            if(node) { reimpl::use_original_vtable(node,tables[i]); node->Owner=owner->Owner; }
            wrapper=Construct_AIDiagnostics_Two_Extras(wrapper,nullptr,node);
        }
        owner->Nodes[i]=wrapper;
        void* manager=engine::ai::Get_Diagnostics_Manager();
        Print_Diagnostic_Node_WB(manager,wrapper);
    }
}
REIMPL_REPLACE(0x1405866a0,leaf::Ensure_Learning_Diagnostics_WI);
void Print_Diagnostic_Children_WI(void* self) {
    auto* listener=static_cast<Diagnostic_Listener_WI*>(self);
    auto* node=listener->List->Head->Next;
    while(node!=listener->List->Head) {
        auto* object=static_cast<Diagnostic_Entry_WI*>(static_cast<void*>(node))->Object;
        void* child=object? &reinterpret_cast<Diagnostic_Printable_WI*>(object)->Child:nullptr;
        void* singleton=engine::ai::Get_Diagnostics_Manager();
        Print_Diagnostic_Node_WB(singleton,child);
        node=node->Next;
    }
}
REIMPL_REPLACE(0x140505200,leaf::Print_Diagnostic_Children_WI);
void Sort_Symbols_Around_Center_WI(void*,void* input) {
    auto* list=static_cast<Symbol_List_WI*>(input);
    game_stl::Vector<void*> values{};
    const auto requested=static_cast<std::uint64_t>(static_cast<std::int64_t>(list->Count));
    if(requested) {
        if(requested>0x1fffffffffffffffull) Throw_Container_Length_RX();
        Reserve_Copy_Qword_Memcpy_LL_Entry(&values,requested);
    }
    float x=0,y=0;
    for(std::int32_t i=0;i<list->Count;++i) {
        void* entry=list->Items[i];
        if(!entry) { if(values.First) game_stl::Free_Storage(&values); return; }
        x+=static_cast<Symbol_WI*>(entry)->X; y+=static_cast<Symbol_WI*>(entry)->Y;
        if(values.Last!=values.End) *values.Last++=entry;
        else { auto bits=reinterpret_cast<std::uint64_t>(entry); Insert_Qword_Vector_TB(&values,values.Last,&bits); }
    }
    if(values.First!=values.Last) {
        float reciprocal=1.0f/static_cast<float>(list->Count);
        float center[]={x*reciprocal,y*reciprocal,reciprocal*0.0f};
        Sort_By_Distance_VW(values.First,values.Last,values.Last-values.First,center);
        list->Count=0;
        std::int32_t count=0;
        for(auto** it=values.First;it!=values.Last;++it) {
            void* entry=*it;
            auto capacity=static_cast<std::int32_t>(list->Capacity<<1)>>1;
            if(count>=capacity) {
                auto growth=capacity/10; if(growth<10) growth=10;
                Resize_Pointer_Vector_BV(list,static_cast<std::uint32_t>(capacity+growth),0,1);
            }
            list->Items[list->Count++]=entry; count=list->Count;
        }
    }
    if(values.First) game_stl::Free_Storage(&values);
}
REIMPL_REPLACE(0x1403dd450,leaf::Sort_Symbols_Around_Center_WI);
std::uint32_t Load_Serialized_Block_WI(void* self,void* context,void* source) {
    auto* block=static_cast<Serialized_Block_WI*>(self);
    auto* reader=static_cast<ChunkReaderClass*>(source);
    std::uint8_t success=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: success &=static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self,context,reader)); break;
        case 4: success &=Load_Lua_Value_VO(reader,&block->First,context); break;
        case 5: success &=Load_Lua_Value_VO(reader,&block->Second,context); break;
        case 1:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 2: reader->Read(&block->Flag41,1,nullptr); break;
                case 3: reader->Read(&block->Flag40,1,nullptr); break;
                case 6: {
                    std::uint64_t saved=0; success &=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(&block->Identity):0);
                    break;
                }
                case 7:
                    success &=static_cast<std::uint8_t>(reader->Read(&block->Reference,8,nullptr));
                    if(block->Reference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&block->Reference),block->Reference,0,0);
                    break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x14071fcd0,leaf::Load_Serialized_Block_WI);


}
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <intrin.h>
namespace {
struct Object_Id_WI { std::uint8_t Pad[0x50]; std::uint32_t Id; };
static_assert(offsetof(Object_Id_WI, Id)==0x50);
struct Story_Global_WI { std::uint8_t Pad[0xa0]; std::uint8_t Story; };
static_assert(offsetof(Story_Global_WI, Story)==0xa0);
struct Selection_WI { std::uint8_t Pad[0x32]; std::uint8_t Selected; std::uint8_t Pending; std::uint8_t Pad34[0xb4]; void* Vector; };
static_assert(offsetof(Selection_WI, Selected)==0x32);
static_assert(offsetof(Selection_WI, Pending)==0x33);
static_assert(offsetof(Selection_WI, Vector)==0xe8);
struct Player_Object_WI { std::uint8_t Pad[0x58]; std::int32_t Player; };
static_assert(offsetof(Player_Object_WI, Player)==0x58);
struct Attachment_WI { std::uint8_t Pad[0x40]; void* Parent; };
static_assert(offsetof(Attachment_WI, Parent)==0x40);
struct Attach_Object_WI { std::uint8_t Pad[0x38]; std::uint8_t Signal[0x28]; std::uint8_t Pad60[0x68]; Attachment_WI* Attachment; };
static_assert(offsetof(Attach_Object_WI, Signal)==0x38);
static_assert(offsetof(Attach_Object_WI, Attachment)==0xc8);
struct Attach_Group_WI { std::uint8_t Pad[0xd8]; DynamicVectorClass<void*> Objects; };
static_assert(offsetof(Attach_Group_WI, Objects)==0xd8);
struct Attach_Parent_WI { std::uint8_t Pad[0x50]; std::int32_t Id; std::uint8_t Pad54[0x64]; Attach_Group_WI* Group; };
static_assert(offsetof(Attach_Parent_WI, Id)==0x50);
static_assert(offsetof(Attach_Parent_WI, Group)==0xb8);
struct Child_WI { std::uint8_t Pad[0x18]; void* Player; };
static_assert(offsetof(Child_WI, Player)==0x18);
struct Player_Mode_WI { std::uint8_t Pad[0x490]; std::int32_t Mode; };
static_assert(offsetof(Player_Mode_WI, Mode)==0x490);
struct Parent_Behavior_WI { std::uint8_t Pad[0x18]; std::uint8_t Listener; };
static_assert(offsetof(Parent_Behavior_WI, Listener)==0x18);
struct Evaluator_State_WI { std::uint8_t Pad[0x478]; std::uint32_t Token; };
static_assert(offsetof(Evaluator_State_WI, Token)==0x478);
struct Evaluator_Token_WI { std::uint8_t Pad[0x98]; Evaluator_State_WI* State; };
static_assert(offsetof(Evaluator_Token_WI, State)==0x98);
struct Evaluation_Context_WI { std::uint8_t Pad[0x58]; Attachment_WI* Source; };
static_assert(offsetof(Evaluation_Context_WI, Source)==0x58);
void Enter_Guard_WI(std::uintptr_t guard,std::uintptr_t cleanup) {
    auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto** tls=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
    // CRT's epoch occupies +0xd4 of the TLS block.
    struct Epoch { std::uint8_t Pad[0xd4]; std::int32_t Value; };
    static_assert(offsetof(Epoch, Value)==0xd4);
    if(*reimpl::at<std::int32_t>(guard)>reinterpret_cast<Epoch*>(tls[index])->Value) {
        reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
        if(*reimpl::at<std::int32_t>(guard)==-1) {
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(cleanup));
            reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));
        }
    }
}
// These two vectors retain their backing across evaluations. Each has its own
// native CRT lifetime gate at the same first-use point as the recovered routine.
// The vectors themselves are zero-initialized so explicit cleanup before first
// use remains a no-op and does not register a lifetime.
game_stl::Vector<std::uint32_t> State_Ratio_Denominator_Storage_WI{};
game_stl::Vector<std::uint32_t> State_Ratio_Numerator_Storage_WI{};
void Destroy_State_Ratio_Denominator_WI() {
    if(State_Ratio_Denominator_Storage_WI.First)
        game_stl::Free_Storage(&State_Ratio_Denominator_Storage_WI);
}
void Destroy_State_Ratio_Numerator_WI() {
    if(State_Ratio_Numerator_Storage_WI.First)
        game_stl::Free_Storage(&State_Ratio_Numerator_Storage_WI);
}
template<void (*Cleanup)()>
struct State_Ratio_Lifetime_WI {
    ~State_Ratio_Lifetime_WI() { Cleanup(); }
};
game_stl::Vector<std::uint32_t>* State_Ratio_Denominator_WI() {
    static State_Ratio_Lifetime_WI<Destroy_State_Ratio_Denominator_WI> lifetime;
    return &State_Ratio_Denominator_Storage_WI;
}
game_stl::Vector<std::uint32_t>* State_Ratio_Numerator_WI() {
    static State_Ratio_Lifetime_WI<Destroy_State_Ratio_Numerator_WI> lifetime;
    return &State_Ratio_Numerator_Storage_WI;
}
void Append_Token_WI(game_stl::Vector<std::uint32_t>* vector,const std::uint32_t* token) {
    if(vector->Last!=vector->End) *vector->Last++=*token;
    else leaf::Insert_Dword_Reallocate_TA(vector,vector->Last,token);
}
}
namespace leaf {
void Post_Fleet_Move_Commands_WI(void*,void* destination,void* source,std::uint32_t value,void* target,std::uint8_t mode,void* extra) {
    auto* fleets=static_cast<Symbol_List_WI*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(source));
    auto story=[] { return &(*engine::modes::Manager_Field<Story_Global_WI*,0x38>())->Story; };
    Post_Generic_Story_Trigger_UR(story(),"land_to_space");
    auto create=[] { void* p=game_stl::Game_New(0x68); return p?Construct_FleetManagementEvent_Entry(p):nullptr; };
    auto id=[](void* p) { return static_cast<Object_Id_WI*>(p)->Id; };
    auto post=[](void* command) { Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),command); };
    if(destination) {
        Post_Generic_Story_Trigger_UR(story(),"merge_fleets");
        for(std::int32_t i=0;i<fleets->Count;++i) {
            void* fleet=fleets->Items[i];
            void* command=create(); Set_Object_Reference_Ids(command,id(source),id(source),id(fleet),4,0,0x3fffff,0x3fffff); post(command);
            command=create(); Set_Object_Reference_Ids(command,id(source),id(destination),id(fleet),0,0,0x3fffff,0x3fffff); post(command);
        }
    } else if(fleets->Count>0) {
        for(std::int32_t i=0;i<fleets->Count;++i) {
            void* fleet=fleets->Items[i]; void* command=create();
            Set_Object_Reference_Ids(command,id(source),id(source),id(fleet),4,0,0x3fffff,0x3fffff); post(command);
        }
        void* first=fleets->Items[0]; void* command=create();
        std::uint32_t target_id=0x3fffff,extra_id=0x3fffff; std::int32_t kind=0;
        if(target) { extra_id=extra?id(extra):0xffffffff; target_id=id(target); if(mode) extra_id=0x3fffff; kind=mode+6; }
        Set_Object_Reference_Ids(command,id(source),0x3fffff,id(first),kind,value,target_id,extra_id); post(command);
        for(std::int32_t i=1;i<fleets->Count;++i) {
            void* fleet=fleets->Items[i]; command=create();
            Set_Object_Reference_Ids(command,id(source),id(first),id(fleet),1,0,0x3fffff,0x3fffff); post(command);
        }
    }
}
REIMPL_REPLACE(0x1403d51f0,leaf::Post_Fleet_Move_Commands_WI);
bool Select_Owned_Object_WI(void* self,void* object,const float* screen) {
    auto* selection=static_cast<Selection_WI*>(self);
    if(selection->Pending || selection->Selected) Finish_Pending_Group_CA(self);
    if(!::gameobject::Is_Selection_Flag_Set(static_cast<GameObjectClass*>(object))) return false;
    // signature from call site 0x1403bd730: rcx=object, edx=1, other registers volatile.
    using Get=void* (*)(void*,std::uint32_t);
    if(!(*static_cast<Get**>(object))[2](object,1)) return false;
    if(static_cast<Player_Object_WI*>(object)->Player!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) return false;
    Update_Selection_Position_UT(self,screen,1,object);
    selection->Vector=Get_Key_Vector_UB(self,reinterpret_cast<std::uint64_t>(object));
    Set_Models_Disabled_VV(self,object,1); selection->Selected=1; return true;
}
REIMPL_REPLACE(0x1403bd6f0,leaf::Select_Owned_Object_WI);
bool Attach_Unowned_Object_WI(void* self,void* object,void* parent) {
    return Attach_Company_WI(self,object,parent,nullptr,nullptr);
}
bool Attach_Company_WI(void* self,void* object,void* parent,void* fleet,bool (*release)(void*,void*)) {
    if(!object || !parent || object==parent) return false;
    auto* owner=static_cast<Attach_Parent_WI*>(parent); auto* group=owner->Group;
    if(!group) return false;
    auto& surface=group->Objects;
    if(surface.Count()<0 || surface.Count()>surface.VectorMax || (surface.VectorMax&&!surface.Vector)) return false;
    for(int i=0;i<surface.Count();++i) if(surface[i]==object) return false;
    // signature from call sites 0x1404f3c23/0x1404f3cd6: rcx=parent, edx=3;
    // r8 at the first call still holds parent and is forwarded.
    using Get=void* (*)(void*,std::uint32_t,void*);
    void* behavior=(*static_cast<Get**>(parent))[2](parent,3,parent);
    auto* attachment=static_cast<Attach_Object_WI*>(object)->Attachment;
    if(!behavior || !attachment || attachment->Parent) return false;
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return false;
    // signature from call site 0x1404f3c60: only rcx=global remains defined.
    using Check=std::uint8_t (*)(void*);
    if((*static_cast<Check**>(mode))[31](mode)==1) {
        auto* child=static_cast<Child_WI*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
        bool permitted=false;
        if(static_cast<Player_Mode_WI*>(child->Player)->Mode) {
            child=static_cast<Child_WI*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
            permitted=*static_cast<std::int32_t*>(Get_Head_If_Count_Entry(child->Player))==owner->Id;
        }
        if(!permitted && Count_Entries_Without_Flag2_Entry(behavior,parent)>=*engine::config::Game_Constants_Field<std::int32_t,0x10c8>()) return false;
    }
    // Publish both parent links and story events only after the planet can
    // observe removal. A failed subscription must not consume a surface slot.
    if(!Dynamic_Vector_Add_Pointer(&surface,&object)) return false;
    try {
        auto* listener=&static_cast<Parent_Behavior_WI*>(behavior)->Listener;
        if(!Attach_Signal_If_Present_QP(statics::Signal_Generator(),&static_cast<Attach_Object_WI*>(object)->Signal,listener,0x28)) {
            --surface.ActiveCount;
            return false;
        }
    } catch (...) {
        --surface.ActiveCount;
        throw;
    }
    if(fleet) {
        // Reserve space and the removal listener before the last member can
        // retire its fleet. Keep the surface entry private during detach.
        --surface.ActiveCount;
        auto* listener=&static_cast<Parent_Behavior_WI*>(behavior)->Listener;
        auto* signal=&static_cast<Attach_Object_WI*>(object)->Signal;
        try {
            if(!release(fleet,object)) {
                engine::signals::Detach_Listener(signal,0x28,listener);
                return false;
            }
        } catch (...) {
            engine::signals::Detach_Listener(signal,0x28,listener);
            throw;
        }
        Dynamic_Vector_Add_Pointer(&surface,&object);
    }
    attachment->Parent=parent;
    (+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(object,parent);
    Propagate_Unteamed_Objects_VZ(self,object,parent);
    Post_Landed_Story_Events_UE(&(*engine::modes::Manager_Field<Story_Global_WI*,0x38>())->Story,parent,object);
    return true;
}
REIMPL_REPLACE(0x1404f3bd0,leaf::Attach_Unowned_Object_WI);
std::uint8_t Evaluate_State_Ratio_WI(void* self,void* input,double* output,std::uint8_t enabled) {
    auto* denominator=State_Ratio_Denominator_WI();
    if(denominator->Last!=denominator->First) denominator->Last=denominator->First;
    Append_Token_WI(denominator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c70>());
    Append_Token_WI(denominator,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e10>());
    auto* numerator=State_Ratio_Numerator_WI();
    if(numerator->Last!=numerator->First) numerator->Last=numerator->First;
    std::uint32_t token=static_cast<Evaluator_Token_WI*>(self)->State->Token;
    Append_Token_WI(numerator,&token);
    Append_Token_WI(numerator,reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(enabled?0x140a43e14:0x140a43e18)));
    void* evaluator=static_cast<Evaluation_Context_WI*>(input)->Source->Parent;
    if(!evaluator) return 0;
    return static_cast<std::uint8_t>(Evaluate_Ratio_WB(evaluator,input,output,reinterpret_cast<const std::uint64_t*>(numerator),reinterpret_cast<const std::uint64_t*>(denominator)));
}
REIMPL_REPLACE(0x140735040,leaf::Evaluate_State_Ratio_WI);
REIMPL_REPLACE(0x1407fb790,Destroy_State_Ratio_Denominator_WI);
REIMPL_REPLACE(0x1407fb870,Destroy_State_Ratio_Numerator_WI);
}
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include <cstring>
namespace {
struct Task_Force_WI { std::uint8_t Pad[0xf0]; void* Target; };
static_assert(offsetof(Task_Force_WI, Target)==0xf0);
struct Free_Units_WI { void* Vtable; game_stl::ListNode* Head; };
static_assert(offsetof(Free_Units_WI, Head)==8);
struct Free_Entry_WI { game_stl::ListNode Links; void* Object; };
static_assert(offsetof(Free_Entry_WI, Object)==0x10);
struct Category_WI { std::uint8_t Pad[0x1648]; std::uint64_t Mask; };
static_assert(offsetof(Category_WI, Mask)==0x1648);
struct Pointer28_WI { std::uint8_t Pad[0x28]; void* Value; };
struct Pointer38_WI { std::uint8_t Pad[0x38]; void* Value; };
struct Pointer40_WI { std::uint8_t Pad[0x40]; void* Value; };
struct Pointer50_WI { std::uint8_t Pad[0x50]; void* Value; };
static_assert(offsetof(Pointer28_WI, Value)==0x28);
static_assert(offsetof(Pointer38_WI, Value)==0x38);
static_assert(offsetof(Pointer40_WI, Value)==0x40);
static_assert(offsetof(Pointer50_WI, Value)==0x50);
struct Lightning_Status_WI { std::uint8_t Pad[0x30]; luascript::LuaVar* Effect; };
static_assert(offsetof(Lightning_Status_WI, Effect)==0x30);
struct Triple_WI { std::uint32_t X,Y,Z; };
static_assert(sizeof(Triple_WI)==12);
static_assert(offsetof(Triple_WI,X)==0);
static_assert(offsetof(Triple_WI,Y)==4);
static_assert(offsetof(Triple_WI,Z)==8);
struct Mesh_WI {
    std::uint8_t Pad[0x20]; std::int32_t Vertices; std::int32_t Triangles; std::int32_t Vertex_Type;
    std::uint8_t Pad2c[0x44]; void* Indices; void* Positions; std::uint8_t Pad80[0x18]; void* Tree;
};
static_assert(offsetof(Mesh_WI, Vertices)==0x20);
static_assert(offsetof(Mesh_WI, Triangles)==0x24);
static_assert(offsetof(Mesh_WI, Vertex_Type)==0x28);
static_assert(offsetof(Mesh_WI, Indices)==0x70);
static_assert(offsetof(Mesh_WI, Positions)==0x78);
static_assert(offsetof(Mesh_WI, Tree)==0x98);
}
namespace leaf {
std::uint32_t Collect_All_Free_Units_WI(void* self,void* script,void* arguments) {
    auto* params=static_cast<luascript::LuaTable*>(arguments);
    auto count=static_cast<std::uint64_t>(params->Value.Last-params->Value.First);
    std::uint64_t mask=~std::uint64_t{0};
    if(count>1) { Script_Error_VR(script,"TaskForceClass::Collect_All_Free_Units -- invalid number of parameters.  Expected 0 or 1, got %d.",count); return 0; }
    if(count==1) {
        auto* value=params->Value.First[0];
        if(!luascript::Is_Kind_Of(value,0x140a157d0)) { Script_Error_VR(script,"TaskForceClass::Collect_All_Free_Units -- parameter 1 is not a string."); return 0; }
        luascript::Add_Ref(value);
        auto* text=static_cast<luascript::LuaString*>(value);
        auto* conversion=game::Game_Object_Category_Types();
        if(!conversion || !conversion->String_To_Enum(&text->Value,&mask)) {
            Script_Error_VR(script,"TaskForceClass::Collect_All_Free_Units -- unrecognized game object category %s.",text->Value.c_str());
            luascript::Release(value); return 0;
        }
        luascript::Release(value);
    }
    void* target=Get_Target_Child_Value_UB(static_cast<Task_Force_WI*>(self)->Target);
    void* p=static_cast<Pointer28_WI*>(target)->Value;
    p=static_cast<Pointer50_WI*>(p)->Value; p=static_cast<Pointer38_WI*>(p)->Value;
    auto* units=static_cast<Free_Units_WI*>(static_cast<Pointer40_WI*>(p)->Value);
    if(units) {
        auto* it=units->Head->Next;
        while(it!=units->Head) {
            void* object=static_cast<Free_Entry_WI*>(static_cast<void*>(it))->Object;
            bool advanced=false;
            if(object) {
                auto* type=static_cast<Category_WI*>(GameObject_Get_Effective_Type_OV(object));
                if(mask&type->Mask) {
                    // TaskForceClass slot 47, signature from call site 0x1405fc19a:
                    // rcx=self, rdx=free-unit list, r8=&iterator; AL is tested.
                    using Collect=bool (*)(void*,void*,game_stl::ListNode**);
                    advanced=(*static_cast<Collect**>(self))[47](self,units,&it);
                }
            }
            if(!advanced) it=it->Next;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x1405fc040,leaf::Collect_All_Free_Units_WI);
void* Play_Lightning_Effect_WI(void* self,void* script,void* arguments) {
    auto* params=static_cast<luascript::LuaTable*>(arguments);
    auto count=params->Value.Last-params->Value.First;
    if(count!=3) { Script_Error_VR(script,"Play_Lightning_Effect -- invalid number of parameters.  Expected 3, got %d.",static_cast<int>(count)); return nullptr; }
    auto* name=params->Value.First[0];
    if(!luascript::Is_Kind_Of(name,0x140a157d0)) { Script_Error_VR(script,"Play_Lightning_Effect -- invalid type for parameter 1.  Expected string."); return nullptr; }
    luascript::Add_Ref(name);
    return engine::lua::With_Reference(name,[&]()->void* {
    float start[3],end[3]; void* result=nullptr;
    if(!static_cast<std::uint8_t>(Resolve_Wrapper_Position_PU(params->Value.First[1],start,nullptr))) {
        Script_Error_VR(script,"Play_Lightning_Effect -- invalid type for parameter 2.  Expected position of some sort.");
    } else if(!static_cast<std::uint8_t>(Resolve_Wrapper_Position_PU(params->Value.First[2],end,nullptr))) {
        Script_Error_VR(script,"Play_Lightning_Effect -- invalid type for parameter 3.  Expected position of some sort.");
    } else if(*engine::modes::Manager_Field<void*,0x38>()) {
        float start_copy[3],end_copy[3]; std::memcpy(start_copy,start,12); std::memcpy(end_copy,end,12);
        auto* text=static_cast<luascript::LuaString*>(name);
        void* effect=Spawn_Template_SV(&engine::graphics::Lightning_Templates(),start_copy,end_copy,&text->Value,1);
        if(!effect) Script_Error_VR(script,"Play_Lightning_Effect -- hmm, somehow we failed to create effect %s.  Maybe it's not the right name?",text->Value.c_str());
        else {
            reinterpret_cast<RefCountClass*>(effect)->AddRef();
            return engine::lua::With_Reference(effect,[&]()->void* {
            // signature from call site 0x1406a6174: rcx=mode; all other arguments volatile.
            using Get=void* (*)(void*);
            void* mode=*engine::modes::Manager_Field<void*,0x38>();
            void* manager=(*static_cast<Get**>(mode))[32](mode);
            if(manager) {
                // signature from call site 0x1406a6185: rcx=manager (rdx vtable scratch).
                manager=(*static_cast<Get**>(manager))[15](manager);
                if(manager) {
                    // signature from call site 0x1406a6196: rcx=manager, rdx=effect (r8 vtable scratch).
                    using Add=void (*)(void*,void*); (*static_cast<Add**>(manager))[21](manager,effect);
                }
            }
            void* status=Create_Lightning_Status_QF(0x829);
            if(status) {
                reinterpret_cast<RefCountClass*>(status)->AddRef();
                return engine::lua::With_Reference(status,[&]()->void* {
                Set_Ref_Field_28(status,nullptr);
                auto* state=static_cast<Lightning_Status_WI*>(status);
                auto* new_effect=static_cast<luascript::LuaVar*>(effect);
                if(state->Effect!=new_effect) { if(state->Effect) luascript::Release(state->Effect); state->Effect=new_effect; luascript::Add_Ref(new_effect); }
                return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaVar*>(status));
                });
            }
            return nullptr;
            });
        }
    }
    return result;
    });
}
REIMPL_REPLACE(0x1406a5fc0,leaf::Play_Lightning_Effect_WI);
void Build_Mesh_Bounds_Tree_WI(void* self) { engine::graphics::Build_Mesh_Bounds(self); }
}
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
namespace {
struct Wrapped_Object_WI { std::uint8_t Pad[0x60]; void* Object; };
static_assert(offsetof(Wrapped_Object_WI, Object)==0x60);
struct Ai_Player_WI { std::uint8_t Pad[0x360]; void* Ai; };
static_assert(offsetof(Ai_Player_WI, Ai)==0x360);
struct Prevent_Object_WI { std::uint8_t Pad[0x58]; std::int32_t Player; std::uint8_t Pad5c[0x36c]; std::uint8_t Prevented; };
static_assert(offsetof(Prevent_Object_WI, Player)==0x58);
static_assert(offsetof(Prevent_Object_WI, Prevented)==0x3c8);
struct Enum_Map_WI {
    std::uint8_t Flag; std::uint8_t Pad[3]; float Max_Load;
    game_stl::ListNode* Head; std::uint64_t Size; game_stl::Vector<void*> Buckets; std::uint64_t Mask; std::uint64_t Max_Index;
};
static_assert(sizeof(Enum_Map_WI)==0x40);
static_assert(offsetof(Enum_Map_WI, Flag)==0);
static_assert(offsetof(Enum_Map_WI, Max_Load)==4);
static_assert(offsetof(Enum_Map_WI, Head)==8);
static_assert(offsetof(Enum_Map_WI, Size)==0x10);
static_assert(offsetof(Enum_Map_WI, Buckets)==0x18);
static_assert(offsetof(Enum_Map_WI, Mask)==0x30);
static_assert(offsetof(Enum_Map_WI, Max_Index)==0x38);
struct Arrangement_Enum_WI { void* Vtable; Enum_Map_WI Names; Enum_Map_WI Values; std::uint64_t Tail; };
static_assert(offsetof(Arrangement_Enum_WI, Names)==8);
static_assert(offsetof(Arrangement_Enum_WI, Values)==0x48);
static_assert(offsetof(Arrangement_Enum_WI, Tail)==0x88);
static_assert(sizeof(Arrangement_Enum_WI)==0x90);
struct Dialog_Control_WI { std::uint8_t Pad[0x58]; game_stl::WString Text; };
static_assert(offsetof(Dialog_Control_WI, Text)==0x58);
struct Dialog_WI { std::uint8_t Pad[0xc8]; game_stl::ListNode* Head; };
static_assert(offsetof(Dialog_WI, Head)==0xc8);
struct Dialog_Owner_WI { std::uint8_t Pad[0x90]; game_stl::ListNode* Head; };
static_assert(offsetof(Dialog_Owner_WI, Head)==0x90);
struct Dialog_Value_WI { std::int32_t Type; std::uint32_t Index; std::uint32_t Flags; std::uint8_t Enabled; std::uint8_t Pad[3]; std::uint64_t Object; std::uint32_t Extra; std::uint8_t Pad1c[4]; game_stl::WString Text; };
static_assert(offsetof(Dialog_Value_WI, Type)==0);
static_assert(offsetof(Dialog_Value_WI, Index)==4);
static_assert(offsetof(Dialog_Value_WI, Flags)==8);
static_assert(offsetof(Dialog_Value_WI, Enabled)==0xc);
static_assert(offsetof(Dialog_Value_WI, Object)==0x10);
static_assert(offsetof(Dialog_Value_WI, Extra)==0x18);
static_assert(offsetof(Dialog_Value_WI, Text)==0x20);
static_assert(sizeof(Dialog_Value_WI)==0x40);
}
namespace leaf {
std::uint32_t Prevent_AI_Usage_WI(void* self,void* script,void* arguments) {
    void* object=static_cast<Wrapped_Object_WI*>(self)->Object;
    if(!object) return 0;
    auto* params=static_cast<luascript::LuaTable*>(arguments);
    auto count=static_cast<std::uint64_t>(params->Value.Last-params->Value.First);
    auto* value=count?params->Value.First[0]:nullptr;
    if(!luascript::Is_Kind_Of(value,0x140a157b0)) { Script_Error_VR(script,"GameObjectWrapper::Prevent_AI_Usage -- Expected bool parameter."); return 0; }
    luascript::Add_Ref(value);
    auto* player=static_cast<Ai_Player_WI*>(::players::Native_Index_Lookup<void* (*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Prevent_Object_WI*>(object)->Player));
    if(!player->Ai) Lua_Warning_WA(script,"GameObjectWrapper::Prevent_AI_Usage -- No AI Player active on the owner of this object.");
    else {
        void* iterator=nullptr;
        void* result=Find_Element_Iterator_By_Key_Entry(player->Ai,&iterator,*engine::modes::Manager_Field<std::uint64_t,0x38>());
        void* presence=**static_cast<void***>(result);
        if(!presence) Script_Error_VR(script,"GameObjectWrapper::Prevent_AI_Usage -- Owner has no AI presence in this mode.  Ensure the player is one of the standard particpants in the battle or call Enable_As_Actor before using Prevent_AI_Usage.");
        else {
            void* state=static_cast<Pointer50_WI*>(presence)->Value;
            if(!state) Script_Error_VR(script,"GameObjectWrapper::Prevent_AI_Usage -- Owner AI is not yet initialized.  Wait a frame before calling this function.");
            else {
                void* freestore=static_cast<Pointer38_WI*>(state)->Value;
                if(!freestore) Lua_Warning_WA(script,"GameObjectWrapper::Prevent_AI_Usage -- No freestore exists for this AI Player.");
                else {
                    using Set=void (*)(void*,void*);
                    bool prevent=static_cast<luascript::LuaBool*>(value)->Value;
                    // signature from call sites 0x14057edc9/+0x14057edfc: rcx=freestore, rdx=object.
                    if(prevent) (*static_cast<Set**>(freestore))[20](freestore,static_cast<Wrapped_Object_WI*>(self)->Object);
                    else {
                        static_cast<Prevent_Object_WI*>(static_cast<Wrapped_Object_WI*>(self)->Object)->Prevented=1;
                        (*static_cast<Set**>(freestore))[19](freestore,static_cast<Wrapped_Object_WI*>(self)->Object);
                    }
                }
            }
        }
    }
    luascript::Release(value); return 0;
}
REIMPL_REPLACE(0x14057ec40,leaf::Prevent_AI_Usage_WI);
void Copy_Shader_Directories_WI(void* source,void* destination) {
    auto* from=static_cast<game_stl::String*>(source); auto* to=static_cast<game_stl::String*>(destination);
    Write_Art_Process_Log_PN(reimpl::at<const char>(0x14084e8a0));
    Write_Art_Process_Log_PN(reimpl::at<const char>(0x14084e9c0),from->c_str(),to->c_str());
    Write_Art_Process_Log_PN(reimpl::at<const char>(0x14084e8f0));
    game_stl::Vector<game_stl::String> files{};
    Delete_Matching_Files_VS(to->c_str(),reimpl::at<const char>(0x14081b20c),1);
    Delete_Matching_Files_VS(to->c_str(),reimpl::at<const char>(0x14084e9ec),1);
    // Buffers in the original frame: rsp+0x50..0x160 and rsp+0x160..0x270.
    char source_path[0x110],destination_path[0x110];
    for(unsigned pass=0;pass<3;++pass) {
        std::strcpy(source_path,from->c_str()); std::strcpy(destination_path,to->c_str());
        if(pass) {
            const char* suffix=*reimpl::at<const char*>(pass==1?0x140a135c8:0x140a135d0);
            std::strcat(source_path,suffix); std::strcat(destination_path,suffix);
        }
        Collect_Newer_Source_Files_TT(source_path,*reimpl::at<const char*>(0x140a135d8),destination_path,*reimpl::at<const char*>(0x140a135e0),&files);
        Compile_Shader_Paths_PV(&files,destination_path,*reimpl::at<const char*>(0x140a135e0));
        if(pass<2) { for(auto* it=files.First;it!=files.Last;++it) game_stl::Tidy(it); files.Last=files.First; }
    }
    if(files.First) { for(auto* it=files.First;it!=files.Last;++it) game_stl::Tidy(it); game_stl::Free_Storage(&files); }
}
REIMPL_REPLACE(0x1401bd290,leaf::Copy_Shader_Directories_WI);
void* Create_Arrangement_Enum_WI() {return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Arrangement);}
REIMPL_REPLACE(0x1405dd790,leaf::Create_Arrangement_Enum_WI);
void Refresh_Dialog_Localization_WI(void* self) {
    Dispatch_Object_Records(engine::text::Font_Manager(),localization::Current_As<std::uint32_t>());
    engine::text::Refresh_Text_Records();
    auto* owner=static_cast<Dialog_Owner_WI*>(self);
    for(auto* outer=owner->Head->Next;outer!=owner->Head;outer=outer->Next) {
        auto* dialog=static_cast<Dialog_WI*>(static_cast<Free_Entry_WI*>(static_cast<void*>(outer))->Object);
        Resize_Dialog_Layout_TU(dialog,1);
        dialog=static_cast<Dialog_WI*>(static_cast<Free_Entry_WI*>(static_cast<void*>(outer))->Object);
        for(auto* inner=dialog->Head->Next;inner!=dialog->Head;inner=inner->Next) {
            void* control=static_cast<Free_Entry_WI*>(static_cast<void*>(inner))->Object;
            game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
            Find_Or_Add_Wide_Localization_UR(localization::Master_As<void>(),&static_cast<Dialog_Control_WI*>(control)->Text,&text);
            // signature from call site 0x1401c7752: rcx=control, rdx=&localized wstring.
            using Set=void (*)(void*,void*); (*static_cast<Set**>(control))[20](control,&text);
            Dialog_Value_WI value; value.Type=14; value.Index=0; value.Flags=0; value.Enabled=0; value.Object=0; value.Extra=0;
            value.Text.Pointer=nullptr; value.Text.Size=0; value.Text.Capacity=7;
            // signature from call site 0x1401c778a: rcx=control, rdx=&value; other registers volatile.
            (*static_cast<Set**>(control))[14](control,&value);
            value.Type=-1; value.Index=0; value.Flags=0; value.Enabled=0; value.Object=0; value.Extra=0; value.Text.Size=0;
            if(value.Text.Capacity>=8) value.Text.Pointer[0]=0; else value.Text.Buffer[0]=0;
            game_stl::Tidy(&value.Text); game_stl::Tidy(&text);
            dialog=static_cast<Dialog_WI*>(static_cast<Free_Entry_WI*>(static_cast<void*>(outer))->Object);
        }
    }
}
REIMPL_REPLACE(0x1401c7690,leaf::Refresh_Dialog_Localization_WI);
}
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
namespace {
struct Target_Type_WI {
    std::uint8_t Pad[0x13]; std::uint8_t Space; std::uint8_t Ground;
    std::uint8_t Pad15[0x66]; std::uint8_t Ground_Target; std::uint8_t Space_Target;
    std::uint8_t Pad7d[0xa3]; game_stl::String Name;
    std::uint8_t Pad140[0x1e7c]; float Weight;
};
static_assert(offsetof(Target_Type_WI, Space)==0x13);
static_assert(offsetof(Target_Type_WI, Ground)==0x14);
static_assert(offsetof(Target_Type_WI, Ground_Target)==0x7b);
static_assert(offsetof(Target_Type_WI, Space_Target)==0x7c);
static_assert(offsetof(Target_Type_WI, Name)==0x120);
static_assert(offsetof(Target_Type_WI, Weight)==0x1fbc);
struct Contained_Object_WI { std::uint8_t Pad[0x298]; Target_Type_WI* Type; std::uint8_t Pad2a0[0x10]; void* Parent; };
static_assert(offsetof(Contained_Object_WI, Type)==0x298);
static_assert(offsetof(Contained_Object_WI, Parent)==0x2b0);
struct Parent_State_WI { std::uint8_t Pad[0x337]; std::int8_t State; };
static_assert(offsetof(Parent_State_WI, State)==0x337);
struct Target_Filter_WI { std::uint8_t Pad[0x208]; std::uint8_t Ground; std::uint8_t Space; };
static_assert(offsetof(Target_Filter_WI, Ground)==0x208);
static_assert(offsetof(Target_Filter_WI, Space)==0x209);
// Record constructed by 0x1404b3db0, 0x68 bytes; its final flags are +0x60/+0x61.
struct Target_Record_WI { std::uint64_t Key; void* Type; std::uint8_t Fields[0x50]; std::uint8_t Requested; std::uint8_t Allowed; std::uint8_t Pad[6]; };
static_assert(offsetof(Target_Record_WI, Key)==0);
static_assert(offsetof(Target_Record_WI, Type)==8);
static_assert(offsetof(Target_Record_WI, Requested)==0x60);
static_assert(offsetof(Target_Record_WI, Allowed)==0x61);
static_assert(sizeof(Target_Record_WI)==0x68);
struct Key_Record_WI { std::uint32_t Id; std::uint8_t Pad4[4]; std::uint64_t Pointer; std::uint32_t Index; std::uint8_t Pad14[4]; std::uint64_t Extra; };
static_assert(offsetof(Key_Record_WI,Id)==0);
static_assert(offsetof(Key_Record_WI,Pointer)==8);
static_assert(offsetof(Key_Record_WI,Index)==0x10);
static_assert(offsetof(Key_Record_WI,Extra)==0x18);
static_assert(sizeof(Key_Record_WI)==0x20);
struct Weighted_Record_WI { float Weight; std::int32_t Expiry; std::uint32_t Hash; std::uint8_t Pad[4]; Key_Record_WI Object; };
static_assert(offsetof(Weighted_Record_WI, Weight)==0);
static_assert(offsetof(Weighted_Record_WI, Expiry)==4);
static_assert(offsetof(Weighted_Record_WI, Hash)==8);
static_assert(offsetof(Weighted_Record_WI, Object)==0x10);
static_assert(sizeof(Weighted_Record_WI)==0x30);
struct Weighted_Owner_WI { std::uint8_t Pad[0x178]; float Weight; std::int32_t Key; game_stl::String* First; game_stl::String* Last; };
static_assert(offsetof(Weighted_Owner_WI, Weight)==0x178);
static_assert(offsetof(Weighted_Owner_WI, Key)==0x17c);
static_assert(offsetof(Weighted_Owner_WI, First)==0x180);
static_assert(offsetof(Weighted_Owner_WI, Last)==0x188);
// Perception bindings constructor touches +0..+0x50; evaluation appends context fields +0x58..+0x78.
struct Perception_Request_WI { void* Vtable; Enum_Map_WI Bindings; std::uint64_t Value; std::uint32_t Kind; std::uint8_t Pad54[4]; void* Source; std::uint32_t* First; std::uint32_t* Last; std::uint64_t Cursor; };
static_assert(offsetof(Perception_Request_WI, Bindings)==8);
static_assert(offsetof(Perception_Request_WI, Value)==0x48);
static_assert(offsetof(Perception_Request_WI, Kind)==0x50);
static_assert(offsetof(Perception_Request_WI, Source)==0x58);
static_assert(offsetof(Perception_Request_WI, First)==0x60);
static_assert(offsetof(Perception_Request_WI, Last)==0x68);
static_assert(offsetof(Perception_Request_WI, Cursor)==0x70);
static_assert(sizeof(Perception_Request_WI)==0x78);
struct Perception_Owner_WI { std::uint8_t Pad[0x98]; void* Enabled; };
static_assert(offsetof(Perception_Owner_WI, Enabled)==0x98);
void Copy_Perception_Context_WI(Perception_Request_WI* out,Perception_Request_WI* input) {
    if(&out->Bindings!=&input->Bindings) {
        std::memcpy(&out->Bindings,&input->Bindings,8);
        leaf::Assign_Binding_List_PH(&out->Bindings.Head,input->Bindings.Head->Next,input->Bindings.Head);
        auto buckets=leaf::Bucket_Count_For_Size_JL(&out->Bindings,input->Bindings.Size);
        leaf::Rehash_Integer_Table_KU(&out->Bindings,buckets);
    }
    out->Value=input->Value; out->Kind=input->Kind;
}
}
namespace leaf {
std::uint32_t Collect_Target_Records_WI(void* self,void* input,void* output,void* owner,std::uint8_t requested) {
    auto* list=static_cast<Symbol_List_WI*>(input);
    auto* records=static_cast<game_stl::Vector<Target_Record_WI>*>(output);
    auto player=static_cast<Player_Object_WI*>(owner)->Player;
    std::uint8_t changed=0;
    for(std::int32_t i=0;i<list->Count;++i) {
        void* object=list->Items[i]; if(!object) continue;
        game_stl::Vector<void*> objects{};
        if(Collect_Contained_Objects_VP(self,object,&objects)) {
            for(auto** it=objects.First;it!=objects.Last;++it) {
                void* item=*it; if(!item) continue;
                if(Relate_Flag_Owner_Pair_Entry(item,static_cast<std::uint32_t>(player),0)==1) continue;
                auto* candidate=static_cast<Contained_Object_WI*>(item); auto* type=candidate->Type;
                if(0.0f>=type->Weight || !Object_Visibility_Through_Parent_QO(item,player)) continue;
                Target_Record_WI record;
                Construct_List_Record_LE_Entry(&record,item);
                type=candidate->Type;
                std::uint8_t allowed=1;
                if(type->Ground==1 && !static_cast<Target_Filter_WI*>(self)->Ground) allowed=0;
                if(type->Space==1 && !static_cast<Target_Filter_WI*>(self)->Space) allowed=0;
                if(static_cast<Contained_Object_WI*>(owner)->Type->Space==1) { if(!type->Space_Target) allowed=0; }
                else if(!type->Ground_Target) allowed=0;
                record.Allowed=allowed; record.Requested=requested;
                void* effective=candidate->Parent;
                if(!effective || static_cast<Parent_State_WI*>(effective)->State==-1) effective=item;
                record.Type=GameObject_Get_Effective_Type_OV(effective);
                if(records->Last!=records->End) { Construct_Key_List_Copy_TZ(records->Last,&record); ++records->Last; }
                else Insert_Key_List_Record_UL(records,records->Last,&record);
                changed=1; Destroy_List_Record_KL(&record);
            }
        }
        if(objects.First) game_stl::Free_Storage(&objects);
    }
    return changed;
}
REIMPL_REPLACE(0x140615d20,leaf::Collect_Target_Records_WI);
std::uint8_t Add_Weighted_Object_Keys_WI(void* self,void* object,std::uint32_t mode) {
    void* global=*engine::modes::Manager_Field<void*,0x38>(); if(!global) return 0;
    // signature from call site 0x1406f1bf2: rcx=global, edx=mode, incoming r8d=mode.
    using Get=void* (*)(void*,std::uint32_t,std::uint32_t);
    void* manager=(*static_cast<Get**>(global))[68](global,mode,mode); if(!manager) return 0;
    auto* owner=static_cast<Weighted_Owner_WI*>(self); std::uint8_t changed=0;
    for(auto* it=owner->First;it!=owner->Last;++it) {
        void* map=Find_Or_Add_Lowercase_Key_Map_VZ(manager,it); if(!map) continue;
        auto* text=&static_cast<Contained_Object_WI*>(object)->Type->Name;
        game_stl::String copy; game_stl::Construct_Empty(&copy);
        if(text->Size<16) { std::memcpy(copy.Buffer,text->c_str(),16); copy.Size=text->Size; }
        else {
            copy.Capacity=text->Size|15ull; if(copy.Capacity>0x7fffffffffffffffull) copy.Capacity=0x7fffffffffffffffull;
            copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity+1));
            std::memmove(copy.Pointer,text->c_str(),text->Size+1); copy.Size=text->Size;
        }
        Key_Record_WI key;
        void* key_result=Init_Object_Key_From_Name(self,&key,object,0);
        auto* values=static_cast<game_stl::Vector<Weighted_Record_WI>*>(Tree_Vector_Value_TA(map,&owner->Key));
        if(values->capacity()<16) Rebuild_Key_Vector_KQ(values,16);
        Weighted_Record_WI record; record.Weight=owner->Weight; record.Expiry=-1; // Read-only 0x140891814 is -1.0f; expiry branch is constant.
        Copy_Object_Key_Record_Entry(&record.Object,key_result);
        const char* name=copy.c_str();
        record.Hash=name?crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0):0;
        if(values->Last!=values->End) {
            auto* destination=values->Last;
            destination->Weight=record.Weight; destination->Expiry=record.Expiry; destination->Hash=record.Hash;
            Copy_Object_Key_Record_Entry(&destination->Object,&record.Object); ++values->Last;
        } else Insert_Key_Triple_TE(values,values->Last,&record);
        Clear_Object_Key_Record(&record.Object); changed=1; Clear_Object_Key_Record(&key); game_stl::Tidy(&copy);
    }
    return changed;
}
REIMPL_REPLACE(0x1406f1bc0,leaf::Add_Weighted_Object_Keys_WI);
std::uint8_t Evaluate_Normalized_Sum_WI(void* self,void* context,std::uint32_t parameter,double* output) {
    if(!static_cast<Perception_Owner_WI*>(self)->Enabled) return 0;
    auto* input=static_cast<Perception_Request_WI*>(context);
    void* evaluator=static_cast<Attachment_WI*>(input->Source)->Parent; if(!evaluator) return 0;
    auto* first=(&engine::ai::Perception_Selector(0x140b3aa20)); first->Last=first->First;
    Append_Token_WI(first,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c70>());
    // signature from call sites 0x1406dc32b/0x1406dc4b1: rcx=self; other registers volatile.
    using Token=std::uint32_t (*)(void*);
    std::uint32_t token=(*static_cast<Token**>(self))[13](self);
    Append_Token_WI(first,&token); Append_Token_WI(first,&parameter);
    Perception_Request_WI first_request;
    Construct_Perception_Bindings_QF(&first_request);
    first_request.Source=input->Source; first_request.First=first->First; first_request.Last=first->Last; first_request.Cursor=0;
    Copy_Perception_Context_WI(&first_request,input);
    double a=0; std::uint8_t result=0;
    if(static_cast<std::uint8_t>(Evaluate_Next_Token_OK(evaluator,&first_request,&a))) {
        auto* second=(&engine::ai::Perception_Selector(0x140b3aa40)); second->Last=second->First;
        Append_Token_WI(second,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c70>());
        token=(*static_cast<Token**>(self))[14](self);
        Append_Token_WI(second,&token); Append_Token_WI(second,&parameter);
        Perception_Request_WI second_request;
        Construct_Perception_Bindings_QF(&second_request);
        second_request.Source=input->Source; second_request.First=second->First; second_request.Last=second->Last; second_request.Cursor=0;
        Copy_Perception_Context_WI(&second_request,input);
        double b=0;
        if(static_cast<std::uint8_t>(Evaluate_Next_Token_OK(evaluator,&second_request,&b))) result=Evaluate_Normalized_WC(self,input,parameter,b+a,output);
        Destroy_Perception_Bindings_VT(&second_request);
    }
    Destroy_Perception_Bindings_VT(&first_request); return result;
}
REIMPL_REPLACE(0x1406dc250,leaf::Evaluate_Normalized_Sum_WI);
}

#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include <immintrin.h>
#include <cmath>
namespace {
struct Terrain_Material_WI { std::uint8_t Pad[0x84]; std::uint32_t Value; std::uint8_t Tail[0x28]; };
static_assert(offsetof(Terrain_Material_WI,Value)==0x84);
static_assert(sizeof(Terrain_Material_WI)==0xb0);
struct Terrain_Grid_Data_WI { std::uint8_t Pad[0xc8]; Terrain_Material_WI* Materials; std::uint8_t PadD0[0x134]; std::int32_t WaterEnabled; };
static_assert(offsetof(Terrain_Grid_Data_WI,Materials)==0xc8);
static_assert(offsetof(Terrain_Grid_Data_WI,WaterEnabled)==0x204);
struct Terrain_Patch_WI { std::uint8_t Pad[0xa8]; float Center[3]; float Extent[3]; };
static_assert(offsetof(Terrain_Patch_WI,Center)==0xa8);
static_assert(offsetof(Terrain_Patch_WI,Extent)==0xb4);
struct Terrain_Node_WI { void* Vtable; void* Node; };
static_assert(offsetof(Terrain_Node_WI,Node)==8);
struct Terrain_Grid_WI { void* Vtable; Terrain_Grid_Data_WI* Terrain; std::int32_t Width,Height; std::uint8_t Pad18[8]; Terrain_Patch_WI** Patches; std::uint8_t Pad28[0xf0]; Terrain_Node_WI* Tree; };
static_assert(offsetof(Terrain_Grid_WI,Terrain)==8);
static_assert(offsetof(Terrain_Grid_WI,Width)==0x10);
static_assert(offsetof(Terrain_Grid_WI,Height)==0x14);
static_assert(offsetof(Terrain_Grid_WI,Patches)==0x20);
static_assert(offsetof(Terrain_Grid_WI,Tree)==0x118);
struct Terrain_Hit_WI { std::uint8_t Pad[8]; std::uint32_t Material; std::uint8_t PadC[0xc]; float Position[3]; };
static_assert(offsetof(Terrain_Hit_WI,Material)==8);
static_assert(offsetof(Terrain_Hit_WI,Position)==0x18);
std::int32_t Grid_Round_WI(float x,bool up) {
    auto n=_mm_cvttss_si32(_mm_set_ss(x));
    if(n!=INT32_MIN && static_cast<float>(n)!=x) {
        n+=up ? (std::signbit(x)?0:1) : (std::signbit(x)?-1:0);
        x=static_cast<float>(n);
    }
    return _mm_cvttss_si32(_mm_set_ss(x));
}
}
namespace leaf {
std::uint32_t Trace_Terrain_Grid_WI(void* self,void* ray,void* hit) { return engine::graphics::Trace_Terrain_Grid(self,ray,hit); }
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
namespace {
struct Minimap_Texture_WI { std::uint8_t Pad[0x88]; float Center[3]; float Extent[3]; };
static_assert(offsetof(Minimap_Texture_WI,Center)==0x88);
static_assert(offsetof(Minimap_Texture_WI,Extent)==0x94);
struct Minimap_WI { Minimap_Texture_WI* Texture; std::uint8_t Pad8[0x50]; std::uint32_t* Colors; std::uint8_t Pad60[8]; Terrain_Grid_Data_WI* Terrain; };
static_assert(offsetof(Minimap_WI,Texture)==0);
static_assert(offsetof(Minimap_WI,Colors)==0x58);
static_assert(offsetof(Minimap_WI,Terrain)==0x68);
struct Minimap_Cell_WI { std::uint8_t Pad[0x14]; std::uint32_t Flags; std::uint32_t Tail; };
static_assert(offsetof(Minimap_Cell_WI,Flags)==0x14);
static_assert(sizeof(Minimap_Cell_WI)==0x1c);
}
namespace leaf {
void Refresh_Minimap_Colors_WI(void* self) {
    auto* map=static_cast<Minimap_WI*>(self); std::int32_t width,height;
    reimpl::original<void (*)(void*,std::int32_t*,std::int32_t*)>(0x140268f00)(map->Texture,&width,&height);
    auto bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(width)*static_cast<std::uint32_t>(height)*4u);
    auto* pixels=static_cast<std::uint32_t*>(reimpl::original<void* (*)(std::size_t)>(0x140769c9c)(static_cast<std::size_t>(static_cast<std::intptr_t>(bytes))));
    std::memset(pixels,0,static_cast<std::size_t>(static_cast<std::intptr_t>(bytes)));
    if(!reinterpret_cast<Minimap_Cell_WI*>(engine::modes::Terrain_Grid().Cells)) return; // Original intentionally leaves allocation live here.
    if(map->Colors) {
        float lower[2]={},upper[2]={};
        reimpl::original<void (*)(void*,float*,float*)>(0x140268f80)(map->Texture,lower,upper);
        const float cx=map->Texture->Center[0],cy=map->Texture->Center[1];
        const float ex=map->Texture->Extent[0],ey=map->Texture->Extent[1],ez=map->Texture->Extent[2];
        const bool restrict_bounds=((ey*ey+ex*ex)+ez*ez)!=0;
        // 0x14080350c holds 0.001f.
        const float epsilon=(0x1.0624dep-10f);
        for(std::int32_t x=0;x<width;++x) for(std::int32_t y=0;y<height;++y) {
            float xy[2]; Screen_To_Texture_CK(map->Texture,xy,static_cast<float>(x),static_cast<float>(y));
            float position[3]={xy[0],xy[1],0};
            float px=lower[0]+epsilon,py=lower[1]+epsilon;
            auto minss=[](float a,float b){return a<b?a:b;};
            if(!(px>xy[0])) px=minss((upper[0]-engine::modes::Terrain_Grid().Offset_X)-epsilon,xy[0]);
            if(!(py>xy[1])) py=minss((upper[1]-engine::modes::Terrain_Grid().Offset_Y)-epsilon,xy[1]);
            const float terrain_height=Query_Terrain_Height_KU(map->Terrain,position);
            bool water=false;
            if(map->Terrain->WaterEnabled) water=terrain_height>=Terrain_Bilinear_Height_CE(map->Terrain,px,py);
            auto gx=_mm_cvttss_si32(_mm_set_ss((px+engine::modes::Terrain_Grid().Offset_X)/ engine::modes::Terrain_Grid().Cell_Width));
            auto gy=_mm_cvttss_si32(_mm_set_ss((py+engine::modes::Terrain_Grid().Offset_Y)/ engine::modes::Terrain_Grid().Cell_Height));
            auto columns=engine::modes::Terrain_Grid().Width;
            if(gx<0 || gx>=columns || gy<0 || gy>=engine::modes::Terrain_Grid().Height) continue;
            auto cell_index=static_cast<std::int32_t>(static_cast<std::uint32_t>(gy)*static_cast<std::uint32_t>(columns)+static_cast<std::uint32_t>(gx));
            auto* cell=reinterpret_cast<Minimap_Cell_WI*>(engine::modes::Terrain_Grid().Cells)+cell_index;
            if(!cell) continue;
            auto flags=cell->Flags;
            auto pixel_index=static_cast<std::int32_t>((static_cast<std::uint32_t>(y)*static_cast<std::uint32_t>(width)+static_cast<std::uint32_t>(x))*4u);
            auto* pixel=reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(pixels)+pixel_index);
            if(restrict_bounds && (std::fabs(position[0]-cx)>ex || std::fabs(position[1]-cy)>ey)) *pixel=0xff000000;
            else *pixel=map->Colors[water || (flags&0x20)?2:(flags&2)?1:(flags&4)?3:(flags&0x80)?6:(flags&0x100)?5:(flags&0x18)?4:7];
        }
    }
    Copy_Minimap_Pixels_WB(map->Texture,pixels,width,height);
    game_stl::Game_Delete(pixels,0);
}
REIMPL_REPLACE(0x140359ae0,leaf::Refresh_Minimap_Colors_WI);
}

#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
namespace {
struct Nearby_Type_WI { std::uint8_t Pad[0x41]; std::uint8_t Targetable; std::uint8_t Pad42[0x29]; std::uint8_t Eligible; std::uint8_t Pad6c[0x38]; std::uint8_t AllowSpecial; };
static_assert(offsetof(Nearby_Type_WI,Targetable)==0x41);
static_assert(offsetof(Nearby_Type_WI,Eligible)==0x6b);
static_assert(offsetof(Nearby_Type_WI,AllowSpecial)==0xa4);
struct Nearby_Object_WI { void* Vtable; std::uint8_t Pad8[0x44]; std::int32_t QueryIndex; std::uint8_t Pad50[8]; std::int32_t Player; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x214]; Nearby_Type_WI* Type; void* Active; std::uint8_t Pad2a8[0x10]; void* Spatial; std::uint8_t Pad2c0[0x7b]; std::int8_t Scoring; std::uint8_t Pad33c[0x64]; std::uint8_t Flags0,Flags1; std::uint8_t Pad3a2[5]; std::uint8_t State; std::uint8_t Pad3a8[0xc]; std::uint8_t Clash; };
static_assert(offsetof(Nearby_Object_WI,QueryIndex)==0x4c);
static_assert(offsetof(Nearby_Object_WI,Player)==0x58);
static_assert(offsetof(Nearby_Object_WI,Position)==0x78);
static_assert(offsetof(Nearby_Object_WI,Type)==0x298);
static_assert(offsetof(Nearby_Object_WI,Active)==0x2a0);
static_assert(offsetof(Nearby_Object_WI,Spatial)==0x2b8);
static_assert(offsetof(Nearby_Object_WI,Scoring)==0x33b);
static_assert(offsetof(Nearby_Object_WI,Flags0)==0x3a0);
static_assert(offsetof(Nearby_Object_WI,Flags1)==0x3a1);
static_assert(offsetof(Nearby_Object_WI,State)==0x3a7);
static_assert(offsetof(Nearby_Object_WI,Clash)==0x3b4);
struct Nearby_Config_WI { std::uint8_t Pad[0x4e]; std::uint8_t CheckAngles; };
static_assert(offsetof(Nearby_Config_WI,CheckAngles)==0x4e);
struct Nearby_Search_WI { std::uint8_t Pad[0x10]; Nearby_Object_WI* Owner; std::uint8_t Pad18[8]; Nearby_Config_WI* Config; };
static_assert(offsetof(Nearby_Search_WI,Owner)==0x10);
static_assert(offsetof(Nearby_Search_WI,Config)==0x20);
struct Nearby_Link_WI { void* Pad0; void* Embedded; void* Pad10; Nearby_Link_WI* Next; };
static_assert(offsetof(Nearby_Link_WI,Embedded)==8);
static_assert(offsetof(Nearby_Link_WI,Next)==0x18);
struct Nearby_Query_WI { void* Vtable; Nearby_Link_WI* First; };
static_assert(offsetof(Nearby_Query_WI,First)==8);
}
namespace leaf {
void* Choose_Nearby_Target_WI(void* self,void* object,float* best) {
    if(*best==1.0f || !object) return nullptr; // Constants 0x140899780=1, 0x140899788=-1.
    static const auto mode=[] {
        if(!engine::development::Background()) return 0;
        const auto value=engine::development::Environment("EAW_FORK_AIM");
        return value=="search" ? 1 : value=="search-verify" ? 2 : 0;
    }();
    // Nested searches own separate scopes. Nothing outlives this call.
    Search_Aim aim(mode==2);
    auto* search=static_cast<Nearby_Search_WI*>(self);
    auto* query=static_cast<Nearby_Query_WI*>(Get_Record56_SD(search->Owner->Spatial,static_cast<Nearby_Object_WI*>(object)->QueryIndex));
    float radius=Modified_Object_Value_RH(self)*1.1f; // 0x140819b38
    float bounds[6];
    for(int i=0;i<3;++i) { float lo=search->Owner->Position[i]-radius,hi=search->Owner->Position[i]+radius; bounds[i]=(lo+hi)*0.5f; bounds[i+3]=std::fabs(hi-lo)*0.5f; }
    using Profile=engine::simulation::Work_Profile;
    {
        Profile::Span spatial(Profile::Spatial);
        Query_Spatial_Bounds_VW(query,bounds);
    }
    Nearby_Object_WI* selected=nullptr;
    for(auto* node=query->First;node;) {
        if(!node->Embedded) continue; // Original null-embedded path does not advance.
        Profile::Hit(Profile::CandidatesSeen);
        auto* candidate=reinterpret_cast<Nearby_Object_WI*>(static_cast<std::uint8_t*>(node->Embedded)-0x28);
        if(engine::application::space_trace::active) {
            using namespace engine::application::space_trace;
            std::fprintf(stderr,"Fork ion weapon candidate: frame=%u actor=%u target=%u\n",
                         frame,Id(search->Owner),Id(candidate));
        }
        auto consider=[&]() {
            if(!candidate->Active || !candidate->Type->Eligible || candidate->State==1 || (candidate->Flags0&0x40)) return false;
            if(leaf::Timeout_Check_Field_2BC_Entry(candidate) && !search->Owner->Type->AllowSpecial) return false;
            // GameObject slot 2; signature from call sites 0x1403853df/0x1403854a5: rcx object, edx behavior kind.
            using Get=void* (*)(void*,std::uint32_t);
            if((*reinterpret_cast<Get**>(candidate))[2](candidate,0x11)) return false;
            if((search->Owner->Clash==1 || candidate->Clash==1) && !GameObject_Shares_Hero_Clash_OT(search->Owner,candidate)) return false;
            if(Is_In_2b0_C8_List(candidate)) return false;
            if(Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),search->Owner->Player,candidate,1)==1) return false;
            if(search->Config->CheckAngles==1 && !(mode ? Test_Search_Angles(self,candidate->Position,aim)
                                                      : Within_Attachment_Angles_UC(self,candidate->Position))) return false;
            if(candidate->Type->Targetable!=1 || leaf::Object_Category_Mask_Check_X(search->Config,candidate)) return false;
            void* type=GameObject_Get_Effective_Type_OV(candidate);
            float score=1.0f;
            if(search->Owner->Scoring!=-1) {
                void* behavior=(*reinterpret_cast<Get**>(search->Owner))[2](search->Owner,9);
                if(behavior) {
                    // Unknown behavior slot 35, signature from call site 0x1403854b7: rcx behavior, rdx type, xmm0 score.
                    using Score=float (*)(void*,void*);
                    score=(*static_cast<Score**>(behavior))[35](behavior,type);
                }
            }
            if(score==-1.0f) return false;
            float output[4]; std::uint8_t found=0;
            {
                Profile::Span reach(Profile::ReachTest);
                if(mode) Find_Search_Target_Point(self,output,candidate,&found,aim);
                else Find_Reachable_Target_Point_UM(self,output,candidate,&found);
            }
            if(Profile::Enabled()) {
                Profile::Decision(engine::application::space_trace::Id(candidate));
                Profile::Decision(found);
                if(found) for(int i=0;i<3;++i) Profile::Decision(std::bit_cast<unsigned>(output[i]));
            }
            if(found==1 && (score<*best || *best==-1.0f) && !(candidate->Flags1&0x10)) {
                *best=score; selected=candidate; return score==1.0f;
            }
            return false;
        };
        if(consider()) break;
        node=node->Next;
    }
    if(Profile::Enabled()) {
        Profile::Decision(engine::application::space_trace::Id(search->Owner));
        Profile::Decision(engine::application::space_trace::Id(selected));
        Profile::Decision(std::bit_cast<unsigned>(*best));
    }
    return selected;
}
REIMPL_REPLACE(0x140385190,leaf::Choose_Nearby_Target_WI);
}

#include "game/io/file_class.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"

#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
namespace {
struct Movie_Definition_WI { std::uint8_t Pad[0x20]; std::uint32_t Start; std::uint8_t Pad24[4]; game_stl::String Path; std::uint8_t Pad48[0x88]; std::uint8_t Credits,Overlay,Alpha,Pause,Clear; };
static_assert(offsetof(Movie_Definition_WI,Start)==0x20);
static_assert(offsetof(Movie_Definition_WI,Path)==0x28);
static_assert(offsetof(Movie_Definition_WI,Credits)==0xd0);
static_assert(offsetof(Movie_Definition_WI,Overlay)==0xd1);
static_assert(offsetof(Movie_Definition_WI,Alpha)==0xd2);
static_assert(offsetof(Movie_Definition_WI,Pause)==0xd3);
static_assert(offsetof(Movie_Definition_WI,Clear)==0xd4);
struct Movie_Handle_WI { std::uint32_t Width,Height,Frames; std::uint8_t PadC[0x628]; std::uint32_t Start; };
static_assert(offsetof(Movie_Handle_WI,Width)==0);
static_assert(offsetof(Movie_Handle_WI,Height)==4);
static_assert(offsetof(Movie_Handle_WI,Frames)==8);
static_assert(offsetof(Movie_Handle_WI,Start)==0x634);
struct Movie_Rect_WI { void* Vtable; std::uint8_t Pad[0x38]; void* ReferenceVtable; };
static_assert(offsetof(Movie_Rect_WI,ReferenceVtable)==0x40);
void Movie_Reference_WI(void*& destination,void* source) {
    if(destination==source) return;
    // Unknown refcounted resource slots 1/0; signature from call sites
    // 0x14044dbd2/0x14044dbe7 and 0x14044dc23/0x14044dc38: only rcx defined.
    using Ref=void (*)(void*);
    if(destination) (*static_cast<Ref**>(destination))[1](destination);
    destination=source;
    if(source) (*static_cast<Ref**>(source))[0](source);
}
}
namespace leaf {
bool Play_Movie_WI(void*,const char* name,std::uint8_t loop,void (*callback)(),std::uint8_t flag5,std::uint8_t flag6) {
 return engine::video::Play(name,loop,callback,flag5,flag6);
}
REIMPL_REPLACE(0x14044d920,leaf::Play_Movie_WI);
}

namespace engine::ai {
bool Galactic_Player_Callback_666af0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Average_Enemy_Default_WI(p,in,const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66aef0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Average_Matching_Evaluations_WI(p,in,const_cast<double*>(out)))!=0;}
}
