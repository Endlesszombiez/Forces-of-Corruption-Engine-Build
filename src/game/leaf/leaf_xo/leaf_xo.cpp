#include "game/ai/scoring_manager.hpp"
#include "game/application/battle_scoring_trace.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ai/budget_category.hpp"
#include "game/ai/free_store.hpp"
#include "game/camera/ranking_storage.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/audio/animation_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/lua/script/story_plot_wrapper.hpp"
#include "game/lua/script/position_value.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_context.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/anim/clip_loading.hpp"
#include "game/render/instance_parameters.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/render/model_hierarchy.hpp"
#include <cmath>
#include <cfloat>
#include "game/leaf/leaf_nw/leaf_api_nw.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include <cstdlib>
// The original moves unwritten home slots and optional-record values.
// CODEX_READY explicitly requires uninitialized locals for those moves.
#pragma warning(disable:4700 4701)
#include "game/anim/quantized_record.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include <intrin.h>
#include <windows.h>
#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// LuaMemberFunctionWrapper stores a 16-byte MSVC member pointer at +0x28.
// Its final four bytes are padding, intentionally left alone.
struct Member_Pointer_XO { void* Code; std::int32_t Adjustment; std::uint8_t Padding[4]; };
static_assert(sizeof(Member_Pointer_XO)==0x10);
static_assert(offsetof(Member_Pointer_XO,Code)==0);
static_assert(offsetof(Member_Pointer_XO,Adjustment)==8);
struct Lua_Wrapper_XO {
    std::uint8_t Base[0x28]; Member_Pointer_XO Callback; void* Owner; std::uint8_t Bound;
};
static_assert(offsetof(Lua_Wrapper_XO,Callback)==0x28);
static_assert(offsetof(Lua_Wrapper_XO,Owner)==0x38);
static_assert(offsetof(Lua_Wrapper_XO,Bound)==0x40);
void Add_Member_XO(void* self,std::uintptr_t table,std::uintptr_t code,std::uintptr_t name) {
    auto* member=static_cast<Lua_Wrapper_XO*>(game_stl::Game_New(0x48));
    if(member) {
        leaf::Construct_Lua_User_WI(member,0,0);
        reimpl::use_original_vtable(member,table);
        member->Callback.Code=reimpl::at<void>(code);
        member->Callback.Adjustment=0;
        member->Owner=self; member->Bound=0;
    }
    leaf::Set_Named_Reference_TZ(self,reimpl::at<const char>(name),member);
}
struct Position_XO { std::uint8_t Base[0x20]; std::uint32_t Type; std::uint8_t Pad[4]; std::uint32_t X,Y,Z; };
static_assert(offsetof(Position_XO,Type)==0x20);
static_assert(offsetof(Position_XO,X)==0x28);
static_assert(offsetof(Position_XO,Y)==0x2c);
static_assert(offsetof(Position_XO,Z)==0x30);
struct Story_XO { std::uint8_t Base[0x28]; void* Secondary; void* First; void* Last; void* End; };
static_assert(offsetof(Story_XO,Secondary)==0x28);
static_assert(offsetof(Story_XO,First)==0x30);
static_assert(offsetof(Story_XO,Last)==0x38);
static_assert(offsetof(Story_XO,End)==0x40);
struct Append_Record_XO { void* Pointer; std::int32_t Value; std::uint8_t Pad[4]; };
static_assert(sizeof(Append_Record_XO)==0x10);
static_assert(offsetof(Append_Record_XO,Pointer)==0);
static_assert(offsetof(Append_Record_XO,Value)==8);
struct Dynamic_Records_XO { void* Vtable; Append_Record_XO* Data; std::int32_t Count; std::int32_t Capacity; };
static_assert(offsetof(Dynamic_Records_XO,Data)==8);
static_assert(offsetof(Dynamic_Records_XO,Count)==0x10);
static_assert(offsetof(Dynamic_Records_XO,Capacity)==0x14);
struct Visible_Evaluator_XO { std::uint8_t Base[0x88]; Member_Pointer_XO Callback; void* Owner; void* Head; std::uint64_t Count; };
static_assert(offsetof(Visible_Evaluator_XO,Callback)==0x88);
static_assert(offsetof(Visible_Evaluator_XO,Owner)==0x98);
static_assert(offsetof(Visible_Evaluator_XO,Head)==0xa0);
static_assert(offsetof(Visible_Evaluator_XO,Count)==0xa8);
struct Tree_Head_XO { void* Left; void* Parent; void* Right; std::uint16_t Flags; };
static_assert(offsetof(Tree_Head_XO,Left)==0);
static_assert(offsetof(Tree_Head_XO,Parent)==8);
static_assert(offsetof(Tree_Head_XO,Right)==0x10);
static_assert(offsetof(Tree_Head_XO,Flags)==0x18);
struct Evaluator_Manager_XO { std::uint8_t Pad[0x40]; std::uint64_t MapPrefix; void* Head; };
static_assert(offsetof(Evaluator_Manager_XO,MapPrefix)==0x40);
static_assert(offsetof(Evaluator_Manager_XO,Head)==0x48);
struct Integer_Pointer_XO { std::uint32_t Key; void* Pointer; };
static_assert(offsetof(Integer_Pointer_XO,Key)==0);
static_assert(offsetof(Integer_Pointer_XO,Pointer)==8);
struct Speech_Global_XO { std::uint8_t Pad[0xa0]; std::uint8_t Events; };
static_assert(offsetof(Speech_Global_XO,Events)==0xa0);
// alD3dEffectParamInterface / alD3dEffectParam<float,Vector4>, constructor stores.
struct Effect_Param_XO { void* Vtable; void* Handle; std::uint32_t Hash; std::uint8_t Pad[4]; float Value[4]; };
static_assert(offsetof(Effect_Param_XO,Handle)==8);
static_assert(offsetof(Effect_Param_XO,Hash)==0x10);
static_assert(offsetof(Effect_Param_XO,Value)==0x18);
struct Effect_Interface_XO { std::uint8_t Pad[0x68]; void* Effect; };
static_assert(offsetof(Effect_Interface_XO,Effect)==0x68);
struct Effect_Owner_XO { std::uint8_t Pad[0x30]; Effect_Interface_XO* Interface; game_stl::Vector<void*> Parameters; };
static_assert(offsetof(Effect_Owner_XO,Interface)==0x30);
static_assert(offsetof(Effect_Owner_XO,Parameters)==0x38);

} // namespace
namespace leaf {
// 1405114f0 uses native assembly preserving its original caller-home DWORD.
std::uint64_t Notify_Speech_Done_XO(game_stl::String* name) {
    Debug_Printf("STORY MODE - Speech finished callback for speech %s\012",name->c_str());
    auto* manager=*engine::modes::Manager_Field<Speech_Global_XO*,0x38>();
    if(!manager) return 0;
    return reimpl::original<std::uint64_t (*)(void*,const char*)>(0x14032f270)(&manager->Events,name->c_str());
}
REIMPL_REPLACE(0x14032e230,leaf::Notify_Speech_Done_XO);

void Register_Visible_Evaluator_XO(void* self) {
    engine::ai::Publish_New_Child_Evaluator(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e80>(),engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::Visible,0x14064dc50,0));
}
REIMPL_REPLACE(0x14064dc60,leaf::Register_Visible_Evaluator_XO);
void* New_Position_Wrapper_XO(std::uint32_t type) {
    return engine::lua::New_Position_Value(type);
}
REIMPL_REPLACE(0x14060ebd0,leaf::New_Position_Wrapper_XO);
void* Construct_Story_Plot_Wrapper_XO(void* self) {
    return engine::lua::Construct_Story_Plot_Value(self);
}
REIMPL_REPLACE(0x140724120,leaf::Construct_Story_Plot_Wrapper_XO);


} // namespace leaf

