#include "game/application/space_restore_trace.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/perception_grid_lists.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/saves/path_storage.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include <cstdint>
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/foundation/enum_conversion.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/render/shader_quality.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/console/resources.hpp"
#include "game/platform/steam_context.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/input/ime_state.hpp"
#include "game/audio/stream_list.hpp"
#include "game/audio/fixed_bank.hpp"
#include "game/audio/timed_streams.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/render/global_colors.hpp"
#include "game/foundation/formatting.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/effect_techniques.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/model_access.hpp"
#include "game/render/device_state.hpp"
#include "game/net/nat_utility.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/rate_budget.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Recovery group UU. Names without RTTI are descriptive; original names unknown.
#include "game/players/registry_access.hpp"
#include "leaf_api_uu.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/net/bit_stream.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstring>
#include <intrin.h>

namespace {
using U32=std::uint32_t; using I32=std::int32_t; using Word=std::uintptr_t;
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class Fn> Fn Slot_UU(void* object,std::size_t index) {return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]);}
// Layouts below follow the fields read/written in the assigned disassemblies.
struct ObjectOwner {std::uint8_t Pad[0x28]; void* Object;}; FIELD(ObjectOwner,Object,0x28);
struct TypeLink {void* Vtable; TypeLink* Base;}; FIELD(TypeLink,Base,8);
struct Ability {void* Vtable; std::uint8_t Pad08[0x30]; I32 Id;}; FIELD(Ability,Id,0x38);
struct AbilityType {std::uint8_t Pad[0x1a98]; Ability** First; Ability** Last;}; FIELD(AbilityType,First,0x1a98); FIELD(AbilityType,Last,0x1aa0);
struct AbilityOwner {std::uint8_t Pad[0x10]; void* Object; AbilityType* Type; std::uint8_t Disabled;}; FIELD(AbilityOwner,Object,0x10); FIELD(AbilityOwner,Type,0x18); FIELD(AbilityOwner,Disabled,0x20);
struct HeroOwner {std::uint8_t Pad[0xa0]; void* Hero; std::uint8_t PadA8[0x20]; I32 FirstFrame;}; FIELD(HeroOwner,Hero,0xa0); FIELD(HeroOwner,FirstFrame,0xc8);
struct PlayerOptions {std::uint8_t Pad[0xa0]; I32 Id; std::uint8_t Tail[0x134];}; FIELD(PlayerOptions,Id,0xa0); static_assert(sizeof(PlayerOptions)==0x1d8);
struct Lobby {std::uint8_t Pad[0x2b8]; PlayerOptions* First; PlayerOptions* Last; std::uint8_t Pad2c8[0x7c]; std::uint8_t Active;}; FIELD(Lobby,First,0x2b8); FIELD(Lobby,Last,0x2c0); FIELD(Lobby,Active,0x344);
struct LocalPlayer {std::uint8_t Pad[0x20]; game_stl::WString Name; std::uint8_t Pad40[0x78]; I32 State; std::uint8_t Ready;}; FIELD(LocalPlayer,Name,0x20); FIELD(LocalPlayer,State,0xb8); FIELD(LocalPlayer,Ready,0xbc);
struct NetworkOwner {std::uint8_t Pad[0xc4]; std::uint8_t Dirty; std::uint8_t PadC5[0x153]; U32 Sequence; U32 Id;}; FIELD(NetworkOwner,Dirty,0xc4); FIELD(NetworkOwner,Sequence,0x218); FIELD(NetworkOwner,Id,0x21c);
struct Packet {std::uint8_t Pad[0x78]; U32 Kind; std::uint8_t Pad7c[4]; U32 Sequence;}; FIELD(Packet,Kind,0x78); FIELD(Packet,Sequence,0x80);
struct ThreadHandler {std::uint8_t Pad[0xa0]; std::uint16_t Port; std::uint8_t PadA2[0x3e]; void* Settings;}; FIELD(ThreadHandler,Port,0xa0); FIELD(ThreadHandler,Settings,0xe0);
struct TextRows {std::uint8_t Pad[0x10]; std::uint8_t NewRow; std::uint8_t Pad11[7]; game_stl::WString* First; game_stl::WString* Last;}; FIELD(TextRows,NewRow,0x10); FIELD(TextRows,First,0x18); FIELD(TextRows,Last,0x20);
struct SteamOwner {std::uint8_t Pad[0x160]; std::uint64_t LobbyId;}; FIELD(SteamOwner,LobbyId,0x160);
struct SteamContext {std::uint8_t Pad[0x20]; void* Matchmaking;}; FIELD(SteamContext,Matchmaking,0x20);
struct ChatRecord {U32 Kind; U32 Pad04; game_stl::String Text; Word Data; Word Tail;}; FIELD(ChatRecord,Kind,0); FIELD(ChatRecord,Text,8); FIELD(ChatRecord,Data,0x28); FIELD(ChatRecord,Tail,0x30); static_assert(sizeof(ChatRecord)==0x38);
struct ModelOwner {std::uint8_t Pad[0x48]; void* Model;}; FIELD(ModelOwner,Model,0x48);
struct ModelItem {std::uint8_t Pad[0x30]; std::uint8_t Flags;}; FIELD(ModelItem,Flags,0x30);
struct Garrison {std::uint8_t Pad[0x2a8]; I32 State;}; FIELD(Garrison,State,0x2a8);
struct ObjectGarrison {std::uint8_t Pad[0x38]; std::uint8_t Signals[0x70]; Garrison* GarrisonData;}; FIELD(ObjectGarrison,Signals,0x38); FIELD(ObjectGarrison,GarrisonData,0xa8);
struct EffectOwner {std::uint8_t Pad[0x196]; std::uint8_t PlayerEffects;}; FIELD(EffectOwner,PlayerEffects,0x196);
struct EvaluatorOwner {std::uint8_t Pad[0x98]; void* Object; void* Context;}; FIELD(EvaluatorOwner,Object,0x98); FIELD(EvaluatorOwner,Context,0xa0);
struct ObjectTypeOwner {std::uint8_t Pad[0x298]; void* Type;}; FIELD(ObjectTypeOwner,Type,0x298);
struct EvaluatorContext {std::uint8_t Pad[0xf0]; void* Target;}; FIELD(EvaluatorContext,Target,0xf0);
struct TargetValue {std::uint8_t Pad[0x28]; void* Value;}; FIELD(TargetValue,Value,0x28);
struct ValueListOwner {std::uint8_t Pad[0x50]; void* ListOwner;}; FIELD(ValueListOwner,ListOwner,0x50);
struct ListHolder {std::uint8_t Pad[0x40]; void* List;}; FIELD(ListHolder,List,0x40);
struct EvalNode {void* Unused; EvalNode* Next; void* Unused10; void* Member;}; FIELD(EvalNode,Next,8); FIELD(EvalNode,Member,0x18);
struct EvalList {void* Vtable; EvalNode Sentinel;}; FIELD(EvalList,Sentinel,8);
struct EvalRecord {I32 Key; std::uint8_t Pad04[0x2c]; void* Member; std::uint8_t Pad38[0x58]; void* Context;}; FIELD(EvalRecord,Key,0); FIELD(EvalRecord,Member,0x30); FIELD(EvalRecord,Context,0x90);
struct Blob {std::uint8_t Pad[0xcc]; std::uint8_t Visible;}; FIELD(Blob,Visible,0xcc);
struct ObjectVisual {std::uint8_t Pad[0x58]; I32 OwnerId; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x7c]; void* Visual; std::uint8_t Pad108[0x190]; void* Type; std::uint8_t Pad2a0[0x10]; void* Movement;}; FIELD(ObjectVisual,OwnerId,0x58); FIELD(ObjectVisual,Position,0x78); FIELD(ObjectVisual,Visual,0x100); FIELD(ObjectVisual,Type,0x298); FIELD(ObjectVisual,Movement,0x2b0);
struct Visual {std::uint8_t Pad[0x130]; void* Emitter; std::uint8_t Pad138[0x248]; Blob* SpaceBlob; void* LandBlob;}; FIELD(Visual,Emitter,0x130); FIELD(Visual,SpaceBlob,0x380); FIELD(Visual,LandBlob,0x388);
struct BlobOwner {std::uint8_t Pad[0x190]; void* Enabled; std::uint8_t Pad198[0x18]; std::uint8_t Force;}; FIELD(BlobOwner,Enabled,0x190); FIELD(BlobOwner,Force,0x1b0);
struct BlobType {std::uint8_t Pad[0x23e8]; float Radius;}; FIELD(BlobType,Radius,0x23e8);
struct RadiusRecord {std::uint8_t Pad[0x20]; float Radius;}; FIELD(RadiusRecord,Radius,0x20);
struct Movement {std::uint8_t Pad[0x348]; std::int8_t State;}; FIELD(Movement,State,0x348);
struct MovingObject {std::uint8_t Pad[0xa8]; void* Locomotor; std::uint8_t PadB0[0x200]; void* MovementData;}; FIELD(MovingObject,Locomotor,0xa8); FIELD(MovingObject,MovementData,0x2b0);
struct MultiNode {void* RingNext; void* ChainNext; void* RingPrev; void* Reserved; void* Owner;}; FIELD(MultiNode,RingNext,0); FIELD(MultiNode,ChainNext,8); FIELD(MultiNode,RingPrev,0x10); FIELD(MultiNode,Reserved,0x18); FIELD(MultiNode,Owner,0x20);
struct MultiList {void* Vtable; MultiNode Sentinel; I32 Count,Increment,Stamp; U32 Padding; void* Storage;}; FIELD(MultiList,Sentinel,8); FIELD(MultiList,Count,0x30); FIELD(MultiList,Increment,0x34); FIELD(MultiList,Stamp,0x38); FIELD(MultiList,Storage,0x40); static_assert(sizeof(MultiList)==0x48);
struct MovingOwner {std::uint8_t Pad[0x40]; MultiList* Objects;}; FIELD(MovingOwner,Objects,0x40);
struct WrapperChildren {std::uint8_t Pad[0x78]; void** First; void** Last;}; FIELD(WrapperChildren,First,0x78); FIELD(WrapperChildren,Last,0x80);
struct SignalObject {std::uint8_t Pad[0x60]; void* Object;}; FIELD(SignalObject,Object,0x60);
struct ShadowOwner {U32 Id,Reserved; I32 Count,Index,State,OtherIndex,Value; U32 Pad1c; MultiList List; game_stl::Vector<void*> Items;}; FIELD(ShadowOwner,Id,0); FIELD(ShadowOwner,Reserved,4); FIELD(ShadowOwner,Count,8); FIELD(ShadowOwner,Index,0xc); FIELD(ShadowOwner,State,0x10); FIELD(ShadowOwner,OtherIndex,0x14); FIELD(ShadowOwner,Value,0x18); FIELD(ShadowOwner,List,0x20); FIELD(ShadowOwner,Items,0x68); static_assert(sizeof(ShadowOwner)==0x80);
struct ShadowTable {void* Vtable; ShadowOwner* Data; I32 Size; I32 Capacity;}; FIELD(ShadowTable,Data,8); FIELD(ShadowTable,Size,0x10); FIELD(ShadowTable,Capacity,0x14);
struct NameNode {NameNode* Next; NameNode* Prev; game_stl::String Name; void* Value;}; FIELD(NameNode,Prev,8); FIELD(NameNode,Name,0x10); FIELD(NameNode,Value,0x30);
struct NameBucket {NameNode* First; NameNode* Last;};
struct NameMap {std::uint8_t Pad[8]; Word HashState; NameNode* Head; Word Size; NameBucket* Buckets; std::uint8_t Pad28[0x10]; Word Mask;}; FIELD(NameMap,HashState,8); FIELD(NameMap,Head,0x10); FIELD(NameMap,Buckets,0x20); FIELD(NameMap,Mask,0x38);
struct IntNode {IntNode* Next; IntNode* Prev; I32 Key; U32 Pad14; game_stl::Vector<U32> Values;}; FIELD(IntNode,Prev,8); FIELD(IntNode,Key,0x10); FIELD(IntNode,Values,0x18);
struct IntBucket {IntNode* First; IntNode* Last;};
struct IntMapOwner {std::uint8_t Pad[0x80]; IntNode* Head; Word Size; IntBucket* Buckets; std::uint8_t Pad98[0x10]; Word Mask;}; FIELD(IntMapOwner,Head,0x80); FIELD(IntMapOwner,Buckets,0x90); FIELD(IntMapOwner,Mask,0xa8);
struct KeyObject {std::uint8_t Pad[0x50]; U32 Key;}; FIELD(KeyObject,Key,0x50);
// Shared globals are accessed through their relocated original addresses.
void Register_Singleton_UU(Word va) {auto* list=&foundation::Singleton_Registry(); void* entry=reimpl::at<void>(va); if(list->Last!=list->End){*list->Last=entry;++list->Last;}else foundation::Append_Singleton_Holder(entry);}
bool Has_Type_UU(void* object,Word type) {if(!object)return false; // signature from call sites 1406b03a9 / 140265979: RCX only, RAX chain.
 auto* link=Slot_UU<TypeLink*(*)(void*)>(object,4)(object);for(;link;link=link->Base)if(type==0x140a12370 ? link==engine::graphics::Hierarchy_Type<TypeLink>() : engine::lua::Type_Matches(link,type))return true;return false;}
}

