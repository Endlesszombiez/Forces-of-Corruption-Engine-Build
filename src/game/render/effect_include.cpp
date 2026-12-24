#include "effect_include.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <cstring>
#include <limits>
#include <memory>
#include <new>
#include <stdexcept>
#include <string>
namespace engine::graphics {
namespace {
const Effect_Include_Vtable Callbacks{Open_Effect_Include,Close_Effect_Include};
}
void* Construct_Effect_Include(void* storage,const char* path) {
    const std::string source(path?path:"");const auto slash=source.find_last_of("/\\");
    const auto count=slash!=std::string::npos?slash+1:source.size()>=2 && source[1]==':'?2:0;
    if(count>=sizeof(Effect_Include_Handler::Directory))throw std::length_error("Effect include directory exceeds 259 bytes");
    auto* handler=::new(storage) Effect_Include_Handler{};handler->Vtable=&Callbacks;
    if(count)std::memcpy(handler->Directory,source.data(),count);handler->Directory[count]=0;return handler;
}
std::uint32_t Open_Effect_Include(void* self,std::uintptr_t,const char* name,const void*,void** data,std::uint32_t* bytes) noexcept {
    if(!data || !bytes)return static_cast<std::uint32_t>(E_POINTER);
    *data=nullptr;*bytes=0;if(!self || !name)return static_cast<std::uint32_t>(E_INVALIDARG);
    try {
        // The recovered callback uses the top-level effect's directory for
        // both include kinds and ignores parent data, including nested includes.
        const std::string path=std::string(static_cast<Effect_Include_Handler*>(self)->Directory)+name;
        FileClass file(path);if(!file.Open(FILE_ACCESS_READ,false))return HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);
        const auto size=file.Size();if(size>static_cast<std::uint32_t>(INT_MAX))return HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
        std::unique_ptr<void,void(*)(void*)> buffer(foundation::Allocate(size?size:1),foundation::Deallocate);
        if(size && file.Read(buffer.get(),size)!=static_cast<int>(size))return static_cast<std::uint32_t>(E_FAIL);
        *bytes=size;*data=buffer.release();return S_OK;
    }catch(const std::bad_alloc&){return static_cast<std::uint32_t>(E_OUTOFMEMORY);}
    catch(...){return static_cast<std::uint32_t>(E_FAIL);}
}
std::int32_t Close_Effect_Include(void*,void* data) noexcept {foundation::Deallocate(data);return S_OK;}
REIMPL_REPLACE(0x1401ba520,engine::graphics::Construct_Effect_Include);
REIMPL_REPLACE(0x1401ba5a0,engine::graphics::Open_Effect_Include);
REIMPL_REPLACE(0x1401ba6d0,engine::graphics::Close_Effect_Include);
}
