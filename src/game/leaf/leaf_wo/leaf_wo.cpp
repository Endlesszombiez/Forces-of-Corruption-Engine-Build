#include "game/foundation/modifier_functors.hpp"
#include "game/ui/campaign_score.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/application/content_title.hpp"
#include "game/ui/component_text.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/players/control_source_query.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/notifications.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/render/weather.hpp"
#include "game/lua/script/game_commands.hpp"
#include "game/ui/component_text.hpp"
#include "game/text/font_manager.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/text/text_crawl.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/lua/script/discrete_distribution.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/text/font_manager.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/cull_tree.hpp"
#include "game/xml/document.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/io/file_class.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include <xmmintrin.h>
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
using game_stl::String;
using game_stl::WString;
using Pointer_Vector_WO = game_stl::Vector<void*>;
// All indirect signatures below are taken from the named call instruction.
template<class Fn> Fn Slot_WO(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
void Assign_WO(String* out,const char* text,std::uint64_t length) {
    leaf::Assign_String_TA(out,text,length);
}
void Append_WO(String* out,const char* text,std::uint64_t length) {
    reimpl::original<void* (*)(void*,const char*,std::uint64_t)>(0x14005d900)(out,text,length);
}
void Push_WO(Pointer_Vector_WO* vector,void* const* value) {
    if (vector->Last == vector->End) leaf::Insert_Qword_Vector_TB(vector,vector->Last,reinterpret_cast<const std::uint64_t*>(value));
    else { *vector->Last=*value; ++vector->Last; }
}
void Free_Vector_WO(Pointer_Vector_WO* vector) {
    if(vector->First) game_stl::Free_Storage(vector);
}
// XML cursor/parser: constructor stores at +0,+8,+10,+20,+28,+30;
// allocation is 0x58 bytes in the database loaders.
struct Xml_Parser_WO {
    void* Node;
    void* Document;
    String Filename;
    void* Buffer;
    std::uint8_t Unknown38[0x20];
};
static_assert(offsetof(Xml_Parser_WO,Node)==0);
static_assert(offsetof(Xml_Parser_WO,Document)==8);
static_assert(offsetof(Xml_Parser_WO,Filename)==0x10);
static_assert(offsetof(Xml_Parser_WO,Buffer)==0x30);
static_assert(sizeof(Xml_Parser_WO)==0x58);
void Init_Xml_WO(Xml_Parser_WO* xml) {
    xml->Node=nullptr; xml->Document=nullptr; xml->Filename.Pointer=nullptr;
    xml->Filename.Size=0; xml->Filename.Capacity=15; xml->Buffer=nullptr;
}
void Destroy_Xml_WO(Xml_Parser_WO* xml) {
    if(xml->Document) leaf::Delete_XML_Node_VN(xml->Document,1);
    if(xml->Buffer) game_stl::Game_Delete(xml->Buffer,0);
    game_stl::Tidy(&xml->Filename);
}
std::int32_t Enter_Xml_WO(void* xml) {
    return static_cast<std::int32_t>(leaf::Xml_Cursor_Enter_First_Child_KS_Entry(xml));
}
std::int32_t Exit_Xml_WO(void* xml) {
    return static_cast<std::int32_t>(leaf::Xml_Cursor_Exit_To_Parent_KS_Entry(xml));
}
std::int32_t Next_Xml_WO(void* xml) {
    return static_cast<std::int32_t>(leaf::Xml_Cursor_Next_Sibling(xml));
}
void Uppercase_Short_WO(String* text) {
    if(text->Size<0x400) {
        char buffer[0x400]; std::strcpy(buffer,text->c_str());
        foundation::Uppercase(buffer);
        Assign_WO(text,buffer,std::strlen(buffer));
    }
}
// LuaUserVar derived object and LuaMemberFunctionWrapper<T>: ctor/store evidence
// 0x1406a36a0 and 0x1406a9d40. RTTI identifies both concrete instantiations.
struct Lua_Object_WO {
    void* Vtable;
    std::uint8_t Base08[0x18];
    std::uint32_t Type;
    std::uint8_t Pad24[4];
    Pointer_Vector_WO Values;
};
struct Lua_Wrapper_WO {
    void* Vtable;
    std::uint8_t Base08[0x20];
    void* Function;
    void* Object;
    std::uint8_t Flag;
    std::uint8_t Pad39[7];
};
static_assert(offsetof(Lua_Object_WO,Vtable)==0);
static_assert(offsetof(Lua_Object_WO,Type)==0x20);
static_assert(offsetof(Lua_Object_WO,Values)==0x28);
static_assert(offsetof(Lua_Wrapper_WO,Vtable)==0);
static_assert(offsetof(Lua_Wrapper_WO,Function)==0x28);
static_assert(offsetof(Lua_Wrapper_WO,Object)==0x30);
static_assert(offsetof(Lua_Wrapper_WO,Flag)==0x38);
static_assert(sizeof(Lua_Wrapper_WO)==0x40);

}

