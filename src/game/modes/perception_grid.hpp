#pragma once
namespace engine::modes {
float Scale_Grid_Threat_Item(void* grid,void* item);
inline void*& Tactical_Perception_Grid() noexcept { static void* grid=nullptr;return grid; }
template<class T> T* Tactical_Perception_Grid_Field() noexcept {
    return reinterpret_cast<T*>(&Tactical_Perception_Grid());
}
}
