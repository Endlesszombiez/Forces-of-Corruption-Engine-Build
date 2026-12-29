#include "game/modes/collision_grid.hpp"
#include "game/production/construction_record.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/application/debug_window_manager.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/render/model_animations.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/mesh_collision.hpp"
#include "game/render/effect_cache.hpp"
#include "game/render/transform_state.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/localization/database.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "core/hook.hpp"
#include <cwchar>
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/render/ref_count.hpp"
#include <intrin.h>
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <algorithm>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U64 = std::uint64_t;
using U8 = std::uint8_t;
using String = game_stl::String;
using WString = game_stl::WString;
#define VX_FIELD(type, field, offset) static_assert(offsetof(type, field) == offset)
template<class Fn> Fn Slot_VX(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
// Original names unknown. Layouts below follow the named routines' loads/stores.
struct Control_VX { U8 Pad[0xa8]; U32 Kind; };
VX_FIELD(Control_VX, Kind, 0xa8);
struct Region_VX { U8 Pad[0x18]; void* Tree; U8 Gap[4]; U32 Start; U32 End; };
VX_FIELD(Region_VX, Tree, 0x18); VX_FIELD(Region_VX, Start, 0x24); VX_FIELD(Region_VX, End, 0x28);

struct SceneNode_VX { U8 Pad[8]; SceneNode_VX* Next; U8 Gap[0x48]; void* Owner; };
VX_FIELD(SceneNode_VX, Next, 8); VX_FIELD(SceneNode_VX, Owner, 0x58);
struct SceneManager_VX { U8 Pad[8]; void* Scene; };
VX_FIELD(SceneManager_VX, Scene, 8);
struct Diagnostics_VX { U8 Pad[0xa8]; void* Current; SceneNode_VX* Pending; U8 Active; };
VX_FIELD(Diagnostics_VX, Current, 0xa8); VX_FIELD(Diagnostics_VX, Pending, 0xb0); VX_FIELD(Diagnostics_VX, Active, 0xb8);
struct ListRow_VX { U8 Pad[0x98]; WString* Text; };
VX_FIELD(ListRow_VX, Text, 0x98);
struct Listbox_VX {
    U8 Pad[0x98]; I32 First; I32 Visible; U8 GapA0[8]; ListRow_VX** Rows;
    U8 GapB0[0x11]; U8 Selected; U8 GapC2[2]; I32 Selection; U8 SearchEnabled;
    U8 GapC9[0xcf]; I32 Count;
};
VX_FIELD(Listbox_VX, First, 0x98); VX_FIELD(Listbox_VX, Visible, 0x9c); VX_FIELD(Listbox_VX, Rows, 0xa8);
VX_FIELD(Listbox_VX, Selected, 0xc1); VX_FIELD(Listbox_VX, Selection, 0xc4);
VX_FIELD(Listbox_VX, SearchEnabled, 0xc8); VX_FIELD(Listbox_VX, Count, 0x198);
struct LuaMapNode_VX { LuaMapNode_VX* Next; LuaMapNode_VX* Prev; I32 Key; U32 Pad; U8 Value[1]; };
VX_FIELD(LuaMapNode_VX, Next, 0); VX_FIELD(LuaMapNode_VX, Prev, 8); VX_FIELD(LuaMapNode_VX, Key, 0x10); VX_FIELD(LuaMapNode_VX, Value, 0x18);
struct Bucket_VX { LuaMapNode_VX* First; LuaMapNode_VX* Last; };
struct LuaMap_VX { U8 Pad[0x10]; LuaMapNode_VX* Head; U64 Size; Bucket_VX* Buckets; U8 Gap[0x10]; U64 Mask; };
VX_FIELD(LuaMap_VX, Head, 0x10); VX_FIELD(LuaMap_VX, Size, 0x18); VX_FIELD(LuaMap_VX, Buckets, 0x20); VX_FIELD(LuaMap_VX, Mask, 0x38);
U64 Hash_Key_VX(U32 key) {
    U32 value=(key^0xdeadbeefU)&0x7fffffffU;
    I32 mixed=static_cast<I32>((value%0x1f31dU)*0x41a7U-(value/0x1f31dU)*0xb14U);
    return static_cast<U64>(static_cast<std::int64_t>(mixed<0?mixed+0x7fffffff:mixed));
}
struct CollisionOwner_VX { U8 Pad[8]; void* State; };
VX_FIELD(CollisionOwner_VX, State, 8);
struct CollisionState_VX { U8 Pad[0x78]; I32 State; };
VX_FIELD(CollisionState_VX, State, 0x78);
}

namespace leaf {
I32 Initialize_AI_Log_Window_VX() {
    void* window=reimpl::at<void>(0x140b39140);
    Construct_Log_Window_US(window);
    *reimpl::at<void*>(0x140b39088)=window;
    // RTTI: AILogWindow; RIP target 14001aa25 + 7 + 876224.
    reimpl::use_original_vtable(window,0x140890c50);
    Assign_String_TA(reimpl::at<void>(0x140b391c0),"AI Log",6);
    static_cast<RefCountClass*>(window)->RefCountClass::AddRef();
    return reimpl::call<I32>(0x140769ee4,reimpl::at<void>(0x1407f4ef0));
}
REIMPL_REPLACE(0x14001aa10,leaf::Initialize_AI_Log_Window_VX);

bool Region_Overlaps_At_Time_VX(void* self,const float* rect,U32 time,I32 skip_a,I32 skip_b) {
    auto* region=static_cast<Region_VX*>(self);
    if(!region->Tree) return false;
    float fraction=static_cast<float>(static_cast<U64>(time-region->Start))/static_cast<float>(static_cast<U64>(region->End-region->Start));
    // MAXSS/MINSS select their second operand for unordered comparisons.
    float lower=0.0f>fraction?0.0f:fraction;
    float clamped=1.0f<lower?1.0f:lower;
    return Region_Tree_Overlaps_VQ(region->Tree,rect,clamped,skip_a,skip_b);
}
REIMPL_REPLACE(0x1406b1ad0,leaf::Region_Overlaps_At_Time_VX);

// Both callees return void. No caller/data xref reads a result (xref 1403467d0).
void Handle_Unit_Drag_VX(void* event,void* control) {
    if(!event || !control || !leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control),0)) return;
    void* owner=engine::ui::Command_Bar_At<void,0x140b27f60>();
    if(static_cast<Control_VX*>(control)->Kind-0x74U<=2) {
        reimpl::original<void(*)(void*,void*)>(0x1403d4460)(owner,control);
        return;
    }
    Drag_Unit_Callback_VA(owner,event,control);
}
REIMPL_REPLACE(0x1403467d0,leaf::Handle_Unit_Drag_VX);
extern "C" void* Owned_Named_Method_1403467d0() noexcept {return reinterpret_cast<void*>(&leaf::Handle_Unit_Drag_VX);}

void Set_Static_Localized_Text_VX(const char* key) {
    String name; std::memcpy(name.Buffer,"IDC_STATIC",11); name.Size=10; name.Capacity=15;
    void* text=Find_Localized_Text_UP(localization::Master_As<void>(),key);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a121f0),reinterpret_cast<const std::string*>(&name),text);
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x140106a20,leaf::Set_Static_Localized_Text_VX);



void Remove_Diagnostics_Node_VX(void* self,void* object) {
    if(!object) return;
    auto get_node=[&] {return *reinterpret_cast<SceneNode_VX**>(static_cast<unsigned char*>(object)+0x18);};
    auto* debug=static_cast<SceneManager_VX*>(engine::application::Peek_Debug_Window_Manager());
    if(get_node() && debug && debug->Scene) {
        if(get_node()) get_node()->Owner=nullptr;
        auto* node=get_node();
        auto* manager=debug;
        Remove_Scene_Node_VT(manager->Scene,node);
        alD3dTextureEffectParam_Set_Texture_OP(object,nullptr);
    }
    auto* owner=static_cast<Diagnostics_VX*>(self);
    if(object==owner->Current) return;
    auto* node=owner->Pending;
    while(node) {
        if(node==object) {
            Clear_Diagnostics_Nodes_OD(self);
            owner->Pending=node->Next;
            if(!owner->Pending) owner->Active=0;
            return;
        }
        node=node->Next;
    }
}
REIMPL_REPLACE(0x1404764d0,leaf::Remove_Diagnostics_Node_VX);

