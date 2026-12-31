#pragma once
#include "game/threading/snapshot_work.hpp"
#include "laser_snapshot.hpp"
#include <chrono>
#include <DirectXMath.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>

namespace engine::graphics::rigid {
using Clock = std::chrono::steady_clock;
using Id = std::uint64_t;
struct Matrix {
    float row[12];
    bool operator==(const Matrix&) const = default;
};

// The consumer sees dense, immutable input records. No renderable, camera,
// task or material pointer is part of this packet. Reject shear, reflection,
// scale changes, large turns and teleports instead of blending across them.
struct Pose {
    Id id;
    Matrix previous, current;
    unsigned laser=0,facing=0;
    bool Fixed_Sky() const noexcept {
        return facing || ((id>>60)==9 && !std::memcmp(&previous,&current,sizeof current));
    }
    bool Interpolate(float alpha, Matrix& out) const noexcept {
        if (!(alpha >= 0 && alpha < 1)) return false;
        bool turning=false;
        float distance = 0;
        for (unsigned r=0; r<12; r+=4) {
            turning |= std::memcmp(previous.row+r,current.row+r,3*sizeof(float))!=0;
            const float d = current.row[r+3]-previous.row[r+3];
            distance += d*d;
        }
        if (!(distance <= 4096) || (!turning && distance==0)) return false;
        out = current;
        if (turning) {
            using namespace DirectX;
            // Engine 3x4 columns become row vectors for DirectXMath.
            auto rotation=[](const Matrix& m,XMVECTOR& q,float& size) {
                XMMATRIX basis=XMMatrixIdentity();
                for (unsigned i=0;i<3;++i) {
                    auto v=XMVectorSet(m.row[i],m.row[i+4],m.row[i+8],0);
                    const float length=XMVectorGetX(XMVector3Length(v));
                    if (!(length>1.e-6f && length<1.e6f)) return false;
                    if (!i) size=length;
                    if (std::fabs(size-length)>size*.0001f) return false;
                    basis.r[i]=XMVectorScale(v,1.f/length);
                    for (unsigned j=0;j<i;++j)
                        if (std::fabs(XMVectorGetX(XMVector3Dot(basis.r[j],basis.r[i])))>.0001f)
                            return false;
                }
                if (!(XMVectorGetX(XMMatrixDeterminant(basis))>.999f)) return false;
                q=XMQuaternionNormalize(XMQuaternionRotationMatrix(basis));
                return true;
            };
            XMVECTOR a,b;
            float sa=0,sb=0;
            if (!rotation(previous,a,sa) || !rotation(current,b,sb) ||
                std::fabs(sa-sb)>.0001f*sb || !(std::fabs(XMVectorGetX(XMVector4Dot(a,b)))>.707107f))
                return false;
            XMFLOAT4X4 r;
            XMStoreFloat4x4(&r,XMMatrixRotationQuaternion(XMQuaternionSlerp(a,b,alpha)));
            for (unsigned i=0;i<3;++i)
                for (unsigned j=0;j<3;++j)
                    out.row[i*4+j]=r.m[j][i]*sb;
        }
        for (unsigned i=3; i<12; i+=4)
            out.row[i] = previous.row[i]+(current.row[i]-previous.row[i])*alpha;
        return true;
    }
};

// Several active scenes can be allocated with the same address alignment.
// Keep their camera histories separate even when all low bits coincide.
class Views {
    struct View {
        std::uintptr_t scene=0;
        Id serial=0,identity=0;
        unsigned birth=0, tick=0;
        Matrix camera{},previous{};
        float projection[16]{};
        bool valid_projection=false;
        bool cut=false;
    } views[16];
    Id next=0;
public:
    Id Identity() const noexcept {
        for (const auto& item:views) if (item.serial==next) return item.identity;
        return 0;
    }
    // Only interpolate an uncut translation with an unchanged lens. A
    // camera that already moved during this tick follows the live input.
    bool Translate(float alpha,Matrix& result) const noexcept {
        for (const auto& item:views) {
            if (!next || item.serial!=next || item.cut || !item.valid_projection) continue;
            for (unsigned r=0;r<12;r+=4)
                if (std::memcmp(item.previous.row+r,item.camera.row+r,3*sizeof(float))) return false;
            return Pose{item.identity,item.previous,item.camera}.Interpolate(alpha,result);
        }
        return false;
    }
    bool Cut(std::uintptr_t scene,unsigned birth,unsigned tick,const float* camera,
             const float* projection=nullptr) noexcept {
        auto* pick=views;
        for (auto& item:views) {
            if (item.serial && item.scene==scene) {pick=&item;break;}
            if (item.serial<pick->serial) pick=&item;
        }
        auto& v=*pick;
        bool cut=!v.serial || v.scene!=scene || v.birth!=birth || tick-v.tick>1 ||
                 (tick==v.tick && v.cut);
        for (unsigned i=0;i<12 && !cut;++i) {
            const auto delta=std::fabs(v.camera.row[i]-camera[i]);
            cut=!(delta<=(i%4==3 ? 128.f : .1f));
        }
        if (projection) {
            cut |= !v.valid_projection || std::memcmp(v.projection,projection,sizeof v.projection)!=0 ||
                   (tick==v.tick && std::memcmp(v.camera.row,camera,sizeof v.camera)!=0);
            std::memcpy(v.projection,projection,sizeof v.projection);
        }
        v.valid_projection=projection!=nullptr;
        if (!cut && v.tick!=tick) v.previous=v.camera;
        if (!v.serial || v.scene!=scene || v.birth!=birth) v.identity=next+1;
        v.scene=scene;
        v.serial=++next;
        v.birth=birth;
        v.tick=tick;
        v.cut=cut;
        std::memcpy(&v.camera,camera,sizeof(Matrix));
        return cut;
    }
};

struct Packet {
    static constexpr unsigned limit = 8192;
    struct Output { Matrix world; bool changed; };
    static constexpr unsigned laser_limit=2048;
    struct Buffer {
        Pose poses[limit];
        Output output[limit];
        lasers::Shape shapes[laser_limit];
        lasers::Geometry vertices[laser_limit];
        bool built[laser_limit];
    };
    unsigned laser_count=0;
    lasers::View view{};
    std::unique_ptr<Buffer> data;
    Id epoch = 0;
    unsigned tick = 0, count = 0, changed = 0;
    float alpha = 0;
    Clock::time_point start{}, end{};
    bool Open(Id generation, unsigned frame, float fraction) noexcept {
        if (!data) data.reset(new(std::nothrow) Buffer);
        epoch=generation;
        tick=frame;
        alpha=fraction;
        count=laser_count=0;
        return data!=nullptr;
    }
    void Prepare() noexcept {
        start=Clock::now();
        changed=0;
        for (unsigned i=0; i<count; ++i) {
            auto& result=data->output[i];
            result.changed=data->poses[i].Interpolate(alpha,result.world);
            changed+=result.changed;
            if (auto slot=data->poses[i].laser) {
                --slot;
                data->built[slot]=result.changed &&
                    data->vertices[slot].Build(data->shapes[slot],view,result.world.row);
            }
        }
        end=Clock::now();
    }
};

using Jobs = jobs::Snapshot_Queue<Packet,2>;
inline Jobs& Queue() noexcept {
    static Jobs queue;
    return queue;
}
}
