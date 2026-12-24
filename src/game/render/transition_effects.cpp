#include "game/render/transition_effects.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/render/camera_geometry.hpp"
#include "game/render/render_target.hpp"
#include "game/render/texture.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <memory>
#include <stdexcept>
#include <xmmintrin.h>
namespace {
constexpr char wipe_name[]="Engine\\FrameEffectWipe",fade_name[]="Engine\\FrameEffectAlpha";
constexpr char previous[]="PrevSceneTexture",gradient[]="GradientTexture",fraction[]="WipeFraction",direction[]="WipeDirection",uvec[]="UVec",vvec[]="VVec";
template<class T> void Assign(T*& current,T* value){if(current!=value){if(current)current->Release();current=value;if(value)value->AddRef();}}
// Preserve the actual texture setter result used by the recovered draw wrappers.
std::uintptr_t Bind_Texture(alD3dEffectInstance& effect,int index,void* value){
 effect.Refresh_Parameters();auto* parameter=static_cast<engine::graphics::Instance_Texture_Parameter*>(static_cast<void*>(effect.Parameters.First[index]));auto* old=static_cast<RefCountClass*>(parameter->Texture);auto result=reinterpret_cast<std::uintptr_t>(effect.Parameters.First);
 if(old!=value){if(old)result=old->Release();parameter->Texture=value;if(value)result=static_cast<RefCountClass*>(value)->AddRef();}return result;
}
struct Vertex {float X,Y,Z;std::uint32_t Color;float U,V;};static_assert(sizeof(Vertex)==24);
void Fill_Quad(std::uint32_t color){
 std::uint32_t width,height;leaf::Query_Render_Dimensions_CT(&width,&height);std::uint64_t memory=0;engine::graphics::Lock_Stream_Vertices(4,&memory);if(!memory)throw std::bad_alloc();
 const float u=0.5f/static_cast<float>(static_cast<std::int32_t>(width)),v=0.5f/static_cast<float>(static_cast<std::int32_t>(height));auto* p=reinterpret_cast<Vertex*>(memory);
 p[0]={-1,-1,0,color,u,v+1};p[1]={1,-1,0,color,u+1,v+1};p[2]={-1,1,0,color,u,v};p[3]={1,1,0,color,u+1,v};
}
}
void* alD3dTransitionEffect::operator new(std::size_t n){return foundation::Allocate(n);}void alD3dTransitionEffect::operator delete(void* p) noexcept{foundation::Deallocate(p);}
alD3dTransitionEffect::~alD3dTransitionEffect()=default;
// The recovered base has RET Update/Draw and an always-complete predicate.
// Concrete transitions implement both operations; these are actual base semantics.
void alD3dTransitionEffect::Update(float){}bool alD3dTransitionEffect::Is_Done() const{return true;}std::uintptr_t alD3dTransitionEffect::Draw(){return 0;}
alD3dTransitionEffectLinearWipe::alD3dTransitionEffectLinearWipe(alD3dEffectInstance* shader):Direction{0,1},Duration(1),Elapsed(0),Target(nullptr),Gradient(nullptr),Effect(nullptr),Texture_Index(-1),Fraction_Index(-1){
 if(!shader)throw std::invalid_argument("Wipe requires a shader instance");Texture_Index=shader->Find_Parameter(previous);Fraction_Index=shader->Find_Parameter(fraction);U_Index=shader->Find_Parameter(uvec);V_Index=shader->Find_Parameter(vvec);Effect=shader;shader->AddRef();
}
alD3dTransitionEffectAlphaFade::alD3dTransitionEffectAlphaFade(alD3dEffectInstance* shader):Target(nullptr),Effect(nullptr),Texture_Index(-1),Duration(1),Elapsed(0){
 if(!shader)throw std::invalid_argument("Fade requires a shader instance");Texture_Index=shader->Find_Parameter(previous);Effect=shader;shader->AddRef();
}
alD3dTransitionEffectLinearWipe::~alD3dTransitionEffectLinearWipe(){
 if(Target){Target->Release();Target=nullptr;}if(Gradient){Gradient->Release();Gradient=nullptr;}if(Effect){Effect->Release();Effect=nullptr;}
 // Reentrant releases can populate fields already visited, as in the original.
 if(Gradient)Gradient->Release();if(Target)Target->Release();
}
alD3dTransitionEffectAlphaFade::~alD3dTransitionEffectAlphaFade(){if(Target){Target->Release();Target=nullptr;}if(Effect){Effect->Release();Effect=nullptr;}if(Target)Target->Release();}
void alD3dTransitionEffectLinearWipe::Update(float delta){Elapsed=delta+Elapsed;}void alD3dTransitionEffectAlphaFade::Update(float delta){Elapsed=delta+Elapsed;}
bool alD3dTransitionEffectLinearWipe::Is_Done() const{return !(Duration>Elapsed);}bool alD3dTransitionEffectAlphaFade::Is_Done() const{return !(Duration>Elapsed);}
void alD3dTransitionEffectLinearWipe::Set_Target(alD3dRenderTarget* value){Assign(Target,value);}void alD3dTransitionEffectAlphaFade::Set_Target(alD3dRenderTarget* value){Assign(Target,value);}
std::uintptr_t alD3dTransitionEffectLinearWipe::Set_Gradient(alTexture* value){Assign(Gradient,value);const auto index=Effect->Find_Parameter(gradient);if(index==-1)return static_cast<std::uint32_t>(index);return Bind_Texture(*Effect,index,value);}
std::uintptr_t alD3dTransitionEffectLinearWipe::Set_Direction(const float* value){Direction[0]=value[0];Direction[1]=value[1];const auto index=Effect->Find_Parameter(direction);if(index==-1)return static_cast<std::uint32_t>(index);const float vector[3]={value[0],value[1],0};Effect->Set_Vector2(index,vector);return reinterpret_cast<std::uintptr_t>(Effect->Parameters.First[index])+0x18;}
std::uintptr_t alD3dTransitionEffectLinearWipe::Draw(){
 float ratio=Elapsed/Duration;leaf::Set_Default_View_TZ();Bind_Texture(*Effect,Texture_Index,Target?Target->Texture:nullptr);Effect->Set_Float(Fraction_Index,ratio);ratio=ratio*3.0f-0.6f;
 float matrix[12]={-Direction[1],Direction[0],0,ratio*Direction[0],Direction[0],Direction[1],0,ratio*Direction[1],0,0,1,0};float inverse[12];leaf::Invert_Affine_Matrix_RC(matrix,inverse);std::memcpy(matrix,inverse,sizeof matrix);
 Effect->Set_Vector3(U_Index,matrix);Effect->Set_Vector3(V_Index,matrix+4);Fill_Quad(0xffffffff);engine::graphics::Draw_Stream(1,Effect);return Bind_Texture(*Effect,Texture_Index,nullptr);
}
std::uintptr_t alD3dTransitionEffectAlphaFade::Draw(){
 Bind_Texture(*Effect,Texture_Index,Target?Target->Texture:nullptr);leaf::Set_Default_View_TZ();float alpha=1.0f-Elapsed/Duration;if(!(alpha>=0))alpha=0;else if(alpha>1)alpha=1;
 const auto color=((static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(alpha*255)))&255u)<<24)|0xffffffu;Fill_Quad(color);engine::graphics::Draw_Stream(1,Effect);return Bind_Texture(*Effect,Texture_Index,nullptr);
}
namespace engine::graphics {
const char* Transition_Shader_Name(Transition_Kind kind) noexcept{return kind==Transition_Kind::Linear_Wipe?wipe_name:fade_name;}
long Create_Transition(Transition_Kind kind,const Effect_Load_Options& options,bool may_load,alD3dTransitionEffect** output) noexcept{
 if(!output)return E_POINTER;*output=nullptr;if(kind!=Transition_Kind::Linear_Wipe&&kind!=Transition_Kind::Alpha_Fade)return E_INVALIDARG;
 alD3dEffectInstance* raw=nullptr;const auto status=Create_Named_Effect_Instance(Transition_Shader_Name(kind),options,may_load,&raw);if(FAILED(status))return status;std::unique_ptr<alD3dEffectInstance> shader(raw);
 try{if(kind==Transition_Kind::Linear_Wipe)*output=new alD3dTransitionEffectLinearWipe(shader.get());else *output=new alD3dTransitionEffectAlphaFade(shader.get());shader.release();return S_OK;}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
void* Destroy_Transition_Base(void* p){static_cast<alD3dTransitionEffect*>(p)->alD3dTransitionEffect::~alD3dTransitionEffect();void* table;std::memcpy(&table,p,8);return table;}
template<class T> void* Delete_Transition(void* p,std::uint32_t flags){static_cast<T*>(p)->T::~T();if(flags&1)foundation::Deallocate_Sized(p,sizeof(T));return p;}
void* Delete_Transition_Base(void* p,std::uint32_t flags){return Delete_Transition<alD3dTransitionEffect>(p,flags);}
void* Delete_Transition_Base_Member(void* p,std::uint32_t flags){return Delete_Transition_Base(static_cast<std::byte*>(p)-0x10,flags);}
void* Delete_Fade_Member(void* p,std::uint32_t flags){return Delete_Transition<alD3dTransitionEffectAlphaFade>(static_cast<std::byte*>(p)-0x10,flags);}
void* Delete_Wipe_Member(void* p,std::uint32_t flags){return Delete_Transition<alD3dTransitionEffectLinearWipe>(static_cast<std::byte*>(p)-0x10,flags);}
void Set_Wipe_Target(void* p,void* target){static_cast<alD3dTransitionEffectLinearWipe*>(p)->Set_Target(static_cast<alD3dRenderTarget*>(target));}
void Set_Fade_Target(void* p,void* target){static_cast<alD3dTransitionEffectAlphaFade*>(p)->Set_Target(static_cast<alD3dRenderTarget*>(target));}
void Set_Wipe_Duration(void* p,float value){static_cast<alD3dTransitionEffectLinearWipe*>(p)->Set_Duration(value);}void Set_Fade_Duration(void* p,float value){static_cast<alD3dTransitionEffectAlphaFade*>(p)->Set_Duration(value);}
}
namespace leaf {
void* alD3dTransitionEffectAlphaFade_Delete_MQ(void* p,std::uint32_t flags){return engine::graphics::Delete_Transition<alD3dTransitionEffectAlphaFade>(p,flags);}
void* alD3dTransitionEffectLinearWipe_Delete_MW(void* p,std::uint32_t flags){return engine::graphics::Delete_Transition<alD3dTransitionEffectLinearWipe>(p,flags);}
std::uintptr_t alD3dTransitionEffectLinearWipe_Destroy_MX(void* p){static_cast<alD3dTransitionEffectLinearWipe*>(p)->alD3dTransitionEffectLinearWipe::~alD3dTransitionEffectLinearWipe();void* table;std::memcpy(&table,p,8);return reinterpret_cast<std::uintptr_t>(table);}
void* alD3dTransitionEffectAlphaFade_Destroy_OZ(void* p){static_cast<alD3dTransitionEffectAlphaFade*>(p)->alD3dTransitionEffectAlphaFade::~alD3dTransitionEffectAlphaFade();void* table;std::memcpy(&table,p,8);return table;}
std::uintptr_t alD3dTransitionEffectLinearWipe_Set_Gradient_PE(void* p,void* value){return static_cast<alD3dTransitionEffectLinearWipe*>(p)->Set_Gradient(static_cast<alTexture*>(value));}
std::uintptr_t Set_Wipe_Direction_OS(void* p,const float* value){return static_cast<alD3dTransitionEffectLinearWipe*>(p)->Set_Direction(value);}
void Add_Float_Value_SA(void* p,float value){static_cast<alD3dTransitionEffectLinearWipe*>(p)->Update(value);}bool Is_First_Not_Above_Second_SB(void* p){return static_cast<alD3dTransitionEffectLinearWipe*>(p)->Is_Done();}
void Add_Accumulator_SB(void* p,float value){static_cast<alD3dTransitionEffectAlphaFade*>(p)->Update(value);}bool Is_Float_Range_Unordered_Or_Ascending_SC(void* p){return static_cast<alD3dTransitionEffectAlphaFade*>(p)->Is_Done();}
void Draw_Postprocess_Quad_UD(void* p){static_cast<alD3dTransitionEffectLinearWipe*>(p)->Draw();}std::uintptr_t Draw_Fade_Quad_UE(void* p){return static_cast<alD3dTransitionEffectAlphaFade*>(p)->Draw();}
}
REIMPL_REPLACE(0x1401b19c0,engine::graphics::Destroy_Transition_Base);
REIMPL_REPLACE(0x1401b2460,engine::graphics::Delete_Transition_Base);
REIMPL_REPLACE(0x1401b2430,engine::graphics::Delete_Transition_Base_Member);
REIMPL_REPLACE(0x1401b243c,engine::graphics::Delete_Fade_Member);
REIMPL_REPLACE(0x1401b2448,engine::graphics::Delete_Wipe_Member);
REIMPL_REPLACE(0x1401b1cd0,engine::graphics::Set_Wipe_Target);
REIMPL_REPLACE(0x1401b2200,engine::graphics::Set_Fade_Target);
REIMPL_REPLACE(0x1401b1e20,engine::graphics::Set_Wipe_Duration);
REIMPL_REPLACE(0x1401b2250,engine::graphics::Set_Fade_Duration);
REIMPL_REPLACE(0x1401b24c0,leaf::alD3dTransitionEffectAlphaFade_Delete_MQ);
REIMPL_REPLACE(0x1401b2580,leaf::alD3dTransitionEffectLinearWipe_Delete_MW);
REIMPL_REPLACE(0x1401b1c10,leaf::alD3dTransitionEffectLinearWipe_Destroy_MX);
REIMPL_REPLACE(0x1401b2160,leaf::alD3dTransitionEffectAlphaFade_Destroy_OZ);
REIMPL_REPLACE(0x1401b1d20,leaf::alD3dTransitionEffectLinearWipe_Set_Gradient_PE);
REIMPL_REPLACE(0x1401b1da0,leaf::Set_Wipe_Direction_OS);
REIMPL_REPLACE(0x1401b1e30,leaf::Add_Float_Value_SA);
REIMPL_REPLACE(0x1401b1e50,leaf::Is_First_Not_Above_Second_SB);
REIMPL_REPLACE(0x1401b2260,leaf::Add_Accumulator_SB);
REIMPL_REPLACE(0x1401b2280,leaf::Is_Float_Range_Unordered_Or_Ascending_SC);
REIMPL_REPLACE(0x1401b1e70,leaf::Draw_Postprocess_Quad_UD);
REIMPL_REPLACE(0x1401b22a0,leaf::Draw_Fade_Quad_UE);
