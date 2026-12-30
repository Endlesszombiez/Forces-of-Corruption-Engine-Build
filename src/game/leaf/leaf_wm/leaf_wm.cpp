#include "game/render/display_publication.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/ai/build_task.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include <bit>
#include "game/foundation/movement_order_fallback.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/lua/script/global_values.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/modes/hero_clash_types.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/production/data.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/event_value.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/xml/document.hpp"
#include <memory>
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/transform_state.hpp"
#include "game/xml/document.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_fl/leaf_api_fl.hpp"
#include "leaf_api_wm.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"

namespace {
using U32=std::uint32_t; using I32=std::int32_t; using U64=std::uint64_t;
#define CHECK_WM(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot_WM(void* object,std::size_t slot) {return (*static_cast<F**>(object))[slot];}
// LuaExternalFunction (RTTI 0x140857e40); constructor stores +0x20 and +0x28..0x50.
struct External_WM {std::uint8_t Base[0x20];U32 Type;std::uint8_t Gap24[4];void* SecondaryVtable;U64 A,B,C,D;std::uint8_t Enabled;};
CHECK_WM(External_WM,Type,0x20);CHECK_WM(External_WM,SecondaryVtable,0x28);CHECK_WM(External_WM,A,0x30);CHECK_WM(External_WM,B,0x38);CHECK_WM(External_WM,C,0x40);CHECK_WM(External_WM,D,0x48);CHECK_WM(External_WM,Enabled,0x50);
// GetEvent and LuaMemberFunctionWrapper<GetEvent>, RTTI checked at 0x140857f08/0x140857fa8.
struct Event_WM {std::uint8_t Base[0x28];U64 Members[6];};
CHECK_WM(Event_WM,Members,0x28);
struct Wrapper_WM {std::uint8_t Base[0x28];void* Method;void* Owner;std::uint8_t Flag;};
CHECK_WM(Wrapper_WM,Method,0x28);CHECK_WM(Wrapper_WM,Owner,0x30);CHECK_WM(Wrapper_WM,Flag,0x38);
struct Selected_WM {std::uint8_t Gap0[0x110];void* Link;};CHECK_WM(Selected_WM,Link,0x110);
struct Selection_WM {std::uint8_t Gap0[0x20c8];void* Object;std::uint8_t Gap20d0[0x5c];float Screen[3];};CHECK_WM(Selection_WM,Object,0x20c8);CHECK_WM(Selection_WM,Screen,0x212c);
struct Label_WM {std::uint8_t Gap0[0x98];game_stl::WString Name;float First[4],Second[4];I32 Id;std::uint8_t Gapdc[4];void* Source;};
CHECK_WM(Label_WM,Name,0x98);CHECK_WM(Label_WM,First,0xb8);CHECK_WM(Label_WM,Second,0xc8);CHECK_WM(Label_WM,Id,0xd8);CHECK_WM(Label_WM,Source,0xe0);
struct Goal_Slot_WM {std::uint8_t Gap0[0x48];void* Object;};CHECK_WM(Goal_Slot_WM,Object,0x48);
struct Texture_Lock_WM {U64 Pitch;void* Bits;};CHECK_WM(Texture_Lock_WM,Bits,8);
struct Minimap_WM {std::uint8_t Gap0[0x18];game_stl::Vector<std::uint8_t> First;game_stl::Vector<std::uint8_t> Second;std::uint8_t Gap48[0x70];void* Texture;std::uint8_t Gapc0[0x28];I32 Width,Height;std::uint8_t Gapf0[0x380];Texture_Lock_WM* Lock;};
CHECK_WM(Minimap_WM,First,0x18);CHECK_WM(Minimap_WM,Second,0x30);CHECK_WM(Minimap_WM,Texture,0xb8);CHECK_WM(Minimap_WM,Width,0xe8);CHECK_WM(Minimap_WM,Height,0xec);CHECK_WM(Minimap_WM,Lock,0x470);
struct Lookup_Node_WM {Lookup_Node_WM* Left;Lookup_Node_WM* Parent;Lookup_Node_WM* Right;std::uint8_t Color,Nil;std::uint8_t Gap1a[6];U32 Key;std::uint8_t Gap24[4];std::uint8_t Map[0x48];void* Value;I32 Frame;};
CHECK_WM(Lookup_Node_WM,Nil,0x19);CHECK_WM(Lookup_Node_WM,Key,0x20);CHECK_WM(Lookup_Node_WM,Map,0x28);CHECK_WM(Lookup_Node_WM,Value,0x70);CHECK_WM(Lookup_Node_WM,Frame,0x78);
struct Lookup_WM {std::uint8_t Gap0[0xa0];Lookup_Node_WM* Head;};CHECK_WM(Lookup_WM,Head,0xa0);
Lookup_Node_WM* Next_WM(Lookup_Node_WM* n) {auto* p=n->Right;if(!p->Nil){n=p;while(!n->Left->Nil)n=n->Left;return n;}p=n->Parent;while(!p->Nil&&n==p->Right){n=p;p=p->Parent;}return p;}
struct Radius_Component_WM {std::uint8_t Gap0[0x148];void* Entries;I32 Id;};CHECK_WM(Radius_Component_WM,Entries,0x148);CHECK_WM(Radius_Component_WM,Id,0x150);
struct Radius_Object_WM {std::uint8_t Gap0[0xf0];Radius_Component_WM* Component;std::uint8_t Gapf8[8];void* Lookup;std::uint8_t Gap108[0x190];void* Type;};CHECK_WM(Radius_Object_WM,Component,0xf0);CHECK_WM(Radius_Object_WM,Lookup,0x100);CHECK_WM(Radius_Object_WM,Type,0x298);
struct Target_WM {std::uint8_t Gap0[0x28];void* Object;void* Subobject;};CHECK_WM(Target_WM,Object,0x28);CHECK_WM(Target_WM,Subobject,0x30);
}
namespace leaf {
void* Create_Lua_External_WM(U32 type) {
 auto* s=static_cast<External_WM*>(game_stl::Game_New(0x58));
 if(s){Construct_Lua_User_WI(s,0,1);reimpl::use_original_vtable(s,0x140857e40);s->SecondaryVtable=reimpl::at<void>(0x140857ee0);s->A=0;s->B=0;s->C=0;s->D=0;s->Enabled=1;}
 s->Type=type;return s; // The original also dereferences null on allocation failure.
}
REIMPL_REPLACE(0x140259340,leaf::Create_Lua_External_WM);
void* Construct_Get_Event_WM(void* self) {return engine::lua::Construct_Event_Value(self);}
REIMPL_REPLACE(0x140259e90,leaf::Construct_Get_Event_WM);
void Update_Selected_Object_WM(void* self,void* input,std::uint8_t begin) {
 auto* s=static_cast<Selection_WM*>(self);s->Object=nullptr;if(!input)return;
 auto* object=reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(input),0));if(!object)return;
 // signature from call site 0x1402f6b23: RCX receiver, EDX=0x16; R8 is vtable scratch.
 void* subordinate=Slot_WM<void*(*)(void*,U32)>(object,2)(object,0x16);
 if(!Byte_30_Of_Ptr_1F0_Or_Zero(*engine::modes::Manager_Field<void*,0x38>()))return;
 s->Object=object;auto* o=static_cast<Selected_WM*>(object);if(subordinate&&o->Link)s->Object=Get_First_Node_Link(o->Link);
 void* manager=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x1f0>(*engine::modes::Manager_Field<void*,0x38>()));
 if(manager){bool ok=begin?Begin_Object_Selection_WC(manager,s->Object,s->Screen):Select_Owned_Object_WI(manager,s->Object,s->Screen);if(!ok)s->Object=nullptr;}
}
REIMPL_REPLACE(0x1402f6ad0,leaf::Update_Selected_Object_WM);
void Set_Label_Named_Colors_WM(void* self,const void* key) {
 auto* s=static_cast<Label_WM*>(self);if(!s->Source)return;
 auto id=leaf_fl::Read_Found_Id_Or_Minus_One_Entry(s->Source,key);if(id==(std::int32_t{-1}))return;
 auto* name=static_cast<const game_stl::WString*>(key);if(&s->Name!=name)Assign_Wide_Text_TC(&s->Name,name->c_str(),name->Size);
 s->Id=id;float temp[4];std::memcpy(s->First,Lookup_First_Color_CU(s->Source,temp,static_cast<U32>(id)),16);
 std::memcpy(s->Second,Lookup_Second_Color_CU(s->Source,temp,static_cast<U32>(id)),16);Refresh_Label_Text_WH(s);
}
REIMPL_REPLACE(0x1401e9610,leaf::Set_Label_Named_Colors_WM);
void Detach_Goal_Registrations_WM(void* self) {
 static_cast<Goal_Slot_WM*>(self)->Object=nullptr;auto* base=static_cast<std::uint8_t*>(self)-0x10;Remove_GUI_Registrations_US(base);
 void* manager=statics::Signal_Generator();Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(manager),base?self:nullptr);
}
REIMPL_REPLACE(0x140693190,leaf::Detach_Goal_Registrations_WM);
U32 Initialize_Effect_Resources_WM(){Initialize_Global_Effects_WA();Initialize_Transition_Resources_QH();return 0;}
REIMPL_REPLACE(0x14017a3e0,leaf::Initialize_Effect_Resources_WM);
bool Evaluate_Global_Selector_WM(void* self,void* input,double* output){return Maximum_Matching_Evaluations_WB(self,input,output,*engine::ai::Perception_Token_Field<U32,0x140a43c90>());}
REIMPL_REPLACE(0x140669f00,leaf::Evaluate_Global_Selector_WM);
bool Evaluate_Active_Ability_Ratio_WM(void* self,void* input,double* output){return Evaluate_Ability_Ratio_WF(self,input,output,true);}
REIMPL_REPLACE(0x14072de10,leaf::Evaluate_Active_Ability_Ratio_WM);
bool Begin_Minimap_Update_WM(void* self,std::uint8_t clear) {
 auto* s=static_cast<Minimap_WM*>(self);if((s->Second.Last-s->Second.First)/0x54!=0)s->Second.Last=s->Second.First;if((s->First.Last-s->First.First)/0x54!=0)s->First.Last=s->First.First;
 using Thread=U32(*)();if((*reimpl::at<Thread>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<U32>()&&*engine::graphics::Render_Pass_Active_Field<std::uint8_t>())return false;
 if(!Ensure_Minimap_Textures_VU(s,s->Width,s->Height,0))return false;
 s->Lock=nullptr;
 {
  engine::graphics::frames::Display_Writer write(s->Texture,engine::graphics::frames::Display_Layer::Minimap);
  Lock_2D_Texture_NA(s->Texture,nullptr,reinterpret_cast<void**>(&s->Lock));
 }
 if(!s->Lock)return false;
 if(clear){U32 bytes=static_cast<U32>(s->Height)*static_cast<U32>(s->Width)*4u;std::memset(s->Lock->Bits,0,static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<I32>(bytes))));}return true;
}
REIMPL_REPLACE(0x14026a6b0,leaf::Begin_Minimap_Update_WM);
bool Find_Recent_Lua_Map_WM(void* self,void* key,void** output,U32 selector,I32 age) {
 auto* s=static_cast<Lookup_WM*>(self);auto* head=s->Head;auto* found=head;auto* n=head->Parent;while(!n->Nil){if(n->Key<selector)n=n->Right;else{found=n;n=n->Left;}}
 if(found->Nil||selector<found->Key||found==head)return false;
 for(n=found;n!=s->Head;n=Next_WM(n)){if(n->Key!=selector)return false;if(Lua_Maps_Equal_VX(n->Map,key)){if(age!=-1&&static_cast<I32>(static_cast<U32>(age)*static_cast<U32>(*engine::simulation::Synchronizer_Field<I32,0x20>())+static_cast<U32>(n->Frame))<*engine::simulation::Synchronizer_Field<I32,0x0>())return false;if(!n->Frame)return false;*output=n->Value;return true;}}return false;
}
REIMPL_REPLACE(0x14065a780,leaf::Find_Recent_Lua_Map_WM);
float Object_Target_Radius_WM(void* object,void* target) {
 if(!object)return 0;auto* s=static_cast<Radius_Object_WM*>(object);float radius=Get_Object_Scale_WI(s->Type,s);auto* c=s->Component;
 if(c&&c->Entries&&c->Id&&s->Lookup){auto* q=Find_Entry_By_Id_38(static_cast<std::uint8_t*>(s->Lookup)+8,c->Id);if(q){
 // signature from call sites 0x1404f6ebd/0x1404f6ed1: RCX only (RDX vtable scratch), XMM0 read as float.
 auto get=Slot_WM<float(*)(void*)>(q,0xd8/8);if(get(q)>0){float value=get(q);return value<radius?value:radius;}}}
 auto* t=static_cast<Target_WM*>(target);if(t->Object){float extra;if(t->Subobject)extra=GameObject_Get_Bounds_Radius_OV(t->Object);else{float a,b;collision::Collision_Object_Dimensions(t->Object,&a,&b);extra=a<b?a:b;}radius+=extra;}
 if(Has_Mask_Bits_SD(target,2)){auto* mode=*engine::modes::Manager_Field<void*,0x38>();I32 fallback=*engine::modes::Manager_Field<I32,0x1c>();
 // signature from call sites 0x1404f6f4b/0x1404f6f77: RCX only, EAX mode result.
 I32 kind=mode?Slot_WM<I32(*)(void*)>(mode,0xe0/8)(mode):fallback;float cap;
 if(kind==2){cap=*engine::config::Game_Constants_Field<float,0x11ec0>();if(!(cap>radius))radius=cap;}
 else{mode=*engine::modes::Manager_Field<void*,0x38>();kind=mode?Slot_WM<I32(*)(void*)>(mode,0xe0/8)(mode):*engine::modes::Manager_Field<I32,0x1c>();if(kind==1){cap=*engine::config::Game_Constants_Field<float,0x11ec4>();if(!(cap>radius))radius=cap;}}}
 return radius;
}
REIMPL_REPLACE(0x1404f6e40,leaf::Object_Target_Radius_WM);
}

