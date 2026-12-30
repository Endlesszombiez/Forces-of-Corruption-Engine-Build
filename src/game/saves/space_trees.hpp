#pragma once
#include "game/chunk/chunk_types.hpp"
#include "game/datapack/dp_a/capture_point_data_pack.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/players/registry_access.hpp"
#include "game/render/cull_layout.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <unordered_map>

namespace engine::saves {
// Optional full-space registry extension. Only player query trees participate.
// Never serialize pointers, active query chains, allocation state or vtables.
class Space_Trees {
    using Tree = graphics::Cull_Tree;
    using Node = graphics::Cull_Query_Node;
    using Entry = graphics::Cull_Query_Entry;
    using Layout = graphics::Cull_Layout;
    using Members = std::unordered_map<std::uint32_t, Entry*>;
    struct Header { std::uint32_t Version, Players; };
    struct Player {
        std::uint32_t Owner, Count, Depth, Dirty, Relocations;
        float Threshold, Time;
    };
    struct Member { std::uint32_t Actor; float Bounds[6]; };
    static_assert(sizeof(Header)==8 && sizeof(Player)==28 && sizeof(Layout::Node)==32 && sizeof(Member)==28);

    static constexpr unsigned Capacity = ::players::kPlayerCapacity;
    static constexpr unsigned MaxBytes = 16u << 20;
    std::vector<unsigned char> bytes;
    bool seen = false;

    template<class T> static T Field(const void* base, unsigned offset) {
        T value;
        std::memcpy(&value, static_cast<const unsigned char*>(base) + offset, sizeof value);
        return value;
    }

    static Tree* Trees(const void* registry) {
        if (!registry || Field<int>(registry, 0x18) != ::players::kPlayerCapacity) return nullptr;
        return Field<Tree*>(registry, 0xd0);
    }

    template<class T> bool Put(const T& record) {
        const auto start = bytes.size();
        if (start > MaxBytes - sizeof record) return false;
        bytes.resize(start + sizeof record);
        std::memcpy(bytes.data() + start, &record, sizeof record);
        return true;
    }

    template<class T> bool Get(std::size_t& offset, T& record) const {
        if (bytes.size() - offset < sizeof record) return false;
        std::memcpy(&record, bytes.data() + offset, sizeof record);
        offset += sizeof record;
        return true;
    }

    static bool Box(const float* b) {
        for (unsigned i = 0; i < 3; ++i)
            if (!std::isfinite(b[i]) || !std::isfinite(b[i+3]) || b[i+3] < 0) return false;
        return true;
    }

    static bool Fits(const float* node, const float* box) {
        // Union_Cull_Box recomputes centre and radius in single precision.
        // A face may round inward by a few ULPs of the world coordinate.
        for (unsigned i = 0; i < 3; ++i) {
            const double scale = 1.0 + std::fabs(double(node[i])) + node[i+3];
            const double gap = std::fabs(double(node[i])-box[i]) + box[i+3] - node[i+3];
            if (gap > 8 * std::numeric_limits<float>::epsilon() * scale) return false;
        }
        return true;
    }

    static bool Valid(const Player& p) {
        return p.Count && p.Count <= 4096 && p.Depth <= 17 && p.Dirty <= 1 &&
            std::isfinite(p.Threshold) && p.Threshold >= 0 && std::isfinite(p.Time) && p.Time >= 0;
    }

    // Report only the first failed load check. Save-time omissions have their own log.
    static bool Reject(const char* reason, unsigned owner, std::size_t matched) {
        std::fprintf(stderr, "Fork space tree rejection: reason=%s owner=%u matched=%zu\n",
                     reason, owner, matched);
        return false;
    }

    // Both directions walk the actual tree. On load the identity map is
    // populated only from the engine's freshly established memberships.
    bool Walk(Tree& tree, unsigned owner, Members& members, bool saving) {
        unsigned nodes = 0, height = 0;
        auto reject = [&](const char* reason) {
            return !saving && Reject(reason, owner, members.size());
        };
        auto visit = [&](auto& walk, const Node* node, const Node* parent, unsigned depth) -> bool {
            if (!node || node->Parent != parent || ++nodes > 8191 || depth > 17 ||
                bool(node->Left) != bool(node->Right) || !Box(node->Bounds)) return reject("live_node");
            if (height < depth) height = depth;
            const auto size = node->Entries.size();
            if (size > tree.Count - members.size()) return reject("live_node_size");
            if (saving) {
                Layout::Node row{unsigned(node->Left != nullptr), static_cast<unsigned>(size), {}};
                std::memcpy(row.Bounds, node->Bounds, sizeof row.Bounds);
                if (!Put(row)) return false;
            }
            for (unsigned i = 0; i < size; ++i) {
                auto* entry = node->Entries.First[i];
                if (!entry || entry->System != &tree || entry->Node != node || entry->Index != i ||
                    !entry->Object || !Box(entry->Bounds)) return reject("live_entry");
                // Entry.Object is the embedded CullObject at GameObject +0x28.
                const auto actor = Field<std::uint32_t>(entry->Object, 0x50 - 0x28);
                if (actor >= 0x3fffff) return reject("live_actor");
                if (Field<unsigned>(entry->Object, 0x58 - 0x28) != owner) return reject("live_owner");
                if (!members.emplace(actor, entry).second) return reject("live_duplicate");
                if (saving) {
                    Member row{actor, {}};
                    std::memcpy(row.Bounds, entry->Bounds, sizeof row.Bounds);
                    if (!Fits(node->Bounds, row.Bounds) || !Put(row)) return false;
                }
            }
            return !node->Left || (walk(walk, node->Left, node, depth+1) &&
                                   walk(walk, node->Right, node, depth+1));
        };
        if (!visit(visit, tree.Root, nullptr, 0)) return false;
        if (members.size() != tree.Count) return reject("live_count");
        return !saving || !height || height == static_cast<unsigned>(tree.Depth);
    }

