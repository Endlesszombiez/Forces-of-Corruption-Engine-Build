#pragma once
#include "game/render/renderable.hpp"
#include "game/render/camera_geometry.hpp"
namespace engine::graphics {
struct Laser_Vertex {float Position[3];std::uint32_t Color;float UV[2];};
static_assert(sizeof(Laser_Vertex)==24);
class Laser_Beam final:public Renderable {
public:
 Laser_Beam(float width,float length,const float* uv);
 ~Laser_Beam() override;
 const Renderable_Type* Runtime_Type() const noexcept override;
 void* Clone() override;
 const char* Name() const noexcept override;
 void Queue(void* context) override;
 void Reserved_9(void*) override;
 float Local_Bounds(float*) override;
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 float Width,Length,Start[3],End[3],Difference[3],UV[2];
 std::uint32_t UnwrittenFC;void* Texture;float Vertices[6][3];char Name_Storage[64];
};
static_assert(sizeof(Laser_Beam)==0x190&&offsetof(Laser_Beam,Texture)==0x100&&offsetof(Laser_Beam,Vertices)==0x108);
std::uint8_t& Laser_Beam_Alternate() noexcept;
float& Laser_Beam_Attenuation() noexcept;
void Reset_Laser_Beam_UV() noexcept;
void Generate_Laser_Beam(Laser_Beam&,const Camera_Geometry&);
void Write_Laser_Beam(const Laser_Beam&,Laser_Vertex*&,std::uint16_t*&,std::uint16_t);
void Queue_Laser_Beam_Unfiltered(void*,void*);
void Prepare_Laser_Beams(void*);
void Draw_Laser_Beams(void*,std::int32_t,std::int32_t);
void Release_Laser_Beam_Queue() noexcept;
}
