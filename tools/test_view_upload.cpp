// Standalone C++20. Only the destination mapping is simulated.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/view_upload.hpp"
#include "game/render/frame_upload.hpp"
#include <thread>
#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace engine::graphics;
using frames::Tape;
using frames::view_upload::Index;
using frames::view_upload::Replay;
void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"View upload check failed at %d\n",line);
    std::abort();
}
#define CHECK(x) Check((x),__LINE__)

constexpr unsigned length=2*sizeof(effects::Quad)+24;
using Data=std::array<std::byte,length>;
struct Buffer {
    Data bytes{};
    HRESULT lock=S_OK,unlock=S_OK;
    bool empty=false;
    unsigned locks=0,unlocks=0;
    HRESULT Lock(UINT offset,UINT size,void** out,DWORD flags) {
        CHECK(offset==48 && size==length && flags==D3DLOCK_NOOVERWRITE);
        ++locks;
        *out=empty ? nullptr : bytes.data();
        return lock;
    }
    HRESULT Unlock() { ++unlocks; return unlock; }
};

void Check_Batch() {
    constexpr unsigned size=768*sizeof(effects::Quad);
    static_assert(sizeof(effects::Quad)==96 && sizeof(effects::Vertex)==24);
    auto scratch=std::make_unique<std::byte[]>(size);
    auto* data=scratch.get();
    int vertex,index;
    frames::Quad_Fill fill;
    CHECK(!fill.Matches(&vertex,data,size,3,2) && !fill.Contains(data,1));
    for(auto stride:{2u,32u,36u}) {
        fill.Begin(&vertex,data,size,stride,3,2);
        CHECK(!fill.Contains(data,1));
    }
    fill.Begin(&vertex,data,size,24,3,2);
    CHECK(!fill.Matches(&index,data,size,3,2));
    CHECK(!fill.Matches(&vertex,data+24,size,3,2));
    CHECK(!fill.Matches(&vertex,data,size-24,3,2));
    CHECK(!fill.Matches(&vertex,data,size,4,2));
    CHECK(!fill.Matches(&vertex,data,size,3,3));
    CHECK(fill.Contains(data,768) && fill.Contains(data+24,767));
    CHECK(fill.Contains(data+size-96,1) && !fill.Contains(data+size-72,1));
    CHECK(!fill.Contains(data+1,1) && !fill.Contains(data,UINT_MAX));
    CHECK(!fill.Contains(data,0) && !fill.Contains(nullptr,1));
    CHECK(fill.Matches(&vertex,data,size,3,2));
    fill={}; // cancellation or completed unlock
    CHECK(!fill.Contains(data,1) && !fill.Matches(&vertex,data,size,3,2));
    fill.Begin(&vertex,data,size,24,0,2);
    CHECK(!fill.Contains(data,1));
    fill.Begin(&vertex,data,size,24,3,0);
    CHECK(!fill.Contains(data,1));
}

void Raw() {
    Tape source,fresh;
    CHECK(source.Init(4096) && fresh.Init(4096));
    Data scratch{};
    auto* frozen=source.Space(length);
    CHECK(frozen);
    std::memcpy(frozen,scratch.data(),length);
    Index::Offer(source,frozen,length,{},0);
    CHECK(!source.upload_index);
    source.offer=true;
    source.optional_used=1024*1024;
    Index::Offer(source,frozen,length,{},0);
    CHECK(!source.upload_index);
    source.optional_used=0;
    Index::Offer(source,frozen,length,{},0);
    CHECK(source.upload_index && source.optional_used==sizeof(Index));
    source.offer=false;
    unsigned hits=0;
    auto push=[&](const void* bytes,effects::Batch batch) {
        CHECK(bytes==frozen && !batch.count);
        ++hits;
        return true;
    };
    fresh.view_source=&source;
    CHECK(!Index::Share(fresh,scratch.data(),length,nullptr,push));
    fresh.view_open=true;
    CHECK(Index::Share(fresh,scratch.data(),length,nullptr,push));
    scratch[11]=std::byte{1}; // same bucket, different unsampled byte
    CHECK(!Index::Share(fresh,scratch.data(),length,nullptr,push));
    scratch[11]={};
    CHECK(!Index::Share(fresh,scratch.data(),length-1,nullptr,push));
    ++fresh.frame;
    CHECK(!Index::Share(fresh,scratch.data(),length,nullptr,push));
    ++source.frame;
    ++source.generation;
    CHECK(!Index::Share(fresh,scratch.data(),length,nullptr,push));
    ++fresh.generation;
    source.view_source=&fresh;
    CHECK(!Index::Share(fresh,scratch.data(),length,nullptr,push));
    source.view_source=nullptr;
    CHECK(hits==1 && fresh.borrowed.uploads==1 && fresh.borrowed.unique==length);
    CHECK(Index::Share(fresh,scratch.data(),length,nullptr,push));
    CHECK(fresh.borrowed.bytes==2*length && fresh.borrowed.unique==length && !fresh.borrowed.quads);
    fresh.borrowed.bytes=UINT32_MAX;
    CHECK(!Index::Share(fresh,scratch.data(),length,nullptr,push) && hits==2);
    fresh.Clear();
    source.Clear();
    CHECK(!source.upload_index && !fresh.view_source && !fresh.view_open);
    CHECK(!fresh.borrowed.uploads && !fresh.borrowed.bytes && !fresh.borrowed.unique);
}