// The only direct caller is the tail-forward 1401c47d0; it has no code/data xrefs.
void Select_Listbox_Text_VX(void* self,const void* text) {
    auto* list=static_cast<Listbox_VX*>(self);
    auto* name=static_cast<const WString*>(text);
    if(!list->SearchEnabled || !name->Size) return;
    for(I32 i=0;i<list->Count;++i) {
        if(::_wcsicmp(list->Rows[i]->Text->c_str(),name->c_str())!=0) continue;
        const I32 count=list->Count;
        list->Selected=1; list->Selection=i; list->First=i;
        if(static_cast<I32>(static_cast<U32>(list->Visible)+static_cast<U32>(i))>=count) {
            I32 first=count-list->Visible; list->First=first>0?first:0;
        }
        Update_List_Row_Rendering_VD(self);
        Refresh_Listbox_Scrollbar_OU(self);
        return;
    }
}
REIMPL_REPLACE(0x1401d1270,leaf::Select_Listbox_Text_VX);

bool Lua_Maps_Equal_VX(void* left,void* right) {
    auto* a=static_cast<LuaMap_VX*>(left); auto* b=static_cast<LuaMap_VX*>(right);
    if(a->Size!=b->Size) return false;
    // AI evaluations commonly copy the same ordered parameter keys. Only
    // skip the hash lookup when the corresponding key matches exactly.
    auto* peer=b->Head->Next;
    for(auto* node=a->Head->Next;node!=a->Head;node=node->Next) {
        if(peer!=b->Head && peer->Key==node->Key) {
            if(!Lua_Values_Equal_VP(peer->Value,node->Value)) return false;
            peer=peer->Next;
            continue;
        }
        peer=b->Head;
        const auto& bucket=b->Buckets[Hash_Key_VX(static_cast<U32>(node->Key))&b->Mask];
        auto* found=bucket.Last;
        if(found==b->Head) return false;
        while(found->Key>node->Key) { if(found==bucket.First) return false; found=found->Prev; }
        if(found->Key<node->Key) return false;
        if(!found) found=b->Head;
        if(found==b->Head || !Lua_Values_Equal_VP(found->Value,node->Value)) return false;
    }
    return true;
}
REIMPL_REPLACE(0x1405f3990,leaf::Lua_Maps_Equal_VX);

void Print_Resolution_State_VX(void* self) {
    Print_Collision_Diagnostics_VV(self);
    const I32 state=static_cast<CollisionState_VX*>(static_cast<CollisionOwner_VX*>(self)->State)->State;
    if(static_cast<U32>(state)>3) return;
    String text; const char* value; U64 length;
    switch(state) {
        case 0: value="State: None"; length=11; break;
        case 1: value="State: Resolving"; length=16; break;
        case 2: value="State: Unresolvable"; length=19; break;
        default: value="State: Resolved"; length=15; break;
    }
    text.Size=length; text.Capacity=(state==1 || state==2)?31:15;
    if(text.Capacity==31) {text.Pointer=static_cast<char*>(game_stl::Game_New(32)); std::memcpy(text.Pointer,value,static_cast<std::size_t>(length+1));}
    else std::memcpy(text.Buffer,value,static_cast<std::size_t>(length+1));
    void* console=engine::ai::Get_Diagnostics_Manager();
    Append_Console_Line_UT(console,&text);
    if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
REIMPL_REPLACE(0x140687ae0,leaf::Print_Resolution_State_VX);
}
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
struct UnitType_VX {
    U8 Pad[0x1688]; U32 TerrainMask; U8 Gap168c[0x134]; float ShadowPosition[2]; float ShadowRadius; U32 ShadowMode;
    U8 Gap17d0[0x20]; String ShadowName; U8 Gap1810[0x1f0]; float Radius;
};
VX_FIELD(UnitType_VX, TerrainMask, 0x1688); VX_FIELD(UnitType_VX, ShadowPosition, 0x17c0);
VX_FIELD(UnitType_VX, ShadowRadius, 0x17c8); VX_FIELD(UnitType_VX, ShadowMode, 0x17cc);
VX_FIELD(UnitType_VX, ShadowName, 0x17f0); VX_FIELD(UnitType_VX, Radius, 0x1a00);
struct Unit_VX {
    void* VTable; U8 Pad08[0x30]; U8 Signal[0x20]; I32 Owner; U8 Gap5c[0x1c]; float Position[3]; U8 Gap84[8]; float Angle;
    U8 Gap90[0x28]; void* Production; void* Region; U8 GapC8[0x28]; void* Motion; U8 GapF8[8]; void* AbilityState;
    U8 Gap108[0x190]; UnitType_VX* Type; void* Model; U8 Gap2a8[8]; Unit_VX* Parent; void* ModeOwner;
    U8 Gap2c0[0x73]; U8 Locomotion; U8 Gap334; U8 Planet; U8 RegionIndex; U8 Team;
    U8 Gap338[0x13]; U8 Shadow; U8 Gap34c[0x53]; U8 ShadowEnabled; U8 Gap3a0; U8 Flags; U8 Gap3a2[5]; U8 Override;
};
VX_FIELD(Unit_VX, Signal, 0x38); VX_FIELD(Unit_VX, Owner, 0x58); VX_FIELD(Unit_VX, Position, 0x78);
VX_FIELD(Unit_VX, Angle, 0x8c); VX_FIELD(Unit_VX, Production, 0xb8); VX_FIELD(Unit_VX, Region, 0xc0);
VX_FIELD(Unit_VX, Motion, 0xf0); VX_FIELD(Unit_VX, AbilityState, 0x100); VX_FIELD(Unit_VX, Type, 0x298);
VX_FIELD(Unit_VX, Model, 0x2a0); VX_FIELD(Unit_VX, Parent, 0x2b0); VX_FIELD(Unit_VX, ModeOwner, 0x2b8);
VX_FIELD(Unit_VX, Locomotion, 0x333); VX_FIELD(Unit_VX, Planet, 0x335); VX_FIELD(Unit_VX, RegionIndex, 0x336);
VX_FIELD(Unit_VX, Team, 0x337); VX_FIELD(Unit_VX, Shadow, 0x34b); VX_FIELD(Unit_VX, ShadowEnabled, 0x39f);
VX_FIELD(Unit_VX, Flags, 0x3a1); VX_FIELD(Unit_VX, Override, 0x3a7);
struct Production_VX { U8 Pad[0x13c]; I32 Index; U8 Gap140[8]; I32 Count; };
VX_FIELD(Production_VX, Index, 0x13c); VX_FIELD(Production_VX, Count, 0x148);
struct StoryManager_VX { U8 Pad[0xa0]; U8 Story[1]; };
VX_FIELD(StoryManager_VX, Story, 0xa0);
struct UnitAbilityState_VX {
    U8 Pad[0x270]; Unit_VX* Target29; I32 Index29; U8 Gap27c[4]; Unit_VX* Target22; I32 Index22;
};
VX_FIELD(UnitAbilityState_VX, Target29, 0x270); VX_FIELD(UnitAbilityState_VX, Index29, 0x278);
VX_FIELD(UnitAbilityState_VX, Target22, 0x280); VX_FIELD(UnitAbilityState_VX, Index22, 0x288);
struct AbilityRecord_VX { U8 Pad[0xf0]; void** Values; I32 Count; };
VX_FIELD(AbilityRecord_VX, Values, 0xf0); VX_FIELD(AbilityRecord_VX, Count, 0xf8);
struct AbilityData_VX { U8 Pad[8]; I32 Remaining[77]; I32 Total[77]; U8 Enabled[77]; };
VX_FIELD(AbilityData_VX, Remaining, 8); VX_FIELD(AbilityData_VX, Total, 0x13c); VX_FIELD(AbilityData_VX, Enabled, 0x270);
struct AbilityUnit_VX { U8 Pad[0x38]; U8 Signal[0x1b0]; AbilityData_VX* Recharge; };
VX_FIELD(AbilityUnit_VX, Signal, 0x38); VX_FIELD(AbilityUnit_VX, Recharge, 0x1e8);
struct BehaviorOwner_VX { U8 Pad[0x28]; AbilityUnit_VX* Object; };
VX_FIELD(BehaviorOwner_VX, Object, 0x28);
struct AbilitySignal_VX { void* VTable; I32 Ability; };
VX_FIELD(AbilitySignal_VX, VTable, 0); VX_FIELD(AbilitySignal_VX, Ability, 8);
struct AvailablePlayer_VX { U8 Pad[0x44c]; I32 Count; };
VX_FIELD(AvailablePlayer_VX, Count, 0x44c);
struct SourceChoice_VX { void* Object; I32 Index; U8 Flag; U8 Pad[3]; };
static_assert(sizeof(SourceChoice_VX)==0x10);
struct SourceName_VX { U8 Pad[8]; String Name; };
VX_FIELD(SourceName_VX, Name, 8);
struct SpecialChoiceOwner_VX {
    U8 Pad[0x28e8]; SourceChoice_VX* First; SourceChoice_VX* Last; U8 Gap[8]; float Scale; I32 Value; void* Object;
};
VX_FIELD(SpecialChoiceOwner_VX, First, 0x28e8); VX_FIELD(SpecialChoiceOwner_VX, Last, 0x28f0);
VX_FIELD(SpecialChoiceOwner_VX, Scale, 0x2900); VX_FIELD(SpecialChoiceOwner_VX, Value, 0x2904); VX_FIELD(SpecialChoiceOwner_VX, Object, 0x2908);
struct PerceptionOwner_VX { U8 Pad[0x98]; Unit_VX* Object; };
VX_FIELD(PerceptionOwner_VX, Object, 0x98);
struct EvaluationContext_VX { U8 Pad[0x40]; void* Evaluator; U8 Gap[8]; void* Target; };
VX_FIELD(EvaluationContext_VX, Evaluator, 0x40); VX_FIELD(EvaluationContext_VX, Target, 0x50);
struct EvaluationHolder_VX { U8 Pad[0x58]; EvaluationContext_VX* Context; };
VX_FIELD(EvaluationHolder_VX, Context, 0x58);
// Original frame: context +20..+98, constructor prefix 0x58; binding members +58..+78.
struct PerceptionContext_VX { U8 Base[0x58]; void* Context; U32* First; U32* Last; U64 Reserved; };
VX_FIELD(PerceptionContext_VX, Context, 0x58); VX_FIELD(PerceptionContext_VX, First, 0x60);
VX_FIELD(PerceptionContext_VX, Last, 0x68); VX_FIELD(PerceptionContext_VX, Reserved, 0x70);
static_assert(sizeof(PerceptionContext_VX)==0x78);
struct ModeOwner_VX { U8 Pad[0x20]; void* Mode; };
VX_FIELD(ModeOwner_VX, Mode, 0x20);
struct ShadowMode_VX { U8 Pad[0x338]; void* ShadowParent; };
VX_FIELD(ShadowMode_VX, ShadowParent, 0x338);
struct ShadowBehavior_VX { U8 Pad[0x54]; U8 Disabled; };
VX_FIELD(ShadowBehavior_VX, Disabled, 0x54);
void* Story_VX() {return static_cast<StoryManager_VX*>(*engine::modes::Manager_Field<void*,0x38>())->Story;}
}
namespace leaf {
void Update_Production_Owner_VX(void*,void* object,U32 state,void* owner) {
    auto* unit=static_cast<Unit_VX*>(object); auto* production=static_cast<Production_VX*>(unit->Production);
    if(production->Count>0 && state==0) Post_Story_Value_UP(Story_VX(),unit,1);
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),unit->Signal,0x26,reinterpret_cast<std::uintptr_t>(owner));
    reimpl::original<bool(*)(void*,void*)>(0x1404bda40)(production,owner);
    // signature from call site 1403fe7cf: RCX unit, EDX=6, full RAX result.
    void* behavior=Slot_VX<void*(*)(void*,U32)>(unit,2)(unit,6);
    if(behavior) Reevaluate_Space_Production_UU(behavior,unit,state);
    if(state==0) production->Index=-1;
}
REIMPL_REPLACE(0x1403fe750,leaf::Update_Production_Owner_VX);

