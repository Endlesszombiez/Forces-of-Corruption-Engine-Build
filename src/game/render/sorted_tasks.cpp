#include "sorted_tasks.hpp"
#include "mesh_submission.hpp"
#include "mesh_render.hpp"
#include "mesh_batch.hpp"
#include "mesh_inputs.hpp"
#include "material_frame.hpp"
#include "depth_packet.hpp"
#include "draw_profile.hpp"
#include "opaque_dispatch.hpp"
#include <bit>
#include "frame_tape.hpp"
#include "transparent_pass.hpp"
#include "primitive_program_session.hpp"
#include "render_thread.hpp"
#include "task_context.hpp"
#include "game/application/development_session.hpp"
#include "task_sort.hpp"
#include "effect_order.hpp"
#include "queued_geometry.hpp"
#include "render_features.hpp"
#include "postprocess_resources.hpp"
#include "effect_instance.hpp"
#include "effect_cache.hpp"
#include "effect_bindings.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstddef>
#include <optional>
namespace engine::graphics {
namespace {
// Scratch entries borrow tasks owned by their original context memberships.
// A throwing draw must discard scratch before retry can collect those tasks.
template<class T>struct Clear_Task_Scratch {
 game_stl::Vector<T>* Entries;
 ~Clear_Task_Scratch() noexcept {Entries->Last=Entries->First;}
};
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
struct Sort_Camera_XR { std::uint8_t Pad00[0xc]; float X; std::uint8_t Pad10[0xc]; float Y; std::uint8_t Pad20[0xc]; float Z; std::uint8_t Pad30[0x14]; std::int32_t Projection; std::uint8_t Pad48[0x5c]; float Plane[4]; };
FIELD(Sort_Camera_XR,X,0xc); FIELD(Sort_Camera_XR,Y,0x1c); FIELD(Sort_Camera_XR,Z,0x2c); FIELD(Sort_Camera_XR,Projection,0x44); FIELD(Sort_Camera_XR,Plane,0xa4);
Depth_Packet::View Depth_View(const Sort_Camera_XR& camera) noexcept {
    Depth_Packet::View view{camera.X,camera.Y,camera.Z,camera.Projection!=0,{}};
    if (view.projected) std::memcpy(view.plane,camera.Plane,sizeof view.plane);
    return view;
}
struct Sort_Entry_XR { void** Vtable; std::uint8_t Pad08[0x18]; const float* Position; float Distance; };
FIELD(Sort_Entry_XR,Vtable,0); FIELD(Sort_Entry_XR,Position,0x20); FIELD(Sort_Entry_XR,Distance,0x28);
struct Sort_List_Node_XR { void* Unused; Sort_List_Node_XR* Next; void* Previous; Sort_Entry_XR* Value; };
FIELD(Sort_List_Node_XR,Next,8); FIELD(Sort_List_Node_XR,Value,0x18);
struct Sort_List_XR { void* Unused; Sort_List_Node_XR Sentinel; };
FIELD(Sort_List_XR,Sentinel,8);
struct Key_Processor_XR { void** Vtable; std::uint8_t Pad08[0x1b8]; void** First; void** Last; };
FIELD(Key_Processor_XR,Vtable,0); FIELD(Key_Processor_XR,First,0x1c0); FIELD(Key_Processor_XR,Last,0x1c8);

// ACT never publishes the effect address. Tags route work only. Rebind
// every member against the current native group before touching any array.
static unsigned Group_Tag(const void* effect) noexcept {
    return unsigned((reinterpret_cast<std::uintptr_t>(effect)*11400714819323198485ull)>>32);
}

alD3dEffect* Registered_Effect(MultiLinkedListNode* node) noexcept;
struct Prepared_Groups {
    opaque::Dispatch dispatch;
    bool Registered() noexcept {
        auto& registry=Effect_Cache_Registry();
        for (auto* n=registry.Sentinel.RingNext;n!=&registry.Sentinel;n=n->RingNext) {
            auto* item=Registered_Effect(n);
            if (!item || !dispatch.Visit(item->Cached)) return false;
        }
        return dispatch.Activate();
    }

    const opaque::Work* work=nullptr;
    const opaque::Packet* packet=nullptr;
    const opaque::Packet::Section* section=nullptr;
    alD3dEffect* effects[opaque::Packet::group_limit];

    const std::uint8_t* Find(void* effect,void** first,std::size_t n) const noexcept {
        if (!work || n<2 || !frames::capturing || frames::Serial()!=work->serial ||
            frames::capturing->generation!=work->generation || work->lease.Poll()!=packet ||
            (!packet->sort && !section->reused)) return nullptr;
        for (unsigned i=0;i<section->groups;++i) {
            if (effects[i]!=effect) continue;
            const auto* order=packet->Permutation(packet->groups[section->start+i],first,n);
            if (!order && section->reused) ++frames::capturing->result.section_order.stale;
            return order;
        }
        return nullptr;
    }

