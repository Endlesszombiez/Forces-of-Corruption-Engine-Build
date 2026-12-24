#include "game/application/tactical_controls.hpp"
#include "game/saves/space_visibility.hpp"
#include "game/saves/space_target.hpp"
#include "game/saves/space_trees.hpp"
#include "game/modes/land_search.hpp"
#include "game/modes/formation_scratch.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ai/execution_path.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/collision/object_extents.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/graphics_detail.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>

namespace {
// SpecialAbilityTypeClass derivatives: shared name and applicability fields,
// followed by TractorBeamAttackAbilityClass / RemoteBombAbilityClass ranges.
// Evidence: 140711150 and 14071a310; RTTI slot 29 in virtual_methods.tsv.
struct Ability_ZR {
    std::uint8_t Pad00[0x18];
    game_stl::String Name;
    std::uint8_t Pad38[0x28];
    void* Categories;
    std::uint8_t Pad68[0x10];
    std::int32_t TypeCount;
    std::uint8_t Pad7c[0xfc];
    float RemoteMin;
    float RemoteMax;
    float TractorMin;
    float TractorMax;
    std::uint8_t Pad188[8];
    std::int32_t TossAnimation;
};
static_assert(offsetof(Ability_ZR, Name)==0x18);
static_assert(offsetof(Ability_ZR, Categories)==0x60);
static_assert(offsetof(Ability_ZR, TypeCount)==0x78);
static_assert(offsetof(Ability_ZR, RemoteMin)==0x178);
static_assert(offsetof(Ability_ZR, RemoteMax)==0x17c);
static_assert(offsetof(Ability_ZR, TractorMin)==0x180);
static_assert(offsetof(Ability_ZR, TractorMax)==0x184);
static_assert(offsetof(Ability_ZR, TossAnimation)==0x190);
void Warn_Ability_ZR(Ability_ZR* self, std::uintptr_t format) {
    char buffer[0x100];
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,reimpl::at<const char>(format),self->Name.c_str());
    leaf::Log_Warn_Message_Popup(buffer,0,0);
}
// Interface owner, evidence 140144090. The loop intentionally drains the
// entire vector whenever the entry count is positive.
struct Resource_Owner_ZR {
    std::uint8_t Pad00[0x90];
    game_stl::Vector<void*> Resources;
};
static_assert(offsetof(Resource_Owner_ZR, Resources)==0x90);
// Game mode fields read by 140302620 / 14030efc0 (original names unknown).
struct Overlay_Record_ZR {
    void* Fixed[6];
    void** Additional;
    void* Tail[3];
    std::int32_t Count;
};
static_assert(offsetof(Overlay_Record_ZR, Fixed)==0);
static_assert(offsetof(Overlay_Record_ZR, Additional)==0x30);
static_assert(offsetof(Overlay_Record_ZR, Tail)==0x38);
static_assert(offsetof(Overlay_Record_ZR, Count)==0x50);
struct Overlay_Node_ZR {
    Overlay_Node_ZR* Left;
    Overlay_Node_ZR* Parent;
    Overlay_Node_ZR* Right;
    std::uint8_t Color;
    std::uint8_t Nil;
    std::uint8_t Pad1a[0xe];
    Overlay_Record_ZR* Record;
};
static_assert(offsetof(Overlay_Node_ZR, Left)==0);
static_assert(offsetof(Overlay_Node_ZR, Parent)==8);
static_assert(offsetof(Overlay_Node_ZR, Right)==0x10);
static_assert(offsetof(Overlay_Node_ZR, Nil)==0x19);
static_assert(offsetof(Overlay_Node_ZR, Record)==0x28);
struct Mode_ZR {
    std::uint8_t Pad00[0x2018];
    Overlay_Node_ZR* Overlays;
    std::uint8_t Pad2020[0xfc];
    std::uint32_t Kind;
    std::uint8_t Pad2120[0x579];
    std::uint8_t OverlayDisabled;
    std::uint8_t Pad269a[6];
    std::int32_t DisableCount;
    std::uint8_t Pad26a4;
    std::uint8_t OverlayEnabled;
    std::uint8_t ResourceWasDisabled;
    std::uint8_t Pad26a7[0x2c1];
    std::int32_t SpecialCount;
};
static_assert(offsetof(Mode_ZR, Overlays)==0x2018);
static_assert(offsetof(Mode_ZR, Kind)==0x211c);
static_assert(offsetof(Mode_ZR, OverlayDisabled)==0x2699);
static_assert(offsetof(Mode_ZR, DisableCount)==0x26a0);
static_assert(offsetof(Mode_ZR, OverlayEnabled)==0x26a5);
static_assert(offsetof(Mode_ZR, ResourceWasDisabled)==0x26a6);
static_assert(offsetof(Mode_ZR, SpecialCount)==0x2968);
void Reset_Overlay_ZR(void* p) {
    // Signature from call sites 14030269f..14030273b: only RCX is defined;
    // slot 13 (+0x68), result ignored.
    using Fn=void(*)(void*);
    (*static_cast<Fn**>(p))[13](p);
}
}

namespace leaf {
void Recreate_Terrain_Callback_ZR(void* self) { Recreate_Terrain_Renderer_XM(self); }
REIMPL_REPLACE(0x140138100,leaf::Recreate_Terrain_Callback_ZR);
// Folded no-op virtual slot: 14081d728 and 14084df28. RET 0 defines no result.
void Empty_Virtual_ZR() {}
REIMPL_REPLACE(0x1401b5710,leaf::Empty_Virtual_ZR);

// Popup residual RAX is discarded under CODEX_INDIRECT rule 8.
void Validate_Tractor_Beam_ZR(void* self) {
    Validate_Special_Ability_NT(self);
    auto* a=static_cast<Ability_ZR*>(self);
    if(0.0f>a->TractorMin) { engine::abilities::Warn("Error: (%s) Activation_Min_Range cannot be less than zero.",a->Name.c_str());a->TractorMin=0.0f; }
    if(0.0f>a->TractorMax) { engine::abilities::Warn("Error: (%s) Activation_Max_Range cannot be less than zero.",a->Name.c_str());a->TractorMax=0.0f; }
    if(!a->Categories && a->TypeCount<=0) engine::abilities::Warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate.",a->Name.c_str());
}
REIMPL_REPLACE(0x140711150,leaf::Validate_Tractor_Beam_ZR);
void Validate_Remote_Bomb_ZR(void* self) {
    Validate_Special_Ability_NT(self);
    auto* a=static_cast<Ability_ZR*>(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,a->Name.c_str());};
    if(0.0f>a->RemoteMin) { warn("Error: (%s) Activation_Min_Range cannot be less than zero.");a->RemoteMin=0.0f; }
    if(0.0f>a->RemoteMax) { warn("Error: (%s) Activation_Max_Range cannot be less than zero.");a->RemoteMax=0.0f; }
    if(a->TossAnimation==-1) warn("Warning: (%s) Toss_Anim is ANIM_INVALID!\nYou should assign a valid animation.");
}
REIMPL_REPLACE(0x14071a310,leaf::Validate_Remote_Bomb_ZR);
std::uint8_t Save_Global_Evaluators_ZR(ChunkWriterClass* writer) {
    std::uint8_t ok=1;
    if(*engine::modes::Tactical_Perception_Grid_Field<void*>()) {
        ok=static_cast<std::uint8_t>(writer->Begin_Chunk(7))&1;
        ok &= Save_Nested_Collections_PZ(*engine::modes::Tactical_Perception_Grid_Field<void*>(),writer);
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(8));
    ok &= static_cast<std::uint8_t>(Save_Evaluator_Scripts_ZD(*&engine::ai::Evaluator_Registry_Slot(),writer));
    return static_cast<std::uint8_t>(writer->End_Chunk()) & ok;
}
REIMPL_REPLACE(0x1404e00e0,leaf::Save_Global_Evaluators_ZR);

