#pragma once
#include "transform_state.hpp"
#include "skin_program.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace engine::graphics::skin_inputs {
// ABI views used by both ordinary D3DX and alternate register binding.
struct Source {std::byte Pad[8];std::int32_t Count;std::byte PadC[0x34];float (*Rows)[12];};
struct Indices {std::byte Pad[8];std::int32_t* Values;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Source,Rows)==0x40 && offsetof(Indices,Values)==8 && offsetof(Indices,Count)==0x10);

// A frame owns these numeric arrays. Descriptors use offsets. Repeated
// indices and the unused-looking row zero are part of the authored data.
struct Range {
    unsigned first=0,rows=0,offset=0,count=0;
    bool paid=false;
};
struct Pool {
    static constexpr unsigned row_limit=32768,index_limit=65536;
    float matrices[row_limit][12];
    std::int32_t indices[index_limit];
};
struct Builder {
    unsigned rows=0,indices=0,tasks=0,shared=0;
    const Source* last=nullptr;
    const void* prior_rows=nullptr;
    Range prior{};
    template<class Copy=std::nullptr_t>
    bool Add(Pool& pool,const Source& source,const Indices& list,Range& result,Copy copy=nullptr,
             const std::int32_t* order=nullptr) noexcept {
        if (!source.Rows || source.Count<=0 || source.Count>256 ||
            !list.Values || list.Count<=0 || list.Count>256 ||
            unsigned(list.Count)>list.Capacity || unsigned(list.Count)>Pool::index_limit-indices) return false;
        // Only Index::Find_Order can supply a tick catalogue order. The
        // live list remains an ACT identity token for the original binder.
        const auto* values=order ? order : list.Values;
        for (int i=0;i<list.Count;++i)
            if (values[i]<0 || values[i]>=source.Count) return false;
        // The entire builder runs once on ACT without entering callbacks.
        // Nothing is shared across collections, including on the same tick.
        const bool reuse=&source==last && prior_rows==source.Rows && prior.rows==unsigned(source.Count);
        const auto n=unsigned(source.Count);
        if (!reuse && n>Pool::row_limit-rows) return false;
        result={reuse ? prior.first : rows,n,indices,unsigned(list.Count)};
        if (!reuse) {
            if constexpr (!std::is_same_v<Copy,std::nullptr_t>) result.paid=copy(pool.matrices+rows);
            if (!result.paid) std::memcpy(pool.matrices+rows,source.Rows,n*48);
            rows+=n;
        } else { ++shared; result.paid=prior.paid; }
        std::memcpy(pool.indices+indices,values,list.Count*sizeof(std::int32_t));
        indices+=list.Count;
        ++tasks;
        last=&source;
        prior_rows=source.Rows;
        prior=result;
        return true;
    }
};
struct Prepared {
    const skin_program::Program* program=nullptr;
    const float* expanded=nullptr;
    const float* packed=nullptr;
    explicit operator bool() const noexcept { return program!=nullptr; }
};
struct Binding {
    Prepared prepared{};
    bool gathered=false;
    inline static thread_local Binding* active=nullptr;
    Binding* outer=active;
    Transform_State* bound=nullptr;
    void* saved_owner=nullptr;
    void* saved_indices=nullptr;
    std::uint8_t saved_use=0;
    // Compare the original ABI operands as opaque tokens only. The shared
    // Transform_State must never retain a pointer into temporary storage.
    const void* skeleton;
    const void* mesh;
    Source source{};
    Indices indices{};
    unsigned* reads;
    bool written=false;
    static void Wrote(const Transform_State& state,int count) noexcept {
        auto* b=active;
        if (b && b->bound==&state)
            b->written=state.Use_Indices && b->Matches(state.Context,state.Other_Context) &&
                       count>0 && b->indices.Count==count;
    }
    Binding(Pool* pool,Range range,const void* owner,const void* list,unsigned* counter) noexcept :
        skeleton(owner),mesh(list),reads(counter) {
        if (outer) {
            auto& state=*outer->bound;
            saved_owner=state.Context;
            saved_indices=state.Other_Context;
            saved_use=state.Use_Indices;
        }
        active=nullptr;
        if (!pool || !range.count || !owner || !list) return;
        source.Count=int(range.rows);
        source.Rows=pool->matrices+range.first;
        indices.Count=int(range.count);
        indices.Capacity=range.count;
        indices.Values=pool->indices+range.offset;
    }
    bool Matches(const void* owner,const void* list) const noexcept {
        return source.Rows && skeleton==owner && mesh==list;
    }
    void Activate(Transform_State& state,void* list) noexcept {
        if (!Matches(state.Context,list)) return;
        state.Other_Context=list;
        state.Use_Indices=1;
        bound=&state;
        active=this;
    }
    Binding(const Binding&)=delete;
    ~Binding() {
        if (outer) {
            // Even a draw of the very same mesh can replace shared uploads
            // with another pose. Rebuild on the next outer binding.
            auto& state=*outer->bound;
            state.Context=saved_owner;
            state.Other_Context=saved_indices;
            state.Use_Indices=saved_use;
            state.Dirty_Transforms=1;
            outer->written=false;
        }
        active=outer;
    }
    static void Resolve(Source*& owner,Indices*& list) noexcept {
        auto* b=active;
        if (!b || b->skeleton!=owner || b->mesh!=list) return;
        owner=&b->source;
        list=&b->indices;
        if (b->reads) ++*b->reads;
    }
};

