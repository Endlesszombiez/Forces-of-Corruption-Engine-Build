#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/ui/advanced_video_options.hpp"
#include "game/ui/video_options_text.hpp"
#include "game/ui/video_options.hpp"
#include "game/crc32.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_dx/leaf_api_dx.hpp"
#include "game/story/queued_events.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/progressbar.hpp"
#include "game/ui/listbox.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ui/control_notification.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/simulation/random_state.hpp"
#include "game/production/construction_record.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/behavior_registry.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/foundation/random_state.hpp"
#include "game/ui/gadget.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
#include "game/application/runtime.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/stream_playback.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/scanning.hpp"
#include "game/render/shader_quality.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/queued_passes.hpp"
#include "game/render/scene_render_settings.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/anim/animated_pose.hpp"
#include "game/render/render_features.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/net/rate_budget.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/mega/mega_file.hpp"
#include "game/core/debug.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/dword_pair_chunk.hpp"
#include "game/leaf/leaf_fw/leaf_api_fw.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <cstring>

namespace {
// Original member names unknown. GUI clone routines copy this common prefix.
struct Gadget_TP {
    void* Vtable;
    std::uint32_t Id;
    std::uint8_t Pad0c[4];
    game_stl::String Name;
    std::uint32_t Flags;
    std::uint32_t Bounds[4];
    std::uint32_t Values[4];
    std::uint8_t Pad54[4];
    game_stl::WString Text;
    std::uint8_t Pad78[0x20];
    std::uint32_t State;
    std::uint32_t StatePadding;
};
static_assert(offsetof(Gadget_TP, Id)==8);
static_assert(offsetof(Gadget_TP, Name)==0x10);
static_assert(offsetof(Gadget_TP, Flags)==0x30);
static_assert(offsetof(Gadget_TP, Bounds)==0x34);
static_assert(offsetof(Gadget_TP, Values)==0x44);
static_assert(offsetof(Gadget_TP, Text)==0x58);
static_assert(offsetof(Gadget_TP, State)==0x98);
static_assert(offsetof(Gadget_TP, StatePadding)==0x9c);
void Copy_Gadget_TP(Gadget_TP* d,const Gadget_TP* s) {engine::ui::Copy_Gadget_Fields(d,s);}
// GUIGadgetProgressbarClass, vtable 0x140850ad0.
struct Progressbar_TP {
    Gadget_TP Base;
    std::uint8_t TextureA[0x90];
    std::uint8_t TextureB[0x90];
    std::uint64_t Zero[7];
    std::uint8_t Enabled;
};
static_assert(offsetof(Progressbar_TP,TextureA)==0xa0);
static_assert(offsetof(Progressbar_TP,TextureB)==0x130);
static_assert(offsetof(Progressbar_TP,Zero)==0x1c0);
static_assert(offsetof(Progressbar_TP,Enabled)==0x1f8);
struct Packet_Handler_TP { void** Vtable; std::uint8_t Pad08[0xd8]; void* Context; };
static_assert(offsetof(Packet_Handler_TP,Vtable)==0);
static_assert(offsetof(Packet_Handler_TP,Context)==0xe0);
struct Path_Target_TP { std::uint8_t Pad00[0x78]; std::uint32_t Position[3]; std::uint8_t Pad84[0x24]; void* Active; };
static_assert(offsetof(Path_Target_TP,Position)==0x78);
static_assert(offsetof(Path_Target_TP,Active)==0xa8);
struct Path_Owner_TP { void** Vtable; std::uint8_t Pad08[0x20]; Path_Target_TP* Target; };
static_assert(offsetof(Path_Owner_TP,Vtable)==0);
static_assert(offsetof(Path_Owner_TP,Target)==0x28);
// alD3dEffectInstance: primary/secondary ValShaderInstance bases and parameter vector.
struct Effect_TP { void* Vtable; std::uint8_t Pad08[8]; void* Secondary; std::uint8_t Pad18[0x18]; void* Shared; game_stl::Vector<std::uint64_t> Parameters; std::uint64_t Zero; std::uint32_t Value58,Value5c; };
static_assert(offsetof(Effect_TP,Vtable)==0);
static_assert(offsetof(Effect_TP,Secondary)==0x10);
static_assert(offsetof(Effect_TP,Shared)==0x30);
static_assert(offsetof(Effect_TP,Parameters)==0x38);
static_assert(offsetof(Effect_TP,Zero)==0x50);
static_assert(offsetof(Effect_TP,Value58)==0x58);
static_assert(offsetof(Effect_TP,Value5c)==0x5c);
static_assert(sizeof(Effect_TP)==0x60);
struct Behavior_Entry_TP { const char* Name; std::uint64_t Unknown[2]; bool (*Predicate)(void*); };
static_assert(offsetof(Behavior_Entry_TP,Name)==0);
static_assert(offsetof(Behavior_Entry_TP,Predicate)==0x18);
static_assert(sizeof(Behavior_Entry_TP)==0x20);
}
namespace leaf {
void* Create_Packet_Handler_TP(void*,std::uint16_t port) {
    void* storage=game_stl::Game_New(0x118);
    if (!storage) return nullptr;
    auto* p=static_cast<Packet_Handler_TP*>(Construct_Packet_Handler_PN(storage,reimpl::at<const char>(0x140851fe8)));
    if (!p) return nullptr;
    if ((Initialize_Packet_Handler_ST(p,port,0)&0xff)==0) {
        // Signature from call site 0x140208a6d: rcx receiver, edx deleting flag 1.
        reinterpret_cast<void* (*)(void*,std::uint32_t)>(p->Vtable[0])(p,1);
        return nullptr;
    }
    p->Context=net::Primary_Rate_Budget();
    return p;
}
REIMPL_REPLACE(0x140208a00,leaf::Create_Packet_Handler_TP);
void* Clone_Pushbutton_TP(void* self) {
    return engine::ui::Clone_Pushbutton(self);
}
REIMPL_REPLACE(0x1401ef2c0,leaf::Clone_Pushbutton_TP);
void* Clone_Progressbar_TP(void* self){return engine::ui::Clone_Progressbar(self);}
REIMPL_REPLACE(0x1401f2870,leaf::Clone_Progressbar_TP);
bool Submit_Target_Path_TP(void* self,const std::uint32_t* direction) {
    auto* owner=static_cast<Path_Owner_TP*>(self);
    auto* target=owner->Target;
    if (!target || !target->Active) return false;
    // Original frame reserves 0x50 bytes for the 0x48-byte path state.
    alignas(8) std::uint8_t stateStorage[0x50];
    Init_Default_Record(stateStorage);
    auto* state=reinterpret_cast<leaf_h::DefaultRecord*>(stateStorage);
    leaf_h::Record52 key;
    auto* value=leaf_h::Construct_Record52(&key,target->Position,direction);
    auto* vector=reinterpret_cast<game_stl::Vector<leaf_h::ToolTipInfo>*>(state);
    if(vector->Last!=vector->End) {
        leaf_h::ToolTipInfo_Assign(vector->Last,reinterpret_cast<leaf_h::ToolTipInfo*>(value));
        ++vector->Last;
    } else Insert_Record52_SZ(state,vector->Last,value);
    // State code at +0x30, as written by 0x1405ad471.
    state->Zero_0[6]= (state->Zero_0[6]&0xffffffff00000000ULL)|5;
    // Signature from call site 0x1405ad479: rcx self, rdx path state; slot 50.
    reinterpret_cast<void (*)(void*,void*)>(owner->Vtable[50])(self,state);
    // Signature from call site 0x1405ad487: rcx self, edx zero; slot 41.
    reinterpret_cast<void (*)(void*,std::uint32_t)>(owner->Vtable[41])(self,0);
    reinterpret_cast<LocomotorSubObject*>(state)->LocomotorSubObject::~LocomotorSubObject();
    return true;
}
REIMPL_REPLACE(0x1405ad3f0,leaf::Submit_Target_Path_TP);
void Collect_Behavior_Names_TP(void* self,void* names) {
    auto* vector=static_cast<DynamicVectorClass<game_stl::String>*>(names);
    auto* entries=foundation::Behavior_Registrations().data();
    for(int i=0;i<117;++i) {
        // Signature from call site 0x1404c3410: rcx self, al predicate result.
        if(!entries[i].Predicate || !entries[i].Predicate(self)) continue;
        game_stl::String name;
        name.Pointer=nullptr; game_stl::Construct_Empty(&name);
        struct Cleanup {game_stl::String& Name;~Cleanup(){game_stl::Tidy(&Name);}} cleanup{name};
        Assign_String_TA(&name,entries[i].Name,std::strlen(entries[i].Name));
        if(vector->ActiveCount>=vector->VectorMax) {
            const auto capacity=vector->VectorMax;
            const auto growth=capacity/10<10?10:capacity/10;
            foundation::set_string_vector_capacity(reinterpret_cast<DynamicVectorClass<std::string>*>(vector),static_cast<std::uint32_t>(capacity+growth),0,1);
        }
        auto* destination=&vector->Vector[vector->ActiveCount++];
        if(destination!=&name) Assign_String_TA(destination,name.c_str(),name.Size);
    }
}
REIMPL_REPLACE(0x1404c33d0,leaf::Collect_Behavior_Names_TP);
}