void Dispatch_Special_Choice_VX(void* self,I32 index) {
    auto* owner=static_cast<SpecialChoiceOwner_VX*>(self);
    if(index<0) return;
    const auto count=owner->Last-owner->First;
    if(index>=static_cast<I32>(count) || !owner->Object) return;
    void* event=game_stl::Game_New(0x158);
    if(event) event=SpecialAbilityEvent_Construct_QE(event);
    reimpl::original<void(*)(void*,const void*,U8,I32,float,const void*)>(0x1404b5350)(event,owner->First+index,count==1?1:0,owner->Value,owner->Scale,owner->Object);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    String name; Copy_String_Construct(&name,&static_cast<SourceName_VX*>(owner->First[index].Object)->Name);
    reimpl::original<U64(*)(void*,const void*)>(0x1403268f0)(Story_VX(),&name);
    Clear_Record_UI_VU(self);
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x1403caf30,leaf::Dispatch_Special_Choice_VX);

void Refresh_Recharge_Preserving_Fraction_VX(void* self,I32 ability) {
    auto* owner=static_cast<BehaviorOwner_VX*>(self); auto* recharge=owner->Object->Recharge;
    if(!recharge) return;
    if(!recharge->Enabled[ability]) { Arm_Modified_Recharge_VV(self,ability); return; }
    float fraction=0.0f;
    if(ability>0 && ability<77 && owner->Object) {
        const I32 remaining=recharge->Remaining[ability];
        if(!remaining || !recharge->Total[ability]) fraction=1.0f;
        else fraction=1.0f-static_cast<float>(remaining)/static_cast<float>(recharge->Total[ability]);
    }
    const float preserved=1.0f-fraction;
    Arm_Modified_Recharge_VV(self,ability);
    const I32 total=recharge->Total[ability];
    // CVTTSS2SI returns INT_MIN on overflow/unordered, then CMOVG clamps it to zero.
    I32 value=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(total)*preserved+0.5f));
    recharge->Remaining[ability]=value>0?value:0;
    if(!total) {
        // RTTI AbilitySignalDataClass, original local +20..+30.
        AbilitySignal_VX signal;engine::production::Install_Ability_Signal_Table(&signal);signal.Ability=ability;
        void* object=owner->Object?owner->Object->Signal:nullptr;
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object,0x2c,reinterpret_cast<std::uintptr_t>(&signal));
    }
}
REIMPL_REPLACE(0x14042f320,leaf::Refresh_Recharge_Preserving_Fraction_VX);

U64 Get_Usable_Unit_Ability_VX(void*,void* object,void** effective_type,U8 secondary) {
    auto* unit=static_cast<Unit_VX*>(object);
    void* type=unit?GameObject_Get_Effective_Type_OV(unit):nullptr;
    *effective_type=type;
    // Original deliberately dereferences unit even when it was null above.
    if(unit->Override) return 0x4c;
    U32 ability=collision::Type_Behavior_Index(type,secondary);
    if(!ability) return 0;
    void* motion=unit->Motion;
    bool blocked=false;
    if(motion && Has_Unit_Ability_VO(unit,static_cast<I32>(ability))) {
        blocked=(::leaf::Ratio_104_Below_Limit_Entry(motion) && statics::Record_Flag_Or_Zero<0x28>(engine::ability::Table_As<U8>(),static_cast<I32>(ability))) ||
            (::leaf::Ratio_110_At_Most_Limit_Entry(motion) && statics::Record_Flag_Or_Zero<0x2c>(engine::ability::Table_As<U8>(),static_cast<I32>(ability)));
    }
    if(!blocked && ability==1 && motion) blocked=Ratio_108_Below_Limit(motion)||Ratio_100_Below_Limit(motion);
    if(blocked) ability=0;
    if(!Object_Owner_Permitted_NF(unit,static_cast<I32>(ability))) return 0;
    if(ability==0x41 && static_cast<AvailablePlayer_VX*>(Current_Pointer(::players::Primary_Field<void>()))->Count<=0) return 0;
    return ability;
}
REIMPL_REPLACE(0x1402f62f0,leaf::Get_Usable_Unit_Ability_VX);

