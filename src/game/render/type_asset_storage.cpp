#include "type_asset_storage.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/io/dynamic_vector.hpp"
#include <algorithm>
#include <cstddef>
#include <cstring>
namespace engine::graphics {
namespace {
struct Variant_Name_Owner {
    game_stl::String Name{};
    Variant_Name_Owner() { Name.Capacity=15; }
    ~Variant_Name_Owner() { game_stl::Tidy(&Name); }
};
Variant_Name_Owner& Variant_Name() { static Variant_Name_Owner owner; return owner; }
// Copy the packed capacity bit without implementation-defined signed shifts.
// Publish only after successful allocation; failures retain the old raw array.
DynamicVectorClass<std::int32_t> Vector_View(const Type_Bone_Indices& array) {
    DynamicVectorClass<std::int32_t> vector{};
    static_assert(offsetof(DynamicVectorClass<std::int32_t>,Vector)==8);
    std::memcpy(reinterpret_cast<unsigned char*>(&vector)+8,&array,sizeof(array));
    return vector;
}
void Publish(Type_Bone_Indices& array,const DynamicVectorClass<std::int32_t>& vector) {
    std::memcpy(&array,reinterpret_cast<const unsigned char*>(&vector)+8,sizeof(array));
}
}
game_stl::String& Type_Model_Variant_Name() { return Variant_Name().Name; }
void Release_Type_Model_Variant_Name() { game_stl::Tidy(&Type_Model_Variant_Name()); }
REIMPL_REPLACE(0x1407f03c0,Release_Type_Model_Variant_Name);
void Release_Type_Bone_Indices(Type_Bone_Indices& array) {
    if(!array.Data) return;
    auto vector=Vector_View(array);
    foundation::free_dynamic_vector_storage(&vector);
    Publish(array,vector);
}
void Append_Type_Bone_Index(Type_Bone_Indices& array,std::int32_t index) {
    const auto capacity=static_cast<std::int32_t>(array.Capacity<<1)>>1;
    if(array.Count>=capacity) {
        const auto requested=static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(std::max(capacity/10,10));
        auto vector=Vector_View(array);
        foundation::set_dword_vector_capacity(&vector,requested,0,1);
        Publish(array,vector);
    }
    array.Data[array.Count]=index;
    ++array.Count;
}
}