namespace leaf {
bool Count_Eligible_Default_WO(void* self,void* request,double* output) {
    return Count_Eligible_Evaluations_WH(self,request,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dfc>());
}
REIMPL_REPLACE(0x14066aa70,leaf::Count_Eligible_Default_WO);
bool Evaluate_Inactive_Ability_WO(void* self,void* request,double* output) {
    return Evaluate_Ability_Ratio_WF(self,request,output,false);
}
REIMPL_REPLACE(0x14072d5b0,leaf::Evaluate_Inactive_Ability_WO);
std::uint8_t Evaluate_Default_Context_WO(void* self,void* request,double* output) {
    const auto selector=*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d08>();
    return Evaluate_Copied_Context_WE(self,request,selector,selector,output);
}
REIMPL_REPLACE(0x1406d95a0,leaf::Evaluate_Default_Context_WO);
// Movie completion callback at 0x1400942b0; this entry is called by 0x140096790.
bool Play_Startup_Movie_WO() {
    return Play_Movie_WI(engine::video::Field<void,0x140b306dd>(),engine::ui::Campaign_Score().Movie_B.c_str(),0,
        [] { Play_Credits_WQ(); },1,0);
}
REIMPL_REPLACE(0x1400942f0,leaf::Play_Startup_Movie_WO);
void* Construct_Distribution_WO(void* self) {
    return engine::lua::Construct_Distribution(self);
}
REIMPL_REPLACE(0x1406a36a0,leaf::Construct_Distribution_WO);
void* Allocate_Distribution_WO(std::uint32_t type) {
    return engine::lua::New_Distribution(type);
}
REIMPL_REPLACE(0x1406a3a50,leaf::Allocate_Distribution_WO);
void* Construct_SFX_Commands_WO(void* self) {
    return engine::lua::Construct_Game_Command(self,engine::lua::Game_Command::SFXManager);
}
REIMPL_REPLACE(0x1406a9d40,leaf::Construct_SFX_Commands_WO);
}
namespace {
// UI listbox fields read/written by 0x1401d1420.
struct Listbox_WO {
    std::uint8_t Pad00[0x98]; std::int32_t First_Row; std::int32_t Visible_Rows;
    std::uint8_t PadA0[0x21]; std::uint8_t Selection_Dirty; std::uint8_t PadC2[2];
    std::int32_t Selected_Row; std::uint8_t Enabled;
    std::uint8_t PadC9[0xcf]; std::int32_t Row_Count;
};
static_assert(offsetof(Listbox_WO,First_Row)==0x98);
static_assert(offsetof(Listbox_WO,Visible_Rows)==0x9c);
static_assert(offsetof(Listbox_WO,Selection_Dirty)==0xc1);
static_assert(offsetof(Listbox_WO,Selected_Row)==0xc4);
static_assert(offsetof(Listbox_WO,Enabled)==0xc8);
static_assert(offsetof(Listbox_WO,Row_Count)==0x198);
// Weather emitter record built by 0x1405dc810.
struct Weather_Emitter_WO {
    String Name; String Emitter_Name; std::uint8_t Randomize;
    std::uint8_t Pad41[7]; Pointer_Vector_WO Phases;
};
static_assert(offsetof(Weather_Emitter_WO,Name)==0);
static_assert(offsetof(Weather_Emitter_WO,Emitter_Name)==0x20);
static_assert(offsetof(Weather_Emitter_WO,Randomize)==0x40);
static_assert(offsetof(Weather_Emitter_WO,Phases)==0x48);
// Font configuration modified by 0x140049110.
struct Font_Config_WO {
    String Name; std::int32_t Height; std::uint8_t Pad24[4]; void* Font;
    std::uint8_t Pad30[0x18]; std::uint32_t Position[2]; std::uint32_t Extent[2];
    std::uint8_t Flag58; std::uint8_t Flag59; std::uint8_t Flag5A;
};
static_assert(offsetof(Font_Config_WO,Name)==0);
static_assert(offsetof(Font_Config_WO,Height)==0x20);
static_assert(offsetof(Font_Config_WO,Font)==0x28);
static_assert(offsetof(Font_Config_WO,Position)==0x48);
static_assert(offsetof(Font_Config_WO,Extent)==0x50);
static_assert(offsetof(Font_Config_WO,Flag58)==0x58);
static_assert(offsetof(Font_Config_WO,Flag59)==0x59);
static_assert(offsetof(Font_Config_WO,Flag5A)==0x5a);
// CollisionSystemClass RTTI 0x14087b868 (secondary SignalListener at +0x10).
struct Collision_System_WO {
    void* Vtable; std::uint8_t Pad08[8]; std::uint8_t Listener[0x28];
    std::uint8_t Map38[0x40]; std::uint8_t Map78[0x48]; Pointer_Vector_WO Values;
};
static_assert(offsetof(Collision_System_WO,Vtable)==0);
static_assert(offsetof(Collision_System_WO,Listener)==0x10);
static_assert(offsetof(Collision_System_WO,Map38)==0x38);
static_assert(offsetof(Collision_System_WO,Map78)==0x78);
static_assert(offsetof(Collision_System_WO,Values)==0xc0);
// Diagnostic visitor: owner+0x38 is the map consumed by 0x140721d90.
struct Diagnostic_Owner_WO { std::uint8_t Pad00[0x38]; std::uint8_t Map[0x48]; };
struct Diagnostic_Visitor_WO { void* Vtable; Diagnostic_Owner_WO* Owner; std::uint32_t Key; };
struct Diagnostic_Item_WO { std::uint8_t Pad00[0x20]; std::uint8_t Value[1]; };
static_assert(offsetof(Diagnostic_Owner_WO,Map)==0x38);
static_assert(offsetof(Diagnostic_Visitor_WO,Owner)==8);
static_assert(offsetof(Diagnostic_Visitor_WO,Key)==0x10);
static_assert(offsetof(Diagnostic_Item_WO,Value)==0x20);
// GameObjectType fields used by the hero/speed comparator.
struct Compare_Type_WO { std::uint8_t Pad00[0xf8]; String Name; std::uint8_t Pad118[0x1530]; std::uint64_t Categories; };
struct Compare_Object_WO { std::uint8_t Pad00[0x298]; Compare_Type_WO* Type; };
static_assert(offsetof(Compare_Type_WO,Name)==0xf8);
static_assert(offsetof(Compare_Type_WO,Categories)==0x1648);
static_assert(offsetof(Compare_Object_WO,Type)==0x298);
}
namespace leaf {
void Select_Listbox_Row_WO(void* self,std::int32_t index) {
    auto* box=static_cast<Listbox_WO*>(self);
    if(!box->Enabled || box->Row_Count<=0) return;
    box->Selection_Dirty=1;
    std::int32_t selected=index<0?0:index;
    if(selected>=box->Row_Count) selected=box->Row_Count-1;
    box->Selected_Row=selected; box->First_Row=selected;
    if(static_cast<std::int32_t>(static_cast<std::uint32_t>(selected)+static_cast<std::uint32_t>(box->Visible_Rows))>=box->Row_Count) {
        const auto first=static_cast<std::int32_t>(static_cast<std::uint32_t>(box->Row_Count)-static_cast<std::uint32_t>(box->Visible_Rows));
        box->First_Row=first<=0?0:first;
    }
    Update_List_Row_Rendering_VD(self);
    Refresh_Listbox_Scrollbar_OU(self);
}
REIMPL_REPLACE(0x1401d1420,leaf::Select_Listbox_Row_WO);
void* Construct_Weather_Emitter_WO(void* self,void* cursor) {
    return engine::graphics::Construct_Weather_Scenario(self,cursor);
}
REIMPL_REPLACE(0x1405dc810,leaf::Construct_Weather_Emitter_WO);
void Configure_Font_WO(void* self,const std::uint32_t* position,const std::uint32_t* extent,std::uint8_t flag58,std::uint8_t flag59,std::uint8_t callbacks,const char* name,std::int32_t height) {
    engine::ui::Configure_Notifications(*static_cast<engine::ui::Notification_Owner*>(self),position,extent,flag58,flag59,callbacks,name,height);
}
REIMPL_REPLACE(0x140049110,leaf::Configure_Font_WO);
void* Delete_Collision_System_WO(void* self,std::uint32_t flags) {
    auto* value=static_cast<Collision_System_WO*>(self);
    Clear_Collision_System_RC(self);
    Free_Vector_WO(&value->Values);
    statics::Destroy_Hash_Map<0x140503920,0x30>(value->Map78);
    statics::Destroy_Hash_Map_Trivial<0x20>(value->Map38);
    Destroy_AI_Diagnostics_WG(value->Listener,0,0,0);
    static_cast<MultiLinkedListMember*>(self)->MultiLinkedListMember::Unlink_All();
    if(flags&1) game_stl::Game_Delete(self,0xe8);
    return self;
}
REIMPL_REPLACE(0x1405047a0,leaf::Delete_Collision_System_WO);
void Visit_Goal_Diagnostics_WO(void* self) {
    auto* visitor=static_cast<Diagnostic_Visitor_WO*>(self);
    const auto count=static_cast<std::uint32_t>(Find_Key_Vector_Size_KN(visitor->Owner->Map,static_cast<std::int32_t>(visitor->Key)));
    for(std::uint32_t i=0;i<count;++i) {
        void* reference;
        void** result=Lookup_Reference_Element_NL(visitor->Owner->Map,&reference,visitor->Key,i);
        void* item=*result;
        // signature from call site 0x1406c7f49: rcx reference; no result read, slot 1.
        if(reference) Slot_WO<void (*)(void*)>(reference,1)(reference);
        if(item) {
            void* manager=engine::ai::Get_Diagnostics_Manager();
            Print_Diagnostic_Node_WB(manager,static_cast<Diagnostic_Item_WO*>(item)->Value);
        }
    }
}
REIMPL_REPLACE(0x1406c7ee0,leaf::Visit_Goal_Diagnostics_WO);
std::int32_t Compare_Hero_Speed_WO(void* first,void* second) {
    // Original b2f144/b2f148: one process-wide lazy category lookup.
    static constinit std::uint8_t hero_initialized=0;
    static constinit std::uint64_t hero_mask=0;
    if(!hero_initialized) {
        String hero; hero.Pointer=nullptr; hero.Size=4; hero.Capacity=15; std::memcpy(hero.Buffer,"Hero",5);
        void* registry=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
        // signature from call site 0x14041a0db: rcx registry, rdx string, r8 mask output; slot 4.
        Slot_WO<void (*)(void*,String*,std::uint64_t*)>(registry,4)(registry,&hero,&hero_mask);
        game_stl::Tidy(&hero); hero_initialized=1;
    }
    auto* a=static_cast<Compare_Object_WO*>(first)->Type;
    auto* b=static_cast<Compare_Object_WO*>(second)->Type;
    if(a==b) return 0;
    const auto mask=hero_mask;
    if(a->Categories&mask) return (b->Categories&mask)?0:-1;
    if(b->Categories&mask) return 1;
    const float speed_a=Get_Object_Scale_WI(a,first);
    const float speed_b=Get_Object_Scale_WI(b,second);
    if(foundation::Formation_Speed_Tolerance()>0.0f) {
        const float delta=static_cast<float>(foundation::Absolute(static_cast<double>(speed_a-speed_b)));
        if(foundation::Formation_Speed_Tolerance()>delta) return 0;
    }
    if(speed_b>speed_a) return -1;
    if(speed_a>speed_b) return 1;
    // Unordered comparisons reach the name comparison, matching comiss/jbe.
    return foundation::Compare_Case_Insensitive(a->Name.c_str(),b->Name.c_str());
}
REIMPL_REPLACE(0x14041a080,leaf::Compare_Hero_Speed_WO);
}

namespace {
// Perception context and player flags read by 0x1403f2400.
struct Player_Rules_WO { std::uint8_t Pad00[0x10b]; std::uint8_t Allows_Reveal; };
struct Player_Filter_WO { std::uint8_t Pad00[0x62]; std::uint8_t Human; std::uint8_t Pad63[5]; Player_Rules_WO* Rules; };
struct Perception_Filter_WO { std::uint8_t Pad00[0x108]; Player_Filter_WO* Player; std::uint8_t Pad110[0x12]; std::uint8_t Include_Owned; std::uint8_t Include_Other; std::uint8_t Pad124; std::uint8_t Require_Access; };
struct Build_State_WO { std::uint8_t Pad00[0x98]; std::uint32_t Pending; std::int32_t Index; std::uint8_t PadA0[0x100]; std::uint64_t Cache; std::uint32_t Dirty; std::uint8_t Pad1AC[0x148]; std::int32_t Owner_Id; };
struct Filter_Object_WO { std::uint8_t Pad00[0xb8]; Build_State_WO* State; };
struct Behavior_Object_WO { std::uint8_t Pad00[0xa8]; void* Collision; };
struct Behavior_WO { std::uint8_t Pad00[0x28]; Behavior_Object_WO* Object; };
struct Motion_State_WO { std::uint8_t Pad00[0x48]; std::uint32_t State; std::uint8_t Pad4C[0xa0]; float Speed; };
struct Ticket_WO { std::uint8_t Pad00[0x18]; std::uint8_t Route[1]; };
static_assert(offsetof(Player_Rules_WO,Allows_Reveal)==0x10b);
static_assert(offsetof(Player_Filter_WO,Human)==0x62);
static_assert(offsetof(Player_Filter_WO,Rules)==0x68);
static_assert(offsetof(Perception_Filter_WO,Player)==0x108);
static_assert(offsetof(Perception_Filter_WO,Include_Owned)==0x122);
static_assert(offsetof(Perception_Filter_WO,Include_Other)==0x123);
static_assert(offsetof(Perception_Filter_WO,Require_Access)==0x125);
static_assert(offsetof(Build_State_WO,Pending)==0x98);
static_assert(offsetof(Build_State_WO,Index)==0x9c);
static_assert(offsetof(Build_State_WO,Cache)==0x1a0);
static_assert(offsetof(Build_State_WO,Dirty)==0x1a8);
static_assert(offsetof(Build_State_WO,Owner_Id)==0x2f4);
static_assert(offsetof(Filter_Object_WO,State)==0xb8);
static_assert(offsetof(Behavior_Object_WO,Collision)==0xa8);
static_assert(offsetof(Behavior_WO,Object)==0x28);
static_assert(offsetof(Motion_State_WO,State)==0x48);
static_assert(offsetof(Motion_State_WO,Speed)==0xec);
static_assert(offsetof(Ticket_WO,Route)==0x18);
}
namespace leaf {
bool Filter_Perception_Owner_WO(void* self,void** object) {
    auto* context=static_cast<Perception_Filter_WO*>(self);
    auto* value=static_cast<Filter_Object_WO*>(*object);
    // signature from call site 0x1403f2425: rcx object, edx 3, slot 2; rax is a pointer.
    void* component=Slot_WO<void* (*)(void*,std::uint32_t)>(value,2)(value,3);
    if(context->Require_Access) {
        auto* player=context->Player;
        if( ::players::Control_Source_Present<bool, void*>(player)==true && !player->Human &&
           !Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(component),value)) return false;
    }
    auto revealed=[&]() { return value->State->Owner_Id!=-1 && context->Player->Rules->Allows_Reveal!=0; };
    if(Matches_Owner_Filter_WE(self,value)) {
        if(context->Include_Owned || revealed()) return true;
        return !Is_Perception_Enemy_WA(self,value);
    }
    if(!context->Include_Other) return false;
    return !Is_Perception_Enemy_WA(self,value) || revealed();
}
REIMPL_REPLACE(0x1403f2400,leaf::Filter_Perception_Owner_WO);
// FlyingLocomotorBehaviorClass slot 10 overrides the void BehaviorClass reattach method.
void Reattach_Predicted_Movement_WO(void* self,void* object,std::uint8_t enabled) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Reattach_To_Object(static_cast<GameObjectClass*>(object));
    if(!enabled) return;
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x14063d49d: only rcx manager defined; slot 71 returns rax.
    void* movement=Slot_WO<void* (*)(void*)>(manager,71)(manager);
    if(!movement) return;
    auto* owner=static_cast<Behavior_WO*>(self)->Object;
    auto* collision=static_cast<Motion_State_WO*>(owner->Collision);
    if(collision) {
        auto* ticket=static_cast<Ticket_WO*>(collision::Collision_Last_Ticket(collision));
        if(ticket) { Create_Predicted_Path_WE(movement,owner,ticket->Route); return; }
    }
    // The original deliberately dereferences a null collision component here too.
    if(collision->State==0 && collision->Speed==0.0f)
        tiny::Set_Dword_Field<0x48>(collision,0x16);
    Update_Object_Movement_Mask_US(movement,owner,1);
}
REIMPL_REPLACE(0x14063d470,leaf::Reattach_Predicted_Movement_WO);
std::uintptr_t Refresh_Player_Build_State_WO(void* self,void* player) {
    auto* behavior=static_cast<Behavior_WO*>(self);
    if(Current_Pointer(::players::Primary_Field<void>())==player) {
        auto* state=reinterpret_cast<Filter_Object_WO*>(behavior->Object)->State;
        state->Dirty=0; state->Pending=0; state->Index=-1;
        // signature from call site 0x1403fd986: rcx self, rdx player, r8 state; slot 20, result ignored.
        Slot_WO<void (*)(void*,void*,void*)>(self,20)(self,player,state);
        Refresh_Build_Entries_VS(self);
    }
    if( ::players::Control_Source_Present<bool, void*>(player)) Update_Player_Visibility_UG(self,player);
    auto* object=behavior->Object;
    auto* state=reinterpret_cast<Filter_Object_WO*>(object)->State;
    if(state) state->Cache=0;
    return reinterpret_cast<std::uintptr_t>(object); // rax at 0x1403fd9c6 is the owner.
}
REIMPL_REPLACE(0x1403fd930,leaf::Refresh_Player_Build_State_WO);

}