void* Find_Ability_Target_Value_VX(void* self,void* target,I32 index) {
    if(!target) return nullptr;
    auto* unit=static_cast<Unit_VX*>(self); auto* requested=static_cast<Unit_VX*>(target);
    I32 ability=static_cast<I32>(collision::Type_Behavior_Index(unit->Type,0));
    if(!ability) return nullptr;
    Unit_VX* owner=statics::Record_Flag_Or_Zero<0x2a>(engine::ability::Table_As<U8>(),ability)?unit->Parent:unit;
    if(ability==0x22 && !owner) owner=unit;
    if(!owner || !Has_Unit_Ability_VO(owner,ability) || !Is_Unit_Ability_Enabled_VU(owner,ability,1)) return nullptr;
    if(ability==0x22 || ability==0x29) {
        if(ability==0x29 && !Is_Unit_Ability_Enabled_VU(unit,0x29,1)) return nullptr;
        auto* state=static_cast<UnitAbilityState_VX*>(owner->AbilityState);
        if(!state) return nullptr;
        auto* other=ability==0x22?state->Target22:state->Target29;
        if(!other || (other!=requested && other!=requested->Parent)) return nullptr;
        const I32 selected=ability==0x22?state->Index22:state->Index29;
        if(selected!=-1 && index!=selected) return nullptr;
    }
    auto* record=static_cast<AbilityRecord_VX*>(Scan_Records_From_Index_Entry(owner,ability));
    return record && record->Count>0?record->Values[1]:nullptr;
}
REIMPL_REPLACE(0x140397e00,leaf::Find_Ability_Target_Value_VX);

bool Evaluate_Normalized_Income_VX(void* self,void* holder,double* result) {
    auto* unit=static_cast<PerceptionOwner_VX*>(self)->Object;
    if(!unit) return false;
    // signature from call site 14065cb93: RCX receiver, EDX=3; full RAX result.
    void* behavior=Slot_VX<void*(*)(void*,U32)>(unit,2)(unit,3);
    if(!behavior) return false;
    auto* owner=static_cast<EvaluationHolder_VX*>(holder);
    const double income=static_cast<double>(Compute_Total_Income_TY(behavior,unit,owner->Context->Target));
    if(income==0.0) {*result=0.0;return true;}
    const U32 tls=*reimpl::at<U32>(0x140b3b9a0);
    const auto* blocks=reinterpret_cast<const U8* const*>(__readgsqword(0x58));
    const I32 epoch=*reinterpret_cast<const I32*>(blocks[tls]+0xd4);
    if(*reimpl::at<I32>(0x140b39b68)>epoch) {
        reimpl::call<void>(0x14076a054,reimpl::at<void>(0x140b39b68));
        if(*reimpl::at<I32>(0x140b39b68)==-1) {
            reimpl::call<I32>(0x140769ee4,reimpl::at<void>(0x1407f6da0));
            reimpl::call<void>(0x140769ff4,reimpl::at<void>(0x140b39b68));
        }
    }
    auto* values=reimpl::at<game_stl::Vector<U32>>(0x140b39b50);
    if(values->Last-values->First!=0) values->Last=values->First;
    for(auto va:{U64{0x140a43c58},U64{0x140a43d10}}) {
        if(values->Last==values->End) Insert_Dword_Reallocate_TA(values,values->Last,reinterpret_cast<U32*>(&engine::ai::Perception_Token_Slot(va)));
        else { *values->Last=*reinterpret_cast<U32*>(&engine::ai::Perception_Token_Slot(va)); ++values->Last; }
    }
    auto* context=owner->Context; void* evaluator=context->Evaluator;
    PerceptionContext_VX local; Construct_Perception_Bindings_QF(&local);
    local.Context=context; local.First=values->First; local.Last=values->Last; local.Reserved=0;
    bool success=(Evaluate_Next_Token_OK(evaluator,&local,result)&0xff)!=0;
    if(success) *result=*result/income;
    Destroy_Perception_Bindings_VT(&local);
    return success;
}
REIMPL_REPLACE(0x14065cb60,leaf::Evaluate_Normalized_Income_VX);

