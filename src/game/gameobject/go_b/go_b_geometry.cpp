// GameObjectClass position and garrison helpers recovered in go_b.
#include "game/gameobject/go_b/go_b.hpp"

#include "core/hook.hpp"
#include "game/datapack/dp_b/garrison_data_pack.hpp"
#include "game/gameobject/behavior_data.hpp"

namespace gameobject {

// 0x140397640. Each difference and square is computed in single precision
// (mulss), then widened to double before the sums, in x, y, z order:
// ((double)dx2 + (double)dy2) + (double)dz2.
double Get_Squared_Distance_To_Point(GameObjectClass* object, const float* point) {
    float dx = object->PositionX - point[0];
    float dy = object->PositionY - point[1];
    float dz = object->PositionZ - point[2];
    float dx2 = dx * dx;
    float dy2 = dy * dy;
    float dz2 = dz * dz;
    return static_cast<double>(dx2) + static_cast<double>(dy2) + static_cast<double>(dz2);
}
REIMPL_REPLACE(0x140397640, Get_Squared_Distance_To_Point);

// 0x14038c6e0. Creates the garrison block at +0x210 when it is missing (the
// same block as Create_Garrison_Data, 0x140390830), then adds delta to its
// int32 at +0x34. With no block after a failed allocation the original writes
// through a null pointer; the same happens here.
void Add_To_Garrison_Field34(GameObjectClass* object, std::int32_t delta) {
    if (object->GarrisonData == nullptr) {
        Create_Garrison_Data(object);
    }
    object->GarrisonData->Field_34 += delta;
}
REIMPL_REPLACE(0x14038c6e0, Add_To_Garrison_Field34);

}  // namespace gameobject
