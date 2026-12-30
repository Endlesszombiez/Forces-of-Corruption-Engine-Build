#pragma once
#include "mesh_world.hpp"

namespace engine::graphics::mesh_world {
// Decode one proven object output into offsets only. The tape may already
// belong to the graphics thread, so never inspect the upload contents.
struct Register_Map {
private:
    static constexpr unsigned required=World|Clip|Eye|Light;
    unsigned char low=0,high_first=0,high_count=0;
    unsigned char clip=0,world=0,eye=0,light=0,lanes=0;
    bool transpose=false;

    template<std::size_t N>
    static bool Finite(const float (&values)[N]) noexcept {
        for (float x:values) if (!std::isfinite(x)) return false;
        return true;
    }
    static bool Valid(const Snapshot& pose) noexcept {
        return pose.semantics==required &&
            (pose.inputs.light_lanes==3 || pose.inputs.light_lanes==4) &&
            Finite(pose.sampled.row) && Finite(pose.view) && Finite(pose.projection) &&
            Finite(pose.inputs.eye) && Finite(pose.inputs.light);
    }
public:
    bool operator==(const Register_Map&) const noexcept = default;

    static bool Read(const Snapshot& pose,const frames::Mesh& mesh,Register_Map& out) noexcept {
        const auto& placed=pose.output;
        if (!placed.payload || placed.payload!=mesh.constants || !placed.registers ||
            placed.matrix!=2 || mesh.low>255 || mesh.high_count>255-mesh.low ||
            (mesh.high_count && (mesh.high_first<mesh.low || mesh.high_first>255-mesh.high_count)) ||
            !Valid(pose)) return false;
        const unsigned total=mesh.low+mesh.high_count;
        // Avoid subtracting unrelated pointers when rejecting stale placements.
        const auto base=reinterpret_cast<std::uintptr_t>(placed.payload);
        const auto address=reinterpret_cast<std::uintptr_t>(placed.registers);
        if (address<base || address-base>=16u*total || (address-base)%16) return false;
        const unsigned offset=unsigned((address-base)/16);
        const unsigned starts[]={offset,placed.world,placed.eye,placed.light};
        constexpr unsigned widths[]={4,3,1,1};
        for (unsigned i=0;i<4;++i) {
            const auto end=starts[i]+widths[i];
            if (end>(starts[i]<mesh.low ? mesh.low : total)) return false;
            for (unsigned j=0;j<i;++j)
                if (starts[i]<starts[j]+widths[j] && starts[j]<end) return false;
        }
        out.low=static_cast<unsigned char>(mesh.low);
        out.high_first=mesh.high_count ? static_cast<unsigned char>(mesh.high_first) : 0;
        out.high_count=static_cast<unsigned char>(mesh.high_count);
        out.clip=static_cast<unsigned char>(offset);
        out.world=placed.world;
        out.eye=placed.eye;
        out.light=placed.light;
        out.lanes=static_cast<unsigned char>(pose.inputs.light_lanes);
        out.transpose=placed.transpose;
        return true;
    }

    bool Dynamic(unsigned physical_register,unsigned lane) const noexcept {
        if (!lanes || lane>=4) return false;
        unsigned at=physical_register;
        if (at>=low) {
            if (at<high_first || at-high_first>=high_count) return false;
            at=low+(at-high_first);
        }
        return at-clip<4 || at-world<3 || at==eye || (at==light && lane<lanes);
    }

    // Later commits need only owned pose data and the packed constant copy.
    // Validate all derived values before changing even one register.
    bool Expand(const Snapshot& pose,float* packed) const noexcept {
        if (!packed || lanes!=pose.inputs.light_lanes || !Valid(pose)) return false;
        float matrices[3][16],object_eye[4],object_light[4];
        Snapshot::Project(pose.sampled,pose.view,pose.projection,required,matrices);
        if (!Finite(matrices[1]) || !Finite(matrices[2]) ||
            !pose.Object_Vectors(matrices[0],object_eye,object_light) ||
            !Finite(object_eye) || !Finite(object_light)) return false;
        if (transpose) math::Matrix_Transpose(packed+4*clip,matrices[2]);
        else std::memcpy(packed+4*clip,matrices[2],64);
        std::memcpy(packed+4*world,pose.sampled.row,48);
        std::memcpy(packed+4*eye,object_eye,16);
        std::memcpy(packed+4*light,object_light,lanes*sizeof(float));
        return true;
    }
};

// The first native mesh in this tape owns the register template. Its
// worker output is complete before any following command runs. A compact
// draw never lends its temporary register array to a translated view.
struct Mapped_Draw {
    frames::Mesh mesh;
    const Snapshot* base;
    Register_Map map;
    rigid::Pose pair;
    float alpha;
    bool observe;

    bool Build(Snapshot& pose,float* packed) const noexcept {
        pose=*base;
        pose.output={};
        pose.endpoints=pair;
        pose.alpha=alpha;
        pose.observe=observe;
        if (!pair.Interpolate(alpha,pose.sampled)) return false;
        std::memcpy(packed,mesh.constants,16*(mesh.low+mesh.high_count));
        return map.Expand(pose,packed);
    }
    template<class Device> HRESULT Submit(Device* device) const noexcept {
        alignas(16) float packed[4*255];
        Snapshot pose;
        if (!Build(pose,packed)) return D3DERR_INVALIDCALL;
        if (frames::sample_result) {
            // Inherit the actual source upload after the later draw, even
            // on failure. The original template may describe another pose.
            auto view=mesh;
            view.constants=packed;
            auto& sample=*frames::sample_result;
            const auto before=sample.retimed_worlds;
            const auto hr=Draw::Execute(device,view,&pose);
            if (SUCCEEDED(hr)) {
                ++sample.mapped_samples;
                sample.mapped_retimed+=sample.retimed_worlds!=before;
            }
            return hr;
        }
        const auto hr=mesh.Submit(device,packed);
        if (SUCCEEDED(hr)) {
            auto& stats=*base->result;
            ++stats.mapped_draws;
            ++stats.source_draws;
            ++stats.object_draws;
            ++stats.world_draws;
            if (pair.id>>63) ++stats.tick_worlds;
            else if (pair.id>>62) ++stats.derived_worlds;
        }
        return hr;
    }
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return Submit(device); }
};
}
