#pragma once
#include "scene_object_lists.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
struct Scene_Record {std::uint32_t Words[9];};
struct Scene_Defaults {std::uint16_t Flags,Padding;float Values[3];};
// alScene is abstract in the original: slots21..24 belong to derived scenes.
class Scene:public Renderable {
public:
 Scene();~Scene() override;
 const Renderable_Type* Runtime_Type() const noexcept override;
 void* Clone() override;const char* Name() const noexcept override;
 void Update(float) override;float Local_Bounds(float*) override;
 std::uintptr_t Set_Transform(const float*) override;
 virtual void Set_Camera(void*);virtual void* Get_Camera();
 virtual void Render(std::uint32_t);
 virtual std::uintptr_t Add_Renderable(Renderable*)=0;
 virtual std::uintptr_t Remove_Renderable(Renderable*)=0;
 virtual void* Create_Iterator()=0;virtual void* Delete_Iterator(void*)=0;
 virtual std::uint8_t Trace_Terrain(const float*,const float*,void*);
 virtual std::uint32_t Cast_Ray(void*);
 virtual bool Attach_Indexed(Renderable*,std::int32_t);
 virtual void* Detach_Indexed(Renderable*,std::int32_t);
 static void* operator new(std::size_t);static void operator delete(void*) noexcept;
 Scene_Object_List Objects,Updates;Scene_Reference_List References;
 void* Camera;float Time,Origin[3],Radius,Distance;
 game_stl::Vector<Scene_Record> Records;
 float Uniform;std::uint32_t Zero1DC,Zero1E0;
 float Background[3],Fog_Start,Fog_End,Fog_Color[3];
 std::uint8_t Fog_Enabled,Padding205[3];RefCountClass* Terrain;Scene_Defaults Defaults;
};
static_assert(sizeof(Scene_Record)==0x24&&sizeof(Scene_Defaults)==0x10&&sizeof(Scene)==0x220);
#define SCENE_FIELD(f,o) static_assert(offsetof(Scene,f)==o)
SCENE_FIELD(Objects,0xc8);SCENE_FIELD(Updates,0x110);SCENE_FIELD(References,0x158);
SCENE_FIELD(Camera,0x1a0);SCENE_FIELD(Time,0x1a8);SCENE_FIELD(Origin,0x1ac);
SCENE_FIELD(Records,0x1c0);SCENE_FIELD(Uniform,0x1d8);SCENE_FIELD(Background,0x1e4);
SCENE_FIELD(Fog_Start,0x1f0);SCENE_FIELD(Fog_Color,0x1f8);SCENE_FIELD(Fog_Enabled,0x204);
SCENE_FIELD(Terrain,0x208);SCENE_FIELD(Defaults,0x210);
#undef SCENE_FIELD
// ABI construction for existing recovered derived classes. All three tables
// are owned; the four abstract primary entries remain native _purecall.
void* Construct_Scene(void*);void* Destroy_Scene(void*);void* Delete_Scene(void*,std::uint32_t);
void* Delete_Scene_Member(void*,std::uint32_t);void* Delete_Scene_Cull(void*,std::uint32_t);
void** Base_Scene_Table();void** Base_Scene_Member_Table();void** Base_Scene_Cull_Table();
std::uintptr_t Advance_Scene(void*,float);
std::uintptr_t Advance_Scene_Terrain(void*,float);
void Clear_Scene_Records(void*);
std::uint32_t Scene_Bounds(void*,float*);
}
