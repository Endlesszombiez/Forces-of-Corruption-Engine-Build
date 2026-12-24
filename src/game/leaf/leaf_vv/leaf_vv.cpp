#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/modes/waypoint_tracking.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/lazy_colors.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/render_thread.hpp"
#include "game/localization/database.hpp"
// Original names unknown unless stated; layouts follow the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_a/float4_access.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_er/leaf_api_er.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vk/leaf_api_vk.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace {
using U8=std::uint8_t; using U32=std::uint32_t; using I32=std::int32_t;
using U64=std::uint64_t; using I64=std::int64_t; using UP=std::uintptr_t;
// Typed dispatch; each use below documents the original call site.
template<class F> F Slot_VV(void* object, std::size_t slot) {
    return reinterpret_cast<F>((*static_cast<void***>(object))[slot]);
}
// MSVC tree links, shared by the two recursive comparators and tree copy.
struct Tree_VV { Tree_VV* Left; Tree_VV* Parent; Tree_VV* Right; U8 Color; U8 Nil; U8 Padding[6]; };
static_assert(offsetof(Tree_VV,Left)==0); static_assert(offsetof(Tree_VV,Parent)==8);
static_assert(offsetof(Tree_VV,Right)==0x10); static_assert(offsetof(Tree_VV,Color)==0x18); static_assert(offsetof(Tree_VV,Nil)==0x19);
Tree_VV* Next_VV(Tree_VV* node) {
    if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; }
    else { auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) {node=parent;parent=parent->Parent;} node=parent; }
    return node;
}
struct Tree_Record_VV { Tree_VV Links; U64 Values[8]; };
static_assert(offsetof(Tree_Record_VV,Values)==0x20); static_assert(sizeof(Tree_Record_VV)==0x60);
struct Value_VV { void** VTable; U64 Reserved; union { U64 Integer; double Number; U8 Byte; Tree_VV* Head; void** First; }; void** Last; U64 Tail[2]; };
static_assert(offsetof(Value_VV,Integer)==0x10); static_assert(offsetof(Value_VV,Last)==0x18);
struct Value_Node_VV { Tree_VV Links; Value_VV* Key; Value_VV* Value; };
static_assert(offsetof(Value_Node_VV,Key)==0x20); static_assert(offsetof(Value_Node_VV,Value)==0x28);
struct Control_VV { U8 Padding[0x30]; I32 Kind; };
static_assert(offsetof(Control_VV,Kind)==0x30);
struct Render_Settings_VV { U8 Padding[0xe8]; U8 Enabled; U8 Align[3]; U32 Settings[11]; U8 Gap[8]; void* Shadow; U32 ShadowSettings[5]; };
static_assert(offsetof(Render_Settings_VV,Enabled)==0xe8); static_assert(offsetof(Render_Settings_VV,Settings)==0xec);
static_assert(offsetof(Render_Settings_VV,Shadow)==0x120); static_assert(offsetof(Render_Settings_VV,ShadowSettings)==0x128);
struct Name_Owner_VV { U8 Padding[0x28]; game_stl::String Name; };
static_assert(offsetof(Name_Owner_VV,Name)==0x28);
struct Dialog_VV { U8 Padding[0x2b38]; U32 State; U32 Reserved; U32 Mask; U8 Active; U8 Align[3]; void* Selection; void* Reference; U8 Pending; };
static_assert(offsetof(Dialog_VV,State)==0x2b38); static_assert(offsetof(Dialog_VV,Mask)==0x2b40);
static_assert(offsetof(Dialog_VV,Active)==0x2b44); static_assert(offsetof(Dialog_VV,Selection)==0x2b48);
static_assert(offsetof(Dialog_VV,Reference)==0x2b50); static_assert(offsetof(Dialog_VV,Pending)==0x2b58);
struct Shader_Link_VV { void* Previous; Shader_Link_VV* Next; U64 Reserved; U8* Member; };
static_assert(offsetof(Shader_Link_VV,Next)==8); static_assert(offsetof(Shader_Link_VV,Member)==0x18);
// GameObject fields used by 0x1406f9ca0; flags and owner IDs are loaded verbatim.
struct Target_Type_VV { U8 Padding[0x41]; U8 Enabled; };
static_assert(offsetof(Target_Type_VV,Enabled)==0x41);
struct Target_Object_VV { U8 Padding[0x58]; U32 Owner; U8 Gap[0xf0-0x5c]; void* Locomotion; U8 Gap2[0x298-0xf8]; Target_Type_VV* Type; void* Behavior; U8 Gap3[0x3a0-0x2a8]; U8 Flags; U8 Gap4[0x3b4-0x3a1]; U8 Clash; };
static_assert(offsetof(Target_Object_VV,Owner)==0x58); static_assert(offsetof(Target_Object_VV,Locomotion)==0xf0);
static_assert(offsetof(Target_Object_VV,Type)==0x298); static_assert(offsetof(Target_Object_VV,Behavior)==0x2a0);
static_assert(offsetof(Target_Object_VV,Flags)==0x3a0); static_assert(offsetof(Target_Object_VV,Clash)==0x3b4);
}
namespace leaf {
void Copy_Render_Settings_VV(void* destination,const void* source) {
    auto* d=static_cast<Render_Settings_VV*>(destination); auto* s=static_cast<const Render_Settings_VV*>(source);
    d->Enabled=s->Enabled;
    for(unsigned i=0;i<9;++i)d->Settings[i]=s->Settings[i];
    d->Settings[10]=s->Settings[10]; d->Settings[9]=s->Settings[9];
    for(unsigned i=0;i<5;++i)d->ShadowSettings[i]=s->ShadowSettings[i];
    return Set_Shadow_Enabled_UT(destination,s->Shadow!=nullptr);
}
REIMPL_REPLACE(0x14014a930,leaf::Copy_Render_Settings_VV);
// Caller 0x140121a3b ignores RAX; 0x1401cdd60 is void (rule 7).
void Clear_Listbox_Control_VV(void*,void* control,U8 refresh) {
    if(control && static_cast<Control_VV*>(control)->Kind==11) Clear_Listbox_Rows_VK(control,refresh);
}
REIMPL_REPLACE(0x1401c4120,leaf::Clear_Listbox_Control_VV);
void* Copy_Record_Tree_VV(void* tree,void* source,void* parent,U8 flag) {
    auto* head=*static_cast<Tree_VV**>(tree); auto* src=static_cast<Tree_Record_VV*>(source); auto* result=head;
    if(!src->Links.Nil) {
        auto* node=static_cast<Tree_Record_VV*>(game_stl::Game_New(0x60));
        for(unsigned i=0;i<8;i+=2) { U64 a=src->Values[i],b=src->Values[i+1]; node->Values[i]=a;node->Values[i+1]=b; }
        node->Links.Left=head;node->Links.Right=head;node->Links.Color=0;node->Links.Nil=0;node->Links.Parent=static_cast<Tree_VV*>(parent);node->Links.Color=src->Links.Color;
        if(head->Nil)result=&node->Links;
        // Unwind funclet 0x1407e3200: constructed tree cleanup covers the two recursive calls.
        try {
            node->Links.Left=static_cast<Tree_VV*>(Copy_Record_Tree_VV(tree,src->Links.Left,node,flag));
            node->Links.Right=static_cast<Tree_VV*>(Copy_Record_Tree_VV(tree,src->Links.Right,node,flag));
        } catch(...) {
            reimpl::original<void(*)(void*,void*,void*)>(0x14017ad70)(tree,Identity_SE(tree),result);
            throw;
        }
    }
    return result;
}
REIMPL_REPLACE(0x14017aca0,leaf::Copy_Record_Tree_VV);
void* Get_Localized_Name_VV(void* object,void* output) {
    auto* out=static_cast<game_stl::WString*>(output);out->Capacity=7;out->Size=0;out->Pointer=nullptr;
    auto* name=&static_cast<Name_Owner_VV*>(object)->Name;
    // RIP target at 0x1404af09d: 0x1404af0a4 + 0x5ccbb4.
    if(!Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),name,out,1)) {
        game_stl::WString temporary;
        auto* value=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&temporary,reinterpret_cast<const std::string*>(name)));
        if(out!=value) {game_stl::Tidy(out);*out=*value;value->Size=0;value->Capacity=7;value->Buffer[0]=0;}
        if(temporary.Capacity>=8)game_stl::Deallocate_Bytes(temporary.Pointer,temporary.Capacity*2+2);
    }
    return out;
}
REIMPL_REPLACE(0x1404af080,leaf::Get_Localized_Name_VV);
void Close_Corruption_Dialog_VV(void* object) {
    auto* self=static_cast<Dialog_VV*>(object);
    auto get=[](I32 id){return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));};
    void* dialog=get(0x381);
    if(leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(dialog)))return;
    // signature from call site 0x1403ceae2 / 0x1403ceaf1: RCX receiver, DL=1; R8 is vtable scratch.
    Slot_VV<void(*)(void*,U8)>(dialog,16)(dialog,1);
    Slot_VV<void(*)(void*,U8)>(dialog,15)(dialog,1);
    self->Mask=0x3fffff;self->State=0;self->Selection=nullptr;self->Active=0;
    if(void* other=get(0x386)) {
        U64 zero=0;
        // signature from call site 0x1403ceb37: RCX, RDX points to an 8-byte zero, R8D=0; R9 vtable scratch.
        Slot_VV<void(*)(void*,U64*,U32)>(other,21)(other,&zero,0);
    }
    if(self->Reference) {
        // signature from call site 0x1403ceb4d: RCX only, result unused (release slot 1).
        Slot_VV<void(*)(void*)>(self->Reference,1)(self->Reference);self->Reference=nullptr;
    }
    self->Pending=0;
    // RIP string: 0x1403ceb65+0x4997cb; manager 0x1403ceb6c+0x7468ac.
    Post_Generic_Story_Trigger_UR(static_cast<U8*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0,"close_corruption_dialog");
}
REIMPL_REPLACE(0x1403ceab0,leaf::Close_Corruption_Dialog_VV);
bool Is_Action_Target_Eligible_VV(void* self,void* source,void* target) {
    auto* a=static_cast<Target_Object_VV*>(source);auto* b=static_cast<Target_Object_VV*>(target);
    if(!a||!b||(b->Flags&0x40)||!b->Type->Enabled||!Relate_Related_Owner_Pair_Entry(b,a->Owner,0))return false;
    if(!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),b))return false;
    if((a->Clash==1||b->Clash==1)&&!GameObject_Shares_Hero_Clash_OT(a,b))return false;
    if(!Can_Perform_Object_Action_VN(a,0x1f,1,1))return false;
    if(b->Locomotion && ::leaf::Ratio_104_Below_Limit_Entry(b->Locomotion))return false;
    return b->Behavior!=nullptr;
}
REIMPL_REPLACE(0x1406f9ca0,leaf::Is_Action_Target_Eligible_VV);
void Sort_Objects_By_Distance_VV(void** first,void** last,I64 ideal,const float* origin) {
    while(last-first>32) {
        if(ideal<=0) {
            reimpl::original<void(*)(void**,void**,const float*)>(0x140298b70)(first,last,origin);
            if(last-first<2)return;
            do {--last;void* value=*last;*last=*first;
                reimpl::original<void(*)(void**,std::ptrdiff_t,std::ptrdiff_t,void**,const float*)>(0x1402996e0)(first,0,last-first,&value,origin);
            }while(last-first>=2);
            return;
        }
        struct Partition {void** First;void** Last;} partition;
        Partition_Object_Distance_LR(&partition,first,last,origin);
        ideal=(ideal>>1)+(ideal>>2);
        if(partition.First-first < last-partition.Last) {Sort_Objects_By_Distance_VV(first,partition.First,ideal,origin);first=partition.Last;}
        else {Sort_Objects_By_Distance_VV(partition.Last,last,ideal,origin);last=partition.First;}
    }
    reimpl::original<void**(*)(void**,void**,const float*)>(0x1402989b0)(first,last,origin);
}
REIMPL_REPLACE(0x140299c00,leaf::Sort_Objects_By_Distance_VV);

}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_reader.hpp"
namespace {
struct Triple_VV { U32 Data[3]; }; static_assert(sizeof(Triple_VV)==12);
struct Selection_Render_VV { U8 Padding[0x38]; U8 Enabled; }; static_assert(offsetof(Selection_Render_VV,Enabled)==0x38);
struct Position_Pair_VV { U8 Padding[0xa4]; Triple_VV First,Second; };
static_assert(offsetof(Position_Pair_VV,First)==0xa4);static_assert(offsetof(Position_Pair_VV,Second)==0xb0);
struct Model_Object_VV { U8 Padding[0xb0]; Selection_Render_VV* Render; U8 Gap[0x110-0xb8]; Position_Pair_VV* Positions; U8 Gap2[0x2a0-0x118];void* Flags;U8 Gap3[8];Model_Object_VV* Parent; };
static_assert(offsetof(Model_Object_VV,Render)==0xb0);static_assert(offsetof(Model_Object_VV,Positions)==0x110);
static_assert(offsetof(Model_Object_VV,Flags)==0x2a0);static_assert(offsetof(Model_Object_VV,Parent)==0x2b0);
struct Mode_Owner_VV {U8 Padding[0x28];void* Mode;};static_assert(offsetof(Mode_Owner_VV,Mode)==0x28);
struct Entry_Owner_VV {U8 Padding[0x10];void** Entries;I32 Count;U32 Capacity;U8 Active;U8 Gap[15];void* First;void* Last;U8 Gap2[0x598-0x40];U32 Current;U32 Saved;U8 Gap3[0x2138-0x5a0];void* CurrentEntry;U8 Gap4[4];U32 CurrentId;U32 SavedId;};
static_assert(offsetof(Entry_Owner_VV,Entries)==0x10);static_assert(offsetof(Entry_Owner_VV,Count)==0x18);static_assert(offsetof(Entry_Owner_VV,Capacity)==0x1c);static_assert(offsetof(Entry_Owner_VV,Active)==0x20);
static_assert(offsetof(Entry_Owner_VV,First)==0x30);static_assert(offsetof(Entry_Owner_VV,Last)==0x38);static_assert(offsetof(Entry_Owner_VV,Current)==0x598);static_assert(offsetof(Entry_Owner_VV,Saved)==0x59c);
static_assert(offsetof(Entry_Owner_VV,CurrentEntry)==0x2138);static_assert(offsetof(Entry_Owner_VV,CurrentId)==0x2144);static_assert(offsetof(Entry_Owner_VV,SavedId)==0x2148);
void Free_Dynamic_Pointers_VV(void* data,U32 capacity) {
    if(capacity&0x80000000) {
        // GetProcessHeap / HeapFree imports, checked at 0x1402f4a09 / 0x1402f4a17.
        void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<I32(*)(void*,U32,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,data);
    } else game_stl::Game_Delete(data,0); // sized delete ignores size (rule 8).
}
struct Waypoint_VV {I32 Id;U32 Gap;game_stl::Vector<Triple_VV> Triples;game_stl::Vector<void*> First;game_stl::Vector<void*> Second;U32 Count;U8 Active;};
static_assert(offsetof(Waypoint_VV,Id)==0);static_assert(offsetof(Waypoint_VV,Triples)==8);static_assert(offsetof(Waypoint_VV,First)==0x20);static_assert(offsetof(Waypoint_VV,Second)==0x38);static_assert(offsetof(Waypoint_VV,Count)==0x50);static_assert(offsetof(Waypoint_VV,Active)==0x54);
struct Waypoint_Link_VV {Waypoint_Link_VV* Next;U64 Gap[2];Waypoint_VV* Value;};static_assert(offsetof(Waypoint_Link_VV,Next)==0);static_assert(offsetof(Waypoint_Link_VV,Value)==0x18);
struct Waypoint_Owner_VV {U8 Padding[0x10]; foundation::IdentityMap Map;};
struct Waypoint_View_VV {U8 Padding[0x18];Waypoint_Link_VV* Head;U8 Gap[0x50-0x20];game_stl::Vector<void*> Entries;};
static_assert(offsetof(Waypoint_View_VV,Head)==0x18);static_assert(offsetof(Waypoint_View_VV,Entries)==0x50);static_assert(offsetof(Waypoint_Owner_VV,Map)==0x10);
struct Path_Owner_VV {U8 Padding[0x147];U8 Simplify;U8 Gap;U8 Debug;U8 Gap2[0x180-0x14a];U8 Draw;};
static_assert(offsetof(Path_Owner_VV,Simplify)==0x147);static_assert(offsetof(Path_Owner_VV,Debug)==0x149);static_assert(offsetof(Path_Owner_VV,Draw)==0x180);
struct Load_Record_VV {U64 Fields[11];I32 Id;};static_assert(offsetof(Load_Record_VV,Id)==0x58);
struct Load_State_VV {game_stl::Vector<void*> Nodes;void* Tree;U32 Type;U32 Count;U32 Flags;};
static_assert(offsetof(Load_State_VV,Nodes)==0);static_assert(offsetof(Load_State_VV,Tree)==0x18);static_assert(offsetof(Load_State_VV,Type)==0x20);static_assert(offsetof(Load_State_VV,Count)==0x24);static_assert(offsetof(Load_State_VV,Flags)==0x28);
struct Recharge_Value_VV {float Value;U8 Padding[44];};static_assert(sizeof(Recharge_Value_VV)==0x30);
struct Recharge_Node_VV {Tree_VV Links;U64 Key;Recharge_Value_VV* First;Recharge_Value_VV* Last;};
static_assert(offsetof(Recharge_Node_VV,First)==0x28);static_assert(offsetof(Recharge_Node_VV,Last)==0x30);
struct Recharge_Modifiers_VV {U8 Padding[0x120];Tree_VV* Head;U64 Size;float Minimum,Maximum;U8 HasMinimum,HasMaximum;};
static_assert(offsetof(Recharge_Modifiers_VV,Head)==0x120);static_assert(offsetof(Recharge_Modifiers_VV,Minimum)==0x130);static_assert(offsetof(Recharge_Modifiers_VV,Maximum)==0x134);static_assert(offsetof(Recharge_Modifiers_VV,HasMinimum)==0x138);static_assert(offsetof(Recharge_Modifiers_VV,HasMaximum)==0x139);
struct Recharge_Locomotion_VV {U8 Padding[0x138];Recharge_Modifiers_VV* Modifiers;};static_assert(offsetof(Recharge_Locomotion_VV,Modifiers)==0x138);
struct Recharge_State_VV {U8 Padding[0x270];U8 Enabled[77];};static_assert(offsetof(Recharge_State_VV,Enabled)==0x270);
struct Recharge_Object_VV {U8 Padding[0xf0];Recharge_Locomotion_VV* Locomotion;U8 Gap[0x1e8-0xf8];Recharge_State_VV* State;};
static_assert(offsetof(Recharge_Object_VV,Locomotion)==0xf0);static_assert(offsetof(Recharge_Object_VV,State)==0x1e8);
struct Ability_Duration_VV {U8 Padding[0x24];float Duration;};static_assert(offsetof(Ability_Duration_VV,Duration)==0x24);
struct Recharge_Owner_VV {U8 Padding[0x28];Recharge_Object_VV* Object;};static_assert(offsetof(Recharge_Owner_VV,Object)==0x28);
}
namespace leaf {
bool Value_Less_VV(void* first,void* second);
bool Tree_Values_Less_VV(void* begin,void* end,void* other_begin,void* other_end) {
    auto* a=static_cast<Value_Node_VV*>(begin);auto* ae=static_cast<Value_Node_VV*>(end);auto* b=static_cast<Value_Node_VV*>(other_begin);auto* be=static_cast<Value_Node_VV*>(other_end);
    while(a!=ae) {
        if(b==be)return false;
        if(Value_Less_VV(&a->Key,&b->Key)||(!Value_Less_VV(&b->Key,&a->Key)&&Value_Less_VV(&a->Value,&b->Value)))return true;
        if(Value_Less_VV(&b->Key,&a->Key)||(!Value_Less_VV(&a->Key,&b->Key)&&Value_Less_VV(&b->Value,&a->Value)))return false;
        a=reinterpret_cast<Value_Node_VV*>(Next_VV(&a->Links));b=reinterpret_cast<Value_Node_VV*>(Next_VV(&b->Links));
    }
    return b!=be;
}
REIMPL_REPLACE(0x140249550,leaf::Tree_Values_Less_VV);
bool Value_Less_VV(void* first,void* second) {
    auto* a=*static_cast<Value_VV**>(first);auto** bp=static_cast<Value_VV**>(second);auto* b=*bp;
    // signature from call sites 0x140249f2c/35/49/0x14024a0b2/bd: RCX value, EAX type; other integer registers are volatile or vtable scratch.
    auto type=[](Value_VV* v){return Slot_VV<I32(*)(void*)>(v,5)(v);};
    I32 at=type(a);I32 bt=type(b);
    if(at!=bt) {bt=type(*bp);at=type(a);return at<bt;}
    // Image-relative jump table at 0x14024a0d4 decoded: cases 1,2,4,5,6,9, default 3/7/8/10.
    switch(type(a)) {
    case 1:return Tree_Values_Less_VV(a->Head->Left,a->Head,(*bp)->Head->Left,(*bp)->Head); // the original forwards unused uninitialized stack padding; comparator never reads it.
    case 2: {
        auto** i=a->First;auto** ie=a->Last;auto** j=(*bp)->First;auto** je=(*bp)->Last;
        while(i!=ie) {if(j==je)return false;if(Value_Less_VV(i,j))return true;if(Value_Less_VV(j,i))return false;++i;++j;}return j!=je;
    }
    case 4:return a->Number<(*bp)->Number;
    case 5:return a->Byte<(*bp)->Byte;
    case 6:return (String_Less_IY(&a->Integer,&(*bp)->Integer)&0xff)!=0;
    case 9:
        // signature from call site 0x140249fd8: RCX value and RDX other; R8/R9 volatile after type query, forwarded as zero per rule 9.
        return (Slot_VV<UP(*)(void*,void*,UP,UP)>(a,8)(a,*bp,0,0)&0xff)!=0;
    default:return a->Integer<(*bp)->Integer;
    }
}
REIMPL_REPLACE(0x140249f10,leaf::Value_Less_VV);
void Set_Models_Disabled_VV(void* object,void* target,U8 disabled) {
    Detach_Setup_Models_PF(object);
    auto* objects=static_cast<game_stl::Vector<Model_Object_VV*>*>(Get_Key_Vector_UB(object,reinterpret_cast<U64>(target)));
    for(I32 i=0;i<static_cast<I32>(objects->Last-objects->First);++i) {
        auto* model=objects->First[i];if(disabled)Configure_Object_Model_UY(object,model);
        // signature from call sites 0x1403c009f/c3/172: RCX GameObject, EDX interface ID, RAX pointer.
        auto get=[](void* p,U32 id){return Slot_VV<void*(*)(void*,U32)>(p,2)(p,id);};
        if(get(model,2))model->Render->Enabled=disabled^1;
        if(void* behavior=get(model,0x19)) {
            bool positive=Has_Positive_Count_SB(behavior);
            // signature from call sites 0x1403c00e5/f7: RCX only; RDX vtable scratch at e5, result unused.
            if(disabled&&!positive)Slot_VV<void(*)(void*)>(behavior,24)(behavior);
            else if(!disabled&&positive)Slot_VV<void(*)(void*)>(behavior,23)(behavior);
        }
        Set_Flag_Pair(model->Flags,disabled);
    }
    void* mode=static_cast<Mode_Owner_VV*>(object)->Mode;
    // signature from call site 0x1403c013c: RCX mode; EAX integer.
    if(Slot_VV<I32(*)(void*)>(mode,28)(mode)!=2)return;
    auto* parent=static_cast<Model_Object_VV*>(target)->Parent;if(!parent)return;
    void* behavior=Slot_VV<void*(*)(void*,U32)>(parent,2)(parent,0x16);if(!behavior)return;
    auto* position=static_cast<Triple_VV*>(reimpl::original<void*(*)(void*)>(0x140404c00)(behavior));
    Triple_VV copy=*position;parent->Positions->First=copy;parent->Positions->Second=copy;
}
REIMPL_REPLACE(0x1403c0020,leaf::Set_Models_Disabled_VV);
void Clear_Text_Button_Entries_VV(void* object,U8 full) {
    auto* self=static_cast<Entry_Owner_VV*>(object);self->CurrentId=self->SavedId;self->Active=0;
    for(I32 i=0;i<self->Count;++i)if(void* entry=self->Entries[i]) {Destroy_Text_Button_VM(entry);game_stl::Game_Delete(entry,0x7e8);}
    if(self->Entries) {Free_Dynamic_Pointers_VV(self->Entries,self->Capacity);self->Capacity&=0x80000000;self->Entries=nullptr;self->Count=0;}
    self->First=nullptr;self->Last=nullptr;self->CurrentEntry=nullptr;
    if(full) {self->Current=self->Saved;return Clear_UI_Entries_BW(self);}
}
REIMPL_REPLACE(0x1402f4970,leaf::Clear_Text_Button_Entries_VV);
void Clear_Waypoint_Collections_VV(void* object) {engine::modes::tracking::Clear(object);}
REIMPL_REPLACE(0x140537f00,leaf::Clear_Waypoint_Collections_VV);
void Build_Path_Records_VV(void* object,void* input,void* output) {
    auto* self=static_cast<Path_Owner_VV*>(object);auto* points=static_cast<game_stl::Vector<Triple_VV>*>(input);auto* path=static_cast<game_stl::Vector<leaf_h::Record52>*>(output);
    reimpl::original<void(*)(void*)>(0x14054e720)(output);
    if(self->Simplify)Simplify_Clear_Path_NN(object,input);
    U32 i=0;
    if(points->Last-points->First!=0)do {
        Triple_VV zero{};leaf_h::Record52 temporary;
        auto* record=leaf_h::Construct_Record52(&temporary,points->First[i].Data,zero.Data);
        if(path->Last==path->End)Insert_Record52_SZ(path,path->Last,record);
        else {leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(path->Last),reinterpret_cast<leaf_h::ToolTipInfo*>(record));++path->Last;}
        ++i;
    }while(static_cast<U64>(i)<static_cast<U64>(points->Last-points->First));
    if(self->Simplify) {float length=Compute_Path_Length_BU(path);Optimize_Path_Interval_VL(object,path,0.0f,length);}
    if(self->Debug&&self->Draw)Draw_Debug_Path_TS(object,path);
}
REIMPL_REPLACE(0x1405a4560,leaf::Build_Path_Records_VV);
U32 Load_Node_Collections_VV(void* object,void* input) {
    auto* self=static_cast<Load_State_VV*>(object);auto* reader=static_cast<ChunkReaderClass*>(input);
    Clear_Node_Tree_And_Entries_UQ(object);U8 result=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: {
            U8 good=1;
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {case 0:reader->Read(&self->Count,4,nullptr);break;case 1:reader->Read(&self->Flags,4,nullptr);break;case 2:reader->Read(&self->Type,4,nullptr);break;default:good=0;break;}
                reader->Close_Micro_Chunk();
            }result&=good;break;
        }
        case 1: {
            auto* tree=static_cast<U64*>(game_stl::Game_New(0x28));if(tree)for(unsigned i=0;i<5;++i)tree[i]=0;
            self->Tree=tree;result&=static_cast<U8>(Load_Binary_Tree_VN(tree,input));break;
        }
        case 2: {
            U8 good=1;
            while(reader->Open_Chunk()) {
                if(reader->Cur_Chunk_Id()==3) {
                    auto* node=static_cast<Load_Record_VV*>(game_stl::Game_New(0x5c));if(node) {for(auto& v:node->Fields)v=0;node->Id=-1;}
                    good&=static_cast<U8>(Load_Registered_Micros_MZ(node,input));
                    if(good) {if(self->Nodes.Last==self->Nodes.End) {U64 value=reinterpret_cast<U64>(node);Insert_Qword_Vector_TB(&self->Nodes,self->Nodes.Last,&value);}else *self->Nodes.Last++=node;}
                }else good=0;
                reader->Close_Chunk();
            }result&=good;break;
        }
        default:result=0;break;
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1406b4150,leaf::Load_Node_Collections_VV);
void Arm_Modified_Recharge_VV(void* object,I32 ability) {
    auto* self=static_cast<Recharge_Owner_VV*>(object);
    if(static_cast<U32>(ability)-1>=0x4c||!self->Object)return;
    float duration=0;
    if(Has_Unit_Ability_VO(self->Object,ability))duration=static_cast<Ability_Duration_VV*>(Scan_Records_From_Index_Entry(self->Object,ability))->Duration;
    auto* motion=self->Object->Locomotion;
    if(motion&&motion->Modifiers) {
        auto* modifiers=motion->Modifiers;float sum=0;bool first=true;
        // RIP targets 0x14042fbf5+0x42f36b and 0x14042fc0f+0x42b281, checked RTTI: GreaterThan<float> / Plus<float>.
        void* greater=engine::modifiers::Float_Greater_Table();void* plus=engine::modifiers::Float_Plus_Table();
        for(auto* n=modifiers->Head->Left;n!=modifiers->Head;n=Next_VV(n)) {
            auto* node=reinterpret_cast<Recharge_Node_VV*>(n);
            if(node->First!=node->Last) {
                float maximum=node->First->Value;
                for(auto* p=node->First;p!=node->Last;++p) {
                    // GreaterThan<float>, slot 0, implementation 0x14033fa70; preserves unordered comparison.
                    if(Slot_VV<U8(*)(void*,const float*,const float*)>(&greater,0)(&greater,&p->Value,&maximum)==1)maximum=p->Value;
                }
                if(first){first=false;sum=maximum;}else {
                    // Plus<float>, slot 0, implementation 0x14027f1f0.
                    sum=Slot_VV<float(*)(void*,const float*,const float*)>(&plus,0)(&plus,&sum,&maximum);
                }
            }
        }
        if(modifiers->HasMinimum==1&&modifiers->Minimum>sum)sum=modifiers->Minimum;
        if(modifiers->HasMaximum==1&&!(modifiers->Maximum>sum)&&sum!=modifiers->Maximum)sum=modifiers->Maximum;
        duration=duration*(sum+1.0f);
    }
    if(self->Object->State&&duration>0.0f) {self->Object->State->Enabled[ability]=0;Set_Ability_Recharge_Countdown(object,ability,duration);}
}
REIMPL_REPLACE(0x14042fb70,leaf::Arm_Modified_Recharge_VV);
}