namespace {
// Partition records: key followed by center and direction, per 0x140210700..0x1402109b9.
struct Partition_Record_WO { std::uint8_t Pad00[0x28]; float Key; float Position[3]; float Direction[3]; };
struct Partition_Owner_WO { std::uint8_t Pad00[0x18]; Pointer_Vector_WO Values; };
static_assert(offsetof(Partition_Record_WO,Key)==0x28);
static_assert(offsetof(Partition_Record_WO,Position)==0x2c);
static_assert(offsetof(Partition_Record_WO,Direction)==0x38);
static_assert(offsetof(Partition_Owner_WO,Values)==0x18);
}
namespace leaf {
void Partition_Spatial_Pointers_WO(void* self,std::int32_t selector,void* left,void* right) {engine::graphics::Partition_Cull_Entries(self,selector,left,right);}
}

namespace {
struct Threat_Object_WO { std::uint8_t Pad00[0x78]; float Position[3]; };
struct Threat_Context_WO { std::uint8_t Pad00[0x98]; float Rectangle[4]; Threat_Object_WO* Object; std::uint8_t Cell_List[0x40]; void* Has_List; };
struct Request_Player_WO { std::uint8_t Pad00[0x50]; void* Player; };
struct Threat_Request_WO { std::uint8_t Pad00[0x58]; Request_Player_WO* Context; };
struct Faction_Table_WO { std::uint8_t Pad00[8]; std::uint8_t Table[8]; void* Sentinel; };
struct Hash_Result_WO { void* First; void* Node; };
struct Faction_Node_WO { std::uint8_t Pad00[0x30]; void* Faction; };
static_assert(offsetof(Threat_Object_WO,Position)==0x78);
static_assert(offsetof(Threat_Context_WO,Rectangle)==0x98);
static_assert(offsetof(Threat_Context_WO,Object)==0xa8);
static_assert(offsetof(Threat_Context_WO,Cell_List)==0xb0);
static_assert(offsetof(Threat_Context_WO,Has_List)==0xf0);
static_assert(offsetof(Request_Player_WO,Player)==0x50);
static_assert(offsetof(Threat_Request_WO,Context)==0x58);
static_assert(offsetof(Faction_Table_WO,Table)==8);
static_assert(offsetof(Faction_Table_WO,Sentinel)==0x10);
static_assert(offsetof(Hash_Result_WO,Node)==8);
static_assert(offsetof(Faction_Node_WO,Faction)==0x30);
struct Goal_Node_WO { Goal_Node_WO* Next; Goal_Node_WO* Prev; std::int32_t Key; std::uint32_t Pad14; Pointer_Vector_WO* Values; };
struct Goal_Bucket_WO { Goal_Node_WO* First; Goal_Node_WO* Last; };
struct Goal_Limit_WO { std::uint8_t Pad00[0xe8]; std::uint32_t Count; };
struct Goal_Settings30_WO { std::uint8_t Pad00[0x30]; Goal_Limit_WO* Settings; };
struct Goal_Settings28B_WO { std::uint8_t Pad00[0x28]; Goal_Settings30_WO* Settings; };
struct Goal_Settings28A_WO { std::uint8_t Pad00[0x28]; Goal_Settings28B_WO* Settings; };
struct Goal_Table_WO { std::uint8_t Pad00[0x48]; Goal_Node_WO* Head; std::uint8_t Pad50[8]; Goal_Bucket_WO* Buckets; std::uint8_t Pad60[0x10]; std::uint64_t Mask; std::uint8_t Pad78[8]; Goal_Settings28A_WO* Settings; };
static_assert(offsetof(Goal_Node_WO,Next)==0);
static_assert(offsetof(Goal_Node_WO,Prev)==8);
static_assert(offsetof(Goal_Node_WO,Key)==0x10);
static_assert(offsetof(Goal_Node_WO,Values)==0x18);
static_assert(offsetof(Goal_Limit_WO,Count)==0xe8);
static_assert(offsetof(Goal_Settings30_WO,Settings)==0x30);
static_assert(offsetof(Goal_Settings28B_WO,Settings)==0x28);
static_assert(offsetof(Goal_Settings28A_WO,Settings)==0x28);
static_assert(offsetof(Goal_Table_WO,Head)==0x48);
static_assert(offsetof(Goal_Table_WO,Buckets)==0x58);
static_assert(offsetof(Goal_Table_WO,Mask)==0x70);
static_assert(offsetof(Goal_Table_WO,Settings)==0x80);
}
namespace leaf {
bool Evaluate_Area_Threat_WO(void* self,void* request,double* output,std::uint8_t relation) {
    auto* context=static_cast<Threat_Context_WO*>(self);
    if(context->Object && !context->Has_List) {
        auto* object=context->Object;
        context->Rectangle[2]=Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(object),object)*2.0f;
        object=context->Object;
        context->Rectangle[3]=Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(object),object)*2.0f;
        object=context->Object;
        context->Rectangle[0]=object->Position[0]-context->Rectangle[2]/2.0f;
        context->Rectangle[1]=object->Position[1]-context->Rectangle[3]/2.0f;
    }
    std::uint64_t mask=~std::uint64_t{0};
    Lookup_Lua_Pointer_Bits_NL(request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&mask);
    std::uint64_t adjustment_bits=0;
    Lookup_Lua_Number_Bits_NL(request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c64>(),&adjustment_bits);
    double adjustment; std::memcpy(&adjustment,&adjustment_bits,sizeof(adjustment));
    String name; game_stl::Construct_Empty(&name); void* faction=nullptr;
    if(Find_Typed_Name_UC(request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dec>(),&name)) {
        auto* table=*reimpl::at<Faction_Table_WO*>(0x140b310b8);
        void* key=Uppercase_Thread_String_UB(&name);
        auto hash=reimpl::original<std::int64_t (*)(std::uint64_t,const std::string*)>(0x14011f9c0)(reinterpret_cast<std::uint64_t>(table->Table),static_cast<const std::string*>(key));
        Hash_Result_WO found;
        auto* result=static_cast<Hash_Result_WO*>(Find_String_Hash_Position_KO(table->Table,&found,key,static_cast<std::uint64_t>(hash)));
        void* node=result->Node?result->Node:table->Sentinel;
        if(node!=table->Sentinel) faction=static_cast<Faction_Node_WO*>(node)->Faction;
    }
    void* player=static_cast<Threat_Request_WO*>(request)->Context->Player;
    void* manager=*engine::modes::Tactical_Perception_Grid_Field<void*>();
    float total=context->Has_List?Sum_Cell_List_Threats_RU(manager,context->Cell_List,mask,player,relation,static_cast<float>(adjustment),context->Object,faction):
        Sum_Rectangle_Threats_RU(manager,context->Rectangle,mask,player,relation,static_cast<float>(adjustment),context->Object,faction);
    *output=static_cast<double>(total); game_stl::Tidy(&name); return true;
}
REIMPL_REPLACE(0x14072db60,leaf::Evaluate_Area_Threat_WO);
bool Prune_Goal_Vectors_WO(void* self,void* comparison) {
    auto* table=static_cast<Goal_Table_WO*>(self); auto* other=static_cast<Goal_Table_WO*>(comparison);
    for(auto* node=table->Head->Next;node!=table->Head;node=node->Next) {
        if(node->Values) Sort_Instantiated_Goals_VQ(node->Values->First,node->Values->Last,static_cast<std::int64_t>(node->Values->size()),reimpl::original<bool (*)(void**,void**)>(0x1407220c0));
    }
    for(auto* node=table->Head->Next;node!=table->Head;node=node->Next) {
        auto* values=node->Values; if(!values) continue;
        std::uint32_t seed=(static_cast<std::uint32_t>(node->Key)^0xdeadbeefU)&0x7fffffffU;
        auto signed_hash=static_cast<std::int32_t>((seed%127773U)*16807U-(seed/127773U)*2836U);
        if(signed_hash<0) signed_hash=static_cast<std::int32_t>(static_cast<std::uint32_t>(signed_hash)+0x7fffffffU);
        const auto& bucket=other->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(signed_hash))&other->Mask];
        auto* found=bucket.Last; std::uint32_t comparison_count=0;
        if(found!=other->Head) {
            while(found->Key>node->Key && found!=bucket.First) found=found->Prev;
            if(found->Key==node->Key && found!=other->Head) comparison_count=static_cast<std::uint32_t>(found->Values->size());
        }
        const auto limit=table->Settings->Settings->Settings->Settings->Count+comparison_count;
        const auto size=static_cast<std::uint32_t>(values->size()); const auto keep=limit<size?limit:size;
        auto* last=values->Last;
        for(auto* it=values->First+keep;it!=last;++it) {
            void* goal=*it; void* reference=goal;
            if(goal) {
                // signature from call site 0x140721ce4: rcx goal only; slot 0, no flags defined, result ignored.
                Slot_WO<void (*)(void*)>(goal,0)(goal);
                Remove_Instantiated_Goal_OK(self,&reference);
                // signature from call site 0x140721cf9: rcx goal only, release slot 1.
                Slot_WO<void (*)(void*)>(goal,1)(goal);
            } else Remove_Instantiated_Goal_OK(self,&reference);
            last=values->Last;
        }
        if(static_cast<std::uint64_t>(last-values->First)>keep) {
            auto* new_last=values->First+keep;
            for(auto* it=new_last;it!=last;++it) if(void* goal=*it) {
                // signature from call site 0x140721d41: rcx goal only; slot 1, result ignored.
                Slot_WO<void (*)(void*)>(goal,1)(goal);
            }
            values->Last=new_last;
        }
    }
    return true;
}
REIMPL_REPLACE(0x140721b60,leaf::Prune_Goal_Vectors_WO);
}