namespace leaf {
void Update_Hero_Frame_UU(void* self,I32 frame) {auto* p=static_cast<HeroOwner*>(self);if(p->Hero)Update_Hero_Pair_Frame_UK(p->Hero,static_cast<I32>(static_cast<U32>(frame)-static_cast<U32>(p->FirstFrame)));}
REIMPL_REPLACE(0x1405dc450,leaf::Update_Hero_Frame_UU);

void Change_Selection_UU(void* selected,Word,Word pass_r8,Word pass_r9) {if(selected!=*engine::lua::Debugger_Field<void*,0x140b09e78>()){Resize_Reference_Vector_TX(engine::lua::Debugger_Field<void,0x140b09ea8>(),0,pass_r8,pass_r9);*engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()=0;*engine::lua::Debugger_Field<I32,0x140a15834>()=-1;*engine::lua::Debugger_Field<void*,0x140b09e78>()=selected;*engine::lua::Debugger_Field<I32,0x140b09e74>()=1;}}
REIMPL_REPLACE(0x1402531a0,leaf::Change_Selection_UU);

Word Reset_Cursor_UU() {
return Select_Cursor_PO(engine::input::Get_Cursor_Manager(),0,1);
}
REIMPL_REPLACE(0x140033850,leaf::Reset_Cursor_UU);

std::size_t Create_User_Data_Directory_UU() {game_stl::String path;Build_User_Data_Path_UA(&path,engine::saves::Path_Text(engine::saves::Path_Kind::Component)->c_str());Move_Assign_String_KX_Entry(engine::saves::Path_Text(engine::saves::Path_Kind::Directory),&path);game_stl::Tidy(&path);return Create_Path_All_PB(engine::saves::Path_Text(engine::saves::Path_Kind::Directory)->c_str());}
REIMPL_REPLACE(0x140057560,leaf::Create_User_Data_Directory_UU);

Word Garrison_Vehicle_UU(void* self) {Increment_Owned_Garrison_SC(self);auto* p=static_cast<ObjectOwner*>(self);Refresh_Object_Then_Forward(p->Object);auto* object=static_cast<ObjectGarrison*>(p->Object);Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object?object->Signals:nullptr,11,0);return GameObject_Stop_Locomotor_OP(p->Object);}
REIMPL_REPLACE(0x140635f60,leaf::Garrison_Vehicle_UU);
void Garrison_Infantry_UU(void* self) {Garrison_Vehicle_UU(self);auto* object=static_cast<ObjectGarrison*>(static_cast<ObjectOwner*>(self)->Object);if(object->GarrisonData)object->GarrisonData->State=3;}
REIMPL_REPLACE(0x140635ee0,leaf::Garrison_Infantry_UU);

