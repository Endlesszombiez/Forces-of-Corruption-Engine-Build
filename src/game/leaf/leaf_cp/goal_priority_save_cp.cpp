#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <bit>
#include "game/leaf/leaf_api.hpp"
namespace leaf {
// Existing recovered implementations, exported by the integration pass.
bool Vector_Contains_Pointer(void* self,std::uintptr_t value);
bool Write_Four_Dwords_In_Micro_Chunk(void* self,std::uint8_t flag,void* words);
}
namespace {
struct PriorityNodeCP { PriorityNodeCP* Next;PriorityNodeCP* Previous;void* Goal;std::int32_t Priority; };
struct PriorityOwnerCP { std::uint8_t Pad0[0x50];PriorityNodeCP* Head; };
struct SpatialNodeCP { std::uint32_t Bounds[4];SpatialNodeCP* First;SpatialNodeCP* Second;std::uint64_t Value; };
static_assert(offsetof(PriorityNodeCP,Goal)==0x10);
static_assert(offsetof(PriorityNodeCP,Priority)==0x18);
static_assert(offsetof(PriorityOwnerCP,Head)==0x50);
static_assert(offsetof(SpatialNodeCP,First)==0x10);
static_assert(offsetof(SpatialNodeCP,Second)==0x18);
static_assert(offsetof(SpatialNodeCP,Value)==0x20);
std::int32_t Negate_Priority_CP(std::int32_t value) {
    return std::bit_cast<std::int32_t>(0u-static_cast<std::uint32_t>(value));
}
void Update_Priority_CP(PriorityNodeCP* node,std::uint8_t positive,std::int32_t priority) {
    const auto current=node->Priority;
    if ((current<0 && priority>=Negate_Priority_CP(current)) || (current>0 && priority>=current))
        node->Priority=positive ? priority : Negate_Priority_CP(priority);
    else if (priority==-1) node->Priority=-1;
}
}
namespace leaf {
// Original names unknown. A zero current priority stays zero unless the new
// priority is -1; negation deliberately wraps for INT_MIN.
void Set_Pointer_Goal_Priorities_CP(void* object, void* goal, std::uint8_t positive, std::int32_t priority) {
    auto* self=static_cast<PriorityOwnerCP*>(object);
    for (auto* node=self->Head->Next;node!=self->Head;node=node->Next)
        if (Vector_Contains_Pointer(node->Goal,reinterpret_cast<std::uintptr_t>(goal)))
            Update_Priority_CP(node,positive,priority);
}
REIMPL_REPLACE(0x1406bb670, Set_Pointer_Goal_Priorities_CP);
void Set_Category_Goal_Priorities_CP(void* object, std::int32_t category, std::uint8_t positive, std::int32_t priority) {
    auto* self=static_cast<PriorityOwnerCP*>(object);
    for (auto* node=self->Head->Next;node!=self->Head;node=node->Next)
        if (static_cast<std::uint8_t>(leaf::Pointer_Records_Contain_ID_CV(node->Goal,category)))
            Update_Priority_CP(node,positive,priority);
}
REIMPL_REPLACE(0x1406bb710, Set_Category_Goal_Priorities_CP);
// All writer operations run even after failures. Child pointers are checked
// before their Begin_Chunk and reloaded afterwards for the recursive call.
std::uint8_t Save_Spatial_Tree_CP(void* object, ChunkWriterClass* writer) {
    auto* node=static_cast<SpatialNodeCP*>(object);
    std::uint8_t ok=writer->Begin_Chunk(0)&1;
    ok&=static_cast<std::uint8_t>(Write_Four_Dwords_In_Micro_Chunk(writer,1,node->Bounds));
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2));
    ok&=static_cast<std::uint8_t>(writer->Write(&node->Value,8,nullptr));
    ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    if (node->First) {
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(1));
        ok&=Save_Spatial_Tree_CP(node->First,writer);
        ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    if (node->Second) {
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(2));
        ok&=Save_Spatial_Tree_CP(node->Second,writer);
        ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x1406b5660, Save_Spatial_Tree_CP);
}
