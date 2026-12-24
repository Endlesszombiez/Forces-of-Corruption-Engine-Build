#include "game/modes/land_search.hpp"
#include "game/modes/perception_grid_lists.hpp"
#include "game/ai/group_scratch.hpp"
#include "game/signals/visibility_data.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/core/frame_profiling.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/production/construction_record.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/leaf/leaf_aw/ability_slot_gate.hpp"
#include "game/leaf/leaf_am/ability_type_match.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/collision/moving_query_deque.hpp"
#include "game/leaf/leaf_il/owned_pointer_table.hpp"
#include "game/foundation/memory.hpp"
#include "game/ability/map_storage.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/players/credit_queues.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/xml/document.hpp"
#include "game/ui/vertical_scrollbar.hpp"
#include "game/ui/combobox.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/goal_manager.hpp"
#include <string>
#include "game/ai/proposal_manager.hpp"
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/net/connection_metrics.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/mode_fonts.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_handler.hpp"
#include "game/net/network_statistics.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "leaf_api_un.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include <cstddef>
#include <cstring>
namespace {
// Vertical scrollbar base fields copied by 0x1401ec830.
struct Scrollbar_UN {
    void* Vtable;
    std::uint32_t Kind;
    std::uint32_t Pad0c;
    game_stl::String Name;
    std::uint32_t Flags;
    std::uint32_t Bounds[4];
    std::uint32_t Value44;
    std::uint32_t Value48;
    std::uint32_t Value4c;
    std::uint32_t Value50;
    std::uint32_t Pad54;
    game_stl::WString Text;
};
static_assert(offsetof(Scrollbar_UN, Kind)==8);
static_assert(offsetof(Scrollbar_UN, Name)==0x10);
static_assert(offsetof(Scrollbar_UN, Flags)==0x30);
static_assert(offsetof(Scrollbar_UN, Bounds)==0x34);
static_assert(offsetof(Scrollbar_UN, Value44)==0x44);
static_assert(offsetof(Scrollbar_UN, Value48)==0x48);
static_assert(offsetof(Scrollbar_UN, Value4c)==0x4c);
static_assert(offsetof(Scrollbar_UN, Value50)==0x50);
static_assert(offsetof(Scrollbar_UN, Text)==0x58);
// Profiling node fields confirmed by 0x140215ee0.
struct Profile_Node_UN {
    Profile_Node_UN* Next;
    std::uint8_t Pad08[8];
    Profile_Node_UN* Children;
    const char* Name;
    std::int32_t Samples;
    std::uint8_t Pad24[4];
    std::int64_t Ticks;
};
static_assert(offsetof(Profile_Node_UN, Next)==0);
static_assert(offsetof(Profile_Node_UN, Children)==0x10);
static_assert(offsetof(Profile_Node_UN, Name)==0x18);
static_assert(offsetof(Profile_Node_UN, Samples)==0x20);
static_assert(offsetof(Profile_Node_UN, Ticks)==0x28);
}
namespace leaf {
// CRT initializer entries; RIP targets checked against image text.
void Register_Special_Weapon_Online_UN() { Set_Deferred_Callback_UB(15,const_cast<char*>("Special_Weapon_Online")); }
REIMPL_REPLACE(0x14001b240, leaf::Register_Special_Weapon_Online_UN);
void Register_Current_Target_Destroyed_UN() { Set_Deferred_Callback_UB(11,const_cast<char*>("Current_Target_Destroyed")); }
REIMPL_REPLACE(0x14001ccf0, leaf::Register_Current_Target_Destroyed_UN);
bool Evaluate_Nearest_Enemy_UN(void* self,void* context,double* output) { return Evaluate_Nearest_Object_UH(self,context,output,0); }
REIMPL_REPLACE(0x140731370, leaf::Evaluate_Nearest_Enemy_UN);
void* Clone_Vertical_Scrollbar_UN(void* self) {return engine::ui::Clone_Vertical_Scrollbar(self);}
REIMPL_REPLACE(0x1401ec830, leaf::Clone_Vertical_Scrollbar_UN);
void* Construct_Short_Map_Name_UTF8_UN(void* output,const char* path,std::int32_t limit) {
    game_stl::String narrow;
    narrow.Pointer=nullptr;
    game_stl::Construct_Empty(&narrow);
    Assign_String_TA(&narrow,path,std::strlen(path));
    game_stl::WString wide;
    auto* converted=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow)));
    Construct_Short_Map_Name_TZ(output,converted->c_str(),limit);
    game_stl::Tidy(&wide);
    game_stl::Tidy(&narrow);
    return output;
}
REIMPL_REPLACE(0x1400fb6c0, leaf::Construct_Short_Map_Name_UTF8_UN);
void Write_Profile_Tree_UN(const char* filename) {
    Append_Indented_Format_TX(0,"Node Name, Percent of Total, Samples\015\012");
    auto* root=engine::profiling::Root_As<Profile_Node_UN>();
    std::int32_t percent=0;
    if (!root) percent=100;
    else if (root->Samples!=0 && root->Ticks!=0) {
        const auto product=static_cast<std::int64_t>(static_cast<std::uint64_t>(root->Ticks)*100);
        percent=static_cast<std::int32_t>(product/root->Ticks);
    }
    Append_Indented_Format_TX(0,"%s, %d, %d\015\012",root->Name,percent,root->Samples);
    for (auto* node=root->Children;node;node=node->Next) Print_Profile_Subtree(node);
    Write_Profile_Output(filename);
}
REIMPL_REPLACE(0x140215ee0, leaf::Write_Profile_Tree_UN);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include <algorithm>
namespace {
// Original name unknown: string-list configuration at +0x360.
struct String_Config_UN {
    std::uint8_t Pad[0x360];
    game_stl::Vector<game_stl::String> Names;
    std::int32_t Limit;
    std::uint32_t NameHash;
};
static_assert(offsetof(String_Config_UN, Names)==0x360);
static_assert(offsetof(String_Config_UN, Limit)==0x378);
static_assert(offsetof(String_Config_UN, NameHash)==0x37c);
struct Transfer_UN {
    std::uint8_t Pad[0x35];
    std::uint8_t HasName;
    std::uint8_t Pad36[2];
    game_stl::String Name;
};
static_assert(offsetof(Transfer_UN, HasName)==0x35);
static_assert(offsetof(Transfer_UN, Name)==0x38);
struct Player_Transfer_UN {
    std::uint8_t Pad[0x62];
    std::uint8_t Active;
    std::uint8_t Pad63[0x428-0x63];
    Transfer_UN* Transfer;
};
static_assert(offsetof(Player_Transfer_UN, Active)==0x62);
static_assert(offsetof(Player_Transfer_UN, Transfer)==0x428);
// String-key hash-list node and bucket bounds used by 0x1406b7fa0.
struct Dependency_Node_UN {
    Dependency_Node_UN* Next;
    Dependency_Node_UN* Prev;
    game_stl::String Key;
    void* Value;
};
static_assert(offsetof(Dependency_Node_UN, Prev)==8);
static_assert(offsetof(Dependency_Node_UN, Key)==0x10);
static_assert(offsetof(Dependency_Node_UN, Value)==0x30);
struct Dependency_Bucket_UN { Dependency_Node_UN* First; Dependency_Node_UN* Last; };
static_assert(sizeof(Dependency_Bucket_UN)==16);
struct Dependency_Map_UN {
    std::uint8_t Hasher[8];
    Dependency_Node_UN* Head;
    std::uint8_t Pad10[8];
    Dependency_Bucket_UN* Buckets;
    std::uint8_t Pad20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(Dependency_Map_UN, Head)==8);
static_assert(offsetof(Dependency_Map_UN, Buckets)==0x18);
static_assert(offsetof(Dependency_Map_UN, Mask)==0x30);
struct Dependency_Registry_UN { std::uint8_t Pad[8]; Dependency_Map_UN Map; };
static_assert(offsetof(Dependency_Registry_UN, Map)==8);
struct Dependency_Owner_UN {
    std::uint8_t Pad[0x38];
    game_stl::Vector<game_stl::String> Names;
    std::uint8_t Links[0x40];
};
static_assert(offsetof(Dependency_Owner_UN, Names)==0x38);
static_assert(offsetof(Dependency_Owner_UN, Links)==0x50);
struct Dependency_Value_UN { void* Object; std::uint8_t Enabled; std::uint8_t Pad[7]; };
static_assert(offsetof(Dependency_Value_UN, Object)==0);
static_assert(offsetof(Dependency_Value_UN, Enabled)==8);
static_assert(sizeof(Dependency_Value_UN)==16);
}
namespace leaf {
void Parse_String_Configuration_UN(void* self,std::int32_t field,void* values) {
    auto* config=static_cast<String_Config_UN*>(self);
    auto* input=static_cast<game_stl::Vector<game_stl::String>*>(values);
    if (field==0) {
        Resize_Strings_UA(&config->Names,0);
        for (std::uint32_t i=0;i<static_cast<std::uint64_t>(input->Last-input->First);++i) {
            const auto* entry=&input->First[i];
            if (entry->Size==0) continue;
            char buffer[256];
            std::strcpy(buffer,entry->c_str());
            foundation::Uppercase(buffer);
            game_stl::String copy;
            copy.Pointer=nullptr;
            game_stl::Construct_Empty(&copy);
            engine::lua::With_Cleanup(&copy,engine::lua::Tidy_String,[&]{
                Assign_String_TA(&copy,buffer,std::strlen(buffer));
                if (config->Names.Last!=config->Names.End) {
                    Copy_String_Construct(config->Names.Last,&copy);
                    ++config->Names.Last;
                } else Insert_String_Copy_Reallocate_TD(&config->Names,config->Names.Last,&copy);
            });
        }
    } else if (field==1) {
        config->Limit=foundation::Parse_Integer(input->First->c_str());
    } else if (field==2 && input->First->Size!=0) config->NameHash=leaf_h::Hashed_Name_Value(input->First->c_str());
}
REIMPL_REPLACE(0x1404659a0, leaf::Parse_String_Configuration_UN);
std::uint32_t Service_Player_File_Transfers_UN() {
    net::Network_Pause_Flag()=1;
    // IAT 0x1407fd0f0 is Sleep (import RVA 0x9cc21c).
    (*reimpl::at<void(*)(std::uint32_t)>(reimpl::Import::KERNEL32_Sleep))(0);
    auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
    std::uint32_t complete=1;
    for (std::int32_t i=0;i<static_cast<std::int32_t>(players->Last-players->First);++i) {
        auto* player=static_cast<Player_Transfer_UN*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(players,i));
        if (!player || !player->Active || !player->Transfer) continue;
        auto* transfer=player->Transfer;
        Service_File_Transfer_UE(transfer);
        if (!Is_File_Transfer_Complete(transfer)) complete=0;
        else {
            auto* name=reimpl::at<game_stl::String>(0x140a11928);
            if (transfer->HasName && name!=&transfer->Name) Assign_String_TA(name,transfer->Name.c_str(),transfer->Name.Size);
            Destroy_Object_120(transfer,1);
            player->Transfer=nullptr;
        }
    }
    net::Network_Pause_Flag()=0;
    return complete;
}
REIMPL_REPLACE(0x1400cc1a0, leaf::Service_Player_File_Transfers_UN);
void Link_Named_Dependencies_UN(void* self) {
    auto* owner=static_cast<Dependency_Owner_UN*>(self);
    Dependency_Value_UN value;
    value.Object=self;
    value.Enabled=1;
    std::uint8_t result[16];
    Insert_Identity_Byte_NZ(owner->Links,result,&value);
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->Names.Last-owner->Names.First);++i) {
        auto* registry=static_cast<Dependency_Registry_UN*>(engine::ai::Goal_Registry_Slot());
        auto* key=static_cast<game_stl::String*>(Uppercase_Thread_String_UB(&owner->Names.First[i]));
        const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&registry->Map),reinterpret_cast<const std::string*>(key)));
        const auto bucket=registry->Map.Buckets[hash & registry->Map.Mask];
        auto* found=registry->Map.Head;
        for (auto* node=bucket.Last;node!=registry->Map.Head;) {
            const auto count=std::min(key->Size,node->Key.Size);
            const auto compare=std::memcmp(key->c_str(),node->Key.c_str(),count);
            if (compare<0 || (compare==0 && key->Size<node->Key.Size)) {
                if (node==bucket.First) break;
                node=node->Prev;
                continue;
            }
            const auto reverse=std::memcmp(node->Key.c_str(),key->c_str(),count);
            if (reverse<0 || (reverse==0 && node->Key.Size<key->Size)) break;
            if (node) found=node;
            break;
        }
        if (found!=registry->Map.Head && found->Value) {
            auto* dependency=static_cast<Dependency_Owner_UN*>(found->Value);
            value.Object=dependency;
            value.Enabled=1;
            Insert_Identity_Byte_NZ(owner->Links,result,&value);
            Dependency_Value_UN reverse;
            reverse.Object=self;
            reverse.Enabled=1;
            std::uint8_t reverse_result[16];
            Insert_Identity_Byte_NZ(dependency->Links,reverse_result,&reverse);
        }
    }
}
REIMPL_REPLACE(0x1406b7fa0, leaf::Link_Named_Dependencies_UN);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/singletons.hpp"
namespace {
// GameObjectClass subobjects used for membership and signal registration.
struct Signal_Object_UN {
    void** Vtable;
    std::uint8_t Pad08[0x10];
    std::uint8_t Membership[0x20];
    std::uint8_t Signal[8];
    std::uint8_t Pad40[0x308];
    std::uint8_t TeamBehaviorIndex;
};
static_assert(offsetof(Signal_Object_UN,Vtable)==0);
static_assert(offsetof(Signal_Object_UN,Membership)==0x18);
static_assert(offsetof(Signal_Object_UN,Signal)==0x38);
static_assert(offsetof(Signal_Object_UN,TeamBehaviorIndex)==0x348);
struct Signal_Owner_UN {
    std::uint8_t Pad[0x30];
    std::uint8_t Listener[0x10];
    void* Members;
};
static_assert(offsetof(Signal_Owner_UN,Listener)==0x30);
static_assert(offsetof(Signal_Owner_UN,Members)==0x40);
struct Vtable_Object_UN { void** Vtable; };
static_assert(offsetof(Vtable_Object_UN,Vtable)==0);
struct Collision_Key_UN { std::uint8_t Pad[0x50]; std::uint32_t Key; };
static_assert(offsetof(Collision_Key_UN,Key)==0x50);
struct Collision_Node_UN {
    Collision_Node_UN* Next;
    Collision_Node_UN* Prev;
    std::int32_t Key;
    std::uint8_t Pad14[4];
    game_stl::Vector<std::uint32_t> Ids;
};
static_assert(offsetof(Collision_Node_UN,Prev)==8);
static_assert(offsetof(Collision_Node_UN,Key)==0x10);
static_assert(offsetof(Collision_Node_UN,Ids)==0x18);
struct Collision_Bucket_UN { Collision_Node_UN* First; Collision_Node_UN* Last; };
static_assert(sizeof(Collision_Bucket_UN)==16);
struct Collision_Index_UN {
    std::uint8_t Pad[0x80];
    Collision_Node_UN* Head;
    std::uint8_t Pad88[8];
    Collision_Bucket_UN* Buckets;
    std::uint8_t Pad98[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(Collision_Index_UN,Head)==0x80);
static_assert(offsetof(Collision_Index_UN,Buckets)==0x90);
static_assert(offsetof(Collision_Index_UN,Mask)==0xa8);
struct Text_Owner_UN { std::uint8_t Pad[0x220]; void* Text; };
static_assert(offsetof(Text_Owner_UN,Text)==0x220);
}
namespace leaf {
void Attach_Moving_Object_Signals_UN(void* self,void* target) {
    auto* object=static_cast<Signal_Object_UN*>(target);
    auto* owner=static_cast<Signal_Owner_UN*>(self);
    if (!object || GameObject_Has_Active_Locomotion_PF(object)) return;
    auto* mode=*engine::modes::Manager_Field<Vtable_Object_UN*,0x38>();
    // signature from call site 0x1406affd9: rcx=mode; all other positions
    // are volatile after the locomotion query. Slot 69 returns a pointer.
    auto* movement=reinterpret_cast<void*(*)(void*)>(mode->Vtable[69])(mode);
    if (!movement) return;
    auto attach=[&](Signal_Object_UN* item) {
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),item->Signal,11,0);
        void* listener=owner ? owner->Listener : nullptr;
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),item->Signal,listener,10);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),item->Signal,listener,11);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),item->Signal,listener,16);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),item->Signal,listener,26);
        Attach_Intrusive_Membership_BP(owner->Members,item->Membership,1);
    };
    if (Can_Move_Object_PU(movement,object)) attach(object);
    else if (object->TeamBehaviorIndex!=0xff) {
        // signature from call site 0x1406b0101: rcx=object, edx=22;
        // r8/r9 are volatile after Can_Move_Object_PU; slot 2 returns pointer.
        void* team=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,22);
        if (team) for (std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
            auto* member=static_cast<Signal_Object_UN*>(collision::Interface_Member_At(team,i));
            if (member) attach(member);
        }
    }
}
REIMPL_REPLACE(0x1406affb0, leaf::Attach_Moving_Object_Signals_UN);
void Find_Colliding_Entries_UN(void* self,std::int32_t kind,void* key_object,void* result) {
    Resize_Qwords_Zero_TY(result,0);
    if (!key_object) return;
    auto* index=static_cast<Collision_Index_UN*>(self);
    const auto key=static_cast<Collision_Key_UN*>(key_object)->Key;
    const auto seed=(key^0xdeadbeef)&0x7fffffff;
    const auto quotient=seed/0x1f31d;
    const auto remainder=seed%0x1f31d;
    const auto value=static_cast<std::int32_t>(remainder*0x41a7-quotient*0xb14);
    const auto hash=value<0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(value)+0x7fffffff) : value;
    const auto bucket=index->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&index->Mask];
    auto* node=bucket.Last;
    if (node==index->Head) return;
    while (node->Key>static_cast<std::int32_t>(key)) {
        if (node==bucket.First) return;
        node=node->Prev;
    }
    if (node->Key<static_cast<std::int32_t>(key) || !node || node==index->Head) return;
    auto* output=static_cast<game_stl::Vector<std::uint64_t>*>(result);
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(node->Ids.Last-node->Ids.First);++i) {
        auto* object=static_cast<Vtable_Object_UN*>(Find_Int_Keyed_Value_JM(self,node->Ids.First[i]));
        if (!object) continue;
        // signature from call site 0x140505422: rcx=object; rdx is the
        // vtable scratch. r8/r9 were clobbered by Find_Int_Keyed_Value_JM.
        if (kind && reinterpret_cast<std::int32_t(*)(void*)>(object->Vtable[9])(object)!=kind) continue;
        if (!collision::Collision_Select_Peer(object,key_object)) continue;
        const auto pointer=reinterpret_cast<std::uint64_t>(object);
        if (output->Last==output->End) Insert_Qword_Vector_TB(output,output->Last,&pointer);
        else *output->Last++=pointer;
    }
}
REIMPL_REPLACE(0x1405052f0, leaf::Find_Colliding_Entries_UN);
void Refresh_Owner_Label_UN(void* self,void* player,const std::wstring* text) {
    auto* renderer=*engine::ui::Command_Bar_At<void*,0x140b28f48>();
    if (!renderer) return;
    auto* owner=static_cast<Text_Owner_UN*>(self);
    if (owner->Text) {
        Remove_From_Six_Render_Lists_CE(renderer,owner->Text);
        auto* old=static_cast<Vtable_Object_UN*>(owner->Text);
        // signature from call site 0x1403651a7: rcx=old, edx=1;
        // destructor slot 0, remaining arguments volatile after remove.
        if (old) reinterpret_cast<void*(*)(void*,std::uint32_t)>(old->Vtable[0])(old,1);
        owner->Text=nullptr;
    }
    auto* font=engine::text::Mode_Font(engine::text::Mode_Font_Kind::Win_Lose);
    if (!font) return;
    auto* current=Current_Pointer(::players::Primary_Field<void>());
    if (!player || !current) return;
    bool friendly=player==current || Flag_Table_Is_Clear_For_Entry(player,current);
    if (!friendly && !collision::Owners_Related(current,player)) return;
    const float width=leaf_f::Measure_Text_Width_Ratio(text,font,1);
    void* storage=reimpl::call<void*>(0x140769c58,std::uint64_t{0xc8});
    void* label=nullptr;
    if (storage) {
        float color[4];
        // Writable faction colors are read at runtime.
        float* copied=Copy_Float4(color,engine::config::Game_Constants_Offset<float>(friendly ? 0x360 : 0x370));
        const float half=(0.5f);
        label=Construct_Positioned_Draw_Text_TZ(storage,text,half-width*half,(0x1.99999ap-2f),copied,engine::text::Mode_Font(engine::text::Mode_Font_Kind::Win_Lose),0,1);
    }
    owner->Text=label;
    reimpl::original<void(*)(void*,void*)>(0x14025c080)(renderer,label);
}
REIMPL_REPLACE(0x140365150, leaf::Refresh_Owner_Label_UN);
}