void Remove_Lobby_Player_UU(void* self,I32 id) {auto* p=static_cast<Lobby*>(self);if(!p->Active)return;const auto count=p->Last-p->First;for(std::ptrdiff_t i=0;i<count;++i){if(p->First[i].Id!=id)continue;auto* end=p->Last;for(auto* src=p->First+i+1;src!=end;++src)Move_Player_Options_UD(src-1,src);Destroy_Internet_Player_KO(p->Last-1);--p->Last;Update_Sum_Of_Spans_Div_472(p);return;}}
REIMPL_REPLACE(0x1400718f0,leaf::Remove_Lobby_Player_UU);

void Set_Model_Item_Flags_UU(void* self,const char* pattern,std::uint8_t enabled) {void* model=static_cast<ModelOwner*>(self)->Model;if(!Has_Type_UU(model,0x140a12370))return;game_stl::Vector<I32> indices{};const I32 count=static_cast<I32>(Find_Matching_Item_Indices_TX(model,pattern,&indices));for(I32 i=0;i<count;++i){const I32 index=indices.First[i];if(index==-1)continue;auto* item=static_cast<ModelItem*>(Pair16_Value_At(model,index));if(item){item->Flags&=0xfe;item->Flags|=enabled;}}if(indices.First)game_stl::Free_Storage(&indices);}
REIMPL_REPLACE(0x140265950,leaf::Set_Model_Item_Flags_UU);

void Notify_Abilities_UU(void* self,void* object) {auto* p=static_cast<AbilityOwner*>(self);if(!p->Object||!p->Type)return;struct SignalSource {std::uint8_t Pad[0x38]; std::uint8_t Signals[0x2fd]; std::int8_t State;};FIELD(SignalSource,Signals,0x38);FIELD(SignalSource,State,0x335);auto* source=static_cast<SignalSource*>(object);if(source&&source->State!=-1)(void)leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),source->Signals,self,14);if(p->Disabled==1)return;auto* type=p->Type;for(auto** it=type->First;it!=type->Last;++it){auto* ability=*it;if(ability&&static_cast<U32>(Query_Event_State_UB(self,ability))==1){ // signature from call site 14037cfbc: RCX ability, RDX owner object, R8 event object; return ignored.
 Slot_UU<void(*)(void*,void*,void*)>(ability,19)(ability,p->Object,object);}}}
REIMPL_REPLACE(0x14037cf20,leaf::Notify_Abilities_UU);
void Refresh_Abilities_UU(void* self) {auto* p=static_cast<AbilityOwner*>(self);if(p->Disabled==1)return;auto* type=p->Type;for(auto** it=type->First;it!=type->Last;++it){auto* ability=*it;if(ability&&static_cast<std::uint8_t>(Check_Mode_Filter_PN(self,ability,nullptr))&&static_cast<U32>(Query_Event_State_UB(self,ability))==1){ // signature from call site 14037d136: RCX ability, RDX owner object, result ignored.
 Slot_UU<void(*)(void*,void*)>(ability,24)(ability,p->Object);}}}
REIMPL_REPLACE(0x14037d0d0,leaf::Refresh_Abilities_UU);
Word Invoke_Ability_UU(void* self,I32 id,void* argument) {if(!id)return 0;auto* p=static_cast<AbilityOwner*>(self);for(auto** it=p->Type->First;it!=p->Type->Last;++it){auto* ability=*it;if(!ability||ability->Id!=id)continue;if(!static_cast<std::uint8_t>(Check_Mode_Filter_PN(self,ability,nullptr))||static_cast<U32>(Query_Event_State_UB(self,ability))!=1)return 0;if(p->Object&&!Is_Faction_Compatible_PJ(p->Object,ability))return 0; // signature from call site 14037c428: RCX ability, RDX owner, R8 argument; R9 volatile after prior call, forward zero (rules 5/9).
 return Slot_UU<Word(*)(void*,void*,void*,Word)>(ability,5)(ability,p->Object,argument,0);}return 0;}
REIMPL_REPLACE(0x14037c380,leaf::Invoke_Ability_UU);

U32 Apply_Player_Modifiers_UU(void* self,void* object,Word pass_r8,Word pass_r9) { // signature from call site 1406f10c3: entry RCX/RDX/R8/R9 are untouched; AL is tested.
 if(!Slot_UU<bool(*)(void*,void*,Word,Word)>(self,5)(self,object,pass_r8,pass_r9))return 0;if(!static_cast<EffectOwner*>(self)->PlayerEffects){const auto result=static_cast<std::uint8_t>(Apply_Battlefield_Modifiers_UK(self,object));Apply_Effect_To_Two_Objects_CG(self,object,nullptr);return result;}return Clear_Player_Effect_Filters_UG(self,object)?1u:0u;}
REIMPL_REPLACE(0x1406f10b0,leaf::Apply_Player_Modifiers_UU);

void Insert_Object_Evaluator_UU(void* self) {void* object=static_cast<EvaluatorOwner*>(self)->Object;if(!object)return;I32 id=-1;void* registry=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));auto fn=Slot_UU<void(*)(void*,void*,I32*)>(registry,4);game_stl::String name;void* key=Construct_Game_Object_Type_Key_TZ(static_cast<ObjectTypeOwner*>(object)->Type,&name); // signature from call site 1406d8090: RCX registry, RDX constructed key, R8 id out; return ignored.
 fn(*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token)),key,&id);game_stl::Tidy(&name);auto value=Lookup_Global_Hash_Value_KL(static_cast<U32>(id));if(value)Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<U32,0x140a43c74>(),reinterpret_cast<void*>(value));}
REIMPL_REPLACE(0x1406d8040,leaf::Insert_Object_Evaluator_UU);

bool Check_Evaluator_Keys_UU(void* self,I32 key) {auto* p=static_cast<EvaluatorOwner*>(self);void* value=Get_Target_Child_Value_UB(static_cast<EvaluatorContext*>(p->Context)->Target);auto* holder=static_cast<ListHolder*>(static_cast<ValueListOwner*>(static_cast<TargetValue*>(value)->Value)->ListOwner);auto* list=static_cast<EvalList*>(holder->List);auto* sentinel=&list->Sentinel;for(auto* node=sentinel->Next;node!=sentinel;node=node->Next){auto* record=node->Member?reinterpret_cast<EvalRecord*>(static_cast<std::uint8_t*>(node->Member)-offsetof(EvalRecord,Member)):reinterpret_cast<EvalRecord*>(0x10);if(record->Context==p->Context&&record->Key!=key)return false;}return true;}
REIMPL_REPLACE(0x14064c110,leaf::Check_Evaluator_Keys_UU);

void Update_Hero_Movement_UU(void* self) {auto* p=static_cast<ObjectOwner*>(self);auto* object=static_cast<MovingObject*>(p->Object);void* locomotor=object->Locomotor;void* movement=object->MovementData;const bool active=movement&&static_cast<Movement*>(movement)->State!=-1;if(active){void* manager=engine::modes::fighter_cells::Get();Detach_Embedded_Cell_RY(manager,object); // signature from call site 1405cb7a2: RCX movement, EDX 0x16; RAX interface.
 void* state=Slot_UU<void*(*)(void*,U32)>(movement,2)(movement,0x16);gameobject::Set_Team_Flag_44(state,0);gameobject::Set_Team_Flag_45(state,0);}tiny::Set_Dword_Field<0x48>(locomotor,0x1c);Clear_Movement_Target_RR(self);static_cast<LocomotorDataPackClass*>(locomotor)->Clear_Queued_Elements(p->Object,0);if(active){void* manager=engine::modes::fighter_cells::Get();Select_Grid_Position_TY(manager,p->Object);}}
REIMPL_REPLACE(0x1405cb750,leaf::Update_Hero_Movement_UU);

void Clear_Object_Emitter_UU(void* self,void* object,void* target) {Remove_Named_Object_Effect(self,object,target,0);Count_Selected_Behaviors_PU(object,0,1);Disable_Named_Emitter_NF(self,object,0);static_cast<Visual*>(static_cast<ObjectVisual*>(object)->Visual)->Emitter=nullptr;void* dispatcher=engine::signals::Get_Dispatcher();struct Signals {std::uint8_t Pad[0x38];std::uint8_t Signal;};FIELD(Signals,Signal,0x38);Dispatch_Optional_Signal_UB(dispatcher,&static_cast<Signals*>(object)->Signal,0x29,0);}
REIMPL_REPLACE(0x1407060e0,leaf::Clear_Object_Emitter_UU);

