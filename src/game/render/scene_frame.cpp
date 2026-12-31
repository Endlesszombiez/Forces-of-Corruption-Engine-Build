#include "shadow_bounds.hpp"
#include "frame_handoff.hpp"
#include "view_visibility.hpp"
#include "frame_upload.hpp"
#include "primitive_buffers.hpp"
#include "primitive_effects.hpp"
#include "postprocess_resources.hpp"
#include "postprocess_pending.hpp"
#include "scene_frame.hpp"
#include "scene_retirement.hpp"
#include "particle_owner_dispatch.hpp"
#include "mesh_packet.hpp"
#include "mesh_inputs.hpp"
#include "pose_command.hpp"
#include "material_frame.hpp"
#include "rigid_scene.hpp"
#include "vulkan_display.hpp"
#include "device.hpp"
#include "game/application/development_session.hpp"
#include "simple_scene_membership.hpp"
#include "task_context.hpp"
#include "queued_geometry.hpp"
#include "queued_passes.hpp"
#include "camera_fitting.hpp"
#include "draw_profile.hpp"
#include "light_context.hpp"
#include "scene_render_settings.hpp"
#include "terrain_source.hpp"
#include "render_features.hpp"
#include "render_state.hpp"
#include "effect_lifecycle.hpp"
#include "polygon_geometry.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include <bit>
#include <new>
#include <cmath>
#include <cstring>
namespace engine::graphics {
namespace {
template<class F> F Slot(void* p,unsigned i){return reinterpret_cast<F>((*static_cast<void***>(p))[i]);}
struct Context_Lifetime {
 Render_Task_Context& Value;
 ~Context_Lifetime(){Clear_Render_Tasks(&Value);Destroy_Render_Task_Context(&Value);}
};
struct Box_Vectors {
 game_stl::Vector<Renderable_Bounds*> Full{},Partial{};
 ~Box_Vectors(){if(Partial.First)game_stl::Free_Storage(&Partial);if(Full.First)game_stl::Free_Storage(&Full);}
};
// 1b4120 consumes its vector. Keep classified vectors borrowed and transfer an
// exact-size copy, including the original allocation-overflow checks.
void Draw_Boxes(const game_stl::Vector<Renderable_Bounds*>& source,std::uint8_t r,std::uint8_t g,std::uint8_t b){
 game_stl::Vector<Renderable_Bounds*> copy{};
 const auto count=source.size();
 if(count>0x1fffffffffffffffULL)throw std::bad_array_new_length();
 if(count){copy.First=static_cast<Renderable_Bounds**>(game_stl::Allocate_Bytes(count*sizeof(void*)));copy.Last=copy.End=copy.First+count;std::memcpy(copy.First,source.First,count*sizeof(void*));}
 try{Draw_And_Clear_Cull_Boxes(&copy,r,g,b,1);}catch(...){if(copy.First)game_stl::Free_Storage(&copy);throw;}
}
}
float& Scene_Debug_Camera_Height() noexcept {static float height=1500;return height;}
void Set_Render_Context_Flags(void* p,std::uint32_t flags){auto& context=*static_cast<Render_Task_Context*>(p);context.Mask=flags;if(!(Render_Features().Distortion&0xff)||!context.Defaults.Storage[0])context.Mask&=~0x800u;}
static shadow_bounds::Limits Queued_Limits(void* p) {
 Draw_Profile::Span timer(Draw_Profile::Limits);
 auto& context=*static_cast<Render_Task_Context*>(p);
 shadow_bounds::Limits limits;
 for(auto& list:context.Lists)for(auto* n=list.Sentinel.Prev;n!=&list.Sentinel;n=n->Prev){
  auto* task=static_cast<std::byte*>(n->Links[1]);auto* box=*reinterpret_cast<Renderable_Bounds**>(task+0x20);
  limits.Add(box->Center,box->Extent);
 }
 return limits;
}
void Accumulate_Queued_Task_Bounds(void* p,float* out){
 Queued_Limits(p).Write(out,out+3);
}
static std::uintptr_t Drain_Pending(void* p,Scene_Retirement* proof){
 auto& scene=*static_cast<Scene*>(p);std::uintptr_t result=0;
 while(scene.Objects.Sentinel.RingNext!=&scene.Objects.Sentinel){
  void* removed=nullptr;auto* member=static_cast<MultiLinkedListMember*>(net::Take_Membership(&scene.Objects,&removed));
  auto* object=member&&reinterpret_cast<std::uintptr_t>(member)!=0x10?static_cast<Renderable*>(member):nullptr;
  if (proof) proof->Take(object,static_cast<Simple_Scene_Members*>(p)->Renderables.Count,Membership_Revision(p));
  if(object){object->AddRef();try{Slot<std::uintptr_t(*)(void*,void*)>(p,22)(p,object);}catch(...){object->Release();throw;}result=object->Release();}
  else result=Slot<std::uintptr_t(*)(void*,void*)>(p,22)(p,nullptr);
 }return result;
}
std::uintptr_t Drain_Scene_Pending(void* p){return Drain_Pending(p,nullptr);}
void Build_Scene_Debug_Camera(Camera_Geometry& debug,const Camera_Geometry& camera,float height){
 leaf::Copy_View_State_QI(&debug,&camera);
 const float x=camera.Transform[3],y=camera.Transform[7],z=camera.Transform[11];
 const float angle=std::atan2(camera.Transform[6],camera.Transform[2])+1.5707963705062866f;
 const bool trig=(std::bit_cast<std::uint32_t>(angle)&0x7f800000u)>0x1d000000u;
 const float sine=trig?std::sin(angle):angle,cosine=trig?std::cos(angle):1.f;
 debug.Near=10;debug.Far=10000;Update_Camera_Projection(debug);leaf::Update_Camera_Frusta_QP(&debug);
 const float matrix[]={cosine,-sine,0,-sine*500+x,sine,cosine,0,cosine*500+y,0,0,1,z+height};std::memcpy(debug.Transform,matrix,sizeof matrix);
 leaf::Invert_Affine_Matrix_RC(&debug,debug.Inverse);leaf::Update_Camera_Frusta_QP(&debug);
}
namespace {
// Keys never leave the actor. A draw range is eligible for a single
// following presentation of this same view. Translations can share only
// immutable inputs and still extract every pass for the new camera.
struct World_Key {
 std::uintptr_t scene,mode;
 unsigned long long generation,serial,membership;
 unsigned sync,birth,count,flags;
 Camera_Geometry view;
 // A prediction only. The next extraction checks the actual queued bounds
 // after every main-pass callback, even on an identical membership revision.
 Renderable_Bounds shadow_bounds{};
 bool shadow_valid=false;
 rigid::Matrix start{};
 unsigned long long translated_track=0;
 Scene_Defaults defaults;
 Render_Feature_State features;
 float light[60];
 unsigned char fog[33];
 float time;
 bool Same_World(const World_Key& other) const noexcept {
  return scene==other.scene && mode==other.mode && generation==other.generation &&
   sync==other.sync && birth==other.birth && count==other.count && flags==other.flags &&
   serial+1==other.serial && membership==other.membership && time==other.time &&
   !std::memcmp(&defaults,&other.defaults,sizeof defaults) &&
   !std::memcmp(&features,&other.features,sizeof features) &&
   !std::memcmp(light,other.light,sizeof light) && !std::memcmp(fog,other.fog,sizeof fog);
 }
};
thread_local World_Key published{};
// The last observed box is only a prediction. A translated display can
// consume the world pass without erasing this hint for the next tick.
struct Shadow_Hint {
 std::uintptr_t scene=0;
 unsigned long long generation=0;
 unsigned birth=0,sync=0;
 Renderable_Bounds bounds{};
 shadow_bounds::Limits missing{};
 bool Matches(const World_Key& key) const noexcept {
  return scene && scene==key.scene && generation==key.generation && birth==key.birth && key.sync-sync<=1;
 }
};
thread_local Shadow_Hint shadow_hint;
struct Shadow_Sample {
 visibility::Shadow_Queue::Lease lease;
 unsigned long long serial=0;
 long long collection=0;
 const visibility::View_Request* orders=nullptr;
 const visibility::Shadow_Request* sun=nullptr;
 unsigned long long sequence=0;
 bool verify=false,primary=false,deferred=false,closed=false;
 long long cut=0;
 // ACT copies only. A late worker still owns the submitted request.
 long long queued=0,traverse_begin=0,traverse_end=0;
 unsigned suffix=0,tasks=0;
 ~Shadow_Sample() {
  // A late job retains the pin until recycling or shutdown.
  if (primary) if (const auto* done=lease.Poll()) done->tick.storage.reset();
 }
 void Miss(const char* reason) const noexcept {
  std::fprintf(stderr,"Fork %s fallback serial=%llu reason=%s\n",primary ? "sun" : "shadow",serial,reason);
 }
 // Call only after polling, or when no poll will follow. The write must not
 // give the worker extra time before its deadline.
 void Report_Traversal() const noexcept {
  if (closed && collection)
   std::fprintf(stderr,"Fork closed traversal serial=%llu queued=%lld begin=%lld end=%lld tasks=%u\n",
                serial,queued,traverse_begin,traverse_end,tasks);
 }
 void Start(const frames::Tape* to,const World_Key& key,const Camera_Geometry& initial,
            const Light_Vector3& direction,const Renderable_Bounds* prefix=nullptr) {
  if (!frames::independent_registers || !to || to!=frames::capturing) return;
  primary=!to->view_source;
  if (primary ? (!key.serial || !frames::tick_assets || to->source) : !to->view_open) return;
  static const auto mode=development::Background() ? development::Environment("EAW_FORK_SHADOW_FRAMES") : "";
  if (mode!="verify" && mode!="worker") return;
  verify=mode=="verify";
  serial=to->serial;
  const auto* from=to->view_source;
  const visibility::Tick_Packet* paid=nullptr;
  if (primary) {
   auto& ticks=visibility::ticks;
   if (!shadow_hint.Matches(key)) return Miss("cold");
   if (!ticks.lease || !ticks.Owns(reinterpret_cast<const void*>(key.scene),key.generation,to->frame,key.birth) ||
       ticks.membership!=key.membership) return Miss("publication");
   paid=ticks.lease->Poll();
   if (!paid) return Miss("pending");
   sequence=ticks.sequence;
   // An old box seldom survives a large moving fleet. Predict from
   // this queue while callbacks are still due. Do not acquire a job
   // or carry a borrowed packet across the cut.
   if (!prefix && paid->trees[0].accepted>=512) {
    deferred=true;
    static const bool finish=development::Environment("EAW_FORK_CLOSED_BOUNDS")=="1";
    closed=finish;
    return;
   }
  } else {
   if (!key.shadow_valid) return Miss("disabled");
   if (!from->visibility || from->serial+1!=serial || from->generation!=to->generation ||
       from->frame!=to->frame || from->device!=to->device || from->result.errors ||
       ((from->controls^_mm_getcsr())&~63u)) return Miss("source");
  }
  auto& pool=visibility::shadows;
  if (!pool) pool.reset(new(std::nothrow) visibility::Shadow_Queue);
  auto* job=pool ? lease.Acquire(*pool) : nullptr;
  if (!job) return Miss("capacity");
  job->closed=closed;
  auto& view=job->view;
  view.snapshot.reset();
  job->tick.sequence=0;
  job->tick.storage.reset();
  if (primary) {
   if (!job->tick.Pin(*paid,sequence)) return Miss("pin");
  } else {
   view.snapshot=std::static_pointer_cast<const visibility::Snapshot>(from->Pin_Visibility());
   if (!view.snapshot) return Miss("snapshot");
  }
  view.source=primary ? 0 : from->serial;
  view.serial=serial;
  view.frame=to->frame;
  view.generation=to->generation;
  auto& fit=job->fit;
  fit.initial=initial;
  fit.view=key.view;
  fit.distance=Shadow_Distance();
  const auto& box=prefix ? *prefix : primary ? shadow_hint.bounds : key.shadow_bounds;
  std::memcpy(fit.bounds,&box,sizeof fit.bounds);
  std::memcpy(fit.direction,&direction,sizeof fit.direction);
  view.queued=queued=frames::Stamp();
  if (!lease.Submit()) { view.snapshot.reset(); job->tick.storage.reset(); return Miss("submit"); }
  collection=frames::Stamp();
 }
 bool Fit(Camera_Geometry& target,const Light_Vector3& direction,const Renderable_Bounds& bounds,
          const void* view,const frames::Tape* to) {
  auto native=[&]{return view && Fit_Camera_To_Box(&target,&direction.X,&bounds,view,0);};
  if (deferred) Miss("prefix_unavailable");
  if (!collection) return native();
  const auto* done=lease.Poll();
  const auto collected=frames::Stamp();
  Report_Traversal();
  if (!done) { Miss("late"); return native(); }
  const auto& request=done->view;
  request.snapshot.reset();
  const auto& fit=done->fit;
  const auto* from=to && to==frames::capturing && to->serial==serial && to->view_open ? to->view_source : nullptr;
  const float distance=Shadow_Distance();
  const bool valid=primary ? to && to==frames::capturing && to->serial==serial && !to->source && !to->view_source &&
      sequence==visibility::ticks.sequence && sequence==done->tick.sequence && done->tick.storage :
      from && request.source==from->serial;
  const char* miss=!valid || request.serial!=serial ||
      request.generation!=to->generation || request.frame!=to->frame ||
      !request.end || !request.thread || request.thread==GetCurrentThreadId() ? "generation" :
      ((request.controls^_mm_getcsr())&~63u) ? "controls" :
      std::memcmp(&target,&fit.initial,sizeof target) || !view || std::memcmp(view,&fit.view,sizeof fit.view) ? "camera" :
      std::memcmp(&direction,fit.direction,sizeof fit.direction) || std::memcmp(&distance,&fit.distance,sizeof distance) ?
      "lighting" : nullptr;
  if (miss) { Miss(miss); return native(); }
  const bool refit=std::memcmp(&bounds,fit.bounds,sizeof fit.bounds)!=0;
  if (closed) std::fprintf(stderr,"Fork bounds closed serial=%llu remaining=%u cut=%lld queued=%lld exact=%u\n",
                           serial,suffix,cut,request.queued,unsigned(!refit));
  else if (suffix) std::fprintf(stderr,"Fork bounds prefix serial=%llu remaining=%u exact=%u\n",
                          serial,suffix,unsigned(!refit));
  if (refit) {
   // Do not install a predicted camera or workspace if the scene changed.
   // The light traversal can still use individually certified decisions.
   const auto actual=native();
   if (!primary || closed || !visibility::ticks.verify || !fit.fits || !actual) {
    Miss("bounds");
    return actual;
   }
  } else {
   if (verify) {
    const auto actual=native();
    if (!fit.Matches(actual,target)) { Miss("mismatch"); return actual; }
   } else fit.Publish();
   target=fit.output;
  }
  if (primary) sun=done;
  else orders=&request;
  std::fprintf(stderr,"Fork %s=%llu serial=%llu sync=%u generation=%llu thread=%u queued=%lld started=%lld classified=%lld end=%lld collect=%lld collected=%lld fits=%u checked=%u\n",
   refit ? "sun refit sequence" : primary ? "sun fit sequence" : "shadow fit source",
   primary ? sequence : request.source,
   serial,request.frame,request.generation,request.thread,request.queued,done->started,request.start,
   request.end,collection,collected,unsigned(fit.fits),unsigned(verify && !refit));
  return fit.fits;
 }
};
struct World_Sample {
 frames::World_Command_Observation commands;
 frames::Tape* packet=nullptr;
 // This scope may consume a paid CPU publication without offering a new
 // range for replay. Keep the two admissions independent at alpha one.
 frames::Tape* collection=nullptr;
 World_Key key{};
 Scene_Retirement retiring;
 visibility::Observed_Order observed[2];
 unsigned long long paid_sequence=0;
 bool draining_endpoint=false,rebound=false;
 bool Track(const Scene& scene,const Simple_Scene_Members& members) noexcept {
  const auto& pending=scene.Objects;
  for (auto* node=pending.Sentinel.RingNext;node!=&pending.Sentinel;node=node->RingNext) {
   const auto* member=static_cast<const MultiLinkedListMember*>(node->Reserved18);
   if (!member || reinterpret_cast<std::uintptr_t>(member)==0x10) return false;
   const auto* group=static_cast<const Renderable*>(member);
   if (!Native_Particle_Group(group) || group->Parent!=&scene || !retiring.Add(group)) return false;
  }
  paid_sequence=visibility::ticks.sequence;
  return retiring.Start(pending.Count,members.Renderables.Count,key.membership);
 }
 void Check_Tasks(const Render_Task_Context& context) noexcept {
  if (!retiring.Active() || !packet || packet!=frames::capturing) return;
  for (const auto& list:context.Lists) {
   unsigned remaining=list.Count;
   for (auto* node=list.Sentinel.Next;node!=&list.Sentinel;node=node->Next) {
    auto* task=static_cast<const Render_Task*>(node->Links[1]);
    if (!remaining || !task) { retiring.Reject("retirement_tasks"); return; }
    --remaining;
    retiring.Task(task->Task);
    if (retiring.Error()) return;
   }
   if (remaining) { retiring.Reject("retirement_tasks"); return; }
  }
 }
 void Drain(Scene& scene,const Simple_Scene_Members& members) {
  if (!retiring.Active() || !packet || packet!=frames::capturing || packet->rejected) {
   Drain_Scene_Pending(&scene);
   return;
  }
  retiring.Check(scene.Objects.Count,members.Renderables.Count,Membership_Revision(&scene));
  Drain_Pending(&scene,&retiring);
  if (packet!=frames::capturing || packet->serial!=key.serial) return;
  const auto version=Membership_Revision(&scene);
  if (!retiring.Finish(scene.Objects.Count,members.Renderables.Count,version)) {
   packet->rejected=retiring.Error();
   frames::Reject_World(packet->rejected);
   return;
  }
  // Only the membership change proven above may be reflected in the new
  // key. A fresh endpoint may revalidate numeric cull results, but
  // never resolve pre-drain ordinals against the old pointer directory.
  if (rigid::epoch==key.generation &&
      motion::Scene_Birth(scene.Transform)==key.birth)
   visibility::ticks.After_Drain(&scene,key.generation,key.birth,paid_sequence,key.membership,
                                 version,retiring.Count(),*packet);
  key.count=members.Renderables.Count;
  key.membership=version;
  published=key;
  std::fprintf(stderr,"Fork scene retired serial=%llu groups=%u\n",key.serial,retiring.Count());
 }
 void Close_Endpoint() noexcept {
  if (!packet && collection && collection==frames::capturing && key.serial)
   collection->Close_Endpoint(key.serial);
 }
 ~World_Sample() {
  Close_Endpoint();
  if (packet && packet==frames::capturing) packet->view_open=false;
 }
 void Identify(Scene& scene,const Simple_Scene_Members& members,const Camera_Geometry& camera,
               unsigned flags,const frames::Tape& tape) noexcept {
  key.scene=reinterpret_cast<std::uintptr_t>(&scene);
  key.mode=rigid::mode_key;
  key.generation=rigid::epoch;
  key.serial=tape.serial;
  key.sync=tape.frame;
  key.count=members.Renderables.Count;
  key.flags=flags | (unsigned(members.Fit_Camera)<<31);
  key.view=camera;
 }
 bool Begin(Scene& scene,Simple_Scene_Members& members,const Camera_Geometry& camera,
            const Light_Context& light,unsigned flags,bool translated) noexcept {
  auto* tape=frames::capturing;
  if (!frames::scene_reuse || !tape || !rigid::active || !rigid::in_world ||
      tape->source || tape->view_source || tape->world.before || !(rigid::fraction>=0)) return false;
  // Exclude sky layers and preview scenes. Only the populated tactical
  // layer has enough independent objects to justify a retained range.
  if (members.Renderables.Count<16 || rigid::active->Sky_Layer()) return false;
  if (!members.Submit || members.Debug_Camera || scene.Terrain || (flags&6) || camera.Orthographic) {
   frames::Reject_World("unsupported_layer");
   return false;
  }
  // Observe the live layer even when pending removals disallow reuse.
  // Do not bind the observer to collection, publication or the world lease.
  static const bool profile=[]() noexcept {
   try {
    return development::Background() && development::Environment("EAW_FORK_WORK_PROFILE")=="1" &&
           development::Environment("EAW_FORK_BEHAVIORS")=="1";
   } catch (...) { return false; }
  }();
  if (profile) commands.Begin(*tape);
  // A fresh collection still runs every callback, postprocess and deferred
  // removal. Only skipping that work requires empty queues. Do not publish
  // a replay range, pin a previous view or rename uploads on this branch.
  key.membership=Membership_Revision(&scene);
  key.birth=motion::Scene_Birth(scene.Transform);
  const char* obstruction=Postprocess().Mode ? "postprocess" :
      Primitive_Render_Queue().First!=Primitive_Render_Queue().Last ? "pending_primitives" : nullptr;
  const bool pending_endpoint=!obstruction && scene.Objects.Count && rigid::fraction==1.f;
  if (!obstruction && scene.Objects.Count) {
   if (rigid::fraction>=1.f || !visibility::ticks.Owns(&scene,rigid::epoch,tape->frame,key.birth))
    obstruction="pending_removal";
   else if (!Track(scene,members)) obstruction="untracked_removal";
  }
  if (obstruction) {
   frames::Reject_World(obstruction);
   if (tape->begins==1 && !tape->ends && !frames::Has_Open_Uploads() &&
       visibility::ticks.Owns(&scene,rigid::epoch,tape->frame,key.birth)) {
    collection=tape;
    rigid::active->Bind_Endpoint();
    // Keep every native callback and the normal removal path. A queued
    // removal prevents replay but does not invalidate the current membership
    // until drained. Seal still rechecks all live inputs after collection.
    if (pending_endpoint && frames::tick_assets && !tape->endpoint_only) {
     Identify(scene,members,camera,flags,*tape);
     paid_sequence=visibility::ticks.sequence;
     std::fprintf(stderr,"Fork removal collection serial=%llu sequence=%llu pending=%u\n",
                  key.serial,paid_sequence,unsigned(scene.Objects.Count));
    }
   }
   return false;
  }
  // All draws from the preceding layer are closed. Force allocation
  // renaming for this layer's first writes, validate every actual upload
  // again at unlock, and leave the old GPU allocation to the driver.
  if (frames::Has_Open_Uploads()) { frames::Reject_World("pending_mapping"); return false; }
  if (tape->uploaded) {
   Reset_Primitive_Buffer_Ranges();
   tape->uploaded=false;
  }
  Identify(scene,members,camera,flags,*tape);
  if (rigid::camera_frames && rigid::history) {
   // At alpha one Visual_Camera uses the live endpoint. Check the same
   // history for a continuous translation without modifying the camera.
   const auto& views=rigid::history->views;
   if ((translated || rigid::fraction==1.f) && views.Translate(0.f,key.start))
    key.translated_track=views.Identity();
  }
  key.defaults=scene.Defaults;
  key.features=Render_Features();
  key.time=scene.Time;
  std::memcpy(key.light,&light.Ambient,sizeof key.light);
  std::memcpy(key.fog,scene.Background,sizeof key.fog);
  if (retiring.Active()) {
   // The source draw is compulsory. Only a later identical view may
   // consume it after all callbacks and the exact drain have finished.
   published={};
   key.translated_track=0;
  }
  if (published.serial && published.sync==key.sync) {
   const bool same_world=published.Same_World(key);
   const bool same_view=!std::memcmp(&key.view,&published.view,sizeof key.view);
   if (same_world && same_view) {
    // A movie upload can consistently land on the second display.
    // In verification mode, use the ordinary fresh path at a due endpoint
    // even if the first display would also be safe to resample.
    const bool fresh=frames::verify_endpoints && rigid::fraction==1.f &&
        visibility::ticks.Owns(&scene,rigid::epoch,tape->frame,key.birth);
    if (fresh) std::fprintf(stderr,"Fork fresh view serial=%llu sync=%u prior=%llu\n",
                            key.serial,key.sync,published.serial);
    if (!fresh && frames::Reuse_World(published.serial,rigid::fraction)) {
     // Preserve the camera history and diagnostics of this real layer.
     rigid::active->Reused(camera);
     published={};
     Reset_Primitive_Buffer_Ranges();
     return true;
    }
   } else if (same_world && key.translated_track && key.translated_track==published.translated_track &&
              frames::Translated_View(published.view,key.view)) {
    if (frames::Pin_View(published.serial,rigid::fraction)) {
     rigid::active->Bind_Endpoint();
     collection=packet=tape;
     packet->scene_view=lasers::View::Copy(key.view);
     packet->view_identity=key.translated_track;
     packet->view_epoch=key.generation;
     key.shadow_bounds=published.shadow_bounds;
     key.shadow_valid=published.shadow_valid;
     published={};
     return false; // Fresh camera, visibility, shadow fitting and callbacks.
    }
   } else frames::Reject_World(!same_view ? "view_change" :
            key.time!=published.time ? "time_change" : (key.count!=published.count || key.membership!=published.membership) ? "membership_change" :
            std::memcmp(key.light,published.light,sizeof key.light) ? "light_change" : "scene_change");
  }
  if (frames::Open_World(rigid::fraction)) collection=packet=tape;
  else if (rigid::fraction==1.f && tape==frames::capturing && !tape->world.before &&
           !tape->source && !tape->view_source && tape->begins==1 && !tape->ends) {
   rigid::active->Bind_Endpoint();
   paid_sequence=visibility::ticks.sequence;
   collection=tape;
  }
  return false;
 }
 void Close(const Scene& scene,const Simple_Scene_Members& members) noexcept {
  // Callbacks can invalidate the original tick lease without flushing
  // the tape. Validate again here, before deferred scene removals drain.
  if (!packet && collection && collection==frames::capturing && key.serial==collection->serial &&
      collection->endpoint_open && !frames::Has_Open_Uploads()) {
   const auto& tick=visibility::ticks;
   if (tick.sequence==paid_sequence && key.sync==collection->frame && key.mode==rigid::mode_key &&
       key.generation==rigid::epoch && rigid::fraction==1.f && key.count==members.Renderables.Count &&
       key.membership==Membership_Revision(&scene) && (tick.membership==key.membership || rebound) &&
       tick.birth==key.birth && tick.Owns(&scene,rigid::epoch,key.sync,motion::Scene_Birth(scene.Transform)))
    mesh_world::Endpoint_Pass::Seal(*collection);
  }
  Close_Endpoint();
  if (!packet && scene.Camera) commands.Close();
  if (!packet || packet!=frames::capturing) return;
  if (packet->view_source) {
   packet->view_open=false;
   return;
  }
  if (retiring.Error()) packet->Reject_Reuse(retiring.Error());
  if (frames::Has_Open_Uploads()) packet->Reject_Reuse("open_world_mapping");
  if (rigid::history) {
   packet->scene_view=lasers::View::Copy(key.view);
   packet->view_identity=rigid::history->views.Identity();
   packet->view_epoch=key.generation;
  }
  packet->Close_World();
  if (scene.Camera) commands.Close();
  // The unblended camera is the natural endpoint of this tick. A prediction
  // is optional. A translated draw resolves the actual planes on the frozen trees.
  if (key.translated_track && scene.Camera && !packet->rejected) {
   auto* a=members.Static_Tree;
   auto* b=members.Dynamic_Tree;
   const auto& endpoint=*static_cast<const Camera_Geometry*>(scene.Camera);
   if (frames::Translated_View(key.view,endpoint) &&
       !visibility::Snapshot::Publish(*packet,a,a ? a->Count : 0,b,b ? b->Count : 0,endpoint,
                                      &scene,key.generation,key.membership,key.birth,observed))
    frames::Reject_World(a && b ? "visibility_capacity" : "visibility_no_tree");
  }
  if (!retiring.Active()) published=key;
 }
};
float Min(float a,float b){return a<b?a:b;}float Max(float a,float b){return a>b?a:b;}
template<class Quality,class Terrain>void Frame(void* p,std::uint32_t flags,Quality quality,Terrain terrain,float debug_height){
 // Nested callbacks append to the outer command range but have their
 // own membership and drain. Never reuse the combined range.
 if (auto* tape=frames::capturing) {
  mesh_world::Sky_Pass::Interrupt(*tape);
  tape->Reject_Reuse("nested_scene");
  frames::World_Command_Observation::Interrupt(*tape);
 }
 Draw_Profile::Span timer(Draw_Profile::Scene);
 auto& scene=*static_cast<Scene*>(p);auto& members=*static_cast<Simple_Scene_Members*>(p);
 // A sampled camera lives through task cleanup. Never install this copy
 // in the game mode, picking controller or the scene's camera slot.
 Camera_Geometry visual;
 // Declare before Context_Lifetime. Task deletion can run during unwind.
 scene_lights::Scope lighting;
 mesh_batch::Arena batch;
 materials::Frame materials;
 mesh_inputs::Frame inputs;
 Render_Task_Context context;Construct_Render_Task_Context(&context,scene.Camera,p);Context_Lifetime lifetime{context};context.Enabled=flags;
 shader_jobs::Scene shader_scene(&context);
 rigid::Scene poses(&context,p);
 Apply_Scene_Render_Settings(p);
 rigid::Matrix sampled{};
 const bool translated=rigid::camera_frames && scene.Camera && !members.Debug_Camera &&
    members.Submit && poses.Visual_Camera(*static_cast<Camera_Geometry*>(scene.Camera),sampled);
 if(translated){
  std::memcpy(&visual,scene.Camera,sizeof visual);
  std::memcpy(visual.Transform,sampled.row,sizeof sampled.row);
  leaf::Invert_Affine_Matrix_RC(visual.Transform,visual.Inverse);
  leaf::Update_Camera_Frusta_QP(&visual);
  context.Context=&visual;
 }
 if (development::Background() && Vulkan_Active()) {
  // Inspect the bound scene surface and viewport before composition or overlays.
  static bool reported = false;
  IDirect3DSurface9* target = nullptr;
  if (!reported && Device() && SUCCEEDED(Device()->GetRenderTarget(0, &target))) {
   D3DSURFACE_DESC desc{};
   D3DVIEWPORT9 viewport{};
   if (SUCCEEDED(target->GetDesc(&desc)) && SUCCEEDED(Device()->GetViewport(&viewport)) &&
       desc.Width == viewport.Width && desc.Height == viewport.Height &&
       (!Native_4K_Active() || (desc.Width == UHD_Width && desc.Height == UHD_Height))) {
    std::fprintf(stderr, "Scene target: %ux%u viewport=%ux%u\n", desc.Width, desc.Height, viewport.Width, viewport.Height);
    reported = true;
   }
   target->Release();
  }
 }
 *Lighting_Field<float,0x140a704d8>()=scene.Time;const float clock[]={scene.Time,scene.Time,scene.Time,scene.Time};std::memcpy(Lighting_Field<void,0x140a701f0>(),clock,sizeof clock);
 const auto light_tick=rigid::tick;
 const bool track_light=frames::tick_assets && rigid::active==&poses;
 const char* layer_light="publication";
 if (track_light && tick_transforms::Published(rigid::mode_key,rigid::epoch,light_tick)) {
  const auto& journal=*tick_transforms::journal;
  const bool background=poses.Sky_Layer();
  const auto& layer=background ? journal.background : journal.ambient;
  const auto birth=motion::Scene_Birth(scene.Transform);
  const auto revision=Membership_Revision(p);
  const bool drained=!background && frames::capturing &&
      layer.After_Drain(p,birth,revision,rigid::epoch,light_tick,visibility::ticks,*frames::capturing);
  layer_light=!drained && !layer.Matches(p,birth,revision) ? "identity" :
              !lighting.Bind(layer,members.Light) ? "changed" : background ? "sky" : drained ? "drained" : "world";
 }
 // QueueB stays native. A callback can modify local lighting and those
 // tasks must then take the normal path at their actual coefficient read.
 auto& light=*reinterpret_cast<Light_Context*>(members.Light);
 const auto& staged=scene_lights::active==&lighting ? lighting.data.light : light;
 const auto report_light=[&](const char* outcome) {
  if (track_light)
   std::fprintf(stderr,"Fork layer light sync=%u source=%s hits=%u changed=%u oriented=%u rejected=%u result=%s\n",
                light_tick,layer_light,lighting.hits,lighting.changed,lighting.oriented,lighting.direction_misses,outcome);
 };
 Stage_Light_Context(&staged);
 context.QueueB[context.QueueB_Count++]=light.Coefficients;
 Camera_Geometry fitted{};leaf::Construct_Float_Defaults_KJ(&fitted);const auto direction=staged.Directions[0];
 if(flags&6){Initialize_Render_Context_Defaults(&context.Defaults);*reinterpret_cast<std::uint16_t*>(context.Defaults.Storage)=0;Set_Render_Context_Flags(&context,0x12b);}
 else{std::memcpy(&context.Defaults,&scene.Defaults,sizeof scene.Defaults);Set_Render_Context_Flags(&context,0xbbf);}
 // Shadow fitting temporarily replaces Context. Derive its volume from
 // the visual view and restore that same view for all queued passes.
 const auto view=[&]() -> void* {return translated ? &visual : scene.Camera;};
 // Do not infer layer ownership from scene size. Retain the exact
 // collector across callbacks and reject nested or replaced collections.
 auto* sky=frames::tick_assets && rigid::active==&poses && poses.Sky_Layer() ? frames::capturing : nullptr;
 const auto sky_serial=sky ? sky->serial : 0;
 mesh_world::Sky_Collection sky_program;
 // The whole-display reuse gate validates only the RTS view. A new sky
 // visit needs fresh lighting and camera rows even within the same tick.
 if (sky && sky->body.open && !sky->body.veto) sky->body.veto="body_sky";
 const auto sky_revision=sky ? Membership_Revision(p) : 0;
 const auto sky_birth=sky ? motion::Scene_Birth(scene.Transform) : 0;
 const auto sky_epoch=rigid::epoch;
 const auto sky_sequence=sky ? visibility::ticks.sequence : 0;
 const auto sky_camera=sky ? scene.Camera : nullptr;
 const auto managed=[]() noexcept {
  const auto& r=Postprocess().Resources;
  return frames::sky_fetch::Managed{r.Indices,r.Vertices,r.Declaration};
 };
 const auto sky_resources=sky ? managed() : frames::sky_fetch::Managed{};
 const auto current_sky=[&]() noexcept {
  return sky && sky==frames::capturing && sky->serial==sky_serial && rigid::active==&poses &&
      rigid::epoch==sky_epoch && rigid::tick==light_tick && poses.Sky_Layer() &&
      sky_birth==motion::Scene_Birth(scene.Transform) && sky_revision==Membership_Revision(p) &&
      visibility::ticks.sequence==sky_sequence && sky_camera && scene.Camera==sky_camera &&
      managed()==sky_resources;
 };
 if (sky && members.Submit && !members.Debug_Camera && !scene.Terrain && !(flags&6) &&
     !sky->sky_geometry && !sky->sky_material && !sky->offer && !sky->source && !sky->view_source &&
     !sky->world.before && !frames::Has_Open_Uploads() && !mesh_inputs::Frame::Active()) {
  const auto& source=visibility::ticks.sky;
  if (source.Current({reinterpret_cast<std::uintptr_t>(p),rigid::epoch,sky_revision,
                      motion::Scene_Birth(scene.Transform)},sky->frame) &&
      source.device==sky->device && source.generation==sky->generation)
   batch.Begin(&context,sky_serial,source.routes,false,true);
 }
 World_Sample sample;
 if (scene.Camera && sample.Begin(scene,members,*static_cast<Camera_Geometry*>(view()),staged,flags,translated)) {
  report_light("reuse");
  context.QueueB[--context.QueueB_Count]=nullptr;
  Drain_Scene_Pending(p);
  return;
 }
 // Only borrow lookup hints before callbacks. Both the catalogue and
 // the underlying inputs must pass the full seal after shadow collection.
 auto& paid=visibility::ticks;
 if (sample.collection && sample.collection==frames::capturing && frames::tick_assets &&
     paid.Owns(&scene,rigid::epoch,sample.collection->frame,sample.key.birth)) {
  // Peek only to enable numeric hints. The main visibility collection must
  // consume this exact proof and recheck both live trees before any lease.
  sample.draining_endpoint=!sample.packet && sample.key.serial && sample.paid_sequence==paid.sequence &&
      paid.Matches_Drain(*sample.collection,sample.key.membership);
  if (paid.membership==sample.key.membership || sample.draining_endpoint)
   batch.Begin(&context,sample.collection->serial,paid.assets.batches,!sample.packet && sample.key.serial);
 }
 // A mode transition can clear the camera in a collection callback.
 // Do not fit the old visual copy, publish a partial range, or render a
 // shadow list into a scene that has lost its view.
 const auto lost_camera=[&] {
  if (scene.Camera) return false;
  report_light("camera");
  published={};
  if (auto* t=frames::capturing; t && t==sample.packet && t->serial==sample.key.serial) {
   frames::Reject_World("camera_cleared");
   t->Reject_Reuse("camera_cleared");
   if (t->offer) t->Close_World();
   t->view_open=false;
  }
  context.Context=nullptr;
  Clear_Render_Tasks(&context);
  context.QueueB[--context.QueueB_Count]=nullptr;
  Drain_Scene_Pending(p);
  return true;
 };
 Retirement_Watch watch(sample.retiring);
 if(scene.Terrain)terrain(scene.Terrain,&context);
 if (lost_camera()) return;
 Renderable_Bounds bounds{}; // A disabled layer can still have a debug camera.
 if(members.Submit){
  Shadow_Sample prediction;
  shadow_bounds::Limits observed,missing;
  prediction.Start(sample.collection,sample.key,fitted,direction);
  {
   Draw_Profile::Span collect(Draw_Profile::Collect);
   visibility::Collection visibility_scope(p,&context,members.Static_Tree,members.Dynamic_Tree,sample.collection,
       rigid::epoch,sample.key.membership,sample.key.birth);
   if (sample.key.translated_track) visibility_scope.source_order=sample.observed;
   shadow_bounds::Collection queued(prediction.deferred ? &context : nullptr);
   auto publish=[&](unsigned left,bool finish=false) {
    const auto* tape=frames::capturing;
    if (!prediction.deferred || !tape || tape!=sample.collection || tape->serial!=prediction.serial ||
        tape->source || tape->view_source || !scene.Camera || !members.Fit_Camera || scene.Terrain ||
        (context.Enabled&6) || prediction.sequence!=visibility::ticks.sequence ||
        sample.key.generation!=rigid::epoch || sample.key.membership!=Membership_Revision(p) ||
        sample.key.birth!=motion::Scene_Birth(scene.Transform)) return;
    Renderable_Bounds prefix{};
    if (!shadow_hint.Matches(sample.key)) return;
    if (finish) {
     if (!prediction.closed || !prediction.cut || !prediction.suffix || !queued.Close(observed)) return;
     observed.Write(prefix.Center,prefix.Extent);
    } else {
     if (!queued.Cut(observed,prediction.closed)) return;
     prediction.suffix=left;
     if (prediction.closed) {
      prediction.cut=frames::Stamp();
      return;
     }
     observed.Predict(shadow_hint.missing).Write(prefix.Center,prefix.Extent);
    }
    prediction.deferred=false;
    prediction.Start(tape,sample.key,fitted,direction,&prefix);
   };
   if (prediction.deferred) visibility_scope.prefix.Attach(publish);
   Slot<void(*)(void*,void*)>(p,8)(p,&context);
   if (sample.draining_endpoint && sample.collection==frames::capturing)
    sample.rebound=visibility_scope.Rebound(*sample.collection,sample.paid_sequence);
   // Both callback chains have returned. Fit the submitted numeric
   // union concurrently with ACT collecting the final native task bounds.
   // No job spans a callback or receives a task pointer on this path.
   if (prediction.closed) publish(0,true);
   if (scene.Camera) {
    const bool timed=prediction.closed && prediction.collection;
    if (timed) prediction.traverse_begin=frames::Stamp();
    const auto final_limits=Queued_Limits(&context);
    if (timed) {
     prediction.traverse_end=frames::Stamp();
     for (const auto& list:context.Lists) prediction.tasks+=list.Count;
    }
    final_limits.Write(bounds.Center,bounds.Extent);
    if (prediction.suffix && !prediction.closed) missing=final_limits.Missing(observed);
   }
  }
  if (lost_camera()) return;
  if(scene.Terrain){
   float t[6];Terrain_Height_Bounds(scene.Terrain,t);float bottom=t[2]-t[5],old=bounds.Center[2]-bounds.Extent[2];
   if(bottom>old){bottom=Max(old,bottom);const float top=Min((t[5]+t[2])*1.5f,bounds.Extent[2]+bounds.Center[2]);
    for(unsigned a=0;a<2;++a){const float lo=Max(t[a]-t[a+3],bounds.Center[a]-bounds.Extent[a]),hi=Min(t[a+3]+t[a],bounds.Extent[a]+bounds.Center[a]);bounds.Center[a]=(hi+lo)*.5f;bounds.Extent[a]=std::fabs(hi-lo)*.5f;}
    bounds.Center[2]=(top+bottom)*.5f;bounds.Extent[2]=std::fabs(top-bottom)*.5f;
   }
  }
  if(members.Fit_Camera&&!(context.Enabled&6)){
   Draw_Profile::Span shadow(Draw_Profile::Shadow);
   sample.key.shadow_bounds=bounds;
   sample.key.shadow_valid=true;
   if (prediction.primary && prediction.serial)
    shadow_hint={sample.key.scene,sample.key.generation,sample.key.birth,sample.key.sync,bounds,missing};
   const bool fit=prediction.Fit(fitted,direction,bounds,view(),sample.collection);
   if(members.Fit_Camera&&fit&&!(context.Enabled&6)){
    context.Context=&fitted;
    Set_Render_Context_Flags(&context,0x40);
    if ((prediction.orders || prediction.sun) && sample.collection==frames::capturing && Membership_Revision(p)==sample.key.membership &&
        rigid::epoch==sample.key.generation && motion::Scene_Birth(scene.Transform)==sample.key.birth) {
     visibility::Collection order(p,&context,members.Static_Tree,members.Dynamic_Tree,sample.collection,
                                 rigid::epoch,sample.key.membership,sample.key.birth);
     order.shadow=prediction.orders;
     order.sun=prediction.sun;
     Slot<void(*)(void*,void*)>(p,8)(p,&context);
     if (!order.visited) prediction.Miss("dispatch");
     else if (order.visited==1)
      std::fprintf(stderr,"Fork %s miss serial=%llu tree=1 reason=dispatch\n",
                   prediction.sun ? "sun" : "shadow",prediction.serial);
    } else {
     if (prediction.orders || prediction.sun) prediction.Miss("membership");
     Slot<void(*)(void*,void*)>(p,8)(p,&context);
    }
   }
  } else if (prediction.collection || prediction.deferred) {
   prediction.Report_Traversal();
   prediction.Miss("settings");
  }
 }
 if (lost_camera()) return;
 Camera_Geometry debug;leaf::Construct_Float_Defaults_KJ(&debug);
 if(members.Debug_Camera){Build_Scene_Debug_Camera(debug,*static_cast<Camera_Geometry*>(scene.Camera),debug_height);context.Context=&debug;Set_Fog_Enable(0);}else context.Context=view();
 opaque::Work groups;
 if (sample.collection && sample.collection==frames::capturing && rigid::active==&poses) {
  auto& tape=*sample.collection;
  const auto& tick=visibility::ticks;
  const bool current=frames::tick_assets &&
      (tick.membership==sample.key.membership || sample.rebound) &&
      sample.key.membership==Membership_Revision(&scene) && tick.Owns(&scene,rigid::epoch,tape.frame,
          motion::Scene_Birth(scene.Transform)) &&
      tick.birth==sample.key.birth;
  bool attached=false;
  if (sample.packet) attached=current && tick.assets.Attach(tape);
  else if (frames::tick_assets && sample.key.serial) {
   const auto& key=sample.key;
   const char* miss=!current || !sample.paid_sequence || tick.sequence!=sample.paid_sequence ||
       key.serial!=tape.serial || key.sync!=tape.frame || key.generation!=rigid::epoch ||
       key.mode!=rigid::mode_key || key.count!=members.Renderables.Count || rigid::fraction!=1.f ? "scene" :
       frames::Has_Open_Uploads() || mesh_inputs::Frame::Active() ||
       !mesh_batch::Arena::Active(&context) ? "collection" :
       tick.assets.Begin_Endpoint(tape,{key.scene,key.generation,tick.membership,key.birth},tick.sequence);
   attached=!miss;
   if (miss) std::fprintf(stderr,"Fork endpoint unavailable serial=%llu reason=%s\n",tape.serial,miss);
  }
  if (attached) tape.paid_sequence=tick.sequence;
  if (attached && tape.endpoint_only) mesh_world::Endpoint_Pass::Begin(tape);
  if (attached && tape.endpoint_only && tick.assets.revision!=tape.revision)
   std::fprintf(stderr,"Fork movie transition serial=%llu sequence=%llu prior=%llu revision=%llu\n",
                tape.serial,tick.sequence,tick.assets.revision,tape.revision);
  if (attached)
   std::fprintf(stderr,"Fork tick lease serial=%llu sequence=%llu sync=%u generation=%llu\n",
                tape.serial,tick.sequence,tape.frame,tape.generation);
  if (attached && tape.endpoint_only)
   std::fprintf(stderr,"Fork endpoint assets serial=%llu sequence=%llu sync=%u generation=%llu\n",
                tape.serial,tick.sequence,tape.frame,tape.generation);
  if (attached && sample.rebound)
   std::fprintf(stderr,"Fork endpoint rebound serial=%llu prior=%llu revision=%llu\n",
                tape.serial,tick.membership,sample.key.membership);
  mesh_inputs::Seal(inputs,materials,context,tape.serial,attached ? tick.assets.batches.get() : nullptr,groups);
 } else if (sky) {
  const auto seal_sky=[&] {
   const frames::Asset_Scene expected{reinterpret_cast<std::uintptr_t>(p),rigid::epoch,sky_revision,
                                     motion::Scene_Birth(scene.Transform)};
   const auto& layers=visibility::ticks;
   const bool attached=layers.sky.Attach(*sky,expected,&layers.assets,layers.sequence);
   if (!attached || layers.sky.revision!=frames::resource_revision)
    std::fprintf(stderr,"Fork sky lease serial=%llu reason=%s\n",sky_serial,
        attached ? (sky->sky_material ? "disjoint" : "movie") : !layers.sky.geometry ? "page" :
        layers.sky.revision!=frames::resource_revision ? "resources" :
        layers.sky.scene!=expected ? "identity" : "state");
   const bool sealed=mesh_inputs::Seal_Sky(inputs,materials,context,sky_serial,
       attached ? layers.sky.geometry : nullptr,attached ? layers.sky.routes.get() : nullptr);
   if (sealed && attached && frames::capturing==sky && sky->serial==sky_serial) {
    sky_program.Begin(*sky);
    if (sky->sky_uploads) sky->sky_uploads->managed=sky_resources;
   }
   return sealed;
  };
  const char* miss=!current_sky() ? "scene" :
      !members.Submit || members.Debug_Camera || scene.Terrain || (flags&6) ? "layer" :
      sky->offer || sky->source || sky->view_source || sky->world.before ||
      frames::Has_Open_Uploads() || mesh_inputs::Frame::Active() ? "collection" :
      !seal_sky() ? "capacity" : nullptr;
  if (miss) std::fprintf(stderr,"Fork sky unavailable serial=%llu reason=%s\n",sky_serial,miss);
 }
 sample.Check_Tasks(context);
 {
  frames::Transparent_Pass layer(frames::Transparent_Pass::Sky_Layer{
      sky && sky==frames::capturing && sky->serial==sky_serial && sky->sky_pass});
  Render_Queued_Passes(&context,0xbff,quality,groups);
 }
 if (sky && sky==frames::capturing && sky->serial==sky_serial && sky->sky_pass &&
     !inputs.Complete_Sky(*sky)) mesh_world::Sky_Pass::Reject_Mesh(*sky);
 sky_program.Close(current_sky() && members.Submit && !members.Debug_Camera && !scene.Terrain &&
                   !frames::Has_Open_Uploads());
 Clear_Render_Tasks(&context);
 report_light("draw");
 sample.Close(scene,members);
 if(members.Debug_Camera && scene.Camera){
  constexpr std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};leaf::Set_Matrix_And_Enable_SQ(identity);leaf::Apply_Camera_Range_TD(&debug);
  Fit_Camera_To_Box(&fitted,&direction.X,&bounds,scene.Camera,1);
  if(members.Static_Tree){Box_Vectors boxes;Classify_Cull_Owner_Frustum(members.Static_Tree,static_cast<Camera_Geometry*>(scene.Camera)->Frustum,&boxes.Full,&boxes.Partial);Draw_Boxes(boxes.Full,0,255,255);Draw_Boxes(boxes.Partial,255,0,255);}
 }
 context.QueueB[context.QueueB_Count]=nullptr;--context.QueueB_Count;sample.Drain(scene,members);
}
}
// A repeat never consults an old scene pointer. Compare the primary
// extraction with the live ACT layer before handing off just the numeric
// interpolation fraction and a pinned command range.
const char* frames::Repeat_Layer_Veto(void* layer,unsigned frame,unsigned long long serial) noexcept {
 if (!layer || !published.serial || published.sync!=frame || published.serial!=serial) return "layer";
 const auto& scene=*static_cast<const Scene*>(layer);
 const auto& members=*static_cast<const Simple_Scene_Members*>(layer);
 const auto& k=published;
 if (k.mode!=rigid::mode_key || k.generation!=rigid::epoch || k.scene!=reinterpret_cast<std::uintptr_t>(layer) ||
     k.birth!=motion::Scene_Birth(scene.Transform) || k.membership!=Membership_Revision(layer) ||
     k.count!=members.Renderables.Count || scene.Time!=k.time || scene.Objects.Count ||
     scene.Terrain || !members.Submit || members.Debug_Camera || unsigned(members.Fit_Camera)!=(k.flags>>31))
  return "body_scene";
 if (!scene.Camera || std::memcmp(scene.Camera,&k.view,sizeof k.view)) return "body_camera";
 if (Postprocess().Mode || Pending_Postprocess_Mode() || Primitive_Render_Queue().First!=Primitive_Render_Queue().Last)
  return "body_pending";
 if (!members.Light || std::memcmp(&reinterpret_cast<const Light_Context*>(members.Light)->Ambient,k.light,sizeof k.light) ||
     std::memcmp(&scene.Defaults,&k.defaults,sizeof k.defaults) || std::memcmp(&Render_Features(),&k.features,sizeof k.features) ||
     std::memcmp(scene.Background,k.fog,sizeof k.fog)) return "body_settings";
 return nullptr;
}
bool frames::Sample_Tactical_Body(void* layer) noexcept {
 auto* t=capturing;
 if (!t || !layer || !published.serial || published.sync!=t->frame || published.serial+1!=t->serial)
  return false;
 if (const auto* veto=Repeat_Layer_Veto(layer,t->frame,published.serial)) {
  Reject_World(veto);
  return false;
 }
 if (!Reuse_Body(published.serial,rigid::fraction)) return false;
 published={};
 Reset_Primitive_Buffer_Ranges();
 return true;
}
// Start before the device baseline, clear, sky and scene callbacks. The
// source has completed on graphics. The camera is a prediction only.
// Bind compares the planes again after all preceding owner callbacks.
void frames::Prepare_Camera_Order(const Tape* from,const Tape& to) noexcept {
 auto& work=visibility::requests;
 work.lease.reset();
 if (!from || !from->visibility || !published.translated_track || published.serial!=from->serial ||
     published.sync!=to.frame || published.generation!=rigid::epoch || !rigid::camera_frames ||
     published.mode!=rigid::mode_key || rigid::fraction<0 || rigid::fraction>=1 ||
     published.view.HasClip || published.view.Orthographic) return;
 const auto& snapshot=*static_cast<const visibility::Snapshot*>(from->visibility);
 if (!snapshot.end || snapshot.thread!=from->result.thread ||
     ((snapshot.execution_controls^_mm_getcsr())&~63u)) return;
 Camera_Geometry camera=published.view;
 const auto& end=snapshot.trees[0].view.Transform;
 for (unsigned i=0;i<3;++i) {
  const auto* start=published.start.row+4*i;
  if (std::memcmp(start,end[i],3*sizeof(float))) return;
  camera.Transform[4*i+3]=start[3]+(end[i][3]-start[3])*rigid::fraction;
 }
 leaf::Update_Camera_Frusta_QP(&camera);
 if (!work.Start(*from,to,camera))
  std::fprintf(stderr,"Fork camera unavailable source=%llu serial=%llu reason=submission\n",from->serial,to.serial);
}
void Render_Simple_Scene(void* p,std::uint32_t flags,const Scene_Frame_Options& options){
 Frame(p,flags,options.Shader_Level,[&](void* t,void* c){if(static_cast<Render_Task_Context*>(c)->Enabled&1)Submit_Visible_Terrain(static_cast<Terrain_Source*>(t)->Renderer,c,options.Terrain);},options.Debug_Height);
}
void Render_Simple_Scene_With_Services(void* p,std::uint32_t flags,const Scene_Frame_Services& services){Frame(p,flags,services.Shader_Level,services.Submit_Terrain,services.Debug_Height);}
}
