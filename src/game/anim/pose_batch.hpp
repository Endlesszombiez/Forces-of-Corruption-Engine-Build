#pragma once
#include "pose_product.hpp"
#include <bit>
#include <type_traits>

namespace engine::animation {
// One owner fills a batch and publishes it to a worker. The enclosing
// snapshot lease publishes completion before the owner reads the results.
// Only numeric ranges index the captured rigs, roots and computed poses.
template<class Matrix,unsigned Models=4096,unsigned Bones=65536,unsigned Rigs=1024,unsigned RigBones=32768>
struct Pose_Batch {
    static_assert(sizeof(Matrix)==12*sizeof(float) && std::is_trivially_copyable_v<Matrix>);
    static constexpr unsigned model_limit=Models, bone_limit=Bones, rig_limit=Rigs, rig_bones=RigBones;
    unsigned count=0,bones=0,rigs=0;

    void Clear() noexcept {
        count=bones=rigs=used=0;
        controls=_mm_getcsr();
    }

    unsigned Add_Rig(unsigned n,const std::uint16_t* parents,const Matrix* local,const Matrix* inverse) noexcept {
        if (!n || n>rig_bones-used || rigs==rig_limit || !parents || !local || !inverse) return rig_limit;
        for (unsigned i=1;i<n;++i) if (parents[i]>=i) return rig_limit;

        // Root comes from the model. The source rig need not initialize
        // the root parent, local transform or inverse bind.
        const auto first=used+1;
        std::memcpy(parent_data+first,parents+1,(n-1)*sizeof(*parents));
        std::memcpy(local_data+first,local+1,(n-1)*sizeof(Matrix));
        std::memcpy(inverse_data+first,inverse+1,(n-1)*sizeof(Matrix));
        ranges[rigs]={used,n};
        used+=n;
        return rigs++;
    }

    bool Matches(unsigned rig,unsigned n,const std::uint16_t* parents,
                 const Matrix* local,const Matrix* inverse) const noexcept {
        if (rig>=rigs || ranges[rig].size!=n || !parents || !local || !inverse) return false;
        const auto first=ranges[rig].first+1;
        return !std::memcmp(parent_data+first,parents+1,(n-1)*sizeof(*parents)) &&
               !std::memcmp(local_data+first,local+1,(n-1)*sizeof(Matrix)) &&
               !std::memcmp(inverse_data+first,inverse+1,(n-1)*sizeof(Matrix));
    }

    unsigned Add(unsigned rig,const float* root) noexcept {
        if (rig>=rigs || count==model_limit || !root || ranges[rig].size>bone_limit-bones) return model_limit;
        models[count]={rig,bones,false};
        std::memcpy(world+bones,root,sizeof(Matrix));
        bones+=ranges[rig].size;
        return count++;
    }

    // Animated sky rigs can mix ordinary tracks with bones whose base
    // transform is their parent's world row. The rule belongs to the
    // instance, never the shared rig constants or the sampled clip span.
    void Capture_Kinds(unsigned index,const std::uint8_t* flags) noexcept {
        auto& m=models[index];
        m.mixed=true;
        for (unsigned j=0;j<ranges[m.rig].size;++j) kinds[m.first+j]=flags[j]&0x78;
    }
    bool Matches_Kinds(unsigned index,unsigned n,const std::uint8_t* flags) const noexcept {
        if (index>=count || !flags) return false;
        const auto& m=models[index];
        if (!m.mixed || ranges[m.rig].size!=n) return false;
        for (unsigned j=0;j<n;++j)
            if ((flags[j]&~5u)!=kinds[m.first+j]) return false;
        return true;
    }

    void Prepare() noexcept {
        Prepare([](unsigned) noexcept -> const Matrix* { return nullptr; });
    }
    // Each sampled span contains exactly n-1 local matrices. The caller
    // owns the numeric span for the full job, including shared clips.
    template<class Locals>
    void Prepare(Locals locals) noexcept {
        const auto previous=_mm_getcsr();
        _mm_setcsr((controls & ~_MM_EXCEPT_MASK) | _MM_MASK_MASK);
        for (unsigned i=0;i<count;++i) models[i].ready=Compute(models[i],locals(i));
        _mm_setcsr(previous);
    }

    const Matrix* World(unsigned index) const noexcept {
        return index<count && models[index].ready ? world+models[index].first : nullptr;
    }
    const Matrix* Palette(unsigned index) const noexcept {
        // As in the static evaluator, entry zero is never written.
        return index<count && models[index].ready ? palette+models[index].first : nullptr;
    }

private:
    struct Range { unsigned first,size; };
    struct Model { unsigned rig,first; bool ready,mixed=false; };
    std::uint8_t kinds[bone_limit];
    unsigned used=0,controls=_mm_getcsr();
    Range ranges[rig_limit];
    Model models[model_limit];
    std::uint16_t parent_data[rig_bones];
    Matrix local_data[rig_bones],inverse_data[rig_bones];
    Matrix world[bone_limit],palette[bone_limit];

    bool Compute(const Model& model,const Matrix* locals) noexcept {
        const auto& range=ranges[model.rig];
        auto* pose=world+model.first;
        for (const auto& row:pose[0].Row)
            for (float value:row)
                if ((std::bit_cast<std::uint32_t>(value)&0x7f800000u)==0x7f800000u) return false;
        // Parent-before-child order was checked once when copying the rig.
        // A failed product leaves this entire model unavailable to the owner.
        for (unsigned i=1;i<range.size;++i) {
            const auto j=range.first+i;
            const auto& parent=pose[parent_data[j]];
            const auto kind=model.mixed ? kinds[model.first+i] : 0;
            if (locals && (kind==0x30 || kind==0x38)) pose[i]=parent;
            else if (!Packed_Product(parent,locals ? locals[i-1] : local_data[j],pose[i])) return false;
            if (!Packed_Product(pose[i],inverse_data[j],palette[model.first+i])) return false;
        }
        return true;
    }
};
}
