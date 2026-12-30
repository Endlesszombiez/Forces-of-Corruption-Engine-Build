#include "game/io/verbose_log.hpp"
#include "mesh_submission.hpp"
#include "frame_diagnostic_capture.hpp"
#include "game/application/development_session.hpp"
#include "frame_completion.hpp"
#include "frame_handoff.hpp"
#include "transform_state.hpp"
#include "frame_metrics.hpp"
#include "window_collection.hpp"
#include "device.hpp"
#include "device_cache.hpp"
#include "render_diagnostics.hpp"
#include "texture_cache.hpp"
#include "asset_manager_state.hpp"
#include "render_thread.hpp"
#include "ref_count.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "core/hook.hpp"
#include <cstdlib>
namespace engine::graphics {
namespace {
struct Owner {
 RefCountClass* Resource=nullptr;std::uint32_t Completed=0;bool Exit_Registered=false;
 ~Owner(){if(Resource)Resource->Release();Resource=nullptr;}
};
Owner& Storage() noexcept {static Owner owner;return owner;}
Frame_Recovery& Recovery() noexcept {static Frame_Recovery recovery=nullptr;return recovery;}
}
void Set_Frame_Recovery(Frame_Recovery recover) noexcept {Recovery()=recover;}
std::uint32_t& Completed_Render_Frames() noexcept {return Storage().Completed;}
RefCountClass* Deferred_Frame_Resource() noexcept {return Storage().Resource;}
void Assign_Deferred_Frame_Resource(RefCountClass* resource) {
 auto& current=Storage().Resource;if(current==resource)return;
 // Retain before publishing/releasing so replacing an alias is safe.
 if(resource)resource->AddRef();
 try {if(current)current->Release();}catch(...){if(resource)resource->Release();throw;}
 current=resource;
}
void Clear_Deferred_Frame_Resource(){auto& resource=Storage().Resource;if(resource)resource->Release();resource=nullptr;}
int Initialize_Frame_Resource_On_Exit() noexcept {
 auto& owner=Storage();if(owner.Exit_Registered)return 0;
 const auto status=std::atexit(Clear_Deferred_Frame_Resource);if(status==0)owner.Exit_Registered=true;return status;
}
HRESULT Complete_Render_Frame(){
 auto* assets=*Asset_Manager_Storage();if(!Device()||!Is_Render_Thread())return D3DERR_INVALIDCALL;if(!assets)return E_POINTER;
 const auto fault=frames::Consume_Failure();
 if(FAILED(fault)) {
  // Never expose a partial replay as a successful presentation. Resolve
  // device loss only here, after the caller has closed the entire scene.
  // A terminal Vulkan queue requires a new device, never a D3D9 reset.
  if(auto recover=Recovery();recover && fault!=D3DERR_DEVICEREMOVED) {
   const auto status=recover();
   verbose::Log("graphics","replay recovery fault=0x%08x reset=0x%08x",unsigned(fault),unsigned(status));
  }
  Reset_Device_Cache();
  Transforms().Dirty[0]=Transforms().Dirty[1]=1;
  Driver_Texture_Reloads(assets).Drain();
  Clear_Deferred_Frame_Resource();
  return fault;
 }
 engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::PresentBegin);
 Capture_Development_Frame(Completed_Render_Frames()+1);
 submission::Report();
 frame_metrics::Before_Present();
 const auto status=frames::Present_Window(Present_Render_Window);
 frame_metrics::Presented(status);
 if (verbose::Enabled()) {
  static HRESULT previous = S_OK;
  if (!Completed_Render_Frames() || status != previous)
   verbose::Log("graphics", "present frame=%u status=0x%08x", Completed_Render_Frames()+1, unsigned(status));
  previous = status;
 }
 engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::PresentReturned);
 engine::development::Trace_Startup_Present_Status(static_cast<std::int32_t>(status));
 if(status>=0)engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::PresentNonFailure);
 if(static_cast<std::uint32_t>(status)+0x7789f798u<=1){
  auto recover=Recovery();if(!recover)return E_UNEXPECTED;recover();
 }
 Invalidate_Device_Bindings();Advance_Render_Diagnostics();
 // The original 18a6a0/18a6b0 notifications both contain only RET 0.
 // Advancing the owned flags preserves their only observable frame transition.
 ++Completed_Render_Frames();Driver_Texture_Reloads(assets).Drain();Clear_Deferred_Frame_Resource();return status;
}
}
namespace leaf {
void End_Render_Frame_ZV(){engine::graphics::Complete_Render_Frame();}
}
REIMPL_REPLACE(0x140178250,leaf::End_Render_Frame_ZV);
REIMPL_REPLACE(0x1400139a0,engine::graphics::Initialize_Frame_Resource_On_Exit);
REIMPL_REPLACE(0x1407eb4b0,engine::graphics::Clear_Deferred_Frame_Resource);
