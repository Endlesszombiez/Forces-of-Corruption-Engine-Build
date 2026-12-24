#include "lifetime_resources.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "core/hook.hpp"
#include "game/modes/mode_vectors.hpp"
namespace gameobject {
namespace {
struct Owned_Vector {
 DynamicVectorClass<void*> Value{};
 Owned_Vector(){engine::modes::Install_Vector_Table(&Value,engine::modes::Vector_Kind::Object_Pointers);}
 ~Owned_Vector(){foundation::free_dynamic_vector_storage(&Value);}
};
}
std::uint8_t& Damage_Enabled() noexcept{static std::uint8_t value=1;return value;}
std::uint8_t& Sync_Inspection() noexcept{static std::uint8_t value=0;return value;}
void* Radius_Objects() noexcept{static Owned_Vector value;return &value.Value;}
void* Update_Objects() noexcept{static Owned_Vector value;return &value.Value;}
void Clear_Update_Objects(){foundation::free_dynamic_vector_storage(Update_Objects());}
bool Remove_Radius_Object(void* object){return leaf::Remove_First_Vector_Pointer_BV(Radius_Objects(),&object);}
void Remove_Update_Object(void* object){leaf::Remove_First_Vector_Pointer_BV(Update_Objects(),&object);}
float* Bounds_Scratch() noexcept{static float value[6]{};return value;}
}
REIMPL_REPLACE(0x1404d07e0,gameobject::Remove_Radius_Object);
REIMPL_REPLACE(0x1405031a0,gameobject::Remove_Update_Object);
REIMPL_REPLACE(0x140502660,gameobject::Clear_Update_Objects);
