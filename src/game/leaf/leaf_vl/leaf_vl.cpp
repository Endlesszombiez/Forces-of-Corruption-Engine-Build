#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/ui/component_tables.hpp"
#include "game/render/radar_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/path.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/text/font_manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/task_sort.hpp"
#include "game/xml/document.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_api.hpp"
#include <immintrin.h>
#include <cmath>
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
#include <oleauto.h>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include <intrin.h>
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original names unknown. MSVC tree node header and string value, from the two erase loops.
struct StringTreeNode {
    StringTreeNode* Left; void* Parent; StringTreeNode* Right;
    std::uint8_t Color, IsNil; std::uint8_t Pad[6]; game_stl::String Text;
};
static_assert(offsetof(StringTreeNode,Left)==0);
static_assert(offsetof(StringTreeNode,Right)==0x10);
static_assert(offsetof(StringTreeNode,IsNil)==0x19);
static_assert(offsetof(StringTreeNode,Text)==0x20);
template<class Fn> Fn Slot_VL(void* self,std::size_t index) { return (*static_cast<Fn**>(self))[index]; }

// Hierarchical reference-counted node; evidence 1405f608d..1405f6159.
struct ChildNode {
    void* Vtable; void* Unknown08; void* Resource;
    ChildNode** First; ChildNode** Last; void* End; void* Link;
};
static_assert(offsetof(ChildNode,Resource)==0x10);
static_assert(offsetof(ChildNode,First)==0x18);
static_assert(offsetof(ChildNode,Last)==0x20);
static_assert(offsetof(ChildNode,Link)==0x30);

// TextButtonComponentClass, RTTI 140864180, destructor 14034b150.
struct TextButton {
    std::uint8_t Pad0[0x600]; void* Child;
    game_stl::WString Text[3]; std::uint8_t Pad668[8]; void* RasterA;
    std::uint8_t Pad678[0x48]; void* RasterB;
    std::uint8_t Pad6c8[0x48]; void* RasterC;
    std::uint8_t Pad718[0x80]; void* Reference;
    std::uint8_t Pad7a0[8]; void* CachedRaster;
};
static_assert(offsetof(TextButton,Child)==0x600);
static_assert(offsetof(TextButton,Text)==0x608);
static_assert(offsetof(TextButton,RasterA)==0x670);
static_assert(offsetof(TextButton,RasterB)==0x6c0);
static_assert(offsetof(TextButton,RasterC)==0x710);
static_assert(offsetof(TextButton,Reference)==0x798);
static_assert(offsetof(TextButton,CachedRaster)==0x7a8);

// Player count records and type dependency records, from 140281c70.
struct TypeCount { void* Type; std::uint32_t Count; std::uint32_t Pad; };
struct TypeLink { void* Unknown; void* Type; };
static_assert(sizeof(TypeCount)==16);
static_assert(offsetof(TypeCount,Type)==0);
static_assert(offsetof(TypeCount,Count)==8);
static_assert(sizeof(TypeLink)==16);
static_assert(offsetof(TypeLink,Type)==8);
struct PlayerCounts {
    std::uint8_t Pad0[0x4c]; std::int32_t Id;
    std::uint8_t Pad50[0x148]; TypeCount* Counts; std::int32_t Count;
    std::uint8_t Pad1a4[0x1cc]; std::int32_t* Relations;
};
static_assert(offsetof(PlayerCounts,Id)==0x4c);
static_assert(offsetof(PlayerCounts,Counts)==0x198);
static_assert(offsetof(PlayerCounts,Count)==0x1a0);
static_assert(offsetof(PlayerCounts,Relations)==0x370);
struct DependencyType {
    std::uint8_t Pad0[0x938]; TypeLink* FirstLinks; std::int32_t FirstCount;
    std::uint8_t Pad944[0x14]; TypeLink* Links; std::int32_t Count;
    std::uint8_t Pad964[0x14]; TypeLink* LastLinks; std::int32_t LastCount;
};
static_assert(offsetof(DependencyType,FirstLinks)==0x938);
static_assert(offsetof(DependencyType,FirstCount)==0x940);
static_assert(offsetof(DependencyType,Links)==0x958);
static_assert(offsetof(DependencyType,Count)==0x960);
static_assert(offsetof(DependencyType,LastLinks)==0x978);
static_assert(offsetof(DependencyType,LastCount)==0x980);

// Object behavior indices and integer/float hash nodes, from 14069bdc0.
struct AggregateObject {
    std::uint8_t Pad0[0x348]; std::uint8_t TeamIndex;
    std::uint8_t Pad349[0x27]; std::uint8_t ValueIndex;
};
static_assert(offsetof(AggregateObject,TeamIndex)==0x348);
static_assert(offsetof(AggregateObject,ValueIndex)==0x370);
struct ValueNode { ValueNode* Next; ValueNode* Prev; std::int32_t Key; float Value; };
static_assert(offsetof(ValueNode,Next)==0);
static_assert(offsetof(ValueNode,Prev)==8);
static_assert(offsetof(ValueNode,Key)==0x10);
static_assert(offsetof(ValueNode,Value)==0x14);
struct ValueList { void* Pad0; ValueNode* Head; };
static_assert(offsetof(ValueList,Head)==8);
struct HashBucket { ValueNode* First; ValueNode* Last; };
static_assert(sizeof(HashBucket)==16);
static_assert(offsetof(HashBucket,First)==0);
static_assert(offsetof(HashBucket,Last)==8);
struct ValueHash {
    void* Pad0; ValueNode* Head; void* Pad10; HashBucket* Buckets;
    std::uint8_t Pad20[0x10]; std::uint64_t Mask;
};
static_assert(offsetof(ValueHash,Head)==8);
static_assert(offsetof(ValueHash,Buckets)==0x18);
static_assert(offsetof(ValueHash,Mask)==0x30);

