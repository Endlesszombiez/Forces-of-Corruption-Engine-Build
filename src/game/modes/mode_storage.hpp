#pragma once
namespace engine::modes {
// The full mode virtual tables are still supplied by the production adapter.
// These functions own functioning storage, not mode start/update behavior.
void* Construct_Base_Mode_Storage(void* self,const void* base_table);
void Destroy_Base_Mode_Storage(void* self,const void* base_table);
void* Construct_Land_Mode_Storage(void* self,const void* base_table,const void* land_table);
void* Construct_Space_Mode_Storage(void* self,const void* base_table,const void* space_table);
// Called at the original destruction points, after external scene/formation work.
void Destroy_Land_Mode_Collections(void* self);
void Destroy_Space_Mode_Collections(void* self);
}
