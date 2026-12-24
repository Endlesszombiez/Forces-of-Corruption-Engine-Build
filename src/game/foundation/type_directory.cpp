#include "type_directory.hpp"
#include "type_directory_lifetime.hpp"
namespace foundation {
namespace {
struct Owner {Type_Directory_Storage Storage{};bool Ready=false;~Owner(){if(Ready)Destroy_Type_Directory_Storage(&Storage);}};
Owner& State(){static Owner owner;return owner;}
}
Type_Directory_Storage& Type_Directory(){auto& owner=State();if(!owner.Ready){try{Initialize_Type_Directory_Storage(&owner.Storage);}catch(...){if(owner.Storage.ByKey.Head)Destroy_Type_Directory_Tree(&owner.Storage.ByKey);DeleteCriticalSection(&owner.Storage.Lock);owner.Storage={};throw;}owner.Ready=true;}return owner.Storage;}
const Type_Directory_Storage* Peek_Type_Directory() noexcept{auto& owner=State();return owner.Ready?&owner.Storage:nullptr;}
void Initialize_Type_Directory(){Type_Directory();}
void Destroy_Type_Directory(){auto& owner=State();if(owner.Ready){Destroy_Type_Directory_Storage(&owner.Storage);owner.Storage={};owner.Ready=false;}}
void* Type_Directory_Data(){return &Type_Directory();}
void* Find_Type_Directory_Key(void* directory,std::uint32_t key) noexcept {auto* tree=reinterpret_cast<Type_Directory_Tree*>(static_cast<std::uint8_t*>(directory)+0x40);auto* head=tree->Head;auto* node=head->Parent;while(!node->Nil){if(key<node->Key)node=node->Left;else if(node->Key<key)node=node->Right;else return node->Value;}return nullptr;}
std::int32_t Type_Directory_Count(void* directory) noexcept {return static_cast<Type_Directory_Storage*>(directory)->Types.Count;}
void* Type_Directory_Element(void* directory,std::int32_t index) noexcept {auto& types=static_cast<Type_Directory_Storage*>(directory)->Types;return index<0||index>=types.Count?nullptr:static_cast<void**>(types.Data)[index];}
}
