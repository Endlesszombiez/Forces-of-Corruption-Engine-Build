// Standalone x64 regression. Build with /std:c++20 /EHsc /O2 /MT /Isrc.
#include "game/render/placement_rays.hpp"
#include "game/render/placement_region.hpp"
#include "game/render/box_query.hpp"
#include "game/render/box_batch.hpp"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <random>
#include <source_location>

namespace engine::graphics {
Cull_Query_Statistics& Cull_Statistics() noexcept {
    static Cull_Query_Statistics counters{33, 2, 3, 4, 5, 6, 7};
    return counters;
}

// Same scalar classifier as cull_tree.cpp, without linking the registry.
std::uint32_t Classify_Cull_Box(const void* a, const void* b) {
    auto* x = static_cast<const float*>(a);
    auto* y = static_cast<const float*>(b);
    float distance[3];
    for (unsigned i = 0; i < 3; ++i) distance[i] = std::fabs(y[i] - x[i]);
    for (unsigned i = 0; i < 3; ++i) if (distance[i] > x[i+3] + y[i+3]) return 1;
    for (unsigned i = 0; i < 3; ++i) if (!(x[i+3] - y[i+3] > distance[i])) return 8;
    return 2;
}
}

namespace {
using namespace engine::graphics;
using Entry = Cull_Query_Entry;
using Boxes = float[8][17][6];
unsigned checked;

void require(bool ok, std::source_location at = std::source_location::current()) {
    if (!ok) {
        std::fprintf(stderr, "Placement rays failed at line %u after %u lanes\n", at.line(), checked);
        std::exit(1);
    }
}

struct Tree {
    Entry entries[34]{};
    Entry* pointers[34]{};
    Cull_Query_Node nodes[7]{};
    Cull_Query_Owner owner{nullptr, entries + 32, nodes};

    Tree() {
        for (unsigned i = 0; i < 34; ++i) {
            pointers[i] = entries + i;
            if (i) entries[i].Query_Next = entries + i - 1;
        }
        for (unsigned i = 0; i < 7; ++i) {
            auto& node = nodes[i];
            auto** begin = pointers + 4*i;
            node.Entries = {begin, begin + 4, begin + 4};
            if (i) node.Parent = nodes + (i-1)/2;
            if (i < 3) {
                node.Left = nodes + 2*i + 1;
                node.Right = node.Left + 1;
            }
        }
    }
};

// Compare every native link, including stale links outside the current result.
struct State {
    Entry* head;
    std::array<Entry*, 34> links;
    Cull_Query_Statistics stats;

