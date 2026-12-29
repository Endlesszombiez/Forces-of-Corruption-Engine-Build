#pragma once
#include "game/application/development_session.hpp"
#include <cstdint>
#include <cstdio>

namespace engine::graphics::particle_stream {
enum class Mode { Original, Stream, Verify, Profile, Reference };
inline Mode Setting() {
    static const auto setting=[] {
        if (engine::development::Background()) {
            const auto value=engine::development::Environment("EAW_FORK_PARTICLE_STREAM");
            if (value=="1") return Mode::Stream;
            if (value=="verify") return Mode::Verify;
            if (value=="profile") return Mode::Profile;
            if (value=="reference") return Mode::Reference;
        }
        return Mode::Original;
    }();
    return setting;
}

// Owner-local counters. The elapsed scene update can run outside the
// simulation timer. Report at the next tick boundary, even on skipped draws.
struct Counters {
    std::uint64_t batches=0, survivors=0, retired=0, checked=0, fallback=0, capacity=0, ns=0;
};
inline thread_local Counters totals;
inline void Report(unsigned frame) {
    if (!totals.batches && !totals.fallback) return;
    std::fprintf(stderr,"Fork particle stream sync=%u batches=%llu survivors=%llu retired=%llu checked=%llu fallback=%llu capacity=%llu ns=%llu\n",
        frame,totals.batches,totals.survivors,totals.retired,totals.checked,totals.fallback,totals.capacity,totals.ns);
    totals={};
}
}
