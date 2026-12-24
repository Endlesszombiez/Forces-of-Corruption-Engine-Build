#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"

namespace behaviors {
struct Indigenous_Registry {
    DynamicVectorClass<void*> Objects{};
    Indigenous_Registry() {
        engine::modes::Install_Vector_Table(&Objects,engine::modes::Vector_Kind::Object_Pointers);
    }
    ~Indigenous_Registry() {engine::modes::Delete_Object_Pointers(&Objects,0);}
    Indigenous_Registry(const Indigenous_Registry&)=delete;
    void Append(void* object) {
        const int capacity=Objects.VectorMax;
        if(Objects.ActiveCount>=capacity) {
            const int growth=capacity/10;
            leaf::Resize_Pointer_Vector_BV(&Objects,capacity+(growth<10?10:growth),0,1);
        }
        Objects.Vector[Objects.ActiveCount++]=object;
    }
};
inline Indigenous_Registry& Indigenous_Units() {
    static Indigenous_Registry units;
    return units;
}
inline Indigenous_Registry& Indigenous_Spawners() {
    static Indigenous_Registry spawners;
    return spawners;
}
}
