#pragma once
#include "game/anim/pose_product.hpp"
#include "collision_children.hpp"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace engine::graphics::tick_attachments {
constexpr unsigned bone_limit=256, child_limit=512;

// Check the game's vector layout before any indexing. Reject incomplete
// arrays during load or teardown, including a partially installed capacity.
template<class Array>
inline std::size_t Count(const Array& a) noexcept {
    using T=std::remove_reference_t<decltype(*a.First)>;
    const auto first=reinterpret_cast<std::uintptr_t>(a.First);
    const auto last=reinterpret_cast<std::uintptr_t>(a.Last);
    const auto end=reinterpret_cast<std::uintptr_t>(a.End);
    if (!first || first%alignof(T) || last<=first || last>end ||
        (last-first)%sizeof(T) || (end-first)%sizeof(T)) return 0;
    return (last-first)/sizeof(T);
}

// Predict only the static path of Evaluate_Static_Skeleton. The caller
// supplies the post-Set_Transform root. No lazy pose refresh, mesh callback
// or skeleton mutation is allowed here. The owner rechecks the bytes at use.
template<class Model,class Writer>
void Publish(const Model& model,Writer& tick) noexcept {
    const auto* skeleton=model.Skeleton;
    if (!skeleton || model.Before_Render || (model.Flags[1]&2u) || model.Mode || model.ClipA || model.ClipB ||
        skeleton->Animation || !skeleton->Constants || skeleton->Count<=0 ||
        static_cast<unsigned>(skeleton->Count)>bone_limit) return;
    const auto children=Count(model.Children);
    const auto mesh_table=collision_children::mesh_table.load(std::memory_order_relaxed);
    if (!mesh_table || !children || children>child_limit) return;
    const auto n=static_cast<unsigned>(skeleton->Count);
    const auto& constants=*skeleton->Constants;
    if (Count(skeleton->Flags)<n || Count(constants.Parents)<n || Count(constants.Local)<n ||
        Count(constants.Inverse_Bind)<n) return;
    for (const auto& matrices:skeleton->Matrices) if (Count(matrices)<n) return;
    // Only bind visibility and evaluated visibility are passive. Overrides,
    // camera-facing bones and unknown flag bits invalidate the entire branch.
    constexpr unsigned passive=1u|4u;
    if (skeleton->Flags.First[0]&~passive) return;
    for (float x:model.Transform) if (!std::isfinite(x)) return;
    using Matrix=std::remove_reference_t<decltype(*constants.Local.First)>;
    static_assert(sizeof(Matrix)==12*sizeof(float));
    Matrix world[bone_limit];
    std::memcpy(&world[0],model.Transform,sizeof(Matrix));
    bool valid[bone_limit];
    valid[0]=true;
    unsigned built=1;
    for (std::size_t i=0;i<children;++i) {
        const auto& binding=model.Children.First[i];
        const auto index=static_cast<unsigned>(binding.Bone);
        const auto* child=binding.Object;
        if (!child || index>=n) continue;
        void** table;
        std::memcpy(&table,static_cast<const void*>(child),sizeof table);
        if (table!=mesh_table || child->Parent!=&model || (child->Flags[1]&(2u|8u))) continue;

        // The loader requires parents before children. Extend the computed
        // prefix once, even for repeated bindings or reverse attachment order.
        for (;built<=index;++built) {
            const auto parent=static_cast<unsigned>(constants.Parents.First[built]);
            valid[built]=false;
            if (parent>=built || !valid[parent] || (skeleton->Flags.First[built]&~passive)) continue;
            const auto local=constants.Local.First[built];
            valid[built]=animation::Packed_Product(world[parent],local,world[built]);
        }
        if (valid[index]) tick.Attachment(child->Transform,&model,world[index].Row[0]);
    }
}
}