namespace {
struct Lua_Context_TP { std::uint8_t Pad00[0x40]; void* Source; std::uint8_t Pad48[8]; void* Owner; };
static_assert(offsetof(Lua_Context_TP,Source)==0x40);
static_assert(offsetof(Lua_Context_TP,Owner)==0x50);
struct Lua_Wrapper_TP { std::uint8_t Pad00[0x58]; Lua_Context_TP* Context; };
static_assert(offsetof(Lua_Wrapper_TP,Context)==0x58);
struct Timing_Owner_TP { std::uint8_t Pad00[0x98]; void* Owner; };
static_assert(offsetof(Timing_Owner_TP,Owner)==0x98);
struct Production_Object_TP { std::uint8_t Pad00[0xd0]; void* Timing; };
static_assert(offsetof(Production_Object_TP,Timing)==0xd0);
// Story event name and planet-name parameters (original names unknown).
struct Planet_Event_TP { std::uint8_t Pad00[0x18]; game_stl::String Name; std::uint8_t Pad38[0x328]; game_stl::Vector<game_stl::String> Planets; std::uint32_t Hash; };
static_assert(offsetof(Planet_Event_TP,Name)==0x18);
static_assert(offsetof(Planet_Event_TP,Planets)==0x360);
static_assert(offsetof(Planet_Event_TP,Hash)==0x378);
struct Light_TP { void** Vtable; std::uint8_t Pad08[0x10]; std::int32_t Type; };
static_assert(offsetof(Light_TP,Vtable)==0);
static_assert(offsetof(Light_TP,Type)==0x18);
}
namespace leaf {
bool Maximum_Production_Timing_TP(void* self,void* object,double* result) {
    auto* owner=static_cast<Timing_Owner_TP*>(self);
    auto* wrapper=static_cast<Lua_Wrapper_TP*>(object);
    if(owner->Owner!=wrapper->Context->Owner) return false;
    std::uint32_t index=0xffffffff;
    Lookup_Lua_Dword_NL(object,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43ed0>(),&index);
    if(index==0xffffffff) return false;
    void* source=wrapper->Context->Source;
    // Signature from call site 0x140669b62: rcx source, full rax vector result, slot 8.
    auto* entries=reinterpret_cast<game_stl::Vector<void*>* (*)(void*)>((*static_cast<void***>(source))[8])(source);
    *result=0.0;
    for(std::uint32_t i=0;i<entries->size();++i) {
        void* entry=entries->First[i];
        // Signature from call sites 0x140669b97/bd6/c07/c26: rcx entry, rax object, slot 6.
        auto getObject=[](void* e) { return reinterpret_cast<void* (*)(void*)>((*static_cast<void***>(e))[6])(e); };
        void* gameObject=getObject(entry);
        // Signature from call sites 0x140669ba5/c15: rcx object, edx behavior id, rax result, slot 2.
        auto getBehavior=[](void* o,std::uint32_t id) { return reinterpret_cast<void* (*)(void*,std::uint32_t)>((*static_cast<void***>(o))[2])(o,id); };
        void* behavior=getBehavior(gameObject,3);
        // Signature from call site 0x140669baf: rcx behavior; rdx is vtable scratch, slot 19 returns rax.
        void* value=reinterpret_cast<void* (*)(void*)>((*static_cast<void***>(behavior))[19])(behavior);
        if(!leaf::Flag_Clear_And_Value_Positive_Entry(value,owner->Owner)) continue;
        gameObject=getObject(entries->First[i]);
        void* timing=Pointer_Pair_At_38(static_cast<Production_Object_TP*>(gameObject)->Timing,static_cast<std::int32_t>(index));
        const double first=static_cast<double>(Sum_Production_Timing_TC(timing,0,nullptr));
        gameObject=getObject(entries->First[i]);
        behavior=getBehavior(gameObject,6);
        gameObject=getObject(entries->First[i]);
        // The first argument is unused in the recovered interval helper, but preserve rcx.
        const double second=static_cast<double>(Sum_Production_Intervals_CA(reinterpret_cast<std::uintptr_t>(behavior),gameObject,static_cast<std::int32_t>(index)));
        const double total=first+second;
        *result=(*result>total)?*result:total; // MAXSD selects its second operand for unordered/equal.
    }
    return true;
}
REIMPL_REPLACE(0x140669b00,leaf::Maximum_Production_Timing_TP);
void Set_Planet_Event_Parameter_TP(void* self,std::int32_t parameter,void* values) {
    auto* event=static_cast<Planet_Event_TP*>(self);
    auto* input=static_cast<game_stl::Vector<game_stl::String>*>(values);
    if(parameter==1) { event->Hash=leaf_h::Hashed_Name_Value(input->First->c_str()); return; }
    if(parameter!=0) return;
    if(event->Planets.size()) {
        for(auto* p=event->Planets.First;p!=event->Planets.Last;++p)game_stl::Tidy(p);
        event->Planets.Last=event->Planets.First;
    }
    for(std::uint32_t i=0;i<input->size();++i) {
        const auto* text=&input->First[i];
        if(!text->Size) continue;
        char name[256];
        std::strcpy(name,text->c_str()); // Preserve the original unbounded 256-byte stack copy.
        foundation::Uppercase(name);
        game_stl::String temporary;
        temporary.Pointer=nullptr; game_stl::Construct_Empty(&temporary);
        engine::lua::With_Cleanup(&temporary,engine::lua::Tidy_String,[&]{
            Assign_String_TA(&temporary,name,std::strlen(name));
            if(event->Planets.Last!=event->Planets.End) {
                Copy_String_Construct(event->Planets.Last,&temporary); ++event->Planets.Last;
            } else Insert_String_Copy_Reallocate_TD(&event->Planets,event->Planets.Last,&temporary);
            if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name))
                Story_Log_Printf_NL("Error!  Story Mode - Event %s, invalid planet name %s\015\012",event->Name.c_str(),name);
        });
    }
}
REIMPL_REPLACE(0x1405dc5f0,leaf::Set_Planet_Event_Parameter_TP);
std::int32_t Count_Visible_Lights_TP(std::int32_t* first,std::int32_t* second) {
    return engine::graphics::Count_Queued_Primitives(first,second);
}
REIMPL_REPLACE(0x14026f0f0,leaf::Count_Visible_Lights_TP);
}

