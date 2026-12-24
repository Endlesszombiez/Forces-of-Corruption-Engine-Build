#include "camera_object.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "core/hook.hpp"
#include <atomic>
#include <cstring>
namespace engine::graphics {
namespace {
std::uint32_t Retain(void* p){return std::atomic_ref<std::uint32_t>(static_cast<Camera_Object*>(p)->References).fetch_add(1,std::memory_order_relaxed)+1;}
void Dispose(void* p){if(p){auto** table=*static_cast<void***>(p);reinterpret_cast<void*(*)(void*,std::uint32_t)>(table[2])(p,1);}}
std::uint32_t Release(void* p){auto count=std::atomic_ref<std::uint32_t>(static_cast<Camera_Object*>(p)->References).fetch_sub(1,std::memory_order_acq_rel)-1;if(!count){auto** table=*static_cast<void***>(p);reinterpret_cast<void(*)(void*)>(table[3])(p);}return count;}
void* Delete_Base(void* p,std::uint32_t flags){if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;}
#define ENTRY(f) reinterpret_cast<void*>(&f)
void* base_table[]={ENTRY(Retain),ENTRY(Release),ENTRY(Delete_Base),ENTRY(Dispose)};
void* camera_table[]={ENTRY(Retain),ENTRY(Release),ENTRY(Delete_Camera_Object),ENTRY(Dispose)};
#undef ENTRY
}
void* Construct_Camera_Object(void* raw){
 auto* geometry=static_cast<Camera_Geometry*>(foundation::Allocate(sizeof(Camera_Geometry)));
 try{
  leaf::Construct_Float_Defaults_KJ(geometry);
  constexpr float transform[]={1,0,0,-60,0,1,0,0,0,0,1,0};std::memcpy(geometry->Transform,transform,sizeof(transform));
  leaf::Invert_Affine_Matrix_RC(geometry,geometry->Inverse);leaf::Update_Camera_Frusta_QP(geometry);
  geometry->Orthographic=0;geometry->Fov=1;geometry->Aspect=1.3333333730697632f;
  Update_Camera_Projection(*geometry);leaf::Update_Camera_Frusta_QP(geometry);
 }catch(...){foundation::Deallocate(geometry);throw;}
 auto& object=*static_cast<Camera_Object*>(raw);object.Vtable=camera_table;object.References=0;object.State=geometry;return raw;
}
void* Destroy_Camera_Object(void* raw) noexcept{auto& object=*static_cast<Camera_Object*>(raw);foundation::Deallocate_Sized(object.State,sizeof(Camera_Geometry));object.State=nullptr;object.Vtable=base_table;return base_table;}
void* Delete_Camera_Object(void* raw,std::uint32_t flags) noexcept{Destroy_Camera_Object(raw);if(flags&1)foundation::Deallocate_Sized(raw,sizeof(Camera_Object));return raw;}
}
namespace leaf {
void* Construct_Camera_BT(void* p){return engine::graphics::Construct_Camera_Object(p);}
void* Destroy_Camera_LT(void* p){return engine::graphics::Destroy_Camera_Object(p);}
}
namespace leaf_ew {void* CameraClass_Scalar_Deleting_Destructor(void* p,std::uint32_t f){return engine::graphics::Delete_Camera_Object(p,f);}}
REIMPL_REPLACE(0x140261470,leaf::Construct_Camera_BT);
REIMPL_REPLACE(0x140261530,leaf::Destroy_Camera_LT);
REIMPL_REPLACE(0x140261610,leaf_ew::CameraClass_Scalar_Deleting_Destructor);
