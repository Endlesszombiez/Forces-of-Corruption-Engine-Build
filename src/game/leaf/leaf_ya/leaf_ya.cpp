#include "game/production/cancellation.hpp"
#include "game/ui/battle_load_controls.hpp"
#include "game/ui/battle_load.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/ai/galactic_evaluators.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_ex/keyed_notification_query.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/players/color_lookup.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ability/callbacks.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/checkbox.hpp"
#include "game/application/runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/statics/static_templates.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/queued_passes.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/terrain_renderer_resources.hpp"
#include "game/render/sorted_tasks.hpp"
#include "game/render/queued_geometry.hpp"
#include "game/render/render_features.hpp"
#include "game/render/frame_completion.hpp"
#include "game/render/scene_composition.hpp"
#include <system_error>
#include <exception>
#include "game/render/primitive_effects.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/effect_instance.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/render_references.hpp"
#include "game/render/application_state.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
// Original names unknown. Layouts and control flow follow the assigned x64 routines.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <cstdio>
#include "leaf_api_ya.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_xx/leaf_api_xx.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
#include "game/render/device.hpp"
#include <cmath>
#include "game/statics/singletons.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include <cstring>
#pragma warning(disable: 4700 4701)
namespace {
#define FIELD(T, M, O) static_assert(offsetof(T, M) == O)
struct Callback_YA { void* Function; std::uint32_t Adjustment; std::uint32_t Unwritten; };
FIELD(Callback_YA,Function,0); FIELD(Callback_YA,Adjustment,8); FIELD(Callback_YA,Unwritten,12);
struct Evaluator_YA { void* Vtable; std::uint8_t Pad08[0x10]; void* Secondary; std::uint8_t Pad20[0x68]; Callback_YA Callback; std::uint32_t Mode; std::uint32_t Zero; void* Head; std::uint64_t Size; };
FIELD(Evaluator_YA,Vtable,0); FIELD(Evaluator_YA,Secondary,0x18); FIELD(Evaluator_YA,Callback,0x88); FIELD(Evaluator_YA,Mode,0x98); FIELD(Evaluator_YA,Zero,0x9c); FIELD(Evaluator_YA,Head,0xa0); FIELD(Evaluator_YA,Size,0xa8);
struct Head_YA { Head_YA* Left; Head_YA* Parent; Head_YA* Right; std::uint16_t Flags; };
FIELD(Head_YA,Left,0); FIELD(Head_YA,Parent,8); FIELD(Head_YA,Right,0x10); FIELD(Head_YA,Flags,0x18);
struct Evaluator_Spec_YA { std::uintptr_t Callback; std::uintptr_t Key; std::uint32_t Mode; };
// VisiblePerceptualEvaluatorClass specializations; RTTI verified at both vtables.
void* New_Visible_Evaluator_YA(const Evaluator_Spec_YA& spec, bool tactical, bool inlined) {
    if(!tactical)return engine::ai::New_Galactic_Player_Callback(spec.Callback,static_cast<std::int32_t>(spec.Mode));
    void* allocation=game_stl::Game_New(0xb0);
    if(!allocation) return nullptr;
    Callback_YA callback; callback.Function=reimpl::at<void>(spec.Callback); callback.Adjustment=0;
    if(!inlined) return reimpl::original<void*(*)(void*,const std::uint32_t*,std::uint32_t)>(tactical?0x14072c4d0:0x140665ec0)(allocation,reinterpret_cast<const std::uint32_t*>(&callback),spec.Mode);
    auto* evaluator=static_cast<Evaluator_YA*>(allocation);
    game::Construct_Perceptual_Evaluator(evaluator);
    reimpl::use_original_vtable(evaluator,tactical?0x1408ce8a8:0x1408b48d0);
    reimpl::use_original_vtable(&evaluator->Secondary,tactical?0x1408ce8f8:0x1408b4920);
    std::memcpy(&evaluator->Callback,&callback,sizeof callback);
    evaluator->Mode=spec.Mode; evaluator->Zero=0; evaluator->Head=nullptr; evaluator->Size=0;
    auto* head=static_cast<Head_YA*>(game_stl::Game_New(0x80));
    head->Left=head; head->Parent=head; head->Right=head; head->Flags=0x101; evaluator->Head=head;
    return evaluator;
}
struct Player_State_YA { std::uint8_t Pad00[0x34]; std::int32_t Mode; };
FIELD(Player_State_YA,Mode,0x34);
struct Player_Context_YA { std::uint8_t Pad00[0x28]; Player_State_YA* State; };
FIELD(Player_Context_YA,State,0x28);
struct Planet_Context_YA { std::uint8_t Pad00[0x188]; void* Type; };
FIELD(Planet_Context_YA,Type,0x188);
struct Evaluator_Owner_YA { std::uint8_t Pad00[0x98]; Planet_Context_YA* Planet; Player_Context_YA* Player; };
FIELD(Evaluator_Owner_YA,Planet,0x98); FIELD(Evaluator_Owner_YA,Player,0xa0);
struct Terrain_Owner_YA { std::uint8_t Pad00[8]; void* Terrain; std::uint8_t Pad10[0x108]; void* Tree; };
FIELD(Terrain_Owner_YA,Terrain,8); FIELD(Terrain_Owner_YA,Tree,0x118);
struct Query_Owner_YA { std::uint8_t Pad00[0x98]; void* Provider; };
FIELD(Query_Owner_YA,Provider,0x98);
// Copy_Object_Key_Owner writes through +0x29; original local spans 0x30 bytes.
struct Key_Copy_YA { std::int32_t Values[4]; std::uint8_t Rest[0x20]; };
FIELD(Key_Copy_YA,Values,0); FIELD(Key_Copy_YA,Rest,0x10); static_assert(sizeof(Key_Copy_YA)==0x30);
}
namespace leaf {
void Initialize_Galactic_Player_Evaluators_YA(void* self) {
    Initialize_Player_Evaluators_XV(self);
    static constexpr Evaluator_Spec_YA specs[] = {
        {0x140667fb0,0x140a43d2c,0x7},
        {0x14066a420,0x140a43d30,0x7},
        {0x140667f70,0x140a43d3c,0x7},
        {0x14066a3e0,0x140a43d44,0x7},
        {0x140667f90,0x140a43d40,0x7},
        {0x14066a400,0x140a43d48,0x7},
        {0x140669110,0x140a43d04,0x7},
        {0x140669420,0x140a43d58,0x7},
        {0x1406698f0,0x140a43d4c,0xffffffff},
        {0x140669ca0,0x140a43d50,0x7},
        {0x1406699c0,0x140a43d64,0x0},
        {0x140669b00,0x140a43d6c,0x0},
        {0x140667570,0x140a43d84,0x9},
        {0x140667750,0x140a43d88,0x9},
        {0x140667110,0x140a43d8c,0x9},
        {0x140667100,0x140a43d90,0x5},
        {0x14066a3c0,0x140a43d98,0x5},
        {0x140669f40,0x140a43d94,0x5},
        {0x14066b1b0,0x140a43d9c,0x5},
        {0x1406682b0,0x140a43da0,0x5},
        {0x140666de0,0x140a43de8,0x6},
        {0x140666af0,0x140a43de4,0x6},
        {0x140668a70,0x140a43dfc,0x3},
        {0x1406689f0,0x140a43e00,0x3},
        {0x140668a30,0x140a43db8,0x3},
        {0x140669f20,0x140a43cb0,0x4},
        {0x140669f00,0x140a43cac,0x4},
        {0x140667120,0x140a43e84,0x5},
        {0x140669f30,0x140a43e90,0x4},
        {0x140669f10,0x140a43e94,0x4},
        {0x1406679a0,0x140a43e98,0x6},
        {0x140668990,0x140a43ea4,0x0},
        {0x1406689c0,0x140a43ea8,0x0},
        {0x14066b8b0,0x140a43eb4,0x0},
        {0x14066b860,0x140a43eb8,0x0},
        {0x14066b950,0x140a43eac,0x0},
        {0x14066b900,0x140a43eb0,0x0},
        {0x14066aef0,0x140a43d80,0x3},
        {0x14066af70,0x140a43ebc,0x3},
        {0x14066b9a0,0x140a43ecc,0x0},
        {0x14066b1c0,0x140a43d0c,0xa},
        {0x1406682c0,0x140a43d08,0xa},
        {0x14066b3c0,0x140a43ef8,0x4},
        {0x14066aa70,0x140a43f40,0x3},
        {0x14066aa50,0x140a43f44,0x3},
        {0x14066aa60,0x140a43f3c,0x3},
        {0x140668ab0,0x140a43f5c,0x8},
        {0x140666900,0x140a43fcc,0xf},
    };
    for(std::size_t i=0;i<sizeof(specs)/sizeof(specs[0]);++i) {
        const auto token = engine::ai::Perception_Token_Slot(specs[i].Key);
        if (token == -1) continue; // Not defined by this title.
        void* evaluator=New_Visible_Evaluator_YA(specs[i],false,i<15);
        Insert_Evaluator_Record_QR(self,static_cast<std::uint32_t>(token),evaluator);
    }
    auto* owner=static_cast<Evaluator_Owner_YA*>(self);
    if(owner->Player->State->Mode==0) {
        if(owner->Planet && owner->Planet->Type) {
            game_stl::String name;
            void* text=Make_Planet_Name_UT(&name,owner->Planet->Type);
            void* root=leaf::Create_Root_Lookup_By_Name_CX(static_cast<const std::string*>(text));
            Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e04>(),root);
            Tidy_String_Member_Entry(&name);
        } else Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e04>(),engine::ai::New_Root_Lookup_Evaluator());
    }
}
REIMPL_REPLACE(0x14066b9f0,leaf::Initialize_Galactic_Player_Evaluators_YA);

