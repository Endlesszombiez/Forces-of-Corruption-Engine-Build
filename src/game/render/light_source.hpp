#pragma once
#include "renderable.hpp"
#include <string>
#include <windows.h>
class ChunkReaderClass;
namespace engine::graphics {
class Light_Source final:public Renderable {
public:
 Light_Source();
 Light_Source(const Light_Source&);
 Light_Source& operator=(const Light_Source&)=delete;
 ~Light_Source() override;
 void Destroy() override;
 const Renderable_Type* Runtime_Type()const noexcept override;
 void* Clone() override;
 const char* Name()const noexcept override;
 void Update(float elapsed) override;
 float Local_Bounds(float*) override;
 std::uintptr_t Set_Transform(const float*) override;
 void Attach_Scene(void*) override;
 void Detach_Scene(void*) override;
 void Release_Shadow();
 void Refresh_Shadow();
 static void* operator new(std::size_t);
 static void operator delete(void*)noexcept;
 std::string Light_Name;
 std::uint8_t On=1,PaddingE9[3]{};
 std::int32_t Mode=0;
 float Color[3]{1,1,1},Intensity=.5f,Outer_Radius=10,Inner_Radius=5;
 float Inner_Angle,Outer_Angle,Outer_Cosine,Cone_Scale;
 float Fade_Remaining=0,Fade_Duration=0;
 RefCountClass* Shadow=nullptr;
 float Shadow_Size=30;std::uint32_t Shadow_Flags=0;
 void* Cache=nullptr;float Scale=1;std::uint32_t Padding13c=0;
};
static_assert(sizeof(Light_Source)==0x140);
static_assert(offsetof(Light_Source,Light_Name)==0xc8&&offsetof(Light_Source,On)==0xe8&&offsetof(Light_Source,Mode)==0xec);
static_assert(offsetof(Light_Source,Color)==0xf0&&offsetof(Light_Source,Outer_Radius)==0x100&&offsetof(Light_Source,Inner_Angle)==0x108);
static_assert(offsetof(Light_Source,Fade_Remaining)==0x118&&offsetof(Light_Source,Shadow)==0x120&&offsetof(Light_Source,Scale)==0x138);
HRESULT Load_Light(Light_Source&,ChunkReaderClass&)noexcept;
HRESULT Load_Context_Light(void*,ChunkReaderClass&)noexcept;
void* Construct_Light(void*);
void* Copy_Light(void*,const void*);
void* Destroy_Light(void*);
void* Delete_Light(void*,std::uint32_t);
}