// Script value variant: list bounds or string/number payload at +0x10.
struct ScriptValue {
    void* Vtable; void* Pad8;
    union { struct { ScriptValue** First; ScriptValue** Last; } Children; game_stl::String Text; double Number; std::uint32_t Integer; };
};
static_assert(offsetof(ScriptValue,Children)==0x10);
static_assert(offsetof(ScriptValue,Text)==0x10);
static_assert(offsetof(ScriptValue,Number)==0x10);
static_assert(offsetof(ScriptValue,Integer)==0x10);
}
namespace leaf {
void Erase_String_Tree40_VL(std::uintptr_t a,std::uintptr_t b,void* node) {
    auto* n=static_cast<StringTreeNode*>(node);
    while(!n->IsNil) {
        Erase_String_Tree40_VL(a,b,n->Right);
        auto* left=n->Left; game_stl::Tidy(&n->Text); game_stl::Game_Delete(n,0x40); n=left;
    }
}
REIMPL_REPLACE(0x1400e8fe0,leaf::Erase_String_Tree40_VL);
void Erase_String_Tree48_VL(std::uintptr_t a,std::uintptr_t b,void* node) {
    auto* n=static_cast<StringTreeNode*>(node);
    while(!n->IsNil) {
        Erase_String_Tree48_VL(a,b,n->Right);
        auto* left=n->Left; game_stl::Tidy(&n->Text); game_stl::Game_Delete(n,0x48); n=left;
    }
}
REIMPL_REPLACE(0x14006ad60,leaf::Erase_String_Tree48_VL);
void Clear_Child_Tree_VL(void* self) {
    auto* n=static_cast<ChildNode*>(self);
    auto* first=n->First; auto* last=n->Last;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(last-first);++i) {
        Clear_Child_Tree_VL(first[i]);
        auto* child=n->First[i];
        if(child->Resource) {
            // signature from call site 1405f60dd: RCX resource; other registers volatile.
            Slot_VL<void(*)(void*)>(child->Resource,1)(child->Resource); child->Resource=nullptr;
        }
        n->First[i]->Link=nullptr; child=n->First[i];
        // signature from call site 1405f60fb: RCX child only, no result read.
        Slot_VL<void(*)(void*)>(child,9)(child);
        last=n->Last; first=n->First;
    }
    if(last-first!=0) {
        for(auto* it=first;it!=last;++it) if(*it) {
            // signature from call site 1405f614d: RCX child; no result read.
            Slot_VL<void(*)(void*)>(*it,1)(*it);
        }
        n->Last=first;
    }
}
REIMPL_REPLACE(0x1405f6080,leaf::Clear_Child_Tree_VL);
void* Delete_Text_Button_VL(void* self,std::uint32_t flags) {
    auto* s=static_cast<TextButton*>(self);
    engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::TextButton);
    if(s->CachedRaster) Release_Cached_Raster_QJ(engine::text::Font_Manager(),s->CachedRaster);
    s->CachedRaster=nullptr;
    if(s->Child) { Delete_Text_Button_VL(s->Child,1); s->Child=nullptr; }
    if(s->RasterA) { Destroy_Text_Record_OZ(s->RasterA); game_stl::Game_Delete(s->RasterA,0x50); s->RasterA=nullptr; }
    if(s->RasterB) { Destroy_Text_Record_OZ(s->RasterB); game_stl::Game_Delete(s->RasterB,0x50); s->RasterB=nullptr; }
    if(s->RasterC) { Destroy_Text_Record_OZ(s->RasterC); game_stl::Game_Delete(s->RasterC,0x50); s->RasterC=nullptr; }
    // signature from call site 14034b236: RCX reference; no result read.
    if(s->Reference) {Slot_VL<void(*)(void*)>(s->Reference,1)(s->Reference);s->Reference=nullptr;}
    // 1401f9440 is the empty color destructor (no parameters read).



    Tidy_WString_Member_Entry(&s->Text[2]); Tidy_WString_Member_Entry(&s->Text[1]); Tidy_WString_Member_Entry(&s->Text[0]);
    ButtonComponent_Destroy_PS(self);
    if(flags&1) game_stl::Game_Delete(self,0x7e8);
    return self;
}
REIMPL_REPLACE(0x14034b150,leaf::Delete_Text_Button_VL);
std::uint32_t Count_Type_Dependencies_VL(void* self,void* type,std::uint8_t all) {
    auto* s=static_cast<PlayerCounts*>(self); auto* t=static_cast<DependencyType*>(type);
    std::uint32_t total=0;
    if(!all) {
        const auto count=s->Count; auto* record=s->Counts;
        for(std::int64_t i=0;i<count;++i,++record) if(record->Type==type) { total=s->Counts[i].Count; break; }
    } else {
        const auto count=[] {return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);};
        for(std::int32_t i=0;i<count();++i) {
            auto* player=static_cast<PlayerCounts*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
            if(player && s->Relations[player->Id]==0) total+=Count_Type_Dependencies_VL(player,type,0);
        }
    }
    for(std::int32_t i=0;i<t->Count;++i) total+=Count_Type_Dependencies_VL(self,t->Links[i].Type,0);
    if(t->FirstCount>0 && t->FirstLinks[0].Type) total+=Count_Type_Dependencies_VL(self,t->FirstLinks[0].Type,0);
    for(std::int32_t i=0;i<t->LastCount;++i) total+=Count_Type_Dependencies_VL(self,t->LastLinks[i].Type,0);
    return total;
}
REIMPL_REPLACE(0x140281c70,leaf::Count_Type_Dependencies_VL);
void Aggregate_Object_Values_VL(void* self,void* output) {
    if(!self) return;
    auto* s=static_cast<AggregateObject*>(self); auto* map=static_cast<ValueHash*>(output);
    if(s->ValueIndex==0xff) {
        if(s->TeamIndex==0xff) return;
        // signature from call site 14069bf02: RCX object, EDX behavior 0x16, RAX pointer result.
        void* team=Slot_VL<void*(*)(void*,std::uint32_t)>(self,2)(self,0x16);
        if(team) for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
            void* member=collision::Interface_Member_At(team,i);
            if(member) Aggregate_Object_Values_VL(member,output);
        }
        return;
    }
    // signature from call site 14069bdf0: RCX object, EDX behavior 0x3e, RAX pointer result.
    void* values=Slot_VL<void*(*)(void*,std::uint32_t)>(self,2)(self,0x3e);
    if(!values) return;
    auto get=[&] {return static_cast<ValueList*>(Get_Wrapped_List_SE(values));};
    auto* n=get()->Head->Next;
    if(n==get()->Head) return;
    do {
        const auto seed=(static_cast<std::uint32_t>(n->Key)^0xdeadbeefU)&0x7fffffffU;
        const auto raw=static_cast<std::int32_t>((seed%0x1f31dU)*0x41a7U-(seed/0x1f31dU)*0xb14U);
        const auto hash=raw<0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(raw)+0x7fffffffU):raw;
        const auto bucket=static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&map->Mask;
        auto* found=map->Buckets[bucket].Last;
        bool insert=found==map->Head;
        if(!insert) {
            while(found->Key>n->Key) {
                if(found==map->Buckets[bucket].First) { insert=true; break; }
                found=found->Prev;
            }
            if(!insert && (found->Key<n->Key || found==map->Head)) insert=true;
        }
        if(insert) { std::uintptr_t result[2]; Insert_Integer_Pair_NN(output,result,&n->Key); }
        else found->Value=n->Value+found->Value;
        n=n->Next;
    } while(n!=get()->Head);
}
REIMPL_REPLACE(0x14069bdc0,leaf::Aggregate_Object_Values_VL);
}


