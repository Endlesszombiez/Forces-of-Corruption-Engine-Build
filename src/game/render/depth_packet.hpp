#pragma once
#include "float_partition.hpp"
#include "task_sort.hpp"
#include "game/threading/snapshot_work.hpp"
#include <bit>
#include <chrono>
#include <cmath>
#include <cstring>
#include <memory>

namespace engine::graphics {
// No render tasks, resource handles, world objects or camera pointers cross
// the boundary. Order references only this packet's own key storage.
struct Depth_Packet {
    using Clock = std::chrono::steady_clock;
    struct View {
        float x, y, z;
        bool projected;
        float plane[4];
        bool Matches(const View& other) const noexcept {
            // Ignore struct padding and preserve signed zero in all operands.
            return projected == other.projected &&
                std::bit_cast<unsigned>(x) == std::bit_cast<unsigned>(other.x) &&
                std::bit_cast<unsigned>(y) == std::bit_cast<unsigned>(other.y) &&
                std::bit_cast<unsigned>(z) == std::bit_cast<unsigned>(other.z) &&
                (!projected || std::memcmp(plane,other.plane,sizeof plane)==0);
        }
        float Distance(const float* p) const noexcept {
            if (projected) return -((p[1]*plane[1]+plane[0]*p[0])+(p[2]*plane[2]+plane[3]));
            const float dx=p[0]-x, dy=p[1]-y, dz=p[2]-z;
            return (dy*dy+dx*dx)+dz*dz;
        }
    } view;
    struct Batch {
        using Key = sorting_detail::Partition_Object_LI;
        struct Point { float xyz[3]; };
        std::unique_ptr<Point[]> points;
        std::unique_ptr<Key[]> keys;
        std::unique_ptr<Key*[]> order;
        unsigned count = 0, capacity = 0;
        bool valid = false;

        // Cap speculative storage only. Larger mod scenes use the original sort.
        bool Allocate(unsigned n) noexcept {
            count = 0;
            valid = false;
            if (!n || n > 65536) return false;
            if (n > capacity) {
                const unsigned size = std::bit_ceil(n);
                capacity = 0;
                points.reset(new(std::nothrow) Point[size]);
                keys.reset(new(std::nothrow) Key[size]);
                order.reset(new(std::nothrow) Key*[size]);
                if (!points || !keys || !order) return false;
                capacity = size;
            }
            count = n;
            return true;
        }
        void Prepare(const View& camera) noexcept {
            if (!count) return;
            for (unsigned i=0; i<count; ++i) {
                const float value = camera.Distance(points[i].xyz);
                if (!std::isfinite(value)) return;
                keys[i].Key = value;
                order[i] = &keys[i];
            }
            // Reuse the recovered sorter, including its exact equal-key ordering.
            Sort_Descending_Objects(order.get(), order.get()+count, count);
            valid = true;
        }
    } batches[2];
    Clock::time_point start, finish;
    unsigned controls = 0;
    void Prepare() noexcept {
        start = Clock::now();
        controls = _mm_getcsr() & ~_MM_EXCEPT_MASK;
        for (auto& batch : batches) batch.Prepare(view);
        finish = Clock::now();
    }

    // Only current task ordinals matter. A fill may have moved, unlinked
    // or replaced any task since capture. Validate the entire input before
    // touching output, even if a different point has the same distance.
    template<class Entry>
    bool Resolve(unsigned index, const View& current, Entry** live, std::size_t size,
                 void** sorted, bool verify) const noexcept {
        const auto& batch=batches[index];
        if (!batch.valid || size!=batch.count || !view.Matches(current) ||
            controls!=(_mm_getcsr() & ~_MM_EXCEPT_MASK)) return false;
        for (unsigned i=0;i<batch.count;++i) {
            if (!live[i] || !live[i]->Position ||
                std::memcmp(batch.points[i].xyz,live[i]->Position,3*sizeof(float))) return false;
        }
        for (unsigned i=0;i<batch.count;++i)
            sorted[i]=live[batch.order[i]-batch.keys.get()];
        if (!verify) {
            for (unsigned i=0;i<batch.count;++i) live[i]->Distance=batch.keys[i].Key;
            std::memcpy(live,sorted,size*sizeof(void*));
        }
        return true;
    }
};

using Depth_Queue = jobs::Snapshot_Queue<Depth_Packet, 2>;
inline Depth_Queue& Depth_Jobs() noexcept {
    static Depth_Queue queue;
    return queue;
}

class Scene_Depth_Work {
    Depth_Queue::Lease work;
    std::unique_ptr<void*[]> sorted; // Owner only. Borrowed pointers never reach the worker.
    Depth_Packet::Clock::time_point begin, submitted;
    unsigned captured = 0;
    bool verify = false, report = false;
public:
    void Start(void* context, unsigned passes) noexcept;
    bool Captured(unsigned pass) const noexcept { return (captured & (1u<<pass))!=0; }
    template<class Entry,class Distance>
    bool Apply(unsigned pass, const Depth_Packet::View& view, Entry** live, std::size_t count,
               Distance distance) noexcept {
        if (!Captured(pass)) return false;
        const auto now = Depth_Packet::Clock::now();
        const auto* packet = work.Poll();
        const unsigned index = pass == 11;
        const bool match = packet && packet->Resolve(index,view,live,count,sorted.get(),verify);
        if (!report) return match;
        const auto resolved = Depth_Packet::Clock::now();
        auto reference = resolved;
        bool equal = true;
        if (match && verify) {
            // Always use the serial result in verify mode. Check every key
            // before the serial sort destroys the original ordinal mapping.
            for (std::size_t i=0;i<count;++i) {
                distance(live[i]);
                if (std::bit_cast<unsigned>(live[i]->Distance)!=
                    std::bit_cast<unsigned>(packet->batches[index].keys[i].Key)) equal=false;
            }
            Sort_Descending_Objects(live, live+count, count);
            reference = Depth_Packet::Clock::now();
            equal = equal && std::memcmp(live, sorted.get(), count*sizeof(void*)) == 0;
        }
        Report(packet, now, pass, count, match, equal, resolved-now, reference-resolved);
        return match;
    }
private:
    void Report(const Depth_Packet*, Depth_Packet::Clock::time_point, unsigned,
                std::size_t, bool, bool, Depth_Packet::Clock::duration,
                Depth_Packet::Clock::duration) const noexcept;
};
}