namespace {
struct Object_Registry_WO { std::uint8_t Pad00[0x18]; void* Registry; };
struct Pair_Object_WO { std::uint8_t Pad00[0x78]; float Position[3]; float Angles[3]; std::uint8_t Pad90[0x208]; void* Type; };
struct Pair_State_WO { std::uint8_t Pad00[0x78]; std::uint32_t State; std::uint32_t First_Id; std::uint32_t Second_Id; float First_Speed; float Second_Speed; std::uint8_t Pad8C[0x28]; std::uint32_t Next_Tick; };
static_assert(offsetof(Object_Registry_WO,Registry)==0x18);
static_assert(offsetof(Pair_Object_WO,Position)==0x78);
static_assert(offsetof(Pair_Object_WO,Angles)==0x84);
static_assert(offsetof(Pair_Object_WO,Type)==0x298);
static_assert(offsetof(Pair_State_WO,State)==0x78);
static_assert(offsetof(Pair_State_WO,First_Id)==0x7c);
static_assert(offsetof(Pair_State_WO,Second_Id)==0x80);
static_assert(offsetof(Pair_State_WO,First_Speed)==0x84);
static_assert(offsetof(Pair_State_WO,Second_Speed)==0x88);
static_assert(offsetof(Pair_State_WO,Next_Tick)==0xb4);
}
namespace leaf {
bool Update_Pair_Facing_Speeds_WO(void* self) {
    reimpl::original<void (*)(void*)>(0x14067f080)(self);
    if(Check_Object_Pair_WH(self,0,0,0)) return true;
    auto* state=static_cast<Pair_State_WO*>(self);
    if(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()>=state->Next_Tick) {
        const auto delay=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,15);
        state->State=0; state->Next_Tick=static_cast<std::uint32_t>(delay)+*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()+30;
    }
    if(state->First_Id==0x3fffff || state->Second_Id==0x3fffff) { state->State=0; return true; }
    auto* first=static_cast<Pair_Object_WO*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Object_Registry_WO*,0x38>())->Registry,state->First_Id));
    auto* second=static_cast<Pair_Object_WO*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Object_Registry_WO*,0x38>())->Registry,state->Second_Id));
    if(!first || !second) { state->State=0; return true; }
    // signatures from call sites 0x140682a60 / 0x140682a72: rcx object, edx 1; slot 2 returns rax. r8 is the vtable scratch.
    void* second_interface=Slot_WO<void* (*)(void*,std::uint32_t)>(second,2)(second,1);
    void* first_interface=Slot_WO<void* (*)(void*,std::uint32_t)>(first,2)(first,1);
    auto direction=[](Pair_Object_WO* object,void* component,float* out) {
        Degrees_To_Cos_Sin_LB_Entry(object->Angles,out);
        // signature from call sites 0x140682a93 / 0x140682afb: only rcx component, slot 54, al tested.
        if(Slot_WO<bool (*)(void*)>(component,54)(component)) {
            float angles[4]; // rsp+0x20..0x30 is the original 16-byte out local.
            // signature from call sites 0x140682aab / 0x140682b1b: rcx component, rdx 12-byte local, r8d 0; slot 63 returns angle pointer.
            void* result=Slot_WO<void* (*)(void*,float*,std::uint32_t)>(component,63)(component,angles,0);
            Degrees_To_Cos_Sin_LB_Entry(result,out);
        }
    };
    float facing_second[2],facing_first[2]; direction(second,second_interface,facing_second); direction(first,first_interface,facing_first);
    const float second_x=second->Position[0],second_y=second->Position[1];
    auto normalize=[](float* vector,bool reversed) {
        float squared=reversed?(vector[1]*vector[1]+vector[0]*vector[0]):(vector[0]*vector[0]+vector[1]*vector[1]);
        const float length=foundation::Square_Root(squared);
        if(static_cast<double>(length)>0.0) { const float reciprocal=1.0f/length; vector[0]*=reciprocal; vector[1]*=reciprocal; }
    };
    normalize(facing_second,false);
    const float first_x=first->Position[0],first_y=first->Position[1]; normalize(facing_first,true);
    state->First_Speed=0.0f; state->Second_Speed=0.0f;
    // RIP 0x140869970 is the double -0.001.
    const float dot_second=(first->Position[0]-second_x)*facing_second[0]+(first->Position[1]-second_y)*facing_second[1];
    if(static_cast<double>(dot_second)<-0.001) state->Second_Speed=collision::Collision_Type_Speed(second->Type,second);
    else {
        const float dot_first=(second->Position[0]-first_x)*facing_first[0]+(second->Position[1]-first_y)*facing_first[1];
        if(static_cast<double>(dot_first)<-0.001) state->First_Speed=collision::Collision_Type_Speed(first->Type,first);
    }
    return true;
}
REIMPL_REPLACE(0x140682930,leaf::Update_Pair_Facing_Speeds_WO);
}

namespace {
struct Font_Override_WO { String Name; WString Text; void* Font; std::int32_t Height; float Top[4]; float Bottom[4]; std::uint16_t Flags; std::uint8_t Pad6E[2]; std::uint64_t Stretch_Padding; };
struct Named_Font_WO { std::uint8_t Pad00[8]; String Name; };
struct Font_List_Node_WO { Font_List_Node_WO* Next; Font_List_Node_WO* Prev; Named_Font_WO* Font; };
struct Font_Override_Manager_WO { std::uint8_t Pad00[0x80]; Font_List_Node_WO* Head; std::uint64_t Count; std::uint8_t Pad90[0xb68]; std::uint8_t Defaults[0x630]; std::uint8_t Id_Overrides[0x40]; std::uint8_t Name_Overrides[0x40]; };
struct Font_Id_Node_WO { std::uint8_t Pad00[0x18]; std::uint8_t Attributes[1]; };
static_assert(offsetof(Font_Override_WO,Name)==0);
static_assert(offsetof(Font_Override_WO,Text)==0x20);
static_assert(offsetof(Font_Override_WO,Font)==0x40);
static_assert(offsetof(Font_Override_WO,Height)==0x48);
static_assert(offsetof(Font_Override_WO,Top)==0x4c);
static_assert(offsetof(Font_Override_WO,Bottom)==0x5c);
static_assert(offsetof(Font_Override_WO,Flags)==0x6c);
static_assert(offsetof(Font_Override_WO,Stretch_Padding)==0x70);
static_assert(sizeof(Font_Override_WO)==0x78);
static_assert(offsetof(Named_Font_WO,Name)==8);
static_assert(offsetof(Font_List_Node_WO,Next)==0);
static_assert(offsetof(Font_List_Node_WO,Font)==0x10);
static_assert(offsetof(Font_Override_Manager_WO,Head)==0x80);
static_assert(offsetof(Font_Override_Manager_WO,Count)==0x88);
static_assert(offsetof(Font_Override_Manager_WO,Defaults)==0xbf8);
static_assert(offsetof(Font_Override_Manager_WO,Id_Overrides)==0x1228);
static_assert(offsetof(Font_Override_Manager_WO,Name_Overrides)==0x1268);
static_assert(offsetof(Font_Id_Node_WO,Attributes)==0x18);
void Tidy_Font_Override_WO(Font_Override_WO* record) {


    game_stl::Tidy(&record->Text); game_stl::Tidy(&record->Name);
}
}
namespace leaf {
bool Parse_Font_Overrides_WO(void* self,void* cursor) {
    auto* manager=static_cast<Font_Override_Manager_WO*>(self);
    if(Enter_Xml_WO(cursor)<0) return false;
    Parse_Font_Styles_WH(self,cursor,manager->Defaults);
    if(Exit_Xml_WO(cursor)<0) return false;
    if(Next_Xml_WO(cursor)<0) return true;
    for(;;) {
        String name; game_stl::Construct_Empty(&name);
        if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(&name)))<0 || Enter_Xml_WO(cursor)<0) {game_stl::Tidy(&name); return false;}
        Named_Font_WO* match=nullptr;
        if(manager->Count) for(auto* node=manager->Head->Next;node!=manager->Head;node=node->Next) {
            if(foundation::Compare_Case_Insensitive(node->Font->Name.c_str(),name.c_str())==0) {match=node->Font;break;}
        }
        if(match) {
            void* insertion[2];
            auto* result=static_cast<Font_Id_Node_WO**>(Insert_Id_Overrides_LJ(manager->Id_Overrides,insertion,match));
            Parse_Font_Styles_WH(self,cursor,(*result)->Attributes);
        } else {
            Font_Override_WO record;
            record.Name.Pointer=nullptr; record.Name.Size=0; record.Name.Capacity=15;
            record.Text.Pointer=nullptr; record.Text.Size=0; record.Text.Capacity=7;
            record.Font=nullptr; record.Height=0; Float4_Set_One(record.Top); Float4_Set_One(record.Bottom);
            record.Flags=0; record.Stretch_Padding=0x3f800000;
            Assign_WO(&record.Name,name.c_str(),name.Size);
            if(!Parse_Font_Attributes_WA(self,cursor,&record.Text)) {Tidy_Font_Override_WO(&record);game_stl::Tidy(&name);return false;}
            void* insertion[2]; Insert_Name_Override_LJ(manager->Name_Overrides,insertion,&record);
            Tidy_Font_Override_WO(&record);
        }
        if(Exit_Xml_WO(cursor)<0) {game_stl::Tidy(&name);return false;}
        const auto status=Next_Xml_WO(cursor); game_stl::Tidy(&name); if(status<0) return true;
    }
}
REIMPL_REPLACE(0x1401c4ed0,leaf::Parse_Font_Overrides_WO);
}

