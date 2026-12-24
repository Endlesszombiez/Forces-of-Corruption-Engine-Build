#include "game/ai/perception_selectors.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/production/build_state.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_gg/leaf_api_gg.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/foundation/string_case.hpp"
#include "game/net/broadcaster.hpp"
#include "game/core/frame_profiling.hpp"
#include "game/application/development_session.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/chat_dialog.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "game/render/color_conversion.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
// Leaf vz. Original names unknown except where RTTI/callers identify them.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/collision/collision_common.hpp"
#include "game/io/file_class.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_fw/leaf_api_fw.hpp"
#include <windows.h>
#include <mmsystem.h>
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
namespace {
using game_stl::String;
using game_stl::WString;
template<class R, class... A> R Virtual_VZ(void* self, std::size_t slot, A... args) {
    return (*static_cast<R(***)(void*,A...)>(self))[slot](self,args...);
}
struct Type_Link_VZ { void* Unused; Type_Link_VZ* Parent; };
static_assert(offsetof(Type_Link_VZ, Parent)==8);
struct Lua_Value_VZ { void** Vtable; std::uint64_t Unknown; union { String Text; std::uint8_t Boolean; }; };
static_assert(offsetof(Lua_Value_VZ, Text)==0x10);
static_assert(offsetof(Lua_Value_VZ, Boolean)==0x10);
struct Lua_Arguments_VZ { std::uint8_t Pad[0x10]; Lua_Value_VZ** First; Lua_Value_VZ** Last; };
static_assert(offsetof(Lua_Arguments_VZ,First)==0x10);
static_assert(offsetof(Lua_Arguments_VZ,Last)==0x18);
bool Is_Lua_Type_VZ(Lua_Value_VZ* value, std::uintptr_t type) {
    if (!value) return false;
    // Signature from call site: rcx=value; slot 4 returns a full rax type-chain pointer.
    for(auto* link=Virtual_VZ<Type_Link_VZ*>(value,4);link;link=link->Parent)
        if(engine::lua::Type_Matches(link,type)) return true;
    return false;
}
struct Ability_Result_VZ { std::int32_t State; float Recharge; std::uint8_t Available; };
static_assert(offsetof(Ability_Result_VZ,State)==0);
static_assert(offsetof(Ability_Result_VZ,Recharge)==4);
static_assert(offsetof(Ability_Result_VZ,Available)==8);
struct Visibility_Node_VZ { void* Unknown; Visibility_Node_VZ* Next; std::uint64_t Unknown10; void* Object_Member; };
static_assert(offsetof(Visibility_Node_VZ,Next)==8);
static_assert(offsetof(Visibility_Node_VZ,Object_Member)==0x18);
struct Visibility_List_VZ { std::uint8_t Pad[0x40]; Visibility_Node_VZ Head; };
static_assert(offsetof(Visibility_List_VZ,Head)==0x40);
struct Cull_Element_VZ { std::uint8_t Storage[0x38]; };
static_assert(sizeof(Cull_Element_VZ)==0x38);
struct Cull_Array_Header_VZ { std::uint64_t Count; };
static_assert(sizeof(Cull_Array_Header_VZ)==8);
struct Bounds_Owner_VZ { std::uint8_t Pad0[0x60]; float Minimum[2]; float Maximum[2]; std::uint8_t Pad70[0x30]; float Scale; std::uint8_t PadA4[0x44]; std::int32_t Width; std::int32_t Height; };
static_assert(offsetof(Bounds_Owner_VZ,Minimum)==0x60);
static_assert(offsetof(Bounds_Owner_VZ,Maximum)==0x68);
static_assert(offsetof(Bounds_Owner_VZ,Scale)==0xa0);
static_assert(offsetof(Bounds_Owner_VZ,Width)==0xe8);
static_assert(offsetof(Bounds_Owner_VZ,Height)==0xec);
struct Named_Object_VZ { std::uint8_t Pad[0x240]; String Name; };
static_assert(offsetof(Named_Object_VZ,Name)==0x240);
struct Grid_Owner_VZ { std::uint8_t Pad0[0x1a0]; void* Fog; std::uint8_t Pad1A8[0x190]; void* Terrain; };
static_assert(offsetof(Grid_Owner_VZ,Fog)==0x1a0);
static_assert(offsetof(Grid_Owner_VZ,Terrain)==0x338);
struct Terrain_Shaders_VZ { std::uint8_t Pad0[0x60]; void* Water; std::uint8_t Pad68[0x28]; void* Lava; std::uint8_t Pad98[0x10]; void* Ice; std::uint8_t PadB0[0x10]; void* Bump; std::uint8_t PadC8[0x30]; void* Dual; void* Passability; void* Fog; std::uint8_t Pad110[0x2f8]; void* Baked; };
static_assert(offsetof(Terrain_Shaders_VZ,Water)==0x60);
static_assert(offsetof(Terrain_Shaders_VZ,Lava)==0x90);
static_assert(offsetof(Terrain_Shaders_VZ,Ice)==0xa8);
static_assert(offsetof(Terrain_Shaders_VZ,Bump)==0xc0);
static_assert(offsetof(Terrain_Shaders_VZ,Dual)==0xf8);
static_assert(offsetof(Terrain_Shaders_VZ,Passability)==0x100);
static_assert(offsetof(Terrain_Shaders_VZ,Fog)==0x108);
static_assert(offsetof(Terrain_Shaders_VZ,Baked)==0x408);

}
namespace leaf {
std::uint32_t Broadcast_Player_List_VZ() {
    Broadcast_Lan_Save_Game_List();
    alignas(8) std::uint8_t name[0x28];
    void* copy=Copy_Construct_WString(name,engine::net::Broadcaster_Field<void>(0x38));
    void* players=Get_Players_In_Game_VT(engine::net::Broadcaster_Field<void>(0x0),copy);
    return Clamp_Player_Indices_US(1,players,engine::net::Broadcaster_Field<void>(0xe0));
}
REIMPL_REPLACE(0x1400b9960,leaf::Broadcast_Player_List_VZ);
// The sole direct caller 140126fd0 ignores rax; the null/null path leaves incoming rax.
void Get_Graphics_Detail_VZ(std::uint32_t* level,void* output) {
    if(output) { alignas(16) std::uint8_t local[0x30]; void* result=Get_Current_Graphics_Detail_VR(local); std::memmove(output,result,0x30); }
    if(level) *level=*player_profile::Field<std::uint32_t>(&PlayerProfileClass::GraphicsDetail);
}
REIMPL_REPLACE(0x14025e4b0,leaf::Get_Graphics_Detail_VZ);
void Refresh_List_Visibility_VZ(void* self) {
    auto* list=static_cast<Visibility_List_VZ*>(self);
    for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
        void* member=node->Object_Member;
        void* owner=Current_Pointer(::players::Primary_Field<void>());
        Notify_Owner_Visibility_VR(member?static_cast<std::uint8_t*>(member)-0x18:nullptr,owner);
    }
}
REIMPL_REPLACE(0x1402b59b0,leaf::Refresh_List_Visibility_VZ);
void* Destroy_Tree_Cull_Array_VZ(void* self,std::uint32_t flags) {return engine::graphics::Delete_Cull_Tree(self,flags);}
void* Get_Ability_State_VZ(void* self,void* output,void* object,std::int32_t ability) {
    auto* result=static_cast<Ability_Result_VZ*>(output);
    result->Recharge=1.0f; result->State=0; result->Available=0;
    if(!ability||!object||!GameObject_Get_Effective_Type_OV(object)||!Has_Unit_Ability_VO(object,ability)) return result;
    if(Get_Ability_Recharge_PB(self,object,ability,result))return result;
    if(!Can_Perform_Object_Action_VN(object,ability,0,1))result->State=4;
    else { result->State=Is_Unit_Ability_Enabled_VU(object,ability,1)?2:1; result->Available=Is_Ability_Available_VR(object,ability); }
    return result;
}
REIMPL_REPLACE(0x1402f6410,leaf::Get_Ability_State_VZ);
std::uintptr_t Remove_Planet_Highlight_VZ(void*,void* script,void* arguments) {
    auto* args=static_cast<Lua_Arguments_VZ*>(arguments);
    const auto count=(reinterpret_cast<std::intptr_t>(args->Last)-reinterpret_cast<std::intptr_t>(args->First))>>3;
    if(count!=1) { Script_Error_VR(script,"Remove_Planet_Highlight -- invalid number of parameters.  Expected 1, got %d.",count); return 0; }
    auto* value=*args->First;
    if(!Is_Lua_Type_VZ(value,0x140a157d0)) { Script_Error_VR(script,"Remove_Planet_Highlight -- invalid type for parameter 1.  Expected strng."); return 0; }
    // Signature from call sites 1406a8b5a/1406a8b82: rcx only, refcount slots 0/1.
    Virtual_VZ<void>(value,0);
    Clear_Named_Slot_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),value->Text.c_str());
    Virtual_VZ<void>(value,1);
    return 0;
}
REIMPL_REPLACE(0x1406a8ae0,leaf::Remove_Planet_Highlight_VZ);
std::uintptr_t Set_Minimap_Bounds_VZ(void* self,const float* first,const float* second) {
    auto* owner=static_cast<Bounds_Owner_VZ*>(self);
    std::uint32_t id=GetCurrentThreadId();
    if(id==*engine::threading::Main_Id_Field<std::uint32_t>()&&*engine::graphics::Render_Pass_Active_Field<std::uint8_t>())return id;
    owner->Minimum[0]=first[0]; owner->Minimum[1]=first[1]; owner->Maximum[0]=second[0]; owner->Maximum[1]=second[1];
    owner->Minimum[0]=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(owner->Minimum[0]),_mm_set_ss(second[0])));
    owner->Minimum[1]=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(owner->Minimum[1]),_mm_set_ss(second[1])));
    owner->Maximum[0]=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(first[0]),_mm_set_ss(owner->Maximum[0])));
    owner->Maximum[1]=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(first[1]),_mm_set_ss(owner->Maximum[1])));
    owner->Scale=1.0f;
    id=GetCurrentThreadId();
    if(id==*engine::threading::Main_Id_Field<std::uint32_t>()&&*engine::graphics::Render_Pass_Active_Field<std::uint8_t>())return id;
    return Ensure_Minimap_Textures_VU(self,owner->Width,owner->Height,0);
}
REIMPL_REPLACE(0x14026a570,leaf::Set_Minimap_Bounds_VZ);
void* Get_Localized_Name_VZ(void* self,void* output) {
    auto* object=static_cast<Named_Object_VZ*>(self); auto* text=static_cast<WString*>(output);
    text->Capacity=7; text->Pointer=nullptr; text->Size=0;
    if(!Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),&object->Name,text,1)) {
        WString temporary;
        auto* value=static_cast<WString*>(Construct_Wide_From_UTF8_BP(&temporary,reinterpret_cast<const std::string*>(&object->Name)));
        if(text!=value) { game_stl::Tidy(text); std::memcpy(text,value,sizeof(*text)); value->Size=0; value->Capacity=7; value->Buffer[0]=0; }
        if(temporary.Capacity>=8)game_stl::Deallocate_Bytes(temporary.Pointer,temporary.Capacity*2+2);
    }
    return text;
}
REIMPL_REPLACE(0x1404aef60,leaf::Get_Localized_Name_VZ);
void Initialize_World_And_Fog_VZ(void* self) {
    auto* world=static_cast<Grid_Owner_VZ*>(self);
    engine::visibility::Fog_Of_War_Enabled()=1;
    engine::graphics::Set_Fog_Of_War_Rendering(1);
    Initialize_World_Grids_UY(self,0,0,0);
    if(world->Fog&&world->Terrain) { float bounds[6]; Terrain_Height_Bounds_CE(world->Terrain,bounds); const float low=bounds[2]-bounds[5]; const float range=(bounds[2]+bounds[5])-(bounds[2]-bounds[5]); leaf::Set_Fog_Sub_104_Reset_100_Entry(world->Fog,low,range); }
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>()) { engine::visibility::Fog_Of_War_Enabled()=0; engine::graphics::Set_Fog_Of_War_Rendering(0); }
}
REIMPL_REPLACE(0x1403b86f0,leaf::Initialize_World_And_Fog_VZ);
bool Dismiss_Nonchat_Dialog_VZ() {
    if(!engine::ui::Chat_Dialog().Active)return false;
    std::int32_t id=-1; String window; String control;
    window.Pointer=nullptr; window.Size=0; window.Capacity=15;
    control.Pointer=nullptr; control.Size=0; control.Capacity=15;
    const bool hit=Hit_Test_Window_List_UR(engine::ui::Primary_GUI_Field<void,0>(),&id,&window,&control,0);
    const bool chat=hit&&window.Size==0x16&&std::memcmp(window.c_str(),"IDD_INGAME_CHAT_DIALOG",0x16)==0;
    if(!chat)engine::ui::Close_Chat_Dialog();
    game_stl::Tidy(&control); if(window.Capacity>=16)game_stl::Deallocate_Bytes(window.Pointer,window.Capacity+1);
    return !chat;
}
REIMPL_REPLACE(0x140065d00,leaf::Dismiss_Nonchat_Dialog_VZ);

} // namespace leaf