#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/core/debug.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
namespace {
// XML cursor allocation 0x58: the node at +8, filename +0x10, owned buffer +0x30.
struct Xml_WM {U64 Root;void* Node;game_stl::String Filename;void* Buffer;std::uint8_t Tail[0x20];};
CHECK_WM(Xml_WM,Root,0);CHECK_WM(Xml_WM,Node,8);CHECK_WM(Xml_WM,Filename,0x10);CHECK_WM(Xml_WM,Buffer,0x30);static_assert(sizeof(Xml_WM)==0x58);
void Empty_Text_WM(game_stl::String& t){t.Pointer=nullptr;t.Size=0;t.Capacity=15;}
Xml_WM* New_Xml_WM(){auto* x=static_cast<Xml_WM*>(game_stl::Game_New(0x58));if(x){x->Root=0;x->Node=nullptr;Empty_Text_WM(x->Filename);x->Buffer=nullptr;}return x;}
I32 Open_Xml_WM(Xml_WM* x,const char* filename){game_stl::String name;Empty_Text_WM(name);leaf::Assign_String_TA(&name,filename,std::strlen(filename));I32 result=static_cast<I32>(leaf::Parse_Xml_File_WI(x,&name,1));game_stl::Tidy(&name);return result;}
void Free_Xml_Members_WM(Xml_WM* x){if(x->Node)leaf::Delete_XML_Node_VN(x->Node,1);if(x->Buffer)game_stl::Game_Delete(x->Buffer,0);game_stl::Tidy(&x->Filename);}
void Delete_Xml_WM(Xml_WM* x){if(x){Free_Xml_Members_WM(x);game_stl::Game_Delete(x,0x58);}}
void Upper_WM(char* text){foundation::Uppercase(text);}
void Append_Pointer_WM(game_stl::Vector<void*>& v,void* p){if(v.Last!=v.End)*v.Last++=p;else leaf::Insert_Qword_SV(&v,v.Last,&p);}
struct Database_WM {std::uint8_t Loaded;std::uint8_t Gap1[3];U32 Index;U64 Timestamp;game_stl::String Filename;};
CHECK_WM(Database_WM,Loaded,0);CHECK_WM(Database_WM,Index,4);CHECK_WM(Database_WM,Timestamp,8);CHECK_WM(Database_WM,Filename,0x10);
struct Speech_Database_WM {std::uint8_t Loaded;std::uint8_t Gap1[3];U32 Index;std::uint8_t Map[0x40];game_stl::Vector<void*> Objects;};
CHECK_WM(Speech_Database_WM,Loaded,0);CHECK_WM(Speech_Database_WM,Index,4);CHECK_WM(Speech_Database_WM,Map,8);CHECK_WM(Speech_Database_WM,Objects,0x48);
struct Dword_Pointer_WM {U32 Key;std::uint8_t Gap4[4];void* Value;};CHECK_WM(Dword_Pointer_WM,Key,0);CHECK_WM(Dword_Pointer_WM,Value,8);
struct Shadow_Record_WM {game_stl::String Name;U64 Unknown20;game_stl::String Second;game_stl::String Third;game_stl::String Fourth;U32 Index;};
CHECK_WM(Shadow_Record_WM,Name,0);CHECK_WM(Shadow_Record_WM,Unknown20,0x20);CHECK_WM(Shadow_Record_WM,Second,0x28);CHECK_WM(Shadow_Record_WM,Third,0x48);CHECK_WM(Shadow_Record_WM,Fourth,0x68);CHECK_WM(Shadow_Record_WM,Index,0x88);static_assert(sizeof(Shadow_Record_WM)==0x90);
struct Tree_Entry_WM {Tree_Entry_WM* Left;Tree_Entry_WM* Parent;Tree_Entry_WM* Right;std::uint8_t Color,Nil;std::uint8_t Gap1a[6];U32 Key;std::uint8_t Gap24[4];void* Value;};
CHECK_WM(Tree_Entry_WM,Nil,0x19);CHECK_WM(Tree_Entry_WM,Key,0x20);CHECK_WM(Tree_Entry_WM,Value,0x28);
struct Shadow_Database_WM {Tree_Entry_WM* Head;U64 Count;game_stl::Vector<void*> Objects;};CHECK_WM(Shadow_Database_WM,Head,0);CHECK_WM(Shadow_Database_WM,Count,8);CHECK_WM(Shadow_Database_WM,Objects,0x10);
struct Tree_Position_WM {Tree_Entry_WM* Parent;U32 Left;U32 Padding;};CHECK_WM(Tree_Position_WM,Left,8);
// Stack locals are the full original frame spans, including fields written only by the parser.
struct Graphic_First_WM {std::uint8_t Fields[0x30];game_stl::String Name;std::uint8_t Tail[0x40];};CHECK_WM(Graphic_First_WM,Name,0x30);static_assert(sizeof(Graphic_First_WM)==0x90);
struct Graphic_Second_WM {game_stl::String Name;std::uint8_t Data[0xa0];};CHECK_WM(Graphic_Second_WM,Data,0x20);static_assert(sizeof(Graphic_Second_WM)==0xc0);
}
namespace leaf {
bool Load_Speech_Events_WM(void* self,const void* filename) {
    return audio::Load_Speech_Database(*static_cast<audio::Speech_Manager*>(self),*static_cast<const game_stl::String*>(filename));
}
REIMPL_REPLACE(0x140321450,leaf::Load_Speech_Events_WM);
bool Load_Weather_Audio_WM(void* self,const void* filename) {
    return audio::Load_Weather_Audio(*static_cast<audio::Weather_Audio_Manager*>(self),*static_cast<const game_stl::String*>(filename));
}
REIMPL_REPLACE(0x140324e70,leaf::Load_Weather_Audio_WM);
bool Load_Shadow_Blobs_WM(void* self,const void* filename) {
 auto& s=*static_cast<engine::graphics::Shadow_Material_Registry*>(self);
 auto& name=*static_cast<const game_stl::String*>(filename);
 Debug_Printf("Loading ShadowBlob Materials database file %s...\n",name.c_str());
 struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}} doc;
 if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,name.c_str(),true))<0){
  Debug_Printf("Error: Unable to open XML file %s\n",name.c_str());
  Debug_Printf("Error: Can't load Shadow Blob Materials from database file %s\n",name.c_str());return false;
 }
 struct Free{void operator()(engine::graphics::Shadow_Material* p)const noexcept{if(p){engine::graphics::Destroy_Shadow_Material(p);game_stl::Game_Delete(p,0x90);}}};
 U32 index=2;
 do{
  auto* raw=static_cast<engine::graphics::Shadow_Material*>(game_stl::Game_New(0x90));
  game_stl::Construct_Empty(&raw->Name);raw->Kind=raw->Padding=0;game_stl::Construct_Empty(&raw->Shader);game_stl::Construct_Empty(&raw->Texture);game_stl::Construct_Empty(&raw->Secondary);
  std::unique_ptr<engine::graphics::Shadow_Material,Free> item(raw);item->Index=index++;
  Parse_Shadow_Blob_XML_VN(&s,&doc.Value,item.get());
  char upper[256];std::strcpy(upper,item->Name.c_str());Upper_WM(upper);
  const auto hash=crc32_bytes_Entry(upper,static_cast<U32>(std::strlen(upper)),0);
  engine::graphics::Insert_Shadow_Material(s,item.get(),hash);item.release();
 }while(Xml_Cursor_Next_Sibling(&doc.Value)==0);
 return true;
}
REIMPL_REPLACE(0x1404280b0,leaf::Load_Shadow_Blobs_WM);

}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
namespace {
struct Lua_Arguments_WM {std::uint8_t Base[0x10];game_stl::Vector<void*> Values;};CHECK_WM(Lua_Arguments_WM,Values,0x10);
struct Lua_Type_WM {void* Name;Lua_Type_WM* Parent;};CHECK_WM(Lua_Type_WM,Parent,8);
struct Lua_String_WM {std::uint8_t Base[0x10];game_stl::String Text;};CHECK_WM(Lua_String_WM,Text,0x10);
bool Is_Type_WM(Lua_Type_WM* type,std::uintptr_t address){for(;type;type=type->Parent)if(engine::lua::Type_Matches(type,address))return true;return false;}
struct Evaluator_Save_WM {std::uint8_t Base[0x98];U32 First,Second;std::uint8_t Gapa0[0x10];U64 Membership[2];std::uint8_t Enabled;std::uint8_t Gapc1[7];U64 Identity;U32 Value;};
CHECK_WM(Evaluator_Save_WM,First,0x98);CHECK_WM(Evaluator_Save_WM,Second,0x9c);CHECK_WM(Evaluator_Save_WM,Membership,0xb0);CHECK_WM(Evaluator_Save_WM,Enabled,0xc0);CHECK_WM(Evaluator_Save_WM,Identity,0xc8);CHECK_WM(Evaluator_Save_WM,Value,0xd0);
struct Box_Tree_WM {std::uint8_t Base[0x18];game_stl::Vector<U64> Entries;Box_Tree_WM* Left;Box_Tree_WM* Right;std::uint8_t Gap40[8];std::uint16_t Resident;std::uint8_t Gap4a[6];std::uint8_t Box50[0x20],Box70[0x30],Boxa0[0x20],Boxc0[0x20];};
CHECK_WM(Box_Tree_WM,Entries,0x18);CHECK_WM(Box_Tree_WM,Left,0x30);CHECK_WM(Box_Tree_WM,Right,0x38);CHECK_WM(Box_Tree_WM,Resident,0x48);CHECK_WM(Box_Tree_WM,Box50,0x50);CHECK_WM(Box_Tree_WM,Box70,0x70);CHECK_WM(Box_Tree_WM,Boxa0,0xa0);CHECK_WM(Box_Tree_WM,Boxc0,0xc0);
struct Box_Entry_WM {std::uint8_t Base[0x2c];std::uint8_t Box[0x20];};CHECK_WM(Box_Entry_WM,Box,0x2c);
void Append_Box_WM(game_stl::Vector<U64>* output,const U64* value){if(output->Last!=output->End)*output->Last++=*value;else leaf::Insert_Qword_Vector_TB(output,output->Last,value);}
}
namespace leaf {
U32 Set_Global_Lua_Value_WM(void*,void* script,void* arguments){
 auto* p=static_cast<Lua_Arguments_WM*>(arguments);auto count=p->Values.Last-p->Values.First;
 if(count!=2){Script_Error_VR(script,"GlobalValue::Set -- Invalid number of parameters %d should be 2",count);return 0;}
 void* first=p->Values.First[0];
 // signature from call site 0x140256fd9: RCX receiver, entry RDX script, R8 computed argument count; RAX is a type chain.
 if(!first||!Is_Type_WM(Slot_WM<Lua_Type_WM*(*)(void*,void*,U64)>(first,4)(first,script,static_cast<U64>(count)),0x140a157d0)){Script_Error_VR(script,"GlobalValue::Set -- Invalid parameter 1, should be a string.");return 0;}
 void* second=p->Values.First[1];
 // signature from call site 0x14025702a: RCX receiver and RDX=first retained from 0x14025701b.
 if(second&&Is_Type_WM(Slot_WM<Lua_Type_WM*(*)(void*,void*)>(second,4)(second,first),0x140a157a0)){Script_Error_VR(script,"GlobalValue::Set -- Invalid parameter 2, cannot be a Lua User Variable.");return 0;}
 engine::lua::Set_Global_Value(static_cast<Lua_String_WM*>(first)->Text,static_cast<luascript::LuaVar*>(second));return 0;
}
REIMPL_REPLACE(0x140256f80,leaf::Set_Global_Lua_Value_WM);
U32 Load_Binding_Evaluator_WM(void* self,void* input){
 auto* s=static_cast<Evaluator_Save_WM*>(self);auto* r=static_cast<ChunkReaderClass*>(input);
 if(r->ChunkReaderClass::Cur_Chunk_Id()==0x20000){std::uint8_t ok=1;while(r->ChunkReaderClass::Open_Micro_Chunk()){switch(r->ChunkReaderClass::Cur_Micro_Chunk_Id()){
 case 0:r->ChunkReaderClass::Read(&s->Enabled,1,nullptr);break;case 1:r->ChunkReaderClass::Read(&s->Identity,8,nullptr);break;case 2:r->ChunkReaderClass::Read(&s->Value,4,nullptr);break;
 case 3:{U64 saved=0;ok&=static_cast<std::uint8_t>(r->ChunkReaderClass::Read(&saved,8,nullptr));foundation::register_saved_identity(saved,self?reinterpret_cast<U64>(&s->Membership):0);break;}default:break;}r->ChunkReaderClass::Close_Micro_Chunk();}return ok&1;}
 auto id=r->ChunkReaderClass::Cur_Chunk_Id();if(id==0x10000){while(r->ChunkReaderClass::Open_Micro_Chunk()){auto micro=r->ChunkReaderClass::Cur_Micro_Chunk_Id();if(micro==0)r->ChunkReaderClass::Read(&s->First,4,nullptr);else if(micro==1)r->ChunkReaderClass::Read(&s->Second,4,nullptr);r->ChunkReaderClass::Close_Micro_Chunk();}return 1;}
 return (id==0x10001?Load_Binding_Tree_WB(self,input):Load_Perceptual_Evaluator_QT(self,input))&1;
}
REIMPL_REPLACE(0x140661000,leaf::Load_Binding_Evaluator_WM);
void Collect_Box_Entries_WM(void* self,const void* planes,U32 mask,void* result,std::uint8_t inside){engine::graphics::Collect_Cull_Frustum(self,planes,mask,result,inside);}
}

