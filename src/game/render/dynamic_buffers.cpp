#include "dynamic_buffers.hpp"
#include "primitive_buffers.hpp"
#include "overlay_snapshot.hpp"
#include "frame_handoff.hpp"
#include "frame_upload.hpp"
#include "sky_fetch.hpp"
#include "view_upload.hpp"
#include "upload_sequence.hpp"
#include <cstring>
#include <cstdio>
#include <memory>
#include <new>
#include <wrl/client.h>
#include "diagnostic_names.hpp"
#include "render_statistics.hpp"
#include "device.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <bit>
namespace engine::graphics {
namespace {
std::int32_t Add(std::int32_t a,std::int32_t b) noexcept {return std::bit_cast<std::int32_t>(std::uint32_t(a)+std::uint32_t(b));}
void Report(HRESULT status) noexcept {
    if(FAILED(status)){OutputDebugStringA(Diagnostic_Name(status));OutputDebugStringA("\n");}
}
thread_local frames::Upload_Sequence upload_sequence;
// A sky-layer write can establish a stream for the rest of the body.
// It must never authorize an append when sampling just the world.
thread_local frames::Upload_Sequence body_uploads;
void Created_Buffer(const void* buffer) noexcept {
    if(buffer && frames::Recording() && frames::capturing->offer)
        upload_sequence.Created(frames::Serial(),buffer);
    if(buffer && frames::Recording() && frames::capturing->body.open)
        body_uploads.Created(frames::Serial(),buffer);
}
void* Construct_Vertex(void* storage,std::uint32_t format,std::uint32_t bytes) {
    auto* state=static_cast<Dynamic_Vertex_Buffer*>(storage);
    state->Format=format;state->Buffer=nullptr;state->Capacity=0;
    state->Position=0;state->Pending=0;state->Discard=0;
    const auto status=Device()?Device()->CreateVertexBuffer(bytes,D3DUSAGE_DYNAMIC|D3DUSAGE_WRITEONLY,format,D3DPOOL_DEFAULT,&state->Buffer,nullptr):D3DERR_INVALIDCALL;
    if(SUCCEEDED(status))Created_Buffer(state->Buffer);
    state->Capacity=0xffff;Report(status);return state;
}
// Keep caller-visible writes separate from the tape until Unlock. Several
// streams can be mapped together (VB24, VB36, IB16), and an unrelated
// callback may have to flush and retire the tape during a fill. A staged
// range owns no D3D lock and never crosses a thread boundary.
struct Mapping {
    const void* buffer;
    UINT offset, bytes;
    DWORD flags;
    std::byte* data;
    frames::Quad_Fill fill;
};
thread_local Mapping mappings[8]{};
// Staging survives a recording barrier during a native fill. Range offsets
// are relative to this mapping and have no meaning on another buffer.
thread_local std::unique_ptr<effects::Ranges> ranges[std::size(mappings)];
Mapping* Find_Mapping(const void* buffer) noexcept {
    for(auto& item:mappings)if(item.buffer==buffer)return &item;
    return nullptr;
}

template<class Buffer>
HRESULT Map_Upload(Buffer* buffer,UINT offset,UINT bytes,DWORD flags,void** output) noexcept {
    if(!buffer)return D3DERR_INVALIDCALL;
    if(Find_Mapping(buffer)){
        frames::Barrier("nested_dynamic_lock");
        return D3DERR_INVALIDCALL;
    }
    // Zero means through the end of the buffer, not an empty tape upload.
    // Large special-purpose buffers use the same synchronous path.
    if(frames::Recording() && bytes && bytes<=65535u*36u){
        if(auto* slot=Find_Mapping(nullptr)){
            if(auto* data=new(std::nothrow) std::byte[bytes]){
                if (auto& table=ranges[slot-mappings]) table->Reset();
                *slot={buffer,offset,bytes,flags,data,{}};
                *output=data;
                return S_OK;
            }
        }
        frames::Barrier("dynamic_scratch_full");
    } else frames::Barrier("direct_dynamic_lock");
    ++frames::body_revision;
    return buffer->Lock(offset,bytes,output,flags);
}

// Recorded uploads always report to the active display. An exhausted
// arena executes inline after draining the prefix, outside any display.
template<class Buffer>
struct Upload_Command {
    static constexpr auto sky_command=frames::Tape::Sky_Kind::Upload;
    Microsoft::WRL::ComPtr<Buffer> buffer;
    UINT offset,bytes;
    DWORD flags;
    effects::Batch batch;
    const void* frozen;
    std::unique_ptr<std::byte[]> adopted;
    bool shared=false;
    unsigned sky_ordinal=0;
    HRESULT Run(frames::Tape::Result* stats) const noexcept {
        return frames::view_upload::Replay(buffer.Get(),offset,bytes,flags,
            adopted ? adopted.get() : frozen,batch,stats,shared);
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9*) const noexcept {
        auto& stream=out.result.sky_sorted;
        if (!sky_ordinal || !stream.ready || frames::Tape::Playback::In_Range()) return Run(&out.result);
        if (sky_ordinal!=stream.completed+1 || sky_ordinal>stream.uploads) return D3DERR_INVALIDCALL;
        const auto hr=Run(&out.result);
        if (SUCCEEDED(hr)) ++stream.completed;
        return hr;
    }
    HRESULT operator()(IDirect3DDevice9*) const noexcept { return Run(nullptr); }
};

template<class Command>
HRESULT Record_Upload(const char* method,const void* frozen,unsigned bytes,effects::Batch batch,
                      unsigned styles,Command&& command) noexcept {
    auto* tape=frames::capturing;
    // A failed reservation drains an unsealed prefix. Only a completed
    // program can ever consult this entry or credit its successful unlock.
    if (tape && tape->sky_uploads) {
        constexpr bool index=std::is_same_v<Command,Upload_Command<IDirect3DIndexBuffer9>>;
        static_assert(index || std::is_same_v<Command,Upload_Command<IDirect3DVertexBuffer9>>);
        command.sky_ordinal=tape->sky_uploads->Add(command.buffer.Get(),frozen,tape->count+1,
            command.offset,bytes,command.flags,index);
    }
    const auto hr=frames::Record(method,std::forward<Command>(command));
    if (!tape || frames::capturing!=tape) ++frames::body_revision;
    // Record can flush and execute inline. In that case an adopted payload
    // dies with the closure and must never enter the index.
    if (SUCCEEDED(hr) && tape && frames::capturing==tape)
        frames::view_upload::Index::Offer(*tape,frozen,bytes,batch,styles);
    return frames::Check_Submission(hr);
}

template<class Buffer>
HRESULT End_Upload(Buffer* buffer,const char* method,const void* released=nullptr) noexcept {
    if(!buffer)return D3DERR_INVALIDCALL;
    auto* slot=Find_Mapping(buffer);
    if(!slot){
        // A callback can finish a native lock begun outside this pass.
        // Identify its caller once per buffer type for isolated replay runs.
        static thread_local bool reported=false;
        if (frames::Recording() && !reported) {
            reported=true;
            void* stack[12]{};
            const auto depth=CaptureStackBackTrace(0,12,stack,nullptr);
            const auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
            std::fprintf(stderr,"Fork native unlock method=%s sync=%u rvas=",method,frames::capturing->frame);
            for (unsigned i=0;i<depth;++i)
                std::fprintf(stderr,"%llx,",static_cast<unsigned long long>(reinterpret_cast<std::uintptr_t>(stack[i])-base));
            std::fputc('\n',stderr);
        }
        frames::Barrier("direct_dynamic_unlock");
        ++frames::body_revision;
        return buffer->Unlock();
    }
    const auto offset=slot->offset,bytes=slot->bytes;
    auto flags=slot->flags;
    if(auto* tape=frames::capturing) {
        tape->uploaded=true;
        if(tape->offer) {
            using Action=frames::Upload_Sequence::Action;
            const auto action=(flags==D3DLOCK_DISCARD || flags==D3DLOCK_NOOVERWRITE)
                ? upload_sequence.Commit(tape->serial,buffer,offset,bytes,flags==D3DLOCK_DISCARD) : Action::Reject;
            if(action==Action::Reject) tape->Reject_Reuse("upload_order");
            else if(action==Action::Discard) flags=D3DLOCK_DISCARD;
        }
        if(tape->body.open) {
            using Action=frames::Upload_Sequence::Action;
            const auto action=(flags==D3DLOCK_DISCARD || flags==D3DLOCK_NOOVERWRITE)
                ? body_uploads.Commit(tape->serial,buffer,offset,bytes,flags==D3DLOCK_DISCARD) : Action::Reject;
            if(action==Action::Reject) {
                if(!tape->body.veto) tape->body.veto="upload_order";
            } else {
                if(action==Action::Discard) flags=D3DLOCK_DISCARD;
                ++tape->body.uploads;
            }
        }
    }
    const auto* staged=ranges[slot-mappings].get();
    const auto count=staged ? staged->count : 0u;
    const auto metadata=staged ? staged->Bytes() : 0;
    auto* data=slot->data;
    const auto* packet=frames::capturing;
    const bool transfer=packet && released==data &&
        slot->fill.Matches(buffer,released,bytes,packet->serial,packet->generation);
    *slot={};
    std::unique_ptr<std::byte[]> scratch(data);
    const auto styles=staged ? staged->used : 0u;
    if (auto* tape=frames::capturing; tape && tape->view_open) {
        if (tape->sky_uploads) tape->sky_uploads->invalid=true;
        auto share=[&](const void* frozen,effects::Batch batch) noexcept {
            return tape->Push(method,Upload_Command<Buffer>{buffer,offset,bytes,flags,batch,frozen,{},true});
        };
        if (frames::view_upload::Index::Share(*tape,data,bytes,staged,share))
            return frames::Check_Submission(S_OK);
    }
    // Only complete pooled quad fills can transfer a CPU allocation.
    // The pool invalidated Locked before entering this function, and the
    // thread-local mapping was detached above. Recorded commands retain
    // these bytes through GPU retirement. Direct ABI locks still copy.
    if(transfer && count && bytes>=65536 && frames::Recording() && frames::capturing->Admit_Upload(bytes)){
        if(auto* storage=frames::Reserve(metadata)){
            const auto batch=staged->Freeze(storage);
            return Record_Upload(method,data,bytes,batch,styles,
                Upload_Command<Buffer>{buffer,offset,bytes,flags,batch,nullptr,std::move(scratch)});
        }
    }
    if(frames::Recording()){
        if(auto* storage=frames::Reserve(metadata+bytes)){
            const auto batch=staged ? staged->Freeze(storage) : effects::Batch{};
            auto* frozen=static_cast<std::byte*>(storage)+metadata;
            std::memcpy(frozen,data,bytes);
            // Record either owns the range or executes inline before the
            // arena is recycled. Only the native buffer survives the fill.
            return Record_Upload(method,frozen,bytes,batch,styles,
                Upload_Command<Buffer>{buffer,offset,bytes,flags,batch,frozen,{}});
        }
    }
    // A barrier or a full arena disarmed capture after the CPU lock.
    frames::Barrier("interrupted_dynamic_upload");
    ++frames::body_revision;
    return frames::Check_Submission(frames::view_upload::Replay(buffer,offset,bytes,flags,data,staged ? staged->View() : effects::Batch{},nullptr));
}

void Cancel_Mapping(const void* buffer) noexcept {
    if(auto* slot=Find_Mapping(buffer)){
        frames::Barrier("release_during_dynamic_lock");
        delete[] slot->data;
        *slot={};
    }
}

template<class State> void* Lock(State& state,std::int32_t count,std::uint32_t stride,unsigned statistic,HRESULT* fault=nullptr) {
    auto& stats=Statistics();stats.Samples[stats.Index].Values[statistic]+=1.0f;
    if(state.Pending>0){state.Position=Add(state.Position,state.Pending);state.Pending=0;}
    // Retail D3D drivers may accept out-of-range locks after rounding their
    // allocation size. The engine must enforce its declared capacity itself.
    if(count<0 || state.Capacity<=0 || count>state.Capacity)return nullptr;
    const bool discard=state.Discard || state.Position<0 || state.Position>=state.Capacity || std::int64_t(state.Position)+count>=state.Capacity;
    const auto position=discard?0:state.Position;void* result=nullptr;
    const auto status=Map_Upload(state.Buffer,std::uint32_t(position)*stride,std::uint32_t(count)*stride,
                                 discard?D3DLOCK_DISCARD:D3DLOCK_NOOVERWRITE,&result);
    // The original returned an uninitialized output and advanced Pending even
    // when Lock failed. Return null and publish a range only after a real lock.
    if(FAILED(status) || !result) {
        // A successful native Lock with no mapping still owns an Unlock.
        const auto done=SUCCEEDED(status) ? state.Buffer->Unlock() : status;
        if(fault) *fault=FAILED(done) ? done : D3DERR_INVALIDCALL;
        return nullptr;
    }
    state.Position=position;state.Pending=Add(state.Pending,count);
    if(discard)state.Discard=0;
    return result;
}
struct Shared_Owner {
    Dynamic_Vertex_Buffer* Value=nullptr;
    ~Shared_Owner(){if(Value)Destroy_Dynamic_Vertex_Buffer(Value);}
};
Shared_Owner& Shared(){static Shared_Owner owner;return owner;}
}
namespace overlay {
namespace {
struct Upload {
    Microsoft::WRL::ComPtr<IDirect3DVertexBuffer9> buffer;
    const Input* inputs;
    unsigned count,offset;
    DWORD flags;
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9*) const noexcept {
        void* mapped=nullptr;
        const auto status=buffer->Lock(offset,count*96,&mapped,flags);
        if (FAILED(status)) return status;
        if (mapped) Expand(inputs,count,mapped);
        const auto unlocked=buffer->Unlock();
        if (!mapped) return FAILED(unlocked) ? unlocked : D3DERR_INVALIDCALL;
        if (SUCCEEDED(unlocked)) {
            ++out.result.overlay.submitted;
            out.result.overlay.quads+=count;
        }
        return unlocked;
    }
};
}

namespace {
struct Stream_Upload {
    Microsoft::WRL::ComPtr<IDirect3DVertexBuffer9> vertices;
    Microsoft::WRL::ComPtr<IDirect3DIndexBuffer9> indices;
    const Tile* tiles;
    unsigned count,vo,io,nv,ni,fans;
    DWORD vf,inf;
    template<bool vertex,class Buffer>
    HRESULT Fill(Buffer* buffer,unsigned offset,DWORD flags) const noexcept {
        const unsigned bytes=vertex ? nv*24 : ni*2;
        void* target=nullptr;
        const auto hr=buffer->Lock(offset,bytes,&target,flags);
        if (FAILED(hr)) return hr;
        unsigned at=0,base=0;
        if (target) for (unsigned j=0;j<count;++j) {
            auto* dest=static_cast<std::byte*>(target)+at;
            const auto& tile=tiles[j];
            if constexpr (vertex) {
                tile.Vertices(dest);
                at+=tile.Vertex_Count()*24;
            } else {
                if (!tile.local) base=0;
                tile.Indices(dest,base);
                at+=tile.Index_Count()*2;
                base+=tile.Vertex_Count();
            }
        }
        const auto done=buffer->Unlock();
        return target || FAILED(done) ? done : D3DERR_INVALIDCALL;
    }
    HRESULT operator()(frames::Tape::Playback& out,IDirect3DDevice9*) const noexcept {
        const auto first=Fill<true>(vertices.Get(),vo,vf);
        if (FAILED(first)) return first;
        const auto second=Fill<false>(indices.Get(),io,inf);
        if (SUCCEEDED(second)) {
            out.result.overlay.fans+=fans;
            ++out.result.overlay.submitted;
            out.result.overlay.quads+=count;
        }
        return second;
    }
};
void Track_Body(frames::Tape& tape,const void* buffer,unsigned offset,unsigned bytes,DWORD& flags) noexcept {
    // Overlay expansion writes directly on graphics, outside Record_Upload.
    if (tape.sky_uploads) tape.sky_uploads->invalid=true;
    if (!tape.body.open) return;
    using Action=frames::Upload_Sequence::Action;
    const auto action=body_uploads.Commit(tape.serial,buffer,offset,bytes,flags==D3DLOCK_DISCARD);
    if (action==Action::Reject) {
        if (!tape.body.veto) tape.body.veto="upload_order";
    } else {
        if (action==Action::Discard) flags=D3DLOCK_DISCARD;
        ++tape.body.uploads;
    }
}
}

bool Map_Stream(Dynamic_Vertex_Buffer& vb,Dynamic_Index_Buffer& ib,int nv,int ni,void*& v,void*& i) noexcept {
    v=i=nullptr;
    auto fail=[](HRESULT hr) {
        frames::Barrier("overlay_lock");
        frames::Check_Submission(hr);
        return false;
    };
    // Never unwind a mapping owned by a caller. In particular a rejected
    // overlay publication may have seen a different stream still in use.
    if (!vb.Buffer || !ib.Buffer || nv<=0 || ni<=0 || nv>vb.Capacity || ni>ib.Capacity ||
        Find_Mapping(vb.Buffer) || Find_Mapping(ib.Buffer)) return fail(D3DERR_INVALIDCALL);
    HRESULT error=D3DERR_INVALIDCALL;
    auto* vertices=Lock(vb,nv,24,3,&error);
    if (!vertices) return fail(error);
    auto* indices=Lock(ib,ni,2,4,&error);
    if (!indices) {
        // Never issue a recorded upload of unwritten scratch. The next
        // reservation starts with a rename even if the aborted one wrapped.
        if (!frames::Discard_Upload(vb.Buffer)) {
            const auto status=vb.Buffer->Unlock();
            if (FAILED(status)) frames::Check_Submission(status);
        }
        vb.Pending=0;
        vb.Discard=1;
        return fail(error);
    }
    auto& stats=Statistics();
    stats.Samples[stats.Index].Values[0]+=float(nv);
    v=vertices;
    i=indices;
    return true;
}

bool Publish_Stream(Dynamic_Vertex_Buffer& vb,Dynamic_Index_Buffer& ib,const Tile* tiles,unsigned count) noexcept {
    auto* tape=frames::capturing;
    if (!tape) return false;
    auto& stats=tape->result.overlay;
    ++stats.offered;
    if (!vb.Buffer || !ib.Buffer) { ++stats.cold; return false; }
    if (!tiles || !count || vb.Pending || ib.Pending || vb.Capacity!=65535 || ib.Capacity!=65535 ||
        vb.Position<0 || ib.Position<0 || frames::Has_Open_Uploads() ||
        tape->offer || tape->view_open || tape->endpoint_open) {
        ++stats.unsafe;
        return false;
    }
    const unsigned v=vb.Discard ? 0 : vb.Position,i=ib.Discard ? 0 : ib.Position;
    if (count>16383) { ++stats.capacity; return false; }
    unsigned groups=0,nv=0,ni=0,fans=0;
    for (unsigned j=0;j<count;++j) {
        if (tiles[j].percent>100) { ++stats.unsafe; return false; }
        fans+=tiles[j].percent!=100;
        nv+=tiles[j].Vertex_Count();
        ni+=tiles[j].Index_Count();
        if (!tiles[j].local) ++groups;
        else if (!j || tiles[j].local!=tiles[j-1].local+1) { ++stats.unsafe; return false; }
    }
    if (v+nv>=65535 || i+ni>=65535) { ++stats.capacity; return false; }
    const auto before=tape->used;
    auto* frozen=static_cast<Tile*>(tape->Space(sizeof(Tile)*count));
    auto* cmd=frozen ? tape->Store("OverlayStream",Stream_Upload{vb.Buffer,ib.Buffer,frozen,count,v*24,i*2,nv,ni,fans,
        DWORD(vb.Discard ? D3DLOCK_DISCARD : D3DLOCK_NOOVERWRITE),
        DWORD(ib.Discard ? D3DLOCK_DISCARD : D3DLOCK_NOOVERWRITE)}) : nullptr;
    if (!cmd) { tape->used=before; ++stats.capacity; return false; }
    std::memcpy(frozen,tiles,sizeof(Tile)*count);
    Track_Body(*tape,vb.Buffer,cmd->vo,nv*24,cmd->vf);
    Track_Body(*tape,ib.Buffer,cmd->io,ni*2,cmd->inf);
    tape->uploaded=true;
    vb.Position=int(v+nv);
    ib.Position=int(i+ni);
    vb.Discard=ib.Discard=0;
    auto& totals=Statistics();
    auto* values=totals.Samples[totals.Index].Values;
    values[0]+=float(nv);
    values[3]+=1.f;
    values[4]+=1.f;
    ++stats.planned;
    stats.groups+=groups;
    return true;
}

// Reserve one contiguous append across texture and blend changes. Never
// move an existing group across a buffer boundary, rename mid-stream or
// advance a native cursor unless the complete command is already pinned.
bool Publish(Primitive_Vertex_Pool* pool,const Input* inputs,unsigned count) noexcept {
    auto* tape=frames::capturing;
    if (!tape) return false;
    auto& stats=tape->result.overlay;
    ++stats.offered;
    if (!pool || !pool->Buffers.First || pool->Current<0 ||
        pool->Current>=pool->Buffers.Last-pool->Buffers.First) {
        ++stats.cold;
        return false;
    }
    auto* state=pool->Buffers.First[pool->Current];
    if (!state || !state->Buffer) { ++stats.cold; return false; }
    if (!inputs || !count || count>16383 || pool->Locked || pool->Offset<0 ||
        state->Pending<0 || state->Capacity!=65535 || frames::Has_Open_Uploads() ||
        tape->offer || tape->view_open || tape->endpoint_open ||
        (state->Discard ? pool->Offset!=0 : std::int64_t(state->Position)+state->Pending!=pool->Offset)) {
        ++stats.unsafe;
        return false;
    }
    const int vertices=int(count*4);
    if (pool->Offset>=state->Capacity-vertices) { ++stats.capacity; return false; }
    const auto before=tape->used;
    auto* frozen=static_cast<Input*>(tape->Space(sizeof(Input)*count));
    const auto offset=unsigned(pool->Offset)*24;
    const DWORD flags=state->Discard ? D3DLOCK_DISCARD : D3DLOCK_NOOVERWRITE;
    auto* command=frozen ? tape->Store("OverlayUpload",Upload{state->Buffer,frozen,count,offset,flags}) : nullptr;
    if (!command) {
        tape->used=before;
        ++stats.capacity;
        return false;
    }
    std::memcpy(frozen,inputs,sizeof(Input)*count);
    tape->uploaded=true;
    Track_Body(*tape,state->Buffer,offset,count*96,command->flags);
    state->Position=pool->Offset;
    state->Pending=vertices;
    state->Discard=0;
    pool->Count=pool->Cursor=vertices;
    pool->End=pool->Offset+=vertices;
    auto& totals=Statistics();
    totals.Samples[totals.Index].Values[3]+=1.f;
    ++stats.planned;
    return true;
}
}
bool frames::Discard_Upload(const void* buffer) noexcept {
    if(!buffer)return false;
    auto* slot=Find_Mapping(buffer);
    if(!slot)return false;
    delete[] slot->data;
    *slot={};
    return true;
}
bool frames::Stage_Quads(void* output,unsigned count,float alpha,std::uint64_t epoch,const effects::Style* style) noexcept {
    if(!Recording() || !output || !count)return false;
    const auto address=reinterpret_cast<std::uintptr_t>(output);
    for(auto& item:mappings) {
        if(!item.fill.Matches(item.buffer,item.data,item.bytes,capturing->serial,capturing->generation) ||
           !item.fill.Contains(output,count))continue;
        const auto base=reinterpret_cast<std::uintptr_t>(item.data);
        auto& table=ranges[&item-mappings];
        if(!table)table.reset(new(std::nothrow) effects::Ranges);
        return table && table->Add(static_cast<unsigned>(address-base),count,item.bytes,alpha,epoch,style);
    }
    return false;
}
bool frames::Has_Open_Uploads() noexcept {
    for(const auto& item:mappings)if(item.buffer)return true;
    return false;
}
void* Construct_Dynamic_Index_Buffer(void* storage) {
    auto* state=static_cast<Dynamic_Index_Buffer*>(storage);
    state->Buffer=nullptr;state->Capacity=0;state->Position=0;state->Pending=0;state->Discard=0;
    const auto status=Device()?Device()->CreateIndexBuffer(0x1fffe,D3DUSAGE_DYNAMIC|D3DUSAGE_WRITEONLY,D3DFMT_INDEX16,D3DPOOL_DEFAULT,&state->Buffer,nullptr):D3DERR_INVALIDCALL;
    if(SUCCEEDED(status))Created_Buffer(state->Buffer);
    state->Capacity=0xffff;Report(status);return state;
}
void* Construct_Dynamic_Vertex_24(void* storage,std::uint32_t format){return Construct_Vertex(storage,format,0x17ffe8);}
void* Construct_Dynamic_Vertex_36(void* storage,std::uint32_t format){return Construct_Vertex(storage,format,0x23ffdc);}
void* Lock_Batch_Vertex_24(Dynamic_Vertex_Buffer* state,std::int32_t count) {
    auto* data=Lock(*state,count,24,3);
    if(data && frames::capturing) {
        auto* slot=Find_Mapping(state->Buffer);
        if(slot && slot->data==data && slot->bytes==unsigned(count)*24u)
            slot->fill.Begin(state->Buffer,data,slot->bytes,24,frames::capturing->serial,frames::capturing->generation);
    }
    return data;
}
HRESULT Unlock_Batch_Vertex_24(Dynamic_Vertex_Buffer* state,const void* released) noexcept {
    return End_Upload(state->Buffer,"UploadVertexBuffer",released);
}
void* Lock_Dynamic_Vertex_24(void* storage,std::int32_t count){return Lock(*static_cast<Dynamic_Vertex_Buffer*>(storage),count,24,3);}
void* Lock_Dynamic_Vertex_32(void* storage,std::int32_t count){return Lock(*static_cast<Dynamic_Vertex_Buffer*>(storage),count,32,3);}
void* Lock_Dynamic_Vertex_36(void* storage,std::int32_t count){return Lock(*static_cast<Dynamic_Vertex_Buffer*>(storage),count,36,3);}
void* Lock_Dynamic_Index_Buffer(void* storage,std::int32_t count){return Lock(*static_cast<Dynamic_Index_Buffer*>(storage),count,2,4);}
HRESULT Unlock_Dynamic_Vertex_Buffer(void* storage) noexcept {
    return End_Upload(static_cast<Dynamic_Vertex_Buffer*>(storage)->Buffer,"UploadVertexBuffer");
}
HRESULT Unlock_Dynamic_Index_Buffer(void* storage) noexcept {
    return End_Upload(static_cast<Dynamic_Index_Buffer*>(storage)->Buffer,"UploadIndexBuffer");
}
std::uintptr_t Unlock_Dynamic_Index_Entry(void* storage,std::uintptr_t,std::uintptr_t,std::uintptr_t) noexcept {return static_cast<std::uint32_t>(Unlock_Dynamic_Index_Buffer(storage));}
std::uint32_t Release_Dynamic_Index_Storage(void* storage) noexcept {
    auto*& b=static_cast<Dynamic_Index_Buffer*>(storage)->Buffer;if(!b)return 0;
    Cancel_Mapping(b);
    auto count=b->Release();b=nullptr;return count;
}
std::uint32_t Release_Dynamic_Vertex_Storage(void* storage) noexcept {
    auto*& b=static_cast<Dynamic_Vertex_Buffer*>(storage)->Buffer;if(!b)return 0;
    Cancel_Mapping(b);
    auto count=b->Release();b=nullptr;return count;
}
bool Recreate_Dynamic_Index_Buffer(void* storage,std::int32_t count) {
    auto* state=static_cast<Dynamic_Index_Buffer*>(storage);Release_Dynamic_Index_Storage(storage);
    const auto status=Device() && count>0?Device()->CreateIndexBuffer(std::uint32_t(count)*2,D3DUSAGE_DYNAMIC|D3DUSAGE_WRITEONLY,D3DFMT_INDEX16,D3DPOOL_DEFAULT,&state->Buffer,nullptr):D3DERR_INVALIDCALL;
    if(SUCCEEDED(status))Created_Buffer(state->Buffer);
    state->Capacity=count;Report(status);return SUCCEEDED(status);
}
void Destroy_Dynamic_Vertex_Buffer(void* storage) noexcept {if(storage){Release_Dynamic_Vertex_Storage(storage);foundation::Deallocate_Sized(storage,sizeof(Dynamic_Vertex_Buffer));}}
void Destroy_Dynamic_Index_Buffer(void* storage) noexcept {if(storage){Release_Dynamic_Index_Storage(storage);foundation::Deallocate_Sized(storage,sizeof(Dynamic_Index_Buffer));}}
void* Shared_Dynamic_Vertex_32() {
    auto& value=Shared().Value;if(!value){auto* storage=foundation::Allocate(sizeof(Dynamic_Vertex_Buffer));value=static_cast<Dynamic_Vertex_Buffer*>(Construct_Vertex(storage,0x112,0x1fffe0));}return value;
}
Dynamic_Vertex_Buffer* Existing_Shared_Vertex_32() noexcept {return Shared().Value;}
void Release_Shared_Vertex_32() noexcept {auto& value=Shared().Value;if(value){Destroy_Dynamic_Vertex_Buffer(value);value=nullptr;}}
REIMPL_REPLACE(0x140185320,engine::graphics::Construct_Dynamic_Vertex_36);
REIMPL_REPLACE(0x140185390,engine::graphics::Construct_Dynamic_Vertex_24);
REIMPL_REPLACE(0x140185400,engine::graphics::Lock_Dynamic_Vertex_36);
REIMPL_REPLACE(0x1401854d0,engine::graphics::Lock_Dynamic_Vertex_24);
REIMPL_REPLACE(0x1401b5170,engine::graphics::Lock_Dynamic_Vertex_32);
REIMPL_REPLACE(0x1401acd60,engine::graphics::Construct_Dynamic_Index_Buffer);
REIMPL_REPLACE(0x1401ace10,engine::graphics::Lock_Dynamic_Index_Buffer);
REIMPL_REPLACE(0x1401acee0,engine::graphics::Unlock_Dynamic_Index_Entry);
REIMPL_REPLACE(0x1401acdd0,engine::graphics::Release_Dynamic_Index_Storage);
REIMPL_REPLACE(0x1401acf60,engine::graphics::Recreate_Dynamic_Index_Buffer);
REIMPL_REPLACE(0x14017fb30,engine::graphics::Shared_Dynamic_Vertex_32);
}