namespace {
// Hash map layout from the constructors below: flag/load factor, list,
// bucket vector, bucket mask and bucket count.
struct Hash_XO {
    std::uint8_t Flag; std::uint8_t Padding[3]; float Load;
    game_stl::List List; game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Mask; std::uint64_t Max;
};
static_assert(sizeof(Hash_XO)==0x40);
static_assert(offsetof(Hash_XO,Flag)==0);
static_assert(offsetof(Hash_XO,Load)==4);
static_assert(offsetof(Hash_XO,List)==8);
static_assert(offsetof(Hash_XO,Buckets)==0x18);
static_assert(offsetof(Hash_XO,Mask)==0x30);
static_assert(offsetof(Hash_XO,Max)==0x38);
void Construct_Hash_XO(Hash_XO* map,std::uint64_t node_size,float load) {
    map->Flag=0; map->Load=0.0f; map->List.Head=nullptr; map->List.Size=0;
    auto* node=static_cast<game_stl::ListNode*>(game_stl::Game_New(node_size));
    node->Next=node; node->Prev=node; map->List.Head=node;
    map->Buckets.First=nullptr; map->Buckets.Last=nullptr; map->Buckets.End=nullptr;
    map->Mask=7; map->Max=8; map->Load=load;
    leaf::Assign_Qword_Storage_KO(&map->Buckets,16,reinterpret_cast<std::uint64_t>(map->List.Head));
}
// AIFreeStoreClass (RTTI 0x140878f80); constructor 0x1404d22b0 stores.
struct Free_Store_XO {
    std::uint8_t Base[0x28]; void* Secondary; void* Unknown30; void* Owner;
    Hash_XO* Index; std::uint8_t Flag; std::uint8_t Pad49[7];
    void* Field50; void* Field58; void* Field60; void* Field68;
    void* Field70; void* Field78; game_stl::Vector<void*> Objects;
    void* Field98; Hash_XO FirstMap; Hash_XO SecondMap; game_stl::Vector<void*> Tail;
};
static_assert(offsetof(Free_Store_XO,Secondary)==0x28);
static_assert(offsetof(Free_Store_XO,Unknown30)==0x30);
static_assert(offsetof(Free_Store_XO,Owner)==0x38);
static_assert(offsetof(Free_Store_XO,Index)==0x40);
static_assert(offsetof(Free_Store_XO,Flag)==0x48);
static_assert(offsetof(Free_Store_XO,Field50)==0x50);
static_assert(offsetof(Free_Store_XO,Field58)==0x58);
static_assert(offsetof(Free_Store_XO,Field60)==0x60);
static_assert(offsetof(Free_Store_XO,Field68)==0x68);
static_assert(offsetof(Free_Store_XO,Field70)==0x70);
static_assert(offsetof(Free_Store_XO,Field78)==0x78);
static_assert(offsetof(Free_Store_XO,Objects)==0x80);
// Extra qword +0x98 precedes the two hash maps.
}

namespace {
static_assert(offsetof(Free_Store_XO,Field98)==0x98);
static_assert(offsetof(Free_Store_XO,FirstMap)==0xa0);
static_assert(offsetof(Free_Store_XO,SecondMap)==0xe0);
static_assert(offsetof(Free_Store_XO,Tail)==0x120);
// Map node and insertion location from 0x14006bae0.
struct Key_Node_XO {
    Key_Node_XO* Left; Key_Node_XO* Parent; Key_Node_XO* Right;
    std::uint16_t Flags; std::uint8_t Pad[6]; std::uint64_t Key; std::uint32_t Value;
};
static_assert(offsetof(Key_Node_XO,Left)==0);
static_assert(offsetof(Key_Node_XO,Parent)==8);
static_assert(offsetof(Key_Node_XO,Right)==0x10);
static_assert(offsetof(Key_Node_XO,Flags)==0x18);
static_assert(offsetof(Key_Node_XO,Key)==0x20);
static_assert(offsetof(Key_Node_XO,Value)==0x28);
static_assert(sizeof(Key_Node_XO)==0x30);
struct Key_Owner_XO { void* Vtable; void* Unknown8; Key_Node_XO* Head; std::uint64_t Count; std::uint64_t Current; };
static_assert(offsetof(Key_Owner_XO,Head)==0x10);
static_assert(offsetof(Key_Owner_XO,Count)==0x18);
static_assert(offsetof(Key_Owner_XO,Current)==0x20);
struct Tree_Position_XO { Key_Node_XO* Parent; std::uint32_t Left; std::uint8_t Pad[4]; };
static_assert(offsetof(Tree_Position_XO,Parent)==0);
static_assert(offsetof(Tree_Position_XO,Left)==8);
struct Int_Word_XO { std::uint32_t Value; std::uint16_t Flag; std::uint8_t Pad[2]; };
static_assert(offsetof(Int_Word_XO,Value)==0);
static_assert(offsetof(Int_Word_XO,Flag)==4);
struct Budget_XO {
    std::uint8_t Pad[0x28]; Hash_XO Categories; std::uint32_t Field68;
    std::uint8_t Pad6c[4]; std::uint32_t Field70; std::uint8_t Flag74;
    std::uint8_t Pad75[0xb]; std::uint32_t Field80; std::uint8_t Flag84;
    std::uint8_t Pad85[3]; std::uint32_t Field88; std::uint32_t Field8c;
};
static_assert(offsetof(Budget_XO,Categories)==0x28);
static_assert(offsetof(Budget_XO,Field68)==0x68);
static_assert(offsetof(Budget_XO,Field70)==0x70);
static_assert(offsetof(Budget_XO,Flag74)==0x74);
static_assert(offsetof(Budget_XO,Field80)==0x80);
static_assert(offsetof(Budget_XO,Flag84)==0x84);
static_assert(offsetof(Budget_XO,Field88)==0x88);
static_assert(offsetof(Budget_XO,Field8c)==0x8c);
struct Budget_Category_XO { std::uint8_t Base[0x28]; std::uint32_t Key; std::uint8_t Pad2c[0x3c]; game_stl::Vector<void*> Values; };
static_assert(offsetof(Budget_Category_XO,Key)==0x28);
static_assert(offsetof(Budget_Category_XO,Values)==0x68);
struct Budget_Node_XO { std::uint8_t Pad[0x18]; Budget_Category_XO* Value; };
static_assert(offsetof(Budget_Node_XO,Value)==0x18);
}
namespace leaf {
void* Construct_AI_Free_Store_XO(void* self,void* owner,std::uint8_t flag) {
    return engine::ai::Construct_Free_Store(self,owner,flag);
}
REIMPL_REPLACE(0x1404d22b0,leaf::Construct_AI_Free_Store_XO);
void Ensure_Key_And_Notify_XO(void* self,std::uint64_t key) {
    static_cast<engine::steam::Steam_Socket*>(self)->Ensure_Peer(key);
}
REIMPL_REPLACE(0x14006bae0,leaf::Ensure_Key_And_Notify_XO);
std::uint32_t Load_Budget_Categories_XO(void* self,ChunkReaderClass* reader) {
    auto* budget=static_cast<Budget_XO*>(self);
    std::uint32_t success=reader->Open_Chunk()?1u:0u;
    std::uint64_t key; // Shared stack home: optional id 1/16 writes it, no zero fill otherwise.
    while(reader->Open_Micro_Chunk()) {
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 1:
            key=0; success&=reader->Read(&key,8,nullptr)?1u:0u;
            foundation::register_saved_identity(key,reinterpret_cast<std::uint64_t>(self)); break;
        case 3: reader->Read(&budget->Field68,4,nullptr); break;
        case 6: reader->Read(&budget->Field70,4,nullptr); break;
        case 7: reader->Read(&budget->Flag74,1,nullptr); break;
        case 8: reader->Read(&budget->Field80,4,nullptr); break;
        case 10: reader->Read(&budget->Field88,4,nullptr); break;
        case 11: reader->Read(&budget->Field8c,4,nullptr); break;
        case 12: reader->Read(&budget->Flag84,1,nullptr); break;
        default: success=0; break;
        }
        reader->Close_Micro_Chunk();
    }
    reader->Close_Chunk(); reader->Open_Chunk();
    while(reader->Open_Chunk()) {
        if(reader->Cur_Chunk_Id()!=14) success=0;
        reader->Open_Chunk(); if(reader->Cur_Chunk_Id()!=15) success=0;
        while(reader->Open_Micro_Chunk()) {
            if(reader->Cur_Micro_Chunk_Id()==16) reader->Read(&key,4,nullptr);
            else success=0;
            reader->Close_Micro_Chunk();
        }
        reader->Close_Chunk();
        auto* category=static_cast<Budget_Category_XO*>(game_stl::Game_New(0x80));
        if(category) {
            Construct_AIDiagnostics_Object21(category);
            engine::ai::Install_Budget_Category_Table(category);
            category->Values.First=nullptr; category->Values.Last=nullptr; category->Values.End=nullptr;
        }
        std::uint8_t output1[16],output2[16],output3[16];
        auto* node=*static_cast<Budget_Node_XO**>(Insert_Integer_Pointer_QL(&budget->Categories,output1,reinterpret_cast<std::uint32_t*>(&key)));
        node->Value=category;
        node=*static_cast<Budget_Node_XO**>(Insert_Integer_Pointer_QL(&budget->Categories,output2,reinterpret_cast<std::uint32_t*>(&key)));
        node->Value->Key=static_cast<std::uint32_t>(key);
        node=*static_cast<Budget_Node_XO**>(Insert_Integer_Pointer_QL(&budget->Categories,output3,reinterpret_cast<std::uint32_t*>(&key)));
        Load_AI_Budget_TV(node->Value,reader);
        reader->Close_Chunk();
    }
    reader->Close_Chunk(); return success;
}
REIMPL_REPLACE(0x140613bb0,leaf::Load_Budget_Categories_XO);
}