bool Initialize_Tactical_Location_Evaluators_YA(void* self) {
    Register_Visible_Evaluator_XO(self);
    static constexpr Evaluator_Spec_YA specs[] = {
        {0x14072de30,0x140a43e14,0xa},
        {0x14072d5d0,0x140a43e18,0x9},
        {0x14072de10,0x140a43c78,0x0},
        {0x14072d5b0,0x140a43c7c,0x0},
        {0x14072de20,0x140a43e3c,0x0},
        {0x14072d5c0,0x140a43e40,0x0},
        {0x1406dfbb8,0x140a43d34,0x7},
        {0x140254a14,0x140a43d38,0x7},
        {0x14072cf10,0x140a43e10,0x0},
        {0x14072c65c,0x140a43e4c,0xffffffff},
        {0x14072c664,0x140a43f34,0xffffffff},
        {0x14072d600,0x140a43e54,0x8},
        {0x14072de60,0x140a43e58,0xb},
        {0x14072d5e0,0x140a43e5c,0x0},
        {0x14072de40,0x140a43e60,0x0},
        {0x14072d5f0,0x140a43e64,0x0},
        {0x14072de50,0x140a43e68,0x0},
        {0x14072de70,0x140a43ee0,0xa},
        {0x14072d610,0x140a43ee4,0xa},
        {0x14072d5a0,0x140a43c94,0x2},
        {0x14072d590,0x140a43f48,0x2},
    };
    for(std::size_t i=0;i<sizeof(specs)/sizeof(specs[0]);++i) {
        void* evaluator=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::TacticalLocation,specs[i].Callback,static_cast<std::int32_t>(specs[i].Mode));
        const bool inserted=engine::ai::Publish_New_Child_Evaluator(self,*reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(specs[i].Key)),evaluator);
        if(i+1==sizeof(specs)/sizeof(specs[0])) return inserted;
    }
    return false;
}
REIMPL_REPLACE(0x14072ef80,leaf::Initialize_Tactical_Location_Evaluators_YA);

std::uint32_t Initialize_Terrain_Patch_Tree_YA(void* self){return engine::graphics::Initialize_Terrain_Renderer_Tree(self);}

bool Query_Provider_Key_Count_YA(void* self,std::uintptr_t pass_rdx,double* result) {
    void* provider=static_cast<Query_Owner_YA*>(self)->Provider;
    if(!provider) return false;
    // signature from call site 0x14065e9a5: rcx provider, edx=3, r8 is untouched input.
    void* query=reinterpret_cast<void*(*)(void*,std::uint32_t,double*)>((*static_cast<void***>(provider))[2])(provider,3,result);
    (void)pass_rdx;
    // signature from call site 0x14065e9ae: rcx is the result; rdx is vtable scratch.
    const void* source=reinterpret_cast<const void*(*)(void*)>((*static_cast<void***>(query))[0x98/8])(query);
    Key_Copy_YA copy;
    Copy_Object_Key_Owner_XR(&copy,source);
    *result=static_cast<double>(copy.Values[3]);
    leaf::Reset_Map_Pair_JL(&copy);
    return true;
}
REIMPL_REPLACE(0x14065e980,leaf::Query_Provider_Key_Count_YA);
// Callback thunk; target reads only rcx and returns void (leaf_xx declaration).
void Recompute_Category_Modifiers_Thunk_YA(std::uintptr_t,std::uintptr_t,void* object) {
    Recompute_Category_Modifiers_XX(object);
}
REIMPL_REPLACE(0x14072bf80,leaf::Recompute_Category_Modifiers_Thunk_YA);
} // namespace leaf

