#include "game/text/line_wrap.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/ui/component_lifetime.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"

#include "game/lua/script/binding_names.hpp"
#include "game/lua/script/callback_names.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/statics/static_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/render/weather_system.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/renderable.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/render_references.hpp"
#include "game/render/device_cursor.hpp"
#include "game/timing/application_timer.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/display_enumeration.hpp"
#include "game/render/window_collection.hpp"
#include "game/render/window_state.hpp"
#include "game/render/model_access.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include <cmath>
#include <windows.h>
#include "game/render/device.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"

namespace {
// Original names unknown. Layouts below come from the named routines' loads/stores.
struct CommandOwner { std::uint8_t Pad[0x2028]; void** Widget; };
static_assert(offsetof(CommandOwner,Widget)==0x2028);
struct PlayerId { std::uint8_t Pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(PlayerId,Id)==0x4c);
struct ObjectOwner { std::uint8_t Pad[0x58]; std::int32_t Player; };
static_assert(offsetof(ObjectOwner,Player)==0x58);
struct ScriptMember { std::uint8_t Pad[0x120]; void* Value; };
static_assert(offsetof(ScriptMember,Value)==0x120);
struct Retreat { std::uint8_t Pad[0x18]; std::int32_t State,Player; };
static_assert(offsetof(Retreat,State)==0x18);
static_assert(offsetof(Retreat,Player)==0x1c);
struct RetreatMode { std::uint8_t Pad[0x28]; void* Deferred; std::uint8_t Pad30[0x70]; std::uint8_t Story[8]; };
static_assert(offsetof(RetreatMode,Deferred)==0x28);
static_assert(offsetof(RetreatMode,Story)==0xa0);
struct TypeLink { void* Name; TypeLink* Next; };
static_assert(offsetof(TypeLink,Next)==8);
struct ParticleNode { std::uint8_t Pad[0xd0]; void* Particle; };
static_assert(offsetof(ParticleNode,Particle)==0xd0);
struct TypeLabels { std::uint8_t Pad[0x1880]; DynamicVectorClass<game_stl::String> Normal,Alternate; };
static_assert(offsetof(TypeLabels,Normal)==0x1880);
static_assert(offsetof(TypeLabels,Alternate)==0x1898);
struct LabelOwner { std::uint8_t Pad[0x560]; std::uint8_t Normal[0x78],Alternate[0x18]; };
static_assert(offsetof(LabelOwner,Normal)==0x560);
static_assert(offsetof(LabelOwner,Alternate)==0x5d8);
// MSVC map nodes; the nil flag and payload are common to these instantiations.
struct TreeNode { TreeNode *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; std::uint32_t Key; std::uint8_t Pad24[4]; void* Value; };
static_assert(offsetof(TreeNode,Nil)==0x19);
static_assert(offsetof(TreeNode,Key)==0x20);
static_assert(offsetof(TreeNode,Value)==0x28);
TreeNode* Next_Node_ZG(TreeNode* node) {
    if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; }
    else { auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    return node;
}
struct EvaluatorMap { std::uint8_t Pad[0x98]; std::uint32_t First,Second; TreeNode* Head; };
static_assert(offsetof(EvaluatorMap,First)==0x98);
static_assert(offsetof(EvaluatorMap,Second)==0x9c);
static_assert(offsetof(EvaluatorMap,Head)==0xa0);
std::int32_t Player_Count_ZG() { return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3); }
}
namespace leaf {
std::uintptr_t Reset_Command_Widget_ZG(void* self) {
    auto* owner=static_cast<CommandOwner*>(self);
    if(!owner->Widget) Ensure_Command_Widget_YV(self);
    void* widget=*owner->Widget;
    // Signature from call site 0x14030a8dc: rcx receiver, edx zero.
    (*static_cast<void(***)(void*,std::uint32_t)>(widget))[0x78/8](widget,0);
    widget=*owner->Widget;
    // Signature from call site 0x14030a8f7: xmm1=0, r8d=0; r9 is volatile after slot 15.
    return (*static_cast<std::uintptr_t(***)(void*,float,std::uint32_t,std::uintptr_t)>(widget))[0xf0/8](widget,0.0f,0,0);
}
REIMPL_REPLACE(0x14030a8b0,leaf::Reset_Command_Widget_ZG);

void Update_Selected_Sell_Button_ZG(void* widget) {
    // Data-table callback at 0x140a19000; target is void (leaf_za).
    if(!widget)return;
    auto* object=reinterpret_cast<ObjectOwner*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));
    if(object && object->Player==static_cast<PlayerId*>(Current_Pointer(::players::Primary_Field<void>()))->Id)
        Update_Sell_Button_ZA(engine::ui::Command_Bar_At<void,0x140b27f60>(),object);
}
REIMPL_REPLACE(0x140347170,leaf::Update_Selected_Sell_Button_ZG);
extern "C" void* Owned_Named_Method_140347170() noexcept {return reinterpret_cast<void*>(&leaf::Update_Selected_Sell_Button_ZG);}

std::uint8_t Save_Script_Member_ZG(void* self,void* script,void* writer) {
    auto* w=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t result=static_cast<std::uint8_t>(w->Begin_Chunk(0)&1);
    result&=static_cast<std::uint8_t>(Save_Script_Owner_YW(self,script,writer));
    result&=static_cast<std::uint8_t>(w->End_Chunk()); result&=static_cast<std::uint8_t>(w->Begin_Chunk(1));
    result&=static_cast<std::uint8_t>(Save_Script_Value_YQ(writer,static_cast<ScriptMember*>(self)->Value,script));
    return static_cast<std::uint8_t>(result&static_cast<std::uint8_t>(w->End_Chunk()));
}
REIMPL_REPLACE(0x1406d0530,leaf::Save_Script_Member_ZG);

void Spawn_Named_Panel_Model_ZG(void* self,const void* name,const float* position) {
    game_stl::String text;
    leaf::Copy_String_Construct(&text,name);
    char upper[1024];
    if(text.Size<1024) {
        std::strcpy(upper,text.c_str());
        foundation::Uppercase(upper);
        leaf::Assign_String_TA(&text,upper,std::strlen(upper));
    }
    const auto id=crc32_bytes_Entry(text.c_str(),static_cast<std::uint32_t>(std::strlen(text.c_str())),0);
    Spawn_Panel_Model_YW(self,id,position,nullptr);
    if(text.Capacity>=16)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
REIMPL_REPLACE(0x140355b80,leaf::Spawn_Named_Panel_Model_ZG);

std::uint32_t Complete_Retreat_ZG(void* self) {
    auto* retreat=static_cast<Retreat*>(self);
    if(retreat->Player==-1 || retreat->State!=3)return 0;
    auto mode=[] {return *engine::modes::Manager_Field<RetreatMode*,0x38>();};
    Post_Generic_Story_Trigger_UR(mode()->Story,"retreat_complete");
    if(mode()->Deferred)End_All_Deferred_Pairs_YV(mode()->Deferred,0);
    std::uint32_t result=0;
    for(std::int32_t i=0;i<Player_Count_ZG();++i) {
        auto* player=::players::Native_Index_Lookup<PlayerId*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
        if(player->Id==retreat->Player)continue;
        if(player->Id!=Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>()) && player->Id!=leaf::Get_Child_Value_4_Or_Minus_One_O(engine::modes::Manager_Field<void,0x0>()))continue;
        if(leaf_f::Get_Flag_Is_One(reinterpret_cast<leaf_f::FlagTableOwner*>(player),retreat->Player) && ::leaf::Lookup_Through_Inner_Value(engine::modes::Manager_Field<void,0x0>(),12,player->Id)==1)result=1;
    }
    return result;
}
REIMPL_REPLACE(0x140340750,leaf::Complete_Retreat_ZG);

void Set_Hierarchy_Particle_Transition_ZG(void* self,const char* prefix,float value,float duration) {
    const auto length=static_cast<std::int32_t>(std::strlen(prefix));
    const float color[4]={value,value,value,value};
    const auto count=engine::graphics::Hierarchy_Count_As<std::int32_t>(self);
    for(std::int32_t i=0;i<count;++i) {
        void* child=Pair16_Value_At(self,i);if(!child)continue;
        // Signatures from call sites 0x1402666bc/6da and 0x14026670b: only rcx is defined.
        auto chain=[&] {return (*static_cast<TypeLink*(***)(void*)>(child))[4](child);};
        bool particle=false,group=false;
        for(auto* link=chain();link;link=link->Next)if(link==engine::graphics::Emitter_Type<TypeLink>()){particle=true;break;}
        for(auto* link=chain();link;link=link->Next)if(link==engine::graphics::Hierarchy_Type<TypeLink>()){group=true;break;}
        if(particle) {
            const char* name=(*static_cast<const char*(***)(void*)>(child))[6](child);
            if(foundation::Compare_Case_Insensitive_Bounded(name,prefix,static_cast<std::size_t>(static_cast<std::int64_t>(length)))==0)
                Set_Particle_Transition_YV(static_cast<ParticleNode*>(child)->Particle,4,color,duration);
        }else if(group)Set_Hierarchy_Particle_Transition_ZG(child,prefix,value,duration);
    }
}
REIMPL_REPLACE(0x140266630,leaf::Set_Hierarchy_Particle_Transition_ZG);