namespace engine::ui {
void Close_Chat_Dialog(){
 auto& state=Chat_Dialog();if(!state.Active)return;
 leaf::Disable_Entry_By_Id_BP(Primary_GUI_Field<void,0>(),state.Id,1);
 state.Id=-1;state.Active=0;
}
}
REIMPL_REPLACE(0x1400a4c40,engine::ui::Close_Chat_Dialog);

namespace {
// PerceptionContextClass has 0x58 bytes, including its context pointer at +0x50.
// Derived binding contexts add a context, token range, and state through +0x70.
struct Binding_Context_VZ { std::uint8_t Base[0x58]; void* Context; std::uint32_t* First; std::uint32_t* Last; std::uint64_t State; };
static_assert(offsetof(Binding_Context_VZ,Context)==0x58);
static_assert(offsetof(Binding_Context_VZ,First)==0x60);
static_assert(offsetof(Binding_Context_VZ,Last)==0x68);
static_assert(offsetof(Binding_Context_VZ,State)==0x70);
static_assert(sizeof(Binding_Context_VZ)==0x78);
struct Evaluator_Owner_VZ { std::uint8_t Pad[0x98]; void* Owner; };
static_assert(offsetof(Evaluator_Owner_VZ,Owner)==0x98);
struct Evaluation_World_VZ { std::uint8_t Pad[0x40]; void* Evaluator; std::uint8_t Pad48[8]; void* Owner; };
static_assert(offsetof(Evaluation_World_VZ,Evaluator)==0x40);
static_assert(offsetof(Evaluation_World_VZ,Owner)==0x50);
struct Evaluation_Input_VZ { std::uint8_t Pad[0x58]; Evaluation_World_VZ* World; };
static_assert(offsetof(Evaluation_Input_VZ,World)==0x58);
struct Player_Id_VZ { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x428]; std::int32_t Object_Id; };
static_assert(offsetof(Player_Id_VZ,Id)==0x4c);
static_assert(offsetof(Player_Id_VZ,Object_Id)==0x478);
struct Thread_Block_VZ { std::uint8_t Pad[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Thread_Block_VZ,Epoch)==0xd4);
Thread_Block_VZ* Thread_Block_Pointer_VZ() {
    auto** blocks=reinterpret_cast<Thread_Block_VZ**>(__readgsqword(0x58));
    return blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
}
void Guard_VZ(std::uintptr_t guard,std::uintptr_t destructor,Thread_Block_VZ* thread) {
    auto* epoch=reimpl::at<std::int32_t>(guard);
    if(*epoch>thread->Epoch) {
        reimpl::call<void>(0x14076a054,epoch);
        if(*epoch==-1) { reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor)); reimpl::call<void>(0x140769ff4,epoch); }
    }
}
using Token_Vector_VZ=game_stl::Vector<std::uint32_t>;
void Clear_Tokens_VZ(Token_Vector_VZ* tokens) {
    if((reinterpret_cast<std::intptr_t>(tokens->Last)-reinterpret_cast<std::intptr_t>(tokens->First))>>2)tokens->Last=tokens->First;
}
void Add_Token_VZ(Token_Vector_VZ* tokens,const std::uint32_t* value) {
    if(tokens->Last==tokens->End) leaf::Insert_Dword_Reallocate_TA(tokens,tokens->Last,value);
    else { *tokens->Last=*value; ++tokens->Last; }
}
void Construct_Bindings_VZ(Binding_Context_VZ* bindings,void* context,Token_Vector_VZ* tokens) {
    leaf::Construct_Perception_Bindings_QF(bindings);
    bindings->First=tokens->First; bindings->Last=tokens->Last; bindings->Context=context; bindings->State=0;
}
// Signature from call sites 140666b5e/140667c26: rcx evaluator; the entry rdx/r8/r9 remain defined; rax points to a vector.
game_stl::Vector<void*>* Evaluation_Entries_VZ(Evaluation_Input_VZ* input,double* output,std::uint32_t token) {
    return Virtual_VZ<game_stl::Vector<void*>*>(input->World->Evaluator,8,input,output,token);
}
// Signature from call sites 140666cfa/140667de9 and 140666d10/140667dfa:
// slot 5 reads rcx, returns rax evaluator; slot 1 reads rcx, rdx context, r8 out-double, returns al.
bool Evaluate_Entry_VZ(void* entry,Binding_Context_VZ* bindings,double* output) {
    void* evaluator=Virtual_VZ<void*>(entry,5);
    return Virtual_VZ<bool>(evaluator,1,bindings,output);
}
struct Space_Path_Finder_VZ {
    void* Vtable; std::uint8_t Base_Containers[0x40]; std::uint8_t Vector40[0x18]; std::uint8_t Pad60[8]; std::uint8_t Nested[0xc8];
    game_stl::Vector<std::uint64_t> First; game_stl::Vector<std::uint64_t> Second; game_stl::Vector<std::uint32_t> Third;
    std::uint8_t Pad178[4]; std::uint8_t Active;
};
static_assert(offsetof(Space_Path_Finder_VZ,Base_Containers)==8);
static_assert(offsetof(Space_Path_Finder_VZ,Vector40)==0x48);
static_assert(offsetof(Space_Path_Finder_VZ,Nested)==0x68);
static_assert(offsetof(Space_Path_Finder_VZ,First)==0x130);
static_assert(offsetof(Space_Path_Finder_VZ,Second)==0x148);
static_assert(offsetof(Space_Path_Finder_VZ,Third)==0x160);
static_assert(offsetof(Space_Path_Finder_VZ,Active)==0x17c);
}
namespace leaf {
bool Average_Enemy_Entries_VZ(void* self,void* source,double* output,std::uint32_t token) {
    auto* owner=static_cast<Evaluator_Owner_VZ*>(self); auto* input=static_cast<Evaluation_Input_VZ*>(source);
    if(input->World->Owner!=owner->Owner)return false;
    auto* entries=Evaluation_Entries_VZ(input,output,token);
     
    auto* tokens=(&engine::ai::Perception_Selector(0x140b39ff0)); Clear_Tokens_VZ(tokens);
    Add_Token_VZ(tokens,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c7c>()); Add_Token_VZ(tokens,&token); Add_Token_VZ(tokens,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d34>());
    *output=0; std::int32_t matched=0;
    for(std::uint32_t i=0;i<entries->size();++i) {
        // Signature from call site 140666c8d: rcx only, slot 6 returns rax object.
        void* object=Virtual_VZ<void*>(entries->First[i],6);
        void* player=Get_Cached_Owner_Value_KR(object);
        if(leaf::Flag_Clear_And_Value_Positive_Entry(player,owner->Owner))continue;
        ++matched;
        Binding_Context_VZ bindings; Construct_Bindings_VZ(&bindings,input->World,tokens);
        double value;
        if(!Evaluate_Entry_VZ(entries->First[i],&bindings,&value)) { Destroy_Perception_Bindings_VT(&bindings);return false; }
        *output=value+*output; Destroy_Perception_Bindings_VT(&bindings);
    }
    if(matched>0)*output=*output/static_cast<double>(matched);
    return true;
}
REIMPL_REPLACE(0x140666b00,leaf::Average_Enemy_Entries_VZ);
bool Average_Owner_Entries_VZ(void* self,void* source,double* output,std::uint32_t token) {
    auto* owner=static_cast<Evaluator_Owner_VZ*>(self); auto* input=static_cast<Evaluation_Input_VZ*>(source);
    auto* entries=Evaluation_Entries_VZ(input,output,token); 
     auto* ids=(&engine::ai::Perception_Selector(0x140b39fb0)); Clear_Tokens_VZ(ids);
    Add_Token_VZ(ids,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dc4>());
     auto* values=(&engine::ai::Perception_Selector(0x140b39fd0)); Clear_Tokens_VZ(values);
    Add_Token_VZ(values,reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(owner->Owner==input->World->Owner?0x140a43c78:0x140a43c7c))); Add_Token_VZ(values,&token);
    *output=0; std::int32_t matched=0;
    for(std::uint32_t i=0;i<entries->size();++i) {
        Binding_Context_VZ identity; Construct_Bindings_VZ(&identity,input->World,ids); double id;
        if(!Evaluate_Entry_VZ(entries->First[i],&identity,&id)) { Destroy_Perception_Bindings_VT(&identity); return false; }
        // cvttsd2si has a defined INT_MIN result for NaN/out-of-range.
        if(static_cast<Player_Id_VZ*>(owner->Owner)->Id==_mm_cvttsd_si32(_mm_set_sd(id))) {
            Binding_Context_VZ bindings; Construct_Bindings_VZ(&bindings,input->World,values); double value;
            if(!Evaluate_Entry_VZ(entries->First[i],&bindings,&value)) { Destroy_Perception_Bindings_VT(&bindings);Destroy_Perception_Bindings_VT(&identity);return false; }
            ++matched; *output=value+*output; Destroy_Perception_Bindings_VT(&bindings);
        }
        Destroy_Perception_Bindings_VT(&identity);
    }
    if(*output!=0.0)*output=*output/static_cast<double>(matched);
    return true;
}
REIMPL_REPLACE(0x140667bf0,leaf::Average_Owner_Entries_VZ);
std::uint32_t Evaluate_Owner_Difference_VZ(void* self,void* source,double* output) {
    auto* input=static_cast<Evaluation_Input_VZ*>(source); void* evaluator=input->World->Evaluator;
    const auto id=static_cast<Player_Id_VZ*>(static_cast<Evaluator_Owner_VZ*>(self)->Owner)->Object_Id;
     
    auto* first=(&engine::ai::Perception_Selector(0x140b39e10)); Clear_Tokens_VZ(first); Add_Token_VZ(first,reinterpret_cast<const std::uint32_t*>(&id)); Add_Token_VZ(first,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d2c>());
    Binding_Context_VZ a; Construct_Bindings_VZ(&a,input->World,first); double av=0;
    bool success=(Evaluate_Next_Token_OK(evaluator,&a,&av)&0xff)!=0;
    if(success) {
         auto* second=(&engine::ai::Perception_Selector(0x140b39e30)); Clear_Tokens_VZ(second); Add_Token_VZ(second,reinterpret_cast<const std::uint32_t*>(&id)); Add_Token_VZ(second,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d58>());
        Binding_Context_VZ b; Construct_Bindings_VZ(&b,input->World,second); double bv=0;
        success=(Evaluate_Next_Token_OK(evaluator,&b,&bv)&0xff)!=0;
        if(success)*output=av-bv;
        Destroy_Perception_Bindings_VT(&b);
    }
    Destroy_Perception_Bindings_VT(&a); return success?1u:0u;
}
REIMPL_REPLACE(0x14066a420,leaf::Evaluate_Owner_Difference_VZ);
std::uint32_t Evaluate_Token_Ratio_VZ(void* self,void* source,double* output) {
    auto* input=static_cast<Evaluation_Input_VZ*>(source); void* evaluator=input->World->Evaluator;
     
    auto* first=(&engine::ai::Perception_Selector(0x140b3aae0)); Clear_Tokens_VZ(first); Add_Token_VZ(first,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
    // Signature from call sites 1406dac7c/1406dad9b: rcx self; second also has defined rdx=token end.
    auto token=Virtual_VZ<std::uint32_t>(self,13); Add_Token_VZ(first,&token); Add_Token_VZ(first,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d58>());
    Binding_Context_VZ a; Construct_Bindings_VZ(&a,input->World,first); double av=0;
    bool success=(Evaluate_Next_Token_OK(evaluator,&a,&av)&0xff)!=0;
    if(!success||av==0.0) *output=0;
    else {
         auto* second=(&engine::ai::Perception_Selector(0x140b3ab00)); Clear_Tokens_VZ(second);
        token=Virtual_VZ<std::uint32_t>(self,15,second->Last); Add_Token_VZ(second,&token); Add_Token_VZ(second,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d2c>());
        Binding_Context_VZ b; Construct_Bindings_VZ(&b,input->World,second); double bv=0;
        Evaluate_Next_Token_OK(evaluator,&b,&bv);
        // comisd 0,bv; jb accepts unordered as well as positive bv.
        success=!(bv<=0.0); *output=success?av/bv:0.0;
        Destroy_Perception_Bindings_VT(&b);
    }
    Destroy_Perception_Bindings_VT(&a);return success?1u:0u;
}
REIMPL_REPLACE(0x1406dabc0,leaf::Evaluate_Token_Ratio_VZ);
void Destroy_Space_Path_Finder_VZ(void* self) {
    auto* path=static_cast<Space_Path_Finder_VZ*>(self);
    path->Vtable=engine::pathfinding::Space_Pathfinder_Table();
    Clear_Owning_References_UR(self);Clear_Effect_Resources_US(self);path->Active=0;
    if(path->Third.First)game_stl::Free_Storage(&path->Third);
    if(path->Second.First)game_stl::Free_Storage(&path->Second);
    if(path->First.First)game_stl::Free_Storage(&path->First);
    leaf_gg::Tidy_Vector30_At_18_Then_Pair16_At_0(path->Nested);
    statics::Tidy_Vector<0x28>(reinterpret_cast<std::uint8_t**>(path->Vector40));
    leaf_gg::Tidy_Vector8_At_20_Then_Vector18_At_0(path->Base_Containers);
}
REIMPL_REPLACE(0x140596ba0,leaf::Destroy_Space_Path_Finder_VZ);
}
namespace {
struct Hide_Type_VZ { std::uint8_t Pad[0xf8]; String Name; };
static_assert(offsetof(Hide_Type_VZ,Name)==0xf8);
struct Hide_Object_VZ { std::uint8_t Pad[0x298]; Hide_Type_VZ* Type; void* Model; std::uint8_t Pad2A8[0xfa]; std::uint8_t Flags; };
static_assert(offsetof(Hide_Object_VZ,Type)==0x298);
static_assert(offsetof(Hide_Object_VZ,Model)==0x2a0);
static_assert(offsetof(Hide_Object_VZ,Flags)==0x3a2);
struct Object_Wrapper_VZ { std::uint8_t Pad[0x60]; Hide_Object_VZ* Object; };
static_assert(offsetof(Object_Wrapper_VZ,Object)==0x60);
struct Thread_Script_VZ { std::uint8_t Pad[0x60]; std::int32_t Thread; };
static_assert(offsetof(Thread_Script_VZ,Thread)==0x60);
struct Thread_Map_VZ { std::uint64_t Unused; void* Head; std::uint8_t Storage[0x30]; };
static_assert(sizeof(Thread_Map_VZ)==0x40);
static_assert(offsetof(Thread_Map_VZ,Head)==8);
struct Thread_Value_VZ { std::uint8_t Pad[0x28]; game_stl::Vector<Thread_Map_VZ> Maps; };
static_assert(offsetof(Thread_Value_VZ,Maps)==0x28);
struct Thread_Value_Node_VZ { std::uint8_t Pad[0x30]; void* Value; };
static_assert(offsetof(Thread_Value_Node_VZ,Value)==0x30);
struct Hash_Position_VZ { std::uint64_t Unused; Thread_Value_Node_VZ* Node; };
static_assert(offsetof(Hash_Position_VZ,Node)==8);
struct Texture_Lock_VZ { std::int32_t Pitch; std::uint32_t Pad; std::uint8_t* Pixels; };
static_assert(offsetof(Texture_Lock_VZ,Pitch)==0);
static_assert(offsetof(Texture_Lock_VZ,Pixels)==8);
struct Minimap_VZ { std::uint8_t Pad[0xd0]; void* Texture; std::uint8_t PadD8[0x10]; std::int32_t Width; std::int32_t Height; std::uint8_t PadF0[0x380]; Texture_Lock_VZ* Lock; std::uint8_t Pad478[0x3c]; std::uint8_t Overlay_Dirty; std::uint8_t Pixels_Dirty; std::uint8_t Terrain_Dirty; std::uint8_t Pad4B7; void* Pixels; };
static_assert(offsetof(Minimap_VZ,Texture)==0xd0);
static_assert(offsetof(Minimap_VZ,Width)==0xe8);
static_assert(offsetof(Minimap_VZ,Height)==0xec);
static_assert(offsetof(Minimap_VZ,Lock)==0x470);
static_assert(offsetof(Minimap_VZ,Overlay_Dirty)==0x4b4);
static_assert(offsetof(Minimap_VZ,Pixels_Dirty)==0x4b5);
static_assert(offsetof(Minimap_VZ,Terrain_Dirty)==0x4b6);
static_assert(offsetof(Minimap_VZ,Pixels)==0x4b8);
struct Spline_Key_VZ { float Time; float Value; float Second_Derivative; };
static_assert(sizeof(Spline_Key_VZ)==0xc);
static_assert(offsetof(Spline_Key_VZ,Time)==0);
static_assert(offsetof(Spline_Key_VZ,Value)==4);
static_assert(offsetof(Spline_Key_VZ,Second_Derivative)==8);
struct Spline_VZ { std::uint8_t Pad[8]; std::uint8_t Ready; std::uint8_t Pad9[7]; game_stl::Vector<Spline_Key_VZ> Keys; };
static_assert(offsetof(Spline_VZ,Ready)==8);
static_assert(offsetof(Spline_VZ,Keys)==0x10);
}
namespace leaf {
std::uintptr_t Hide_Game_Object_VZ(void* self,void* script,void* arguments) {
    auto* wrapper=static_cast<Object_Wrapper_VZ*>(self);if(!wrapper->Object)return 0;
    auto* args=static_cast<Lua_Arguments_VZ*>(arguments);
    if(!args||((reinterpret_cast<std::uintptr_t>(args->Last)-reinterpret_cast<std::uintptr_t>(args->First))&~std::uintptr_t{7})==0) { Script_Error_VR(script,"GameObjectWrapper::Hide -- Missing required boolean parameter.");return 0; }
    auto* value=*args->First;
    // Signature from call site 14057a5fe: rcx value, slot 4 returns rax type chain.
    if(!Is_Lua_Type_VZ(value,0x140a157b0)) { Script_Error_VR(script,"GameObjectWrapper::Hide -- Expected bool parameter.");return 0; }
    // Signature from call sites 14057a630/14057a66f/14057a6af: rcx only, slots 0/1.
    Virtual_VZ<void>(value,0);
    auto* object=wrapper->Object;
    if(!object->Model)Script_Error_VR(script,"GameObjectWrapper::Hide -- object %s has no model.",object->Type->Name.c_str());
    else { Set_Flag_Pair(object->Model,value->Boolean);object=wrapper->Object;object->Flags=static_cast<std::uint8_t>((object->Flags&0xfe)|(value->Boolean!=0)); }
    Virtual_VZ<void>(value,1);return 0;
}
REIMPL_REPLACE(0x14057a5b0,leaf::Hide_Game_Object_VZ);
void* Get_Thread_Value_VZ(void* self,void* script,void* arguments) {
    auto* args=static_cast<Lua_Arguments_VZ*>(arguments);const auto count=(reinterpret_cast<std::intptr_t>(args->Last)-reinterpret_cast<std::intptr_t>(args->First))>>3;
    if(count!=1) { Script_Error_VR(script,"ThreadValue::Get -- Invalid number of parameters %d should be 1",count);return nullptr; }
    auto* value=*args->First;
    // Signature from call site 1402559c9: rcx only, slot 4 returns rax type chain.
    if(!Is_Lua_Type_VZ(value,0x140a157d0)) { Script_Error_VR(script,"ThreadValue::Get -- Invalid parameter 1, should be a string.");return nullptr; }
    const auto thread=static_cast<Thread_Script_VZ*>(script)->Thread;if(thread<0)return nullptr;
    auto* owner=static_cast<Thread_Value_VZ*>(self);
    const auto requested=static_cast<std::int32_t>(static_cast<std::uint32_t>(thread)+1);
    if(requested>static_cast<std::int32_t>(owner->Maps.size()))Resize_Hash_Records_CU(&owner->Maps,static_cast<std::uint64_t>(static_cast<std::int64_t>(requested)));
    auto* map=owner->Maps.First+thread;
    const auto hash=engine::lua::Member_Name_Hash(value->Text);
    Hash_Position_VZ position;
    auto* result=static_cast<Hash_Position_VZ*>(Find_String_Hash_Position_KO(map,&position,&value->Text,static_cast<std::uint64_t>(hash)));
    if(!result->Node||result->Node==map->Head)return nullptr;
    return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaVar*>(result->Node->Value));
}
REIMPL_REPLACE(0x140255970,leaf::Get_Thread_Value_VZ);
void Upload_Minimap_Pixels_VZ(void* self) {
    auto* map=static_cast<Minimap_VZ*>(self);
    if(!Ensure_Minimap_Textures_VU(self,map->Width,map->Height,0))return;
    if(map->Overlay_Dirty)Update_Minimap_Overlay_VU(self);
    if(map->Terrain_Dirty)Update_Minimap_Terrain_VU(self);
    if(!map->Pixels_Dirty)return;
    const auto width=static_cast<std::int64_t>(map->Width),height=static_cast<std::int64_t>(map->Height);auto* source=static_cast<std::uint8_t*>(map->Pixels);
    if(GetCurrentThreadId()!=*engine::threading::Main_Id_Field<std::uint32_t>()||!*engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) {
        if(!Ensure_Minimap_Textures_VU(self,map->Width,map->Height,0)) {
            map->Pixels_Dirty=1;if(map->Pixels)game_stl::Game_Delete(map->Pixels,0);
            const auto bytes=static_cast<std::uint64_t>(width*height)*4;
            map->Pixels=reimpl::call<void*>(0x140769c9c,bytes);std::memmove(map->Pixels,source,bytes);
        } else {
            map->Pixels_Dirty=0;
            if(map->Width==width&&map->Height==height) {
                map->Lock=nullptr;Lock_2D_Texture_NA(map->Texture,nullptr,reinterpret_cast<void**>(&map->Lock));
                if(map->Lock) {
                    const auto row=static_cast<std::int32_t>(static_cast<std::uint32_t>(map->Width)*4);
                    if(map->Lock->Pitch==row)std::memmove(map->Lock->Pixels,source,static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(map->Width)*static_cast<std::uint32_t>(map->Height)*4))));
                    else { auto* destination=map->Lock->Pixels;for(std::int32_t y=0;y<=map->Height;++y) { std::memmove(destination,source,static_cast<std::size_t>(static_cast<std::int64_t>(row)));source+=row;destination+=map->Lock->Pitch; } }
                    Unlock_2D_Texture_MG(map->Texture);map->Lock=nullptr;
                }
            }
        }
    }
    game_stl::Game_Delete(map->Pixels,0);map->Pixels=nullptr;
}
REIMPL_REPLACE(0x14026b060,leaf::Upload_Minimap_Pixels_VZ);
void Calculate_Spline_Derivatives_VZ(void* self) {
    auto* spline=static_cast<Spline_VZ*>(self);
    const auto span=static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(spline->Keys.Last)-reinterpret_cast<std::intptr_t>(spline->Keys.First));
    const auto count=static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(spline->Keys.Last)-reinterpret_cast<std::intptr_t>(spline->Keys.First))/12);
    if(count<2){if(count)spline->Keys.First[0].Second_Derivative=0;spline->Ready=1;return;}
    game_stl::Vector<float> work{},derivatives{};
    struct Scratch{game_stl::Vector<float>& Work;game_stl::Vector<float>& Derivatives;~Scratch(){if(Derivatives.First)game_stl::Free_Storage(&Derivatives);if(Work.First)game_stl::Free_Storage(&Work);}} scratch{work,derivatives};
    Grow_Zero_Dword_Vector_TB(&work,count);Grow_Zero_Dword_Vector_TB(&derivatives,count+1);
    Sort_Float_Key_Triples_VP(spline->Keys.First,spline->Keys.Last,span/12,0);
    // 140147c20 ignores the apparent uninitialized r8 argument and zero-fills instead.
    work.First[1]=0;derivatives.First[1]=0;
    // Original .rdata values: 1407ffaf8=1, 1408007d4=2, 1408007e4=6.
    const auto last=count-1;
    for(std::uint64_t i=1;i<last;++i) {
        auto* keys=spline->Keys.First;
        const float sigma=(keys[i].Time-keys[i-1].Time)/(keys[i+1].Time-keys[i-1].Time);
        const float pivot=sigma*derivatives.First[i-1]+2.0f;
        derivatives.First[i]=(sigma-1.0f)/pivot;
        const float difference=(keys[i+1].Value-keys[i].Value)/(keys[i+1].Time-keys[i].Time)-(keys[i].Value-keys[i-1].Value)/(keys[i].Time-keys[i-1].Time);
        work.First[i]=difference;
        work.First[i]=((difference*6.0f)/(keys[i+1].Time-keys[i-1].Time)-sigma*work.First[i-1])/pivot;
    }
    derivatives.First[count]=(0.0f-work.First[count-1]*0.0f)/(derivatives.First[count-1]*0.0f+1.0f);
    for(auto i=last;i!=0;--i)derivatives.First[i]=derivatives.First[i+1]*derivatives.First[i]+work.First[i];
    for(std::uint64_t i=0;i<count;++i)spline->Keys.First[i].Second_Derivative=derivatives.First[i];
    spline->Ready=1;
}
REIMPL_REPLACE(0x1402c8a30,leaf::Calculate_Spline_Derivatives_VZ);
}

