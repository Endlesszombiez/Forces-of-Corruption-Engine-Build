#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "core/hook.hpp"
namespace {
using TreeNode=foundation::StringTreeLinks;
struct Tree {TreeNode* Head;std::uint64_t Size;};
struct TreePosition {TreeNode* Parent;std::uint32_t Side;};
void Rotate_Left(Tree* tree, TreeNode* node) {
    auto* child=node->Right; node->Right=child->Left;
    if(!child->Left->IsNil) child->Left->Parent=node;
    child->Parent=node->Parent;
    if(node==tree->Head->Parent) tree->Head->Parent=child;
    else if(node==node->Parent->Left) node->Parent->Left=child;
    else node->Parent->Right=child;
    child->Left=node; node->Parent=child;
}
void Rotate_Right(Tree* tree, TreeNode* node) {
    auto* child=node->Left; node->Left=child->Right;
    if(!child->Right->IsNil) child->Right->Parent=node;
    child->Parent=node->Parent;
    if(node==tree->Head->Parent) tree->Head->Parent=child;
    else if(node==node->Parent->Right) node->Parent->Right=child;
    else node->Parent->Left=child;
    child->Right=node; node->Parent=child;
}
}
namespace leaf {
void* Insert_Tree_Node_QI(void* self, const void* location, void* value) {
    auto* tree=static_cast<Tree*>(self); auto* pos=static_cast<const TreePosition*>(location); auto* added=static_cast<TreeNode*>(value);
    ++tree->Size; auto* head=tree->Head; added->Parent=pos->Parent;
    if(pos->Parent==head) { head->Left=added; head->Parent=added; head->Right=added; added->Color=1; return added; }
    if(pos->Side==0) { pos->Parent->Right=added; if(pos->Parent==head->Right) head->Right=added; }
    else { pos->Parent->Left=added; if(pos->Parent==head->Left) head->Left=added; }
    auto* node=added;
    while(node->Parent->Color==0) {
        auto* parent=node->Parent; auto* grand=parent->Parent;
        if(parent==grand->Left) {
            auto* uncle=grand->Right;
            if(uncle->Color==0) { parent->Color=1; uncle->Color=1; grand->Color=0; node=grand; }
            else { if(node==parent->Right) { node=parent; Rotate_Left(tree,node); } node->Parent->Color=1; node->Parent->Parent->Color=0; Rotate_Right(tree,node->Parent->Parent); }
        } else {
            auto* uncle=grand->Left;
            if(uncle->Color==0) { parent->Color=1; uncle->Color=1; grand->Color=0; node=grand; }
            else { if(node==parent->Left) { node=parent; Rotate_Right(tree,node); } node->Parent->Color=1; node->Parent->Parent->Color=0; Rotate_Left(tree,node->Parent->Parent); }
        }
    }
    head->Parent->Color=1; return added;
}
REIMPL_REPLACE(0x14004fe80,leaf::Insert_Tree_Node_QI);

}