#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace {
struct Grid_Settings_WM {std::uint8_t Base[0x480];float Scale;std::uint8_t Gap484[0x3fb];std::uint8_t Enabled;std::uint8_t Gap880[0xc];float Distance;};CHECK_WM(Grid_Settings_WM,Scale,0x480);CHECK_WM(Grid_Settings_WM,Enabled,0x87f);CHECK_WM(Grid_Settings_WM,Distance,0x88c);
struct Grid_Owner_WM {std::uint8_t Base[0x118];Grid_Settings_WM* Settings;std::uint8_t Gap120[0xa4];float Previous[3];float Size[3];std::uint8_t Gap1dc[0x34];float Position[3];float Residual[3];};CHECK_WM(Grid_Owner_WM,Settings,0x118);CHECK_WM(Grid_Owner_WM,Previous,0x1c4);CHECK_WM(Grid_Owner_WM,Size,0x1d0);CHECK_WM(Grid_Owner_WM,Position,0x210);CHECK_WM(Grid_Owner_WM,Residual,0x21c);
struct Plan_Record_WM {U32 Unknown;I32 Pending;std::uint8_t Tail[0xb0];};CHECK_WM(Plan_Record_WM,Pending,4);static_assert(sizeof(Plan_Record_WM)==0xb8);
struct Plan_Config_WM {std::uint8_t Base[0xa8];std::uint8_t Disabled;};CHECK_WM(Plan_Config_WM,Disabled,0xa8);
struct Plan_Owner_WM {std::uint8_t Base[0x48];void* Limit;std::uint8_t Gap50[8];void* Context;};CHECK_WM(Plan_Owner_WM,Limit,0x48);CHECK_WM(Plan_Owner_WM,Context,0x58);
struct Plan_WM {std::uint8_t Base[0x20];Plan_Owner_WM* Owner;std::uint8_t Gap28[0xc];float TimeScale,Budget;std::uint8_t Gap3c[8];float Spent,Mode;std::uint8_t Gap4c[4];Plan_Config_WM* Config;std::uint8_t Gap58[0x78];void** Types;};CHECK_WM(Plan_WM,Owner,0x20);CHECK_WM(Plan_WM,TimeScale,0x34);CHECK_WM(Plan_WM,Budget,0x38);CHECK_WM(Plan_WM,Spent,0x44);CHECK_WM(Plan_WM,Mode,0x48);CHECK_WM(Plan_WM,Config,0x50);CHECK_WM(Plan_WM,Types,0xd0);
struct Plan_Limit_Table_WM {std::uint8_t Base[0x30];float Limit;};CHECK_WM(Plan_Limit_Table_WM,Limit,0x30);
}
namespace leaf {
float Score_Plan_Budget_WM(void*,I32 index,void* plan){auto* s=static_cast<Plan_WM*>(plan);if((*engine::ai::Selection_Cache_Buffer<Plan_Record_WM*>(engine::ai::Selection_Buffer::GoalRecords))[index].Pending!=-1||s->Config->Disabled)return 0;
 void* type=s->Types[index];float cost=static_cast<float>(static_cast<I32>(Get_Type_Cost_VS(type,nullptr)));float threshold=s->Budget;
 if(s->Mode==0){float time;auto bit=[&](I32 n){return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),n,-1);};if(s->Owner->Context&&(bit(0x60)||bit(0x5f)||bit(0x5c)||bit(0x5b))){void* receiver=s->Owner->Context;
 // signature from call site 0x140728427: RCX receiver only; full RAX context pointer.
 void* context=Slot_WM<void*(*)(void*)>(receiver,6)(receiver);cost=static_cast<float>(static_cast<I32>(Get_Type_Cost_VS(type,context)));time=Slot2_Child_Or_Scaled_890(type,context);
 }else time=Slot2_Child_Or_Scaled_890(type,nullptr)*0.5f; // 0x1408007c0
 float cap=(*static_cast<Plan_Limit_Table_WM**>(s->Owner->Limit))->Limit;if(cap>=0&&!(cap>time))time=cap;threshold+=time*s->TimeScale;}
 return cost+s->Spent>threshold?(0x1.bc16d6p+59f):0.0f; // 0x140800804
}
REIMPL_REPLACE(0x140728330,leaf::Score_Plan_Budget_WM);
}