// The four print instantiations differ only in their global formatting buffer.
// Slot signatures from call sites: 140737038 EAX kind; 14073767c/6c7 RCX lock/unlock;
// 1407370d9 RCX global context, RDX string output, R8D id, RAX string pointer.
// Corresponding calls in the other instantiations have identical register setup.
namespace {
template<class Recurse>
void Print_Script_Value_VL(std::uintptr_t owner,std::uint32_t id,void* input,
                           std::uintptr_t bufferVA,Recurse recurse) {
    auto* value=static_cast<ScriptValue*>(input);
    const auto kind=Slot_VL<std::uint32_t(*)(void*)>(input,5)(input);
    if(kind==2) {
        Slot_VL<void(*)(void*)>(input,0)(input);
        auto* first=value->Children.First;
        std::uint32_t i=0;
        if(value->Children.Last-first!=0) do {
            if(first[i]) recurse(owner,id,first[i]);
            first=value->Children.First; ++i;
        } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(value->Children.Last-first));
        Slot_VL<void(*)(void*)>(input,1)(input);
        return;
    }
    if(kind!=4 && kind!=6 && kind!=10) return;
    game_stl::String text,separator,context,prefix,line;
    if(kind!=6) {
        auto* buffer=reimpl::at<char>(bufferVA);
        if(kind==4) leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",value->Number);
        else leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%d",value->Integer);
        game_stl::Construct_Empty(&text);
        leaf::Assign_String_TA(&text,buffer,std::strlen(buffer));
    }
    game_stl::Construct_Empty(&separator);
    separator.Buffer[0]=':'; separator.Buffer[1]=' '; separator.Buffer[2]=0; separator.Size=2;
    void* provider=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    auto* contextResult=Slot_VL<void*(*)(void*,void*,std::uint32_t)>(provider,5)(provider,&context,id);
    // 140058010 ignores its second argument (the original loads an uninitialized home byte).
    leaf::Concatenate_Moved_Strings_SV(&prefix,0,contextResult,&separator);
    if(kind==6) {
        auto& source=value->Text;
        auto* bytes=source.c_str(); const auto count=source.Size;
        game_stl::String* result=&prefix;
        if(prefix.Capacity-prefix.Size<count) result=static_cast<game_stl::String*>(leaf::Grow_String_Append_SW(&prefix,count,0,bytes,count));
        else {
            auto* out=prefix.Capacity>15 ? prefix.Pointer:prefix.Buffer;
            auto* end=out+prefix.Size; prefix.Size+=count;
            std::memmove(end,bytes,static_cast<std::size_t>(count)); end[count]=0;
        }
        line=*result; game_stl::Construct_Empty(result);
    } else leaf::Concatenate_Moved_Strings_SV(&line,0,&prefix,&text);
    auto* console=engine::ai::Get_Diagnostics_Manager();
    leaf::Append_Console_Line_UT(console,&line);
    game_stl::Tidy(&line);
    game_stl::Tidy(&prefix);
    game_stl::Tidy(&context);
    game_stl::Tidy(&separator);
    if(kind!=6) game_stl::Tidy(&text);
}
}
namespace leaf {
void Print_Script_Value_A_VL(std::uintptr_t owner,std::uint32_t id,void* input) {
    Print_Script_Value_VL(owner,id,input,0x140b3b3c8,Print_Script_Value_A_VL);
}
// REIMPL_REPLACE(0x140737010,leaf::Print_Script_Value_A_VL);  // not registered: skirmish crash (memcpy AV) bisected to these four (round 107); cause not found
void Print_Script_Value_B_VL(std::uintptr_t owner,std::uint32_t id,void* input) {
    Print_Script_Value_VL(owner,id,input,0x140b3b208,Print_Script_Value_B_VL);
}
// REIMPL_REPLACE(0x140734040,leaf::Print_Script_Value_B_VL);  // not registered: skirmish crash (memcpy AV) bisected to these four (round 107); cause not found
void Print_Script_Value_C_VL(std::uintptr_t owner,std::uint32_t id,void* input) {
    Print_Script_Value_VL(owner,id,input,0x140b3a130,Print_Script_Value_C_VL);
}
// REIMPL_REPLACE(0x14066cda0,leaf::Print_Script_Value_C_VL);  // not registered: skirmish crash (memcpy AV) bisected to these four (round 107); cause not found
void Print_Script_Value_D_VL(std::uintptr_t owner,std::uint32_t id,void* input) {
    Print_Script_Value_VL(owner,id,input,0x140b39cb0,Print_Script_Value_D_VL);
}
// REIMPL_REPLACE(0x1406611a0,leaf::Print_Script_Value_D_VL);  // not registered: skirmish crash (memcpy AV) bisected to these four (round 107); cause not found
}

namespace {
// Signature from all ten calls 14050401f..140504213: RCX object only; XMM0 float read.
float Collision_Key_VL(void* p) {return Slot_VL<float(*)(void*)>(p,12)(p);}
}
namespace leaf {
void Sort_Collision_Keys_VL(void** first,void** last,std::int64_t budget,std::uint8_t predicate) {
    while(last-first>32) {
        if(budget<1) {
            const auto count=last-first;
            const auto bottom=(count-1)>>1;
            for(auto top=count/2;top>0;) {
                void* value=first[--top]; auto hole=top;
                while(hole<bottom) {
                    void* left=first[hole*2+1];
                    const float rightKey=Collision_Key_VL(first[hole*2+2]);
                    const float leftKey=Collision_Key_VL(left);
                    const auto child=hole*2+1+(!(leftKey>rightKey) ? 1:0);
                    first[hole]=first[child];hole=child;
                }
                if(hole==bottom && !(count&1)) {first[hole]=first[count-1];hole=count-1;}
                while(top<hole) {
                    auto parent=(hole-1)>>1;
                    const float parentKey=Collision_Key_VL(first[parent]);
                    const float valueKey=Collision_Key_VL(value);
                    if(!(valueKey>parentKey)) break;
                    first[hole]=first[parent];hole=parent;
                }
                first[hole]=value;
            }
            if(count<2) return;
            auto* end=last-1;
            do {
                void* value=*end; *end=*first;
                Adjust_Collision_Heap_PF(first,0,static_cast<std::uint64_t>(end-first),&value); --end;
            } while(end-first+1>=2);
            return;
        }
        void** split[2]; Partition_Collisions_PQ(split,first,last,predicate);
        budget=(budget>>1)+(budget>>2);
        if(split[0]-first<last-split[1]) {Sort_Collision_Keys_VL(first,split[0],budget,predicate);first=split[1];}
        else {Sort_Collision_Keys_VL(split[1],last,budget,predicate);last=split[0];}
    }
    if(first==last) return;
    for(auto* it=first+1;it!=last;++it) {
        void* value=*it; void* initial=*first;
        const float valueKey=Collision_Key_VL(value);
        const float initialKey=Collision_Key_VL(initial);
        if(initialKey>valueKey) {std::memmove(first+1,first,static_cast<std::size_t>(it-first)*8);*first=value;}
        else {
            auto* hole=it; auto* prev=it-1; void* previous=*prev;
            float currentKey=Collision_Key_VL(value);
            float previousKey=Collision_Key_VL(previous);
            while(previousKey>currentKey) {
                *hole=*prev;hole=prev;--prev; previous=*prev;
                currentKey=Collision_Key_VL(value);previousKey=Collision_Key_VL(previous);
            }
            *hole=value;
        }
    }
}
REIMPL_REPLACE(0x140503f10,leaf::Sort_Collision_Keys_VL);
}

