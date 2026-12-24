#include "game/leaf/leaf_ez/leaf_api_ez.hpp"
#include "game/ai/category_scratch.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_xx/leaf_api_xx.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_rq/leaf_api_rq.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/msvc_stl.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using U64=std::uint64_t;
using I32=std::int32_t;
// Weighted category records, as accessed by 0x1406c4b20; original names unknown.
struct Category_Value_XX { U64 Category; double Value; U64 Flags; };
static_assert(sizeof(Category_Value_XX)==0x18);
static_assert(offsetof(Category_Value_XX,Category)==0);
static_assert(offsetof(Category_Value_XX,Flags)==0x10);
static_assert(offsetof(Category_Value_XX,Value)==8);
struct Weighted_Mask_XX { std::uint32_t Mask; std::uint32_t Padding; float Weight; std::uint32_t Tail; };
static_assert(sizeof(Weighted_Mask_XX)==0x10);
static_assert(offsetof(Weighted_Mask_XX,Mask)==0);
static_assert(offsetof(Weighted_Mask_XX,Weight)==8);
using Values_XX=game_stl::Vector<Category_Value_XX>;
struct Bit_Vector_XX { std::uint32_t* First; std::uint32_t* Last; std::uint32_t* End; U64 Size; };
static_assert(offsetof(Bit_Vector_XX,Size)==0x18);
static_assert(offsetof(Bit_Vector_XX,First)==0);
struct Bit_Iterator_XX { std::uint32_t* Word; U64 Bit; };
static_assert(sizeof(Bit_Iterator_XX)==0x10);
static_assert(offsetof(Bit_Iterator_XX,Word)==0);
static_assert(offsetof(Bit_Iterator_XX,Bit)==8);
struct Category_Group_XX { void* Type; U64 Unknown08; game_stl::Vector<I32> Indices; std::uint8_t Unknown28[0x28]; };
static_assert(sizeof(Category_Group_XX)==0x50);
static_assert(offsetof(Category_Group_XX,Type)==0);
static_assert(offsetof(Category_Group_XX,Indices)==0x10);
struct Group_Type_XX { std::uint8_t Unknown00[0x4a]; std::uint8_t Alternate; };
static_assert(offsetof(Group_Type_XX,Alternate)==0x4a);
struct Modifier_Context_XX { std::uint8_t Unknown00[0x58]; void* Provider; };
static_assert(offsetof(Modifier_Context_XX,Provider)==0x58);
struct Modifier_Owner_XX {
    std::uint8_t Unknown00[0x20]; Modifier_Context_XX* Context;
    std::uint8_t Unknown28[0x28]; void* Argument;
    game_stl::Vector<void*> Types; game_stl::Vector<I32> Categories;
    game_stl::Vector<void*> Extra_Types; game_stl::Vector<I32> Extra_Categories;
    std::uint8_t Unknownb8[0x30]; game_stl::Vector<Category_Group_XX> Groups;
    std::uint8_t Unknown100[8]; void** Objects;
    std::uint8_t Unknown110[0x8c]; I32 Key; std::uint8_t Check_Zero; std::uint8_t Check_One;
    std::uint8_t Unknown1a2[0xe]; Values_XX Difference; Values_XX Alternate_Difference;
    Values_XX Base; Values_XX Alternate_Base;
};
static_assert(offsetof(Modifier_Owner_XX,Context)==0x20);
static_assert(offsetof(Modifier_Owner_XX,Argument)==0x50);
static_assert(offsetof(Modifier_Owner_XX,Types)==0x58);
static_assert(offsetof(Modifier_Owner_XX,Categories)==0x70);
static_assert(offsetof(Modifier_Owner_XX,Extra_Types)==0x88);
static_assert(offsetof(Modifier_Owner_XX,Extra_Categories)==0xa0);
static_assert(offsetof(Modifier_Owner_XX,Groups)==0xe8);
static_assert(offsetof(Modifier_Owner_XX,Objects)==0x108);
static_assert(offsetof(Modifier_Owner_XX,Key)==0x19c);
static_assert(offsetof(Modifier_Owner_XX,Check_Zero)==0x1a0);
static_assert(offsetof(Modifier_Owner_XX,Check_One)==0x1a1);
static_assert(offsetof(Modifier_Owner_XX,Difference)==0x1b0);
static_assert(offsetof(Modifier_Owner_XX,Alternate_Difference)==0x1c8);
static_assert(offsetof(Modifier_Owner_XX,Base)==0x1e0);
static_assert(offsetof(Modifier_Owner_XX,Alternate_Base)==0x1f8);
struct Type_Children_XX {
    std::uint8_t Unknown00[0x938]; void** Transport; I32 Transport_Count;
    std::uint8_t Unknown944[0x14]; void** Primary; I32 Primary_Count;
    std::uint8_t Unknown964[0x14]; void** Secondary; I32 Secondary_Count;
    std::uint8_t Unknown984[0x11cc]; void* Child_A; U64 Unknown1b58; void* Child_B;
};
static_assert(offsetof(Type_Children_XX,Transport)==0x938);
static_assert(offsetof(Type_Children_XX,Transport_Count)==0x940);
static_assert(offsetof(Type_Children_XX,Primary)==0x958);
static_assert(offsetof(Type_Children_XX,Primary_Count)==0x960);
static_assert(offsetof(Type_Children_XX,Secondary)==0x978);
static_assert(offsetof(Type_Children_XX,Secondary_Count)==0x980);
static_assert(offsetof(Type_Children_XX,Child_A)==0x1b50);
static_assert(offsetof(Type_Children_XX,Child_B)==0x1b60);
struct Object_Vector_XX { U64 Unknown00; void** Data; I32 Count; };
static_assert(offsetof(Object_Vector_XX,Data)==8);
static_assert(offsetof(Object_Vector_XX,Count)==0x10);
void* Select_Type_XX(void* pointer) {
    if(!pointer) return nullptr;
    auto* type=static_cast<Type_Children_XX*>(pointer);
    if(type->Primary_Count>0) return type->Primary[1];
    if(type->Secondary_Count>0) return type->Secondary[1];
    return pointer;
}
void* Select_Object_XX(void* object) {
    if(!object) return nullptr;
    // Signature from call sites 0x1406c4eb5/4ef0 and their repeated copies:
    // rcx is the receiver; edx is query 4 or 5; rax is read as a pointer.
    using Query=void*(*)(void*,std::uint32_t);
    void* query=(*static_cast<Query**>(object))[2](object,4);
    if(query && static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(query,object))) {
        void* first=leaf_h::Holder_Pointer_At_Or_Null(query,static_cast<leaf_h::PointerHolderOwner*>(object),0);
        if(!first) return object;
        object=first;
    }
    if((*static_cast<Query**>(object))[2](object,5)) {
        auto* vector=reinterpret_cast<Object_Vector_XX*>(gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(object)));
        if(vector->Count!=0) return vector->Data[0];
    }
    return object;
}
void Update_Maxima_XX(game_stl::Vector<Weighted_Mask_XX>* values,game_stl::Vector<float>* modifiers) {
    auto* item=values->First;
    for(I32 i=0;i<static_cast<I32>(values->Last-values->First);++i,++item) {
        const float weight=item->Weight-1.0f;
        auto mask=item->Mask;
        if(mask) {
            mask=(mask-1)^mask;
            mask=((mask>>1)&0x55555555)+(mask&0x55555555);
            mask=((mask>>2)&0x33333333)+(mask&0x33333333);
            mask=((mask>>4)&0x0f0f0f0f)+(mask&0x0f0f0f0f);
            mask=((mask>>8)&0x00ff00ff)+(mask&0x00ff00ff);
            const auto count=static_cast<I32>((mask>>16)+(mask&0xffff));
            if(count>0 && weight>modifiers->First[count-1]) modifiers->First[count-1]=weight;
        }
    }
}
bool Check_Values_XX(Modifier_Owner_XX* self,Values_XX* base,Values_XX* values) {
    if(self->Check_Zero && !leaf::Compare_Weighted_Ratio_OF(base,values,*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance),0)) return false;
    if(self->Check_One && !leaf::Compare_Weighted_Ratio_OF(base,values,*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance),1)) return false;
    return true;
}
}