namespace {
struct Build_Type_VZ { std::uint8_t Pad[0x8a]; std::uint8_t Special; std::uint8_t Pad8B[0x23]; std::uint8_t Mobile; std::uint8_t Immobile; std::uint8_t Ability; std::uint8_t No_Ability; std::uint8_t PadB2[0x43e]; std::uint32_t Cost; std::uint8_t Pad4F4[0x150c]; float Radius; };
static_assert(offsetof(Build_Type_VZ,Special)==0x8a);
static_assert(offsetof(Build_Type_VZ,Mobile)==0xae);
static_assert(offsetof(Build_Type_VZ,Immobile)==0xaf);
static_assert(offsetof(Build_Type_VZ,Ability)==0xb0);
static_assert(offsetof(Build_Type_VZ,No_Ability)==0xb1);
static_assert(offsetof(Build_Type_VZ,Cost)==0x4f0);
static_assert(offsetof(Build_Type_VZ,Radius)==0x1a00);
struct Object_State_VZ { std::uint8_t Pad[0x48]; std::int32_t State; };
static_assert(offsetof(Object_State_VZ,State)==0x48);
struct Build_Data_VZ { std::uint8_t Pad[0x18]; std::int32_t Kind; std::uint8_t Pad1C[0xc]; std::uint32_t Cost; std::uint8_t Pad2C[0x10]; std::uint8_t Flag; std::uint8_t Alternate; };
static_assert(offsetof(Build_Data_VZ,Kind)==0x18);
static_assert(offsetof(Build_Data_VZ,Cost)==0x28);
static_assert(offsetof(Build_Data_VZ,Flag)==0x3c);
static_assert(offsetof(Build_Data_VZ,Alternate)==0x3d);
struct Radius_Object_VZ { void* Vtable; std::uint8_t Pad8[0x50]; std::int32_t Owner_Id; std::uint8_t Pad5C[0x1c]; float Position[3]; std::uint8_t Pad84[0x24]; Object_State_VZ* State; std::uint8_t PadB0[8]; void* Spatial; std::uint8_t PadC0[0x30]; Build_Data_VZ* Build; std::uint8_t PadF8[0x1a0]; Build_Type_VZ* Type; std::uint8_t Pad2A0[0x84]; std::int32_t Variant; std::uint8_t Pad328[0x41]; std::uint8_t Build_Index; std::uint8_t Pad36A[0x36]; std::uint8_t Flags; };
static_assert(offsetof(Radius_Object_VZ,Owner_Id)==0x58);
static_assert(offsetof(Radius_Object_VZ,Position)==0x78);
static_assert(offsetof(Radius_Object_VZ,State)==0xa8);
static_assert(offsetof(Radius_Object_VZ,Spatial)==0xb8);
static_assert(offsetof(Radius_Object_VZ,Build)==0xf0);
static_assert(offsetof(Radius_Object_VZ,Type)==0x298);
static_assert(offsetof(Radius_Object_VZ,Variant)==0x324);
static_assert(offsetof(Radius_Object_VZ,Build_Index)==0x369);
static_assert(offsetof(Radius_Object_VZ,Flags)==0x3a0);
struct Object_Array_VZ { std::uint64_t Unused; Radius_Object_VZ** Data; std::int32_t Count; };
static_assert(offsetof(Object_Array_VZ,Data)==8);
static_assert(offsetof(Object_Array_VZ,Count)==0x10);
struct Child_Table_VZ { std::uint8_t Pad[0x18]; void* Objects; };
static_assert(offsetof(Child_Table_VZ,Objects)==0x18);
struct Profile_Node_VZ { Profile_Node_VZ* Next; void* Unknown; Profile_Node_VZ* Children; std::uint8_t Pad18[8]; std::uint32_t Count; std::uint32_t Pad24; std::uint64_t Time; };
static_assert(offsetof(Profile_Node_VZ,Next)==0);
static_assert(offsetof(Profile_Node_VZ,Children)==0x10);
static_assert(offsetof(Profile_Node_VZ,Count)==0x20);
static_assert(offsetof(Profile_Node_VZ,Time)==0x28);
struct Production_Requirement_VZ { std::uint8_t Pad[0x10]; std::int32_t Count; std::uint32_t Pad14; std::int32_t Percent; };
static_assert(offsetof(Production_Requirement_VZ,Count)==0x10);
static_assert(offsetof(Production_Requirement_VZ,Percent)==0x18);
struct Production_Record_VZ { void* Unused; Production_Requirement_VZ* Requirement; game_stl::Vector<std::uint32_t> Values; float Accumulated; std::uint8_t Pad2C[0x24]; };
static_assert(sizeof(Production_Record_VZ)==0x50);
static_assert(offsetof(Production_Record_VZ,Requirement)==8);
static_assert(offsetof(Production_Record_VZ,Values)==0x10);
static_assert(offsetof(Production_Record_VZ,Accumulated)==0x28);
struct Production_Group_VZ { std::uint8_t Pad[0xc]; std::int32_t Cursor; std::int32_t Selected; std::uint8_t Pad14[0xc]; game_stl::Vector<std::int32_t> Indices; std::uint8_t Pad38[0xc]; std::int32_t Default; std::uint8_t Pad48[0xc]; std::uint8_t Flag; std::uint8_t Pad55[0x63]; };
static_assert(sizeof(Production_Group_VZ)==0xb8);
static_assert(offsetof(Production_Group_VZ,Cursor)==0xc);
static_assert(offsetof(Production_Group_VZ,Selected)==0x10);
static_assert(offsetof(Production_Group_VZ,Indices)==0x20);
static_assert(offsetof(Production_Group_VZ,Default)==0x44);
static_assert(offsetof(Production_Group_VZ,Flag)==0x54);
struct Production_Policy_VZ { std::uint8_t Pad[0xaa]; std::uint8_t Enabled; };
static_assert(offsetof(Production_Policy_VZ,Enabled)==0xaa);
struct Production_Owner_VZ { std::uint8_t Pad[0x3c]; float Scale; std::uint8_t Pad40[0x10]; Production_Policy_VZ* Policy; std::uint8_t Pad58[0x78]; void** Types; std::uint8_t PadD8[0x10]; Production_Record_VZ* Records; };
static_assert(offsetof(Production_Owner_VZ,Scale)==0x3c);
static_assert(offsetof(Production_Owner_VZ,Policy)==0x50);
static_assert(offsetof(Production_Owner_VZ,Types)==0xd0);
static_assert(offsetof(Production_Owner_VZ,Records)==0xe8);
}
namespace leaf {
bool Can_Start_Build_VZ(void* self,void* object) {
    auto* unit=static_cast<Radius_Object_VZ*>(object);
    if(!tiny::Dword_Field_Equals<0x3c,0>(self)||!engine::production::Build_Enabled_Flag()||(unit->Flags&0x10)||GameObjectClass_Is_Locomotor_State24_OI(object)==1||GameObjectClass_Is_Locomotor_State26_OI(object)==1)return false;
    bool mobile=GameObject_Can_Move_OT(object)==1;
    if(!(mobile?unit->Type->Mobile:unit->Type->Immobile))return false;
    bool ability=Is_Unit_Ability_Enabled_VU(object,11,1);
    if(!(ability?unit->Type->Ability:unit->Type->No_Ability))return false;
    if(!gameobject::Check_Type_Slots(static_cast<GameObjectClass*>(object),1))return false;
    if(unit->State&&!unit->Type->Special) {
        if(unit->State->State==28)return false;
        // Signature from call sites 14054ca10/14054ca1e: rcx, edx=1 -> rax; rcx -> al.
        void* behavior=Virtual_VZ<void*>(object,2,std::uint32_t{1});
        if(behavior&&Virtual_VZ<bool>(behavior,72)&&unit->State->State==22)return false;
    }
    auto* build=unit->Build;
    if(unit->Build_Index!=0xff&&!build->Alternate)return false;
    if(build->Alternate||build->Flag)return true;
    if(build->Kind!=4)return false;
    if(Get_Combat_Target_OZ(self))return true;
    auto* variant=static_cast<Build_Type_VZ*>(Entry_Value_At_Or_Null(unit->Type,unit->Variant));
    const bool use_variant=Front_Entry_Is_Type_3C(unit->Type);
    build->Cost=use_variant&&variant?variant->Cost:unit->Type->Cost;return false;
}
REIMPL_REPLACE(0x14054c910,leaf::Can_Start_Build_VZ);
void Refresh_Slow_Frame_Profile_VZ(float elapsed) {
    auto* enabled=&engine::profiling::Slow_Frame().Enabled;
    if(*enabled) {
        const float previous=*&engine::profiling::Slow_Frame().Previous_Elapsed;
        if(previous>0.0f) {
            auto* delay=&engine::profiling::Slow_Frame().Cooldown;
            if(*delay>0)--*delay;
            else if(elapsed/previous>*reimpl::at<float>(0x140a15120)) {
                auto* index=&engine::profiling::Slow_Frame().Output_Sequence;const auto number=*index;*index=number+1;
                char filename[0x400];Format_Narrow_Unbounded_Flagged_IY(filename,*reimpl::at<const char*>(0x140a15128),number);
                Append_Indented_Format_TX(0,"<Profile_Tree>\012");Write_Profile_Node_XML_VR(engine::profiling::Root_As<void>(),1);Append_Indented_Format_TX(0,"</Profile_Tree>\012");
                { FileClass file(filename);file.FileClass::Open(1,false);
                auto* text=reimpl::at<String>(0x140a15130);file.FileClass::Write(text->c_str(),static_cast<std::uint32_t>(text->Size));file.FileClass::Close();text->Size=0;const_cast<char*>(text->c_str())[0]=0;
                // The original destroys the file before re-reading enabled and resetting delay.
                }
                *delay=20;
                if(*enabled)for(auto* node=engine::profiling::Root_As<Profile_Node_VZ>();node;node=node->Next) { node->Count=0;node->Time=0;for(auto* child=node->Children;child;child=child->Next)Reset_Child_Tree_Recursive(child); }
                *&engine::profiling::Slow_Frame().Previous_Elapsed=elapsed;
                return;
            }
        }
        if(*enabled)for(auto* node=engine::profiling::Root_As<Profile_Node_VZ>();node;node=node->Next) { node->Count=0;node->Time=0;for(auto* child=node->Children;child;child=child->Next)Reset_Child_Tree_Recursive(child); }
    }
    *&engine::profiling::Slow_Frame().Previous_Elapsed=elapsed;
}
REIMPL_REPLACE(0x140215b90,leaf::Refresh_Slow_Frame_Profile_VZ);
float Get_Production_Deficit_VZ(void*,std::int32_t index,void* source) {
    auto* owner=static_cast<Production_Owner_VZ*>(source);
    auto* groups=*engine::ai::Selection_Cache_Buffer<Production_Group_VZ*>(engine::ai::Selection_Buffer::GoalRecords);auto* group=groups+index;
    auto cursor=group->Cursor;const auto count=static_cast<std::int32_t>(group->Indices.size());auto selected=group->Default;
    if(cursor>=0&&count>0)for(std::int32_t i=0;i<count;++i) {
        auto* record=owner->Records+group->Indices.First[cursor];
        if(record->Requirement->Percent||static_cast<std::int32_t>(record->Values.size())<record->Requirement->Count) {selected=group->Indices.First[cursor];break;}
        cursor=(cursor+1<count)?cursor+1:0;
    }
    group->Selected=selected;
    void* type=owner->Types[index];groups=*engine::ai::Selection_Cache_Buffer<Production_Group_VZ*>(engine::ai::Selection_Buffer::GoalRecords);group=groups+index;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(group->Indices.size());++i) {
        auto* record=owner->Records+group->Indices.First[i];const auto percentage=record->Requirement->Percent;
        if(percentage) {
            if(!owner->Policy->Enabled)return ::engine::constants::Scalar_One;
            const float needed=(static_cast<float>(percentage)/ (100.0f))*owner->Scale;
            const auto cost=static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr));
            if(needed>static_cast<float>(cost)+record->Accumulated)return ::engine::constants::Scalar_One;
        }else {
            const auto size=(reinterpret_cast<std::intptr_t>(record->Values.Last)-reinterpret_cast<std::intptr_t>(record->Values.First))>>2;
            if(static_cast<std::int32_t>(size)<record->Requirement->Count) {
                const auto unsigned_size=static_cast<std::uint64_t>(size);
                float amount=unsigned_size<=0x7fffffffffffffffULL?static_cast<float>(size):static_cast<float>((unsigned_size>>1)|(unsigned_size&1))*2.0f;
                return ::engine::constants::Scalar_One-amount/static_cast<float>(record->Requirement->Count);
            }
        }
    }
    groups=*engine::ai::Selection_Cache_Buffer<Production_Group_VZ*>(engine::ai::Selection_Buffer::GoalRecords);
    if(*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag526)&&groups[index].Flag)return 0.0f;
    // Preserve the original sentinel bits 0x5d5e0b6b, loaded at 14072a371.
    return (0x1.bc16d6p+59f);
}
REIMPL_REPLACE(0x14072a170,leaf::Get_Production_Deficit_VZ);
void Propagate_Unteamed_Objects_VZ(void*,void* source,void* target) {
    auto* object=static_cast<Radius_Object_VZ*>(source);auto* center=static_cast<Radius_Object_VZ*>(target);
    if(!object||!center||!center->Spatial)return;
    // Signature from call sites 1404f3479/1404f36f5/1404f37e5: rcx receiver, edx=3, rax behavior.
    void* behavior=Virtual_VZ<void*>(target,2,std::uint32_t{3});if(!behavior)return;
    auto* members=reinterpret_cast<Object_Array_VZ*>(gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(source)));if(!members)return;
    float radius=object->Type->Radius;
    auto** data=members->Data;const auto count=members->Count;
    for(std::int32_t i=0;i<count;++i)if(data[i]&&!(radius>data[i]->Type->Radius))radius=data[i]->Type->Radius;
    if(!(radius>0.0f)) {
        Append_Unteamed_Object_CC(behavior,source);
        for(std::int32_t i=0;i<members->Count;++i)if(members->Data[i])Append_Unteamed_Object_CC(behavior,members->Data[i]);
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner_Id);Notify_Owner_Visibility_VR(target,player);return;
    }
    float point[3];std::memcpy(point,center->Position,sizeof point);
    auto* table=static_cast<Child_Table_VZ*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    auto* nearby=static_cast<Object_Array_VZ*>(Filter_Objects_KX(table->Objects,3,-1,-1,point,radius,0x7fffffff,-1));if(!nearby)return;
    auto append=[&](Radius_Object_VZ* member) {
        const double distance=static_cast<double>(member->Type->Radius)*static_cast<double>(member->Type->Radius);
        for(std::int32_t i=0;i<nearby->Count;++i)if(auto* other=nearby->Data[i]) {
            float position[3];std::memcpy(position,center->Position,sizeof position);
            if(!(gameobject::Get_Squared_Distance_To_Point(reinterpret_cast<GameObjectClass*>(other),position)>distance)) {
                void* receiver=Virtual_VZ<void*>(other,2,std::uint32_t{3});if(receiver)Append_Unteamed_Object_CC(receiver,member);
            }
        }
    };
    append(object);
    for(std::int32_t i=0;i<members->Count;++i)if(auto* member=members->Data[i]) { if(member->Type->Radius==0.0f)Append_Unteamed_Object_CC(behavior,member);else append(member); }
    for(std::int32_t i=0;i<nearby->Count;++i)if(auto* other=nearby->Data[i]) { void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner_Id);Notify_Owner_Visibility_VR(other,player); }
}
REIMPL_REPLACE(0x1404f3430,leaf::Propagate_Unteamed_Objects_VZ);
}

