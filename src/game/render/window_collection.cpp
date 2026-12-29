#include "game/render/frame_handoff.hpp"
#include "game/render/window_collection.hpp"
#include "game/render/window_state.hpp"
#include "game/render/render_target_state.hpp"
#include "game/render/device.hpp"
#include "game/foundation/allocator.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "core/hook.hpp"
#include <map>
#include <new>
#include <stdexcept>
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;
namespace g=engine::graphics;
namespace {
struct Entry : g::Window_Record {
    Entry():Window_Record{} {}
    Entry(const Entry&)=delete;
    Entry& operator=(const Entry&)=delete;
    ~Entry(){Release();}
    void Release(){if(Chain){static_cast<IDirect3DSwapChain9*>(Chain)->Release();Chain=nullptr;}}
};
using Pair=std::pair<const std::uintptr_t,Entry>;
using Collection=std::map<std::uintptr_t,Entry,std::less<std::uintptr_t>,foundation::Allocator<Pair>>;
Collection& Live(){static Collection map;return map;}
Collection& Pending(){static Collection map;return map;}
bool& Preparing(){static bool active=false;return active;}
std::uintptr_t Main_Key(){return *g::Window_Main_Field<std::uintptr_t>();}
g::Window_Record* Current(){return *g::Current_Window_Field<g::Window_Record*>();}
HRESULT Main_Surface(){
    if(!g::Device())return D3DERR_INVALIDCALL;
    auto** surface=g::Default_Surface_Field<IDirect3DSurface9*>();
    return *surface?S_OK:g::Device()->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,surface);
}
void Release_Main_Surface(){auto** p=g::Default_Surface_Field<IDirect3DSurface9*>();if(*p){(*p)->Release();*p=nullptr;}}
HRESULT Select_Main(){
    auto status=Main_Surface();if(FAILED(status))return status;
    status=g::Set_Window_Surface(*g::Default_Surface_Field<IDirect3DSurface9*>());
    if(SUCCEEDED(status))*g::Current_Window_Field<void*>()=g::Window_Main_Field<void>();
    return status;
}
HRESULT Make_Chain(std::uintptr_t key,g::Window_Record& output,ComPtr<IDirect3DSwapChain9>& chain){
    if(!g::Device() || !key)return D3DERR_INVALIDCALL;
    const auto hwnd=reinterpret_cast<HWND>(key);RECT client{},outer{};
    if(!GetClientRect(hwnd,&client) || !GetWindowRect(hwnd,&outer))return D3DERR_INVALIDCALL;
    const auto source=*g::Display_Field<std::uint8_t>()?0x18u:0x60u;
    if(!*reinterpret_cast<void**>(g::Windows().Display+source))return D3DERR_INVALIDCALL;
    auto* parameters=g::Presentation_Field<D3DPRESENT_PARAMETERS>();
    struct Restore {D3DPRESENT_PARAMETERS* Out;D3DPRESENT_PARAMETERS Saved;~Restore(){*Out=Saved;}} restore{parameters,*parameters};
    leaf::Set_Presentation_Parameters_KO(reinterpret_cast<void*>(key),&client);
    auto status=g::Device()->CreateAdditionalSwapChain(parameters,&chain);
    if(FAILED(status))return status;
    output={key,key,{outer.left,outer.top,outer.right,outer.bottom},{client.left,client.top,client.right,client.bottom},chain.Get()};
    return status;
}
HRESULT Select_Entry(g::Window_Record& record){
    if(!g::Device() || !record.Chain)return D3DERR_INVALIDCALL;
    ComPtr<IDirect3DSurface9> surface;auto status=static_cast<IDirect3DSwapChain9*>(record.Chain)->GetBackBuffer(0,D3DBACKBUFFER_TYPE_MONO,&surface);
    if(FAILED(status))return status;
    return g::Set_Window_Surface(surface.Get());
}
void Require(HRESULT status){if(FAILED(status))throw std::runtime_error("Render-window operation failed; ownership retained for retry");}
}
namespace engine::graphics {
std::int32_t Add_Render_Window(std::uintptr_t window){
    frames::Complete("window_add");
    try {
        if(!*Windowed_Field())return S_OK;
        if(Preparing())return D3DERR_DEVICELOST;
        auto status=Main_Surface();if(FAILED(status))return status;
        if(window==Main_Key())return S_OK;
        frames::Invalidate_Window_Output();
        Window_Record record{};ComPtr<IDirect3DSwapChain9> chain;status=Make_Chain(window,record,chain);if(FAILED(status))return status;
        auto& map=Live();auto [it,inserted]=map.try_emplace(window);auto& entry=it->second;
        if(Current()==&entry){status=Select_Entry(record);if(FAILED(status))return status;}
        entry.Release();static_cast<Window_Record&>(entry)=record;chain.Detach();return S_OK;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
}
std::int32_t Select_Render_Window(std::uintptr_t window){
    frames::Complete("window_select");
    try {
        if(!*Windowed_Field())return S_OK;
        if(!Current() || Preparing())return D3DERR_INVALIDCALL;
        if(Current()->Window==window)return S_OK;
        frames::Invalidate_Window_Output();
        if(window==Main_Key())return Select_Main();
        auto& map=Live();auto it=map.find(window);
        if(it==map.end()){auto status=Add_Render_Window(window);if(FAILED(status))return status;it=map.find(window);}
        auto status=Select_Entry(it->second);if(SUCCEEDED(status))*Current_Window_Field<Window_Record*>()=&it->second;return status;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
}
std::int32_t Remove_Render_Window(std::uintptr_t window){
    frames::Complete("window_remove");
    try {
        if(window==Main_Key())return S_OK;
        frames::Invalidate_Window_Output();
        auto& live=Live();auto& pending=Pending();auto it=live.find(window);
        if(it!=live.end() && Current()==&it->second){auto status=Select_Main();if(FAILED(status))return status;}
        if(it!=live.end())live.erase(it);pending.erase(window);
        if(*Saved_Window_Field<std::uintptr_t>()==window)*Saved_Window_Field<std::uintptr_t>()=Main_Key();
        return S_OK;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
}
std::int32_t Present_Render_Window(){
    if(!Device() || !Current())return D3DERR_INVALIDCALL;
    if(Current()->Window==Main_Key())return Device()->Present(nullptr,nullptr,nullptr,nullptr);
    auto* chain=static_cast<IDirect3DSwapChain9*>(Current()->Chain);
    return chain?chain->Present(nullptr,nullptr,nullptr,nullptr,0):D3DERR_INVALIDCALL;
}
std::int32_t Prepare_Window_Reset(){
    if(!frames::Drain("window_reset"))return D3DERR_DEVICELOST;
    try {
        auto& live=Live();auto& pending=Pending(); // Allocate both owners before changing GPU state.
        const auto selection=Current()?Current()->Window:Main_Key();
        // After a failed Reset the device rejects surface calls until Reset is
        // retried. Main is already selected and its saved surface was released.
        if(Device() && Current() && (!Preparing() || Current()!=g::Window_Main_Field<g::Window_Record>())){auto status=Select_Main();if(FAILED(status))return status;}
        if(!Preparing())*Saved_Window_Field<std::uintptr_t>()=selection;
        Preparing()=true;
        // Node transfer avoids copying COM owners or allocating during reset preparation.
        for(auto& [key,entry]:live)entry.Release();
        pending.merge(live);Release_Main_Surface();return S_OK;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
}
std::int32_t Restore_Window_Chains(){
    frames::Complete("window_restore");
    frames::Invalidate_Window_Output();
    try {
        auto& live=Live();auto& pending=Pending();
        if(!Device())return D3DERR_INVALIDCALL;
        if(!*Windowed_Field()){pending.clear();Preparing()=false;*Saved_Window_Field<std::uintptr_t>()=0;return S_OK;}
        auto status=Main_Surface();if(FAILED(status))return status;
        HRESULT first=S_OK;
        for(auto it=pending.begin();it!=pending.end();){
            Window_Record record{};ComPtr<IDirect3DSwapChain9> chain;status=Make_Chain(it->first,record,chain);
            if(FAILED(status)){if(SUCCEEDED(first))first=status;++it;continue;}
            static_cast<Window_Record&>(it->second)=record;chain.Detach();auto node=pending.extract(it++);live.insert(std::move(node));
        }
        const auto saved=*Saved_Window_Field<std::uintptr_t>();
        auto selected=live.find(saved);
        if(saved==Main_Key())status=Select_Main();
        else if(selected!=live.end()){status=Select_Entry(selected->second);if(SUCCEEDED(status))*Current_Window_Field<Window_Record*>()=&selected->second;}
        else status=pending.empty()?S_OK:D3DERR_INVALIDCALL;
        if(FAILED(status) && SUCCEEDED(first))first=status;
        if(pending.empty() && SUCCEEDED(status)){Preparing()=false;*Saved_Window_Field<std::uintptr_t>()=0;}
        return first;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
}
std::int32_t Clear_Render_Windows(){
    frames::Complete("window_clear");
    frames::Invalidate_Window_Output();
    try {
        auto& live=Live();auto& pending=Pending();
        if(Device() && Current()){auto status=Select_Main();if(FAILED(status))return status;}
        else if(Current())*Current_Window_Field<void*>()=Main_Key()?Window_Main_Field<void>():nullptr;
        live.clear();pending.clear();Release_Main_Surface();Preparing()=false;*Saved_Window_Field<std::uintptr_t>()=0;return S_OK;
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
}
std::size_t Render_Window_Count(){return Live().size();}
std::size_t Pending_Window_Count(){return Pending().size();}
const Window_Record* Find_Render_Window(std::uintptr_t key){auto& map=Live();auto i=map.find(key);return i==map.end()?nullptr:&i->second;}
}
namespace leaf {
bool Add_Window_Swap_Chain_TG(void* window){return SUCCEEDED(g::Add_Render_Window(reinterpret_cast<std::uintptr_t>(window)));}
REIMPL_REPLACE(0x140176bd0,leaf::Add_Window_Swap_Chain_TG);
void Remove_Window_Swap_Chain_MA(std::uintptr_t window){Require(g::Remove_Render_Window(window));}
REIMPL_REPLACE(0x140176b20,leaf::Remove_Window_Swap_Chain_MA);
bool Bind_Index_Buffer_TS(std::uint64_t key){return SUCCEEDED(g::Select_Render_Window(key));}
REIMPL_REPLACE(0x140176d90,leaf::Bind_Index_Buffer_TS);
void Commit_Reference_Tree_XR(){Require(g::Prepare_Window_Reset());}
REIMPL_REPLACE(0x140176920,leaf::Commit_Reference_Tree_XR);
void Update_Window_Swap_Chains_TW(){Require(g::Restore_Window_Chains());}
REIMPL_REPLACE(0x140176e80,leaf::Update_Window_Swap_Chains_TW);
void Initialize_Render_Window_Collection(){(void)Live();}
REIMPL_REPLACE(0x140013900,leaf::Initialize_Render_Window_Collection);
void Initialize_Pending_Window_Collection(){(void)Pending();}
REIMPL_REPLACE(0x140013940,leaf::Initialize_Pending_Window_Collection);
void Destroy_Tree96_ADA(){Require(g::Clear_Render_Windows());}
REIMPL_REPLACE(0x1407eb3c0,leaf::Destroy_Tree96_ADA);
void Destroy_Tree96_ADB(){Pending().clear();Preparing()=false;*g::Saved_Window_Field<std::uintptr_t>()=0;}
REIMPL_REPLACE(0x1407eb430,leaf::Destroy_Tree96_ADB);
}
