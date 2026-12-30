#pragma once
#include <d3d9.h>
#include <cstdint>
#include <cstring>

namespace engine::graphics::frames {
// Physical VS float4 registers after pose synthesis, valid only within one
// uninterrupted sequence of admitted mesh draws. The ACT cache is separate.
// Never compare or copy a lane which has not been written successfully.
class Vertex_Registers {
    static constexpr unsigned limit=255;
    alignas(16) float rows[limit][4];
    std::uint8_t known[limit]{};
    const void* bound=nullptr;

    bool Equal(unsigned reg,const float* value) const noexcept {
        return known[reg] && !std::memcmp(rows[reg],value,16);
    }
public:
    struct Stats {
        unsigned requested=0,submitted=0,skipped=0,trimmed=0;
        unsigned registers=0,written=0;
    };

    void Reset() noexcept {
        if (bound) std::memset(known,0,sizeof known);
        bound=nullptr;
    }

    template<class Device>
    HRESULT Upload(Device* device,unsigned first,const float* data,unsigned count,Stats& stats) noexcept {
        // Preserve native validation, including the direct c255 path.
        if (!data || !count || first>=limit || count>limit-first) {
            Reset();
            return device->SetVertexShaderConstantF(first,data,count);
        }
        if (bound!=device) {
            Reset();
            bound=device;
        }
        ++stats.requested;
        stats.registers+=count;
        unsigned begin=0,end=count;
        while (begin<end && Equal(first+begin,data+4*begin)) ++begin;
        if (begin==end) {
            ++stats.skipped;
            return S_OK;
        }
        // A clean interior island stays inside the single device call.
        while (end>begin+1 && Equal(first+end-1,data+4*(end-1))) --end;
        const auto size=end-begin;
        ++stats.submitted;
        stats.trimmed+=size!=count;
        stats.written+=size;
        const auto hr=device->SetVertexShaderConstantF(first+begin,data+4*begin,size);
        // A nested execution can invalidate the file inside the call.
        if (hr==S_OK && bound==device) {
            std::memcpy(rows+first+begin,data+4*begin,16*size);
            std::memset(known+first+begin,1,size);
        } else Reset();
        return hr;
    }
};
}