namespace {
struct Cursor_Mode_YA { std::uint8_t Pad00[0x34a]; std::uint8_t Changed; std::uint8_t Pad34b[0x31]; std::uint32_t State; std::uint8_t Pad380[0x10]; float X,Y,SavedX,SavedY; };
FIELD(Cursor_Mode_YA,Changed,0x34a); FIELD(Cursor_Mode_YA,State,0x37c); FIELD(Cursor_Mode_YA,X,0x390); FIELD(Cursor_Mode_YA,Y,0x394); FIELD(Cursor_Mode_YA,SavedX,0x398); FIELD(Cursor_Mode_YA,SavedY,0x39c);
struct Decal_Node_YA { Decal_Node_YA* Left; Decal_Node_YA* Parent; Decal_Node_YA* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; std::uint32_t Hash; std::uint8_t Pad24[4]; void* Event; };
FIELD(Decal_Node_YA,Left,0); FIELD(Decal_Node_YA,Parent,8); FIELD(Decal_Node_YA,Right,0x10); FIELD(Decal_Node_YA,Nil,0x19); FIELD(Decal_Node_YA,Hash,0x20); FIELD(Decal_Node_YA,Event,0x28);
struct Decal_Map_YA { std::uint8_t Pad00[0x30]; Decal_Node_YA* Head; std::uint64_t Size; };
FIELD(Decal_Map_YA,Head,0x30); FIELD(Decal_Map_YA,Size,0x38);
struct Spline_Editor_YA { std::uint8_t Pad00[0x20]; std::uint8_t Spline[0xc8]; std::uint8_t PadE8[4]; std::int32_t Selection; std::uint8_t PadF0[0xc0]; std::int32_t* First; std::int32_t* Last; };
FIELD(Spline_Editor_YA,Spline,0x20); FIELD(Spline_Editor_YA,Selection,0xec); FIELD(Spline_Editor_YA,First,0x1b0); FIELD(Spline_Editor_YA,Last,0x1b8);
struct Weapon_State_YA { std::uint8_t Pad00[0x28]; std::uint8_t Active; };
FIELD(Weapon_State_YA,Active,0x28);
struct Weapon_Object_YA { void** Vtable; std::uint8_t Pad08[0x50]; std::int32_t Owner; std::uint8_t Pad5c[0xfc]; Weapon_State_YA* Weapon; };
FIELD(Weapon_Object_YA,Vtable,0); FIELD(Weapon_Object_YA,Owner,0x58); FIELD(Weapon_Object_YA,Weapon,0x158);
struct Weapon_Holder_YA { std::uint8_t Pad00[0x28]; Weapon_Object_YA* Object; };
FIELD(Weapon_Holder_YA,Object,0x28);
struct Signed_Node_YA { Signed_Node_YA* Next; Signed_Node_YA* Prev; std::int32_t Key; };
FIELD(Signed_Node_YA,Next,0); FIELD(Signed_Node_YA,Prev,8); FIELD(Signed_Node_YA,Key,0x10);
struct Signed_Bucket_YA { Signed_Node_YA* First; Signed_Node_YA* Last; };
FIELD(Signed_Bucket_YA,First,0); FIELD(Signed_Bucket_YA,Last,8);
struct Notification_Owner_YA { std::uint8_t Pad00[0x238]; std::uint64_t HashState; Signed_Node_YA* Head; std::uint8_t Pad248[8]; Signed_Bucket_YA* Buckets; std::uint8_t Pad258[0x10]; std::uint64_t Mask; };
FIELD(Notification_Owner_YA,HashState,0x238); FIELD(Notification_Owner_YA,Head,0x240); FIELD(Notification_Owner_YA,Buckets,0x250); FIELD(Notification_Owner_YA,Mask,0x268);
struct Notification_Key_YA { std::uint8_t Pad00[0xec]; std::int32_t Id; };
FIELD(Notification_Key_YA,Id,0xec);
struct Player_Record_YA { std::uint8_t Pad00[0x68]; void* Data; };
FIELD(Player_Record_YA,Data,0x68);
}
namespace leaf {
void Play_Selected_Alias_YA() {
    const auto index=*reimpl::at<std::int32_t>(0x140a1223c);
    if(index<0) return;
    game_stl::String name; name.Pointer=nullptr; name.Size=0; name.Capacity=15;
    auto* source=static_cast<game_stl::String*>(Get_Record32_SD(*reimpl::at<void*>(0x140a625f8),static_cast<std::uint32_t>(index)));
    if(&name!=source) leaf::Assign_String_TA(&name,source->c_str(),source->Size);
    void* event=Find_Cinematic_By_Alias_CL(audio::Speech_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name));
    if(event) Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),event);
    else { event=Find_SFX_By_Alias_CL(audio::Primary_Sound_Manager_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name)); if(event) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,::engine::constants::Scalar_One,0,0); }
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x140123a30,leaf::Play_Selected_Alias_YA);
bool Begin_Battle_Flyby_At_Cursor_YA(void* self,void* first,void* second,std::int32_t kind) {
    auto* mode=static_cast<Cursor_Mode_YA*>(self);
    CURSORINFO cursor; cursor.cbSize=24; cursor.flags=0;
    using Cursor_Fn=BOOL(WINAPI*)(PCURSORINFO);
    const bool valid=(*reimpl::at<Cursor_Fn>(reimpl::Import::USER32_GetCursorInfo))(&cursor)!=0;
    mode->X=valid?static_cast<float>(cursor.ptScreenPos.x):0.0f;
    mode->Y=valid?static_cast<float>(cursor.ptScreenPos.y):0.0f;
    mode->SavedX=mode->X; mode->SavedY=mode->Y;
    if(mode->State>1) Reset_State_Block(self);
    const bool result=Set_Battle_Flyby_Camera_XM(self,*engine::modes::Manager_Field<void*,0x38>(),first,second,kind);
    if(result) { mode->State=3; mode->Changed=1; }
    return result;
}
REIMPL_REPLACE(0x1402ccf30,leaf::Begin_Battle_Flyby_At_Cursor_YA);
bool Emit_Named_Terrain_Decal_YA(void* self,const void* text,const float* matrix) {
    const auto* name=static_cast<const game_stl::String*>(text);
    if(!name->Size) return false;
    auto* map=static_cast<Decal_Map_YA*>(self);
    if(map->Size) {
        char uppercase[256]; std::strcpy(uppercase,name->c_str());
        foundation::Uppercase(uppercase);
        const auto hash=crc32_bytes_Entry(uppercase,static_cast<std::uint32_t>(std::strlen(uppercase)),0);
        auto* candidate=map->Head; auto* node=map->Head->Parent;
        while(!node->Nil) { if(node->Hash<hash) node=node->Right; else { candidate=node; node=node->Left; } }
        if(!candidate->Nil && hash>=candidate->Hash && candidate!=map->Head && candidate->Event) {
            Emit_Terrain_Decal_XN(candidate->Event,matrix); return true;
        }
    }
    Debug_Printf("WARNING: Unable to find TerrainDecalFX event data for %s\012",name->c_str()); return false;
}
REIMPL_REPLACE(0x140470de0,leaf::Emit_Named_Terrain_Decal_YA);
bool Remove_Selected_Spline_Point_YA(void* self) {return engine::graphics::Remove_Selected_Terrain_Track_Point(*static_cast<engine::graphics::Terrain_Spline*>(self));}
REIMPL_REPLACE(0x1401560e0,leaf::Remove_Selected_Spline_Point_YA);

bool Toggle_Weapon_Activation_YA(void* self,void* object) {
    auto* unit=static_cast<Weapon_Object_YA*>(object);
    if(!unit || unit!=static_cast<Weapon_Holder_YA*>(self)->Object || !unit->Weapon) return false;
    auto* weapon=unit->Weapon;
    if(weapon->Active==1) { weapon->Active=0; return false; }
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); const auto owner=unit->Owner;
    if(!mode) return false;
    // signature from call site 0x140491bad: only rcx mode defined, eax read.
    if(reinterpret_cast<std::int32_t(*)(void*)>((*static_cast<void***>(mode))[0xe0/8])(mode)==2) {
        for(std::int32_t i=0;i<(+[](void*) -> std::int32_t { return static_cast<std::int32_t>(::tiny::Return_Constant<3>()); })(mode);++i) {
            auto* other=static_cast<Weapon_Object_YA*>(reimpl::original<void*(*)(void*,std::int32_t,std::int32_t)>(0x14035e4d0)(mode,owner,i));
            // signature from call site 0x140491bf1: rcx other, edx=0x2f; r8 is vtable scratch.
            if(other && reinterpret_cast<void*(*)(void*,std::uint32_t)>(other->Vtable[2])(other,0x2f) && other->Owner==unit->Owner && other->Weapon && other->Weapon->Active==1) {
                if(unit->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
                return false;
            }
        }
    }
    weapon->Active=1; return true;
}
REIMPL_REPLACE(0x140491b40,leaf::Toggle_Weapon_Activation_YA);
bool Play_First_Object_Notification_YA(void* self,void* object) {
    if(!object) return false;
    auto* owner=static_cast<Notification_Owner_YA*>(self);
    const auto key=static_cast<Notification_Key_YA*>(object)->Id;
    const auto seed=(static_cast<std::uint32_t>(key)^0xdeadbeef)&0x7fffffff;
    const auto raw=static_cast<std::int32_t>((seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14);
    const auto hash=raw<0?static_cast<std::int32_t>(static_cast<std::uint32_t>(raw)+0x7fffffff):raw;
    auto& bucket=owner->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&owner->Mask];
    auto* node=bucket.Last;
    if(node!=owner->Head) {
        while(node->Key>key) { if(node==bucket.First) goto insert; node=node->Prev; }
        if(node->Key>=key && node && node!=owner->Head) return false;
    }
insert:
    struct Value { std::int32_t Key; std::uint8_t Flag; } value; value.Key=key; value.Flag=1;
    std::uint8_t result[16]; Insert_Signed_Byte_NG(&owner->HashState,result,&value);
    if(Count_Pending_Notifications(audio::Primary_Sound_Manager_Field<void,0x0>())>0) return false;
    auto* player=static_cast<Player_Record_YA*>(Current_Pointer(::players::Primary_Field<void>()));
    if(!player || !player->Data) return false;
    void* event=reinterpret_cast<void*>(leaf_ex::Find_Keyed_Value_920(player->Data,reinterpret_cast<std::uint64_t>(object)));
    if(!event) return false;
    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0); return true;
}
REIMPL_REPLACE(0x140361470,leaf::Play_First_Object_Notification_YA);
} // namespace leaf