#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include <cmath>
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
namespace {
struct Collision_State_WM {std::uint8_t Base[0x78];U32 State,SourceId,TargetId;float SourceSpeed,TargetSpeed;};CHECK_WM(Collision_State_WM,State,0x78);CHECK_WM(Collision_State_WM,SourceId,0x7c);CHECK_WM(Collision_State_WM,TargetId,0x80);CHECK_WM(Collision_State_WM,SourceSpeed,0x84);CHECK_WM(Collision_State_WM,TargetSpeed,0x88);
struct Mode_Registry_WM {std::uint8_t Base[0x18];void* Registry;};CHECK_WM(Mode_Registry_WM,Registry,0x18);
struct Moving_Object_WM {std::uint8_t Base[0x78];float Position[3];float Angle[3];std::uint8_t Gap90[0x208];void* Type;};CHECK_WM(Moving_Object_WM,Position,0x78);CHECK_WM(Moving_Object_WM,Angle,0x84);CHECK_WM(Moving_Object_WM,Type,0x298);
#pragma pack(push,1)
struct Hero_WM {game_stl::String Name;U32 First;I32 Second;U32 Third;U32 Padding;game_stl::Vector<void*> Items;std::uint8_t Member[0x20];std::uint8_t Flag;std::uint8_t Gap69[3];U64 Zero6c;U32 Zero74;float FirstChance,SecondChance;U64 Zero80;std::uint8_t Pair1[0x10];U64 Invalid98,Invalida0;std::uint8_t Pair2[0x10];U64 Invalidb8,Invalidc0;std::uint8_t Speech1[0x28],Speech2[0x28];game_stl::Vector<void*> Tail;};
#pragma pack(pop)
CHECK_WM(Hero_WM,Name,0);CHECK_WM(Hero_WM,First,0x20);CHECK_WM(Hero_WM,Second,0x24);CHECK_WM(Hero_WM,Third,0x28);CHECK_WM(Hero_WM,Items,0x30);CHECK_WM(Hero_WM,Member,0x48);CHECK_WM(Hero_WM,Flag,0x68);CHECK_WM(Hero_WM,Zero6c,0x6c);CHECK_WM(Hero_WM,Zero74,0x74);CHECK_WM(Hero_WM,FirstChance,0x78);CHECK_WM(Hero_WM,SecondChance,0x7c);CHECK_WM(Hero_WM,Zero80,0x80);CHECK_WM(Hero_WM,Pair1,0x88);CHECK_WM(Hero_WM,Invalid98,0x98);CHECK_WM(Hero_WM,Invalida0,0xa0);CHECK_WM(Hero_WM,Pair2,0xa8);CHECK_WM(Hero_WM,Invalidb8,0xb8);CHECK_WM(Hero_WM,Invalidc0,0xc0);CHECK_WM(Hero_WM,Speech1,0xc8);CHECK_WM(Hero_WM,Speech2,0xf0);CHECK_WM(Hero_WM,Tail,0x118);static_assert(sizeof(Hero_WM)==0x130);
}
namespace leaf {
bool Update_Collision_Speeds_WM(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9){if(Check_Object_Pair_WH(self,pass_rdx,pass_r8,pass_r9))return true;auto* s=static_cast<Collision_State_WM*>(self);if(s->SourceId==0x3fffff||s->TargetId==0x3fffff){s->State=0;return true;}
 auto registry=[](){return (*engine::modes::Manager_Field<Mode_Registry_WM*,0x38>())->Registry;};auto* source=static_cast<Moving_Object_WM*>(collision::Find_Object_By_Id(registry(),s->SourceId));auto* target=static_cast<Moving_Object_WM*>(collision::Find_Object_By_Id(registry(),s->TargetId));if(!source||!target){s->State=0;return true;}
 // signature from call site 0x1406827a5: RCX object, EDX=1; R8 is vtable scratch.
 void* behavior=Slot_WM<void*(*)(void*,U32)>(source,2)(source,1);float direction[2];Degrees_To_Cos_Sin_LB_Entry(source->Angle,direction);
 // signature from call site 0x1406827c6: RCX only, AL predicate; RDX is vtable scratch.
 if(Slot_WM<bool(*)(void*)>(behavior,0x1b0/8)(behavior)){float angle[4];
 // signature from call site 0x1406827de: RCX behavior, RDX 12-byte out local, R8D=0; R9 is vtable scratch.
 void* a=Slot_WM<void*(*)(void*,float*,U32)>(behavior,0x1f8/8)(behavior,angle,0);float* xy=Degrees_To_Cos_Sin_LB_Entry(a,direction);direction[0]=xy[0];direction[1]=xy[1];}
 float x=source->Position[0],y=source->Position[1];float length=std::sqrt(direction[1]*direction[1]+direction[0]*direction[0]);if(static_cast<double>(length)>0){float inverse=1.0f/length;direction[0]*=inverse;direction[1]*=inverse;}
 float radii=collision::Collision_Object_Radius(target);radii+=collision::Collision_Object_Radius(source);float dot=(target->Position[0]-x)*direction[0]+(target->Position[1]-y)*direction[1];if(-radii>dot)s->State=8;else{s->SourceSpeed=collision::Collision_Type_Speed(source->Type,source);s->TargetSpeed=Movement_Collision_Speed_PH(s,target,source);}return true;
}
REIMPL_REPLACE(0x1406826f0,leaf::Update_Collision_Speeds_WM);
U32 Load_Hero_Clash_Types_WM(const char* filename){
return engine::modes::Load_Hero_Clash_Types(filename)?1:0;
}
REIMPL_REPLACE(0x1404814d0,leaf::Load_Hero_Clash_Types_WM);
}

