#pragma once
#include <cstdint>
namespace engine::factions {
enum class Vector_Kind {Faction_Music,Object_Speech,Music_Pointers};
void Install_Vector_Table(void*,Vector_Kind) noexcept;
void Destroy_Vector(void*,Vector_Kind);
void Install_Interpolator_Table(void*,bool base=false) noexcept;
// Borrow the explicitly selected GameConstants instance;native constructor/reset
// and property parsing continue to own its color members at334/344.
std::int32_t& Parse_Depth() noexcept;
void Bind_Configuration(void*) noexcept;
void Unbind_Configuration(void*) noexcept;
void* Configuration_Owner() noexcept;
const float* Configuration_Color(bool enemy);
}