namespace {
void* New_Typed_Evaluator_YA(const Evaluator_Spec_YA& spec,std::uintptr_t primary,std::uintptr_t secondary) {
    auto* value=static_cast<Evaluator_YA*>(game_stl::Game_New(0xb0));
    if(!value) return nullptr;
    Callback_YA callback; callback.Function=reimpl::at<void>(spec.Callback); callback.Adjustment=0;
    game::Construct_Perceptual_Evaluator(value);
    reimpl::use_original_vtable(value,primary); reimpl::use_original_vtable(&value->Secondary,secondary);
    std::memcpy(&value->Callback,&callback,16); value->Mode=spec.Mode; value->Zero=0; value->Head=nullptr; value->Size=0;
    auto* head=static_cast<Head_YA*>(game_stl::Game_New(0x80));
    head->Left=head; head->Parent=head; head->Right=head; head->Flags=0x101; value->Head=head; return value;
}
struct Space_Owner_YA { std::uint8_t Pad00[0x98]; void* Source; std::uint8_t PadA0[8]; void* Root; };
FIELD(Space_Owner_YA,Source,0x98); FIELD(Space_Owner_YA,Root,0xa8);
struct Scene_Node_YA { std::uint8_t Pad00[8]; Scene_Node_YA* Next; std::uint8_t Pad10[8]; void* Object_Member; };
FIELD(Scene_Node_YA,Next,8); FIELD(Scene_Node_YA,Object_Member,0x18);
struct Scene_YA { std::uint8_t Pad00[0x40]; std::uint8_t Sentinel[8]; Scene_Node_YA* First; };
FIELD(Scene_YA,Sentinel,0x40); FIELD(Scene_YA,First,0x48);
struct Scene_Mode_YA { std::uint8_t Pad00[0x18]; Scene_YA* Scene; };
FIELD(Scene_Mode_YA,Scene,0x18);
struct Reveal_State_YA { std::uint8_t Pad00[0x2bc]; std::int32_t Revealer; };
FIELD(Reveal_State_YA,Revealer,0x2bc);
struct Reveal_Object_YA { std::uint8_t Pad00[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x1c]; float X,Y,Z; std::uint8_t Pad84[0x7c]; Reveal_State_YA* State; std::uint8_t Pad108[0x198]; void* Detector; std::uint8_t Pad2a8[0x92]; std::uint8_t Status; std::uint8_t Pad33b[0x65]; std::uint8_t Flags; };
FIELD(Reveal_Object_YA,Owner,0x58); FIELD(Reveal_Object_YA,X,0x78); FIELD(Reveal_Object_YA,Y,0x7c); FIELD(Reveal_Object_YA,Z,0x80); FIELD(Reveal_Object_YA,State,0x100); FIELD(Reveal_Object_YA,Detector,0x2a0); FIELD(Reveal_Object_YA,Status,0x33a); FIELD(Reveal_Object_YA,Flags,0x3a0);
game_stl::String Heap_Name_YA(std::uintptr_t source,std::uint64_t size,std::uint64_t capacity) {
    game_stl::String text; text.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1)); text.Size=size; text.Capacity=capacity;
    std::memcpy(text.Pointer,reimpl::at<const char>(source),size); text.Pointer[size]=0; return text;
}
struct Task_Type_YA { std::uint8_t Pad00[0x1470]; void* Space_Event; std::uint8_t Pad1478[0x38]; void* Land_Event; std::uint8_t Pad14b8[0x108]; void* Speech; };
FIELD(Task_Type_YA,Space_Event,0x1470); FIELD(Task_Type_YA,Land_Event,0x14b0); FIELD(Task_Type_YA,Speech,0x15c0);
struct List_Type_YA { std::uint8_t Pad00[0x1260]; void* Release_Event; };
FIELD(List_Type_YA,Release_Event,0x1260);
struct List_Object_YA { void** Vtable; std::uint8_t Pad08[0x290]; List_Type_YA* Type; };
FIELD(List_Object_YA,Vtable,0); FIELD(List_Object_YA,Type,0x298);
struct Object_List_YA { std::uint8_t Pad00[0x18]; std::int32_t Kind,Owner; std::uint8_t Pad20[4]; std::int32_t Counter; std::uint8_t Pad28[8]; void* Vector_Vtable; List_Object_YA** Data; std::int32_t Count; std::uint8_t Pad44[0x1c]; void* First_State; void* Second_State; std::uint8_t Pad70[0xe]; std::uint8_t Disabled; };
FIELD(Object_List_YA,Kind,0x18); FIELD(Object_List_YA,Owner,0x1c); FIELD(Object_List_YA,Counter,0x24); FIELD(Object_List_YA,Vector_Vtable,0x30); FIELD(Object_List_YA,Data,0x38); FIELD(Object_List_YA,Count,0x40); FIELD(Object_List_YA,First_State,0x60); FIELD(Object_List_YA,Second_State,0x68); FIELD(Object_List_YA,Disabled,0x7e);
struct List_Player_Data_YA { std::uint8_t Pad00[0x2120]; void* Release_Event; };
FIELD(List_Player_Data_YA,Release_Event,0x2120);
}
namespace leaf {
bool Initialize_Type_Evaluators_YA(void* self) {
    Register_Visible_Evaluator_XO(self);
    const Evaluator_Spec_YA specs[]={{0x14064ff50,0x140a43c84,0xffffffff},{0x14064fd60,0x140a43dd0,0xffffffff},{0x14064fd20,0x140a43f0c,0xffffffff}};
    bool result=false;
    // VisiblePerceptualEvaluatorClass<GameObjectTypePerceptualEvaluatorClass>.
    for(const auto& spec:specs) result=engine::ai::Publish_New_Child_Evaluator(self,*reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(spec.Key)),engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::Type,spec.Callback,static_cast<std::int32_t>(spec.Mode)));
    return result;
}
REIMPL_REPLACE(0x140650000,leaf::Initialize_Type_Evaluators_YA);
bool Initialize_Space_Ship_Evaluators_YA(void* self) {
    Register_Tactical_Unit_Evaluators_XW(self);
    auto* owner=static_cast<Space_Owner_YA*>(self);
    void* previous_root=owner->Root;
    void* pending_root=Create_Space_Location_Evaluator_OT();
    owner->Root=pending_root;
    try {
        if(owner->Source && owner->Root) engine::ai::Set_Location_Target(owner->Root,owner->Source);
        const Evaluator_Spec_YA first={0x1406d28b0,0x140a43e28,0},second={0x1406d2860,0x140a43f00,0};
        const auto first_key=*reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(first.Key));
        engine::ai::Publish_New_Child_Evaluator(self,first_key,engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::Ship,first.Callback,static_cast<std::int32_t>(first.Mode)));
        if(Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e08>(),pending_root)) pending_root=nullptr;
        else {
            owner->Root=previous_root;
            void* rejected_root=pending_root;pending_root=nullptr;
            if(rejected_root) engine::ai::Delete_Location_Evaluator(rejected_root,1);
        }
        const auto second_key=*reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(second.Key));
        return engine::ai::Publish_New_Child_Evaluator(self,second_key,engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::Ship,second.Callback,static_cast<std::int32_t>(second.Mode)));
    } catch(...) {
        auto failure=std::current_exception();
        if(pending_root) {
            owner->Root=previous_root;
            try {engine::ai::Delete_Location_Evaluator(pending_root,1);} catch(...) {}
        }
        std::rethrow_exception(failure);
    }
}
REIMPL_REPLACE(0x1406d2990,leaf::Initialize_Space_Ship_Evaluators_YA);
void Update_Stealth_Reveal_YA(void* self,std::int32_t revealer) {
    auto* object=static_cast<Reveal_Object_YA*>(self); if(!object || !object->State) return;
    auto* state=object->State; const bool was_hidden=leaf::Timeout_Check_Field_2BC_Entry(self);
    auto* scene=(*engine::modes::Manager_Field<Scene_Mode_YA*,0x38>())->Scene;
    for(auto* node=scene->First;node!=reinterpret_cast<Scene_Node_YA*>(&scene->Sentinel);node=node->Next) {
        auto* candidate=node->Object_Member?reinterpret_cast<Reveal_Object_YA*>(static_cast<std::uint8_t*>(node->Object_Member)-0x18):nullptr;
        if(!candidate || (candidate->Flags&0xc2) || candidate->Status!=0xff || !candidate->Detector || !Relate_Related_Owner_Pair_Entry(candidate,static_cast<std::uint32_t>(object->Owner),0)) continue;
        const float x=candidate->X-object->X,y=candidate->Y-object->Y,z=candidate->Z-object->Z;
        const float distance=std::sqrt((x*x+y*y)+z*z);
        if(Manager_Gated_Value(candidate)>distance) { state->Revealer=revealer; break; }
    }
    if(was_hidden && !leaf::Timeout_Check_Field_2BC_Entry(self)) {
        auto name=Heap_Name_YA(0x1408a33d8,18,31); Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0); game_stl::Tidy(&name);
    }
}
REIMPL_REPLACE(0x140592ae0,leaf::Update_Stealth_Reveal_YA);
bool Cancel_First_Task_YA(void* self,void* object,std::int32_t index,void* player,std::uint8_t refund) {
    auto* type=static_cast<Task_Type_YA*>(engine::production::Cancel_Order(
        self,object,index,player,refund==1,engine::production::Cancel_Target::First));
    if(!type)return false;
    if(type->Speech) Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),type->Speech);
    else if(Current_Pointer(::players::Primary_Field<void>())==player) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>(); void* event=nullptr;
        if(mode) {
            // signature from call site 0x1404039f0: only rcx defined; AL compared.
            if(reinterpret_cast<std::uint8_t(*)(void*)>((*static_cast<void***>(mode))[31])(mode)==1) event=type->Space_Event;
            else if((mode=*engine::modes::Manager_Field<void*,0x38>())!=nullptr) {
                // signature from call site 0x140403a16: only rcx defined; AL compared.
                if(reinterpret_cast<std::uint8_t(*)(void*)>((*static_cast<void***>(mode))[30])(mode)==1) event=type->Land_Event;
            }
            if(event) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0);
        }
    }
    return true;
}
REIMPL_REPLACE(0x140403900,leaf::Cancel_First_Task_YA);
void Release_Object_List_YA(void* self,std::int32_t owner,std::uint8_t special) {
    auto* list=static_cast<Object_List_YA*>(self);
    if(owner==-1 || list->Disabled==1 || list->Owner!=owner) return;
    if(special==1 ? list->Kind!=1 : list->Kind==3) return;
    bool played=false;
    if(special==1 && Current_Pointer_Field_4C(::players::Primary_Field<void>())==owner && list->Count>0 && list->Data[0]) {
        if(void* event=list->Data[0]->Type->Release_Event) {
            Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0);
            ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),list->Owner); played=true;
        }
    }
    if(!played) {
        auto* player=static_cast<Player_Record_YA*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner));
        if(void* event=static_cast<List_Player_Data_YA*>(player->Data)->Release_Event) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0);
    }
    for(std::int32_t i=0;i<list->Count;++i) {
        auto* object=list->Data[i]; if(!object) continue;
        // signature from call site 0x140532ff8: rcx object and edx=1.
        void* query=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,1);
        if(query) {
            // signature from call site 0x140533008: rcx query, edx=0; r8 is vtable scratch.
            reinterpret_cast<void(*)(void*,std::uint32_t)>((*static_cast<void***>(query))[39])(query,0);
            Ensure_Movement_Coordinator_UQ(object);
        }
    }
    Set_Object_List_Counters_PT(self,1); list->Owner=-1; tiny::Set_Dword_Field<0x18>(self,0);
    list->Counter=0; list->First_State=nullptr; list->Second_State=nullptr; foundation::free_dynamic_vector_storage(&list->Vector_Vtable);
}
REIMPL_REPLACE(0x140532ee0,leaf::Release_Object_List_YA);
} // namespace leaf

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
namespace {
struct Button_YA { std::uint8_t Pad00[0x10]; game_stl::String Text; std::uint8_t Pad30[0x48]; std::uint8_t Enabled; std::uint8_t Pad79[7]; void** Dispatch; std::uint8_t Pad88[8]; std::uint8_t Interactive; std::uint8_t Pad91[7]; std::uint8_t Checked; std::uint8_t Pad99[7]; std::uint8_t Texture[0x158]; std::uint32_t Checked_Rect[4],Unchecked_Rect[4]; };
FIELD(Button_YA,Text,0x10); FIELD(Button_YA,Enabled,0x78); FIELD(Button_YA,Dispatch,0x80); FIELD(Button_YA,Interactive,0x90); FIELD(Button_YA,Checked,0x98); FIELD(Button_YA,Texture,0xa0); FIELD(Button_YA,Checked_Rect,0x1f8); FIELD(Button_YA,Unchecked_Rect,0x208);
struct Button_Event_YA { std::int32_t Type; std::uint8_t Pad04[8]; std::uint8_t Checked; };
FIELD(Button_Event_YA,Type,0); FIELD(Button_Event_YA,Checked,0xc);
#pragma pack(push,1)
struct Button_Message_YA { std::int32_t Type; std::uint8_t Pad04[4]; game_stl::String Text; std::uint8_t Checked; std::uint8_t Pad29[3]; std::uint64_t First,Second; std::uint8_t Pad3c[4]; game_stl::WString Wide; std::uint8_t Tail[16]; };
#pragma pack(pop)
FIELD(Button_Message_YA,Type,0); FIELD(Button_Message_YA,Text,8); FIELD(Button_Message_YA,Checked,0x28); FIELD(Button_Message_YA,First,0x2c); FIELD(Button_Message_YA,Second,0x34); FIELD(Button_Message_YA,Wide,0x40); FIELD(Button_Message_YA,Tail,0x60); static_assert(sizeof(Button_Message_YA)==0x70);
void Set_Button_Rect_YA(Button_YA* button) { const auto* rect=button->Checked==1?button->Checked_Rect:button->Unchecked_Rect; leaf::Set_Texture_Pixel_Rect_BQ(button->Texture,rect[0],rect[1],rect[2],rect[3]); }
struct Blob_YA { void** Vtable; std::uint8_t Pad08[0x8c]; std::uint8_t Enabled; std::uint8_t Pad95[0x1b]; float Strength; std::uint8_t PadB4[4]; std::uint8_t Color[16]; std::uint8_t PadC8[0x18]; std::int32_t Count; };
FIELD(Blob_YA,Vtable,0); FIELD(Blob_YA,Enabled,0x94); FIELD(Blob_YA,Strength,0xb0); FIELD(Blob_YA,Color,0xb8); FIELD(Blob_YA,Count,0xe0);
struct Blob_Owner_YA { std::uint8_t Pad00[0x2ae6]; std::uint8_t Visible; std::uint8_t Pad2ae7; Blob_YA* Blob; };
FIELD(Blob_Owner_YA,Visible,0x2ae6); FIELD(Blob_Owner_YA,Blob,0x2ae8);
struct Blob_Mode_YA { void** Vtable; std::uint8_t Pad08[0x38]; void* Controller; std::uint8_t Pad48[0x2f0]; void* Container; };
FIELD(Blob_Mode_YA,Vtable,0); FIELD(Blob_Mode_YA,Controller,0x40); FIELD(Blob_Mode_YA,Container,0x338);
struct Blob_Player_Data_YA { std::uint8_t Pad00[0x2050]; void* Hide_Event; std::uint8_t Pad2058[0x6a8]; std::uint8_t Blob_Name[0x20]; };
FIELD(Blob_Player_Data_YA,Hide_Event,0x2050); FIELD(Blob_Player_Data_YA,Blob_Name,0x2700);
}
namespace leaf {
void Handle_Check_Button_Event_YA(void* self,void* input){engine::ui::Handle_Checkbox_Event(self,input);}
REIMPL_REPLACE(0x1401f0c40,leaf::Handle_Check_Button_Event_YA);
std::uintptr_t Toggle_Shadow_Blob_YA(void* self,void* widget,std::uint8_t suppress,std::uintptr_t pass_r9) {
    auto* owner=static_cast<Blob_Owner_YA*>(self); if(suppress && !owner->Visible) return 0;
    const auto old=owner->Visible; owner->Visible=old==0;
    if(!old) {
        if(!owner->Blob) {
            auto* mode=*engine::modes::Manager_Field<Blob_Mode_YA*,0x38>(); void* controller=mode->Controller;
            if(controller) {
                const auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
                reimpl::original<void(*)(void*,std::int32_t)>(0x1405296d0)(controller,id); pass_r9=0;
                mode=*engine::modes::Manager_Field<Blob_Mode_YA*,0x38>();
                std::int32_t kind;
                if(mode) {
                    // signature from call site 0x1402e7c55: only rcx defined, eax read.
                    kind=reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode); mode=*engine::modes::Manager_Field<Blob_Mode_YA*,0x38>();
                } else kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
                if(kind==1 && mode && mode->Container) {
                    void* container=mode->Container; auto* player=static_cast<Player_Record_YA*>(Current_Pointer(::players::Primary_Field<void>()));
                    const auto count=static_cast<std::int32_t>(Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&static_cast<Blob_Player_Data_YA*>(player->Data)->Blob_Name));
                    if(count>0) {
                        void* allocation=game_stl::Game_New(0x148); auto* blob=allocation?static_cast<Blob_YA*>(Construct_Shadow_Blob_TY(allocation)):nullptr;
                        if(owner->Blob!=blob) {
                            // signature from call site 0x1402e7cee: rcx old smart-pointer member only.
                            if(owner->Blob) reinterpret_cast<void(*)(void*)>(owner->Blob->Vtable[1])(owner->Blob);
                            owner->Blob=blob;
                            // signature from call site 0x1402e7d03: rcx new member only.
                            if(blob) reinterpret_cast<void(*)(void*)>(blob->Vtable[0])(blob);
                        }
                        owner->Blob->Count=count; float color[4];
                        auto* result=engine::graphics::Color_Set<float*(*)(void*,float,float,float,float)>(color,1.0f,1.0f,1.0f,1.0f);
                        std::memcpy(owner->Blob->Color,result,16);
                        owner->Blob->Strength=1.0f; owner->Blob->Enabled=1; Set_Byte_2c_Unless_Owner_Thread(owner->Blob,0); Append_Child_And_Set_Owner_BS(container,owner->Blob);
                    }
                }
            }
        }
        // signature from call site 0x1402e7daa: tail slot93, rcx widget, edx/r8d=0; r9 entry on no-call path, otherwise volatile/don't-care.
        return reinterpret_cast<std::uintptr_t(*)(void*,std::uint32_t,std::uint32_t,std::uintptr_t)>((*static_cast<void***>(widget))[93])(widget,0,0,pass_r9);
    }
    if(owner->Blob) {
        auto* mode=*engine::modes::Manager_Field<Blob_Mode_YA*,0x38>(); if(mode && mode->Container) Remove_Reference_NT(mode->Container,owner->Blob);
        if(owner->Blob) {
            // signature from call site 0x1402e7de4: only rcx defined.
            reinterpret_cast<void(*)(void*)>(owner->Blob->Vtable[1])(owner->Blob); owner->Blob=nullptr;
        }
    }
    auto* player=static_cast<Player_Record_YA*>(Current_Pointer(::players::Primary_Field<void>()));
    if(player) if(void* event=static_cast<Blob_Player_Data_YA*>(player->Data)->Hide_Event) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0);
    return 0;
}
REIMPL_REPLACE(0x1402e7bc0,leaf::Toggle_Shadow_Blob_YA);
}