namespace {
#pragma pack(push,4)
// GUIGadgetListboxClass (vtable 0x14084ed68), fields written by its clone constructor.
struct Listbox_TP {
    Gadget_TP Base;
    std::uint8_t PadA0[8]; game_stl::Vector<void*> Items;
    std::uint16_t FlagC0; std::uint8_t PadC2[2]; std::int32_t Selection;
    std::uint16_t FlagC8; std::uint8_t PadCa[6];
    std::uint64_t ValueD0,ValueD8; std::uint8_t FlagE0; std::uint8_t PadE1[3];
    std::uint64_t ValueE4; std::uint8_t PadEc[4]; game_stl::Vector<void*> Extra;
    std::uint8_t DrawA[0x40],DrawB[0x40]; std::uint8_t Pad188[8];
    std::uint8_t Flag190; std::uint8_t Pad191[3]; std::uint64_t Value194;
    std::uint32_t Value19c; std::uint16_t Flag1a0; std::uint8_t Pad1a2[6];
    std::uint8_t Flag1a8; std::uint8_t Pad1a9[3]; float LoadFactor;
    game_stl::List List; game_stl::Vector<void*> Buckets; std::uint64_t Mask,MaxIndex;
};
#pragma pack(pop)
static_assert(offsetof(Listbox_TP,Items)==0xa8);
static_assert(offsetof(Listbox_TP,FlagC0)==0xc0);
static_assert(offsetof(Listbox_TP,Selection)==0xc4);
static_assert(offsetof(Listbox_TP,FlagC8)==0xc8);
static_assert(offsetof(Listbox_TP,ValueD0)==0xd0);
static_assert(offsetof(Listbox_TP,ValueD8)==0xd8);
static_assert(offsetof(Listbox_TP,FlagE0)==0xe0);
static_assert(offsetof(Listbox_TP,ValueE4)==0xe4);
static_assert(offsetof(Listbox_TP,Extra)==0xf0);
static_assert(offsetof(Listbox_TP,DrawA)==0x108);
static_assert(offsetof(Listbox_TP,DrawB)==0x148);
static_assert(offsetof(Listbox_TP,Flag190)==0x190);
static_assert(offsetof(Listbox_TP,Value194)==0x194);
static_assert(offsetof(Listbox_TP,Value19c)==0x19c);
static_assert(offsetof(Listbox_TP,Flag1a0)==0x1a0);
static_assert(offsetof(Listbox_TP,Flag1a8)==0x1a8);
static_assert(offsetof(Listbox_TP,LoadFactor)==0x1ac);
static_assert(offsetof(Listbox_TP,List)==0x1b0);
static_assert(offsetof(Listbox_TP,Buckets)==0x1c0);
static_assert(offsetof(Listbox_TP,Mask)==0x1d8);
static_assert(offsetof(Listbox_TP,MaxIndex)==0x1e0);
static_assert(sizeof(Listbox_TP)==0x1e8);
struct Archive_Manager_TP { std::uint8_t Pad00[0x28]; HANDLE Mutex; const char* Owner; };
static_assert(offsetof(Archive_Manager_TP,Mutex)==0x28);
static_assert(offsetof(Archive_Manager_TP,Owner)==0x30);
struct Archive_Node_TP { std::uint8_t Pad00[0x28]; MegaFileClass Archive; };
static_assert(offsetof(Archive_Node_TP,Archive)==0x28);
#pragma pack(push,4)
struct Gui_Event_TP {
    std::uint32_t Type; std::uint8_t Pad04[4]; game_stl::String Name;
    std::uint8_t Flag; std::uint8_t Pad29[3]; std::uint32_t Value,Value30,Modifier,Value38;
    std::uint8_t Pad3c[4]; game_stl::WString Text; std::uint64_t Tail[2];
};
#pragma pack(pop)
static_assert(offsetof(Gui_Event_TP,Type)==0);
static_assert(offsetof(Gui_Event_TP,Name)==8);
static_assert(offsetof(Gui_Event_TP,Flag)==0x28);
static_assert(offsetof(Gui_Event_TP,Value)==0x2c);
static_assert(offsetof(Gui_Event_TP,Value30)==0x30);
static_assert(offsetof(Gui_Event_TP,Modifier)==0x34);
static_assert(offsetof(Gui_Event_TP,Value38)==0x38);
static_assert(offsetof(Gui_Event_TP,Text)==0x40);
static_assert(offsetof(Gui_Event_TP,Tail)==0x60);
static_assert(sizeof(Gui_Event_TP)==0x70);
struct Gui_Event_Owner_TP { std::uint8_t Pad00[0x10]; game_stl::String Name; std::uint8_t Pad30[0x50]; void** Callbacks; };
static_assert(offsetof(Gui_Event_Owner_TP,Name)==0x10);
static_assert(offsetof(Gui_Event_Owner_TP,Callbacks)==0x80);
struct Gui_Event_Source_TP { std::uint8_t Pad00[0x10]; std::uint32_t Value; };
static_assert(offsetof(Gui_Event_Source_TP,Value)==0x10);
}
namespace leaf {
void* Clone_Listbox_TP(void* self) {return engine::ui::Clone_Listbox(self);}
REIMPL_REPLACE(0x1401ce010,leaf::Clone_Listbox_TP);
std::uint32_t Locked_Member_Checksum_TP(void* self,std::int32_t id,std::int32_t member) {
    auto* node=static_cast<Archive_Node_TP*>(Find_Locked_Id_SZ(self,id));
    if(!node) return 0;
    auto* manager=static_cast<Archive_Manager_TP*>(self);
    using Wait=DWORD (WINAPI*)(HANDLE,DWORD);
    if((*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(manager->Mutex,10000)!=0)
        Debug_Printf("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012",manager->Owner?manager->Owner:"Unknown");
    else manager->Owner=nullptr;
    const auto result=node->Archive.MegaFileClass::Member_Checksum(member);
    const char* owner=manager->Owner; manager->Owner=nullptr;
    using Release=BOOL (WINAPI*)(HANDLE); using Error=DWORD (WINAPI*)();
    if(!(*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(manager->Mutex)) {
        auto error=(*reimpl::at<Error>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner);
    }
    return result;
}
REIMPL_REPLACE(0x140219d30,leaf::Locked_Member_Checksum_TP);
void Dispatch_Modified_Gui_Event_TP(void* self,void* source) {
    const auto shift=statics::Is_Key_Down<0x10>();const auto control=statics::Is_Key_Down<0x11>();const auto alt=statics::Is_Key_Down<0x12>();
    auto* owner=static_cast<Gui_Event_Owner_TP*>(self);Gui_Event_TP event{};engine::ui::Control_Message_Guard owned(event.Name,event.Text);event.Type=14;
    Assign_String_TA(&event.Name,owner->Name.c_str(),owner->Name.Size);event.Value=static_cast<Gui_Event_Source_TP*>(source)->Value;event.Modifier=shift?1U:control?2U:alt?3U:0U;
    engine::ui::Notify_Control(owner->Callbacks,&event);
}
REIMPL_REPLACE(0x1401e6590,leaf::Dispatch_Modified_Gui_Event_TP);
}

namespace {
// ObjectUnderConstructionClass, RTTI vtable 0x140868d18, constructor inlined at 0x140497985.
struct Construction_TP {
    void* Vtable; void* Object; std::uint32_t Value10; std::int32_t Pair[2];
    std::uint32_t Value1c,Owner,Value24,Value28,Type; std::uint64_t Value30;
};
static_assert(offsetof(Construction_TP,Vtable)==0);
static_assert(offsetof(Construction_TP,Object)==8);
static_assert(offsetof(Construction_TP,Value10)==0x10);
static_assert(offsetof(Construction_TP,Pair)==0x14);
static_assert(offsetof(Construction_TP,Value1c)==0x1c);
static_assert(offsetof(Construction_TP,Owner)==0x20);
static_assert(offsetof(Construction_TP,Value24)==0x24);
static_assert(offsetof(Construction_TP,Value28)==0x28);
static_assert(offsetof(Construction_TP,Type)==0x2c);
static_assert(offsetof(Construction_TP,Value30)==0x30);
static_assert(sizeof(Construction_TP)==0x38);
struct Construction_Lists_TP { game_stl::Vector<std::uint64_t> Lists[2]; std::uint32_t Owner; };
static_assert(offsetof(Construction_Lists_TP,Lists)==0);
static_assert(offsetof(Construction_Lists_TP,Owner)==0x30);
struct Nat_Utils_TP { std::uint8_t Pad00[0x60]; void* Profile; std::uint8_t Registered; };
static_assert(offsetof(Nat_Utils_TP,Profile)==0x60);
static_assert(offsetof(Nat_Utils_TP,Registered)==0x68);
}
namespace leaf {
std::uint32_t Load_Construction_Lists_TP(void* self,void* input) {
    auto* lists=static_cast<Construction_Lists_TP*>(self);
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint32_t index=0xffffffff; std::uint8_t ok=1;
    while(reader->ChunkReaderClass::Open_Chunk()) {
        const auto id=reader->ChunkReaderClass::Cur_Chunk_Id();
        if(id==3) {
            while(reader->ChunkReaderClass::Open_Micro_Chunk()) {
                if(reader->ChunkReaderClass::Cur_Micro_Chunk_Id()==4) reader->ChunkReaderClass::Read(&index,4,nullptr);
                else ok=0;
                reader->ChunkReaderClass::Close_Micro_Chunk();
            }
            index-=2;
        } else if(id==5) {
            if(index<2) {
                auto* record=static_cast<Construction_TP*>(game_stl::Game_New(0x38));
                if(record) {
                    engine::production::Install_Construction_Table(record);
                    record->Object=nullptr; record->Value10=0; Store_Pair_With_Global_Base(record->Pair,0);
                    record->Value1c=0; record->Owner=0xffffffff; record->Value24=0xffffffff;
                    record->Value28=0; record->Type=0x3fffff; record->Value30=0;
                }
                record->Owner=lists->Owner;
                while(reader->ChunkReaderClass::Open_Micro_Chunk()) {
                    switch(reader->ChunkReaderClass::Cur_Micro_Chunk_Id()) {
                    case 6: {
                        std::uint32_t objectId=0xffffffff;
                        ok &= static_cast<std::uint8_t>(reader->ChunkReaderClass::Read(&objectId,4,nullptr));
                        record->Object=objectId?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),objectId):nullptr;
                        break;
                    }
                    case 7: reader->ChunkReaderClass::Read(&record->Value10,4,nullptr); break;
                    case 9: reader->ChunkReaderClass::Read(&record->Value1c,4,nullptr); break;
                    case 10: reader->ChunkReaderClass::Read(&record->Value28,4,nullptr); break;
                    case 11: reader->ChunkReaderClass::Read(&record->Value24,4,nullptr); break;
                    case 12: reader->ChunkReaderClass::Read(&record->Type,4,nullptr); break;
                    case 21: ok &= static_cast<std::uint8_t>(foundation::load_dword_pair(record->Pair,reader)); break;
                    default: ok=0; break;
                    }
                    reader->ChunkReaderClass::Close_Micro_Chunk();
                }
                auto* vector=&lists->Lists[index];
                const auto value=reinterpret_cast<std::uint64_t>(record);
                if(vector->Last!=vector->End) *vector->Last++=value;
                else Insert_Qword_Vector_TB(vector,vector->Last,&value);
            } else ok=0;
        }
        reader->ChunkReaderClass::Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x140497900,leaf::Load_Construction_Lists_TP);
// Entry implemented by game/net/firewall.cpp.

}

namespace {
struct Network_Profile_TP { game_stl::WString Name; std::uint32_t Value20,Value24,Value28; };
static_assert(offsetof(Network_Profile_TP,Name)==0);
static_assert(offsetof(Network_Profile_TP,Value20)==0x20);
static_assert(offsetof(Network_Profile_TP,Value24)==0x24);
static_assert(offsetof(Network_Profile_TP,Value28)==0x28);
struct Network_Player_TP { game_stl::WString Name; std::uint8_t Pad20[0x70]; std::uint32_t Value90,Value94,Value98; };
static_assert(offsetof(Network_Player_TP,Name)==0);
static_assert(offsetof(Network_Player_TP,Value90)==0x90);
static_assert(offsetof(Network_Player_TP,Value94)==0x94);
static_assert(offsetof(Network_Player_TP,Value98)==0x98);
struct Frame_Sync_TP { std::uint8_t Flags; std::uint8_t Pad01[0x35]; std::uint8_t Flag36,Flag37; };
static_assert(offsetof(Frame_Sync_TP,Flags)==0);
static_assert(offsetof(Frame_Sync_TP,Flag36)==0x36);
static_assert(offsetof(Frame_Sync_TP,Flag37)==0x37);
struct Mode_TP { void** Vtable; std::uint8_t Pad08[0x10]; void* Objects; };
static_assert(offsetof(Mode_TP,Vtable)==0);
static_assert(offsetof(Mode_TP,Objects)==0x18);
}
namespace leaf {
void Refresh_Network_Profile_TP(void* self) {
    const auto* global=player_profile::Field<game_stl::WString>(&PlayerProfileClass::Name);
    game_stl::WString name;
    if(global->Size<8) {
        std::memcpy(name.Buffer,global->c_str(),16); name.Size=global->Size; name.Capacity=7;
        if(!name.Size) {
            char computer[0x110]; DWORD size=0x104;
            using GetName=BOOL (WINAPI*)(LPSTR,LPDWORD);
            if(!(*reimpl::at<GetName>(reimpl::Import::KERNEL32_GetComputerNameA))(computer,&size)) std::memcpy(computer,reimpl::at<void>(0x140852050),7);
            game_stl::String narrow; narrow.Pointer=nullptr; game_stl::Construct_Empty(&narrow);
            Assign_String_TA(&narrow,computer,std::strlen(computer));
            game_stl::WString wide;
            auto* value=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow)));
            if(&name!=value) {
                std::memcpy(&name,value,sizeof name);
                value->Capacity=7; value->Size=0; value->Buffer[0]=0;
            }
            if(wide.Capacity>=8) game_stl::Deallocate_Bytes(wide.Pointer,wide.Capacity*2+2);
            if(narrow.Capacity>=16) game_stl::Deallocate_Bytes(narrow.Pointer,narrow.Capacity+1);
        }
    } else {
        name.Capacity=global->Size|7;
        if(name.Capacity>0x7ffffffffffffffeULL) name.Capacity=0x7ffffffffffffffeULL;
        name.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&name,name.Capacity+1));
        std::memmove(name.Pointer,global->c_str(),global->Size*2+2); name.Size=global->Size;
    }
    auto* profile=static_cast<Network_Profile_TP*>(self);
    if(&profile->Name!=&name) Assign_Wide_Text_TC(&profile->Name,name.c_str(),name.Size);
    profile->Value20=*player_profile::Field<std::uint32_t>(&PlayerProfileClass::Color);
    profile->Value24=*player_profile::Field<std::uint32_t>(&PlayerProfileClass::Faction);
    profile->Value28=*player_profile::Field<std::uint32_t>(&PlayerProfileClass::Team);
    auto* player=static_cast<Network_Player_TP*>(Get_Local_Player_Locked_BQ(self));
    if(player) {
        if(&player->Name!=&name) Assign_Wide_Text_TC(&player->Name,name.c_str(),name.Size);
        player->Value90=profile->Value20; player->Value94=profile->Value24; player->Value98=profile->Value28;
    }
    if(name.Capacity>=8) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity*2+2);
}
REIMPL_REPLACE(0x140338e80,leaf::Refresh_Network_Profile_TP);
std::uint32_t Calculate_Frame_CRC_TP(void* self,std::uint32_t* noScoring) {
    auto* sync=static_cast<Frame_Sync_TP*>(self);
    auto* mode=*engine::modes::Manager_Field<Mode_TP*,0x38>();
    const auto motion=leaf::Sum_Motion_Checksums_HD(mode->Objects);
    auto* table=game::crc32_table();
    auto* random=engine::simulation::Random_State_Field<std::uint8_t>();
    std::uint32_t crc=table[random[0]];
    for(int i=1;i<4;++i) crc=(crc>>8)^table[(crc^random[i])&255];
    const auto players=Crc_Enabled_Item_Values(::players::Primary_Field<void>(),0);
    leaf_f::Log_Masked_Formatted(8,"FrameSynchronizerClass::Calculate_Frame_CRC -- GOM:0x%8.8X, RND:0x%8.8X, PLR:0x%8.8X\n",motion,crc,players);
    const auto sum=motion+players+crc;
    crc=sum;
    if(*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Deep_Sync)) crc=Checksum_Sampled_Lua_States_KX(sum,1);
    if(*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Deep_Sync) || !(sync->Flags&0x31)) {
        void* singleton=engine::ai::Get_Scoring_Manager();
        crc=engine::ai::Scoring_Checksum(singleton,crc);
    }
    std::uint32_t mask=0;
    if(!sync->Flag37 && (!engine::graphics::Fog_Of_War_Rendering() || !engine::visibility::Fog_Of_War_Enabled())) mask=0xffffffff;
    crc^=mask;
    if(sync->Flag36) ++crc;
    *noScoring=sum;
    leaf_f::Log_Masked_Formatted(8,"FrameSynchronizerClass::Calculate_Frame_CRC -- no_scoring_crc = 0x%8.8X\n",sum);
    mode=*engine::modes::Manager_Field<Mode_TP*,0x38>();
    if(mode) {
        // Signature from call site 0x14027c576: rcx mode, al flag result; slot 72.
        const auto flag=reinterpret_cast<std::uint8_t (*)(void*)>(mode->Vtable[72])(mode);
        crc=(crc>>8)^table[(crc^flag)&255];
        crc=(crc>>8)^table[(crc^engine::visibility::Fog_Of_War_Enabled())&255];
        crc=(crc>>8)^table[crc&255]; crc=(crc>>8)^table[crc&255];
    }
    return crc;
}
REIMPL_REPLACE(0x14027c3d0,leaf::Calculate_Frame_CRC_TP);
}