void Update_Unit_Shadow_VX(void* self) {
    auto* unit=static_cast<Unit_VX*>(self);
    if(!unit->Model) return;
    I32 mode=leaf::Classify_Model_Shadow_AC(unit->Type);
    if(!unit->ShadowEnabled) mode=0;
    if((unit->Flags&8)==0 && mode!=0) {
        if(mode==1) {
            leaf::Set_Bits_0x31_In_Sub48(unit->Model,0);
            void* scene=static_cast<ModeOwner_VX*>(unit->ModeOwner)->Mode;
            // signature from call site 1403a9065: RCX scene only, EAX mode result.
            if(Slot_VX<I32(*)(void*)>(scene,28)(scene)==1) {
                scene=static_cast<ModeOwner_VX*>(unit->ModeOwner)->Mode;
                if(scene && static_cast<ShadowMode_VX*>(scene)->ShadowParent) {
                    auto* type=unit->Type; U32 position[2]; std::memcpy(position,type->ShadowPosition,8);
                    Attach_Shadow_UT(unit->Model,static_cast<ShadowMode_VX*>(scene)->ShadowParent,position,type->ShadowRadius,type->ShadowMode);
                    Set_Typed_Name_Index_SW(unit->Model,unit->Type->ShadowName.c_str());
                    // Original constants 1408007dc=pi, 1408007d4=2, 1408007f4=360.
                    float radians=((3.1415927410125732f*2.0f)/360.0f)*unit->Angle;
                    Update_Projected_Position_BZ(unit->Model,unit->Position,radians,*engine::simulation::Synchronizer_Field<I32,0x0>(),0);
                    if(!*events::Scheduled_Field<U8,0xbe>() && unit->Shadow!=0xff) {
                        // signature from call site 1403a915b: RCX unit, EDX=19; pointer result.
                        auto* shadow=static_cast<ShadowBehavior_VX*>(Slot_VX<void*(*)(void*,U32)>(unit,2)(unit,0x19));
                        if(shadow && !shadow->Disabled) Set_Flag_Pair(unit->Model,1);
                    }
                }
            }
        } else if(mode==2) {
            leaf::Set_Bits_0x31_In_Sub48(unit->Model,1); Detach_Animated_Resource_NY(unit->Model);
        }
    } else {
        leaf::Set_Bits_0x31_In_Sub48(unit->Model,0); Detach_Animated_Resource_NY(unit->Model);
    }
    U8 flag=Is_Global_At_Least_Limit_SB(unit->Type)?1:0;
    leaf::Set_Flag_0x2_In_Sub48(unit->Model,flag);
    flag=static_cast<U8>(Compare_Global_Threshold_SC(unit->Type));
    leaf::Set_Flag_0x4_In_Sub48(unit->Model,flag);
}
REIMPL_REPLACE(0x1403a8ff0,leaf::Update_Unit_Shadow_VX);
}
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/lua/script/lua_script.hpp"
namespace {
struct ModelFlags_VX { U8 Pad[0x30]; U8 Flags; };
VX_FIELD(ModelFlags_VX, Flags, 0x30);
struct ModelSlot_VX { void* Object; U32 Time; I32 Group; U8 Gap[4]; U32 Index; U8 Tail[0x18]; };
static_assert(sizeof(ModelSlot_VX)==0x30); VX_FIELD(ModelSlot_VX,Object,0); VX_FIELD(ModelSlot_VX,Time,8);
VX_FIELD(ModelSlot_VX,Group,0xc); VX_FIELD(ModelSlot_VX,Index,0x14);
struct Model_VX {
    U8 Pad[0x20]; I32 Visibility[8]; U8 Gap40[8]; ModelFlags_VX* Renderable; U8 Gap50[0x60]; void* Table;
    ModelSlot_VX Slots[3]; U32 LastTime;
};
VX_FIELD(Model_VX, Visibility, 0x20); VX_FIELD(Model_VX, Renderable, 0x48); VX_FIELD(Model_VX, Table, 0xb0);
VX_FIELD(Model_VX, Slots, 0xb8); VX_FIELD(Model_VX, LastTime, 0x148);
struct UnitListNode_VX { U8 Pad[8]; UnitListNode_VX* Next; U8 Gap[8]; void* ObjectInterior; };
VX_FIELD(UnitListNode_VX, Next, 8); VX_FIELD(UnitListNode_VX, ObjectInterior, 0x18);
struct UnitList_VX { U8 Pad[0x48]; UnitListNode_VX* First; U8 Gap50[0x18]; I32 Count; U8 Gap6c[4]; I32 CachedIndex; U8 Gap74[4]; UnitListNode_VX* CachedNode; };
VX_FIELD(UnitList_VX, First, 0x48); VX_FIELD(UnitList_VX, Count, 0x68); VX_FIELD(UnitList_VX, CachedIndex, 0x70); VX_FIELD(UnitList_VX, CachedNode, 0x78);
// 1402aada0 frame's query occupies +30..+e0 (constructor writes through +a7).
struct RingQuery_VX { U8 Prefix[0x20]; I32 Kind; float Position[3]; U8 Gap30[0x2e]; std::uint16_t Mode; U8 Gap60[0x48]; U32 Terrain; U8 Tail[4]; };
VX_FIELD(RingQuery_VX, Kind, 0x20); VX_FIELD(RingQuery_VX, Position, 0x24); VX_FIELD(RingQuery_VX, Mode, 0x5e);
VX_FIELD(RingQuery_VX, Terrain, 0xa8); static_assert(sizeof(RingQuery_VX)==0xb0);
struct Player_VX { U8 Pad[0x68]; void* Faction; };
VX_FIELD(Player_VX, Faction, 0x68);
struct ProductionOwner_VX { U8 Pad[0x30]; I32 Player; };
VX_FIELD(ProductionOwner_VX, Player, 0x30);
struct Dependency_VX { U8 Pad[8]; void* Type; }; static_assert(sizeof(Dependency_VX)==0x10);
VX_FIELD(Dependency_VX, Type, 8);
struct BuildType_VX {
    U8 Pad[0x880]; I32 LocalLimit; I32 GlobalLimit; I32 LocalDependencies; I32 GlobalDependencies;
    U8 Gap890[0x188]; Dependency_VX* Dependencies; I32 DependencyCount; U8 GapA24[0xc]; U32 Category;
};
VX_FIELD(BuildType_VX, LocalLimit, 0x880); VX_FIELD(BuildType_VX, GlobalLimit, 0x884);
VX_FIELD(BuildType_VX, LocalDependencies, 0x888); VX_FIELD(BuildType_VX, GlobalDependencies, 0x88c);
VX_FIELD(BuildType_VX, Dependencies, 0xa18); VX_FIELD(BuildType_VX, DependencyCount, 0xa20); VX_FIELD(BuildType_VX, Category, 0xa30);
struct UnitVector_VX { U8 Pad[8]; Unit_VX** Data; I32 Count; };
VX_FIELD(UnitVector_VX, Data, 8); VX_FIELD(UnitVector_VX, Count, 0x10);
struct Reveal_VX { U8 Pad[0x40]; Unit_VX* Target; U8 Gap48[0x30]; float Radius; };
VX_FIELD(Reveal_VX, Target, 0x40); VX_FIELD(Reveal_VX, Radius, 0x78);
struct RegionRadius_VX { U8 Pad[0x78]; float Radius; };
VX_FIELD(RegionRadius_VX, Radius, 0x78);
struct Contained_VX { U8 Pad[0xc8]; Unit_VX** Data; I32 Count; };
VX_FIELD(Contained_VX, Data, 0xc8); VX_FIELD(Contained_VX, Count, 0xd0);
struct SceneHolder_VX { U8 Pad[0x18]; void* Scene; };
VX_FIELD(SceneHolder_VX, Scene, 0x18);
void* Player_By_Id_VX(I32 id) { return ::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),id); }
// EnumConversionClass<ClashTypeEnum>, RTTI at 140873c00, two hash tables.
struct EnumTable_VX { U8 Flag; U8 Gap[3]; float Load; game_stl::List List; game_stl::Vector<U64> Buckets; U64 Mask; U64 Count; };
static_assert(sizeof(EnumTable_VX)==0x40); VX_FIELD(EnumTable_VX,Flag,0); VX_FIELD(EnumTable_VX,Load,4);
VX_FIELD(EnumTable_VX,List,8); VX_FIELD(EnumTable_VX,Buckets,0x18); VX_FIELD(EnumTable_VX,Mask,0x30); VX_FIELD(EnumTable_VX,Count,0x38);
struct ClashEnum_VX { void* VTable; EnumTable_VX Names; EnumTable_VX Values; U64 Unknown; };
VX_FIELD(ClashEnum_VX, Names, 8); VX_FIELD(ClashEnum_VX, Values, 0x48); VX_FIELD(ClashEnum_VX, Unknown, 0x88); static_assert(sizeof(ClashEnum_VX)==0x90);
}
namespace leaf {
U32 Load_Animated_Model_VX(void* self,void* input) {
    auto* model=static_cast<Model_VX*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    U8 flag=0,high=1,result=1;
    while(reader->Open_Chunk()) {
        U32 id=reader->Cur_Chunk_Id();
        if(id<=2) result=static_cast<U8>(result&static_cast<U8>(Read_Model_Micro_Fields_MT(model->Slots+id,input)));
        else if(id==3) {
            while(reader->Open_Micro_Chunk()) {
                U32 micro=reader->Cur_Micro_Chunk_Id();
                if(micro==0) reader->Read(&flag,1,nullptr);
                else if(micro==1) reader->Read(&high,1,nullptr);
                reader->Close_Micro_Chunk();
            }
        } else if(id==4) {
            I32 index=0;
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==2) reader->Read(model->Visibility+index,4,nullptr);
                reader->Close_Micro_Chunk(); ++index;
            }
        }
        reader->Close_Chunk();
    }
    if(model->Renderable) {
        model->Renderable->Flags=static_cast<U8>(model->Renderable->Flags^((flag^model->Renderable->Flags)&1));
        model->Renderable->Flags=static_cast<U8>((model->Renderable->Flags&0x7f)|(high<<7));
    }
    for(I32 i=0;i<8;++i) {
        if(model->Visibility[i]==1) Set_Visibility_State_VS(self,i,1);
        else if(model->Visibility[i]==2) Set_Visibility_State_VS(self,i,0);
    }
    void* object=nullptr;
    if(model->Slots[0].Group!=-1) {
        object=Slot_Pointer_At_Or_Null(model->Table,model->Slots[0].Group,model->Slots[0].Index);
        leaf::Get_Int_From_Table24(model->Table,model->Slots[0].Group,model->Slots[0].Index);
    }
    void* old=model->Slots[0].Object;
    if(old!=object) {
        // signature from call site 140264ebb: RCX only, RDX is vtable scratch, result ignored.
        if(old) Slot_VX<void(*)(void*)>(old,1)(old);
        model->Slots[0].Object=object;
        // signature from call site 140264ed0: RCX only, RDX is vtable scratch.
        if(object) Slot_VX<void(*)(void*)>(object,0)(object);
    }
    model->Slots[0].Time=0; model->LastTime=0;
    return result;
}
REIMPL_REPLACE(0x140264cd0,leaf::Load_Animated_Model_VX);

void Reposition_Off_Grid_Units_VX(void* self) {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 1402aadb6: RCX mode only, EAX compared with 1.
    if(Slot_VX<I32(*)(void*)>(mode,28)(mode)!=1) return;
    auto* list=static_cast<UnitList_VX*>(self);
    for(I32 i=0;i<list->Count;++i) {
        if(i==list->CachedIndex+1) { ++list->CachedIndex; list->CachedNode=list->CachedNode->Next; }
        else if(i!=list->CachedIndex) {
            list->CachedNode=list->First; list->CachedIndex=0;
            for(I32 j=0;j<i;++j) { list->CachedNode=list->CachedNode->Next; list->CachedIndex=j+1; }
        }
        auto* interior=list->CachedNode->ObjectInterior;
        auto* unit=interior?reinterpret_cast<Unit_VX*>(static_cast<U8*>(interior)-0x18):nullptr;
        if(!unit || unit->Locomotion==0xff || Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),unit,unit->Position,0)) continue;
        // signature from call site 1402aae93: RCX unit, EDX=1; pointer return.
        void* behavior=Slot_VX<void*(*)(void*,U32)>(unit,2)(unit,1);
        if(!behavior) continue;
        // signature from call site 1402aaea5: RCX receiver only, RDX scratch; AL predicate.
        if(Slot_VX<bool(*)(void*)>(behavior,69)(behavior) && unit->Parent) continue;
        float position[3]; std::memcpy(position,unit->Position,12);
        RingQuery_VX query; Init_Record_A8(&query);
        query.Position[0]=position[0]; query.Position[2]=position[2]; query.Position[1]=position[1];
        query.Terrain=unit->Type->TerrainMask; query.Kind=1; query.Mode=1;
        Reset_Movement_Previews_UT(&query);
        void* token=Get_Singleton_Token_TY();
        if(Find_Ring_Position_NR(token,&query,position)) Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(unit),position,0);
        Destroy_Path_Storage_UP(&query);
    }
}
REIMPL_REPLACE(0x1402aada0,leaf::Reposition_Off_Grid_Units_VX);