    bool Apply_Endpoint(void* effect,void** first,std::size_t n) const noexcept {
        auto* t=frames::capturing;
        if (!work || !t || !t->Endpoint_Assets() || t->serial!=work->serial ||
            t->generation!=work->generation || work->lease.Poll()!=packet) return false;
        for (unsigned i=0;i<section->groups;++i) {
            if (effects[i]!=effect) continue;
            if (!packet->Apply_Wide(packet->groups[section->start+i],first,n)) return false;
            ++t->result.endpoint_orders;
            return true;
        }
        return false;
    }

    bool Install(const opaque::Work& job,unsigned phase,mesh_batch::Arena::Bucket bucket) noexcept {
        auto* t=frames::capturing;
        if (!(job.captured&(1u<<phase)) || !t || job.serial!=t->serial || job.generation!=t->generation)
            return false;
        auto& stats=t->result.opaque;
        ++stats.attempts;
        const auto* p=job.lease.Poll();
        if (!p) { ++stats.late; return false; }
        const auto& s=p->sections[phase];
        if (!p->thread || p->thread==t->producer || !s.valid) { ++stats.invalid; return false; }
        if (s.count!=bucket.size || (t->endpoint_only && !t->Endpoint_Assets())) {
            ++stats.changed;
            return false;
        }
        // The worker owns its ordering page even across invalidation.
        // Recheck the actual tape, both leases and the closed phase here.
        if (s.reused && (!t->Program(phase) || t->view_source->section_plan!=p->prior)) {
            ++stats.changed;
            return false;
        }
        // No callbacks or allocation during preflight or installation.
        // Rebuild the original per-effect insertion order. Earlier effect
        // callbacks may inspect later arrays before their actual sort.
        // Phase 6 already has its biased projection installed by Phase_Run's
        // caller. The range ends before projection reset and background.
        const bool ordinary=Postprocess().Pending.Last==Postprocess().Pending.First;
        auto* inputs=mesh_inputs::Frame::Current(job.serial);
        bool local[opaque::Packet::group_limit];
        unsigned private_tasks=0,phase_tasks=0,material=0,skin=0,technique=0;
        for (unsigned i=0;i<s.groups;++i) {
            const auto& g=p->groups[s.start+i];
            alD3dEffect* target=nullptr;
            bool eligible=ordinary;
            bool prepared=g.gathered && inputs && p->bank;
            for (unsigned k=0;k<g.count;++k) {
                const auto ordinal=p->members[g.first+k];
                auto* renderer=bucket[ordinal-s.first].Base.Context;
                auto* effect=static_cast<alD3dEffect*>(materials::Native_Group(renderer));
                if (!effect || (k ? effect!=target : Group_Tag(effect)!=g.tag) ||
                    static_cast<alD3dEffectInstance*>(renderer)->Key_Hash!=p->rows[ordinal].key) {
                    ++stats.changed;
                    return false;
                }
                if (eligible && (!Known_Mesh_Task(bucket[ordinal-s.first]) ||
                    !materials::Rigid_Material(renderer,effect))) eligible=false;
                if (prepared && eligible) {
                    const auto& task=bucket[ordinal-s.first];
                    const auto* input=inputs->Inspect(task);
                    prepared=input && input->ordinal==ordinal && input->geometry &&
                        input->skeleton==task.Material && input->mesh_key==reinterpret_cast<std::uintptr_t>(task.Mesh) &&
                        p->bank->Lookup(ordinal,input->pool,input->palette);
                }
                target=effect;
            }
            auto& range=target->Cached;
            if (!range.First || range.Last!=range.First || range.capacity()<g.count) {
                ++stats.capacity;
                return false;
            }
            local[i]=eligible && materials::effect.Matches(target) && materials::d3dx.Matches(target->Effect) &&
                target->Technique && !target->CPU_Skinning && !target->Software_Processing &&
                (!target->Cache || (target->Lod && prepared));
            if (local[i]) private_tasks+=g.count;
            else if (!ordinary) phase_tasks+=g.count;
            else if (!eligible) material+=g.count;
            else if (target->Cache || target->CPU_Skinning) skin+=g.count;
            else technique+=g.count;
            effects[i]=target;
        }
        // Mixed phases can have both skinned and rigid effects. Every
        // effect owns a separate list. Validate the complete phase first,
        // then reserve eligible ranges before exposing native siblings.
        if (private_tasks) {
            for (unsigned i=0;i<s.groups;++i) {
                if (!local[i]) continue;
                const auto& g=p->groups[s.start+i];
                auto** first=dispatch.Reserve(effects[i]->Cached,g.count);
                if (!first) { ++stats.invalid; return false; }
                for (unsigned k=0;k<g.count;++k)
                    first[k]=&bucket[p->members[g.first+k]-s.first];
            }
            if (Registered()) stats.local+=private_tasks;
            else {
                stats.registry+=private_tasks;
                dispatch.Materialize();
            }
        }
        for (unsigned i=0;i<s.groups;++i) {
            if (local[i]) continue;
            const auto& g=p->groups[s.start+i];
            auto& range=effects[i]->Cached;
            for (unsigned k=0;k<g.count;++k)
                range.First[k]=&bucket[p->members[g.first+k]-s.first];
            range.Last=range.First+g.count;
        }
        work=&job;
        packet=p;
        section=&s;
        if (!work->reported) {
            work->reported=true;
            t->result.skin.exhausted+=p->exhausted;
        }
        stats.thread=p->thread;
        if (!p->sort) {
            auto& order=t->result.section_order;
            if (s.reused) {
                ++order.reused;
                order.tasks+=s.count;
            } else if (p->allowed&(1u<<phase)) ++order.changed;
            else ++order.missing;
        }
        ++stats.accepted;
        stats.phase+=phase_tasks;
        stats.skin+=skin;
        stats.material+=material;
        stats.technique+=technique;
        stats.groups+=s.groups;
        stats.tasks+=s.count;
        return true;
    }
};

bool Paid_Effect_Order(void** first,std::ptrdiff_t n,const std::uint8_t* prepared) {
    using Page=effect_order::Page;
    auto* tape=frames::capturing;
    if (n<2 || !tape || !tape->tick_geometry || !tape->tick_material) return false;
    if (tape->Endpoint_Assets()) {
        // The worker validated the numeric partition. Find rechecked all
        // live keys after preceding callbacks. No retained order page.
        if (!prepared || n>Page::limit ||
            Page::Apply_Prepared(first,unsigned(n),prepared)==Page::Result::Miss) return false;
        ++tape->result.endpoint_orders;
        return true;
    }
    if (tape->Publishing_Assets()) {
        if (n>Page::limit) return false;
        if (!tape->effect_order) {
            try { tape->effect_order=std::make_shared_for_overwrite<Page>(); }
            catch (const std::bad_alloc&) { return false; }
        }
        if (!static_cast<Page*>(tape->effect_order.get())->Save_And_Sort(first,unsigned(n),prepared)) return false;
        if (prepared) ++tape->result.opaque.sorted;
        ++tape->result.order_saved;
        return true;
    }
    const auto* prior=tape->View_Assets();
    if (!prior || prior->tick_geometry!=tape->tick_geometry || prior->tick_material!=tape->tick_material)
        return false;
    if (prepared && n<=Page::limit) {
        const auto result=Page::Apply_Prepared(first,unsigned(n),prepared);
        if (result!=Page::Result::Miss) {
            auto& order=tape->result.section_order;
            ++order.direct;
            order.permuted+=result==Page::Result::Changed;
            ++tape->result.order_reused;
            tape->result.order_changed+=result==Page::Result::Changed;
            return true;
        }
        ++tape->result.section_order.stale;
    }
    const auto* page=static_cast<const Page*>(prior->effect_order.get());
    const auto result=page && n<=Page::limit ? page->Reuse(first,unsigned(n)) : Page::Result::Miss;
    if (result==Page::Result::Miss) {
        ++tape->result.order_missed;
        return false;
    }
    ++tape->result.order_reused;
    tape->result.order_changed+=result==Page::Result::Changed;
    return true;
}

// Each material group borrows tasks from the context. End the pass after
// Mesh_Pass has drained, and preserve the original exception if cleanup fails.
struct Sorted_Effect_Run {
    Key_Processor_XR* effect;
    opaque::Range& range;
    std::uint8_t previous=*Alternate_Effect_Bindings_Storage();
    bool active=false, in_pass=false;

