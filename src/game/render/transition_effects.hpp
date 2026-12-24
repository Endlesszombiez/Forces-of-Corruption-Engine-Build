#pragma once
#include "game/render/ref_count.hpp"
#include "game/render/multi_linked_list_member.hpp"
class alD3dEffectInstance;
class alD3dRenderTarget;
class alTexture;
namespace engine::graphics {
struct Effect_Load_Options;
enum class Transition_Kind { Linear_Wipe, Alpha_Fade };
const char* Transition_Shader_Name(Transition_Kind) noexcept;
}
class alD3dTransitionEffect : public RefCountClass,public MultiLinkedListMember {
public:
 static void* operator new(std::size_t);static void operator delete(void*) noexcept;
 ~alD3dTransitionEffect() override;
 virtual void Update(float);
 virtual bool Is_Done() const;
 virtual std::uintptr_t Draw();
};
class alD3dTransitionEffectLinearWipe : public alD3dTransitionEffect {
public:
 explicit alD3dTransitionEffectLinearWipe(alD3dEffectInstance*);
 ~alD3dTransitionEffectLinearWipe() override;
 void Update(float) override;bool Is_Done() const override;std::uintptr_t Draw() override;
 void Set_Target(alD3dRenderTarget*);std::uintptr_t Set_Gradient(alTexture*);
 std::uintptr_t Set_Direction(const float*);void Set_Duration(float value) noexcept {Duration=value;}
 float Direction[2],Duration,Elapsed;alD3dRenderTarget* Target;alTexture* Gradient;
 alD3dEffectInstance* Effect;std::int32_t Texture_Index,Fraction_Index,U_Index,V_Index;
};
class alD3dTransitionEffectAlphaFade : public alD3dTransitionEffect {
public:
 explicit alD3dTransitionEffectAlphaFade(alD3dEffectInstance*);
 ~alD3dTransitionEffectAlphaFade() override;
 void Update(float) override;bool Is_Done() const override;std::uintptr_t Draw() override;
 void Set_Target(alD3dRenderTarget*);void Set_Duration(float value) noexcept {Duration=value;}
 alD3dRenderTarget* Target;alD3dEffectInstance* Effect;std::int32_t Texture_Index;
 float Duration,Elapsed;std::uint32_t Reserved3c;
};
static_assert(sizeof(alD3dTransitionEffect)==0x20);
static_assert(sizeof(alD3dTransitionEffectLinearWipe)==0x58&&offsetof(alD3dTransitionEffectLinearWipe,Direction)==0x20&&offsetof(alD3dTransitionEffectLinearWipe,Target)==0x30&&offsetof(alD3dTransitionEffectLinearWipe,Effect)==0x40&&offsetof(alD3dTransitionEffectLinearWipe,V_Index)==0x54);
static_assert(sizeof(alD3dTransitionEffectAlphaFade)==0x40&&offsetof(alD3dTransitionEffectAlphaFade,Target)==0x20&&offsetof(alD3dTransitionEffectAlphaFade,Texture_Index)==0x30&&offsetof(alD3dTransitionEffectAlphaFade,Duration)==0x34&&offsetof(alD3dTransitionEffectAlphaFade,Elapsed)==0x38);
namespace engine::graphics {
// Returned transition starts with reference count0, matching other engine factories.
long Create_Transition(Transition_Kind,const Effect_Load_Options&,bool may_load,
 alD3dTransitionEffect** output) noexcept;
}
