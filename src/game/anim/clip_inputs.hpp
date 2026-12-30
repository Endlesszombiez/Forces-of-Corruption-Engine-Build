#pragma once
#include "animation_math.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace engine::animation::clip_inputs {
// Only numeric endpoints cross the queue. No strings, record vectors,
// virtual methods or borrowed bit arrays are needed after capture.
struct Track {
    struct Raw {
        float translation[2][3],scale[2][3],rotation[2][4];
    };
    struct Packed {
        float offset[3],scale[3];
        std::uint16_t rotation[2][4],translation[2][3];
        std::uint16_t reserved[14]; // Keep the full union deterministic for byte comparisons.
    };
    union { Raw raw; Packed packed; };
    float fraction;
    std::uint8_t visible,quantized,channels,reserved;
};
static_assert(std::is_trivial_v<Track> && std::is_trivially_copyable_v<Track> && sizeof(Track)==88);

namespace detail {
constexpr unsigned translation=1,scale=2,rotation=4;
inline bool Visibility(const AnimationBits& bits,int frames,int key,std::uint8_t& result) noexcept {
    if (!bits.BitCount) { result=1; return true; }
    if (bits.BitCount!=frames || !bits.Data) return false;
    result=(bits.Data[key>>3]>>(key&7))&1u;
    return true;
}

template<std::size_t Width>
inline bool Channel(const AnimationSampleStorage& source,unsigned frames,unsigned a,unsigned b,
                    float (&values)[2][Width]) noexcept {
    if (!source.Backing || reinterpret_cast<std::uintptr_t>(source.Backing)%alignof(float) ||
        (source.Count!=1 && source.Count!=frames) || source.Count>(source.Flags&0x7fffffffu)) return false;
    const auto* data=static_cast<const float*>(source.Backing);
    const bool animated=source.Count==frames;
    for (unsigned i=0;i<(animated ? 2u : 1u);++i) {
        const unsigned key=animated ? (i ? b : a) : 0;
        std::memcpy(values[i],data+key*Width,sizeof values[i]);
        for (float x:values[i]) if (!std::isfinite(x)) return false;
    }
    return true;
}

inline bool Table(int stride,int frames,const std::vector<std::uint16_t>& words) noexcept {
    if (stride<0) return false;
    const auto size=std::uint64_t(frames)*unsigned(stride);
    return size<=INT32_MAX && words.size()==size && (!size || words.data());
}
}

