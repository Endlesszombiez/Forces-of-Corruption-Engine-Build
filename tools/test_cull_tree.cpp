// Standalone x64 test. Build with REIMPL_ALLOCATION_FAULT_TESTING as
// described in GALACTIC_PERFORMANCE_PLAN.md. No game installation needed.
#include "game/render/cull_layout.hpp"
#include "game/foundation/memory.hpp"
#include <cstdio>
#include <cstring>
#include <random>
#include <source_location>
#include <stdexcept>
#include <string>
#include <vector>

// This target links the tree and allocator without a graphics device.
namespace reimpl {
static Replacement* entries;
Registrar::Registrar(Replacement& entry) noexcept {
    entry.next = entries;
    entries = &entry;
}
Replacement* replacements() noexcept { return entries; }
}

namespace engine::graphics {
Cull_Query_Statistics& Cull_Statistics() noexcept {
    static Cull_Query_Statistics counters{};
    return counters;
}
}

namespace {
using namespace engine::graphics;
using namespace foundation::testing;
using Node = Cull_Query_Node;
using Entry = Cull_Query_Entry;
struct Object {
    void** Table;
    Entry* Head;
    float Bounds[6];
    unsigned Id;
};
const float* Bounds(void* p) { return static_cast<Object*>(p)->Bounds; }
void* table[] = {nullptr, reinterpret_cast<void*>(Bounds)};
void require(bool ok, std::source_location site = std::source_location::current()) {
    if (!ok) throw std::runtime_error("Cull tree regression at line " + std::to_string(site.line()));
}

unsigned reports;
void Observe(const Node* node, const Entry* e) {
    require(e->Node == node && e->Index + 1 == node->Entries.size());
    require(node->Entries.First[e->Index] == e);
    ++reports;
}

// An identical preorder, bitwise bounds, and ordered identities imply the
// same traversal for every frustum, box and ray. Check ownership separately.
struct Snapshot {
    std::vector<Cull_Layout::Node> nodes;
    std::vector<unsigned> ids;
    int depth;
    unsigned dirty, relocations;
    float time;

