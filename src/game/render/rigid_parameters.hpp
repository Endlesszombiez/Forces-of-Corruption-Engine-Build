#pragma once
#include "effect_bindings.hpp"
#include <cstring>

namespace engine::graphics::materials {
// ACT only, scoped to one uninterrupted sorted pass. No effect handle,
// callback or recipe ever becomes part of a frame command.
struct Numeric_Run {
    struct Parameter {
        const void* table;
        void* handle;
        Engine_Parameter_Kind kind;
        unsigned bytes;
    };
    Parameter bindings[32];
    unsigned count=0;
    void* lights[6];
    unsigned widths[6];
    void* effect=nullptr;
    void* technique=nullptr;
    unsigned generation=0,controls=0;
    bool rejected=false;
    const char* reason=nullptr;
    struct Stats {
        unsigned draws=0,original=0,issued=0,retained=0,unchanged=0,failed=0;
        unsigned material=0,layout=0,external=0,stale=0;
    };
    Stats* stats=nullptr;
    bool interior=false,changed=true,reused=false;
    unsigned width=0,low=0;
    bool Prepare(void* owner);
    HRESULT Apply(void* owner,void* context,void* task);

    // Verify the current parameter at the point of use. This also catches
    // earlier writes through an alias. D3DX only stores xyz for a float3.
    template<class Read>
    bool Keep(const void* value,unsigned available,Read read) noexcept {
        alignas(16) unsigned char current[64];
        if (width && width<=available && width<=sizeof current &&
            read(current,width)==S_OK && !std::memcmp(current,value,width)) {
            reused=true;
            ++stats->retained;
            return true;
        }
        changed=true;
        ++stats->issued;
        return false;
    }
};
}