// ACT has already checked the concrete native vtable. A failed capture
// invalidates the whole destination range, including any completed prefix.
inline bool Capture(const void* clip,bool quantized,float time,unsigned tracks,Track* dst) noexcept {
    if (!clip || !dst || !tracks || tracks>INT32_MAX || !std::isfinite(time) ||
        time<-2147483648.f || time>=2147483648.f) return false;
    const int frames=static_cast<const AnimationClipBase*>(clip)->FrameCount;
    if (frames<1 || frames>0x1000000) return false;
    const float last=float(frames-1);
    const int key=frames==1 ? 0 : int(wrap_animation_frame(time,0.f,last));
    const int b=frames==1 ? 0 : int(wrap_animation_frame(time+1.f,0.f,last));
    const float fraction=frames==1 ? 0.f : time-float(int(time));
    if (key<0 || key>=frames || b<0 || b>=frames) return false;

    if (!quantized) {
        const auto& source=static_cast<const RawAnimation*>(clip)->Tracks;
        if (!source.Data || reinterpret_cast<std::uintptr_t>(source.Data)%alignof(RawAnimationRecord) ||
            source.Count!=int(tracks) || tracks>(source.Flags&0x7fffffffu)) return false;
        for (unsigned i=0;i<tracks;++i) {
            const auto& r=source.Data[i];
            auto& out=dst[i];
            out=Track{.raw={},.fraction=fraction};
            if (!detail::Visibility(r.Aux70,frames,key,out.visible) ||
                !detail::Channel(r.Samples[0],frames,key,b,out.raw.translation) ||
                !detail::Channel(r.Samples[1],frames,key,b,out.raw.scale) ||
                !detail::Channel(r.Samples[2],frames,key,b,out.raw.rotation)) return false;
            for (unsigned j=0;j<3;++j)
                if (r.Samples[j].Count==unsigned(frames)) out.channels|=std::uint8_t(1u<<j);
        }
        return true;
    }

    const auto& source=*static_cast<const QuantizedAnimation*>(clip);
    const auto first=reinterpret_cast<std::uintptr_t>(source.RecordBegin);
    const auto end=reinterpret_cast<std::uintptr_t>(source.RecordEnd);
    const auto capacity=reinterpret_cast<std::uintptr_t>(source.RecordCap);
    if (!first || first%alignof(QuantizedAnimationRecord) || end<first || capacity<end ||
        end-first!=tracks*sizeof(QuantizedAnimationRecord) || (capacity-first)%sizeof(QuantizedAnimationRecord) ||
        !detail::Table(source.RotationStride,frames,source.RotationWords) ||
        !detail::Table(source.TranslationStride,frames,source.TranslationWords)) return false;

    // Only quantized transforms remap the first key at the endpoint.
    // Visibility always uses the original wrapped key, even on the last frame.
    const int a=key==frames-1 ? 0 : key;
    for (unsigned i=0;i<tracks;++i) {
        const auto& r=source.RecordBegin[i];
        auto& out=dst[i];
        out=Track{.packed={},.fraction=fraction,.quantized=1};
        if (!detail::Visibility(r.Aux68,frames,key,out.visible)) return false;
        const bool translated=r.TranslationIndex!=0xffff;
        const bool rotated=r.RotationIndex!=0xffff;
        if ((translated && r.TranslationIndex+3>source.TranslationStride) ||
            (rotated && r.RotationIndex+4>source.RotationStride)) return false;
        if (translated) out.channels=detail::translation;
        auto& p=out.packed;
        for (unsigned j=0;j<3;++j) {
            if (!std::isfinite(r.Offset28[j]) || !std::isfinite(r.Scale34[j])) return false;
            p.offset[j]=r.Offset28[j];
            p.scale[j]=r.Scale34[j];
        }
        for (unsigned k=0;k<2;++k) {
            const int frame=k ? b : a;
            const auto* rotation=rotated ?
                source.RotationWords.data()+frame*source.RotationStride+r.RotationIndex : r.DefaultRotation;
            std::memcpy(p.rotation[k],rotation,sizeof p.rotation[k]);
            if (translated) std::memcpy(p.translation[k],
                source.TranslationWords.data()+frame*source.TranslationStride+r.TranslationIndex,
                sizeof p.translation[k]);
        }
    }
    return true;
}

inline void Sample(const Track& track,float* matrix,std::uint8_t& visible) noexcept {
    const float t=track.fraction;
    const auto lerp=[t](float a,float b) { return (b-a)*t+a; };
    float rotation[4];
    if (track.quantized) {
        const auto& p=track.packed;
        constexpr float unit=std::bit_cast<float>(std::uint32_t{0x38000100});
        float q[2][4],v[2][3];
        for (unsigned k=0;k<2;++k) {
            for (unsigned j=0;j<4;++j)
                q[k][j]=float(std::bit_cast<std::int16_t>(p.rotation[k][j]))*unit;
            for (unsigned j=0;j<3;++j)
                v[k][j]=(track.channels&detail::translation) ?
                    float(p.translation[k][j])*p.scale[j]+p.offset[j] : p.offset[j];
        }
        interpolate_animation_quaternion(q[0],q[1],t,rotation);
        quaternion_animation_matrix(rotation,matrix);
        for (unsigned j=0;j<3;++j) matrix[4*j+3]=lerp(v[0][j],v[1][j]);
    } else {
        const auto& r=track.raw;
        if (track.channels&detail::rotation)
            interpolate_animation_quaternion(r.rotation[0],r.rotation[1],t,rotation);
        else std::memcpy(rotation,r.rotation[0],sizeof rotation);
        quaternion_animation_matrix(rotation,matrix);
        for (unsigned j=0;j<3;++j) {
            const auto scale=(track.channels&detail::scale) ?
                lerp(r.scale[0][j],r.scale[1][j]) : r.scale[0][j];
            for (unsigned row=0;row<3;++row) matrix[4*row+j]=scale*matrix[4*row+j];
            matrix[4*j+3]=(track.channels&detail::translation) ?
                lerp(r.translation[0][j],r.translation[1][j]) : r.translation[0][j];
        }
    }
    visible=track.visible;
}
}