void Reset_Mode_Overlays_ZR(void* self) {
    auto* s=static_cast<Mode_ZR*>(self);
    if(s->Kind<=1 || !s->OverlayEnabled || engine::graphics::Reduced_Graphics())return;
    Update_Object_Overlays_ZB(self);
    if(s->OverlayDisabled)return;
    auto* node=s->Overlays->Left;
    while(node!=s->Overlays) {
        auto* r=node->Record;
        for(unsigned i=0;i<6;++i)if(r->Fixed[i])Reset_Overlay_ZR(r->Fixed[i]);
        for(unsigned i=0;i<3;++i)if(r->Tail[i])Reset_Overlay_ZR(r->Tail[i]);
        for(std::int32_t i=0;i<r->Count;++i)Reset_Overlay_ZR(r->Additional[i]);
        if(node->Right->Nil) {
            auto* parent=node->Parent;
            if(!parent->Nil) {
                while(node==parent->Right) {
                    node=parent;parent=parent->Parent;
                    if(parent->Nil)break;
                }
            }
            node=parent;
        } else {
            node=node->Right;
            while(!node->Left->Nil)node=node->Left;
        }
    }
}
REIMPL_REPLACE(0x140302620,leaf::Reset_Mode_Overlays_ZR);
std::uintptr_t Change_Mode_Disable_Count_ZR(void* self,std::uint8_t decrement) {
    auto* s=static_cast<Mode_ZR*>(self);
    if(s->Kind-2>1)return 0;
    auto count=s->DisableCount;
    bool changed;
    if(decrement) { --count;s->DisableCount=count;changed=count==0;if(count<0){count=0;s->DisableCount=0;} }
    else {changed=count<=0;++count;s->DisableCount=count;}
    if(!changed)return 0;
    auto dispatch=[](std::int32_t index,std::uintptr_t value) {
        // Recovered private dispatcher is a rule-9 pass-through. Volatile
        // leftovers in R8/R9 (and high RDX when only DL was written) are don't-care.
        return reimpl::original<std::uintptr_t(*)(std::int32_t,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(0x140347bf0)(index,value,0,0);
    };
    if(count>0) {
        auto p=leaf_c::Global_Table72_Value(0x218);
        s->ResourceWasDisabled=p && !leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(p));
        dispatch(0x218,1);
    }
    dispatch(0xe1,count>0);
    if(count<=0 && s->ResourceWasDisabled)dispatch(0x218,0);
    if(s->SpecialCount==0)return dispatch(0x2ab,s->DisableCount>0);
    return 0;
}
REIMPL_REPLACE(0x14030efc0,leaf::Change_Mode_Disable_Count_ZR);
}
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/foundation/identity_map.hpp"
#include <intrin.h>
#include <xmmintrin.h>
namespace {
// Instantiated group vector, evidence 1406900dd..140690215.
struct Group_ZR {
    std::uint8_t Pad00[0x138];
    game_stl::Vector<void*> Members;
};
static_assert(offsetof(Group_ZR, Members)==0x138);
// Execution behavior fields and its context chain, evidence 140526120.
struct Context_ZR {std::uint8_t Pad00[0x28];Context_ZR* Next;std::uint32_t Pad30;std::uint32_t Kind;};
static_assert(offsetof(Context_ZR,Next)==0x28);
static_assert(offsetof(Context_ZR,Kind)==0x34);
struct Execution_ZR {
    std::uint8_t Pad00[0x28];Context_ZR* Context;
    std::uint8_t Pad30[8];void* Listener;
    std::uint8_t Pad40[8];void* Finder;
    std::int32_t Deadline;
};
static_assert(offsetof(Execution_ZR,Context)==0x28);
static_assert(offsetof(Execution_ZR,Listener)==0x38);
static_assert(offsetof(Execution_ZR,Finder)==0x48);
static_assert(offsetof(Execution_ZR,Deadline)==0x50);
struct Galactic_Finder_ZR {std::uint8_t Pad00[0xa8];std::int32_t State;};
static_assert(offsetof(Galactic_Finder_ZR,State)==0xa8);
struct Frame_ZR {std::uint8_t Pad00[0x10];std::int32_t Number;std::uint8_t Pad14[0x288-0x14];float (*Positions)[3];};
static_assert(offsetof(Frame_ZR,Number)==0x10);
static_assert(offsetof(Frame_ZR,Positions)==0x288);
struct Execution_Parameters_ZR {std::uint8_t Pad00[0x48];std::int32_t Duration;std::int32_t Player;};
static_assert(offsetof(Execution_Parameters_ZR,Duration)==0x48);
static_assert(offsetof(Execution_Parameters_ZR,Player)==0x4c);
// Small projections of GameObjectClass / GameObjectTypeClass; evidence
// 1406904b0, 1406aebf0. Names describe the observed predicates.
struct Object_Type_ZR {std::uint8_t Pad00[0x10];std::uint8_t SkipGround;
    std::uint8_t Pad11[0x18];std::uint8_t Skip29;std::uint8_t Skip2a;};
static_assert(offsetof(Object_Type_ZR,SkipGround)==0x10);
static_assert(offsetof(Object_Type_ZR,Skip29)==0x29);
static_assert(offsetof(Object_Type_ZR,Skip2a)==0x2a);
struct Object_ZR {
    std::uint8_t Pad00[0x50];std::uint32_t Id;std::uint32_t Pad54;std::int32_t Owner;
    std::uint8_t Pad5c[0x298-0x5c];Object_Type_ZR* Type;
    std::uint8_t Pad2a0[0x10];Object_ZR* Parent;
    std::uint8_t Pad2b8[0x7b];std::uint8_t Slot333;
    std::uint8_t Pad334[0x11];std::uint8_t Slot345;std::uint8_t Pad346[2];std::uint8_t Slot348;
    std::uint8_t Pad349[0x15];std::uint8_t Slot35e;std::uint8_t Pad35f[2];std::uint8_t Slot361;
};
static_assert(offsetof(Object_ZR,Id)==0x50);
static_assert(offsetof(Object_ZR,Owner)==0x58);
static_assert(offsetof(Object_ZR,Type)==0x298);
static_assert(offsetof(Object_ZR,Parent)==0x2b0);
static_assert(offsetof(Object_ZR,Slot333)==0x333);
static_assert(offsetof(Object_ZR,Slot345)==0x345);
static_assert(offsetof(Object_ZR,Slot348)==0x348);
static_assert(offsetof(Object_ZR,Slot35e)==0x35e);
static_assert(offsetof(Object_ZR,Slot361)==0x361);
struct Parent_ZR {std::uint8_t Pad00[0xf8];void* Attachment;};
static_assert(offsetof(Parent_ZR,Attachment)==0xf8);

struct Player_ZR {std::uint8_t Pad00[0x48];std::int32_t Index;std::uint8_t Pad4c[0x16];std::uint8_t Flag62;};
static_assert(offsetof(Player_ZR,Index)==0x48);
static_assert(offsetof(Player_ZR,Flag62)==0x62);
}
namespace leaf {
std::uint32_t Save_Execution_Group_ZR(void* self,ChunkWriterClass* w) {
    auto* s=static_cast<Group_ZR*>(self);
    auto count=static_cast<std::int32_t>(s->Members.Last-s->Members.First);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(2))&1;
    ok &= Save_Instantiated_Group_ZC(self,w);
    ok &= static_cast<std::uint8_t>(w->End_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Chunk(0));
    void* identity=self;
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1));
    ok &= static_cast<std::uint8_t>(w->Write(&identity,8,nullptr));
    ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3));
    ok &= static_cast<std::uint8_t>(w->Write(&count,4,nullptr));
    ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->End_Chunk());
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Members.Last-s->Members.First);++i) {
        ok &= static_cast<std::uint8_t>(w->Begin_Chunk(4));
        ok &= static_cast<std::uint8_t>(Save_Script_Value_YQ(w,s->Members.First[i],nullptr));
        ok &= static_cast<std::uint8_t>(w->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x1406900d0,leaf::Save_Execution_Group_ZR);
bool Add_Eligible_Execution_Object_ZR(void* self,void* object) {
    Track_Interface_Target_RP(self,object);
    Track_Eligible_Object_TY(self,object);
    if(!object)return false;
    auto* o=static_cast<Object_ZR*>(object);auto* t=o->Type;
    if(t->Skip29 || t->Skip2a)return false;
    if(o->Slot361==0xff){
        if(t->SkipGround || (o->Slot345==0xff && o->Slot348==0xff) || o->Slot333==0xff)return false;
    }
    if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(t),0x60,-1))return false;
    if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(o->Type),0x5c,-1))return false;
    if(o->Slot35e!=0xff)return false;
    auto* s=static_cast<Execution_ZR*>(self);
    auto* p=static_cast<Context_ZR*>(s->Listener);
    auto* params=reinterpret_cast<Execution_Parameters_ZR*>(p->Next->Next->Next);
    if(o->Owner!=params->Player)return false;
    if(o->Parent && reinterpret_cast<Parent_ZR*>(o->Parent)->Attachment)return false;
    return Add_Object_To_Instantiated_Group_ZC(self,object);
}
REIMPL_REPLACE(0x1406904b0,leaf::Add_Eligible_Execution_Object_ZR);
std::uintptr_t Initialize_Execution_Paths_ZR(void* self) {
    Initialize_Execution_Stores_ZB(self);
    auto* s=static_cast<Execution_ZR*>(self);
    if(s->Context->Kind==0){
        auto* p=static_cast<Galactic_Finder_ZR*>(reimpl::call<void*>(0x140769c58,std::uint64_t{0xb0}));
        if(p){Construct_Execution_Path_Finder_KN(p);p->State=0;engine::ai::Install_Galactic_Execution_Path_Table(p);}
        s->Finder=p;
    }else if(s->Context->Kind==1){
        void* p=reimpl::call<void*>(0x140769c58,std::uint64_t{0xa8});
        if(p){foundation::Fill_Bytes(p,0,std::uint64_t{0xa8});Construct_Execution_Path_Finder_KN(p);engine::ai::Install_Land_Execution_Path_Table(p);}
        s->Finder=p;
    }
    if(s->Finder){
        // Signature from call site 1405261ca: RCX finder, RDX parameters;
        // R8 holds only the vtable scratch. Slot 1.
        using Fn=void(*)(void*,void*);
        (*static_cast<Fn**>(s->Finder))[1](s->Finder,s->Context->Next->Next);
        Build_Execution_Paths_NI(s->Finder);
    }
    auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
    count-=Count_Flagged62_And_180(::players::Primary_Field<void>());
    auto* frame=*engine::modes::Manager_Field<Frame_ZR*,0x38>();
    const std::int32_t number=frame?frame->Number:0;
    if(count>1){
        const float scale=90.0f/static_cast<float>(count); // 1408007ec
        auto* p=reinterpret_cast<Execution_Parameters_ZR*>(s->Context->Next->Next);
        const float duration=static_cast<float>(p->Duration)*scale+0.5f; // 1408007c0
        s->Deadline=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(duration)))+static_cast<std::uint32_t>(number));
    } else s->Deadline=static_cast<std::int32_t>(static_cast<std::uint32_t>(number)+90);
    // Signature from tail call 14052626a: slot 21. Rule 9 preserves the
    // argument positions; all three carry volatile leftovers here.
    using Fn=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    return (*static_cast<Fn**>(s->Listener))[21](s->Listener,0,0,0);
}
REIMPL_REPLACE(0x140526120,leaf::Initialize_Execution_Paths_ZR);
std::uint8_t Build_Formation_For_Player_ZR(void* self,std::int32_t player,const float* position,void* type,std::uint8_t zones,std::uint8_t final_filter) {
    if(!type)return 0;
    struct Point {float X,Y,Z;};
    engine::modes::Formation_Points<Point> positions;
    engine::modes::Formation_Flags flags;
    float angles[3]={0,0,0};
    std::uint8_t bypass=zones;
    auto* p=static_cast<Player_ZR*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),player));
    if(p){
        if(!p->Flag62)bypass=1;
        auto* frame=*engine::modes::Manager_Field<Frame_ZR*,0x38>();
        angles[0]=frame->Positions[p->Index][0];angles[1]=frame->Positions[p->Index][1];angles[2]=frame->Positions[p->Index][2];
    }
    return Build_Formation_Positions_ZE(self,position,angles,type,player,zones^1,&positions.Values,&flags.Values,0,zones,nullptr,bypass,final_filter);
}
REIMPL_REPLACE(0x1403b5f60,leaf::Build_Formation_For_Player_ZR);
}
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_qs/leaf_api_qs.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/lua/script/game_interfaces.hpp"
namespace {
struct Save_Link_ZR {Save_Link_ZR* Prev;Save_Link_ZR* Next;void* Owner;MultiLinkedListMember* Member;};
static_assert(offsetof(Save_Link_ZR,Next)==8);
static_assert(offsetof(Save_Link_ZR,Member)==0x18);
struct Object_Manager_ZR {
    std::uint8_t Pad00[0x20];
    game::GameModeClass* Mode;
    std::uint8_t Pad28[0x18];
    Save_Link_ZR Objects;
};
static_assert(offsetof(Object_Manager_ZR,Mode)==0x20);
static_assert(offsetof(Object_Manager_ZR,Objects)==0x40);
struct Save_Type_ZR {std::uint8_t Pad00[0x3b];std::uint8_t Omit;};
static_assert(offsetof(Save_Type_ZR,Omit)==0x3b);
template<class T> void Save_Component_ZR(ChunkWriterClass* w,T*& field,std::uint32_t chunk,std::uint8_t& ok) {
    if(!field)return;
    ok &= static_cast<std::uint8_t>(w->Begin_Chunk(chunk));
    void* p=field;
    // Signature from call sites 1402baddb..1402bb7d1: RCX component,
    // RDX writer after Begin_Chunk, slot 0; AL is consumed. R8/R9 volatile.
    using Fn=std::uint8_t(*)(void*,ChunkWriterClass*);
    ok &= (*static_cast<Fn**>(p))[0](p,w);
    ok &= static_cast<std::uint8_t>(w->End_Chunk());
}
}
namespace leaf {
std::uint32_t Save_Manager_Objects_ZR(void* self,ChunkWriterClass* w,std::uint8_t component_only,std::uint8_t omit_script) {
    std::uint8_t ok=1;
    if(!omit_script && !component_only){Save_Mode_State_QS(self,w);Save_Owner_Records_KX(self,w);}
    auto* s=static_cast<Object_Manager_ZR*>(self);
    // Restore_Object_Lists_QN inserts each object at the head (+8).
    // Serialize full galactic and space registries tail-first to preserve
    // the relative traversal order of existing objects after restoration.
    // Leave land, compact and script-omitting exports on their original path.
    bool tail_first = false;
    bool full_space = false;
    if(!component_only && !omit_script && s->Mode) {
        const auto mode = s->Mode->Get_Sub_Mode_Type();
        full_space = mode == game::SubGameModeType::Space;
        tail_first = mode == game::SubGameModeType::Galactic || full_space;
    }
    auto advance = [tail_first](Save_Link_ZR* link) { return tail_first ? link->Prev : link->Next; };
    for(auto* node=advance(&s->Objects);node!=&s->Objects;node=advance(node)){
        auto* o=node->Member?static_cast<GameObjectClass*>(node->Member):nullptr;
        if(omit_script && static_cast<Save_Type_ZR*>(o->Type)->Omit)continue;
        if(component_only && (reinterpret_cast<const Object_ZR*>(o)->Slot348!=0xff || gameobject::Has_Link_Object_With_Byte_348(o)))continue;
        ok &= static_cast<std::uint8_t>(w->Begin_Chunk(0x44c));
        ok &= static_cast<std::uint8_t>(w->Begin_Chunk(0x454));
        GameObjectClass* identity=o;
        SignalGeneratorClass* signals=o?static_cast<SignalGeneratorClass*>(o):nullptr;
        ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0));
        ok &= static_cast<std::uint8_t>(w->Write(&identity,8,nullptr));
        ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
        ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1));
        ok &= static_cast<std::uint8_t>(w->Write(&signals,8,nullptr));
        ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
        engine::saves::Space_Target target;
        if(full_space && o->TacticalCombatantData && target.Capture(o->Unknown50,o->TacticalCombatantData)) {
            ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(target.Tag));
            ok &= static_cast<std::uint8_t>(w->Write(&target,sizeof target,nullptr));
            ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
        }
        foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(signals));
        foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(o));
        ok &= static_cast<std::uint8_t>(w->End_Chunk());
        ok &= static_cast<std::uint8_t>(w->Begin_Chunk(0x459));
        ok &= static_cast<std::uint8_t>(Save_Game_Object_ZF(o,w,component_only,omit_script));
        ok &= static_cast<std::uint8_t>(w->End_Chunk());
        if(!component_only){
            Save_Component_ZR(w,o->LocomotorData,0x44e,ok);
            Save_Component_ZR(w,o->SelectionData,0x44f,ok);
            Save_Component_ZR(w,o->PlanetaryData,0x450,ok);
            Save_Component_ZR(w,o->FleetData,0x451,ok);
            Save_Component_ZR(w,o->TransportData,0x452,ok);
            Save_Component_ZR(w,o->ProductionData,0x453,ok);
            Save_Component_ZR(w,o->IdleData,0x455,ok);
            Save_Component_ZR(w,o->SquadLeaderData,0x456,ok);
            Save_Component_ZR(w,o->ProjectileData,0x457,ok);
            Save_Component_ZR(w,o->TacticalCombatantData,0x458,ok);
            Save_Component_ZR(w,o->FlagshipData,0x45a,ok);
            Save_Component_ZR(w,o->SpecialAbilityData,0x45b,ok);
            Save_Component_ZR(w,o->AIData,0x45c,ok);
            Save_Component_ZR(w,o->SpawnSquadronData,0x45e,ok);
            Save_Component_ZR(w,o->AmbientSFXData,0x45f,ok);
            Save_Component_ZR(w,o->LightEffectData,0x46c,ok);
            Save_Component_ZR(w,o->GUIData,0x46d,ok);
            Save_Component_ZR(w,o->BombData,0x46f,ok);
            Save_Component_ZR(w,o->CashPointData,0x470,ok);
            Save_Component_ZR(w,o->CapturePointData,0x47e,ok);
            Save_Component_ZR(w,o->DamageTrackingData,0x471,ok);
            Save_Component_ZR(w,o->DebrisData,0x472,ok);
            Save_Component_ZR(w,o->DemolitionData,0x473,ok);
            Save_Component_ZR(w,o->SpawnIndigenousUnitsData,0x474,ok);
            Save_Component_ZR(w,o->SpecialWeaponData,0x475,ok);
            Save_Component_ZR(w,o->TacticalSellData,0x477,ok);
            Save_Component_ZR(w,o->TacticalSuperWeaponData,0x478,ok);
            Save_Component_ZR(w,o->TacticalUnderConstructionData,0x479,ok);
            Save_Component_ZR(w,o->TelekinesisData,0x47b,ok);
            Save_Component_ZR(w,o->VehicleThiefData,0x47c,ok);
            Save_Component_ZR(w,o->DeathData,0x47d,ok);
            Save_Component_ZR(w,o->AffectedByShieldData,0x47f,ok);
            Save_Component_ZR(w,o->AbilityCountdownData,0x486,ok);
            Save_Component_ZR(w,o->BarrageAreaData,0x485,ok);
            Save_Component_ZR(w,o->TeamData,0x47a,ok);
            Save_Component_ZR(w,o->BaseShieldData,0x483,ok);
            Save_Component_ZR(w,o->LandObstacleData,0x484,ok);
            Save_Component_ZR(w,o->DeployTroopersData,0x487,ok);
            Save_Component_ZR(w,o->InvulnerableData,0x488,ok);
            Save_Component_ZR(w,o->LureData,0x489,ok);
            Save_Component_ZR(w,o->RadarMapData,0x48a,ok);
            Save_Component_ZR(w,o->EarthquakeData,0x48b,ok);
            Save_Component_ZR(w,o->GarrisonData,0x48c,ok);
            Save_Component_ZR(w,o->InfectionData,0x48d,ok);
            Save_Component_ZR(w,o->ProximityMineData,0x48e,ok);
            Save_Component_ZR(w,o->BuzzDroidsData,0x48f,ok);
            Save_Component_ZR(w,o->CorruptSystemsData,0x490,ok);
            Save_Component_ZR(w,o->DynamicTransformData,0x495,ok);
        }
        Save_Component_ZR(w,o->MarkerData,0x46e,ok);
        Save_Component_ZR(w,o->HintData,0x482,ok);
        Save_Component_ZR(w,o->TacticalBuildObjectsData,0x476,ok);
        ok &= static_cast<std::uint8_t>(w->End_Chunk());
        if(ok!=1)return ok;
    }
    if (full_space && !engine::saves::Space_Trees::Write(self, *w)) return 0;
    if (full_space && *engine::modes::Manager_Field<void*,0x38>()==s->Mode &&
        *reinterpret_cast<void**>(reinterpret_cast<char*>(s->Mode)+0x18)==self) {
        engine::saves::Space_Visibility::View view{};
        engine::saves::Space_Visibility saved;
        if (engine::saves::View_Space_Visibility(s->Mode,view) && saved.Capture(view)) {
            if (!saved.Write(*w)) return 0;
        } else std::fprintf(stderr,"Fork space visibility: result=omitted\n");
    }
    return ok;
}
REIMPL_REPLACE(0x1402bac30,leaf::Save_Manager_Objects_ZR);
}
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/events/ev_c/move_object_to_object_event.hpp"
namespace {
// Movement status projection, evidence 1406aebfd and 1406aec15.
struct Movement_Status_ZR {std::uint8_t Pad00[0x41];std::uint8_t Failed;std::uint8_t Pad42[6];void* FleetReference;};
static_assert(offsetof(Movement_Status_ZR,Failed)==0x41);
static_assert(offsetof(Movement_Status_ZR,FleetReference)==0x48);
struct Fleet_Behavior_ZR {std::uint8_t Pad00[0x28];void* Fleet;};
static_assert(offsetof(Fleet_Behavior_ZR,Fleet)==0x28);
struct Conflict_Object_ZR {std::uint8_t Pad00[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x25c];void* Mode;};
static_assert(offsetof(Conflict_Object_ZR,Owner)==0x58);
static_assert(offsetof(Conflict_Object_ZR,Mode)==0x2b8);
}
namespace leaf {
bool Resolve_Movement_Hop_ZR(void* self) {
    auto* s=static_cast<Movement_Status_ZR*>(self);s->Failed=0;
    void* next=Movement_Get_Next_Hop_XA(self);
    using Unwrap=Object_ZR*(*)(void*);
    if(next){
        // Original stack object occupies 0x50 bytes (rsp+30..80), Targets
        // is specifically at rsp+60. Avoid automatic C++ construction/destruction.
        alignas(MoveObjectToObjectEventClass) std::uint8_t storage[sizeof(MoveObjectToObjectEventClass)];
        auto* event=reinterpret_cast<MoveObjectToObjectEventClass*>(storage);
        reimpl::original<void*(*)(void*)>(0x1403af290)(event);
        auto* moving=::engine::lua::Wrapped_Object_Value<Object_ZR*>(s->FleetReference);
        Set_Dword_Pair_SD(event,moving->Id,static_cast<Object_ZR*>(next)->Id);
        event->MoveObjectToObjectEventClass::Execute();
        ::engine::modes::Destroy_Indices(&event->Targets);
        return true;
    }
    if(s->FleetReference){
        auto* object=::engine::lua::Wrapped_Object_Value<Object_ZR*>(s->FleetReference);
        if(object){
            // Signature from call sites 1406aec44 / 1406aeca0: slot 2,
            // RCX object and EDX 4 / 1; R8 is vtable scratch at the first.
            using Fn=void*(*)(void*,std::uint32_t);
            auto* behavior=static_cast<Fleet_Behavior_ZR*>((*reinterpret_cast<Fn**>(object))[2](object,4));
            if(behavior){
                void* planet=reimpl::original<void*(*)(void*,void*)>(0x140432c40)(behavior,behavior->Fleet);
                if(planet){
                    Detach_Fleet_At_Planet_ZE(behavior,behavior->Fleet,planet);
                    if(Attach_Fleet_To_Planet_XL(behavior,behavior->Fleet,planet,-2,0)){
                        void* attack=(*reinterpret_cast<Fn**>(object))[2](object,1);
                        if(attack){
                            Prepare_Nearby_Fleet_Conflict_YY(attack,object,planet);
                            auto* c=reinterpret_cast<Conflict_Object_ZR*>(object);
                            Initiate_Space_Conflict_YE(c->Mode,planet,c->Owner,-1,nullptr,0);
                        }
                    }
                }
            }
        }
    }
    return false;
}
REIMPL_REPLACE(0x1406aebf0,leaf::Resolve_Movement_Hop_ZR);
}
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
namespace {
// Objective record, evidence 140326460: two strings and status/id fields.
struct Objective_ZR {game_stl::String Key;game_stl::WString Text;std::uint32_t State;std::uint8_t Flag;std::uint8_t Pad45[3];std::uint32_t Id;std::uint8_t Pad4c[4];};
static_assert(sizeof(Objective_ZR)==0x50);
static_assert(offsetof(Objective_ZR,Key)==0);
static_assert(offsetof(Objective_ZR,Text)==0x20);
static_assert(offsetof(Objective_ZR,State)==0x40);
static_assert(offsetof(Objective_ZR,Flag)==0x44);
static_assert(offsetof(Objective_ZR,Id)==0x48);
struct Objective_Manager_ZR {std::uint8_t Pad00[0xb8];DynamicVectorClass<Objective_ZR> Objectives;std::uint32_t NextId;};
static_assert(offsetof(Objective_Manager_ZR,Objectives)==0xb8);
static_assert(offsetof(Objective_Manager_ZR,NextId)==0xd0);
// The prepared row owns both strings until the no-throw commit completes.
struct Objective_Owner_ZR {
    Objective_ZR Value;
    Objective_Owner_ZR() {
        game_stl::Construct_Empty(&Value.Key);
        Value.Text.Size=0;Value.Text.Capacity=7;Value.Text.Buffer[0]=0;
    }
    ~Objective_Owner_ZR() { game_stl::Tidy(&Value.Text);game_stl::Tidy(&Value.Key); }
};
void Swap_Objective_ZR(Objective_ZR& a,Objective_ZR& b) noexcept {
    // Padding belongs to its destination; only recovered fields are exchanged.
    auto key=a.Key;a.Key=b.Key;b.Key=key;
    auto text=a.Text;a.Text=b.Text;b.Text=text;
    auto state=a.State;a.State=b.State;b.State=state;
    auto flag=a.Flag;a.Flag=b.Flag;b.Flag=flag;
    auto id=a.Id;a.Id=b.Id;b.Id=id;
}
}
namespace leaf {
void Add_Objective_ZR(void* self,const void* key,const void* text,std::uint8_t flag,std::int32_t index){
    auto* name=static_cast<const game_stl::String*>(key);
    if(!name->Size)return;
    auto* s=static_cast<Objective_Manager_ZR*>(self);
    Objective_Owner_ZR owner;
    auto& record=owner.Value;
    Assign_String_TA(&record.Key,name->c_str(),name->Size);
    record.Id=s->NextId++;record.State=0;record.Flag=flag;
    if(text){
        auto* value=static_cast<const game_stl::WString*>(text);
        Assign_Wide_Text_TC(&record.Text,value->c_str(),value->Size);
    }else Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),key,&record.Text,1);
    auto& v=s->Objectives;
    const bool insert=index>=0 && index<=v.ActiveCount;
    const auto capacity=v.VectorMax;
    if(v.ActiveCount>=capacity){
        std::int32_t growth=capacity/10;
        if(growth<10)growth=10;
        Resize_Story_Text_Vector_NP(&v,static_cast<std::uint32_t>(capacity+growth),0,1);
    }
    const auto first=insert ? index : v.ActiveCount;
    // All throwing preparation is complete. Rotate owned headers through the
    // active suffix, then publish the extra row. No string allocation occurs.
    for(auto i=first;i<v.ActiveCount;++i)Swap_Objective_ZR(v.Vector[i],record);
    auto& tail=v.Vector[v.ActiveCount];
    if(v.IsAllocated) {
        // Heap arrays have raw inactive storage and caller-managed strings.
        // Do not read or destroy an unconstructed tail slot.
        tail.Key=record.Key;tail.Text=record.Text;
        tail.State=record.State;tail.Flag=record.Flag;tail.Id=record.Id;
        game_stl::Construct_Empty(&record.Key);
        record.Text.Size=0;record.Text.Capacity=7;record.Text.Buffer[0]=0;
    } else {
        // Cookie arrays construct every capacity row, including inactive ones.
        auto oldKey=tail.Key;auto oldText=tail.Text;
        tail.Key=record.Key;tail.Text=record.Text;
        tail.State=record.State;tail.Flag=record.Flag;tail.Id=record.Id;
        record.Key=oldKey;record.Text=oldText;
    }
    ++v.ActiveCount;
    Rebuild_Objective_Panel_ZG(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);
}
REIMPL_REPLACE(0x140326460,leaf::Add_Objective_ZR);
}
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
namespace {
// Cursor interaction state (original class name unknown), evidence 140039980.
struct Cursor_State_ZR {
    std::uint64_t Busy0,Busy8;
    std::uint8_t Pad10[0x40];std::int32_t SelectedCount;
    std::uint8_t Pad54[0x88];std::int32_t OriginX,OriginY;
    std::uint8_t Pade4[0xb];std::uint8_t Dragging;
    std::uint32_t DragTime;float DragX,DragY;
    std::uint8_t Padfc[0x15];std::uint8_t AlternateDragging;
    std::uint8_t Pad112[2];std::uint32_t AlternateTime;float AlternateX,AlternateY;
    std::uint8_t AlternateEnabled,DragEnabled;
    std::uint8_t Pad122[0x806];
    std::uint8_t Attack,Ground,Space,AllowObject;
    std::int32_t Mode;
    std::uint64_t Abilities;
    GameObjectClass** Selection;
    std::int32_t SelectionCount;
    std::uint8_t Pad944[8];std::int32_t AbilityId;float Range;
    std::uint8_t Pad954[4];std::uint8_t IgnoreGrid;
};
static_assert(offsetof(Cursor_State_ZR,Busy0)==0);
static_assert(offsetof(Cursor_State_ZR,Busy8)==8);
static_assert(offsetof(Cursor_State_ZR,SelectedCount)==0x50);
static_assert(offsetof(Cursor_State_ZR,OriginX)==0xdc);
static_assert(offsetof(Cursor_State_ZR,OriginY)==0xe0);
static_assert(offsetof(Cursor_State_ZR,Dragging)==0xef);
static_assert(offsetof(Cursor_State_ZR,DragTime)==0xf0);
static_assert(offsetof(Cursor_State_ZR,DragX)==0xf4);
static_assert(offsetof(Cursor_State_ZR,DragY)==0xf8);
static_assert(offsetof(Cursor_State_ZR,AlternateDragging)==0x111);
static_assert(offsetof(Cursor_State_ZR,AlternateTime)==0x114);
static_assert(offsetof(Cursor_State_ZR,AlternateX)==0x118);
static_assert(offsetof(Cursor_State_ZR,AlternateY)==0x11c);
static_assert(offsetof(Cursor_State_ZR,AlternateEnabled)==0x120);
static_assert(offsetof(Cursor_State_ZR,DragEnabled)==0x121);
static_assert(offsetof(Cursor_State_ZR,Attack)==0x928);
static_assert(offsetof(Cursor_State_ZR,Ground)==0x929);
static_assert(offsetof(Cursor_State_ZR,Space)==0x92a);
static_assert(offsetof(Cursor_State_ZR,AllowObject)==0x92b);
static_assert(offsetof(Cursor_State_ZR,Mode)==0x92c);
static_assert(offsetof(Cursor_State_ZR,Abilities)==0x930);
static_assert(offsetof(Cursor_State_ZR,Selection)==0x938);
static_assert(offsetof(Cursor_State_ZR,SelectionCount)==0x940);
static_assert(offsetof(Cursor_State_ZR,AbilityId)==0x94c);
static_assert(offsetof(Cursor_State_ZR,Range)==0x950);
static_assert(offsetof(Cursor_State_ZR,IgnoreGrid)==0x958);
struct Cursor_Query_Result_ZR {std::uint8_t Pad00[0xa8];std::int32_t Kind;};
static_assert(offsetof(Cursor_Query_Result_ZR,Kind)==0xa8);
struct Cursor_Type_ZR {std::uint8_t Pad00[0x55];std::uint8_t Special;};
static_assert(offsetof(Cursor_Type_ZR,Special)==0x55);
struct Game_Context_ZR {std::uint8_t Pad00[0x18];void* Objects;};
static_assert(offsetof(Game_Context_ZR,Objects)==0x18);
struct Ability_Data_ZR {std::uint64_t Header;std::uint8_t Entry[1];};
static_assert(offsetof(Ability_Data_ZR,Entry)==8);
bool Cursor_Out_Of_Range_ZR(Cursor_State_ZR* s,const float* p){
    if(s->Range>0.0f && s->SelectionCount>0){
        for(std::int32_t i=0;i<s->SelectionCount;++i){
            // Original deliberately reuses Selection[0] in every iteration.
            auto* o=s->Selection[0];
            const float dy=o->PositionY-p[1],dx=o->PositionX-p[0];
            const float sum=(dy*dy+dx*dx)+0.0f;
            const float distance=foundation::Square_Root(sum);
            if(distance>s->Range)return true;
        }
    }
    return false;
}
float Cursor_Drag_Distance_ZR(Cursor_State_ZR* s,float x,float y){
    const float dx=x-static_cast<float>(s->OriginX);
    const float dy=y-static_cast<float>(s->OriginY);
    const float ax=static_cast<float>(foundation::Absolute(static_cast<double>(dx)));
    const float ay=static_cast<float>(foundation::Absolute(static_cast<double>(dy)));
    const float selected=ax>ay?x-static_cast<float>(s->OriginX):y-static_cast<float>(s->OriginY);
    return static_cast<float>(foundation::Absolute(static_cast<double>(selected)));
}
}
namespace leaf {
std::uintptr_t Determine_Interaction_Cursor_ZR(void* self,void* input,const float* point,const float* command,void* build_type,std::uint8_t* output){
    auto* trace=engine::application::barrage_move_trace;
    if(trace && trace->terrain!=point)trace=nullptr;
    if(trace){
        trace->command[0]=command[0];trace->command[1]=command[1];
        for(int i=0;i<3;++i)trace->world[i]=point[i];
        trace->path="player";
    }
    auto* s=static_cast<Cursor_State_ZR*>(self);
    auto* players=::players::Primary_Field<leaf_c::PointerList>();
    void* player=leaf_c::Current_Pointer(players);
    if(!player)return 0;
    void* hit=nullptr;
    bool special=false;
    if(trace)trace->path="widget";
    if(Hit_Test_Command_Position(engine::ui::Command_Bar_At<void,0x140b27f60>(),command,&hit)==1){
        if(!hit || static_cast<Cursor_Query_Result_ZR*>(hit)->Kind!=0xf3)
            return reimpl::original<std::uint32_t(*)(void*,const float*)>(0x1402f6280)(engine::ui::Command_Bar_At<void,0x140b27f60>(),command);
        special=true;
    }
    auto game=[](){return *engine::modes::Manager_Field<Game_Context_ZR*,0x38>();};
    if(input && game()){
        // Signature from call site 140039a19: slot 30, RCX game only;
        // AL is compared to 1. RDX/R8/R9 are volatile after Hit_Test.
        using Fn=std::uint8_t(*)(void*);
        if((*reinterpret_cast<Fn**>(game()))[30](game())==1 && s->SelectedCount>0){
            auto* o=static_cast<GameObjectClass*>(input);
            if(o->Type && static_cast<Cursor_Type_ZR*>(o->Type)->Special==1){
                if(trace)trace->path="special-object";
                return 6;
            }
        }
    }
    auto query=[&](void* target,void* type,std::uint8_t* out,void* abilities,std::int32_t ability){
        float copy[3]={point[0],point[1],point[2]};
        if(trace)trace->query_point=copy;
        const auto result=static_cast<std::uint32_t>(Determine_Object_Cursor_WT(game()->Objects,target,copy,type,out,abilities,ability));
        if(trace){trace->query_point=nullptr;trace->query=static_cast<int>(result);}
        return result;
    };
    if(trace)trace->path=s->Ground==1?"ground":s->Space==1?"space":s->Attack==1?"attack":"widget-special";
    if(s->Ground==1){
        if(input && !s->AllowObject)return 0x18;
        if(s->Mode==3 && Has_Detectable_Object_At_ZC(point)==1)return 0x18;
        auto result=query(nullptr,nullptr,output,nullptr,0);
        if(result==0xe && s->Mode==2)return 0x17;
        if(!((input && s->Mode==4 && result==6) || (result&0xfffffffbU)==0))return 0x18;
        if(Cursor_Out_Of_Range_ZR(s,point))return 0x18;
        if(s->IgnoreGrid || !s->Selection[0] || !game())return 0x17;
        if(!GameModeClass_Grid_Point_OJ(game(),s->Selection[0]->OwnerIndex,point,1))return 0x17;
        return 0x18;
    }
    if(s->Space==1){
        if(input && !s->AllowObject)return 0x1a;
        if(query(nullptr,nullptr,output,nullptr,0)!=4)return 0x1a;
        return Cursor_Out_Of_Range_ZR(s,point)?0x1a:0x19;
    }
    if(s->Attack==1){
        if(s->Mode==1){
            if(Cursor_Out_Of_Range_ZR(s,point))return 0x18;
            if(!input)return 0x14;
            auto owner=reinterpret_cast<Execution_Parameters_ZR*>(player)->Player;
            if(!Relate_Flag_Owner_Pair_Entry(input,static_cast<std::uint32_t>(owner),0))return 0x14;
            if(s->AbilityId && s->SelectionCount>0 && s->Selection[0] && s->Selection[0]->SpecialAbilityData){
                auto* data=reinterpret_cast<Ability_Data_ZR*>(s->Selection[0]->SpecialAbilityData);
                if(Find_Entry_By_Id_38(data->Entry,s->AbilityId) && static_cast<std::uint8_t>(Invoke_Ability_UU(data->Entry,s->AbilityId,input))==1)return 0x13;
            }
            if(!s->AbilityId && Relate_Flag_Owner_Pair_Entry(input,static_cast<std::uint32_t>(owner),0)==1)return 0x13;
            return 0x14;
        }
        if(special)return 0x16;
    }else if(special)return reimpl::original<std::uint32_t(*)(void*,const float*)>(0x1402f6280)(engine::ui::Command_Bar_At<void,0x140b27f60>(),command);
    if(trace)trace->path="object-query";
    auto result=query(input,build_type,output,&s->Abilities,s->AbilityId);
    if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc1>()==1)return result==5 || result==0x22?result:0;
    if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc2>()==1)return 4;
    if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc5>()==1)return 0x1e;
    if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>()==1)return 0x1f;
    if(!input)return result;
    auto* entry=leaf_c::Entry72_At(reinterpret_cast<leaf_c::Entry72Owner*>(game()->Objects),leaf_c::Current_Pointer_Field_4C(players));
    if(!entry || !Value_List_Contains(entry,static_cast<MultiLinkedListMember*>(static_cast<GameObjectClass*>(input))) || s->Busy0 || s->Busy8)return result;
    if(s->AlternateEnabled==1 && s->AlternateDragging==1){
        const float distance=Cursor_Drag_Distance_ZR(s,s->AlternateX,s->AlternateY);
        if(distance>*engine::config::Game_Constants_Field<float,0x11f4>() && s->AlternateTime>=500)return 4;
    }
    if(s->DragEnabled!=1 || s->Dragging!=1)return result;
    const float distance=Cursor_Drag_Distance_ZR(s,s->DragX,s->DragY);
    return distance>*engine::config::Game_Constants_Field<float,0x11f4>() && s->DragTime>=500?4:result;
}
REIMPL_REPLACE(0x140039980,leaf::Determine_Interaction_Cursor_ZR);
}
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include <Windows.h>
#include <cstring>
namespace {
struct Detail_Mode_ZR {std::uint8_t Pad00[0x2708];game_stl::String Good,Evil,Corrupt;};
static_assert(offsetof(Detail_Mode_ZR,Good)==0x2708);
static_assert(offsetof(Detail_Mode_ZR,Evil)==0x2728);
static_assert(offsetof(Detail_Mode_ZR,Corrupt)==0x2748);
struct Owner_Id_ZR {std::uint32_t Pad00;std::int32_t Id;};
static_assert(offsetof(Owner_Id_ZR,Id)==4);
struct Detail_Player_ZR {std::uint8_t Pad00[0x68];void* Faction;};
static_assert(offsetof(Detail_Player_ZR,Faction)==0x68);
struct Detail_Style_ZR {std::uint8_t Pad00[0x58];game_stl::Vector<game_stl::String> Icons;};
static_assert(offsetof(Detail_Style_ZR,Icons)==0x58);
struct Detail_Control_ZR {std::uint8_t Pad00[0x80];Detail_Style_ZR* Style;};
static_assert(offsetof(Detail_Control_ZR,Style)==0x80);
struct String_Array10_ZR {std::uint64_t Count;game_stl::String Values[10];};
static_assert(offsetof(String_Array10_ZR,Values)==8);
static_assert(sizeof(String_Array10_ZR)==0x148);
void Tidy_Object_Vector_ZR(DynamicVectorClass<void*>& v){
    engine::modes::Install_Vector_Table(&v,engine::modes::Vector_Kind::Object_Pointers);
    if(v.Vector){
        if(v.IsAllocated){
            auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v.Vector);
        }else reimpl::call<void>(0x140769c94,v.Vector,std::uint64_t{0});
        v.Vector=nullptr;v.ActiveCount=0;v.VectorMax=0;
    }
}
}
namespace leaf {
void Populate_Fleet_Detail_ZR(void* self,void* object,std::uint8_t space,std::int32_t amount,void* control,std::uint8_t second_icon,std::uint8_t first_icon){
    auto* owner=static_cast<Owner_Id_ZR*>(Get_Cached_Owner_Value_KR(object));
    auto lookup=[](std::int32_t id){return static_cast<Detail_Player_ZR*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id));};
    void* faction=lookup(owner->Id)->Faction;
    auto* s=static_cast<Detail_Mode_ZR*>(self);
    const char* key;
    if(faction==Find_Named_Element_Entry((&engine::factions::Primary()),&s->Good))key=space?"TEXT_GOOD_SPACE_FLEET":"TEXT_GOOD_LAND_GARRISON";
    else if(faction==Find_Named_Element_Entry((&engine::factions::Primary()),&s->Evil))key=space?"TEXT_EVIL_SPACE_FLEET":"TEXT_EVIL_LAND_GARRISON";
    else if(faction==Find_Named_Element_Entry((&engine::factions::Primary()),&s->Corrupt))key=space?"TEXT_CORRUPT_SPACE_FLEET":"TEXT_CORRUPT_LAND_GARRISON";
    else key=space?"TEXT_PIRATE_SPACE_FLEET":"TEXT_PIRATE_LAND_GARRISON";
    game_stl::String name;
    game_stl::Construct_Empty(&name);
    const char* icon;
    const char* caption;
    if(control){
        // Signature from call sites 1402eb16b / 1402eb17c: RCX control,
        // slots 31/32; full RAX consumed, other integer positions volatile.
        using Fn=const char*(*)(void*);
        icon=(*static_cast<Fn**>(control))[31](control);
        caption=(*static_cast<Fn**>(control))[32](control);
    }else{
        DynamicVectorClass<void*> objects;
        engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
        objects.Vector=nullptr;objects.ActiveCount=0;objects.VectorMax=0;objects.IsAllocated=0;
        Append_Contained_Objects_CF(object,&objects,0);
        Select_Unit_Type_Name_VU(self,&objects,&name,0);
        icon=name.c_str();
        auto* c=reinterpret_cast<Detail_Control_ZR*>(leaf_c::Global_Table72_Value(0x1f2));
        const auto divisor=*engine::config::Game_Constants_Field<std::int32_t,0x1398>();
        const auto numerator=static_cast<std::int32_t>(static_cast<std::uint32_t>(objects.ActiveCount)-1+static_cast<std::uint32_t>(divisor));
        auto index=numerator/divisor;
        const auto last=static_cast<std::int32_t>(c->Style->Icons.Last-c->Style->Icons.First)-1;
        if(index>last)index=last;
        caption=reimpl::original<const char*(*)(void*,std::uint32_t)>(0x14034be00)(c,static_cast<std::uint32_t>(index));
        Tidy_Object_Vector_ZR(objects);
    }
    auto* p=lookup(static_cast<Object_ZR*>(object)->Owner);
    auto* color=leaf_c::Select_Field_By_Current(reinterpret_cast<leaf_c::TaggedNode*>(p?p->Faction:nullptr),0);
    float rgba[4];Copy_Float4(rgba,static_cast<const float*>(color));
    game_stl::WString title;title.Size=0;title.Capacity=7;title.Buffer[0]=0;
    Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),key,&title);
    void* icon_control=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x274));
    DynamicVectorClass<game_stl::String> icons;
    engine::modes::Install_Vector_Table(&icons,engine::modes::Vector_Kind::Strings);
    icons.Vector=nullptr;icons.ActiveCount=0;icons.VectorMax=0;icons.IsAllocated=0;
    auto append=[&](std::int32_t index){
        const char* text=statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(icon_control), static_cast<std::uint32_t>(index));
        game_stl::String temporary;game_stl::Construct_Empty(&temporary);
        Assign_String_TA(&temporary,text,std::strlen(text));
        // There are at most two icons; the original capacity starts at zero
        // and grows to ten on the first append. Its other growth branches
        // cannot be reached by these two fixed appends.
        if(!icons.Vector){
            auto* allocation=static_cast<String_Array10_ZR*>(reimpl::call<void*>(0x140769c9c,std::uint64_t{0x148}));
            if(allocation){allocation->Count=10;for(auto& v:allocation->Values)game_stl::Construct_Empty(&v);icons.Vector=allocation->Values;}
            icons.VectorMax=10;
        }
        auto* out=icons.Vector+icons.ActiveCount++;
        if(out!=&temporary)Assign_String_TA(out,temporary.c_str(),temporary.Size);
        game_stl::Tidy(&temporary);
    };
    if(first_icon)append(0);
    if(second_icon)append(1);
    if(!control)control=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1f2));
    auto* scale=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(control));
    void* panel=Populate_Detail_Panel_ZD(self,static_cast<std::int32_t>(0U-static_cast<std::uint32_t>(amount)),icon,&title,nullptr,0,nullptr,&icons,scale[0],1.0f,0,nullptr);
    if(panel){
        // Signature from call sites 1402eb774 / 1402eb785: slots 22/3,
        // RCX panel, RDX caption / RGBA pointer; R8 is vtable scratch.
        using TextFn=void(*)(void*,const char*);
        (*static_cast<TextFn**>(panel))[22](panel,caption);
        using ColorFn=void(*)(void*,const float*);
        (*static_cast<ColorFn**>(panel))[3](panel,rgba);
        scale=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(control));
        auto delta=_mm_cvtt_ss2si(_mm_set_ss(scale[1]));
        auto original=leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(panel),2);
        const auto sum=static_cast<std::int32_t>(static_cast<std::uint32_t>(original)+static_cast<std::uint32_t>(delta));
        Set_Pointer_Slot_RX(panel,reinterpret_cast<void*>(static_cast<std::intptr_t>(sum)),2);
    }
    if(icons.Vector)Delete_Strings_KO(icons.Vector,3);
    game_stl::Tidy(&title);

    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1402eb070,leaf::Populate_Fleet_Detail_ZR);
}
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/collision/collision_common.hpp"
#include <bit>
#include "game/foundation/identity_map.hpp"
namespace {
// Path builder layout established by 140675ed0 and constructor 1405c4720.
struct Path_Key_ZR {float Position[3];std::uint8_t Tail[0x28];};
static_assert(sizeof(Path_Key_ZR)==0x34);
struct Path_Local_ZR {
    game_stl::Vector<std::uint64_t> Entries;
    game_stl::Vector<Path_Key_ZR> Keys;
    std::uint8_t SubTail[0x30];
    std::uint8_t Tail[0x10];
};
static_assert(offsetof(Path_Local_ZR,Entries)==0);
static_assert(offsetof(Path_Local_ZR,Keys)==0x18);
static_assert(sizeof(Path_Local_ZR)==0x70);
struct Spatial_Local_ZR {
    std::uint8_t Pad00[0x20];std::uint32_t Kind;float Position[3];
    std::uint8_t Pad30[0x18];float Radius;std::uint8_t Tail[0x138-0x4c];
};
static_assert(offsetof(Spatial_Local_ZR,Kind)==0x20);
static_assert(offsetof(Spatial_Local_ZR,Position)==0x24);
static_assert(offsetof(Spatial_Local_ZR,Radius)==0x48);
struct Boundary_Owner_ZR {
    std::uint8_t Pad00[8];game_stl::Vector<void*> Boundaries;
    std::uint8_t Pad20[0xb0];void* Map;
    std::uint8_t Padd8[0x88];game_stl::Vector<std::uint64_t> Containing;
    game_stl::Vector<void*> Candidates;std::uint32_t ExcludedId;
};
static_assert(offsetof(Boundary_Owner_ZR,Boundaries)==8);
static_assert(offsetof(Boundary_Owner_ZR,Map)==0xd0);
static_assert(offsetof(Boundary_Owner_ZR,Containing)==0x160);
static_assert(offsetof(Boundary_Owner_ZR,Candidates)==0x178);
static_assert(offsetof(Boundary_Owner_ZR,ExcludedId)==0x190);
struct Boundary_Allocated_ZR {std::uint8_t Pad00[0x38];std::uint8_t Member[0x18];};
static_assert(offsetof(Boundary_Allocated_ZR,Member)==0x38);
struct Rectangle_ZR {float AxisX[2];float AxisY[2];float Center[2];float Extent[2];};
static_assert(offsetof(Rectangle_ZR,AxisX)==0);
static_assert(offsetof(Rectangle_ZR,AxisY)==8);
static_assert(offsetof(Rectangle_ZR,Center)==0x10);
static_assert(offsetof(Rectangle_ZR,Extent)==0x18);
struct Boundary_Source_ZR {
    float Start[3];float End[3];std::uint32_t Kind;std::uint32_t Padding;
    void* Object;std::uint64_t Zero;float Direction[2];
};
static_assert(offsetof(Boundary_Source_ZR,Start)==0);
static_assert(offsetof(Boundary_Source_ZR,End)==0xc);
static_assert(offsetof(Boundary_Source_ZR,Kind)==0x18);
static_assert(offsetof(Boundary_Source_ZR,Object)==0x20);
static_assert(offsetof(Boundary_Source_ZR,Zero)==0x28);
static_assert(offsetof(Boundary_Source_ZR,Direction)==0x30);
#pragma pack(push,4)
struct Rectangle_Pair_ZR {std::uint32_t Id;Rectangle_ZR Original;Rectangle_ZR Expanded;};
#pragma pack(pop)
static_assert(offsetof(Rectangle_Pair_ZR,Id)==0);
static_assert(offsetof(Rectangle_Pair_ZR,Original)==4);
static_assert(offsetof(Rectangle_Pair_ZR,Expanded)==0x24);
struct Registry_Owner_ZR {std::uint8_t Pad00[0x18];void* Objects;};
static_assert(offsetof(Registry_Owner_ZR,Objects)==0x18);
}
namespace leaf {
std::uint32_t Build_Obstacle_Path_ZR(void* object,float padding,float* distance,float* next) {
    auto* self=static_cast<Boundary_Owner_ZR*>(object);
    game_stl::Vector<std::uint32_t> ids{};
    Path_Local_ZR path;
    reimpl::original<void*(*)(void*)>(0x1405c4720)(&path);
    std::uint32_t result=0;
    if(Copy_Adjusted_Current_Path_UN(self,&path) && static_cast<std::int32_t>(path.Keys.Last-path.Keys.First)!=0){
        auto* last=static_cast<float*>(Get_Entry_Clamped(&path.Keys,static_cast<std::uint32_t>(path.Keys.Last-path.Keys.First)-1));
        float position[3]={last[0],last[1],last[2]};
        Spatial_Local_ZR spatial;
        Construct_Spatial_State_KL(&spatial,engine::pathfinding::Query().Object);
        spatial.Kind=1;
        for(unsigned j=0;j<3;++j)spatial.Position[j]=position[j];
        spatial.Radius=reimpl::original<float(*)(void*,void*)>(0x140440f30)(Get_Singleton_Token_TY(),engine::pathfinding::Query().Object);
        Reset_Movement_Previews_UT(&spatial);
        void* search=nullptr;
        bool found=false;
        for(std::uint32_t attempt=0;attempt<=10;++attempt){
            if(self->Candidates.Last!=self->Candidates.First)self->Candidates.Last=self->Candidates.First;
            if(self->Containing.Last!=self->Containing.First)self->Containing.Last=self->Containing.First;
            self->ExcludedId=0x3fffff;
            if(!static_cast<std::uint8_t>(Find_Clear_Path_Position_ZE(self,&path,padding,distance,engine::pathfinding::Query().End,next,search,&spatial)))break;
            bool reachable=false;
            for(std::uint32_t refine=0;refine<5;++refine){
                for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(self->Boundaries.Last-self->Boundaries.First);++i){
                    auto* entry=static_cast<Boundary_Allocated_ZR*>(self->Boundaries.First[i]);
                    if(entry){reimpl::original<void(*)(void*)>(0x14027ecc0)(entry->Member);reimpl::call<void>(0x140769c94,entry,std::uint64_t{0x50});}
                }
                self->Boundaries.Last=self->Boundaries.First;
                reimpl::original<void(*)(std::uintptr_t,std::uint8_t)>(0x14067a0d0)(reinterpret_cast<std::uintptr_t>(self),static_cast<std::uint8_t>(refine==0));
                Expand_Query_Rectangle_NE();
                if(static_cast<std::uint8_t>(Build_Reachable_Path_Points_UJ(self))){reachable=true;break;}
            }
            if(!reachable)continue;
            if(search){Clear_Then_Tidy_Byte_Vector_Entry(search);reimpl::call<void>(0x140769c94,search,std::uint64_t{0x30});}
            search=Collect_Swept_Candidates_YM(self,&ids,engine::pathfinding::Query().Expand);
            if(!search)continue;
            float goal[2]={engine::pathfinding::Query().End[0],engine::pathfinding::Query().End[1]};
            if(Query_Spatial_Point_UO(search,goal,static_cast<Object_ZR*>(engine::pathfinding::Query().Object)->Id))continue;
            found=true;break;
        }
        if(found){
            if(self->Map){reimpl::original<void(*)(void*)>(0x140673ca0)(self->Map);reimpl::call<void>(0x140769c94,self->Map,std::uint64_t{0x40});self->Map=nullptr;}
            void* allocated=reimpl::call<void*>(0x140769c58,std::uint64_t{0x40});
            self->Map=allocated?reimpl::original<void*(*)(void*)>(0x140673a40)(allocated):nullptr;
            void* map=self->Map;
            if(engine::pathfinding::Query().Expand){
                Clear_Then_Tidy_Byte_Vector_Entry(search);reimpl::call<void>(0x140769c94,search,std::uint64_t{0x30});
                search=Collect_Swept_Candidates_YM(self,&ids,1);map=self->Map;
            }
            if(map){
                float height=collision::Collision_Object_Height(engine::pathfinding::Query().Object);
                float margin=height+0.5f;
                float extra=engine::pathfinding::Query().Expand?engine::pathfinding::Query().Clearance:0.0f;
                reimpl::original<foundation::IdentityNode*(*)(foundation::IdentityMap*)>(0x14067dd00)(static_cast<foundation::IdentityMap*>(map));
                for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(ids.Last-ids.First);++i){
                    auto* obstacle=static_cast<Object_ZR*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Registry_Owner_ZR*,0x38>())->Objects,ids.First[i]));
                    if(!obstacle)continue;
                    const auto id=obstacle->Id;
                    Rectangle_ZR rect;
                    collision::Initialize_Collision_Bounds(&rect);
                    std::uint32_t kind;
                    if(!Build_Collision_Path_Bounds_PX(obstacle,reinterpret_cast<float*>(&rect),&kind))continue;
                    rect.Extent[0]+=margin;rect.Extent[1]+=margin;
                    Rectangle_ZR expanded;
                    Copy_Oriented_Rect_BV(&expanded,&rect);
                    expanded.Extent[0]+=extra;expanded.Extent[1]+=extra;
                    float start[2]={engine::pathfinding::Query().Start[0],engine::pathfinding::Query().Start[1]};
                    if(Oriented_Rect_Contains_Point_BV(&expanded,start)){
                        std::uint64_t value=reinterpret_cast<std::uint64_t>(obstacle);
                        if(self->Containing.Last==self->Containing.End)Insert_Qword_Vector_TB(&self->Containing,self->Containing.Last,&value);
                        else *self->Containing.Last++=value;
                    }
                    float goal[2]={engine::pathfinding::Query().End[0],engine::pathfinding::Query().End[1]};
                    if(Oriented_Rect_Contains_Point_BV(&expanded,goal))self->ExcludedId=obstacle->Id;
                    Boundary_Source_ZR record;
                    record.Object=obstacle;record.Zero=0;
                    using CornerFn=float*(*)(void*,float*);
                    CornerFn corners[]={Affine2_Apply_Plus,Affine2_Apply_Minus,Affine2_Apply_Negated_XY,Affine2_Apply_Negated_X};
                    for(unsigned corner=0;corner<4;++corner){
                        float output[2];auto* point=corners[corner](&expanded,output);
                        float endpoint[3]={point[0],point[1],0.0f};
                        if(!Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),engine::pathfinding::Query().Object,endpoint,0))continue;
                        float query[2]={endpoint[0],endpoint[1]};
                        if(Query_Spatial_Point_UO(search,query,id))continue;
                        float original[2];point=corners[corner](&rect,original);
                        record.Start[0]=point[0];record.Start[1]=point[1];record.Start[2]=0;
                        for(unsigned j=0;j<3;++j)record.End[j]=endpoint[j];
                        record.Kind=3-corner;
                        float x,y;
                        switch(corner){
                        case 0:x=-rect.AxisX[0]-rect.AxisY[0];y=-rect.AxisX[1]-rect.AxisY[1];break;
                        case 1:x=rect.AxisY[0]+(-rect.AxisX[0]);y=rect.AxisY[1]+(-rect.AxisX[1]);break;
                        case 2:x=rect.AxisY[0]+rect.AxisX[0];y=rect.AxisY[1]+rect.AxisX[1];break;
                        default:x=rect.AxisX[0]-rect.AxisY[0];y=rect.AxisX[1]-rect.AxisY[1];break;
                        }
                        float length=corner==0?y*y+x*x:x*x+y*y;
                        if(length>0.0f){
                            auto bits=0x5f375a86-(std::bit_cast<std::int32_t>(length)>>1);
                            float inv=std::bit_cast<float>(bits),half=length*0.5f;
                            inv=inv*(1.5f-((half*inv)*inv));inv=inv*(1.5f-((half*inv)*inv));
                            y=inv*y;x=inv*x;
                        }
                        record.Direction[1]=y;record.Direction[0]=x;
                        Add_Copied_Record_TZ(&self->Boundaries,&record);
                    }
                    Rectangle_ZR a,b;
                    Copy_Oriented_Rect_BV(&a,&rect);Copy_Oriented_Rect_BV(&b,&expanded);
                    Rectangle_Pair_ZR pair;
                    pair.Id=ids.First[i];Copy_Oriented_Rect_BV(&pair.Original,&a);Copy_Oriented_Rect_BV(&pair.Expanded,&b);
                    std::uint8_t output[0x10];Insert_Integer_Two_Rects_NZ(map,output,&pair);
                }
            }
            Build_Movement_Boundaries_UI(self,self->Map);
            Connect_Path_Points_UJ(self,search,reinterpret_cast<std::uintptr_t>(self->Map));
            if(search){Clear_Then_Tidy_Byte_Vector_Entry(search);reimpl::call<void>(0x140769c94,search,std::uint64_t{0x30});}
            Draw_Terrain_Path_UT(self);Select_Nearest_Path_Endpoints_LB(self);result=1;
        }
        Destroy_Path_Storage_UP(&spatial);
    }
    reinterpret_cast<LocomotorSubObject*>(&path.Keys)->~LocomotorSubObject();
    if(path.Entries.First)game_stl::Deallocate_Bytes(path.Entries.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(path.Entries.End)-reinterpret_cast<std::uintptr_t>(path.Entries.First))&~std::uint64_t{7});
    if(ids.First)game_stl::Deallocate_Bytes(ids.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(ids.End)-reinterpret_cast<std::uintptr_t>(ids.First))&~std::uint64_t{3});
    return result;
}
REIMPL_REPLACE(0x140675ed0,leaf::Build_Obstacle_Path_ZR);
}