void Send_Player_Name_UU(void* self,const void* text) {void* handler=net::Primary_Handler_As<void>();if(!handler)return;void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);if(!packet)return; // signature from call site 14033687a: RCX packet only, slot 0 AddRef, return ignored.
 Slot_UU<void(*)(void*)>(packet,0)(packet);auto* p=static_cast<Packet*>(packet);auto* owner=static_cast<NetworkOwner*>(self);p->Kind=1;const U32 sequence=owner->Sequence;owner->Sequence=sequence+1;p->Sequence=sequence;net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);auto* stream=static_cast<BitStreamClass*>(packet);stream->Write_Bits(owner->Id,0x20);stream->Write_Bits(5,8);stream->Write_Wide_String(*static_cast<const std::wstring*>(text));Broadcast_And_Remove_Packet_TC(self,packet,handler);auto* local=static_cast<LocalPlayer*>(Get_Local_Player_Locked_BQ(self));if(local){if(&local->Name!=text){auto* name=static_cast<const game_stl::WString*>(text);Assign_Wide_Text_TC(&local->Name,name->c_str(),name->Size);}local->State=2;Copy_Local_Profile_UB(self);}}
REIMPL_REPLACE(0x140336830,leaf::Send_Player_Name_UU);
void Clear_Player_Name_UU(void* self) {void* handler=net::Primary_Handler_As<void>();if(!handler)return;auto* local=static_cast<LocalPlayer*>(Get_Local_Player_Locked_BQ(self));if(!local)return;void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);if(!packet)return; // signature from call site 140336c8e: RCX packet only; RDX vtable is scratch, return ignored.
 Slot_UU<void(*)(void*)>(packet,0)(packet);auto* p=static_cast<Packet*>(packet);auto* owner=static_cast<NetworkOwner*>(self);p->Kind=1;U32 sequence=owner->Sequence;owner->Sequence=sequence+1;p->Sequence=sequence;net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);auto* stream=static_cast<BitStreamClass*>(packet);stream->Write_Bits(owner->Id,0x20);stream->Write_Bits(6,8);Write_Wide_Text_TX(packet,&local->Name);Broadcast_And_Remove_Packet_TC(self,packet,handler);local->State=0;Assign_Wide_Text_TC(&local->Name,reimpl::at<wchar_t>(0x1407ff7e8),0);local->Ready=0;owner->Dirty=0;Copy_Local_Profile_UB(self);}
REIMPL_REPLACE(0x140336c30,leaf::Clear_Player_Name_UU);
}

namespace leaf {
bool Find_Or_Add_Localized_Text_UU(void* self,const void* text,void* output,std::uint8_t add) {
 if(!*static_cast<const char*>(self)){auto* out=static_cast<game_stl::WString*>(output);out->Size=0;const_cast<wchar_t*>(out->c_str())[0]=0;return false;}
 auto* source=static_cast<const game_stl::String*>(text);char buffer[256];std::strcpy(buffer,source->c_str());const U32 key=crc32_bytes_Entry(buffer,static_cast<U32>(std::strlen(buffer)),0);
 bool found=Find_Localized_Text_TZ(self,key,output);if(!found&&add){game_stl::WString wide;Construct_Wide_From_UTF8_BP(&wide,static_cast<const std::string*>(text));Set_Localized_Text_TY(self,key,&wide);game_stl::Tidy(&wide);found=Find_Localized_Text_TZ(self,key,output);}return found;
}
REIMPL_REPLACE(0x1401fa1a0,leaf::Find_Or_Add_Localized_Text_UU);
void* Find_Or_Add_Wide_Text_UU(void* self,const void* text) {
 // Original 140a13ba8 is distinct from TY's 140a13bc8 fallback owner.
 static std::wstring missing=L"[MISSING]";
 if(!*static_cast<const char*>(self))return &missing;
 game_stl::String narrow;Construct_Utf8_From_Wide_BV(&narrow,static_cast<const game_stl::WString*>(text)->c_str());char buffer[256];std::strcpy(buffer,narrow.c_str());const U32 key=crc32_bytes_Entry(buffer,static_cast<U32>(std::strlen(buffer)),0);std::uint8_t found=0;void* result=Find_Localized_Text_TY(self,key,&found);if(!found){Set_Localized_Text_TY(self,key,text);result=Find_Localized_Text_TY(self,key,&found);}game_stl::Tidy(&narrow);return result;
}
REIMPL_REPLACE(0x1401fa840,leaf::Find_Or_Add_Wide_Text_UU);

void* Find_Uppercase_Name_UU(void* self,const void* name) {
 auto* text=static_cast<game_stl::String*>(Uppercase_Thread_String_UB(name));auto* map=static_cast<NameMap*>(self);
 const auto hash=Name_Hash_Schrage(reinterpret_cast<Word>(&map->HashState),reinterpret_cast<const std::string*>(text));auto& bucket=map->Buckets[static_cast<Word>(hash)&map->Mask];auto* node=bucket.Last;if(node==map->Head)return nullptr;
 const auto size=text->Size;const auto capacity=text->Capacity;
 for(;;){const char* key=capacity>=16?text->Pointer:text->Buffer;const auto n=node->Name.Size;const auto length=(std::min)(size,n);const int cmp=std::memcmp(key,node->Name.c_str(),static_cast<std::size_t>(length));if(cmp<0||(cmp==0&&size<n)){if(node==bucket.First)return nullptr;node=node->Prev;continue;}const int reverse=std::memcmp(node->Name.c_str(),key,static_cast<std::size_t>(length));if(reverse<0||(reverse==0&&n<size))return nullptr;if(!node||node==map->Head)return nullptr;return node->Value;}
}
REIMPL_REPLACE(0x140380990,leaf::Find_Uppercase_Name_UU);

bool Parse_AI_Template_UU(void* self,void* cursor,void* categories,void* goals,void* plans,void* references,void* plan_categories) {
 if(static_cast<I32>(Xml_Cursor_Enter_First_Child_KS_Entry(cursor))<0)return true;
 for(;;){std::string name;if(static_cast<I32>(Xml_Cursor_Get_Name(cursor,&name))<0){return false;}
 if(name.size()==5&&std::memcmp(name.c_str(),"Goals",5)==0)Parse_AI_Template_Fields_UK(self,cursor,categories,goals);
 else if(name.size()==5&&std::memcmp(name.c_str(),"Plans",5)==0)Parse_AI_Template_References_UH(self,cursor,plans,references,plan_categories);
 else {Debug_Printf_RZ("Unrecognised field type \"%s\" in AI template xml file.\012",name.c_str());return false;}
 const I32 next=static_cast<I32>(Xml_Cursor_Next_Sibling(cursor));if(next<0)break;}
 return static_cast<I32>(Xml_Cursor_Exit_To_Parent_KS_Entry(cursor))>=0;
}
REIMPL_REPLACE(0x140671fe0,leaf::Parse_AI_Template_UU);

void Add_Terrain_Shadow_UU(U32 id) { engine::graphics::Add_Shadow_Batch(id); }

void Collect_Collision_Peers_UU(void* self,void* object,void* output) {
 Resize_Qwords_Zero_TY(output,0);if(!object)return;auto* owner=static_cast<IntMapOwner*>(self);const U32 key=static_cast<KeyObject*>(object)->Key;const U32 x=(key^0xdeadbeef)&0x7fffffff;U32 bits=(x%127773u)*16807u-(x/127773u)*2836u;if(static_cast<I32>(bits)<0)bits+=0x7fffffff;
 auto& bucket=owner->Buckets[static_cast<Word>(static_cast<std::int64_t>(static_cast<I32>(bits)))&owner->Mask];auto* node=bucket.Last;if(node==owner->Head)return;
 while(node->Key>static_cast<I32>(key)){if(node==bucket.First)return;node=node->Prev;}if(node->Key<static_cast<I32>(key))return;if(!node)node=owner->Head;if(node==owner->Head)return;
 auto* values=&node->Values;auto* out=static_cast<game_stl::Vector<std::uint64_t>*>(output);for(U32 i=0;static_cast<Word>(i)<static_cast<Word>(values->Last-values->First);++i){void* peer=Find_Int_Keyed_Value_JM(self,values->First[i]);if(!peer)continue; // signature from call site 140505759: RCX peer only, EAX kind.
 if(Slot_UU<I32(*)(void*)>(peer,9)(peer)!=4||!reimpl::original<bool(*)(void*,void*)>(0x140680e80)(peer,object))continue;void* selected=collision::Collision_Select_Peer(peer,object);if(!selected)continue;const auto value=reinterpret_cast<std::uint64_t>(selected);if(out->Last!=out->End){*out->Last=value;++out->Last;}else Insert_Qword_Vector_TB(out,out->Last,&value);}
}
REIMPL_REPLACE(0x140505630,leaf::Collect_Collision_Peers_UU);

void Initialize_Moving_Object_List_UU(void* self) {
 auto* list=static_cast<MultiList*>(engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Objects));static_cast<MovingOwner*>(self)->Objects=list;
 void* value=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(self));void* children=Has_Type_UU(value,0x140a441e0)?value:nullptr;value=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(self));void* single=Has_Type_UU(value,0x140a43b18)?value:nullptr;
 if(children){auto* group=static_cast<WrapperChildren*>(children);for(I32 i=0;i<static_cast<I32>(group->Last-group->First);++i){void* held;void* result=Get_Entry_To_Out_Then_Slot0_Entry(children,&held,static_cast<U32>(i));void* child=*static_cast<void**>(result);if(held){ // signature from call site 1406b0440: RCX held only, slot 1 release, return ignored.
 Slot_UU<void(*)(void*)>(held,1)(held);}if(child)Attach_Moving_Object_Signals_UN(self,::engine::lua::Wrapped_Object_Value<void*>(child));}}
 else if(single)Attach_Moving_Object_Signals_UN(self,::engine::lua::Wrapped_Object_Value<void*>(single));
}
REIMPL_REPLACE(0x1406b0320,leaf::Initialize_Moving_Object_List_UU);