namespace {
void Enter_Static_XO(std::uintptr_t guard,std::uintptr_t cleanup) {
    auto** blocks=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
    auto* epoch=reinterpret_cast<std::int32_t*>(blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]+0xd4);
    if(*reimpl::at<std::int32_t>(guard)>*epoch) {
        reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
        if(*reimpl::at<std::int32_t>(guard)==-1) {
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(cleanup));
            reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));
        }
    }
}
// GameEntryStruct (0x108); original constructor builds the six strings only.
struct Game_Entry_XO {
    game_stl::WString Text0,Text20,Text40;
    std::int64_t Id; std::uint64_t Identity; std::uint32_t Field70; std::uint8_t Pad74[4];
    game_stl::WString Text78,Text98;
    std::uint32_t Values[7]; std::uint8_t PadD4[4]; game_stl::WString TextD8;
    std::uint32_t FieldF8,FieldFc; std::uint8_t Flag100,Flag101; std::uint8_t Padding[6];
};
static_assert(sizeof(Game_Entry_XO)==0x108);
static_assert(offsetof(Game_Entry_XO,Text0)==0);
static_assert(offsetof(Game_Entry_XO,Text20)==0x20);
static_assert(offsetof(Game_Entry_XO,Text40)==0x40);
static_assert(offsetof(Game_Entry_XO,Id)==0x60);
static_assert(offsetof(Game_Entry_XO,Identity)==0x68);
static_assert(offsetof(Game_Entry_XO,Field70)==0x70);
static_assert(offsetof(Game_Entry_XO,Text78)==0x78);
static_assert(offsetof(Game_Entry_XO,Text98)==0x98);
static_assert(offsetof(Game_Entry_XO,Values)==0xb8);
static_assert(offsetof(Game_Entry_XO,TextD8)==0xd8);
static_assert(offsetof(Game_Entry_XO,FieldF8)==0xf8);
static_assert(offsetof(Game_Entry_XO,FieldFc)==0xfc);
static_assert(offsetof(Game_Entry_XO,Flag100)==0x100);
static_assert(offsetof(Game_Entry_XO,Flag101)==0x101);
struct Source_Entry_XO {
    std::uint64_t Identity; std::uint8_t Pad8[8]; game_stl::String Text10,Text30,Text50,Text70,Text90;
    std::uint32_t FieldB0,FieldB4,FieldB8; std::uint8_t PadBc[4]; std::uint32_t FieldC0,FieldC4;
    std::uint8_t PadC8[4]; std::uint8_t Flag; std::uint8_t PadCd[3];
};
static_assert(sizeof(Source_Entry_XO)==0xd0);
static_assert(offsetof(Source_Entry_XO,Identity)==0);
static_assert(offsetof(Source_Entry_XO,Text10)==0x10);
static_assert(offsetof(Source_Entry_XO,Text30)==0x30);
static_assert(offsetof(Source_Entry_XO,Text50)==0x50);
static_assert(offsetof(Source_Entry_XO,Text70)==0x70);
static_assert(offsetof(Source_Entry_XO,Text90)==0x90);
static_assert(offsetof(Source_Entry_XO,FieldB0)==0xb0);
static_assert(offsetof(Source_Entry_XO,FieldB4)==0xb4);
static_assert(offsetof(Source_Entry_XO,FieldB8)==0xb8);
static_assert(offsetof(Source_Entry_XO,FieldC0)==0xc0);
static_assert(offsetof(Source_Entry_XO,FieldC4)==0xc4);
static_assert(offsetof(Source_Entry_XO,Flag)==0xcc);
struct Published_Item_XO { game_stl::String Path,Name; std::uint64_t Id; std::uint32_t Result; std::uint8_t Pad4c[4]; std::uint64_t Handle; std::uint8_t Pad58[8]; };
static_assert(sizeof(Published_Item_XO)==0x60);
static_assert(offsetof(Published_Item_XO,Path)==0);
static_assert(offsetof(Published_Item_XO,Id)==0x40);
static_assert(offsetof(Published_Item_XO,Result)==0x48);
static_assert(offsetof(Published_Item_XO,Handle)==0x50);
struct Lobby_XO {
    std::uint8_t Pad[0x310]; game_stl::Vector<Source_Entry_XO> Entries;
    game_stl::Vector<Published_Item_XO> Items; std::uint8_t Pad340[8]; std::uint8_t Dirty;
};
static_assert(offsetof(Lobby_XO,Entries)==0x310);
static_assert(offsetof(Lobby_XO,Items)==0x328);
static_assert(offsetof(Lobby_XO,Dirty)==0x348);
struct Dynamic_Entry_XO { void* Vtable; Game_Entry_XO* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Dynamic_Entry_XO,Data)==8);
static_assert(offsetof(Dynamic_Entry_XO,Count)==0x10);
static_assert(offsetof(Dynamic_Entry_XO,Capacity)==0x14);
void Empty_Wide_XO(game_stl::WString* text) {text->Pointer=nullptr; text->Size=0; text->Capacity=7;}
void Convert_Move_Wide_XO(game_stl::WString* destination,const game_stl::String* source) {
    game_stl::WString temporary;
    auto* result=static_cast<game_stl::WString*>(leaf::Construct_Wide_From_UTF8_BP(&temporary,reinterpret_cast<const std::string*>(source)));
    if(destination!=result) {*destination=*result; result->Size=0; result->Capacity=7; result->Buffer[0]=0;}
    game_stl::Tidy(&temporary);
}
struct Steam_Context_XO { std::uint8_t Padding[0x70]; void* Workshop; };
static_assert(offsetof(Steam_Context_XO,Workshop)==0x70);
}
namespace leaf {
void* Build_Changed_Game_Entries_XO(void* self) {
    Enter_Static_XO(0x140a61bc8,0x1407e7a50);
    auto* global=reimpl::at<Dynamic_Entry_XO>(0x140a10f40);
    if(global->Data) {
        if((global->Capacity&0x80000000)==0) Destroy_GameEntry_Vector(global->Data,3);
        else {
            auto heap=(*reimpl::at<HANDLE (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<BOOL (*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,global->Data);
        }
        global->Capacity&=0x80000000; global->Data=nullptr; global->Count=0;
    }
    auto* lobby=static_cast<Lobby_XO*>(self);
    for(auto* source=lobby->Entries.First;source!=lobby->Entries.Last;++source) {
        if(source->FieldC0==source->FieldC4) continue;
        Game_Entry_XO entry;
        entry.Identity=source->Identity; entry.Id=static_cast<std::int32_t>(source->Identity);
        entry.Values[0]=source->FieldB4;
        Empty_Wide_XO(&entry.Text0); Empty_Wide_XO(&entry.Text20); Empty_Wide_XO(&entry.Text40);
        Empty_Wide_XO(&entry.Text78); Empty_Wide_XO(&entry.Text98); Empty_Wide_XO(&entry.TextD8);
        Convert_Move_Wide_XO(&entry.Text98,&source->Text90);
        Convert_Move_Wide_XO(&entry.Text0,&source->Text10);
        Convert_Move_Wide_XO(&entry.Text20,&source->Text30);
        Convert_Move_Wide_XO(&entry.Text40,&source->Text50);
        Convert_Move_Wide_XO(&entry.Text78,&source->Text70);
        entry.Values[2]=source->FieldB0; entry.Flag101=source->FieldB4!=0;
        entry.Values[3]=source->FieldB8; entry.Values[5]=source->FieldC0;
        entry.Flag100=source->Flag; entry.Values[4]=source->FieldC4; entry.Values[1]=0;
        const auto capacity=static_cast<std::int32_t>(global->Capacity*2)>>1;
        if(global->Count>=capacity) Resize_Game_Entries_NO(global,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
        const auto index=global->Count++;
        Assign_Wide_Record_CB(global->Data+index,&entry);
        game_stl::Tidy(&entry.TextD8); game_stl::Tidy(&entry.Text98); game_stl::Tidy(&entry.Text78);
        game_stl::Tidy(&entry.Text40); game_stl::Tidy(&entry.Text20); game_stl::Tidy(&entry.Text0);
    }
    lobby->Dirty=0; return global;
}
REIMPL_REPLACE(0x1400700a0,leaf::Build_Changed_Game_Entries_XO);
// Entry body and registration moved to game/platform native module.
}

namespace {
struct Velocity_XO { std::uint8_t Pad[0xc]; float Velocity[3]; };
static_assert(offsetof(Velocity_XO,Velocity)==0xc);
}

namespace leaf {
bool Load_Quantized_Animation_XO(void* self,ChunkReaderClass* reader,const game_stl::String* name) {return engine::animation::Load_Quantized_Clip_Entry(self,reader,name);}
}

namespace {
struct Dynamic_Enum_XO { void* Vtable; Hash_XO Values; Hash_XO Names; std::uint64_t Maximum; };
static_assert(offsetof(Dynamic_Enum_XO,Values)==8);
static_assert(offsetof(Dynamic_Enum_XO,Names)==0x48);
static_assert(offsetof(Dynamic_Enum_XO,Maximum)==0x88);
static_assert(sizeof(Dynamic_Enum_XO)==0x90);
struct Xml_Cursor_XO { void* Selected; void* Root; game_stl::String Filename; void* Buffer; void* Cursor; void* End; std::uint32_t Line,Column; std::uint8_t Flag; };
static_assert(offsetof(Xml_Cursor_XO,Selected)==0);
static_assert(offsetof(Xml_Cursor_XO,Root)==8);
static_assert(offsetof(Xml_Cursor_XO,Filename)==0x10);
static_assert(offsetof(Xml_Cursor_XO,Buffer)==0x30);
static_assert(offsetof(Xml_Cursor_XO,Cursor)==0x38);
static_assert(offsetof(Xml_Cursor_XO,End)==0x40);
static_assert(offsetof(Xml_Cursor_XO,Line)==0x48);
static_assert(offsetof(Xml_Cursor_XO,Column)==0x4c);
static_assert(offsetof(Xml_Cursor_XO,Flag)==0x50);
struct Hash_Position_XO { void* First; void* Node; };
static_assert(offsetof(Hash_Position_XO,Node)==8);
struct Integer_String_XO { std::uint32_t Value; std::uint8_t Pad[4]; game_stl::String Name; };
static_assert(offsetof(Integer_String_XO,Value)==0);
static_assert(offsetof(Integer_String_XO,Name)==8);
struct String_Integer_XO { game_stl::String Name; std::uint32_t Value; };
static_assert(offsetof(String_Integer_XO,Name)==0);
static_assert(offsetof(String_Integer_XO,Value)==0x20);
struct Integer_Hash_Node_XO { Integer_Hash_Node_XO* Next; Integer_Hash_Node_XO* Prev; std::int32_t Value; };
static_assert(offsetof(Integer_Hash_Node_XO,Prev)==8);
static_assert(offsetof(Integer_Hash_Node_XO,Value)==0x10);
void Delete_Enum_XO(void* value) {
    // signature from call sites 0x14046bc48 / 0x14046bf7a: slot 0,
    // rcx=value, edx=1 (scalar deleting destructor).
    using Delete=void* (*)(void*,std::uint32_t);
    (*static_cast<Delete**>(value))[0](value,1);
}
}
namespace leaf {
void* Load_Dynamic_Goal_Enum_XO(const void* prefix,const game_stl::String* name) {return foundation::Load_UInt_Enum(static_cast<const game_stl::String*>(prefix),static_cast<const game_stl::String*>(name));}
REIMPL_REPLACE(0x14046b950,leaf::Load_Dynamic_Goal_Enum_XO);
}

namespace {
struct Sound_Record_XO { std::uint32_t Kind; float Weight; std::uint32_t Unwritten; std::uint8_t Pad[4]; game_stl::String Name; std::uint64_t Sound; };
static_assert(sizeof(Sound_Record_XO)==0x38);
static_assert(offsetof(Sound_Record_XO,Kind)==0);
static_assert(offsetof(Sound_Record_XO,Weight)==4);
static_assert(offsetof(Sound_Record_XO,Unwritten)==8);
static_assert(offsetof(Sound_Record_XO,Name)==0x10);
static_assert(offsetof(Sound_Record_XO,Sound)==0x30);
struct Sound_Node_XO {
    Sound_Node_XO* Left;Sound_Node_XO* Parent;Sound_Node_XO* Right;
    std::uint16_t Flags;std::uint8_t Pad[6];std::uint32_t Key;std::uint8_t Pad24[4];game_stl::Vector<Sound_Record_XO> Records;
};
static_assert(offsetof(Sound_Node_XO,Left)==0);
static_assert(offsetof(Sound_Node_XO,Parent)==8);
static_assert(offsetof(Sound_Node_XO,Right)==0x10);
static_assert(offsetof(Sound_Node_XO,Flags)==0x18);
static_assert(offsetof(Sound_Node_XO,Key)==0x20);
static_assert(offsetof(Sound_Node_XO,Records)==0x28);
static_assert(sizeof(Sound_Node_XO)==0x40);
struct Sound_Mapper_XO { std::uint8_t Loaded;std::uint8_t Pad[7];game_stl::String Filename;std::uint64_t Timestamp;Sound_Node_XO* Head;std::uint64_t Count; };
static_assert(offsetof(Sound_Mapper_XO,Loaded)==0);
static_assert(offsetof(Sound_Mapper_XO,Filename)==8);
static_assert(offsetof(Sound_Mapper_XO,Timestamp)==0x28);
static_assert(offsetof(Sound_Mapper_XO,Head)==0x30);
static_assert(offsetof(Sound_Mapper_XO,Count)==0x38);
}
namespace leaf {
bool Load_Animation_Sounds_XO(void* self,const game_stl::String* filename,std::uint8_t incremental) {
    return audio::Load_Animation_Database(*static_cast<audio::Animation_Mapper*>(self),*filename,incremental);
}
REIMPL_REPLACE(0x1404770a0,leaf::Load_Animation_Sounds_XO);
}

namespace {
struct Lua_Type_XO { void* Name;Lua_Type_XO* Base; };
static_assert(offsetof(Lua_Type_XO,Base)==8);
struct Lua_Map_Node_XO {
    Lua_Map_Node_XO* Left;Lua_Map_Node_XO* Parent;Lua_Map_Node_XO* Right;
    std::uint8_t Color,Nil;std::uint8_t Pad[6];void* Key;void* Value;
};
static_assert(offsetof(Lua_Map_Node_XO,Left)==0);
static_assert(offsetof(Lua_Map_Node_XO,Parent)==8);
static_assert(offsetof(Lua_Map_Node_XO,Right)==0x10);
static_assert(offsetof(Lua_Map_Node_XO,Nil)==0x19);
static_assert(offsetof(Lua_Map_Node_XO,Key)==0x20);
static_assert(offsetof(Lua_Map_Node_XO,Value)==0x28);
struct Lua_Table_XO { void* Vtable;std::uint32_t References;std::uint8_t Pad[4];Lua_Map_Node_XO* Head;std::uint64_t Size; };
static_assert(offsetof(Lua_Table_XO,References)==8);
static_assert(offsetof(Lua_Table_XO,Head)==0x10);
struct Lua_Number_XO { void* Vtable;std::uint32_t References;std::uint8_t Pad[4];double Value; };
static_assert(offsetof(Lua_Number_XO,References)==8);
static_assert(offsetof(Lua_Number_XO,Value)==0x10);
struct Lua_String_XO { void* Vtable;std::uint32_t References;std::uint8_t Pad[4];game_stl::String Value; };
static_assert(offsetof(Lua_String_XO,References)==8);
static_assert(offsetof(Lua_String_XO,Value)==0x10);
struct Scoring_Manager_XO { std::uint8_t Pad[0x10];void* Script; };
static_assert(offsetof(Scoring_Manager_XO,Script)==0x10);
// LuaVar slot 0 Add_Ref, slot 1 Release. Signatures from call sites
// 0x140485c8c / 0x140485d28 and counterparts: only rcx defined.
// LuaValue/ LuaVar slots 0 and 1; signatures from call sites 0x140485c8c
// and 0x140485d1f: only rcx=retained value is defined; return ignored.
void Lua_Add_Ref_XO(void* value) {using Fn=void (*)(void*);(*static_cast<Fn**>(value))[0](value);}
void Lua_Release_XO(void* value) {using Fn=void (*)(void*);(*static_cast<Fn**>(value))[1](value);}
bool Lua_Is_XO(void* value,std::uintptr_t type) {
    if(!value) return false;
    // signature from call sites 0x140485c60,0x140485db3,0x140485e45:
    // rcx=value; slot 4 returns Lua type chain in rax.
    using Fn=Lua_Type_XO* (*)(void*);
    for(auto* descriptor=(*static_cast<Fn**>(value))[4](value);descriptor;descriptor=descriptor->Base)
        if(engine::lua::Type_Matches(descriptor,type)) return true;
    return false;
}
void* Lua_Cast_Retained_XO(void* value,std::uintptr_t type) {
    if(!Lua_Is_XO(value,type)) return nullptr;
    Lua_Add_Ref_XO(value);return value;
}
Lua_Map_Node_XO* Next_Lua_Node_XO(Lua_Map_Node_XO* node) {
    if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil) node=node->Left;return node;}
    auto* parent=node->Parent;
    while(!parent->Nil&&node==parent->Right) {node=parent;parent=parent->Parent;}
    return parent;
}
}
namespace leaf {
void* Get_Tactical_Killed_List_XO(void* self) {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    auto kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(mode) {
        // signature from call site 0x140485b7f: rcx=mode; eax mode kind.
        using Kind=std::int32_t (*)(void*);kind=(*static_cast<Kind**>(mode))[28](mode);
    }
    const char* name=kind?"TacticalKillStatsTable":"TacticalTeamKillStatsTable";
    const bool trace=engine::development::Trace_Battle_Scoring();
    if(trace) std::fprintf(stderr,"Fork scoring table: mode=%d name=%s\n",kind,name);
    struct Killed_Record_Storage {
        game_stl::Vector<Append_Record_XO> Records{};
        ~Killed_Record_Storage(){game_stl::Free_Storage(&Records);}
    };
    static Killed_Record_Storage storage;
    auto* result=&storage.Records;
    if(result->Last!=result->First) result->Last=result->First;
    auto* manager=static_cast<Scoring_Manager_XO*>(self);
    if(!engine::ai::Scoring_Script_State(self)) return result;
    reimpl::original<void (*)(std::uint32_t,const char*,...)>(0x14027d370)(8,"%s -- \n","TheGameScoringManagerClass::Get_Tactical_Killed_List");
    void* root=Forward_Object58_Flag_Entry(manager->Script,const_cast<char*>(name),1);
    if(!Lua_Is_XO(root,0x140a157e0)) return result;
    Lua_Add_Ref_XO(root);
    auto* number=static_cast<Lua_Number_XO*>(game_stl::Game_New(0x18));
    if(number) {number->References=0;engine::lua::Initialize_Number_Header(number);number->Value=2.0;Lua_Add_Ref_XO(number);}
    void* key=number;
    auto* root_table=static_cast<Lua_Table_XO*>(root);
    void* lookup=*static_cast<void**>(Lua_Map_Subscript_WI(&root_table->Head,&key));
    auto* scores=static_cast<Lua_Table_XO*>(Lua_Cast_Retained_XO(lookup,0x140a157e0));
    if(!scores) {if(key) Lua_Release_XO(key);Lua_Release_XO(root);return result;}
    for(auto* outer=scores->Head->Left;outer!=scores->Head;outer=Next_Lua_Node_XO(outer)) {
        auto* player=static_cast<Lua_Number_XO*>(Lua_Cast_Retained_XO(outer->Key,0x140a157c0));
        if(!player) continue;
        const auto player_id=_mm_cvttsd_si32(_mm_set_sd(player->Value));
        auto* table=static_cast<Lua_Table_XO*>(Lua_Cast_Retained_XO(outer->Value,0x140a157e0));
        for(auto* inner=table->Head->Left;inner!=table->Head;inner=Next_Lua_Node_XO(inner)) {
            if(!Lua_Is_XO(inner->Key,0x140a44270)) continue;
            auto* detail=static_cast<Lua_Table_XO*>(Lua_Cast_Retained_XO(inner->Value,0x140a157e0));
            auto* new_key=static_cast<Lua_String_XO*>(game_stl::Game_New(0x30));
            if(new_key) {
                engine::lua::Initialize_String_Header(new_key);new_key->References=0;
                game_stl::String text;text.Size=5;text.Capacity=15;std::memcpy(text.Buffer,"kills",6);
                Copy_String_Construct(&new_key->Value,&text);game_stl::Tidy(&text);
            }
            if(key!=new_key) {if(key) Lua_Release_XO(key);key=new_key;if(key) Lua_Add_Ref_XO(key);}
            lookup=*static_cast<void**>(Lua_Map_Subscript_WI(&detail->Head,&key));
            auto* kills=static_cast<Lua_Number_XO*>(Lua_Cast_Retained_XO(lookup,0x140a157c0));
            if(kills) {
                if(trace) std::fprintf(stderr,"Fork scoring deaths: owner=%d count=%.17g type=%s\n",player_id,kills->Value,
                    engine::development::Scoring_Type_Name(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(inner->Key))));
                for(std::int32_t i=0;i<_mm_cvttsd_si32(_mm_set_sd(kills->Value));++i) {
                    Append_Record_XO record;
                    record.Pointer=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(inner->Key));
                    record.Value=player_id;
                    if(result->Last==result->End) Insert_Words16_SW(result,result->Last,&record);
                    else {result->Last->Pointer=record.Pointer;result->Last->Value=record.Value;++result->Last;}
                }
                Lua_Release_XO(kills);
            }
            if(detail) Lua_Release_XO(detail);
        }
        Lua_Release_XO(table);Lua_Release_XO(player);
    }
    Lua_Release_XO(scores);if(key) Lua_Release_XO(key);Lua_Release_XO(root);return result;
}
REIMPL_REPLACE(0x140485b50,leaf::Get_Tactical_Killed_List_XO);
}