namespace {
#pragma pack(push,1)
struct QuantizedNode { std::uint8_t Min[3],Max[3]; std::uint16_t Count,Index; };
#pragma pack(pop)
static_assert(sizeof(QuantizedNode)==10);
static_assert(offsetof(QuantizedNode,Min)==0);
static_assert(offsetof(QuantizedNode,Max)==3);
static_assert(offsetof(QuantizedNode,Count)==6);
static_assert(offsetof(QuantizedNode,Index)==8);
struct BoundsNode {
    std::uint8_t Pad0[8]; std::uint32_t Index;
    float Center[3],Extent[3]; std::uint8_t Pad24[4];
    std::uint32_t* First; std::uint32_t* Last; void* End;
    BoundsNode* Left; BoundsNode* Right;
};
static_assert(offsetof(BoundsNode,Index)==8);
static_assert(offsetof(BoundsNode,Center)==0xc);
static_assert(offsetof(BoundsNode,Extent)==0x18);
static_assert(offsetof(BoundsNode,First)==0x28);
static_assert(offsetof(BoundsNode,Last)==0x30);
static_assert(offsetof(BoundsNode,Left)==0x40);
static_assert(offsetof(BoundsNode,Right)==0x48);
struct BoundsMesh {
    std::uint8_t Pad0[0x18]; QuantizedNode* Nodes;
    std::uint8_t Pad20[0x10]; std::uint16_t* Indices;
    std::uint8_t Pad38[0x10]; std::uint8_t* Vertices; std::uint32_t Stride;
    std::uint8_t Pad54[4]; std::uint16_t (*Triangles)[3];
};
static_assert(offsetof(BoundsMesh,Nodes)==0x18);
static_assert(offsetof(BoundsMesh,Indices)==0x30);
static_assert(offsetof(BoundsMesh,Vertices)==0x48);
static_assert(offsetof(BoundsMesh,Stride)==0x50);
static_assert(offsetof(BoundsMesh,Triangles)==0x58);
struct TriangleQuery { const float* Vertices[3]; float Edge1[3],Edge2[3]; };
static_assert(sizeof(TriangleQuery)==0x30);
static_assert(offsetof(TriangleQuery,Vertices)==0);
static_assert(offsetof(TriangleQuery,Edge1)==0x18);
static_assert(offsetof(TriangleQuery,Edge2)==0x24);
// Original stack reservation 1401a2c4a..1401a2cc4 is 0x28 bytes.
struct BoxResult { std::uint16_t Flags; std::uint16_t Pad; float Fraction; std::uint32_t Unknown; float Normal[3],Point[3]; std::uint32_t Tail; };
static_assert(sizeof(BoxResult)==0x28);
static_assert(offsetof(BoxResult,Flags)==0);
static_assert(offsetof(BoxResult,Fraction)==4);
static_assert(offsetof(BoxResult,Unknown)==8);
static_assert(offsetof(BoxResult,Normal)==0xc);
static_assert(offsetof(BoxResult,Point)==0x18);
struct RayQuery { void* Hit; std::uint8_t Pad8[0x10]; float Ray[9]; };
static_assert(offsetof(RayQuery,Hit)==0);
static_assert(offsetof(RayQuery,Ray)==0x18);
std::int32_t Truncate_VL(float x) {return _mm_cvttss_si32(_mm_set_ss(x));}
std::uint8_t Quantize_VL(float x,bool ceiling) {
    const auto integer=Truncate_VL(x);
    if(integer!=INT32_MIN && static_cast<float>(integer)!=x) {
        const auto sign=std::signbit(x)?1:0;
        x=static_cast<float>(ceiling ? integer+(sign^1):integer-sign);
    }
    if(!(x>=0.0f)) x=0;
    else if(x>=255.0f) x=255.0f; // 1408054e8: 255.
    return static_cast<std::uint8_t>(Truncate_VL(x));
}
struct SphereNode { SphereNode* Next; SphereNode* Prev; float Position[3]; std::uint32_t Pad; };
static_assert(sizeof(SphereNode)==0x20);
static_assert(offsetof(SphereNode,Next)==0);
static_assert(offsetof(SphereNode,Prev)==8);
static_assert(offsetof(SphereNode,Position)==0x10);
struct SphereList { SphereNode* First; SphereNode* Last; std::uint32_t Count; };
static_assert(offsetof(SphereList,Last)==8);
static_assert(offsetof(SphereList,Count)==0x10);
struct SphereIterator { void* Owner; SphereNode* Node; };
static_assert(offsetof(SphereIterator,Owner)==0);
static_assert(offsetof(SphereIterator,Node)==8);
struct PathOptimizer { std::uint8_t Pad0[0x13c]; float Multiplier; std::uint8_t Pad140[8]; std::uint8_t Threat; };
static_assert(offsetof(PathOptimizer,Multiplier)==0x13c);
static_assert(offsetof(PathOptimizer,Threat)==0x148);
}
namespace leaf {
void Quantize_Bounds_Tree_VL(void* self,const float* minimum,const float* maximum,void* output,void* indices) {
    auto* n=static_cast<BoundsNode*>(self);
    auto* records=static_cast<game_stl::Vector<QuantizedNode>*>(output);
    auto* words=static_cast<game_stl::Vector<std::uint16_t>*>(indices);
    auto* record=&records->First[n->Index];
    std::uint8_t low[3],high[3];
    for(int i=0;i<3;++i) {
        low[i]=Quantize_VL((((n->Center[i]-n->Extent[i])-minimum[i])*255.0f)/(maximum[i]-minimum[i]),false);
        record->Min[i]=low[i];
    }
    for(int i=0;i<3;++i) {
        high[i]=Quantize_VL((((n->Extent[i]+n->Center[i])-minimum[i])*255.0f)/(maximum[i]-minimum[i]),true);
        record->Max[i]=high[i];
    }
    if(!n->Left) {
        record->Count=static_cast<std::uint16_t>((static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(n->Last))-static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(n->First)))>>2);
        record->Index=static_cast<std::uint16_t>((static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(words->Last))-static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(words->First)))>>1);
        std::uint32_t i=0;
        if(n->Last-n->First!=0) do {
            auto word=static_cast<std::uint16_t>(n->First[i]);
            if(words->Last==words->End) Insert_Word_Reallocate_TD(words,words->Last,&word);
            else {*words->Last=word;++words->Last;}
            ++i;
        } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(n->Last-n->First));
    } else {
        record->Count=0;record->Index=static_cast<std::uint16_t>(n->Left->Index);
        float lower[3],upper[3];
        for(int i=0;i<3;++i) {
            const float origin=minimum[i],span=maximum[i]-origin;
            lower[i]=static_cast<float>(low[i])*0.003921568859368563f*span+origin; // 14081ab88.
            upper[i]=static_cast<float>(high[i])*0.003921568859368563f*span+origin;
        }
        Quantize_Bounds_Tree_VL(n->Left,lower,upper,output,indices);
        Quantize_Bounds_Tree_VL(n->Right,lower,upper,output,indices);
    }
}
REIMPL_REPLACE(0x1401a41b0,leaf::Quantize_Bounds_Tree_VL);
std::uint8_t Intersect_Quantized_Tree_VL(void* self,void* entry,const float* minimum,const float* maximum,void* query) {
    auto* mesh=static_cast<BoundsMesh*>(self);auto* node=static_cast<QuantizedNode*>(entry); auto* ray=static_cast<RayQuery*>(query);
    float lower[3],upper[3],box[6];
    for(int i=0;i<3;++i) {
        lower[i]=static_cast<float>(node->Min[i])*0.003921568859368563f*(maximum[i]-minimum[i])+minimum[i];
        upper[i]=static_cast<float>(node->Max[i])*0.003921568859368563f*(maximum[i]-minimum[i])+minimum[i];
        box[i]=(upper[i]+lower[i])*0.5f;box[i+3]=std::fabs(upper[i]-lower[i])*0.5f;
    }
    BoxResult result{};result.Flags=1;result.Fraction=1;result.Normal[2]=1;
    if(!Intersect_Ray_Box_BY(ray->Ray,box,&result)) return 0;
    if(node->Count==0) {
        auto* left=mesh->Nodes+node->Index;
        auto* right=mesh->Nodes+static_cast<std::uint16_t>(node->Index+1);
        auto prefetch=[&](QuantizedNode* child) {
            if(child->Count==0) {
                Prefetch_If_Enabled_RW(mesh->Nodes+child->Index);
                Prefetch_If_Enabled_RW(mesh->Nodes+static_cast<std::uint16_t>(child->Index+1));
            }
        };
        prefetch(left);
        const auto a=Intersect_Quantized_Tree_VL(self,left,lower,upper,query);
        prefetch(right);
        const auto b=Intersect_Quantized_Tree_VL(self,right,lower,upper,query);
        return a|b;
    }
    std::uint8_t hit=0;std::uint32_t i=0;
    do {
        const auto index=mesh->Indices[static_cast<std::uint32_t>(node->Index)+i];
        const float* vertices[3];
        for(int j=0;j<3;++j) {
            const auto offset=static_cast<std::int32_t>(static_cast<std::uint32_t>(mesh->Triangles[index][j])*mesh->Stride);
            vertices[j]=reinterpret_cast<const float*>(mesh->Vertices+offset);
            Prefetch_If_Enabled_RW(vertices[j]);
        }
        TriangleQuery triangle;
        for(int j=0;j<3;++j) {
            triangle.Vertices[j]=vertices[j];
            triangle.Edge1[j]=vertices[1][j]-vertices[0][j];triangle.Edge2[j]=vertices[2][j]-vertices[0][j];
        }
        hit|=static_cast<std::uint8_t>(Ray_Triangle_Hit_Test_Entry(ray->Ray,&triangle,ray->Hit));
        ++i;
    } while(i<node->Count);
    return hit;
}
REIMPL_REPLACE(0x1401a2ab0,leaf::Intersect_Quantized_Tree_VL);
void Subdivide_Sphere_Edge_VL(const float* a,const float* b,const float* extra,void* list,void* iterator,float scale,float threshold) {
    const float angle=reimpl::original<float(*)(float)>(0x1407823c8)((a[0]*b[0]+b[1]*a[1])+b[2]*a[2]);
    if(threshold>=angle*scale) return; // unordered continues as in COMISS/JAE.
    float middle[3]={(a[0]+b[0])*0.5f,(b[1]+a[1])*0.5f,(b[2]+a[2])*0.5f};
    Normalize_Vector3_Fast_BP(middle);
    auto* n=static_cast<SphereNode*>(game_stl::Game_New(0x20));
    auto* iter=static_cast<SphereIterator*>(iterator);auto* owner=static_cast<SphereList*>(list);
    SphereNode* insertion;
    if(n) {
        n->Position[0]=middle[0];n->Position[2]=middle[2];n->Position[1]=middle[1];n->Next=nullptr;n->Prev=nullptr;
        insertion=iter->Node;
        if(insertion) {
            auto* next=insertion->Next;insertion->Next=n;n->Prev=insertion;n->Next=next;
            if(next) next->Prev=n;
            if(owner->Last==insertion) owner->Last=n;
            ++owner->Count;
        }
    }
    insertion=iter->Node; // RCX is null if the original insertion branch is not taken.
    void* iteratorOwner=iter->Owner;auto* next=insertion->Next;
    float first[3]={a[0],a[1],a[2]},mid[3]={middle[0],middle[1],middle[2]},copy[3]={extra[0],extra[1],extra[2]};
    SphereIterator local{iteratorOwner,insertion};
    Subdivide_Sphere_Edge_VL(first,mid,copy,list,&local,scale,threshold);
    copy[0]=extra[0];copy[1]=extra[1];copy[2]=extra[2];
    first[0]=b[0];first[1]=b[1];first[2]=b[2];
    mid[0]=middle[0];mid[1]=middle[1];mid[2]=middle[2];
    local.Owner=iteratorOwner;local.Node=next;
    Subdivide_Sphere_Edge_VL(mid,first,copy,list,&local,scale,threshold);
}
REIMPL_REPLACE(0x1404cc780,leaf::Subdivide_Sphere_Edge_VL);
void Optimize_Path_Interval_VL(void* self,void* path,float start,float end) {
    if(start>end-15.0f) return; // unordered continues.
    std::uint32_t firstIndex=0,lastIndex=0;float firstFraction=0,lastFraction=0;
    float first[3]={},last[3]={};
    auto* subobject=static_cast<LocomotorSubObject*>(path);
    subobject->Sample_Distance(start,&firstIndex,&firstFraction,first); subobject->Sample_Distance(end,&lastIndex,&lastFraction,last);
    if(firstIndex==lastIndex) return;
    auto point=[&](std::uint32_t i){return static_cast<const float*>(Get_Entry_Clamped(path,i));};
    if(firstIndex+1==lastIndex) {
        const float* p=point(firstIndex);float a[3],b[3],c[3];
        for(int i=0;i<3;++i) {a[i]=first[i]-p[i];b[i]=last[i]-first[i];}
        p=point(lastIndex+1);for(int i=0;i<3;++i)c[i]=p[i]-last[i];
        Normalize_Vector3_Fast_BP(a);Normalize_Vector3_Fast_BP(b);Normalize_Vector3_Fast_BP(c);
        if(static_cast<double>((b[1]*a[1]+b[0]*a[0])+b[2]*a[2])>0.9 &&
           static_cast<double>((c[1]*b[1]+c[0]*b[0])+c[2]*b[2])>0.9) return;
    }
    const auto* p=point(firstIndex);
    float dx=first[0]-p[0],dy=first[1]-p[1],dz=first[2]-p[2];
    const float firstDistance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    p=point(lastIndex+1);dy=p[1]-last[1];dx=p[0]-last[0];dz=p[2]-last[2];
    const float lastDistance=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
    if(20.0f>firstDistance && firstDistance>0.0f) return;
    if(20.0f>lastDistance && lastDistance>0.0f) return;
    bool clear;
    if(start==0.0f) {
        float distance=-1;
        auto* s=static_cast<PathOptimizer*>(self);
        if(s->Threat) {
            const float a=Path_Position_Threat_Multiplier_CS(self,first);
            const float b=Path_Position_Threat_Multiplier_CS(self,last);
            distance=(a>b?a:b)*s->Multiplier; // MAXSS chooses second on unordered/equal.
        }
        float clearDistance[2];
        clear=Check_Path_Segment_CM(self,first,last,distance,clearDistance);
    } else clear=Check_Offset_Path_Edges_PP(self,first,last);
    if(!clear || !Segment_Has_Path_Clearance_CM(self,first,last)) {
        const float length=Compute_Path_Length_BU(path);
        const float scaledEnd=end/length,scaledStart=start/length;
        Optimize_Path_Interval_VL(self,path,start,(end-start)*0.66f+start);
        const float newLength=Compute_Path_Length_BU(path);
        const float newEnd=scaledEnd*newLength,newStart=scaledStart*newLength;
        Optimize_Path_Interval_VL(self,path,(newEnd-newStart)*0.33f+newStart,newEnd);
    } else {
        auto erase=reimpl::original<void(*)(void*,std::uint32_t,std::uint32_t)>(0x1405506d0);
        if(lastFraction>0) {
            erase(path,firstIndex+1,lastIndex+1);
            if(static_cast<double>(lastFraction)<1.0) subobject->Insert_Position(last,firstIndex+1);
        } else erase(path,firstIndex+1,lastIndex);
        if(firstFraction>0) subobject->Insert_Position(first,firstIndex+1);
    }
}
REIMPL_REPLACE(0x1405a4130,leaf::Optimize_Path_Interval_VL);
}