namespace {
struct Player_TP { std::uint8_t Pad00[0x360]; void* Child; };
static_assert(offsetof(Player_TP,Child)==0x360);
struct Object_Type_TP { std::uint8_t Pad00[0x27]; std::uint8_t Notify; std::uint8_t Pad28[0x1620]; std::uint64_t Category; };
static_assert(offsetof(Object_Type_TP,Notify)==0x27);
static_assert(offsetof(Object_Type_TP,Category)==0x1648);
struct World_Object_TP {
    void** Vtable; std::uint8_t Pad08[0x50]; std::int32_t Player;
    std::uint8_t Pad5c[0x23c]; Object_Type_TP* Type;
    std::uint8_t Pad2a0[0xa4]; std::uint8_t BehaviorFlag;
};
static_assert(offsetof(World_Object_TP,Vtable)==0);
static_assert(offsetof(World_Object_TP,Player)==0x58);
static_assert(offsetof(World_Object_TP,Type)==0x298);
static_assert(offsetof(World_Object_TP,BehaviorFlag)==0x344);
struct Notification_Manager_TP { std::uint8_t Pad00[0x20]; void* Mode; };
static_assert(offsetof(Notification_Manager_TP,Mode)==0x20);
struct Notification_Record_TP { std::uint8_t Pad00[0x38]; void* Listener; std::uint8_t Pad40[0x10]; Notification_Record_TP* Parent; std::uint8_t Pad58[0x11]; std::uint8_t Enabled; };
static_assert(offsetof(Notification_Record_TP,Listener)==0x38);
static_assert(offsetof(Notification_Record_TP,Parent)==0x50);
static_assert(offsetof(Notification_Record_TP,Enabled)==0x69);
struct Selection_TP { std::uint8_t Pad00[0x40]; DynamicVectorClass<void*> Objects; };
static_assert(offsetof(Selection_TP,Objects)==0x40);
struct Selection_Mode_TP { void** Vtable; std::uint8_t Pad08[0x88]; void* QueryContext; };
static_assert(offsetof(Selection_Mode_TP,Vtable)==0);
static_assert(offsetof(Selection_Mode_TP,QueryContext)==0x90);
std::int32_t Player_Count_TP() {
    auto* vector=::players::Primary_Field<game_stl::Vector<void*>>();
    return static_cast<std::int32_t>(vector->Last-vector->First);
}
std::uint32_t Mode_Id_TP(void* mode) {
    // Signature from call sites 0x1402b36e5/376c/3824/3876: rcx mode, eax id, slot 28.
    return reinterpret_cast<std::uint32_t (*)(void*)>((*static_cast<void***>(mode))[28])(mode);
}
void Append_Selection_TP(DynamicVectorClass<void*>* v,void* object) {
    if(v->ActiveCount>=v->VectorMax) {
        const auto capacity=v->VectorMax; const auto growth=capacity/10<10?10:capacity/10;
        leaf::Resize_Pointer_Vector_BV(v,static_cast<std::uint32_t>(capacity+growth),0,1);
    }
    v->Vector[v->ActiveCount++]=object;
}
}
namespace leaf {
void Notify_Object_Arrival_TP(void* self,void* object) {
    auto* manager=static_cast<Notification_Manager_TP*>(self);
    auto* target=static_cast<World_Object_TP*>(object);
    auto getPlayer=[](std::int32_t index) { return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index); };
    auto isActive=[](void* p) { return tiny::Qword_Field_Nonzero<0x360>(p); };
    auto find=[manager](void* child) { return static_cast<Notification_Record_TP*>(Find_Current_Global_Child_ST(child,static_cast<std::int32_t>(Mode_Id_TP(manager->Mode)))); };
    auto notify=[object](Notification_Record_TP* record) {
        void* listener=record->Parent->Listener;
        // Signature from call sites 0x1402b3795/384d: rcx listener, rdx object, slot 19.
        reinterpret_cast<void (*)(void*,void*)>((*static_cast<void***>(listener))[19])(listener,object);
    };
    for(std::int32_t i=0;i<Player_Count_TP();++i) {
        auto* player=static_cast<Player_TP*>(getPlayer(i));
        if(!player || !isActive(player) || !player->Child) continue;
        auto* record=find(player->Child);
        if(record && record->Enabled && record->Listener) {
            void* listener=record->Listener;
            // Signature from call site 0x1402b370f: rcx listener, rdx object, slot 11.
            reinterpret_cast<void (*)(void*,void*)>((*static_cast<void***>(listener))[11])(listener,object);
        }
    }
    void* owner=getPlayer(target->Player);
    if(owner && isActive(owner)) {
        auto* player=static_cast<Player_TP*>(getPlayer(target->Player));
        auto* record=find(player->Child); if(record && record->Enabled) notify(record);
    }
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) && target->Type->Notify) {
        for(std::int32_t i=0;i<Player_Count_TP();++i) {
            auto* player=static_cast<Player_TP*>(getPlayer(i));
            if(player && Flag_Table_Is_Clear_For_Entry(player,owner) && isActive(player) && player!=owner) {
                auto* record=find(player->Child); if(record && record->Enabled) notify(record);
            }
        }
    }
    if(Mode_Id_TP(manager->Mode)!=0 && target->BehaviorFlag!=0xff) {
        // Signature from call site 0x1402b3895: rcx object, edx behavior 18, rax pointer; slot 2.
        void* behavior=reinterpret_cast<void* (*)(void*,std::uint32_t)>(target->Vtable[2])(object,18);
        if(behavior) leaf_dx::Reset_Block_Byte_Table(behavior);
    }
}
REIMPL_REPLACE(0x1402b3670,leaf::Notify_Object_Arrival_TP);
bool Select_Matching_Category_TP(void* self,void* type,std::uint8_t notify) {
    if(!type) return false;
    auto* mode=*engine::modes::Manager_Field<Selection_Mode_TP*,0x38>();
    // Signature from call site 0x14003a8cc: rcx mode; rdx type, r8b notify are untouched entry arguments, slot 32 returns rax.
    void* query=reinterpret_cast<void* (*)(void*,void*,std::uint8_t)>(mode->Vtable[32])(mode,type,notify);
    float bounds[2]={1.0f,1.0f}; std::uint64_t zero=0;
    mode=*engine::modes::Manager_Field<Selection_Mode_TP*,0x38>();
    // Signature from call site 0x14003a91b: rcx query, rdx out qword, r8 float[2], r9 context,
    // stack callback 0x14003af90; slot 14 returns a DynamicVectorClass pointer.
    auto* matches=reinterpret_cast<DynamicVectorClass<void*>* (*)(void*,void*,float*,void*,void*)>((*static_cast<void***>(query))[14])(query,&zero,bounds,mode->QueryContext,reinterpret_cast<void*>(&leaf::Is_Lookup_Object_Enabled_RC));
    const auto category=static_cast<Object_Type_TP*>(type)->Category;
    auto* selection=static_cast<Selection_TP*>(self);
    bool added=false;
    for(std::int32_t i=0;i<matches->ActiveCount;++i) {
        auto* current=*engine::modes::Manager_Field<Mode_TP*,0x38>();
        auto* object=static_cast<World_Object_TP*>(Pick_Result_Object_QX(current->Objects,matches->Vector[i],0,0));
        if(!object || object->Type->Category!=category) continue;
        const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        current=*engine::modes::Manager_Field<Mode_TP*,0x38>();
        if(!reimpl::original<bool (*)(void*,void*,std::int32_t)>(0x14029c040)(current->Objects,object,player)) continue;
        bool found=false;
        if(selection->Objects.Vector) for(std::int32_t j=0;j<selection->Objects.ActiveCount;++j) if(selection->Objects.Vector[j]==object) { found=true; break; }
        if(found) continue;
        Append_Selection_TP(&selection->Objects,object); added=true;
    }
    if(!added || selection->Objects.ActiveCount<=0) return false;
    void* storage=game_stl::Game_New(0x248);
    void* event=storage?Construct_Select_Event_TA(storage):nullptr;
    Collect_Unique_Object_Ids(event,&selection->Objects);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    if(notify==1) reimpl::original<void (*)(void*)>(0x140044280)(self);
    return true;
}
REIMPL_REPLACE(0x14003a8a0,leaf::Select_Matching_Category_TP);
}