void Send_Steam_Chat_UU(void* self,U32 kind,Word data,const void* text) {
 game_stl::Vector<std::uint8_t> buffer{};ChatRecord record;record.Kind=kind;record.Text.Pointer=nullptr;game_stl::Construct_Empty(&record.Text);record.Data=data;record.Tail=0;if(&record.Text!=text){auto* source=static_cast<const game_stl::String*>(text);Assign_String_TA(&record.Text,source->c_str(),source->Size);}Encode_Steam_Chat_Message_UJ(&record,&buffer);
 auto* context=engine::steam::Context_Call<SteamContext*(*)(void*)>(); // SteamInternal_ContextInit IAT; signature from call site 1400780d6: RCX matchmaking, RDX lobby id, R8 bytes, R9D length; result ignored.
 const U32 length=static_cast<U32>(reinterpret_cast<Word>(buffer.Last))-static_cast<U32>(reinterpret_cast<Word>(buffer.First));Slot_UU<void(*)(void*,std::uint64_t,void*,U32)>(context->Matchmaking,26)(context->Matchmaking,static_cast<SteamOwner*>(self)->LobbyId,buffer.First,length);game_stl::Tidy(&record.Text);if(buffer.First)game_stl::Free_Storage(&buffer);
}
REIMPL_REPLACE(0x140078040,leaf::Send_Steam_Chat_UU);

void Append_Formatted_Text_UU(void* self,const char* format,...) {
 std::va_list args;va_start(args,format);try{engine::console::Append_Formatted(self,format,args);}catch(...){va_end(args);throw;}va_end(args);
}
REIMPL_REPLACE(0x14007dab0,leaf::Append_Formatted_Text_UU);
}

