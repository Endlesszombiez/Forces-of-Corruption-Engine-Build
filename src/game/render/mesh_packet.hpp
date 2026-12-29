#pragma once
#include "shader_packet.hpp"

namespace engine::graphics::shader_jobs {
// Scene-local transforms are copied after the renderable's owner callback.
// The worker sees contiguous values only, never a task, palette or effect.
struct Mesh_Packet {
    static constexpr unsigned Capacity=4096, Slots=8192;
    struct Pose {
        std::uint32_t rows[12], world[16], world_view[16], clip[16], inverse[16];
        unsigned flags[3];
        bool invertible;
    };
    struct Storage {
        Pose poses[Capacity];
        unsigned short worlds[Slots], projected[Slots];
    };
    std::unique_ptr<Storage> data;
    std::uint32_t view[16], projection[16];
    unsigned controls=0, count=0;
    Clock::time_point start{}, end{};

    void Capture(const void* matrix) noexcept {
        if (!matrix || count==Capacity) return;
        if (!data) data.reset(new(std::nothrow) Storage);
        if (!data) return;
        if (count && !std::memcmp(data->poses[count-1].rows,matrix,48)) return;
        std::memcpy(data->poses[count++].rows,matrix,48);
    }
    void Camera(const void* v,const void* p) noexcept {
        std::memcpy(view,v,sizeof view);
        std::memcpy(projection,p,sizeof projection);
        controls=Controls();
    }
    static unsigned Slot(const void* matrix) noexcept {
        return Request{Op::Inverse,matrix}.Hash() & (Slots-1);
    }
    void Prepare() noexcept {
        start=Clock::now();
        std::memset(data->worlds,0,sizeof data->worlds);
        std::memset(data->projected,0,sizeof data->projected);
        for (unsigned i=0;i<count;++i) {
            auto& pose=data->poses[i];
            for (unsigned r=0;r<4;++r) {
                for (unsigned c=0;c<3;++c) pose.world[r*4+c]=pose.rows[c*4+r];
                pose.world[r*4+3]=r==3 ? 0x3f800000u : 0;
            }
            const auto id=static_cast<unsigned short>(i+1);
            data->worlds[Slot(pose.world)]=id;
            _mm_setcsr(controls);
            pose.invertible=math::Matrix_Inverse(pose.inverse,nullptr,pose.world)!=nullptr;
            pose.flags[0]=_mm_getcsr()&_MM_EXCEPT_MASK;
            _mm_setcsr(controls);
            math::Matrix_Multiply(pose.world_view,pose.world,view);
            pose.flags[1]=_mm_getcsr()&_MM_EXCEPT_MASK;
            data->projected[Slot(pose.world_view)]=id;
            _mm_setcsr(controls);
            math::Matrix_Multiply(pose.clip,pose.world_view,projection);
            pose.flags[2]=_mm_getcsr()&_MM_EXCEPT_MASK;
        }
        end=Clock::now();
    }
    // Revalidate both operands. Pass 6 can change the projection. Shader
    // callbacks can change the world, use identity, or bind another camera.
    const void* Lookup(const Request& r,unsigned& flags) const noexcept {
        if (controls!=Controls()) return nullptr;
        const auto key=Slot(r.first);
        if (r.op==Op::Product && !std::memcmp(projection,r.second,64)) {
            if (auto n=data->projected[key]) {
                auto& p=data->poses[n-1];
                if (!std::memcmp(p.world_view,r.first,64)) {
                    flags=p.flags[2];
                    return p.clip;
                }
            }
        }
        const auto n=data->worlds[key];
        if (!n) return nullptr;
        auto& p=data->poses[n-1];
        if (std::memcmp(p.world,r.first,64)) return nullptr;
        if (r.op==Op::Inverse && p.invertible) {
            flags=p.flags[0];
            return p.inverse;
        }
        if (r.op==Op::Product && !std::memcmp(view,r.second,64)) {
            flags=p.flags[1];
            return p.world_view;
        }
        return nullptr;
    }
};

using Mesh_Queue=jobs::Snapshot_Queue<Mesh_Packet,2>;
inline Mesh_Queue& Mesh_Jobs() noexcept {
    static Mesh_Queue queue;
    return queue;
}
class Scene;
inline thread_local Scene* scene=nullptr;
class Scene {
    friend void Reset() noexcept;
    Scene* previous=scene;
    const void* context;
    Mesh_Queue::Lease lease;
    Mesh_Packet* input=nullptr;
    bool submitted=false;
    Clock::time_point dispatch{};
public:
    explicit Scene(const void* owner) noexcept : context(owner) {
        if (!active) return;
        scene=this;
        input=lease.Acquire(Mesh_Jobs());
        if (input) input->count=0;
    }
    Scene(const Scene&)=delete;
    ~Scene() {
        scene=previous;
        if (!submitted) return;
        const auto* packet=lease.Poll();
        const auto ns=[](Clock::duration t){return std::chrono::duration_cast<std::chrono::nanoseconds>(t).count();};
        std::fprintf(stderr,"Fork mesh packet ready=%d poses=%u worker=%lld window=%lld\n",
            int(packet!=nullptr),packet ? packet->count : 0u,
            packet ? ns(packet->end-packet->start) : 0LL,ns(Clock::now()-dispatch));
    }
    void Capture(const void* owner,const void* matrix) noexcept {
        if (input && owner==context) input->Capture(matrix);
    }
    void Submit(const void* owner,const void* view,const void* projection) noexcept {
        if (!input || owner!=context) return;
        auto* pending=input;
        input=nullptr;
        if (pending->count<32) return;
        pending->Camera(view,projection);
        dispatch=Clock::now();
        submitted=lease.Submit();
    }
    template<class Serial>
    bool Resolve(Request r,void* out,Serial serial) noexcept {
        const auto* packet=submitted ? lease.Poll() : nullptr;
        unsigned flags=0;
        const auto* value=packet ? packet->Lookup(r,flags) : nullptr;
        return active->Use(r,out,serial,value,flags);
    }
};
}