void Create_Localized_Type_Labels_ZG(void* self,void* type,std::uint8_t alternate) {
    if(!type)return;
    game_stl::WString text; text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    auto* labels=static_cast<TypeLabels*>(type);
    auto* list=&labels->Normal;
    if(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) && &labels->Alternate!=nullptr && labels->Alternate.ActiveCount!=0)list=&labels->Alternate;
    for(std::int32_t i=0;i<list->ActiveCount;++i) {
        Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),list->Vector[i].c_str(),&text);
        void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(alternate?0x1ee:0x1e7));
        auto* owner=static_cast<LabelOwner*>(self);
        Create_Wrapped_Text_YY(self,widget,&text,alternate?owner->Alternate:owner->Normal,nullptr,1,0,0,0,0);
    }
    if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}
REIMPL_REPLACE(0x1402de200,leaf::Create_Localized_Type_Labels_ZG);

std::uint8_t Save_Evaluator_Map_ZG(void* self,void* writer,std::uint8_t mode) {
    auto* s=static_cast<EvaluatorMap*>(self);auto* w=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t result=static_cast<std::uint8_t>(PerceptualEvaluatorClass_Save_NQ(self,writer,mode));
    result&=static_cast<std::uint8_t>(w->Begin_Chunk(0x10000));result&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0));result&=static_cast<std::uint8_t>(w->Write(&s->First,4,nullptr));result&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    result&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1));result&=static_cast<std::uint8_t>(w->Write(&s->Second,4,nullptr));result&=static_cast<std::uint8_t>(w->End_Micro_Chunk());result&=static_cast<std::uint8_t>(w->End_Chunk());
    result&=static_cast<std::uint8_t>(w->Begin_Chunk(0x10001));
    for(auto* n=s->Head->Left;n!=s->Head;n=Next_Node_ZG(n)) {
        result&=static_cast<std::uint8_t>(w->Begin_Chunk(0x10003));w->Write(&n->Key,4,nullptr);result&=static_cast<std::uint8_t>(w->End_Chunk());
        result&=static_cast<std::uint8_t>(w->Begin_Chunk(0x10002));Save_Value_Map_YX(&n->Value,writer);result&=static_cast<std::uint8_t>(w->End_Chunk());
    }
    return static_cast<std::uint8_t>(result&static_cast<std::uint8_t>(w->End_Chunk()));
}
REIMPL_REPLACE(0x14064ee60,leaf::Save_Evaluator_Map_ZG);
}

namespace {
// Refcount slots on Lua values: signature from call sites 0x1405fde27..0x1405fdfb3,
// rcx only. These are AddRef/Release, rather than deleting-destructor slots.
void Ref_ZG(void* object) { (*static_cast<void(***)(void*)>(object))[0](object); }
void Unref_ZG(void* object) { (*static_cast<void(***)(void*)>(object))[1](object); }
struct CommandTypes { std::uint8_t Pad[0x60]; game_stl::Vector<void*> Types; std::uint8_t Pad78[0x18]; game_stl::Vector<std::uint32_t> Ids; std::uint8_t PadA8[0x48]; void* Renderable; };
static_assert(offsetof(CommandTypes,Types)==0x60);
static_assert(offsetof(CommandTypes,Ids)==0x90);
static_assert(offsetof(CommandTypes,Renderable)==0xf0);
struct RefTable { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Values; };
static_assert(offsetof(RefTable,Values)==0x10);
struct PanelRow {
 std::uint8_t Pad[0x20];void* Buttons[3];std::uint8_t Pad38[0x10];void* Item48;std::uint8_t Pad50[8];void* Item58;std::uint8_t Pad60[0x28];void* Item88;void* Item90;std::uint8_t Pad98[0x48];void* ItemE0;void* ItemE8;void* ItemF0;void* ItemF8;void* Item100;void* Item108;void* Item110;void* Item118;std::uint8_t Pad120[0x10];void* Item130;void* Item138;std::uint8_t Pad140[8];void* Pair148[2];void* Item158;void* Item160;void* Item168;std::uint8_t Pad170[0x18];
};
static_assert(sizeof(PanelRow)==0x188);
static_assert(offsetof(PanelRow,Buttons)==0x20);
static_assert(offsetof(PanelRow,Item48)==0x48);
static_assert(offsetof(PanelRow,Item58)==0x58);
static_assert(offsetof(PanelRow,Item88)==0x88);
static_assert(offsetof(PanelRow,Item90)==0x90);
static_assert(offsetof(PanelRow,ItemE0)==0xe0);
static_assert(offsetof(PanelRow,ItemE8)==0xe8);
static_assert(offsetof(PanelRow,ItemF0)==0xf0);
static_assert(offsetof(PanelRow,ItemF8)==0xf8);
static_assert(offsetof(PanelRow,Item100)==0x100);
static_assert(offsetof(PanelRow,Item108)==0x108);
static_assert(offsetof(PanelRow,Item110)==0x110);
static_assert(offsetof(PanelRow,Item118)==0x118);
static_assert(offsetof(PanelRow,Item130)==0x130);
static_assert(offsetof(PanelRow,Item138)==0x138);
static_assert(offsetof(PanelRow,Pair148)==0x148);
static_assert(offsetof(PanelRow,Item158)==0x158);
static_assert(offsetof(PanelRow,Item160)==0x160);
static_assert(offsetof(PanelRow,Item168)==0x168);
struct TextNode { TextNode *Next,*Prev;game_stl::String Text; std::uint8_t Pad30[0x18];void* Widget; };
static_assert(offsetof(TextNode,Next)==0);
static_assert(offsetof(TextNode,Prev)==8);
static_assert(offsetof(TextNode,Text)==0x10);
static_assert(offsetof(TextNode,Widget)==0x48);
struct GUIPair {void* First;void* Second;};
static_assert(offsetof(GUIPair,Second)==8);
struct GUIOwner {
 std::uint8_t Pad[0x640];TreeNode* Widgets;std::uint8_t Pad648[0x798];PanelRow* Rows;std::int32_t RowCount;std::uint8_t PadDec[0x1cc];void* Panels[5];std::uint8_t PadFE0[0x150];DynamicVectorClass<void*> First,Second;std::uint8_t Pad1160[0xe98];TreeNode* FirstPairs;std::uint64_t FirstSize;TreeNode* SecondPairs;std::uint8_t Pad2010[0xc0];void* Item20d0;void* Item20d8;std::uint8_t Pad20e0[0x3c];std::int32_t Active;std::uint8_t Pad2120[0xa8];void* TenWidgets[10];std::uint8_t Pad2218[0x481];std::uint8_t Disabled;std::uint8_t Pad269A[0x45e];TextNode* TextHead;std::uint64_t TextSize;
};
static_assert(offsetof(GUIOwner,Widgets)==0x640);
static_assert(offsetof(GUIOwner,Rows)==0xde0);
static_assert(offsetof(GUIOwner,RowCount)==0xde8);
static_assert(offsetof(GUIOwner,Panels)==0xfb8);
static_assert(offsetof(GUIOwner,First)==0x1130);
static_assert(offsetof(GUIOwner,Second)==0x1148);
static_assert(offsetof(GUIOwner,FirstPairs)==0x1ff8);
static_assert(offsetof(GUIOwner,SecondPairs)==0x2008);
static_assert(offsetof(GUIOwner,Item20d0)==0x20d0);
static_assert(offsetof(GUIOwner,Item20d8)==0x20d8);
static_assert(offsetof(GUIOwner,Active)==0x211c);
static_assert(offsetof(GUIOwner,TenWidgets)==0x21c8);
static_assert(offsetof(GUIOwner,Disabled)==0x2699);
static_assert(offsetof(GUIOwner,TextHead)==0x2af8);
static_assert(offsetof(GUIOwner,TextSize)==0x2b00);
// Signature from call sites 0x1403017ea..0x140301cd6: rcx and xmm1 only.
void Update_Widget_ZG(void* widget,float delta) {(*static_cast<void(***)(void*,float)>(widget))[11](widget,delta);}
struct PostLoadType {std::uint8_t Pad[0x23e8];float Refresh;};
static_assert(offsetof(PostLoadType,Refresh)==0x23e8);
struct PostLoadInfo {std::uint8_t Pad[0x2c8];std::uint8_t Refresh;};
static_assert(offsetof(PostLoadInfo,Refresh)==0x2c8);
struct Charge {std::uint8_t Pad[8];std::uint8_t Guard[8];std::uint8_t Pad10[0x384];std::int32_t State;};
static_assert(offsetof(Charge,Guard)==8);
static_assert(offsetof(Charge,State)==0x394);
struct PostLoadObject {std::uint8_t Pad[0x5c];float Health;std::uint8_t Pad60[0x58];PostLoadInfo* Info;std::uint8_t PadC0[0x40];Charge* ChargeState;std::uint8_t Pad108[0x170];void** Behaviors;std::uint8_t Pad280[8];std::int8_t BehaviorCount;std::uint8_t Pad289[0xf];PostLoadType* Type;void* Model;std::uint8_t Pad2A8[0x28];DynamicVectorClass<void*>* Links;std::uint8_t Pad2d8[0x5d];std::int8_t Team;std::uint8_t Pad336[0x69];std::uint8_t Flag;};
static_assert(offsetof(PostLoadObject,Health)==0x5c);
static_assert(offsetof(PostLoadObject,Info)==0xb8);
static_assert(offsetof(PostLoadObject,ChargeState)==0x100);
static_assert(offsetof(PostLoadObject,Behaviors)==0x278);
static_assert(offsetof(PostLoadObject,BehaviorCount)==0x288);
static_assert(offsetof(PostLoadObject,Type)==0x298);
static_assert(offsetof(PostLoadObject,Model)==0x2a0);
static_assert(offsetof(PostLoadObject,Links)==0x2d0);
static_assert(offsetof(PostLoadObject,Team)==0x335);
static_assert(offsetof(PostLoadObject,Flag)==0x39f);
}
namespace leaf {
void Remove_Type_From_Command_ZG(void* self,void* type) {
 auto* s=static_cast<CommandTypes*>(self);
 if(s->Types.Last!=s->Types.First)for(std::uint32_t i=0;i<static_cast<std::uint64_t>(s->Types.Last-s->Types.First);++i) {
  if(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(s->Types.First[i]))!=type)continue;
  auto* last=s->Types.Last;
  for(auto* p=s->Types.First+i+1;p!=last;++p) {
   if(p[-1]!=*p){if(p[-1])Unref_ZG(p[-1]);p[-1]=*p;if(*p)Ref_ZG(*p);}
  }
  last=s->Types.Last;if(last[-1]){Unref_ZG(last[-1]);last=s->Types.Last;}s->Types.Last=last-1;
  auto* destination=s->Ids.First+i;std::memmove(destination,destination+1,static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(s->Ids.Last)-reinterpret_cast<std::uintptr_t>(destination+1)));--s->Ids.Last;
 }
 void* renderType=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Renderable));
 void* wrapped=Create_Type_Wrapper_YD(type,renderType);void* args=nullptr;
 if(wrapped) {
  Ref_ZG(wrapped);auto* table=static_cast<RefTable*>(static_cast<void*>(luascript::Alloc_Lua_Table()));
  Ref_ZG(wrapped);void* temporary=wrapped;
  if(table->Values.Last==table->Values.End)Insert_Ref_Vector_TB(&table->Values,table->Values.Last,&temporary);
  else {*table->Values.Last=wrapped;Ref_ZG(wrapped);++table->Values.Last;}
  Unref_ZG(wrapped);args=table;if(table)Ref_ZG(table);
 }
 Invoke_GUI_Command_YV(self,4,args,0);Queue_Sole_Reference_UQ(&args,0,0,0);
 if((reinterpret_cast<std::uintptr_t>(s->Types.Last)-reinterpret_cast<std::uintptr_t>(s->Types.First)&~std::uintptr_t{7})==0)Invoke_GUI_Command_YV(self,7,nullptr,0);
 if(args)Unref_ZG(args);if(wrapped)Unref_ZG(wrapped);
}
REIMPL_REPLACE(0x1405fdd90,leaf::Remove_Type_From_Command_ZG);


