#pragma once
// Function replacement core. Recovered code registers itself against the
// original virtual address (as printed by Ghidra for image base 0x140000000);
// at load time every registered entry point in StarWarsG.exe is overwritten
// with a jump to the recovered implementation.
#include <cstdint>
#include <cstring>
#include <new>
#include <string>
#include <type_traits>
#include <utility>

#include "core/imports.hpp"

namespace reimpl {

// Forces of Corruption 64-bit StarWarsG.exe (sha256 07daeeaec9d1...).
constexpr std::uintptr_t kPreferredBase = 0x140000000;
constexpr std::uint32_t kExpectedTimeDateStamp = 1728062355;

std::uintptr_t image_base() noexcept;

// Only native entry publishes these exact mutable activity-byte aliases.
namespace native_entry {
// EngineFork resolves exact registered code entries; data remains independently owned.
void* Registered_Routine(std::uintptr_t address) noexcept;
// Immutable original main-menu control names, published only by native entry.
struct Menu_Control_Name_Bindings {
    const char* Resume=nullptr;
    const char* Single_Player=nullptr;
    const char* Multiplayer=nullptr;
    const char* Tutorial=nullptr;
    const char* Petroglyph_Logo=nullptr;
    const char* Exit=nullptr;
};
inline Menu_Control_Name_Bindings& Menu_Control_Names() noexcept {
    static constinit Menu_Control_Name_Bindings bindings;return bindings;
}
template<class T> T* Menu_Control_Name_For(std::uintptr_t va) noexcept {
    if constexpr(std::is_same_v<T,const char>) {
        if(va==0x140815890)return Menu_Control_Names().Resume;
        if(va==0x1408158c8)return Menu_Control_Names().Single_Player;
        if(va==0x140815908)return Menu_Control_Names().Multiplayer;
        if(va==0x140815928)return Menu_Control_Names().Tutorial;
        if(va==0x1408158f0)return Menu_Control_Names().Petroglyph_Logo;
        if(va==0x140815940)return Menu_Control_Names().Exit;
    }
    return nullptr;
}
struct UI_Activity_Byte_Bindings {
    std::uint8_t* Game_Options=nullptr;
    std::uint8_t* Story_Summary=nullptr;
    std::uint8_t* Main_Options=nullptr;
};
inline UI_Activity_Byte_Bindings& UI_Activity_Bytes() noexcept {
    static constinit UI_Activity_Byte_Bindings bindings;return bindings;
}
template<class T> T* UI_Activity_Byte_For(std::uintptr_t va) noexcept {
    if constexpr(std::is_same_v<T,std::uint8_t>) {
        if(va==0x140a61eb9)return UI_Activity_Bytes().Game_Options;
        if(va==0x140a62320)return UI_Activity_Bytes().Story_Summary;
        if(va==0x140a620c8)return UI_Activity_Bytes().Main_Options;
    }
    return nullptr;
}
}

// Original code/data or an exact native-entry-owned data alias.
template <class T>
T* at(std::uintptr_t va) noexcept {
    if constexpr(std::is_same_v<T,const char>) {
        if(auto* value=native_entry::Menu_Control_Name_For<T>(va))return value;
    }
    if constexpr(std::is_same_v<T,std::uint8_t>) {
        if(auto* value=native_entry::UI_Activity_Byte_For<T>(va))return value;
    }
    return reinterpret_cast<T*>(image_base() + (va - kPreferredBase));
}

// Import table slot of an imported function, found by name
// (core/import_table.cpp): *at<decltype(&GetProcessHeap)>(Import::KERNEL32_GetProcessHeap).
void resolve_imports() noexcept;
void** import_slot(Import id) noexcept;
template <class T>
T* at(Import id) noexcept {
    return reinterpret_cast<T*>(import_slot(id));
}

// Only the independently owned entry scope publishes this recovered query.
// Every other address/signature retains the original-image resolution path.
namespace native_entry {
using Cycle_Log_Clear=void(*)();
inline Cycle_Log_Clear& Cycle_Log_Clear_Binding() noexcept {
    static Cycle_Log_Clear clear=nullptr;return clear;
}
template<class Fn> Fn Cycle_Log_Clear_For(std::uintptr_t va) noexcept {
    if constexpr(std::is_same_v<Fn,Cycle_Log_Clear>){
        if(va==0x14009da90)return Cycle_Log_Clear_Binding();
    }
    return nullptr;
}
using Debugger_Activity_Query=std::uint8_t(*)();
inline Debugger_Activity_Query& Debugger_Activity_Binding() noexcept {
    static Debugger_Activity_Query query=nullptr;return query;
}
template<class Fn> Fn Debugger_Activity_For(std::uintptr_t va) noexcept {
    if constexpr(std::is_same_v<Fn,Debugger_Activity_Query>) {
        if(va==0x14024cef0)return Debugger_Activity_Binding();
    }
    return nullptr;
}
using Client_Coordinate_Query=float*(*)(float*,const std::uint32_t*);
inline Client_Coordinate_Query& Client_Coordinate_Binding() noexcept {
    static Client_Coordinate_Query query=nullptr;return query;
}
template<class Fn> Fn Client_Coordinate_For(std::uintptr_t va) noexcept {
    if constexpr(std::is_same_v<Fn,Client_Coordinate_Query>) {
        if(va==0x14026cb30)return Client_Coordinate_Binding();
    }
    return nullptr;
}
}

// Callable pointer to an original routine. Calling the original of a
// replaced routine reaches the replacement.
template <class Fn>
Fn original(std::uintptr_t va) noexcept {
    if constexpr(std::is_same_v<Fn,native_entry::Cycle_Log_Clear>){
        if(auto clear=native_entry::Cycle_Log_Clear_For<Fn>(va))return clear;
    }
    if constexpr(std::is_same_v<Fn,native_entry::Debugger_Activity_Query>) {
        if(auto query=native_entry::Debugger_Activity_For<Fn>(va))return query;
    }
    if constexpr(std::is_same_v<Fn,native_entry::Client_Coordinate_Query>) {
        if(auto query=native_entry::Client_Coordinate_For<Fn>(va))return query;
    }
    if(void* native=native_entry::Registered_Routine(va))return reinterpret_cast<Fn>(native);
    return reinterpret_cast<Fn>(image_base() + (va - kPreferredBase));
}

// Forward to a routine that has not been recovered yet:
//   return reimpl::call<bool>(0x14021a630, this, handle);
// Every call() is a dependency on original code that the standalone build
// must eventually eliminate.
template <class R, class... A>
R call(std::uintptr_t va, A... args) {
    return original<R (*)(A...)>(va)(args...);
}

// Objects constructed by recovered constructors keep the original vtable
// pointer, so original code that compares vtables or uses RTTI is unaffected
// and slots not yet recovered still dispatch to original code.
inline void use_original_vtable(void* object, std::uintptr_t vtable_va) noexcept {
    *static_cast<void**>(object) = at<void>(vtable_va);
}

struct Replacement {
    std::uintptr_t va;
    void* target;
    const char* name;
    const char* file;
    volatile std::uint64_t* calls;  // incremented by the jump stub; null until installed
    Replacement* next;
    // Vtable layout check for member functions (0 when not applicable): the
    // original vtable of the method's class, and the address MSVC gives for
    // &Class::Method, which for a virtual method is a vcall thunk encoding the
    // slot our compiler assigned.
    std::uintptr_t vtable_va = 0;
    const void* member = nullptr;
};

struct Registrar {
    Registrar(Replacement& entry) noexcept;
};

Replacement* replacements() noexcept;
void install_all() noexcept;
void log(const char* format, ...) noexcept;
void dump_counters() noexcept;
// Input record/replay or synthetic input (core/input_record.cpp); all off = nothing.
void install_input_record(const std::string& record, const std::string& replay, bool synthetic, bool offscreen) noexcept;
void finish_input_record() noexcept;
// Path of a file beside the executable.
std::wstring game_path(const wchar_t* file);

// Differential self-tests: reimpl.ini "selftest=<name>" runs the named test
// on a background thread "selftest_delay=<seconds>" (default 30) after
// startup. Running once with the replacements and once with them disabled
// ("disable=" lines) and comparing the outputs tests code the normal game
// run does not reach.
struct SelfTest {
    const char* name;
    void (*run)();
    SelfTest* next;
};

struct SelfTestRegistrar {
    SelfTestRegistrar(SelfTest& entry) noexcept;
};

namespace detail {

// Member functions are exposed to original code through free functions with
// `this` first, which is the same x64 convention. The exception is a member
// returning a class type: MSVC passes a hidden result pointer after `this`
// for members but returns small aggregates in RAX for free functions.
template <class Sig>
struct MethodThunk;

template <class C, class R, class... A>
struct MethodThunk<R (C::*)(A...)> {
    static_assert(!std::is_class_v<R>, "class-type return needs a hand-written thunk");
    template <class F>
    static R call(C* self, A... args) {
        return F{}(self, std::forward<A>(args)...);
    }
};

template <class C, class R, class... A>
struct MethodThunk<R (C::*)(A...) const> {
    static_assert(!std::is_class_v<R>, "class-type return needs a hand-written thunk");
    template <class F>
    static R call(const C* self, A... args) {
        return F{}(self, std::forward<A>(args)...);
    }
};

template <class C, class... A>
C* construct(C* self, A... args) {
    return ::new (static_cast<void*>(self)) C(std::forward<A>(args)...);
}

template <class C>
void destroy(C* self) {
    self->C::~C();
}

template <class C>
constexpr std::uintptr_t vtable_of() {
    if constexpr (requires { C::kVTable; })
        return C::kVTable;
    else
        return 0;
}

// First word of a member function pointer: the function, or for a virtual
// method MSVC's vcall thunk.
template <class M>
const void* member_address(M member) {
    static_assert(sizeof(M) >= sizeof(void*));
    const void* address;
    std::memcpy(&address, &member, sizeof(address));
    return address;
}

// MSVC scalar deleting destructor: vtable slot taking (this, flags).
template <class C>
C* deleting_destroy(C* self, unsigned flags) {
    self->C::~C();
    if (flags & 1) ::operator delete(self, sizeof(C));
    return self;
}

}  // namespace detail
}  // namespace reimpl

