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
        // Tasks can be unlinked, replaced or moved during an earlier pass.
        // Equal key sequences imply the same permutation of CURRENT ordinals.
        // Never write to live scratch until every key has been checked.
        template<class Entry>
        bool Resolve(Entry** live, std::size_t size, void** sorted) const noexcept {
            if (!valid || size != count) return false;
            for (unsigned i=0; i<count; ++i) {
                if (std::bit_cast<unsigned>(keys[i].Key) !=
                    std::bit_cast<unsigned>(live[i]->Distance)) return false;
            }
            for (unsigned i=0; i<count; ++i) sorted[i] = live[order[i]-keys.get()];
            return true;
        }
    } batches[2];
    Clock::time_point start, finish;
    void Prepare() noexcept {
        start = Clock::now();
        for (auto& batch : batches) batch.Prepare(view);
        finish = Clock::now();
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
    bool verify = false;
public:
    void Start(void* context, unsigned passes) noexcept;
    template<class Entry>
    bool Apply(unsigned pass, Entry** live, std::size_t count) noexcept {
        if (!(captured & (1u<<pass))) return false;
        const auto now = Depth_Packet::Clock::now();
        const auto* packet = work.Poll();
        const bool match = packet && packet->batches[pass == 11].Resolve(live, count, sorted.get());
        const auto resolved = Depth_Packet::Clock::now();
        auto reference = resolved;
        bool equal = true;
        if (match) {
            if (verify) {
                Sort_Descending_Objects(live, live+count, count);
                reference = Depth_Packet::Clock::now();
                equal = std::memcmp(live, sorted.get(), count*sizeof(void*)) == 0;
            }
            if (equal) std::memcpy(live, sorted.get(), count*sizeof(void*));
        }
        Report(packet, now, pass, count, match, equal, resolved-now, reference-resolved);
        // On a verification mismatch the reference result is already in place.
        return match;
    }
private:
    void Report(const Depth_Packet*, Depth_Packet::Clock::time_point, unsigned,
                std::size_t, bool, bool, Depth_Packet::Clock::duration,
                Depth_Packet::Clock::duration) const noexcept;
};
}