namespace {
// The cache's stored context is only 0x48 bytes; its value is at +0x70.
struct Evaluation_Cache_Node_VZ { Evaluation_Cache_Node_VZ* Left; Evaluation_Cache_Node_VZ* Parent; Evaluation_Cache_Node_VZ* Right; std::uint8_t Color; std::uint8_t Is_Nil; std::uint8_t Pad1A[0xe]; std::uint8_t Bindings[0x48]; double Value; std::uint32_t Frame; };
static_assert(offsetof(Evaluation_Cache_Node_VZ,Left)==0);
static_assert(offsetof(Evaluation_Cache_Node_VZ,Parent)==8);
static_assert(offsetof(Evaluation_Cache_Node_VZ,Right)==0x10);
static_assert(offsetof(Evaluation_Cache_Node_VZ,Is_Nil)==0x19);
static_assert(offsetof(Evaluation_Cache_Node_VZ,Bindings)==0x28);
static_assert(offsetof(Evaluation_Cache_Node_VZ,Value)==0x70);
static_assert(offsetof(Evaluation_Cache_Node_VZ,Frame)==0x78);
struct Cache_Context_VZ { std::uint8_t Pad[0x28]; void* Lookup; std::uint8_t Pad30[0x70]; void* Context; };
static_assert(offsetof(Cache_Context_VZ,Lookup)==0x28);
static_assert(offsetof(Cache_Context_VZ,Context)==0xa0);
struct Evaluation_Cache_VZ { std::uint8_t Pad[0x88]; bool(*Callback)(void*,void*,double*); std::int32_t Adjustment; std::uint8_t Pad94[0xc]; Evaluation_Cache_Node_VZ* Head; std::uint64_t Size; std::uint8_t PadB0[0x28]; Cache_Context_VZ* Context; };
static_assert(offsetof(Evaluation_Cache_VZ,Callback)==0x88);
static_assert(offsetof(Evaluation_Cache_VZ,Adjustment)==0x90);
static_assert(offsetof(Evaluation_Cache_VZ,Head)==0xa0);
static_assert(offsetof(Evaluation_Cache_VZ,Size)==0xa8);
static_assert(offsetof(Evaluation_Cache_VZ,Context)==0xd8);
struct Perception_Context_VZ { std::uint8_t Map[0x50]; void* Object; };
static_assert(offsetof(Perception_Context_VZ,Object)==0x50);
static_assert(sizeof(Perception_Context_VZ)==0x58);
Evaluation_Cache_Node_VZ* Next_Cache_Node_VZ(Evaluation_Cache_Node_VZ* node) {
    auto* right=node->Right;
    if(right->Is_Nil) { auto* parent=node->Parent;while(!parent->Is_Nil&&node==parent->Right) {node=parent;parent=parent->Parent;} return parent; }
    node=right;while(!node->Left->Is_Nil)node=node->Left;return node;
}
struct Fleet_List_VZ { std::uint64_t Unused; Radius_Object_VZ** Data; std::int32_t Count; };
static_assert(offsetof(Fleet_List_VZ,Data)==8);
static_assert(offsetof(Fleet_List_VZ,Count)==0x10);
struct Widget_Strings_VZ { std::uint8_t Pad[0x58]; game_stl::Vector<String> Strings; };
static_assert(offsetof(Widget_Strings_VZ,Strings)==0x58);
struct Fleet_Widget_VZ { void* Vtable; std::uint8_t Pad8[0x78]; Widget_Strings_VZ* Data; };
static_assert(offsetof(Fleet_Widget_VZ,Data)==0x80);
struct Player_Color_VZ { std::uint8_t Pad[0x68]; void* Color; };
static_assert(offsetof(Player_Color_VZ,Color)==0x68);
struct Key_Map_VZ { void* Head; std::uint64_t Size; std::uint64_t Unknown; std::uint16_t Flags; std::uint8_t Pad1A[6]; };
static_assert(sizeof(Key_Map_VZ)==0x20);
static_assert(offsetof(Key_Map_VZ,Head)==0);
static_assert(offsetof(Key_Map_VZ,Size)==8);
static_assert(offsetof(Key_Map_VZ,Unknown)==0x10);
static_assert(offsetof(Key_Map_VZ,Flags)==0x18);
struct Key_Map_Node_VZ { Key_Map_Node_VZ* Left; Key_Map_Node_VZ* Parent; Key_Map_Node_VZ* Right; std::uint8_t Color; std::uint8_t Is_Nil; std::uint8_t Pad1A[6]; std::uint32_t Key; std::uint32_t Pad24; Key_Map_VZ Map; };
static_assert(sizeof(Key_Map_Node_VZ)==0x48);
static_assert(offsetof(Key_Map_Node_VZ,Left)==0);
static_assert(offsetof(Key_Map_Node_VZ,Parent)==8);
static_assert(offsetof(Key_Map_Node_VZ,Right)==0x10);
static_assert(offsetof(Key_Map_Node_VZ,Color)==0x18);
static_assert(offsetof(Key_Map_Node_VZ,Is_Nil)==0x19);
static_assert(offsetof(Key_Map_Node_VZ,Key)==0x20);
static_assert(offsetof(Key_Map_Node_VZ,Map)==0x28);
struct Key_Map_Tree_VZ { Key_Map_Node_VZ* Head; std::uint64_t Size; };
static_assert(offsetof(Key_Map_Tree_VZ,Head)==0);
static_assert(offsetof(Key_Map_Tree_VZ,Size)==8);
struct Key_Map_Owner_VZ { std::uint8_t Pad[0x2e0]; Key_Map_Tree_VZ Tree; };
static_assert(offsetof(Key_Map_Owner_VZ,Tree)==0x2e0);
struct Tree_Position_VZ { Key_Map_Node_VZ* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(offsetof(Tree_Position_VZ,Parent)==0);
static_assert(offsetof(Tree_Position_VZ,Left)==8);
void Destroy_Key_Map_VZ(Key_Map_VZ* map) {
    auto* head=static_cast<Key_Map_Node_VZ*>(map->Head);
    ::engine::modifiers::Erase_Modifier_Tree(map,map,head->Parent);
    head->Parent=head;head->Left=head;head->Right=head;map->Size=0;map->Unknown=0;map->Flags=0;
    ::engine::modifiers::Erase_Modifier_Tree(map,map,static_cast<Key_Map_Node_VZ*>(map->Head)->Parent);
    game_stl::Game_Delete(map->Head,0x40);
}
}
namespace leaf {
void Refresh_Evaluation_Cache_VZ(void* self,void* object) {
    auto* cache=static_cast<Evaluation_Cache_VZ*>(self);if(!cache->Context||!object||!cache->Context->Context)return;
    auto* context=static_cast<Cache_Context_VZ*>(cache->Context->Context);
    Perception_Context_VZ perception;
    Construct_Hash_Map_U32_JL(&perception,reinterpret_cast<std::uint64_t>(context));
    perception.Object=object;Insert_Evaluator_Alias_QQ(&perception,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),static_cast<Player_Id_VZ*>(object)->Object_Id);
    if(Owner_Index_Lookup_Field30(context->Lookup)) { auto* other=static_cast<Player_Id_VZ*>(Owner_Index_Lookup_Field30(context->Lookup));Insert_Evaluator_Alias_QQ(&perception,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),other->Object_Id); }
    // Signature from call site 14065ace7: rcx context, rdx perception, result ignored.
    Virtual_VZ<void>(cache->Context,4,&perception);
    if(cache->Size<=100)for(auto* node=cache->Head->Left;node!=cache->Head;node=Next_Cache_Node_VZ(node)) {
        Binding_Context_VZ bindings;Construct_Perception_Bindings_QF(&bindings);bindings.Context=&perception;bindings.First=nullptr;bindings.Last=nullptr;bindings.State=0;
        Assign_Perception_Bindings_QF(&bindings,node->Bindings);
        double result;
        // Signature from call site 14065ad6d: rcx=context+signed adjustment, rdx bindings, r8 double output; al tested.
        if(cache->Callback(reinterpret_cast<std::uint8_t*>(cache->Context)+cache->Adjustment,&bindings,&result)) {node->Value=result;node->Frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();}
        Destroy_Perception_Bindings_VT(&bindings);
    }
    foundation::Destroy_Trivial_Hash_Map32(&perception);
}
REIMPL_REPLACE(0x14065ac40,leaf::Refresh_Evaluation_Cache_VZ);
namespace {constinit const float Fleet_Widget_Divisor_VZ=-2.0f;constinit const char Fleet_Widget_Stealth_Icon_VZ[]="i_icon_stealth.tga";}
void Update_Fleet_Widget_VZ(void* self,void* source,void* target,std::uint8_t raid,std::uint8_t fleet_only) {
    auto* list=static_cast<Fleet_List_VZ*>(source);auto* widget=static_cast<Fleet_Widget_VZ*>(target);
    String name;name.Capacity=15;name.Pointer=nullptr;name.Size=0;Select_Unit_Type_Name_VU(self,source,&name,fleet_only);
    float color[4];Float4_Set_One(color);bool stealth=true;
    for(std::int32_t i=0;i<list->Count;++i)if(auto* unit=list->Data[i]) {
        auto* player=static_cast<Player_Color_VZ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),unit->Owner_Id));
        std::memcpy(color,Select_Field_By_Current(player?player->Color:nullptr,0),sizeof color);
        if(!(Get_Object_Gate(unit)&0xff)) {stealth=false;break;}
    }
    const auto divisor=*engine::config::Game_Constants_Field<std::int32_t,0x1398>();
    const auto numerator=static_cast<std::int32_t>(static_cast<std::uint32_t>(list->Count)-1+static_cast<std::uint32_t>(divisor));
    auto index=numerator/divisor;const auto last=static_cast<std::int32_t>(widget->Data->Strings.size())-1;if(index>last)index=last;
    auto image_setter=(*static_cast<void(***)(void*,const char*)>(target))[22];
    const char* image=statics::String_Element_Or_Null<0x58>(static_cast<const std::uint8_t*>(target),static_cast<std::uint32_t>(index));
    // Signature from call sites 1403df158/180: rcx widget, rdx text, third argument zero at slot 20.
    image_setter(target,image);Virtual_VZ<void>(target,20,name.Size?name.c_str():nullptr,std::uint32_t{0});
    // Signature from call site 1403df198: rcx widget, xmm1 float; rdx is volatile after direct getter.
    auto setter=(*static_cast<void(***)(void*,float)>(target))[8];
    float* scale=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(target));setter(target,*scale);
    float white[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(white,255,255,255,255);
    const char* icon=stealth?Fleet_Widget_Stealth_Icon_VZ:(raid?"i_icon_raid.tga":nullptr);
    // Signature from call sites 1403df1db/1eb/1f8/20e/21e/272: rcx receiver, rdx argument, ignored returns.
    Virtual_VZ<void>(target,27,icon);Virtual_VZ<void>(target,2,white);Virtual_VZ<void>(target,3,color);

    Virtual_VZ<void>(target,85,white);float size[2];Virtual_VZ<void>(target,87,size);
    const float delta=size[1]-white[1];float* stride=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(target));
    float position[2]={0,delta/ *static_cast<const volatile float*>(&Fleet_Widget_Divisor_VZ)+static_cast<float>(index)* *stride};
    Virtual_VZ<void>(target,72,position);
    if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x1403df060,leaf::Update_Fleet_Widget_VZ);
