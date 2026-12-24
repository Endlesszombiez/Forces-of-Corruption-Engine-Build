#include "core/hook.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "task_sort.hpp"
#include "float_partition.hpp"
#include <cstring>
#include <utility>
namespace engine::graphics {
namespace {
struct SortKey { std::uint8_t Pad0[0x5c]; std::uint32_t Key; };
struct SortObject { std::uint8_t Pad0[0x18]; SortKey* Type; };
static_assert(offsetof(SortKey,Key)==0x5c);
static_assert(offsetof(SortObject,Type)==0x18);
std::uint32_t Object_Key_VL(void* p) {return static_cast<SortObject*>(p)->Type->Key;}
void Adjust_Object_Heap_VL(void** first,std::int64_t hole,std::int64_t count,void* value) {
    const auto top=hole, bottom=(count-1)>>1;
    while(hole<bottom) {
        const auto child=hole*2+2-(Object_Key_VL(first[hole*2+2])<Object_Key_VL(first[hole*2+1]) ? 1:0);
        first[hole]=first[child]; hole=child;
    }
    if(hole==bottom && !(count&1)) {first[hole]=first[count-1];hole=count-1;}
    while(top<hole) {
        const auto parent=(hole-1)>>1;
        if(Object_Key_VL(value)<=Object_Key_VL(first[parent])) break;
        first[hole]=first[parent]; hole=parent;
    }
    first[hole]=value;
}
struct SortObject_WF {std::uint8_t Pad[0x28];float Weight;};static_assert(offsetof(SortObject_WF,Weight)==0x28);
struct Partition_WF {SortObject_WF** First;SortObject_WF** Last;};static_assert(sizeof(Partition_WF)==0x10);
void Sift_Minimum_WF(SortObject_WF** first,std::int64_t top,std::int64_t count,SortObject_WF* saved){
    auto hole=top;const auto lastParent=(count-1)>>1;
    while(hole<lastParent){auto child=hole*2+1;if(!(first[child+1]->Weight>first[child]->Weight))++child;first[hole]=first[child];hole=child;}
    if(hole==lastParent && (count&1)==0){first[hole]=first[count-1];hole=count-1;}
    while(hole>top){auto parent=(hole-1)>>1;if(saved->Weight>=first[parent]->Weight)break;first[hole]=first[parent];hole=parent;}
    first[hole]=saved;
}
struct Pointer_Sort_Object_KV { std::uint8_t Pad[0x28]; float Key; };
static_assert(offsetof(Pointer_Sort_Object_KV,Key)==0x28);
void Pointer_Triple(Pointer_Sort_Object_KV** a, Pointer_Sort_Object_KV** b, Pointer_Sort_Object_KV** c) {
    if (!((*a)->Key >= (*b)->Key)) std::swap(*a, *b);
    if (!((*b)->Key >= (*c)->Key)) {
        std::swap(*b, *c);
        if (!((*a)->Key >= (*b)->Key)) std::swap(*a, *b);
    }
}

using SortItem=SortObject;
std::uint32_t Key(SortItem* item){return Object_Key_VL(item);}
void Swap(SortItem** a,SortItem** b){auto* value=*a;*a=*b;*b=value;}
struct PointerRange{SortItem** First;SortItem** Last;};
}
void Sort_Three_Object_Keys(void* raw_first,void* raw_second,void* raw_third) {
 auto** first=static_cast<SortItem**>(raw_first);auto** second=static_cast<SortItem**>(raw_second);auto** third=static_cast<SortItem**>(raw_third);
    SortItem* middle = *second;
    if (Object_Key_VL(middle) < Object_Key_VL(*first)) {
        *second = *first;
        *first = middle;
        middle = *second;
    }
    SortItem* last = *third;
    if (Object_Key_VL(last) < Object_Key_VL(middle)) {
        *third = middle;
        *second = last;
        if (Object_Key_VL(last) < Object_Key_VL(*first)) {
            *second = *first;
            *first = last;
        }
    }
}
void* Partition_Object_Keys(void* result,void* begin,void* end,std::uint8_t /*predicate*/) {
    auto* out=static_cast<PointerRange*>(result); auto** first=static_cast<SortItem**>(begin); auto** last=static_cast<SortItem**>(end); auto** mid=first+(last-first)/2;
    const auto sort3=Sort_Three_Object_Keys;
    if(last-first-1>40) { const auto step=(last-first)/8; sort3(first,first+step,first+step*2); sort3(mid-step,mid,mid+step); sort3(last-1-step*2,last-1-step,last-1); sort3(first+step,mid,last-1-step); }
    else sort3(first,mid,last-1);
    auto** equal_first=mid; auto** equal_last=mid+1;
    while(first<equal_first && Key(equal_first[-1])==Key(*equal_first)) --equal_first;
    while(equal_last<last && Key(*equal_last)==Key(*equal_first)) ++equal_last;
    auto** right=equal_last; auto** left=equal_first;
    for(;;) {
        for(;right<last;++right) {
            const auto pivot=Key(*equal_first),value=Key(*right);
            if(pivot<value) continue; if(value<pivot) break;
            if(equal_last!=right) Swap(equal_last,right); ++equal_last;
        }
        for(;first<left;--left) {
            auto** previous=left-1; const auto value=Key(*previous),pivot=Key(*equal_first);
            if(value<pivot) continue; if(pivot<value) break;
            --equal_first; if(equal_first!=previous) Swap(equal_first,previous);
        }
        if(left==first && right==last) { out->First=equal_first; out->Last=equal_last; return result; }
        if(left==first) {
            if(equal_last!=right) Swap(equal_first,equal_last); ++equal_last; Swap(equal_first,right); ++equal_first; ++right;
        } else if(right==last) {
            --left; --equal_first;
            if(left!=equal_first) { Swap(left,equal_first); --equal_last; Swap(equal_first,equal_last); }
            else { --equal_last; Swap(equal_first,equal_last); }
        } else { --left; Swap(right,left); ++right; }
    }
}
void Sort_Object_Keys(void** first,void** last,std::int64_t budget,std::uint8_t predicate) {
    while(last-first>32) {
        if(budget<1) {
            const auto count=last-first;
            for(auto i=count/2;i>0;) {--i;void* value=first[i];Adjust_Object_Heap_VL(first,i,count,value);}
            if(count<2) return;
            auto* end=last-1;
            do {
                void* value=*end; *end=*first;
                Adjust_Object_Heap_VL(first,0,end-first,value); --end;
            } while(end-first+1>=2);
            return;
        }
        void** split[2];
        Partition_Object_Keys(split,first,last,predicate);
        budget=(budget>>1)+(budget>>2);
        if(split[0]-first<last-split[1]) {Sort_Object_Keys(first,split[0],budget,predicate);first=split[1];}
        else {Sort_Object_Keys(split[1],last,budget,predicate);last=split[0];}
    }
    if(first==last) return;
    for(auto* it=first+1;it!=last;++it) {
        void* value=*it; const auto key=Object_Key_VL(value);
        if(key<Object_Key_VL(*first)) {std::memmove(first+1,first,static_cast<std::size_t>(it-first)*8);*first=value;}
        else {
            auto* hole=it; void* prev=hole[-1];
            if(key<Object_Key_VL(prev)) do {
                --hole; hole[1]=prev; prev=hole[-1];
            } while(Object_Key_VL(value)<Object_Key_VL(prev));
            *hole=value;
        }
    }
}
void Median_Descending_Objects(void* first, void* middle, void* last) {
    auto* a = static_cast<Pointer_Sort_Object_KV**>(first);
    auto* b = static_cast<Pointer_Sort_Object_KV**>(middle);
    auto* c = static_cast<Pointer_Sort_Object_KV**>(last);
    const auto distance = c - a;
    if (distance > 40) {
        const auto step = (distance + 1) >> 3;
        Pointer_Triple(a, a + step, a + step * 2);
        Pointer_Triple(b - step, b, b + step);
        Pointer_Triple(c - step * 2, c - step, c);
        Pointer_Triple(a + step, b, c - step);
    } else Pointer_Triple(a, b, c);
}

void* Partition_Descending_Objects(void* result,void* first,void* last){
 using namespace sorting_detail;
 return Partition_Equal_LI<Partition_Order_LI::Descending>(result,static_cast<Partition_Object_LI**>(first),static_cast<Partition_Object_LI**>(last),Median_Descending_Objects);
}
void Sort_Descending_Objects(void* begin,void* end,std::int64_t budget,std::uint8_t tag){
    auto** first=static_cast<SortObject_WF**>(begin);auto** last=static_cast<SortObject_WF**>(end);
    while(last-first>32){if(budget>0){Partition_WF partition;Partition_Descending_Objects(&partition,first,last);budget=(budget>>1)+(budget>>2);
            if(partition.First-first<last-partition.Last){Sort_Descending_Objects(first,partition.First,budget,tag);first=partition.Last;}else{Sort_Descending_Objects(partition.Last,last,budget,tag);last=partition.First;}}
        else {const auto count=last-first;for(auto parent=count/2;parent>0;){--parent;auto* saved=first[parent];Sift_Minimum_WF(first,parent,count,saved);}
            for(auto remaining=count;remaining>=2;){--remaining;auto* saved=first[remaining];first[remaining]=first[0];Sift_Minimum_WF(first,0,remaining,saved);}return;}}
    if(first==last)return;
    for(auto** current=first+1;current!=last;++current){auto* saved=*current;auto** destination=current;
        if(saved->Weight>(*first)->Weight){std::memmove(first+1,first,static_cast<std::size_t>(current-first)*8);*first=saved;}
        else {auto** previous=current-1;if(saved->Weight>(*previous)->Weight){do{*destination=*previous;destination=previous;--previous;}while(!((*previous)->Weight>=saved->Weight));}*destination=saved;}}
}
}