namespace {
struct Crawl_Node_WO { Crawl_Node_WO* Left; Crawl_Node_WO* Parent; Crawl_Node_WO* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad1A[6]; std::uint32_t Key; std::uint8_t Pad24[4]; void* Value; };
struct Crawl_Tree_WO { Crawl_Node_WO* Head; std::uint64_t Size; };
struct Crawl_Database_WO { std::uint8_t Loaded; std::uint8_t Pad01[7]; String Filename; std::uint8_t Pad28[8]; Crawl_Tree_WO Tree; };
struct Crawl_WO { std::uint8_t Pad00[0xb8]; String Name; };
struct Tree_Location_WO { Crawl_Node_WO* Parent; std::uint32_t Left; std::uint32_t Padding; };
static_assert(offsetof(Crawl_Node_WO,Left)==0);
static_assert(offsetof(Crawl_Node_WO,Parent)==8);
static_assert(offsetof(Crawl_Node_WO,Right)==0x10);
static_assert(offsetof(Crawl_Node_WO,Color)==0x18);
static_assert(offsetof(Crawl_Node_WO,Nil)==0x19);
static_assert(offsetof(Crawl_Node_WO,Key)==0x20);
static_assert(offsetof(Crawl_Node_WO,Value)==0x28);
static_assert(sizeof(Crawl_Node_WO)==0x30);
static_assert(offsetof(Crawl_Database_WO,Loaded)==0);
static_assert(offsetof(Crawl_Database_WO,Filename)==8);
static_assert(offsetof(Crawl_Database_WO,Tree)==0x30);
static_assert(offsetof(Crawl_Tree_WO,Size)==8);
static_assert(offsetof(Crawl_WO,Name)==0xb8);
static_assert(offsetof(Tree_Location_WO,Parent)==0);
static_assert(offsetof(Tree_Location_WO,Left)==8);
}
namespace leaf {
bool Load_Text_Crawl_Database_WO(void* self,const void* input) {return engine::text::Load_Text_Crawl(*static_cast<engine::text::Crawl_Manager*>(self),*static_cast<const game_stl::String*>(input));}
REIMPL_REPLACE(0x140489d30,leaf::Load_Text_Crawl_Database_WO);
}

namespace {
struct Surface_Manager_WO { std::uint8_t Pad00[0x88]; std::uint64_t Last_Index; };
struct Surface_Database_WO { std::uint8_t Loaded; std::uint8_t Pad01[7]; String Filename; std::uint64_t Timestamp; void** Entries; };
static_assert(offsetof(Surface_Manager_WO,Last_Index)==0x88);
static_assert(offsetof(Surface_Database_WO,Loaded)==0);
static_assert(offsetof(Surface_Database_WO,Filename)==8);
static_assert(offsetof(Surface_Database_WO,Timestamp)==0x28);
static_assert(offsetof(Surface_Database_WO,Entries)==0x30);
}
namespace leaf {
bool Load_Surface_Effects_WO(void* self,const void* input,std::uint8_t reload) {return engine::graphics::Load_Surface_FX(*static_cast<engine::graphics::Surface_FX_Manager*>(self),*static_cast<const game_stl::String*>(input),reload!=0);}
REIMPL_REPLACE(0x140470750,leaf::Load_Surface_Effects_WO);
}

namespace {
struct Firing_Type_WO { std::uint8_t Pad00[0xc48]; std::uint32_t Has_Entry; };
struct Ability_Targets_WO { std::uint8_t Pad00[0x270]; void* Target29; std::int32_t Index29; std::uint8_t Pad27C[4]; void* Target22; std::int32_t Index22; };
struct Firing_List_WO { std::uint8_t Pad00[8]; void** Data; std::int32_t Count; };
struct Firing_Object_WO { std::uint8_t Pad00[0x100]; Ability_Targets_WO* Ability; std::uint8_t Pad108[0x190]; Firing_Type_WO* Type; std::uint8_t Pad2A0[0x10]; Firing_Object_WO* Linked; std::uint8_t Pad2B8[0x18]; Firing_List_WO* Hardpoints; std::uint8_t Pad2D8[0x4c]; std::int32_t Entry_Index; };
struct Firing_Entry_WO { std::uint8_t Pad00[8]; void* Value; };
struct Firing_Records_WO { std::uint8_t Pad00[0xf0]; Firing_Entry_WO* Entries; std::int32_t Count; };
struct Hardpoint_Type_WO { std::uint8_t Pad00[0x48]; std::uint32_t Kind; std::uint8_t Pad4C; std::uint8_t Requires_Health; std::uint8_t Pad4E[0x1c2]; void* Value; };
struct Hardpoint_WO { std::uint8_t Pad00[0x20]; Hardpoint_Type_WO* Type; float Health; std::uint8_t Pad2C[0x42]; std::uint8_t Disabled; };
static_assert(offsetof(Firing_Type_WO,Has_Entry)==0xc48);
static_assert(offsetof(Ability_Targets_WO,Target29)==0x270);
static_assert(offsetof(Ability_Targets_WO,Index29)==0x278);
static_assert(offsetof(Ability_Targets_WO,Target22)==0x280);
static_assert(offsetof(Ability_Targets_WO,Index22)==0x288);
static_assert(offsetof(Firing_List_WO,Data)==8);
static_assert(offsetof(Firing_List_WO,Count)==0x10);
static_assert(offsetof(Firing_Object_WO,Ability)==0x100);
static_assert(offsetof(Firing_Object_WO,Type)==0x298);
static_assert(offsetof(Firing_Object_WO,Linked)==0x2b0);
static_assert(offsetof(Firing_Object_WO,Hardpoints)==0x2d0);
static_assert(offsetof(Firing_Object_WO,Entry_Index)==0x324);
static_assert(offsetof(Firing_Entry_WO,Value)==8);
static_assert(offsetof(Firing_Records_WO,Entries)==0xf0);
static_assert(offsetof(Firing_Records_WO,Count)==0xf8);
static_assert(offsetof(Hardpoint_Type_WO,Kind)==0x48);
static_assert(offsetof(Hardpoint_Type_WO,Requires_Health)==0x4d);
static_assert(offsetof(Hardpoint_Type_WO,Value)==0x210);
static_assert(offsetof(Hardpoint_WO,Type)==0x20);
static_assert(offsetof(Hardpoint_WO,Health)==0x28);
static_assert(offsetof(Hardpoint_WO,Disabled)==0x6e);
}
namespace leaf {
void Collect_Firing_Entries_WO(void* self,void* output,void* target) {
    auto* object=static_cast<Firing_Object_WO*>(self);auto* enemy=static_cast<Firing_Object_WO*>(target);auto* values=static_cast<Pointer_Vector_WO*>(output);
    // signatures from call sites 0x140394ecb, 0x140394eee, 0x140394f02, 0x140394f2b: rcx object, edx behavior index; slot 2 returns pointer.
    auto query=[](void* value,std::uint32_t kind){return Slot_WO<void* (*)(void*,std::uint32_t)>(value,2)(value,kind);};
    if(void* wrapper=query(object,0x16))object=static_cast<Firing_Object_WO*>(Random_Item_From_Table110(wrapper));
    if(enemy && query(enemy,0x16))enemy=static_cast<Firing_Object_WO*>(Random_Item_From_Table110(query(enemy,0x16)));
    if(query(object,0xa) && object->Type->Has_Entry) {
        void* candidate=Entry_Value_At_Or_Null(object->Type,object->Entry_Index);
        if(enemy) {
            const auto ability=collision::Type_Behavior_Index(object->Type,0);
            if(ability) {
                auto* actor=statics::Record_Flag_Or_Zero<0x2a>(engine::ability::Table_As<std::uint8_t>(),static_cast<std::uint32_t>(ability))?object->Linked:object;
                if(ability==0x22 && !actor)actor=object;
                if(actor && Has_Unit_Ability_VO(actor,ability) && Is_Unit_Ability_Enabled_VU(actor,ability,1)) {
                    bool valid=true;
                    if(ability==0x22 || ability==0x29) {
                        if(ability==0x29 && !Is_Unit_Ability_Enabled_VU(object,ability,1))valid=false;
                        else if(!actor->Ability)valid=false;
                        else {
                            auto* targets=actor->Ability;void* selected=ability==0x22?targets->Target22:targets->Target29;
                            const auto index=ability==0x22?targets->Index22:targets->Index29;
                            valid=selected && (selected==enemy || selected==enemy->Linked) && index==-1;
                        }
                    }
                    if(valid) {
                        auto* records=static_cast<Firing_Records_WO*>(Scan_Records_From_Index_Entry(actor,ability));
                        if(records && records->Count>0 && records->Entries[0].Value)candidate=records->Entries[0].Value;
                    }
                }
            }
        }
        if(candidate)Push_WO(values,&candidate);
    }
    if(!object->Hardpoints)return;
    const auto count=object->Hardpoints->Count;
    for(std::int32_t i=0;i<count;++i) {
        auto* point=static_cast<Hardpoint_WO*>(object->Hardpoints->Data[i]);if(!point)continue;
        auto* type=point->Type;
        if(type->Kind-5U>5U || point->Disabled)continue;
        if(type && type->Requires_Health==1 && 0.0f>=point->Health)continue;
        if(Hardpoint_State_Allows_Firing_WF(point,enemy)) {void* value=point->Type->Value;if(value)Push_WO(values,&value);}
    }
}
REIMPL_REPLACE(0x140394eb0,leaf::Collect_Firing_Entries_WO);
}

