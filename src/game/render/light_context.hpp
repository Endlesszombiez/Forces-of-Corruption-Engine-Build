#pragma once
#include "irradiance.hpp"
#include "ref_count.hpp"
namespace engine::graphics {
// Native ownership for the recovered0x100-byte alLightContext layout.
class Light_Context_Object final:public RefCountClass {
public:
 Light_Context_Object();
 // The legacy copy entry copies values but leaves all three weights untouched.
 // This tag is for placement construction into caller-owned ABI storage only.
 struct Legacy_Copy {};
 Light_Context_Object(Legacy_Copy,const void* source);
 Light_Context_Object(const Light_Context_Object&)=delete;
 Light_Context_Object& operator=(const Light_Context_Object&)=delete;
 ~Light_Context_Object() override=default;
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 Light_Vector3 Ambient;float Weights[3];
 Light_Vector3 Colors[3],Specular[3],Directions[3];float Coefficients[27];
};
static_assert(sizeof(Light_Context_Object)==0x100);
static_assert(offsetof(Light_Context_Object,Ambient)==0x10);
static_assert(offsetof(Light_Context_Object,Weights)==0x1c);
static_assert(offsetof(Light_Context_Object,Colors)==0x28);
static_assert(offsetof(Light_Context_Object,Specular)==0x4c);
static_assert(offsetof(Light_Context_Object,Directions)==0x70);
static_assert(offsetof(Light_Context_Object,Coefficients)==0x94);
float* Light_Direction_From_Degrees(float*,float azimuth,float elevation);
void Add_Ambient_SH(float* coefficients,const float* ambient);
void Rebuild_Light_Context_SH(void*);
void* Assign_Light_Context_Values(void*,const void*);
void* Construct_Light_Context(void*);
void* Construct_Light_Context_Copy(void*,const void*);
}
