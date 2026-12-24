#include "collision_common.hpp"
namespace collision {
// Vtable slot 2 (+0x10): interface query with an id.
void* Query_Interface(void* object, std::int32_t id) {
    using Query = void* (*)(void*, std::int32_t);
    Query query = reinterpret_cast<Query>((*static_cast<void***>(object))[2]);
    return query(object, id);
}

}
