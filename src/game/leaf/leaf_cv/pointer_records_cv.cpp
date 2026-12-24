#include "leaf_api_cv.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
namespace {
class UIReference { public: virtual void Slot0()=0; virtual void Release()=0; };
class UIContainer { public: virtual void Slot0()=0; virtual void Slot1()=0; virtual void Slot2()=0; virtual void Slot3()=0; virtual void Slot4()=0; virtual void Slot5()=0; virtual void Detach(UIReference*)=0; };
struct UIReferences { std::uint8_t Unknown00[0xfb8]; UIContainer* Container; std::uint8_t UnknownFc0[0x17e8]; DynamicVectorClass<UIReference*> References; };
static_assert(offsetof(UIReferences,References)==0x27a8);
static_assert(offsetof(UIReferences,Container)==0xfb8);
struct IndexedGroup { DynamicVectorClass<void*> Entries; std::uint8_t Unknown18[0x78]; };
static_assert(sizeof(IndexedGroup)==0x90);
struct IndexedPointers { std::uint8_t Unknown00[0x6e0]; IndexedGroup Groups[13]; };
static_assert(offsetof(IndexedPointers,Groups)==0x6e0);
struct IndexedEntry { void* Unknown00; void* Value; };
struct IDRecord { std::uint8_t Unknown00[0x28]; std::int32_t ID; };
static_assert(offsetof(IDRecord,ID)==0x28);
struct IDRecords { std::uint8_t Unknown00[0x10]; IDRecord** Begin; IDRecord** End; };
struct CategoryNode { CategoryNode* Left; CategoryNode* Parent; CategoryNode* Right; std::uint8_t Color; std::uint8_t Nil; std::uint16_t Unknown1a; std::int32_t Key; };
static_assert(offsetof(CategoryNode,Nil)==0x19);
static_assert(offsetof(CategoryNode,Key)==0x1c);
struct Categories { std::uint8_t Unknown00[0x90]; CategoryNode* Head; };
std::int32_t Increment(std::int32_t value) { return std::bit_cast<std::int32_t>(std::uint32_t(value)+1U); }
}
namespace leaf {
// Original names unknown. Detach can replace the storage; Release only clears
// the array captured immediately before that callback, matching native order.
void Clear_Detached_UI_References_CV(void* self) {
    auto* state=static_cast<UIReferences*>(self);
    std::size_t index=0;
    for(std::int32_t i=0;i<state->References.ActiveCount;i=Increment(i),++index) {
        state->Container->Detach(state->References.Vector[index]);
        auto** storage=state->References.Vector;
        if(auto* object=storage[index]) { object->Release(); storage[index]=nullptr; }
    }
    state->References.ActiveCount=0;
}
REIMPL_REPLACE(0x1402e9cb0,Clear_Detached_UI_References_CV);
void Append_Indexed_Pointer_CV(void* self,void* entry,std::int32_t index) {
    if(!static_cast<IndexedEntry*>(entry)->Value) return;
    if(index<0) index=0;
    if(index>12) index=12;
    auto* list=&static_cast<IndexedPointers*>(self)->Groups[index].Entries;
    auto count=list->ActiveCount;
    const auto capacity=list->VectorMax;
    if(count>=capacity) {
        auto growth=capacity/10;
        if(growth<10) growth=10;
        Resize_Pointer_Vector_BV(list,std::uint32_t(capacity)+std::uint32_t(growth),0,1);
        count=list->ActiveCount;
    }
    list->Vector[count]=entry;
    list->ActiveCount=Increment(list->ActiveCount);
}
REIMPL_REPLACE(0x14030adb0,Append_Indexed_Pointer_CV);
bool Pointer_Records_Contain_ID_CV(void* self,std::int32_t id) {
    auto* records=static_cast<IDRecords*>(self);
    const auto bytes=reinterpret_cast<std::uintptr_t>(records->End)-reinterpret_cast<std::uintptr_t>(records->Begin);
    const auto count=std::uint64_t(std::bit_cast<std::int64_t>(bytes)>>3);
    std::uint32_t i=0;
    if(count) do {
        if(records->Begin[i]->ID==id) return true;
        ++i;
    } while(i<count);
    return false;
}
REIMPL_REPLACE(0x14066efa0,Pointer_Records_Contain_ID_CV);
bool Object_Has_Category_CV(void* self,std::int32_t category) {
    auto* head=static_cast<Categories*>(self)->Head;
    auto* best=head;
    auto* node=head->Parent;
    while(!node->Nil) {
        if(node->Key<category) node=node->Right;
        else { best=node; node=node->Left; }
    }
    if(best->Nil || category<best->Key) best=head;
    return best!=head;
}
REIMPL_REPLACE(0x1406950a0,Object_Has_Category_CV);
}
