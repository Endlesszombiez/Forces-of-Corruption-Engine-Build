#pragma once
#include "frame_tape.hpp"
#include "rigid_snapshot.hpp"

namespace engine::graphics::sky_world {
// Only numeric data reaches graphics. Preserve the exact device position of
// the world write, before any effect pass or intervening state commands.
struct Upload {
    static constexpr auto sky_command=frames::Tape::Sky_Kind::World;
    rigid::Pose pose;
    float alpha;
    bool Expand(D3DMATRIX& matrix,const void* reference=nullptr) const noexcept {
        rigid::Matrix rows=pose.current;
        if (alpha!=1.f && !pose.Interpolate(alpha,rows)) return false;
        if (reference && std::memcmp(reference,&rows,sizeof rows)) return false;
        for (unsigned r=0;r<4;++r) {
            for (unsigned c=0;c<3;++c) matrix.m[r][c]=rows.row[c*4+r];
            matrix.m[r][3]=r==3 ? 1.f : 0.f;
        }
        return true;
    }
    template<class Device> HRESULT Submit(Device* device) const noexcept {
        D3DMATRIX matrix;
        return Expand(matrix) ? device->SetTransform(D3DTS_WORLD,&matrix) : D3DERR_INVALIDCALL;
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};

// The address below is an ACT-only receipt for one entry in this exact tape.
// Every later world write, including a nested one, revokes the receipt.
struct Flush;
inline thread_local Flush* active=nullptr;
struct Flush {
    Flush* outer=active;
    const rigid::Pose* pose;
    const void* sampled;
    float alpha;
    const Upload** receipt;
    unsigned long long serial;
    Flush(const rigid::Pose* source,const void* rows,float fraction,const Upload** slot,
          unsigned long long id) noexcept : pose(source),sampled(rows),alpha(fraction),receipt(slot),serial(id) {
        active=pose ? this : nullptr;
        if (receipt) *receipt=nullptr;
    }
    ~Flush() { active=outer; }
    Flush(const Flush&)=delete;
    static bool Record(frames::Tape& tape,const D3DMATRIX& supplied) noexcept {
        tape.sky_transform=nullptr;
        auto* f=std::exchange(active,nullptr);
        if (!f || !f->receipt || f->serial!=tape.serial || !tape.serial || !tape.sky_geometry ||
            tape.offer || tape.source || tape.view_source || tape.world.before ||
            (f->pose->id>>60)!=9 || f->pose->facing || f->pose->laser ||
            ((_mm_getcsr()^tape.controls)&~63u)) return false;
        Upload command{*f->pose,f->alpha};
        D3DMATRIX expected;
        if (!f->sampled || !command.Expand(expected,f->sampled) ||
            std::memcmp(&expected,&supplied,sizeof expected)) return false;
        const auto* token=tape.Store("SetTransform",std::move(command));
        tape.sky_transform=*f->receipt=token;
        return token!=nullptr;
    }
};
}
