#include "queued_geometry.hpp"
#include "mesh_links.hpp"
#include "game/modes/threat_cells.hpp"
#include "game/simulation/type_index.hpp"
#include "primitive_buffers.hpp"
#include "primitive_effects.hpp"
#include "transform_state.hpp"
#include "application_state.hpp"
#include "game/net/packet_pool.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "core/hook.hpp"
#include <cstddef>
namespace engine::graphics {
namespace {
struct Queue_Context {std::uint8_t Prefix[0x6c2e8];net::MembershipListLayout Buckets[12];};
static_assert(offsetof(Queue_Context,Buckets)==0x6c2e8);
static_assert(offsetof(Queued_Render_Task,Source)==0x10&&offsetof(Queued_Render_Task,Material)==0x18);
static_assert(offsetof(Queued_Render_Task,Line_Vertices)==0x58&&offsetof(Queued_Render_Task,Polygon_Vertices)==0x5c&&offsetof(Queued_Render_Task,Indices)==0x60);
auto& Queues(void* context){return static_cast<Queue_Context*>(context)->Buckets;}
}
void Prepare_Queued_Geometry(void* context,std::uint32_t passes) {
    auto* batch=engine::graphics::Primitive_Queue<Queued_Render_Task*>();
    *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()=1;
    if(batch->size()) batch->Last=batch->First;
    std::int32_t polygons=0,lines=0,indices=0;
    std::uint32_t bit=1;
    unsigned phase=0;
    for(auto& bucket:Queues(context)) {
        const auto index=phase++;
        if((passes&bit) && bucket.Sentinel.RingNext!=&bucket.Sentinel &&
           !mesh_batch::Arena::Ordered(context,index,mesh_batch::Arena::Use::Geometry)) {
            auto* node=bucket.Sentinel.RingNext;
            while(node!=&bucket.Sentinel) {
                auto* task=static_cast<Queued_Render_Task*>(node->Reserved18);
                const auto p=task->Polygon_Vertices,l=task->Line_Vertices,i=task->Indices;
                if(p>0 || l>0 || i>0) {
                    if(static_cast<std::int32_t>(static_cast<std::uint32_t>(polygons)+p)>=0xfffe ||
                       static_cast<std::int32_t>(static_cast<std::uint32_t>(lines)+l)>=0xfffe ||
                       static_cast<std::int32_t>(static_cast<std::uint32_t>(indices)+i)>=0xfffe) {
                        Commit_Primitive_Buffer_Ranges(*Primitive_Queue<void*>(),context,polygons,lines,indices);
                        if(batch->size()) batch->Last=batch->First;
                        polygons=0; lines=0; indices=0;
                    }
                    if(p<0xffff && l<0xffff && i<0xffff) {
                        foundation::Append_Qword(batch,reinterpret_cast<std::uintptr_t>(task));
                        polygons=static_cast<std::int32_t>(static_cast<std::uint32_t>(polygons)+p);
                        lines=static_cast<std::int32_t>(static_cast<std::uint32_t>(lines)+l);
                        indices=static_cast<std::int32_t>(static_cast<std::uint32_t>(indices)+i);
                        node=node->RingNext;
                    } else {
                        const char* name="unknown";
                        if(task->Source) {
                            // Signature from call sites 140180fa9/0fb8: rcx source;
                            // slot 6 returns a full-width pointer, queried twice if nonnull.
                            if(reinterpret_cast<const char*(*)(void*)>((*static_cast<void***>(task->Source))[6])(task->Source))
                                name=reinterpret_cast<const char*(*)(void*)>((*static_cast<void***>(task->Source))[6])(task->Source);
                        }
                        Debug_Printf(" ERROR: render task for %s exceeded the dynamic geometry limits (%d pverts, %d lverts, %d indices)\015\012",name,p,l,i);
                        if(static_cast<Queued_Render_Task*>(node->Reserved18)) { void* member=static_cast<Queued_Render_Task*>(node->Reserved18); node=node->RingNext; net::Detach_Membership(&bucket,member); }
                        // Signature from call site 0x140180ffe: rcx task, edx deleting flags=1.
                        reinterpret_cast<void*(*)(void*,std::uint32_t)>(task->Vtable[0])(task,1);
                    }
                } else node=node->RingNext;
            }
        }
        bit=(bit<<1)|(bit>>31);
    }
    Commit_Primitive_Buffer_Ranges(*Primitive_Queue<void*>(),context,polygons,lines,indices);
    if(batch->size()) batch->Last=batch->First;
}
std::uintptr_t Clear_Render_Tasks(void* context) {
 std::uintptr_t result=0;
 unsigned phase=0;
 for(auto& list:Queues(context)) {
  const auto index=phase++;
  if(list.Count && !membership::Before_Unlink && mesh_batch::Arena::Active(context) &&
     mesh_batch::free_links.Drain(context,index,result,[](void* owner) noexcept {
      modes::Threat_Cells::Invalidate(owner);
      simulation::Membership_Changed(owner);
     },Install_Base_Render_Task_Table)) continue;
  while(list.Sentinel.RingNext!=&list.Sentinel) {
   void* token;
   void* task=net::Take_Membership(&list,&token);
   result=reinterpret_cast<std::uintptr_t>(task);
   if(task)result=reinterpret_cast<std::uintptr_t>((*static_cast<void*(***)(void*,std::uint32_t)>(task))[0](task,1));
  }
 }
 return result;
}
}
namespace leaf {
std::uintptr_t Clear_Render_Tasks_NM(void* context){return engine::graphics::Clear_Render_Tasks(context);}
}
REIMPL_REPLACE(0x140149650,leaf::Clear_Render_Tasks_NM);