bool Can_Build_Type_VX(void* self,void* type,void* producer,U8 inclusive) {
    auto* build=static_cast<BuildType_VX*>(type); auto* unit=static_cast<Unit_VX*>(producer);
    if(!build || build->Category-2U>1) return false;
    void* player=Player_By_Id_VX(static_cast<ProductionOwner_VX*>(self)->Player);
    if(!player) return false;
    leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x65,-1);
    if(!unit || !Child_Id_Lookup_Then_Flag_Clear(unit,player,0)) return false;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 1404971eb: RCX mode, EAX mode result.
    I32 mode_id=mode?Slot_VX<I32(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<I32,0x1c>();
    if(mode_id==1) {
        // signature from call site 140497201: RCX producer, EDX=45; pointer result.
        void* behavior=Slot_VX<void*(*)(void*,U32)>(unit,2)(unit,0x45);
        if(behavior && tiny::Dword_Field_Equals<0x3c,0>(behavior)) return false;
    }
    auto faction=[&]() -> void* {auto* p=static_cast<Player_VX*>(Player_By_Id_VX(unit->Owner));return p?p->Faction:nullptr;};
    I32 count=static_cast<I32>(Production_Option_Count_BW(unit->Type,faction()));
    bool found=false;
    for(I32 i=0;i<count;++i) if(Production_Option_At_BW(unit->Type,faction(),i)==type) {found=true;break;}
    if(!found) return false;
    I32 limit=build->LocalDependencies;
    if(limit==0 || (limit>0 && static_cast<I32>(Count_Type_Dependencies_VL(player,type,0))>=limit)) return false;
    limit=build->LocalLimit;
    if(!limit) return false;
    if(limit>0) {
        I32 objects=Count_Type_Objects_VS(player,type,0);
        U32 groups=Count_Player_Groups_OK(player,type,0); I32 total=static_cast<I32>(groups+static_cast<U32>(objects));
        if(inclusive==1?total>limit:total>=limit) return false;
    }
    limit=build->GlobalDependencies;
    if(limit==0 || (limit>0 && static_cast<I32>(Count_Type_Dependencies_VL(player,type,1))>=limit)) return false;
    limit=build->GlobalLimit;
    if(!limit) return false;
    if(limit>0) {
        I32 objects=Count_Type_Objects_VS(player,type,1);
        U32 groups=Count_Player_Groups_OK(player,type,1); I32 total=static_cast<I32>(groups+static_cast<U32>(objects));
        if(inclusive==1?total>limit:total>=limit) return false;
    }
    // COMISS 0,value / JAE rejects unordered too. Sentinel at 140800804 is 1e18f.
    float cost=Modified_Object_Cost_QL(self,type);
    if(!(cost>0.0f) || cost==1e18f) return false;
    cost=Modified_Build_Cost_PL(self,type);
    if(!(cost>0.0f) || cost==1e18f) return false;
    for(I32 i=0;i<build->DependencyCount;++i) if(Count_Type_Objects_VS(player,build->Dependencies[i].Type,1)<=0) return false;
    return true;
}
REIMPL_REPLACE(0x140497140,leaf::Can_Build_Type_VX);

void Reveal_Unit_And_Team_VX(void* self,void* object,void* info) {
    auto* unit=static_cast<Unit_VX*>(object); auto* reveal=static_cast<Reveal_VX*>(info);
    if(!unit || !reveal) return;
    // MAXSS chooses the second operand, including on unordered comparisons.
    auto maxss=[](float a,float b) { return a>b?a:b; };
    reveal->Radius=maxss(unit->Type->Radius,reveal->Radius);
    if(unit->RegionIndex!=0xff) { reveal->Radius=maxss(static_cast<RegionRadius_VX*>(unit->Region)->Radius,reveal->Radius);return; }
    if(unit->Team!=0xff) {
        auto* team=static_cast<UnitVector_VX*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(unit))));
        if(!team) return;
        for(I32 i=0;i<team->Count;++i) if(team->Data[i]) reveal->Radius=maxss(team->Data[i]->Type->Radius,reveal->Radius);
    }
    Unit_VX* target=reveal->Target;
    if(!target) return;
    // COMISS 0,radius / JB treats NaN as the area-query path.
    if(!(unit->Type->Radius<=0.0f)) {
        float position[3]; std::memcpy(position,target->Position,12);
        auto* scene=static_cast<SceneHolder_VX*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
        auto* objects=static_cast<UnitVector_VX*>(Filter_Objects_KX(scene->Scene,3,-1,-1,position,unit->Type->Radius,0x7fffffff,-1));
        for(I32 i=0;i<objects->Count;++i) {
            Unit_VX* candidate=objects->Data[i]; auto* contained=static_cast<Contained_VX*>(candidate->Production);
            // signature from call site 1404312b7: RCX candidate, EDX=3; pointer result.
            void* behavior=Slot_VX<void*(*)(void*,U32)>(candidate,2)(candidate,3);
            if(contained && behavior) {
                Append_Unteamed_Object_CC(behavior,unit);
                void* player=Player_By_Id_VX(unit->Owner); Notify_Owner_Visibility_VR(objects->Data[i],player);
                for(I32 j=0;j<contained->Count;++j) if(contained->Data[j]) {
                    player=Player_By_Id_VX(unit->Owner); Notify_Owner_Visibility_VR(contained->Data[j],player);
                }
            }
        }
    } else {
        // signature from call site 1404311d9: RCX target, EDX=3; pointer result.
        void* behavior=Slot_VX<void*(*)(void*,U32)>(target,2)(target,3);
        Append_Unteamed_Object_CC(behavior,unit);
        void* player=Player_By_Id_VX(unit->Owner); Notify_Owner_Visibility_VR(reveal->Target,player);
    }
    if(unit->Team!=0xff) {
        auto* team=static_cast<UnitVector_VX*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(unit))));
        if(team) for(I32 i=0;i<team->Count;++i) Reveal_Unit_And_Team_VX(self,team->Data[i],info);
    }
}
REIMPL_REPLACE(0x1404310d0,leaf::Reveal_Unit_And_Team_VX);

void* Construct_Clash_Type_Enum_VX() {return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Clash_Type);}
REIMPL_REPLACE(0x140480c30,leaf::Construct_Clash_Type_Enum_VX);