    explicit State(const Tree& t) : head(t.owner.Results), stats(Cull_Statistics()) {
        for (unsigned i = 0; i < links.size(); ++i) links[i] = t.entries[i].Query_Next;
    }
    void restore(Tree& t) const {
        t.owner.Results = head;
        Cull_Statistics() = stats;
        for (unsigned i = 0; i < links.size(); ++i) t.entries[i].Query_Next = links[i];
    }
    void check(const Tree& t, std::source_location at = std::source_location::current()) const {
        State current(t);
        require(head == current.head && links == current.links, at);
        require(!std::memcmp(&stats, &current.stats, sizeof stats), at);
    }
};

void prepare(Placement_Rays& batch, Tree& t, const Boxes& boxes, unsigned angles = 17) {
    State before(t);
    require(batch.Prepare(t.owner, boxes, nullptr, angles));
    require(batch.Pending() && !batch.Overflowed());
    before.check(t);
}

void reject(Placement_Rays& batch, Tree& t, const float* box) {
    State before(t);
    require(!batch.Publish(t.owner, box));
    require(!batch.Pending() && !batch.Overflowed());
    before.check(t);
}

void publish(Placement_Rays& batch, Tree& t, const float* box) {
    State before(t);
    Build_Cull_Box_Chain(t.owner, box);
    State expected(t);
    before.restore(t);
    require(batch.Pending());
    require(batch.Publish(t.owner, box) && !batch.Overflowed());
    expected.check(t);
    require(batch.Verify(t.owner, box));
    expected.check(t);
    ++checked;
}

void compare(Tree& t, const Boxes& boxes, unsigned angles = 17) {
    Placement_Rays batch;
    prepare(batch, t, boxes, angles);
    for (const auto& ring : boxes)
        for (unsigned a = 0; a < angles; ++a) publish(batch, t, ring[a]);
    require(!batch.Pending());
    reject(batch, t, boxes[0][0]);
}

void edges() {
    Tree t;
    Boxes boxes{};
    // A strict containment of the root inherits all children, even a loose
    // child wholly outside the query. Equality needs a fresh child test.
    t.nodes[1].Bounds[0] = 100;
    t.entries[4].Bounds[0] = 100;
    t.entries[1].Bounds[0] = 2;
    t.entries[1].Bounds[3] = 1;
    t.entries[2].Bounds[0] = std::numeric_limits<float>::quiet_NaN();
    t.entries[3].Bounds[1] = 100;
    for (auto& ring : boxes) {
        ring[0][3] = ring[0][4] = ring[0][5] = 1;
        ring[1][3] = 1;  // Touch entry 1 exactly.
        ring[2][3] = 1.f - std::numeric_limits<float>::epsilon();
        ring[3][0] = std::numeric_limits<float>::quiet_NaN();
        ring[4][0] = std::numeric_limits<float>::infinity();
        ring[5][4] = std::numeric_limits<float>::quiet_NaN();
        ring[6][0] = 10; // Empty after a nonempty lane.
        std::memcpy(ring[16], ring[0], sizeof ring[0]);
    }
    compare(t, boxes);
    t.nodes[0] = {};
    compare(t, boxes);
}

void guards() {
    Tree t;
    Placement_Rays batch;
    Boxes boxes{};
    auto* box = boxes[0][0];
    reject(batch, t, box);
    prepare(batch, t, boxes);
    publish(batch, t, box);
    // Verification must catch missing and extra links without rewriting results.
    auto& middle = t.entries[12].Query_Next;
    auto* saved = middle;
    middle = nullptr;
    State truncated(t);
    require(!batch.Verify(t.owner, box));
    truncated.check(t);
    middle = saved;
    t.entries[0].Query_Next = t.entries + 32;
    t.entries[32].Query_Next = nullptr;
    State extra(t);
    require(!batch.Verify(t.owner, box));
    extra.check(t);
    t.entries[0].Query_Next = nullptr;
    // An earlier consumer popped only the first match.
    t.owner.Results = t.owner.Results->Query_Next;
    publish(batch, t, boxes[0][1]);

    ++Cull_Mutation;
    reject(batch, t, boxes[0][2]);
    prepare(batch, t, boxes);
    t.owner.Root = t.nodes + 1;
    reject(batch, t, box);
    t.owner.Root = t.nodes;
    prepare(batch, t, boxes);
    auto other = t.owner;
    State same(t);
    require(!batch.Publish(other, box) && other.Results == t.owner.Results);
    same.check(t);
    require(!batch.Pending() && !batch.Overflowed());

    for (unsigned width : {0u, 15u, 18u}) {
        prepare(batch, t, boxes);
        State before(t);
        require(!batch.Prepare(t.owner, boxes, nullptr, width));
        require(!batch.Pending() && !batch.Overflowed());
        before.check(t);
        reject(batch, t, box);
    }

    prepare(batch, t, boxes);
    box[5] = -0.f; // Same value, different last byte in the input buffer.
    reject(batch, t, box);
    box[5] = 0.f;
    prepare(batch, t, boxes);
    const auto csr = _mm_getcsr();
    _mm_setcsr(csr ^ _MM_ROUND_DOWN);
    reject(batch, t, box);
    _mm_setcsr(csr);

    // Replace a partially consumed batch with a different search.
    prepare(batch, t, boxes);
    for (auto& lane : boxes[0]) publish(batch, t, lane);
    box[0] = 999;
    prepare(batch, t, boxes);
    publish(batch, t, box);
}

void capacity() {
    Tree t;
    Boxes boxes{};
    auto& root = t.nodes[0];
    root.Left = root.Right = nullptr;
    root.Entries = {t.pointers, t.pointers + 32, t.pointers + 33};
    compare(t, boxes);

    // Two distant, loose children add hits 33 and 34 under containment.
    // The overflow in the left child must stay masked in its sibling.
    root.Left = &t.nodes[1];
    root.Right = &t.nodes[2];
    for (unsigned i = 1; i <= 2; ++i) {
        auto& child = t.nodes[i];
        child.Left = child.Right = nullptr;
        child.Bounds[0] = 5;
        auto** begin = t.pointers + 31 + i;
        child.Entries = {begin, begin + 1, begin + 1};
    }
    Placement_Rays batch;
    for (unsigned width : {16u, 17u}) {
        Boxes search{};
        for (unsigned r = 0; r < 8; ++r) {
            for (unsigned a = 0; a < 17; ++a) {
                auto& b = search[r][a];
                if (a == 16 || a == 3 || (r % 2 == 0 && a == 0) ||
                    ((r == 2 || r == 7) && a == width - 1))
                    b[3] = b[4] = b[5] = 1;
            }
        }
        prepare(batch, t, search, width);
        for (const auto& ring : search) {
            for (unsigned a = 0; a < width; ++a) {
                const auto& b = ring[a];
                if (!b[3]) {
                    publish(batch, t, b);
                    continue;
                }
                State before(t);
                require(batch.Pending() && !batch.Publish(t.owner, b));
                require(batch.Overflowed());
                before.check(t);
                Build_Cull_Box_Chain(t.owner, b);
                require(t.owner.Results == t.entries + 33);
            }
        }
        require(!batch.Pending() && batch.Overflowed());
        reject(batch, t, search[0][0]);

        // A failed identity check takes precedence over overflow, and a
        // mutation during scalar fallback invalidates the rest of the batch.
        prepare(batch, t, search, width);
        reject(batch, t, search[0][1]);
        prepare(batch, t, search, width);
        require(!batch.Publish(t.owner, search[0][0]) && batch.Overflowed());
        ++Cull_Mutation;
        reject(batch, t, search[0][1]);
        prepare(batch, t, search, width);
        ++Cull_Mutation;
        reject(batch, t, search[0][0]);
    }
}

void region_guards() {
    Tree t;
    Placement_Region region;
    Placement_Rays batch;
    Boxes boxes{};
    const float origin[3]{};
    for (auto& node:t.nodes) for (unsigned i=3;i<6;++i) node.Bounds[i]=500;
    t.nodes[1].Bounds[0]=600;
    t.entries[2].Bounds[0]=60;
    const auto* root=region.Select_Rays(t.owner,boxes,origin,1.f);
    require(root!=t.owner.Root && !root->Left);
    require(batch.Prepare(t.owner,boxes,root));
    for (const auto& ring:boxes) for (const auto& box:ring) publish(batch,t,box);
    // A change to the last extent alone must invalidate the filtered view.
    boxes[7][16][3]=60;
    for (unsigned width : {0u, 15u, 18u})
        require(region.Select_Rays(t.owner,boxes,origin,1.f,width)==t.owner.Root);
    require(region.Select_Rays(t.owner,boxes,origin,1.f,16)==root);
    require(batch.Prepare(t.owner,boxes,root,16));
    for (const auto& ring:boxes) for (unsigned a=0;a<16;++a) publish(batch,t,ring[a]);
    require(!batch.Pending());
    root=region.Select_Rays(t.owner,boxes,origin,1.f);
    require(root==t.owner.Root);
    require(batch.Prepare(t.owner,boxes,root));
    for (const auto& ring:boxes) for (const auto& box:ring) publish(batch,t,box);
    Placement_Region moved;
    boxes[7][16][3]=0;
    require(moved.Select_Rays(t.owner,boxes,origin,1.f)!=t.owner.Root);
    ++Cull_Mutation;
    require(moved.Select_Rays(t.owner,boxes,origin,1.f)==t.owner.Root);
    Placement_Region replaced;
    require(replaced.Select_Rays(t.owner,boxes,origin,1.f,16)!=t.owner.Root);
    t.owner.Root = t.nodes + 2;
    require(replaced.Select_Rays(t.owner,boxes,origin,1.f,16)==t.owner.Root);
}

void randomized() {
    std::mt19937 rng(281764);
    auto fill = [&](float* b, unsigned size) {
        for (unsigned i = 0; i < 3; ++i) {
            b[i] = (int(rng() % 257) - 128) * .25f;
            b[i+3] = float(rng() % size) * .25f;
        }
    };
    Tree t;
    Boxes boxes;
    for (unsigned trial = 0; trial < 512; ++trial) {
        for (auto& node : t.nodes) fill(node.Bounds, 160);
        for (auto& entry : t.entries) fill(entry.Bounds, 64);
        for (unsigned i = 3; i < 6; ++i) t.nodes[0].Bounds[i] = 64;
        for (unsigned i = 0; i < 8; ++i) {
            for (unsigned j = 0; j < 17; ++j) {
                auto& b = boxes[i][j];
                fill(b, 192);
                if (trial % 2) {
                    const float angle = float(j) * .39269908f;
                    b[0] = (i + 1.f) * 4 * std::cos(angle);
                    b[1] = (i + 1.f) * 4 * std::sin(angle);
                    b[2] = 0;
                    b[3] = b[4] = b[5] = 6;
                }
            }
        }
        compare(t, boxes);
        compare(t, boxes, 16);
    }
}
}

int main() {
    edges();
    guards();
    capacity();
    region_guards();
    randomized();
    std::printf("Placement rays matched %u scalar queries\n", checked);
}