namespace {
struct Schedule_Record_XO {
    std::uint16_t State;std::uint8_t Pad2[2];std::int32_t Due,Delay,UnwrittenC,Start;
    std::uint8_t Pad14[4];void* Type;std::uint8_t Flag20;std::uint8_t Pad21[3];
    std::uint32_t Unknown24,Unknown28,Unknown2c;float X,Y,Z;std::uint32_t Unknown3c;
    std::uint8_t Flag40;std::uint8_t Pad41[7];
};
static_assert(sizeof(Schedule_Record_XO)==0x48);
static_assert(offsetof(Schedule_Record_XO,State)==0);
static_assert(offsetof(Schedule_Record_XO,Due)==4);
static_assert(offsetof(Schedule_Record_XO,Delay)==8);
static_assert(offsetof(Schedule_Record_XO,UnwrittenC)==0xc);
static_assert(offsetof(Schedule_Record_XO,Start)==0x10);
static_assert(offsetof(Schedule_Record_XO,Type)==0x18);
static_assert(offsetof(Schedule_Record_XO,Flag20)==0x20);
static_assert(offsetof(Schedule_Record_XO,Unknown24)==0x24);
static_assert(offsetof(Schedule_Record_XO,Unknown28)==0x28);
static_assert(offsetof(Schedule_Record_XO,Unknown2c)==0x2c);
static_assert(offsetof(Schedule_Record_XO,X)==0x30);
static_assert(offsetof(Schedule_Record_XO,Y)==0x34);
static_assert(offsetof(Schedule_Record_XO,Z)==0x38);
static_assert(offsetof(Schedule_Record_XO,Unknown3c)==0x3c);
static_assert(offsetof(Schedule_Record_XO,Flag40)==0x40);
struct Dynamic_Schedule_XO {void* Vtable;Schedule_Record_XO* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Dynamic_Schedule_XO,Data)==8);
static_assert(offsetof(Dynamic_Schedule_XO,Count)==0x10);
static_assert(offsetof(Dynamic_Schedule_XO,Capacity)==0x14);
struct Schedule_XO {std::uint8_t Active;std::uint8_t Pad1[7];void* Mode;std::int32_t Time;std::uint8_t Pad14[4];Dynamic_Schedule_XO Records;std::uint8_t Pad30[0x20];std::uint32_t Flags;};
static_assert(offsetof(Schedule_XO,Active)==0);
static_assert(offsetof(Schedule_XO,Mode)==8);
static_assert(offsetof(Schedule_XO,Time)==0x10);
static_assert(offsetof(Schedule_XO,Records)==0x18);
static_assert(offsetof(Schedule_XO,Flags)==0x50);
struct Player_Type_XO {
    std::uint8_t Pad[0x20a8];std::uint8_t Enabled;
    std::uint8_t Pad20a9[0x6cf];void** Types;std::int32_t Count;
};
static_assert(offsetof(Player_Type_XO,Enabled)==0x20a8);
static_assert(offsetof(Player_Type_XO,Types)==0x2778);
static_assert(offsetof(Player_Type_XO,Count)==0x2780);
struct Player_XO {std::uint8_t Pad[0x68];Player_Type_XO* Type;};
static_assert(offsetof(Player_XO,Type)==0x68);
struct Schedule_Mode_XO {std::uint8_t Pad[0x10];std::int32_t Time;void* Owner;};
static_assert(offsetof(Schedule_Mode_XO,Time)==0x10);
static_assert(offsetof(Schedule_Mode_XO,Owner)==0x18);
struct Object_Player_XO {std::uint8_t Pad[0x58];std::int32_t Player;std::uint8_t Pad5c[0x23c];void* Type;};
static_assert(offsetof(Object_Player_XO,Player)==0x58);
static_assert(offsetof(Object_Player_XO,Type)==0x298);
struct Pair_XO {std::uint32_t First;std::int32_t Second;};
static_assert(offsetof(Pair_XO,First)==0);
static_assert(offsetof(Pair_XO,Second)==4);
std::int32_t Player_Count_XO() {
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(*::players::Primary_Field<void*, 0x8>())-reinterpret_cast<std::intptr_t>(*::players::Primary_Field<void*>()))>>3);
}
Player_Type_XO* Player_Type_At_XO(std::int32_t index) {
    return static_cast<Player_XO*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index))->Type;
}
struct Schedule_Objects_XO {
    DynamicVectorClass<void*> Items{};
    Schedule_Objects_XO() {
        engine::modes::Install_Vector_Table(&Items,engine::modes::Vector_Kind::Object_Pointers);
    }
    Schedule_Objects_XO(const Schedule_Objects_XO&)=delete;
    ~Schedule_Objects_XO() {engine::modes::Delete_Object_Pointers(&Items,0);}
};
}
namespace leaf {
void Initialize_Planet_Schedule_XO(void* self,void* mode) {
    auto* schedule=static_cast<Schedule_XO*>(self);
    if(schedule->Active) Reset_Owned_Buffer_OS(self);
    if(!mode) return;
    // signature from call site 0x1405284dd: rcx=mode; eax is compared to 1.
    using Kind=std::int32_t (*)(void*);
    if((*static_cast<Kind**>(mode))[28](mode)!=1) return;
    schedule->Flags=0;
    const auto frame=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
    schedule->Mode=mode;
    schedule->Time=static_cast<std::int32_t>(_mm_cvttss_si64(_mm_set_ss(static_cast<float>(frame)* *engine::config::Game_Constants_Field<float,0x11e8c>())));
    const auto total=Player_Count_XO();
    Schedule_Record_XO unwritten;
    // Values loaded from unwritten rsp+0x4c,64..7c once, then copied to every record.
    for(std::int32_t i=0;i<total;++i) {
        auto& vector=schedule->Records;
        const auto capacity=static_cast<std::int32_t>(vector.Capacity*2)>>1;
        if(vector.Count>=capacity) Resize_Records72_NW(&vector,capacity+(capacity/10<10?10:capacity/10),0,1);
        auto& record=vector.Data[vector.Count++];
        record.X=unwritten.X;record.Y=unwritten.Y;record.Z=unwritten.Z;
        record.State=0;record.Due=-1;record.Delay=500;record.UnwrittenC=unwritten.UnwrittenC;
        record.Start=-1;record.Type=nullptr;record.Flag20=0;
        record.Unknown24=unwritten.Unknown24;record.Unknown28=unwritten.Unknown28;record.Unknown2c=unwritten.Unknown2c;
        record.Unknown3c=unwritten.Unknown3c;record.Flag40=1;
    }
    schedule->Active=1;
    auto* match=leaf_c::Item_After_Match(reinterpret_cast<leaf_c::PointerArrayOwner*>(engine::modes::Manager_Field<void,0x0>()),schedule->Mode);
    if(!match) {
        for(std::int32_t i=0;i<Player_Count_XO();++i) {
            auto* type=Player_Type_At_XO(i);
            if(type->Enabled==1&&type->Count>0&&type->Types[0]) {
                auto& record=schedule->Records.Data[i];record.State=1;record.Flag20=0;
                const auto delay=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(frame)* *engine::config::Game_Constants_Field<float,0x11e90>()));
                record.Type=type->Types[0];record.Delay=delay;
                record.Due=static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<Schedule_Mode_XO*>(schedule->Mode)->Time)+static_cast<std::uint32_t>(delay));
                record.Flag40=0;
            }
        }
    } else {
        const auto* pair=static_cast<Pair_XO*>(Get_Head_If_Count_Entry(static_cast<Schedule_Mode_XO*>(match)->Owner));
        void* group=reimpl::original<void* (*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),schedule->Mode,pair->First);
        auto* objects=static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(group));
        const auto count=objects->ActiveCount;
        Schedule_Objects_XO storage;
        auto& contained=storage.Items;
        auto* type=Player_Type_At_XO(pair->Second);
        bool matched=false;void* selected=nullptr;
        for(std::int32_t i=0;i<count;++i) {
            auto* object=static_cast<Object_Player_XO*>(objects->Vector[i]);
            if(object->Player==pair->Second) {
                Append_Contained_Objects_CF(object,&contained,0);
                const auto type_count=type->Count;
                const auto contained_count=contained.ActiveCount;
                for(std::int32_t j=0;j<contained_count;++j) {
                    if(type_count>0) {
                        void* candidate=static_cast<Object_Player_XO*>(contained.Vector[j])->Type;
                        for(std::int32_t k=0;k<type_count;++k) if(candidate==type->Types[k]) {matched=true;selected=candidate;break;}
                    }
                }
            }
        }
        if(count>0&&matched) {
            auto& record=schedule->Records.Data[pair->Second];record.State=1;record.Flag20=0;
            const auto delay=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(frame)* *engine::config::Game_Constants_Field<float,0x11e90>()));
            record.Type=selected;record.Delay=delay;
            record.Due=static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<Schedule_Mode_XO*>(schedule->Mode)->Time)+static_cast<std::uint32_t>(delay));
            record.Start=static_cast<Schedule_Mode_XO*>(schedule->Mode)->Time;record.Flag40=0;
        }
    }
}
REIMPL_REPLACE(0x1405284b0,leaf::Initialize_Planet_Schedule_XO);
}

