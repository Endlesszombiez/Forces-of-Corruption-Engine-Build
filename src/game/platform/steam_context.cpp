#include "game/platform/steam_context.hpp"
#include <algorithm>
#include <stdexcept>
#include <system_error>
namespace engine::steam {
namespace {
template<class T> T Export(HMODULE module,const char* name) {
    const auto value=GetProcAddress(module,name);
    if(!value)throw std::runtime_error("Missing Steam API export: "+std::string(name));
    return reinterpret_cast<T>(value);
}
struct Binding {std::size_t Field,Slot;const char* Version;};
constexpr Binding Bindings[]{
    {1,5,"SteamUser019"},{2,8,"SteamFriends015"},{3,9,"SteamUtils008"},
    {4,10,"SteamMatchMaking009"},{7,11,"SteamMatchMakingServers002"},
    {5,13,"STEAMUSERSTATS_INTERFACE_VERSION011"},{6,15,"STEAMAPPS_INTERFACE_VERSION008"},
    {8,16,"SteamNetworking005"},{9,17,"STEAMREMOTESTORAGE_INTERFACE_VERSION014"},
    {10,18,"STEAMSCREENSHOTS_INTERFACE_VERSION003"},{11,23,"STEAMHTTP_INTERFACE_VERSION002"},
    {12,24,"STEAMUNIFIEDMESSAGES_INTERFACE_VERSION001"},{13,25,"SteamController005"},
    {14,26,"STEAMUGC_INTERFACE_VERSION009"},{15,27,"STEAMAPPLIST_INTERFACE_VERSION001"},
    {16,28,"STEAMMUSIC_INTERFACE_VERSION001"},{17,29,"STEAMMUSICREMOTE_INTERFACE_VERSION001"},
    {18,30,"STEAMHTMLSURFACE_INTERFACE_VERSION_003"},{19,34,"STEAMINVENTORY_INTERFACE_V001"},
    {20,35,"STEAMVIDEO_INTERFACE_V001"}
};
}
Library::Library(const wchar_t* path) {
    Module_=LoadLibraryExW(path?path:L"steam_api64.dll",nullptr,
        path?LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_DEFAULT_DIRS:
             LOAD_LIBRARY_SEARCH_APPLICATION_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(!Module_)throw std::system_error(static_cast<int>(GetLastError()),std::system_category(),"Loading Steam API");
    try {
        Functions_={Export<decltype(Api::Get_User)>(Module_,"SteamAPI_GetHSteamUser"),
                    Export<decltype(Api::Get_Pipe)>(Module_,"SteamAPI_GetHSteamPipe"),
                    Export<decltype(Api::Create_Interface)>(Module_,"SteamInternal_CreateInterface"),
                    Export<decltype(Api::Context_Init)>(Module_,"SteamInternal_ContextInit")};
        Lifecycle_={Export<decltype(Lifecycle_Api::Initialize)>(Module_,"SteamAPI_Init"),
                    Export<decltype(Lifecycle_Api::Shutdown)>(Module_,"SteamAPI_Shutdown")};
        Callbacks_={Export<decltype(Callback_Api::Run)>(Module_,"SteamAPI_RunCallbacks"),
                    Export<decltype(Callback_Api::Register)>(Module_,"SteamAPI_RegisterCallback"),
                    Export<decltype(Callback_Api::Unregister)>(Module_,"SteamAPI_UnregisterCallback"),
                    Export<decltype(Callback_Api::Register_Result)>(Module_,"SteamAPI_RegisterCallResult"),
                    Export<decltype(Callback_Api::Unregister_Result)>(Module_,"SteamAPI_UnregisterCallResult")};
    }catch(...){FreeLibrary(Module_);Module_=nullptr;throw;}
}
Library::~Library(){if(Module_)FreeLibrary(Module_);}
bool Initialize_Interfaces(Interfaces& output,const Api& api) {
    const auto user=api.Get_User(),pipe=api.Get_Pipe();
    if(!pipe)return false;
    auto*& client=output.Fields[0];client=api.Create_Interface("SteamClient017");
    if(!client)return false;
    auto** methods=*static_cast<void***>(client);
    for(const auto& binding:Bindings) {
        auto*& field=output.Fields[binding.Field];
        if(binding.Field==3)field=reinterpret_cast<void*(*)(void*,std::uint32_t,const char*)>(methods[binding.Slot])(client,pipe,binding.Version);
        else field=reinterpret_cast<void*(*)(void*,std::uint32_t,std::uint32_t,const char*)>(methods[binding.Slot])(client,user,pipe,binding.Version);
        if(!field)return false;
    }
    return true;
}
bool Reset_Interfaces(Interfaces& output,const Api& api) {
    // Recovered reset clears20 fields; Video is retained when an earlier lookup fails.
    std::fill_n(output.Fields,20,nullptr);
    return api.Get_Pipe()!=0 && Initialize_Interfaces(output,api);
}
Provider::Provider(Api api):Api_(api),Descriptor_{&Initialize,0,{},&Api_} {
    if(!api.Get_User || !api.Get_Pipe || !api.Create_Interface || !api.Context_Init)
        throw std::invalid_argument("Incomplete Steam context API");
}
void Provider::Initialize(void* context) {
    auto* descriptor=reinterpret_cast<Descriptor*>(static_cast<std::byte*>(context)-offsetof(Descriptor,Context));
    Reset_Interfaces(descriptor->Context,*descriptor->Functions);
}
Interfaces* Provider::Get() {
    auto* result=static_cast<Interfaces*>(Api_.Context_Init(&Descriptor_));
    if(!result)throw std::runtime_error("Steam context API returned null storage");
    return result;
}
namespace {
struct Runtime { Library Module;Provider Context{Module.Functions()}; };
Runtime& Shared_Runtime() { static Runtime runtime;return runtime; }
}
Provider& Shared_Context() { return Shared_Runtime().Context; }
const Api& Shared_Context_Library_Api() { return Shared_Context().Functions(); }
const Callback_Api& Shared_Callback_Api() { return Shared_Runtime().Module.Callback_Functions(); }
Lifecycle_Api Shared_Lifecycle_Api() { return Shared_Runtime().Module.Lifecycle_Functions(); }
}