void Preload_Shader_Pattern_VX(const char* pattern) {
    for(std::size_t index=0;index<engine::graphics::Effect_Search_Path_Count();++index) {
        const std::string text=engine::graphics::Effect_Search_Path(index)+pattern;
        auto* manager=The_Archive_Manager();
        WIN32_FIND_DATAA data;
        void* state=Find_First_Archive_File_UL(manager,text.c_str(),&data);
        struct Search_Guard {
            decltype(manager) Manager; void* State;
            ~Search_Guard(){engine_io::Close_Search(Manager,State);}
        } search{manager,state};
        if(state!=INVALID_HANDLE_VALUE) {
            do {Find_Shader_By_Name_VV(data.cFileName);} while(Find_Next_Archive_Or_Disk_File_UO(manager,state,&data));
        }
    }
}
REIMPL_REPLACE(0x14018a880,leaf::Preload_Shader_Pattern_VX);
}
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
namespace {
struct LuaType_VX { U8 Pad[8]; LuaType_VX* Parent; };
VX_FIELD(LuaType_VX, Parent, 8);
struct LuaArguments_VX { U8 Pad[0x10]; void** First; void** Last; };
VX_FIELD(LuaArguments_VX, First, 0x10); VX_FIELD(LuaArguments_VX, Last, 0x18);
struct LuaNumber_VX { U8 Pad[0x10]; double Value; };
VX_FIELD(LuaNumber_VX, Value, 0x10);
struct BaseBlock_VX { U8 Pad[0x30]; void* Planet; U8 Waiting; U8 Gap[3]; I32 Level; };
VX_FIELD(BaseBlock_VX, Planet, 0x30); VX_FIELD(BaseBlock_VX, Waiting, 0x38); VX_FIELD(BaseBlock_VX, Level, 0x3c);
bool Is_Lua_Type_VX(void* object,U64 type) {
    // signature from call sites 14069a75e / 14069a7c4: RCX LuaVar only; full RAX type chain.
    for(auto* info=Slot_VX<LuaType_VX*(*)(void*)>(object,4)(object);info;info=info->Parent) if(engine::lua::Type_Matches(info,type)) return true;
    return false;
}
struct Audio_VX {
    U8 Enabled; U8 Gap01[3]; I32 Pause; U8 Active; U8 Gap09[3]; U32 Last;
    U8 Music[0x58]; U8 Fixed[0x428]; U8 Dynamic[0xab0]; U8 Ambient[0x60];
    float Master; U8 GapFa4[0x10]; float Effects; U8 GapFb8[0x10]; float AmbientVolume;
    U8 GapFcc[0x10]; float MusicVolume; U8 GapFe0[0x10]; void* Driver; void* Listener;
    float Position[3]; float Front[3]; float Up[3];
};
VX_FIELD(Audio_VX, Enabled, 0); VX_FIELD(Audio_VX, Pause, 4); VX_FIELD(Audio_VX, Active, 8); VX_FIELD(Audio_VX, Last, 0xc);
VX_FIELD(Audio_VX, Music, 0x10); VX_FIELD(Audio_VX, Fixed, 0x68); VX_FIELD(Audio_VX, Dynamic, 0x490); VX_FIELD(Audio_VX, Ambient, 0xf40);
VX_FIELD(Audio_VX, Master, 0xfa0); VX_FIELD(Audio_VX, Effects, 0xfb4); VX_FIELD(Audio_VX, AmbientVolume, 0xfc8); VX_FIELD(Audio_VX, MusicVolume, 0xfdc);
VX_FIELD(Audio_VX, Driver, 0xff0); VX_FIELD(Audio_VX, Listener, 0xff8); VX_FIELD(Audio_VX, Position, 0x1000); VX_FIELD(Audio_VX, Front, 0x100c); VX_FIELD(Audio_VX, Up, 0x1018);
struct ListCell_VX { U8 Pad[0x48]; void* Render; };static_assert(sizeof(ListCell_VX)==0x50);VX_FIELD(ListCell_VX, Render, 0x48);
struct RemovableRow_VX { U32 Id; U8 Pad[4]; U8 Render[0x90]; game_stl::Vector<ListCell_VX> Cells; };
VX_FIELD(RemovableRow_VX, Id, 0); VX_FIELD(RemovableRow_VX, Render, 8); VX_FIELD(RemovableRow_VX, Cells, 0x98); static_assert(sizeof(RemovableRow_VX)==0xb0);
struct RowMap_VX { U8 Pad[8]; LuaMapNode_VX* Head; U64 Size; Bucket_VX* Buckets; U8 Gap[0x10]; U64 Mask; };
VX_FIELD(RowMap_VX, Head, 8); VX_FIELD(RowMap_VX, Size, 0x10); VX_FIELD(RowMap_VX, Buckets, 0x18); VX_FIELD(RowMap_VX, Mask, 0x30);
struct RemoveList_VX {
    U8 Pad[0x98]; I32 First; U8 Gap9c[0xc]; RemovableRow_VX** Rows; RemovableRow_VX** Last;
    U8 GapB8[9]; U8 Selected; U8 GapC2[2]; I32 Selection; U8 GapC8[0xd0]; I32 Count; U8 Gap19c[0xc]; RowMap_VX Map;
};
VX_FIELD(RemoveList_VX, First, 0x98); VX_FIELD(RemoveList_VX, Rows, 0xa8); VX_FIELD(RemoveList_VX, Last, 0xb0);
VX_FIELD(RemoveList_VX, Selected, 0xc1); VX_FIELD(RemoveList_VX, Selection, 0xc4); VX_FIELD(RemoveList_VX, Count, 0x198); VX_FIELD(RemoveList_VX, Map, 0x1a8);
}
namespace leaf {
void* Wait_For_Groundbase_VX(void* self,void* script,void* parameters) {
    auto* arguments=static_cast<LuaArguments_VX*>(parameters);
    const auto count=arguments->Last-arguments->First;
    if(count!=2) {Script_Error_VR(script,"WaitForGroundbase : Invalid number of parameters: %d should be 2.",count);return nullptr;}
    void* first=arguments->First[0];void* planet_wrapper=nullptr;
    if(first) {
        // signature from call sites 14069a756/14069a7f3/14069a790: LuaVar slots 0/1, RCX only.
        Slot_VX<void(*)(void*)>(first,0)(first);
        if(Is_Lua_Type_VX(first,0x140a43b18)) { Slot_VX<void(*)(void*)>(first,0)(first);planet_wrapper=first; }
        Slot_VX<void(*)(void*)>(first,1)(first);
    }
    void* result=nullptr;
    if(planet_wrapper && ::engine::lua::Wrapped_Object_Value<Unit_VX*>(planet_wrapper)->Planet!=0xff) {
        void* second=arguments->First[1];
        if(second && Is_Lua_Type_VX(second,0x140a157c0)) {
            const double value=static_cast<LuaNumber_VX*>(second)->Value;
            // JA rejects values outside the range but deliberately accepts unordered values.
            if(value<0.0 || value>5.0) {
                I32 level=_mm_cvttsd_si32(_mm_set_sd(value));
                Script_Error_VR(script,"WaitForGroundBase : Invalid value %d for parameter 2.  Must be between %d and %d.",level,0,5);
            } else {
                auto* block=reimpl::original<BaseBlock_VX*(*)(I32)>(0x14069a680)(0x812);
                I32 level=_mm_cvttsd_si32(_mm_set_sd(static_cast<LuaNumber_VX*>(second)->Value));
                void* planet=::engine::lua::Wrapped_Object_Value<void*>(planet_wrapper);
                block->Planet=planet;block->Level=level;block->Waiting=1;
                result=luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),reinterpret_cast<luascript::LuaVar*>(block));
            }
        } else Script_Error_VR(script,"WaitForGroundbase : Invalid type for parameter 2.  Expected number.");
    } else Script_Error_VR(script,"WaitForGroundbase : Invalid type for parameter 1.  Expected planet game object.");
    // signature from call site 14069a884: RCX wrapper only; slot 1 Release.
    if(planet_wrapper) Slot_VX<void(*)(void*)>(planet_wrapper,1)(planet_wrapper);
    return result;
}
REIMPL_REPLACE(0x14069a6f0,leaf::Wait_For_Groundbase_VX);




