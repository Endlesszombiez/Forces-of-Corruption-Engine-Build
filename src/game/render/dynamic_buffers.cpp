#include "dynamic_buffers.hpp"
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
void* Construct_Vertex(void* storage,std::uint32_t format,std::uint32_t bytes) {
    auto* state=static_cast<Dynamic_Vertex_Buffer*>(storage);
    state->Format=format;state->Buffer=nullptr;state->Capacity=0;
    state->Position=0;state->Pending=0;state->Discard=0;
    const auto status=Device()?Device()->CreateVertexBuffer(bytes,D3DUSAGE_DYNAMIC|D3DUSAGE_WRITEONLY,format,D3DPOOL_DEFAULT,&state->Buffer,nullptr):D3DERR_INVALIDCALL;
    state->Capacity=0xffff;Report(status);return state;
}
template<class State> void* Lock(State& state,std::int32_t count,std::uint32_t stride,unsigned statistic) {
    auto& stats=Statistics();stats.Samples[stats.Index].Values[statistic]+=1.0f;
    if(state.Pending>0){state.Position=Add(state.Position,state.Pending);state.Pending=0;}
    // Retail D3D drivers may accept out-of-range locks after rounding their
    // allocation size. The engine must enforce its declared capacity itself.
    if(count<0 || state.Capacity<=0 || count>state.Capacity)return nullptr;
    const bool discard=state.Discard || state.Position<0 || state.Position>=state.Capacity || std::int64_t(state.Position)+count>=state.Capacity;
    const auto position=discard?0:state.Position;void* result=nullptr;
    const auto status=state.Buffer?state.Buffer->Lock(std::uint32_t(position)*stride,std::uint32_t(count)*stride,&result,discard?D3DLOCK_DISCARD:D3DLOCK_NOOVERWRITE):D3DERR_INVALIDCALL;
    // The original returned an uninitialized output and advanced Pending even
    // when Lock failed. Return null and publish a range only after a real lock.
    if(FAILED(status))return nullptr;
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
void* Construct_Dynamic_Index_Buffer(void* storage) {
    auto* state=static_cast<Dynamic_Index_Buffer*>(storage);
    state->Buffer=nullptr;state->Capacity=0;state->Position=0;state->Pending=0;state->Discard=0;
    const auto status=Device()?Device()->CreateIndexBuffer(0x1fffe,D3DUSAGE_DYNAMIC|D3DUSAGE_WRITEONLY,D3DFMT_INDEX16,D3DPOOL_DEFAULT,&state->Buffer,nullptr):D3DERR_INVALIDCALL;
    state->Capacity=0xffff;Report(status);return state;
}
void* Construct_Dynamic_Vertex_24(void* storage,std::uint32_t format){return Construct_Vertex(storage,format,0x17ffe8);}
void* Construct_Dynamic_Vertex_36(void* storage,std::uint32_t format){return Construct_Vertex(storage,format,0x23ffdc);}
void* Lock_Dynamic_Vertex_24(void* storage,std::int32_t count){return Lock(*static_cast<Dynamic_Vertex_Buffer*>(storage),count,24,3);}
void* Lock_Dynamic_Vertex_32(void* storage,std::int32_t count){return Lock(*static_cast<Dynamic_Vertex_Buffer*>(storage),count,32,3);}
void* Lock_Dynamic_Vertex_36(void* storage,std::int32_t count){return Lock(*static_cast<Dynamic_Vertex_Buffer*>(storage),count,36,3);}
void* Lock_Dynamic_Index_Buffer(void* storage,std::int32_t count){return Lock(*static_cast<Dynamic_Index_Buffer*>(storage),count,2,4);}
HRESULT Unlock_Dynamic_Vertex_Buffer(void* storage) noexcept {auto* b=static_cast<Dynamic_Vertex_Buffer*>(storage)->Buffer;return b?b->Unlock():D3DERR_INVALIDCALL;}
HRESULT Unlock_Dynamic_Index_Buffer(void* storage) noexcept {auto* b=static_cast<Dynamic_Index_Buffer*>(storage)->Buffer;return b?b->Unlock():D3DERR_INVALIDCALL;}
std::uintptr_t Unlock_Dynamic_Index_Entry(void* storage,std::uintptr_t,std::uintptr_t,std::uintptr_t) noexcept {return static_cast<std::uint32_t>(Unlock_Dynamic_Index_Buffer(storage));}
std::uint32_t Release_Dynamic_Index_Storage(void* storage) noexcept {
    auto*& b=static_cast<Dynamic_Index_Buffer*>(storage)->Buffer;if(!b)return 0;
    auto count=b->Release();b=nullptr;return count;
}
std::uint32_t Release_Dynamic_Vertex_Storage(void* storage) noexcept {
    auto*& b=static_cast<Dynamic_Vertex_Buffer*>(storage)->Buffer;if(!b)return 0;
    auto count=b->Release();b=nullptr;return count;
}
bool Recreate_Dynamic_Index_Buffer(void* storage,std::int32_t count) {
    auto* state=static_cast<Dynamic_Index_Buffer*>(storage);Release_Dynamic_Index_Storage(storage);
    const auto status=Device() && count>0?Device()->CreateIndexBuffer(std::uint32_t(count)*2,D3DUSAGE_DYNAMIC|D3DUSAGE_WRITEONLY,D3DFMT_INDEX16,D3DPOOL_DEFAULT,&state->Buffer,nullptr):D3DERR_INVALIDCALL;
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