#include "game/foundation/random_hash.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_rt/leaf_api_rt.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
namespace {
struct Aim_Type_WM {std::uint8_t Base[0x44];std::uint8_t Fixed;std::uint8_t Gap45[0xe23];I32* Bones;I32 BoneCount;std::uint8_t Gape74[0x7d4];U64 Category;};CHECK_WM(Aim_Type_WM,Fixed,0x44);CHECK_WM(Aim_Type_WM,Bones,0xe68);CHECK_WM(Aim_Type_WM,BoneCount,0xe70);CHECK_WM(Aim_Type_WM,Category,0x1648);
struct Aim_Object_WM {std::uint8_t Base[0x84];float Orientation[3];std::uint8_t Gap90[0x208];Aim_Type_WM* Type;void* Model;};CHECK_WM(Aim_Object_WM,Orientation,0x84);CHECK_WM(Aim_Object_WM,Type,0x298);CHECK_WM(Aim_Object_WM,Model,0x2a0);
struct Aim_Settings_WM {std::uint8_t Base[0x1fe8];U32 Category;};CHECK_WM(Aim_Settings_WM,Category,0x1fe8);
struct Effective_Type_WM {std::uint8_t Base[0xf8];game_stl::String Name;};CHECK_WM(Effective_Type_WM,Name,0xf8);
}
namespace leaf {
bool Calculate_Target_Aim_WM(void* object,void* settings,const float* matrix,void* target,float* rotation,const float* initial,float* destination,float* correction,std::uint8_t unchanged){auto* s=static_cast<Aim_Object_WM*>(object);auto* config=static_cast<Aim_Settings_WM*>(settings);if(s->Type->Fixed==1){std::memcpy(rotation,s->Orientation,12);return true;}
 float origin[3]={matrix[3],matrix[7],matrix[11]};float chosen[4];
 if(!target){std::memcpy(destination,initial,12);if(!unchanged&&Get_Ability_Cost_WA(s->Type,config->Category,s)!=0){float from[3];std::memcpy(from,origin,12);float to[3];std::memcpy(to,destination,12);float out[4];float* p=Randomize_Target_Position_WD(out,s,from,to,0,config->Category);std::memcpy(destination,p,12);}for(int i=0;i<3;++i)correction[i]=destination[i]-initial[i];}
 else{auto* t=static_cast<Aim_Object_WM*>(target);U64 category=t->Type->Category;if(!category){auto* effective=static_cast<Effective_Type_WM*>(GameObject_Get_Effective_Type_OV(t));Debug_Printf("Error: Object type %s has no XML category mask assigned to it.\012",effective->Name.c_str());}
 namespace trace=engine::application::space_trace;
 I32 selectedBone=-1;
 U32 index=~U32(0);
 void* resolved;
 if(trace::hardpoints){
  trace::Aim_Lookup sample;
  resolved=Find_Attached_Target_BQ(s,&index);
  if(sample.selected>=0)trace::Observe_Formation(sample.queue,"lookup",sample.selected,trace::Id(s));
  std::fprintf(stderr,"Fork ion direct lookup: frame=%u actor=%u parent=%u owners=%u entries=%u selected=%d source=%s gate=%s resolved=%u index=%d\n",
      trace::frame,trace::Id(s),sample.parent,sample.owners,sample.entries,sample.selected,
      sample.source,sample.gate,trace::Id(resolved),I32(index));
 }else resolved=Find_Attached_Target_BQ(s,&index);
 const bool attached=resolved==target&&index!=~U32(0);
 if(attached){
  if(trace::order_probe)trace::order_probe->point=static_cast<I32>(index);
  Get_Attachment_Position_BU(target,chosen,static_cast<I32>(index));
 }else{auto* type=t->Type;if(type->BoneCount){
  I32 n=foundation::random_integer(engine::simulation::Random_State_Field<U32>(),0,type->BoneCount-1);
  if(trace::order_probe){
   trace::order_probe->count=type->BoneCount;
   trace::order_probe->choice=n;
  }
  I32 bone=type->Bones[n];float position[4]; ::gameobject::Position_With_Type_Offset<float*, float*>(target,position);if(t->Model&&game::Get_Hierarchy_Model(t->Model)){float boneMatrix[12];if(alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(t->Model),bone,boneMatrix)){selectedBone=bone;chosen[0]=boneMatrix[3];chosen[1]=boneMatrix[7];chosen[2]=boneMatrix[11];}else  ::gameobject::Position_With_Type_Offset<float*, float*>(target,chosen);}else std::memcpy(chosen,position,12);}else  ::gameobject::Position_With_Type_Offset<float*, float*>(target,chosen);}
 float sampled[3]{},intercept[3]{};
 if(trace::hardpoints) std::memcpy(sampled,chosen,sizeof sampled);
 std::memcpy(destination,chosen,12);float from[3];std::memcpy(from,origin,12);float to[3];std::memcpy(to,chosen,12);float speed=collision::Collision_Type_Speed(settings,nullptr);float* solved=Solve_Curved_Motion_Intercept_RT(object,chosen,target,to,from,speed);std::memcpy(destination,solved,12);
 if(trace::hardpoints) std::memcpy(intercept,destination,sizeof intercept);
 std::memcpy(to,origin,12);std::memcpy(from,destination,12);Randomize_Target_Position_WD(chosen,object,to,from,category,config->Category);correction[2]=destination[2]-chosen[2];correction[1]=destination[1]-chosen[1];correction[0]=destination[0]-chosen[0];U32 cat=config->Category;if(cat<8&&(0xd9u&(1u<<cat)))std::memcpy(destination,chosen,12);
 if(trace::hardpoints)
     std::fprintf(stderr,"Fork ion direct solution: frame=%u actor=%u target=%u category=%u point=%d bone=%d speed=%.9g chosen=%.9g,%.9g,%.9g intercept=%.9g,%.9g,%.9g scatter=%.9g,%.9g,%.9g final=%.9g,%.9g,%.9g\n",
         trace::frame,trace::Id(object),trace::Id(target),unsigned(cat),attached?I32(index):-1,selectedBone,speed,
         sampled[0],sampled[1],sampled[2],intercept[0],intercept[1],intercept[2],chosen[0],chosen[1],chosen[2],
         destination[0],destination[1],destination[2]);
 }
 float squared=destination[1]*destination[1]+destination[0]*destination[0]+destination[2]*destination[2];if(squared==0||!Within_Firing_Arc_PI(object,matrix,destination)){std::memset(rotation,0,12);return false;}float result[4];Direction_To_Euler_BV(result,origin,destination);std::memcpy(rotation,result,12);return true;
}
REIMPL_REPLACE(0x14054a270,leaf::Calculate_Target_Aim_WM);
}

#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
namespace {
struct Build_State_WM {void* Vtable;U32 Base8,Basec,Base10,Base14;U64 Base18,Base20;std::uint8_t Base28;std::uint8_t Gap29[3];U32 Base2c;U64 Membership30[2],Membership40[2],Membership50[2];U64 Unknown60;U64 Ref68,Ref70;U32 Value78;std::uint8_t Flag7c;std::uint8_t Gap7d[3];U64 Ref80;void* Record88;U32 Value90;U32 Gap94;U64 Ref98,Refa0;std::uint8_t Flaga8;std::uint8_t Gapa9[7];void* Luab0;void* Luab8;void* Tasksc0;void* Identityc8;std::uint8_t Flagd0;std::uint8_t Gapd1[3];U32 Valued4;std::uint8_t Flagd8,Flagd9,Flagda,Gapdb;U32 Valuedc,Valuee0;};
struct Refcount_Object_WM {std::uint8_t Base[0x10];void* ReferenceVtable;};CHECK_WM(Refcount_Object_WM,ReferenceVtable,0x10);
}
namespace leaf {
U32 Load_Build_State_WM(void* self,void* input){auto* s=static_cast<Build_State_WM*>(self);auto* r=static_cast<ChunkReaderClass*>(input);std::uint8_t ok=1;auto read=[&](void* p,I32 size){return static_cast<std::uint8_t>(r->ChunkReaderClass::Read(p,size,nullptr));};auto ref=[&](U64& value){ok&=read(&value,8);if(value)foundation::enqueue_reference_fixup(reinterpret_cast<U64>(&value),value,0,0);};auto identity=[&](void* live){U64 saved=0;ok&=read(&saved,8);foundation::register_saved_identity(saved,self?reinterpret_cast<U64>(live):0);};
 while(r->ChunkReaderClass::Open_Chunk()){switch(r->ChunkReaderClass::Cur_Chunk_Id()){
 case 0:while(r->ChunkReaderClass::Open_Micro_Chunk()){switch(r->ChunkReaderClass::Cur_Micro_Chunk_Id()){
 case 1:ref(s->Ref68);break;case 2:ref(s->Ref70);break;case 3:read(&s->Value78,4);break;case 4:read(&s->Flag7c,1);break;case 5:ref(s->Ref80);break;
 case 6:{I32 id=-1;ok&=read(&id,4);s->Record88=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<U32>(id)):nullptr;break;}
 case 7:ref(s->Ref98);break;case 8:ref(s->Refa0);break;case 9:read(&s->Flaga8,1);break;case 13:identity(s->Membership40);break;case 14:identity(s->Membership50);break;case 15:case 17:identity(self);break;case 16:identity(s->Membership30);break;
 case 21:read(&s->Value90,4);break;case 22:read(&s->Flagd0,1);break;case 24:read(&s->Valued4,4);break;case 25:read(&s->Flagd8,1);break;case 26:read(&s->Flagd9,1);break;case 27:read(&s->Flagda,1);break;case 28:read(&s->Valuedc,4);break;case 29:read(&s->Valuee0,4);break;case 30:read(&engine::ai::Build_Task_Production_Id(),4);break;default:break;}r->ChunkReaderClass::Close_Micro_Chunk();}break;
 case 10:ok&=Load_Lua_Value_VO(r,&s->Luab0,nullptr);break;case 11:ok&=Load_Lua_Value_VO(r,&s->Luab8,nullptr);break;case 12:ok&=static_cast<std::uint8_t>(Load_Build_Task_List_TJ(r,&s->Tasksc0));break;
 case 18:while(r->ChunkReaderClass::Open_Chunk()){if(r->ChunkReaderClass::Cur_Chunk_Id()==0){while(r->ChunkReaderClass::Open_Micro_Chunk()){switch(r->ChunkReaderClass::Cur_Micro_Chunk_Id()){case 1:read(&s->Base8,4);break;case 2:read(&s->Basec,4);break;case 3:read(&s->Base10,4);break;case 4:read(&s->Base14,4);break;case 5:read(&s->Base18,8);break;case 6:read(&s->Base20,8);break;case 7:read(&s->Base28,1);break;case 8:read(&s->Base2c,4);break;default:break;}r->ChunkReaderClass::Close_Micro_Chunk();}}r->ChunkReaderClass::Close_Chunk();}ok&=1;break;
 case 23:{void* item=new engine::production::Planet_Build_Task;void* old=s->Identityc8;if(old!=item){
 // signature from call site 0x1406497b9: RCX reference subobject only; slot 1 release.
 if(old){auto* member=&static_cast<Refcount_Object_WM*>(old)->ReferenceVtable;Slot_WM<void(*)(void*)>(member,1)(member);}s->Identityc8=item;if(item){
 // signature from call site 0x1406497d3: RCX reference subobject only; slot 0 retain.
 auto* member=&static_cast<Refcount_Object_WM*>(item)->ReferenceVtable;Slot_WM<void(*)(void*)>(member,0)(member);old=s->Identityc8;}else old=nullptr;}ok&=static_cast<std::uint8_t>(Load_Identity_State_MY(old,r));break;}
 default:break;}r->ChunkReaderClass::Close_Chunk();}return ok;
}
REIMPL_REPLACE(0x1406492f0,leaf::Load_Build_State_WM);
}