namespace {
struct AudioOwner {std::uint8_t Active;std::uint8_t Pad01[3];U32 State;std::uint8_t Enabled;std::uint8_t Pad09[3];U32 Count;std::uint8_t Streams[0x58];std::uint8_t Samples[0x428];std::uint8_t Slots[0xab0];std::uint8_t StreamList[0xb0];void* Driver;void* SecondDriver;void* Data;void* OtherData;U32 DataCount;float Volume;float Fade;float SecondaryVolume;float SecondaryFade;float Pitch;float SecondaryPitch;};
FIELD(AudioOwner,Active,0);FIELD(AudioOwner,State,4);FIELD(AudioOwner,Enabled,8);FIELD(AudioOwner,Count,0xc);FIELD(AudioOwner,Streams,0x10);FIELD(AudioOwner,Samples,0x68);FIELD(AudioOwner,Slots,0x490);FIELD(AudioOwner,StreamList,0xf40);FIELD(AudioOwner,Driver,0xff0);FIELD(AudioOwner,SecondDriver,0xff8);FIELD(AudioOwner,Data,0x1000);FIELD(AudioOwner,OtherData,0x1008);FIELD(AudioOwner,DataCount,0x1010);FIELD(AudioOwner,Volume,0x1014);FIELD(AudioOwner,Fade,0x1018);FIELD(AudioOwner,SecondaryVolume,0x101c);FIELD(AudioOwner,SecondaryFade,0x1020);FIELD(AudioOwner,Pitch,0x1024);FIELD(AudioOwner,SecondaryPitch,0x1028);
struct SkySettings {std::uint8_t Buffer[4];U32 Type;std::uint8_t Objects[0x18];U32 Mode,Value;float Shadow,Sky;std::uint8_t Secondary;};FIELD(SkySettings,Buffer,0);FIELD(SkySettings,Type,4);FIELD(SkySettings,Objects,8);FIELD(SkySettings,Mode,0x20);FIELD(SkySettings,Value,0x24);FIELD(SkySettings,Shadow,0x28);FIELD(SkySettings,Sky,0x2c);FIELD(SkySettings,Secondary,0x30);
struct SkyOwner {std::uint8_t Pad[0x928];SkySettings Settings;};FIELD(SkyOwner,Settings,0x928);
struct VectorCount {std::uint8_t Pad[0x10];I32 Count;};FIELD(VectorCount,Count,0x10);
struct ProductionType {std::uint8_t Pad[0xf8];game_stl::String Name;std::uint8_t Pad118[0x754];I32 BuildCount;std::uint8_t Pad870[0x30];I32 Kind;std::uint8_t Pad8a4[0x66c];U32 Limit;};FIELD(ProductionType,Name,0xf8);FIELD(ProductionType,BuildCount,0x86c);FIELD(ProductionType,Kind,0x8a0);FIELD(ProductionType,Limit,0xf10);
struct ProductionEntry {void* Unused;ProductionType* Type;};FIELD(ProductionEntry,Type,8);
struct ProductionQueue {std::uint8_t Pad[0x20];void* Vtable;ProductionEntry** Data;I32 Count;};FIELD(ProductionQueue,Vtable,0x20);FIELD(ProductionQueue,Data,0x28);FIELD(ProductionQueue,Count,0x30);
struct ProductionObject {std::uint8_t Pad[0x38];std::uint8_t Signals[0x20];I32 Owner;std::uint8_t Pad5c[0x5c];void* Enabled;std::uint8_t PadC0[0x10];ProductionQueue* Queue;std::uint8_t PadD8[0x1c0];ProductionType* Type;};FIELD(ProductionObject,Signals,0x38);FIELD(ProductionObject,Owner,0x58);FIELD(ProductionObject,Enabled,0xb8);FIELD(ProductionObject,Queue,0xd0);FIELD(ProductionObject,Type,0x298);
struct Order {std::uint8_t Pad[0x24];I32 Kind;void* Target;std::uint8_t Tail[0x38];};FIELD(Order,Kind,0x24);FIELD(Order,Target,0x28);static_assert(sizeof(Order)==0x68);
struct OrderOwner {std::uint8_t Pad[0x10];game_stl::Vector<void*> Units;std::uint8_t Pad28[0xd0];game_stl::Vector<Order> Orders;std::uint8_t Pad110[0xc0];U32 State;std::uint8_t Pad1d4[0x3c];float Position[3];float Distance;};FIELD(OrderOwner,Units,0x10);FIELD(OrderOwner,Orders,0xf8);FIELD(OrderOwner,State,0x1d0);FIELD(OrderOwner,Position,0x210);FIELD(OrderOwner,Distance,0x21c);
struct UnitPosition {std::uint8_t Pad[0x90];float Position[3];};FIELD(UnitPosition,Position,0x90);
struct Mode {std::uint8_t Pad[0x338];void* Terrain;};FIELD(Mode,Terrain,0x338);
struct GridRecord {std::uint8_t Data[0x1c];};static_assert(sizeof(GridRecord)==0x1c);
struct PositionGrid {I32 Width,Height;float StepX,StepY,OriginX,OriginY;GridRecord* Records;};FIELD(PositionGrid,Width,0);FIELD(PositionGrid,StepX,8);FIELD(PositionGrid,StepY,0xc);FIELD(PositionGrid,OriginX,0x10);FIELD(PositionGrid,OriginY,0x14);FIELD(PositionGrid,Records,0x18);
float Min_SS_UU(float a,float b){return a<b?a:b;}float Max_SS_UU(float a,float b){return a>b?a:b;}
I32 Truncate_SS_UU(float value){return _mm_cvttss_si32(_mm_set_ss(value));}
}
namespace leaf {

void Configure_Player_Sky_UU(void* self,void* objects,U32 value,U32 mode,U32 type,float shadow,float sky,std::uint8_t flag,std::uint8_t secondary) {
 if(static_cast<VectorCount*>(objects)->Count<1||mode-1u>0x4b||type>6)return;
 // COMISS/JBE accepts NaNs here, while the explicit negative-sentinel comparison does not.
 if(0.0f>shadow&&shadow!=-1.0f)return;if(0.0f>sky)return;
 auto& s=static_cast<SkyOwner*>(self)->Settings;Reset_Owned_Buffer(s.Buffer);s.Buffer[3]=flag;s.Shadow=shadow;s.Sky=sky;s.Buffer[1]=1;Assign_Pointer_Vector_BP(s.Objects,objects);s.Value=value;s.Mode=mode;s.Type=type;s.Secondary=secondary;if(s.Shadow>0.0f)Ensure_Shadow_Blob_UH(self);if(s.Sky>0.0f)Create_Player_Sky_UL(self);
}
REIMPL_REPLACE(0x140035f00,leaf::Configure_Player_Sky_UU);

void Update_Object_Blob_UU(void* self,void* object) {
 auto* p=static_cast<BlobOwner*>(self);auto* o=static_cast<ObjectVisual*>(object);auto* visual=static_cast<Visual*>(o->Visual);if(!visual||!p->Enabled)return;void* current=Current_Pointer(::players::Primary_Field<void>());if(!current)return;void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->OwnerId);
 if(!Flag_Table_Is_Clear_For_Entry(current,owner)){if(!p->Force)return;const I32 id=Current_Pointer_Field_4C(::players::Primary_Field<void>());if(static_cast<std::uint8_t>(GameModeClass_Grid_Point_OJ(*engine::modes::Manager_Field<void*,0x38>(),id,o->Position,0))&engine::visibility::Fog_Of_War_Enabled()){Clear_AI_Plan_Model_PS(self,object);return;}}
 float radius=static_cast<BlobType*>(o->Type)->Radius;if(auto* record=static_cast<RadiusRecord*>(Scan_Records_From_Index_Entry(object,0x3f)))radius=record->Radius;radius=radius*2.0f;
 auto mode_id=[](){void* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return *engine::modes::Manager_Field<I32,0x1c>(); // signature from call sites 1407199cf/140719a88: RCX mode only, EAX mode id.
 return Slot_UU<I32(*)(void*)>(mode,28)(mode);};
 float scale[2]={radius,radius};if(mode_id()==1){if(!*engine::modes::Manager_Field<void*,0x38>())return;if(!visual->LandBlob)Create_Object_Blob_UO(self,object);if(visual->LandBlob){float position[3];std::memcpy(position,o->Position,sizeof(position));Update_Terrain_Shadow_Transform_TM(visual->LandBlob,position,0.0f,scale,1.0f);Set_Byte_2c_Unless_Owner_Thread(visual->LandBlob,1);}}
 else if(mode_id()==2&&*engine::modes::Manager_Field<void*,0x38>()){if(!visual->SpaceBlob)Create_Object_Blob_UO(self,object);if(visual->SpaceBlob){float position[3];std::memcpy(position,o->Position,sizeof(position));alBlob_Set_Transform_PK(visual->SpaceBlob,position,0.0f,scale,1.0f);visual->SpaceBlob->Visible=1;}}
}
REIMPL_REPLACE(0x1407198d0,leaf::Update_Object_Blob_UU);

bool Reevaluate_Space_Production_UU(void* self,void* object,U32 limit) {
 auto* p=static_cast<ProductionObject*>(object);if(!p||!p->Queue||!p->Enabled)return false;auto* queue=p->Queue;void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),p->Owner);if(!owner)return false;bool removed=false;
 for(I32 i=static_cast<I32>(static_cast<U32>(queue->Count)-1u);i>=0;--i){auto* entry=queue->Data[i];auto* type=entry->Type;if(type->BuildCount<=0)continue;if(type->Limit==0&&(!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5c,-1)||type->Kind!=1))continue;
 const bool over=limit<entry->Type->Limit;const bool conditions=Evaluate_Conditions_KR(entry->Type,object,nullptr);const bool required=Check_Required_Object_Types_OO(owner,object,entry->Type,nullptr);if(required&&conditions&&!over)continue;removed=true;void* generator=statics::Signal_Generator();Dispatch_Optional_Signal_UB(generator,p->Signals,3,reinterpret_cast<Word>(queue->Data[i]));Debug_Printf_RZ("%s: Reevaluate_All_Space_Production(): Deleting %s from production queue\n",p->Type->Name.c_str(),entry->Type->Name.c_str());Erase_Pointer_Vector_BP(&queue->Vtable,i);if(i==0){Reset_First_Task_SZ(self,object,1);break;}}
 return removed;
}
REIMPL_REPLACE(0x140402660,leaf::Reevaluate_Space_Production_UU);

void Set_Unit_Order_UU(void* self,const void* order,std::uint8_t clear) {
 auto* p=static_cast<OrderOwner*>(self);auto* source=static_cast<const Order*>(order);void* mode=*engine::modes::Manager_Field<void*,0x38>(); // signature from call site 140423c39: RCX mode; entry RDX order and R8B clear remain defined, EAX id.
 I32 id=mode?Slot_UU<I32(*)(void*,const void*,std::uint8_t)>(mode,28)(mode,order,clear):*engine::modes::Manager_Field<I32,0x1c>();
 if(id==2&&source->Target){void* movement=static_cast<ObjectVisual*>(source->Target)->Movement;if(movement&&static_cast<Movement*>(movement)->State!=-1)return;}if(source->Kind==3&&!source->Target)return;
 auto* orders=&p->Orders;if(clear)Resize_Record104_Vector_TX(orders,0);auto* fallback=static_cast<Order*>(foundation::Movement_Order_Fallback());const I32 count=static_cast<I32>(orders->Last-orders->First);
 if(count==0){if(orders->Last!=orders->End){Copy_Record_64_JR(orders->Last,order);++orders->Last;}else Insert_Record104_SW(orders,orders->Last,order);}
 else {if(Equal_Path_Records_KY(orders->Last!=orders->First?orders->First:fallback,order))return;if(orders->Last!=orders->First)Copy_Record_64_JR(orders->First,order);}
 if(engine::application::space_trace::hardpoints)
    engine::application::space_trace::Observe_Formation(self,clear?"reset":count?"replace":"push",0);
 const I32 units=static_cast<I32>(p->Units.Last-p->Units.First);if(units){float position[4];float* result=Clamp_Position_To_Mode_PT(const_cast<void*>(order),position,p->Units.First==p->Units.Last?nullptr:*p->Units.First);std::memcpy(p->Position,result,12);}
 if((orders->First!=orders->Last?orders->First:fallback)->Kind!=0){p->Distance=-1.0f;p->State=0;}
 mode=*engine::modes::Manager_Field<void*,0x38>(); // signature from call site 140423ddf: RCX mode only, RAX optional land subsystem.
 if(Slot_UU<void*(*)(void*)>(mode,71)(mode)&&units){for(U32 i=0;i<static_cast<U32>(units);++i){const auto current_count=static_cast<Word>(p->Units.Last-p->Units.First);void* unit=i<current_count?p->Units.First[i]:nullptr;if(static_cast<I32>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(unit),static_cast<std::uint8_t>(1)))){ // signature from call site 140423e35: RCX unit, EDX 1, return ignored.
 Slot_UU<void(*)(void*,U32)>(unit,2)(unit,1);Set_Object_Position_Pair(unit,static_cast<UnitPosition*>(unit)->Position);}}}
}
REIMPL_REPLACE(0x140423c10,leaf::Set_Unit_Order_UU);

