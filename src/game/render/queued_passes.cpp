#include "queued_passes.hpp"
#include "draw_profile.hpp"
#include "mesh_packet.hpp"
#include "rigid_scene.hpp"
#include "task_context.hpp"
#include "camera_geometry.hpp"
#include "queued_geometry.hpp"
#include "sorted_tasks.hpp"
#include "depth_packet.hpp"
#include "opaque_groups.hpp"
#include "primitive_buffers.hpp"
#include "primitive_effects.hpp"
#include "postprocess_resources.hpp"
#include "render_features.hpp"
#include "render_state.hpp"
#include "transform_state.hpp"
#include "scene_composition.hpp"
#include "device.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include <cstring>
#include <system_error>
namespace engine::graphics {
namespace {
void Check(HRESULT status){if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Queued scene rendering");}
template<class F> F Slot(void* p,unsigned slot){return reinterpret_cast<F>((*static_cast<void***>(p))[slot]);}
// Phase effects are reloaded between calls, as in the original dispatcher.
// Their second pass performs cleanup and has no task draw between Begin/End.
class Phase_Run {
 void** Effect;bool Active=false,Pass=false;
public:
 explicit Phase_Run(void** effect):Effect(effect){
  if(!*Effect)return;
  try{Active=true;Slot<std::uint32_t(*)(void*,void*,void*)>(*Effect,8)(*Effect,nullptr,nullptr);Check(Begin(0));}
  catch(...){Cleanup();throw;}
 }
 HRESULT Begin(unsigned index){auto result=Slot<HRESULT(*)(void*,unsigned)>(*Effect,9)(*Effect,index);Pass=SUCCEEDED(result);return result;}
 void End_Pass(){Pass=false;Check(Slot<HRESULT(*)(void*)>(*Effect,10)(*Effect));}
 void Finish(){if(!Active)return;End_Pass();Check(Begin(1));End_Pass();Active=false;Slot<std::uintptr_t(*)(void*)>(*Effect,11)(*Effect);}
 void Cleanup() noexcept {if(!Active)return;try{if(Pass)End_Pass();}catch(...){}Active=false;try{Slot<std::uintptr_t(*)(void*)>(*Effect,11)(*Effect);}catch(...){}}
 ~Phase_Run(){Cleanup();}
};
struct Pass_Cleanup {
 Camera_Geometry& Camera;bool Bias=false;float Previous_Bias=0;
 void Reset_Bias(){Camera.NearScale=0;Update_Camera_Projection(Camera);leaf::Apply_Camera_Range_TD(&Camera);Bias=false;}
 ~Pass_Cleanup(){if(Bias){try{Camera.NearScale=Previous_Bias;Update_Camera_Projection(Camera);leaf::Apply_Camera_Range_TD(&Camera);}catch(...){}}Primitive_Render_Queue().Last=Primitive_Render_Queue().First;Reset_Primitive_Pools();*Render_Pass_Active_Field<std::uint8_t>()=0;}
};
}
template<class Quality>void Render_Passes(void* p,std::uint32_t passes,Quality quality,opaque::Work& groups){
 auto& context=*static_cast<Render_Task_Context*>(p);auto& camera=*static_cast<Camera_Geometry*>(context.Context);
 Pass_Cleanup cleanup{camera};leaf::Apply_Camera_Range_TD(&camera);
 if (shader_jobs::scene) shader_jobs::scene->Submit(p,Transforms().View,Transforms().Projection);
 if (rigid::active) rigid::active->Submit(p,camera);
 // Both camera collections have finished. Geometry fills and earlier
 // passes may still change the live lists, so validate again at use.
 Scene_Depth_Work depth;
 depth.Start(p,passes);
 { Draw_Profile::Span geometry(Draw_Profile::Geometry); Prepare_Queued_Geometry(p,passes); }
 Apply_Lighting_Workaround();
 const int shader_level=quality();if(!shader_level)passes&=~0x40u;
 auto** effects=Phase_Effects<void>();
 for(unsigned pass=0;pass<12;++pass){
  if(!(passes&(1u<<pass)))continue;
  auto& bucket=context.Lists[pass];
  if(bucket.Sentinel.Prev!=&bucket.Sentinel){
   Draw_Profile::Span bucket_timer(pass==8||pass==11 ? Draw_Profile::Sorted : Draw_Profile::Opaque);
   context.Zero18=pass;Phase_Run phase(&effects[pass]);
   if(pass==6){cleanup.Previous_Bias=camera.NearScale;cleanup.Bias=true;camera.NearScale=.001f;Update_Camera_Projection(camera);leaf::Apply_Camera_Range_TD(&camera);}
   Draw_Queued_Bucket(p,&bucket,pass==8||pass==11,depth,pass,groups);context.Zero18=pass;phase.Finish();
   if(pass==6){cleanup.Reset_Bias();Draw_Scene_Background(shader_level);continue;}
  }
  if(pass==8){
   const bool distortion=Render_Features().Distortion&&context.Defaults.Storage[0];
   const bool bloom=Render_Features().Bloom&&context.Defaults.Storage[1];
   if(distortion||bloom){if(!Postprocess().Resources.Targets[0])throw std::invalid_argument("Missing scene capture target");Check(static_cast<HRESULT>(leaf::Copy_Render_Target_To_Back_Buffer_PY(Postprocess().Resources.Targets[0],0)));
    if(distortion&&!Render_Features().Bypass_Distortion)Check(Device()->Clear(0,nullptr,D3DCLEAR_TARGET,0x8080ff,1,0));}
  }
 }
 Draw_Profile::Span compose(Draw_Profile::Compose);
 if(Render_Features().Distortion&&context.Defaults.Storage[0]&&!Render_Features().Bypass_Distortion)Check(Compose_Distortion());
 if(Render_Features().Bloom&&context.Defaults.Storage[1]){Bloom_Settings settings;std::memcpy(&settings,context.Defaults.Storage+4,sizeof settings);Check(Compose_Bloom(settings));}
}
void Render_Queued_Passes(void* p,std::uint32_t passes,int quality,opaque::Work& groups){
 Render_Passes(p,passes,[=](){return quality;},groups);
}
void Render_Queued_Passes(void* p,std::uint32_t passes,int(*quality)(),opaque::Work& groups){
 Render_Passes(p,passes,quality,groups);
}
void Render_Queued_Passes(void* p,std::uint32_t passes,int quality){
 opaque::Work empty;
 Render_Queued_Passes(p,passes,quality,empty);
}
void Render_Queued_Passes(void* p,std::uint32_t passes,int(*quality)()){
 opaque::Work empty;
 Render_Queued_Passes(p,passes,quality,empty);
}
void Render_And_Clear_Queued_Passes(void* context,int shader_level){
 try{Render_Queued_Passes(context,0xbff,shader_level);}catch(...){Clear_Render_Tasks(context);throw;}
 Clear_Render_Tasks(context);
}
}