CHECK_WM(Build_State_WM,Base8,0x8);CHECK_WM(Build_State_WM,Basec,0xc);CHECK_WM(Build_State_WM,Base10,0x10);CHECK_WM(Build_State_WM,Base14,0x14);CHECK_WM(Build_State_WM,Base18,0x18);CHECK_WM(Build_State_WM,Base20,0x20);CHECK_WM(Build_State_WM,Base28,0x28);CHECK_WM(Build_State_WM,Base2c,0x2c);CHECK_WM(Build_State_WM,Membership30,0x30);CHECK_WM(Build_State_WM,Membership40,0x40);CHECK_WM(Build_State_WM,Membership50,0x50);CHECK_WM(Build_State_WM,Ref68,0x68);CHECK_WM(Build_State_WM,Ref70,0x70);CHECK_WM(Build_State_WM,Value78,0x78);CHECK_WM(Build_State_WM,Flag7c,0x7c);CHECK_WM(Build_State_WM,Ref80,0x80);CHECK_WM(Build_State_WM,Record88,0x88);CHECK_WM(Build_State_WM,Value90,0x90);CHECK_WM(Build_State_WM,Ref98,0x98);CHECK_WM(Build_State_WM,Refa0,0xa0);CHECK_WM(Build_State_WM,Flaga8,0xa8);CHECK_WM(Build_State_WM,Luab0,0xb0);CHECK_WM(Build_State_WM,Luab8,0xb8);CHECK_WM(Build_State_WM,Tasksc0,0xc0);CHECK_WM(Build_State_WM,Identityc8,0xc8);CHECK_WM(Build_State_WM,Flagd0,0xd0);CHECK_WM(Build_State_WM,Valued4,0xd4);CHECK_WM(Build_State_WM,Flagd8,0xd8);CHECK_WM(Build_State_WM,Flagd9,0xd9);CHECK_WM(Build_State_WM,Flagda,0xda);CHECK_WM(Build_State_WM,Valuedc,0xdc);CHECK_WM(Build_State_WM,Valuee0,0xe0);

#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
namespace {
struct Button_Style_WM {std::uint8_t Base[0x3e2];std::uint8_t Flag3e2,Flag3e3,Gap3e4;std::int8_t Flag3e5;};CHECK_WM(Button_Style_WM,Flag3e2,0x3e2);CHECK_WM(Button_Style_WM,Flag3e3,0x3e3);CHECK_WM(Button_Style_WM,Flag3e5,0x3e5);
struct Text_Button_WM {std::uint8_t Base[0x80];Button_Style_WM* Style;void* Parent;std::uint8_t Gap90[0x30];std::uint8_t Flags;std::uint8_t Gapc1[0x87];std::uint8_t Component148[0x128];std::uint8_t Flag270;std::uint8_t Gap271[0x13];std::uint8_t Flag284;std::uint8_t Gap285[0x4b];std::uint8_t Component2d0[0x320];U32 State;std::uint8_t Gap5f4[0xc];Text_Button_WM* Overlay;std::uint8_t Gap608[0x60];U64 Field668,Field670;U32 Fields678[0xf];std::uint8_t Flag6b4;std::uint8_t Gap6b5[0xf3];U64 Field7a8;U32 Field7b0,Field7b4,Field7b8;std::uint8_t Gap7bc[8];std::uint8_t Flag7c4;std::uint8_t Gap7c5[0x13];I32 Count;std::uint8_t Gap7dc[2];std::uint8_t HasOverlay;};
}
namespace leaf {
void Set_Button_Overlay_WM(void* self,std::uint8_t enable){auto* s=static_cast<Text_Button_WM*>(self);std::uint8_t flags=s->Flags;std::uint8_t requested=s->State==4?0:enable;std::uint8_t active=0;if(!(flags&2)){bool parent=s->Parent&&leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(s->Parent));if(!parent)active=requested;s->Flags=static_cast<std::uint8_t>((flags&0xf7)|(active<<3));}else s->Flags=flags&0xf7;
 if(!active){if(s->State==5)s->State=1;s->HasOverlay=0;if(s->Overlay){Delete_Text_Button_VL(s->Overlay,1);s->Overlay=nullptr;}return;}
 s->State=5;s->Flag7c4=0;auto* style=s->Style;if(!style||!(style->Flag3e2&8)||style->Flag3e5>=0||(s->Count<2&&!(style->Flag3e3&8))){s->HasOverlay=0;return;}
 void* storage=game_stl::Game_New(0x7e8);auto* overlay=storage?static_cast<Text_Button_WM*>(Construct_Text_Button_WB(storage,nullptr)):nullptr;s->Overlay=overlay;overlay->Style=s->Style;Copy_Component_Style_OQ(s->Overlay->Component2d0,s->Component2d0);Copy_Component_Style_OQ(s->Overlay->Component148,s->Component148);s->Overlay->Flag284^=(s->Flag284^s->Overlay->Flag284)&1;s->Overlay->Flag270^=(s->Flag270^s->Overlay->Flag270)&1;s->Overlay->Count=static_cast<I32>(static_cast<U32>(s->Count)-1);s->Overlay->Field7b4=s->Field7b4;s->Overlay->Field7b8=s->Field7b8;s->Overlay->Field7a8=s->Field7a8;overlay=s->Overlay;overlay->Field668=s->Field668;overlay->Field670=s->Field670;std::memcpy(overlay->Fields678,s->Fields678,sizeof(s->Fields678));overlay->Flag6b4=s->Flag6b4;s->Overlay->Field670=0;
 if(s->Style&&(s->Style->Flag3e3&8)){s->Overlay->Flag270&=0xfe;s->HasOverlay=1;return;}
 wchar_t text[4]={L' ',0,0,0};if(s->Overlay->Count>1)Format_Wide_Counted_IY(text,4,L"x%d",s->Overlay->Count);game_stl::WString name;name.Pointer=nullptr;name.Size=0;name.Capacity=7;Assign_Wide_Text_TC(&name,text,std::wcslen(text));
 // signature from call site 0x140352c09: RCX overlay, EDX source field +0x7b0; return ignored.
 Slot_WM<void(*)(void*,U32)>(s->Overlay,0x160/8)(s->Overlay,s->Field7b0);
 // signature from call site 0x140352c24: RCX overlay, RDX local wide string, R8B=1, R9D=0.
 Slot_WM<void(*)(void*,void*,std::uint8_t,U32)>(s->Overlay,0x148/8)(s->Overlay,&name,1,0);game_stl::Tidy(&name);s->HasOverlay=1;
}
REIMPL_REPLACE(0x140352880,leaf::Set_Button_Overlay_WM);
}

