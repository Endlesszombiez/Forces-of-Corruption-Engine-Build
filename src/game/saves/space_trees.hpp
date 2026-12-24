#pragma once
#include "game/chunk/chunk_types.hpp"
#include "game/players/registry_access.hpp"
#include "game/render/cull_layout.hpp"
#include <cmath>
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

    // Both directions walk the actual tree. On load the identity map is
    // populated only from the engine's freshly established memberships.
    bool Walk(Tree& tree, unsigned owner, Members& members, bool saving) {
        unsigned nodes = 0, height = 0;
        auto visit = [&](auto& walk, const Node* node, const Node* parent, unsigned depth) -> bool {
            if (!node || node->Parent != parent || ++nodes > 8191 || depth > 17 ||
                bool(node->Left) != bool(node->Right) || !Box(node->Bounds)) return false;
            if (height < depth) height = depth;
            const auto size = node->Entries.size();
            if (size > tree.Count - members.size()) return false;
            if (saving) {
                Layout::Node row{unsigned(node->Left != nullptr), static_cast<unsigned>(size), {}};
                std::memcpy(row.Bounds, node->Bounds, sizeof row.Bounds);
                if (!Put(row)) return false;
            }
            for (unsigned i = 0; i < size; ++i) {
                auto* entry = node->Entries.First[i];
                if (!entry || entry->System != &tree || entry->Node != node || entry->Index != i ||
                    !entry->Object || !Box(entry->Bounds)) return false;
                // Entry.Object is the embedded CullObject at GameObject +0x28.
                const auto actor = Field<std::uint32_t>(entry->Object, 0x50 - 0x28);
                if (actor >= 0x3fffff || Field<unsigned>(entry->Object, 0x58 - 0x28) != owner ||
                    !members.emplace(actor, entry).second) return false;
                if (saving) {
                    Member row{actor, {}};
                    std::memcpy(row.Bounds, entry->Bounds, sizeof row.Bounds);
                    if (!Fits(node->Bounds, row.Bounds) || !Put(row)) return false;
                }
            }
            return !node->Left || (walk(walk, node->Left, node, depth+1) &&
                                   walk(walk, node->Right, node, depth+1));
        };
        return visit(visit, tree.Root, nullptr, 0) && members.size() == tree.Count &&
               (!saving || !height || height == static_cast<unsigned>(tree.Depth));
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

    bool Decode(std::size_t& offset, Layout& layout, Members& members) const {
        unsigned height = 0;
        auto visit = [&](auto& walk, unsigned depth) -> bool {
            Layout::Node node;
            if (depth > 17 || layout.Nodes.size() >= 8191 || !Get(offset, node) ||
                node.Children > 1 || node.Size > members.size() || !Box(node.Bounds)) return false;
            if (depth > height) height = depth;
            layout.Nodes.push_back(node);
            for (unsigned i = 0; i < node.Size; ++i) {
                Member row;
                if (!Get(offset, row)) return false;
                auto found = members.find(row.Actor);
                if (found == members.end() ||
                    std::memcmp(row.Bounds, found->second->Bounds, sizeof row.Bounds) != 0 ||
                    !Fits(node.Bounds, row.Bounds)) return false;
                layout.Entries.push_back(found->second);
                members.erase(found);
            }
            return !node.Children || (walk(walk, depth+1) && walk(walk, depth+1));
        };
        // A rebuild with only large objects retains the previous depth.
        return visit(visit, 0) && members.empty() && (!height || height == layout.Depth);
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
        if (!trees || !Get(offset, header) || header.Version != 1 ||
            !header.Players || header.Players > Capacity) return false;
        std::vector<Layout> layouts;
        for (unsigned i = 0; i < Capacity; ++i) {
            auto& tree = trees[i];
            if (!tree.Count) continue;
            Player p;
            if (!Get(offset, p) || !Valid(p) || p.Owner != i || p.Count != tree.Count ||
                p.Threshold != tree.Threshold) return false;
            Members members;
            if (!Walk(tree, i, members, false)) return false;
            auto& layout = layouts.emplace_back();
            layout.Tree = &tree;
            layout.Depth = p.Depth;
            layout.Dirty = p.Dirty;
            layout.Relocations = p.Relocations;
            layout.Time = p.Time;
            if (!Decode(offset, layout, members)) return false;
        }
        return offset == bytes.size() && layouts.size() == header.Players &&
               graphics::Restore_Cull_Layouts(layouts);
    }
};
}