    void walk(const Cull_Tree& tree, const Node* node, const Node* parent, unsigned embedded) {
        require(node && node->Parent == parent && node->Embedded == embedded);
        require(bool(node->Left) == bool(node->Right));
        Cull_Layout::Node row{unsigned(node->Left != nullptr), unsigned(node->Entries.size()), {}};
        std::memcpy(row.Bounds, node->Bounds, sizeof row.Bounds);
        nodes.push_back(row);
        for (unsigned i = 0; i < row.Size; ++i) {
            auto* e = node->Entries.First[i];
            const auto* obj = static_cast<Object*>(e->Object);
            require(e->Node == node && e->Index == i && e->System == &tree);
            require(e == obj->Head && e->Object_Next == nullptr);
            ids.push_back(obj->Id);
        }
        if (node->Left) {
            if (!embedded) require(node->Left == node + 1 && node->Right == node + 2);
            walk(tree, node->Left, node, embedded ? 0 : 1);
            walk(tree, node->Right, node, embedded ? 0 : 2);
        }
    }
    explicit Snapshot(const Cull_Tree& tree)
        : depth(tree.Depth), dirty(tree.Dirty), relocations(tree.Relocations), time(tree.Time) {
        walk(tree, tree.Root, nullptr, 0);
        require(ids.size() == tree.Count);
    }
    void compare(const Snapshot& other) const {
        require(ids == other.ids && nodes.size() == other.nodes.size());
        require(depth == other.depth && dirty == other.dirty && relocations == other.relocations);
        require(time == other.time && !std::memcmp(nodes.data(), other.nodes.data(), nodes.size()*sizeof(nodes[0])));
    }
};

void populate(Cull_Tree& tree, std::vector<Object>& objects, unsigned shape) {
    std::mt19937 rng(7183);
    for (unsigned i = 0; i < objects.size(); ++i) {
        auto& o = objects[i];
        o.Table = table;
        o.Id = i;
        for (unsigned j = 0; j < 3; ++j) {
            o.Bounds[j] = float(int(rng()%20001) - 10000) / 7.f;
            o.Bounds[3+j] = float(rng()%500) / 13.f;
            if (shape == 1) { o.Bounds[j] = 2.f; o.Bounds[3+j] = 1.f; }
            if (shape == 2) o.Bounds[j] = float((i + j) % 17);
            if (shape == 3) o.Bounds[3+j] = i%5 == 0 ? 501.f : 500.f;
            if (shape == 4) o.Bounds[3+j] = 501.f;
            if (shape == 5) o.Bounds[j] = (i&1) ? -0.f : 0.f;
        }
        Add_Cull_Object(&tree, &o);
    }
}

void compare(unsigned size, unsigned shape) {
    std::vector<Object> a(size), b(size);
    Cull_Tree serial, batch;
    auto* first = serial.Root;
    auto* second = batch.Root;
    populate(serial, a, shape);
    populate(batch, b, shape);
    // Exercise the registered splitter by enabling its diagnostic callback.
    serial.Diagnostics = 1;
    reports = 0;
    auto rebuild = [&] {
        Rebuild_Cull_Tree(&serial);
        const auto previous = reports;
        Rebuild_Cull_Tree(&batch);
        require(reports == previous && serial.Root == first && batch.Root == second);
        Snapshot(serial).compare(Snapshot(batch));
    };
    rebuild();
    if (!shape && size >= 4) require(reports != 0);
    if (size) {
        auto* saved = b[0].Head;
        batch.Results = saved;
        saved->Query_Next = b[size-1].Head;
        rebuild();
        require(batch.Results == saved && saved->Query_Next == b[size-1].Head);
        batch.Results = nullptr;
    }
    // Restore a serialized preorder into the same live memberships, then
    // check the next rebuild against a tree that did not go through restore.
    const Snapshot before(batch);
    Cull_Layout layout{&batch, unsigned(batch.Depth), batch.Dirty, batch.Relocations,
                       batch.Time, before.nodes, {}};
    for (unsigned id : before.ids) layout.Entries.push_back(b[id].Head);
    require(Restore_Cull_Layouts({layout}));
    require(batch.Root == second && !batch.Results);
    before.compare(Snapshot(batch));
    rebuild();

    // Move members back up the published tree, remove by swap with last,
    // then change the threshold and split the resulting preorder again.
    for (unsigned i = 0; i < size; i += 7) {
        float box[]{9000.f + i, -6000.f, 0, 4, 4, 4};
        Relocate_Cull_Entry(&serial, a[i].Head, box);
        Relocate_Cull_Entry(&batch, b[i].Head, box);
    }
    for (unsigned i = 1; i < size; i += 5) {
        Remove_Cull_Object(&serial, &a[i]);
        Remove_Cull_Object(&batch, &b[i]);
        require(!a[i].Head && !b[i].Head);
    }
    Snapshot(serial).compare(Snapshot(batch));
    for (unsigned i = 1; i < size; i += 5) {
        Add_Cull_Object(&serial, &a[i]);
        Add_Cull_Object(&batch, &b[i]);
    }
    Snapshot(serial).compare(Snapshot(batch));
    serial.Threshold = batch.Threshold = 17.f;
    rebuild();
}

void depth_limit() {
    // A uniform 2^19 entries still has four entries per leaf at depth 17.
    // The depth guard must win over the ordinary count-based split.
    constexpr unsigned count = 1u << 19;
    std::vector<Object> objects(count);
    Cull_Tree tree;
    populate(tree, objects, 1);
    Rebuild_Cull_Tree(&tree);
    const Snapshot result(tree);
    require(result.depth == 17 && result.nodes.size() == (1u << 18) - 1);
    for (unsigned i = 0; i < count; ++i) require(result.ids[i] == i);
}

void refresh() {
    std::vector<Object> objects(157);
    Cull_Tree tree;
    populate(tree, objects, 2);
    const auto count = Cull_Statistics().Rebuilds;
    require(tree.Dirty);
    Refresh_Cull_Trees(1.f);
    require(tree.Dirty && tree.Time == 0.f && Cull_Statistics().Rebuilds == count);
    Refresh_Cull_Trees(1.03125f);
    require(!tree.Dirty && tree.Time == 1.03125f && Cull_Statistics().Rebuilds == count + 1);
    const Snapshot first(tree);
    Refresh_Cull_Trees(99.f);
    first.compare(Snapshot(tree));
    require(Cull_Statistics().Rebuilds == count + 1);
}

unsigned rollback() {
    std::vector<Object> objects(79);
    Cull_Tree tree;
    populate(tree, objects, 3);
    Rebuild_Cull_Tree(&tree);
    tree.Dirty = 1;
    tree.Relocations = 12;
    auto* root = tree.Root;
    const Snapshot before(tree);
    const auto outstanding = Outstanding_Allocations();
    const auto rebuilt = Cull_Statistics().Rebuilds;
    for (unsigned n = 0; n < 1000; ++n) {
        Fail_Allocation_After(n);
        try {
            Rebuild_Cull_Tree(&tree);
            Disable_Allocation_Failure();
            require(n > 10 && Cull_Statistics().Rebuilds == rebuilt + 1);
            return n;
        } catch (const std::bad_alloc&) {
            Disable_Allocation_Failure();
            require(tree.Root == root && Cull_Statistics().Rebuilds == rebuilt);
            require(Outstanding_Allocations() == outstanding);
            before.compare(Snapshot(tree));
        }
    }
    throw std::runtime_error("No successful rebuild");
}
}

int main() {
    const auto baseline = Outstanding_Allocations();
    auto* registration = reimpl::replacements();
    while (registration && registration->va != 0x14020f180) registration = registration->next;
    require(registration && registration->target == reinterpret_cast<void*>(Rebuild_Cull_Tree));
    Cull_Bounds_Reporter_Storage() = Observe;
    unsigned cases = 0;
    for (unsigned size : {0,1,2,3,4,5,7,8,15,16,17,31,32,33,127,511,512,513,2240,10001}) {
        for (unsigned shape = 0; shape < 6; ++shape) {
            compare(size, shape);
            ++cases;
        }
    }
    refresh();
    depth_limit();
    const unsigned failures = rollback();
    require(Cull_Statistics().Entries == 0 && Cull_Tree_Registry().size() == 0);
    Destroy_Cull_Tree_Registry();
    require(Outstanding_Allocations() == baseline);
    std::printf("PASS %u layout cases, %u allocation failures\n", cases, failures);
}