namespace {
struct Placement_Type_WO { std::uint8_t Pad00[0x50]; std::uint32_t Kind; std::uint8_t Pad54[0x64]; std::uint32_t Cost; std::uint8_t PadBC; std::uint8_t Bypass; std::uint8_t PadBE[0xb]; std::uint8_t Ignore; };
struct Placement_Object_WO { std::uint8_t Pad00[0x28]; std::uint8_t List_Member[0x10]; std::uint8_t Pad38[0x20]; std::uint32_t Owner; std::uint8_t Pad5C[0x1c]; float Position[3]; std::uint8_t Pad84[0x44]; Placement_Type_WO* Type; std::uint8_t PadD0[0x298]; std::uint8_t Inactive; };
struct Placement_Behavior_WO { std::uint8_t Pad00[0x28]; Placement_Object_WO* Object; };
struct Placement_Manager_WO { void* Vtable; std::uint8_t Pad08[8]; std::uint32_t Capacity; std::uint8_t Pad14[4]; void* Registry; };
struct Accumulator_Node_WO { Accumulator_Node_WO* Next; void* Prev; std::int32_t Value; };
struct Accumulator_WO { Accumulator_Node_WO* Head; std::uint64_t Size; std::int32_t Minimum; std::int32_t Maximum; std::uint8_t Has_Minimum; std::uint8_t Has_Maximum; };
struct Placement_Player_WO { std::uint8_t Pad00[0x230]; Accumulator_WO Limit; };
struct Spatial_Link_WO { std::uint8_t Pad00[8]; void* Member; std::uint8_t Pad10[8]; Spatial_Link_WO* Next; };
struct Spatial_List_WO { std::uint8_t Pad00[8]; Spatial_Link_WO* Head; };
struct Placement_Query_WO { float Position[3]; float Extent[2]; float Range; };
static_assert(offsetof(Placement_Type_WO,Kind)==0x50);
static_assert(offsetof(Placement_Type_WO,Cost)==0xb8);
static_assert(offsetof(Placement_Type_WO,Bypass)==0xbd);
static_assert(offsetof(Placement_Type_WO,Ignore)==0xc9);
static_assert(offsetof(Placement_Object_WO,List_Member)==0x28);
static_assert(offsetof(Placement_Object_WO,Owner)==0x58);
static_assert(offsetof(Placement_Object_WO,Position)==0x78);
static_assert(offsetof(Placement_Object_WO,Type)==0xc8);
static_assert(offsetof(Placement_Object_WO,Inactive)==0x368);
static_assert(offsetof(Placement_Behavior_WO,Object)==0x28);
static_assert(offsetof(Placement_Manager_WO,Capacity)==0x10);
static_assert(offsetof(Placement_Manager_WO,Registry)==0x18);
static_assert(offsetof(Accumulator_Node_WO,Next)==0);
static_assert(offsetof(Accumulator_Node_WO,Value)==0x10);
static_assert(offsetof(Accumulator_WO,Head)==0);
static_assert(offsetof(Accumulator_WO,Minimum)==0x10);
static_assert(offsetof(Accumulator_WO,Maximum)==0x14);
static_assert(offsetof(Accumulator_WO,Has_Minimum)==0x18);
static_assert(offsetof(Accumulator_WO,Has_Maximum)==0x19);
static_assert(offsetof(Placement_Player_WO,Limit)==0x230);
static_assert(offsetof(Spatial_Link_WO,Member)==8);
static_assert(offsetof(Spatial_Link_WO,Next)==0x18);
static_assert(offsetof(Spatial_List_WO,Head)==8);
static_assert(sizeof(Placement_Query_WO)==0x18);
}
namespace leaf {
bool Validate_Placement_WO(void* self,void* input) {
    auto* type=static_cast<Placement_Type_WO*>(input);auto* behavior=static_cast<Placement_Behavior_WO*>(self);
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) && !type->Bypass) {
        auto* manager=*engine::modes::Manager_Field<Placement_Manager_WO*,0x38>();
        if(!manager)return false;
        const auto remaining=static_cast<std::int32_t>(manager->Capacity-type->Cost);
        // signature from call site 0x140642f70: rcx manager, edx owner; slot 68 returns player, r8 is vtable scratch.
        auto* player=Slot_WO<Placement_Player_WO* (*)(void*,std::uint32_t)>(manager,68)(manager,behavior->Object->Owner);
        if(!player)return false;
        auto* accumulator=&player->Limit;std::int32_t total=0;
        void* functor=engine::modifiers::Int_Plus_Table(); // RTTI Plus<int>.
        for(auto* node=accumulator->Head->Next;node!=accumulator->Head;node=node->Next) {
            if(node==accumulator->Head->Next)total=node->Value;
            else {
                // signature from call site 0x140642fb2: rcx functor address, rdx total address, r8 value address, eax sum.
                auto target=*static_cast<std::int32_t (**)(void*,std::int32_t*,std::int32_t*)>(functor);
                total=target(&functor,&total,&node->Value);
            }
        }
        if(accumulator->Has_Minimum==1 && total<accumulator->Minimum)total=accumulator->Minimum;
        if(accumulator->Has_Maximum==1 && total>=accumulator->Maximum)total=accumulator->Maximum;
        if(remaining<total)return false;
    }
    float shape[8];Construct_Rotated_Bounds_KR(behavior->Object,shape);
    float extent[4];Compute_Oriented_Rect_Bounds_TV(shape,extent);
    auto* object=behavior->Object;Placement_Query_WO query{{object->Position[0],object->Position[1],object->Position[2]},{extent[0],extent[1]},100.0f};
    auto* manager=*engine::modes::Manager_Field<Placement_Manager_WO*,0x38>();
    auto* list=reinterpret_cast<Spatial_List_WO*>(::tiny::Get_Qword_Field<0xd8>(manager->Registry));
    if(list) {
        Query_Spatial_Bounds_VW(list,&query);
        for(auto* node=list->Head;node;node=node->Next) {
            // The link refers to the named embedded member at GameObject+0x28.
            auto* other=node->Member?reinterpret_cast<Placement_Object_WO*>(static_cast<std::uint8_t*>(node->Member)-offsetof(Placement_Object_WO,List_Member)):nullptr;
            if(other && other->Inactive!=0xff && other->Type->Kind-3U>1U && !other->Type->Ignore) {
                float bounds[8];void* result=Construct_Rotated_Bounds_KR(other,bounds);
                if(reimpl::original<bool (*)(void*,void*)>(0x14020d690)(shape,result))return false;
            }
        }
    }
    return true;
}
REIMPL_REPLACE(0x140642ef0,leaf::Validate_Placement_WO);
}

namespace {
struct Text_Style_WO { std::uint8_t Pad00[0x3a0]; float Maximum_Width; std::uint8_t Pad3A4[0x14]; std::int32_t Height; std::uint8_t Pad3BC[0x25]; std::uint8_t FlagA; std::uint8_t FlagB; };
struct Text_Record_WO { leaf_f::CachedPairOwner* Raster; std::uint8_t Pad08[8]; std::int32_t Width; std::int32_t Height; std::uint8_t Pad18[8]; WString Text; };
struct Text_Component_WO { std::uint8_t Pad00[0x80]; Text_Style_WO* Style; std::uint8_t Pad88[0x48]; Text_Record_WO* Render; std::uint8_t PadD8[0x20]; std::uint64_t Cache; float Width; float Height; float Scale; std::uint8_t Pad10C[4]; std::uint32_t Frame; std::uint8_t Pad114[0x54]; void* Font; std::uint8_t Pad170[0xc]; std::uint8_t Shrunk; };
static_assert(offsetof(Text_Style_WO,Maximum_Width)==0x3a0);
static_assert(offsetof(Text_Style_WO,Height)==0x3b8);
static_assert(offsetof(Text_Style_WO,FlagA)==0x3e1);
static_assert(offsetof(Text_Style_WO,FlagB)==0x3e2);
static_assert(offsetof(Text_Record_WO,Raster)==0);
static_assert(offsetof(Text_Record_WO,Width)==0x10);
static_assert(offsetof(Text_Record_WO,Height)==0x14);
static_assert(offsetof(Text_Record_WO,Text)==0x20);
static_assert(offsetof(Text_Component_WO,Style)==0x80);
static_assert(offsetof(Text_Component_WO,Render)==0xd0);
static_assert(offsetof(Text_Component_WO,Cache)==0xf8);
static_assert(offsetof(Text_Component_WO,Width)==0x100);
static_assert(offsetof(Text_Component_WO,Height)==0x104);
static_assert(offsetof(Text_Component_WO,Scale)==0x108);
static_assert(offsetof(Text_Component_WO,Frame)==0x110);
static_assert(offsetof(Text_Component_WO,Font)==0x168);
static_assert(offsetof(Text_Component_WO,Shrunk)==0x17c);
}
namespace leaf {
void Set_Component_Text_WO(void* self,const void* input,std::uintptr_t,std::uint8_t force) {
    auto* component=static_cast<Text_Component_WO*>(self);auto* text=static_cast<const WString*>(input);
    void* original_font=component->Font;void* font=original_font?original_font:engine::text::Component_Fallback_Font();if(!font)return;
    auto* render=component->Render;
    if(!text) {if(render){Destroy_Text_Record_OZ(render);game_stl::Game_Delete(render,0x50);}component->Render=nullptr;return;}
    if(render) {
        if(!force) {const auto* a=text->c_str();const auto* b=render->Text.c_str();while(*a==*b && *b){++a;++b;}if(*a==*b)return;}
        Destroy_Text_Record_OZ(render);game_stl::Game_Delete(render,0x50);
    }
    const float maximum=component->Style?component->Style->Maximum_Width:0.0f;
    const char* family=engine::ui::Indexed_Component_Font_Name(self);
    String name;game_stl::Construct_Empty(&name);Assign_WO(&name,family,std::strlen(family));
    const float stretch=(1.0f);
    if(component->Shrunk) {
        Release_Cached_Raster_QJ(engine::text::Font_Manager(),component->Font);
        font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&name,component->Style?component->Style->Height:0,1,0,0,stretch);component->Font=font;
    }
    if(maximum!=0.0f && original_font) {
        float measured=engine::ui::Scaled_Component_Text_Width(reinterpret_cast<const std::wstring*>(text),font,component->Scale);
        auto height=component->Style?component->Style->Height:0;
        while(measured>maximum && height>6) {
            Release_Cached_Raster_QJ(engine::text::Font_Manager(),component->Font);--height;
            component->Font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&name,height,1,0,0,stretch);
            const float scale=component->Scale;
            const float width=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(text),component->Font,0);
            const auto multiplier=Read_First_Of_Zeroed_Pair();
            component->Shrunk=1;measured=((static_cast<float>(multiplier)* *engine::ui::Command_Bar_At<float,0x140b28f60>())*scale)*width;
        }
        font=component->Font;
    }
    void* memory=game_stl::Game_New(0x50);
    const auto* style=component->Style;
    component->Render=static_cast<Text_Record_WO*>(memory?Construct_Text_Record_SW(memory,text,font,style?static_cast<std::uint8_t>((style->FlagB>>2)&1):0,style?static_cast<std::uint8_t>((style->FlagA>>3)&1):0,0):nullptr);
    component->Cache=0;
    auto* record=component->Render;auto width=record->Raster?leaf_f::Get_Cached_Value_18(record->Raster):0;
    record=component->Render;component->Width=static_cast<float>(record->Width)/static_cast<float>(width);
    auto height=record->Raster?leaf_f::Get_Cached_Value_1C(record->Raster):0;
    record=component->Render;component->Height=static_cast<float>(record->Height)/static_cast<float>(height);
    component->Frame=*engine::ui::Command_Bar_At<std::uint32_t,0x140b2a8cc>();game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x140352250,leaf::Set_Component_Text_WO);
}