void* Find_Or_Add_Lowercase_Key_Map_VZ(void* self,void* source) {
    auto* text=static_cast<String*>(source);if(!text->Size)return nullptr;
    String key;Copy_String_Construct(&key,text);
    auto* first=const_cast<char*>(key.c_str());auto* last=first+key.Size;
    for(auto* ch=first;ch!=last;++ch)*ch=static_cast<char>(foundation::Lowercase_Character(static_cast<std::int32_t>(*ch)));
    const auto hash=crc32_bytes_Entry(key.c_str(),static_cast<std::uint32_t>(key.Size),0);
    auto* tree=&static_cast<Key_Map_Owner_VZ*>(self)->Tree;
    auto lower=[&](Tree_Position_VZ* position) {
        auto* best=tree->Head;auto* node=tree->Head->Parent;position->Parent=node;position->Left=0;
        while(!node->Is_Nil) {position->Parent=node;if(node->Key<hash) {position->Left=0;node=node->Right;}else {best=node;position->Left=1;node=node->Left;}}
        return best;
    };
    Tree_Position_VZ location;auto* node=lower(&location);
    if(node->Is_Nil||hash<node->Key||node==tree->Head) {
        Key_Map_VZ original;original.Size=0;original.Head=game_stl::Game_New(0x40);
        auto* head=static_cast<Key_Map_Node_VZ*>(original.Head);head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->Is_Nil=1;
        original.Unknown=0;original.Flags=0;
        Key_Map_VZ copy;Copy_Object_Key_Map_VT(&copy,&original);
        node=lower(&location);
        if(node->Is_Nil||hash<node->Key) {
            if(tree->Size==0x38e38e38e38e38eULL)Throw_Vector_Too_Long_RZ();
            auto* fresh=static_cast<Key_Map_Node_VZ*>(game_stl::Game_New(0x48));fresh->Key=hash;Copy_Object_Key_Map_VT(&fresh->Map,&copy);
            fresh->Left=tree->Head;fresh->Parent=tree->Head;fresh->Right=tree->Head;fresh->Color=0;fresh->Is_Nil=0;
            node=static_cast<Key_Map_Node_VZ*>(Insert_Tree_Node_QI(tree,&location,fresh));
        }
        Destroy_Key_Map_VZ(&copy);Destroy_Key_Map_VZ(&original);
    }
    if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
    return &node->Map;
}
REIMPL_REPLACE(0x140526f60,leaf::Find_Or_Add_Lowercase_Key_Map_VZ);
}

