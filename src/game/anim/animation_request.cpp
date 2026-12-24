#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace {
template<class F> F Slot(void* p,std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
using Word=std::uintptr_t;
Word Release(void* p){return Slot<Word(*)(void*)>(p,1)(p);}
#pragma pack(push,1)
struct Record30 {
    std::uint64_t Value_00;
    std::uint32_t Value_08;
    std::int64_t Value_0c;
    std::int32_t Value_14;
    std::int32_t Value_18;
    float Value_1c;
    std::uint8_t Flag_20;
    std::uint8_t Pad_21[3];
    std::uint64_t Value_24;
    std::uint32_t Value_2c;
};
#pragma pack(pop)
#pragma pack(push,4)
struct AnimationState { void* Animation; std::uint32_t State; std::int32_t Indices[3]; std::uint32_t Frame; float Rate; std::uint8_t Enabled; std::uint8_t Pad21[3]; std::uint64_t Time; std::uint32_t Flags; };
#pragma pack(pop)
static_assert(sizeof(AnimationState)==0x30 && offsetof(AnimationState,Time)==0x24 && offsetof(AnimationState,Flags)==0x2c);
static_assert(sizeof(Record30)==0x30 && offsetof(Record30,Value_0c)==0xc && offsetof(Record30,Value_24)==0x24);
struct Request {
    void* Resource; std::uint32_t Value; std::int32_t Indices[3];
    std::uint32_t Count; float Rate; std::uint8_t Enabled; std::uint8_t Pad21[3];
    std::uint32_t Extra[3];
};
}
void* Init_Record30_Default(void* self) {
    auto* record = static_cast<Record30*>(self);
    record->Value_00 = 0;
    record->Value_08 = 0;
    record->Value_0c = -1;
    record->Value_14 = -1;
    record->Value_18 = 0;
    record->Value_1c = 1.0f;
    record->Flag_20 = 0;
    record->Value_24 = 0;
    record->Value_2c = 0;
    return self;
}
REIMPL_REPLACE(0x140278e50, Init_Record30_Default);

void* leaf::Init_Record30_Default(void* self) {
    return ::Init_Record30_Default(self);
}
namespace leaf {
std::uintptr_t Reset_Animation_State_RB(void* self) {
    auto* s=static_cast<AnimationState*>(self); std::uintptr_t result=0;
    // signature from call site 0x14027b7ea: RCX animation; slot 1; RAX forwarded.
    if(s->Animation) { result=Slot<std::uintptr_t(*)(void*)>(s->Animation,1)(s->Animation); s->Animation=nullptr; }
    s->State=0; s->Indices[0]=-1; s->Indices[1]=-1; s->Indices[2]=-1;
    s->Frame=0; s->Rate=1.0f; s->Enabled=0; s->Time=0; s->Flags=0; return result;
}
REIMPL_REPLACE(0x14027b7d0,Reset_Animation_State_RB);

Word Reset_Animation_Request_OS(void* self) {
    auto* request=static_cast<Request*>(self);
    Word result=0;
    // Resource is RefCountClass; the second syntactic call is unreachable:
    // rcx is null initially, or is explicitly zeroed after Release.
    if(request->Resource) { result=Release(request->Resource); request->Resource=nullptr; }
    request->Value=0;
    request->Indices[0]=-1; request->Indices[1]=-1; request->Indices[2]=-1;
    request->Count=0; request->Rate=1.0f; request->Enabled=0;
    request->Extra[0]=0; request->Extra[1]=0; request->Extra[2]=0;
    return result;
}
REIMPL_REPLACE(0x140278e80,leaf::Reset_Animation_Request_OS);
}
