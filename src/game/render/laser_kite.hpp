#pragma once
#include "game/render/laser_beam.hpp"
namespace engine::graphics {
class Laser_Kite final:public Renderable {
public:
 Laser_Kite(float width,float length,const float* uv);
 ~Laser_Kite() override;
 const Renderable_Type* Runtime_Type() const noexcept override;
 void* Clone() override;
 const char* Name() const noexcept override;
 void Queue(void*) override;
 float Local_Bounds(float*) override;
 void Set_Color(const float*);
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 float Width,Length,Start[3],End[3],Difference[3],UV[2];
 std::uint32_t Color;void* Texture;float Vertices[4][3];char Name_Storage[64];
};
static_assert(sizeof(Laser_Kite)==0x178&&offsetof(Laser_Kite,Color)==0xfc&&offsetof(Laser_Kite,Texture)==0x100&&offsetof(Laser_Kite,Vertices)==0x108&&offsetof(Laser_Kite,Name_Storage)==0x138);
float& Laser_Kite_Attenuation() noexcept;
void Reset_Laser_Kite_UV() noexcept;
void Generate_Laser_Kite(Laser_Kite&,const Camera_Geometry&);
void Write_Laser_Kite(const Laser_Kite&,Laser_Vertex*&);
void Queue_Laser_Kite_Unfiltered(void*,void*);
void Prepare_Laser_Kites(void*);
void Draw_Laser_Kites(void*,std::int32_t);
void Release_Laser_Kite_Queue() noexcept;
}