namespace {
struct List_Record_TP { game_stl::WString Text; float ColorA[4],ColorB[4]; std::uint32_t Value; std::uint8_t Pad44[4]; void* Object; };
static_assert(offsetof(List_Record_TP,Text)==0);
static_assert(offsetof(List_Record_TP,ColorA)==0x20);
static_assert(offsetof(List_Record_TP,ColorB)==0x30);
static_assert(offsetof(List_Record_TP,Value)==0x40);
static_assert(offsetof(List_Record_TP,Object)==0x48);
static_assert(sizeof(List_Record_TP)==0x50);
using Resolution_TP=engine::ui::Video_Resolution;
static_assert(offsetof(Resolution_TP,Width)==0);
static_assert(offsetof(Resolution_TP,Height)==4);
static_assert(offsetof(Resolution_TP,Refresh)==8);
static_assert(sizeof(Resolution_TP)==12);
void Heap_Text_TP(game_stl::String* text,std::uintptr_t address,std::uint64_t size) {
    text->Pointer=static_cast<char*>(game_stl::Game_New(32)); text->Size=size; text->Capacity=31;
    std::memcpy(text->Pointer,(engine::ui::Video_Options_Text(address)?engine::ui::Video_Options_Text(address):reimpl::at<void>(address)),static_cast<std::size_t>(size+1));
}
void Heap_Text_TP(game_stl::String* text,const char* source,std::uint64_t size) {
    text->Pointer=static_cast<char*>(game_stl::Game_New(32)); text->Size=size; text->Capacity=31;
    std::memcpy(text->Pointer,source,static_cast<std::size_t>(size+1));
}
void Destroy_List_Record_TP(List_Record_TP* record) { engine::ui::Destroy_Listbox_Column(record); }
void Destroy_List_Vector_TP(game_stl::Vector<List_Record_TP>* v) {
    if(!v->First) return;
    for(auto* r=v->First;r!=v->Last;++r) Destroy_List_Record_TP(r);
    game_stl::Deallocate_Bytes(v->First,static_cast<std::uint64_t>(v->End-v->First)*sizeof(List_Record_TP));
}
void Clear_Gui_List_TP(std::uintptr_t dialog,std::uintptr_t name,std::uint64_t length) {
    game_stl::String text; Heap_Text_TP(&text,name,length);
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),&text,0);
    game_stl::Tidy(&text);
}
void Finish_Gui_List_TP(std::uintptr_t dialog,std::uintptr_t name,std::uint64_t length) {
    game_stl::String text; Heap_Text_TP(&text,name,length);
    engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),&text);
    game_stl::Tidy(&text);
}
void Add_Gui_List_Record_TP(List_Record_TP* record,game_stl::Vector<List_Record_TP>* records,std::uintptr_t dialog,std::uintptr_t name,std::uint64_t length,std::uint32_t index,std::uint8_t resolution) {
    if(records->Last!=records->End) {
        engine::ui::Copy_Listbox_Column(records->Last,record); ++records->Last;
    } else leaf::Insert_Record80_SU(records,records->Last,record);
    game_stl::String text; Heap_Text_TP(&text,name,length);
    engine::ui::Add_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(dialog),&text,records,index,0,0,resolution,nullptr);
    game_stl::Tidy(&text); Destroy_List_Record_TP(record); Destroy_List_Vector_TP(records);
}
void Clear_Gui_List_TP(const std::int32_t* dialog,std::uintptr_t name,std::uint64_t length) {
    game_stl::String text; Heap_Text_TP(&text,name,length);
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*dialog,&text,0);
    game_stl::Tidy(&text);
}
void Finish_Gui_List_TP(const std::int32_t* dialog,std::uintptr_t name,std::uint64_t length) {
    game_stl::String text; Heap_Text_TP(&text,name,length);
    engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),*dialog,&text);
    game_stl::Tidy(&text);
}
void Add_Gui_List_Record_TP(List_Record_TP* record,game_stl::Vector<List_Record_TP>* records,const std::int32_t* dialog,std::uintptr_t name,std::uint64_t length,std::uint32_t index,std::uint8_t resolution) {
    if(records->Last!=records->End) {
        engine::ui::Copy_Listbox_Column(records->Last,record); ++records->Last;
    } else leaf::Insert_Record80_SU(records,records->Last,record);
    game_stl::String text; Heap_Text_TP(&text,name,length);
    engine::ui::Add_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*dialog,&text,records,index,0,0,resolution,nullptr);
    game_stl::Tidy(&text); Destroy_List_Record_TP(record); Destroy_List_Vector_TP(records);
}
}
namespace leaf {
void Populate_Language_Options_TP() {
    Clear_Gui_List_TP(0x140a11f28,0x140816db8,17);
    for(std::int32_t i=0;i<11;++i) {
        game_stl::Vector<List_Record_TP> records{nullptr,nullptr,nullptr}; List_Record_TP record;
        engine::ui::Construct_Listbox_Column(&record);
        const auto* text=reimpl::at<game_stl::WString>(0x140a14030)+i;
        if(&record.Text!=text) Assign_Wide_Text_TC(&record.Text,text->c_str(),text->Size);
        record.Value=0;
        if(i==*reimpl::at<std::int32_t>(0x140a6225c)) {
            std::memcpy(record.ColorB,engine::graphics::Palette_Color(10),16);
            std::memcpy(record.ColorA,engine::graphics::Palette_Color(10),16);
        }
        Add_Gui_List_Record_TP(&record,&records,0x140a11f28,0x140816db8,17,static_cast<std::uint32_t>(i),0);
    }
    Finish_Gui_List_TP(0x140a11f28,0x140816db8,17);
}
REIMPL_REPLACE(0x1400f7960,leaf::Populate_Language_Options_TP);
void Populate_Resolution_Options_TP() {
    Clear_Gui_List_TP(&engine::ui::Video_Options().Id,0x140818bf0,19);
    const auto width=*player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenWidth);
    const auto height=*player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenHeight);
    const auto refresh=*player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenRefresh);
    std::int32_t selected=-1;
    auto* resolution=engine::ui::Video_Options().Resolutions;
    for(std::int32_t i=0;i<engine::ui::Video_Options().Resolution_Count;++i,++resolution) {
        if(width==resolution->Width && height==resolution->Height && refresh==resolution->Refresh) selected=i;
        char label[128];
        leaf::Format_Narrow_Unbounded_Flagged_IY(label,"%d x %d (%dHz)",resolution->Width,resolution->Height,resolution->Refresh);
        game_stl::Vector<List_Record_TP> records{nullptr,nullptr,nullptr}; List_Record_TP record;
        engine::ui::Construct_Listbox_Column(&record);
        game_stl::String narrow; narrow.Pointer=nullptr; game_stl::Construct_Empty(&narrow);
        Assign_String_TA(&narrow,label,std::strlen(label));
        game_stl::WString wide;
        auto* value=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow)));
        if(&record.Text!=value) {
            leaf::Tidy_WString_Member_Entry(&record.Text);
            std::memcpy(&record.Text,value,sizeof record.Text);
            value->Size=0; value->Capacity=7; value->Buffer[0]=0;
        }
        game_stl::Tidy(&wide); game_stl::Tidy(&narrow);
        record.Value=0;
        Add_Gui_List_Record_TP(&record,&records,&engine::ui::Video_Options().Id,0x140818bf0,19,static_cast<std::uint32_t>(i),1);
    }
    if(selected>=0) {
        game_stl::String text; Heap_Text_TP(&text,0x140818bf0,19);
        engine::ui::Select_Named_Listbox_Id(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Video_Options().Id,&text,selected);
        game_stl::Tidy(&text);
    }
    Finish_Gui_List_TP(&engine::ui::Video_Options().Id,0x140818bf0,19);
}
REIMPL_REPLACE(0x140128ee0,leaf::Populate_Resolution_Options_TP);
}

namespace {
struct Unit_Name_TP { std::uint8_t Pad00[0xf8]; game_stl::String Name; };
static_assert(offsetof(Unit_Name_TP,Name)==0xf8);
struct Guard_Unit_TP { std::uint8_t Pad00[0x40]; std::int32_t Player; std::uint8_t Pad44[0x23c]; Unit_Name_TP* Type; };
static_assert(offsetof(Guard_Unit_TP,Player)==0x40);
static_assert(offsetof(Guard_Unit_TP,Type)==0x280);
struct Guard_Target_TP { std::uint8_t Pad00[0x298]; Unit_Name_TP* Type; };
static_assert(offsetof(Guard_Target_TP,Type)==0x298);
struct Guard_Node_TP { Guard_Node_TP* Next; Guard_Node_TP* Previous; std::uint64_t Unknown; void* Object; };
static_assert(offsetof(Guard_Node_TP,Next)==0);
static_assert(offsetof(Guard_Node_TP,Previous)==8);
static_assert(offsetof(Guard_Node_TP,Object)==0x18);
struct Guard_List_TP { std::uint64_t Unknown; Guard_Node_TP Sentinel; };
static_assert(offsetof(Guard_List_TP,Sentinel)==8);
struct Story_Manager_TP { std::uint8_t Pad00[0x40]; void* Mode; std::uint8_t Pad48[0x20]; Guard_Node_TP* Stories; std::uint8_t Pad70[0x30]; DynamicVectorClass<void*> Delayed; };
static_assert(offsetof(Story_Manager_TP,Mode)==0x40);
static_assert(offsetof(Story_Manager_TP,Stories)==0x68);
static_assert(offsetof(Story_Manager_TP,Delayed)==0xa0);
struct Story_TP { std::uint8_t Pad00[0x660]; std::uint8_t Enabled; };
static_assert(offsetof(Story_TP,Enabled)==0x660);
struct Delayed_Event_TP { std::uint32_t Id; std::uint8_t Pad04[4]; void* Player; void* First; void* Second; game_stl::String Text; };
static_assert(offsetof(Delayed_Event_TP,Id)==0);
static_assert(offsetof(Delayed_Event_TP,Player)==8);
static_assert(offsetof(Delayed_Event_TP,First)==0x10);
static_assert(offsetof(Delayed_Event_TP,Second)==0x18);
static_assert(offsetof(Delayed_Event_TP,Text)==0x20);
static_assert(sizeof(Delayed_Event_TP)==0x40);
}
namespace leaf {
void Post_Guarding_Story_Event_TP(void* self,void* units,void* target) {
    auto* manager=static_cast<Story_Manager_TP*>(self);
    auto* list=static_cast<Guard_List_TP*>(units);
    game_stl::String targetName;
    Copy_String_Construct(&targetName,&static_cast<Guard_Target_TP*>(target)->Type->Name);
    game_stl::String unitName; unitName.Pointer=nullptr; game_stl::Construct_Empty(&unitName);
    auto* node=list->Sentinel.Previous;
    if(node!=&list->Sentinel) {
        do {
            auto* unit=static_cast<Guard_Unit_TP*>(node->Object);
            const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
            // Null unit paths in the original dereference absolute addresses 0x58/0x298.
            const auto* owner=unit?&unit->Player:reinterpret_cast<const std::int32_t*>(0x58);
            if(*owner==player) {
                auto* descriptor=unit?unit->Type:*reinterpret_cast<Unit_Name_TP**>(0x298);
                if(&unitName!=&descriptor->Name) Assign_String_TA(&unitName,descriptor->Name.c_str(),descriptor->Name.Size);
                Log_Format_JL("TUTORIAL - Unit %s guarding %s\015\012",unitName.c_str(),targetName.c_str());
                engine::story::Post(manager,41,nullptr,&unitName,&targetName);
            }
            node=node->Previous;
        } while(node!=&list->Sentinel);
        if(unitName.Capacity>=16) game_stl::Deallocate_Bytes(unitName.Pointer,unitName.Capacity+1);
    }
    unitName.Size=0; unitName.Capacity=15; unitName.Buffer[0]=0;
    if(targetName.Capacity>=16) game_stl::Deallocate_Bytes(targetName.Pointer,targetName.Capacity+1);
}
REIMPL_REPLACE(0x14032ee40,leaf::Post_Guarding_Story_Event_TP);
}