CHECK_WM(Text_Button_WM,Style,0x80);CHECK_WM(Text_Button_WM,Parent,0x88);CHECK_WM(Text_Button_WM,Flags,0xc0);CHECK_WM(Text_Button_WM,Component148,0x148);CHECK_WM(Text_Button_WM,Flag270,0x270);CHECK_WM(Text_Button_WM,Flag284,0x284);CHECK_WM(Text_Button_WM,Component2d0,0x2d0);CHECK_WM(Text_Button_WM,State,0x5f0);CHECK_WM(Text_Button_WM,Overlay,0x600);CHECK_WM(Text_Button_WM,Field668,0x668);CHECK_WM(Text_Button_WM,Field670,0x670);CHECK_WM(Text_Button_WM,Fields678,0x678);CHECK_WM(Text_Button_WM,Flag6b4,0x6b4);CHECK_WM(Text_Button_WM,Field7a8,0x7a8);CHECK_WM(Text_Button_WM,Field7b0,0x7b0);CHECK_WM(Text_Button_WM,Field7b4,0x7b4);CHECK_WM(Text_Button_WM,Field7b8,0x7b8);CHECK_WM(Text_Button_WM,Flag7c4,0x7c4);CHECK_WM(Text_Button_WM,Count,0x7d8);CHECK_WM(Text_Button_WM,HasOverlay,0x7de);

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/behaviors/simple_j/planetary_behavior.hpp"
#include "game/gameobject/go_b/go_b.hpp"
namespace {
struct Planet_Members_WM {std::uint8_t Base[0xc8];void** Members;I32 Count;};CHECK_WM(Planet_Members_WM,Members,0xc8);CHECK_WM(Planet_Members_WM,Count,0xd0);
struct Ownership_Object_WM {std::uint8_t Base[0x58];I32 Owner;std::uint8_t Gap5c[0x1c];float Position[3];std::uint8_t Gap84[0x34];Planet_Members_WM* Planet;void* Configuration;std::uint8_t Gapc8[0x1d0];void* Type;std::uint8_t Gap2a0[0x96];std::int8_t Status;};CHECK_WM(Ownership_Object_WM,Owner,0x58);CHECK_WM(Ownership_Object_WM,Position,0x78);CHECK_WM(Ownership_Object_WM,Planet,0xb8);CHECK_WM(Ownership_Object_WM,Configuration,0xc0);CHECK_WM(Ownership_Object_WM,Type,0x298);CHECK_WM(Ownership_Object_WM,Status,0x336);
struct Ownership_Config_WM {std::uint8_t Base[0x78];float Radius;};CHECK_WM(Ownership_Config_WM,Radius,0x78);
struct Transfer_Type_WM {std::uint8_t Base[0x1a00];float Radius;};CHECK_WM(Transfer_Type_WM,Radius,0x1a00);
void Free_Dynamic_WM(DynamicVectorClass<void*>& v){engine::modes::Install_Vector_Table(&v,engine::modes::Vector_Kind::Object_Pointers);if(v.Vector){if(v.IsAllocated){using Heap=void*(*)();using Free=int(*)(void*,U32,void*);void* heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v.Vector);}else game_stl::Game_Delete(v.Vector,0);}}
void Propagate_Owner_WM(void* object,Ownership_Object_WM* source){auto owner=[&](){return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),source->Owner);};leaf::Notify_Owner_Visibility_VR(object,owner());auto* members=static_cast<Ownership_Object_WM*>(object)->Planet;for(I32 i=0;i<members->Count;++i)if(members->Members[i])leaf::Notify_Owner_Visibility_VR(members->Members[i],owner());}
}
namespace leaf {
void Transfer_Planet_Ownership_WM(void*,void* source,void* object){auto* s=static_cast<Ownership_Object_WM*>(source);auto* target=static_cast<Ownership_Object_WM*>(object);auto* members=target->Planet;
 // signature from call site 0x14043498b: RCX target, EDX=3; full RAX behavior pointer.
 auto* behavior=static_cast<PlanetaryBehaviorClass*>(Slot_WM<void*(*)(void*,U32)>(object,2)(object,3));auto* config=static_cast<Ownership_Config_WM*>(s->Configuration);DynamicVectorClass<void*> contained{};engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);contained.IsAllocated=-1;Append_Contained_Objects_CF(source,&contained,1);
 if(!(config->Radius>0)){for(I32 i=0;i<contained.ActiveCount;++i)behavior->PlanetaryBehaviorClass::Detach_Listed_Sender(contained.Vector[i]);Notify_Owner_Visibility_VR(object,collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner));for(I32 i=0;i<members->Count;++i)if(members->Members[i])Notify_Owner_Visibility_VR(members->Members[i],collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner));}
 else{float position[4];std::memcpy(position,target->Position,12);auto* mode=static_cast<Mode_Registry_WM*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));auto* nearby=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(mode->Registry,3,-1,-1,position,config->Radius,0x7fffffff,-1));for(I32 i=0;i<contained.ActiveCount;++i){auto* sender=static_cast<Ownership_Object_WM*>(contained.Vector[i]);if(sender->Status!=-1)continue;float radius=static_cast<Transfer_Type_WM*>(sender->Type)->Radius;if(radius==0)behavior->PlanetaryBehaviorClass::Detach_Listed_Sender(sender);else{double squared=static_cast<double>(radius)*static_cast<double>(radius);for(I32 j=0;j<nearby->ActiveCount;++j){std::memcpy(position,target->Position,12);if(gameobject::Get_Squared_Distance_To_Point(static_cast<GameObjectClass*>(nearby->Vector[j]),position)<squared){void* receiver=nearby->Vector[j];
 // signature from call site 0x140434b1e: RCX nearby object, EDX=3; full RAX behavior pointer.
 auto* other=static_cast<PlanetaryBehaviorClass*>(Slot_WM<void*(*)(void*,U32)>(receiver,2)(receiver,3));other->PlanetaryBehaviorClass::Detach_Listed_Sender(contained.Vector[i]);}}}}
 for(I32 i=0;i<nearby->ActiveCount;++i)Propagate_Owner_WM(nearby->Vector[i],s);}
 Free_Dynamic_WM(contained);
}
REIMPL_REPLACE(0x140434940,leaf::Transfer_Planet_Ownership_WM);
}

#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include <intrin.h>
namespace {
struct Economy_Settings_WM {std::uint8_t Base[0x108];std::uint8_t Disabled;std::uint8_t Gap109[0x2a3];float Multiplier;};CHECK_WM(Economy_Settings_WM,Disabled,0x108);CHECK_WM(Economy_Settings_WM,Multiplier,0x3ac);
struct Economy_Owner_WM {std::uint8_t Base[0x4c];I32 Id;std::uint8_t Gap50[0x18];Economy_Settings_WM* Settings;};CHECK_WM(Economy_Owner_WM,Id,0x4c);CHECK_WM(Economy_Owner_WM,Settings,0x68);
struct Economy_Evaluator_WM {std::uint8_t Base[0x98];Economy_Owner_WM* Owner;};CHECK_WM(Economy_Evaluator_WM,Owner,0x98);
struct Economy_Input_WM {std::uint8_t Base[0x58];void* Context;};CHECK_WM(Economy_Input_WM,Context,0x58);
struct Economy_Context_WM {std::uint8_t Base[0x40];void* Evaluators;std::uint8_t Gap48[8];Economy_Owner_WM* Owner;};CHECK_WM(Economy_Context_WM,Evaluators,0x40);CHECK_WM(Economy_Context_WM,Owner,0x50);
struct Economy_Object_WM {std::uint8_t Base[0x58];I32 Owner;std::uint8_t Gap5c[0x254];Ownership_Object_WM* Parent;};CHECK_WM(Economy_Object_WM,Owner,0x58);CHECK_WM(Economy_Object_WM,Parent,0x2b0);
struct Economy_Type_WM {std::uint8_t Base[0x798];float Factor;};CHECK_WM(Economy_Type_WM,Factor,0x798);
struct Economy_Bindings_WM {std::uint8_t Base[0x58];void* Context;U32* First;U32* Last;U64 Zero;};CHECK_WM(Economy_Bindings_WM,Context,0x58);CHECK_WM(Economy_Bindings_WM,First,0x60);CHECK_WM(Economy_Bindings_WM,Last,0x68);CHECK_WM(Economy_Bindings_WM,Zero,0x70);
struct Thread_Epoch_WM {std::uint8_t Base[0xd4];I32 Epoch;};CHECK_WM(Thread_Epoch_WM,Epoch,0xd4);
}
namespace leaf {
bool Evaluate_Economy_Production_WM(void* self,void* input,double* output){auto* s=static_cast<Economy_Evaluator_WM*>(self);if(s->Owner->Settings->Disabled){*output=0;return true;}auto* in=static_cast<Economy_Input_WM*>(input);auto* context=static_cast<Economy_Context_WM*>(in->Context);auto* owner=context->Owner;*output=0;
 if(s->Owner==owner){float position[3]={0,0,0};auto* mode=static_cast<Mode_Registry_WM*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));auto* objects=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(mode->Registry,4,s->Owner->Id,-1,position,0,0x7fffffff,-1));for(I32 i=0;i<objects->ActiveCount;++i){auto* object=static_cast<Economy_Object_WM*>(objects->Vector[i]);if(object->Parent&&object->Parent->Status!=-1)continue;DynamicVectorClass<void*> contained{};engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);Append_Contained_Objects_CF(object,&contained,1);for(I32 j=0;j<contained.ActiveCount;++j){if(!contained.Vector[j])continue;auto* type=static_cast<Economy_Type_WM*>(GameObject_Get_Effective_Type_OV(contained.Vector[j]));if(!type)continue;auto findOwner=[&](){return static_cast<Economy_Owner_WM*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));};auto* player=findOwner();if(!player||!player->Settings)continue;player=findOwner();auto* settings=player?player->Settings:nullptr;double factor=static_cast<double>(type->Factor*settings->Multiplier);if(factor!=0&&Slot2_Child_Or_Scaled_890(type,nullptr)!=0){float cost=static_cast<float>(static_cast<I32>(Get_Type_Cost_VS(type,nullptr)));float time=Slot2_Child_Or_Scaled_890(type,nullptr);float rate=(cost/time)/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());*output+=static_cast<double>(rate)*factor;}}Free_Dynamic_WM(contained);}return true;}
 // signature from call site 0x140669735: RCX evaluator source only, full RAX vector pointer.
 auto* evaluators=Slot_WM<game_stl::Vector<void*>*(*)(void*)>(context->Evaluators,8)(context->Evaluators);auto* selectors=&engine::ai::Perception_Selector(0x140b39e90);if(selectors->Last-selectors->First)selectors->Last=selectors->First;auto append=[&](const U32* value){if(selectors->Last!=selectors->End)*selectors->Last++=*value;else Insert_Dword_Reallocate_TA(selectors,selectors->Last,value);};append(engine::ai::Perception_Token_Field<U32,0x140a43c7c>());append(engine::ai::Perception_Token_Field<U32,0x140a43d58>());
 for(U32 i=0;i<static_cast<U64>(evaluators->Last-evaluators->First);++i){double value=0;Economy_Bindings_WM bindings;Construct_Perception_Bindings_QF(&bindings);bindings.Context=in->Context;bindings.First=selectors->First;bindings.Last=selectors->Last;bindings.Zero=0;void* receiver=evaluators->First[i];
 // signature from call site 0x14066985b: RCX vector element only; full RAX evaluator pointer.
 void* evaluator=Slot_WM<void*(*)(void*)>(receiver,5)(receiver);
 // signature from call site 0x14066986d: RCX evaluator, RDX full bindings local, R8 double output; R9 vtable scratch.
 bool ok=Slot_WM<bool(*)(void*,void*,double*)>(evaluator,1)(evaluator,&bindings,&value);if(!ok){Destroy_Perception_Bindings_VT(&bindings);return false;}*output+=value;Destroy_Perception_Bindings_VT(&bindings);}return true;
}
REIMPL_REPLACE(0x140669420,leaf::Evaluate_Economy_Production_WM);
}

