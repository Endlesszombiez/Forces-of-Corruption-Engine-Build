#pragma once
#include <cstdint>
namespace engine::graphics {
struct Direction_Vector {float X,Y,Z;};
enum class Direction_Distribution {Sphere,Hemisphere,Cosine};
void Initialize_Direction_Samples();
Direction_Vector* Direction_Sample(Direction_Distribution,std::uint8_t);
std::uint32_t Argmax_Direction(const float*,const float*);
std::uint32_t Encode_Direction(Direction_Distribution,const float*);
std::uint64_t Encode_Sphere(void*);std::uint64_t Encode_Hemisphere(void*);std::uint64_t Encode_Cosine(void*);
void* Decode_Sphere(std::uint8_t);void* Decode_Hemisphere(std::uint8_t);void* Decode_Cosine(std::uint8_t);
template<std::uintptr_t Table> constexpr Direction_Distribution Direction_Table_Kind(){
 static_assert(Table==0x140a7fbc0||Table==0x140a7efc0||Table==0x140a7e3c0);
 if constexpr(Table==0x140a7fbc0)return Direction_Distribution::Sphere;
 else if constexpr(Table==0x140a7efc0)return Direction_Distribution::Hemisphere;
 else return Direction_Distribution::Cosine;
}
}