void Update_GUI_Elements_ZG(void* self,float delta) {
 auto* s=static_cast<GUIOwner*>(self);if(!s->Active)return;
 Update_Timed_Text_YX(self,delta);if(s->Disabled)return;
 auto now=engine::timing::Clock_Ticks();float elapsed=static_cast<float>(now-engine::timing::Clock_Origin())/1000.0f;
 float change=elapsed-engine::ui::GUI_Elapsed_Seconds();float step=change<0?0:change;engine::ui::GUI_Elapsed_Seconds()=elapsed;
 for(auto* n=s->Widgets->Left;n!=s->Widgets;n=Next_Node_ZG(n))Update_Widget_ZG(n->Value,step);
 for(std::int32_t i=0;i<s->RowCount;++i) {
  auto* row=&s->Rows[i];for(void* widget:row->Buttons)Update_Widget_ZG(widget,delta);
  Update_Widget_ZG(row->ItemE8,delta);Update_Widget_ZG(row->Item118,delta);Update_Widget_ZG(row->ItemF0,delta);Update_Widget_ZG(row->ItemF8,delta);Update_Widget_ZG(row->Item100,delta);Update_Widget_ZG(row->Item108,delta);Update_Widget_ZG(row->Item110,delta);Update_Widget_ZG(row->Item130,delta);Update_Widget_ZG(row->Item90,delta);Update_Widget_ZG(row->ItemE0,delta);Update_Widget_ZG(row->Item58,delta);Update_Widget_ZG(row->Item88,delta);Update_Widget_ZG(row->Item48,delta);Update_Widget_ZG(row->Item138,delta);
  Update_Widget_ZG(row->Item158,delta);Update_Widget_ZG(row->Item160,delta);Update_Widget_ZG(row->Item168,delta);for(void* widget:row->Pair148)Update_Widget_ZG(widget,delta);
 }
 for(auto* n=s->FirstPairs->Left;n!=s->FirstPairs;n=Next_Node_ZG(n)){auto* pair=static_cast<GUIPair*>(n->Value);if(pair->First)Update_Widget_ZG(pair->First,delta);if(pair->Second)Update_Widget_ZG(pair->Second,delta);}
 for(auto* n=s->SecondPairs->Left;n!=s->SecondPairs;n=Next_Node_ZG(n)){auto* pair=static_cast<GUIPair*>(n->Value);if(pair->First)Update_Widget_ZG(pair->First,delta);if(pair->Second)Update_Widget_ZG(pair->Second,delta);}
 for(void* widget:s->TenWidgets)if(widget)Update_Widget_ZG(widget,delta);
 if(s->Item20d0)Update_Widget_ZG(s->Item20d0,delta);if(s->Item20d8)Update_Widget_ZG(s->Item20d8,delta);
 for(auto i:{0,2,4})if(s->Panels[i])(*static_cast<void(***)(void*,float)>(s->Panels[i]))[7](s->Panels[i],delta);
 for(std::int32_t i=0;i<s->First.ActiveCount;++i)Update_Widget_ZG(s->First.Vector[i],delta);
 for(std::int32_t i=0;i<s->Second.ActiveCount;++i)Update_Widget_ZG(s->Second.Vector[i],delta);
 Update_Timed_Models_RU(engine::graphics::Radar_Field<void,0x0>(),delta);Update_Pulse_Components_RU(self,delta);Update_Station_Rotation_NL(self,delta,0);
 for(auto* n=s->TextHead->Next;n!=s->TextHead;) {
  if(!n->Widget){auto* next=n->Next;n->Prev->Next=next;n->Next->Prev=n->Prev;--s->TextSize;game_stl::Tidy(&n->Text);game_stl::Game_Delete(n,0x50);n=next;}
  else{Update_Widget_ZG(n->Widget,delta);n=n->Next;}
 }
}
REIMPL_REPLACE(0x140301750,leaf::Update_GUI_Elements_ZG);

std::uintptr_t Post_Load_Object_ZG(void* self,std::uint8_t mode) {
 auto* s=static_cast<PostLoadObject*>(self);
 // Signature from call site 0x1403a0979: rcx behavior, rdx object, r8b mode.
 for(std::int32_t i=0;i<s->BehaviorCount;++i){void* b=s->Behaviors[static_cast<std::int8_t>(i)];(*static_cast<void(***)(void*,void*,std::uint8_t)>(b))[10](b,self,mode);}
 auto* links=s->Links;if(links)for(std::int32_t i=0;i<links->ActiveCount;++i){if(links->Vector[i]){tiny::Set_Dword_Field<0x18>(links->Vector[i],i);links=s->Links;}}
 if(s->ChargeState){static_cast<void>(s->ChargeState->Guard);tiny::Do_Nothing();auto state=s->ChargeState->State;
  if(s->Model){Set_Model_Item_Flags_UU(s->Model,engine::graphics::model_names::Buildup,state<=0?1:0);if(s->Model)Set_Model_Item_Flags_UU(s->Model,engine::graphics::model_names::Charged,state>=0?1:0);}}
 s->Health=Get_Modified_Speed_RJ(s->Type,self)*s->Health;Set_Object_Health_Clamped(self,s->Health);Update_Damage_Animation_YE(self);
 if(s->Team!=-1 && s->Info && s->Info->Refresh)GameObjectClass_Refresh_Model_YW(self);
 if(!s->Flag){s->Flag=0;if(s->Model)Remove_Attached_Model_PT(self);}
 for(std::int32_t i=0;i<2;++i)if(static_cast<std::int32_t>(collision::Type_Behavior_Index(s->Type,static_cast<std::int32_t>(i)))==0x20){Append_Radius_Object_JC(self);break;}
 if(s->Type->Refresh>0){Append_Radius_Object_JC(self);if(s->Model)Set_Visibility_State_VS(s->Model,7,1);}
 void* modeObject=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from tail call site 0x1403a0b65: only rcx defined after prior calls.
 return (*static_cast<std::uintptr_t(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(modeObject))[30](modeObject,0,0,0);
}
REIMPL_REPLACE(0x1403a0930,leaf::Post_Load_Object_ZG);
}

namespace {
// Window's swap chain is the receiver of IDirect3DSwapChain9 slot 5.
struct RenderWindow { HWND Window;std::uint8_t Pad[0x28];IDirect3DSwapChain9* SwapChain; };
static_assert(offsetof(RenderWindow,Window)==0);
static_assert(offsetof(RenderWindow,SwapChain)==0x30);
}
namespace leaf {

}

