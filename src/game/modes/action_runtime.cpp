#include "action_runtime.hpp"
#include "ability_factories.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/thread_text.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_lc/leaf_api_lc.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_qy/leaf_api_qy.hpp"
#include "game/leaf/leaf_qz/leaf_api_qz.hpp"
#include "game/leaf/leaf_re/leaf_api_re.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/xml/document.hpp"
#include <cstring>
#include <cstdlib>
// Existing recovered methods have external linkage; these declarations expose
// their typed ABI without resolving original-image addresses.
namespace leaf_ew {float AttackActionClass_Forward_If_Matches(void*,void*,void*);void* ActionClass_Forget_Pointer(void*,void*);}
namespace leaf_du {float MoveActionClass_Distance_Or_Zero(void*,void*,void*);void MoveActionClass_Clamp_Negative_Field_D4(void*);}
namespace leaf_dw {void AttackActionClass_Clamp_DC_Negative(void*);}
namespace leaf_dv {void SpecialAbilityActionClass_Subtract_Slot6_Cost_Then_Flag(void*);void SpecialAbilityActionClass_Set_Slot_EC_From_Scaled_Global(void*);}
namespace engine::modes {
namespace {
std::size_t Size(Action_Kind kind){return kind==Action_Kind::Base?0xc8:kind==Action_Kind::Attack?0x130:0xf8;}
template<Action_Kind K> const char* Type(void*){if constexpr(K==Action_Kind::Attack)return "Attack_Action";else if constexpr(K==Action_Kind::Move)return "Move_Action";else return "Special_Ability_Action";}
template<int N> int Constant(void*){return N;}
bool True(void*){return true;}
template<std::size_t Offset> bool Flag(void* self){auto& base=*static_cast<Action*>(self);return !base.LiveObject||!base.LiveTarget||*(static_cast<std::uint8_t*>(self)+Offset)!=0;}
bool Property(void* self,void* key,void* value,void* cursor,unsigned slot){auto** indexes=static_cast<void**>(foundation::Property_Indexes());const auto& table=foundation::Property_Tables()[slot];return leaf::Parse_Named_Property(indexes,key,value,self,table.Data,indexes[slot],table.Count,cursor,false);}
template<unsigned Slot> bool Derived_Property(void* self,void* key,void* value,void* cursor){return Property(self,key,value,cursor,Slot);}
#define FN(f) reinterpret_cast<const void*>(f)
const void* const base_table[]={FN(leaf::ActionClass_Delete),FN(leaf::Parse_Action_SI),FN(_purecall),FN(_purecall),FN(_purecall),FN(_purecall),FN(_purecall),FN(_purecall),FN(_purecall),FN(_purecall),FN(leaf_ew::ActionClass_Forget_Pointer),FN(_purecall),FN(_purecall)};
const void* const attack_table[]={FN(leaf::AttackActionClass_Delete),FN(leaf::Parse_Action_SI),FN(Type<Action_Kind::Attack>),FN(leaf_ew::AttackActionClass_Forward_If_Matches),FN(leaf::AttackActionClass_Clone_QY),FN(leaf::Set_Interpolator_Source_TI),FN(Constant<2>),FN(leaf::Update_Projectile_Animation_AAK),FN(Flag<0x120>),FN(leaf::Hide_Muzzle_Flash_YM),FN(leaf_ew::ActionClass_Forget_Pointer),FN(Derived_Property<61>),FN(leaf_dw::AttackActionClass_Clamp_DC_Negative)};
const void* const move_table[]={FN(leaf::MoveActionClass_Delete),FN(leaf::Parse_Action_SI),FN(Type<Action_Kind::Move>),FN(leaf_du::MoveActionClass_Distance_Or_Zero),FN(leaf::MoveActionClass_Clone_QZ),FN(leaf::Begin_Move_Command_AAF),FN(Constant<6>),FN(leaf::Update_Move_Progress_AAF),FN(Flag<0xe7>),FN(leaf::MoveActionClass_Begin_ZY),FN(leaf_ew::ActionClass_Forget_Pointer),FN(Derived_Property<62>),FN(leaf_du::MoveActionClass_Clamp_Negative_Field_D4)};
const void* const special_table[]={FN(leaf::SpecialAbilityActionClass_Deleting_Destroy),FN(leaf::Parse_Action_SI),FN(Type<Action_Kind::Special>),FN(leaf_du::MoveActionClass_Distance_Or_Zero),FN(leaf::SpecialAbilityAction_Copy_RE),FN(leaf::Execute_Ability_With_Objects_AAF),FN(Constant<3>),FN(leaf_dv::SpecialAbilityActionClass_Subtract_Slot6_Cost_Then_Flag),FN(Flag<0xf0>),FN(True),FN(leaf_ew::ActionClass_Forget_Pointer),FN(Derived_Property<63>),FN(leaf_dv::SpecialAbilityActionClass_Set_Slot_EC_From_Scaled_Global)};
#undef FN
void Delete(void* object){(*static_cast<void*(***)(void*,std::uint32_t)>(object))[0](object,1);}
void Copy_Curve(Action_Curve& to,const Action_Curve& from){
 const auto count=from.Points.First?from.Points.size():0;std::uint64_t* data=nullptr;
 if(count){data=static_cast<std::uint64_t*>(game_stl::Allocate_Bytes(count*8));std::memcpy(data,from.Points.First,count*8);}
 if(to.Points.First)game_stl::Free_Storage(&to.Points);to.Points.First=data;to.Points.Last=count?data+count:data;to.Points.End=to.Points.Last;to.Flag=from.Flag;
}
void Copy_Base(Action& to,const Action& from){
 leaf::Assign_String_TA(&to.Name,from.Name.c_str(),from.Name.Size);
 foundation::Assign_Name_Reference(&to.Object,&from.Object);foundation::Assign_Name_Reference(&to.Target,&from.Target);
 to.Relevance=from.Relevance;to.Constant=from.Constant;
 Copy_Curve(to.Curves[0],from.Curves[0]);Copy_Curve(to.Curves[1],from.Curves[1]);
 const auto count=from.Objects.First?from.Objects.size():0;void** data=nullptr;if(count){data=static_cast<void**>(game_stl::Allocate_Bytes(count*8));std::memcpy(data,from.Objects.First,count*8);}
 if(to.Objects.First)game_stl::Free_Storage(&to.Objects);to.Objects.First=data;to.Objects.Last=count?data+count:data;to.Objects.End=to.Objects.Last;to.LiveObject=from.LiveObject;to.LiveTarget=from.LiveTarget;
}
struct Text {std::string Value;};
}
void Install_XML_Loadable_Table(void* self) noexcept {static const void* const table[]={reinterpret_cast<const void*>(Delete_XML_Loadable),reinterpret_cast<const void*>(_purecall),reinterpret_cast<const void*>(_purecall)};*static_cast<const void* const**>(self)=table;}
void* Delete_XML_Loadable(void* self,std::uint32_t flags){Install_XML_Loadable_Table(self);if(flags&1)game_stl::Game_Delete(self,8);return self;}
void Clear_Action_Objects(game_stl::Vector<void*>& v){for(auto* p=v.First;p!=v.Last;++p)if(*p){Delete(*p);*p=nullptr;}v.Last=v.First;}
bool Load_Action_Children(void* cursor,game_stl::Vector<void*>& v){
 if(!cursor||!engine_xml::Has_Children(cursor))return false;
 auto& doc=*static_cast<engine_xml::Document*>(cursor);auto* saved=doc.Selected;
 struct Restore {engine_xml::Document& Doc;engine_xml::Node* Saved;~Restore(){Doc.Selected=Saved;}} restore{doc,saved};
 const auto status=engine_xml::Enter(cursor);if(static_cast<std::int32_t>(status)<0||status==1)return false;
 const auto before=v.First?v.size():0;
 try{do{Text name;engine_xml::Name(cursor,&name.Value);auto* object=Create_Named_Ability(*reinterpret_cast<const game_stl::String*>(&name.Value),cursor);
 if(!object){Debug_Printf("WARNING - Unrecognized sub-object type '%s', cannot instantiate this object.\n",name.Value.c_str());continue;}
 try{
 if(v.Last==v.End){const auto size=v.First?v.size():0;const auto capacity=size?size+size/2+1:1;auto** data=static_cast<void**>(game_stl::Allocate_Bytes(capacity*8));if(size)std::memcpy(data,v.First,size*8);if(v.First)game_stl::Free_Storage(&v);v.First=data;v.Last=data+size;v.End=data+capacity;}
 *v.Last++=object;
 }catch(...){Delete(object);throw;}
 }while(engine_xml::Next(cursor)==0);
 }catch(...){auto** begin=v.First?v.First+before:nullptr;for(auto** p=begin;p!=v.Last;++p)if(*p){Delete(*p);*p=nullptr;}v.Last=begin;throw;}
 return true;
}
bool Append_Action_Children(void* cursor,game_stl::Vector<void*>& destination,bool first){
 game_stl::Vector<void*> pending{};struct Cleanup {game_stl::Vector<void*>& V;~Cleanup(){Clear_Action_Objects(V);if(V.First)game_stl::Free_Storage(&V);}} cleanup{pending};
 if(!Load_Action_Children(cursor,pending))return false;
 const auto old=first?0:(destination.First?destination.size():0);const auto added=pending.First?pending.size():0;const auto count=old+added;
 void** data=count?static_cast<void**>(game_stl::Allocate_Bytes(count*8)):nullptr;
 if(old)std::memcpy(data,destination.First,old*8);if(added)std::memcpy(data+old,pending.First,added*8);
 try{if(first)Clear_Action_Objects(destination);}catch(...){if(data)game_stl::Deallocate_Bytes(data,count*8);throw;}
 if(destination.First)game_stl::Free_Storage(&destination);destination.First=data;destination.Last=count?data+count:data;destination.End=destination.Last;
 for(auto** p=pending.First;p!=pending.Last;++p)*p=nullptr;return true;
}
void Install_Action_Table(void* self,Action_Kind kind) noexcept{const void* const* tables[]={base_table,attack_table,move_table,special_table};*static_cast<const void* const**>(self)=tables[static_cast<unsigned>(kind)];}
void* Construct_Action(void* self,Action_Kind kind){
 auto& base=*static_cast<Action*>(self);Install_Action_Table(self,Action_Kind::Base);game_stl::Construct_Empty(&base.Name);base.Object={};base.Target={};base.Relevance=-1;base.Constant=0;base.LiveObject=nullptr;base.LiveTarget=nullptr;base.Objects={};
 for(auto& curve:base.Curves){curve.Flag=0;curve.Points={};engine::factions::Install_Interpolator_Table(&curve);}
 if(kind==Action_Kind::Attack){auto& s=*static_cast<Attack_Action*>(self);s.Projectile={};s.Animation=-1;s.Subindex=0xffff;s.Speed=1;s.Shots=1;s.Accuracy=1;game_stl::Construct_Empty(&s.Bone);std::memcpy(s.Bone.Buffer,"ROOT",5);s.Bone.Size=4;s.Finished=0;s.State=0;s.Ids=~std::uint64_t{0};
  try{audio::Construct_SFX_Reference(s.Sound);}catch(...){game_stl::Tidy(&s.Bone);leaf::Destroy_Action_KM(self);throw;}
 }else if(kind==Action_Kind::Move){auto& s=*static_cast<Move_Action*>(self);s.Type=0;s.Speed=-1;s.Animation=-1;s.Subindex=-1;s.Speedup=1;s.MinDistance=0;s.MaxDistance=0;std::memset(s.Flags,0,sizeof(s.Flags));s.Counter=0;s.State=0;
 }else if(kind==Action_Kind::Special){auto& s=*static_cast<Special_Action*>(self);game_stl::Construct_Empty(&s.Ability);s.Cooldown=0;s.Counter=0;s.Finished=0;}
 Install_Action_Table(self,kind);return self;
}
void* New_Attack_Action(){return New_Action(Action_Kind::Attack);}
void* New_Move_Action(){return New_Action(Action_Kind::Move);}
void* New_Special_Action(){return New_Action(Action_Kind::Special);}
void* New_Action(Action_Kind kind){auto* p=game_stl::Game_New(Size(kind));if(!p)return nullptr;try{return Construct_Action(p,kind);}catch(...){game_stl::Game_Delete(p,Size(kind));throw;}}
void* Copy_Construct_Base_Action(void* self,const void* source){Construct_Action(self,Action_Kind::Base);try{Copy_Base(*static_cast<Action*>(self),*static_cast<const Action*>(source));}catch(...){leaf::Destroy_Action_KM(self);throw;}return self;}
void* Clone_Action(const void* source,Action_Kind kind){
 auto* p=New_Action(kind);if(!p)return nullptr;
 try{
 Copy_Base(*static_cast<Action*>(p),*static_cast<const Action*>(source));
 if(kind==Action_Kind::Attack){auto& to=*static_cast<Attack_Action*>(p);const auto& from=*static_cast<const Attack_Action*>(source);foundation::Assign_Name_Reference(&to.Projectile,&from.Projectile);to.Animation=from.Animation;to.Subindex=from.Subindex;to.Speed=from.Speed;to.Shots=from.Shots;to.Accuracy=from.Accuracy;leaf::Assign_String_TA(&to.Bone,from.Bone.c_str(),from.Bone.Size);audio::Assign_SFX_Reference(to.Sound,from.Sound);to.Finished=from.Finished;to.State=from.State;to.Ids=from.Ids;
 }else if(kind==Action_Kind::Move){auto& to=*static_cast<Move_Action*>(p);const auto& from=*static_cast<const Move_Action*>(source);std::memcpy(&to.Type,&from.Type,0x1c);std::memcpy(to.Flags,from.Flags,6);to.Counter=from.Counter;to.State=from.State;
 }else if(kind==Action_Kind::Special){auto& to=*static_cast<Special_Action*>(p);const auto& from=*static_cast<const Special_Action*>(source);leaf::Assign_String_TA(&to.Ability,from.Ability.c_str(),from.Ability.Size);to.Cooldown=from.Cooldown;to.Counter=from.Counter;to.Finished=from.Finished;}
 return p;
 }catch(...){Delete(p);throw;}
}
void Parse_Action(void* object,void* cursor){
 if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);auto* selected=doc.Selected;
 struct Restore {engine_xml::Document& Doc;engine_xml::Node* Selected;~Restore(){Doc.Selected=Selected;}} restore{doc,selected};
 auto& action=*static_cast<Action*>(object);
 std::string name;if(!engine_xml::Lookup(cursor,"Name",&name)){leaf::Log_Warn_Message_Popup("ActionClass::Parse: action definition is missing Name.");return;}
 leaf::Assign_String_TA(&action.Name,name.data(),name.size());
 if(!engine_xml::Has_Children(cursor))return;
 const auto entered=engine_xml::Enter(cursor);if(static_cast<std::int32_t>(entered)<0||entered==1)return;
 do{
 Text key,value;engine_xml::Name(cursor,&key.Value);engine_xml::Text(cursor,&value.Value);
 bool handled=Property(object,&key.Value,&value.Value,cursor,60);
 auto** table=*static_cast<void***>(object);
 if(!handled)handled=reinterpret_cast<bool(*)(void*,void*,void*,void*)>(table[11])(object,&key.Value,&value.Value,cursor);
 if(!handled)Debug_Printf("Warning: ActionClass::Parse - Unprocessed entry '%s' value '%s' in action '%s'.\n",key.Value.c_str(),value.Value.c_str(),action.Name.c_str());
 }while(engine_xml::Next(cursor)==0);
 engine_xml::Leave(cursor);auto** table=*static_cast<void***>(object);reinterpret_cast<void(*)(void*)>(table[12])(object);
}
}