namespace {
struct Ability_Status_WO { std::int32_t State; float Progress; };
struct Button_Image_WO { std::uint8_t Pad00[0x30]; float Alpha; };
static_assert(offsetof(Ability_Status_WO,State)==0);
static_assert(offsetof(Ability_Status_WO,Progress)==4);
static_assert(sizeof(Ability_Status_WO)==8);
static_assert(offsetof(Button_Image_WO,Alpha)==0x30);
void Ability_Image_WO(void* button,void* object,std::int32_t mode) {
    String name;
    auto* result=leaf::Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&name),mode,leaf::GameObject_Get_Effective_Type_OV(object));
    const char* text=reinterpret_cast<String*>(result)->c_str();
    if(mode==0) {
        // signature from call sites 0x140310a27, 0x140310b85, 0x140310cd8: rcx button, rdx text, r8d 0; slot 20.
        Slot_WO<void (*)(void*,const char*,std::uint32_t)>(button,20)(button,text,0);
    } else {
        // signature from call sites 0x140310abe, 0x140310be7, 0x140310d72: rcx button, rdx text; slot 27.
        Slot_WO<void (*)(void*,const char*)>(button,27)(button,text);
    }
    game_stl::Tidy(&name);
    // signature from call sites 0x140310a6e, 0x140310b05, 0x140310bcc, 0x140310c2e, 0x140310d1f, 0x140310db5: rcx only, slots 76 / 82; rax image.
    auto* image=Slot_WO<Button_Image_WO* (*)(void*)>(button,mode?82:76)(button);image->Alpha=0.75f;
}
void Ability_Progress_WO(void* button,float progress,std::uint32_t mode) {
    // signature from call sites 0x140310a87, 0x140310b21, 0x140310c4b, 0x140310c60: rcx button, xmm1 progress, r8d mode; slot 30.
    Slot_WO<void (*)(void*,float,std::uint32_t)>(button,30)(button,progress,mode);
}
}
namespace leaf {
float Update_Ability_Button_WO(void* self,void* button,void* object,std::int32_t ability,std::uint8_t secondary) {
    // signature from call site 0x1403108f6: rcx button, edx 0, r8 original object, r9d original ability; slot 16.
    Slot_WO<void (*)(void*,std::uint32_t,void*,std::int32_t)>(button,16)(button,0,object,ability);
    Ability_Status_WO status{0,1.0f};std::int32_t state=0;float progress=1.0f;
    if(ability && object && GameObject_Get_Effective_Type_OV(object) && Has_Unit_Ability_VO(object,ability)) {
        if(Get_Ability_Recharge_PB(self,object,ability,&status))state=status.State;
        else if(!Can_Perform_Object_Action_VN(object,ability,0,1))state=4;
        else {state=Is_Unit_Ability_Enabled_VU(object,ability,1)?2:1;Is_Ability_Available_VR(object,ability);}
        progress=status.Progress;
    }
    const std::uint32_t mode=secondary?1U:0U;bool image_set=false;float result=0.0f;
    if(state==3) {
        Ability_Image_WO(button,object,static_cast<std::int32_t>(mode));Ability_Progress_WO(button,progress,mode);
        // signature from call sites 0x140310a95 / 0x140310b32: rcx button, edx mode; slot 80 returns image.
        Slot_WO<Button_Image_WO* (*)(void*,std::uint32_t)>(button,80)(button,mode)->Alpha=0.75f;
        image_set=true;result=progress;
    } else if(state==2) {
        Ability_Image_WO(button,object,static_cast<std::int32_t>(mode));image_set=true;
        Ability_Progress_WO(button,1.0f,0);Ability_Progress_WO(button,1.0f,1);
    } else {
        if(!secondary) {
            // signature from call site 0x1403109d1: rcx button, edx 0, r8d 0; slot 20.
            Slot_WO<void (*)(void*,const char*,std::uint32_t)>(button,20)(button,nullptr,0);
        } else {
            // signature from call site 0x1403109df: rcx button, edx 0; slot 27.
            Slot_WO<void (*)(void*,const char*)>(button,27)(button,nullptr);
        }
        Ability_Progress_WO(button,1.0f,mode);
    }
    const bool available=Is_Ability_Available_VR(object,ability);
    auto** vtable=*static_cast<void***>(button);
    if(available) {
        const char* text=statics::String_Element_Or_Null<0x1c0>(static_cast<const std::uint8_t*>(button),0);
        // signature from call sites 0x140310c95 / 0x140310d31: rcx button, rdx returned text; captured slots 28 / 29.
        reinterpret_cast<void (*)(void*,const char*)>(vtable[secondary?29:28])(button,text);
        if(!image_set)Ability_Image_WO(button,object,static_cast<std::int32_t>(mode));
    } else {
        // signature from call sites 0x140310dcb / 0x140310dd3: rcx button, edx 0; captured slots 28 / 29.
        reinterpret_cast<void (*)(void*,const char*)>(vtable[secondary?29:28])(button,nullptr);
    }
    return result;
}
REIMPL_REPLACE(0x1403108b0,leaf::Update_Ability_Button_WO);
}

namespace {
struct Special_UI_WO { std::uint8_t Pad00[0x2041]; std::uint8_t Alternate; std::uint8_t Disabled; std::uint8_t Pad2043[0xd9]; std::int32_t State; std::uint8_t Pad2120[0x9d0]; std::uint8_t Selected; std::uint8_t Pad2AF1[3]; std::uint32_t Object_Id; };
struct Hierarchy_Button_WO { std::uint8_t Pad00[0x88]; void* Hierarchy; std::uint8_t Pad90[0x10]; std::int32_t Index; };
struct Special_Object_WO { std::uint8_t Pad00[0x50]; std::uint32_t Id; std::uint8_t Pad54[4]; std::uint32_t Owner; };
static_assert(offsetof(Special_UI_WO,Alternate)==0x2041);
static_assert(offsetof(Special_UI_WO,Disabled)==0x2042);
static_assert(offsetof(Special_UI_WO,State)==0x211c);
static_assert(offsetof(Special_UI_WO,Selected)==0x2af0);
static_assert(offsetof(Special_UI_WO,Object_Id)==0x2af4);
static_assert(offsetof(Hierarchy_Button_WO,Hierarchy)==0x88);
static_assert(offsetof(Hierarchy_Button_WO,Index)==0xa0);
static_assert(offsetof(Special_Object_WO,Id)==0x50);
static_assert(offsetof(Special_Object_WO,Owner)==0x58);
void Hierarchy_Flag_WO(void* hierarchy,std::int32_t index,std::uint8_t flag) {
    leaf::Forward_Index_Flag_To_Sub_C8_Entry(hierarchy,index,flag);
}
void Hide_Special_Button_WO(void* button,std::uint8_t hidden) {
    // signature from call sites 0x14031a4d6, 0x14031a711, 0x14031a72e, 0x14031a900, 0x14031a90c: rcx button, dl hidden; slot 15. r8 is vtable/target scratch.
    Slot_WO<void (*)(void*,std::uint8_t)>(button,15)(button,hidden);
}
}
namespace leaf {
void Update_Special_Ability_UI_WO(void* self) {
    auto* ui=static_cast<Special_UI_WO*>(self);
    auto* first=reinterpret_cast<Hierarchy_Button_WO*>(leaf_c::Global_Table72_Value(0x37b));
    void* second=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x37c));
    // These widgets belong to the dedicated ability 0x37 panel. EaW
    // can omit the pair while its ordinary unit ability buttons are live.
    if(engine::application::Base_Title() && (!first || !second)) {
        ui->Selected=0;
        ui->Object_Id=0x3fffff;
        return;
    }
    void* hierarchy=first->Hierarchy;auto first_index=first->Index;const auto second_index=static_cast<Hierarchy_Button_WO*>(second)->Index;
    float x=0.0f,y=8.0f;
    if(ui->Alternate) {
        Hide_Special_Button_WO(first,1);Hierarchy_Flag_WO(hierarchy,first_index,0);
        first=reinterpret_cast<Hierarchy_Button_WO*>(leaf_c::Global_Table72_Value(0x1a5));
        Set_Pointer_Slot_RX(first,reinterpret_cast<void*>(0x37),0);Set_Pointer_Slot_RX(first,nullptr,2);
        first_index=first->Index;x=-5.0f;y=0.0f;
    }
    ui->Selected=0;
    auto reset=[&] {ui->Object_Id=0x3fffff;Hide_Special_Button_WO(first,1);Hide_Special_Button_WO(second,1);Hierarchy_Flag_WO(hierarchy,first_index,0);Hierarchy_Flag_WO(hierarchy,second_index,0);};
    if(ui->State!=2 || ui->Disabled){reset();return;}
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());Special_Object_WO* object=nullptr;
    if(ui->Object_Id!=0x3fffff) {
        object=static_cast<Special_Object_WO*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Object_Registry_WO*,0x38>())->Registry,ui->Object_Id));ui->Selected=1;
    }
    if(!object || object->Owner!=static_cast<std::uint32_t>(player)) {
        const float origin[3]={0,0,0};
        auto* matches=static_cast<Firing_List_WO*>(Filter_Objects_KX((*engine::modes::Manager_Field<Object_Registry_WO*,0x38>())->Registry,0x46,player,-1,origin,0.0f,0x7fffffff,-1));
        for(std::int32_t i=0;i<matches->Count;++i) {
            object=static_cast<Special_Object_WO*>(matches->Data[i]);void* type;
            if(static_cast<std::uint32_t>(Get_Usable_Unit_Ability_VX(self,object,&type,0))==0x37) {ui->Selected=1;ui->Object_Id=object->Id;break;}
        }
    }
    if(!ui->Selected || !object){reset();return;}
    Ability_Status_WO status{0,1.0f};std::int32_t state=0;float progress=1.0f;
    if(GameObject_Get_Effective_Type_OV(object) && Has_Unit_Ability_VO(object,0x37)) {
        if(Get_Ability_Recharge_PB(self,object,0x37,&status))state=status.State;
        else if(!Can_Perform_Object_Action_VN(object,0x37,0,1))state=4;
        else {state=Is_Unit_Ability_Enabled_VU(object,0x37,1)?2:1;Is_Ability_Available_VR(object,0x37);}
        progress=status.Progress;
    }
    Hide_Special_Button_WO(first,0);Hide_Special_Button_WO(second,ui->Alternate?1:0);
    const bool active=state==1;if(state==2)progress=0.0f;
    if(ui->Alternate) {
        String name;auto* result=static_cast<String*>(Copy_Entry_String_Or_Empty(engine::ability::Table_As<void>(),&name,0x37));
        // signature from call site 0x14031a77e: rcx button, rdx text, r8d 0; slot 20.
        Slot_WO<void (*)(void*,const char*,std::uint32_t)>(first,20)(first,result->c_str(),0);game_stl::Tidy(&name);
    }else{
        auto target=Slot_WO<void (*)(void*,const char*,std::uint32_t)>(first,20);
        const char* texture=active?statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(first), 0): ::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(first));
        // signature from call sites 0x14031a7dd / 0x14031a7f5: captured slot 20; rcx button, rdx returned text, r8d 0.
        target(first,texture,0);
        // signature from call site 0x14031a803: rcx button, dl !active; slot 16.
        Slot_WO<void (*)(void*,std::uint8_t)>(first,16)(first,static_cast<std::uint8_t>(!active));
    }
    if(ui->Alternate) {
        // signature from call site 0x14031a81e: rcx button, xmm1 progress, r8d 0; slot 30.
        Slot_WO<void (*)(void*,float,std::uint32_t)>(first,30)(first,progress,0);
    }else Set_Component_Progress_CB(second,progress);
    const float transform[12]={1,0,0,x,0,1,0,0,0,0,1,y};
    Hierarchy_Flag_WO(hierarchy,first_index,1);
    leaf::Store_Record_Via_Field_C8_R(hierarchy,first_index,transform);
    if(ui->Alternate)Hierarchy_Flag_WO(hierarchy,second_index,0);
    else {Hierarchy_Flag_WO(hierarchy,second_index,1);leaf::Store_Record_Via_Field_C8_R(hierarchy,second_index,transform);}
}
REIMPL_REPLACE(0x14031a450,leaf::Update_Special_Ability_UI_WO);
}

