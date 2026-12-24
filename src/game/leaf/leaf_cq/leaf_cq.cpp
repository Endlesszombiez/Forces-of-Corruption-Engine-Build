#include "game/config/game_constants.hpp"
#include "game/foundation/string_case.hpp"
#include "leaf_api_cq.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <xmmintrin.h>

namespace leaf {
std::int32_t Find_First_Mask_Hit(void* self, std::uint64_t mask); // 0x1402c7bb0
std::int32_t Find_Last_Mask_Hit(void* self, std::uint64_t mask); // 0x1402c8480
}
namespace {
struct Bounds { float CenterX,CenterY,CenterZ,ExtentX,ExtentY,ExtentZ; };
struct Bounded { std::uint8_t Unknown00[0xa8]; Bounds Box; };
static_assert(sizeof(Bounds)==0x18);
static_assert(offsetof(Bounded,Box)==0xa8);
struct PlayerEffects { std::uint8_t Unknown00[0x300]; DynamicVectorClass<void*> Applied, Removed; };
static_assert(offsetof(PlayerEffects,Applied)==0x300);
static_assert(offsetof(PlayerEffects,Removed)==0x318);
struct SelectionStyle { std::uint8_t Unknown00[0x3e2]; std::uint8_t Flags,Unknown3e3,Mode; };
static_assert(offsetof(SelectionStyle,Flags)==0x3e2);
static_assert(offsetof(SelectionStyle,Mode)==0x3e4);
struct SelectionItem { std::uint8_t Unknown00[0x14]; float Offset; std::uint8_t Unknown18[0x18]; float Scale; std::uint8_t Unknown34[0x1c]; };
static_assert(offsetof(SelectionItem,Offset)==0x14);
static_assert(offsetof(SelectionItem,Scale)==0x30);
static_assert(sizeof(SelectionItem)==0x50);
struct Selection {
    std::uint8_t Unknown00[0x80]; SelectionStyle* Style;
    std::uint8_t Unknown88[0x58]; SelectionItem* Items;
    std::uint8_t Unknowne8[0x1f0]; float Delay;
    std::int32_t Current,Previous,Count;
    std::uint8_t Unknown2e8[8]; float Fraction,Offset,Range;
};
static_assert(offsetof(Selection,Style)==0x80);
static_assert(offsetof(Selection,Items)==0xe0);
static_assert(offsetof(Selection,Delay)==0x2d8);
static_assert(offsetof(Selection,Current)==0x2dc);
static_assert(offsetof(Selection,Previous)==0x2e0);
static_assert(offsetof(Selection,Count)==0x2e4);
static_assert(offsetof(Selection,Fraction)==0x2f0);
static_assert(offsetof(Selection,Offset)==0x2f4);
static_assert(offsetof(Selection,Range)==0x2f8);
struct Vector3Bits { std::uint32_t X,Y,Z; };
static_assert(sizeof(Vector3Bits)==0xc);
struct SoundOverride { std::uint8_t Unknown00[0x40]; void* Type; void* Sound; };
static_assert(offsetof(SoundOverride,Type)==0x40);
static_assert(offsetof(SoundOverride,Sound)==0x48);
static_assert(sizeof(SoundOverride)==0x50);
struct SoundType { std::uint8_t Unknown00[0x1538]; SoundOverride* Begin; SoundOverride* End; };
static_assert(offsetof(SoundType,Begin)==0x1538);
static_assert(offsetof(SoundType,End)==0x1540);
struct NamedTags { std::uint8_t Unknown00[0x6d0]; DynamicVectorClass<std::string> Tags; };
static_assert(offsetof(NamedTags,Tags)==0x6d0);
struct RankedType { std::uint8_t Unknown00[0x1648]; std::uint64_t Mask; std::uint8_t Unknown1650[0x10]; std::int32_t Priority; };
static_assert(offsetof(RankedType,Mask)==0x1648);
static_assert(offsetof(RankedType,Priority)==0x1660);
struct RankedObject { std::uint8_t Unknown00[0x298]; RankedType* Type; };
static_assert(offsetof(RankedObject,Type)==0x298);
struct RankedList { std::uint8_t Unknown00[0x20]; RankedObject** Items; std::int32_t Count; };
static_assert(offsetof(RankedList,Items)==0x20);
static_assert(offsetof(RankedList,Count)==0x28);
__declspec(noinline) float Ordered_Multiply(float left,float right) {
    return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(left),_mm_set_ss(right)));
}
std::int32_t Increment(std::int32_t x) { return std::bit_cast<std::int32_t>(std::uint32_t(x)+1U); }
bool Append(DynamicVectorClass<void*>& vector,void* value) {
    auto count=vector.ActiveCount;
    const auto capacity=vector.VectorMax;
    if(count>=capacity) {
        const auto step=capacity/10<10 ? 10 : capacity/10;
        leaf::Resize_Pointer_Vector_BV(&vector,std::uint32_t(capacity)+std::uint32_t(step),0,1);
        count=vector.ActiveCount;
    }
    vector.Vector[count]=value;
    vector.ActiveCount=Increment(vector.ActiveCount);
    return true;
}
template<bool Maximum>
void* Ranked(void* self,std::int32_t* mask_rank,std::int32_t* priority) {
    auto* list=static_cast<RankedList*>(self);
    std::int32_t best_rank=-1,best_priority=-1;
    *mask_rank=-1; *priority=-1;
    RankedObject* best=nullptr;
    for(std::int32_t i=0;i<list->Count;i=Increment(i)) {
        auto* object=list->Items[i];
        auto* type=object->Type;
        const auto mask=type->Mask;
        if(!mask) continue;
        const auto value=type->Priority;
        const auto rank=Maximum ? leaf::Find_Last_Mask_Hit(engine::config::Game_Constants_Field<void,0x0>(),mask)
                                : leaf::Find_First_Mask_Hit(engine::config::Game_Constants_Field<void,0x0>(),mask);
        if(rank<0) continue;
        if(best_rank==-1 || (Maximum ? rank>best_rank : rank<best_rank)) best_rank=rank;
        else if(best_priority!=-1 && (Maximum ? value<=best_priority : value>=best_priority)) continue;
        // Native secondary priority may select an object with a worse mask rank;
        // in that case best_rank deliberately remains the earlier rank.
        best=object; best_priority=value;
    }
    if(best) { *mask_rank=best_rank; *priority=best_priority; }
    return best;
}
}
namespace leaf {
// Original names unknown throughout this recovery group.
void Copy_Renderable_Bounds_CQ(const void* self,void* output) {
    if(!self || !output) return;
    const auto* object=static_cast<const Bounded*>(self);
    auto* box=static_cast<Bounds*>(output);
    box->CenterX=object->Box.CenterX; box->CenterY=object->Box.CenterY; box->CenterZ=object->Box.CenterZ;
    box->ExtentX=object->Box.ExtentX; box->ExtentY=object->Box.ExtentY; box->ExtentZ=object->Box.ExtentZ;
}
REIMPL_REPLACE(0x14013e960,Copy_Renderable_Bounds_CQ);
bool Append_Removed_Effect_CQ(void* self,void* effect) {
    return Append(static_cast<PlayerEffects*>(self)->Removed,effect);
}
REIMPL_REPLACE(0x14027f480,Append_Removed_Effect_CQ);
bool Append_Applied_Effect_CQ(void* self,void* effect) {
    return Append(static_cast<PlayerEffects*>(self)->Applied,effect);
}
REIMPL_REPLACE(0x14027f4f0,Append_Applied_Effect_CQ);
void Change_Selection_Index_CQ(void* self,std::int32_t index) {
    auto* selection=static_cast<Selection*>(self);
    const auto old=selection->Current;
    if(index==old) return;
    const auto count=selection->Count;
    auto* style=selection->Style;
    auto current=index<0 ? 0 : index;
    const auto last=std::bit_cast<std::int32_t>(std::uint32_t(count)-1U);
    if(current>=count) current=last;
    const auto mode=style ? style->Mode : 0;
    selection->Previous=old; selection->Current=current;
    if(style && (mode&0x20)) {
        const float fraction=float(current)/float(last);
        const float range=selection->Range;
        selection->Fraction=fraction;
        auto* items=selection->Items;
        const float scaled=Ordered_Multiply(fraction,selection->Range);
        selection->Offset=((range-scaled)*items[current].Scale)/2.0f; // .rdata 1408007d4
        items[current].Offset=scaled;
        style=selection->Style;
    }
    selection->Delay=style && (style->Flags&0x10) && !(style->Mode&0x20) ? 0.1f : 0.0f;
}
REIMPL_REPLACE(0x140351990,Change_Selection_Index_CQ);

void* Select_Override_Sound_CQ(void* self,void* type,void* object) {
    if(!type) return nullptr;
    auto* sounds=static_cast<SoundType*>(self);
    auto* begin=sounds->Begin;
    const auto count=std::uint32_t((sounds->End-begin));
    for(std::uint32_t i=0;i<count;++i)
        if(begin[i].Type==type && begin[i].Sound) return begin[i].Sound;
    return Select_Type_Sound_CI(self,object);
}
REIMPL_REPLACE(0x140373820,Select_Override_Sound_CQ);
bool Has_Named_Tag_CQ(void* self,const void* tag) {
    auto* object=static_cast<NamedTags*>(self);
    const auto* name=static_cast<const std::string*>(tag);
    const auto count=object->Tags.ActiveCount;
    for(std::int64_t i=0;i<count;++i)
        if(foundation::Compare_Case_Insensitive(name->c_str(),object->Tags.Vector[i].c_str())==0) return true;
    return false;
}
REIMPL_REPLACE(0x140374c80,Has_Named_Tag_CQ);
void* Select_Minimum_Ranked_Object_CQ(void* self,std::int32_t* rank,std::int32_t* priority) {
    return Ranked<false>(self,rank,priority);
}
REIMPL_REPLACE(0x14037a4c0,Select_Minimum_Ranked_Object_CQ);
void* Select_Maximum_Ranked_Object_CQ(void* self,std::int32_t* rank,std::int32_t* priority) {
    return Ranked<true>(self,rank,priority);
}
REIMPL_REPLACE(0x14037a5c0,Select_Maximum_Ranked_Object_CQ);
}
