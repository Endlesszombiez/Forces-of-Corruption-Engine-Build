#pragma once

#include <chrono>
#include <cstdio>

namespace engine::simulation {
// Intrusive, owner-thread instrumentation. Durations are inclusive, never
// add a nested service to its caller. No allocation or logging in a span.
class Work_Profile {
public:
    using Clock=std::chrono::steady_clock;
    enum Kind : unsigned {
        Perception, Goals, Planning, Execution, Learning, Templates,
        Generate, Select, Paths, Store, Scripts, Opens, Reads, Sources, Candidates, Evaluate, Lookup, Count
    };
private:
    inline static thread_local Work_Profile* active=nullptr;
    Work_Profile* previous=active;
    unsigned tick;
    struct Total { long long ns=0; unsigned calls=0; };
    Total totals[Count]{};
public:
    explicit Work_Profile(bool enabled,unsigned frame) noexcept : tick(frame) {
        active=enabled ? this : nullptr;
    }
    Work_Profile(const Work_Profile&)=delete;
    static void Add(unsigned kind,Clock::duration elapsed) noexcept {
        if (!active || kind>=Count) return;
        auto& total=active->totals[kind];
        total.ns+=std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count();
        ++total.calls;
    }
    static void Hit(Kind kind) noexcept {
        if (active) ++active->totals[kind].calls;
    }
    class Span {
        Kind kind;
        Clock::time_point start;
    public:
        explicit Span(Kind id) noexcept : kind(id),start(active ? Clock::now() : Clock::time_point{}) {}
        Span(const Span&)=delete;
        ~Span() { if (active) Add(kind,Clock::now()-start); }
    };
    ~Work_Profile() {
        if (active!=this) { active=previous; return; }
        active=previous;
        constexpr const char* names[]={"perception","goals","planning","execution","learning","templates",
            "generate","select","paths","store","scripts","opens","reads","sources","candidates","evaluate","lookup"};
        static_assert(sizeof names/sizeof *names==Count);
        char line[1024];
        int pos=std::snprintf(line,sizeof line,"Fork work sync=%u",tick);
        for (unsigned i=0;i<Count;++i) {
            const int n=std::snprintf(line+pos,sizeof line-pos," %s=%lld %s_calls=%u",
                                      names[i],totals[i].ns,names[i],totals[i].calls);
            if (n<0 || n>=sizeof line-pos) return;
            pos+=n;
        }
        std::fprintf(stderr,"%s\n",line);
    }
};
}