namespace {
// Null-terminated indentation starts at +139; byte +138 is not part of it.
struct UPnPWalker { std::uint8_t Pad0[0x139]; char Indentation[1]; };
static_assert(offsetof(UPnPWalker,Indentation)==0x139);
}
namespace leaf {
void Enumerate_Files_Recursive_VL(const char* directory,const char* extension,std::uint8_t recurse,void* output) {
    char base[0x110],path[0x110],suffix[0x100];
    std::strcpy(base,directory);
    const auto length=std::strlen(base);
    if(base[length-1]!=92 && base[length-1]!='/') {base[length]=92;base[length+1]=0;}
    std::strcpy(path,base);std::strcat(path,"*.*");
    WIN32_FIND_DATAA data;
    // Original IAT slots, verified against PE imports.
    auto first=*reimpl::at<decltype(&FindFirstFileA)>(reimpl::Import::KERNEL32_FindFirstFileA);
    auto next=*reimpl::at<decltype(&FindNextFileA)>(reimpl::Import::KERNEL32_FindNextFileA);
    auto close=*reimpl::at<decltype(&FindClose)>(reimpl::Import::KERNEL32_FindClose);
    HANDLE handle=first(path,&data);
    if(handle==INVALID_HANDLE_VALUE) return;
    auto* vector=static_cast<game_stl::Vector<game_stl::String>*>(output);
    do {
        std::strcpy(path,base);std::strcat(path,data.cFileName);
        if(std::strcmp(data.cFileName,".")==0 || std::strcmp(data.cFileName,"..")==0) continue;
        if(data.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY) {
            if(recurse) {const auto size=std::strlen(path);path[size]=92;path[size+1]=0;Enumerate_Files_Recursive_VL(path,extension,recurse,output);}
        } else {
            foundation::Split_Path(path,nullptr,nullptr,nullptr,suffix);
            if(extension && foundation::Compare_Case_Insensitive(suffix,extension)!=0) continue;
            game_stl::String text;game_stl::Construct_Empty(&text);Assign_String_TA(&text,path,std::strlen(path));
            if(vector->Last==vector->End) {
                Insert_String_Move_Reallocate_TD(vector,vector->Last,&text);game_stl::Tidy(&text);
            } else {
                auto* destination=vector->Last;
                destination->Pointer=nullptr;destination->Size=0;destination->Capacity=0;
                std::memcpy(destination,&text,sizeof(text));++vector->Last;
            }
        }
    } while(next(handle,&data));
    close(handle);
}
REIMPL_REPLACE(0x1401bbd60,leaf::Enumerate_Files_Recursive_VL);
// Entry implemented by game/net/upnp_discovery.cpp.

}

