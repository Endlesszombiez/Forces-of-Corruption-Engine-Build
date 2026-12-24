#pragma once
#include "game/statics/msvc_stl.hpp"
class alD3dRenderTarget;
class alD3dTransitionEffectLinearWipe;
class alD3dTransitionEffectAlphaFade;
class alD3dEffect;
class alD3dTransitionEffect;
struct IDirect3DVertexBuffer9;
struct IDirect3DIndexBuffer9;
struct IDirect3DVertexDeclaration9;
namespace engine::graphics {
struct Effect_Load_Options;
enum class Transition_Kind;
struct Postprocess_Resources {
    alD3dRenderTarget* Targets[5]{}; // scene, distortion, previous frame, bloom pair
    alD3dTransitionEffectLinearWipe* Wipe=nullptr;
    alD3dTransitionEffectAlphaFade* Fade=nullptr;
    IDirect3DVertexBuffer9* Vertices=nullptr;
    IDirect3DVertexDeclaration9* Declaration=nullptr;
    IDirect3DIndexBuffer9* Indices=nullptr;
    Postprocess_Resources() noexcept=default;
    Postprocess_Resources(const Postprocess_Resources&)=delete;
    Postprocess_Resources& operator=(const Postprocess_Resources&)=delete;
    ~Postprocess_Resources();
    void Clear() noexcept;
    void Swap(Postprocess_Resources&) noexcept;
};
struct Postprocess_State {
    Postprocess_Resources Resources;
    game_stl::Vector<void*> Pending{};
    std::int32_t Mode=0;
    std::uint32_t Capture_Ready=0;
    ~Postprocess_State();
};
Postprocess_State& Postprocess() noexcept;
// Compatibility views retain the recovered callers' pointer/array layouts.
// Slots identify owned fields; they are not executable addresses.
enum class Postprocess_Slot { Scene,Distortion,Previous,Bloom,Bloom_Second,Wipe,Fade,Vertices,Declaration,Indices,Mode,Capture_Ready };
void* Postprocess_Storage(Postprocess_Slot) noexcept;
template<class T,Postprocess_Slot Slot> T* Postprocess_Field() noexcept {
    return static_cast<T*>(Postprocess_Storage(Slot));
}
template<class T> game_stl::Vector<T>* Postprocess_Pending() noexcept {
    static_assert(sizeof(T)==sizeof(void*));
    return reinterpret_cast<game_stl::Vector<T>*>(&Postprocess().Pending);
}
// All GPU resources and transitions publish together. Failure keeps the old set.
using Postprocess_Transition_Factory=long(*)(Transition_Kind,void*,alD3dTransitionEffect**);
long Initialize_Postprocess_Resources(Postprocess_Transition_Factory,void* context) noexcept;
long Initialize_Postprocess_Resources(const Effect_Load_Options&,bool may_load) noexcept;
void Release_Postprocess_Resources() noexcept;
void Clear_Postprocess_Pending() noexcept;
void Reset_Postprocess_Mode(std::int32_t) noexcept;
// Existing setter also returns the current wipe pointer as a residual result.
void* Apply_Postprocess_Mode(std::int32_t);
void Reset_Postprocess_History() noexcept;
std::uint32_t Draw_Postprocess_Quad();
// Mode3 renders the retained frame (when ready), then captures the backbuffer.
// Its effect is supplied by the caller. Modes1/2 need no external shader.
std::uintptr_t Update_Postprocess(float delta,alD3dEffect* accumulation_effect,
    void (*before_draw)()=nullptr);
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {void Fail_Postprocess_Create_After(int count) noexcept;}
#endif
}
