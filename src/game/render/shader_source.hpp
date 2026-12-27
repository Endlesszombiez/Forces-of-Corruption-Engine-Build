#pragma once
#include <Windows.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <cstdio>
#include <cstring>

namespace engine::graphics {
// Optional Windows shader compiler. Never look beside the game executable.
inline Microsoft::WRL::ComPtr<ID3DBlob> Compile_Builtin(const char* source,const char* profile) noexcept {
    static const auto module=LoadLibraryExW(L"d3dcompiler_47.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    static const auto compile=module?reinterpret_cast<decltype(&D3DCompile)>(GetProcAddress(module,"D3DCompile")):nullptr;
    Microsoft::WRL::ComPtr<ID3DBlob> code,errors;
    if (compile && FAILED(compile(source,std::strlen(source),nullptr,nullptr,nullptr,"main",profile,
            D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&code,&errors))) {
        if (errors) std::fprintf(stderr,"Built-in %s: %s\n",profile,static_cast<const char*>(errors->GetBufferPointer()));
        code.Reset();
    }
    return code;
}
}