namespace {
struct ScreenTextEntry {std::uint8_t Pad[0x10];game_stl::String Key;};
static_assert(offsetof(ScreenTextEntry,Key)==0x10);
struct ScreenTextOwner {std::uint8_t Pad[0xff8];float Width;std::uint8_t PadFFC[0x174];ScreenTextEntry** Entries;std::int32_t Count;};
static_assert(offsetof(ScreenTextOwner,Width)==0xff8);
static_assert(offsetof(ScreenTextOwner,Entries)==0x1170);
static_assert(offsetof(ScreenTextOwner,Count)==0x1178);
struct DisplayType {std::uint8_t Pad[0x140];game_stl::WString Display;std::uint8_t Pad160[0x16c0];game_stl::String Icon;};
static_assert(offsetof(DisplayType,Display)==0x140);
static_assert(offsetof(DisplayType,Icon)==0x1820);
struct TooltipOwner {std::uint8_t Pad[0x560];DynamicVectorClass<void*> Items;std::uint8_t Pad578[0x25e0];std::uint8_t Enabled;};
static_assert(offsetof(TooltipOwner,Items)==0x560);
static_assert(offsetof(TooltipOwner,Enabled)==0x2b58);
void* Template_ZG(std::int32_t id){return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));}
const float* Widget_Size_ZG(void* widget){return static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget));}
const float* Widget_Origin_ZG(void* widget){return static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(widget));}
void Append_Widget_ZG(DynamicVectorClass<void*>* items,void* widget){
 const std::int32_t capacity=items->VectorMax;
 if(items->ActiveCount>=capacity){const std::int32_t increment=capacity/10<10?10:capacity/10;leaf::Resize_Pointer_Vector_BV(items,static_cast<std::uint32_t>(capacity+increment),0,1);}
 items->Vector[items->ActiveCount]=widget;++items->ActiveCount;
}
void Set_Image_ZG(void* widget,const char* image){
 // Signatures from call sites 0x1402eeeba/ed2 and 0x1402f399e/9b3:
 // rcx,rdx,r8d for image; rcx,xmm1 for scale (rdx holds the vtable scratch).
 (*static_cast<void(***)(void*,const char*,std::uint32_t)>(widget))[20](widget,image,0);
 (*static_cast<void(***)(void*,float)>(widget))[8](widget,1.0f);
}
void* Tooltip_Image_ZG(DynamicVectorClass<void*>* items,const char* image,std::int32_t position,std::uintptr_t context){
 void* widget=leaf::Clone_Component_YP(Template_ZG(0x1ea),0,reinterpret_cast<void*>(context),nullptr);Set_Image_ZG(widget,image);
 const auto origin=static_cast<std::int32_t>(*Widget_Origin_ZG(Template_ZG(0x1e5)));
 leaf::Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::int64_t>(position-origin)),1);leaf::Set_Pointer_Slot_RX(widget,nullptr,3);Append_Widget_ZG(items,widget);return widget;
}
std::int32_t Tooltip_Header_ZG(void* self,game_stl::WString* text,const char* icon,void*& mainTemplate,std::int32_t& midpoint){
 auto* s=static_cast<TooltipOwner*>(self);mainTemplate=Template_ZG(0x1e5);midpoint=static_cast<std::int32_t>(*Widget_Size_ZG(mainTemplate)/2.0f);
 Tooltip_Image_ZG(&s->Items,"e_topbar2.tga",midpoint,0);
 std::int32_t x;
 if(icon){x=*engine::config::Game_Constants_Field<std::int32_t,0x13a8>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();auto* widget=Tooltip_Image_ZG(&s->Items,icon,x,0);leaf::Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::int64_t>(*engine::config::Game_Constants_Field<std::int32_t,0x13ac>())),2);leaf::Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(std::uintptr_t{1}),3);x=*engine::config::Game_Constants_Field<std::int32_t,0x13a0>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();}
 else x=*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
 const auto width=static_cast<std::int32_t>(*Widget_Size_ZG(Template_ZG(0x1e6)))+8;
 leaf::Create_Wrapped_Text_YY(self,Template_ZG(0x1e6),text,&s->Items,nullptr,1,x,0,1,static_cast<std::uint32_t>(width));return x;
}
void Tooltip_Line_ZG(void* self,void* mainTemplate,std::int32_t midpoint){Widget_Size_ZG(mainTemplate);Widget_Origin_ZG(mainTemplate);Tooltip_Image_ZG(&static_cast<TooltipOwner*>(self)->Items,"e_line.tga",midpoint,1);}
void Free_WString_ZG(game_stl::WString* s){if(s->Capacity>=8)game_stl::Deallocate_Bytes(s->Pointer,s->Capacity*2+2);}
void Construct_WString_ZG(game_stl::WString* s){s->Pointer=nullptr;s->Size=0;s->Capacity=7;}
}
namespace leaf {
void Add_Localized_Screen_Text_ZG(void* self,const char* key,float duration,void* type,std::uint8_t hidden,const float* color,std::uint8_t gated){
 if(!key || (gated && !*player_profile::Field<std::uint8_t>(&PlayerProfileClass::Subtitles)))return;
 auto* s=static_cast<ScreenTextOwner*>(self);const auto count=s->Count;auto** entries=s->Entries;
 for(std::int64_t i=0;i<count;++i){const auto& text=entries[i]->Key;const auto length=std::strlen(key);if(text.Size==length && std::memcmp(text.c_str(),key,length)==0){Remove_Named_Text_VT(self,key);break;}}
 game_stl::WString localized,formatted;Construct_WString_ZG(&localized);Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),key,&localized);Construct_WString_ZG(&formatted);
 wchar_t buffer[1032];
 if(type){const auto& display=static_cast<DisplayType*>(type)->Display;leaf::Format_Wide_Counted_IY(buffer,1024,localized.c_str(),display.c_str());Assign_Wide_Text_TC(&formatted,buffer,std::wcslen(buffer));}
 else if(localized.Size<8){formatted.Size=localized.Size;std::memmove(formatted.Buffer,localized.c_str(),static_cast<std::size_t>(localized.Size*2));formatted.Buffer[localized.Size]=0;}
 else{if(localized.Size>0x7ffffffffffffffeULL)leaf::Throw_Vector_Too_Long_RW();auto capacity=localized.Size|7;if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;else if(capacity<10)capacity=10;
  auto* p=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&formatted,capacity+1));formatted.Capacity=capacity;formatted.Size=localized.Size;std::memmove(p,localized.c_str(),static_cast<std::size_t>(localized.Size*2));p[localized.Size]=0;formatted.Pointer=p;}
 auto width=static_cast<std::int32_t>(*Widget_Size_ZG(Template_ZG(0x20e)));if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()))width=static_cast<std::int32_t>(s->Width);
 void* widget=Template_ZG(0x20d);engine::text::Owned_Wide_Lines lines;
 // Signature from call site 0x1402e01b6: rcx,rdx,xmm2,r9d and stack output.
 (*static_cast<void(***)(void*,void*,float,std::int32_t,void*)>(widget))[57](widget,&formatted,1.0f,width-9,lines.Storage());
 for(std::int32_t i=0;i<lines.ActiveCount;++i)Add_Screen_Text_YZ(self,&lines.Vector[i],key,duration,i,hidden,color);
 Free_WString_ZG(&formatted);formatted.Size=0;formatted.Capacity=7;formatted.Buffer[0]=0;Free_WString_ZG(&localized);
}
REIMPL_REPLACE(0x1402dff30,leaf::Add_Localized_Screen_Text_ZG);

void Build_Corruption_Requirement_ZG(void* self,void* widget){
 auto* s=static_cast<TooltipOwner*>(self);if(!s->Enabled)return;
 const auto kind=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));if(kind<1||kind>3)return;
 auto value=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),1);if((kind==2 && static_cast<std::int32_t>(value)==-1)||(kind!=2 && !value))return;
 game_stl::String iconCopy{};game_stl::WString display,requirement;const char* icon;
 if(kind!=2){auto* type=reinterpret_cast<DisplayType*>(value);leaf::Copy_String_Construct(&iconCopy,&type->Icon);Copy_Construct_WString(&display,&type->Display);icon=iconCopy.c_str();}
 else{auto* image=static_cast<game_stl::String*>(statics::Element_Or_Null<0x11fd8,0x11fd0,32>(engine::config::Game_Constants_Field<void,0x0>(),static_cast<std::int32_t>(value)));auto* name=static_cast<game_stl::String*>(statics::Element_Or_Null<0x11fa8,0x11fa0,32>(engine::config::Game_Constants_Field<void,0x0>(),static_cast<std::int32_t>(value)));Copy_Construct_WString(&display,Find_Localized_Text_UP(localization::Master_As<void>(),name->c_str()));icon=image->c_str();}
 void* mainTemplate;std::int32_t midpoint;Tooltip_Header_ZG(self,&display,icon,mainTemplate,midpoint);
 if(icon){if(kind==3){Widget_Size_ZG(mainTemplate);Widget_Origin_ZG(mainTemplate);Create_Panel_Component_YW(self,0x1ea,"e_line.tga",midpoint,1,1.0f,0,1);}else Tooltip_Line_ZG(self,mainTemplate,midpoint);}
 if(kind==2)Copy_Construct_WString(&requirement,Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_CORRUPTION_MISSION_REQUIREMENT"));
 else{
  const char* key=kind==1?"TEXT_CORRUPTION_UNIT_REQUIREMENT":"TEXT_CORRUPTION_PLANET_REQUIREMENT";
  Construct_WString_ZG(&requirement);
  Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),key,&requirement);
 }
 Create_Wrapped_Text_YY(self,Template_ZG(0x1e7),&requirement,&s->Items,nullptr,1,0,0,0,0);Free_WString_ZG(&requirement);
 if(kind!=2){requirement.Size=0;requirement.Capacity=7;requirement.Buffer[0]=0;}Free_WString_ZG(&display);
 if(kind!=2 && iconCopy.Capacity>=16)game_stl::Deallocate_Bytes(iconCopy.Pointer,iconCopy.Capacity+1);
}
REIMPL_REPLACE(0x1402eedc0,leaf::Build_Corruption_Requirement_ZG);