I32 Find_Nearby_Position_UU(void*,void* object,float* position) {
 void* mode=*engine::modes::Manager_Field<void*,0x38>(); // signature from call site 14053216a: RCX mode, entry RDX object and R8 position, RAX land subsystem.
 void* land=Slot_UU<void*(*)(void*,void*,float*)>(mode,71)(mode,object,position);mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return -1;void* terrain=static_cast<Mode*>(mode)->Terrain;if(!terrain)return -1;
 // signature from call site 1405321c2: RCX terrain only; slot 0 acquires the terrain lock, result ignored.
 Slot_UU<void(*)(void*)>(terrain,0)(terrain);float bounds[6];mode=*engine::modes::Manager_Field<void*,0x38>(); // signature from call site 1405321d2: RCX mode, RDX six-float bounds output; result ignored.
 Slot_UU<void(*)(void*,float*)>(mode,63)(mode,bounds);
 if(bounds[0]!=0.0f||bounds[1]!=0.0f||bounds[2]!=0.0f||bounds[3]!=0.0f||bounds[4]!=0.0f||bounds[5]!=0.0f){const float low_x=bounds[0]-bounds[3];const float low_y=bounds[1]-bounds[4];const float high_x=bounds[3]+bounds[0];const float high_y=bounds[4]+bounds[1];position[2]=Max_SS_UU(Min_SS_UU(position[2],position[2]),position[2]);position[1]=Max_SS_UU(Min_SS_UU(position[1],high_y),low_y);position[0]=Max_SS_UU(Min_SS_UU(position[0],high_x),low_x);}
 float dimensions[2]={0,0};collision::Collision_Object_Dimensions(object,&dimensions[0],&dimensions[1]);auto* grid=reinterpret_cast<PositionGrid*>(&engine::modes::Terrain_Grid());const I32 row=Truncate_SS_UU((position[1]+grid->OriginY)/grid->StepY);const I32 col=Truncate_SS_UU((grid->OriginX+position[0])/grid->StepX);const I32 index=static_cast<I32>(static_cast<U32>(row)*static_cast<U32>(grid->Width)+static_cast<U32>(col));const float x=position[0],y=position[1];auto* point=static_cast<float*>(Scale_Word_Pair_LU(grid,grid->Records+index));const float dx=x-point[0],dy=y-point[1];void* cell=Find_Nearby_Faction_Cell_UO(grid,position,object);I32 result=2;
 if(cell){point=static_cast<float*>(Scale_Word_Pair_LU(grid,cell));float selected[3]={point[0]+dx,point[1]+dy,0};selected[2]=Terrain_Bilinear_Height_CE(terrain,selected[0],selected[1]);struct RotatedBounds {std::uint8_t Bounds[0x10];float X,Y;std::uint8_t Tail[8];};FIELD(RotatedBounds,X,0x10);FIELD(RotatedBounds,Y,0x14);static_assert(sizeof(RotatedBounds)==0x20);RotatedBounds query;Construct_Rotated_Bounds_KR(object,&query);query.X=selected[0];query.Y=selected[1];if(static_cast<I32>(Dispatch_Land_Entry_MC(land,reinterpret_cast<std::uint64_t>(&query),0x3fffff,0x3fffff))==0){Set_Position_Refresh(static_cast<GameObjectClass*>(object),selected,0);result=0;}else result=1;}
 // signature from call site 140532446: RCX terrain only; slot 1 releases the lock, result ignored.
 Slot_UU<void(*)(void*)>(terrain,1)(terrain);return result;
}
REIMPL_REPLACE(0x140532140,leaf::Find_Nearby_Position_UU);
}

namespace {
struct EffectDescription {const char* Creator;U32 Parameters,Techniques,Functions;U32 Padding;std::uint8_t Tail[8];};FIELD(EffectDescription,Techniques,0xc);static_assert(sizeof(EffectDescription)==0x20);
struct TechniqueDescription {const char* Name;I32 Passes;U32 Annotations;};FIELD(TechniqueDescription,Passes,8);static_assert(sizeof(TechniqueDescription)==0x10);
struct RenderEffect {std::uint8_t Pad[0x48];game_stl::String Name;void* Effect;void* Technique;TechniqueDescription Description;I32 SoftwareVertexProcessing,CpuSkin,Lod;U32 Pad94;I32 Passes,VisiblePasses,CleanupPass;};FIELD(RenderEffect,Name,0x48);FIELD(RenderEffect,Effect,0x68);FIELD(RenderEffect,Technique,0x70);FIELD(RenderEffect,Description,0x78);FIELD(RenderEffect,SoftwareVertexProcessing,0x88);FIELD(RenderEffect,CpuSkin,0x8c);FIELD(RenderEffect,Lod,0x90);FIELD(RenderEffect,Passes,0x98);FIELD(RenderEffect,VisiblePasses,0x9c);FIELD(RenderEffect,CleanupPass,0xa0);
struct DeviceCaps {std::uint8_t Pad[0x428];I32 Vendor;};FIELD(DeviceCaps,Vendor,0x428);
}
namespace leaf {
U32 Validate_Render_Effect_UU(void* self,I32 maximum) {
 // This adapter retains the shared water-quality state until its held setters are reviewed.
 const auto water=static_cast<I32>(engine::graphics::Water_Quality());
 return static_cast<U32>(engine::graphics::Select_Effect_Technique(self,maximum,water));
}
REIMPL_REPLACE(0x1401aead0,leaf::Validate_Render_Effect_UU);
}