#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include <intrin.h>
namespace {
// Guarded MSVC statics use the per-thread epoch at TLS +0xd4.
void Enter_Guard_UN(std::uintptr_t guard,std::uintptr_t cleanup) {
    const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto* blocks=reinterpret_cast<std::uint8_t* const*>(__readgsqword(0x58));
    const auto epoch=*reinterpret_cast<const std::int32_t*>(blocks[index]+0xd4);
    if (*reimpl::at<std::int32_t>(guard)<=epoch) return;
    reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
    if (*reimpl::at<std::int32_t>(guard)==-1) {
        reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(cleanup));
        reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));
    }
}
struct Pair16_UN { std::uint32_t Values[4]; };
static_assert(sizeof(Pair16_UN)==16);
struct Selection_Record_UN {
    std::uint8_t Pad[0x58];
    Pair16_UN Bounds;
    std::uint8_t Pad68[4];
    std::uint8_t Selected;
    std::uint8_t Pad6d[3];
};
static_assert(offsetof(Selection_Record_UN,Bounds)==0x58);
static_assert(offsetof(Selection_Record_UN,Selected)==0x6c);
static_assert(sizeof(Selection_Record_UN)==0x70);
struct Selection_List_UN {
    std::uint8_t Pad[8];
    Selection_Record_UN* Records;
    std::int32_t Count;
};
static_assert(offsetof(Selection_List_UN,Records)==8);
static_assert(offsetof(Selection_List_UN,Count)==0x10);
struct Bounds_Output_UN {
    std::uint8_t Pad[0x140];
    game_stl::Vector<Pair16_UN> Bounds;
};
static_assert(offsetof(Bounds_Output_UN,Bounds)==0x140);
struct Type_Info_UN { void* Unknown; Type_Info_UN* Parent; };
static_assert(offsetof(Type_Info_UN,Parent)==8);
struct Event_Data_UN {
    void** Vtable;
    std::uint8_t Pad[8];
    void* Object;
};
static_assert(offsetof(Event_Data_UN,Vtable)==0);
static_assert(offsetof(Event_Data_UN,Object)==0x10);
struct Pointer28_UN { std::uint8_t Pad[0x28]; Pointer28_UN* Next; };
static_assert(offsetof(Pointer28_UN,Next)==0x28);
struct Event_Owner_UN {
    std::uint8_t Pad[0x18];
    Pointer28_UN* Context;
    std::uint8_t Pad20[0x10];
    void* Evaluator;
    std::uint8_t Pad38[0x18];
    std::uint32_t Tick12;
    std::uint32_t Tick14;
    std::uint32_t Tick1a;
};
static_assert(offsetof(Event_Owner_UN,Context)==0x18);
static_assert(offsetof(Event_Owner_UN,Evaluator)==0x30);
static_assert(offsetof(Event_Owner_UN,Tick12)==0x50);
static_assert(offsetof(Event_Owner_UN,Tick14)==0x54);
static_assert(offsetof(Event_Owner_UN,Tick1a)==0x58);
struct Object_Id478_UN { std::uint8_t Pad[0x478]; std::uint32_t Id; };
static_assert(offsetof(Object_Id478_UN,Id)==0x478);
struct Color_Effect_UN { std::uint8_t Pad[8]; std::int32_t Active; float R,G,B; };
static_assert(offsetof(Color_Effect_UN,Active)==8);
static_assert(offsetof(Color_Effect_UN,R)==0xc);
static_assert(offsetof(Color_Effect_UN,G)==0x10);
static_assert(offsetof(Color_Effect_UN,B)==0x14);
struct Color_Type_UN { std::uint8_t Pad[0x27]; std::uint8_t OwnColor; };
static_assert(offsetof(Color_Type_UN,OwnColor)==0x27);
struct Color_Object_UN {
    void** Vtable;
    std::uint8_t Pad08[0x50];
    std::int32_t Owner;
    std::uint8_t Pad5c[0x14c];
    Color_Effect_UN* Effect;
    std::uint8_t Pad1b0[0xe8];
    Color_Type_UN* Type;
    std::uint8_t Pad2a0[0xcf];
    std::uint8_t ColorBehavior;
};
static_assert(offsetof(Color_Object_UN,Vtable)==0);
static_assert(offsetof(Color_Object_UN,Owner)==0x58);
static_assert(offsetof(Color_Object_UN,Effect)==0x1a8);
static_assert(offsetof(Color_Object_UN,Type)==0x298);
static_assert(offsetof(Color_Object_UN,ColorBehavior)==0x36f);
struct Color_Holder_UN { std::uint8_t Pad[0x28]; Color_Object_UN* Object; };
static_assert(offsetof(Color_Holder_UN,Object)==0x28);
struct Player_Color_Data_UN { std::uint8_t Pad[0x108]; std::uint8_t Special; };
static_assert(offsetof(Player_Color_Data_UN,Special)==0x108);
struct Player_Color_UN { std::uint8_t Pad[0x68]; Player_Color_Data_UN* Data; };
static_assert(offsetof(Player_Color_UN,Data)==0x68);
}
namespace leaf {
void Collect_Selected_Bounds_UN(void* self,void* output) {
    Enter_Guard_UN(0x140a61a8c,0x1407e7190);
    auto* text=reimpl::at<game_stl::WString>(0x140a10b78);
    text->Size=0;
    if (text->Capacity>=8) text->Pointer[0]=0; else text->Buffer[0]=0;
    auto* destination=static_cast<Bounds_Output_UN*>(output);
    Resize_Pairs_Zero_TY(&destination->Bounds,0);
    auto* list=static_cast<Selection_List_UN*>(self);
    std::int32_t selected=0;
    for (std::int32_t i=0;i<list->Count;++i) {
        auto* record=&list->Records[i];
        if (!record->Selected) continue;
        auto* vector=&destination->Bounds;
        const auto count=static_cast<std::uint64_t>(vector->Last-vector->First);
        const auto next=count+1;
        if (next<count) vector->Last=vector->First+next;
        else if (next>count) {
            if (next>static_cast<std::uint64_t>(vector->End-vector->First)) Grow_Zero_Vector16_TD(vector,next);
            else {
                const auto added=next-count;
                if (added) std::memset(vector->Last,0,added*16);
                vector->Last+=added;
            }
        }
        ++selected;
        // Reload end for each component, as the original does.
        destination->Bounds.Last[-1].Values[0]=record->Bounds.Values[0];
        destination->Bounds.Last[-1].Values[1]=record->Bounds.Values[1];
        destination->Bounds.Last[-1].Values[2]=record->Bounds.Values[2];
        destination->Bounds.Last[-1].Values[3]=record->Bounds.Values[3];
        if (selected==25) return;
    }
}
REIMPL_REPLACE(0x140055060, leaf::Collect_Selected_Bounds_UN);
std::uintptr_t Handle_Evaluator_Signal_UN(void* self,std::uintptr_t pass_rdx,std::uint32_t event,void* data) {
    auto* owner=static_cast<Event_Owner_UN*>(self);
    auto* argument=static_cast<Event_Data_UN*>(data);
    if (event!=14 && event!=18 && event!=20 && event!=26)
        return Clear_Game_Object_Evaluator_RW(self,pass_rdx,event,reinterpret_cast<std::uintptr_t>(data));
    if (event==18) return owner->Tick12=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    if (event==20) return owner->Tick14=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    if (event==14 || owner->Evaluator) {
        if (!argument) return 0;
        // signature from call sites 0x140661b55 / 0x140661bda: rcx=data,
        // rdx is incoming, r8d=event, r9=data; slot 0 returns type info.
        const void* type=reinterpret_cast<const void*(*)(void*)>(argument->Vtable[0])(argument);
        const void* required=event==14 ? static_cast<const void*>(engine::signals::Visibility_Data_Type()) : engine::production::Object_Owner_Change_Type();
        while(type && type!=required)std::memcpy(&type,static_cast<const std::uint8_t*>(type)+8,sizeof type);
        if (!type) return 0;
        if (event==14) {
            if (argument->Object==owner->Context->Next->Next->Next) {
                Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<std::uint8_t*>(self)-0x88,14,reinterpret_cast<std::uintptr_t>(data));
            }
            return 0;
        }
        engine::ai::Set_Root_Lookup_Id(owner->Evaluator,static_cast<Object_Id478_UN*>(argument->Object)->Id);
    }
    return owner->Tick1a=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
}
REIMPL_REPLACE(0x140661b00, leaf::Handle_Evaluator_Signal_UN);
void* Compute_Object_Display_Color_UN(void* self,void* output) {
    float color[4];
    Float4_Set_One(color);
    auto* holder=static_cast<Color_Holder_UN*>(self);
    auto* object=holder->Object;
    if (object->ColorBehavior!=0xff) {
        // signature from call site 0x14053d636: rcx=object, edx=61,
        // other positions volatile after Float4_Set_One; slot 2 returns pointer.
        auto* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,61);
        if (!behavior) goto finish;
        float temporary[4];
        std::memcpy(color,Compute_Owner_Color_UA(behavior,temporary),sizeof color);

    } else {
        auto* player=static_cast<Player_Color_UN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));
        const void* source;
        if (!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) || player->Data->Special) {
            player=static_cast<Player_Color_UN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),holder->Object->Owner));
            source=Select_Field_By_Current(player ? player->Data : nullptr,0);
        } else if (!holder->Object->Type->OwnColor) source=Lookup_Owner_Table_Element_SE(player);
        else source=Select_Object_Color_TD(holder->Object,nullptr);
        std::memcpy(color,source,sizeof color);
    }
    {
        auto* effect=holder->Object->Effect;
        if (effect && effect->Active) {
            const float one=(1.0f);
            const auto clamp=[one](float f) { return f<0.0f ? 0.0f : (one<f ? one : f); };
            const float r=clamp(effect->R),g=clamp(effect->G),b=clamp(effect->B);
            float adjusted[4]={color[0],color[1],color[2],1.0f};
            Update_Light_Effect_ND(holder->Object,adjusted);
            const float factor=(adjusted[0]-color[0])/(effect->R-color[0]);
            color[0]=color[0]+(r-color[0])*factor;
            color[1]=color[1]+(g-color[1])*factor;
            color[2]=color[2]+(b-color[2])*factor;
        }
    }