#include <intrin.h>
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
struct Perception_Source_YA { std::uint8_t Pad00[0x28]; void* Query; };
FIELD(Perception_Source_YA,Query,0x28);
struct Perception_Context_YA { void** Vtable; std::uint8_t Pad08[8]; void* Provider; };
FIELD(Perception_Context_YA,Vtable,0); FIELD(Perception_Context_YA,Provider,0x10);
struct Perception_Cache_YA { std::uint8_t Pad00[0x10]; Perception_Context_YA* Context; game_stl::Vector<void*> Lists[6]; std::uint8_t PadA8[0x78]; std::uint8_t Bits[6][16]; std::uint8_t Pad180[0x50]; Perception_Source_YA* Source; std::int32_t Frames[6]; };
FIELD(Perception_Cache_YA,Context,0x10); FIELD(Perception_Cache_YA,Lists,0x18); FIELD(Perception_Cache_YA,Bits,0x120); FIELD(Perception_Cache_YA,Source,0x1d0); FIELD(Perception_Cache_YA,Frames,0x1d8);
struct Perception_Query_YA { void* Source; void* Filter; void* Player; std::uint8_t Flags[6]; std::uint8_t Pad1e[2]; };
FIELD(Perception_Query_YA,Source,0); FIELD(Perception_Query_YA,Filter,8); FIELD(Perception_Query_YA,Player,0x10); FIELD(Perception_Query_YA,Flags,0x18); static_assert(sizeof(Perception_Query_YA)==0x20);
game_stl::String Native_Load_Name_YA(const char* source,std::uint64_t size,std::uint64_t capacity){
    game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));name.Size=size;name.Capacity=capacity;
    std::memcpy(name.Pointer,source,size);name.Pointer[size]=0;return name;
}
bool Is_Special_Load_Mode_YA() { const auto mode=*engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Mode); return ((mode-1)&0xfffffffc)!=0 || mode==3; }
void Dispatch_Load_Progress_YA(game_stl::String& name,float value) { engine::ui::Set_Named_Progressbar_Progress(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<const std::string*>(&name),value); game_stl::Tidy(&name); }
void Enable_Begin_Button_YA() {
    game_stl::String name{};game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_BEGIN_BUTTON",16); leaf::Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<const std::string*>(&name),1); game_stl::Tidy(&name);
    game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_BEGIN_BUTTON",16); leaf::Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<const std::string*>(&name)); game_stl::Tidy(&name);
}
}
namespace leaf {
void Refresh_Perception_Cache_YA(void* self,std::int32_t index,std::uint8_t force) {
    auto* cache=static_cast<Perception_Cache_YA*>(self); if(static_cast<std::uint32_t>(index)>5) return;
    const auto frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    if(!force && cache->Frames[index]!=-1 && static_cast<std::int32_t>(frame-static_cast<std::uint32_t>(cache->Frames[index]))<=static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x20>()*10)) return;
    cache->Frames[index]=static_cast<std::int32_t>(frame);
    Perception_Query_YA query; reimpl::original<void*(*)(void*,std::uint64_t)>(0x1403eefd0)(&query,reinterpret_cast<std::uint64_t>(cache->Source->Query));
    // signature from call site 0x1406651df: only rcx context defined, rax saved.
    query.Player=reinterpret_cast<void*(*)(void*)>(cache->Context->Vtable[6])(cache->Context);
    query.Flags[0]=index==5; query.Flags[1]=index==5; query.Flags[2]=((static_cast<std::uint32_t>(index)-1)&0xfffffffb)==0; query.Flags[3]=index>=3; query.Flags[4]=index>=2;
    auto* temporary=&engine::ai::Perception_Refresh_Scratch();if(temporary->Last!=temporary->First)temporary->Last=temporary->First;
    void* provider=cache->Context->Provider;
    // signature from call site 0x14066526b: only rcx provider defined; rax is table owner.
    void*** table=reinterpret_cast<void***(*)(void*)>((*static_cast<void***>(provider))[8])(provider);
    void* singleton=engine::modes::Get_Galactic_Pathfinder();
    Collect_Perception_Groups_XW(singleton,&query,0,temporary,cache->Bits[index],index==4);
    auto& output=cache->Lists[index]; const auto count=temporary->size();
    if(count<output.size()) output.Last=output.First+count;
    else if(count>output.size()) {
        if(count>output.capacity()) Grow_Zero_Qwords_SW(&output,count);
        else { std::memset(output.Last,0,(count-output.size())*8); output.Last=output.First+count; }
    }
    for(std::int32_t i=0;i<static_cast<std::int32_t>(temporary->size());++i) {
        void* object=temporary->First[i];
        // signature from call site 0x1406653dc: rcx object, edx=3.
        void* value=reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(object))[2])(object,3);
        const auto key=gameobject::Planetary_Index(static_cast<const std::uint8_t*>(value)); output.First[i]=(*table)[key];
    }
}
REIMPL_REPLACE(0x140665160,leaf::Refresh_Perception_Cache_YA);
void Complete_Loading_UI_YA() {
    *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress)=*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Max); *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Displayed_Progress)=*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Max);
    if(!*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Has_Map) && Is_Special_Load_Mode_YA()) {
        game_stl::String name;
        if(const char* source=*engine::ui::Battle_Load_Field<const char*>(engine::ui::Battle_Load().Progress_Control)) {
            name.Pointer=nullptr; name.Size=0; name.Capacity=15; leaf::Assign_String_TA(&name,source,std::strlen(source));
        } else name=Native_Load_Name_YA("IDC_PROGRESS_SOLO",17,31);
        Dispatch_Load_Progress_YA(name,*engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Max)); Enable_Begin_Button_YA();
        name.Pointer=nullptr; name.Size=0; name.Capacity=15;
        leaf::Assign_String_TA(&name,"GUI_Text_Hint_SFX",17);
        Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0); game_stl::Tidy(&name);
    } else {
        if(!*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Player_Count)) { auto name=Native_Load_Name_YA("IDC_PROGRESS_SOLO",17,31); Dispatch_Load_Progress_YA(name,1.0f); }
        else for(std::size_t i=0;i<9;++i) if(engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Players)[i]!=-1) {
            game_stl::String name; name.Pointer=nullptr; name.Size=0; name.Capacity=15; const char* source=engine::ui::Battle_Load_Progress_Controls[i];
            leaf::Assign_String_TA(&name,source,std::strlen(source)); Dispatch_Load_Progress_YA(name,1.0f);
        }
        if(*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Has_Map) && Is_Special_Load_Mode_YA()) {
            Enable_Begin_Button_YA(); auto name=Native_Load_Name_YA("GUI_Text_Hint_SFX",17,31); Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0); game_stl::Tidy(&name);
        }
    }
    engine::application::Current().Input_Enabled=1; *engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Ready)=0;
    if(Is_Special_Load_Mode_YA()) {
        if(void* mode=*engine::modes::Manager_Field<void*,0x38>()) {
            // signature from call site 0x14008f588: only rcx mode defined; return ignored.
            reinterpret_cast<void(*)(void*)>((*static_cast<void***>(mode))[7])(mode);
            // signature from call site 0x14008f591: only rcx mode defined; AL tested.
            if(reinterpret_cast<bool(*)(void*)>((*static_cast<void***>(mode))[9])(mode)) return;
        }
        Close_Active_Object_Dialog_CW();
    }
}
REIMPL_REPLACE(0x14008eff0,leaf::Complete_Loading_UI_YA);
}