void Build_Mission_Description_ZG(void* self){
 auto* image=reimpl::original<game_stl::String*(*)(void*)>(0x140468860)(static_cast<void*>(&engine::graphics::Weather_System()));if(!image->Size)return;
 auto* title=reimpl::original<void*(*)(void*)>(0x140468910)(static_cast<void*>(&engine::graphics::Weather_System()));auto* original=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),title,1));
 // These copies use the original's capacity rounding (the copy constructor helper differs).
 auto copy=[](game_stl::WString* out,const game_stl::WString* from){out->Size=from->Size;if(from->Size<8){std::memcpy(out->Buffer,from->c_str(),16);out->Capacity=7;}else{out->Capacity=from->Size|7;if(out->Capacity>0x7ffffffffffffffeULL)out->Capacity=0x7ffffffffffffffeULL;out->Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(out,out->Capacity+1));std::memmove(out->Pointer,from->c_str(),static_cast<std::size_t>(out->Size*2+2));}};
 game_stl::WString name,description;copy(&name,original);auto* details=reimpl::original<void*(*)(void*)>(0x140468890)(static_cast<void*>(&engine::graphics::Weather_System()));original=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),details,1));copy(&description,original);
 const char* icon=image->c_str();void* mainTemplate;std::int32_t midpoint;auto x=Tooltip_Header_ZG(self,&name,icon,mainTemplate,midpoint);auto* s=static_cast<TooltipOwner*>(self);
 if(description.Size)Create_Wrapped_Text_YY(self,Template_ZG(0x1e7),&description,&s->Items,nullptr,0,x,*engine::config::Game_Constants_Field<std::int32_t,0x13b0>(),1,32);
 Tooltip_Line_ZG(self,mainTemplate,midpoint);auto* footer=reimpl::original<void*(*)(void*)>(0x1404688d0)(static_cast<void*>(&engine::graphics::Weather_System()));original=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),footer,1));if(&name!=original)Assign_Wide_Text_TC(&name,original->c_str(),original->Size);
 Create_Wrapped_Text_YY(self,Template_ZG(0x1e7),&name,&s->Items,nullptr,1,0,0,0,0);Free_WString_ZG(&description);Free_WString_ZG(&name);
}
REIMPL_REPLACE(0x1402f37d0,leaf::Build_Mission_Description_ZG);
}

#include "game/behaviors/simple_e/hide_when_fogged_behavior.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/io/verbose_log.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/core/debug.hpp"
namespace {
// GameModeClass fields used by bounty distribution and fog behavior.
struct BountyMode {void** VTable;std::uint8_t Pad8[0x10];void* Objects;std::uint8_t Pad20[0x280];void* FogModels;};
static_assert(offsetof(BountyMode,Objects)==0x18);
static_assert(offsetof(BountyMode,FogModels)==0x2a0);
struct FogType {std::uint8_t Pad[0x88];std::uint8_t Immediate;std::uint8_t Pad89[6];std::uint8_t CheckMode;};
static_assert(offsetof(FogType,Immediate)==0x88);static_assert(offsetof(FogType,CheckMode)==0x8f);
struct FogObject {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5C[0x23c];FogType* Type;void* Model;std::uint8_t Pad2A8[0x92];std::int8_t Visibility;std::uint8_t Pad33B[0x6c];std::uint8_t Disabled;};
static_assert(offsetof(FogObject,Owner)==0x58);static_assert(offsetof(FogObject,Type)==0x298);static_assert(offsetof(FogObject,Model)==0x2a0);static_assert(offsetof(FogObject,Visibility)==0x33a);static_assert(offsetof(FogObject,Disabled)==0x3a7);
struct BountyFaction {game_stl::String Name;std::uint8_t Pad20[0xeb];std::uint8_t Underworld;};
static_assert(offsetof(BountyFaction,Underworld)==0x10b);
struct BountyPlayer {std::uint8_t Pad[0x28];game_stl::WString Name;std::uint8_t Pad48[4];std::int32_t Id;std::uint8_t Pad50[0x18];BountyFaction* Faction;std::uint8_t Pad70[0x3e4];std::int32_t BountyTotal;};
static_assert(offsetof(BountyPlayer,Name)==0x28);static_assert(offsetof(BountyPlayer,Id)==0x4c);static_assert(offsetof(BountyPlayer,Faction)==0x68);static_assert(offsetof(BountyPlayer,BountyTotal)==0x454);
struct BountyType {std::uint8_t Pad[0xf8];game_stl::String Name;std::uint8_t Pad118[0x3c4];float Height;std::uint8_t Pad4E0[0x1168];std::uint64_t Category;std::uint8_t Pad1650[0xe08];float Ground,Space;};
static_assert(offsetof(BountyType,Name)==0xf8);static_assert(offsetof(BountyType,Height)==0x4dc);static_assert(offsetof(BountyType,Category)==0x1648);static_assert(offsetof(BountyType,Ground)==0x2458);static_assert(offsetof(BountyType,Space)==0x245c);
struct BountyInfo {std::uint8_t Pad[0x2f4];std::int32_t Kind;};
static_assert(offsetof(BountyInfo,Kind)==0x2f4);
struct BountyObject {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5C[0x1c];float Position[3];std::uint8_t Pad84[0x34];BountyInfo* Info;std::uint8_t PadC0[0x1d8];BountyType* Type;std::uint8_t Pad2A0[0x10];BountyObject* Parent;std::uint8_t Pad2B8[0x78];std::int8_t Recipient;std::uint8_t Pad331[4];std::int8_t Team;};
static_assert(offsetof(BountyObject,Owner)==0x58);static_assert(offsetof(BountyObject,Position)==0x78);static_assert(offsetof(BountyObject,Info)==0xb8);static_assert(offsetof(BountyObject,Type)==0x298);static_assert(offsetof(BountyObject,Parent)==0x2b0);static_assert(offsetof(BountyObject,Recipient)==0x330);static_assert(offsetof(BountyObject,Team)==0x335);
}
namespace leaf {
std::uint32_t Update_Fogged_Behavior_ZG(void* self,void* object,std::int32_t frame){
 auto* s=static_cast<HideWhenFoggedBehaviorClass*>(self);auto* o=static_cast<FogObject*>(object);
 s->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 if(o->Disabled==1)return 0;
 if(!leaf_h::Span_Sum_Within_Global_Limit(reinterpret_cast<const leaf_h::IntSpan*>(&s->Field58)) && static_cast<float>(foundation::Absolute(static_cast<double>(s->Field44-s->Field40)))<(0x1.a36e2ep-14f))return 0;
 Store_Pair_With_Global_Base(&s->Field58,0x1e);auto old=s->Field54;auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 bool determine=true;
 if(!Is_Unit_Ability_Enabled_VU(object,3,1)&&Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),player,object,0)&&engine::visibility::Fog_Of_War_Enabled()&&!*events::Scheduled_Field<std::uint8_t,0xbe>()){
  s->Field54=0;if(!reimpl::original<bool(*)(void*)>(0x1402cbce0)(engine::camera::Motion_Field<void,0x0>())){s->Field44=0;determine=false;}
 }else s->Field54=1;
 if(determine)s->Field44=(Relate_Related_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(player),0)&&leaf::Timeout_Check_Field_2BC_Entry(object))?0.0f:1.0f;
 void* fog=(*engine::modes::Manager_Field<BountyMode*,0x38>())->FogModels;
 if(fog&&(old!=s->Field54||s->Field56)){if(!s->Field54)Forward_Create_Fogged_Model_ZF(fog,object);else if(s->Field54==1)Remove_Fogged_Model_UB(fog,object);}
 float omega=s->Field50*2.0f;float t=omega**engine::simulation::Synchronizer_Field<float,0x24>();bool before=0.025f>s->Field40;
 float a=(t*0.48f)*t;float b=((t*0.235f)*t)*t;float decay=1.0f/((a+(t+1.0f))+b);float difference=s->Field40-s->Field44;
 float velocity;std::memcpy(&velocity,&s->Field48,4);float change=(difference*omega+velocity)**engine::simulation::Synchronizer_Field<float,0x24>();
 s->Field40=(change+difference)*decay+s->Field44;velocity=(velocity-change*omega)*decay;std::memcpy(&s->Field48,&velocity,4);
 if(o->Type->Immediate){s->Field40=s->Field44;s->Field48=0;}
 bool after=0.025f>s->Field40;
 if(before!=after||s->Field56){if(o->Model)Set_Flag_Pair(o->Model,static_cast<std::uint8_t>(after));if(fog){static_cast<void>(fog);static_cast<void>(object);tiny::Do_Nothing();}}
 s->Field55=static_cast<std::uint8_t>(s->Field40>((0.5f>s->Field44)?0.75f:0.25f));
 if(s->Field54==1){auto* mode=*engine::modes::Manager_Field<BountyMode*,0x38>();
  // GameModeClass slot 44: implementation 0x140361470 reads rcx and rdx (type), returns al.
  if((!o->Type->CheckMode||!reinterpret_cast<bool(*)(void*,void*)>(mode->VTable[44])(mode,o->Type))&&o->Visibility==-1){
   void* p=leaf_c::Current_Pointer(reinterpret_cast<leaf_c::PointerList*>(::players::Primary_Field<void>()));
   if(leaf_f::Get_Flag_Is_One(static_cast<leaf_f::FlagTableOwner*>(p),o->Owner)){
    mode=*engine::modes::Manager_Field<BountyMode*,0x38>();
    // Signature from call site 0x14053e0cc: rcx mode, rdx object; result ignored.
    reinterpret_cast<void(*)(void*,void*)>(mode->VTable[45])(mode,object);
   }
  }
 }
 s->Field56=0;return 0;
}
REIMPL_REPLACE(0x14053ddc0,leaf::Update_Fogged_Behavior_ZG);
void Award_Destroyed_Object_Bounty_ZG(void* object){
 auto* o=static_cast<BountyObject*>(object);if(o->Recipient==-1)return;
 auto find=[](std::int32_t id){return ::players::Native_Index_Lookup<BountyPlayer*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);};
 auto* source=find(o->Owner);if(source&&(source->Id==o->Recipient||Flag_Table_Is_Clear(source,o->Recipient)))return;
 auto* recipient=find(o->Recipient);if(!recipient)return;auto* type=o->Type;
 auto space=[] {return leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());};
 float bounty=space()?type->Space:type->Ground;
 if(!(bounty>=0.0f)){for(std::uint32_t i=0;i<64;++i){std::uint64_t bit=std::uint64_t{1}<<i;if(type->Category&bit){bool isSpace=space();float v=isSpace?leaf::Find_Float_By_Key64_JL(engine::config::Game_Constants_Field<void,0x0>(),bit):leaf::Find_Float_By_Key64_Second_JL(engine::config::Game_Constants_Field<void,0x0>(),bit);if(!(bounty>v))bounty=v;}}if(!(bounty>0))bounty=0;}
 auto* mode=*engine::modes::Manager_Field<BountyMode*,0x38>();if(0.0f>=bounty||!mode)return;
 auto debug=[&](BountyPlayer* p,std::int32_t amount){Debug_Printf("Awarding a %d credit bounty to player %S for destroying a %s.\012",amount,p->Name.c_str(),type->Name.c_str());};
 // Signature from call site 0x140392768: rcx GameMode; al tested (slot 30).
 if(!reinterpret_cast<bool(*)(void*)>(mode->VTable[30])(mode)){
  bool award=false;
  if(recipient->Faction->Underworld==1){auto* parent=o;while(parent&&parent->Team==-1)parent=parent->Parent;if(!parent||!parent->Info||parent->Info->Kind!=3)return;award=true;}
  else if(source && source->Faction && source->Faction->Underworld==1){
   // Galactic bounties for destroying Underworld units require ownership
   // of Nal Hutta. Story campaigns use a separate planet type.
   for(const char* name : {"NalHutta", "NalHutta_Story"}){
    void* named=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name);
    if(!named)continue;
    auto* list=static_cast<DynamicVectorClass<ObjectOwner*>*>(Collect_Objects_Of_Type_BQ(mode->Objects,named,nullptr));
    if(!list)continue;
    for(int i=0;i<list->ActiveCount;++i){
     if(list->Vector[i] && list->Vector[i]->Player==o->Recipient){award=true;break;}
    }
    if(award)break;
   }
  }
  if(award){auto amount=Round_Float_To_Int(bounty);Player_Add_Credits_NF(recipient,static_cast<float>(amount),0);recipient->BountyTotal+=amount;debug(recipient,amount);}return;
 }
 source=find(o->Owner);if(!source||!source->Faction)return;
 game_stl::String faction;leaf::Copy_String_Construct(&faction,&source->Faction->Name);
 for(std::uint32_t i=0;static_cast<std::int32_t>(i)<static_cast<std::int32_t>(*::players::Primary_Field<BountyPlayer**, 0x8>()-*::players::Primary_Field<BountyPlayer**>());++i){auto* p=find(static_cast<std::int32_t>(i));if(!p||!Flag_Table_Is_Clear(p,o->Recipient))continue;
  // Signature from call site 0x14039299b: rcx mode, edx player id, rax modifier.
  auto* modifier=reinterpret_cast<void*(*)(void*,std::int32_t)>(mode->VTable[68])(mode,p->Id);if(!modifier)continue;float weight=Named_Modifier_Sum_NJ(modifier,&faction);if(0.0f>=weight)continue;
  auto rounded=Round_Float_To_Int(weight*bounty);auto amount=rounded>1?rounded:1;Player_Add_Credits_NF(p,static_cast<float>(amount),0);debug(p,amount);p->BountyTotal+=amount;
  if(leaf_c::Current_Pointer(reinterpret_cast<leaf_c::PointerList*>(::players::Primary_Field<void>()))==p){
   game_stl::WString text;
   Construct_WString_ZG(&text);
   Format_Wide_String_TZ(&text,L"+%d",amount);
   float position[3]={o->Position[0],o->Position[1],type->Height+o->Position[2]};
   const auto shown=Add_Positioned_Text_YZ(engine::ui::Command_Bar_At<void,0x140b27f60>(),&text,position);
   Free_WString_ZG(&text);
   if(engine::verbose::Enabled())
    engine::verbose::Log("bounty","player=%d credits=%d unit=%s label=%u",p->Id,amount,type->Name.c_str(),shown);
  }
 }
 if(faction.Capacity>=16)game_stl::Deallocate_Bytes(faction.Pointer,faction.Capacity+1);
}
REIMPL_REPLACE(0x140392600,leaf::Award_Destroyed_Object_Bounty_ZG);
}