    bool Capture(Tree* trees) {
        Header header{1, 0};
        if (!trees || !Put(header)) return false;
        for (unsigned i = 0; i < Capacity; ++i) {
            auto& t = trees[i];
            if (!t.Count) continue;
            const Player p{i, t.Count, static_cast<unsigned>(t.Depth), t.Dirty, t.Relocations, t.Threshold, t.Time};
            Members members;
            if (!Valid(p) || !Put(p) || !Walk(t, i, members, true)) return false;
            ++header.Players;
        }
        std::memcpy(bytes.data(), &header, sizeof header);
        return header.Players != 0;
    }

    // Move_Object_Owner_Lists_PN adds a player membership on transfer
    // even for capture points excluded by Restore_Object_Lists_QN. Only
    // the player tree is affected. During recapture Update_Capture_ZU
    // sets the prospective captor before ownership changes. Only the
    // registry actor's current owner determines the query tree.
    static void* Transferred_Point(void* registry, unsigned owner, unsigned id) {
        if (id >= 0x3fffff) return nullptr;
        auto* actor = static_cast<GameObjectClass*>(collision::Find_Object_By_Id(registry, id));
        if (!actor || actor->Mode != registry || actor->Unknown50 != static_cast<int>(id) ||
            actor->OwnerIndex != static_cast<int>(owner) || !actor->Type || (actor->Flags3A0 & 2) ||
            !actor->CapturePointData || actor->CapturePointData->Field_08 < -1 ||
            actor->CapturePointData->Field_08 >= ::players::kPlayerCapacity ||
            Field<unsigned char>(actor->Type, (actor->Flags3A0 & 0x40) ? 0x42 : 0x41)) return nullptr;
        return static_cast<CullObjectClass*>(actor);
    }

    bool Decode(std::size_t& offset, Layout& layout, Members& members, const Player& p, void* registry) const {
        const auto owner = p.Owner;
        // Each pointer lives on an active recursive stack frame. A
        // disjoint ancestor would prune this branch before reaching a
        // valid leaf, even when that ancestor has no members of its own.
        const float* path[18]{};
        unsigned height = 0;
        auto visit = [&](auto& walk, unsigned depth) -> bool {
            Layout::Node node;
            if (depth > 17 || layout.Nodes.size() >= 8191 || !Get(offset, node) ||
                node.Children > 1 || node.Size > p.Count - layout.Entries.size() || !Box(node.Bounds))
                return Reject("saved_node", owner, layout.Entries.size());
            path[depth] = node.Bounds;
            if (depth > height) height = depth;
            layout.Nodes.push_back(node);
            for (unsigned i = 0; i < node.Size; ++i) {
                Member row;
                if (!Get(offset, row)) return Reject("short_member", owner, layout.Entries.size());
                if (!Box(row.Bounds)) return Reject("member_bounds", owner, layout.Entries.size());
                for (unsigned level = 0; level <= depth; ++level)
                    if (!Fits(path[level], row.Bounds)) return Reject("node_fit", owner, layout.Entries.size());
                auto found = members.find(row.Actor);
                if (found == members.end()) {
                    if (layout.Transfers.size() < p.Count - layout.Tree->Count) {
                        if (auto* point = Transferred_Point(registry, owner, row.Actor)) {
                            Layout::Transfer transfer{layout.Entries.size(), point, {}};
                            std::memcpy(transfer.Bounds, row.Bounds, sizeof row.Bounds);
                            layout.Transfers.push_back(transfer);
                            layout.Entries.push_back(nullptr);
                            continue;
                        }
                    }
                    std::fprintf(stderr, "Fork space tree rejection: reason=unmatched_actor owner=%u actor=%u\n",
                                 owner, row.Actor);
                    return false;
                }
                const auto* live = found->second->Bounds;
                if (std::memcmp(row.Bounds, live, sizeof row.Bounds) != 0) {
                    for (unsigned j = 0; j < 6; ++j) {
                        const auto savedBits = Field<unsigned>(row.Bounds + j, 0);
                        const auto liveBits = Field<unsigned>(live + j, 0);
                        if (savedBits == liveBits) continue;
                        std::fprintf(stderr, "Fork space tree rejection: reason=bounds owner=%u actor=%u component=%u "
                                     "saved=%.9g live=%.9g saved_bits=%08x live_bits=%08x\n",
                                     owner, row.Actor, j, row.Bounds[j], live[j], savedBits, liveBits);
                        break;
                    }
                    return false;
                }
                layout.Entries.push_back(found->second);
                members.erase(found);
            }
            return !node.Children || (walk(walk, depth+1) && walk(walk, depth+1));
        };
        // A rebuild with only large objects retains the previous depth.
        if (!visit(visit, 0)) return false;
        if (!members.empty() || layout.Entries.size() != p.Count)
            return Reject("missing_members", owner, layout.Entries.size());
        if (height && height != layout.Depth) return Reject("saved_depth", owner, layout.Entries.size());
        return true;
    }

public:
    static constexpr unsigned Tag = 0x52545346; // FSTR, little endian

