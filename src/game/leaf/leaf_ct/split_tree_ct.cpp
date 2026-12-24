#include "leaf_api_ct.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>
namespace {
struct SplitTreeNodeCT {std::uint8_t BoundsAndKind[0x28];std::vector<std::uint32_t> Indices;SplitTreeNodeCT* Left;SplitTreeNodeCT* Right;};
static_assert(sizeof(SplitTreeNodeCT)==0x50 && offsetof(SplitTreeNodeCT,Indices)==0x28 && offsetof(SplitTreeNodeCT,Left)==0x40 && offsetof(SplitTreeNodeCT,Right)==0x48);
}
namespace leaf {
// Original name unknown. Non-polymorphic temporary spatial split tree cleanup.
void* Destroy_Split_Tree_Node_CT(void* self,std::uint32_t flags) {
    auto* node=static_cast<SplitTreeNodeCT*>(self);
    if(node->Left) {Destroy_Split_Tree_Node_CT(node->Left,1);node->Left=nullptr;}
    if(node->Right) {Destroy_Split_Tree_Node_CT(node->Right,1);node->Right=nullptr;}
    if(node->Indices.data()) {std::destroy_at(&node->Indices);std::construct_at(&node->Indices);}
    if(flags&1) reimpl::call<void>(0x140769c94,node,std::uint32_t{0x50});
    return self;
}
REIMPL_REPLACE(0x1401a49b0,Destroy_Split_Tree_Node_CT);
}
