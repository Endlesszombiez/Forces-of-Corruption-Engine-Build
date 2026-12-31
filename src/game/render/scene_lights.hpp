#pragma once
#include "irradiance.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace engine::graphics::scene_lights {
// Hold only numeric values. The native light object, including its header
// and reference count, never enters a simulation or graphics packet.
struct Values {
    static constexpr auto start=offsetof(Light_Context,Ambient);
    static constexpr auto bytes=sizeof(Light_Context)-start;
    static_assert(start==16 && bytes==240);
    Light_Context light{};
    float matrices[48]{};
    unsigned controls=0,exceptions=0;
    bool Capture(const void* live) noexcept {
        if (!live) return false;
        const auto before=_mm_getcsr();
        controls=before&~_MM_EXCEPT_MASK;
        if ((controls&_MM_MASK_MASK)!=_MM_MASK_MASK) return false;
        std::memcpy(reinterpret_cast<std::byte*>(&light)+start,
                    static_cast<const std::byte*>(live)+start,bytes);
        _mm_setcsr(controls);
        Store_Matrices(light.Coefficients,matrices);
        exceptions=_mm_getcsr()&_MM_EXCEPT_MASK;
        _mm_setcsr(before);
        return true;
    }
    bool Matches(const void* live) const noexcept {
        return live && controls==(_mm_getcsr()&~_MM_EXCEPT_MASK) &&
            !std::memcmp(reinterpret_cast<const std::byte*>(&light)+start,
                         static_cast<const std::byte*>(live)+start,bytes);
    }
    bool Apply(const float* source,void* output) const noexcept {
        if (controls!=(_mm_getcsr()&~_MM_EXCEPT_MASK) ||
            std::memcmp(source,light.Coefficients,sizeof light.Coefficients)) return false;
        std::memcpy(output,matrices,sizeof matrices);
        if (exceptions) _mm_setcsr(_mm_getcsr()|exceptions);
        return true;
    }
};
struct Layer {
    std::uintptr_t scene=0;
    std::uint64_t revision=0;
    unsigned birth=0;
    Values values;
    void Capture(const void* layer,unsigned generation,std::uint64_t membership,const void* light) noexcept {
        scene=layer && values.Capture(light) ? reinterpret_cast<std::uintptr_t>(layer) : 0;
        birth=generation;
        revision=membership;
    }
    // A completed, ordered removal of native particle groups may bridge
    // one adjacent view. It grants no authority over cull or task lists.
    // Bind must still verify the entire current light and FP environment.
    template<class Publication,class Tape>
    bool After_Drain(const void* layer,unsigned created,std::uint64_t membership,
                     std::uint64_t epoch,unsigned tick,const Publication& paid,const Tape& tape) const noexcept {
        return membership>revision && Matches(layer,created,paid.membership) &&
               paid.Owns(layer,epoch,tick,created) && paid.Matches_Drain(tape,membership);
    }
    bool Matches(const void* layer,unsigned generation,std::uint64_t membership) const noexcept {
        return scene && scene==reinterpret_cast<std::uintptr_t>(layer) &&
               birth==generation && revision==membership;
    }
};

// Copy the verified values before any more native callbacks. A nested
// scene masks this scope even when it has no eligible tick publication.
struct Scope;
inline thread_local Scope* active=nullptr;
struct Scope {
    Scope* previous=active;
    Values data;
    unsigned hits=0,changed=0,oriented=0,direction_misses=0;
    Scope() noexcept { active=nullptr; }
    ~Scope() { active=previous; }
    Scope(const Scope&)=delete;
    bool Bind(const Layer& layer,const void* light) noexcept {
        active=nullptr;
        if (!layer.scene || !layer.values.Matches(light)) return false;
        data=layer.values;
        active=this;
        return true;
    }
    bool Resolve(const float* coefficients,float* output) noexcept {
        const bool ok=data.Apply(coefficients,output);
        ok ? ++hits : ++changed;
        return ok;
    }
    bool Direction(const void* staged,float* out) noexcept {
        if (std::memcmp(staged,data.light.Directions,12)) { ++direction_misses; return false; }
        std::memcpy(out,data.light.Directions,12);
        ++oriented;
        return true;
    }
};
}