#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/gameobject/go_c/go_c.hpp"
namespace {
struct Lua_Tuple_VV {void* Values[4];U8 Flag;U8 Padding[7];};static_assert(sizeof(Lua_Tuple_VV)==0x28);static_assert(offsetof(Lua_Tuple_VV,Values)==0);static_assert(offsetof(Lua_Tuple_VV,Flag)==0x20);
struct Lua_Load_VV {U8 Padding[0x28];U8 Identity[0x18];game_stl::Vector<Lua_Tuple_VV> Tuples;void* Callback;void* Reference;void* Script;};
static_assert(offsetof(Lua_Load_VV,Identity)==0x28);static_assert(offsetof(Lua_Load_VV,Tuples)==0x40);static_assert(offsetof(Lua_Load_VV,Callback)==0x58);static_assert(offsetof(Lua_Load_VV,Reference)==0x60);static_assert(offsetof(Lua_Load_VV,Script)==0x68);
struct Dynamic_Objects_VV {void* VTable;void** Data;I32 Count;U32 Capacity;};static_assert(sizeof(Dynamic_Objects_VV)==0x18);static_assert(offsetof(Dynamic_Objects_VV,Data)==8);static_assert(offsetof(Dynamic_Objects_VV,Count)==0x10);static_assert(offsetof(Dynamic_Objects_VV,Capacity)==0x14);
struct Event_Object_VV {U8 Padding[0x100];U8* Events;U8 Gap[0x336-0x108];U8 ContainedIndex,TransportIndex;};static_assert(offsetof(Event_Object_VV,Events)==0x100);static_assert(offsetof(Event_Object_VV,ContainedIndex)==0x336);static_assert(offsetof(Event_Object_VV,TransportIndex)==0x337);
struct GUI_Placement_VV {U8 Padding[8];I32 Index;U8 Gap[0x31-0xc];U8 Disabled,Fixed;};static_assert(offsetof(GUI_Placement_VV,Index)==8);static_assert(offsetof(GUI_Placement_VV,Disabled)==0x31);static_assert(offsetof(GUI_Placement_VV,Fixed)==0x32);
struct GUI_Object_VV {U8 Padding[0x50];U32 Id;U8 Gap[0x1b0-0x54];GUI_Placement_VV* Placement;U8 Gap2[0x2b0-0x1b8];void* Parent;U8 Gap3[0x3a0-0x2b8];U8 Flags;};
static_assert(offsetof(GUI_Object_VV,Id)==0x50);static_assert(offsetof(GUI_Object_VV,Placement)==0x1b0);static_assert(offsetof(GUI_Object_VV,Parent)==0x2b0);static_assert(offsetof(GUI_Object_VV,Flags)==0x3a0);
struct GUI_Node_VV {Tree_VV Links;U64 Key;GUI_Object_VV* Object;U32 Count;};static_assert(offsetof(GUI_Node_VV,Key)==0x20);static_assert(offsetof(GUI_Node_VV,Object)==0x28);static_assert(offsetof(GUI_Node_VV,Count)==0x30);
struct GUI_Value_VV {GUI_Object_VV* Object;U32 Count;};static_assert(offsetof(GUI_Value_VV,Object)==0);static_assert(offsetof(GUI_Value_VV,Count)==8);
struct Diagnostic_Link_VV {Diagnostic_Link_VV* Next;void* Previous;U32 Key;U32 Padding;void* Value;};static_assert(offsetof(Diagnostic_Link_VV,Next)==0);static_assert(offsetof(Diagnostic_Link_VV,Key)==0x10);static_assert(offsetof(Diagnostic_Link_VV,Value)==0x18);
struct Diagnostic_Value_VV {U8 Padding[0x10];Diagnostic_Link_VV* Head;U64 Count;U8 Gap[0x48-0x20];double Value;I32 Birth;};static_assert(offsetof(Diagnostic_Value_VV,Head)==0x10);static_assert(offsetof(Diagnostic_Value_VV,Count)==0x18);static_assert(offsetof(Diagnostic_Value_VV,Value)==0x48);static_assert(offsetof(Diagnostic_Value_VV,Birth)==0x50);
struct Collision_Info_VV {U8 Padding[0x38];U32 Id;U8 Gap[0x64-0x3c];U32 Birth;float Complexity;};static_assert(offsetof(Collision_Info_VV,Id)==0x38);static_assert(offsetof(Collision_Info_VV,Birth)==0x64);static_assert(offsetof(Collision_Info_VV,Complexity)==0x68);
void Print_Line_VV(const void* line) {leaf::Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),line);}
void Free_String_VV(game_stl::String& s) {if(s.Capacity>=16)game_stl::Deallocate_Bytes(s.Pointer,s.Capacity+1);}
void Print_Heap_Text_VV(UP text) {
    game_stl::String s;s.Pointer=static_cast<char*>(game_stl::Game_New(0x20));s.Size=20;s.Capacity=31;
    std::memcpy(s.Pointer,reimpl::at<const char>(text),20);s.Pointer[20]=0;
    Print_Line_VV(&s);Free_String_VV(s);
}
void Print_Prefixed_Number_VV(UP buffer,UP prefix,U64 prefix_size) {
    game_stl::String source;game_stl::Construct_Empty(&source);std::memcpy(source.Buffer,reimpl::at<const char>(prefix),static_cast<std::size_t>(prefix_size));source.Size=prefix_size;source.Buffer[prefix_size]=0;
    const char* text=reimpl::at<const char>(buffer);U64 length=std::strlen(text);game_stl::String* value=&source;
    if(length<=15-prefix_size) {source.Size+=length;std::memmove(source.Buffer+prefix_size,text,static_cast<std::size_t>(length));source.Buffer[source.Size]=0;}
    else value=static_cast<game_stl::String*>(leaf::Grow_String_Append_SW(&source,length,0,text,length));
    game_stl::String line=*value;value->Size=0;value->Capacity=15;value->Buffer[0]=0;
    Print_Line_VV(&line);game_stl::Tidy(&line);Free_String_VV(source);
}
void Print_Value_Bindings_VV(void* owner,void* input,UP buffer,void(*print)(void*,U32,void*)) {
    auto* value=static_cast<Diagnostic_Value_VV*>(input);
    Print_Heap_Text_VV(0x1408b4100);Print_Heap_Text_VV(0x1408b4118);
    if(!value->Count) {game_stl::String s;game_stl::Construct_Empty(&s);std::memcpy(s.Buffer,"No parameters\000",14);s.Size=13;Print_Line_VV(&s);Free_String_VV(s);}
    else for(auto* node=value->Head->Next;node!=value->Head;node=node->Next)if(node->Value)print(owner,node->Key,node->Value);
    I32 elapsed=static_cast<I32>(*engine::simulation::Synchronizer_Field<U32,0x0>()-static_cast<U32>(value->Birth));
    double age=static_cast<double>(static_cast<float>(elapsed)/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>()));
    leaf::Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(buffer),"%f",age);
    Print_Prefixed_Number_VV(buffer,0x1408b4140,5);
    leaf::Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(buffer),"%f",value->Value);
    Print_Prefixed_Number_VV(buffer,0x1408b4148,7);Print_Heap_Text_VV(0x1408b4100);
}
}
namespace leaf {
U32 Load_Lua_Tuple_State_VV(void* object,void* script,void* input) {
    auto* self=static_cast<Lua_Load_VV*>(object);auto* reader=static_cast<ChunkReaderClass*>(input);I32 index=0,count=0;U8 good=1;
    Resize_Lua_Tuples_TA(&self->Tuples,0);
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 2:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0: {
                    // signature from call site 0x14057ca64: RCX reference only; release slot 1; no result consumed.
                    if(self->Reference) {Slot_VV<void(*)(void*)>(self->Reference,1)(self->Reference);self->Reference=nullptr;}
                    U8 read=reader->Read(&self->Reference,8,nullptr);
                    if(self->Reference)Add_Unique_Reference_Notification_BV(reinterpret_cast<U64>(&self->Reference),0x18,reinterpret_cast<U64>(self->Reference),0,0);
                    good&=read&1;break;
                }
                case 1: {U64 saved=0;good&=static_cast<U8>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,object?reinterpret_cast<U64>(self->Identity):0);break;}
                case 3:reader->Read(&count,4,nullptr);break;
                default:break;
                }
                reader->Close_Micro_Chunk();
            }
            {
                U64 requested=static_cast<U64>(static_cast<I64>(count));U64 size=self->Tuples.Last-self->Tuples.First;
                if(requested<size) {auto* end=self->Tuples.First+requested;Destroy_Lua_Tuples_PE(end,self->Tuples.Last);self->Tuples.Last=end;}
                else if(requested>size) {
                    if(requested>static_cast<U64>(self->Tuples.End-self->Tuples.First))Grow_Lua_Tuples_SK(&self->Tuples,requested);
                    else {auto* end=self->Tuples.Last;for(U64 n=requested-size;n;--n,++end) {for(auto& v:end->Values)v=nullptr;end->Flag=0;}Destroy_Lua_Tuples_PE(end,end);self->Tuples.Last=end;}
                }
            }break;
        case 4:
            while(reader->Open_Chunk()) {
                U32 id=reader->Cur_Chunk_Id();if(id>=5&&id<=8)good&=Load_Lua_Value_VO(input,&self->Tuples.First[index].Values[id-5],script);
                reader->Close_Chunk();
            }++index;break;
        case 9:good&=Load_Lua_Value_VO(input,&self->Callback,script);break;
        default:break;
        }
        reader->Close_Chunk();
    }
    self->Script=script;
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x14056ceb0)),object);
    return good;
}
REIMPL_REPLACE(0x14057c8d0,leaf::Load_Lua_Tuple_State_VV);
bool Dispatch_Contained_Named_Event_VV(void* owner,void* object,void* argument) {
    if(reimpl::original<bool(*)(void*,void*)>(0x140447110)(engine::tutorial::Field<void>(0x0),argument))return false;
    auto* self=static_cast<Event_Object_VV*>(object);
    for(I32 i=0;i<*engine::config::Game_Constants_Field<I32,0x10a8>();++i) {
        auto* name=*engine::config::Game_Constants_Field<game_stl::String*,0x10a0>()+i;
        if(!object||!argument)continue;
        if(self->ContainedIndex!=0xff) {
            Dynamic_Objects_VV objects{};engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);Append_Contained_Objects_CF(object,&objects,0);
            if(objects.Count>1) {engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);if(objects.Data)Free_Dynamic_Pointers_VV(objects.Data,objects.Capacity);continue;}
            for(I32 j=0;j<objects.Count;++j)if(objects.Data[j]&&Dispatch_Child_Event_VO(owner,objects.Data[j],argument,name)==1) {
                engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);if(objects.Data)Free_Dynamic_Pointers_VV(objects.Data,objects.Capacity);return true;
            }
            engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);if(objects.Data) {Free_Dynamic_Pointers_VV(objects.Data,objects.Capacity);objects.Data=nullptr;objects.Count=0;objects.Capacity&=0x80000000;}
        }
        if(self->TransportIndex!=0xff)if(auto* objects=reimpl::original<Dynamic_Objects_VV*(*)(void*)>(0x140397bf0)(object))
            for(I32 j=0;j<objects->Count;++j)if(objects->Data[j]&&Dispatch_Child_Event_VO(owner,objects->Data[j],argument,name)==1)return true;
        if(self->Events && (Dispatch_Named_Event_UP(self->Events+8,name->c_str(),argument,0)&0xff)==1)return true;
    }
    return false;
}
REIMPL_REPLACE(0x1402e6500,leaf::Dispatch_Contained_Named_Event_VV);
void Collect_GUI_Families_VV(void* owner,void* parent,void* input,I32 start,I32 limit,void* tree,I32 origin,void** special) {
    auto* objects=static_cast<Dynamic_Objects_VV*>(input);I32 added=0;
    auto notify=[](GUI_Object_VV* object,I32 index) {
        void* event=game_stl::Game_New(0x50);if(event)event=Construct_SetGuiIndex_Event(event);
        Set_Dword_Pair_RV(event,object->Id,static_cast<U32>(index));Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    };
    for(I32 i=start;i<objects->Count;++i) {
        auto* object=static_cast<GUI_Object_VV*>(objects->Data[i]);
        if((object->Flags&2)||object->Parent!=parent||(object->Placement&&object->Placement->Disabled))continue;
        U64 key=reinterpret_cast<U64>(Tail_To_1403973b0_If_Nonnull(owner,object));I32 index=object->Placement?object->Placement->Index:-1;
        if(special&&index==*engine::config::Game_Constants_Field<I32,0x120b0>()) {
            if(!*special){*special=object;continue;}
            if(*engine::config::Game_Constants_Field<I32,0x120b0>()==-1||(object->Placement&&object->Placement->Fixed))notify(object,-1);
            gameobject::Set_GUI_Index(reinterpret_cast<GameObjectClass*>(object),-1);index=-1;
        }
        auto* head=*static_cast<Tree_VV**>(tree);auto* node=head->Parent;auto* found=head;
        while(!node->Nil) {auto* n=reinterpret_cast<GUI_Node_VV*>(node);if(n->Key<key)node=node->Right;else {found=node;node=node->Left;}}
        if(!found->Nil&&reinterpret_cast<GUI_Node_VV*>(found)->Key<=key&&found!=head) {
            auto* entry=reinterpret_cast<GUI_Node_VV*>(found);++entry->Count;
            if(index!=*engine::config::Game_Constants_Field<I32,0x120b0>()) {
                I32 previous=entry->Object->Placement?entry->Object->Placement->Index:-1;entry->Object=object;
                if(previous==*engine::config::Game_Constants_Field<I32,0x120b0>()||(object->Placement&&object->Placement->Fixed))notify(object,previous);
                gameobject::Set_GUI_Index(reinterpret_cast<GameObjectClass*>(object),previous);
            }
        }else {
            static_cast<GUI_Value_VV*>(Find_Or_Insert_Qword_SV(tree,&key))->Count=1;
            auto* entry=static_cast<GUI_Value_VV*>(Find_Or_Insert_Qword_SV(tree,&key));++added;entry->Object=object;if(added>=limit)return;
        }
    }
    if(origin!=0x3c6)Assign_GUI_Grid_Recursive_VN(owner,tree,input,limit,origin,0);
}
REIMPL_REPLACE(0x1403cac60,leaf::Collect_GUI_Families_VV);
void Print_Collision_Diagnostics_VV(void* object) {
    game_stl::String line;game_stl::Construct_Empty(&line);line.Pointer=nullptr;
    // signature from call sites 0x1405c633b/657c/65b3: RCX collision object; RAX collision info.
    auto get=[object](){return Slot_VV<Collision_Info_VV*(*)(void*)>(object,6)(object);};
    auto* info=get();Format_String_UA(&line,"Collision ID: %d",info->Id);Print_Line_VV(&line);
    game_stl::String temporary;
    // signature from call site 0x1405c6370: RCX object, RDX 0x20-byte result buffer; RAX string pointer.
    auto* text=Slot_VV<game_stl::String*(*)(void*,void*)>(object,5)(object,&temporary);
    U64 length=text->Size;const char* prefix=reimpl::at<const char>(0x1408a6140);
    if(text->Capacity-length<16)text=static_cast<game_stl::String*>(Grow_Insert_String_ST(text,16,0,0,prefix,16));
    else {
        text->Size=length+16;auto* data=text->Capacity>=16?text->Pointer:text->Buffer;
        std::memmove(data+16,data,static_cast<std::size_t>(length+1));std::memmove(data,prefix,16);
        // Third original memmove has zero length when source does not alias the mutable string.
        std::memmove(data+16,prefix+32,0);
    }
    game_stl::String moved=*text;text->Size=0;text->Capacity=15;text->Buffer[0]=0;Free_String_VV(line);line=moved;Free_String_VV(temporary);Print_Line_VV(&line);
    // signature from call site 0x1405c6523: RCX object, RDX 0x20-byte result; RAX string pointer.
    auto* description=Slot_VV<game_stl::String*(*)(void*,void*)>(object,4)(object,&temporary);Print_Line_VV(description);Free_String_VV(temporary);
    info=get();Format_String_UA(&line,"Age: %d",*engine::simulation::Synchronizer_Field<U32,0x0>()-info->Birth);Print_Line_VV(&line);
    info=get();Format_String_UA(&line,"Complexity: %.2f",static_cast<double>(info->Complexity));Print_Line_VV(&line);Free_String_VV(line);
}
REIMPL_REPLACE(0x1405c6300,leaf::Print_Collision_Diagnostics_VV);
void Print_Value_Bindings_A_VV(void* owner,void* value) {Print_Value_Bindings_VV(owner,value,0x140b399c0,Print_Script_Value_C_VN);}
REIMPL_REPLACE(0x14064f560,leaf::Print_Value_Bindings_A_VV);
void Print_Value_Bindings_B_VV(void* owner,void* value) {Print_Value_Bindings_VV(owner,value,0x140b3a8d0,Print_Script_Value_B_VN);}
REIMPL_REPLACE(0x1406d2040,leaf::Print_Value_Bindings_B_VV);
void Print_Value_Bindings_C_VV(void* owner,void* value) {
    Print_Value_Bindings_VV(owner,value,0x140b3b1e8,[](void* o,U32 key,void* v){reimpl::original<void(*)(std::uintptr_t,std::uint32_t,void*)>(0x140734040)(reinterpret_cast<UP>(o),key,v);});
}
REIMPL_REPLACE(0x1407321b0,leaf::Print_Value_Bindings_C_VV);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include <bit>
#include <limits>
namespace {
// GameObjectClass positions and interface-presence bytes, from 0x1402adff0.
struct Formation_Object_VV { U8 Padding[0x78];float Position[3];U8 Gap[0x333-0x84];U8 Formation;U8 Gap2[0x348-0x334];U8 Transport; };
static_assert(offsetof(Formation_Object_VV,Position)==0x78);static_assert(offsetof(Formation_Object_VV,Formation)==0x333);static_assert(offsetof(Formation_Object_VV,Transport)==0x348);
struct Formation_Link_VV {void* Previous;Formation_Link_VV* Next;U64 Reserved;U8* Interior;};
static_assert(offsetof(Formation_Link_VV,Next)==8);static_assert(offsetof(Formation_Link_VV,Interior)==0x18);
struct Formation_List_VV {void* VTable;Formation_Link_VV Head;U8 Gap[8];I32 SpacingCount;};
static_assert(offsetof(Formation_List_VV,Head)==8);static_assert(offsetof(Formation_List_VV,SpacingCount)==0x30);
Formation_Object_VV* Formation_Object_From_Link_VV(Formation_Link_VV* link) {return link->Interior?reinterpret_cast<Formation_Object_VV*>(link->Interior-0x18):nullptr;}
bool Formation_Eligible_VV(Formation_Object_VV* object) {return object->Formation!=0xff||object->Transport!=0xff;}
float Distance_VV(const float* target,const float* position) {
    float x=target[0]-position[0],y=target[1]-position[1],z=target[2]-position[2];
    float distance=foundation::Square_Root((x*x+y*y)+z*z);
    return static_cast<float>(foundation::Absolute(static_cast<double>(distance)));
}
void Grow_Formation_Objects_VV(Dynamic_Objects_VV& v) {
    I32 capacity=static_cast<I32>(v.Capacity<<1)>>1;
    I32 growth=capacity/10;if(growth<10)growth=10;
    U32 requested=static_cast<U32>(capacity)+static_cast<U32>(growth);
    if(!requested) {if(v.Data) {Free_Dynamic_Pointers_VV(v.Data,v.Capacity);v.Data=nullptr;v.Count=0;v.Capacity&=0x80000000;}return;}
    U64 count=static_cast<U64>(static_cast<I64>(static_cast<I32>(requested)));
    U64 bytes=count>std::numeric_limits<U64>::max()/8?std::numeric_limits<U64>::max():count*8;
    bool hadData=v.Data!=nullptr;
    void** data;
    if(v.Capacity&0x80000000) {
        // IAT signatures: GetProcessHeap, HeapAlloc, HeapReAlloc at 0x1402ae704/71a/784.
        void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        if(v.Data)data=static_cast<void**>((*reimpl::at<void*(*)(void*,U32,void*,U64)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,v.Data,count*8));
        else data=static_cast<void**>((*reimpl::at<void*(*)(void*,U32,U64)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,count*8));
    }else {
        data=static_cast<void**>(reimpl::call<void*>(0x140769c9c,bytes));
        if(v.Data) {
            I32 copy=capacity;if(static_cast<I32>(requested)<copy)copy=static_cast<I32>(requested);
            for(I32 i=0;i<copy;++i)data[i]=v.Data[i];
            game_stl::Game_Delete(v.Data,0);
        }
    }
    v.Data=data;v.Capacity=(v.Capacity&0x80000000)|(requested&0x7fffffff);
    if(!hadData)v.Count=0;else if(v.Count>=static_cast<I32>(requested))v.Count=static_cast<I32>(requested);
}
}
namespace leaf {
void Place_Formation_VV(void*,void* input,const float* destination,U8 stop,U8 skipState) {
    auto* list=static_cast<Formation_List_VV*>(input);
    float minX=1.0e18f,minY=1.0e18f,maxX=-1.0e18f,maxY=-1.0e18f;bool any=false;
    for(auto* link=list->Head.Next;link!=&list->Head;link=link->Next) {
        auto* object=Formation_Object_From_Link_VV(link);if(!Formation_Eligible_VV(object))continue;
        any=true;float x=object->Position[0],y=object->Position[1];
        minX=minX<x?minX:x;maxX=maxX>x?maxX:x;maxY=maxY>y?maxY:y;minY=minY<y?minY:y;
    }
    if(!any)return;
    float center[3]={(maxX-minX)/2.0f+minX,(maxY-minY)/2.0f+minY,0};
    float target[3]={destination[0],destination[1],0},euler[3];Direction_To_Euler_BV(euler,center,target);
    float angle=euler[2]-90.0f;if(0.0f>angle)angle+=360.0f;if(angle>70.0f&&290.0f>angle)angle=0;
    float extent=maxX-minX,yExtent=minY-maxY;extent=extent>yExtent?extent:yExtent;
    float range=static_cast<float>(list->SpacingCount)*(20.0f*0.5f),scale=1.0f;if(extent>range)scale=range/extent;
    for(auto* link=list->Head.Next;link!=&list->Head;link=link->Next) {
        auto* object=Formation_Object_From_Link_VV(link);if(!Formation_Eligible_VV(object))continue;
        float x=object->Position[0]-center[0],y=object->Position[1]-center[1];
        if(static_cast<float>(foundation::Absolute(static_cast<double>(x)))>range||static_cast<float>(foundation::Absolute(static_cast<double>(y)))>range){x*=scale;y*=scale;}
        float radians=((3.1415927410125732421875f*2.0f)/360.0f)*angle;
        bool trig=(std::bit_cast<U32>(radians)&0x7f800000)>0x1d000000;
        float sine=trig?foundation::Sine(radians):radians;
        float cosine=trig?foundation::Cosine(radians):1.0f;
        float a=cosine*0.0f-sine,b=cosine*0.0f+sine,c=cosine-sine*0.0f,d=sine*0.0f+cosine;
        float e=cosine*0.0f+sine*0.0f,f=cosine*0.0f-sine*0.0f;
        float position[3]={((a*0.0f+d*0.0f)+0.0f)+(((d*x+a*y)+0.0f)+0.0f)+destination[0],
            ((c*0.0f+b*0.0f)+0.0f)+(((b*x+c*y)+0.0f)+0.0f)+destination[1],
            ((f*0.0f+e*0.0f)+0.0f)+(((e*x+f*y)+0.0f)+0.0f)+destination[2]};
        Move_Object_And_Team_VL(object,position,skipState,stop);
    }
    // RTTI: DynamicVectorClass<GameObjectClass*>; this discarded sorted list still performs allocations and getter calls.
    Dynamic_Objects_VV objects{};engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    for(auto* link=list->Head.Next;link!=&list->Head;link=link->Next) {
        auto* object=Formation_Object_From_Link_VV(link);if(!Formation_Eligible_VV(object))continue;
        float distance=Distance_VV(destination,object->Position);I32 index=0;
        while(index<objects.Count) {
            auto* previous=static_cast<Formation_Object_VV*>(objects.Data[index]);
            const float* desired=reimpl::original<const float*(*)(void*)>(0x140396450)(previous);
            if(Distance_VV(desired,previous->Position)>distance)break;
            ++index;
        }
        bool insert=index<objects.Count;
        if(objects.Count>=(static_cast<I32>(objects.Capacity<<1)>>1))Grow_Formation_Objects_VV(objects);
        if(insert) {if(index<objects.Count)Move_Qword_Range_JK(&objects,index+1,index,static_cast<U32>(objects.Count-index));objects.Data[static_cast<U32>(index)]=object;}
        else objects.Data[objects.Count]=object;
        objects.Count=static_cast<I32>(static_cast<U32>(objects.Count)+1);
    }
    if(objects.Data)Free_Dynamic_Pointers_VV(objects.Data,objects.Capacity);
}
REIMPL_REPLACE(0x1402adff0,leaf::Place_Formation_VV);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/collision/collision_common.hpp"
namespace {
// Layouts read by 0x1403a0c20. Original class names are unknown except GameObjectClass.
struct Color_View_VV {U8 Padding[0x30];float Radius;U8 Gap[0x84-0x34];float Matrix[3][4];};
struct Color_Mode_VV {void** VTable;U8 Padding[0x228-8];float Near,Far;};
struct Color_Type_VV {U8 Padding[0x86];U8 DisableFade;};
struct Color_State_VV {U8 Padding[0x290];float Strength;U8 Gap[0x2a8-0x294];float Color[4];};
struct Color_Multiplier_VV {U8 Padding[8];float Color[4];};
struct Color_Alpha_VV {U8 Padding[0x1c];float Alpha;};
struct Color_Interface_VV {U8 Padding[0x40];float Alpha;};
struct Color_Selection_VV {U8 Padding[0x38];U8 Enabled;};
struct Color_Behavior_VV {U8 Padding[0x2c9];U8 Highlight;};
struct Color_Highlight_VV {U8 Padding[0xc];float Strength,Duration,LastTime;I32 Mode;float Phase,Color[3];I32 Repeats;};
struct Color_Faction_VV {U8 Padding[0x3088];float Color[4];};
struct Color_Player_VV {U8 Padding[0x68];Color_Faction_VV* Faction;};
struct Color_Object_VV {
    void** VTable;U8 Padding[0x58-8];I32 Owner;U8 Gap[0xb0-0x5c];Color_Selection_VV* Selection;Color_Behavior_VV* Behavior;
    U8 Gap2[0xf0-0xc0];void* Locomotion;U8 Gap3[8];Color_State_VV* Tint;
    U8 Gap4[0x1b0-0x108];Color_Highlight_VV* Highlight;U8 Gap5[0x210-0x1b8];Color_Alpha_VV* Alpha;
    U8 Gap6[0x240-0x218];Color_Multiplier_VV* Multiplier;U8 Gap7[0x298-0x248];Color_Type_VV* Type;
    U8 Gap8[0x2b0-0x2a0];Color_Object_VV* Parent;U8 Gap9[0x334-0x2b8];U8 ScaleInterface;
    U8 Gap10[0x348-0x335];U8 Transport;U8 Gap11[0x376-0x349];U8 AlphaInterface;
    U8 Gap12[0x3cc-0x377];U8 FactionTint;U8 Gap13[0x6d0-0x3cd];void* Ability30;U8 Gap14[0x730-0x6d8];void* Ability36;
};
struct Color_Render_VV {void** VTable;U8 Padding[0x20-8];void** BoundsVTable;U8 Gap[0xb8-0x28];void* OwnerReference;U8 Gap2[0x13c-0xc0];float Color[4];};
#define VV_OFFSET(T,F,O) static_assert(offsetof(T,F)==O)
VV_OFFSET(Color_View_VV,Radius,0x30);VV_OFFSET(Color_View_VV,Matrix,0x84);
VV_OFFSET(Color_Mode_VV,VTable,0);VV_OFFSET(Color_Mode_VV,Near,0x228);VV_OFFSET(Color_Mode_VV,Far,0x22c);
VV_OFFSET(Color_Type_VV,DisableFade,0x86);VV_OFFSET(Color_State_VV,Strength,0x290);VV_OFFSET(Color_State_VV,Color,0x2a8);
VV_OFFSET(Color_Multiplier_VV,Color,8);VV_OFFSET(Color_Alpha_VV,Alpha,0x1c);VV_OFFSET(Color_Interface_VV,Alpha,0x40);
VV_OFFSET(Color_Selection_VV,Enabled,0x38);VV_OFFSET(Color_Behavior_VV,Highlight,0x2c9);
VV_OFFSET(Color_Highlight_VV,Strength,0xc);VV_OFFSET(Color_Highlight_VV,Duration,0x10);VV_OFFSET(Color_Highlight_VV,LastTime,0x14);
VV_OFFSET(Color_Highlight_VV,Mode,0x18);VV_OFFSET(Color_Highlight_VV,Phase,0x1c);VV_OFFSET(Color_Highlight_VV,Color,0x20);VV_OFFSET(Color_Highlight_VV,Repeats,0x2c);
VV_OFFSET(Color_Faction_VV,Color,0x3088);VV_OFFSET(Color_Player_VV,Faction,0x68);
VV_OFFSET(Color_Object_VV,VTable,0);VV_OFFSET(Color_Object_VV,Owner,0x58);VV_OFFSET(Color_Object_VV,Selection,0xb0);VV_OFFSET(Color_Object_VV,Behavior,0xb8);
VV_OFFSET(Color_Object_VV,Locomotion,0xf0);VV_OFFSET(Color_Object_VV,Tint,0x100);VV_OFFSET(Color_Object_VV,Highlight,0x1b0);VV_OFFSET(Color_Object_VV,Alpha,0x210);
VV_OFFSET(Color_Object_VV,Multiplier,0x240);VV_OFFSET(Color_Object_VV,Type,0x298);VV_OFFSET(Color_Object_VV,Parent,0x2b0);VV_OFFSET(Color_Object_VV,ScaleInterface,0x334);
VV_OFFSET(Color_Object_VV,Transport,0x348);VV_OFFSET(Color_Object_VV,AlphaInterface,0x376);VV_OFFSET(Color_Object_VV,FactionTint,0x3cc);
VV_OFFSET(Color_Object_VV,Ability30,0x6d0);VV_OFFSET(Color_Object_VV,Ability36,0x730);
VV_OFFSET(Color_Render_VV,VTable,0);VV_OFFSET(Color_Render_VV,BoundsVTable,0x20);VV_OFFSET(Color_Render_VV,OwnerReference,0xb8);VV_OFFSET(Color_Render_VV,Color,0x13c);
#undef VV_OFFSET
float Root_VV(float value) {return foundation::Square_Root(value);}
void Multiply_Color_VV(float* color,const float* multiplier) {for(unsigned i=0;i<4;++i)color[i]*=multiplier[i];}

float Highlight_Time_VV() {U32 ticks=*engine::simulation::Synchronizer_Field<U32,0x0>();float divisor=static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());return static_cast<float>(static_cast<U64>(ticks))/divisor;}
float Clamp_Fade_VV(float value) {if(0.0f>value)return 0.0f;return 1.0f<value?1.0f:value;}
}
namespace leaf {
void Update_Render_Color_VV(void* viewOwner,void* renderObject) {
    auto* render=static_cast<Color_Render_VV*>(renderObject);auto* mode=*engine::modes::Manager_Field<Color_Mode_VV*,0x38>();
    float far=mode->Far,reciprocal=1.0f/(far-mode->Near);Color_Object_VV* object=nullptr;bool fade=false,special=false;
    if(render->OwnerReference) {
        // signature from call site 0x1403a0cc7: RCX owner reference, RDX incoming render object, RAX GameObject pointer.
        object=Slot_VV<Color_Object_VV*(*)(void*,void*)>(render->OwnerReference,10)(render->OwnerReference,render);
        if(object&&object!=*engine::camera::Motion_Field<Color_Object_VV*,0x360>())fade=object->Type->DisableFade==0;
    }
    float color[4]={1,1,1,1};
    // signature from call site 0x1403a0cff: RCX render object, RAX matrix pointer.
    auto* matrix=Slot_VV<const float*( *)(void*)>(render,12)(render);
    float position[3]={matrix[3],matrix[7],matrix[11]};
    auto* view=*static_cast<Color_View_VV**>(viewOwner);
    float transformed[3];for(unsigned i=0;i<3;++i)transformed[i]=((position[1]*view->Matrix[i][1]+position[0]*view->Matrix[i][0])+position[2]*view->Matrix[i][2])+view->Matrix[i][3];
    float depth=std::bit_cast<float>(std::bit_cast<U32>(transformed[2])^0x80000000);
    // signature from call sites 0x1403a0e3a/11e6/130c/14ae/1569/157a: RCX mode, EAX mode ID.
    auto modeId=[mode](){return Slot_VV<I32(*)(void*)>(mode,28)(mode);};
    // signature from call sites 0x1403a11d2/12f8: RCX mode, AL boolean.
    auto useFog=[mode](){return Slot_VV<bool(*)(void*)>(mode,72)(mode);};
    // signature from call sites 0x1403a0f74/0ff7/12d0/1369/150b/1599: RCX object, EDX interface ID, RAX interface.
    auto interfaceOf=[object](I32 id){return Slot_VV<void*(*)(void*,I32)>(object,2)(object,id);};
    if(fade) {
        // signature from call site 0x1403a0dcf: RCX embedded bounds interface at +0x20, RAX six-float box.
        auto* bounds=Slot_VV<const float*(*)(void*)>(&render->BoundsVTable,1)(&render->BoundsVTable);
        float ex=bounds[3],ey=bounds[4],ez=bounds[5];
        float radius=Root_VV((transformed[0]*transformed[0]+transformed[1]*transformed[1])+transformed[2]*transformed[2]);
        radius-=(*static_cast<Color_View_VV**>(viewOwner))->Radius;
        float extent=Root_VV((ex*ex+ey*ey)+ez*ez),factor,half=extent*0.5f;
        if(modeId()==1) {
            if(half>=radius)factor=0;else if(radius>=extent)factor=1;else {float t=(radius-half)/(extent-half);factor=(3.0f-t*2.0f)*(t*t);}
        }else {
            if(0.0f>=radius)factor=0;else if(radius>=half)factor=1;else {float t=(radius-0.0f)/(half-0.0f);factor=(3.0f-t*2.0f)*(t*t);}
            factor=factor*0.9f+0.1f;
        }
        color[3]*=factor;
    }
    if(object) {
        auto hasAbility=[&](I32 id) {
            if(!engine::ability::Flag2a(engine::ability::Table_As<void>(),id)&&object->Transport!=0xff) {
                void* members=interfaceOf(0x16);
                for(I32 i=0;i<collision::Interface_Member_Count(members);++i) {
                    void* member=collision::Interface_Member_At(members,i);if(member&&Has_Unit_Ability_VO(member,id))return true;
                }
                return false;
            }
            return (id==0x30?object->Ability30:object->Ability36)!=nullptr;
        };
        if(hasAbility(0x30)||hasAbility(0x36))if(object->Tint&&object->Tint->Strength>0.01f) {
            float temporary[4];Copy_Float4(temporary,object->Tint->Color);Multiply_Color_VV(color,temporary);
        }
    }
    // Original deliberately requires an object beyond this point, even when the owner reference returned null.
    if(object->FactionTint) {
        auto* owner=static_cast<Color_Player_VV*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));
        if(owner&&owner->Faction) {
            owner=static_cast<Color_Player_VV*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));
            auto* faction=owner?owner->Faction:nullptr;float temporary[4];Copy_Float4(temporary,faction->Color);Multiply_Color_VV(color,temporary);
        }
    }
    if(object->Multiplier)Multiply_Color_VV(color,object->Multiplier->Color);
    if(useFog()&&modeId()==1) {
        special=true;float fog=(1.0f-0.5f)*GameMode_Fog_Fraction_NA(mode,position)+0.5f;for(unsigned i=0;i<3;++i)color[i]*=fog;
        if(fade) {
            // signature from call site 0x1403a1258: RCX render object, RDX 0x18-byte box output; return ignored.
            float box[6];Slot_VV<void(*)(void*,float*)>(render,10)(render,box);
            float extent=Root_VV((box[4]*box[4]+box[3]*box[3])+box[5]*box[5]);depth-=extent;
            if(far!=-1.0f)color[3]*=Clamp_Fade_VV((far-depth)*reciprocal);
        }
        if(auto* alpha=static_cast<Color_Interface_VV*>(interfaceOf(0x19)))color[3]*=alpha->Alpha;
    }else if(useFog()&&modeId()==2) {
        special=true;if(fade&&far!=-1.0f)color[3]*=Clamp_Fade_VV((far-depth)*reciprocal);
        if(auto* alpha=static_cast<Color_Interface_VV*>(interfaceOf(0x19)))color[3]*=alpha->Alpha;
        if(object->Locomotion) {
            float ratio=tiny::Get_Float_Field<0x11c>(object->Locomotion);
            if(ratio>0.01f) {
                float temporary[4];Float4_Set_One(temporary);
                (void)engine::graphics::Lazy_Color_Data(engine::graphics::Lazy_Color::Locomotion);
                engine::graphics::Blend_From_Lazy_Color(temporary,engine::config::Game_Constants_Field<float,0x11828>(),ratio,engine::graphics::Lazy_Color::Locomotion);
                Multiply_Color_VV(color,temporary);
            }
        }
    }else if(modeId()==0&&object->Behavior)special=object->Behavior->Highlight!=0;
    if(object->AlphaInterface!=0xff)color[3]*=reimpl::original<float(*)(void*)>(0x14058cd80)(interfaceOf(0x44));
    auto* alpha=object->Alpha;if(!alpha&&object->Parent)alpha=object->Parent->Alpha;color[3]*=alpha?alpha->Alpha:1.0f;
    if((modeId()==2||modeId()==1)&&object->ScaleInterface!=0xff)leaf_er::Scale_Three_Floats_Entry(interfaceOf(2),color);
    Update_Light_Effect_ND(object,color);
    if(special&&object->Selection&&object->Selection->Enabled&&object->Highlight) {
        auto* highlight=object->Highlight;
        switch(highlight->Mode) {
        case 1:case 2:case 3:
            if(highlight->Duration>0.0f) {
                float duration=highlight->Duration,elapsed=Highlight_Time_VV()-highlight->LastTime,remaining=duration;if(elapsed>0.0f)remaining-=elapsed;
                if(remaining>0.0f) {float multiplier=highlight->Strength*(remaining/duration)+1.0f;for(unsigned i=0;i<3;++i)color[i]*=multiplier;}
                else {
                    I32 repeats=static_cast<I32>(static_cast<U32>(highlight->Repeats)-1);
                    if(repeats<=0) {highlight->Duration=0;if(object->Highlight)object->Highlight->Mode=0;}
                    else {
                        game::Set_Object_GUI_State(reinterpret_cast<GameObjectClass*>(object),highlight->Mode);
                        auto* current=object->Highlight;if(current){current->Repeats=repeats;current=object->Highlight;}
                        float time=Highlight_Time_VV();if(current)current->LastTime=time;
                    }
                }
            }break;
        case 4: {
            float elapsed=Highlight_Time_VV()-highlight->LastTime,phase=highlight->Phase;
            if(elapsed>0.0f) {phase+=elapsed**engine::config::Game_Constants_Field<float,0x1208>();highlight->Phase=phase;}
            float amplitude=*engine::config::Game_Constants_Field<float,0x120c>();
            if((std::bit_cast<U32>(phase)&0x7f800000)>0x1d000000)phase=foundation::Sine(phase);
            highlight=object->Highlight;float factor=phase*amplitude+amplitude;
            float multipliers[3]={highlight->Color[0]*factor+1.0f,highlight->Color[1]*factor+1.0f,highlight->Color[2]*factor+1.0f};
            U32 ticks=*engine::simulation::Synchronizer_Field<U32,0x0>();for(unsigned i=0;i<3;++i)color[i]*=multipliers[i];
            float time=static_cast<float>(static_cast<U64>(ticks))/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());
            if(object->Highlight)object->Highlight->LastTime=time;
            break;
        }
        case 5:case 6: {float multiplier=highlight->Strength+1.0f;for(unsigned i=0;i<3;++i)color[i]*=multiplier;break;}
        case 7:
            if(highlight->Duration>0.0f) {
                float duration=highlight->Duration,elapsed=Highlight_Time_VV()-highlight->LastTime,remaining=duration;if(elapsed>0.0f)remaining-=elapsed;
                if(remaining>0.0f)color[3]*=1.0f-remaining/duration;else highlight->Mode=0;
            }break;
        default:break;
        }
    }
    for(unsigned i=0;i<4;++i)render->Color[i]=color[i];
}
void Update_Render_Color_Callback_VV(void* context,void* render,std::uintptr_t,std::uintptr_t){Update_Render_Color_VV(context,render);}
REIMPL_REPLACE(0x1403a0c20,leaf::Update_Render_Color_VV);
}