namespace {
struct MovementType {
    std::uint8_t Pad0[0xdfc];float Height;
    std::uint8_t Pade00[0x888];std::uint32_t MaskKey;
};
static_assert(offsetof(MovementType,Height)==0xdfc);
static_assert(offsetof(MovementType,MaskKey)==0x1688);
struct MovementObject {
    std::uint8_t Pad0[0x298];MovementType* Type;
    std::uint8_t Pad2a0[0x10];MovementObject* Parent;
    std::uint8_t Pad2b8[0x7b];std::uint8_t LocomotorIndex;
    std::uint8_t Pad334[7];std::uint8_t StateIndex;
    std::uint8_t Pad33c[0xc];std::uint8_t TeamIndex;
};
static_assert(offsetof(MovementObject,Type)==0x298);
static_assert(offsetof(MovementObject,Parent)==0x2b0);
static_assert(offsetof(MovementObject,LocomotorIndex)==0x333);
static_assert(offsetof(MovementObject,StateIndex)==0x33b);
static_assert(offsetof(MovementObject,TeamIndex)==0x348);
struct MovementCell { std::uint8_t Pad0[0x14];std::uint32_t Mask;std::uint16_t X,Y; };
static_assert(sizeof(MovementCell)==0x1c);
static_assert(offsetof(MovementCell,Mask)==0x14);
static_assert(offsetof(MovementCell,X)==0x18);
static_assert(offsetof(MovementCell,Y)==0x1a);
struct MovementGrid {
    std::int32_t Width;std::uint8_t Pad4[4];float CellWidth,CellHeight,OffsetX,OffsetY;MovementCell* Cells;
};
static_assert(offsetof(MovementGrid,Width)==0);
static_assert(offsetof(MovementGrid,CellWidth)==8);
static_assert(offsetof(MovementGrid,CellHeight)==0xc);
static_assert(offsetof(MovementGrid,OffsetX)==0x10);
static_assert(offsetof(MovementGrid,OffsetY)==0x14);
static_assert(offsetof(MovementGrid,Cells)==0x18);
}
namespace leaf {
std::uintptr_t Move_Object_And_Team_VL(void* self,const float* position,std::uint8_t skipState,std::uint8_t stop) {
    auto* object=static_cast<MovementObject*>(self);
    if(object->Parent && object->Parent->TeamIndex!=0xff) Move_Object_And_Team_VL(object->Parent,position,skipState,stop);
    // Signatures from call sites 14039f856/87c/8d1: RCX object, EDX behavior id, RAX pointer.
    auto query=[&](std::uint32_t id){return Slot_VL<void*(*)(void*,std::uint32_t)>(self,2)(self,id);};
    if(object->StateIndex!=0xff && !skipState) {
        void* state=query(9);
        // signature from call site 14039f861: RCX state, DL=1, result ignored.
        Slot_VL<void(*)(void*,std::uint8_t)>(state,27)(state,1);
    }
    if(object->TeamIndex!=0xff) if(void* team=query(0x16)) {
        gameobject::Set_Team_Destination(team,position);
        Group_Set_Target_RP(team,nullptr,-1);
        if(stop) {
            gameobject::Set_Team_Flag_44(team,1);
            gameobject::Set_Team_Flag_45(team,0);
        }
    }
    if(object->LocomotorIndex==0xff) return 0;
    void* locomotor=query(1);
    float adjusted[3]={position[0],position[1],position[2]};
    if(!locomotor) return 0;
    float result[3]={adjusted[0],adjusted[1],adjusted[2]};
    if(object->Type->Height!=0) adjusted[2]+=object->Type->Height;
    if(!Convert_Point_And_Object_To_Cells_And_Test_KT_Entry(&engine::modes::Collision_Grid(),self,adjusted)) return 0;
    // signature from call site 14039f950: RCX locomotor, AL bool result.
    if(!Slot_VL<bool(*)(void*)>(locomotor,29)(locomotor)) {
        result[0]=adjusted[0];result[1]=adjusted[1];result[2]=adjusted[2];
    } else {
        auto* grid=reinterpret_cast<MovementGrid*>(&engine::modes::Terrain_Grid());
        auto y=Truncate_VL((result[1]+grid->OffsetY)/grid->CellHeight);
        auto x=Truncate_VL((result[0]+grid->OffsetX)/grid->CellWidth);
        const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(y)*static_cast<std::uint32_t>(grid->Width)+static_cast<std::uint32_t>(x));
        auto* cell=grid->Cells+index;
        const auto key=object->Type->MaskKey;
        void* movement_instance=foundation::Get_Movement_Class_Manager();auto** manager=&movement_instance;
        const auto mask=Find_I32_Value_By_Key_JL(*manager,key);
        if((cell->Mask&mask)!=cell->Mask) {
            cell=static_cast<MovementCell*>(Find_Nearby_Faction_Cell_UO(grid,result,nullptr));
            const auto tlsIndex=*reimpl::at<std::uint32_t>(0x140b3b9a0);
            auto** tls=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
            const auto epoch=*reinterpret_cast<std::int32_t*>(tls[tlsIndex]+0xd4);
            auto* guard=reimpl::at<std::int32_t>(0x140b2c3a0);
            if(*guard>epoch) {
                reimpl::call<void>(0x14076a054,guard);
                if(*guard==-1) {
                    *reimpl::at<std::uint64_t>(0x140b2c398)=0;
                    reimpl::call<void>(0x140769ff4,guard);
                }
            }
            result[0]=static_cast<float>(cell->X)*grid->CellWidth;
            *reimpl::at<float>(0x140b2c398)=result[0];
            result[1]=static_cast<float>(cell->Y)*grid->CellHeight;
            *reimpl::at<float>(0x140b2c39c)=result[1];
        }
    }
    // signature from call site 14039fae2: RCX locomotor, RDX point, R8 object; tail RAX forwarded.
    // All direct callers (1402a112c,1402a1238,1402ae485) ignore RAX; false paths clear AL.
    return Slot_VL<std::uintptr_t(*)(void*,const float*,void*)>(locomotor,26)(locomotor,result,self);
}
REIMPL_REPLACE(0x14039f800,leaf::Move_Object_And_Team_VL);
}

