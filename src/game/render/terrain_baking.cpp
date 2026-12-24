#include "core/hook.hpp"
#include "terrain_baking.hpp"
#include "terrain_bake_resources.hpp"
#include "terrain_patch.hpp"
#include "terrain_renderer_patches.hpp"
#include "terrain_renderer_resources.hpp"
#include "terrain_rendering.hpp"
#include "render_target.hpp"
#include "render_thread.hpp"
#include "render_state.hpp"
#include "render_statistics.hpp"
#include "render_references.hpp"
#include "transform_state.hpp"
#include "camera_geometry.hpp"
#include "irradiance.hpp"
#include "effect_lifecycle.hpp"
#include "frame_begin.hpp"
#include "device_cache.hpp"
#include "asset_manager.hpp"
#include "asset_manager_state.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include <wrl/client.h>
#include <array>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <system_error>
namespace engine::graphics {
namespace {
using Microsoft::WRL::ComPtr;
void Check(std::uintptr_t value){const auto hr=static_cast<HRESULT>(value);if(FAILED(hr))throw std::system_error(int(hr),std::system_category(),"Terrain texture baking");}
class Bake_State {
 Transform_State Saved=Transforms();std::array<std::byte,0x508> Lighting{};
 std::uint8_t Basis=*Basis_Dirty_Storage(),Combined=*Combined_Irradiance_Dirty_Storage(),Fill=*Fill_Irradiance_Dirty_Storage(),Inverse=*Inverse_Basis_Dirty_Field(),Fog=Fog_Enable(),Mode=std::uint8_t(Get_Terrain_Baked_Mode()),Active=*Render_Pass_Active_Storage();
 std::array<std::byte,0xff0> Constants{};std::uint32_t Low=*Device_Cache_Field<std::uint32_t,0x18>(),HighBegin=*High_Constant_Begin(),HighEnd=*High_Constant_End();
 D3DVIEWPORT9 Viewport{};ComPtr<IDirect3DStateBlock9> State;alD3dRenderTarget* Target=nullptr;alD3dDepthBuffer* Depth=nullptr;bool Scene=false,Restored=false;
public:
 Bake_State(){std::memcpy(Constants.data(),Device_Cache_Field<std::byte,0xce0>(),Constants.size());std::memcpy(Lighting.data(),Lighting_Storage(),Lighting.size());Check(Device()->CreateStateBlock(D3DSBT_ALL,&State));Check(Device()->GetViewport(&Viewport));}
 void Begin(alD3dRenderTarget* target,alD3dDepthBuffer* depth){Check(target->Bind(0,0));Target=target;Check(depth->Bind());Depth=depth;Check(Device()->Clear(0,nullptr,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,0x00999999,1.f,0));Check(Device()->BeginScene());Scene=true;*Render_Pass_Active_Storage()=1;Check(Set_Render_State(D3DRS_CULLMODE,Transforms().Enabled?D3DCULL_CCW:D3DCULL_CW));Run_Global_Render_Effect();}
 void End_Scene(){if(Scene){Scene=false;Check(Device()->EndScene());}}
 void Restore(){if(Restored)return;End_Scene();if(Depth){Check(Depth->Unbind());Depth=nullptr;}if(Target){Check(Target->Unbind());Target=nullptr;}Check(State->Apply());Check(Device()->SetViewport(&Viewport));Transforms()=Saved;std::memcpy(Lighting_Storage(),Lighting.data(),Lighting.size());*Basis_Dirty_Storage()=Basis;*Combined_Irradiance_Dirty_Storage()=Combined;*Fill_Irradiance_Dirty_Storage()=Fill;*Render_Pass_Active_Storage()=Active;Set_Terrain_Baked_Mode(Mode);Invalidate_Device_Bindings();std::memcpy(Device_Cache_Field<std::byte,0xce0>(),Constants.data(),Constants.size());*Device_Cache_Field<std::uint32_t,0x18>()=Low;*High_Constant_Begin()=HighBegin;*High_Constant_End()=HighEnd;*Inverse_Basis_Dirty_Field()=Inverse;Set_Fog_Enable(Fog);Restored=true;}
 ~Bake_State()noexcept{if(!Restored){try{Restore();}catch(...){Transforms()=Saved;std::memcpy(Lighting_Storage(),Lighting.data(),Lighting.size());*Basis_Dirty_Storage()=Basis;*Combined_Irradiance_Dirty_Storage()=Combined;*Fill_Irradiance_Dirty_Storage()=Fill;*Render_Pass_Active_Storage()=Active;Set_Terrain_Baked_Mode(Mode);Invalidate_Device_Bindings();std::memcpy(Device_Cache_Field<std::byte,0xce0>(),Constants.data(),Constants.size());*Device_Cache_Field<std::uint32_t,0x18>()=Low;*High_Constant_Begin()=HighBegin;*High_Constant_End()=HighEnd;*Inverse_Basis_Dirty_Field()=Inverse;Set_Fog_Enable(Fog);}}}
};
class Bake_Effect {
 alD3dEffect& Effect;bool Active=true,Pass=false;
public:
 explicit Bake_Effect(alD3dEffect& e):Effect(e){try{if(!Effect.Begin(nullptr,nullptr))throw std::runtime_error("Terrain bake effect has no visible pass");Pass=true;const auto hr=Effect.Begin_Pass(0);if(FAILED(hr))Pass=false;Check(static_cast<std::uint32_t>(hr));}catch(...){Cleanup();throw;}}
 void Cleanup()noexcept{if(Pass){Pass=false;try{Effect.End_Pass();}catch(...){}}if(Active){Active=false;try{Effect.End();}catch(...){}}}
 void Finish(){Pass=false;Check(static_cast<std::uint32_t>(Effect.End_Pass()));Active=false;Check(Effect.End());}
 ~Bake_Effect()noexcept{Cleanup();}
};
void Stage_Bake_View(const Terrain_Patch& patch){
 Camera_Geometry camera{};Initialize_Default_View(camera);camera.Transform[3]=patch.Center[0];camera.Transform[7]=patch.Center[1];camera.Transform[11]=patch.Center[2]+1000.f;leaf::Invert_Affine_Matrix_RC(&camera,camera.Inverse);camera.Near=10;camera.Far=2000;camera.Orthographic=1;
 constexpr float edge=.9999989867210388f;camera.Left=-edge*patch.Extent[0];camera.Right=edge*patch.Extent[0];camera.Bottom=-edge*patch.Extent[1];camera.Top=edge*patch.Extent[1];Update_Camera_Projection(camera);leaf::Update_Camera_Frusta_QP(&camera);leaf::Apply_Camera_Range_TD(&camera);
 constexpr std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;
 Light_Context light{};light.Ambient={.5f,.5f,.5f};for(auto& d:light.Directions)d={0,0,1};for(unsigned i=0;i<3;++i)light.Coefficients[i]=.5f*(1.f/.2820949852466583f);Stage_Light_Context(&light);Apply_Lighting_Workaround();leaf::Flush_Dirty_Transforms(1);
}
class Cloud_Scope {
 RefCountClass* Saved=static_cast<RefCountClass*>(Cloud_Texture());float U[4],V[4];
public:
 Cloud_Scope(void* texture,const float* u,const float* v){if(Saved)Saved->AddRef();std::memcpy(U,Cloud_Texture_U(),16);std::memcpy(V,Cloud_Texture_V(),16);try{Set_Cloud_Texture(texture);Set_Cloud_Texture_U(u);Set_Cloud_Texture_V(v);}catch(...){if(Saved)Saved->Release();throw;}}
 ~Cloud_Scope(){Set_Cloud_Texture(Saved);Set_Cloud_Texture_U(U);Set_Cloud_Texture_V(V);if(Saved)Saved->Release();}
};
}
bool Bake_Terrain_Patch_Texture(void* object){
 if(!object)throw std::invalid_argument("Missing terrain bake patch");auto& patch=*static_cast<Terrain_Patch*>(object);if(!patch.Owner||!patch.Terrain||!patch.Vertices||patch.Stride<=0||patch.Passes.Count()<0||!std::isfinite(patch.Extent[0])||!std::isfinite(patch.Extent[1])||patch.Extent[0]<=0||patch.Extent[1]<=0)throw std::invalid_argument("Invalid terrain bake patch");for(float c:patch.Center)if(!std::isfinite(c))throw std::invalid_argument("Invalid terrain bake center");
 auto* effect=static_cast<Terrain_Renderer_Effects*>(patch.Owner)->Bump;if(!effect||!effect->Effect)throw std::invalid_argument("Missing terrain bake effect");if(!Device()||!Is_Render_Thread())return false;
 auto& cache=Terrain_Bake_Resources_For(patch.Owner);for(auto* target:*reinterpret_cast<std::array<void*,4>*>(Active_Target_Storage()))if(target&&target==cache.Target)throw std::logic_error("Terrain bake target is already bound");if(cache.Depth&&*Active_Depth_Storage()==cache.Depth)throw std::logic_error("Terrain bake depth is already bound");
 auto* target=Ensure_Terrain_Bake_Target(patch.Owner);if(!target||!target->Texture)return false;auto* depth=Ensure_Terrain_Bake_Depth(patch.Owner);if(!depth||!depth->Surface)return false;
 ComPtr<IDirect3DTexture9> texture;Check(Create_Empty_Texture(unsigned(target->Width),unsigned(target->Height),UINT_MAX,D3DFMT_A8R8G8B8,&texture));Bake_State restore;Stage_Bake_View(patch);restore.Begin(target,depth);Set_Terrain_Baked_Mode(0);
 {Bake_Effect draw(*effect);Render_Terrain_Layers(&patch);draw.Finish();}restore.End_Scene();
 ComPtr<IDirect3DSurface9> from,to;ComPtr<IDirect3DTexture9> source;Check(target->Texture->Native_Texture()->QueryInterface(IID_PPV_ARGS(&source)));Check(source->GetSurfaceLevel(0,&from));Check(texture->GetSurfaceLevel(0,&to));Check(Copy_Texture_Surface(to.Get(),from.Get()));Check(Filter_Texture(texture.Get()));
 std::unique_ptr<alD3dTexture2D> wrapper(new alD3dTexture2D(texture.Get()));restore.Restore();wrapper->AddRef();auto* previous=patch.Reference98;if(previous)previous->Release();patch.Reference98=wrapper.release();return true;
}
bool Bake_Terrain_Renderer_Textures(void* object){if(!object)throw std::invalid_argument("Missing terrain bake grid");auto& grid=*static_cast<Terrain_Renderer_Patches*>(object);auto& state=*static_cast<Terrain_Renderer_Submission*>(object);state.Baked_Ready=0;if(grid.Columns<0||grid.Rows<0||std::int64_t(grid.Columns)*grid.Rows!=grid.Patches.Count())throw std::invalid_argument("Invalid terrain bake grid");auto* assets=static_cast<Asset_Manager*>(*Asset_Manager_Storage());if(!assets)throw std::invalid_argument("Missing terrain bake asset manager");auto* white=assets->Textures.Find_Load("W_Generic_White.tga",true,true,0);if(!white)throw std::runtime_error("Missing terrain bake white texture");const auto* planes=reinterpret_cast<const float*>(static_cast<const std::byte*>(object)+0xd8);Cloud_Scope cloud(white,planes,planes+4);bool success=true;for(int i=0;i<grid.Patches.Count();++i)success=Bake_Terrain_Patch_Texture(grid.Patches[i])&&success;state.Baked_Ready=success;return success;}
}
