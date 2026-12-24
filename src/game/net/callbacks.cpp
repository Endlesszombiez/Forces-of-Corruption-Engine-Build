#include "game/net/callbacks.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <limits>
#include <stdexcept>

namespace net {
namespace {
// Stage both growth allocations before changing either live vector. Retain the
// allocator flag and old capacity policy; failed staging preserves all bytes.
class Growth {
    DynamicVectorClass<void*>& Vector;
    void** Prepared = nullptr;
    int Capacity = 0;
public:
    explicit Growth(foundation::OwnedTrivialVector<void*>& vector) : Vector(*vector.Storage()) {
        if (Vector.ActiveCount < Vector.VectorMax) return;
        const auto old = static_cast<unsigned>(Vector.VectorMax);
        const auto next = old + (std::max)(old/10, 10U);
        if (next > static_cast<unsigned>((std::numeric_limits<int>::max)() >> 1))
            throw std::length_error("Callback capacity exceeded");
        Capacity = static_cast<int>(next);
        const auto bytes = static_cast<std::size_t>(Capacity)*sizeof(void*);
        Prepared = static_cast<void**>(Vector.IsAllocated ? HeapAlloc(GetProcessHeap(),0,bytes) : foundation::Allocate(bytes));
        if (!Prepared) throw std::bad_alloc();
        if (Vector.ActiveCount) std::memcpy(Prepared,Vector.Vector,static_cast<std::size_t>(Vector.ActiveCount)*sizeof(void*));
    }
    ~Growth() { Release(Prepared); }
    Growth(const Growth&) = delete;
    void Release(void* p) noexcept {
        if (Vector.IsAllocated) { if (p) HeapFree(GetProcessHeap(),0,p); }
        else foundation::Deallocate(p);
    }
    void Commit() noexcept {
        if (!Prepared) return;
        Release(Vector.Vector);
        Vector.Vector = Prepared; Vector.VectorMax = Capacity; Prepared = nullptr;
    }
};
}
void CallbackPairs::Validate() const {
    auto valid=[](const auto& v) {
        return v.ActiveCount >= 0 && v.VectorMax >= v.ActiveCount && (!v.VectorMax || v.Vector);
    };
    if (!valid(Callbacks) || !valid(Contexts) || Callbacks.ActiveCount != Contexts.ActiveCount)
        throw std::invalid_argument("Inconsistent callback/context vectors");
}
void CallbackPairs::Add(void* callback, void* context) {
    Validate();
    for (int i=0; i<Callbacks.ActiveCount; ++i)
        if (Callbacks[i]==callback && Contexts[i]==context) return;
    Growth first(Callbacks), second(Contexts);
    first.Commit(); second.Commit();
    const auto index=Callbacks.ActiveCount;
    Callbacks[index]=callback; Contexts[index]=context;
    ++Callbacks.ActiveCount; ++Contexts.ActiveCount;
}
void CallbackPairs::Remove(void* callback, void* context) {
    Validate();
    for (int i=0; i<Callbacks.ActiveCount; ++i) if (Callbacks[i]==callback && Contexts[i]==context) {
        const auto bytes=static_cast<std::size_t>(Callbacks.ActiveCount-i-1)*sizeof(void*);
        std::memmove(Callbacks.Vector+i,Callbacks.Vector+i+1,bytes);
        std::memmove(Contexts.Vector+i,Contexts.Vector+i+1,bytes);
        --Callbacks.ActiveCount; --Contexts.ActiveCount;
        return;
    }
}
bool CallbackPairs::Dispatch_Packet(void* packet) {
    Validate();
    for (int i=0; i<Callbacks.ActiveCount; ++i)
        if (reinterpret_cast<bool(*)(void*,void*)>(Callbacks[i])(packet,Contexts[i])) return true;
    return false;
}
bool CallbackPairs::Dispatch_Raw(void* bytes, std::uint32_t length, void* address) {
    Validate();
    for (int i=0; i<Callbacks.ActiveCount; ++i)
        if (reinterpret_cast<bool(*)(void*,std::uint32_t,void*,void*)>(Callbacks[i])(bytes,length,address,Contexts[i])) return true;
    return false;
}
void CallbackPairs::Dispatch_Error(void* handler, void* address) {
    Validate();
    for (int i=0; i<Callbacks.ActiveCount; ++i)
        reinterpret_cast<void(*)(void*,void*,void*)>(Callbacks[i])(handler,Contexts[i],address);
}
void Initialize_Callback_Pairs(void* storage) noexcept { new (storage) CallbackPairs; }
void Destroy_Callback_Pairs(void* storage) noexcept { static_cast<CallbackPairs*>(storage)->~CallbackPairs(); }
}
namespace leaf {
void Add_Unique_Callback_Context_CK(void* self,void* callback,void* context) { net::Packet_Callbacks(self).Add(callback,context); }
void Remove_Callback_Context_CN(void* self,void* callback,void* context) { net::Packet_Callbacks(self).Remove(callback,context); }
void Add_Pair_If_Absent(void* self,std::uintptr_t first,std::uintptr_t second) { net::Error_Callbacks(self).Add(reinterpret_cast<void*>(first),reinterpret_cast<void*>(second)); }
}
namespace leaf_ge {
void Add_Unique_Callback_Context_Copy(void* self,void* callback,void* context) { net::Raw_Callbacks(self).Add(callback,context); }
void Remove_Callback_Context_Copy(void* self,void* callback,void* context) { net::Raw_Callbacks(self).Remove(callback,context); }
}
namespace net {
void Erase_Error_Callback(void* self,void* callback,void* context) { Error_Callbacks(self).Remove(callback,context); }
}
REIMPL_REPLACE(0x140206580,leaf::Add_Unique_Callback_Context_CK);
REIMPL_REPLACE(0x1402067f0,leaf::Remove_Callback_Context_CN);
REIMPL_REPLACE(0x140206e00,leaf::Add_Pair_If_Absent);
REIMPL_REPLACE(0x140206f20,net::Erase_Error_Callback);
REIMPL_REPLACE(0x140206470,leaf_ge::Add_Unique_Callback_Context_Copy);
REIMPL_REPLACE(0x1402066a0,leaf_ge::Remove_Callback_Context_Copy);