    void End_Pass() {
        in_pass=false;
        reinterpret_cast<std::int32_t(*)(void*)>(effect->Vtable[10])(effect);
    }
    void End() {
        active=false;
        reinterpret_cast<std::uintptr_t(*)(void*)>(effect->Vtable[11])(effect);
    }
    ~Sorted_Effect_Run() noexcept {
        if (in_pass) { try { End_Pass(); } catch (...) {} }
        if (active) { try { End(); } catch (...) {} }
        *Alternate_Effect_Bindings_Storage()=previous;
        range.Clear();
    }
};

alD3dEffect* Registered_Effect(MultiLinkedListNode* node) noexcept {
    return static_cast<alD3dEffect*>(static_cast<MultiLinkedListMember*>(node->Reserved18));
}
void Discard_Sorted_Tasks() noexcept {
    // Collection can fail halfway through, and dispatch can fail before
    // reaching later groups. Do not dereference or delete borrowed entries.
    auto& registry=Effect_Cache_Registry();
    for (auto* node=registry.Sentinel.RingNext;node!=&registry.Sentinel;node=node->RingNext) {
        if (auto* effect=Registered_Effect(node)) effect->Cached.Last=effect->Cached.First;
    }
    auto& pending=Postprocess().Pending;
    pending.Last=pending.First;
}

struct Render_Material_YA {void** Vtable;std::uint8_t Reserved08[0x28];void* Object_List;};
static_assert(offsetof(Render_Material_YA,Object_List)==0x30);
// This pass already installed our effect state manager. Only allow the
// known programmable mesh callback whose Begin_Pass/End_Pass are no-ops
// in alternate mode. Any live device access drains prior commands.
class Mesh_Pass {
    submission::Queue* queue=nullptr;
    unsigned generation=0;
    submission::Pass_Budget budget;
    alD3dEffect* effect;
    IDirect3DDevice9* device=nullptr;
public:
    Mesh_Pass(void* owner,std::ptrdiff_t count) noexcept : effect(static_cast<alD3dEffect*>(owner)) {
        if (submission::mode==submission::Mode::Off) return;
        submission::Fence();
        if (submission::active || count<8 || !Is_Render_Thread() || !effect->Lod ||
            effect->CPU_Skinning || effect->Software_Processing || !effect->Technique) return;
        device=Device();
        if (!device) return;
        generation=submission::generation;
        auto& storage=submission::Storage();
        if (!storage) storage.reset(new(std::nothrow) submission::Queue);
        queue=storage.get();
    }
    void Before(void* item,std::ptrdiff_t remaining) noexcept {
        if (!queue || generation!=submission::generation) return;
        if (budget.Exhausted()) {
            Finish();
            queue=nullptr;
            ++submission::metrics.bypassed;
            return;
        }
        auto* task=static_cast<Queued_Render_Task*>(item);
        if (task->Vtable[2]==reinterpret_cast<void*>(Draw_Mesh_Render_Task) &&
            task->Material && static_cast<alD3dEffectInstance*>(task->Material)->Effect==effect &&
            *Alternate_Effect_Bindings_Storage()) {
            submission::has_next=remaining>1;
            submission::target=device;
            submission::active=queue;
        } else Finish();
    }
    void Finish() noexcept {
        if (queue && generation==submission::generation && submission::active==queue) {
            submission::Fence(submission::Barrier::Pass);
            submission::active=nullptr;
            submission::target=nullptr;
        }
    }
    ~Mesh_Pass() { Finish(); }
};
void Render_One_Task(Queued_Render_Task* task,void* context){reinterpret_cast<void(*)(void*,void*)>(task->Vtable[2])(task,context);}
}
void Append_Effect_Task(void* effect,std::uint64_t task){
    opaque::Dispatch::Restore();
    foundation::Append_Qword(&static_cast<alD3dEffect*>(effect)->Cached,task);
}
static void Process_Group(void* self,void* context,const Prepared_Groups* groups) {
    auto* p=static_cast<Key_Processor_XR*>(self);
    opaque::Range range(static_cast<alD3dEffect*>(self)->Cached);
    if (range.First()!=range.Last()) {
        frames::Transparent_Pass state(frames::Transparent_Pass::Sorted{});
        Sorted_Effect_Run run{p,range};
        const auto count=range.Last()-range.First();
        if (!(groups && count>effect_order::Page::limit && groups->Apply_Endpoint(self,range.First(),count))) {
            const auto* prepared=groups ? groups->Find(self,range.First(),count) : nullptr;
            if (!Paid_Effect_Order(range.First(),count,prepared))
                Sort_Object_Keys(range.First(),range.Last(),count,0);
        }
        *engine::graphics::Alternate_Effect_Bindings_Storage()=1;
        // Signatures from call sites 0x1401b0442/45b/491/4b5/4ca:
        // RCX receiver throughout; EDX=0,R8D=0 for slot 8, EDX=index for
        // slot 9, RDX=context for child slot 2. Other registers are volatile.
        const auto passes=reinterpret_cast<std::int32_t(*)(void*,std::uint32_t,std::uint32_t)>(p->Vtable[8])(p,0,0);
        run.active=true;
        for(std::int32_t pass=0;pass<passes;++pass) {
            const auto status=reinterpret_cast<std::int32_t(*)(void*,std::int32_t)>(p->Vtable[9])(p,pass);
            run.in_pass=SUCCEEDED(status);
            Mesh_Pass draws(self,range.Last()-range.First());
            for(std::uint32_t i=0;i<static_cast<std::uint64_t>(range.Last()-range.First());++i) {
                if (run.in_pass && frames::Recording() && submission::mode==submission::Mode::Off) {
                    // A nested device reset can invalidate a published packet.
                    const auto* job=range.Local() && groups ? groups->work : nullptr;
                    const auto* ready=job && job->serial==frames::Serial() && frames::capturing &&
                        job->generation==frames::capturing->generation ? job->lease.Poll() : nullptr;
                    const unsigned taken=Draw_Opaque_Run(range.First()+i,range.Last(),self,context,range,ready);
                    if (taken) {
                        i+=taken-1;
                        continue;
                    }
                }
                void* item=range.First()[i];
                draws.Before(item,range.Last()-range.First()-i);
                (*reinterpret_cast<void(** const*)(void*,void*)>(item))[2](item,context);
            }
            draws.Finish();
            run.End_Pass();
        }
        run.End();
        if (range.Local() && groups && groups->work && frames::capturing && frames::Serial()==groups->work->serial)
            frames::capturing->result.opaque.closed+=unsigned(count);
    }
}

void Process_Sorted_Effect_Tasks(void* self,void* context) {
    opaque::Dispatch::Restore();
    Process_Group(self,context,nullptr);
}
static void Process_Groups(void* context,Prepared_Groups* groups) {
    auto& registry=Effect_Cache_Registry();
    try {
        for (auto* node=registry.Sentinel.RingNext;node!=&registry.Sentinel;node=node->RingNext)
            Process_Group(Registered_Effect(node),context,groups);
        if (groups) groups->dispatch.Discard();
    } catch (...) {
        if (groups) groups->dispatch.Discard();
        Discard_Sorted_Tasks();
        throw;
    }
}
void Process_All_Sorted_Effect_Tasks(void* context) {
    opaque::Dispatch::Restore();
    Process_Groups(context,nullptr);
}

opaque::Writer opaque::Work::Open(void* context) noexcept {
    using Arena=mesh_batch::Arena;
    auto* t=frames::capturing;
    if (!t || !t->tick_geometry || !t->tick_material || !Arena::Active(context) ||
        !Render_Features().Sort || !Is_Render_Thread()) return {nullptr};
    const bool sort=t->Publishing_Assets() || t->Endpoint_Assets();
    if (!sort && !t->View_Assets()) return {nullptr};
    static const bool enabled=[]() noexcept {
        try { return development::Environment("EAW_FORK_WORKERS")!="0"; }
        catch (...) { return false; }
    }();
    if (!enabled) return {nullptr};
    auto& stats=t->result.opaque;
    auto* packet=lease.Acquire(Jobs());
    if (!packet) { ++stats.busy; return {nullptr}; }
    packet->Clear();
    packet->sort=sort;
    packet->endpoint=t->Endpoint_Assets();
    serial=t->serial;
    generation=t->generation;
    return {packet};
}

void opaque::Work::Observe(Writer& writer,unsigned ordinal,void* renderer) noexcept {
    const auto* asset=materials::Native_Group(renderer);
    if (!asset) { writer.Cancel(); return; }
    writer.Put(ordinal,Group_Tag(asset),static_cast<alD3dEffectInstance*>(renderer)->Key_Hash);
}

void opaque::Work::Publish(Writer& writer) noexcept {
    auto* t=frames::capturing;
    writer.Cancel();
    auto* packet=std::exchange(writer.packet,nullptr);
    if (!t || !packet || t->serial!=serial || t->generation!=generation ||
        !t->tick_geometry || !t->tick_material ||
        !(packet->sort ? (t->Publishing_Assets() || t->Endpoint_Assets()) : t->View_Assets()!=nullptr)) return;
    auto& stats=t->result.opaque;
    stats.unsupported+=writer.unsupported;
    if (!writer.mask || !packet->used) return;
    if (frames::independent_registers) {
        if (packet->sort && !t->endpoint_only) {
            try { packet->output=std::make_shared_for_overwrite<Packet::Plan>(); }
            catch (const std::bad_alloc&) { /* Existing partition and order page remain available. */ }
        } else if (const auto* old=t->View_Assets(); old && old->section_plan) {
            for (unsigned phase=0;phase<Packet::phases;++phase)
                if ((writer.mask & old->section_mask & (1u<<phase)) && t->Program(phase))
                    packet->allowed|=1u<<phase;
            if (packet->allowed)
                packet->prior=std::static_pointer_cast<const Packet::Plan>(old->section_plan);
        }
    }
    const auto count=packet->used;
    if (!lease.Submit()) { ++stats.busy; return; }
    captured=writer.mask;
    stats.offered=std::popcount(captured);
    stats.sealed=count;
}

void Scene_Depth_Work::Start(void* self, unsigned passes) noexcept {
    enum class Mode { Off, Recording, Explicit, Verify };
    static const auto mode = []() noexcept {
        try {
            if (development::Background() && development::Environment("EAW_FORK_WORKERS") != "0") {
                const auto value = development::Environment("EAW_FORK_ASYNC_DEPTH");
                if (value == "verify") return Mode::Verify;
                if (value == "1") return Mode::Explicit;
                if (value.empty()) return Mode::Recording;
            }
        } catch (...) {}
        return Mode::Off;
    }();
    if (mode == Mode::Off || (mode == Mode::Recording && !frames::Recording()) || !Is_Render_Thread()) return;
    verify = mode == Mode::Verify;
    report = mode != Mode::Recording;
    auto& context = *static_cast<Render_Task_Context*>(self);
    // Small buckets cost less to sort directly than to capture and dispatch.
    constexpr unsigned minimum = 256;
    if ((!(passes & (1u<<8)) || context.Lists[8].Count < minimum) &&
        (!(passes & (1u<<11)) || context.Lists[11].Count < minimum)) return;
    auto* packet = work.Acquire(Depth_Jobs());
    if (!packet) return;
    begin = Depth_Packet::Clock::now();
    unsigned largest = 0, selected = 0;
    for (unsigned pass : {8u,11u}) {
        auto& list = context.Lists[pass];
        auto& batch = packet->batches[pass == 11];
        const auto n_tasks = (passes & (1u<<pass)) && list.Count >= minimum ? list.Count : 0u;
        if (!batch.Allocate(n_tasks)) continue;
        selected |= 1u<<pass;
        unsigned n = 0;
        for (auto* node=list.Sentinel.Prev; node!=&list.Sentinel; node=node->Prev) {
            auto* task = static_cast<Sort_Entry_XR*>(node->Links[1]);
            if (!task || !task->Position || n == batch.count) return;
            std::memcpy(batch.points[n++].xyz, task->Position, 3*sizeof(float));
        }
        if (n != batch.count) return;
        largest = (std::max)(largest, n);
    }
    if (!largest) return;
    if (!context.Context) return;
    packet->view=Depth_View(*static_cast<Sort_Camera_XR*>(context.Context));
    sorted.reset(new(std::nothrow) void*[largest]);
    if (!sorted) return;
    if (!work.Submit()) return;
    submitted = Depth_Packet::Clock::now();
    captured = selected;
}

void Scene_Depth_Work::Report(const Depth_Packet* packet, Depth_Packet::Clock::time_point now,
                              unsigned pass, std::size_t count, bool match, bool equal,
                              Depth_Packet::Clock::duration resolve, Depth_Packet::Clock::duration serial) const noexcept {
    auto ns = [](auto t) { return std::chrono::duration_cast<std::chrono::nanoseconds>(t).count(); };
    std::fprintf(stderr, "Fork depth pass=%u count=%zu ready=%d matched=%d verify=%d mismatch=%d capture=%lld work=%lld window=%lld resolve=%lld serial=%lld overlap=%lld\n",
        pass, count, int(packet != nullptr), int(match), int(verify), int(!equal), ns(submitted-begin),
        packet ? ns(packet->finish-packet->start) : 0LL, ns(now-submitted), ns(resolve), ns(serial),
        packet ? (std::max)(0LL, ns((std::min)(packet->finish, now) - (std::max)(packet->start, submitted))) : 0LL);
}

static std::uint64_t Draw_Depth_Bucket(void* self, void* list, Scene_Depth_Work* depth, unsigned pass) {
    // Split only the queued Sorted passes. The standalone XR entry has
    // no parent bucket timer. Replacing the span closes preparation first.
    std::optional<Draw_Profile::Span> timer;
    if (pass==8 || pass==11) timer.emplace(Draw_Profile::DepthSort);
    auto* camera=*static_cast<Sort_Camera_XR**>(self);
    auto* input=static_cast<Sort_List_XR*>(list);
    auto* entries=engine::graphics::Postprocess_Pending<Sort_Entry_XR*>();
    Clear_Task_Scratch<Sort_Entry_XR*> clear_scratch{entries};
    const float x=camera->X,y=camera->Y,z=camera->Z;
    const bool projected=camera->Projection!=0;
    const bool pending=depth && depth->Captured(pass);
    const auto distance=[&](Sort_Entry_XR* task) noexcept {
        const auto* position=task->Position;
        if(!projected) {
            const float dx=position[0]-x,dy=position[1]-y,dz=position[2]-z;
            task->Distance=(dy*dy+dx*dx)+dz*dz;
        } else {
            task->Distance=-((position[1]*camera->Plane[1]+camera->Plane[0]*position[0])+(position[2]*camera->Plane[2]+camera->Plane[3]));
        }
    };
    for(auto* node=input->Sentinel.Next;node!=&input->Sentinel;node=node->Next) {
        auto* entry=node->Value;
        if (!pending) distance(entry);
        foundation::Append_Qword(entries,reinterpret_cast<std::uintptr_t>(entry));
    }
    constexpr std::uint8_t predicate=0;
    if (!pending || !depth->Apply(pass,Depth_View(*camera),entries->First,entries->size(),distance)) {
        if (pending) for (auto** it=entries->First;it!=entries->Last;++it) distance(*it);
        Sort_Descending_Objects(entries->First,entries->Last,entries->Last-entries->First,predicate);
    }
    if (timer) timer.emplace(Draw_Profile::DepthDraw);
    // Keep slot 2, deletion and all live state reads on the producer.
    // A device barrier can submit any complete prefix immediately.
    frames::Transparent_Pass stream(pass);
    programs::Bucket programs(pass);
    // Select instrumentation once per bucket. Charge the post-call reload
    // and possible deletion to the original slot 2, even if it changed the slot.
    const auto submit=[&](auto begin) {
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(entries->Last-entries->First);++i) {
            auto* entry=entries->First[i];
            auto* callback=entry->Vtable[2];
            [[maybe_unused]] const auto owner=begin(callback);
            // Signature from call site 0x1401819ca: RCX=entry,RDX=self.
            reinterpret_cast<void(*)(void*,void*)>(callback)(entry,self);
            entry=entries->First[i];
            if(entry) {
                // Slot 0 deleting destructor; 0x1401819e8, EDX=1, R8=entry.
                reinterpret_cast<void*(*)(void*,std::uint32_t,void*)>(entry->Vtable[0])(entry,1,entry);
            }
        }
    };
    if (auto* owners=timer ? timer->Owners() : nullptr)
        submit([owners](void* fn) { return Draw_Profile::Depth_Owners::Span(*owners,fn); });
    else submit([](void*) { return 0; });
    const auto count=static_cast<std::uint64_t>(entries->Last-entries->First);
    if(count) entries->Last=entries->First;
    return count;
}