// Use the same persistent output storage as the ABI paths. Neither a
// returned D3DX pointer nor a global cache references a frame allocation.
inline void* Pointers(Transform_State& state,bool draw) noexcept {
    auto* source=static_cast<Source*>(state.Context);
    auto* indices=static_cast<Indices*>(state.Other_Context);
    if (draw && state.Use_Indices) Binding::Resolve(source,indices);
    if (!source || source->Count<0 || source->Count>256) return nullptr;
    const auto count=source->Count;
    if (count && (!source->Rows || !state.Upload)) return nullptr;
    if (state.Dirty_Transforms) {
        for (int i=0;i<count;++i) {
            auto* dest=reinterpret_cast<float*>(state.Upload[i]);
            for (unsigned row=0;row<4;++row) {
                for (unsigned col=0;col<3;++col) dest[row*4+col]=source->Rows[i][col*4+row];
                dest[row*4+3]=row==3 ? 1.f : 0.f;
            }
        }
        state.Dirty_Transforms=0;
    }
    if (state.Use_Indices && indices) {
        if (indices->Count<0 || indices->Count>256 || (indices->Count && !indices->Values)) return nullptr;
        for (int i=0;i<indices->Count;++i) {
            const auto index=indices->Values[i];
            if (index<0 || index>=count) return nullptr;
            state.Pointers[i]=state.Upload+index;
        }
    } else for (int i=0;i<count;++i) state.Pointers[i]=state.Upload+i;
    return state.Pointers;
}
inline std::uint8_t* Copy(Transform_State& state,std::int32_t* count,
                          std::uint8_t (&output)[256*48],bool draw) noexcept {
    auto* indices=static_cast<Indices*>(state.Other_Context);
    if (!indices) return output;
    auto* source=static_cast<Source*>(state.Context);
    if (draw && state.Use_Indices) Binding::Resolve(source,indices);
    if (indices->Count<0 || indices->Count>256 || !source ||
        (indices->Count && (!indices->Values || !source->Rows))) return nullptr;
    if (auto* b=Binding::active; draw && b && b->bound==&state && state.Use_Indices &&
        source==&b->source && indices==&b->indices && b->prepared &&
        b->prepared.program->count==unsigned(indices->Count) && indices->Count<=85) {
        // Preserve the ABI scratch lifetime even for an off-thread gather.
        std::memcpy(output,b->prepared.expanded,indices->Count*48);
        if (count) *count=indices->Count;
        b->gathered=true;
        return output;
    }
    for (int i=0;i<indices->Count;++i) {
        const auto index=indices->Values[i];
        if (index<0 || index>=source->Count) return nullptr;
        std::memcpy(output+i*48,source->Rows[index],48);
    }
    if (count) *count=indices->Count;
    return output;
}
}