namespace {
struct Steam_Context_TP { std::uint8_t Pad00[0x20]; void* Matchmaking; };
static_assert(offsetof(Steam_Context_TP,Matchmaking)==0x20);
struct Lobby_Options_TP { std::uint32_t Integers[7]; float FloatParameter; std::uint8_t Flags; };
static_assert(offsetof(Lobby_Options_TP,Integers)==0);
static_assert(offsetof(Lobby_Options_TP,FloatParameter)==0x1c);
static_assert(offsetof(Lobby_Options_TP,Flags)==0x20);
}
namespace leaf {
std::uint8_t Read_Lobby_Options_TP(void*,std::uint64_t lobby,void* result) {
    auto* options=static_cast<Lobby_Options_TP*>(result);
    constexpr std::uintptr_t keys[]={0x140803d78,0x140803d88,0x140803da0,0x140803db0,0x140803dc8,0x140803dd8,0x140803de8,0x140803e00,0x140803e20};
    for(std::size_t i=0;i<9;++i) {
        using Context=Steam_Context_TP* (*)(void*);
        auto* context=engine::steam::Context_Call<Context>();
        void* receiver=context->Matchmaking;
        // Signature from call sites 0x1400757d9/589c/595b/5a1b/5adb/5b9b/5c5b/5d1b/5de7:
        // rcx matchmaking, rdx lobby, r8 key, rax text; Steam slot 19.
        const char* value=reinterpret_cast<const char* (*)(void*,std::uint64_t,const char*)>((*static_cast<void***>(receiver))[19])(receiver,lobby,reimpl::at<const char>(keys[i]));
        if(!value) continue;
        game_stl::String text; text.Pointer=nullptr; game_stl::Construct_Empty(&text);
        Assign_String_TA(&text,value,std::strlen(value));
        std::uint64_t parsed=0;
        const auto count=foundation::scanning::Narrow_Secure(text.c_str(),(i==7?"%lf":"%lld"),&parsed);
        if(count==1) {
            if(i<7) options->Integers[i]=static_cast<std::uint32_t>(parsed);
            else if(i==7) { double number; std::memcpy(&number,&parsed,8); options->FloatParameter=static_cast<float>(number); }
            else options->Flags=static_cast<std::uint8_t>(parsed);
        }
        if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
    }
    return 1;
}
REIMPL_REPLACE(0x1400757a0,leaf::Read_Lobby_Options_TP);
}

namespace {
struct Converter_TP {
    void* Vtable; void* Facet; std::uint8_t Pad10[0x10]; game_stl::String Fallback;
    std::uint8_t Pad40[0x20]; std::uint64_t State; std::uint8_t PreserveState,UseFallback;
    std::uint8_t Pad6a[6]; std::uint64_t Converted;
};
static_assert(offsetof(Converter_TP,Facet)==8);
static_assert(offsetof(Converter_TP,Fallback)==0x20);
static_assert(offsetof(Converter_TP,State)==0x60);
static_assert(offsetof(Converter_TP,PreserveState)==0x68);
static_assert(offsetof(Converter_TP,UseFallback)==0x69);
static_assert(offsetof(Converter_TP,Converted)==0x70);
char* String_Data_TP(game_stl::String* text) { return text->Capacity>=16?text->Pointer:text->Buffer; }
}
namespace leaf {
void* Convert_Wide_To_Bytes_TP(void* self,void* result,const std::uint16_t* first,const std::uint16_t* last) {
    auto* converter=static_cast<Converter_TP*>(self);
    game_stl::String output,scratch; output.Pointer=nullptr; game_stl::Construct_Empty(&output);
    scratch.Pointer=nullptr; scratch.Size=8; scratch.Capacity=15; scratch.Buffer[8]=0;
    if(!converter->PreserveState) converter->State=0;
    converter->Converted=0;
    auto* cursor=first;
    while(cursor!=last) {
        char* begin=String_Data_TP(&scratch); char* end;
        // Signature from call site 0x140582e39, slot 7: rcx facet, rdx state,
        // r8/r9 source bounds, stack source-next and three output pointers.
        using Convert=int (*)(void*,std::uint64_t*,const std::uint16_t*,const std::uint16_t*,const std::uint16_t**,char*,char*,char**);
        const int status=reinterpret_cast<Convert>((*static_cast<void***>(converter->Facet))[7])(converter->Facet,&converter->State,cursor,last,&cursor,begin,begin+scratch.Size,&end);
        bool failed=false;
        if(status==0 || status==1) {
            if(begin<end) {
                const auto length=static_cast<std::uint64_t>(end-begin);
                if(output.Capacity-output.Size<length) Grow_String_Append_SW(&output,length,0,begin,length);
                else { auto* destination=String_Data_TP(&output)+output.Size; output.Size+=length; std::memmove(destination,begin,length); destination[length]=0; }
            } else if(scratch.Size>=16) failed=true;
            else if(scratch.Capacity-scratch.Size<8) Grow_String_Fill_SX(&scratch,8,0,8,0);
            else { auto* destination=String_Data_TP(&scratch)+scratch.Size; scratch.Size+=8; std::memset(destination,0,9); }
        } else if(status==3) {
            while(cursor!=last) {
                const auto character=static_cast<std::uint8_t>(*cursor);
                if(output.Size<output.Capacity) { auto* destination=String_Data_TP(&output); destination[output.Size++]=static_cast<char>(character); destination[output.Size]=0; }
                else Grow_String_One_Character_TB(&output,1,0,character);
                ++cursor;
            }
        } else failed=true;
        if(failed) {
            if(!converter->UseFallback) { reimpl::original<void (*)(const char*)>(0x1405822e0)(reimpl::at<const char>(0x1408a23d8)); __assume(0); }
            Copy_String_Construct(result,&converter->Fallback);
            game_stl::Tidy(&output); game_stl::Tidy(&scratch); return result;
        }
        converter->Converted=static_cast<std::uint64_t>(cursor-first);
    }
    std::memcpy(result,&output,sizeof output); game_stl::Tidy(&scratch); return result;
}
REIMPL_REPLACE(0x140582d70,leaf::Convert_Wide_To_Bytes_TP);
}

namespace {
struct Atlas_Record_TP {
    game_stl::String Texture,Name; std::uint32_t Width,Height; std::uint8_t Flag;
    std::uint8_t Pad49[7]; std::uint32_t X,Y;
};
static_assert(offsetof(Atlas_Record_TP,Texture)==0);
static_assert(offsetof(Atlas_Record_TP,Name)==0x20);
static_assert(offsetof(Atlas_Record_TP,Width)==0x40);
static_assert(offsetof(Atlas_Record_TP,Height)==0x44);
static_assert(offsetof(Atlas_Record_TP,Flag)==0x48);
static_assert(offsetof(Atlas_Record_TP,X)==0x50);
static_assert(offsetof(Atlas_Record_TP,Y)==0x54);
static_assert(sizeof(Atlas_Record_TP)==0x58);
struct Atlas_Node_TP {
    Atlas_Node_TP *Left,*Parent,*Right; std::uint8_t Color,IsNil; std::uint8_t Pad1a[6];
    std::uint32_t Key; std::uint8_t Pad24[4]; Atlas_Record_TP Record;
};
static_assert(offsetof(Atlas_Node_TP,Left)==0);
static_assert(offsetof(Atlas_Node_TP,Parent)==8);
static_assert(offsetof(Atlas_Node_TP,Right)==0x10);
static_assert(offsetof(Atlas_Node_TP,Color)==0x18);
static_assert(offsetof(Atlas_Node_TP,IsNil)==0x19);
static_assert(offsetof(Atlas_Node_TP,Key)==0x20);
static_assert(offsetof(Atlas_Node_TP,Record)==0x28);
static_assert(sizeof(Atlas_Node_TP)==0x80);
struct Atlas_Map_TP { Atlas_Node_TP* Head; std::uint64_t Size; };
static_assert(offsetof(Atlas_Map_TP,Head)==0);
static_assert(offsetof(Atlas_Map_TP,Size)==8);
struct Atlas_Location_TP { Atlas_Node_TP* Parent; std::uint32_t IsLeft; std::uint32_t Padding; };
}
namespace leaf {

}