void Particles() {
    Tape source,fresh;
    CHECK(source.Init(4096) && fresh.Init(4096));
    source.offer=true;
    fresh.view_open=true;
    fresh.view_source=&source;
    fresh.controls=_mm_getcsr();
    auto table=std::make_unique<effects::Ranges>();
    effects::Style style{};
    style.columns=2;
    style.tint[0]=1;
    effects::Quad q{};
    q.identity=44;
    q.current.xyz[0]=8;
    effects::Billboard b{};
    b.identity=21;
    b.current.xyz[1]=16;
    Data scratch{};
    std::memcpy(scratch.data(),&q,sizeof q);
    std::memcpy(scratch.data()+sizeof q+24,&b,sizeof b);
    CHECK(table->Add(0,1,length,.25f,4));
    CHECK(table->Add(sizeof q+24,1,length,.25f,4,&style));
    auto owned=std::make_unique<Data>(scratch);
    const auto* frozen=owned->data();
    auto batch=table->Freeze(source.Space(table->Bytes()));
    CHECK(source.Push("UploadVertexBuffer",[owned=std::move(owned)](IDirect3DDevice9*) {return S_OK;}));
    Index::Offer(source,frozen,length,batch,table->used);
    source.offer=false;
    table->runs[0].alpha=.75f;
    table->runs[1].alpha=.5f;
    auto miss=[&]() {
        CHECK(!Index::Share(fresh,scratch.data(),length,table.get(),
            [](const void*,effects::Batch) { std::abort(); return false; }));
        CHECK(!fresh.used && !fresh.count);
    };
    ++table->runs[0].epoch; miss(); --table->runs[0].epoch;
    ++table->runs[1].begin; miss(); --table->runs[1].begin;
    table->runs[1].material=0; miss(); table->runs[1].material=1;
    table->styles[0].colors[0][29]=99; miss(); table->styles[0].colors[0][29]=0;
    scratch[sizeof q+3]=std::byte{3}; miss(); scratch[sizeof q+3]={};
    Tape tiny;
    CHECK(tiny.Init(table->Bytes()));
    tiny.view_open=true;
    tiny.view_source=&source;
    CHECK(!Index::Share(tiny,scratch.data(),length,table.get(),[&](const void*,effects::Batch) {
        return tiny.Push("UploadVertexBuffer",[](IDirect3DDevice9*) { return S_OK; });
    }));
    CHECK(!tiny.used && !tiny.count && !tiny.borrowed.uploads && !tiny.borrowed.unique);
    CHECK(tiny.Space(1));
    CHECK(!Index::Share(tiny,scratch.data(),length,table.get(),[](const void*,effects::Batch) {return true;}));
    CHECK(tiny.used==1);
    Buffer buffer;
    CHECK(Index::Share(fresh,scratch.data(),length,table.get(),[&](const void* data,effects::Batch current) {
        CHECK(data==frozen && current.runs!=batch.runs && current.runs!=table->runs);
        CHECK(current.styles!=table->styles && current.runs[0].alpha==.75f && current.runs[1].alpha==.5f);
        return fresh.Push("UploadVertexBuffer",[&,data,current](IDirect3DDevice9*) {
            return Replay(&buffer,48,length,D3DLOCK_NOOVERWRITE,data,current,&fresh.result,true);
        });
    }));
    Data expected{};
    effects::Expand(expected.data(),scratch.data(),length,table->View());
    table.reset();
    scratch.fill(std::byte{0xee});
    std::thread worker([&] { fresh.Execute(); });
    worker.join();
    CHECK(fresh.result.thread!=GetCurrentThreadId());
    CHECK(!fresh.result.errors && buffer.bytes==expected);
    CHECK(fresh.result.shared_uploads==1 && fresh.result.shared_bytes==length && fresh.result.shared_quads==2);
    CHECK(fresh.result.quads==2 && fresh.result.interpolated==2 && fresh.result.billboards==1);
    CHECK(!source.result.quads && batch.runs[0].alpha==.25f);
    fresh.Clear();
    tiny.Clear();
    source.Clear();
}

void Failure() {
    Buffer buffer;
    Data source{};
    Tape::Result result{};
    auto run=[&] { return Replay(&buffer,48,length,D3DLOCK_NOOVERWRITE,source.data(),{},&result,true); };
    buffer.lock=D3DERR_DEVICELOST;
    CHECK(run()==D3DERR_DEVICELOST && !buffer.unlocks);
    buffer.lock=S_OK;
    buffer.unlock=E_FAIL;
    CHECK(run()==E_FAIL && buffer.unlocks==1);
    buffer.unlock=S_OK;
    buffer.empty=true;
    CHECK(run()==D3DERR_INVALIDCALL && buffer.unlocks==2);
    CHECK(!result.shared_uploads && !result.shared_bytes && !result.shared_quads);
    buffer.empty=false;
    CHECK(run()==S_OK && result.shared_uploads==1 && result.shared_bytes==length && !result.shared_quads);
}
}
int main() {
    Check_Batch();
    Raw();
    Particles();
    Failure();
    std::puts("Immutable view uploads, fresh particle samples and failure handling passed");
}