namespace leaf {
// Original name unknown. Global category vectors and per-type mask maxima are
// rebuilt before the per-group and remaining-type subtraction passes.
void Recompute_Category_Modifiers_XX(void* object) {
    auto* self=static_cast<Modifier_Owner_XX*>(object);
    auto* base=engine::ai::Selection_Cache_Buffer<Values_XX>(engine::ai::Selection_Buffer::PrimaryValues);
    auto* alternate=engine::ai::Selection_Cache_Buffer<Values_XX>(engine::ai::Selection_Buffer::SecondaryValues);
    auto* values=engine::ai::Selection_Cache_Buffer<Values_XX>(engine::ai::Selection_Buffer::PrimaryWeights);
    auto* alternate_values=engine::ai::Selection_Cache_Buffer<Values_XX>(engine::ai::Selection_Buffer::SecondaryWeights);
    if(base->Last-base->First==0) {
        if(alternate->Last-alternate->First==0) {
            Resize_Zero_Records24_UC(values,0); Resize_Zero_Records24_UC(alternate_values,0);
            Copy_Record24_Vector_TY(&self->Difference,values); Copy_Record24_Vector_TY(&self->Alternate_Difference,alternate_values); return;
        }
        Copy_Record24_Vector_TY(base,alternate);
        for(I32 i=0;i<static_cast<I32>(base->Last-base->First);++i) base->First[i].Value=0;
    }
    if(alternate->Last-alternate->First==0) {
        Copy_Record24_Vector_TY(alternate,base);
        for(I32 i=0;i<static_cast<I32>(alternate->Last-alternate->First);++i) alternate->First[i].Value=0;
    }
    auto* modifiers=engine::ai::Category_Modifiers();
    if(modifiers->Last!=modifiers->First) modifiers->Last=modifiers->First;
    const I32 zero=0;
    if(modifiers->End-modifiers->First<32) Grow_Fill_Dword_Vector_TD(modifiers,32,&zero);
    else { std::memset(modifiers->First,0,32*sizeof(float)); modifiers->Last=modifiers->First+32; }
    float overall=0;
    for(I32 i=0;i<static_cast<I32>(self->Types.Last-self->Types.First);++i) {
        void* type=Select_Type_XX(self->Types.First[i]);
        void* selected=Select_Object_XX(self->Objects[i]);
        if(!Type_Has_Special_Abilities_AA(type)) continue;
        void* provider=self->Context->Provider;
        selected=Select_Object_XX(self->Objects[i]);
        // Signature from call site 0x1406c4fa6: only rcx is defined after the
        // selection calls; rax supplies the third argument of Collect_Weighted_Masks.
        using Get=std::uintptr_t(*)(void*);
        const auto argument=(*static_cast<Get**>(provider))[6](provider);
        auto* weights=static_cast<game_stl::Vector<Weighted_Mask_XX>*>(Collect_Weighted_Masks_XP(type,reinterpret_cast<std::uintptr_t>(selected),argument));
        selected=Select_Object_XX(self->Objects[i]);
        if(leaf::Any_Listed_Object_Accepts_Slot8_EZ(type,reinterpret_cast<std::uintptr_t>(selected))) {
            if(weights->Last!=weights->First) overall=weights->First->Weight;
        } else {
            selected=Select_Object_XX(self->Objects[i]);
            if(leaf::Any_Listed_Object_Accepts_Slot9_EZ(type,reinterpret_cast<std::uintptr_t>(selected))) Update_Maxima_XX(weights,modifiers);
        }
    }
    if(overall>0) for(I32 i=0;i<static_cast<I32>(modifiers->Last-modifiers->First);++i) {
        if(modifiers->First[i]!=0) modifiers->First[i]=overall+modifiers->First[i];
    }
    for(I32 i=0;i<static_cast<I32>(self->Types.Last-self->Types.First);++i) {
        void* type=Select_Type_XX(self->Types.First[i]);
        void* selected=Select_Object_XX(self->Objects[i]);
        if(!Type_Has_Special_Abilities_AA(type)) continue;
        selected=Select_Object_XX(self->Objects[i]);
        if(leaf::Any_Listed_Object_Accepts_Slot9_EZ(type,reinterpret_cast<std::uintptr_t>(selected))) continue;
        selected=Select_Object_XX(self->Objects[i]);
        if(leaf::Any_Listed_Object_Accepts_Slot8_EZ(type,reinterpret_cast<std::uintptr_t>(selected))) continue;
        void* provider=self->Context->Provider;
        selected=Select_Object_XX(self->Objects[i]);
        // Signature from call site 0x1406c54bb: rcx receiver, rax forwarded in r8.
        using Get=std::uintptr_t(*)(void*);
        const auto argument=(*static_cast<Get**>(provider))[6](provider);
        Update_Maxima_XX(static_cast<game_stl::Vector<Weighted_Mask_XX>*>(Collect_Weighted_Masks_XP(type,reinterpret_cast<std::uintptr_t>(selected),argument)),modifiers);
    }
    Copy_Record24_Vector_TY(values,base);
    if(*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special)) Copy_Record24_Vector_TY(alternate_values,alternate);
    else Resize_Zero_Records24_UC(alternate_values,0);
    auto* ready=engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::PrimaryReady);
    auto* alternate_ready=engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::SecondaryReady);
    *ready=0; *alternate_ready=0;
    auto* visited=reinterpret_cast<Bit_Vector_XX*>(engine::ai::Category_Visited());
    if(visited->Size) {
        const auto count=static_cast<std::int64_t>(visited->Size);
        const auto offset=count<0 ? -static_cast<std::int64_t>(((~visited->Size)>>5)*4+4) : static_cast<std::int64_t>((visited->Size>>5)*4);
        Bit_Iterator_XX first{visited->First,0};
        Bit_Iterator_XX last{reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uintptr_t>(visited->First)+offset),visited->Size&31};
        // Output at rsp+0x60 is 0x10 bytes (next spill begins at rsp+0x70).
        Bit_Iterator_XX output;
        Erase_Bit_Range_SL(visited,&output,&first,&last);
    }
    Resize_Bit_Vector_UB(visited,static_cast<U64>(self->Types.Last-self->Types.First),0);
    for(I32 group=0;group<static_cast<I32>(self->Groups.Last-self->Groups.First);++group) {
        for(I32 j=0;j<static_cast<I32>(self->Groups.First[group].Indices.Last-self->Groups.First[group].Indices.First);++j) {
            auto& current=self->Groups.First[group];
            Values_XX* target;
            if(!*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special) || (!static_cast<Group_Type_XX*>(current.Type)->Alternate && !*ready)) target=values;
            else target=alternate_values;
            const auto index=static_cast<U64>(static_cast<std::int64_t>(current.Indices.First[j]));
            const auto bit=std::uint32_t{1}<<(index&31);
            if(!(visited->First[index>>5]&bit)) {
                visited->First[index>>5]|=bit;
                void* type=self->Types.First[index];
                const I32 category=self->Categories.First[index];
                void* source=self->Objects[index];
                if(source && Query_Slot2_Then_Forward(source)) type=Query_Slot2_Then_Forward(source);
                if(type) {
                    Subtract_Type_Category_Value_RQ(type,category,target,modifiers,self->Argument,self->Key,source);
                    auto* children=static_cast<Type_Children_XX*>(type);
                    if(children->Child_A) Subtract_Type_Category_Value_RQ(children->Child_A,-1,target,modifiers,self->Argument,self->Key,source);
                    if(children->Child_B) Subtract_Type_Category_Value_RQ(children->Child_B,-1,target,modifiers,self->Argument,self->Key,source);
                    if(children->Transport_Count>0 && children->Transport[1]) Subtract_Type_Category_Value_RQ(children->Transport[1],-1,target,modifiers,self->Argument,self->Key,source);
                    if(target==values && !*ready) *ready=static_cast<std::uint8_t>(Check_Values_XX(self,base,values));
                    if(target==alternate_values && !*alternate_ready) *alternate_ready=static_cast<std::uint8_t>(Check_Values_XX(self,alternate,alternate_values));
                }
            }
        }
    }
    for(U64 i=0;i<static_cast<U64>(self->Types.Last-self->Types.First);i=static_cast<std::uint32_t>(i+1)) {
        if(!(visited->First[i>>5]>>(i&31)&1)) {
            void* type=self->Types.First[i]; void* source=self->Objects[i];
            if(source && Query_Slot2_Then_Forward(source)) type=Query_Slot2_Then_Forward(source);
            Subtract_Type_Category_Value_RQ(type,self->Categories.First[i],values,modifiers,self->Argument,self->Key,source);
        }
    }
    for(U64 i=0;i<static_cast<U64>(self->Extra_Types.Last-self->Extra_Types.First);i=static_cast<std::uint32_t>(i+1)) {
        // Positive categories index the current evaluation's weights. A
        // restored plan can outlive the definitions used when it was saved.
        const auto category = self->Extra_Categories.First[i];
        if (category > 0 && static_cast<U64>(category) >= values->size()) continue;
        Subtract_Type_Category_Value_RQ(self->Extra_Types.First[i],category,values,modifiers,self->Argument,self->Key,nullptr);
    }
    *ready=static_cast<std::uint8_t>(Check_Values_XX(self,base,values));
    *alternate_ready=static_cast<std::uint8_t>(Check_Values_XX(self,alternate,alternate_values));
    Copy_Record24_Vector_TY(&self->Difference,values); Copy_Record24_Vector_TY(&self->Alternate_Difference,alternate_values);
    Copy_Record24_Vector_TY(&self->Base,base); Copy_Record24_Vector_TY(&self->Alternate_Base,alternate);
    for(I32 i=0;i<static_cast<I32>(self->Difference.Last-self->Difference.First);++i) self->Difference.First[i].Value=base->First[i].Value-self->Difference.First[i].Value;
    for(I32 i=0;i<static_cast<I32>(self->Alternate_Difference.Last-self->Alternate_Difference.First);++i) self->Alternate_Difference.First[i].Value=alternate->First[i].Value-self->Alternate_Difference.First[i].Value;
}
REIMPL_REPLACE(0x1406c4b20,leaf::Recompute_Category_Modifiers_XX);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
namespace {
struct Triple_XX { float X,Y,Z; };
static_assert(offsetof(Triple_XX,X)==0);
static_assert(offsetof(Triple_XX,Y)==4);
static_assert(offsetof(Triple_XX,Z)==8);
static_assert(sizeof(Triple_XX)==12);
struct Matrix_XX { float Elements[12]; };
static_assert(sizeof(Matrix_XX)==48);
static_assert(offsetof(Matrix_XX,Elements)==0);
struct Locomotor_Diagnostic_XX;
struct Projectile_Diagnostic_XX;
struct Targeting_Diagnostic_XX;
struct Planet_Diagnostic_XX;
struct Fleet_Diagnostic_XX;
struct Type_Diagnostic_XX {
    std::uint8_t Unknown0[0xf8];
    game_stl::String Name;
};
static_assert(offsetof(Type_Diagnostic_XX,Name)==0xf8);
struct Path_Node_XX {
    Triple_XX Position;
    Triple_XX Facing;
    std::uint8_t Unknown18[28];
};
static_assert(offsetof(Path_Node_XX,Position)==0x0);
static_assert(offsetof(Path_Node_XX,Facing)==0xc);
static_assert(offsetof(Path_Node_XX,Unknown18)==0x18);
static_assert(sizeof(Path_Node_XX)==0x34);
struct Path_Diagnostic_XX {
    std::uint8_t Unknown0[0x18];
    game_stl::Vector<Path_Node_XX> Nodes;
    std::uint8_t Unknown30[0x18];
    I32 Type;
    I32 Collision_ID;
    std::uint8_t Unknown50[32];
};
static_assert(offsetof(Path_Diagnostic_XX,Nodes)==0x18);
static_assert(offsetof(Path_Diagnostic_XX,Type)==0x48);
static_assert(offsetof(Path_Diagnostic_XX,Collision_ID)==0x4c);
static_assert(offsetof(Path_Diagnostic_XX,Unknown50)==0x50);
static_assert(sizeof(Path_Diagnostic_XX)==0x70);
struct Planet_Diagnostic_XX {
    std::uint8_t Unknown0[0x68];
    float Allegiance;
    std::uint8_t Unknown6c[0x4];
    float Target_Allegiance;
    std::uint8_t Unknown74[0x5c];
    I32 Fleets;
    std::uint8_t Unknownd4[0x14];
    I32 Transports;
    std::uint8_t Unknownec[0x44];
    I32 Ground_Base;
    std::uint8_t Unknown134[0x14];
    I32 Starbase;
};
static_assert(offsetof(Planet_Diagnostic_XX,Allegiance)==0x68);
static_assert(offsetof(Planet_Diagnostic_XX,Target_Allegiance)==0x70);
static_assert(offsetof(Planet_Diagnostic_XX,Fleets)==0xd0);
static_assert(offsetof(Planet_Diagnostic_XX,Transports)==0xe8);
static_assert(offsetof(Planet_Diagnostic_XX,Ground_Base)==0x130);
static_assert(offsetof(Planet_Diagnostic_XX,Starbase)==0x148);
struct Fleet_Diagnostic_XX {
    std::uint8_t Unknown0[0x18];
    I32 Size;
    std::uint8_t Unknown1c[0x4c];
    float Speed;
};
static_assert(offsetof(Fleet_Diagnostic_XX,Size)==0x18);
static_assert(offsetof(Fleet_Diagnostic_XX,Speed)==0x68);
struct Object_Diagnostic_XX {
    std::uint8_t Unknown0[0x50];
    I32 Object_ID;
    std::uint8_t Unknown54[0x4];
    I32 Owner;
    float Health;
    std::uint8_t Unknown60[0x18];
    Triple_XX Position;
    Triple_XX Facing;
    std::uint8_t Unknown90[0x18];
    Locomotor_Diagnostic_XX* Locomotor;
    std::uint8_t Unknownb0[0x8];
    Planet_Diagnostic_XX* Planet;
    Fleet_Diagnostic_XX* Fleet;
    std::uint8_t Unknownc8[0x20];
    Projectile_Diagnostic_XX* Projectile;
    Targeting_Diagnostic_XX* Targeting;
    std::uint8_t Unknownf8[0x180];
    void** Behaviors;
    std::uint8_t Unknown280[0x8];
    std::int8_t Behavior_Count;
    std::uint8_t Unknown289[0x7];
    I32 NumServicedBehaviors;
    std::uint8_t Unknown294[0x4];
    Type_Diagnostic_XX* Type;
    std::uint8_t Unknown2a0[0x10];
    void* ParentContainerObject;
    std::uint8_t Unknown2b8[0x10];
    std::uint32_t CRC;
    std::uint8_t Unknown2cc[0x14];
    void* AttachParentObject;
    std::uint8_t Unknown2e8[0x8];
    I32 AttachBoneIndex;
    std::uint8_t Unknown2f4[0xaa];
    std::uint8_t Serviced;
};
static_assert(offsetof(Object_Diagnostic_XX,Object_ID)==0x50);
static_assert(offsetof(Object_Diagnostic_XX,Owner)==0x58);
static_assert(offsetof(Object_Diagnostic_XX,Health)==0x5c);
static_assert(offsetof(Object_Diagnostic_XX,Position)==0x78);
static_assert(offsetof(Object_Diagnostic_XX,Facing)==0x84);
static_assert(offsetof(Object_Diagnostic_XX,Locomotor)==0xa8);
static_assert(offsetof(Object_Diagnostic_XX,Planet)==0xb8);
static_assert(offsetof(Object_Diagnostic_XX,Fleet)==0xc0);
static_assert(offsetof(Object_Diagnostic_XX,Projectile)==0xe8);
static_assert(offsetof(Object_Diagnostic_XX,Targeting)==0xf0);
static_assert(offsetof(Object_Diagnostic_XX,Behaviors)==0x278);
static_assert(offsetof(Object_Diagnostic_XX,Behavior_Count)==0x288);
static_assert(offsetof(Object_Diagnostic_XX,NumServicedBehaviors)==0x290);
static_assert(offsetof(Object_Diagnostic_XX,Type)==0x298);
static_assert(offsetof(Object_Diagnostic_XX,ParentContainerObject)==0x2b0);
static_assert(offsetof(Object_Diagnostic_XX,CRC)==0x2c8);
static_assert(offsetof(Object_Diagnostic_XX,AttachParentObject)==0x2e0);
static_assert(offsetof(Object_Diagnostic_XX,AttachBoneIndex)==0x2f0);
static_assert(offsetof(Object_Diagnostic_XX,Serviced)==0x39e);
struct Projectile_Diagnostic_XX {
    std::uint8_t Unknown0[0x8];
    void* OriginalTargetObject;
    I32 OriginalTargetObjectHardPointIndex;
    std::uint8_t Unknown14[0x4];
    void* MissileTargetObject;
    I32 MissileTargetObjectHardPointIndex;
    Triple_XX MissileTargetInaccuracyOffset;
    std::uint8_t Unknown30[0x8];
    float RocketDistanceAlongSpline;
    Triple_XX FireAtPosition;
    std::uint8_t Unknown48[0x8];
    std::uint8_t PathRedirectedForMissileShield;
    std::uint8_t Unknown51[0x3];
    float RocketMaxFlightDistance;
    I32 WhoFiredMe;
    float DistanceTravelled;
    I32 MuzzleDelayExpires;
    float DamageAmount;
    I32 DamageTypeNameCRC;
    float MaxTravelDistance;
    std::uint8_t Unknown70[0x4];
    Triple_XX InitialFacing;
    std::uint8_t Unknown80[0xc];
    I32 CreationFrame;
    float Speed;
    float BombFallRate;
    Triple_XX LastKnownVelocity;
};
static_assert(offsetof(Projectile_Diagnostic_XX,OriginalTargetObject)==0x8);
static_assert(offsetof(Projectile_Diagnostic_XX,OriginalTargetObjectHardPointIndex)==0x10);
static_assert(offsetof(Projectile_Diagnostic_XX,MissileTargetObject)==0x18);
static_assert(offsetof(Projectile_Diagnostic_XX,MissileTargetObjectHardPointIndex)==0x20);
static_assert(offsetof(Projectile_Diagnostic_XX,MissileTargetInaccuracyOffset)==0x24);
static_assert(offsetof(Projectile_Diagnostic_XX,RocketDistanceAlongSpline)==0x38);
static_assert(offsetof(Projectile_Diagnostic_XX,FireAtPosition)==0x3c);
static_assert(offsetof(Projectile_Diagnostic_XX,PathRedirectedForMissileShield)==0x50);
static_assert(offsetof(Projectile_Diagnostic_XX,RocketMaxFlightDistance)==0x54);
static_assert(offsetof(Projectile_Diagnostic_XX,WhoFiredMe)==0x58);
static_assert(offsetof(Projectile_Diagnostic_XX,DistanceTravelled)==0x5c);
static_assert(offsetof(Projectile_Diagnostic_XX,MuzzleDelayExpires)==0x60);
static_assert(offsetof(Projectile_Diagnostic_XX,DamageAmount)==0x64);
static_assert(offsetof(Projectile_Diagnostic_XX,DamageTypeNameCRC)==0x68);
static_assert(offsetof(Projectile_Diagnostic_XX,MaxTravelDistance)==0x6c);
static_assert(offsetof(Projectile_Diagnostic_XX,InitialFacing)==0x74);
static_assert(offsetof(Projectile_Diagnostic_XX,CreationFrame)==0x8c);
static_assert(offsetof(Projectile_Diagnostic_XX,Speed)==0x90);
static_assert(offsetof(Projectile_Diagnostic_XX,BombFallRate)==0x94);
static_assert(offsetof(Projectile_Diagnostic_XX,LastKnownVelocity)==0x98);
struct Targeting_Diagnostic_XX {
    std::uint8_t Unknown0[0x18];
    I32 TargetingState;
    std::uint8_t Unknown1c[0x4];
    I32 NextScanForTargetsFrame;
    I32 ProjectileRechargeCountdownFrames;
    I32 ProjectilePulseCountdown;
    I32 LastWeaponBehaviorServiceFrame;
    std::uint8_t Unknown30[0xc4];
    std::uint8_t DirectUserAttackCommand;
    std::uint8_t PursueTargetObject;
    std::uint8_t Unknownf6[0x4a];
    std::uint8_t SpaceObjectHasTurnedForTargeting;
    std::uint8_t Unknown141[0x17];
    float TargetingStickinessTimeThreshold;
};
static_assert(offsetof(Targeting_Diagnostic_XX,TargetingState)==0x18);
static_assert(offsetof(Targeting_Diagnostic_XX,NextScanForTargetsFrame)==0x20);
static_assert(offsetof(Targeting_Diagnostic_XX,ProjectileRechargeCountdownFrames)==0x24);
static_assert(offsetof(Targeting_Diagnostic_XX,ProjectilePulseCountdown)==0x28);
static_assert(offsetof(Targeting_Diagnostic_XX,LastWeaponBehaviorServiceFrame)==0x2c);
static_assert(offsetof(Targeting_Diagnostic_XX,DirectUserAttackCommand)==0xf4);
static_assert(offsetof(Targeting_Diagnostic_XX,PursueTargetObject)==0xf5);
static_assert(offsetof(Targeting_Diagnostic_XX,SpaceObjectHasTurnedForTargeting)==0x140);
static_assert(offsetof(Targeting_Diagnostic_XX,TargetingStickinessTimeThreshold)==0x158);
struct Locomotor_Diagnostic_XX {
    std::uint8_t Unknown0[0x8];
    Triple_XX Desired_Position;
    Triple_XX Velocity;
    Triple_XX DesiredPosForTurn;
    std::uint8_t Unknown2c[0xc];
    Triple_XX Desired_Facing;
    float DesiredRoll;
    I32 Move_State;
    std::uint8_t Unknown4c[0x8];
    float Throttle;
    float Lateral_Brake;
    I32 MoveDelay;
    float Lift;
    std::uint8_t Unknown64[0x1c];
    I32 PathfindCoordinateIndex;
    std::uint8_t Unknown84[0x4];
    Triple_XX BasePosition;
    Triple_XX BaseFacing;
    Triple_XX InterpolatedPosition;
    Triple_XX InterpolatedFacing;
    game_stl::Vector<I32> Galactic_Path;
    std::uint8_t EnginesOnline;
    std::uint8_t EnginesPermanentlyDisabled;
    std::uint8_t Unknownd2[0x2];
    I32 EngineReactivateFrame;
    std::uint8_t Unknownd8[0x10];
    float WalkROT;
    float WalkSpeed;
    std::uint8_t Unknownf0[0x20];
    I32 CurrentOffsetIndex;
    Triple_XX BaseOffset;
    Triple_XX FormationStagePoint;
    Triple_XX JiggleOffset;
    game_stl::Vector<Path_Diagnostic_XX> Paths;
    std::uint8_t Unknown150[0x4];
    float ForwardDeviance;
    float FormationSpeed;
    float FormationYOffsetCoefficient;
    std::uint8_t StartedFormationMove;
    std::uint8_t Unknown161[0x3];
    Matrix_XX MatrixPrev;
    Matrix_XX MatrixBeforePrev;
    std::uint8_t Unknown1c4[0x10];
    std::uint8_t IsFlipping;
    std::uint8_t Unknown1d5[0x13];
    float FacingLookAheadFrames;
    std::uint8_t Unknown1ec[0xc];
    float CurrentRoll;
    float LateralVelocity;
    std::uint8_t Unknown200[0x60];
    std::uint8_t IsSuspended;
};
static_assert(offsetof(Locomotor_Diagnostic_XX,Desired_Position)==0x8);
static_assert(offsetof(Locomotor_Diagnostic_XX,Velocity)==0x14);
static_assert(offsetof(Locomotor_Diagnostic_XX,DesiredPosForTurn)==0x20);
static_assert(offsetof(Locomotor_Diagnostic_XX,Desired_Facing)==0x38);
static_assert(offsetof(Locomotor_Diagnostic_XX,DesiredRoll)==0x44);
static_assert(offsetof(Locomotor_Diagnostic_XX,Move_State)==0x48);
static_assert(offsetof(Locomotor_Diagnostic_XX,Throttle)==0x54);
static_assert(offsetof(Locomotor_Diagnostic_XX,Lateral_Brake)==0x58);
static_assert(offsetof(Locomotor_Diagnostic_XX,MoveDelay)==0x5c);
static_assert(offsetof(Locomotor_Diagnostic_XX,Lift)==0x60);
static_assert(offsetof(Locomotor_Diagnostic_XX,PathfindCoordinateIndex)==0x80);
static_assert(offsetof(Locomotor_Diagnostic_XX,BasePosition)==0x88);
static_assert(offsetof(Locomotor_Diagnostic_XX,BaseFacing)==0x94);
static_assert(offsetof(Locomotor_Diagnostic_XX,InterpolatedPosition)==0xa0);
static_assert(offsetof(Locomotor_Diagnostic_XX,InterpolatedFacing)==0xac);
static_assert(offsetof(Locomotor_Diagnostic_XX,Galactic_Path)==0xb8);
static_assert(offsetof(Locomotor_Diagnostic_XX,EnginesOnline)==0xd0);
static_assert(offsetof(Locomotor_Diagnostic_XX,EnginesPermanentlyDisabled)==0xd1);
static_assert(offsetof(Locomotor_Diagnostic_XX,EngineReactivateFrame)==0xd4);
static_assert(offsetof(Locomotor_Diagnostic_XX,WalkROT)==0xe8);
static_assert(offsetof(Locomotor_Diagnostic_XX,WalkSpeed)==0xec);
static_assert(offsetof(Locomotor_Diagnostic_XX,CurrentOffsetIndex)==0x110);
static_assert(offsetof(Locomotor_Diagnostic_XX,BaseOffset)==0x114);
static_assert(offsetof(Locomotor_Diagnostic_XX,FormationStagePoint)==0x120);
static_assert(offsetof(Locomotor_Diagnostic_XX,JiggleOffset)==0x12c);
static_assert(offsetof(Locomotor_Diagnostic_XX,Paths)==0x138);
static_assert(offsetof(Locomotor_Diagnostic_XX,ForwardDeviance)==0x154);
static_assert(offsetof(Locomotor_Diagnostic_XX,FormationSpeed)==0x158);
static_assert(offsetof(Locomotor_Diagnostic_XX,FormationYOffsetCoefficient)==0x15c);
static_assert(offsetof(Locomotor_Diagnostic_XX,StartedFormationMove)==0x160);
static_assert(offsetof(Locomotor_Diagnostic_XX,MatrixPrev)==0x164);
static_assert(offsetof(Locomotor_Diagnostic_XX,MatrixBeforePrev)==0x194);
static_assert(offsetof(Locomotor_Diagnostic_XX,IsFlipping)==0x1d4);
static_assert(offsetof(Locomotor_Diagnostic_XX,FacingLookAheadFrames)==0x1e8);
static_assert(offsetof(Locomotor_Diagnostic_XX,CurrentRoll)==0x1f8);
static_assert(offsetof(Locomotor_Diagnostic_XX,LateralVelocity)==0x1fc);
static_assert(offsetof(Locomotor_Diagnostic_XX,IsSuspended)==0x260);

std::uint32_t Float_Bits_XX(float value) { std::uint32_t bits; std::memcpy(&bits,&value,4); return bits; }
struct Diagnostic_Writer_XX {
    char* Destination;
    I32 Capacity;
    I32 Used=0;
    char Buffer[1024];
    char Label[30];
    void Append_XX(const char* text) {
        const auto length=static_cast<I32>(std::strlen(text));
        if(length<Capacity-Used) { char* out=Destination+std::strlen(Destination); do { *out++=*text; } while(*text++); Used+=length; }
    }
    template<class... Args> void Format_XX(std::uintptr_t format,Args... args) {
        leaf::Format_Narrow_Unbounded_Flagged_IY(Buffer,reimpl::at<const char>(format),args...);
    }
    template<class... Args> void Line_XX(std::uintptr_t format,Args... args) { Format_XX(format,args...); Append_XX(Buffer); }
    const char* Make_Label_XX(std::uintptr_t address) {
        const char* text=reimpl::at<const char>(address);
        auto length=std::strlen(text);
        std::memset(Label,' ',29);
        if(length>29) { text+=length-29; length=29; }
        std::memcpy(Label+29-length,text,length); Label[29]=0; return Label;
    }
    void Integer_XX(std::uintptr_t label,I32 value) { Line_XX(0x14087a3b0,Make_Label_XX(label),value); }
    void Boolean_XX(std::uintptr_t label,std::uint8_t value) { Line_XX(0x14087a388,Make_Label_XX(label),reimpl::at<const char>(value==1 ? 0x1408043c0 : 0x1408043c8)); }
    void Pointer_XX(std::uintptr_t label,void* value) { Line_XX(0x14087a388,Make_Label_XX(label),reimpl::at<const char>(value ? 0x14087a380 : 0x14085af28)); }
    void Float_XX(std::uintptr_t label,float value) { Line_XX(0x14087a400,Make_Label_XX(label),static_cast<double>(value),Float_Bits_XX(value)); }
    void Triple_XX(std::uintptr_t label,const Triple_XX& value) { Line_XX(0x14087a500,Make_Label_XX(label),static_cast<double>(value.X),static_cast<double>(value.Y),static_cast<double>(value.Z),Float_Bits_XX(value.X),Float_Bits_XX(value.Y),Float_Bits_XX(value.Z)); }
};
}
#include "game/behaviors/behavior.hpp"
namespace {
void Format_Triple_XX(Diagnostic_Writer_XX& writer,std::uintptr_t format,const Triple_XX& value) {
    writer.Line_XX(format,static_cast<double>(value.X),static_cast<double>(value.Y),static_cast<double>(value.Z));
}
void Format_Hex_Triple_XX(Diagnostic_Writer_XX& writer,std::uintptr_t format,const Triple_XX& value) {
    writer.Line_XX(format,Float_Bits_XX(value.X),Float_Bits_XX(value.Y),Float_Bits_XX(value.Z));
}
void Format_Matrix_XX(Diagnostic_Writer_XX& writer,std::uintptr_t label,const Matrix_XX& matrix) {
    const char* heading=writer.Make_Label_XX(label);
    for(I32 row=0;row<3;++row) {
        const float* values=matrix.Elements+row*4;
        // The continuation heading is 29 spaces: the 0xff-byte fill
        // reaches rbp+0x5e and the terminator is at rbp+0x5f.
        char continuation[30]; std::memset(continuation,' ',29); continuation[29]=0;
        const char* name=row ? continuation : heading;
        char* output=writer.Buffer+(row ? std::strlen(writer.Buffer) : 0);
        leaf::Format_Narrow_Unbounded_Flagged_IY(output,"%s: %f, %f, %f, %f   (%08X, %08X, %08X, %08X)\015\012",name,
            static_cast<double>(values[0]),static_cast<double>(values[1]),static_cast<double>(values[2]),static_cast<double>(values[3]),
            Float_Bits_XX(values[0]),Float_Bits_XX(values[1]),Float_Bits_XX(values[2]),Float_Bits_XX(values[3]));
    }
    writer.Append_XX(writer.Buffer);
}
}
namespace leaf {
// Original name unknown. Preserve the strict capacity comparison, the label
// truncation, and the CRC line overwritten before the following append.
I32 Format_Object_Diagnostics_XX(void* object,char* destination,I32 capacity,I32* used) {
    auto* self=static_cast<Object_Diagnostic_XX*>(object);
    Diagnostic_Writer_XX writer;
    writer.Destination=destination; writer.Capacity=capacity;
    writer.Append_XX(reimpl::at<const char>(0x14087a1d0));
    writer.Line_XX(0x14087a230,self->Object_ID);
    writer.Line_XX(0x14087a258,self->Type->Name.c_str());
    writer.Line_XX(0x14087a280,self->CRC);
    writer.Line_XX(0x14087a2a8,self->Owner);
    Format_Triple_XX(writer,0x14087a2d0,self->Position);
    Format_Hex_Triple_XX(writer,0x14087a300,self->Position);
    Format_Triple_XX(writer,0x14087a338,self->Facing);
    writer.Pointer_XX(0x14087a368,self->ParentContainerObject);
    writer.Integer_XX(0x14087a398,self->NumServicedBehaviors);
    writer.Boolean_XX(0x14087a3c0,self->Serviced);
    writer.Pointer_XX(0x14087a3d0,self->AttachParentObject);
    writer.Integer_XX(0x14087a3e8,self->AttachBoneIndex);
    writer.Float_XX(0x14087a3f8,self->Health);
    writer.Line_XX(0x14087a410);
    for(I32 i=0;i<self->Behavior_Count;++i) {
        if(i) writer.Append_XX(reimpl::at<const char>(0x14087a430));
        auto* behavior=static_cast<BehaviorClass*>(self->Behaviors[static_cast<std::int8_t>(i)]);
        if(behavior) {
            // BehaviorClass slot 8, Get_Name (shared behavior.hpp).
            const auto length=static_cast<I32>(std::strlen(behavior->Get_Name()));
            if(length<writer.Capacity-writer.Used) {
                behavior=static_cast<BehaviorClass*>(self->Behaviors[static_cast<std::int8_t>(i)]);
                const char* name=behavior->Get_Name();
                char* out=destination+std::strlen(destination);
                do { *out++=*name; } while(*name++);
                writer.Used+=length;
            }
        }
    }
    writer.Append_XX(reimpl::at<const char>(0x14087a229));
    if(self->Projectile) {
        writer.Append_XX(reimpl::at<const char>(0x14087a438));
        auto* projectile=self->Projectile;
        writer.Pointer_XX(0x14087a450,projectile->OriginalTargetObject);
        writer.Integer_XX(0x14087a468,projectile->OriginalTargetObjectHardPointIndex);
        writer.Pointer_XX(0x14087a490,projectile->MissileTargetObject);
        writer.Integer_XX(0x14087a4a8,projectile->MissileTargetObjectHardPointIndex);
        writer.Integer_XX(0x14087a4d0,projectile->WhoFiredMe);
        writer.Triple_XX(0x14087a4e0,projectile->MissileTargetInaccuracyOffset);
        writer.Float_XX(0x14087a528,projectile->RocketDistanceAlongSpline);
        writer.Triple_XX(0x14087a548,projectile->FireAtPosition);
        writer.Float_XX(0x14087a558,projectile->DamageAmount);
        writer.Boolean_XX(0x14087a568,projectile->PathRedirectedForMissileShield);
        writer.Float_XX(0x14087a588,projectile->RocketMaxFlightDistance);
        writer.Float_XX(0x14087a5a0,projectile->MaxTravelDistance);
        writer.Float_XX(0x14087a5b8,projectile->DistanceTravelled);
        writer.Triple_XX(0x14087a5d0,projectile->LastKnownVelocity);
        writer.Integer_XX(0x14087a5e8,projectile->MuzzleDelayExpires);
        writer.Triple_XX(0x14087a600,projectile->InitialFacing);
        writer.Integer_XX(0x14087a610,projectile->CreationFrame);
        writer.Integer_XX(0x14087a620,projectile->DamageTypeNameCRC);
        writer.Float_XX(0x14087a634,projectile->Speed);
        writer.Float_XX(0x14087a640,projectile->BombFallRate);
    }
    if(self->Targeting) {
        auto* targeting=self->Targeting;
        writer.Integer_XX(0x14087a650,targeting->TargetingState);
        writer.Integer_XX(0x14087a660,targeting->NextScanForTargetsFrame);
        writer.Integer_XX(0x14087a678,targeting->ProjectileRechargeCountdownFrames);
        writer.Integer_XX(0x14087a6a0,targeting->ProjectilePulseCountdown);
        writer.Integer_XX(0x14087a6c0,targeting->LastWeaponBehaviorServiceFrame);
        writer.Boolean_XX(0x14087a6e0,targeting->DirectUserAttackCommand);
        writer.Boolean_XX(0x14087a6f8,targeting->PursueTargetObject);
        writer.Boolean_XX(0x14087a710,targeting->SpaceObjectHasTurnedForTargeting);
        writer.Float_XX(0x14087a738,targeting->TargetingStickinessTimeThreshold);
    }
    if(self->Locomotor) {
        writer.Append_XX(reimpl::at<const char>(0x14087a760));
        auto* loco=self->Locomotor;
        const auto crc=reinterpret_cast<LocomotorDataPackClass*>(loco)->Checksum();
        writer.Format_XX(0x14087a778,crc);
        Format_Triple_XX(writer,0x14087a7a0,loco->Desired_Position);
        Format_Triple_XX(writer,0x14087a7d0,loco->Velocity);
        Format_Hex_Triple_XX(writer,0x14087a800,loco->Velocity);
        Format_Triple_XX(writer,0x14087a838,loco->Desired_Facing);
        writer.Line_XX(0x14087a868,static_cast<double>(loco->DesiredRoll));
        game_stl::String state;
        void* converter=*(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Locomotor_State));
        // Signature from call site 0x1404f0a38: rcx converter, rdx
        // caller-owned string output at rbp+0x460, r8d move-state key.
        using Get_State=game_stl::String*(*)(void*,game_stl::String*,I32);
        auto* state_name=(*static_cast<Get_State**>(converter))[5](converter,&state,loco->Move_State);
        writer.Format_XX(0x14087a890,state_name->c_str());
        game_stl::Tidy(&state);
        writer.Append_XX(writer.Buffer);
        writer.Line_XX(0x14087a8b8,static_cast<double>(loco->Throttle*100.0f));
        writer.Line_XX(0x14087a8e0,static_cast<double>(loco->Lateral_Brake));
        float speed=collision::Collision_Type_Speed(self->Type,nullptr);
        writer.Line_XX(0x14087a908,static_cast<double>(speed),Float_Bits_XX(speed));
        speed=Object_Type_Mode_Scale_OQ(self->Type,nullptr);
        writer.Line_XX(0x14087a938,static_cast<double>(speed),Float_Bits_XX(speed));
        for(I32 i=0;i<static_cast<I32>(loco->Paths.Last-loco->Paths.First);++i) {
            Path_Diagnostic_XX* path=static_cast<U64>(i)<static_cast<U64>(loco->Paths.Last-loco->Paths.First) ? loco->Paths.First+i : nullptr;
            if(!path) continue;
            writer.Line_XX(0x14087a968,i,path->Type);
            writer.Line_XX(0x14087a990,i,path->Collision_ID);
            I32 count=static_cast<I32>(path->Nodes.Last-path->Nodes.First);
            if(count>0) {
                --count;
                auto* node=reinterpret_cast<Path_Node_XX*>(reinterpret_cast<LocomotorSubObject*>(&path->Nodes)->Key_Or_Default(static_cast<std::uint32_t>(static_cast<std::uint32_t>(count))));
                const auto& pos=node->Position;
                writer.Line_XX(0x14087a9b8,count,static_cast<double>(pos.X),static_cast<double>(pos.Y),static_cast<double>(pos.Z));
                writer.Line_XX(0x14087a9e8,count,Float_Bits_XX(pos.X),Float_Bits_XX(pos.Y),Float_Bits_XX(pos.Z));
                const auto& face=node->Facing;
                writer.Line_XX(0x14087aa20,count,static_cast<double>(face.X),static_cast<double>(face.Y),static_cast<double>(face.Z));
                writer.Line_XX(0x14087aa50,count,Float_Bits_XX(face.X),Float_Bits_XX(face.Y),Float_Bits_XX(face.Z));
            }
        }
        writer.Format_XX(0x14087aa88);
        for(I32 i=0;i<static_cast<I32>(loco->Galactic_Path.Last-loco->Galactic_Path.First);++i) {
            // The original reuses the 0x20-byte string-output local as text.
            char node_text[32];
            Format_Narrow_Unbounded_Flagged_IY(node_text,"%s%d",reimpl::at<const char>(i ? 0x14087a430 : 0x1407ff8a8),loco->Galactic_Path.First[i]);
            char* out=writer.Buffer+std::strlen(writer.Buffer); const char* in=node_text;
            do { *out++=*in; } while(*in++);
        }
        { char* end=writer.Buffer+std::strlen(writer.Buffer); end[0]='\r'; end[1]='\n'; end[2]=0; }
        writer.Append_XX(writer.Buffer);
        writer.Integer_XX(0x14087aaa8,loco->MoveDelay);
        writer.Float_XX(0x14087aab4,loco->Lift);
        writer.Integer_XX(0x14087aac0,loco->PathfindCoordinateIndex);
        writer.Boolean_XX(0x14087aad8,loco->EnginesOnline);
        writer.Boolean_XX(0x14087aae8,loco->EnginesPermanentlyDisabled);
        writer.Integer_XX(0x14087ab08,loco->EngineReactivateFrame);
        // WalkROT is materialized as an immediate qword, with space padding.
        char walk_heading[30]; std::memset(walk_heading,' ',22); std::memcpy(walk_heading+22,"WalkROT",8);
        writer.Line_XX(0x14087a400,walk_heading,static_cast<double>(loco->WalkROT),Float_Bits_XX(loco->WalkROT));
        writer.Float_XX(0x14087ab20,loco->WalkSpeed);
        writer.Triple_XX(0x14087ab30,loco->BaseOffset);
        writer.Triple_XX(0x14087ab40,loco->FormationStagePoint);
        writer.Triple_XX(0x14087ab58,loco->JiggleOffset);
        writer.Float_XX(0x14087ab68,loco->ForwardDeviance);
        writer.Float_XX(0x14087ab78,loco->FormationSpeed);
        writer.Float_XX(0x14087ab88,loco->FormationYOffsetCoefficient);
        writer.Boolean_XX(0x14087aba8,loco->StartedFormationMove);
        writer.Boolean_XX(0x14087abc0,loco->IsFlipping);
        writer.Float_XX(0x14087abd0,loco->FacingLookAheadFrames);
        writer.Float_XX(0x14087abe8,loco->CurrentRoll);
        writer.Float_XX(0x14087abf8,loco->LateralVelocity);
        writer.Boolean_XX(0x14087ac08,loco->IsSuspended);
        writer.Integer_XX(0x14087ac18,loco->CurrentOffsetIndex);
        writer.Float_XX(0x14087ac30,loco->DesiredRoll);
        writer.Triple_XX(0x14087ac40,loco->DesiredPosForTurn);
        writer.Triple_XX(0x14087ac58,loco->BasePosition);
        writer.Triple_XX(0x14087ac68,loco->BaseFacing);
        writer.Triple_XX(0x14087ac78,loco->InterpolatedPosition);
        writer.Triple_XX(0x14087ac90,loco->InterpolatedFacing);
        Format_Matrix_XX(writer,0x14087aca8,loco->MatrixPrev);
        Format_Matrix_XX(writer,0x14087ace8,loco->MatrixBeforePrev);
    }
    if(self->Planet) {
        writer.Append_XX(reimpl::at<const char>(0x14087ad00));
        auto* planet=self->Planet;
        writer.Line_XX(0x14087ad18,static_cast<double>(planet->Allegiance),static_cast<double>(planet->Target_Allegiance));
        writer.Line_XX(0x14087ad40,planet->Fleets);
        writer.Line_XX(0x14087ad68,planet->Transports);
        writer.Line_XX(0x14087ad90,planet->Starbase);
        writer.Line_XX(0x14087adb8,planet->Ground_Base);
    }
    if(self->Fleet) {
        writer.Append_XX(reimpl::at<const char>(0x14087ade0));
        auto* fleet=self->Fleet;
        writer.Line_XX(0x14087adf8,fleet->Size);
        writer.Line_XX(0x14087ae18,static_cast<double>(fleet->Speed));
    }
    *used=writer.Used;
    return writer.Used;
}
REIMPL_REPLACE(0x1404eea10,leaf::Format_Object_Diagnostics_XX);
}