namespace {
struct Graphics_Detail_TP {
    std::int32_t Texture,Shader,Water; std::uint8_t Pad0c,SoftShadows,HeatDistortions,Bloom;
    std::uint8_t Pad10[4]; float Particle,Mesh; std::int32_t Shadow; float Environment;
};
static_assert(offsetof(Graphics_Detail_TP,Texture)==0);
static_assert(offsetof(Graphics_Detail_TP,Shader)==4);
static_assert(offsetof(Graphics_Detail_TP,Water)==8);
static_assert(offsetof(Graphics_Detail_TP,SoftShadows)==0xd);
static_assert(offsetof(Graphics_Detail_TP,HeatDistortions)==0xe);
static_assert(offsetof(Graphics_Detail_TP,Bloom)==0xf);
static_assert(offsetof(Graphics_Detail_TP,Particle)==0x14);
static_assert(offsetof(Graphics_Detail_TP,Mesh)==0x18);
static_assert(offsetof(Graphics_Detail_TP,Shadow)==0x1c);
static_assert(offsetof(Graphics_Detail_TP,Environment)==0x20);
}
namespace leaf {
std::uintptr_t Populate_Graphics_Detail_TP(void* self) {
    auto* settings=static_cast<Graphics_Detail_TP*>(self);
    constexpr const char* keys[]={"IDC_TEXTURE_MIP_DETAIL_SLIDER","IDC_PARTICLE_DETAIL_SLIDER","IDC_MESH_DETAIL_SLIDER","IDC_WATER_DETAIL_SLIDER","IDC_SHADER_DETAIL_SLIDER","IDC_SHADOW_DETAIL_SLIDER","IDC_ENVIRONMENT_DETAIL_SLIDER"};
    constexpr std::uint64_t lengths[]={29,26,22,23,24,24,29};
    constexpr float maxima[]={3.0f,4.0f,4.0f,3.0f,4.0f,4.0f,8.0f}; // image constants 1408007d8/7e0,14080457c.
    for(std::size_t i=0;i<7;++i) {
        game_stl::String key; Heap_Text_TP(&key,keys[i],lengths[i]);
        engine::ui::Set_Named_Slider_Steps(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Advanced_Video_Options().Id,&key,maxima[i]);
        game_stl::Tidy(&key);
    }
    const float normalized=(settings->Particle-0.4f)/(1.0f-0.4f); // 140804578, 1407ffaf8.
    const float particle=0.0f>normalized?0.0f:(1.0f<normalized?1.0f:normalized);
    game_stl::String key; Heap_Text_TP(&key,keys[1],lengths[1]);
    engine::ui::Set_Named_Slider_Progress(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Advanced_Video_Options().Id,&key,particle);
    game_stl::Tidy(&key);
    constexpr std::size_t order[]={2,0,3,4,5,6};
    for(const auto index:order) {
        key.Pointer=nullptr; game_stl::Construct_Empty(&key); Assign_String_TA(&key,keys[index],lengths[index]);
        float value;
        switch(index) {
        case 2: value=settings->Mesh; break;
        case 0: value=1.0f-static_cast<float>(settings->Texture)/2.0f; break;
        case 3: value=static_cast<float>(settings->Water)/2.0f; break;
        case 4: value=static_cast<float>(settings->Shader)/3.0f; break;
        case 5: value=static_cast<float>(settings->Shadow)/3.0f; break;
        default: value=settings->Environment; break;
        }
        engine::ui::Set_Named_Slider_Progress(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Advanced_Video_Options().Id,&key,value); game_stl::Tidy(&key);
    }
    constexpr const char* toggles[]={"IDC_HEAT_DISTORTIONS","IDC_SOFT_SHADOWS","IDC_BLOOM"};
    constexpr std::uint64_t toggleLengths[]={20,16,9};
    for(std::size_t i=0;i<3;++i) {
        key.Pointer=nullptr; game_stl::Construct_Empty(&key); Assign_String_TA(&key,toggles[i],toggleLengths[i]);
        const auto value=i==0?settings->HeatDistortions:(i==1?settings->SoftShadows:settings->Bloom);
        engine::ui::Set_Named_Checkbox_State(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Advanced_Video_Options().Id,&key,value); game_stl::Tidy(&key);
    }
    return Refresh_Cursor_PS(engine::input::Get_Cursor_Manager());
}
REIMPL_REPLACE(0x14007fef0,leaf::Populate_Graphics_Detail_TP);
}

namespace leaf {
void Draw_Fullscreen_Background_TP() {
 engine::graphics::Draw_Scene_Background(engine::graphics::Shader_Quality());
}
REIMPL_REPLACE(0x140183580,leaf::Draw_Fullscreen_Background_TP);
}

namespace leaf {
void Update_Animated_Skeleton_TP(void* self,std::uintptr_t unused,const void* root,void* animation,float time) {
    engine::animation::Evaluate_Animated_Skeleton(self,unused,root,animation,time);
}
}

namespace {
struct Speech_Event_TP { game_stl::String Name; std::uint8_t Pad20[0x20]; game_stl::Vector<game_stl::String> Samples; std::uint8_t Volume; };
static_assert(offsetof(Speech_Event_TP,Name)==0);
static_assert(offsetof(Speech_Event_TP,Samples)==0x40);
static_assert(offsetof(Speech_Event_TP,Volume)==0x58);
struct Speech_Queued_TP { Speech_Event_TP* Event; std::uint8_t Active; std::uint8_t Pad09[3]; std::int32_t Language,Stream,Sample; };
static_assert(offsetof(Speech_Queued_TP,Event)==0);
static_assert(offsetof(Speech_Queued_TP,Active)==8);
static_assert(offsetof(Speech_Queued_TP,Language)==0xc);
static_assert(offsetof(Speech_Queued_TP,Stream)==0x10);
static_assert(offsetof(Speech_Queued_TP,Sample)==0x14);
static_assert(sizeof(Speech_Queued_TP)==0x18);
using Speech_Callback_TP=void (*)(void*);
struct Speech_Manager_TP { std::uint8_t Enabled; std::uint8_t Pad01[3]; std::int32_t Paused; std::uint8_t Pad08[0x58]; game_stl::Vector<Speech_Queued_TP*> Queue; DynamicVectorClass<Speech_Callback_TP> Callbacks; };
static_assert(offsetof(Speech_Manager_TP,Enabled)==0);
static_assert(offsetof(Speech_Manager_TP,Paused)==4);
static_assert(offsetof(Speech_Manager_TP,Queue)==0x60);
static_assert(offsetof(Speech_Manager_TP,Callbacks)==0x78);
void Append_Bytes_TP(game_stl::String* text,const char* data,std::uint64_t length) {
    if(text->Capacity-text->Size<length) leaf::Grow_String_Append_SW(text,length,0,data,length);
    else { auto* destination=String_Data_TP(text)+text->Size; text->Size+=length; std::memmove(destination,data,length); destination[length]=0; }
}
void Remove_Speech_TP(Speech_Manager_TP* manager,Speech_Queued_TP** position) {
    auto* node=*position; node->Event=nullptr; node->Language=node->Stream=node->Sample=-1; node->Active=0;
    game_stl::Game_Delete(node,0x18);
    std::memmove(position,position+1,static_cast<std::size_t>(manager->Queue.Last-(position+1))*8); --manager->Queue.Last;
}
}
namespace leaf {
void Update_Speech_Queue_TP(void* self) {
    auto* manager=static_cast<Speech_Manager_TP*>(self);
    if(!manager->Enabled || manager->Paused>0 || manager->Queue.First==manager->Queue.Last) return;
    auto** position=manager->Queue.First; auto* node=*position; auto* event=node->Event;
    if(node->Active) {
        if(Is_Ambient_Stream_Playing(audio::Primary_Audio_Field<void,0xf40>(),node->Stream)) return;
        Debug_Printf("SpeechEventManager: Event %s: Speech stream ended naturally (System_Update) - removing from queue.\012",node->Event->Name.c_str());
        Remove_Speech_TP(manager,position);
        audio::Dispatch_Speech_Callbacks(*static_cast<audio::Speech_Manager*>(self),reinterpret_cast<audio::Speech_Event*>(event),true);return;
    }
    const auto index=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(event->Samples.size())-1);
    const auto* source=event->Samples.First+index;
    game_stl::String sample;game_stl::Construct_Empty(&sample);
    struct Sample_Guard{game_stl::String& Value;~Sample_Guard(){game_stl::Tidy(&Value);}} sampleGuard{sample};
    leaf::Assign_String_TA(&sample,source->c_str(),source->Size);
    if(node->Language) { const auto* localized=Localize_Audio_Suffix_CN(String_Data_TP(&sample),node->Language); Assign_String_TA(&sample,localized,std::strlen(localized)); }
    auto path=audio::Speech_Path(std::string_view(sample.c_str(),sample.Size),node->Language);
    Debug_Printf("SpeechEventManager: Event %s: Starting queued speech stream playback for sample %s - volume = %d\012",event->Name.c_str(),path.c_str(),static_cast<std::uint32_t>(event->Volume));
    const auto stream=Open_Prioritized_Stream_NV(audio::Primary_Audio_Field<void,0xf40>(),&path,static_cast<float>(event->Volume)/100.0f,3,0.0f,0.5f);
    if(stream==-1) {
        node->Active=0; node->Stream=node->Sample=-1;
        audio::Dispatch_Speech_Callbacks(*static_cast<audio::Speech_Manager*>(self),reinterpret_cast<audio::Speech_Event*>(event),false);
        for(auto** queued=manager->Queue.First;queued!=manager->Queue.Last;++queued) {
            auto* current=*queued;
            if(current && current->Event && current==node && current->Event==event) { Remove_Speech_TP(manager,queued); break; }
        }
    } else {
        Debug_Printf("SpeechEventManager: Event %s: Speech stream %s started successfully.\012",event->Name.c_str(),path.c_str()); node->Sample=index; node->Active=1; node->Stream=stream;
    }
}
REIMPL_REPLACE(0x140321dc0,leaf::Update_Speech_Queue_TP);
}