namespace {
struct ReplayEvent { std::int32_t Kind;std::uint32_t Pad;game_stl::String Name; };
static_assert(offsetof(ReplayEvent,Kind)==0);
static_assert(offsetof(ReplayEvent,Name)==8);
void Construct_Replay_Control_VL(game_stl::String* text,std::uintptr_t source,std::uint64_t size) {
    text->Pointer=static_cast<char*>(game_stl::Game_New(0x20));
    text->Size=size;text->Capacity=0x1f;
    std::memcpy(text->Pointer,reimpl::at<const char>(source),static_cast<std::size_t>(size+1));
}
}
namespace leaf {
// Replay-save dialog callback installed at 1400e0b08; only RCX is read at entry.
void Handle_Replay_Save_Event_VL(void* event) {
    auto* e=static_cast<ReplayEvent*>(event);
    void* manager=engine::ui::Primary_GUI_Field<void,0>();
    auto* window=reimpl::at<std::int32_t>(0x140a11c00);
    if(!Back_Entry_Has_Id(manager,*window)) return;
    if(e->Kind==0) {reimpl::original<void(*)()>(0x1400e0ee0)();return;}
    if(e->Kind==1) {
        if(e->Name.Size==0x16 && std::memcmp(e->Name.c_str(),"IDC_SAVE_REPLAY_BUTTON",0x16)==0) Save_Replay_VH();
        if((e->Name.Size==0x16 && std::memcmp(e->Name.c_str(),"IDC_SAVE_CANCEL_BUTTON",0x16)==0) ||
           (e->Name.Size==0x17 && std::memcmp(e->Name.c_str(),"IDC_DIALOG_CLOSE_BUTTON",0x17)==0)) reimpl::original<void(*)()>(0x1400e0ee0)();
        return;
    }
    if(e->Kind==6) {Save_Replay_VH();return;}
    if(e->Kind!=12) return;
    game_stl::WString selected{};selected.Capacity=7;
    game_stl::String control;Construct_Replay_Control_VL(&control,0x140816a68,0x14);
    const auto index=static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(manager,*window,reinterpret_cast<const std::string*>(&control),&selected,nullptr,nullptr,nullptr));
    game_stl::Tidy(&control);
    if(index!=-1 && index!=*reimpl::at<std::int32_t>(0x140a11c04)) {
        *reimpl::at<std::int32_t>(0x140a11c04)=index;
        auto* names=*reimpl::at<game_stl::String*>(0x140a62160);
        auto* stem=Thread_Path_Stem_UC(names[index].c_str());
        game_stl::String narrow;game_stl::Construct_Empty(&narrow);Assign_String_TA(&narrow,stem,std::strlen(stem));
        game_stl::WString wide;
        Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));
        game_stl::Tidy(&narrow);
        if(index==*reimpl::at<std::int32_t>(0x140a11c08)) {
            game_stl::WString empty{};empty.Capacity=7;
            Assign_Wide_Text_TC(&empty,L"",0);
            Construct_Replay_Control_VL(&control,0x140816a80,0x19);
            Set_Named_Control_Text_UC(manager,*window,&control,&empty);
            game_stl::Tidy(&control);game_stl::Tidy(&empty);
        } else {
            Construct_Replay_Control_VL(&control,0x140816a80,0x19);
            Set_Named_Control_Text_UC(manager,*window,&control,&wide);
            game_stl::Tidy(&control);
        }
        Construct_Replay_Control_VL(&control,0x140816a80,0x19);
        Select_Named_Gadget_PC(manager,*window,&control,1);
        game_stl::Tidy(&control);game_stl::Tidy(&wide);
    }
    game_stl::Tidy(&selected);
}
REIMPL_REPLACE(0x1400e0f20,leaf::Handle_Replay_Save_Event_VL);
}

