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
        Generate, Select, Paths, Store, Scripts, Opens, Reads, Sources, Candidates, Evaluate, Lookup, Reused, Literal, Indexed, Projectile, Registry, Collision, Formations,
        Hardpoints, Searches, Animations, Attachments, Transforms, Reaches,
        Spatial, ReachTest, CandidatesSeen, CleanChain, DirtyChain, InverseHits, InverseMisses,
        LuaSpawn, SpawnCreate, Construct, InitModel, InitBehaviors, InitScript,
        SpawnAssets, SpawnPlace, SpawnTeam, SpawnPublish, SpawnNeighbors, PlaceAttempts, PlaceBounds,
        PoseSources, PoseTargets, PlaceRays, PlaceVerified, PlaceFallback,
        PlaceQuerySample, PlaceBoundsSample, PlaceTestSample,
        PlaceShort, PlaceDense, PlaceInvalid, PlaceTail,
        AssetModel, AssetAnims, AssetOpen, AssetRead, AssetClone,
        AssetMaterial, AssetShader, AssetTexture, AssetMesh, AssetUpload, Count
    };
private:
    inline static thread_local Work_Profile* active=nullptr;
    Work_Profile* previous=active;
    unsigned tick;
    unsigned long long placements=14695981039346656037ull;
    unsigned long long decisions=14695981039346656037ull;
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
    // Child lookups are timed separately. Only copied XML token numbers
    // survive a call. Never keep a pointer to a perception program or state.
    class Token {
        struct Entry { int id; unsigned calls; long long ns; };
        static inline thread_local Entry table[64]{};
        static inline thread_local unsigned count=0;
        static inline thread_local Token* top=nullptr;
        Token* parent=nullptr;
        int id;
        Clock::time_point start;
        Clock::duration children{};
    public:
        explicit Token(int value) noexcept : id(value) {
            if (!active) return;
            parent=top;
            top=this;
            start=Clock::now();
        }
        Token(const Token&)=delete;
        ~Token() {
            if (!active) return;
            const auto elapsed=Clock::now()-start;
            top=parent;
            if (parent) parent->children+=elapsed;
            unsigned slot=0;
            while (slot<count && table[slot].id!=id) ++slot;
            if (slot==64) return;
            if (slot==count) table[count++]={id,0,0};
            ++table[slot].calls;
            table[slot].ns+=std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed-children).count();
        }
        static void Report(unsigned tick) noexcept {
            for (unsigned i=0;i<count;++i) {
                const auto& e=table[i];
                if (e.ns>=100000)
                    std::fprintf(stderr,"Fork perception sync=%u token=%d calls=%u ns=%lld\n",tick,e.id,e.calls,e.ns);
            }
            count=0;
        }
    };
    static bool Enabled() noexcept { return active != nullptr; }
    // Ordered digest of evidence from existing target tests. No addresses.
    static void Decision(unsigned value) noexcept {
        if (active) active->decisions=(active->decisions^value)*1099511628211ull;
    }
    static void Placement(unsigned value) noexcept {
        if (active) active->placements=(active->placements^value)*1099511628211ull;
    }
    static void Hit(Kind kind) noexcept {
        if (active) ++active->totals[kind].calls;
    }
    // Lua errors may abandon native frames. These samples keep no active
    // scope or nontrivial destructor. Count only calls that return normally.
    struct Sample {
        Clock::time_point start=active ? Clock::now() : Clock::time_point{};
        void Finish(Kind kind) const noexcept {
            if (active) Add(kind,Clock::now()-start);
        }
    };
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
        if (!previous) Token::Report(tick);
        constexpr const char* names[]={"perception","goals","planning","execution","learning","templates",
            "generate","select","paths","store","scripts","opens","reads","sources","candidates","evaluate","lookup","reused","literal","indexed","projectile","registry","collision","formations",
            "hardpoints","searches","animations","attachments","transforms","reaches",
            "spatial","reachtest","candidates_seen","clean_chain","dirty_chain","inverse_hits","inverse_misses",
            "lua_spawn","spawn_create","construct","init_model","init_behaviors","init_script",
            "spawn_assets","spawn_place","spawn_team","spawn_publish","spawn_neighbors","place_attempts","place_bounds",
            "pose_sources","pose_targets","place_rays","place_verified","place_fallback",
            "place_query_sample","place_bounds_sample","place_test_sample",
            "place_short","place_dense","place_invalid","place_tail",
            "asset_model","asset_anims","asset_open","asset_read","asset_clone",
            "asset_material","asset_shader","asset_texture","asset_mesh","asset_upload"};
        static_assert(sizeof names/sizeof *names==Count);
        char line[8192];
        int pos=std::snprintf(line,sizeof line,"Fork work sync=%u",tick);
        for (unsigned i=0;i<Count;++i) {
            const int n=std::snprintf(line+pos,sizeof line-pos," %s=%lld %s_calls=%u",
                                      names[i],totals[i].ns,names[i],totals[i].calls);
            if (n<0 || n>=sizeof line-pos) return;
            pos+=n;
        }
        std::fprintf(stderr,"%s aim_digest=%llu place_digest=%llu\n",line,decisions,placements);
    }
};
}