namespace {
// ObjectPersistenceClass save records, from 0x1402b1d10 and its append helpers.
struct Persistent_Record_TP {
    std::uint32_t Type; std::int32_t FirstPlayer,SecondPlayer; std::uint8_t Pad0c[4];
    DynamicVectorClass<std::uint32_t> Members; std::uint32_t Mask; std::uint8_t Pad2c[4]; game_stl::String Name; std::uint8_t Flag; std::uint8_t Pad51[7];
};
static_assert(offsetof(Persistent_Record_TP,Type)==0);
static_assert(offsetof(Persistent_Record_TP,FirstPlayer)==4);
static_assert(offsetof(Persistent_Record_TP,SecondPlayer)==8);
static_assert(offsetof(Persistent_Record_TP,Members)==0x10);
static_assert(offsetof(Persistent_Record_TP,Mask)==0x28);
static_assert(offsetof(Persistent_Record_TP,Name)==0x30);
static_assert(offsetof(Persistent_Record_TP,Flag)==0x50);
static_assert(sizeof(Persistent_Record_TP)==0x58);
struct Persistent_Transform_TP { std::uint32_t Type; std::uint8_t Pad04[4]; void* Object; std::int32_t Index; float Position[3],Rotation[3]; std::uint8_t Flags[3]; std::uint8_t Pad2f; };
static_assert(offsetof(Persistent_Transform_TP,Type)==0);
static_assert(offsetof(Persistent_Transform_TP,Object)==8);
static_assert(offsetof(Persistent_Transform_TP,Index)==0x10);
static_assert(offsetof(Persistent_Transform_TP,Position)==0x14);
static_assert(offsetof(Persistent_Transform_TP,Rotation)==0x20);
static_assert(offsetof(Persistent_Transform_TP,Flags)==0x2c);
static_assert(sizeof(Persistent_Transform_TP)==0x30);
struct Persistent_Map_TP { std::uint8_t State[0x40]; };
struct Persistent_Map_Node_TP { void* Next; void* Previous; std::uint32_t Key; std::uint8_t Pad14[4]; DynamicVectorClass<std::uint32_t> Members; };
static_assert(offsetof(Persistent_Map_Node_TP,Members)==0x18);
struct Persistent_Insert_TP { Persistent_Map_Node_TP* Node; std::uint8_t Inserted; std::uint8_t Pad09[7]; };
static_assert(sizeof(Persistent_Insert_TP)==0x10);
struct Persistence_TP {
    std::uint8_t Pad00[0x468]; DynamicVectorClass<Persistent_Record_TP> First,Second; Persistent_Map_TP MemberMap,OtherMap;
    std::uint64_t SavedOwner; std::uint32_t Value520,Value524; void* Object; std::uint32_t Value530; std::uint8_t Pad534[4]; std::uint32_t Value538,Value53c;
    std::uint8_t Pad540[0xb0]; DynamicVectorClass<Persistent_Transform_TP> Transforms; std::uint8_t Pad608[0x10]; std::uint32_t Value618,Value61c;
};
static_assert(offsetof(Persistence_TP,First)==0x468);
static_assert(offsetof(Persistence_TP,Second)==0x480);
static_assert(offsetof(Persistence_TP,MemberMap)==0x498);
static_assert(offsetof(Persistence_TP,OtherMap)==0x4d8);
static_assert(offsetof(Persistence_TP,SavedOwner)==0x518);
static_assert(offsetof(Persistence_TP,Value520)==0x520);
static_assert(offsetof(Persistence_TP,Value524)==0x524);
static_assert(offsetof(Persistence_TP,Object)==0x528);
static_assert(offsetof(Persistence_TP,Value530)==0x530);
static_assert(offsetof(Persistence_TP,Value538)==0x538);
static_assert(offsetof(Persistence_TP,Value53c)==0x53c);
static_assert(offsetof(Persistence_TP,Transforms)==0x5f0);
static_assert(offsetof(Persistence_TP,Value618)==0x618);
static_assert(offsetof(Persistence_TP,Value61c)==0x61c);
void Copy_Dword_Vector_TP(DynamicVectorClass<std::uint32_t>* destination,const DynamicVectorClass<std::uint32_t>* source) {
    if(destination==source) return;
    foundation::free_dynamic_vector_storage(destination);
    destination->VectorMax=source->VectorMax; destination->IsAllocated=source->IsAllocated;
    if(destination->VectorMax) {
        foundation::set_dword_vector_capacity(destination,static_cast<std::uint32_t>(destination->VectorMax),0,1);
        for(std::int32_t i=0;i<source->ActiveCount;++i) destination->Vector[i]=source->Vector[i];
        destination->ActiveCount=source->ActiveCount;
    }
}
void Release_Dword_Vector_TP(DynamicVectorClass<std::uint32_t>* vector) {
    if(!vector->Vector) return;
    if(vector->IsAllocated) {
        using Heap=HANDLE (WINAPI*)(); using Free=BOOL (WINAPI*)(HANDLE,DWORD,void*);
        const auto heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))(); (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector->Vector);
    } else game_stl::Game_Delete(vector->Vector,0);
}
DynamicVectorClass<std::uint32_t>* Persistent_Members_TP(Persistent_Map_TP* map,const std::int32_t* key) {
    Persistent_Insert_TP result;
    auto* inserted=static_cast<Persistent_Insert_TP*>(leaf::Insert_Persistent_Units_QP(map,&result,key)); return &inserted->Node->Members;
}
void Read_Persistent_Record_TP(ChunkReaderClass* reader,DynamicVectorClass<Persistent_Record_TP>* records) {
    Persistent_Record_TP record; record.Type=record.Mask=0x3fffff; record.FirstPlayer=record.SecondPlayer=-1;
    engine::modes::Install_Vector_Table(&record.Members,engine::modes::Vector_Kind::Indices); record.Members.Vector=nullptr; record.Members.ActiveCount=0; record.Members.VectorMax=0; record.Members.IsAllocated=-1;
    record.Name.Pointer=nullptr; game_stl::Construct_Empty(&record.Name); record.Flag=0;
    while(reader->Open_Micro_Chunk()) {
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 0: reader->Read(&record.Type,4,nullptr); break;
        case 1: reader->Read(&record.FirstPlayer,4,nullptr); break;
        case 2: reader->Read(&record.SecondPlayer,4,nullptr); break;
        case 0x12: reader->Read_String(reinterpret_cast<std::string*>(&record.Name),nullptr); break;
        case 0x1c: reader->Read(&record.Flag,1,nullptr); break;
        case 0x1f: reader->Read(&record.Mask,4,nullptr); break;
        default: break;
        }
        reader->Close_Micro_Chunk();
    }
    const auto capacity=records->VectorMax;
    if(records->ActiveCount>=capacity) leaf::Resize_Selection_Records_PQ(records,capacity+(capacity/10<10?10:capacity/10),0,1);
    auto* destination=records->Vector+records->ActiveCount++;
    destination->Type=record.Type; destination->FirstPlayer=record.FirstPlayer; destination->SecondPlayer=record.SecondPlayer;
    Copy_Dword_Vector_TP(&destination->Members,&record.Members); destination->Mask=record.Mask;
    if(&destination->Name!=&record.Name) leaf::Assign_String_TA(&destination->Name,record.Name.c_str(),record.Name.Size);
    destination->Flag=record.Flag; game_stl::Tidy(&record.Name);
    Release_Dword_Vector_TP(&record.Members);
}
}
namespace leaf {
std::uint32_t Load_Object_Persistence_TP(void* self,void* input) {
    auto* object=static_cast<Persistence_TP*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    DynamicVectorClass<std::uint32_t> temporary[4];
    for(auto& vector:temporary) { leaf::Install_Persistent_Units_Vector_QP(&vector); vector.Vector=nullptr; vector.ActiveCount=0; vector.VectorMax=0; vector.IsAllocated=0; }
    std::uint8_t success=1; std::uint32_t objectId=0;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0x461: success&=static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,&object->First.Vector[object->First.ActiveCount-1].Members)); break;
        case 0x462: success&=static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,&object->Second.Vector[object->Second.ActiveCount-1].Members)); break;
        case 0x463: Read_Persistent_Record_TP(reader,&object->First); break;
        case 0x464: Read_Persistent_Record_TP(reader,&object->Second); break;
        case 0x465: success&=static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,&temporary[0])); break;
        case 0x466: success&=static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,&temporary[1])); break;
        case 0x467: success&=static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,&temporary[2])); break;
        case 0x468: success&=static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,&temporary[3])); break;
        case 0x469:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 3:
                    success&=static_cast<std::uint8_t>(reader->Read(&object->SavedOwner,8,nullptr));
                    if(object->SavedOwner) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&object->SavedOwner),object->SavedOwner,0,0);
                    break;
                case 4: reader->Read(&object->Value538,4,nullptr); break;
                case 5: reader->Read(&object->Value53c,4,nullptr); break;
                case 6: reader->Read(&object->Value530,4,nullptr); break;
                case 7: reader->Read(&object->Value520,4,nullptr); break;
                case 8: reader->Read(&object->Value524,4,nullptr); break;
                case 9: reader->Read(&objectId,4,nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            if(objectId) object->Object=Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),objectId);
            break;
        case 0x46b:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 10: { std::uint64_t saved=0; success&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr)); foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self)); break; }
                case 0x1b: reader->Read(&object->Value61c,4,nullptr); break;
                case 0x1e: reader->Read(&object->Value618,4,nullptr); break;
                default: success=0; break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 0x480:
            while(reader->Open_Chunk()) {
                if(reader->Cur_Chunk_Id()==0x481) {
                    Persistent_Transform_TP transform; transform.Type=0; transform.Object=nullptr; transform.Index=-1;
                    for(auto& value:transform.Position) value=0; for(auto& value:transform.Rotation) value=0; for(auto& flag:transform.Flags) flag=0;
                    while(reader->Open_Micro_Chunk()) {
                        switch(reader->Cur_Micro_Chunk_Id()) {
                        case 0x13: reader->Read(&transform.Type,4,nullptr); break;
                        case 0x14: { std::uint32_t id=0xffffffff; success&=static_cast<std::uint8_t>(reader->Read(&id,4,nullptr)); transform.Object=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id):nullptr; break; }
                        case 0x15: reader->Read(&transform.Index,4,nullptr); break;
                        case 0x16: for(auto& value:transform.Position) success&=static_cast<std::uint8_t>(reader->Read(&value,4,nullptr)); break;
                        case 0x17: for(auto& value:transform.Rotation) success&=static_cast<std::uint8_t>(reader->Read(&value,4,nullptr)); break;
                        case 0x18: reader->Read(&transform.Flags[0],1,nullptr); break;
                        case 0x19: reader->Read(&transform.Flags[1],1,nullptr); break;
                        case 0x1a: reader->Read(&transform.Flags[2],1,nullptr); break;
                        default: break;
                        }
                        reader->Close_Micro_Chunk();
                    }
                    if(transform.Object) Append_Record48_QJ(&object->Transforms,&transform);
                }
                reader->Close_Chunk();
            }
            break;
        case 0x491: {
            std::int32_t key=-1;
            while(reader->Open_Chunk()) {
                switch(reader->Cur_Chunk_Id()) {
                case 0x492:
                    while(reader->Open_Micro_Chunk()) { if(reader->Cur_Micro_Chunk_Id()==0x20) reader->Read(&key,4,nullptr); reader->Close_Micro_Chunk(); }
                    break;
                case 0x493: success&=static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,Persistent_Members_TP(&object->MemberMap,&key))); break;
                case 0x494: success&=static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,Persistent_Members_TP(&object->OtherMap,&key))); break;
                default: break;
                }
                reader->Close_Chunk();
            }
            break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    std::int32_t first=-1,second=-1;
    const auto* owner=object->Second.ActiveCount>0?object->Second.Vector:(object->First.ActiveCount>0?object->First.Vector:nullptr);
    if(owner) { first=owner->FirstPlayer; second=owner->SecondPlayer; }
    for(std::size_t i=0;i<4;++i) if(temporary[i].ActiveCount>0) Copy_Dword_Vector_TP(Persistent_Members_TP(i<2?&object->MemberMap:&object->OtherMap,i%2?&second:&first),&temporary[i]);
    for(std::size_t i=4;i!=0;--i) Release_Dword_Vector_TP(&temporary[i-1]);
    return success;
}
REIMPL_REPLACE(0x1402b1d10,leaf::Load_Object_Persistence_TP);
}

namespace engine::ai {
bool Galactic_Player_Callback_669b00(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Maximum_Production_Timing_TP(p,in,const_cast<double*>(out)))!=0;}
}