namespace {
struct TextParent {std::uint8_t Pad[0xb8];float X,Y,Width,Height;};FIELD(TextParent,X,0xb8);FIELD(TextParent,Y,0xbc);FIELD(TextParent,Width,0xc0);FIELD(TextParent,Height,0xc4);
struct EditText {std::uint8_t Pad[0x50];float Height;std::uint8_t Pad54[0x2c];TextParent* Parent;std::uint8_t Pad88[0x1fc];float Inset;std::uint8_t Pad288[0x10];std::uint8_t TextHook[0x2c];U32 FirstIndex;std::uint8_t Pad2c8[8];U32 SecondIndex;std::uint8_t Pad2d4[0x84];std::uint8_t Background[0x98];std::uint8_t Output;};FIELD(EditText,Height,0x50);FIELD(EditText,Parent,0x80);FIELD(EditText,Inset,0x284);FIELD(EditText,TextHook,0x298);FIELD(EditText,FirstIndex,0x2c4);FIELD(EditText,SecondIndex,0x2d0);FIELD(EditText,Background,0x358);FIELD(EditText,Output,0x3f0);
struct TextRectangle {float X,Y,Width,Height;};FIELD(TextRectangle,X,0);FIELD(TextRectangle,Y,4);FIELD(TextRectangle,Width,8);FIELD(TextRectangle,Height,0xc);static_assert(sizeof(TextRectangle)==16);
struct CandidateText {wchar_t Text[256];};static_assert(sizeof(CandidateText)==0x200);
}
namespace leaf {
void Layout_Edit_Text_UU(void* self,std::uint8_t composition) {
 auto* p=static_cast<EditText*>(self);if(!p->Parent)return;const U32 count=composition?4u:10u;U32 first,second;
 Forward_To_Global_Hook_KW_Entry(p->TextHook,p->FirstIndex,0,&first);Forward_To_Global_Hook_KW_Entry(p->TextHook,p->SecondIndex,0,&second);
 const float screen_width=static_cast<float>(Read_First_Of_Zeroed_Pair());const float screen_height=static_cast<float>(Read_Second_Of_Zeroed_Pair());float y=(p->Height-(p->Inset+p->Inset))*screen_height;
 U32 ignored;const auto ime=static_cast<std::uint16_t>(Get_Global_Word_SA());if(ime==0x404&&Get_Chinese_IME_Version_OH(0)==0)ignored=0;else{const auto language=static_cast<std::uint16_t>(Get_Global_Low_Ten_Bits_RZ());const U32 index=(language==0x11?static_cast<U32>(engine::ime::Shared_State().Input.Clause):engine::ime::Shared_State().Input.Cursor);Forward_To_Global_Hook_KW_Entry(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition),index,0,&ignored);}
 auto* candidates=engine::ime::State_Alias<CandidateText>(engine::ime::Shared_State().Rows);I32 width=0,height=0,line_height=0;TextRectangle rectangle;
 if((*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Candidate_Vertical)&&!composition)||(!*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Reading_Horizontal)&&composition)){
  for(U32 i=0;i<count;++i){if(!candidates[i].Text[0])break;rectangle.Width=0.0f;rectangle.Height=0.0f;Measure_Wide_Text_Prefix_UF(self,candidates[i].Text,&rectangle,-1);width=(std::max)(width,Truncate_SS_UU(rectangle.Width));line_height=(std::max)(line_height,Truncate_SS_UU(rectangle.Height));}height=static_cast<I32>(static_cast<U32>(line_height)*count);
 }else{rectangle.Width=0.0f;rectangle.Height=0.0f;const wchar_t* text=composition?engine::ime::State_Alias<wchar_t>(engine::ime::Shared_State().Joined):*engine::ime::State_Alias<wchar_t*>(engine::ime::Shared_State().Candidates);Measure_Wide_Text_Prefix_UF(self,text,&rectangle,-1);height=Truncate_SS_UU(rectangle.Height);width=Truncate_SS_UU(rectangle.Width);line_height=height;}
 const float text_width=static_cast<float>(width),text_height=static_cast<float>(height);float x=*engine::ime::State_Alias<float>(engine::ime::Shared_State().Composition.X);const float initial_x=x;const float initial_y=*engine::ime::State_Alias<float>(engine::ime::Shared_State().Composition.Y);y=y+initial_y;const float max_x=(p->Parent->Width+p->Parent->X)*screen_width;const float max_y=(p->Parent->Height+p->Parent->Y)*screen_height;float end_x=text_width+x;const float original_end_x=end_x;float end_y=text_height+y;
 if(end_x>max_x)x=x-(end_x-max_x);end_x=Min_SS_UU(end_x,max_x);
 if(end_y>max_y){y=initial_y-text_height;x=initial_x;if(original_end_x>max_x)x=x-(original_end_x-max_x);end_x=Min_SS_UU(original_end_x,max_x);end_y=initial_y;
  if(!(y>=0.0f)){U32 measured;Forward_To_Global_Hook_KW_Entry(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition),*engine::ime::State_Alias<U32>(engine::ime::Shared_State().Input),1,&measured);y=0.0f;const float global_x=*engine::ime::State_Alias<float>(engine::ime::Shared_State().Composition.X);x=static_cast<float>(static_cast<I32>(measured))+global_x;end_y=text_height;end_x=x+text_width;if(end_x>max_x){x=global_x-text_width;end_x=global_x;if(!(global_x>=0.0f)){x=0.0f;end_x=text_width;}}}
 }
 rectangle.X=x;rectangle.Y=y;rectangle.Width=end_x-x;rectangle.Height=end_y-y;
 if(!composition){*engine::ime::State_Alias<I32>(engine::ime::Shared_State().Candidates.Bounds.left)=Truncate_SS_UU(x);*engine::ime::State_Alias<I32>(engine::ime::Shared_State().Candidates.Bounds.top)=Truncate_SS_UU(y);*engine::ime::State_Alias<I32>(engine::ime::Shared_State().Candidates.Bounds.right)=Truncate_SS_UU(end_x);*engine::ime::State_Alias<I32>(engine::ime::Shared_State().Candidates.Bounds.bottom)=Truncate_SS_UU(end_y);}
 void* background=p->Background;const float inverse_width=1.0f/screen_width,inverse_height=1.0f/screen_height;
 // Signatures from call sites: 1401f7761 slot 2 and 1401f777a slot 4 pass RCX background,
 // XMM1 horizontal and XMM2 vertical; 1401f778a slot 5 passes RCX background, RDX color. Returns ignored.
 Slot_UU<void(*)(void*,float,float)>(background,2)(background,inverse_width*x,inverse_height*y);Slot_UU<void(*)(void*,float,float)>(background,4)(background,inverse_width*rectangle.Width,inverse_height*rectangle.Height);Slot_UU<void(*)(void*,void*)>(background,5)(background,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Background));
 const bool list=(*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Candidate_Vertical)&&!composition)||(!*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Reading_Horizontal)&&composition);
 if(list){const float spacing=static_cast<float>(line_height);for(U32 i=0;i<count;++i){rectangle.Height=spacing;float secondary_normal[4],primary_normal[4],secondary_selected[4],primary_selected[4];float* secondary_color;float* primary_color;
   if(*engine::ime::State_Alias<U32>(engine::ime::Shared_State().Candidates.Selected)!=i){secondary_color=Copy_Float4(secondary_normal,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Normal_Secondary));primary_color=Copy_Float4(primary_normal,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Normal_Primary));}else{secondary_color=Copy_Float4(secondary_selected,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Selected_Secondary));primary_color=Copy_Float4(primary_selected,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Selected_Primary));}
   Append_Positioned_Text_UJ(self,&p->Output,candidates[i].Text,&rectangle.X,primary_color,secondary_color,-1);y=y+spacing;rectangle.Y=y;}
 }else{float secondary[4],primary[4];float* secondary_color=Copy_Float4(secondary,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Normal_Secondary));float* primary_color=Copy_Float4(primary,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Normal_Primary));
  if(composition)Append_Positioned_Text_UJ(self,&p->Output,engine::ime::State_Alias<wchar_t>(engine::ime::Shared_State().Joined),&rectangle.X,primary_color,secondary_color,-1);
  else{Append_Positioned_Text_UJ(self,&p->Output,*engine::ime::State_Alias<wchar_t*>(engine::ime::Shared_State().Candidates),&rectangle.X,primary_color,secondary_color,-1);U32 selection_start_width,selection_end_width;Forward_To_Global_Hook_KW_Entry(engine::ime::State_Alias<void>(engine::ime::Shared_State().Candidates),*engine::ime::State_Alias<U32>(engine::ime::Shared_State().Candidates.Selection_Start),0,&selection_start_width);Forward_To_Global_Hook_KW_Entry(engine::ime::State_Alias<void>(engine::ime::Shared_State().Candidates),*engine::ime::State_Alias<U32>(engine::ime::Shared_State().Candidates.Selection_Start)+*engine::ime::State_Alias<U32>(engine::ime::Shared_State().Candidates.Selection_Length),0,&selection_end_width);rectangle.Width=static_cast<float>(static_cast<I32>(selection_end_width));rectangle.X=static_cast<float>(static_cast<I32>(selection_start_width))+x;float selected_secondary[4],selected_primary[4];secondary_color=Copy_Float4(selected_secondary,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Selected_Secondary));primary_color=Copy_Float4(selected_primary,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Selected_Primary));const auto start=*engine::ime::State_Alias<I32>(engine::ime::Shared_State().Candidates.Selection_Start);const auto length=*engine::ime::State_Alias<I32>(engine::ime::Shared_State().Candidates.Selection_Length);Append_Positioned_Text_UJ(self,&p->Output,*engine::ime::State_Alias<wchar_t*>(engine::ime::Shared_State().Candidates)+start,&rectangle.X,primary_color,secondary_color,length);}
 }
}
REIMPL_REPLACE(0x1401f7350,leaf::Layout_Edit_Text_UU);
}
