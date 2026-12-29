#pragma once
#include <cstdio>

namespace engine::graphics {
// Only count groups processed by the elapsed-mode update. This is separate
// from submissions, which can skip invisible groups or redraw one tick.
class Effect_Census {
    static inline thread_local Effect_Census* active=nullptr;
    Effect_Census* outer=active;
    unsigned tick,groups=0,emitters=0,particles=0;
public:
    Effect_Census(bool enabled,unsigned frame) noexcept : tick(frame) {
        active=enabled ? this : nullptr;
    }
    Effect_Census(const Effect_Census&)=delete;
    template<class Elements> static void Observe(const Elements& elements) noexcept {
        if (!active) return;
        unsigned total=0;
        for (auto** p=elements.First;p!=elements.Last;++p) {
            if ((*p)->Active<=0) continue;
            ++active->emitters;
            total+=static_cast<unsigned>((*p)->Active);
        }
        active->groups+=total!=0;
        active->particles+=total;
    }
    ~Effect_Census() {
        if (active==this)
            std::fprintf(stderr,"Fork active effects sync=%u groups=%u emitters=%u particles=%u\n",
                         tick,groups,emitters,particles);
        active=outer;
    }
};
}