#include <cwchar>
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/ability/planet_notice.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
namespace {
struct Chat_Player_YA { game_stl::WString Name,Group; std::uint8_t Pad40[0x50]; std::int32_t Id; };
FIELD(Chat_Player_YA,Name,0); FIELD(Chat_Player_YA,Group,0x20); FIELD(Chat_Player_YA,Id,0x90);
struct Corruption_State_YA { std::uint8_t Pad00[0x2e2]; std::uint8_t Pending,Blocked; std::uint8_t Pad2e4[0x10]; std::int32_t Owner; };
FIELD(Corruption_State_YA,Pending,0x2e2); FIELD(Corruption_State_YA,Blocked,0x2e3); FIELD(Corruption_State_YA,Owner,0x2f4);
struct Corruption_Type_YA { std::uint8_t Pad00[0x140]; game_stl::WString Name; std::uint8_t Pad160[0x6a4]; float Cost; };
FIELD(Corruption_Type_YA,Name,0x140); FIELD(Corruption_Type_YA,Cost,0x804);
struct Corruption_Object_YA { void** Vtable; std::uint8_t Pad08[0x48]; std::uint32_t Id; std::uint8_t Pad54[4]; std::int32_t Owner; std::uint8_t Pad5c[0x5c]; Corruption_State_YA* State; std::uint8_t PadC0[0x1d8]; Corruption_Type_YA* Type; };
FIELD(Corruption_Object_YA,Vtable,0); FIELD(Corruption_Object_YA,Id,0x50); FIELD(Corruption_Object_YA,Owner,0x58); FIELD(Corruption_Object_YA,State,0xb8); FIELD(Corruption_Object_YA,Type,0x298);
struct Corruption_Ability_YA { void** Vtable; std::uint8_t Pad08[0x174]; float Cost_Multiplier,Duration; };
FIELD(Corruption_Ability_YA,Vtable,0); FIELD(Corruption_Ability_YA,Cost_Multiplier,0x17c); FIELD(Corruption_Ability_YA,Duration,0x180);
struct Credit_Player_YA { std::uint8_t Pad00[0x68]; void* Data; float Credits; };
FIELD(Credit_Player_YA,Data,0x68); FIELD(Credit_Player_YA,Credits,0x70);
struct Story_Mode_YA { std::uint8_t Pad00[0xa0]; std::uint8_t Story[8]; };
FIELD(Story_Mode_YA,Story,0xa0);
}
namespace leaf {
void Receive_LAN_Chat_YA(void* self,const void* input) {
    auto* player=static_cast<Chat_Player_YA*>(self); if(!player) return;
    const auto* group=reimpl::at<game_stl::WString>(0x140a11760);
    if(player->Group.Size!=group->Size || std::wmemcmp(player->Group.c_str(),group->c_str(),group->Size)!=0) return;
    wchar_t buffer[1024]; std::wcscpy(buffer,player->Name.c_str()); std::wcscat(buffer,reimpl::at<const wchar_t>(0x1408008b4)); std::wcscat(buffer,static_cast<const game_stl::WString*>(input)->c_str());
    game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
    reimpl::original<void*(*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&text,buffer,std::wcslen(buffer));
    game_stl::Vector<game_stl::WString> lines={nullptr,nullptr,nullptr}; auto name=Heap_Name_YA(0x140815150,17,31);
    Wrap_Gadget_Text_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11750),reinterpret_cast<const std::string*>(&name),reinterpret_cast<const std::wstring*>(&text),reinterpret_cast<std::vector<std::wstring>*>(&lines)); game_stl::Tidy(&name);
    if(lines.Last!=lines.First) {
        float color[4]; Copy_Float4(color,static_cast<const float*>(players::Lookup_Color(player->Id)));
        for(auto* line=lines.First;line!=lines.Last;++line) {
            name=Heap_Name_YA(0x140815150,17,31); auto& counter=*reimpl::at<std::uint32_t>(0x140a61f2c); const auto old=counter++;
            Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11750),reinterpret_cast<const std::string*>(&name),line,old,color,color,0,0,1,0); game_stl::Tidy(&name);
        }
        if(Get_Local_Player_Locked_BQ(engine::net::Broadcaster_Field<void>(0x0))!=self) { name=Heap_Name_YA(0x140800300,23,31); Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0); game_stl::Tidy(&name); }

    }
    if(lines.First) { for(auto* line=lines.First;line!=lines.Last;++line) game_stl::Tidy(line); game_stl::Free_Storage(&lines); }
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400b9420,leaf::Receive_LAN_Chat_YA);
bool Begin_Remove_Corruption_YA(void* self,void* actor,void* target,std::uintptr_t pass_r9) {
    auto* ability=static_cast<Corruption_Ability_YA*>(self); auto* source=static_cast<Corruption_Object_YA*>(actor); auto* object=static_cast<Corruption_Object_YA*>(target);
    // signature from call site 0x1405b13f3: rcx self, rdx actor, r8 target and untouched r9 entry parameter; AL tested.
    if(!reinterpret_cast<bool(*)(void*,void*,void*,std::uintptr_t)>(ability->Vtable[5])(self,actor,target,pass_r9)) return false;
    auto* state=object->State; if(!state) return false;
    // signature from call site 0x1405b1419: rcx target and edx=3; r8 volatile after preceding call.
    void* query=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(target,3);
    if(!query || state->Pending || state->Blocked || state->Owner==-1) return false;
    auto* player=static_cast<Credit_Player_YA*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),source->Owner)); if(!player) return false;
    const float product=object->Type->Cost*ability->Cost_Multiplier; const float cost=product<0.0f?0.0f:product; // MAXSS returns its second operand for NaN.
    const auto denied=[&]() { if(Current_Pointer(::players::Primary_Field<void>())==player) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0); return false; };
    if(cost>0.0f && cost>player->Credits) return denied();
    if(!reimpl::original<bool(*)(void*,void*,void*,float)>(0x1403f6770)(query,target,actor,ability->Duration)) return denied();
    const float starting_credits=player->Credits;
    if(cost>0.0f) Player_Add_Credits_NF(player,-cost,0);
    Story_Hero_Landed_BT(&(*engine::modes::Manager_Field<Story_Mode_YA*,0x38>())->Story,target,actor);
    if(Current_Pointer(::players::Primary_Field<void>())==player) Apply_Effect_To_Two_Objects_CG(self,actor,target);
    const bool notified=engine::abilities::Notify_Planet_Order(engine::abilities::Planet_Notice::Remove_Corruption,source->Owner,target);
    std::fprintf(stderr,"Fork corruption removal started: player=%d duration=%.3f cost=%.2f before=%.2f after=%.2f actor=%u planet=%u notified=%u\n",
                 source->Owner,ability->Duration,cost,starting_credits,player->Credits,source->Id,object->Id,unsigned(notified));
    return true;
}
REIMPL_REPLACE(0x1405b13c0,leaf::Begin_Remove_Corruption_YA);
}