namespace {
struct Object_Button_UI_WO { std::uint8_t Pad00[0x2042]; std::uint8_t Special_Mode; std::uint8_t Pad2043[0xd9]; std::uint32_t State; std::uint8_t Pad2120[0x30]; void* Cost_Context; std::uint8_t Pad2158[0x54]; std::uint8_t Icon_Variant; };
struct Button_Object_WO { std::uint8_t Pad00[0xf0]; std::int32_t Id; std::uint8_t PadF4[0x5e4]; String* Tags; std::int32_t Tag_Count; std::uint8_t Pad6E4[0x113c]; String Texture; };
struct Button_Player_WO { std::uint8_t Pad00[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x20]; float Credits; std::uint8_t Pad74[0x32c]; void* Cost_Modifier; };
struct Button_Mode_WO { std::uint8_t Pad00[0x18]; void* Population; };
static_assert(offsetof(Object_Button_UI_WO,Special_Mode)==0x2042);
static_assert(offsetof(Object_Button_UI_WO,State)==0x211c);
static_assert(offsetof(Object_Button_UI_WO,Cost_Context)==0x2150);
static_assert(offsetof(Object_Button_UI_WO,Icon_Variant)==0x21ac);
static_assert(offsetof(Button_Object_WO,Id)==0xf0);
static_assert(offsetof(Button_Object_WO,Tags)==0x6d8);
static_assert(offsetof(Button_Object_WO,Tag_Count)==0x6e0);
static_assert(offsetof(Button_Object_WO,Texture)==0x1820);
static_assert(offsetof(Button_Player_WO,Id)==0x4c);
static_assert(offsetof(Button_Player_WO,Credits)==0x70);
static_assert(offsetof(Button_Player_WO,Cost_Modifier)==0x3a0);
static_assert(offsetof(Button_Mode_WO,Population)==0x18);
}
namespace leaf {
void* Update_Object_Button_WO(void* self,void* input,std::int32_t* index,std::uint8_t enabled,std::int32_t last,std::int32_t stride,std::uint8_t allowed) {
    if(*index>last)return nullptr;
    auto* ui=static_cast<Object_Button_UI_WO*>(self);auto* object=static_cast<Button_Object_WO*>(input);
    String texture;leaf::Copy_String_Construct(&texture,&object->Texture);
    auto* player=static_cast<Button_Player_WO*>(Current_Pointer(::players::Primary_Field<void>()));
    void* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(*index));std::int32_t cost;
    if(ui->State-2U<=1U) {
        if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(object),0x2a,-1))
            cost=Scaled_Tactical_Cost_QB(object,Current_Pointer(::players::Primary_Field<void>()));
        else {
            auto* current=static_cast<Button_Player_WO*>(Current_Pointer(::players::Primary_Field<void>()));
            if(current->Cost_Modifier) cost=Round_Float_To_Int(Modified_Object_Cost_QL(current->Cost_Modifier,object));
            else cost=Int32_9F8_Or_9FC_Entry(object);
        }
    }else cost=static_cast<std::int32_t>(Get_Type_Cost_VS(object,ui->Cost_Context));
    std::int32_t variant=ui->Icon_Variant?1:0;
    if(ui->Special_Mode && reimpl::original<const char* (*)(void*,std::int32_t)>(0x14034be00)(button,2)) {
        const auto count=object->Tag_Count;
        for(std::int32_t i=0;i<count;++i) if(object->Tags[i].Size==13 && std::memcmp(object->Tags[i].c_str(),"DUMMY_UPGRADE",13)==0){variant=2;break;}
    }
    // signature from call site 0x140309c87: rcx button, rdx texture, r8d 0; slot 20.
    Slot_WO<void (*)(void*,const char*,std::uint32_t)>(button,20)(button,texture.Size?texture.c_str():reimpl::at<char>(0x140800888),0);
    // signature from call site 0x140309c95: rcx button, edx 0; slot 15.
    Slot_WO<void (*)(void*,std::uint32_t)>(button,15)(button,0);
    Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>(object->Id)),0);
    auto label=Slot_WO<void (*)(void*,const char*)>(button,22);
    const char* text=reimpl::original<const char* (*)(void*,std::int32_t)>(0x14034be00)(button,variant);
    // signature from call site 0x140309cbd: captured slot 22, rcx button, rdx returned text.
    label(button,text);
    // signatures from call sites 0x140309ccb, 0x140309cd9, 0x140309ce7: rcx button, edx 0; slots 27,28,29.
    Slot_WO<void (*)(void*,const char*)>(button,27)(button,nullptr);
    Slot_WO<void (*)(void*,const char*)>(button,28)(button,nullptr);
    Slot_WO<void (*)(void*,const char*)>(button,29)(button,nullptr);
    // signature from call site 0x140309d03: rcx button, xmm1 1.0, r8d 1; slot 30.
    Slot_WO<void (*)(void*,float,std::uint32_t)>(button,30)(button,1.0f,1);
    bool available=true;
    if(!ui->Special_Mode && Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0)) {
        auto* mode=static_cast<Button_Mode_WO*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
        available=Population_Has_Capacity_PL(mode->Population,object,player->Id,1);
    }
    bool affordable=true;
    if(static_cast<float>(cost)>player->Credits && !Flag62_Zero_Or_Global_Byte(player))affordable=false;
    const bool bright=affordable && enabled && allowed && available;
    // signature from call site 0x140309d84: rcx button, edx disabled; slot 16.
    Slot_WO<void (*)(void*,std::uint32_t)>(button,16)(button,bright?0U:1U);
    // signature from call site 0x140309d9b: rcx button, xmm1 1.0, r8d 0; slot 30.
    Slot_WO<void (*)(void*,float,std::uint32_t)>(button,30)(button,1.0f,0);
    // signature from call site 0x140309db0: rcx button, edx 0, r8d 1, r9d 0; slot 41.
    Slot_WO<void (*)(void*,std::uint32_t,std::uint32_t,std::uint32_t)>(button,41)(button,0,1,0);
    Set_Comparison_Label_WD(self,button,cost,object,static_cast<std::uint8_t>(allowed && available),0);
    std::uintptr_t state;
    if(!bright) {
        float color[4];engine::graphics::Color_Constructor<float* (*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,128,128,128,255);
        // signature from call site 0x140309e3f: rcx button, rdx color; slot 2, result ignored.
        Slot_WO<void (*)(void*,const float*)>(button,2)(button,color);

        state=!available?1U:!affordable?2U:allowed?3U:0U;
    }else state=allowed?3U:0U;
    Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(state),2);
    *index=static_cast<std::int32_t>(static_cast<std::uint32_t>(*index)+static_cast<std::uint32_t>(stride));
    game_stl::Tidy(&texture);return button;
}
REIMPL_REPLACE(0x140309af0,leaf::Update_Object_Button_WO);
}

namespace engine::ai {
bool Planet_Callback_6d95a0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Context_WO(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_66aa70(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Count_Eligible_Default_WO(p,in,const_cast<double*>(out)))!=0;}
}
