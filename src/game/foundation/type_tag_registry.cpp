#include "type_tag_registry.hpp"
#include "memory.hpp"
#include "string_container_cleanup.hpp"
#include "core/hook.hpp"
namespace foundation {
namespace {
struct Owner {Type_Tag_Tree Tree{};~Owner(){if(Tree.Head){Erase_String_Tree_Storage(Tree.Head->Parent,0x20,0x48);Deallocate(Tree.Head);}}};
Owner& State(){static Owner owner;return owner;}
}
Type_Tag_Tree& Type_Tags(){auto& tree=State().Tree;if(!tree.Head){auto* head=static_cast<Type_Tag_Node*>(Allocate(sizeof(Type_Tag_Node)));head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->IsNil=1;tree.Head=head;tree.Count=0;}return tree;}
void Initialize_Type_Tags(){Type_Tags();}
void Destroy_Type_Tags() noexcept {auto& tree=State().Tree;if(tree.Head){Erase_String_Tree_Storage(tree.Head->Parent,0x20,0x48);Deallocate(tree.Head);tree={};}}
std::int32_t& Type_Checksum_Depth() noexcept {static thread_local std::int32_t depth=0;return depth;}
std::int32_t& Type_Parse_Depth() noexcept {static thread_local std::int32_t depth=0;return depth;}
}
REIMPL_REPLACE(0x140017cd0,foundation::Initialize_Type_Tags);