#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
namespace {
// AI plan evaluation context, fields loaded by 0x140726710.
struct PlanName {std::uint8_t Pad[0x10];game_stl::String Text;};
static_assert(offsetof(PlanName,Text)==0x10);
struct PlanChain38 {std::uint8_t Pad[0x38];struct PlanOwner* Owner;};
struct PlanChain50 {std::uint8_t Pad[0x50];PlanChain38* Next;};
struct PlanChain28 {std::uint8_t Pad[0x28];PlanChain50* Next;};
struct PlanSource {std::uint8_t Pad[0x48];PlanName* Name;std::uint8_t Pad50[8];void* Target;std::uint8_t Pad60[0x30];PlanChain28* Chain;};
struct PlanPlayer {std::uint8_t Pad[0x28];void* Player;};
struct PlanContext {std::uint8_t Pad[0x20];PlanSource* Source;PlanPlayer* Player;std::uint8_t Pad30[0xa0];game_stl::Vector<void*> Types;};
struct PlanCandidate {std::uint8_t Pad[0x10];void* Value;};
struct PlanReference {std::uint8_t Pad[8];PlanCandidate* Candidate;};
struct PlanOwner {std::uint8_t Pad[0x40];PlanReference* Reference;};
struct PlanType {std::uint8_t Pad[0x13];std::uint8_t Ground,Space;std::uint8_t Pad15[9];std::uint8_t Special;std::uint8_t Pad1F[0x1ad9];void* Script;};
struct PlanOverride {void* Value;void* Type;std::uint64_t Unknown;};
struct PlanScriptOwner {std::uint8_t Pad[0x2d8];void* Script;};
struct PlanResult {std::uint8_t Pad[0x38];float Score;std::uint32_t Limit,Zero;std::int32_t Index;std::uint32_t Flags;float Minimum,Maximum;std::uint8_t Active;std::uint8_t Pad55[3];luascript::LuaVar* Escort;std::uint8_t Pad60[0x58];};
static_assert(offsetof(PlanChain38,Owner)==0x38);static_assert(offsetof(PlanChain50,Next)==0x50);static_assert(offsetof(PlanChain28,Next)==0x28);
static_assert(offsetof(PlanSource,Name)==0x48);static_assert(offsetof(PlanSource,Target)==0x58);static_assert(offsetof(PlanSource,Chain)==0x90);
static_assert(offsetof(PlanPlayer,Player)==0x28);static_assert(offsetof(PlanContext,Source)==0x20);static_assert(offsetof(PlanContext,Player)==0x28);static_assert(offsetof(PlanContext,Types)==0xd0);
static_assert(offsetof(PlanCandidate,Value)==0x10);static_assert(offsetof(PlanReference,Candidate)==8);static_assert(offsetof(PlanOwner,Reference)==0x40);
static_assert(offsetof(PlanType,Ground)==0x13);static_assert(offsetof(PlanType,Space)==0x14);static_assert(offsetof(PlanType,Special)==0x1e);static_assert(offsetof(PlanType,Script)==0x1af8);static_assert(offsetof(PlanScriptOwner,Script)==0x2d8);
static_assert(sizeof(PlanOverride)==0x18);static_assert(sizeof(PlanResult)==0xb8);
static_assert(offsetof(PlanResult,Score)==0x38);static_assert(offsetof(PlanResult,Limit)==0x3c);static_assert(offsetof(PlanResult,Zero)==0x40);static_assert(offsetof(PlanResult,Index)==0x44);static_assert(offsetof(PlanResult,Flags)==0x48);static_assert(offsetof(PlanResult,Minimum)==0x4c);static_assert(offsetof(PlanResult,Maximum)==0x50);static_assert(offsetof(PlanResult,Active)==0x54);static_assert(offsetof(PlanResult,Escort)==0x58);
// LuaVar slots 0/1/4 are AddRef, Release, Get_Type_Info; see lua_script.hpp.
void Plan_Addref_ZG(luascript::LuaVar* p){if(p)luascript::Add_Ref(p);}
void Plan_Release_ZG(luascript::LuaVar* p){if(p)luascript::Release(p);}
luascript::LuaVar* Plan_Cast_ZG(luascript::LuaVar* p,std::uintptr_t type){if(p&&luascript::Is_Kind_Of(p,type)){luascript::Add_Ref(p);return p;}return nullptr;}
void Plan_Push_ZG(luascript::LuaTable* table,luascript::LuaVar* value){
 if(table->Value.Last==table->Value.End)luascript::Emplace_Reallocate(&table->Value,table->Value.Last,&value);
 else{*table->Value.Last=value;Plan_Addref_ZG(value);++table->Value.Last;}
 Plan_Release_ZG(value);
}
}
namespace leaf {
void Evaluate_Plan_Attack_Abilities_ZG(void*,void* context){
 auto* c=static_cast<PlanContext*>(context);auto* owner=c->Source->Chain->Next->Next->Owner;
 std::int32_t index=0;std::int64_t offset=0;
 while(index<static_cast<std::int32_t>(c->Types.Last-c->Types.First)){
  void* key=c->Types.First[offset];
  auto result=[&](){return &(*engine::ai::Selection_Cache_Buffer<PlanResult*>(engine::ai::Selection_Buffer::GoalRecords))[offset];};
  result()->Score=0;result()->Limit=0x5d5e0b6b;result()->Zero=0;result()->Active=0;result()->Escort=nullptr;result()->Minimum=0;result()->Maximum=0;result()->Flags=0;result()->Index=-1;
  auto* type=static_cast<PlanType*>(Resolve_Target_Or_Self_Entry(key));
  auto special=[&](){return leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x37,1);};
  if(type&&(type->Ground||type->Space||type->Special||special())&&(*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag526)||(!type->Ground&&!type->Space))&&(*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag527)||(!type->Special&&!special()))){
   void* value=nullptr;std::int32_t i=0;std::int64_t j=0;
   while(i<static_cast<std::int32_t>(*engine::ai::Selection_Cache_Buffer<PlanCandidate**>(engine::ai::Selection_Buffer::Candidates,0x8)-*engine::ai::Selection_Cache_Buffer<PlanCandidate**>(engine::ai::Selection_Buffer::Candidates))){auto* candidate=(*engine::ai::Selection_Cache_Buffer<PlanCandidate**>(engine::ai::Selection_Buffer::Candidates))[j];if(candidate!=owner->Reference->Candidate&&Resolve_Object_Type_BX(candidate->Value)==key){value=(*engine::ai::Selection_Cache_Buffer<PlanCandidate**>(engine::ai::Selection_Buffer::Candidates))[j]->Value;break;}++i;++j;}
   auto* overrides=*engine::ai::Selection_Cache_Buffer<PlanOverride*>(engine::ai::Selection_Buffer::ProductionRecords);auto count=*engine::ai::Selection_Cache_Buffer<PlanOverride*>(engine::ai::Selection_Buffer::ProductionRecords,0x8)-overrides;
   for(std::uint32_t k=0;k<static_cast<std::uint64_t>(count);++k)if(overrides[k].Type==key){value=overrides[k].Value;break;}
   if(value||!leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),*engine::modes::Manager_Field<void*,0x38>())){
    auto* scriptOwner=static_cast<PlanScriptOwner*>(Resolve_Fleet_Transport_Object_OJ(value));void* script=scriptOwner?scriptOwner->Script:nullptr;if(!script)script=type->Script;
    if(script){
     auto* args=luascript::Alloc_Lua_Table();Plan_Addref_ZG(args);
     luascript::LuaVar* target;
     if(c->Source->Target){target=static_cast<luascript::LuaVar*>(Get_Target_Location_Wrapper_XU(c->Source->Target,script,0));Plan_Addref_ZG(target);}
     else{auto* pointer=static_cast<luascript::LuaPointer*>(game_stl::Game_New(0x18));target=pointer;if(pointer){pointer->RefCount=0;pointer->Value=nullptr;engine::lua::Initialize_Pointer_Header(pointer,engine::lua::Pointer_Kind::Void_Pointer);Plan_Addref_ZG(pointer);}}
     Plan_Push_ZG(args,target);
     auto* name=static_cast<luascript::LuaString*>(game_stl::Game_New(0x30));game_stl::String copy{};
     if(name){leaf::Copy_String_Construct(&copy,&c->Source->Name->Text);name->RefCount=0;engine::lua::Initialize_String_Header(name);leaf::Copy_String_Construct(&name->Value,&copy);}
     Plan_Addref_ZG(name);Plan_Push_ZG(args,name);if(name&&copy.Capacity>=16)game_stl::Deallocate_Bytes(copy.Pointer,copy.Capacity+1);
     void* player=Get_Player_Result_QQ(c->Player->Player,script);Forward_Object58_Two_Pointers_Entry(script,player,const_cast<char*>(engine::lua::binding_names::PlayerObject));
     auto getNumber=[&](const char* text){auto* raw=static_cast<luascript::LuaVar*>(Forward_Object58_Flag_Entry(script,const_cast<char*>(text),0));Plan_Addref_ZG(raw);auto* converted=Plan_Cast_ZG(raw,0x140a157c0);Plan_Release_ZG(raw);return static_cast<luascript::LuaNumber*>(converted);};
     auto* minimum=getNumber(engine::lua::binding_names::MinPlanAttachCost);auto* maximum=getNumber(engine::lua::binding_names::MaxPlanAttachCost);if(minimum)result()->Minimum=static_cast<float>(minimum->Value);if(maximum)result()->Maximum=static_cast<float>(maximum->Value);
     void* output;auto** returned=Invoke_Named_Callback_YW(script,&output,engine::lua::callback_names::Evaluate_Attack_Ability,args,0);auto* score=static_cast<luascript::LuaNumber*>(Plan_Cast_ZG(static_cast<luascript::LuaVar*>(*returned),0x140a157c0));Plan_Release_ZG(static_cast<luascript::LuaVar*>(output));if(score)result()->Score=static_cast<float>(score->Value);result()->Active=1;
     auto** first=args->Value.First;if(first[0]!=first[1]){Plan_Release_ZG(first[0]);first[0]=first[1];Plan_Addref_ZG(first[1]);}
     auto size=args->Value.Last-args->Value.First;
     if(static_cast<std::uint64_t>(size)>1){auto* end=args->Value.Last;auto* newLast=args->Value.First+1;for(auto* p=newLast;p!=end;++p)Plan_Release_ZG(*p);args->Value.Last=newLast;}
     else if(size==0){if(args->Value.End==args->Value.First)Grow_Reference_Vector_TC(&args->Value,1);else{std::memset(args->Value.Last,0,8);++args->Value.Last;}}
     returned=Invoke_Named_Callback_YW(script,&output,engine::lua::callback_names::Get_Escort_Ability_Weights,args,0);auto* escort=Plan_Cast_ZG(static_cast<luascript::LuaVar*>(*returned),0x140a44448);Plan_Release_ZG(static_cast<luascript::LuaVar*>(output));Queue_Sole_Reference_UQ(&args,0,0,0);result()->Escort=escort;
     Plan_Release_ZG(escort);Plan_Release_ZG(score);Plan_Release_ZG(maximum);Plan_Release_ZG(minimum);Plan_Release_ZG(args);
    }
   }
  }
  ++index;++offset;
 }
}
REIMPL_REPLACE(0x140726710,leaf::Evaluate_Plan_Attack_Abilities_ZG);
}