#define REIMPL_CAT2(a, b) a##b
#define REIMPL_CAT(a, b) REIMPL_CAT2(a, b)

// Entry names use __COUNTER__ (expanded once through the _ID helper) so that
// several registrations may share one source line, e.g. from one macro.
#define REIMPL_REPLACE_NAMED(va, pointer, label) REIMPL_REPLACE_NAMED_ID(va, pointer, label, __COUNTER__)
#define REIMPL_REPLACE_NAMED_ID(va, pointer, label, id)                                       \
    static ::reimpl::Replacement REIMPL_CAT(reimpl_entry_, id){                       \
        (va), reinterpret_cast<void*>(pointer), label, __FILE__, nullptr, nullptr};        \
    static ::reimpl::Registrar REIMPL_CAT(reimpl_reg_, id) {                          \
        REIMPL_CAT(reimpl_entry_, id)                                                 \
    }

// Free function: REIMPL_REPLACE(0x140215a30, crc32_bytes);
#define REIMPL_REPLACE(va, fn) REIMPL_REPLACE_NAMED(va, &(fn), #fn)

// Member function, virtual or not; the call is non-virtual so a patched
// vtable slot cannot recurse into itself. Recovered classes never overload
// virtual functions (MSVC reorders overloads within a vtable).
#define REIMPL_METHOD(va, Class, Method)                                                      \
    REIMPL_METHOD_SIG(va, Class, Method, decltype(&Class::Method))

