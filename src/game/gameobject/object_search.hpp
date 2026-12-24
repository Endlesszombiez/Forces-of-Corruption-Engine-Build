#pragma once
#include <cstdint>
#include "game/io/dynamic_vector.hpp"
namespace leaf {
// Recovered1402a9570: borrowed DynamicVector result at owner+3f0. Clears result,
// visits the supplied list (or default+38) forward, returns first exact type.
void* Find_First_Object_By_Type(void* owner,void* type,void* list=nullptr);
// Recovered4b83d0: raw pointer equality in planet data array110/count118.
bool Planet_Type_List_Contains(void* owner,void* value);
// Recovered1402aa200: borrowed vector at owner+450; retains storage and appends
// every forward-list object whose signed owner ID at +58 equals id.
DynamicVectorClass<void*>* Collect_Objects_By_Owner_Id(void* owner,std::int32_t id);
}
