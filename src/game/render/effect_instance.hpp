#pragma once
#include "game/render/effect_object.hpp"
#include "game/render/instance_parameters.hpp"
namespace engine::graphics {const Effect_Runtime_Type* Effect_Instance_Type() noexcept;void* Find_Effect_Parameter_Handle_Hash(void* owner,std::uint32_t hash);}
// Full recovered24/1 interfaces. Four pure original render slots fail through
// native CRT in the base; concrete instances implement all four.
class ValShaderInstance : public RefCountClass,public MultiLinkedListMember {
public:
 static void* operator new(std::size_t bytes);static void operator delete(void* memory) noexcept;
 ValShaderInstance() noexcept;ValShaderInstance(const ValShaderInstance&) noexcept;~ValShaderInstance() override;
 virtual const engine::graphics::Effect_Runtime_Type* Runtime_Type() const noexcept;
 virtual ValShaderInstance* Clone();
 virtual const char* Name_Text() const noexcept;
 virtual bool Uses_CPU_Skinning() const noexcept;
 virtual std::uint32_t Begin(void*,void*);
 virtual std::int32_t Begin_Pass(std::uint32_t);
 virtual std::int32_t End_Pass();
 virtual std::uintptr_t End();
 virtual void Set_Context(void*) noexcept;
 virtual std::uint32_t Generation() const noexcept;
 virtual std::int32_t Parameter_Count() const noexcept;
 virtual std::int32_t Parameter_Type(std::int32_t);
 virtual const char* Parameter_Name(std::int32_t);
 virtual std::int32_t Find_Parameter(const char*);
 virtual void Set_Float(std::int32_t,float);
 virtual void Set_Vector2(std::int32_t,const void*);
 virtual void Set_Vector3(std::int32_t,const void*);
 virtual void Set_Vector4(std::int32_t,const void*);
 virtual void Set_Int(std::int32_t,const void*);
 virtual void Set_Texture(std::int32_t,void*);
 std::uint32_t Phase,Processing;void* Context;
};
class alD3dEffectInstance : public ValShaderInstance {
public:
 alD3dEffectInstance() noexcept;alD3dEffectInstance(const alD3dEffectInstance&);~alD3dEffectInstance() override;
 const engine::graphics::Effect_Runtime_Type* Runtime_Type() const noexcept override;
 alD3dEffectInstance* Clone() override;
 const char* Name_Text() const noexcept override;
 bool Uses_CPU_Skinning() const noexcept override;
 std::uint32_t Begin(void*,void*) override;
 std::int32_t Begin_Pass(std::uint32_t) override;std::int32_t End_Pass() override;std::uintptr_t End() override;
 void Set_Context(void*) noexcept override;
 std::uint32_t Generation() const noexcept override;
 std::int32_t Parameter_Count() const noexcept override;
 std::int32_t Parameter_Type(std::int32_t) override;const char* Parameter_Name(std::int32_t) override;std::int32_t Find_Parameter(const char*) override;
 void Set_Float(std::int32_t,float) override;void Set_Vector2(std::int32_t,const void*) override;void Set_Vector3(std::int32_t,const void*) override;void Set_Vector4(std::int32_t,const void*) override;void Set_Int(std::int32_t,const void*) override;void Set_Texture(std::int32_t,void*) override;
 void Set_Effect(alD3dEffect* effect);std::uint32_t Refresh_Parameters();void Clear_Parameters() noexcept;
 alD3dEffect* Effect;game_stl::Vector<engine::graphics::Instance_Parameter*> Parameters;std::uint64_t Zero;std::uint32_t Cached_Generation,Key_Hash;
};
static_assert(sizeof(ValShaderInstance)==0x30&&offsetof(ValShaderInstance,Phase)==0x20&&offsetof(ValShaderInstance,Context)==0x28);
static_assert(sizeof(alD3dEffectInstance)==0x60&&offsetof(alD3dEffectInstance,Effect)==0x30&&offsetof(alD3dEffectInstance,Parameters)==0x38&&offsetof(alD3dEffectInstance,Cached_Generation)==0x58);
