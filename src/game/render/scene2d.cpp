#include "game/ui/menu_background.hpp"
#include "scene2d.hpp"
#include "draw_queue.hpp"
#include "render_state.hpp"
#include "shader_quality.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_om/leaf_api_om.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace engine::graphics {
namespace {
template<class F>F Slot(void* p,unsigned n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
void Tidy_Vector(void* p){auto& v=*static_cast<DynamicVectorClass<void*>*>(p);if(v.Vector){if(v.IsAllocated)HeapFree(GetProcessHeap(),0,v.Vector);else foundation::Deallocate(v.Vector);v.Vector=nullptr;v.ActiveCount=0;v.VectorMax=0;}}
void* Delete_Vector(void* p,std::uint32_t flags){Tidy_Vector(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
void* vector_table[]={reinterpret_cast<void*>(&Delete_Vector)};
void* scene_table[]={reinterpret_cast<void*>(&Delete_Scene2D)};
}
void* Construct_Scene2D(void* raw){
 auto* camera=static_cast<Camera_Object*>(foundation::Allocate(sizeof(Camera_Object)));
 try{Construct_Camera_Object(camera);}catch(...){foundation::Deallocate(camera);throw;}
 camera->References=1;
 auto& geometry=*camera->State;geometry.Orthographic=1;geometry.Left=geometry.Bottom=-.5f;geometry.Right=geometry.Top=.5f;
 Update_Camera_Projection(geometry);leaf::Update_Camera_Frusta_QP(&geometry);geometry.Near=0;geometry.Far=1;
 Update_Camera_Projection(geometry);leaf::Update_Camera_Frusta_QP(&geometry);
 constexpr float transform[]={1,0,0,.5f,0,1,0,.5f,0,0,1,.5f};std::memcpy(camera->Transform,transform,sizeof(transform));std::memcpy(geometry.Transform,transform,sizeof(transform));
 leaf::Invert_Affine_Matrix_RC(&geometry,geometry.Inverse);leaf::Update_Camera_Frusta_QP(&geometry);
 auto& scene=*static_cast<Scene2D*>(raw);scene.Vtable=scene_table;scene.Time=0;scene.Camera=camera;
 for(auto& layer:scene.Layers){layer.VTable=vector_table;layer.Vector=nullptr;layer.ActiveCount=0;layer.VectorMax=0;layer.IsAllocated=0;}
 return raw;
}
std::uintptr_t Clear_Scene2D(void* raw){
 engine::ui::Menu_Scene_Clear operation(raw);
 auto& scene=*static_cast<Scene2D*>(raw);std::uintptr_t result=0;
 for(auto& layer:scene.Layers)while(layer.ActiveCount){const int count=layer.ActiveCount,index=count-1;void* p=layer.Vector[index];result=reinterpret_cast<std::uintptr_t>(layer.Vector);
  if(p)result=reinterpret_cast<std::uintptr_t>(Slot<void*(*)(void*,std::uint32_t)>(p,0)(p,1));
  // Native primitive destruction may remove memberships from every layer.
  if(index>=0 && index<layer.ActiveCount){const int remaining=layer.ActiveCount-index-1;result=0;
   if(remaining){if(layer.IsAllocated)result=reinterpret_cast<std::uintptr_t>(std::memmove(layer.Vector+index,layer.Vector+count,static_cast<std::size_t>(remaining)*8));else{for(int i=0;i<remaining;++i){layer.Vector[index+i]=layer.Vector[count+i];result=reinterpret_cast<std::uintptr_t>(layer.Vector[index+i]);}}}
   --layer.ActiveCount;
  }
 }
 return result;
}
void* Delete_Scene2D(void* raw,std::uint32_t flags){auto& scene=*static_cast<Scene2D*>(raw);scene.Vtable=scene_table;Clear_Scene2D(raw);if(scene.Camera){Slot<std::uint32_t(*)(void*)>(scene.Camera,1)(scene.Camera);scene.Camera=nullptr;}for(int i=5;i>=0;--i)Tidy_Vector(&scene.Layers[i]);if(flags&1)foundation::Deallocate_Sized(raw,sizeof(Scene2D));return raw;}
void Update_Scene2D(void* raw,float delta){auto& scene=*static_cast<Scene2D*>(raw);const float time=delta+scene.Time;scene.Time=time;if(time>28800)scene.Time=time-28800;for(auto& layer:scene.Layers)for(int i=0;i<layer.ActiveCount;++i)if(auto* p=layer.Vector[i])Slot<void(*)(void*,float)>(p,10)(p,delta);}
void Draw_Scene2D(void* raw){auto& scene=*static_cast<Scene2D*>(raw);leaf::Apply_Camera_Range_TD(scene.Camera->State);*Lighting_Field<float,0x140a704d8>()=scene.Time;const float values[]={scene.Time,scene.Time,scene.Time,scene.Time};std::memcpy(Lighting_Field<void,0x140a701f0>(),values,sizeof(values));for(auto& layer:scene.Layers)for(int i=0;i<layer.ActiveCount;++i){auto* p=layer.Vector[i];Slot<void(*)(void*)>(p,11)(p);}Flush_Draw_Queue(Shader_Quality());}
}
namespace leaf {
void* Scene2dClass_Construct_RO(void* p){return engine::graphics::Construct_Scene2D(p);}
void* Scene2dClass_Delete_OM(void* p,std::uint32_t f){return engine::graphics::Delete_Scene2D(p,f);}
std::uintptr_t Scene2dClass_Clear_Primitives_NV(void* p){return engine::graphics::Clear_Scene2D(p);}
void Update_Scene_Primitives_PO(void* p,float t){engine::graphics::Update_Scene2D(p,t);}
void Draw_All_Group_Members_UB(void* p){engine::graphics::Draw_Scene2D(p);}
}
REIMPL_REPLACE(0x14025be50,leaf::Scene2dClass_Construct_RO);
REIMPL_REPLACE(0x14025bfe0,leaf::Scene2dClass_Delete_OM);
REIMPL_REPLACE(0x14025c680,leaf::Scene2dClass_Clear_Primitives_NV);
REIMPL_REPLACE(0x14025ca30,leaf::Update_Scene_Primitives_PO);
REIMPL_REPLACE(0x14025c8c0,leaf::Draw_All_Group_Members_UB);