namespace {
struct RadarEvent {
    game_stl::String Name;std::uint32_t Hash;std::uint32_t Pad24;
    game_stl::String Texture;void* Resource;float Rate;std::uint32_t Mode;std::uint16_t Flags;std::uint8_t Pad5a[6];
};
static_assert(sizeof(RadarEvent)==0x60);
static_assert(offsetof(RadarEvent,Name)==0);
static_assert(offsetof(RadarEvent,Hash)==0x20);
static_assert(offsetof(RadarEvent,Texture)==0x28);
static_assert(offsetof(RadarEvent,Resource)==0x48);
static_assert(offsetof(RadarEvent,Rate)==0x50);
static_assert(offsetof(RadarEvent,Mode)==0x54);
static_assert(offsetof(RadarEvent,Flags)==0x58);
struct RadarMapNode {
    RadarMapNode* Left;RadarMapNode* Parent;RadarMapNode* Right;
    std::uint8_t Color,IsNil;std::uint8_t Pad1a[6];std::uint32_t Hash;std::uint32_t Pad24;RadarEvent* Event;
};
static_assert(sizeof(RadarMapNode)==0x30);
static_assert(offsetof(RadarMapNode,Left)==0);
static_assert(offsetof(RadarMapNode,Parent)==8);
static_assert(offsetof(RadarMapNode,Right)==0x10);
static_assert(offsetof(RadarMapNode,Color)==0x18);
static_assert(offsetof(RadarMapNode,IsNil)==0x19);
static_assert(offsetof(RadarMapNode,Hash)==0x20);
static_assert(offsetof(RadarMapNode,Event)==0x28);
struct RadarMap {RadarMapNode* Head;std::uint64_t Size;};
static_assert(offsetof(RadarMap,Head)==0);
static_assert(offsetof(RadarMap,Size)==8);
struct Radar {
    std::uint8_t Pad0[0x58];std::uint8_t* Palette;std::uint8_t* BasePalette;
    std::uint8_t Pad68[0xd8];RadarMap Events;
    std::uint8_t Pad150[0x368];RadarEvent* CurrentEvent;
};
static_assert(offsetof(Radar,Palette)==0x58);
static_assert(offsetof(Radar,BasePalette)==0x60);
static_assert(offsetof(Radar,Events)==0x140);
static_assert(offsetof(Radar,CurrentEvent)==0x4b8);
struct TreeLocation {RadarMapNode* Parent;std::uint32_t Left;std::uint32_t Pad;};
static_assert(sizeof(TreeLocation)==0x10);
static_assert(offsetof(TreeLocation,Parent)==0);
static_assert(offsetof(TreeLocation,Left)==8);
void Uppercase_Radar_Token_VL(game_stl::String* text,char* buffer) {
    if(text->Size<0x400) {
        std::strcpy(buffer,text->c_str());
        foundation::Uppercase(buffer);
        leaf::Assign_String_TA(text,buffer,std::strlen(buffer));
    }
}
void Copy_Radar_Token_VL(game_stl::String* output,const game_stl::String* input) {
    output->Size=input->Size;
    if(input->Size<16) {std::memcpy(output->Buffer,input->c_str(),16);output->Capacity=15;}
    else {
        auto capacity=input->Size|15;
        if(capacity>0x7fffffffffffffffULL) capacity=0x7fffffffffffffffULL;
        output->Capacity=capacity;output->Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
        std::memmove(output->Pointer,input->c_str(),static_cast<std::size_t>(input->Size+1));
    }
}
bool Radar_Token_VL(const game_stl::String& value,const char* token,std::size_t size) {
    return value.Size==size && std::memcmp(value.c_str(),token,size)==0;
}
}
namespace leaf {
void Parse_Radar_Database_VL(void* self,void* cursor) {
 engine::graphics::Parse_Radar_Database(*static_cast<engine::graphics::Radar_Manager*>(self),cursor);
}
REIMPL_REPLACE(0x1403572c0,leaf::Parse_Radar_Database_VL);
}