namespace {
struct Credits_Node_VZ { Credits_Node_VZ* Next; Credits_Node_VZ* Previous; void* Object; };
static_assert(sizeof(Credits_Node_VZ)==0x18);
static_assert(offsetof(Credits_Node_VZ,Next)==0);
static_assert(offsetof(Credits_Node_VZ,Previous)==8);
static_assert(offsetof(Credits_Node_VZ,Object)==0x10);
struct Credits_List_VZ { Credits_Node_VZ* Head; std::uint64_t Size; };
static_assert(offsetof(Credits_List_VZ,Head)==0);
static_assert(offsetof(Credits_List_VZ,Size)==8);
void Clear_Credits_List_VZ(Credits_List_VZ* list) {
    list->Head->Previous->Next=nullptr;
    for(auto* node=list->Head->Next;node;) {auto* next=node->Next;game_stl::Game_Delete(node,0x18);node=next;}
    list->Head->Next=list->Head;list->Head->Previous=list->Head;list->Size=0;
}
void Append_Credits_VZ(Credits_List_VZ* list,void* object) {
    auto* head=list->Head;
    if(list->Size==0xaaaaaaaaaaaaaaaULL)reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
    auto* node=static_cast<Credits_Node_VZ*>(game_stl::Game_New(0x18));node->Object=object;++list->Size;
    auto* previous=head->Previous;node->Next=head;node->Previous=previous;head->Previous=node;previous->Next=node;
    reimpl::original<void(*)(void*,void*)>(0x14025c220)(engine::ui::Movie_UI_Scene<void*>(),object);
}
}
namespace leaf {
void Initialize_Credits_VZ() {
    Clear_Credits_List_VZ(engine::video::Field<Credits_List_VZ,0x140b306f8>());
    Clear_Credits_List_VZ(engine::video::Field<Credits_List_VZ,0x140b30708>());
    String source;Copy_String_Construct(&source,engine::config::Game_Constants_Field<String,0x118b8>());
    const auto font_height=*engine::config::Game_Constants_Field<std::int32_t,0x118d8>();
    float components[12];std::memcpy(components,engine::config::Game_Constants_Field<float,0x118e0>(),sizeof components);
    const float spacing_pixels=std::floor(*engine::config::Game_Constants_Field<float,0x118b0>()*static_cast<float>(Read_Second_Of_Zeroed_Pair()));
    const float one=(1.0f);
    const float spacing=spacing_pixels*(one/static_cast<float>(Read_Second_Of_Zeroed_Pair()));
    const float line_height=one/static_cast<float>(Read_Second_Of_Zeroed_Pair());
    float colors[4][4];for(auto& color:colors)Float4_Set_One(color);
    for(std::size_t i=0;i<4;++i)engine::graphics::Store_Four_Floats(colors[i],components[i*3],components[i*3+1],components[i*3+2],one);
    String font_name; font_name.Pointer=nullptr;font_name.Size=0;font_name.Capacity=15;
    Assign_String_TA(&font_name,source.c_str(),std::strlen(source.c_str()));
    *engine::video::Field<void*,0x140b306c8>()=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&font_name,font_height,1,0,0,one);
    game_stl::Tidy(&font_name);
    const auto count=localization::Row_Count(localization::Credits_As<void>());
    const float two=(2.0f);
    float y=line_height/two+one;
    for(std::int32_t i=0;i<count;++i) {
        WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
        auto* original=static_cast<WString*>(static_cast<void*>(localization::Wide_Row(localization::Credits_Text(),static_cast<std::uint32_t>(i))));
        if(&text!=original)Assign_Wide_Text_TC(&text,original->c_str(),original->Size);
        auto* record=static_cast<String*>(static_cast<void*>(localization::Narrow_Row(localization::Credits_Text(),static_cast<std::uint32_t>(i))));
        String content;content.Size=record->Size;
        if(record->Size<16) {content.Capacity=15;std::memcpy(content.Buffer,record->c_str(),16);}
        else {content.Capacity=record->Size|15; if(content.Capacity>0x7fffffffffffffffULL)content.Capacity=0x7fffffffffffffffULL;content.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(content.Capacity+1));std::memcpy(content.Pointer,record->c_str(),record->Size+1);}
        float color[4],shadow[4];Copy_Float4(color,colors[0]);Copy_Float4(shadow,colors[1]);
        if(std::strstr(content.c_str(),"HEADER")) {std::memcpy(color,colors[2],16);std::memcpy(shadow,colors[3],16);}
        if(text.Size==5&&std::memcmp(text.c_str(),L"[TBL]",10)==0) {text.Size=0;const_cast<wchar_t*>(text.c_str())[0]=0;}
        void* object=game_stl::Game_New(0xc8);
        if(object) {alignas(16) std::uint8_t temporary[0xb8];auto* copied=Copy_Float4(reinterpret_cast<float*>(temporary),color);object=Construct_Positioned_Draw_Text_TZ(object,&text,0.0f,0.0f,copied,*engine::video::Field<void*,0x140b306c8>(),0,0);}
        // Signature from call sites 14044eb95/ebb0/ebbd/ebcd: rcx object, xmm1/2 position, rdx color pointers; slot 16 returns xmm0.
        const float width=Virtual_VZ<float>(object,16);Virtual_VZ<void>(object,3,(one-width)/two,y);
        Virtual_VZ<void>(object,24,color);Virtual_VZ<void>(object,25,shadow);
        Append_Credits_VZ(engine::video::Field<Credits_List_VZ,0x140b306f8>(),object);y+=spacing;

