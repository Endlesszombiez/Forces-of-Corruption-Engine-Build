#include "registry.hpp"
namespace engine::signals {
void Register_Generator(void* dispatcher,std::uintptr_t generator){
    struct Pair {std::uint64_t Key;std::uint32_t Index;std::uint32_t Padding;} pair{generator,0xffffffffU,0};
    foundation::IdentityInsertResult result;
    foundation::Insert_Identity_Dword(&static_cast<Registry_View*>(dispatcher)->Generators,&result,&pair);
}
void Unregister_Generator(void* dispatcher,std::uint64_t generator) noexcept {
    auto& map=static_cast<Registry_View*>(dispatcher)->Generators;foundation::IdentityNode* node;
    foundation::find_identity(&map,&node,&generator);
    if(node!=map.sentinel)foundation::erase_identity_range(&map,node,node->next);
}
}