#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
namespace {
// Objective display records, stride 0x50, and the UI owner's retained components.
struct ObjectiveRecord {std::uint8_t Pad[0x20];game_stl::WString Text;std::int32_t State;std::uint8_t Battle;std::uint8_t Pad45[3];std::int32_t Number;std::uint8_t Pad4C[4];};
struct ObjectiveMode {std::uint8_t Pad[0x158];DynamicVectorClass<ObjectiveRecord> Records;};
struct ObjectiveUI {std::uint8_t Pad[0xfc0];void* Projection;std::uint8_t PadFC8[0x38];float MarginX,MarginY,ScaleX,ScaleY;std::uint8_t Pad1010[0x10e0];DynamicVectorClass<void*> Widgets;void* Frame;void* Background;};
struct ObjectiveWidget {std::uint8_t Pad[0xa8];std::int32_t Id;};
struct WidgetDimensions {std::uint8_t Pad[0x14];float Width,Height;};
static_assert(sizeof(ObjectiveRecord)==0x50);static_assert(offsetof(ObjectiveRecord,Text)==0x20);static_assert(offsetof(ObjectiveRecord,State)==0x40);static_assert(offsetof(ObjectiveRecord,Battle)==0x44);static_assert(offsetof(ObjectiveRecord,Number)==0x48);
static_assert(offsetof(ObjectiveMode,Records)==0x158);static_assert(offsetof(ObjectiveUI,Projection)==0xfc0);static_assert(offsetof(ObjectiveUI,MarginX)==0x1000);static_assert(offsetof(ObjectiveUI,MarginY)==0x1004);static_assert(offsetof(ObjectiveUI,ScaleX)==0x1008);static_assert(offsetof(ObjectiveUI,ScaleY)==0x100c);static_assert(offsetof(ObjectiveUI,Widgets)==0x20f0);static_assert(offsetof(ObjectiveUI,Frame)==0x2108);static_assert(offsetof(ObjectiveUI,Background)==0x2110);static_assert(offsetof(ObjectiveWidget,Id)==0xa8);static_assert(offsetof(WidgetDimensions,Width)==0x14);static_assert(offsetof(WidgetDimensions,Height)==0x18);
}
namespace leaf {
void Rebuild_Objective_Panel_ZG(void* self,std::uint8_t sound){
 auto* s=static_cast<ObjectiveUI*>(self);
 engine::ui::Clear_Objective_Widgets(self);
 auto* mode=*engine::modes::Manager_Field<ObjectiveMode*,0x38>();if(!mode||reinterpret_cast<std::uintptr_t>(mode)==std::uintptr_t{0}-0x158||!mode->Records.ActiveCount)return;
 void* border=Template_ZG(0x240);void* text=Template_ZG(0x23f);void* header=Template_ZG(0x23e);void* panel=Template_ZG(0x23d);
 if(!s->Frame){s->Frame=Clone_Component_YP(panel,0,nullptr,nullptr);auto fn=(*static_cast<void(***)(void*,std::uintptr_t)>(s->Frame))[2];auto value=reinterpret_cast<std::uintptr_t>(statics::Field_Subobject_Or_Null<0x80,0x358>(s->Frame));
  // Signature from call site 0x1402fe030: rcx retained frame, rdx returned field.
  fn(s->Frame,value);
 }
 if(!s->Background)s->Background=Clone_Component_YP(panel,0,nullptr,nullptr);
 const float* headerSize=Widget_Size_ZG(header);struct TextOwner {game_stl::WString Value;TextOwner(){Construct_WString_ZG(&Value);}~TextOwner(){Free_WString_ZG(&Value);}} headerOwner,itemOwner;auto& headerText=headerOwner.Value;auto& itemText=itemOwner.Value;
 bool battle=false;for(std::int64_t i=0;i<mode->Records.ActiveCount;++i)if(mode->Records.Vector[i].Battle==1){battle=true;break;}
 auto makeHeader=[&](const char* key){void* w=Clone_Component_YP(header,0,nullptr,nullptr);Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),key,&headerText);
  // Signature from call sites 0x1402fe142 / 0x1402fe3a5: rcx widget, rdx text, r8b=1, r9d=0.
  (*static_cast<void(***)(void*,void*,std::uint8_t,std::uint32_t)>(w))[41](w,&headerText,1,0);Set_Pointer_Slot_RX(w,reinterpret_cast<void*>(~std::uintptr_t{0}),0);Append_Widget_ZG(&s->Widgets,w);return w;};
 auto makeBorder=[&](){void* w=Clone_Component_YP(border,0,nullptr,nullptr);
  // Signature from call sites 0x1402fe1d1 / 0x1402fe439: rcx widget, rdx image, r8d=0.
  (*static_cast<void(***)(void*,const char*,std::uint32_t)>(w))[20](w,"i_encyclopedia_border.tga",0);Set_Pointer_Slot_RX(w,reinterpret_cast<void*>(~std::uintptr_t{0}),0);Append_Widget_ZG(&s->Widgets,w);return w;};
 auto appendLine=[&](ObjectiveRecord* record,std::int32_t number,float* color){wchar_t buffer[76];const auto format=localization::Current_As<std::int32_t>()==5?L"%d.":L"%d. ";
  leaf::Format_Wide_Counted_IY(buffer,16,format,number);Assign_Wide_Text_TC(&itemText,buffer,std::wcslen(buffer));leaf::Append_WString_ST(&itemText,record->Text.c_str(),record->Text.Size);Create_Wrapped_Text_YY(self,text,&itemText,&s->Widgets,color,0,0,0,0,0);};
 void* battleHeader=nullptr;void* battleBorder=nullptr;float accumulated=0;
 if(battle){battleHeader=makeHeader("TEXT_TEST_BATTLE_INFO_HEADER");accumulated=headerSize[1];battleBorder=makeBorder();accumulated=accumulated+0.0f+headerSize[0];for(std::int32_t i=0;i<mode->Records.ActiveCount;++i){auto* record=&mode->Records.Vector[i];if(record->Battle){float color[4];Copy_Float4(color,static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80,0x368>(text)));appendLine(record,i+1,color);}}}
 void* objectiveHeader=makeHeader("TEXT_TEST_OBJECTIVE_HEADER");float objectiveHeight=headerSize[1];void* objectiveBorder=makeBorder();float objectiveWidth=headerSize[0];std::int32_t icons=0;
 for(std::int32_t i=0;i<mode->Records.ActiveCount;++i){auto* record=&mode->Records.Vector[i];if(!record->Battle){float color[4];Copy_Float4(color,static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80,0x368>(text)));if(static_cast<std::uint32_t>(record->State)-1<2){void* icon=Clone_Component_YP(border,0,nullptr,nullptr);Append_Widget_ZG(&s->Widgets,icon);std::memcpy(color,static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80,0x378>(text)),16);++icons;if(record->State==2){auto fn=(*static_cast<void(***)(void*,void*,std::uint32_t)>(icon))[20];void* image=static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(icon), 0)));fn(icon,image,0);std::memcpy(color,static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80,0x378>(header)),16);}}appendLine(record,record->Number,color);}}
 auto count=s->Widgets.ActiveCount;const float* textSize=Widget_Size_ZG(text);const float* panelSize=Widget_Size_ZG(panel);const float* borderSize=Widget_Size_ZG(border);const float* panelOrigin=Widget_Origin_ZG(panel);const float* panelPosition=static_cast<const float*>(leaf::Select_Subfield_300_Or_308_Entry(panel));
 float width=panelSize[0];float center[3]={panelPosition[0],0,0};float height=(((accumulated+objectiveHeight)+objectiveWidth)+static_cast<float>(count-(battle?2:0)-icons-2)*textSize[1])+panelOrigin[1]*2.0f;center[1]=height/2.0f+panelPosition[1];
 float y=((height+panelPosition[1])-panelOrigin[1])-headerSize[1]/2.0f;float left=((center[0]-width/2.0f)+panelOrigin[0])+borderSize[0]/2.0f;float right=borderSize[0]/2.0f+left;
 float screen[2]={0,0};Project_World_Point_BW(s->Projection,center,&screen[0],&screen[1],nullptr);screen[0]*=s->ScaleX;screen[1]*=s->ScaleY;
 auto backgroundFn=(*static_cast<void(***)(void*,void*)>(s->Background))[22];void* image=static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(panel), 0)));
 // Signature from call site 0x1402fe7ef: rcx background, rdx image.
 backgroundFn(s->Background,image);
 // Signature from call sites 0x1402fe7ff/81a: only rcx defined; rax dimensions (slot 77).
 auto* dimensions=(*static_cast<WidgetDimensions*(***)(void*)>(s->Frame))[77](s->Frame);dimensions->Width=width;dimensions->Height=height;
 dimensions=(*static_cast<WidgetDimensions*(***)(void*)>(s->Background))[77](s->Background);dimensions->Width=s->MarginX*2.0f+width;dimensions->Height=s->MarginY*2.0f+height;
 Set_Component_Position_OQ(s->Frame,screen,nullptr,1);Set_Component_Position_OQ(s->Background,screen,nullptr,1);
 auto place=[&](void* widget,float x){float position[3]={x,y,0};Project_World_Point_BW(s->Projection,position,&screen[0],&screen[1],nullptr);screen[0]*=s->ScaleX;screen[1]*=s->ScaleY;Set_Component_Position_OQ(widget,screen,nullptr,1);};
 auto placeItems=[&](std::int32_t start,bool reset){std::int32_t i=start;for(;i<s->Widgets.ActiveCount;++i){void* widget=s->Widgets.Vector[i];if(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0)==-1)return i;auto id=static_cast<ObjectiveWidget*>(widget)->Id;place(widget,id==0x240?left:right);if(id!=0x240)y-=textSize[1];}return reset?start:i;};
 std::int32_t i=0;if(battle){place(battleHeader,left);y-=(headerSize[1]+headerSize[0])/2.0f;place(battleBorder,center[0]);y-=(headerSize[0]+textSize[1])/2.0f;i=placeItems(2,true);}
 place(objectiveHeader,left);y-=(headerSize[1]+headerSize[0])/2.0f;place(objectiveBorder,center[0]);y-=(headerSize[0]+textSize[1])/2.0f;placeItems(i+2,false);
 if(sound){const char* name=statics::String_Field_Or_Null<0x240>(static_cast<const std::uint8_t*>(border));game_stl::String copy;copy.Pointer=nullptr;copy.Size=0;copy.Capacity=15;leaf::Assign_String_TA(&copy,name,std::strlen(name));Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&copy,0.0f,0,0);if(copy.Capacity>=16)game_stl::Deallocate_Bytes(copy.Pointer,copy.Capacity+1);}
}
REIMPL_REPLACE(0x1402fdef0,leaf::Rebuild_Objective_Panel_ZG);
}