namespace {
struct Score_Record_XO {void* Object;float Values[7];float Score;};
static_assert(sizeof(Score_Record_XO)==0x28);
static_assert(offsetof(Score_Record_XO,Object)==0);
static_assert(offsetof(Score_Record_XO,Values)==8);
static_assert(offsetof(Score_Record_XO,Score)==0x24);
using Ranking_XO=engine::camera::Ranking_State;
static_assert(offsetof(Ranking_XO,Output)==0);
static_assert(offsetof(Ranking_XO,References)==0x18);
struct Matrix_XO {float Values[12];};
struct Position_Source_XO {std::uint8_t Pad[0x164];Matrix_XO Matrix;};
static_assert(offsetof(Position_Source_XO,Matrix)==0x164);
struct Ranked_Object_XO {
    std::uint8_t Pad[0x28];void* Transform;std::uint8_t Pad30[0x2c];float Attribute;
    std::uint8_t Pad60[0x18];float Position[3];std::uint8_t Pad84[0x24];Position_Source_XO* Source;
    std::uint8_t PadB0[0x198];Matrix_XO Matrix;std::uint8_t Pad278[0x28];void* Render;
    std::uint8_t Pad2a8[0x8f];std::int8_t Flag337;std::uint8_t Pad338[0x10];std::int8_t Flag348;
    std::uint8_t Pad349[0x56];std::uint8_t Selectable;std::uint8_t Flags;
};
static_assert(offsetof(Ranked_Object_XO,Transform)==0x28);
static_assert(offsetof(Ranked_Object_XO,Attribute)==0x5c);
static_assert(offsetof(Ranked_Object_XO,Position)==0x78);
static_assert(offsetof(Ranked_Object_XO,Source)==0xa8);
static_assert(offsetof(Ranked_Object_XO,Matrix)==0x248);
static_assert(offsetof(Ranked_Object_XO,Render)==0x2a0);
static_assert(offsetof(Ranked_Object_XO,Flag337)==0x337);
static_assert(offsetof(Ranked_Object_XO,Flag348)==0x348);
static_assert(offsetof(Ranked_Object_XO,Selectable)==0x39f);
static_assert(offsetof(Ranked_Object_XO,Flags)==0x3a0);
struct Ranked_Model_XO {std::uint8_t Pad[0x30];std::uint8_t Flags;std::uint8_t Pad31[0x117];float Visibility;};
static_assert(offsetof(Ranked_Model_XO,Flags)==0x30);
static_assert(offsetof(Ranked_Model_XO,Visibility)==0x148);
float Reference_Count_XO(foundation::IdentityMap* map,void* object) {
    const auto key=reinterpret_cast<std::uintptr_t>(object);
    const auto seed=(static_cast<std::uint32_t>(key)^0xdeadbeef)&0x7fffffff;
    const auto product=static_cast<std::int32_t>((seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14);
    const auto hash=product<0?static_cast<std::uint32_t>(product)+0x7fffffff:static_cast<std::uint32_t>(product);
    const auto index=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(hash)))&map->mask;
    auto* node=map->buckets[index].last;
    if(node==map->sentinel) return 0.0f;
    while(key<node->key) {
        if(node==map->buckets[index].first) return 0.0f;
        node=node->previous;
    }
    if(node->key<key) return 0.0f;
    if(!node) node=map->sentinel;
    if(node==map->sentinel) return 0.0f;
    return static_cast<float>(static_cast<std::int32_t>(node->value));
}
}
namespace leaf {
std::uint64_t Rank_Camera_Objects_XO(void* self,DynamicVectorClass<void*>* input) {
    auto* ranking=static_cast<Ranking_XO*>(self);
    const float weights[7]={*engine::config::Game_Constants_Field<float,0x11864>(),*engine::config::Game_Constants_Field<float,0x11868>(),*engine::config::Game_Constants_Field<float,0x1186c>(),*engine::config::Game_Constants_Field<float,0x11870>(),*engine::config::Game_Constants_Field<float,0x11874>(),*engine::config::Game_Constants_Field<float,0x11878>(),*engine::config::Game_Constants_Field<float,0x1187c>()};
    ranking->Output.Last=ranking->Output.First;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    std::uint8_t include=0;
    if(mode) {
        // signature from call site 0x140520f9a: rcx=mode; eax mode kind.
        using Kind=std::int32_t (*)(void*);include=(*static_cast<Kind**>(mode))[28](mode)==2;
    }
    foundation::clear_identity_map(&ranking->References);
    for(std::int32_t i=0;i<input->ActiveCount;++i) Count_Object_References_NN(self,input->Vector[i]);
    game_stl::Vector<Score_Record_XO> scores{nullptr,nullptr,nullptr};
    float minimum[7],maximum[7],sum[7];
    for(int k=0;k<7;++k) {minimum[k]=FLT_MAX;maximum[k]=-FLT_MAX;sum[k]=0.0f;}
    for(std::int32_t i=0;i<input->ActiveCount;++i) {
        auto* object=static_cast<Ranked_Object_XO*>(input->Vector[i]);
        if(!object) continue;
        const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        if(Check_Mode_Grid_Points_PC(mode,player,object,0)) continue;
        object=static_cast<Ranked_Object_XO*>(input->Vector[i]);
        if(object->Render&&game::Get_Hierarchy_Model(object->Render)) {
            object=static_cast<Ranked_Object_XO*>(input->Vector[i]);
            auto* model=static_cast<Ranked_Model_XO*>(game::Get_Hierarchy_Model(object->Render));
            if(engine::graphics::Refresh_Renderable_Parent_Flag(model)||(model->Flags&0xd)||(model->Visibility<0.9f||model->Visibility==0.9f)) continue;
        }
        object=static_cast<Ranked_Object_XO*>(input->Vector[i]);
        if(!object->Selectable||(object->Flags&0x40)||object->Flag348!=-1||object->Flag337!=-1) continue;
        Score_Record_XO record;record.Object=object;
        // signature from call site 0x1405210e1: rcx=&object transform;
        // slot 1 returns a pointer to data with the triple at +0xc.
        using Data=Velocity_XO* (*)(void*);
        auto* data=(*reinterpret_cast<Data**>(&object->Transform))[1](&object->Transform);
        const float vx=data->Velocity[0],vy=data->Velocity[1],vz=data->Velocity[2];
        object=static_cast<Ranked_Object_XO*>(input->Vector[i]);
        const float x=object->Position[0],y=object->Position[1];
        auto* matrix=object->Source?&object->Source->Matrix:&object->Matrix;
        const float dy=y-matrix->Values[7];const float dx=x-matrix->Values[3];const float dz=object->Position[2]-matrix->Values[11];
        const float distance=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
        record.Values[0]=(vx*vx+vy*vy)+vz*vz;
        record.Values[1]=Get_Fleet_Size_VO(input->Vector[i],include);
        record.Values[2]=x;record.Values[3]=y;
        object=static_cast<Ranked_Object_XO*>(input->Vector[i]);
        record.Values[4]=object->Attribute;
        record.Values[5]=Reference_Count_XO(&ranking->References,object);
        record.Values[6]=distance;
        for(int k=0;k<7;++k) {
            minimum[k]=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(minimum[k]),_mm_set_ss(record.Values[k])));
            maximum[k]=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(maximum[k]),_mm_set_ss(record.Values[k])));
            sum[k]=sum[k]+record.Values[k];
        }
        if(scores.Last==scores.End) Insert_Record40_Reallocate_SN(&scores,scores.Last,&record);
        else {*scores.Last=record;++scores.Last;}
    }
    const auto count=static_cast<std::int32_t>(scores.Last-scores.First);
    if(count!=0) {
        float average[7],inverse[7];
        for(int k=0;k<7;++k) {average[k]=sum[k]/static_cast<float>(count);const float span=maximum[k]-minimum[k];inverse[k]=span==0.0f?1.0f:1.0f/span;}
        for(std::int32_t i=0;i<count;++i) {
            for(int k=0;k<7;++k) {
                float value=scores.First[i].Values[k];
                if(k==2||k==3) value=1.0f-std::fabs(value-average[k])*inverse[k];
                else if(k==4) value=1.0f-(value-minimum[k])*inverse[k];
                else value=(value-minimum[k])*inverse[k];
                scores.First[i].Values[k]=value;
            }
        }
        for(int k=0;k<7;++k) {
            float low=FLT_MAX,high=-FLT_MAX;
            for(std::int32_t i=0;i<count;++i) {const float value=scores.First[i].Values[k];low=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(low),_mm_set_ss(value)));high=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(high),_mm_set_ss(value)));}
            const float range=high-low;
            for(std::int32_t i=0;i<count;++i) scores.First[i].Values[k]=range*scores.First[i].Values[k];
        }
        for(std::int32_t i=0;i<count;++i) {
            auto& record=scores.First[i];
            float score=weights[0]*record.Values[0]+0.0f;
            for(int k=1;k<7;++k) score=score+weights[k]*record.Values[k];
            record.Score=score;
        }
        Sort_Descending_Records_WE(scores.First,scores.Last,scores.Last-scores.First,0);
        for(std::int32_t i=0;i<count;++i) {
            const auto value=reinterpret_cast<std::uint64_t>(scores.First[i].Object);
            auto& vector=ranking->Output;
            if(vector.Last==vector.End) Insert_Qword_Vector_TB(&vector,vector.Last,&value);
            else {*vector.Last=scores.First[i].Object;++vector.Last;}
        }
    }
    if(scores.First) game_stl::Deallocate_Bytes(scores.First,static_cast<std::uint64_t>(scores.End-scores.First)*0x28);
    return static_cast<std::uint32_t>(count);
}
REIMPL_REPLACE(0x140520df0,leaf::Rank_Camera_Objects_XO);
}