finish:
    Copy_Float4(static_cast<float*>(output),color);

    return output;
}
REIMPL_REPLACE(0x14053d600, leaf::Compute_Object_Display_Color_UN);
}

#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
namespace {
struct Object_Entries_UN {
    std::uint8_t Pad[0x78];
    game_stl::Vector<void*> Entries;
    std::uint8_t Pad90[0x60];
    void* Context;
};
static_assert(offsetof(Object_Entries_UN,Entries)==0x78);
static_assert(offsetof(Object_Entries_UN,Context)==0xf0);
struct Target_List_Node_UN {
    Target_List_Node_UN* Next;
    Target_List_Node_UN* Prev;
    void* Unknown10;
    void* Value;
};
static_assert(offsetof(Target_List_Node_UN,Prev)==8);
static_assert(offsetof(Target_List_Node_UN,Value)==0x18);
struct Target_List_UN {
    void* Vtable;
    Target_List_Node_UN Sentinel;
};
static_assert(offsetof(Target_List_UN,Sentinel)==8);
struct Context_List_UN { std::uint8_t Pad[0x40]; Target_List_UN* List; };
static_assert(offsetof(Context_List_UN,List)==0x40);
struct Context_Child_UN { std::uint8_t Pad[0x50]; Context_List_UN* Child; };
static_assert(offsetof(Context_Child_UN,Child)==0x50);
struct Target_Context_UN { std::uint8_t Pad[0x28]; Context_Child_UN* Child; };
static_assert(offsetof(Target_Context_UN,Child)==0x28);
struct Pending_Target_UN {
    std::uint8_t Pad[0x28];
    void* Object;
    std::uint8_t Pad30[0x18];
    void* Type;
    std::uint8_t Pad50[0x10];
    void* Owner;
};
static_assert(offsetof(Pending_Target_UN,Object)==0x28);
static_assert(offsetof(Pending_Target_UN,Type)==0x48);
static_assert(offsetof(Pending_Target_UN,Owner)==0x60);
// MultiLinkedListClass<GameObjectClass>, RTTI 0x14085b970.
struct Object_List_UN {
    void* Vtable;
    void* Sentinel;
    void* First;
    void* Last;
    void* Iterator;
    void* Owner;
    std::uint32_t Count;
    std::uint32_t Step;
    std::int32_t Invalid;
    std::uint8_t Pad3c[4];
    void* Extra;
};
static_assert(sizeof(Object_List_UN)==0x48);
static_assert(offsetof(Object_List_UN,Sentinel)==8);
static_assert(offsetof(Object_List_UN,First)==0x10);
static_assert(offsetof(Object_List_UN,Last)==0x18);
static_assert(offsetof(Object_List_UN,Iterator)==0x20);
static_assert(offsetof(Object_List_UN,Owner)==0x28);
static_assert(offsetof(Object_List_UN,Count)==0x30);
static_assert(offsetof(Object_List_UN,Step)==0x34);
static_assert(offsetof(Object_List_UN,Invalid)==0x38);
static_assert(offsetof(Object_List_UN,Extra)==0x40);
Object_List_UN* New_Object_List_UN() {
    return static_cast<Object_List_UN*>(engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Objects));
}

