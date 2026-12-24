#pragma once
#include "game/platform/steam_callbacks.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <type_traits>
namespace engine::steam {
struct Interfaces { void* Fields[21]{}; };
static_assert(sizeof(Interfaces)==0xa8);
struct Api {
    std::uint32_t (*Get_User)();
    std::uint32_t (*Get_Pipe)();
    void* (*Create_Interface)(const char*);
    void* (*Context_Init)(void*);
};
struct Lifecycle_Api {
    bool (*Initialize)();
    // Recovered RG tail return forwards the actual SDK RAX, whose meaning is unspecified.
    std::uintptr_t (*Shutdown)();
};
class Library {
public:
    // Default lookup uses the application directory and system directory.
    explicit Library(const wchar_t* absolute_path=nullptr);
    ~Library();
    Library(const Library&)=delete;
    Library& operator=(const Library&)=delete;
    Api Functions() const noexcept { return Functions_; }
    Lifecycle_Api Lifecycle_Functions() const noexcept { return Lifecycle_; }
    const Callback_Api& Callback_Functions() const noexcept { return Callbacks_; }
private:
    HMODULE Module_=nullptr;
    Api Functions_{};
    Lifecycle_Api Lifecycle_{};
    Callback_Api Callbacks_{};
};
bool Initialize_Interfaces(Interfaces&,const Api&);
bool Reset_Interfaces(Interfaces&,const Api&);
class Provider {
public:
    explicit Provider(Api api);
    Provider(const Provider&)=delete;
    Provider& operator=(const Provider&)=delete;
    Interfaces* Get();
    const Api& Functions() const noexcept { return Api_; }
private:
    struct Descriptor {
        void (*Initialize)(void*);
        std::uintptr_t Generation;
        Interfaces Context;
        const Api* Functions;
    };
    static_assert(offsetof(Descriptor,Context)==0x10);
    static_assert(offsetof(Descriptor,Functions)==0xb8);
    static void Initialize(void*);
    Api Api_;
    Descriptor Descriptor_;
};
Provider& Shared_Context();
const Api& Shared_Context_Library_Api();
Lifecycle_Api Shared_Lifecycle_Api();
const Callback_Api& Shared_Callback_Api();
template<class T> T* Context_As() { return reinterpret_cast<T*>(Shared_Context().Get()); }
// Retain recovered callers' local ABI views through a normal native function.
template<class Function> std::invoke_result_t<Function,void*> Context_Call(void* =nullptr) {
    return reinterpret_cast<std::invoke_result_t<Function,void*>>(Shared_Context().Get());
}
}