namespace leaf {
void* Partition_Descending_Objects_LI(void* result,void* first,void* last){return engine::graphics::Partition_Descending_Objects(result,first,last);}
REIMPL_REPLACE(0x140184ce0, leaf::Partition_Descending_Objects_LI);
void Median_Descending_Pointers_KV(void* first,void* middle,void* last){engine::graphics::Median_Descending_Objects(first,middle,last);}
REIMPL_REPLACE(0x140184b20, leaf::Median_Descending_Pointers_KV);
void Sort_Descending_Objects_WF(void* first,void* last,std::int64_t budget,std::uint8_t tag){engine::graphics::Sort_Descending_Objects(first,last,budget,tag);}
REIMPL_REPLACE(0x140185000,leaf::Sort_Descending_Objects_WF);
void Sort_Object_Keys_VL(void** first,void** last,std::int64_t budget,std::uint8_t predicate){engine::graphics::Sort_Object_Keys(first,last,budget,predicate);}
REIMPL_REPLACE(0x1401b0eb0,leaf::Sort_Object_Keys_VL);
void* Partition_By_Object_Key_QI(void* result,void* first,void* last,std::uint8_t predicate){return engine::graphics::Partition_Object_Keys(result,first,last,predicate);}
REIMPL_REPLACE(0x1401b0c20,leaf::Partition_By_Object_Key_QI);
}
REIMPL_REPLACE(0x1401b0ba0,engine::graphics::Sort_Three_Object_Keys);