#include "game/lua/script/lua_script.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
namespace {
struct Script_Type_YA { void* Name; Script_Type_YA* Base; };
FIELD(Script_Type_YA,Base,8);
struct Script_Arguments_YA { std::uint8_t Pad00[0x10]; void** Values; };
FIELD(Script_Arguments_YA,Values,0x10);
struct Stage_Player_YA { std::uint8_t Pad00[0x360]; void* AI; };
FIELD(Stage_Player_YA,AI,0x360);
struct Stage_AI_YA { std::uint8_t Pad00[0x38]; void* Manager; };
FIELD(Stage_AI_YA,Manager,0x38);
struct Stage_Wrapper_YA { std::uint8_t Pad00[0x38]; void* Location; };
FIELD(Stage_Wrapper_YA,Location,0x38);
struct Stage_Parent_YA { void** Vtable; std::uint8_t Pad08[0x2a8]; Stage_Parent_YA* Parent; std::uint8_t Pad2b8[0x7d]; std::uint8_t Planet_Kind; };
FIELD(Stage_Parent_YA,Vtable,0); FIELD(Stage_Parent_YA,Parent,0x2b0); FIELD(Stage_Parent_YA,Planet_Kind,0x335);
struct Stage_Property_YA { std::uint8_t Pad00[0x2c]; std::uint32_t Mask; };
FIELD(Stage_Property_YA,Mask,0x2c);
struct Stage_Property_Link_YA { Stage_Property_YA* Value; };
FIELD(Stage_Property_Link_YA,Value,0);
struct Stage_Property_Owner_YA { std::uint8_t Pad00[0x48]; Stage_Property_Link_YA* Link; };
FIELD(Stage_Property_Owner_YA,Link,0x48);
struct Stage_Definition_YA { std::uint8_t Pad00[0x88]; Stage_Property_Owner_YA* Properties; };
FIELD(Stage_Definition_YA,Properties,0x88);
struct Stage_Type_Wrapper_YA { std::uint8_t Pad00[0xf0]; Stage_Definition_YA* Type; };
FIELD(Stage_Type_Wrapper_YA,Type,0xf0);
// LuaVar reference slots read rcx only (shared lua_script.hpp).
// Signature from call sites 140699122/186/1d3/2f7: rcx receiver only;
// earlier calls clobbered the other argument registers.
// Lua reference slots 0/1 add/release, slot 4 returns the linked type descriptor.
void Script_Add_Ref_YA(void* object) {
    reinterpret_cast<void(*)(void*)>((*static_cast<void***>(object))[0])(object);
}
void Script_Release_YA(void* object) {
    if(object) reinterpret_cast<void(*)(void*)>((*static_cast<void***>(object))[1])(object);
}
void* Retain_Script_Type_YA(void* object,std::uintptr_t descriptor) {
    if(!object) return nullptr;
    Script_Add_Ref_YA(object);
    return engine::lua::With_Reference(object,[&]()->void* {
        auto* type=reinterpret_cast<Script_Type_YA*(*)(void*)>((*static_cast<void***>(object))[4])(object);
        for(;type;type=type->Base)if(engine::lua::Type_Matches(type,descriptor)){Script_Add_Ref_YA(object);return object;}
        return nullptr;
    });
}
}
namespace leaf {
// FindStageAreaClass, vtable 0x140891ce0 slot 10. Descriptor chain and refcount order
// are preserved, including checking argument 2 independently for two types.
void* Find_Stage_Area_YA(void* self,void* script,void* input) {
    auto* args=static_cast<luascript::LuaTable*>(input);
    const auto argument=[&](std::uint64_t i)->void* {return args && i<luascript::Param_Count(args)?luascript::Param(args,i):nullptr;};
    void* player=Retain_Script_Type_YA(argument(0),0x140a44260);
    return engine::lua::With_Reference(player,[&]()->void* {
        if(!player){Script_Error_VR(script,"FindStageAreaClass -- Expected a player object for parameter 1");return nullptr;}
        void* location=Retain_Script_Type_YA(argument(1),0x140a44280);
        return engine::lua::With_Reference(location,[&]()->void* {
            void* object=Retain_Script_Type_YA(argument(1),0x140a43b18);
            return engine::lua::With_Reference(object,[&]()->void* {
                if(!location && !object){Script_Error_VR(script,"FindStageAreaClass -- Expected a AITargetLocationWrapper/GameObjectWrapper for parameter 2");return nullptr;}
                void* area=nullptr;
                if(location)area=static_cast<Stage_Wrapper_YA*>(location)->Location;
                else {
                    auto* native_player=*reinterpret_cast<Stage_Player_YA**>(static_cast<std::uint8_t*>(player)+0x28);
                    auto* ai=static_cast<Stage_AI_YA*>(Find_Current_Global_Child_ST(native_player->AI,0));
                    // Manager slot8 returns the address of its area table.
                    void*** table=reinterpret_cast<void***(*)(void*)>((*static_cast<void***>(ai->Manager))[8])(ai->Manager);
                    auto* parent=*reinterpret_cast<Stage_Parent_YA**>(static_cast<std::uint8_t*>(object)+0x60);
                    while(parent && parent->Planet_Kind==0xff)parent=parent->Parent;
                    if(!parent){Script_Error_VR(script,"FindStageAreaClass -- Couldn't find a parent planet for target");return nullptr;}
                    void* query=reinterpret_cast<void*(*)(void*,std::uint32_t)>(parent->Vtable[2])(parent,3);
                    const auto index=statics::Nested_Field<0xb8,0x1d8>(static_cast<const std::uint8_t*>(query));
                    area=(*table)[index];
                }
                // Optional argument3 is a GalacticTaskForce, not a type wrapper.
                auto* task=static_cast<Stage_Type_Wrapper_YA*>(Retain_Script_Type_YA(argument(2),0x140a441e0));
                return engine::lua::With_Reference(task,[&]()->void* {
                    const auto mask=task?task->Type->Properties->Link->Value->Mask:0;
                    void* regions=reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(area))[7])(area);
                    void* stage=reinterpret_cast<void*(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint64_t)>((*static_cast<void***>(regions))[6])(regions,mask,0xffffffff,0,0);
                    if(!stage)return nullptr;
                    void* wrapped;
                    if(location)wrapped=Get_Target_Location_Wrapper_XU(stage,script,1);
                    else {
                        void* target=reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(stage))[6])(stage);
                        wrapped=Wrap_Game_Object_RP(target,script,1);
                    }
                    if(wrapped)Script_Add_Ref_YA(wrapped);
                    return engine::lua::With_Reference(wrapped,[&]()->void* {return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaVar*>(wrapped));});
                });
            });
        });
    });
}
REIMPL_REPLACE(0x1406990f0,leaf::Find_Stage_Area_YA);
}


#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
namespace leaf {
void Render_Queued_Geometry_YA(void* self,std::uint32_t passes) {
 engine::graphics::Render_Queued_Passes(self,passes,+[](){return engine::graphics::Shader_Quality();});
}
REIMPL_REPLACE(0x140180dc0,leaf::Render_Queued_Geometry_YA);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65e980(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Query_Provider_Key_Count_YA(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
}
