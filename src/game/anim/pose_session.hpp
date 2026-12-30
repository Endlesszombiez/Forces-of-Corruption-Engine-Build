#pragma once
#include "pose_product.hpp"
#include <atomic>
#include <bit>
#include <cstdio>
#include <memory>
#include <stdexcept>

namespace engine::animation {
// Native clips own immutable local tracks between load and destruction.
// The simulation owner reuses only the sampled local matrix block. Visibility,
// overrides, parent products, world pose and attachment callbacks stay per unit.
class Pose_Session {
    struct Key {
        std::uintptr_t clip;
        std::uint64_t generation;
        unsigned time,tracks,controls;
        bool operator==(const Key&) const = default;
    };
    struct Entry {
        Key key{};
        float data[128*12];
    };
    static inline std::atomic<std::uint64_t> generation{1};
    static inline std::atomic<std::uintptr_t> tables[2]{};
    static inline thread_local Pose_Session* active=nullptr;
    Pose_Session* previous=active;
    std::unique_ptr<Entry[]> bank;
    unsigned frame=0, products=0, checked=0, fallback=0, leases=0, stored=0, hits=0, reused=0;
    bool verify=false;
    void Report() noexcept {
        if (products || leases || hits || stored || fallback)
            std::fprintf(stderr,"Fork pose sync=%u products=%u checked=%u fallback=%u leases=%u stored=%u hits=%u reused=%u\n",
                         frame,products,checked,fallback,leases,stored,hits,reused);
    }
public:
    Pose_Session(bool enabled,bool check) noexcept : verify(check) {
        if (enabled) bank.reset(new(std::nothrow) Entry[64]);
        active=bank ? this : nullptr;
    }
    Pose_Session(const Pose_Session&)=delete;
    ~Pose_Session() { Report(); active=previous; }
    void Tick(unsigned sync) noexcept {
        if (!bank) return;
        Report();
        frame=sync;
        products=checked=fallback=leases=stored=hits=reused=0;
        for (unsigned i=0;i<64;++i) bank[i].key={};
    }
    static void Native(const void* clip,bool quantized) noexcept {
        // Record the table installed by each concrete constructor, never
        // assume an unknown or derived implementation has pure sampling.
        std::uintptr_t table;
        std::memcpy(&table,clip,sizeof table);
        tables[quantized].store(table,std::memory_order_relaxed);
    }
    static void Invalidate() noexcept { generation.fetch_add(1,std::memory_order_release); }
    static Pose_Session* Current() noexcept { return active; }
    static std::uint64_t Generation() noexcept { return generation.load(std::memory_order_acquire); }
    static bool Native_Format(const void* clip,bool& quantized) noexcept {
        if (!active || !clip) return false;
        std::uintptr_t table;
        std::memcpy(&table,clip,sizeof table);
        quantized=table==tables[1].load(std::memory_order_relaxed);
        return table && (quantized || table==tables[0].load(std::memory_order_relaxed));
    }
    static bool Known(const void* clip) noexcept {
        bool quantized;
        return Native_Format(clip,quantized);
    }
    template<class Matrix,class Scalar>
    static void Compose(const Matrix& parent,const Matrix& local,Matrix& result,Scalar scalar) {
        auto* state=active;
        if (!state) { scalar(result); return; }
        if (!Packed_Product(parent,local,result)) {
            ++state->fallback;
            scalar(result);
            return;
        }
        ++state->products;
        if (state->verify) {
            Matrix reference;
            scalar(reference);
            if (std::memcmp(&result,&reference,sizeof reference))
                throw std::runtime_error("Pose matrix mismatch");
            ++state->checked;
        }
    }
    template<class Sample>
    void Sample_Local(void* clip,float time,unsigned tracks,void* output,Sample sample) {
        ++leases;
        if (!tracks || tracks>128) { sample(); return; }
        const Key key{reinterpret_cast<std::uintptr_t>(clip),generation.load(std::memory_order_acquire),
                      std::bit_cast<unsigned>(time),tracks,_mm_getcsr() & ~63u};
        const auto mix=(key.clip>>4)^(key.clip>>14)^key.time^(key.time>>16);
        auto& entry=bank[mix&63u];
        const auto bytes=tracks*12*sizeof(float);
        if (entry.key==key) {
            if (verify) {
                sample();
                if (std::memcmp(output,entry.data,bytes)) throw std::runtime_error("Clip sample mismatch");
            } else std::memcpy(output,entry.data,bytes);
            ++hits;
            reused+=tracks;
        } else {
            sample();
            if (generation.load(std::memory_order_acquire)!=key.generation) return;
            std::memcpy(entry.data,output,bytes);
            entry.key=key;
            ++stored;
        }
    }
};
}
