#pragma once
#include "tick_attachments.hpp"
#include "tick_transforms.hpp"
#include "game/anim/pose_session.hpp"

namespace engine::graphics::sky_links {
using namespace tick_transforms;
// Inspect the exact same native binding at publication and after callbacks.
// No palette rows are changed by the view-dependent pass.
template<class Model>
bool Describe(const Model& m,unsigned slot,Id root,Sky_Bones::Entry& e) noexcept {
    using tick_attachments::Count;
    const auto* s=m.Skeleton;
    if (!root || !s || !s->Constants || s->Animation || s->Count<2 || s->Count>256 ||
        m.Mode>1 || m.ClipB || bool(m.ClipA)!=bool(m.Mode) || (m.Flags[1]&2) ||
        slot>=Count(m.Children)) return false;
    const auto n=unsigned(s->Count);
    const auto& link=m.Children.First[slot];
    const auto* child=link.Object;
    const unsigned bone=unsigned(link.Bone);
    if (!child || child->Parent!=&m || (child->Flags[1]&10) || !bone || bone>=n ||
        Count(s->Flags)<n || Count(s->Constants->Parents)<n || Count(s->Constants->Lengths)<n ||
        Count(s->Matrices[0])<n || !s->Constants->Animated) return false;
    const unsigned kind=s->Flags.First[bone]&~5u;
    if (kind!=0x30 && kind!=0x38) return false;
    void** table;
    std::memcpy(&table,static_cast<const void*>(child),sizeof table);
    if (!table || table!=collision_children::mesh_table.load(std::memory_order_relaxed)) return false;
    const unsigned parent=s->Constants->Parents.First[bone];
    if (parent>=bone || (s->Flags.First[parent]&~5u) ||
        !Sky_Key(child->Transform,&m) || (m.ClipA && !Sky_Key(m.ClipA,&m))) return false;
    e.key=Key::Read(child->Transform,&m);
    e.key.root=root;
    e.key.bone=link.Bone;
    e.slot=slot;
    e.parent=parent;
    e.source.kind=kind>>3;
    e.source.offset=s->Constants->Lengths.First[bone];
    if (m.Mode) e.playback={Token(reinterpret_cast<std::uintptr_t>(m.ClipA)),
        animation::Pose_Session::Generation(),std::bit_cast<unsigned>(m.FrameA)};
    return std::isfinite(e.source.offset);
}
template<class Model>
void Publish(const Model& m,Id root) noexcept {
    auto& page=journal->facing;
    const auto count=tick_attachments::Count(m.Children);
    if (count>tick_attachments::child_limit) return;
    for (unsigned i=0;i<count;++i) {
        Sky_Bones::Entry e{};
        if (!Describe(m,i,root,e)) continue;
        if (page.count==Sky_Bones::limit) { ++page.overflow; continue; }
        e.dirty=!!(m.Flags[0]&0x20);
        if (!e.dirty) {
            const auto* rows=m.Skeleton->Matrices[0].First;
            if (std::memcmp(m.Transform,rows,48)) continue;
            e.source.Base(rows[e.key.bone].Row[0],rows[e.parent].Row[0]);
            e.ready=true;
        }
        page.displays[page.count]={};
        page.entries[page.count++]=e;
    }
}
}