#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
namespace {
struct Forecast_Type_WM {std::uint8_t Base[0xa4];std::uint8_t Special;std::uint8_t Gapa5[0x1637];U32 Movement;};CHECK_WM(Forecast_Type_WM,Special,0xa4);CHECK_WM(Forecast_Type_WM,Movement,0x16dc);
struct Forecast_Object_WM {std::uint8_t Base[0x50];U32 Id;std::uint8_t Gap54[4];I32 Owner;std::uint8_t Gap5c[0x1c];float Position[3];float Angle[3];std::uint8_t Gap90[0x18];void* Motion;std::uint8_t Gapb0[0x60];void* Link;std::uint8_t Gap118[0x180];Forecast_Type_WM* Type;std::uint8_t Gap2a0[0x93];std::int8_t Status333;std::uint8_t Gap334[0x14];std::int8_t Status348;};
CHECK_WM(Forecast_Object_WM,Id,0x50);CHECK_WM(Forecast_Object_WM,Owner,0x58);CHECK_WM(Forecast_Object_WM,Position,0x78);CHECK_WM(Forecast_Object_WM,Angle,0x84);CHECK_WM(Forecast_Object_WM,Motion,0xa8);CHECK_WM(Forecast_Object_WM,Link,0x110);CHECK_WM(Forecast_Object_WM,Type,0x298);CHECK_WM(Forecast_Object_WM,Status333,0x333);CHECK_WM(Forecast_Object_WM,Status348,0x348);
struct Forecast_WM {std::uint8_t Base[0x18];float Position[3];U32 Kind;Forecast_Object_WM* Object;void* Subobject;U32 Frame;};CHECK_WM(Forecast_WM,Position,0x18);CHECK_WM(Forecast_WM,Kind,0x24);CHECK_WM(Forecast_WM,Object,0x28);CHECK_WM(Forecast_WM,Frame,0x38);
struct Forecast_Destination_WM {float First[3],Second[3];std::uint8_t Gap18[0xc];U32 Kind;Forecast_Object_WM* Object;void* Subobject;};CHECK_WM(Forecast_Destination_WM,First,0);CHECK_WM(Forecast_Destination_WM,Second,0xc);CHECK_WM(Forecast_Destination_WM,Kind,0x24);CHECK_WM(Forecast_Destination_WM,Object,0x28);CHECK_WM(Forecast_Destination_WM,Subobject,0x30);
struct Forecast_Attachment_WM {std::uint8_t Base[0x18];I32 Index;};CHECK_WM(Forecast_Attachment_WM,Index,0x18);
struct Forecast_Motion_WM {std::uint8_t Base[0x48];I32 Kind;};CHECK_WM(Forecast_Motion_WM,Kind,0x48);
float Clamp_Forecast_WM(float v,float low,float high){return low>v?low:(high<v?high:v);}
}
namespace leaf {
float* Forecast_Target_Position_WM(void* self,float* output,void* source){auto* s=static_cast<Forecast_WM*>(self);auto* src=static_cast<Forecast_Object_WM*>(source);auto mode=[](){return *engine::modes::Manager_Field<void*,0x38>();};void* manager=mode();
 // signature from call site 0x140583979: RCX mode, entry RDX output and R8 source are untouched; EAX mode result.
 I32 kind=Slot_WM<I32(*)(void*,float*,void*)>(manager,0xe0/8)(manager,output,source);
 auto fallback=[&](void* object){Clamp_Position_To_Mode_PT(self,output,object);return output;};auto zero=[&](){std::memset(output,0,12);return output;};if(kind!=2||s->Kind==1||s->Kind==2||s->Kind==4)return fallback(source);if(s->Kind!=3||!s->Object)return zero();
 float sentinel=(0x1.bc16d6p+59f);if(source&&(s->Position[0]!=sentinel||s->Position[1]!=sentinel||s->Position[2]!=sentinel)){if(Check_Mode_Grid_Points_PC(mode(),src->Owner,s->Object,1)){std::memcpy(output,s->Position,12);return output;}if(leaf::Timeout_Check_Field_2BC_Entry(s->Object)&&!src->Type->Special){std::memcpy(output,src->Position,12);return output;}}
 if(s->Object->Status348!=-1){manager=mode();
 // signature from call site 0x140583a83: RCX mode only; full RAX service pointer.
 void* service=Slot_WM<void*(*)(void*)>(manager,0x228/8)(manager);if(service){void* tracked=gameobject::Locomotor_Formation(service,s->Object);if(tracked){if(!s->Object->Link)return zero();if(!Get_First_Node_Link(s->Object->Link))return fallback(source);auto* linked=static_cast<Forecast_Object_WM*>(Get_First_Node_Link(s->Object->Link));float radius=Get_Object_Scale_WI(linked->Type,linked)*2.0f;auto* dest=static_cast<Forecast_Destination_WM*>(foundation::First_Movement_Order(tracked));float point[4];
 switch(dest->Kind){case 1:std::memcpy(point,dest->First,12);break;case 2:point[1]=((dest->First[1]-dest->Second[1])/(dest->First[2]-dest->Second[2]))*(0.0f-dest->Second[2])+dest->Second[1];point[0]=((dest->First[0]-dest->Second[0])/(dest->First[2]-dest->Second[2]))*(0.0f-dest->Second[2])+dest->Second[0];point[2]=0;break;
 case 3:if(dest->Object){if(dest->Subobject)Get_Attachment_Position_BU(dest->Object,point,static_cast<Forecast_Attachment_WM*>(dest->Subobject)->Index);else{if(mode()){manager=mode();
 // signature from call site 0x140583b4e: RCX mode only; return ignored.
 Slot_WM<void(*)(void*)>(manager,0xe0/8)(manager);}std::memcpy(point,dest->Object->Position,12);}break;}[[fallthrough]];default:std::memset(point,0,12);break;}
 float bounds[8];manager=mode();
 // signature from call site 0x140583c1c: RCX mode, RDX 24-byte bounds local; return ignored.
 Slot_WM<void(*)(void*,float*)>(manager,0x208/8)(manager,bounds);point[0]=Clamp_Forecast_WM(point[0],bounds[0]-bounds[3],bounds[0]+bounds[3]);point[1]=Clamp_Forecast_WM(point[1],bounds[1]-bounds[4],bounds[1]+bounds[4]);point[2]=Clamp_Forecast_WM(point[2],-5000,5000);float x=point[0]-s->Object->Position[0],y=point[1]-s->Object->Position[1],z=point[2]-s->Object->Position[2];float distance=std::sqrt((x*x+y*y)+z*z);if(radius>distance)return fallback(source);
 }}}
 float angle=(((0x1.921fb6p+1f)*2.0f)/ (360.0f))*s->Object->Angle[2];U32 bits;std::memcpy(&bits,&angle,4);float sine=(bits&0x7f800000)>0x1d000000?foundation::Sine(angle):angle;float cosine=(bits&0x7f800000)>0x1d000000?foundation::Cosine(angle):1.0f;U32 frame=*engine::simulation::Synchronizer_Field<U32,0x0>();U32 future=frame<=s->Frame?s->Frame:frame;U32 delta=future-frame;
 if(s->Object->Motion){auto* motion=static_cast<Forecast_Motion_WM*>(collision::Collision_Last_Ticket(s->Object->Motion));if(motion&&motion->Kind==6){float distance=static_cast<float>(delta)* *engine::config::Game_Constants_Field<float,0x1554>();output[1]=sine*distance+s->Object->Position[1];output[2]=distance*0.0f+s->Object->Position[2];output[0]=cosine*distance+s->Object->Position[0];return output;}}
 if(!s->Object->Type)return fallback(nullptr);U32 movement=s->Object->Type->Movement;if((movement&0xffffffe7)||movement==0x18){manager=mode();
 // signature from call site 0x140583dfd: RCX mode only, full RAX service pointer.
 void* service=Slot_WM<void*(*)(void*)>(manager,0x238/8)(manager);if(service){float position[4];std::memcpy(position,s->Object->Position,12);leaf::Find_Triple_By_Id_KA_Entry(service,s->Object->Id,std::bit_cast<I32>(future),position);std::memcpy(output,position,12);return output;}}
 float speed=0;if(s->Object->Status333!=-1){
 // signature from call site 0x140583e79: RCX object, EDX=1; full RAX behavior pointer.
 void* behavior=Slot_WM<void*(*)(void*,U32)>(s->Object,2)(s->Object,1);if(!behavior)return zero();
 // signature from call site 0x140583e8b: RCX behavior only; RDX vtable scratch, AL predicate.
 if(Slot_WM<bool(*)(void*)>(behavior,0x1a8/8)(behavior)){void* effective=GameObject_Get_Effective_Type_OV(s->Object);speed=collision::Collision_Type_Speed(effective,s->Object);}}
 float distance=static_cast<float>(delta)*speed;float x=distance*cosine,y=distance*sine,z=distance*0.0f;float position[4];float* p=Clamp_Position_To_Mode_PT(s,position,source);output[0]=x+p[0];output[1]=y+p[1];output[2]=z+p[2];return output;
}
REIMPL_REPLACE(0x140583930,leaf::Forecast_Target_Position_WM);
}

namespace engine::ai {
bool Galactic_Player_Callback_669f00(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Global_Selector_WM(p,in,const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_669420(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Economy_Production_WM(p,in,const_cast<double*>(out)))!=0;}
}