struct Moving_Selection_UN {
    std::uint8_t Pad[0x30];
    std::uint8_t Listener[0x40];
    Object_List_UN* Pending;
    Object_List_UN* Members;
};
static_assert(offsetof(Moving_Selection_UN,Listener)==0x30);
static_assert(offsetof(Moving_Selection_UN,Pending)==0x70);
static_assert(offsetof(Moving_Selection_UN,Members)==0x78);
struct Hidden_Type_UN { std::uint8_t Pad[0x1e]; std::uint8_t Hidden; };
static_assert(offsetof(Hidden_Type_UN,Hidden)==0x1e);
struct Credit_Queue_UN {
    game_stl::Vector<void*> Entries[2];
    std::int32_t Player;
    std::uint8_t Pad34[4];
    std::uint8_t Map38[0x40];
    std::uint8_t Map78[0x40];
};
static_assert(offsetof(Credit_Queue_UN,Entries)==0);
static_assert(offsetof(Credit_Queue_UN,Player)==0x30);
static_assert(offsetof(Credit_Queue_UN,Map38)==0x38);
static_assert(offsetof(Credit_Queue_UN,Map78)==0x78);
}
namespace leaf {
std::uint32_t Count_Unique_Target_Objects_UN(void* self,void* type) {
    auto* owner=static_cast<Object_Entries_UN*>(self);
    game_stl::Vector<std::uint64_t> unique{};
    auto append=[&](void* value) {
        const auto pointer=reinterpret_cast<std::uint64_t>(value);
        for (auto* entry=unique.First;entry!=unique.Last;++entry) if (*entry==pointer) return;
        if (unique.Last==unique.End) Insert_Qword_Vector_TB(&unique,unique.Last,&pointer);
        else *unique.Last++=pointer;
    };
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->Entries.Last-owner->Entries.First);++i) {
        auto* wrapper=static_cast<Vtable_Object_UN*>(owner->Entries.First[i]);
        // signature from call sites 0x1405fe01e / 0x1405fe0b4:
        // rcx=wrapper; other argument positions are volatile. Slots 0/1
        // acquire/release the wrapper; neither result is read.
        if (wrapper) reinterpret_cast<void(*)(void*)>(wrapper->Vtable[0])(wrapper);
        auto* object=::engine::lua::Wrapped_Object_Value<void*>(wrapper);
        if (GameObject_Get_Effective_Type_OV(object)==type)
            append(::engine::lua::Wrapped_Object_Value<void*>(wrapper));
        if (wrapper) reinterpret_cast<void(*)(void*)>(wrapper->Vtable[1])(wrapper);
    }
    auto* context=static_cast<Target_Context_UN*>(Get_Target_Child_Value_UB(owner->Context));
    auto* list=context->Child->Child->List;
    std::uint32_t count=0;
    if (list) {
        for (auto* node=list->Sentinel.Prev;node!=&list->Sentinel;node=node->Prev) {
            auto* target=static_cast<Pending_Target_UN*>(node->Value);
            // A null adjusted subobject retains the original invalid low address.
            if (!target) target=reinterpret_cast<Pending_Target_UN*>(0x40);
            if (target->Owner==self && target->Type==type && target->Object) append(target->Object);
        }
        count=static_cast<std::uint32_t>(unique.Last-unique.First);
    }
    if (unique.First) game_stl::Deallocate_Bytes(unique.First,static_cast<std::uint64_t>(unique.End-unique.First)*8);
    return count;
}
REIMPL_REPLACE(0x1405fdfc0, leaf::Count_Unique_Target_Objects_UN);
void Initialize_Moving_Selection_UN(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* mode=*engine::modes::Manager_Field<Vtable_Object_UN*,0x38>();
    // signature from call site 0x140739215: rcx=mode; incoming rdx/r8/r9
    // are untouched parameters. Slot 69 returns the movement subsystem.
    auto* movement=reinterpret_cast<void*(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(mode->Vtable[69])(mode,pass_rdx,pass_r8,pass_r9);
    if (!movement) return;
    auto* selection=static_cast<Moving_Selection_UN*>(self);
    selection->Pending=New_Object_List_UN();
    selection->Members=New_Object_List_UN();
    auto* entries=static_cast<Object_Entries_UN*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(self)));
    for (std::int32_t i=0;i<static_cast<std::int32_t>(entries->Entries.Last-entries->Entries.First);++i) {
        void* entry;
        auto* result=static_cast<void**>(Get_Entry_To_Out_Then_Slot0_Entry(entries,&entry,static_cast<std::uint32_t>(i)));
        void* value=*result;
        if (entry) {
            auto* wrapper=static_cast<Vtable_Object_UN*>(entry);
            // signature from call site 0x140739340: rcx=entry only;
            // slot 1 result ignored, other registers volatile after get.
            reinterpret_cast<void(*)(void*)>(wrapper->Vtable[1])(wrapper);
        }
        if (!value) continue;
        auto* object=static_cast<Signal_Object_UN*>(::engine::lua::Wrapped_Object_Value<void*>(value));
        if (!object || static_cast<Hidden_Type_UN*>(GameObject_Get_Effective_Type_OV(object))->Hidden ||
            GameObject_Has_Active_Locomotion_PF(object) || !Can_Move_Object_PU(movement,object)) continue;
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->Signal,11,0);
        for (const auto signal : {9,10,11,16,26})
            Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->Signal,selection->Listener,signal);
        Attach_Intrusive_Membership_BP(selection->Members,object->Membership,1);
    }
}
REIMPL_REPLACE(0x140739200, leaf::Initialize_Moving_Selection_UN);
void Destroy_Credit_Queues_UN(void* self) {engine::players::credits::Delete(self,0);}
REIMPL_REPLACE(0x140496830, leaf::Destroy_Credit_Queues_UN);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
namespace {
struct Entry_Point_UN { std::uint8_t Pad[0x30]; float X,Y; };
static_assert(offsetof(Entry_Point_UN,X)==0x30);
static_assert(offsetof(Entry_Point_UN,Y)==0x34);
struct Entry_Object_UN {
    std::uint8_t Pad[0x78];
    float X,Y;
    std::uint8_t Pad80[0x218];
    void* Type;
};
static_assert(offsetof(Entry_Object_UN,X)==0x78);
static_assert(offsetof(Entry_Object_UN,Y)==0x7c);
static_assert(offsetof(Entry_Object_UN,Type)==0x298);
struct Entry_Evaluator_UN {
    std::uint8_t Pad[0x98];
    float X,Y,Width,Height;
    std::uint8_t Pada8[0x48];
    Entry_Point_UN* Point;
};
static_assert(offsetof(Entry_Evaluator_UN,X)==0x98);
static_assert(offsetof(Entry_Evaluator_UN,Y)==0x9c);
static_assert(offsetof(Entry_Evaluator_UN,Width)==0xa0);
static_assert(offsetof(Entry_Evaluator_UN,Height)==0xa4);
static_assert(offsetof(Entry_Evaluator_UN,Point)==0xf0);
struct Entry_Player_UN { std::uint8_t Pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(Entry_Player_UN,Id)==0x4c);
struct Entry_Player_Holder_UN { std::uint8_t Pad[0x50]; Entry_Player_UN* Player; };
static_assert(offsetof(Entry_Player_Holder_UN,Player)==0x50);
struct Entry_Context_UN { std::uint8_t Pad[0x58]; Entry_Player_Holder_UN* Context; };
static_assert(offsetof(Entry_Context_UN,Context)==0x58);
struct Mode_Query_UN { void** Vtable; std::uint8_t Pad[0x10]; void* Query; };
static_assert(offsetof(Mode_Query_UN,Vtable)==0);
static_assert(offsetof(Mode_Query_UN,Query)==0x18);
struct Object_Query_UN { std::uint8_t Pad[8]; Entry_Object_UN** Objects; std::int32_t Count; };
static_assert(offsetof(Object_Query_UN,Objects)==8);
static_assert(offsetof(Object_Query_UN,Count)==0x10);
struct Mode_Extent_UN { std::uint8_t Pad[0xc]; float Width,Height; };
static_assert(offsetof(Mode_Extent_UN,Width)==0xc);
static_assert(offsetof(Mode_Extent_UN,Height)==0x10);
struct Path_Element_UN {
    std::uint8_t Pad[0x18];
    std::uint8_t Path[0x30];
    std::int32_t Kind;
    std::uint8_t Pad4c[0x14];
    std::uint32_t Key;
    std::uint32_t Value64;
    float Offset;
};
static_assert(offsetof(Path_Element_UN,Path)==0x18);
static_assert(offsetof(Path_Element_UN,Kind)==0x48);
static_assert(offsetof(Path_Element_UN,Key)==0x60);
static_assert(offsetof(Path_Element_UN,Offset)==0x68);
struct Path_Object_UN { std::uint8_t Pad[0xa8]; void* Paths; };
static_assert(offsetof(Path_Object_UN,Paths)==0xa8);
struct Path_Output_UN {
    std::uint8_t Pad[0x18];
    game_stl::Vector<leaf_h::ToolTipInfo> Keys;
    std::uint8_t Pad30[0x30];
    std::uint32_t Key;
    std::uint32_t Value64;
    std::uint32_t Offset;
};
static_assert(offsetof(Path_Output_UN,Keys)==0x18);
static_assert(offsetof(Path_Output_UN,Key)==0x60);
static_assert(offsetof(Path_Output_UN,Offset)==0x68);
}
namespace leaf {
bool Evaluate_Entry_Position_Proximity_UN(void* self,void* context,double* output) {
    auto* mode=*engine::modes::Manager_Field<Mode_Query_UN*,0x38>();
    float point[3]={0.0f,0.0f,0.0f};
    auto* objects=static_cast<Object_Query_UN*>(Filter_Objects_KX(mode->Query,17,-1,-1,point,0.0f,0x7fffffff,-1));
    if (!objects) return false;
    auto* player=static_cast<Entry_Context_UN*>(context)->Context->Player;
    void* type;
    if (!leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),mode)) {
        game_stl::String name;
        name.Pointer=nullptr;
        game_stl::Construct_Empty(&name);
        Format_String_UA(&name,"Player_%d_Position_Marker",player->Id);
        type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name));
        if (name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    } else {
        const bool defending=reimpl::original<bool(*)(void*,std::int32_t)>(0x14028aec0)(engine::modes::Manager_Field<void,0x0>(),player->Id);
        type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),defending ? "DEFENDING FORCES POSITION" : "ATTACKER ENTRY POSITION");
    }
    auto* evaluator=static_cast<Entry_Evaluator_UN*>(self);
    float x,y;
    if (evaluator->Point) { x=evaluator->Point->X;y=evaluator->Point->Y; }
    else {
        const float two=(2.0f);
        y=evaluator->Height/two+evaluator->Y;
        x=evaluator->Width/two+evaluator->X;
    }
    mode=*engine::modes::Manager_Field<Mode_Query_UN*,0x38>();
    // signature from call site 0x14072e2b6: rcx=mode, rdx=32-byte
    // output storage; r8/r9 volatile after name lookup/free. Slot 63 returns pointer.
    alignas(8) std::uint8_t bounds[32];
    auto* extent=reinterpret_cast<Mode_Extent_UN*(*)(void*,void*)>(mode->Vtable[63])(mode,bounds);
    const auto sqrt_float=foundation::Square_Root;
    const float diagonal=sqrt_float(extent->Height*extent->Height+extent->Width*extent->Width);
    const double scale=static_cast<double>(diagonal)* (2.0);
    for (std::int32_t i=0;i<objects->Count;++i) {
        auto* object=objects->Objects[i];
        if (!object || object->Type!=type) continue;
        const float dy=object->Y-y,dx=object->X-x;
        const double value=1.0-static_cast<double>(sqrt_float(dy*dy+dx*dx))/scale;
        // maxsd selects its second operand for unordered or equal operands.
        *output=*output>value ? *output : value;
    }
    return true;
}
REIMPL_REPLACE(0x14072e0f0, leaf::Evaluate_Entry_Position_Proximity_UN);
bool Copy_Adjusted_Current_Path_UN(void*,void* output) {
    auto* object=static_cast<Path_Object_UN*>(engine::pathfinding::Query().Object);
    if (!object || !object->Paths) return false;
    void* paths=object->Paths;
    auto* current=static_cast<Path_Element_UN*>(collision::Collision_Last_Ticket(paths));
    if (!current) return false;
    auto* first=static_cast<Path_Element_UN*>(Keyed_Record_Find_From_Back(paths,1));
    if (!first) return false;
    const float offset=current->Offset;
    // Original frame reserves 0x50 bytes here; the copied path is 0x48 bytes.
    alignas(8) std::uint8_t storage[0x50];
    auto* path=static_cast<LocomotorSubObject*>(static_cast<void*>(storage));
    reimpl::original<void*(*)(void*,const void*)>(0x14054e4e0)(path,current->Path);
    auto* mode=*engine::modes::Manager_Field<Vtable_Object_UN*,0x38>();
    // signature from call site 0x140676cae: rcx=mode; rdx is vtable
    // scratch; other registers volatile after the path copy. Slot 28 returns eax.
    if (reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode)==1 && current->Kind==1) {
        mode=*engine::modes::Manager_Field<Vtable_Object_UN*,0x38>();
        // signature from call site 0x140676cc8: rcx=mode only; slot 69 returns pointer.
        void* system=reinterpret_cast<void*(*)(void*)>(mode->Vtable[69])(mode);
        if (system) {
            void* group=gameobject::Locomotor_Formation(system,object);
            if (group) {
                if (::tiny::Dword_Field_Equals<0x1d0, 0>(group)) {
                    reinterpret_cast<LocomotorSubObject*>(path)->~LocomotorSubObject();
                    return false;
                }
                Offset_Path_To_Formation_TV(group,current->Path,object,path);
            }
        }
    }
    const float length=Compute_Path_Length_BU(path);
    if (!(offset<0.0f)) path->Extend_Last_Key(offset);
    else {
        const float value=length+offset;
        Trim_Path_To_Distance_CJ(path,0.0f>value ? 0.0f : value);
    }
    Assign_Tooltip_State_UA(output,path);
    auto* destination=static_cast<Path_Output_UN*>(output);
    if (first!=current) {
        float delta[3]={0.0f,0.0f,0.0f};
        Get_Path_Segment_Delta(first,first->Key,delta);
        if (delta[0]!=0.0f || delta[1]!=0.0f || delta[2]!=0.0f) {
            Normalize_Vector3_Fast_BP(delta);
            const auto count=static_cast<std::int32_t>(destination->Keys.Last-destination->Keys.First);
            if (count) {
                auto* position=static_cast<float*>(Get_Entry_Clamped(&destination->Keys,static_cast<std::uint32_t>(count-1)));
                float sum[3]={position[0]+delta[0],position[1]+delta[1],delta[2]+position[2]};
                std::uint32_t zero[3]={0,0,0};
                alignas(8) std::uint8_t key_storage[0x60];
                auto* key=reinterpret_cast<leaf_h::ToolTipInfo*>(leaf_h::Construct_Record52(reinterpret_cast<leaf_h::Record52*>(key_storage),reinterpret_cast<const std::uint32_t*>(sum),zero));
                if (destination->Keys.Last==destination->Keys.End) Insert_Record52_SZ(&destination->Keys,destination->Keys.Last,key);
                else {
                    leaf_h::ToolTipInfo_Assign(destination->Keys.Last,key);
                    ++destination->Keys.Last;
                }
            }
        }
    }
    destination->Key=current->Key;
    destination->Offset=0;
    reinterpret_cast<LocomotorSubObject*>(path)->~LocomotorSubObject();
    return true;
}
REIMPL_REPLACE(0x140676c10, leaf::Copy_Adjusted_Current_Path_UN);
}
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
namespace {
struct Record_Player_Data_UN { std::uint8_t Pad[0x108]; std::uint8_t Special; };
struct Record_Player_UN { std::uint8_t Pad[0x4c]; std::uint32_t Id; std::uint8_t Pad50[0x18]; Record_Player_Data_UN* Data; };
struct Record_Settings_UN {
    game_stl::Vector<std::uint32_t> Events;
    std::uint32_t Value; float Scalar; std::uint32_t OtherValue; std::uint32_t Pad24;
    game_stl::Vector<game_stl::String> Names, Types, Targets;
};
struct Record_Config_UN { std::uint8_t Pad[0x268]; Record_Settings_UN Friendly,Hostile; };
struct Record_Channel_UN { std::uint8_t Pad[0x28]; void* Destination; };
struct Record_Owner_UN { std::uint8_t Pad[0x38]; Record_Channel_UN* Channel; };
struct Posted_Record_UN {
    std::uint32_t Event,Player,Duration,Value; float Scalar; std::uint16_t Flags,Padding;
    game_stl::Vector<game_stl::String> Names;
};
static_assert(offsetof(Record_Player_Data_UN,Special)==0x108);
static_assert(offsetof(Record_Player_UN,Id)==0x4c);
static_assert(offsetof(Record_Player_UN,Data)==0x68);
static_assert(offsetof(Record_Config_UN,Friendly)==0x268);
static_assert(offsetof(Record_Config_UN,Hostile)==0x2d8);
static_assert(offsetof(Record_Settings_UN,Events)==0);
static_assert(offsetof(Record_Settings_UN,Value)==0x18);
static_assert(offsetof(Record_Settings_UN,Scalar)==0x1c);
static_assert(offsetof(Record_Settings_UN,OtherValue)==0x20);
static_assert(offsetof(Record_Settings_UN,Names)==0x28);
static_assert(offsetof(Record_Settings_UN,Types)==0x40);
static_assert(offsetof(Record_Settings_UN,Targets)==0x58);
static_assert(sizeof(Record_Settings_UN)==0x70);
static_assert(offsetof(Record_Channel_UN,Destination)==0x28);
static_assert(offsetof(Record_Owner_UN,Channel)==0x38);
static_assert(offsetof(Posted_Record_UN,Event)==0);
static_assert(offsetof(Posted_Record_UN,Player)==4);
static_assert(offsetof(Posted_Record_UN,Duration)==8);
static_assert(offsetof(Posted_Record_UN,Value)==0xc);
static_assert(offsetof(Posted_Record_UN,Scalar)==0x10);
static_assert(offsetof(Posted_Record_UN,Flags)==0x14);
static_assert(offsetof(Posted_Record_UN,Names)==0x18);
static_assert(sizeof(Posted_Record_UN)==0x30);
void Dispatch_Record_UN(Record_Owner_UN* owner,Posted_Record_UN& record) {
    if (owner->Channel) leaf::Append_Element48_Or_Grow_Entry(owner->Channel->Destination,reinterpret_cast<std::uintptr_t>(&record));
    if (record.Names.First) {
        for (auto* name=record.Names.First;name!=record.Names.Last;++name) game_stl::Tidy(name);
        game_stl::Free_Storage(&record.Names);
    }
}
void Dispatch_Settings_UN(Record_Owner_UN* owner,Record_Player_UN* player,Record_Settings_UN& settings) {
    std::uint32_t index=0;
    do {
        if (index>=static_cast<std::uint64_t>(settings.Events.Last-settings.Events.First)) leaf::Throw_Invalid_Vector_Subscript_RY();
        const auto event=settings.Events.First[index];
        if (event<=10) {
            Posted_Record_UN record;
            record.Event=event;record.Player=player->Id;record.Duration=30;record.Value=0;record.Scalar=0;record.Flags=0;record.Names={};
            game_stl::Vector<game_stl::String>* source=nullptr;
            // Image-relative jump tables 0x14028a028 and 0x14028a050.
            switch (event) {
            case 1: source=&settings.Types; break;
            case 2: record.Value=settings.Value; break;
            case 4: record.Scalar=settings.Scalar; break;
            case 7: case 8: source=&settings.Targets; break;
            case 9: source=&settings.Names; break;
            case 10: record.Value=settings.OtherValue; break;
            default: break;
            }
            // The original's fourth register is dead: 0x14025cbc0 overwrites r9.
            if (source) leaf::Assign_String_Range_TZ(&record.Names,source->First,source->Last);
            Dispatch_Record_UN(owner,record);
        }
        ++index;
    } while (index<static_cast<std::uint64_t>(settings.Events.Last-settings.Events.First));
}
}
namespace leaf {
void Post_Configured_Player_Records_UN(void* self,void* player_pointer,void* config_pointer,std::int32_t mode) {
    if (!player_pointer || !config_pointer) return;
    auto* player=static_cast<Record_Player_UN*>(player_pointer);
    auto* config=static_cast<Record_Config_UN*>(config_pointer);
    auto* owner=static_cast<Record_Owner_UN*>(self);
    if (player->Data && player->Data->Special) return;
    bool friendly_done=false;
    if (Find_Owner_Named_Element_RV(config)==player->Data || mode!=0) {
        if (config->Friendly.Events.Last!=config->Friendly.Events.First) {
            Dispatch_Settings_UN(owner,player,config->Friendly);
            friendly_done=true;
        }
    }
    if (!friendly_done && Find_Owner_Named_Element_RV(config)!=player->Data && mode==0 && config->Hostile.Events.First!=config->Hostile.Events.Last) {
        Dispatch_Settings_UN(owner,player,config->Hostile);
        Posted_Record_UN record;
        record.Event=1;record.Player=player->Id;record.Duration=30;record.Value=0;record.Scalar=0;record.Flags=0;record.Names={};
        Dispatch_Record_UN(owner,record);
    }
    const std::uint8_t hostile=Find_Owner_Named_Element_RV(config)!=player->Data && mode==0;
    Post_Object_Records_LR(self,player,mode,hostile);
}
REIMPL_REPLACE(0x140289a90, leaf::Post_Configured_Player_Records_UN);
}
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
namespace {
struct Named_Value_Type_UN { std::uint8_t Pad[0x24]; std::int32_t Type; };
struct Named_Value_UN { Named_Value_Type_UN* Object; };
struct Named_List_Node_UN { Named_List_Node_UN* Next; std::uint8_t Pad[0x28]; Named_Value_UN* Value; };
struct Named_List_UN { std::uint8_t Pad[0x10]; Named_List_Node_UN* Head; };
struct Named_Collection_UN { std::uint8_t Pad[0x40]; game_stl::Vector<Named_Value_UN*> Type1; std::uint8_t Pad58[0x18]; game_stl::Vector<Named_Value_UN*> Type2; std::uint8_t Pad88[0x18]; game_stl::Vector<Named_Value_UN*> Type0; };
static_assert(offsetof(Named_Value_Type_UN,Type)==0x24);
static_assert(offsetof(Named_Value_UN,Object)==0);
static_assert(offsetof(Named_List_Node_UN,Next)==0);
static_assert(offsetof(Named_List_Node_UN,Value)==0x30);
static_assert(offsetof(Named_List_UN,Head)==0x10);
static_assert(offsetof(Named_Collection_UN,Type1)==0x40);
static_assert(offsetof(Named_Collection_UN,Type2)==0x70);
static_assert(offsetof(Named_Collection_UN,Type0)==0xa0);
void Initialize_Empty_Vector_UN(std::uintptr_t address,std::uintptr_t guard,std::uintptr_t cleanup) {
    const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto* blocks=reinterpret_cast<std::uint8_t* const*>(__readgsqword(0x58));
    const auto epoch=*reinterpret_cast<const std::int32_t*>(blocks[index]+0xd4);
    if (*reimpl::at<std::int32_t>(guard)<=epoch) return;
    reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
    if (*reimpl::at<std::int32_t>(guard)==-1) {
        *reimpl::at<game_stl::Vector<void*>>(address)={};
        reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(cleanup));
        reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));
    }
}
}
namespace leaf {
std::uint32_t Collect_Named_Type_Objects_UN(void* self,const void* names_pointer) {
 if(!self||!names_pointer)return 0;
 auto* p=static_cast<engine::ai::Personality*>(self);auto* names=static_cast<const game_stl::String*>(names_pointer);
 std::string buffer(names->c_str(),names->Size);bool good=true;
 for(char* token=foundation::Tokenize(buffer.data()," \t\r\n,");token;token=foundation::Tokenize(nullptr," \t\r\n,")){
  std::string name=token;auto* owner=engine::ai::Proposal_Registry_Slot();
  auto* list=owner?reinterpret_cast<Named_List_UN*>(Tree_Find_Value_Or_Zero(owner,&name)):nullptr;
  if(!list){good=false;continue;}auto* head=list->Head;
  for(auto* n=head->Next;n!=head;n=n->Next){auto* pair=n->Value;if(!pair||!pair->Object){good=false;continue;}
   auto mode=pair->Object->Type;auto* output=mode==0?&p->Lists[4]:mode==1?&p->Lists[0]:mode==2?&p->Lists[2]:&engine::ai::Unclassified_Personality_Goals();
   void* value=pair;if(output->Last!=output->End)*output->Last++=value;else Insert_Qword_SV(output,output->Last,&value);
  }
 }return good?1u:0u;
}

REIMPL_REPLACE(0x14060fd30, leaf::Collect_Named_Type_Objects_UN);
}
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
using Group_Result_UN=engine::ai::Group_Object_Record;
using Group_Bits_UN=engine::ai::Group_Visited_Bits;
struct Group_Bit_Iterator_UN { std::uint32_t* Word; std::uint64_t Bit; };
struct Object_Group_UN { void* Key; std::uint8_t Pad08[8]; game_stl::Vector<std::int32_t> Indices; std::uint8_t Pad28[0x28]; };
struct Group_Collection_UN {
    std::uint8_t Pad[0x58]; game_stl::Vector<void*> Objects;
    std::uint8_t Pad70[0x78]; game_stl::Vector<Object_Group_UN> Groups;
    std::uint8_t Pad100[8]; void** References;
    std::uint8_t Pad110[0x10]; std::int32_t* States;
    std::uint8_t Pad128[0x70]; std::int32_t Filter;
};
static_assert(sizeof(Group_Result_UN)==16);
static_assert(offsetof(Group_Result_UN,Object)==0);
static_assert(offsetof(Group_Result_UN,Group)==8);
static_assert(offsetof(Group_Bits_UN,Count)==0x18);
static_assert(offsetof(Group_Bit_Iterator_UN,Word)==0);
static_assert(offsetof(Group_Bit_Iterator_UN,Bit)==8);
static_assert(offsetof(Object_Group_UN,Key)==0);
static_assert(offsetof(Object_Group_UN,Indices)==0x10);
static_assert(sizeof(Object_Group_UN)==0x50);
static_assert(offsetof(Group_Collection_UN,Objects)==0x58);
static_assert(offsetof(Group_Collection_UN,Groups)==0xe8);
static_assert(offsetof(Group_Collection_UN,References)==0x108);
static_assert(offsetof(Group_Collection_UN,States)==0x120);
static_assert(offsetof(Group_Collection_UN,Filter)==0x198);
}
namespace leaf {
void* Collect_Group_Objects_UN(void* self,void* key) {
    auto* collection=static_cast<Group_Collection_UN*>(self);
    auto* result=&engine::ai::Group_Objects_Scratch();
    auto* bits=&engine::ai::Group_Visited_Scratch();
    if (result->Last!=result->First) result->Last=result->First;
    if (bits->Count) {
        const auto signed_count=static_cast<std::int64_t>(bits->Count);
        auto* end=signed_count<0 ? bits->Words.First-((~bits->Count>>5)+1) : bits->Words.First+(bits->Count>>5);
        Group_Bit_Iterator_UN first{bits->Words.First,0},last{end,bits->Count&31},output;
        Erase_Bit_Range_SL(bits,&output,&first,&last);
    }
    Resize_Bit_Vector_UB(bits,collection->Objects.Last-collection->Objects.First,0);
    std::uint32_t group_id=0;
    for (std::int32_t i=0;i<static_cast<std::int32_t>(collection->Groups.Last-collection->Groups.First);++i) {
        auto& group=collection->Groups.First[i];
        if (group.Key!=key) continue;
        for (std::int32_t j=0;j<static_cast<std::int32_t>(group.Indices.Last-group.Indices.First);++j) {
            const auto index=static_cast<std::uint64_t>(static_cast<std::int64_t>(group.Indices.First[j]));
            const auto mask=std::uint32_t{1}<<(index&31);
            if (bits->Words.First[index>>5]&mask) continue;
            bits->Words.First[index>>5]|=mask;
            const auto object_index=group.Indices.First[j];
            void* object=collection->Objects.First[object_index];
            if (collection->Filter && !collection->References[object_index] && collection->States[object_index]!=-1) continue;
            Group_Result_UN record;
            record.Object=object;record.Group=group_id; // original does not initialize padding
            if (result->Last!=result->End) { std::memcpy(result->Last,&record,sizeof record);++result->Last; }
            else Insert_Quad_Vector_TB(result,result->Last,&record);
        }
        ++group_id;
    }
    return result;
}
REIMPL_REPLACE(0x1406c0100, leaf::Collect_Group_Objects_UN);
}
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/lua/script/lua_script.hpp"
namespace {
struct Loaded_Script_UN { std::uint8_t Pad[0x58]; void* State; };
struct Lua_Map_Node_UN { Lua_Map_Node_UN* Left; Lua_Map_Node_UN* Parent; Lua_Map_Node_UN* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; luascript::LuaVar* Value; };
static_assert(offsetof(Loaded_Script_UN,State)==0x58);
static_assert(offsetof(Lua_Map_Node_UN,Left)==0);
static_assert(offsetof(Lua_Map_Node_UN,Parent)==8);
static_assert(offsetof(Lua_Map_Node_UN,Right)==0x10);
static_assert(offsetof(Lua_Map_Node_UN,Nil)==0x19);
static_assert(offsetof(Lua_Map_Node_UN,Value)==0x20);
bool Lua_Type_Is_UN(luascript::LuaVar* value,std::uintptr_t type) {
    for (auto* info=value->Get_Type_Info();info;info=info->Parent) if (engine::lua::Type_Matches(info,type)) return true;
    return false;
}
}
namespace leaf {
void Collect_Loaded_Script_Filenames_UN(void* self,void* output) {
    if (!static_cast<Loaded_Script_UN*>(self)->State) return;
    auto* state=static_cast<lua50::lua_State*>(static_cast<Loaded_Script_UN*>(self)->State);
    engine::lua::With_Target_Recovery(state,[&]{
        auto* map=static_cast<luascript::LuaVar*>(Forward_Object58_Flag_Entry(self,const_cast<char*>("_LOADED"),1));
        if(map)map->AddRef();
        engine::lua::With_Reference(map,[&]{
            Resize_Strings_UA(output,0);
            if(!map || !Lua_Type_Is_UN(map,0x140a157e0))return;
            auto* destination=static_cast<game_stl::Vector<game_stl::String>*>(output);
            auto* head=static_cast<Lua_Map_Node_UN*>(static_cast<luascript::LuaMap*>(map)->Head);
            for(auto* node=head->Left;node!=head;) {
                // +0x20 is the module-name KEY, not the module return value.
                auto* item=node->Value;
                if(item && Lua_Type_Is_UN(item,0x140a157d0)) {
                    item->AddRef();
                    engine::lua::With_Reference(item,[&]{
                        engine::lua::Path_Text filename;
                        Find_Lua_Script_File_TN(&static_cast<luascript::LuaString*>(item)->Value,&filename.Value);
                        if(destination->Last==destination->End)Insert_String_Copy_Reallocate_TD(destination,destination->Last,&filename.Value);
                        else {Copy_String_Construct(destination->Last,&filename.Value);++destination->Last;}
                    });
                }
                if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil)node=node->Left;}
                else {auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
            }
        });
    });
}
REIMPL_REPLACE(0x140252160, leaf::Collect_Loaded_Script_Filenames_UN);
}
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
namespace {
struct Grid_List_UN {
    void* Vtable; Grid_List_UN* SentinelNext; void* First; void* Pointer18; void* Pointer20; void* Pointer28;
    std::uint32_t Count,Step; std::int32_t Tag; std::uint32_t Padding; void* Pointer40;
};
struct Grid_List_Allocation_UN { std::uint64_t Count; Grid_List_UN Lists[1]; };
struct Object_Grid_UN { Grid_List_UN* Lists; std::int32_t Width,Height; std::uint32_t Origin[3],Extent[3],Value28,Value2c,Value30; std::uint8_t Flag; };
static_assert(sizeof(Grid_List_UN)==0x48);
static_assert(offsetof(Grid_List_UN,SentinelNext)==8);
static_assert(offsetof(Grid_List_UN,First)==0x10);
static_assert(offsetof(Grid_List_UN,Pointer18)==0x18);
static_assert(offsetof(Grid_List_UN,Pointer20)==0x20);
static_assert(offsetof(Grid_List_UN,Pointer28)==0x28);
static_assert(offsetof(Grid_List_UN,Count)==0x30);
static_assert(offsetof(Grid_List_UN,Step)==0x34);
static_assert(offsetof(Grid_List_UN,Tag)==0x38);
static_assert(offsetof(Grid_List_UN,Pointer40)==0x40);
static_assert(offsetof(Object_Grid_UN,Lists)==0);
static_assert(offsetof(Object_Grid_UN,Width)==8);
static_assert(offsetof(Object_Grid_UN,Height)==0xc);
static_assert(offsetof(Object_Grid_UN,Origin)==0x10);
static_assert(offsetof(Object_Grid_UN,Extent)==0x1c);
static_assert(offsetof(Object_Grid_UN,Value28)==0x28);
static_assert(offsetof(Object_Grid_UN,Value2c)==0x2c);
static_assert(offsetof(Object_Grid_UN,Value30)==0x30);
static_assert(offsetof(Object_Grid_UN,Flag)==0x34);
}
namespace leaf {
std::uint32_t Load_Object_Grid_UN(void* self,void* input) {
    auto* grid=static_cast<Object_Grid_UN*>(self);
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::int32_t index=0;std::uint8_t success=1;
    while (reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if (id==4) {
            void* list=grid->Lists+index;
            success&=static_cast<std::uint8_t>(Load_Membership_List_UC(reader,&list));++index;
        } else if (id==5) {
            while (reader->Open_Micro_Chunk()) {
                // Switch table at 0x1404fa148, decoded from the image.
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&grid->Width,4,nullptr);break;
                case 1: reader->Read(&grid->Height,4,nullptr);break;
                case 2: for (auto& value:grid->Origin) success&=static_cast<std::uint8_t>(reader->Read(&value,4,nullptr));break;
                case 3: for (auto& value:grid->Extent) success&=static_cast<std::uint8_t>(reader->Read(&value,4,nullptr));break;
                case 6: reader->Read(&grid->Value28,4,nullptr);break;
                case 7: reader->Read(&grid->Value2c,4,nullptr);break;
                case 8: reader->Read(&grid->Value30,4,nullptr);break;
                case 9: reader->Read(&grid->Flag,1,nullptr);break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            if (grid->Lists) {
                auto* allocation=reinterpret_cast<Grid_List_Allocation_UN*>(grid->Lists)-0; // array cookie precedes the elements
                allocation=reinterpret_cast<Grid_List_Allocation_UN*>(reinterpret_cast<std::uint64_t*>(allocation)-1);
                for (auto count=allocation->Count;count;) {
                    auto* list=&grid->Lists[--count];
                    engine::modes::Delete_Perception_Object_List(list,0);
                }
                reimpl::call<void>(0x140769ca4,allocation,allocation->Count*0x48+8);
            }
            grid->Lists=nullptr;
            const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Width)*static_cast<std::uint32_t>(grid->Height))));
            const auto maximum=~std::uint64_t{0};
            const auto bytes=count>(maximum-8)/0x48 ? maximum : count*0x48+8;
            auto* allocation=reimpl::call<Grid_List_Allocation_UN*>(0x140769c9c,bytes);
            if (allocation) {
                allocation->Count=count;grid->Lists=allocation->Lists;
                for (std::uint64_t i=0;i<count;++i) {
                    auto* list=&grid->Lists[i];
                    engine::modes::Construct_Perception_List(list,engine::modes::Perception_List_Kind::Objects);
                }
            }
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x1404f9e10, leaf::Load_Object_Grid_UN);
}
#include "game/net/bit_stream.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
namespace {
struct Debug_Script_Node_UN { Debug_Script_Node_UN* Next; Debug_Script_Node_UN* Previous; std::int32_t Id; std::uint32_t Padding; void* Script; };
struct Debug_Script_Bucket_UN { Debug_Script_Node_UN* First; Debug_Script_Node_UN* Last; };
struct Debug_Connection_UN { std::uint8_t Pad[8]; void* Connection; };
static_assert(offsetof(Debug_Script_Node_UN,Previous)==8);
static_assert(offsetof(Debug_Script_Node_UN,Id)==0x10);
static_assert(offsetof(Debug_Script_Node_UN,Script)==0x18);
static_assert(sizeof(Debug_Script_Bucket_UN)==16);
static_assert(offsetof(Debug_Connection_UN,Connection)==8);
}
namespace leaf {
void Process_Execute_Text_Request_UN(void*,void* connection_pointer,void* input) {
    auto* stream=static_cast<BitStreamClass*>(input);
    const auto id=stream->Read_Bits(32);
    game_stl::String text;
    text.Pointer=nullptr;game_stl::Construct_Empty(&text);
    stream->Read_String(*reinterpret_cast<std::string*>(&text));
    Debug_Printf("LuaNetworkDebuggerClass::Process_Execute_Text_Request -- Script ID: %d, %s\012",id,text.c_str());
    const auto seed=(id^0xdeadbeef)&0x7fffffff;
    const auto signed_hash=static_cast<std::int32_t>((seed%127773)*16807-(seed/127773)*2836);
    const auto hash=signed_hash<0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(signed_hash)+0x7fffffff) : signed_hash;
    auto* head=*engine::lua::Instance_Registry_Field<Debug_Script_Node_UN*,0x8>();
    auto* buckets=*engine::lua::Instance_Registry_Field<Debug_Script_Bucket_UN*,0x18>();
    const auto bucket=buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash)) & *engine::lua::Instance_Registry_Field<std::uint64_t,0x30>()];
    auto* node=bucket.Last;
    while (node!=head && node->Id>static_cast<std::int32_t>(id)) {
        if (node==bucket.First) { node=head;break; }
        node=node->Previous;
    }
    if (node==head || node->Id<static_cast<std::int32_t>(id) || !node->Script) {
        Debug_Printf("LuaNetworkDebuggerClass::Process_Execute_Text_Request -- Couldn't find script! Script ID: %d, %s\012",id,text.c_str());
    } else {
        Snapshot_And_Reset_Global_Count_SA();
        game_stl::String response;
        response.Pointer=nullptr;game_stl::Construct_Empty(&response);
        if (!Execute_Console_Line_UI(node->Script,&text,&response)) {
            if (!response.Size) Assign_String_TA(&response,"\015\012  > ",6);
            else {
                const auto* prefix=reimpl::at<const char>(0x14084ea18);
                if (response.Capacity-response.Size<2) Grow_Insert_String_ST(&response,2,0,0,prefix,2);
                else {
                    auto* data=const_cast<char*>(response.c_str());
                    std::memmove(data+2,data,response.Size+1);std::memcpy(data,prefix,2);response.Size+=2;
                }
                if (response.Capacity-response.Size<4) Grow_String_Append_SW(&response,4,0,"\015\012> ",4);
                else { auto* data=const_cast<char*>(response.c_str());std::memcpy(data+response.Size,"\015\012> ",4);response.Size+=4;data[response.Size]=0; }
            }
        } else {
            if (response.Capacity-response.Size<4) Grow_String_Append_SW(&response,4,0,"\015\012> ",4);
            else { auto* data=const_cast<char*>(response.c_str());std::memcpy(data+response.Size,"\015\012> ",4);response.Size+=4;data[response.Size]=0; }
        }
        Copy_Global_Dword_SB();
        auto* packet=static_cast<BitStreamClass*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));
        if (packet) {
            packet->Reset(); // BitStreamClass slot 0
            net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);
            packet->Write_Bits(35,32);packet->Write_Bits(id,32);
            packet->Write_String(*reinterpret_cast<std::string*>(&response));
            leaf::Query_Connection_Reliable(static_cast<Debug_Connection_UN*>(connection_pointer)->Connection,packet,nullptr);
        }
        game_stl::Tidy(&response);
    }
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x14024e870, leaf::Process_Execute_Text_Request_UN);
}
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/foundation/random_hash.hpp"
namespace {
struct Trigger_State_UN { std::uint8_t Pad[0xf4]; std::uint8_t Blocked; std::uint8_t Padf5[0x5b]; std::int32_t Count; };
struct Trigger_Source_UN { void** Vtable; std::uint8_t Pad[0xe8]; Trigger_State_UN* State; };
struct Trigger_Event_UN { void** Vtable; std::uint8_t Pad[0x30]; std::int32_t Id; };
struct Trigger_Events_UN { std::uint8_t Pad[0x1a98]; game_stl::Vector<Trigger_Event_UN*> Events; };
struct Trigger_Owner_UN { std::uint8_t Pad[0x10]; Trigger_Source_UN* Source; Trigger_Events_UN* Configuration; };
static_assert(offsetof(Trigger_State_UN,Blocked)==0xf4);
static_assert(offsetof(Trigger_State_UN,Count)==0x150);
static_assert(offsetof(Trigger_Source_UN,State)==0xf0);
static_assert(offsetof(Trigger_Event_UN,Id)==0x38);
static_assert(offsetof(Trigger_Events_UN,Events)==0x1a98);
static_assert(offsetof(Trigger_Owner_UN,Source)==0x10);
static_assert(offsetof(Trigger_Owner_UN,Configuration)==0x18);
}
namespace leaf {
std::uint32_t Trigger_Random_Eligible_Event_UN(void* self,void* target,std::uint8_t force,std::uintptr_t pass_r9) {
    auto* owner=static_cast<Trigger_Owner_UN*>(self);
    if (!owner->Source || !owner->Configuration || !target) return 0;
    // signature from call site 0x14037d2c1: rcx=source, edx=9,
    // r8b=entry force and r9=untouched entry argument. Slot 2 returns rax.
    void* handler=reinterpret_cast<void*(*)(void*,std::uint32_t,std::uint8_t,std::uintptr_t)>(owner->Source->Vtable[2])(owner->Source,9,force,pass_r9);
    if (!handler) return 0;
    auto* state=owner->Source->State;
    if (!state || (state->Count && state->Blocked && !force)) return 0;
    using GetHeap=void*(*)();using AllocHeap=void*(*)(void*,std::uint32_t,std::uint64_t);
    using ReallocHeap=void*(*)(void*,std::uint32_t,void*,std::uint64_t);using FreeHeap=std::int32_t(*)(void*,std::uint32_t,void*);
    std::int32_t* ids=nullptr;std::int32_t count=0,capacity=0;
    auto& events=owner->Configuration->Events;
    for (auto** cursor=events.First;cursor!=events.Last;++cursor) {
        auto* event=*cursor;
        if (!event || ! ::leaf::Ability_Type_Matches(event,owner->Source,9)
            || !::Query_Object_Slot2_Or_True(event,owner->Source)
            || !static_cast<std::uint8_t>(Check_Mode_Filter_PN(self,event,nullptr))
            || static_cast<std::uint32_t>(Query_Event_State_UB(self,event))!=1) continue;
        // signature from call site 0x14037d3c1: rcx=event, rdx=source,
        // r8=target. Slot 5's AL is tested.
        if (!reinterpret_cast<bool(*)(void*,void*,void*)>(event->Vtable[5])(event,owner->Source,target) || !Is_Faction_Compatible_PJ(owner->Source,event)) continue;
        const auto id=event->Id;
        if (count>=capacity) {
            const auto next=capacity+std::max(capacity/10,10);
            const auto heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            // Allocation flag starts at 0x80000000 and never changes.
            if (!ids) { ids=static_cast<std::int32_t*>((*reimpl::at<AllocHeap>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,static_cast<std::uint64_t>(next)*4));count=0; }
            else { ids=static_cast<std::int32_t*>((*reimpl::at<ReallocHeap>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,ids,static_cast<std::uint64_t>(next)*4));count=std::min(count,next); }
            capacity=next;
        }
        ids[count++]=id;
    }
    std::uint32_t result=0;
    if (count>0) {
        const auto id=ids[count==1 ? 0 : foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,count-1)];
        if (id) {
            // signature from call site 0x14037d5d8: rcx=handler, rdx=target,
            // r8d=0, r9d=id, stack dword=-1; return ignored. Slot 38.
            auto** vtable=*static_cast<void***>(handler);
            reinterpret_cast<void(*)(void*,void*,std::uint32_t,std::int32_t,std::int32_t)>(vtable[38])(handler,target,0,id,-1);
            result=1;
        }
    }
    if (ids) { const auto heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,ids); }
    return result;
}
REIMPL_REPLACE(0x14037d280, leaf::Trigger_Random_Eligible_Event_UN);
}
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include <xmmintrin.h>
namespace {
struct Primitive_Vertex_UN { float X,Y,Z; std::uint32_t Color; float U,V; };
struct Color_Primitive_UN { void** Vtable; std::uint8_t Pad08[0x10]; std::int32_t Kind; std::uint8_t Pad1c[0x10]; float Opacity; std::uint8_t Rectangle; };
struct Primitive_List_UN { Color_Primitive_UN** Objects; std::int32_t Count; };
static_assert(sizeof(Primitive_Vertex_UN)==0x18);
static_assert(offsetof(Primitive_Vertex_UN,X)==0);
static_assert(offsetof(Primitive_Vertex_UN,Y)==4);
static_assert(offsetof(Primitive_Vertex_UN,Z)==8);
static_assert(offsetof(Primitive_Vertex_UN,Color)==0xc);
static_assert(offsetof(Primitive_Vertex_UN,U)==0x10);
static_assert(offsetof(Primitive_Vertex_UN,V)==0x14);
static_assert(offsetof(Color_Primitive_UN,Kind)==0x18);
static_assert(offsetof(Color_Primitive_UN,Opacity)==0x2c);
static_assert(offsetof(Color_Primitive_UN,Rectangle)==0x30);
static_assert(offsetof(Primitive_List_UN,Objects)==0);
static_assert(offsetof(Primitive_List_UN,Count)==8);
std::uint8_t Float_Byte_UN(float value) { return static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(value))); }
}
namespace leaf {
std::int32_t Write_Colored_Primitive_Vertices_UN(std::int32_t count,std::int32_t* next) {
    return engine::graphics::Write_Queued_Primitive_Vertices(count,next);
}
REIMPL_REPLACE(0x14026f880, leaf::Write_Colored_Primitive_Vertices_UN);
}
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
namespace {
struct Widget_Position_UN { std::uint8_t Pad[0xb8]; float X,Y; };
struct Widget_Rectangle_UN { void** Vtable; std::uint8_t Pad[0x88]; };
struct Widget_Layout_UN {
    std::uint8_t Pad[0x10]; game_stl::String Name;
    std::uint8_t Pad30[0x14]; float X,Y,Width;
    std::uint8_t Pad50[0x30]; Widget_Position_UN* Parent;
    std::uint8_t Pad88[0x68]; Widget_Rectangle_UN Left,Middle,Right;
    std::uint32_t RightPixels[4],MiddlePixels[4],LeftPixels[4];
    std::uint8_t Pad2d0[0xcc]; float RightDelta,Zero,Height,Other;
};
static_assert(offsetof(Widget_Position_UN,X)==0xb8);
static_assert(offsetof(Widget_Position_UN,Y)==0xbc);
static_assert(sizeof(Widget_Rectangle_UN)==0x90);
static_assert(offsetof(Widget_Layout_UN,Name)==0x10);
static_assert(offsetof(Widget_Layout_UN,X)==0x44);
static_assert(offsetof(Widget_Layout_UN,Y)==0x48);
static_assert(offsetof(Widget_Layout_UN,Width)==0x4c);
static_assert(offsetof(Widget_Layout_UN,Parent)==0x80);
static_assert(offsetof(Widget_Layout_UN,Left)==0xf0);
static_assert(offsetof(Widget_Layout_UN,Middle)==0x180);
static_assert(offsetof(Widget_Layout_UN,Right)==0x210);
static_assert(offsetof(Widget_Layout_UN,RightPixels)==0x2a0);
static_assert(offsetof(Widget_Layout_UN,MiddlePixels)==0x2b0);
static_assert(offsetof(Widget_Layout_UN,LeftPixels)==0x2c0);
static_assert(offsetof(Widget_Layout_UN,RightDelta)==0x39c);
static_assert(offsetof(Widget_Layout_UN,Zero)==0x3a0);
static_assert(offsetof(Widget_Layout_UN,Height)==0x3a4);
static_assert(offsetof(Widget_Layout_UN,Other)==0x3a8);
}
namespace leaf {
void Refresh_Three_Part_Widget_UN(void* self) {engine::ui::Rebuild_Combobox(self);}
REIMPL_REPLACE(0x1401e7b30, leaf::Refresh_Three_Part_Widget_UN);
}
#include "game/datapack/dp_f/special_ability_data_pack.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/statics/tiny_templates.hpp"
namespace {
template<class T> void Free_Dynamic_Array_UN(DynamicVectorClass<T>& vector) {
    if (!vector.Vector) return;
    if (vector.IsAllocated) {
        using GetHeap=void*(*)();using FreeHeap=std::int32_t(*)(void*,std::uint32_t,void*);
        auto* heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Vector);
    } else reimpl::call<void>(0x140769c94,vector.Vector,std::uint64_t{0});
    vector.VectorMax=0;vector.Vector=nullptr;vector.ActiveCount=0;
}
void Release_Ability_Reference_UN(std::uint64_t pointer) {
    if (!pointer) return;
    void* object=reinterpret_cast<void*>(pointer);
    // signature from call sites 0x14055dd60/72 and 0x14055ddee/e00:
    // rcx=smart-pointer object only, slot 1 release; result ignored.
    reinterpret_cast<void(*)(void*)>((*static_cast<void***>(object))[1])(object);
}
void Free_Ability_Vector_UN(std::uint64_t& first) { game_stl::Free_Storage(reinterpret_cast<game_stl::Vector<std::uint32_t>*>(&first)); }
}
namespace leaf {
void Destroy_Special_Ability_Data_UN(void* self) {
    auto* pack=static_cast<SpecialAbilityDataPackClass*>(self);
    datapack::Install_Special_Ability_Data_Table(pack);
    pack->Value_88=0;pack->Value_f8=pack->Value_f0;pack->Value_120=pack->Value_118;
    pack->Value_90=0;pack->Value_98=0;pack->Value_9a=0;pack->Value_e0=0;pack->Value_e8=0;
    pack->Value_108=0;pack->Value_110=0;pack->Value_130=0;
    pack->Name_168=0;
    auto* name=reinterpret_cast<game_stl::String*>(&pack->Name_158);
    const_cast<char*>(name->c_str())[0]=0;
    pack->Value_178=0x3fffff;
    Tidy_Texture_References_OU(&pack->Effects_1a8);
    Free_Dynamic_Array_UN(pack->Objects_1c0);
    Free_Dynamic_Array_UN(pack->Ints_1d8);
    Free_Dynamic_Array_UN(pack->Ints_1f0);
    pack->Value_188=pack->Value_180;
    pack->Value_13c[1]=0xffffffff;pack->Value_150=0;pack->Value_208=0;pack->Value_210=0;
    pack->Value_214[0]=0;pack->Value_214[1]=0;pack->Value_228=0;pack->Value_220=0;pack->Value_22c=0;
    pack->Value_230=0;pack->Value_21c=0;
    // +0x258 is the low dword of Value_238[4].
    pack->Value_238[4]&=0xffffffff00000000ull;
    pack->Value_17c=0;pack->Value_238[7]=0;pack->Value_278=-1;pack->Value_280=0;pack->Value_288=-1;
    pack->Value_28c=0;pack->Value_2a4=0;
    leaf_f::Float4_From_Byte_Args(pack->Color_2a8,0,0,0,255);
    pack->Value_350=pack->Value_348;
    pack->Value_2c4[0]=0x3fffff;pack->Value_2c4[1]=0;pack->Value_2b8=0;pack->Value_2c0=0;
    pack->Value_2cc[0]=0;pack->Value_2cc[1]=0;pack->Value_2d4=0;pack->Value_2d8=0;
    pack->Value_2e0=0;pack->Value_2e4=0x3fffff;pack->Value_2e8=0x3fffff;
    pack->Value_318=0;pack->Value_338=-1;
    // Shared header leaves these three reset dwords opaque at +0x320.
    struct Reset_Count_UN { std::uint64_t Pointer; std::uint32_t Count; };
    static_assert(offsetof(Reset_Count_UN,Pointer)==0);static_assert(offsetof(Reset_Count_UN,Count)==8);
    auto* reset=reinterpret_cast<Reset_Count_UN*>(pack->Pad_320);reset->Pointer=0;reset->Count=0;
    pack->Value_33c[0]=0;pack->Value_33c[1]=0;pack->Value_344=0;pack->Value_370=0;
    pack->Value_374[0]=0x3fffff;pack->Value_374[1]=0;pack->Value_390=0;pack->Value_398=0x3fffff;
    pack->Value_39c[0]=0x3fffff;pack->Value_39c[1]=0;pack->Value_3a4[0]=0;pack->Value_3a4[1]=0;
    pack->Value_3ac[0]=0;pack->Value_3ac[1]=0;pack->Value_3b4=0;
    Release_Ability_Reference_UN(pack->Value_388);Release_Ability_Reference_UN(pack->Value_380);
    if (pack->Value_348) Free_Ability_Vector_UN(pack->Value_348);
    tiny::Do_Nothing();
    Release_Ability_Reference_UN(pack->Value_238[6]);Release_Ability_Reference_UN(pack->Value_238[5]);
    engine::modes::Install_Vector_Table(&pack->Ints_1f0,engine::modes::Vector_Kind::Indices);Free_Dynamic_Array_UN(pack->Ints_1f0);
    engine::modes::Install_Vector_Table(&pack->Ints_1d8,engine::modes::Vector_Kind::Indices);Free_Dynamic_Array_UN(pack->Ints_1d8);
    engine::modes::Install_Vector_Table(&pack->Objects_1c0,engine::modes::Vector_Kind::Object_Pointers);Free_Dynamic_Array_UN(pack->Objects_1c0);
    datapack::Install_Special_Ability_Effects_Table(&pack->Effects_1a8);Tidy_Texture_References_OU(&pack->Effects_1a8);
    if (pack->Value_180) Free_Ability_Vector_UN(pack->Value_180);
    game_stl::Tidy(name);
    if (pack->Value_118) Free_Ability_Vector_UN(pack->Value_118);
    if (pack->Value_f0) Free_Ability_Vector_UN(pack->Value_f0);
    engine::ability::Destroy_Key_List_Map(&pack->Value_a0);
    engine::ability::Destroy_Nested_List_Map(&pack->Value_48);
    Destroy_Ability_Manager_TX(&pack->Manager_08);
}
REIMPL_REPLACE(0x14055da50, leaf::Destroy_Special_Ability_Data_UN);
}
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/identity_map.hpp"
namespace {
struct Loaded_Name_Node_UN;
struct Loaded_Name_Bucket_UN { Loaded_Name_Node_UN* First;Loaded_Name_Node_UN* Last; };
struct Loaded_Name_Map_UN { std::uint32_t Flags;float Load;Loaded_Name_Node_UN* Head;std::uint64_t Count;game_stl::Vector<Loaded_Name_Bucket_UN> Buckets;std::uint64_t Mask,BucketCount; };
struct Loaded_Name_Node_UN { Loaded_Name_Node_UN* Next;Loaded_Name_Node_UN* Previous;game_stl::String Key;foundation::IdentityMap Values; };
struct Loaded_Name_Search_UN { Loaded_Name_Node_UN* Before;Loaded_Name_Node_UN* Found; };
static_assert(sizeof(Loaded_Name_Map_UN)==0x40);
static_assert(offsetof(Loaded_Name_Map_UN,Flags)==0);
static_assert(offsetof(Loaded_Name_Map_UN,Load)==4);
static_assert(offsetof(Loaded_Name_Map_UN,Head)==8);
static_assert(offsetof(Loaded_Name_Map_UN,Count)==0x10);
static_assert(offsetof(Loaded_Name_Map_UN,Buckets)==0x18);
static_assert(offsetof(Loaded_Name_Map_UN,Mask)==0x30);
static_assert(offsetof(Loaded_Name_Map_UN,BucketCount)==0x38);
static_assert(offsetof(Loaded_Name_Node_UN,Next)==0);
static_assert(offsetof(Loaded_Name_Node_UN,Previous)==8);
static_assert(offsetof(Loaded_Name_Node_UN,Key)==0x10);
static_assert(offsetof(Loaded_Name_Node_UN,Values)==0x30);
static_assert(sizeof(Loaded_Name_Node_UN)==0x70);
void Initialize_Loaded_Map_UN(Loaded_Name_Map_UN& map,std::size_t node_size) {
    // Only the hasher byte is initialized; bytes 1..3 are padding.
    reinterpret_cast<std::uint8_t*>(&map.Flags)[0]=0;
    map.Count=0;map.Head=reimpl::call<Loaded_Name_Node_UN*>(0x140769c58,node_size);
    map.Buckets={};map.Mask=7;map.BucketCount=8;
    map.Head->Next=map.Head;map.Head->Previous=map.Head;map.Load=1.0f;
    leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(map.Head));
}
void Tidy_Loaded_Map_UN(void* map) { foundation::Destroy_Trivial_Hash_Map32(map); }
}
namespace leaf {
std::uint32_t Load_Named_Value_Maps_UN(void* input) {
    auto* reader=static_cast<ChunkReaderClass*>(input);
    auto* names=static_cast<game_stl::Vector<game_stl::String>*>(engine::ai::Player_Hint_Names_Vector());
    auto* maps=static_cast<game_stl::Vector<Loaded_Name_Map_UN>*>(engine::ai::Player_Hint_Maps_Vector());
    Resize_Strings_UA(names,0);
    leaf::Resize_Player_Hint_Maps_JH(maps,0);
    std::uint8_t success=1;
    while (reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if (id==0x20002) {
            while (reader->Open_Micro_Chunk()) {
                game_stl::String empty;empty.Pointer=nullptr;game_stl::Construct_Empty(&empty);
                if (names->Last!=names->End) { std::memcpy(names->Last,&empty,sizeof empty);++names->Last; }
                else { Insert_String_Move_Reallocate_TD(names,names->Last,&empty);game_stl::Tidy(&empty); }
                if (reader->Cur_Micro_Chunk_Id()!=0) success=0;
                else reader->Read_String(reinterpret_cast<std::string*>(names->Last-1),nullptr);
                reader->Close_Micro_Chunk();
            }
        } else if (id==0x20003) {
            Loaded_Name_Map_UN temporary;
            Initialize_Loaded_Map_UN(temporary,0x70);
            Loaded_Name_Node_UN* current=nullptr;
            if (maps->Last!=maps->End) {
                auto* destination=maps->Last;
                destination->Flags=temporary.Flags;destination->Load=temporary.Load;destination->Count=0;destination->Head=nullptr;
                destination->Head=reimpl::call<Loaded_Name_Node_UN*>(0x140769c58,std::uint64_t{0x70});
                destination->Head->Next=destination->Head;destination->Head->Previous=destination->Head;
                destination->Buckets={};
                Assign_Qword_Storage_KO(&destination->Buckets,16,reinterpret_cast<std::uint64_t>(destination->Head));
                auto* old_head=destination->Head;auto old_buckets=destination->Buckets;
                destination->Head=temporary.Head;destination->Count=temporary.Count;destination->Buckets=temporary.Buckets;
                destination->Mask=temporary.Mask;destination->BucketCount=temporary.BucketCount;++maps->Last;
                game_stl::Deallocate_Bytes(old_buckets.First,static_cast<std::uint64_t>(old_buckets.Last-old_buckets.First)*16);
                reimpl::original<void(*)(void*,void*)>(0x1404da170)(&temporary.Head,old_head);
                reimpl::call<void>(0x140769c94,old_head,std::uint64_t{0x70});
            } else {
                Insert_Name_Map64_SM(maps,maps->Last,&temporary);
                game_stl::Deallocate_Bytes(temporary.Buckets.First,static_cast<std::uint64_t>(temporary.Buckets.Last-temporary.Buckets.First)*16);
                reimpl::original<void(*)(void*,void*)>(0x1404da170)(&temporary.Head,temporary.Head);
                reimpl::call<void>(0x140769c94,temporary.Head,std::uint64_t{0x70});
            }
            while (reader->Open_Chunk()) {
                const auto nested=reader->Cur_Chunk_Id();
                if (nested==0x20004) {
                    while (reader->Open_Micro_Chunk()) {
                        game_stl::String name;name.Pointer=nullptr;game_stl::Construct_Empty(&name);
                        if (reader->Cur_Micro_Chunk_Id()!=1) success=0;
                        else reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);
                        if (name.Size) {
                            Loaded_Name_Map_UN values;
                            Initialize_Loaded_Map_UN(values,0x20);
                            game_stl::String key;Copy_String_Construct(&key,&name);
                            Loaded_Name_Map_UN moved;Move_Small_Hash_Map_KZ(&moved,&values);
                            auto* map=maps->Last-1;
                            const auto hash=static_cast<std::uint64_t>(reimpl::original<std::int64_t(*)(std::uint64_t,const std::string*)>(0x14011f9c0)(reinterpret_cast<std::uint64_t>(map),reinterpret_cast<const std::string*>(&key)));
                            Loaded_Name_Search_UN search;
                            Find_String_Bucket_Range_KZ_Entry(map,&search,&key,hash);
                            current=search.Found;
                            if (!current) {
                                if (map->Count==0x249249249249249ull) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x140800768));
                                current=reimpl::call<Loaded_Name_Node_UN*>(0x140769c58,std::uint64_t{0x70});
                                std::memcpy(&current->Key,&key,sizeof key);game_stl::Construct_Empty(&key);
                                Move_Small_Hash_Map_KZ(&current->Values,&moved);
                                const float size=static_cast<float>(map->Count+1),buckets=static_cast<float>(map->BucketCount);
                                if (size/buckets>map->Load) {
                                    Grow_Name_Hash_QB(map);
                                    Loaded_Name_Search_UN new_search;
                                    auto* result=static_cast<Loaded_Name_Search_UN*>(Find_String_Bucket_Range_KZ_Entry(map,&new_search,&current->Key,hash));
                                    search=*result;
                                }
                                auto* before=search.Before;auto* previous=before->Previous;
                                ++map->Count;current->Next=before;current->Previous=previous;previous->Next=current;before->Previous=current;
                                auto& bucket=map->Buckets.First[hash&map->Mask];
                                if (bucket.First==map->Head) { bucket.First=current;bucket.Last=current; }
                                else if (bucket.First==before) bucket.First=current;
                                else if (bucket.Last==previous) bucket.Last=current;
                            }
                            Tidy_Loaded_Map_UN(&moved);game_stl::Tidy(&key);Tidy_Loaded_Map_UN(&values);
                        }
                        reader->Close_Micro_Chunk();game_stl::Tidy(&name);
                    }
                } else if (nested==0x20005) {
                    auto* values=&current->Values;
                    std::uint8_t inner=1;
                    if (!values || !reader) inner=0;
                    else {
                        foundation::clear_identity_map(values);
                        while (reader->Open_Chunk()) {
                            std::uint32_t key=0;double value=0;
                            while (reader->Open_Micro_Chunk()) {
                                const auto micro=reader->Cur_Micro_Chunk_Id();
                                if (micro==1) reader->Read(&key,4,nullptr);
                                else if (micro==2) reader->Read(&value,8,nullptr);
                                reader->Close_Micro_Chunk();
                            }
                            if (inner) {
                                struct Insert_Result { foundation::IdentityNode* Node;std::uint64_t Padding; } result;
                                auto* inserted=static_cast<Insert_Result*>(Insert_Integer_Pointer_QL(values,&result,&key));
                                std::memcpy(&inserted->Node->value,&value,8);
                            }
                            inner&=static_cast<std::uint8_t>(reader->Close_Chunk());
                        }
                    }
                    success&=inner;
                } else success=0;
                reader->Close_Chunk();
            }
        } else success=0;
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x1404e2a90, leaf::Load_Named_Value_Maps_UN);
}
namespace {
struct Collision_Payload_UN { std::uint32_t Flags;float StartX,StartY,EndX,EndY;std::uint32_t Pad14;float RadiusX,RadiusY,AxisX,AxisY;std::uint8_t Pad28[0x30];std::uint32_t Id; };
struct Moving_Collision_Node_UN { float X,Y,Width,Height;Moving_Collision_Node_UN* Left;Moving_Collision_Node_UN* Right;Collision_Payload_UN* Payload; };
struct Collision_Tree_UN { std::uint8_t Pad[0x18];Moving_Collision_Node_UN* Root;std::uint32_t Pad20,StartTime,EndTime; };
struct Collision_Query_UN { float RadiusX,RadiusY,AxisX,AxisY;std::uint8_t Pad10[0x10];float StartTime,EndTime;std::uint32_t Excluded1,Excluded2;game_stl::Vector<std::uint32_t>* Excluded;std::uint8_t Pad38[8];game_stl::Vector<std::uint32_t>* Output; };
struct Collision_Deque_UN;
struct Collision_Proxy_UN { Collision_Deque_UN* Owner;void* Iterator; };
struct Collision_Deque_UN { Collision_Proxy_UN* Proxy;Moving_Collision_Node_UN*** Blocks;std::uint64_t BlockCount,Offset,Count; };
static_assert(offsetof(Collision_Payload_UN,Flags)==0);
static_assert(offsetof(Collision_Payload_UN,StartX)==4);
static_assert(offsetof(Collision_Payload_UN,StartY)==8);
static_assert(offsetof(Collision_Payload_UN,EndX)==0xc);
static_assert(offsetof(Collision_Payload_UN,EndY)==0x10);
static_assert(offsetof(Collision_Payload_UN,RadiusX)==0x18);
static_assert(offsetof(Collision_Payload_UN,RadiusY)==0x1c);
static_assert(offsetof(Collision_Payload_UN,AxisX)==0x20);
static_assert(offsetof(Collision_Payload_UN,AxisY)==0x24);
static_assert(offsetof(Collision_Payload_UN,Id)==0x58);
static_assert(offsetof(Moving_Collision_Node_UN,X)==0);
static_assert(offsetof(Moving_Collision_Node_UN,Y)==4);
static_assert(offsetof(Moving_Collision_Node_UN,Width)==8);
static_assert(offsetof(Moving_Collision_Node_UN,Height)==0xc);
static_assert(offsetof(Moving_Collision_Node_UN,Left)==0x10);
static_assert(offsetof(Moving_Collision_Node_UN,Right)==0x18);
static_assert(offsetof(Moving_Collision_Node_UN,Payload)==0x20);
static_assert(offsetof(Collision_Tree_UN,Root)==0x18);
static_assert(offsetof(Collision_Tree_UN,StartTime)==0x24);
static_assert(offsetof(Collision_Tree_UN,EndTime)==0x28);
static_assert(offsetof(Collision_Query_UN,RadiusX)==0);
static_assert(offsetof(Collision_Query_UN,RadiusY)==4);
static_assert(offsetof(Collision_Query_UN,AxisX)==8);
static_assert(offsetof(Collision_Query_UN,AxisY)==0xc);
static_assert(offsetof(Collision_Query_UN,StartTime)==0x20);
static_assert(offsetof(Collision_Query_UN,EndTime)==0x24);
static_assert(offsetof(Collision_Query_UN,Excluded1)==0x28);
static_assert(offsetof(Collision_Query_UN,Excluded2)==0x2c);
static_assert(offsetof(Collision_Query_UN,Excluded)==0x30);
static_assert(offsetof(Collision_Query_UN,Output)==0x40);
static_assert(offsetof(Collision_Deque_UN,Proxy)==0);
static_assert(offsetof(Collision_Deque_UN,Blocks)==8);
static_assert(offsetof(Collision_Deque_UN,BlockCount)==0x10);
static_assert(offsetof(Collision_Deque_UN,Offset)==0x18);
static_assert(offsetof(Collision_Deque_UN,Count)==0x20);
static_assert(sizeof(Collision_Deque_UN) == 40);
static_assert(sizeof(Collision_Proxy_UN) == 16);
Collision_Deque_UN* collision_deque_current = nullptr;

void Release_Collision_Deque_UN(Collision_Deque_UN* deque) noexcept {
    if (!deque) return;
    leaf::Clear_Owned_Pointer_Table_Entry(deque);
    auto* proxy = deque->Proxy;
    deque->Proxy = nullptr;
    foundation::Deallocate_Sized(proxy, 16);
}

struct Collision_Deque_Owner_UN {
    Collision_Deque_UN Value{};
    Collision_Deque_Owner_UN() {
        auto* proxy = static_cast<Collision_Proxy_UN*>(foundation::Allocate(16));
        proxy->Iterator = nullptr;
        Value.Proxy = proxy;
        proxy->Owner = &Value;
        collision_deque_current = &Value;
    }
    ~Collision_Deque_Owner_UN() {
        Release_Collision_Deque_UN(&Value);
        collision_deque_current = nullptr;
    }
};
}
namespace collision {
void* Moving_Query_Deque() {
    static Collision_Deque_Owner_UN owner;
    return &owner.Value;
}
void* Peek_Moving_Query_Deque() noexcept { return collision_deque_current; }
void Shutdown_Moving_Query_Deque() noexcept {
    Release_Collision_Deque_UN(collision_deque_current);
}
}
namespace leaf {
std::uint32_t Query_Moving_Ellipse_Collisions_UN(void* self,void* query_pointer,const float* start,const float* end) {
    auto* tree=static_cast<Collision_Tree_UN*>(self);
    auto* query=static_cast<Collision_Query_UN*>(query_pointer);
    auto* deque=static_cast<Collision_Deque_UN*>(collision::Moving_Query_Deque());
    if (!tree->Root) return 0;
    const auto excluded1=query->Excluded1,excluded2=query->Excluded2;
    auto* output=query->Output;
    const float radius=query->RadiusX>query->RadiusY ? query->RadiusX : query->RadiusY;
    if (output) Resize_Zero_Dwords_UA(output,0);
    auto* excluded=query->Excluded;
    float first=0,last=1;
    if (tree->EndTime!=tree->StartTime) {
        const auto span=static_cast<float>(static_cast<std::uint32_t>(tree->EndTime-tree->StartTime));
        const auto clamp=[](float f) {return 0.0f>f ? 0.0f : (1.0f<f ? 1.0f : f);};
        first=clamp((query->StartTime-static_cast<float>(tree->StartTime))/span);
        last=clamp((query->EndTime-static_cast<float>(tree->StartTime))/span);
    }
    const float x=(start[0]<end[0] ? start[0] : end[0])-radius;
    const float y=(start[1]<end[1] ? start[1] : end[1])-radius;
    const float width=((start[0]>end[0] ? start[0] : end[0])+radius)-x;
    const float height=((start[1]>end[1] ? start[1] : end[1])+radius)-y;
    Collision_Deque_UN fresh{};
    fresh.Proxy=static_cast<Collision_Proxy_UN*>(foundation::Allocate(16));
    fresh.Proxy->Iterator=nullptr;fresh.Proxy->Owner=&fresh;
    if (deque->Count) { deque->Count=0;deque->Offset=0; }
    for (auto count=deque->BlockCount;count;) {
        auto* block=deque->Blocks[--count];
        if (block) foundation::Deallocate_Sized(block,16);
    }
    if (deque->Blocks) game_stl::Deallocate_Bytes(deque->Blocks,deque->BlockCount*8);
    auto* old_proxy=deque->Proxy;
    deque->Proxy=fresh.Proxy;deque->Proxy->Owner=deque;
    if (old_proxy) old_proxy->Owner=&fresh;
    deque->Blocks=fresh.Blocks;deque->BlockCount=fresh.BlockCount;deque->Offset=fresh.Offset;deque->Count=fresh.Count;
    foundation::Deallocate_Sized(old_proxy,16);
    Deque_Push_Qword_TX(deque,reinterpret_cast<const std::uint64_t*>(&tree->Root));
    std::uint32_t flags=0;
    const auto sqrt_float=foundation::Square_Root;
    const auto abs_double=foundation::Absolute;
    const auto sqrt_double=foundation::Square_Root_Double;
    while (deque->Count) {
        const auto position=deque->Offset+deque->Count-1;
        auto* node=deque->Blocks[(position>>1)&(deque->BlockCount-1)][position&1];
        if (!--deque->Count) deque->Offset=0;
        auto* payload=node->Payload;
        if (!payload) {
            const auto intersects=[&](const Moving_Collision_Node_UN* n) {return n->X+n->Width>x && n->Y+n->Height>y && width+x>n->X && height+y>n->Y;};
            if (intersects(node->Right)) Deque_Push_Qword_TX(deque,reinterpret_cast<const std::uint64_t*>(&node->Right));
            if (intersects(node->Left)) Deque_Push_Qword_TX(deque,reinterpret_cast<const std::uint64_t*>(&node->Left));
            continue;
        }
        const auto id=payload->Id;
        if (id==excluded1 || id==excluded2) continue;
        bool skip=false;
        if (excluded) for (auto* p=excluded->First;p!=excluded->Last;++p) if (*p==id) {skip=true;break;}
        if (skip) continue;
        float ax=payload->StartX-start[0],ay=payload->StartY-start[1];
        const auto mask=payload->Flags;
        double length=static_cast<double>(sqrt_float(ax*ax+ay*ay));
        if (length!=0.0) {ax=static_cast<float>(static_cast<double>(ax)/length);ay=static_cast<float>(static_cast<double>(ay)/length);}
        float bx=payload->EndX-end[0],by=payload->EndY-end[1];
        length=static_cast<double>(sqrt_float(bx*bx+by*by));
        if (length!=0.0) {bx=static_cast<float>(static_cast<double>(bx)/length);by=static_cast<float>(static_cast<double>(by)/length);}
        const float qa=static_cast<float>(abs_double(static_cast<double>(ax*query->AxisX+ay*query->AxisY)));
        const float qb=static_cast<float>(abs_double(static_cast<double>(bx*query->AxisX+by*query->AxisY)));
        const float rx=payload->RadiusX,ry=payload->RadiusY;
        const float qasq=qa*qa,qbsq=qb*qb;
        const float query_start=(1.0f-qasq)*query->RadiusY+qasq*query->RadiusX;
        const float query_end=(1.0f-qbsq)*query->RadiusY+qbsq*query->RadiusX;
        const float pa=static_cast<float>(abs_double(static_cast<double>(ax*payload->AxisX+ay*payload->AxisY)));
        const float pb=static_cast<float>(abs_double(static_cast<double>(bx*payload->AxisX+by*payload->AxisY)));
        const float pasq=pa*pa,pbsq=pb*pb;
        const double radius_start=static_cast<double>(((1.0f-pasq)*ry+rx*pasq)+query_start);
        const double radius_delta=static_cast<double>(((1.0f-pbsq)*ry+rx*pbsq)+query_end)-radius_start;
        const double px=static_cast<double>(first)*payload->EndX+(1.0-static_cast<double>(first))*payload->StartX;
        const double py=static_cast<double>(first)*payload->EndY+(1.0-static_cast<double>(first))*payload->StartY;
        const double dx=static_cast<double>(start[0])-px,dy=static_cast<double>(start[1])-py;
        const double vx=(static_cast<double>(end[0])-static_cast<double>(start[0]))-((static_cast<double>(last)*payload->EndX+(1.0-static_cast<double>(last))*payload->StartX)-px);
        const double vy=(static_cast<double>(end[1])-static_cast<double>(start[1]))-((static_cast<double>(last)*payload->EndY+(1.0-static_cast<double>(last))*payload->StartY)-py);
        const double a=(vx*vx+vy*vy)-radius_delta*radius_delta;
        const double c=(dx*dx+dy*dy)-radius_start*radius_start;
        const double b=(dx*vx+dy*vy)*2.0-(radius_start*2.0)*radius_delta;
        bool hit=true;
        if (a==0.0) {
            if (b==0.0) hit=0.0>=c; // unordered is rejected by the original jb
            else { const double t=-c/b;if ((b<0.0 && t>1.0) || (b>0.0 && t<0.0)) hit=false; }
        } else {
            const double discriminant=b*b-(a*4.0)*c;
            if (discriminant<0.0 || discriminant==0.0) {if (!(a<0.0)) hit=false;}
            else {
                const double inverse=1.0/(a*2.0),root=sqrt_double(discriminant);
                const double upper=(root-b)*inverse,lower=(-b-root)*inverse;
                if (a>0.0) {if (upper<0.0 || lower>1.0) hit=false;}
                else if (!(upper>0.0) && lower>=1.0) hit=false;
            }
        }
        if (!hit) continue;
        flags|=mask;
        if (output) {
            if (output->Last!=output->End) *output->Last++=id;
            else Insert_Dword_Reallocate_TA(output,output->Last,&id);
        }
    }
    return flags;
}
REIMPL_REPLACE(0x1406b24f0, leaf::Query_Moving_Ellipse_Collisions_UN);
}
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
namespace {
struct Diagnostics_Font_UN { std::uint8_t Pad[0xc];std::int32_t Height; };
struct Diagnostics_Overlay_UN { std::uint8_t Enabled;std::uint8_t Pad01[7];Diagnostics_Font_UN* Font;DynamicVectorClass<void*> Lines;std::int32_t Used,Rate; };
struct Diagnostics_Resends_UN { std::uint8_t Pad[0x5c];std::int32_t Count; };
struct Diagnostics_Connection_UN { std::int32_t State;std::uint8_t Pad04[0xc];const char* Name;std::uint8_t Pad18[8];Diagnostics_Resends_UN* Statistics;std::uint8_t Pad28[0x18];std::uint8_t Address[0x10]; };
static_assert(offsetof(Diagnostics_Font_UN,Height)==0xc);
static_assert(offsetof(Diagnostics_Overlay_UN,Enabled)==0);
static_assert(offsetof(Diagnostics_Overlay_UN,Font)==8);
static_assert(offsetof(Diagnostics_Overlay_UN,Lines)==0x10);
static_assert(offsetof(Diagnostics_Overlay_UN,Used)==0x28);
static_assert(offsetof(Diagnostics_Overlay_UN,Rate)==0x2c);
static_assert(offsetof(Diagnostics_Resends_UN,Count)==0x5c);
static_assert(offsetof(Diagnostics_Connection_UN,State)==0);
static_assert(offsetof(Diagnostics_Connection_UN,Name)==0x10);
static_assert(offsetof(Diagnostics_Connection_UN,Statistics)==0x20);
static_assert(offsetof(Diagnostics_Connection_UN,Address)==0x40);
std::int32_t Draw_Diagnostics_Wide_UN(Diagnostics_Overlay_UN* overlay,std::uintptr_t text,std::uint64_t size,std::int32_t x,std::int32_t y,const float* color) {
    game_stl::WString wide;wide.Pointer=nullptr;wide.Size=0;wide.Capacity=7;
    leaf::Assign_Wide_Text_TC(&wide,reimpl::at<const wchar_t>(text),size);
    float copied[4];auto* result=leaf::Copy_Float4(copied,color);
    leaf::Cache_Positioned_Text_UG(overlay,&wide,x,y,result);
    const auto height=overlay->Font->Height;game_stl::Tidy(&wide);return height;
}
std::int32_t Draw_Diagnostics_Narrow_UN(Diagnostics_Overlay_UN* overlay,const char* text,bool ansi,std::int32_t x,std::int32_t y,const float* color) {
    game_stl::String narrow;narrow.Pointer=nullptr;game_stl::Construct_Empty(&narrow);
    leaf::Assign_String_TA(&narrow,text,std::strlen(text));
    game_stl::WString wide;
    if (ansi) leaf::Convert_Ansi_Wide_UC(&wide,&narrow);
    else leaf::Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));
    game_stl::Tidy(&narrow);
    float copied[4];auto* result=leaf::Copy_Float4(copied,color);
    leaf::Cache_Positioned_Text_UG(overlay,&wide,x,y,result);
    const auto height=overlay->Font->Height;game_stl::Tidy(&wide);return height;
}
void Diagnostics_Graph_UN(char* graph,std::int32_t first,std::int32_t second,std::int32_t rate) {
    std::memset(graph,0,128);std::memcpy(graph,"|----------------------------------------\000",42);
    const auto quotient=[&](std::int32_t value) {return static_cast<std::int32_t>(static_cast<std::uint32_t>(value)*40-2)/rate;};
    const auto raw=quotient(first);auto fill=quotient(second);
    if (fill>=38) fill=38;
    if (fill>0) std::memset(graph+1,0xdb,static_cast<std::uint32_t>(fill));
    if (fill<raw) graph[static_cast<std::int64_t>(raw)+1]='|';
}
}
namespace leaf {
void Refresh_Network_Diagnostics_UN(void* self) {
    auto* overlay=static_cast<Diagnostics_Overlay_UN*>(self);
    if (!overlay->Enabled) return;
    overlay->Used=0;
    float color[4];engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,0,1,0,1);
    auto height=Draw_Diagnostics_Wide_UN(overlay,0x140802318,20,8,8,color);
    std::int32_t y=height+8+overlay->Font->Height;
    y+=Draw_Diagnostics_Wide_UN(overlay,0x140802348,6,220,y,color);y-=overlay->Font->Height;
    char buffer[256],graph[128];
    Format_Narrow_Unbounded_Flagged_IY(buffer,"%d KBps",overlay->Rate/1000);
    y+=Draw_Diagnostics_Narrow_UN(overlay,buffer,false,540,y,color);
    const auto out=&::leaf_fo::Sum_Statistics_Counter_4;
    const auto in=&::leaf_fo::Sum_Statistics_Counter_3;
    Format_Narrow_Unbounded_Flagged_IY(buffer,"Total bps out: %d",out());
    y+=Draw_Diagnostics_Narrow_UN(overlay,buffer,false,8,y,color);
    const auto out_first=out(),out_second=out();
    Diagnostics_Graph_UN(graph,out_first,out_second,overlay->Rate);
    y-=overlay->Font->Height;y+=Draw_Diagnostics_Narrow_UN(overlay,graph,true,220,y,color);
    Format_Narrow_Unbounded_Flagged_IY(buffer," Total bps in: %d",in());
    y+=Draw_Diagnostics_Narrow_UN(overlay,buffer,false,8,y,color);
    const auto in_first=in(),in_second=in();
    Diagnostics_Graph_UN(graph,in_first,in_second,overlay->Rate);
    y-=overlay->Font->Height;y+=Draw_Diagnostics_Narrow_UN(overlay,graph,true,220,y,color);y+=overlay->Font->Height;
    y+=Draw_Diagnostics_Wide_UN(overlay,0x1408023c0,58,8,y,color);
    const auto count=net::Primary_Connection_Count();
    for (std::int32_t i=0;i<count;++i) {
        auto* connection=net::Manager_At<Diagnostics_Connection_UN>(net::Primary_Connections(),i);
        if (!connection) continue;
        bool ansi=false;
        if (net::Connection_Timed_Out(connection)) Format_Narrow_Unbounded_Flagged_IY(buffer," %d : TIMED_OUT",i);
        else if (connection->State!=4) Format_Narrow_Unbounded_Flagged_IY(buffer," %d : CONNECTING",i);
        else {
            ansi=true;std::memset(buffer,' ',256);
            auto space=[&]() {buffer[std::strlen(buffer)]=' ';};
            Format_Narrow_Unbounded_Flagged_IY(buffer,"%d :",i);space();
            auto* address=reimpl::original<char*(*)(const void*)>(0x140202430)(connection->Address);
            Format_Narrow_Unbounded_Flagged_IY(buffer+6,"%s",address);space();
            const auto incoming=net::Primary_Network_Statistics().Field(connection->Address,3);
            Format_Narrow_Unbounded_Flagged_IY(buffer+31,"%d",incoming/1000);space();
            const auto outgoing=net::Primary_Network_Statistics().Field(connection->Address,4);
            Format_Narrow_Unbounded_Flagged_IY(buffer+35,"%d",outgoing/1000);space();
            Format_Narrow_Unbounded_Flagged_IY(buffer+40,"%d",connection->Statistics ? connection->Statistics->Count : 0);space();
            const auto ping=static_cast<std::uint32_t>(net::Connection_Round_Trip(connection));
            Format_Narrow_Unbounded_Flagged_IY(buffer+48,"%d",ping);space();
            std::strcpy(buffer+54,connection->Name);
        }
        y+=Draw_Diagnostics_Narrow_UN(overlay,buffer,ansi,8,y,color);
    }
    y+=overlay->Font->Height;
    Format_Narrow_Unbounded_Flagged_IY(buffer,"MaxAhead = %3d   FrameSendRate = %2d    WorstPing = %d",*engine::simulation::Synchronizer_Field<std::int32_t,0x8>(),*engine::simulation::Synchronizer_Field<std::int32_t,0xc>(),*engine::simulation::Synchronizer_Field<std::int32_t,0xc80>());
    Draw_Diagnostics_Narrow_UN(overlay,buffer,true,8,y,color);
    while (overlay->Used<overlay->Lines.ActiveCount) {
        auto index=overlay->Used;
        Remove_From_Six_Render_Lists_CE(engine::ui::Overlay_UI_Scene<void*>(),overlay->Lines.Vector[index]);
        index=overlay->Used;auto* line=overlay->Lines.Vector[index];
        if (line) {
            // signature from call site 0x14005130f: rcx=line, edx=1,
            // r9=index loaded after last call; r8 volatile. Slot 0 is deleting destructor.
            reinterpret_cast<void*(*)(void*,std::uint32_t,std::uintptr_t,std::int32_t)>((*static_cast<void***>(line))[0])(line,1,0,index);
            index=overlay->Used;
        }
        if (index>=0 && index<overlay->Lines.ActiveCount) {
            const auto remaining=overlay->Lines.ActiveCount-index-1;
            if (remaining>0) {
                if (overlay->Lines.IsAllocated) std::memmove(overlay->Lines.Vector+index,overlay->Lines.Vector+index+1,static_cast<std::size_t>(remaining)*8);
                else for (std::int32_t j=0;j<remaining;++j) overlay->Lines.Vector[index+j]=overlay->Lines.Vector[index+j+1];
            }
            --overlay->Lines.ActiveCount;
        }
    }
    tiny::Do_Nothing();
}
REIMPL_REPLACE(0x1400503d0, leaf::Refresh_Network_Diagnostics_UN);
}
