#include "game/render/light_context.hpp"
#include "game/render/terrain_ribbon.hpp"
#include "game/render/effect_records.hpp"
#include "game/render/resource_registry.hpp"
#include "leaf_api_ct.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_gd/leaf_api_gd.hpp"
#include "game/core/debug.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
namespace {
std::int32_t Signed(std::uint32_t value) { return std::bit_cast<std::int32_t>(value); }
struct Vec3 { float X,Y,Z; };
struct Position44 { std::uint8_t Data[0x2c]; };
struct RibbonOwner {
    std::uint8_t Prefix[0x48]; float Opacity;
    std::uint8_t Gap4c[0x18]; std::int32_t Kind; float FadeStart,FadeEnd;
    std::uint8_t Gap70[4]; float Time;
    std::uint8_t Gap78[0x20]; std::vector<Position44> Positions;
    std::uint8_t Gapb0[0x18]; float* Times;
    std::uint8_t Gapd0[0x10]; std::uint8_t* Hidden;
    std::uint8_t Gape8[0x10]; std::vector<Vec3> Vertices;
};
static_assert(offsetof(RibbonOwner,Opacity)==0x48);
static_assert(offsetof(RibbonOwner,Kind)==0x64);
static_assert(offsetof(RibbonOwner,FadeStart)==0x68);
static_assert(offsetof(RibbonOwner,Time)==0x74);
static_assert(offsetof(RibbonOwner,Positions)==0x98);
static_assert(offsetof(RibbonOwner,Times)==0xc8);
static_assert(offsetof(RibbonOwner,Hidden)==0xe0);
static_assert(offsetof(RibbonOwner,Vertices)==0xf8);
struct RenderTarget { std::uint8_t Prefix[0x50]; std::uint32_t Width,Height; };
struct WindowState { std::uintptr_t Window; std::uint8_t Gap08[0x18]; std::uint32_t Left,Top,Right,Bottom; };
static_assert(offsetof(WindowState,Left)==0x20);
struct SplitBounds { std::uint8_t Prefix[0xc]; std::uint32_t MinFirst[3],MaxFirst[3],MinSecond[3],MaxSecond[3]; std::uint8_t Gap3c[4]; std::vector<std::uint32_t> First,Second; };
static_assert(offsetof(SplitBounds,First)==0x40); static_assert(offsetof(SplitBounds,Second)==0x58);
struct EffectParameter { void* Handle; std::string Name; std::uint8_t Tail[0x10]; };
static_assert(sizeof(EffectParameter)==0x38);
struct EffectParameters { std::uint8_t Prefix[0x158]; EffectParameter* Parameters; std::int32_t Count; };
static_assert(offsetof(EffectParameters,Count)==0x160);
struct LightValues { std::uint8_t Prefix[0x10]; std::uint32_t Ambient[3]; std::uint8_t Gap1c[0xc]; std::uint32_t Vectors[9][3]; std::uint32_t Matrix[27]; };
static_assert(offsetof(LightValues,Vectors)==0x28); static_assert(offsetof(LightValues,Matrix)==0x94);
__declspec(noinline) float Mul(float first,float second) { return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(first),_mm_set_ss(second))); }
__declspec(noinline) float Sub(float first,float second) { return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(first),_mm_set_ss(second))); }
}
namespace leaf {
// Original names unknown. Output initialization precedes owner reads, so aliasing
// outputs retain the native order. Counts reload after the capability callback.
void Count_Ribbon_Primitives_CT(void* self,std::uint32_t* first,std::uint32_t* second,std::uint32_t* third) {engine::graphics::Count_Terrain_Ribbon(self,first,second,third,engine::graphics::Terrain_Ribbon_Debug()!=0);}
REIMPL_REPLACE(0x140158ff0,Count_Ribbon_Primitives_CT);
// Two render-target queries are intentional. Width is stored before height reads.

void Reset_Split_Bounds_CT(void* self) {
    auto* owner=static_cast<SplitBounds*>(self);
    owner->First.clear(); owner->Second.clear();
    for(auto& value:owner->MinFirst) value=0x5d5e0b6bU;
    for(auto& value:owner->MaxFirst) value=0xdd5e0b6bU;
    for(auto& value:owner->MinSecond) value=0x5d5e0b6bU;
    for(auto& value:owner->MaxSecond) value=0xdd5e0b6bU;
}
REIMPL_REPLACE(0x1401a31b0,Reset_Split_Bounds_CT);


std::int32_t Find_Effect_Parameter_CT(void* self,const char* name){return engine::graphics::Find_Effect_Texture_Index(self,name);}
// Preserve scalar store order for overlapping source/destination contexts.
void* Assign_Light_Context_CT(void* self,const void* source) {return engine::graphics::Assign_Light_Context_Values(self,source);}


// The first comparison sends unordered elapsed/start to the full-opacity path.
// The smoothstep squares first, unlike Ghidra's left-associated expression.
float Ribbon_Point_Opacity_CT(void* self,std::int32_t index) {return engine::graphics::Terrain_Ribbon_Point_Opacity(self,index);}
REIMPL_REPLACE(0x14015d320,Ribbon_Point_Opacity_CT);
}
