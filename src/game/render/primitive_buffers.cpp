#include "primitive_buffers.hpp"
#include "draw_profile.hpp"
#include "frame_upload.hpp"
#include "frame_tape.hpp"
#include "sky_fetch.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <bit>
#include <new>
#include <stdexcept>
#include <utility>

namespace engine::graphics {
namespace {
template<class T> T* Allocate() {return ::new(foundation::Allocate(sizeof(T))) T{};}
template<class T> void Free(T* p) noexcept {if(p){p->~T();foundation::Deallocate_Sized(p,sizeof(T));}}
template<class Pool> void Destroy_Pool(Pool* pool) noexcept {
    if(!pool)return;
    for(auto* p=pool->Buffers.First;p!=pool->Buffers.Last;++p){
        if constexpr(std::is_same_v<Pool,Primitive_Index_Pool>)Destroy_Dynamic_Index_Buffer(*p);
        else Destroy_Dynamic_Vertex_Buffer(*p);
    }
    if(pool->Buffers.First)game_stl::Deallocate_Bytes(pool->Buffers.First,
        static_cast<std::uint64_t>(pool->Buffers.End-pool->Buffers.First)*sizeof(void*));
    Free(pool);
}
struct Owner {
    void* Vertex24=nullptr;
    void* Vertex36=nullptr;
    void* Indices=nullptr;
    void* IndexPool=nullptr;
    void* VertexPool24=nullptr;
    void* VertexPool36=nullptr;
    void Clear() noexcept {
        Destroy_Dynamic_Vertex_Buffer(Vertex24);Vertex24=nullptr;
        Destroy_Dynamic_Vertex_Buffer(Vertex36);Vertex36=nullptr;
        Destroy_Dynamic_Index_Buffer(Indices);Indices=nullptr;
        Destroy_Pool(static_cast<Primitive_Index_Pool*>(IndexPool));IndexPool=nullptr;
        Destroy_Pool(static_cast<Primitive_Vertex_Pool*>(VertexPool24));VertexPool24=nullptr;
        Destroy_Pool(static_cast<Primitive_Vertex_Pool*>(VertexPool36));VertexPool36=nullptr;
    }
    ~Owner(){Clear();}
};
Owner& State(){static Owner owner;return owner;}
std::int32_t Add(std::int32_t a,std::int32_t b) noexcept {
    return std::bit_cast<std::int32_t>(std::uint32_t(a)+std::uint32_t(b));
}
template<class Pool> void Reset(Pool* pool) noexcept {
    if(!pool)return;
    pool->Current=0;pool->Locked=nullptr;pool->Count=0;pool->Offset=0;pool->Cursor=0;
    // The original leaves End and reserved padding intact.
    for(auto* p=pool->Buffers.First;p!=pool->Buffers.Last;++p)if(*p)(*p)->Discard=1;
}
template<class Pool> std::int32_t Lock_Pool(Pool* pool,std::int32_t count,unsigned stride,std::int32_t* output,bool batch=false) {
    *output=-1;
    if(!pool || count<0 || count>65535 || pool->Current<0 || pool->Offset<0)return -1;
    const bool next=std::int64_t(pool->Offset)+count>=65535;
    if(next && pool->Current==INT32_MAX)return -1;
    const auto current=pool->Current+(next?1:0);
    const auto offset=next?0:pool->Offset;
    auto& buffers=pool->Buffers;
    // A full-capacity first request also crosses the strict original boundary.
    // Populate every intervening slot rather than indexing past an empty list.
    while(!buffers.First || current>=buffers.Last-buffers.First){
        const auto size=buffers.First?buffers.Last-buffers.First:0;
        const auto capacity=buffers.First?buffers.End-buffers.First:0;
        if(size==capacity)foundation::Reallocate_Qwords(&buffers,capacity?capacity+capacity/2+1:1);
        if constexpr(std::is_same_v<Pool,Primitive_Index_Pool>){
            auto* buffer=Allocate<Dynamic_Index_Buffer>();Construct_Dynamic_Index_Buffer(buffer);
            if(!buffer->Buffer){Destroy_Dynamic_Index_Buffer(buffer);return -1;}
            *buffers.Last++=buffer;
        }else{
            auto* buffer=Allocate<Dynamic_Vertex_Buffer>();
            if(stride==24)Construct_Dynamic_Vertex_24(buffer,pool->Format);
            else Construct_Dynamic_Vertex_36(buffer,pool->Format);
            if(!buffer->Buffer){Destroy_Dynamic_Vertex_Buffer(buffer);return -1;}
            *buffers.Last++=buffer;
        }
    }
    auto* buffer=buffers.First[current];void* locked;
    if constexpr(std::is_same_v<Pool,Primitive_Index_Pool>)locked=Lock_Dynamic_Index_Buffer(buffer,count);
    else if(batch && stride==24)locked=Lock_Batch_Vertex_24(buffer,count);
    else locked=stride==24?Lock_Dynamic_Vertex_24(buffer,count):Lock_Dynamic_Vertex_36(buffer,count);
    if(!locked)return -1;
    pool->Current=current;pool->Offset=offset;pool->Locked=locked;
    pool->Count=count;pool->End=offset+count;pool->Cursor=0;
    *output=current;return current;
}
template<class Pool> std::uint32_t Advance(Pool* pool,std::int32_t count,void** output,std::int32_t* offset,unsigned stride) {
    if(!pool || !pool->Locked){*output=nullptr;*offset=-1;return UINT32_MAX;}
    // Signed cursor extension and modulo-32-bit counters match the recovered
    // helpers, including callers that deliberately walk a cursor backwards.
    *output=static_cast<unsigned char*>(pool->Locked)+std::ptrdiff_t(pool->Cursor)*stride;
    *offset=pool->Offset;
    pool->Cursor=Add(pool->Cursor,count);pool->Offset=Add(pool->Offset,count);
    return static_cast<std::uint32_t>(*offset);
}
template<class Pool> HRESULT Unlock(Pool* pool,bool abort=false,bool batch=false) noexcept {
    if(!pool || !pool->Locked || !pool->Buffers.First || pool->Current<0 || pool->Current>=pool->Buffers.Last-pool->Buffers.First)return D3DERR_INVALIDCALL;
    // Unlock invalidates the CPU mapping, including any staged scratch.
    // The command's range metadata remains available to the draw pass.
    const auto* released=std::exchange(pool->Locked,nullptr);
    if (auto* tape=frames::capturing; tape && tape->sky_uploads && (abort || pool->Cursor!=pool->Count))
        tape->sky_uploads->invalid=true;
    if(abort && frames::Discard_Upload(pool->Buffers.First[pool->Current]->Buffer))return S_OK;
    if constexpr(std::is_same_v<Pool,Primitive_Index_Pool>)return Unlock_Dynamic_Index_Buffer(pool->Buffers.First[pool->Current]);
    else if(batch && !abort && pool->Count==pool->Cursor)
        return Unlock_Batch_Vertex_24(pool->Buffers.First[pool->Current],released);
    else return Unlock_Dynamic_Vertex_Buffer(pool->Buffers.First[pool->Current]);
}
}
void* Primitive_Buffer_Slot(unsigned slot) noexcept {
    auto& s=State();switch(slot){
    case 0x48:return &s.Vertex24;case 0x50:return &s.Vertex36;case 0x60:return &s.Indices;
    case 0x68:return &s.IndexPool;case 0x70:return &s.VertexPool24;case 0x78:return &s.VertexPool36;
    default:return nullptr;}
}
Dynamic_Vertex_Buffer* Primitive_Vertex_24() noexcept {return static_cast<Dynamic_Vertex_Buffer*>(State().Vertex24);}
Dynamic_Vertex_Buffer* Primitive_Vertex_36() noexcept {return static_cast<Dynamic_Vertex_Buffer*>(State().Vertex36);}
Dynamic_Index_Buffer* Primitive_Indices() noexcept {return static_cast<Dynamic_Index_Buffer*>(State().Indices);}
// A zero-pass effect already unmapped this range. Advance it as the
// final draw would, without binding the buffer or issuing a draw.
void Discard_Unused_Indices(const void* source,std::int32_t count) noexcept {
    auto* current=Primitive_Indices();
    if(current && current==source && count>0 && current->Pending==count) {
        current->Position=Add(current->Position,count);
        current->Pending=0;
    }
}
Primitive_Index_Pool* Primitive_Index_Buffers() noexcept {return static_cast<Primitive_Index_Pool*>(State().IndexPool);}
Primitive_Vertex_Pool* Primitive_Vertex_Buffers_24() noexcept {return static_cast<Primitive_Vertex_Pool*>(State().VertexPool24);}
Primitive_Vertex_Pool* Primitive_Vertex_Buffers_36() noexcept {return static_cast<Primitive_Vertex_Pool*>(State().VertexPool36);}
void Initialize_Primitive_Buffers() {
    Owner fresh;
    fresh.Vertex24=Allocate<Dynamic_Vertex_Buffer>();Construct_Dynamic_Vertex_24(fresh.Vertex24,0x142);
    fresh.Vertex36=Allocate<Dynamic_Vertex_Buffer>();Construct_Dynamic_Vertex_36(fresh.Vertex36,0x152);
    fresh.Indices=Allocate<Dynamic_Index_Buffer>();Construct_Dynamic_Index_Buffer(fresh.Indices);
    if(!static_cast<Dynamic_Vertex_Buffer*>(fresh.Vertex24)->Buffer || !static_cast<Dynamic_Vertex_Buffer*>(fresh.Vertex36)->Buffer || !static_cast<Dynamic_Index_Buffer*>(fresh.Indices)->Buffer)
        throw std::runtime_error("Cannot create primitive render buffers");
    fresh.IndexPool=Allocate<Primitive_Index_Pool>();
    auto* narrow=Allocate<Primitive_Vertex_Pool>();fresh.VertexPool24=narrow;narrow->Format=0x142;
    auto* wide=Allocate<Primitive_Vertex_Pool>();fresh.VertexPool36=wide;wide->Format=0x152;
    auto& s=State();std::swap(s.Vertex24,fresh.Vertex24);std::swap(s.Vertex36,fresh.Vertex36);
    std::swap(s.Indices,fresh.Indices);std::swap(s.IndexPool,fresh.IndexPool);
    std::swap(s.VertexPool24,fresh.VertexPool24);std::swap(s.VertexPool36,fresh.VertexPool36);
}
void Release_Primitive_Buffers() noexcept {State().Clear();}
void Reset_Primitive_Index_Pool(void* storage) noexcept {Reset(static_cast<Primitive_Index_Pool*>(storage));}
void Reset_Primitive_Pools() noexcept {Reset(Primitive_Index_Buffers());Reset(Primitive_Vertex_Buffers_24());Reset(Primitive_Vertex_Buffers_36());}
void Reset_Primitive_Buffer_Ranges() noexcept {
    if(auto* p=Primitive_Vertex_24())p->Discard=1;
    if(auto* p=Primitive_Vertex_36())p->Discard=1;
    if(auto* p=Primitive_Indices())p->Discard=1;
    if(auto* p=Existing_Shared_Vertex_32())p->Discard=1;
    Reset_Primitive_Pools();
}
std::uint32_t Lock_Primitive_Indices(std::int32_t count,std::int32_t* index){return static_cast<std::uint32_t>(Lock_Pool(Primitive_Index_Buffers(),count,2,index));}
void Lock_Primitive_Vertex_24(std::int32_t count,std::int32_t* index){Lock_Pool(Primitive_Vertex_Buffers_24(),count,24,index);}
std::int32_t Lock_Primitive_Vertex_36(std::int32_t count,std::int32_t* index){return Lock_Pool(Primitive_Vertex_Buffers_36(),count,36,index);}
std::uint32_t Advance_Primitive_Indices(std::int32_t count,void** output,std::int32_t* offset){return Advance(Primitive_Index_Buffers(),count,output,offset,2);}
std::uint32_t Advance_Primitive_Vertex_24(std::int32_t count,void** output,std::int32_t* offset){return Advance(Primitive_Vertex_Buffers_24(),count,output,offset,24);}
std::uint32_t Advance_Primitive_Vertex_36(std::int32_t count,void** output,std::int32_t* offset){return Advance(Primitive_Vertex_Buffers_36(),count,output,offset,36);}
HRESULT Unlock_Primitive_Indices() noexcept {return Unlock(Primitive_Index_Buffers());}
HRESULT Unlock_Primitive_Vertex_24() noexcept {return Unlock(Primitive_Vertex_Buffers_24());}
HRESULT Unlock_Primitive_Vertex_36() noexcept {return Unlock(Primitive_Vertex_Buffers_36());}
void Commit_Primitive_Buffer_Ranges(game_stl::Vector<void*>& listeners,void* argument,std::int32_t count24,std::int32_t count36,std::int32_t count_index) {
    if(listeners.First==listeners.Last)return;
    std::int32_t narrow=-1,wide=-1,indices=-1;
    struct Locks {
        bool Narrow=false,Wide=false,Indices=false,Completed=false;
        ~Locks(){
            Draw_Profile::Span timer(Draw_Profile::Unlock);
            if(Narrow)Unlock(Primitive_Vertex_Buffers_24(),!Completed,true);
            if(Wide)Unlock(Primitive_Vertex_Buffers_36(),!Completed);
            if(Indices)Unlock(Primitive_Index_Buffers(),!Completed);
            if(!Completed)Reset_Primitive_Pools();
        }
    } locks;
    {
        Draw_Profile::Span timer(Draw_Profile::Lock);
        if(count24>0){Lock_Pool(Primitive_Vertex_Buffers_24(),count24,24,&narrow,true);if(narrow<0)throw std::runtime_error("Cannot lock primitive vertex24 range");locks.Narrow=true;}
        if(count36>0){Lock_Primitive_Vertex_36(count36,&wide);if(wide<0)throw std::runtime_error("Cannot lock primitive vertex36 range");locks.Wide=true;}
        if(count_index>0){Lock_Primitive_Indices(count_index,&indices);if(indices<0)throw std::runtime_error("Cannot lock primitive index range");locks.Indices=true;}
    }
    Draw_Profile::Batch(listeners.Last-listeners.First,count24,count36,count_index);
    Draw_Profile::Span timer(Draw_Profile::Fill);
    for(auto* p=listeners.First;p!=listeners.Last;++p){
        auto* listener=*p;
        using Fill=void(*)(void*,void*,std::int32_t,std::int32_t,std::int32_t);
        reinterpret_cast<Fill>((*static_cast<void***>(listener))[3])(listener,argument,narrow,wide,indices);
    }
    locks.Completed=true;
}
REIMPL_REPLACE(0x1401801e0,engine::graphics::Lock_Primitive_Indices);
REIMPL_REPLACE(0x140180310,engine::graphics::Lock_Primitive_Vertex_24);
REIMPL_REPLACE(0x140180460,engine::graphics::Lock_Primitive_Vertex_36);
REIMPL_REPLACE(0x1401802b0,engine::graphics::Advance_Primitive_Indices);
REIMPL_REPLACE(0x1401803f0,engine::graphics::Advance_Primitive_Vertex_24);
REIMPL_REPLACE(0x140180540,engine::graphics::Advance_Primitive_Vertex_36);
REIMPL_REPLACE(0x140180430,engine::graphics::Unlock_Primitive_Vertex_24);
REIMPL_REPLACE(0x1401855a0,engine::graphics::Reset_Primitive_Index_Pool);
}
