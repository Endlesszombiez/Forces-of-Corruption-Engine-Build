#pragma once
#include "primitive_effects.hpp"
#include "effect_lifecycle.hpp"
#include "render_state.hpp"
#include <cstdint>
namespace engine::graphics::detail {
template<class F> F Draw_Slot(void* object,unsigned slot) {return reinterpret_cast<F>((*static_cast<void***>(object))[slot]);}
// Rendering may throw while resolving a range or mesh. End the active pass and
// effect before leaving the draw, including zero-visible-pass effects.
class Effect_Draw_Scope {
    void* Owner;
    bool Active=true,Pass=false;
public:
    std::int32_t Count;
    explicit Effect_Draw_Scope(void* effect):Owner(effect),Count(0) {
        try{Count=static_cast<std::int32_t>(Draw_Slot<std::uint32_t(*)(void*,void*,void*)>(Owner,8)(Owner,nullptr,nullptr));}
        catch(...){try{Finish();}catch(...){}throw;}
    }
    HRESULT Begin_Pass(unsigned pass) {
        Pass=true;const auto result=Draw_Slot<HRESULT(*)(void*,unsigned)>(Owner,9)(Owner,pass);
        Pass=SUCCEEDED(result);return result;
    }
    HRESULT End_Pass() {Pass=false;return Draw_Slot<HRESULT(*)(void*)>(Owner,10)(Owner);}
    std::uintptr_t Finish() {Active=false;return Draw_Slot<std::uintptr_t(*)(void*)>(Owner,11)(Owner);}
    ~Effect_Draw_Scope() noexcept {if(Active){try{if(Pass)End_Pass();}catch(...){}try{Finish();}catch(...){}}}
};
class Primitive_Draw_Scope {
    unsigned Kind;int Quality;
    programs::Draw* Program;
    std::uint8_t Fog;
    bool Active=true;
public:
    HRESULT Status;
    Primitive_Draw_Scope(unsigned kind,int alternate,int cull,int quality,bool lighting=false,programs::Draw* program=nullptr):Kind(kind),Quality(quality),Program(program) {
        Status=static_cast<HRESULT>(Begin_Primitive_Mode(kind,alternate,cull,quality,Program));
        Fog=Fog_Enable();
        const auto fog=static_cast<HRESULT>(Set_Fog_Enable(0));
        const auto light=static_cast<HRESULT>(Set_Render_State(137,lighting?1:0));
        if(SUCCEEDED(Status)&&FAILED(fog))Status=fog;
        if(SUCCEEDED(Status)&&FAILED(light))Status=light;
    }
    HRESULT Finish(HRESULT result) {
        Active=false;
        const auto end=static_cast<HRESULT>(End_Primitive_Mode(Kind,Quality,Program));
        const auto fog=static_cast<HRESULT>(Set_Fog_Enable(Fog));
        return FAILED(result)?result:FAILED(end)?end:fog;
    }
    ~Primitive_Draw_Scope() noexcept {if(Active){try{End_Primitive_Mode(Kind,Quality,Program);}catch(...){}try{Set_Fog_Enable(Fog);}catch(...){}}}
};
}
