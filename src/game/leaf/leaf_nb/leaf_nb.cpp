#include "game/render/line_sub.hpp"
#include "game/ui/radio.hpp"
#include <cmath>
#include "game/ui/ui_scenes.hpp"
#include "game/render/draw_text.hpp"
#include "game/audio/lifecycle.hpp"
#include "core/hook.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include <emmintrin.h>
#include <cstddef>
#include <cstdint>

namespace {
// Original names unknown. Hash-container fields from the five identical growth bodies.
struct HashGrowth {
    std::uint32_t Unknown; float MaximumLoad;
    void* Head; std::uint64_t Size;
    std::uint8_t Storage[0x20]; std::uint64_t Buckets;
};
static_assert(offsetof(HashGrowth, MaximumLoad)==4);
static_assert(offsetof(HashGrowth, Size)==0x10);
static_assert(offsetof(HashGrowth, Buckets)==0x38);
std::uint64_t Growth_Count(void* self) {
    auto* map=static_cast<HashGrowth*>(self);
    auto count=map->Buckets;
    const auto next=map->Size+1;
    float value;
    if ((next >> 63)==0) value=static_cast<float>(static_cast<std::int64_t>(next));
    else { value=static_cast<float>(static_cast<std::int64_t>((next>>1)|(next&1))); value=value+value; }
    value=std::ceil(value/map->MaximumLoad);
    const float boundary=(0x1p+63f); // 2^63
    std::uint64_t high=0;
    if (value>=boundary) {
        value=value-boundary;
        // COMISS jae is false for unordered operands.
        if (!(value>=boundary)) high=0x8000000000000000ULL;
    }
    const auto converted=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(value)))+high;
    const auto minimum=converted>8 ? converted : 8;
    if (count<minimum) {
        if (count<0x200) count=count*8;
        else count=minimum;
        if (count<minimum) count=minimum;
    }
    return count;
}
// GUIGadgetRadiobuttonClass (RTTI 1408509f8); member spans from constructor calls.
struct RadioButton {
    std::uint8_t Base[0x98]; std::uint8_t Selected; std::uint8_t Pad99[3];
    std::uint32_t Group; std::uint8_t Active; std::uint8_t Pada1[7];
    std::uint8_t Texture[0x90]; std::uint8_t Text[0xc8]; std::uint64_t State[8];
};
static_assert(offsetof(RadioButton,Selected)==0x98);
static_assert(offsetof(RadioButton,Group)==0x9c);
static_assert(offsetof(RadioButton,Active)==0xa0);
static_assert(offsetof(RadioButton,Texture)==0xa8);
static_assert(offsetof(RadioButton,Text)==0x138);
static_assert(offsetof(RadioButton,State)==0x200);
// Composite reset record; child reset addresses establish the four subobject spans.
struct ResetBlock {
    std::uint8_t Enabled; std::uint8_t Pad1[3]; std::uint32_t Index;
    std::uint8_t Ready; std::uint8_t Pad9[3]; std::uint32_t Count;
    std::uint8_t RecordA[0x58]; std::uint8_t SixteenRecords[0x428];
    std::uint8_t RecordBlocks[0xab0]; std::uint8_t RecordB[0x60];
    float Limits[20]; std::uint64_t Pointers[6]; std::uint32_t Flags;
    float ScaleX; float ScaleY;
};
static_assert(offsetof(ResetBlock,Enabled)==0);
static_assert(offsetof(ResetBlock,Index)==4);
static_assert(offsetof(ResetBlock,Ready)==8);
static_assert(offsetof(ResetBlock,Count)==0xc);
static_assert(offsetof(ResetBlock,RecordA)==0x10);
static_assert(offsetof(ResetBlock,SixteenRecords)==0x68);
static_assert(offsetof(ResetBlock,RecordBlocks)==0x490);
static_assert(offsetof(ResetBlock,RecordB)==0xf40);
static_assert(offsetof(ResetBlock,Limits)==0xfa0);
static_assert(offsetof(ResetBlock,Pointers)==0xff0);
static_assert(offsetof(ResetBlock,Flags)==0x1020);
static_assert(offsetof(ResetBlock,ScaleX)==0x1024);
static_assert(offsetof(ResetBlock,ScaleY)==0x1028);
// LineSubClass, all three vtables confirmed by RTTI; fields from 14037e3a0.
struct LineSub {
    void* VTable; std::uint8_t Pad8[8]; void* Secondary; std::uint8_t Pad18[8];
    void* Tertiary; std::uint8_t Pad28[0xec]; std::uint8_t Enabled;
    std::uint8_t Pad115[3]; std::uint32_t Count; std::uint32_t Mode;
    std::uint8_t Active; std::uint8_t Pad121[3]; float Color[4];
    std::uint8_t Pad134[4]; std::uint64_t State[2]; std::uint8_t Pad148[0x800];
    std::uint64_t Buffer; std::uint64_t Vector[3]; std::uint32_t Type;
    std::uint8_t Pad96c[4]; std::uint64_t Links[3]; std::uint8_t Pad988[4]; std::uint32_t Version;
};
static_assert(offsetof(LineSub,VTable)==0x0);
static_assert(offsetof(LineSub,Secondary)==0x10);
static_assert(offsetof(LineSub,Tertiary)==0x20);
static_assert(offsetof(LineSub,Enabled)==0x114);
static_assert(offsetof(LineSub,Count)==0x118);
static_assert(offsetof(LineSub,Mode)==0x11c);
static_assert(offsetof(LineSub,Active)==0x120);
static_assert(offsetof(LineSub,Color)==0x124);
static_assert(offsetof(LineSub,State)==0x138);
static_assert(offsetof(LineSub,Buffer)==0x948);
static_assert(offsetof(LineSub,Vector)==0x950);
static_assert(offsetof(LineSub,Type)==0x968);
static_assert(offsetof(LineSub,Links)==0x970);
static_assert(offsetof(LineSub,Version)==0x98c);
// List node expiry field +14, key record +20, owner list +288 (1404b8330).
struct ExpiringNode { ExpiringNode* Next; ExpiringNode* Prev; std::uint32_t Value; std::uint32_t Expiry; std::uint8_t Pad18[8]; std::uint8_t Key[0x20]; };
struct ExpiringList { ExpiringNode* Head; std::uint64_t Size; };
struct ExpiringOwner { std::uint8_t Pad[0x288]; ExpiringList Values; };
static_assert(offsetof(ExpiringNode,Next)==0);
static_assert(offsetof(ExpiringNode,Prev)==8);
static_assert(offsetof(ExpiringNode,Expiry)==0x14);
static_assert(offsetof(ExpiringNode,Key)==0x20);
static_assert(offsetof(ExpiringList,Head)==0);
static_assert(offsetof(ExpiringList,Size)==8);
static_assert(offsetof(ExpiringOwner,Values)==0x288);
// MSVC red-black tree node links and sentinel flag used by 1404eaa70.
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Color; std::uint8_t Nil; };
static_assert(offsetof(TreeNode,Left)==0);
static_assert(offsetof(TreeNode,Parent)==8);
static_assert(offsetof(TreeNode,Right)==0x10);
static_assert(offsetof(TreeNode,Nil)==0x19);
struct VectorRecord { std::uint8_t Data[0x18]; };
static_assert(sizeof(VectorRecord)==0x18);
struct VectorOwner { game_stl::Vector<VectorRecord>* Values; };
static_assert(offsetof(VectorOwner,Values)==0);
std::uint8_t Expired_Byte_Or_NB(void* self,const std::uint8_t* first,const std::uint8_t* second){return static_cast<std::uint8_t>(leaf::Or_Byte_Values_RV(self,first,second));}
const engine::calculation::ByteOperation Expired_Byte_Or_Table_NB[1]={Expired_Byte_Or_NB};
} // namespace
namespace leaf {
void Grow_String_Nodes_NB(void* self) { Rehash_String_Nodes_KV(self,Growth_Count(self)); }
REIMPL_REPLACE(0x14021b810,leaf::Grow_String_Nodes_NB);
void Grow_String_Table_NB(void* self) { Rehash_String_Table_KU(self,Growth_Count(self)); }
REIMPL_REPLACE(0x140257450,leaf::Grow_String_Table_NB);
void Grow_Pair_Table_NB(void* self) { Rebuild_Pair_Hash_KX(self,Growth_Count(self)); }
REIMPL_REPLACE(0x140258ef0,leaf::Grow_Pair_Table_NB);
void Grow_Integer_Table_NB(void* self) { Rehash_Integer_Table_KU(self,Growth_Count(self)); }
REIMPL_REPLACE(0x140365c90,leaf::Grow_Integer_Table_NB);
void* Construct_Radio_Button_NB(void* self) {return engine::ui::Construct_Radio(self);}
REIMPL_REPLACE(0x1401f1300,leaf::Construct_Radio_Button_NB);
void* Construct_Line_Sub_NB(void* self,std::uint32_t type) {
    auto* p=static_cast<LineSub*>(self);
    Construct_Al_Renderable_LK(self);
    p->Enabled=0; p->Count=0;
    engine::graphics::Install_Line_Sub_Tables(self);
    p->Mode=2; p->Active=0;
    ::Float4_Set_One(p->Color);
    p->State[0]=0; p->State[1]=0;
    for(auto& value:p->Vector) value=0;
    p->Type=type; p->Links[0]=0;
    p->Color[0]=0; p->Color[1]=0; p->Color[2]=0;
    p->Links[1]=0; p->Links[2]=0; p->Buffer=0; p->Version=1; p->Color[3]=1.0f;
    return self;
}
REIMPL_REPLACE(0x14037e3a0,leaf::Construct_Line_Sub_NB);
std::uint32_t Remove_Expired_Records_NB(void* self) {
    auto* list=&static_cast<ExpiringOwner*>(self)->Values;
    const auto expiry=static_cast<std::uint32_t>(Get_Registry_Value10());
    auto* node=list->Head->Next;
    while(node!=list->Head) {
        auto* next=node->Next;
        if(node->Expiry<expiry) {
            node->Prev->Next=next; node->Next->Prev=node->Prev; --list->Size;
            Clear_Object_Key_Record(node->Key);
            game_stl::Game_Delete(node,0x40);
        }
        node=next;
    }
    const auto* operation=Expired_Byte_Or_Table_NB;
    return Calculate_Clamped_Byte_MT(list,&operation);
}
REIMPL_REPLACE(0x1404b8330,leaf::Remove_Expired_Records_NB);
void* Erase_Tree_Node_NB(void* self,void* result,void* value) {
    auto* node=static_cast<TreeNode*>(value);
    auto* next=node->Right;
    if(next->Nil) {
        next=node->Parent;
        while(!next->Nil && node==next->Right) { node=next; next=next->Parent; }
    } else {
        auto* left=next->Left;
        while(!left->Nil) { next=left; left=left->Left; }
    }
    void* removed=Extract_Tree_Node_LH(self,value);
    game_stl::Game_Delete(removed,0x30);
    *static_cast<TreeNode**>(result)=next;
    return result;
}
REIMPL_REPLACE(0x1404eaa70,leaf::Erase_Tree_Node_NB);
void Destroy_Owned_Vector_NB(void* self) {
    auto* vector=static_cast<VectorOwner*>(self)->Values;
    if(!vector) return;
    if(vector->First) {
        Destroy_Lua_Function_Vectors_MT(vector->First,vector->Last);
        game_stl::Free_Storage(vector);
    }
    game_stl::Game_Delete(vector,0x18);
}
REIMPL_REPLACE(0x140688710,leaf::Destroy_Owned_Vector_NB);
} // namespace leaf