std::uint64_t Draw_Depth_Sorted_Tasks(void* self,void* list) {
    return Draw_Depth_Bucket(self,list,nullptr,0);
}

// Collection can grow the native effect arrays. Finish all eligibility
// checks before the first append. A throwing append goes to the existing
// all-group discard path and must never fall through to native collection.
static bool Collect_Mesh_Bucket(void* context,void* list,unsigned phase,const opaque::Work& job,
                                Prepared_Groups& groups) {
    using Arena=mesh_batch::Arena;
    if (!Arena::Active(context) || phase>=12 ||
        list!=&static_cast<Render_Task_Context*>(context)->Lists[phase]) return false;
    const auto bucket=Arena::Ordered(context,phase,Arena::Use::Effect);
    if (!bucket) return false;
    if (groups.Install(job,phase,bucket)) {
        Arena::Dispatched(bucket.size);
        return true;
    }
    for (unsigned i=0;i<bucket.size;++i) {
        if (!materials::Native_Group(bucket[i].Base.Context)) {
            Arena::Dispatched(0);
            return false;
        }
    }
    for (unsigned i=0;i<bucket.size;++i) {
        auto& task=bucket[i];
        auto* instance=static_cast<alD3dEffectInstance*>(task.Base.Context);
        Append_Effect_Task(instance->Effect,reinterpret_cast<std::uintptr_t>(&task));
    }
    Arena::Dispatched(bucket.size);
    return true;
}

