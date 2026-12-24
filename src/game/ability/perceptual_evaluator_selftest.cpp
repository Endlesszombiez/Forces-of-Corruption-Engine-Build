#include "perceptual_evaluator.hpp"
#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/signal_listener.hpp"
#include <array>
#include <cstring>
namespace {
struct FixtureEvaluator {
    std::uint8_t Prefix[0x40];foundation::IdentityMap Records;void* Context;
};
struct FixtureValue {void** VTable;unsigned* Trace;unsigned ID;};
void Delete_Value(FixtureValue* self,std::uint32_t flags) {*self->Trace=*self->Trace*10+self->ID+flags;}
void Dump_Evaluator(FILE* out,const char* phase,unsigned fill,const std::array<std::uint8_t,0xa0>& storage,std::uintptr_t head,std::uintptr_t begin,std::uintptr_t end,std::uintptr_t capacity) {
    auto bytes=storage;
    for(std::size_t offset=0;offset+8<=bytes.size();offset+=8) {
        std::uintptr_t value;std::memcpy(&value,bytes.data()+offset,8);
        if(value>=reimpl::image_base() && value<reimpl::image_base()+0x2000000)value-=reimpl::image_base();
        if(offset==0x48 && value==head)value=0x11111111;
        if(offset==0x58 && value==begin)value=0x22222222;
        if(offset==0x60 && value==end)value=0x33333333;
        if(offset==0x68 && value==capacity)value=0x44444444;
        std::memcpy(bytes.data()+offset,&value,8);
    }
    std::fprintf(out,"perceptual_%s %02x",phase,fill);
    for(auto value:bytes)std::fprintf(out," %02x",value);std::fputc('\n',out);
}
}
namespace game {
void Run_Perceptual_Evaluator_Selftest(FILE* out) {
    for(unsigned fill:{0U,0xa5U,0x5aU,0xffU})for(unsigned count:{0U,3U})for(unsigned signals:{0U,1U}) {
        alignas(16) std::array<std::uint8_t,0xa0> storage;storage.fill(static_cast<std::uint8_t>(fill));
        auto* object=static_cast<FixtureEvaluator*>(reimpl::call<void*>(0x14064c900,storage.data()));auto& map=object->Records;
        const auto head=std::uintptr_t(map.sentinel),begin=std::uintptr_t(map.buckets),end=std::uintptr_t(map.buckets_end),capacity=std::uintptr_t(map.buckets_capacity);
        Dump_Evaluator(out,"ctor",fill,storage,head,begin,end,capacity);
        unsigned valid=map.sentinel->next==map.sentinel && map.sentinel->previous==map.sentinel;
        for(auto* bucket=map.buckets;bucket!=map.buckets_end;++bucket)valid&=bucket->first==map.sentinel && bucket->last==map.sentinel;
        std::fprintf(out,"perceptual_map %u %llu %llu %llu\n",valid,static_cast<unsigned long long>(map.count),static_cast<unsigned long long>(map.mask),static_cast<unsigned long long>(map.bucket_count));
        unsigned trace=0;void* table[]{reinterpret_cast<void*>(&Delete_Value)};FixtureValue values[]{{table,&trace,1},{table,&trace,2}};
        for(unsigned i=0;i<count;++i) {
            const std::uint64_t pair[]{i+100U,i==1?0:reinterpret_cast<std::uintptr_t>(&values[i==0?0:1])};foundation::IdentityInsertResult result;
            foundation::try_insert_identity(&map,&result,pair);
        }
        SignalListenerClass listener;listener.Chain=nullptr;
        if(signals)reimpl::call<void>(0x1402406c0,object,std::int32_t{0},&listener);
        reimpl::call<void>(0x14064c9a0,object);
        Dump_Evaluator(out,"dtor",fill,storage,head,begin,end,capacity);
        std::fprintf(out,"perceptual_cleanup %u %u %u %u\n",count,signals,trace,listener.Chain==nullptr);
    }
    for(unsigned fill:{0U,0xa5U,0x5aU,0xffU}) {
        alignas(16) std::array<std::uint8_t,0xa0> storage;storage.fill(static_cast<std::uint8_t>(fill));
        reimpl::call<void*>(0x140240610,storage.data());
        Dump_Evaluator(out,"generator_ctor",fill,storage,0,0,0,0);
        reimpl::call<void>(0x140240640,storage.data());
        Dump_Evaluator(out,"generator_dtor",fill,storage,0,0,0,0);
    }
}
}