void Remove_Listbox_Row_VX(void* self,I32 id,U8 refresh) {
    auto* list=static_cast<RemoveList_VX*>(self);
    I32 count=static_cast<I32>(list->Last-list->Rows);if(count<=0) return;
    I32 index=0;while(list->Rows[index]->Id!=static_cast<U32>(id)) if(++index>=count) return;
    if(list->Selected==1) {
        if(index==list->Selection) list->Selection=-1;
        else if(index<list->Selection) list->Selection=std::max(list->Selection-1,0);
    }
    if(index<list->First) list->First=std::max(list->First-1,0);
    Remove_From_Six_Render_Lists_CE(engine::ui::Primary_UI_Scene<void*>(),list->Rows[index]->Render);
    auto* row=list->Rows[index];
    if(row->Cells.Last-row->Cells.First!=0) {
        U32 cell=0;
        do {
            Remove_From_Six_Render_Lists_CE(engine::ui::Primary_UI_Scene<void*>(),row->Cells.First[cell].Render);
            ++cell;row=list->Rows[index];
        } while(static_cast<U64>(cell)<static_cast<U64>(row->Cells.Last-row->Cells.First));
    }
    void* output;
    Find_Node_By_Dword_Key_JK(&list->Map,&output,&list->Rows[index]->Id);
    auto* node=static_cast<LuaMapNode_VX*>(output);
    if(node!=list->Map.Head) {
        auto& bucket=list->Map.Buckets[Hash_Key_VX(static_cast<U32>(node->Key))&list->Map.Mask];
        if(bucket.Last==node) {
            if(bucket.First==node) {bucket.First=list->Map.Head;bucket.Last=list->Map.Head;}
            else bucket.Last=node->Prev;
        } else if(bucket.First==node) bucket.First=node->Next;
        auto* next=node->Next;--list->Map.Size;
        node->Prev->Next=next;next->Prev=node->Prev;game_stl::Game_Delete(node,0x20);
    }
    row=list->Rows[index];
    if(row) {
        if(row->Cells.First) {
            leaf::Destroy_Owned_Record_Range_RC(row->Cells.First,row->Cells.Last);
            game_stl::Free_Storage(&row->Cells);
        }
        Destroy_Texture_Rectangle_OD(row->Render);game_stl::Game_Delete(row,0xb0);
    }
    std::memmove(list->Rows+index,list->Rows+index+1,static_cast<std::size_t>(list->Last-(list->Rows+index+1))*8);
    --list->Last;count=list->Count;
    if(index<count) {--count;list->Count=count;}
    if(list->First>=count-1) list->First=count-1;
    if(refresh==1) Update_List_Row_Rendering_VD(self);
    Refresh_Listbox_Scrollbar_OU(self);
}
REIMPL_REPLACE(0x1401d0c90,leaf::Remove_Listbox_Row_VX);
}
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
namespace {
struct Camera_VX {
    float Matrix[12]; float Near; float Far; U8 Gap38[0xc]; I32 Mode;
    U8 Gap48[8]; float Left; float Right; float Bottom; float Top;
    U8 Gap60[0x24]; U8 Inverse[0x284];
};
VX_FIELD(Camera_VX, Matrix, 0); VX_FIELD(Camera_VX, Near, 0x30); VX_FIELD(Camera_VX, Far, 0x34); VX_FIELD(Camera_VX, Mode, 0x44);
VX_FIELD(Camera_VX, Left, 0x50); VX_FIELD(Camera_VX, Right, 0x54); VX_FIELD(Camera_VX, Bottom, 0x58); VX_FIELD(Camera_VX, Top, 0x5c); VX_FIELD(Camera_VX, Inverse, 0x84);
static_assert(sizeof(Camera_VX)==0x308);
struct Minimap_VX {
    U64 Resources[12]; float Bounds[4]; float Center[2]; U64 PreviousResources[2]; float PreviousCenter[2]; U64 OtherResources[2];
    float Scale; U32 ScalePadding; U64 State; U32 Mode; U8 GapB4[4]; U64 Reserved[6];
    I32 Width; I32 Height; float Opacity; float Transform[7]; void* Texture; void* Frame; void* Overlay; U64 Value;
    U8 Gap130[8]; float Color[4]; float SecondColor[4]; Camera_VX Camera; U64 TailValues[3]; U8 Gap478[0x3c];
    std::uint16_t Flags; U8 Enabled; U8 Gap4b7; void* Pixels; U8 Dirty;
};
VX_FIELD(Minimap_VX, Resources, 0); VX_FIELD(Minimap_VX, Bounds, 0x60); VX_FIELD(Minimap_VX, Center, 0x70);
VX_FIELD(Minimap_VX, PreviousResources, 0x78); VX_FIELD(Minimap_VX, PreviousCenter, 0x88); VX_FIELD(Minimap_VX, OtherResources, 0x90);
VX_FIELD(Minimap_VX, Scale, 0xa0); VX_FIELD(Minimap_VX, ScalePadding, 0xa4); VX_FIELD(Minimap_VX, State, 0xa8); VX_FIELD(Minimap_VX, Mode, 0xb0); VX_FIELD(Minimap_VX, Reserved, 0xb8);
VX_FIELD(Minimap_VX, Width, 0xe8); VX_FIELD(Minimap_VX, Height, 0xec); VX_FIELD(Minimap_VX, Opacity, 0xf0); VX_FIELD(Minimap_VX, Transform, 0xf4);
VX_FIELD(Minimap_VX, Texture, 0x110); VX_FIELD(Minimap_VX, Frame, 0x118); VX_FIELD(Minimap_VX, Overlay, 0x120); VX_FIELD(Minimap_VX, Value, 0x128);
VX_FIELD(Minimap_VX, Color, 0x138); VX_FIELD(Minimap_VX, SecondColor, 0x148); VX_FIELD(Minimap_VX, Camera, 0x158);
VX_FIELD(Minimap_VX, TailValues, 0x460); VX_FIELD(Minimap_VX, Flags, 0x4b4); VX_FIELD(Minimap_VX, Enabled, 0x4b6); VX_FIELD(Minimap_VX, Pixels, 0x4b8); VX_FIELD(Minimap_VX, Dirty, 0x4c0);

}
namespace leaf {
void* Construct_Minimap_VX(void* self) {
    auto* map=static_cast<Minimap_VX*>(self);
    map->Bounds[2]=1000.0f;for(auto& value:map->Resources)value=0;
    map->Bounds[0]=0;map->Bounds[1]=0;map->Bounds[3]=1000.0f;
    map->Scale=1;map->ScalePadding=0;map->State=0;map->Mode=0;for(auto& value:map->Reserved)value=0;
    map->Width=100;map->Height=100;map->Opacity=0;for(auto& value:map->Transform)value=0;
    map->Frame=nullptr;map->Overlay=nullptr;map->Value=0;
    ::Float4_Set_One(map->Color);
    ::Float4_Set_One(map->SecondColor);
    Construct_Float_Defaults_KJ(&map->Camera);
    for(auto& value:map->TailValues)value=0;map->Flags=0;map->Enabled=0;map->Pixels=nullptr;map->Dirty=0;
    map->PreviousResources[0]=0;map->PreviousResources[1]=0;map->OtherResources[0]=0;map->OtherResources[1]=0;
    const float x=(map->Bounds[0]+map->Bounds[2])*0.5f,y=(map->Bounds[3]+map->Bounds[1])*0.5f;
    map->Center[0]=x;map->PreviousCenter[0]=x;map->Center[1]=y;map->PreviousCenter[1]=y;
    float color[4];auto* converted=engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(color,128,128,250,255);
    std::memcpy(map->Color,converted,16);
    converted=engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(color,98,98,150,255);
    std::memcpy(map->SecondColor,converted,16);
    // signature from call sites 140268579 / 140268592: RCX member only, slot 1 release.
    if(map->Frame) {Slot_VX<void(*)(void*)>(map->Frame,1)(map->Frame);map->Frame=nullptr;}
    if(map->Overlay) {Slot_VX<void(*)(void*)>(map->Overlay,1)(map->Overlay);map->Overlay=nullptr;}
    map->Texture=nullptr;
    for(I32 i=0;i<12;++i) map->Camera.Matrix[i]=(i==0 || i==5 || i==10 || i==11)?1.0f:0.0f;
    Invert_Affine_Matrix_RC(&map->Camera,map->Camera.Inverse);Update_Camera_Frusta_QP(&map->Camera);
    map->Camera.Mode=1;map->Camera.Left=-1;map->Camera.Right=1;map->Camera.Bottom=-1;map->Camera.Top=1;
    Dispatch_Box_Layout_By_Mode(&map->Camera);Update_Camera_Frusta_QP(&map->Camera);
    map->Camera.Near=0.5f;map->Camera.Far=1.5f;Dispatch_Box_Layout_By_Mode(&map->Camera);Update_Camera_Frusta_QP(&map->Camera);
    map->Opacity=1;map->Transform[0]=1;map->Transform[1]=0;map->Transform[2]=1;map->Transform[3]=0;map->Transform[4]=0;map->Transform[5]=1;map->Transform[6]=0;
    if(GetCurrentThreadId()!=*engine::threading::Main_Id_Field<U32>() || !*engine::graphics::Render_Pass_Active_Field<U8>()) {
        map->Bounds[1]=0;map->Bounds[2]=1000;map->Bounds[3]=1000;
        map->Bounds[1]=map->Bounds[1]<1000?map->Bounds[1]:1000;map->Bounds[0]=0;
        map->Bounds[2]=map->Bounds[2]>0?map->Bounds[2]:0;map->Bounds[3]=map->Bounds[3]>0?map->Bounds[3]:0;map->Scale=1;
        if(GetCurrentThreadId()!=*engine::threading::Main_Id_Field<U32>() || !*engine::graphics::Render_Pass_Active_Field<U8>()) Ensure_Minimap_Textures_VU(self,map->Width,map->Height,0);
    }
    Ensure_Minimap_Textures_VU(self,map->Width,map->Height,0);return self;
}
REIMPL_REPLACE(0x140268370,leaf::Construct_Minimap_VX);

void Build_Quantized_Bounds_Tree_VX(void* self,void* triangle_vector,void* vertex_vector) { engine::graphics::Build_Mesh_Collision_Entry(self,triangle_vector,vertex_vector); }
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65cb60(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Normalized_Income_VX(self,context,const_cast<double*>(output)))!=0;}
}
