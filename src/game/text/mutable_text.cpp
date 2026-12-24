#include "game/text/mutable_text.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstring>
#include <cwchar>
#include <limits>
#include <mutex>
#include <new>
#include <stdexcept>
#include <string>

namespace engine::text {
static_assert(sizeof(Buffer)==0x28 && offsetof(Buffer,Length)==0xc &&
              offsetof(Buffer,DeviceContext)==0x10 && offsetof(Buffer,Dirty)==0x18 &&
              offsetof(Buffer,Analysis)==0x20);
namespace {
std::mutex module_mutex;
HMODULE startup_module;
Buffer& Get(void* p) { return *static_cast<Buffer*>(p); }
std::int32_t Add(std::int32_t a,std::int32_t b) { return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a)+static_cast<std::uint32_t>(b)); }
wchar_t* Allocate(std::int32_t count) {
    auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    return static_cast<wchar_t*>(foundation::Allocate(n>SIZE_MAX/2 ? SIZE_MAX : n*2));
}
bool Replace(Buffer& b,std::int32_t capacity) {
    wchar_t* next;
    try { next=Allocate(capacity); } catch(const std::bad_alloc&) { return false; }
    if(b.Text) std::memmove(next,b.Text,(static_cast<std::size_t>(b.Length)+1)*sizeof(wchar_t));
    foundation::Deallocate(b.Text);b.Text=next;b.Capacity=capacity;return true;
}
}
std::uintptr_t Load() {
    std::lock_guard lock(module_mutex);
    if(!startup_module) {
        wchar_t directory[MAX_PATH+1];
        auto n=GetSystemDirectoryW(directory,MAX_PATH+1);
        if(!n || n>MAX_PATH) throw std::runtime_error("Cannot locate system Uniscribe");
        std::wstring path(directory,n);path+=L"\\usp10.dll";
        startup_module=LoadLibraryW(path.c_str());
        if(!startup_module) throw std::runtime_error("Cannot load system Uniscribe");
    }
    return reinterpret_cast<std::uintptr_t>(&ScriptString_pcOutChars);
}
std::int32_t Unload() {
    std::lock_guard lock(module_mutex);
    if(!startup_module) return 0;
    const auto result=FreeLibrary(startup_module);
    if(result) startup_module=nullptr;
    return result;
}
void* Construct(void* p,std::int32_t capacity) {
    // A zero-capacity record still needs a writable empty terminator. Its first
    // assignment retains the reviewed zero-to-256 capacity growth rule.
    auto& b=Get(p);auto* data=Allocate(capacity==0?1:capacity);
    *data=0;b.Text=data;b.Capacity=capacity;b.Length=0;b.Dirty=1;b.Analysis=nullptr;
    // The containing control supplies its HDC; construction must preserve it.
    return p;
}
void Destroy(void* p) {
    auto& b=Get(p);foundation::Deallocate(b.Text);b.Text=nullptr;b.Length=b.Capacity=0;
    if(b.Analysis) ScriptStringFree(&b.Analysis);b.Analysis=nullptr;b.Dirty=1;
}
bool Assign(void* p,const wchar_t* text) {
    auto& b=Get(p);auto length=std::wcslen(text);
    if(length>=0xfffe) return false;
    const auto required=static_cast<std::int32_t>(length+1);
    while(b.Capacity<required) {
        auto capacity=b.Capacity==0?0x100:std::min(Add(b.Capacity,b.Capacity),0xffff);
        if(!Replace(b,capacity)) return false;
    }
    // Forward copy supports self-assignment and suffix assignment without growth.
    auto* out=b.Text;do { *out++=*text; } while(*text++);
    b.Length=static_cast<std::int32_t>(length);b.Dirty=1;return true;
}
bool Grow(void* p,std::int32_t requested) {
    auto& b=Get(p);if(b.Capacity==0xffff) return false;
    auto capacity=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(b.Capacity)*2u);
    if(requested==-1 || requested<capacity) {
        capacity=b.Capacity==0?0x100:std::min(capacity,0xffff);
    } else capacity=std::min(std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(requested)*2u),0xffff);
    return Replace(b,capacity);
}
bool Insert(void* p,std::int32_t position,const wchar_t* text,std::int32_t length) {
    auto& b=Get(p);
    if(position>b.Length) return false;
    if(length==-1) length=static_cast<std::int32_t>(std::wcslen(text));
    const auto total=Add(b.Length,length);
    if(total>=0xffff) return false;
    if(total>=b.Capacity && !Grow(p,total+1)) return false;
    std::memmove(b.Text+position+length,b.Text+position,(static_cast<std::size_t>(b.Length-position)+1)*sizeof(wchar_t));
    std::memmove(b.Text+position,text,static_cast<std::size_t>(length)*sizeof(wchar_t));
    b.Length=total;b.Dirty=1;return true;
}
HRESULT Analyse(void* p) {
    auto& b=Get(p);if(b.Analysis) ScriptStringFree(&b.Analysis);
    SCRIPT_CONTROL control{};SCRIPT_STATE state{};
    ScriptApplyDigitSubstitution(nullptr,&control,&state);
    const auto triple=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(b.Length)*3u);
    const auto result=ScriptStringAnalyse(b.DeviceContext,b.Text,b.Length+1,triple/2+16,-1,0x10e0,0,
                                        &control,&state,nullptr,nullptr,nullptr,&b.Analysis);
    if(SUCCEEDED(result)) b.Dirty=0;
    return result;
}
void Position(void* p,std::uint32_t character,std::uint32_t trailing,std::uint32_t* pixel) {
    *pixel=0;auto& b=Get(p);if(b.Dirty && FAILED(Analyse(p))) return;
    ScriptStringCPtoX(b.Analysis,std::bit_cast<std::int32_t>(character),static_cast<BOOL>(trailing),reinterpret_cast<int*>(pixel));
}
std::int32_t Hit_Test(void* p,std::uint32_t pixel,std::int32_t* character,std::int32_t* trailing) {
    *character=0;*trailing=0;auto& b=Get(p);
    HRESULT result=b.Dirty?Analyse(p):S_OK;
    if(SUCCEEDED(result)) result=ScriptStringXtoCP(b.Analysis,std::bit_cast<std::int32_t>(pixel),character,trailing);
    if(*character==-1 && *trailing==1) { *character=0;*trailing=0; }
    else if(*character>b.Length && *trailing==0) { *character=b.Length;*trailing=1; }
    return result;
}
void Next_Boundary(void* p,std::int32_t position,std::int32_t* result) {
    *result=position;auto& b=Get(p);if(b.Dirty && FAILED(Analyse(p))) return;
    const auto* attributes=ScriptString_pLogAttr(b.Analysis);const auto* count=ScriptString_pcOutChars(b.Analysis);
    if(!attributes || !count) return;
    auto index=std::min(Add(position,1),*count);
    for(;index<*count-1;++index) {
        if(attributes[index].fWordStop) { *result=index;return; }
        if(attributes[index].fWhiteSpace && !attributes[index+1].fWhiteSpace) { *result=index+1;return; }
    }
    *result=*count-1;
}
void Previous_Boundary(void* p,std::int32_t position,std::int32_t* result) {
    *result=position;auto& b=Get(p);if(b.Dirty && FAILED(Analyse(p))) return;
    const auto* attributes=ScriptString_pLogAttr(b.Analysis);const auto* count=ScriptString_pcOutChars(b.Analysis);
    if(!attributes || !count) return;
    auto index=std::min(Add(position,-1),*count);
    for(;index>0;--index) {
        if(attributes[index].fWordStop || (!attributes[index].fWhiteSpace && attributes[index-1].fWhiteSpace)) {
            *result=index;return;
        }
    }
    *result=0;
}
}
REIMPL_REPLACE(0x1401d2180,engine::text::Construct);
REIMPL_REPLACE(0x1401d21d0,engine::text::Destroy);
REIMPL_REPLACE(0x1401d28e0,engine::text::Assign);
REIMPL_REPLACE(0x1401d24f0,engine::text::Grow);
REIMPL_REPLACE(0x1401d27c0,engine::text::Insert);
REIMPL_REPLACE(0x1401d2210,engine::text::Analyse);
REIMPL_REPLACE(0x1401d22e0,engine::text::Position);
REIMPL_REPLACE(0x1401d2a90,engine::text::Hit_Test);
REIMPL_REPLACE(0x1401d2350,engine::text::Next_Boundary);
REIMPL_REPLACE(0x1401d2430,engine::text::Previous_Boundary);
REIMPL_REPLACE(0x1401d25b0,engine::text::Load);
REIMPL_REPLACE(0x1401d2a00,engine::text::Unload);