#define REIMPL_METHOD_SIG(va, Class, Method, Sig) REIMPL_METHOD_SIG_ID(va, Class, Method, Sig, __COUNTER__)
#define REIMPL_METHOD_SIG_ID(va, Class, Method, Sig, id)                                     \
    static ::reimpl::Replacement REIMPL_CAT(reimpl_entry_, id){                       \
        (va),                                                                                \
        reinterpret_cast<void*>(                                                             \
            &::reimpl::detail::MethodThunk<Sig>::template call<decltype([](auto* self, auto&&... args) -> decltype(auto) { \
                return self->Class::Method(std::forward<decltype(args)>(args)...);          \
            })>),                                                                            \
        #Class "::" #Method, __FILE__, nullptr, nullptr,                                    \
        ::reimpl::detail::vtable_of<Class>(),                                               \
        ::reimpl::detail::member_address(static_cast<Sig>(&Class::Method))};                \
    static ::reimpl::Registrar REIMPL_CAT(reimpl_reg_, id) {                          \
        REIMPL_CAT(reimpl_entry_, id)                                                 \
    }

// Constructor: REIMPL_CONSTRUCTOR(0x1402130d0, FileClass, const char*);
#define REIMPL_CONSTRUCTOR(va, Class, ...)                                                   \
    REIMPL_REPLACE_NAMED(va, (&::reimpl::detail::construct<Class __VA_OPT__(, ) __VA_ARGS__>), \
                         #Class "::" #Class)

// Complete-object destructor body (called by derived destructors).
#define REIMPL_DESTRUCTOR(va, Class)                                                         \
    REIMPL_REPLACE_NAMED(va, &::reimpl::detail::destroy<Class>, #Class "::~" #Class)

// Vtable slot 0 scalar deleting destructor.
#define REIMPL_DELETING_DESTRUCTOR(va, Class)                                                \
    REIMPL_REPLACE_NAMED(va, &::reimpl::detail::deleting_destroy<Class>,                    \
                         #Class "::`scalar deleting destructor'")

// Registers a differential self-test (see SelfTest in namespace reimpl).
#define REIMPL_SELFTEST(name, fn) \
    static ::reimpl::SelfTest REIMPL_CAT(reimpl_selftest_, __LINE__){name, fn, nullptr}; \
    static ::reimpl::SelfTestRegistrar REIMPL_CAT(reimpl_selftest_reg_, __LINE__){REIMPL_CAT(reimpl_selftest_, __LINE__)}
