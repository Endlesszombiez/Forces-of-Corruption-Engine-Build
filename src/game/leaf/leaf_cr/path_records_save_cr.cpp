#include "leaf_api_cr.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <bit>
#include "game/statics/tiny_templates.hpp"
namespace {
struct ComparableRecordCR { float First[7];float Middle[4];std::uint32_t Bits;float Last; };
static_assert(sizeof(ComparableRecordCR)==0x34);
static_assert(offsetof(ComparableRecordCR,Bits)==0x2c);
struct RecordSequenceCR { std::uintptr_t Begin,End,Capacity;std::uint8_t Pad18[0x18];std::uint32_t FirstValue,SecondValue; };
static_assert(offsetof(RecordSequenceCR,FirstValue)==0x30);
static_assert(offsetof(RecordSequenceCR,SecondValue)==0x34);
struct MovableRecordCR { std::uint32_t First[10];std::uint64_t Pointers[2];std::uint32_t Last[9];std::uint8_t Flags[8]; };
static_assert(sizeof(MovableRecordCR)==0x68);
static_assert(offsetof(MovableRecordCR,Pointers)==0x28);
static_assert(offsetof(MovableRecordCR,Last)==0x38);
static_assert(offsetof(MovableRecordCR,Flags)==0x5c);
struct MoveRangeCR { MovableRecordCR* Begin;MovableRecordCR* End;MovableRecordCR* Capacity; };
struct PointerRangeCR { void** Begin;void** End;void** Capacity; };
struct IntrusiveNodeCR { IntrusiveNodeCR* Next;IntrusiveNodeCR* Previous;void* Unknown10;std::uintptr_t EmbeddedObject; };
struct IntrusiveListCR { void* Unknown0;IntrusiveNodeCR Head;std::uint64_t Unknown28;std::uint32_t Value; };
static_assert(offsetof(IntrusiveListCR,Head)==8);
static_assert(offsetof(IntrusiveListCR,Head)+offsetof(IntrusiveNodeCR,Previous)==0x10);
static_assert(offsetof(IntrusiveListCR,Value)==0x30);
}
namespace leaf {
// Field+2c is compared as bits while the twelve other components use ordered
// float equality; a NaN in a float component makes even self-comparison false.
bool Path_Record_Sequences_Equal_CR(const void* object,const void* other) {
    auto* self=static_cast<const RecordSequenceCR*>(object);
    auto* rhs=static_cast<const RecordSequenceCR*>(other);
    if (static_cast<std::int64_t>(self->End-self->Begin)/0x34 != static_cast<std::int64_t>(rhs->End-rhs->Begin)/0x34) return false;
    auto* left=reinterpret_cast<const ComparableRecordCR*>(self->Begin);
    auto* right=reinterpret_cast<const ComparableRecordCR*>(rhs->Begin);
    auto* end=reinterpret_cast<const ComparableRecordCR*>(self->End);
    for (;left!=end;++left,++right) {
        for (std::size_t i=0;i<7;++i) if (left->First[i]!=right->First[i]) return false;
        if (left->Bits!=right->Bits) return false;
        if (left->Middle[2]!=right->Middle[2] || left->Middle[3]!=right->Middle[3] || left->Middle[0]!=right->Middle[0] || left->Middle[1]!=right->Middle[1] || left->Last!=right->Last) return false;
    }
    return self->FirstValue==rhs->FirstValue && self->SecondValue==rhs->SecondValue;
}
REIMPL_REPLACE(0x14040ded0,Path_Record_Sequences_Equal_CR);
// The final four padding bytes of each 104-byte record are deliberately not
// copied. Native assignment copies the fields individually in this order.
void** Erase_Path_Record_CR(void* object,void** result,void* position) {
    auto* self=static_cast<MoveRangeCR*>(object);
    auto* first=static_cast<MovableRecordCR*>(position);
    auto* next=first+1;
    auto* end=self->End;
    if (next!=end) {
        auto* destination=first;
        do {
            for (std::size_t i=0;i<10;++i) destination->First[i]=next->First[i];
            destination->Pointers[0]=next->Pointers[0];destination->Pointers[1]=next->Pointers[1];
            for (std::size_t i=0;i<9;++i) destination->Last[i]=next->Last[i];
            for (std::size_t i=0;i<8;++i) destination->Flags[i]=next->Flags[i];
            ++destination;++next;
        } while (next!=end);
        end=self->End;
    }
    auto* newEnd=end-1;
    *result=position;
    self->End=newEnd;
    return result;
}
REIMPL_REPLACE(0x140425ac0,Erase_Path_Record_CR);
// The native no-op 0x1401fed10 (tiny::Do_Nothing) was called with context, flags and the entry; all
// chunk operations accumulate failures without short-circuiting.
std::uint8_t Save_Pointer_Range_CR(ChunkWriterClass* writer,void* object,std::uint32_t chunk,void* context,std::uint32_t flags) {
    static_cast<void>(context);
    static_cast<void>(flags);
    auto* range=static_cast<PointerRangeCR*>(object);
    auto remaining=static_cast<std::uint32_t>(static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(range->End)-reinterpret_cast<std::uintptr_t>(range->Begin))>>3);
    std::uint8_t ok=writer->Begin_Chunk(chunk)&1;
    for (std::uint64_t offset=0;remaining;--remaining,offset+=8) {
        void* entry=*reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(range->Begin)+offset);
        if (entry) tiny::Do_Nothing();
        ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));
        ok&=static_cast<std::uint8_t>(writer->Write(reinterpret_cast<std::uint8_t*>(range->Begin)+offset,8,nullptr));
        ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    return static_cast<std::uint8_t>(writer->End_Chunk())&ok;
}
REIMPL_REPLACE(0x14040a790,Save_Pointer_Range_CR);
std::uint8_t Save_Intrusive_Object_List_CR(ChunkWriterClass* writer,void* object,void* context,std::uint32_t flags) {
    static_cast<void>(context);
    static_cast<void>(flags);
    if (!object) return 1;
    auto* list=static_cast<IntrusiveListCR*>(object);
    const auto value=list->Value;
    auto* node=list->Head.Previous;
    std::uint8_t ok=writer->Begin_Micro_Chunk(6)&1;
    ok&=static_cast<std::uint8_t>(writer->Write(&value,4,nullptr));
    ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    while (node!=&list->Head) {
        const auto pointer=node->EmbeddedObject;
        auto* entry=pointer ? reinterpret_cast<void*>(pointer-0x18) : nullptr;
        tiny::Do_Nothing();
        ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(5));
        ok&=static_cast<std::uint8_t>(writer->Write(&entry,8,nullptr));
        ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        node=node->Previous;
    }
    return ok;
}
REIMPL_REPLACE(0x1404f98a0,Save_Intrusive_Object_List_CR);
}