    template<class Writer> static bool Write(void* registry, Writer& writer) {
        Space_Trees saved;
        if (!saved.Capture(Trees(registry))) {
            std::fprintf(stderr, "Fork space trees: omitted invalid or empty layout\n");
            return true;
        }
        if (!writer.Begin_Chunk(Tag)) return false;
        const bool wrote = writer.Write(saved.bytes.data(), static_cast<int>(saved.bytes.size()), nullptr);
        return writer.End_Chunk() && wrote;
    }

    template<class Reader> bool Read(Reader& reader) {
        const auto size = reader.Cur_Chunk_Length();
        // Cur_Chunk_Length masks the container flag. FSTR is a flat payload.
        if (seen || size < sizeof(Header) || size > MaxBytes ||
            (reader.Headers[reader.Depth-1].Size & kChunkHasSubchunks)) {
            seen = true;
            bytes.clear();
            return true; // Close_Chunk skips the unusable optional record.
        }
        seen = true;
        bytes.resize(size);
        return reader.Read(bytes.data(), static_cast<int>(size), nullptr);
    }

    bool Present() const { return seen; }

    bool Restore(void* registry) {
        auto* trees = Trees(registry);
        std::size_t offset = 0;
        Header header;
        if (!trees || !Get(offset, header)) {
            std::fprintf(stderr, "Fork space tree rejection: reason=%s\n",
                         trees ? "invalid_or_duplicate_chunk" : "registry");
            return false;
        }
        if (header.Version != 1 || !header.Players || header.Players > Capacity) {
            std::fprintf(stderr, "Fork space tree rejection: reason=header version=%u players=%u\n",
                         header.Version, header.Players);
            return false;
        }
        std::vector<Layout> layouts;
        for (unsigned i = 0; i < Capacity; ++i) {
            auto& tree = trees[i];
            Player p;
            auto next = offset;
            const bool present = Get(next, p);
            if (!tree.Count && (!present || p.Owner > i)) continue;
            if (!present) return Reject("short_player", i, 0);
            offset = next;
            if (!Valid(p) || p.Owner != i || p.Count < tree.Count || p.Threshold != tree.Threshold) {
                std::fprintf(stderr, "Fork space tree rejection: reason=%s owner=%u saved_owner=%u "
                             "saved_count=%u live_count=%u saved_threshold=%.9g live_threshold=%.9g\n",
                             !Valid(p) ? "invalid_player" : p.Owner != i ? "owner" :
                             p.Count < tree.Count ? "count" : "threshold",
                             i, p.Owner, p.Count, tree.Count, p.Threshold, tree.Threshold);
                return false;
            }
            Members members;
            if (!Walk(tree, i, members, false)) return false;
            auto& layout = layouts.emplace_back();
            layout.Tree = &tree;
            layout.Depth = p.Depth;
            layout.Dirty = p.Dirty;
            layout.Relocations = p.Relocations;
            layout.Time = p.Time;
            if (!Decode(offset, layout, members, p, registry)) return false;
        }
        if (offset != bytes.size() || layouts.size() != header.Players) {
            std::fprintf(stderr, "Fork space tree rejection: reason=coverage consumed=%zu bytes=%zu "
                         "saved_players=%u live_players=%zu\n", offset, bytes.size(), header.Players, layouts.size());
            return false;
        }
        if (!graphics::Restore_Cull_Layouts(layouts)) {
            std::fprintf(stderr, "Fork space tree rejection: reason=stage_layouts\n");
            return false;
        }
        for (const auto& layout : layouts) {
            if (!layout.Transfers.empty())
                std::fprintf(stderr, "Fork space tree transfers: owner=%td captured=%zu total=%u\n",
                             layout.Tree - trees, layout.Transfers.size(), layout.Tree->Count);
        }
        return true;
    }
};
}
