#include "game/render/galactic_camera.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "core/hook.hpp"
#include <cmath>
#include <cstring>
namespace engine::graphics {
void Pan_Galactic_View(void* self,const float* delta){
 auto& view=*static_cast<Galactic_Camera_State*>(self);
 // Shipped b303c0 is zero-initialized and has only two read references.
 static const bool pan_disabled=false;
 if(pan_disabled||!view.Camera||(delta[0]==0.0f&&delta[1]==0.0f)||view.Mode)return;
 view.Start[0]=delta[0]+view.Start[0];view.Start[1]=view.Start[1]-delta[1];
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();auto kind=*engine::modes::Manager_Field<int,0x1c>();
 if(mode)kind=(*static_cast<int(***)(void*)>(mode))[28](mode);
 if(kind!=0)return;
 void* registry;std::memcpy(&registry,static_cast<char*>(mode)+0x18,sizeof registry);
 const float zero[3]{};struct Objects {void* Table;void** Data;int Count;unsigned Capacity;};
 auto* list=static_cast<Objects*>(leaf::Filter_Objects_KX(registry,3,-1,-1,zero,0.0f,0x7fffffff,-1));
 // Real campaign has planet bounds. An empty set supplies no clamping range.
 if(!list||list->Count<=0)return;
 float center[2]{},extent[2]{};
 for(int i=0;i<list->Count;++i){auto* bounds=static_cast<const float*>(leaf::GameObject_Get_Bounds_PA(list->Data[i]));
  if(!i){center[0]=bounds[0];center[1]=bounds[1];extent[0]=bounds[3];extent[1]=bounds[4];continue;}
  for(unsigned axis=0;axis<2;++axis){const float low=center[axis]-extent[axis],candidate_low=bounds[axis]-bounds[axis+3];const float minimum=candidate_low<=low?candidate_low:low;
   const float high=center[axis]+extent[axis],candidate_high=bounds[axis+3]+bounds[axis];const float maximum=high<=candidate_high?candidate_high:high;
   center[axis]=(minimum+maximum)*0.5f;extent[axis]=std::fabs(maximum-minimum)*0.5f;}
 }
 for(unsigned axis=0;axis<2;++axis){const float low=(center[axis]-extent[axis])-extent[axis]*0.15f,high=center[axis]+extent[axis]+extent[axis]*0.15f,current=view.Start[axis];view.Start[axis]=low<=current?(current<=high?current:high):low;}
}
}
REIMPL_REPLACE(0x1403c3210,engine::graphics::Pan_Galactic_View);
