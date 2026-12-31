#pragma once
#include "game/anim/pose_product.hpp"
#include "collision_children.hpp"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace engine::graphics::tick_attachments {
constexpr unsigned bone_limit=256, child_limit=512;

// The final C++ hierarchy class installs this vptr in both constructors.
// A custom/native adapter must keep its virtual path.
inline std::atomic<void**> hierarchy_table{};
inline void Register(const void* model) noexcept {
    void** table;
    std::memcpy(&table,model,sizeof table);
    if (table) hierarchy_table.store(table,std::memory_order_relaxed);
}
inline bool Known(const void* model) noexcept {
    if (!model) return false;
    void** table;
    std::memcpy(&table,model,sizeof table);
    return table && table==hierarchy_table.load(std::memory_order_relaxed);
}

// The native hierarchy slot only visits its parent before checking the
// dirty flag. The base slot only visits its parent. Never skip a foreign
// dispatch, a dirty hierarchy, or an unbounded walk.
template<class Node>
bool Clean_Pose_Chain(const Node* node, const void* base) noexcept {
    auto** native=hierarchy_table.load(std::memory_order_relaxed);
    if (!native || !node || !base) return false;
    for (unsigned depth=0; node && depth<16; ++depth) {
        void** table;
        std::memcpy(&table,node,sizeof table);
        if (table==native) {
            if (node->Flags[0]&0x20) return false;
        } else if (!depth || !table || table[15]!=base) return false;
        node=node->Parent;
    }
    return !node;
}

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

// Revalidate numeric worker endpoints after any application-thread
// callbacks. Never invoke a model, mesh or skeleton method from here.
template<class Model>
bool Pose_Binding(const Model& model,unsigned index,int bone,const void* object) noexcept {
    if (!object || model.Mode>1 || (model.Mode==1)!=(model.ClipA!=nullptr) || model.ClipB || (model.Flags[1]&2u) ||
        index>=Count(model.Children)) return false;
    const auto& link=model.Children.First[index];
    const auto* s=model.Skeleton;
    if (link.Object!=object || link.Bone!=bone || link.Object->Parent!=&model ||
        (link.Object->Flags[1]&(2u|8u)) || !s || s->Animation || !s->Constants ||
        s->Count<2 || unsigned(s->Count)>bone_limit || unsigned(bone)>=unsigned(s->Count) ||
        Count(s->Flags)<unsigned(s->Count) || Count(s->Constants->Parents)<unsigned(s->Count)) return false;
    void** table;
    std::memcpy(&table,object,sizeof table);
    if (!table || table!=collision_children::mesh_table.load(std::memory_order_relaxed)) return false;
    for (;;) {
        if (s->Flags.First[bone]&~5u) return false;
        if (!bone) return true;
        const int parent=s->Constants->Parents.First[bone];
        if (parent>=bone) return false;
        bone=parent;
    }
}

// At the paid boundary take final already-evaluated world rows, including
// animated models with no pending update. Never run a lazy evaluator here.
// Validate the whole chain, since a parent can be camera-facing too.
template<class Model,class Writer>
void Observe(const Model& model,std::uint64_t root,Writer& tick,
             decltype(model.Before_Render) allowed_callback=nullptr) noexcept {
    const auto* skeleton=model.Skeleton;
    if (!root || !skeleton || (model.Flags[0]&0x20) ||
        (model.Before_Render && model.Before_Render!=allowed_callback) ||
        model.Mode>1 || (model.Mode && !model.ClipA) || skeleton->Animation ||
        !skeleton->Constants || skeleton->Count<=0 || unsigned(skeleton->Count)>bone_limit) return;
    const auto children=Count(model.Children);
    const auto mesh_table=collision_children::mesh_table.load(std::memory_order_relaxed);
    if (!mesh_table || !children || children>child_limit) return;
    const auto n=unsigned(skeleton->Count);
    const auto& matrices=skeleton->Matrices[0];
    const auto& parents=skeleton->Constants->Parents;
    if (Count(matrices)<n || Count(skeleton->Flags)<n || Count(parents)<n ||
        std::memcmp(model.Transform,matrices.First,sizeof model.Transform)) return;
    bool valid[bone_limit];
    unsigned built=0;
    for (unsigned i=0;i<children;++i) {
        const auto& binding=model.Children.First[i];
        const auto index=unsigned(binding.Bone);
        const auto* child=binding.Object;
        if (!child || index>=n) continue;
        void** table;
        std::memcpy(&table,child,sizeof table);
        if (table!=mesh_table || child->Parent!=&model || (child->Flags[1]&(2u|8u))) continue;
        for (;built<=index;++built) {
            const auto parent=unsigned(parents.First[built]);
            valid[built]=!(skeleton->Flags.First[built]&~5u) && (!built || (parent<built && valid[parent]));
        }
        if (!valid[index] || std::memcmp(child->Transform,matrices.First+index,sizeof child->Transform)) continue;
        bool finite=true;
        for (float x:child->Transform) finite &= std::isfinite(x);
        if (finite) tick.Child(child->Transform,&model,root,binding.Bone);
    }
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