void Draw_Queued_Bucket(void* context,void* list,bool depth_sorted,Scene_Depth_Work& depth,unsigned pass,opaque::Work& job){
 opaque::Dispatch::Restore();
 auto& bucket=*static_cast<net::MembershipListLayout*>(list);
            if(depth_sorted) Draw_Depth_Bucket(context,list,&depth,pass);
            else {
                const auto sorted=engine::graphics::Render_Features().Sort;
                auto* node=bucket.Sentinel.RingNext;
                if(!sorted) {
                    for(;node!=&bucket.Sentinel;node=node->RingNext) Render_One_Task(static_cast<Queued_Render_Task*>(node->Reserved18),context);
                } else {
                    auto* pending=engine::graphics::Postprocess_Pending<Queued_Render_Task*>();
                    Clear_Task_Scratch<Queued_Render_Task*> clear_scratch{pending};
                    Prepared_Groups groups;
                    try {
                        if (!Collect_Mesh_Bucket(context,list,pass,job,groups)) for(;node!=&bucket.Sentinel;node=node->RingNext) {
                            auto* task=static_cast<Queued_Render_Task*>(node->Reserved18); auto* material=static_cast<Render_Material_YA*>(task->Material);
                            // Signature from call site 0x1401811bb: rcx material only,
                            // slot 4 returns the type descriptor compared with 140a12a70.
                            if(material && reinterpret_cast<void*(*)(void*)>(material->Vtable[4])(material)==engine::graphics::Effect_Instance_Type())
                                Append_Effect_Task(material->Object_List,reinterpret_cast<std::uint64_t>(task));
                            else foundation::Append_Qword(pending,reinterpret_cast<std::uintptr_t>(task));
                        }
                    } catch (...) {
                        Discard_Sorted_Tasks();
                        throw;
                    }
                    auto* recording=frames::capturing;
                    const auto* section=groups.section;
                    const bool eligible=recording && section && !pending->size() &&
                        groups.work==&job && job.serial==recording->serial && job.generation==recording->generation;
                    const auto closed=eligible ? recording->result.opaque.closed : 0u;
                    const auto expected=eligible ? section->count : 0u;
                    const auto generation=eligible ? recording->generation : 0;
                    const auto serial=eligible ? recording->serial : 0;
                    frames::Tape::Phase phase(eligible ? recording : nullptr,expected,pass);
                    Process_Groups(context,&groups);
                    if (eligible && recording==frames::capturing && serial==frames::Serial() &&
                        generation==recording->generation) {
                        if (recording->result.opaque.closed-closed==expected && !pending->size()) {
                            if (phase.Close() && recording->Publishing_Assets() &&
                                pass<opaque::Packet::phases && groups.packet==job.lease.Poll() &&
                                groups.packet->output) {
                                // Publish only a uniquely addressable, complete source block.
                                // The plan is sealed by the worker before Poll succeeds.
                                const auto bit=1u<<pass;
                                if (!recording->library.passes[pass]) {
                                    if (recording->section_mask&bit) {
                                        recording->section_mask&=~bit;
                                        --recording->result.section_order.published;
                                    }
                                } else if (!recording->section_plan || recording->section_plan==groups.packet->output) {
                                    recording->section_plan=groups.packet->output;
                                    recording->section_mask|=bit;
                                    ++recording->result.section_order.published;
                                }
                            }
                        } else {
                            ++recording->result.phase.offered;
                            ++recording->result.phase.partial;
                        }
                    }
                    for(std::uint32_t n=0;n<pending->size();++n) {
                        Render_One_Task(pending->First[n],context);
                        if(auto* task=pending->First[n]) {
                            // Signature from call site 0x140181278: rcx task, edx=1;
                            // r8 duplicates the task pointer and is defined at the call.
                            reinterpret_cast<void*(*)(void*,std::uint32_t,void*)>(task->Vtable[0])(task,1,task);
                        }
                    }
                    if(pending->size()) pending->Last=pending->First;
                }
            }
}
}
namespace leaf {
void Append_Object_Qword_TZ(void* effect,std::uint64_t task){engine::graphics::Append_Effect_Task(effect,task);}
void Process_Sorted_Object_Keys_XR(void* effect,void* context){engine::graphics::Process_Sorted_Effect_Tasks(effect,context);}
void Process_All_Sorted_Object_Keys_XV(void* context){engine::graphics::Process_All_Sorted_Effect_Tasks(context);}
std::uint64_t Draw_Sorted_Entries_XR(void* context,void* list){return engine::graphics::Draw_Depth_Sorted_Tasks(context,list);}
}
REIMPL_REPLACE(0x1401b03a0,leaf::Append_Object_Qword_TZ);
REIMPL_REPLACE(0x1401b03e0,leaf::Process_Sorted_Object_Keys_XR);
REIMPL_REPLACE(0x14018a6c0,leaf::Process_All_Sorted_Object_Keys_XV);
REIMPL_REPLACE(0x140181800,leaf::Draw_Sorted_Entries_XR);
