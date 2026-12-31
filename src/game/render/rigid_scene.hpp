#pragma once
#include "rigid_snapshot.hpp"
#include "motion_check.hpp"
#include "task_context.hpp"
#include "effect_history.hpp"
#include "tick_transforms.hpp"
#include "renderable.hpp"
#include <cstdio>

namespace engine::graphics::rigid {
// History is owner-only. A hash collision forgets the pair. Creation at an
// address invalidates both the object and any attachment using it.
struct History {
    struct Entry {
        std::uintptr_t address, parent, scene;
        unsigned birth, parent_birth, scene_birth, tick;
        Id id, serial;
        Matrix from, to;
        unsigned index;
        Id frozen=0;
    };
    Entry entries[motion::slots]{};
    Id next_id=0, serial=0;
    Views views;
    sky_facing::Recipe facing[tick_transforms::Sky_Bones::limit];
    unsigned facing_slot[tick_transforms::Sky_Bones::limit];
    int facing_bone[tick_transforms::Sky_Bones::limit];
};
inline thread_local std::unique_ptr<History> history;
inline thread_local Id epoch=1;
inline thread_local float fraction=-1;
inline thread_local unsigned tick=0;
inline thread_local std::uintptr_t mode_key=0;
inline thread_local unsigned sequence=0;
class Scene;
inline thread_local Scene* active=nullptr;
inline thread_local bool in_world=false;
inline thread_local unsigned laser_mode=0;
inline thread_local bool camera_frames=false;
class World {
    bool previous=in_world;
public:
    World() noexcept { in_world=true; }
    World(const World&)=delete;
    ~World() { in_world=previous; }
};
inline void Reset() noexcept {
    ++epoch;
    tick_transforms::Drain();
    effects::Reset();
    history.reset();
    Queue().Reset();
    mode_key=0;
    fraction=-1;
}

// ACT supplies a single time for all passes. End the history at every
// unsupported mode, discontinuity or load. No camera or simulation writes.
class Frame {
    bool old_camera=camera_frames;
    unsigned old_lasers=laser_mode;
    float old_fraction=fraction;
    unsigned old_tick=tick;
    Id initial=epoch;
public:
    Frame(bool enabled, const void* mode, unsigned frame, float alpha,unsigned lasers=0,bool camera=false) noexcept {
        camera_frames=camera;
        laser_mode=lasers;
        fraction=-1;
        if (!enabled) return;
        auto key=reinterpret_cast<std::uintptr_t>(mode);
        if (mode_key && (key!=mode_key || (active && frame-sequence>1))) Reset();
        else if (mode_key && frame-sequence>1) {
            // A skipped draw invalidates camera and extraction history only.
            // ACT may have published every intervening tactical tick.
            effects::Reset();
            history.reset();
            Queue().Reset();
        }
        mode_key=key;
        if (!mode) return;
        sequence=tick=frame;
        fraction=alpha;
    }
    Frame(const Frame&)=delete;
    ~Frame() {
        fraction=initial==epoch ? old_fraction : -1;
        tick=old_tick;
        laser_mode=old_lasers;
        camera_frames=old_camera;
    }
};

class Scene {
    Scene* outer=active;
    const void* context;
    const std::uintptr_t scene;
    const Id generation=epoch;
    Jobs::Lease lease;
    Packet* input=nullptr;
    const Packet* published=nullptr;
    const Packet* ready=nullptr;
    unsigned used=0, late=0, rejected=0, captured=0;
    bool submitted=false,display_endpoint=false;
    bool cut_this_tick=true,view_observed=false,translated=false;
    unsigned observed_birth=0;
    unsigned draws=0, matched=0, owner_draws=0;
    bool sky=false;
    unsigned sky_direct=0,sky_prepared=0,fixed_sky=0;
    unsigned facing_count=0,facing_changed=0,facing_full=0,facing_repeated=0;
    unsigned qualified=0,clean=0,lazy=0,unbound=0;
    unsigned sourced=0, derived=0, revised=0, absent=0, endpoints_used=0, tick_samples=0;
    unsigned queued_lasers=0, laser_draws=0, laser_used=0, laser_checked=0;
    static unsigned Birth(const void* address) noexcept {
        return address ? motion::generations[motion::Index(address)].load(std::memory_order_relaxed) : 0;
    }
public:
    Scene(const void* owner,const void* source) noexcept
        : context(owner),scene(reinterpret_cast<std::uintptr_t>(source)) {
        active=nullptr;
        if (outer || !in_world || !(fraction>=0)) return;
        if (!history) history.reset(new(std::nothrow) History);
        if (!history) { ++rejected; return; }
        motion::tracking.store(true,std::memory_order_relaxed);
        ++history->serial;
        auto* packet=lease.Acquire(Queue());
        if (!packet || !packet->Open(generation,tick,fraction)) { ++rejected; return; }
        input=packet;
        active=this;
    }
    Scene(const Scene&)=delete;
    ~Scene() {
        active=outer;
        if (queued_lasers || laser_draws)
            std::fprintf(stderr,"Fork lasers sync=%u queued=%u draws=%u prepared=%u checked=%u fallback=%u\n",
                tick,queued_lasers,laser_draws,laser_used,laser_checked,laser_draws-laser_used);
        if (sky) std::fprintf(stderr,"Fork sky worker sync=%u prepared=%u oriented=%u changed=%u full=%u repeated=%u\n",
                              tick,sky_prepared,facing_count,facing_changed,facing_full,facing_repeated);
        if (sky) std::fprintf(stderr,
            "Fork sky capture sync=%u direct=%u sealed=%u invalid=%u revised=%u missing=%u derived=%u endpoints=%u interpolated=%u\n",
            tick,sky_direct,clean,unbound,revised,absent,derived,endpoints_used,tick_samples);
        if (qualified || unbound) std::fprintf(stderr,
            "Fork bound children sync=%u matched=%u sealed=%u evaluated=%u invalid=%u\n",tick,qualified,clean,lazy,unbound);
        if (sourced || derived || absent || revised) std::fprintf(stderr,
            "Fork pose sources sync=%u published=%u revised=%u missing=%u current=%u interpolated=%u derived=%u\n",
            tick,sourced,revised,absent,endpoints_used,tick_samples,derived);
        if (!captured && !rejected) return;
        auto ns=[](Clock::duration t) {
            return static_cast<long long>(std::chrono::duration_cast<std::chrono::nanoseconds>(t).count());
        };
        const bool valid=generation==epoch && ready;
        std::fprintf(stderr,"Fork rigid sync=%u poses=%u submitted=%u ready=%u used=%u late=%u rejected=%u worker=%lld age=%lld changed=%u draws=%u matched=%u owner=%u\n",
            tick,captured,unsigned(submitted),unsigned(valid),used,late,rejected,
            valid ? ns(ready->end-ready->start) : 0LL, valid ? ns(Clock::now()-ready->start) : 0LL,
            valid ? ready->changed : 0u,draws,matched,owner_draws);
    }
    // Both fresh and translated endpoint draws can consume a continuous
    // display trajectory. It never counts as an authoritative tick pose.
    void Bind_Endpoint() noexcept {
        display_endpoint=view_observed && !cut_this_tick && fraction==1.f;
    }
    void Capture(const void* owner,const void* object,const void* matrix) noexcept {
        if (!input || generation!=epoch || owner!=context || !object || !matrix) return;
        const auto* renderable=static_cast<const Renderable*>(object);
        if (matrix!=renderable->Transform) return;
        auto& h=*history;
        auto& e=h.entries[motion::Index(matrix)];
        const auto address=reinterpret_cast<std::uintptr_t>(matrix);
        const auto parent=reinterpret_cast<std::uintptr_t>(renderable->Parent);
        const auto birth=Birth(matrix);
        const auto pb=Birth(parent ? reinterpret_cast<const void*>(parent+0x38) : nullptr);
        const auto sb=motion::Scene_Birth(reinterpret_cast<const void*>(scene+0x38));
        Matrix now;
        std::memcpy(&now,matrix,sizeof now);
        if (e.address!=address || e.birth!=birth || e.scene!=scene || e.scene_birth!=sb ||
            e.parent!=parent || e.parent_birth!=pb || tick-e.tick>1) {
            e={address,parent,scene,birth,pb,sb,tick,++h.next_id,0,now,now,0};
        } else if (tick!=e.tick) {
            e.from=e.to;
            e.to=now;
            e.tick=tick;
        } else if (!(e.to==now)) {
            e.from=e.to=now;
            e.serial=0;
        }
        if (e.serial==h.serial) {
            // Multiple submeshes can read the same transform. A later
            // rejected or rebound child must not inherit an earlier lease.
            if (sky && e.index<input->count && input->data->poses[e.index].facing) {
                const auto* b=tick_transforms::binding;
                const auto* link=tick_transforms::Binding::Applies(owner,object) ? b->Facing() : nullptr;
                const auto slot=input->data->poses[e.index].facing-1;
                if (!link || link->key.root!=b->facing_root || !b->facing_root ||
                    h.facing_slot[slot]!=b->Ordinal() || link->key.bone!=h.facing_bone[slot] ||
                    (renderable->Flags[1]&(2u|8u))) e.frozen=0;
            }
            return;
        }
        Pose pose{e.id,e.from,e.to};
        if (const auto* table=tick_transforms::Published(mode_key,generation,tick)) {
            const auto& journal=*tick_transforms::journal;
            const bool sky_layer=scene && journal.sky==scene && journal.sky_birth==sb;
            sky|=sky_layer;
            auto k=tick_transforms::Key::Make(address,parent,birth,pb);
            const bool scoped=tick_transforms::Binding::Applies(owner,object);
            const bool valid=!scoped || tick_transforms::binding->Qualify(k,scene,*table);
            if (scoped) valid ? ++qualified : ++unbound;
            const auto* prepared=valid && scoped && !(renderable->Flags[1]&(2u|8u)) ?
                tick_transforms::Prepared(k,tick_transforms::binding->Ordinal()) : nullptr;
            const auto* exact=prepared ? prepared : valid ? table->Find(k) : nullptr;
            const bool direct=exact && !std::memcmp(exact->current,&now,sizeof now);
            if (scoped && (!prepared || !direct)) tick_transforms::Revoke(k.matrix);
            const auto* value=direct ? exact : !valid ? nullptr :
                scoped ? tick_transforms::journal->evaluated->Find(k) : tick_transforms::Evaluated(k);
            // Keep a fresh camera-facing recipe only when its output
            // matches the post-callback attachment byte for byte. The
            // copied pose is a reference for ACT, never a paid endpoint.
            if (sky_layer && valid && scoped && !value && !exact &&
                tick_transforms::binding->facing_root==k.root && k.root &&
                !(renderable->Flags[1]&(2u|8u))) {
                auto recipe=tick_transforms::binding->facing;
                auto& page=tick_transforms::journal->facing;
                const auto* entry=page.Find(k,tick_transforms::binding->Ordinal());
                using Continuation=sky_facing::Continuation;
                const auto match=entry ? page.displays[entry-page.entries].Resolve(recipe,now.row) :
                                         Continuation::Different;
                if (facing_count==tick_transforms::Sky_Bones::limit) ++facing_full;
                else if (match==Continuation::Different) ++facing_changed;
                else {
                    facing_repeated+=match==Continuation::Repeated;
                    h.facing[facing_count]=recipe;
                    h.facing_slot[facing_count]=tick_transforms::binding->Ordinal();
                    h.facing_bone[facing_count]=k.bone;
                    pose.facing=++facing_count;
                    pose.previous=pose.current=now;
                    pose.id=e.id|tick_transforms::animated;
                }
            }
            if (sky_layer && !direct && !pose.facing) {
                static thread_local unsigned samples=0;
                if (samples<24 || !(tick%512)) {
                    if (samples<24) ++samples;
                    std::fprintf(stderr,"Fork sky unresolved sync=%u root=%llu ordinal=%u bone=%d scoped=%u valid=%u prepared=%u exact=%u evaluated=%u flags=%u\n",
                        tick,static_cast<unsigned long long>(k.root),scoped ? tick_transforms::binding->Ordinal() : ~0u,
                        k.bone,unsigned(scoped),unsigned(valid),unsigned(!!prepared),unsigned(!!exact),unsigned(!!value),
                        unsigned(renderable->Flags[1]));
                }
            }
            if (pose.facing) ++lazy;
            else if (!value && !exact) ++absent;
            else if (!value || std::memcmp(value->current,&now,sizeof now)) ++revised;
            else {
                pose.id=direct ? value->id : (value->id & ~tick_transforms::tag)|tick_transforms::animated;
                std::memcpy(&pose.previous,value->previous,sizeof now);
                std::memcpy(&pose.current,value->current,sizeof now);
                // Tag only the copied endpoint, never the attachment key.
                // 1001 identifies a matching paid sky row on graphics.
                if (sky_layer && scoped && direct) {
                    pose.id=(pose.id & ~tick_transforms::prepared_tag)|tick_transforms::clip_tag;
                    ++sky_direct;
                    sky_prepared+=prepared!=nullptr;
                }
                if (scoped) direct ? ++clean : ++lazy;
                if (direct) ++sourced;
                else ++derived;
            }
        }
        // Never interpolate display history across an unresolved sky
        // orientation, binding change or material callback. Keep the
        // ordinary task's exact, current camera-dependent transform.
        if (sky && !(pose.id&(tick_transforms::tag|tick_transforms::animated))) return;
        // Current endpoints travel straight to the graphics tape. Do not
        // submit a fake interpolation job or count this as visual motion.
        if (fraction<1) {
            if (pose.previous==pose.current && !pose.Fixed_Sky()) return;
        } else if (!(pose.id & (tick_transforms::tag|tick_transforms::animated)) &&
                   !(display_endpoint && !(pose.previous==pose.current))) return;
        if (input->count==Packet::limit) {
            input=nullptr;
            ++rejected;
            return;
        }
        e.serial=h.serial;
        e.index=input->count++;
        e.frozen=pose.id;
        fixed_sky+=pose.Fixed_Sky();
        input->data->poses[e.index]=pose;
        captured=input->count;
    }
    // Queue() has already refreshed the parent. Copy the current matrix
    // without executing another virtual callback. Recheck at geometry fill.
    template<class Laser>
    void Capture_Laser(const void* owner,Laser& object,bool kite,float attenuation) noexcept {
        if (!laser_mode || owner!=context || generation!=epoch) return;
        ++queued_lasers;
        if (!input || input->laser_count==Packet::laser_limit) return;
        const auto before=input->count;
        Capture(owner,&object,object.Transform);
        if (!input || input->count==before) return;
        input->data->shapes[input->laser_count]=lasers::Shape::Copy(object,kite,attenuation);
        input->data->poses[before].laser=++input->laser_count;
    }
    bool Visual_Camera(const Camera_Geometry& source,Matrix& result) noexcept {
        if (!camera_frames || active!=this || !input || generation!=epoch) return false;
        const auto birth=motion::Scene_Birth(reinterpret_cast<const void*>(scene+0x38));
        auto& views=history->views;
        view_observed=true;
        observed_birth=birth;
        cut_this_tick=views.Cut(scene,birth,tick,source.Transform,source.Projection);
        // QP reapplies the custom clip plane to both reconstructed frusta.
        translated=!source.Orthographic && views.Translate(fraction,result);
        return translated;
    }
    bool Sky_Layer() const noexcept {
        if (!scene || generation!=epoch || !tick_transforms::Published(mode_key,generation,tick)) return false;
        const auto& j=*tick_transforms::journal;
        return j.sky==scene && j.sky_birth==motion::Scene_Birth(reinterpret_cast<const void*>(scene+0x38));
    }
    bool Main_Pass() const noexcept {
        return published && generation==epoch &&
            static_cast<const Render_Task_Context*>(context)->Zero18!=6;
    }
    void Reused(const Camera_Geometry& camera) noexcept {
        // No pose work was enqueued. Advance view tracking as usual so
        // the next fresh draw cannot inherit the sky layer's identity.
        if (input && !input->count) Submit(context,camera);
    }
    void Submit(const void* owner,const Camera_Geometry& camera) noexcept {
        if (!input || owner!=context || generation!=epoch) return;
        auto* pending=input;
        input=nullptr;
        const auto birth=motion::Scene_Birth(reinterpret_cast<const void*>(scene+0x38));
        if (view_observed && birth!=observed_birth) {
            // A collection callback replaced the scene. The next real
            // camera read must start a new history under the new birth.
            ++rejected;
            std::fprintf(stderr,"Fork camera rejected sync=%u reason=scene_replaced\n",tick);
            return;
        }
        const bool cut=view_observed ? cut_this_tick : history->views.Cut(scene,birth,tick,camera.Transform);
        if (laser_mode || camera_frames) {
            const auto* t=camera.Transform;
            std::fprintf(stderr,"Fork scene camera sync=%u scene=%llu birth=%u cut=%u eye=%.9g,%.9g,%.9g forward=%.9g,%.9g,%.9g translated=%u\n",
                tick,history->views.Identity(),birth,unsigned(cut),t[3],t[7],t[11],t[2],t[6],t[10],unsigned(translated));
        }
        if (cut) { ++rejected; return; }
        cut_this_tick=false;
        if (pending->laser_count || motion_check::active) pending->view=lasers::View::Copy(camera);
        if (pending->count) {
            published=pending;
            if (!(pending->alpha<1) || fixed_sky==pending->count) return;
            submitted=lease.Submit();
            if (!submitted) ++rejected;
        }
    }
    void Sample_Effect(const void* system,const void* record,float* position,effects::Quad* quad=nullptr) noexcept {
        if (generation==epoch && effects::active)
            effects::active->Sample(scene,system,record,position,fraction,cut_this_tick,quad);
    }
    template<class Laser,class Generate>
    void Draw_Laser(Laser& object,bool kite,float attenuation,const Camera_Geometry& camera,
                    const float* current,Generate generate) noexcept {
        ++laser_draws;
        Matrix sampled;
        if (!Sample(current,&sampled)) return generate(current);
        const auto& entry=history->entries[motion::Index(current)];
        const auto slot=published->data->poses[entry.index].laser;
        if (!ready || !slot || !ready->data->built[slot-1] ||
            !(ready->data->shapes[slot-1]==lasers::Shape::Copy(object,kite,attenuation)) ||
            !(ready->view==lasers::View::Copy(camera))) return generate(sampled.row);
        const auto& geometry=ready->data->vertices[slot-1];
        if (laser_mode==2) {
            generate(sampled.row);
            if (std::memcmp(geometry.xyz,object.Vertices,sizeof object.Vertices)) {
                std::fprintf(stderr,"Fork laser mismatch sync=%u kite=%u slot=%u\n",tick,unsigned(kite),slot);
                std::abort();
            }
            ++laser_checked;
        } else {
            std::memcpy(object.Vertices,geometry.xyz,sizeof object.Vertices);
        }
        ++laser_used;
    }
    void Observe_Mesh(Id id,const void* sampled) const noexcept {
        if (!id || !motion_check::active || !published || generation!=epoch ||
            static_cast<const Render_Task_Context*>(context)->Zero18==6) return;
        Matrix value;
        std::memcpy(&value,sampled,sizeof value);
        motion_check::active->Draw({id,generation,history->views.Identity(),
            {value.row[3],value.row[7],value.row[11]},0,0},published->view);
    }
    bool Sample(const void* matrix,void* out,Id* identity=nullptr,Pose* endpoints=nullptr,
                std::uintptr_t original=0,sky_facing::Recipe* facing=nullptr) noexcept {
        if (!published || generation!=epoch || !matrix ||
            published->epoch!=epoch || published->tick!=tick) return false;
        ++draws;
        // Frozen tasks use the former matrix address for hash/generation
        // lookup only. All component reads come from the sealed value.
        const auto* key=original ? reinterpret_cast<const void*>(original) : matrix;
        const auto& e=history->entries[motion::Index(key)];
        if (e.serial!=history->serial || e.address!=reinterpret_cast<std::uintptr_t>(key) ||
            e.birth!=Birth(key) || e.index>=published->count) return false;
        // No dereference of the task's owner after a material callback.
        if (e.parent_birth!=Birth(e.parent ? reinterpret_cast<const void*>(e.parent+0x38) : nullptr) ||
            e.scene_birth!=motion::Scene_Birth(reinterpret_cast<const void*>(scene+0x38))) return false;
        // Inputs are frozen at Submit. The worker writes disjoint outputs.
        // Do not read those until the acquire in Poll succeeds. Until then,
        // use the same pure calculation instead of snapping to the new tick.
        const auto& pose=published->data->poses[e.index];
        if (pose.id!=e.frozen || std::memcmp(&pose.current,matrix,sizeof(Matrix))) return false;
        if (!(published->alpha<1) || pose.Fixed_Sky()) {
            if (!endpoints || (!display_endpoint &&
                !(pose.id & (tick_transforms::tag|tick_transforms::animated)))) return false;
            if (pose.facing) {
                if (!facing || pose.facing>facing_count || !Sky_Layer()) return false;
                *facing=history->facing[pose.facing-1];
            }
            *endpoints=pose;
            if (identity) *identity=pose.id;
            std::memcpy(out,&pose.current,sizeof(Matrix));
            ++endpoints_used;
            return true;
        }
        ++matched;
        if (!ready && submitted) ready=lease.Poll();
        if (ready) {
            const auto& result=ready->data->output[e.index];
            if (!result.changed) return false;
            std::memcpy(out,&result.world,sizeof(Matrix));
        } else {
            late=unsigned(submitted);
            Matrix sample;
            if (!pose.Interpolate(published->alpha,sample)) return false;
            std::memcpy(out,&sample,sizeof(Matrix));
            ++owner_draws;
        }
        if (identity) *identity=pose.id;
        if (endpoints) *endpoints=pose;
        if (pose.id & tick_transforms::tag) ++tick_samples;
        ++used;
        return true;
    }
};
}
