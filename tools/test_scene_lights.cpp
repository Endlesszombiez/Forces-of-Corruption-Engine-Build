// MSVC x64 /O2 /Ob1 /Gy /link /OPT:REF with matrix_math.cpp and irradiance.cpp.
#include "game/render/scene_lights.hpp"
#include "core/hook.hpp"
#include <cstdio>
#include <cstdlib>
#include <random>

namespace engine::graphics {
struct Transform_State;
Transform_State& Transforms() { std::abort(); }
alignas(16) std::byte storage[0x510];
std::byte* Lighting_Storage() noexcept { return storage; }
std::uint8_t* Inverse_Basis_Dirty_Field() noexcept { std::abort(); }
unsigned mode;
bool Enhanced_Lighting() { return mode!=0; }
unsigned Reduced_Graphics() { return mode==2; }
}
namespace leaf { void* Get_Lazy_Inverse_Matrix() { std::abort(); } }
namespace reimpl { Registrar::Registrar(Replacement&) noexcept {} }

using namespace engine::graphics;
using namespace engine::graphics::scene_lights;
#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr,"failed line %d: %s\n",__LINE__,#expr); return 1; } } while (0)
int main() {
    const auto saved=_mm_getcsr();
    std::mt19937 random(2347);
    int world,sky;
    Layer layer;
    for (unsigned controls : {0u,0x8040u,0x2000u,0x4000u,0x6000u}) {
        const auto initial=((saved & ~0xe07fu) | controls | _MM_EXCEPT_DIV_ZERO);
        for (unsigned i=0;i<300;++i) {
            mode=i%3;
            Light_Context live{};
            std::memset(live.Unknown,0xa5,sizeof live.Unknown);
            float numbers[60];
            for (auto& v:numbers) v=(int(random()%2001)-1000)*0.012f;
            std::memcpy(reinterpret_cast<std::byte*>(&live)+Values::start,numbers,sizeof numbers);
            _mm_setcsr(initial);
            layer.Capture(&world,5,9,&live);
            CHECK(_mm_getcsr()==initial);
            CHECK(layer.Matches(&world,5,9) && !layer.Matches(&sky,5,9));
            CHECK(!layer.Matches(&world,6,9) && !layer.Matches(&world,5,10));
            for (auto byte:layer.values.light.Unknown) CHECK(!byte);
            live.Unknown[0]^=1;
            CHECK(layer.values.Matches(&live));
            auto* raw=reinterpret_cast<unsigned char*>(&live);
            for (unsigned k=Values::start;k<sizeof live;++k) {
                raw[k]^=1;
                CHECK(!layer.values.Matches(&live));
                raw[k]^=1;
            }
            std::memset(storage,0xcd,sizeof storage);
            *Basis_Dirty_Storage()=*Combined_Irradiance_Dirty_Storage()=0;
            CHECK(!active);
            Stage_Light_Context(&live);
            CHECK(*Basis_Dirty_Storage() && *Combined_Irradiance_Dirty_Storage());
            const auto flags=_mm_getcsr();
            std::byte expected[sizeof storage];
            std::memcpy(expected,storage,sizeof storage);
            Scope frame;
            _mm_setcsr(initial^0x2000u);
            CHECK(!frame.Bind(layer,&live) && !active);
            _mm_setcsr(initial);
            CHECK(frame.Bind(layer,&live) && active==&frame);
            {
                Scope nested;
                CHECK(!active);
                CHECK(nested.Bind(layer,&live) && active==&nested);
                CHECK(!nested.Bind(layer,nullptr) && !active);
            }
            CHECK(active==&frame);
            auto original=live;
            layer={};
            live={};
            std::memset(storage,0xcd,sizeof storage);
            *Basis_Dirty_Storage()=*Combined_Irradiance_Dirty_Storage()=0;
            Stage_Light_Context(&frame.data.light);
            CHECK(_mm_getcsr()==flags && !std::memcmp(expected,storage,sizeof storage));
            CHECK(*Basis_Dirty_Storage() && *Combined_Irradiance_Dirty_Storage());
            float dir[3];
            CHECK(frame.Direction(storage+0x90,dir) && frame.Direction(storage+0xf0,dir));
            CHECK(!std::memcmp(dir,original.Directions,sizeof dir));
            CHECK(!frame.Direction(live.Directions,dir) && frame.direction_misses==1 && frame.oriented==2);
            std::memset(storage,0xcd,sizeof storage);
            Stage_SH_Irradiance(original.Coefficients);
            CHECK(frame.hits==1 && !frame.changed && !std::memcmp(storage+0x3b8,expected+0x3b8,192));
            _mm_setcsr(initial^0x2000u);
            Stage_SH_Irradiance(original.Coefficients);
            CHECK(frame.hits==1 && frame.changed==1);
            _mm_setcsr(initial);
            original.Coefficients[7]+=1;
            Stage_SH_Irradiance(original.Coefficients);
            float matrices[48];
            Store_Matrices(original.Coefficients,matrices);
            CHECK(frame.hits==1 && frame.changed==2 && !std::memcmp(matrices,storage+0x3b8,192));
        }
    }
    _mm_setcsr((saved&~_MM_EXCEPT_MASK)&~_MM_MASK_INVALID);
    Light_Context light{};
    layer.Capture(&world,5,9,&light);
    _mm_setcsr(saved);
    CHECK(!active && !layer.Matches(&world,5,9));
    std::puts("Passed 1500 light snapshots, exact staging, exceptions, source retirement, nested scopes and overrides");
}
