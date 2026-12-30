#include "game/render/placement_region.hpp"
// Standalone x64 test. Build with REIMPL_ALLOCATION_FAULT_TESTING as
// described in GALACTIC_PERFORMANCE_PLAN.md. No game installation needed.
#include "game/render/cull_layout.hpp"
#include "game/saves/space_trees.hpp"
#include "game/render/box_query.hpp"
#include "game/render/box_batch.hpp"
#include <limits>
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

// Minimal registry and object dependencies for the native save decoder.
RefCountClass::~RefCountClass() = default;
std::uint32_t RefCountClass::AddRef() { return ++RefCount; }
std::uint32_t RefCountClass::Release() { return --RefCount; }
void RefCountClass::Destroy() {}
MultiLinkedListMember::~MultiLinkedListMember() = default;
CapturePointDataPackClass::CapturePointDataPackClass() : Field_08(1), Field_0C(0x3e800000) {}
CapturePointDataPackClass::~CapturePointDataPackClass() = default;
bool CapturePointDataPackClass::Save(ChunkWriterClass*) { return false; }
bool CapturePointDataPackClass::Load(ChunkReaderClass*) { return false; }
namespace collision {
struct TestRegistry {
    GameObjectClass* Actor;
    unsigned char Pad08[0x10];
    int Capacity;
    unsigned char Pad1c[0xb4];
    engine::graphics::Cull_Tree* Trees;
};
static_assert(offsetof(TestRegistry, Trees) == 0xd0);
void* Find_Object_By_Id(void* registry, std::uint32_t id) {
    auto* actor = static_cast<TestRegistry*>(registry)->Actor;
    return id == static_cast<unsigned>(actor->Unknown50) ? actor : nullptr;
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

// Reference collector for the original two-pass box query.
void collect_box(const Node& node, const float* box, bool inside, std::vector<Entry*>& found) {
    const auto kind = inside ? 2u : Classify_Cull_Box(box, node.Bounds);
    if (kind == 1) return;
    for (auto** it = node.Entries.First; it != node.Entries.Last; ++it)
        if (kind == 2 || Classify_Cull_Box(box, (*it)->Bounds) != 1) found.push_back(*it);
    if (node.Left) collect_box(*node.Left, box, kind == 2, found);
    if (node.Right) collect_box(*node.Right, box, kind == 2, found);
}

void check_boxes(Cull_Tree& tree) {
    std::mt19937 rng(391);
    for (unsigned i = 0; i < 80; ++i) {
        float box[6];
        for (unsigned j = 0; j < 3; ++j) {
            box[j] = float(int(rng() % 4001) - 2000);
            box[j + 3] = float(rng() % 1500);
        }
        if (i == 0) std::memcpy(box, tree.Root->Bounds, sizeof box);
        if (i == 1) box[3] = box[4] = box[5] = 1.e6f;
        if (i == 2) box[0] = std::numeric_limits<float>::quiet_NaN();
        if (i == 3) {
            std::memcpy(box, tree.Root->Bounds, sizeof box);
            box[0] += box[3];
            box[3] = -0.f;
        }
        std::vector<Entry*> expected;
        collect_box(*tree.Root, box, false, expected);
        const auto queries = Cull_Statistics().Box_Queries;
        Fail_Allocation_After(0);
        Build_Cull_Box_Chain(tree, box);
        Disable_Allocation_Failure();
        require(Cull_Statistics().Box_Queries == queries + 1);
        auto* entry = tree.Results;
        for (auto it = expected.rbegin(); it != expected.rend(); ++it) {
            require(entry == *it);
            entry = entry->Query_Next;
        }
        require(!entry);
    }
    tree.Results = nullptr;
}


unsigned staged, overflowed;
void check_batches(Cull_Tree& tree, std::vector<Object>& objects) {
    std::mt19937 rng(538);
    std::vector<Entry*> links(objects.size(), nullptr);
    for (auto& o : objects) o.Head->Query_Next = nullptr;
    tree.Results = nullptr;
    Box_Batch batch;
    Placement_Region region;
    const float origin[3]{};
    for (unsigned i = 0; i < 48; ++i) {
        float boxes[4][6];
        for (auto& box : boxes) {
            for (unsigned j = 0; j < 3; ++j) {
                box[j] = float(int(rng() % 3201) - 1600);
                box[j + 3] = float(rng() % 320);
            }
        }
        if (i == 0) {
            for (unsigned j = 3; j < 6; ++j) boxes[3][j] = 1.e6f;
            std::memcpy(boxes[0], tree.Root->Bounds, sizeof boxes[0]);
        }
        if (i == 1) {
            boxes[0][0] = std::numeric_limits<float>::quiet_NaN();
            boxes[1][4] = std::numeric_limits<float>::quiet_NaN();
            boxes[2][0] = std::numeric_limits<float>::infinity();
            boxes[3][0] = -0.f;
        }
        if (i == 2 && !objects.empty()) {
            std::memcpy(boxes[2], objects.front().Head->Bounds, sizeof boxes[2]);
            boxes[2][0] += boxes[2][3];
            boxes[2][3] = -0.f;
        }
        auto queries = Cull_Statistics().Box_Queries;
        auto* before = tree.Results;
        Fail_Allocation_After(0);
        const Cull_Query_Node* root = tree.Root;
        if (i >= 24) {
            for (auto& box : boxes) {
                box[0] *= .125f;
                box[1] *= .125f;
                box[2] = 0.f;
                box[3] *= .0625f;
                box[4] *= .0625f;
                box[5] = 1000.f;
            }
            root = region.Select(tree, boxes, origin, 20.f);
        }
        const bool ready = batch.Prepare(tree, boxes, root);
        Disable_Allocation_Failure();
        require(tree.Results == before && Cull_Statistics().Box_Queries == queries);
        for (auto& o : objects) require(o.Head->Query_Next == links[o.Id]);
        if (!ready) {
            ++overflowed;
            require(!batch.Publish(tree, boxes[0]));
        }
        // Stop after different prefixes, as the first free placement does.
        const unsigned consumed = i < 3 ? 4 : 1 + i % 4;
        for (unsigned lane = 0; lane < consumed; ++lane) {
            std::vector<Entry*> expected;
            collect_box(*tree.Root, boxes[lane], false, expected);
            Entry* head = nullptr;
            for (auto* entry : expected) {
                links[static_cast<Object*>(entry->Object)->Id] = head;
                head = entry;
            }
            Fail_Allocation_After(0);
            if (ready) {
                require(batch.Publish(tree, boxes[lane]));
                ++staged;
            } else Build_Cull_Box_Chain(tree, boxes[lane]);
            Disable_Allocation_Failure();
            require(Cull_Statistics().Box_Queries == ++queries && tree.Results == head);
            for (auto& o : objects) require(o.Head->Query_Next == links[o.Id]);
        }
    }
    tree.Results = nullptr;
}

void check_mutation() {
    std::vector<Object> objects(16);
    Cull_Tree tree, other;
    populate(tree, objects, 1);
    Rebuild_Cull_Tree(&tree);
    Box_Batch batch;
    float boxes[4][6]{};
    for (auto& box : boxes) std::memcpy(box, objects[0].Bounds, sizeof box);
    require(batch.Prepare(tree, boxes) && batch.Publish(tree, boxes[0]));
    const auto queries = Cull_Statistics().Box_Queries;
    auto* head = tree.Results;
    auto* e = objects[0].Head;
    auto moves = tree.Relocations;
    const float smaller[]{2,2,2,0,0,0};
    Relocate_Cull_Entry(&tree, e, smaller);
    require(moves == tree.Relocations && !batch.Publish(tree, boxes[1]));
    require(batch.Prepare(tree, boxes) && !batch.Publish(other, boxes[0]));
    require(batch.Prepare(tree, boxes) && !batch.Publish(tree, smaller));
    require(batch.Prepare(tree, boxes));
    Rebuild_Cull_Tree(&tree);
    require(!batch.Publish(tree, boxes[0]) && tree.Results == head);
    require(batch.Prepare(tree, boxes));
    tree.Results = nullptr;
    Remove_Cull_Object(&tree, &objects[0]);
    require(!batch.Publish(tree, boxes[0]) && !tree.Results);
    require(batch.Prepare(tree, boxes));
    Add_Cull_Object(&tree, &objects[0]);
    require(!batch.Publish(tree, boxes[0]));
    require(Cull_Statistics().Box_Queries == queries);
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
    check_boxes(batch);
    check_batches(batch,b);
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
                       batch.Time, before.nodes, {}, {}};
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

void check_recapture() {
    // One saved point on player 0's tree. Player 1 has started capturing
    // it, but has not taken ownership. The ordinary type excludes it.
    struct Payload {
        unsigned version, owners, owner, count, depth, dirty, relocations;
        float threshold, time;
        Cull_Layout::Node root, left;
        unsigned id;
        float box[6];
        Cull_Layout::Node right;
    } data{1,1,0,1,1,0,0,500,0, {1,0,{0,0,0,2,2,2}}, {0,1,{0,0,0,1,1,1}},
           123,{0,0,0,1,1,1}, {0,0,{0,0,0,1,1,1}}};
    static_assert(sizeof(Payload)==160);
    struct Reader {
        Payload& Data;
        ChunkHeader Headers[1]{{engine::saves::Space_Trees::Tag,sizeof(Payload)}};
        unsigned Depth = 1;
        unsigned Cur_Chunk_Length() const { return sizeof(Payload); }
        bool Read(void* out, int bytes, void*) {
            if (bytes != sizeof(Payload)) return false;
            std::memcpy(out,&Data,bytes);
            return true;
        }
    } reader{data};
    GameObjectClass actor{};
    CapturePointDataPackClass capture;
    unsigned char type[0x43]{};
    Cull_Tree trees[::players::kPlayerCapacity];
    collision::TestRegistry registry{&actor,{},::players::kPlayerCapacity,{},trees};
    trees[0].Threshold=500;
    actor.OwnerIndex=0;
    actor.Unknown50=123;
    actor.Type=type;
    actor.Mode=&registry;
    actor.CapturePointData=&capture;
    auto* point=static_cast<CullObjectClass*>(&actor);
    // Emulate the native slot 1 getter without invoking any game code.
    auto bounds=[](void*) -> const float* { static float box[]{0,0,0,1,1,1}; return box; };
    void* slots[]{nullptr,reinterpret_cast<void*>(+bounds)};
    void** original=nullptr;
    void** mock=slots;
    std::memcpy(&original,point,sizeof original);
    std::memcpy(point,&mock,sizeof mock);
    auto restore=[&] {
        engine::saves::Space_Trees saved;
        require(saved.Read(reader));
        return saved.Restore(&registry);
    };
    data.root.Bounds[0]=50;
    require(!restore()); // Empty ancestor cannot exclude a live member.
    data.root.Bounds[0]=0;
    actor.OwnerIndex=1;
    require(!restore());
    actor.OwnerIndex=0;
    capture.Field_08=::players::kPlayerCapacity;
    require(!restore());
    capture.Field_08=1;
    require(!trees[0].Count && !trees[1].Count && !point->Unknown08);
    require(restore() && trees[0].Count==1 && !trees[1].Count && point->Unknown08);
    require(capture.Field_08==1 && capture.Field_0C==0x3e800000 && actor.OwnerIndex==0);
    Remove_Cull_Object(&trees[0],point);
    require(!point->Unknown08 && !trees[0].Count);
    std::memcpy(point,&original,sizeof original);
    std::puts("PASS recapture owner, malformed captor and ancestor pruning");
}

void check_transfers() {
    const auto initial = Cull_Statistics().Entries;
    Object a{table, nullptr, {0,0,0,1,1,1}, 1}, b{table, nullptr, {0,0,0,1,1,1}, 2};
    Object x{table, nullptr, {0,0,0,1,1,1}, 3}, y{table, nullptr, {0,0,0,1,1,1}, 4};
    Cull_Tree first, second, other;
    Add_Cull_Object(&first, &a);
    Add_Cull_Object(&second, &b);
    Add_Cull_Object(&other, &x); // An unrelated membership must survive publication and removal.
    auto* prior = x.Head;
    auto* left = first.Root;
    auto* right = second.Root;
    const Snapshot beforeFirst(first), beforeSecond(second), beforeOther(other);
    const auto outstanding = Outstanding_Allocations();
    const std::vector<Cull_Layout> layouts{
        {&first, 0, 1, 7, 3.f, {{0, 3, {0,0,0,1,1,1}}}, {nullptr, a.Head, nullptr},
         {{0, &x, {0,0,0,1,1,1}}, {2, &y, {0,0,0,1,1,1}}}},
        {&second, 0, 0, 2, 1.f, {{0, 1, {0,0,0,1,1,1}}}, {b.Head}, {}}
    };
    auto unchanged = [&] {
        require(first.Root == left && second.Root == right);
        require(!y.Head && x.Head == prior && Cull_Statistics().Entries == initial + 3);
        require(Outstanding_Allocations() == outstanding);
        beforeFirst.compare(Snapshot(first));
        beforeSecond.compare(Snapshot(second));
        beforeOther.compare(Snapshot(other));
    };
    auto reject = [&](std::vector<Cull_Layout> bad) {
        require(!Restore_Cull_Layouts(bad));
        unchanged();
    };
    auto bad = layouts;
    bad[0].Transfers[1].Object = &x;
    reject(bad);
    bad = layouts;
    bad[0].Transfers[1].Object = &a;
    reject(bad);
    bad = layouts;
    bad[0].Transfers[1].Index = 0;
    reject(bad);
    bad = layouts;
    bad[0].Transfers[1].Bounds[0] = -0.f; // Equal numerically, distinct serialized bits.
    reject(bad);
    bad = layouts;
    bad[1].Nodes[0].Size = 2;
    reject(bad);

    unsigned failures = 0;
    for (; failures < 100; ++failures) {
        Fail_Allocation_After(failures);
        bool restored = false;
        try {
            restored = Restore_Cull_Layouts(layouts);
        } catch (const std::bad_alloc&) {
            // Either a propagated failure or a rejected layout must leave all three trees unchanged.
        }
        Disable_Allocation_Failure();
        if (restored) break;
        unchanged();
    }
    require(failures >= 4 && failures < 100);
    require(first.Root == left && second.Root == right && first.Count == 3 && second.Count == 1);
    require(first.Dirty == 1 && first.Relocations == 7 && first.Time == 3.f);
    require(second.Relocations == 2 && second.Time == 1.f);
    require(Cull_Statistics().Entries == initial + 5);
    require(left->Entries.size() == 3 && right->Entries.size() == 1);
    auto linked = [](Cull_Tree& tree, Object& object, unsigned index, Entry* next) {
        auto* e = object.Head;
        require(e && e->System == &tree && e->Object == &object && e->Object_Next == next);
        require(e->Node == tree.Root && e->Index == index && tree.Root->Entries.First[index] == e);
        require(!std::memcmp(e->Bounds, object.Bounds, sizeof object.Bounds));
    };
    linked(first, x, 0, prior);
    linked(first, a, 1, nullptr);
    linked(first, y, 2, nullptr);
    linked(second, b, 0, nullptr);
    Remove_Cull_Object(&first, &x);
    require(x.Head == prior && first.Count == 2 && Cull_Statistics().Entries == initial + 4);
    linked(first, y, 0, nullptr);
    beforeOther.compare(Snapshot(other));
    Clear_Cull_Tree(&first);
    Clear_Cull_Tree(&second);
    Clear_Cull_Tree(&other);
    require(!a.Head && !b.Head && !x.Head && !y.Head && Cull_Statistics().Entries == initial);
    std::printf("PASS cull membership transfers, %u allocation failures\n", failures);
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
    check_mutation();
    check_recapture();
    check_transfers();
    require(staged && overflowed);
    std::printf("PASS %u staged box queries, %u overflow fallbacks\n", staged, overflowed);
    refresh();
    depth_limit();
    const unsigned failures = rollback();
    require(Cull_Statistics().Entries == 0 && Cull_Tree_Registry().size() == 0);
    Destroy_Cull_Tree_Registry();
    require(Outstanding_Allocations() == baseline);
    std::printf("PASS %u layout cases, %u allocation failures\n", cases, failures);
}
