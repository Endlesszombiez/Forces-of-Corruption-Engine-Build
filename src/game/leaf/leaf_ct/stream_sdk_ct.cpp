#include "game/render/dynamic_buffers.hpp"
#include "leaf_api_ct.hpp"
#include "core/hook.hpp"
#include <Windows.h>
#include <d3d9.h>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
struct VertexStreamCT {IDirect3DVertexBuffer9* Buffer;std::int32_t Capacity,Position,Pending;std::uint8_t Discard;};
static_assert(offsetof(VertexStreamCT,Capacity)==8 && offsetof(VertexStreamCT,Position)==0xc && offsetof(VertexStreamCT,Pending)==0x10 && offsetof(VertexStreamCT,Discard)==0x14);
struct FrameStatsCT {float Locks;std::uint8_t Gap4[0x2c];};
static_assert(sizeof(FrameStatsCT)==0x30);
std::int32_t Add32CT(std::int32_t a,std::int32_t b) {return std::bit_cast<std::int32_t>(std::uint32_t(a)+std::uint32_t(b));}
}
namespace leaf {
// Original name unknown. A 32-byte vertex stream ring; HRESULT is ignored.
void* Lock_Vertex_Stream_32_CT(void* self,std::int32_t count) {return engine::graphics::Lock_Dynamic_Vertex_32(self,count);}
// Original name unknown. Return HRESULT in zero-extended RAX as native does.
std::uint64_t Find_DirectX_SDK_Media_CT(char* output,std::int32_t capacity) {
    if(!output || capacity<1) return 0x80070057;
    const auto copy=*reimpl::at<decltype(&::lstrcpyA)>(reimpl::Import::KERNEL32_lstrcpyA);
    const auto open=*reimpl::at<decltype(&::RegOpenKeyExA)>(reimpl::Import::ADVAPI32_RegOpenKeyExA);
    const auto query=*reimpl::at<decltype(&::RegQueryValueExA)>(reimpl::Import::ADVAPI32_RegQueryValueExA);
    const auto close=*reimpl::at<decltype(&::RegCloseKey)>(reimpl::Import::ADVAPI32_RegCloseKey);
    const auto length=*reimpl::at<decltype(&::lstrlenA)>(reimpl::Import::KERNEL32_lstrlenA);
    copy(output,reimpl::at<const char>(0x1407ff8a8));
    HKEY key;
    if(open(HKEY_LOCAL_MACHINE,reimpl::at<const char>(0x14081bf60),0,0x20019,&key)!=0) return 0x80004005;
    DWORD size=std::uint32_t(capacity),type;
    const auto status=query(key,reimpl::at<const char>(0x14081bf80),nullptr,&type,reinterpret_cast<BYTE*>(output),&size);
    output[std::int64_t(capacity)-1]=0;
    close(key);
    if(status!=0) return 0x80004005;
    const auto suffix_length=length(reimpl::at<const char>(0x14081bf98));
    const auto existing_length=length(output);
    if(Add32CT(existing_length,suffix_length)>=capacity) return 0x80070057;
    auto* end=output;while(*end) ++end;
    std::memcpy(end,"\\Media\\\000",8);
    return 0;
}
REIMPL_REPLACE(0x1401a6ad0,Find_DirectX_SDK_Media_CT);
}
