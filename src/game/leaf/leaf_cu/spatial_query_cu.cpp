#include "leaf_api_cu.hpp"
#include "game/render/cull_queries.hpp"
namespace leaf {
void Build_Frustum_Query_Chain_CU(void* object,const void* planes) {engine::graphics::Build_Cull_Frustum_Chain(object,planes);}
}
