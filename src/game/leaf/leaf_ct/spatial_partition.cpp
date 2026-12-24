#include "game/render/cull_queries.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
namespace leaf {
// Original class names unknown; node layout is the tree's bounding box and child/vector fields.
void Build_Bounds_Query_Chain_CT(void* object,const void* query) {engine::graphics::Build_Cull_Ray_Chain(object,query);}
void Append_Bounds_Query_Payloads_CT(void* object,const void* query,void* output) {engine::graphics::Append_Cull_Ray_Objects(object,query,output);}
void Classify_Partition_Frustum_CT(void* object,const void* frustum,void* full,void* partial) {engine::graphics::Classify_Cull_Frustum(object,frustum,full,partial);}
void Classify_Owner_Frustum_CT(void* object,const void* frustum,void* full,void* partial) {engine::graphics::Classify_Cull_Owner_Frustum(object,frustum,full,partial);}
}