        game_stl::Tidy(&content);game_stl::Tidy(&text);
    }
    const std::uintptr_t names[]={0x11918,0x11948,0x11978};
    const std::uintptr_t widths[]={0x11938,0x11968,0x11998};
    const std::uintptr_t offsets[]={0x11940,0x11970,0x119a0};
    for(std::size_t i=0;i<3;++i)if(void* object=Create_Texture_Rect_From_Name_PB(engine::config::Game_Constants_Offset<String>(names[i])->c_str())) {
        // Signature from call sites 14044ed0a..14044eefd: rcx receiver, xmm0 dimensions; xmm1/2 setters, ignored returns.
        auto** table=*static_cast<void***>(object);
        const float height=reinterpret_cast<float(*)(void*)>(table[17])(object);
        const float product=height* *engine::config::Game_Constants_Offset<float>(widths[i]);
        const float width=Virtual_VZ<float>(object,16);
        reinterpret_cast<void(*)(void*,float,float)>(table[4])(object,*engine::config::Game_Constants_Offset<float>(widths[i]),product/width);
        if(i==0)Virtual_VZ<void>(object,3,0.0f,y+ *engine::config::Game_Constants_Offset<float>(offsets[i]));
        else {table=*static_cast<void***>(object);const float position_y=y+ *engine::config::Game_Constants_Offset<float>(offsets[i]);const float actual=Virtual_VZ<float>(object,16);const float half=(0.5f);const float x=i==1?half-actual*half:one-actual;reinterpret_cast<void(*)(void*,float,float)>(table[3])(object,x,position_y);}
        Append_Credits_VZ(engine::video::Field<Credits_List_VZ,0x140b30708>(),object);
    }
    String music;music.Pointer=static_cast<char*>(game_stl::Game_New(0x20));music.Size=0x18;music.Capacity=0x1f;std::memcpy(music.Pointer,"Game_Credits_Music_Event",0x18);music.Pointer[0x18]=0;
    void* entry=Find_Name_Value_Sentinel18(audio::Music_Field<void,0x0>(),&music);game_stl::Tidy(&music);
    if(entry) {Set_Index_Of_Matching_Entries(audio::Music_Field<void,0x0>(),entry,0);Queue_Playback_TX(audio::Music_Field<void,0x0>(),entry,14,1,0);}
    *engine::video::Field<std::uint32_t,0x140b3069c>()=engine::timing::Clock_Ticks()- engine::timing::Clock_Origin(); // timeGetTime import slot
    *engine::video::Field<std::uint32_t,0x140b306d8>()=0;if(!engine::development::Background())SetPriorityClass(GetCurrentProcess(),0x8000);
    game_stl::Tidy(&source);
}
REIMPL_REPLACE(0x14044e5a0,leaf::Initialize_Credits_VZ);
}

namespace engine::ai {
bool Planet_Callback_6dabc0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Token_Ratio_VZ(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_66a420(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Owner_Difference_VZ(p,in,const_cast<double*>(out)))!=0;}
}
