#include "game/modes/land_pathfinder.hpp"
#include "game/ui/story_summary.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include <memory>
#include <stdexcept>
#include "game/render/renderable.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/mesh_loading.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/terrain_baking.hpp"
#include "game/render/render_state.hpp"
#include "game/render/terrain_geometry_api.hpp"
#include "game/render/terrain_water.hpp"
#include "game/render/terrain_patch.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/mesh_loading.hpp"
#include "game/render/mesh_object.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/effect_instance.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/render_references.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/render/callback_queue.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <bit>
#include <immintrin.h>
#include <d3d9.h>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U8 = std::uint8_t;
template<class F> F Slot_YT(void* object, std::size_t slot) {
    return reinterpret_cast<F>((*static_cast<void***>(object))[slot]);
}
// Reference-counted alD3d resources and script values: signature from call sites
// 140137bb9/140137bce, 140134d16/140134d27, 14018fca3/14018fd32.
// RCX is the object; the vtable-address register is scratch; no result is read.
void AddRef_YT(void* p) { Slot_YT<void(*)(void*)>(p,0)(p); }
void Release_YT(void* p) { Slot_YT<void(*)(void*)>(p,1)(p); }
void AssignRef_YT(void*& p, void* value) {
    if(p==value)return;
    if(p)Release_YT(p);
    p=value;
    if(value)AddRef_YT(value);
}
struct Vec3_YT {float X,Y,Z;};
static_assert(sizeof(Vec3_YT)==12);
static_assert(offsetof(Vec3_YT,X)==0);
static_assert(offsetof(Vec3_YT,Y)==4);
static_assert(offsetof(Vec3_YT,Z)==8);
// Partial layouts, original names unknown except alD3dTexture2D (RTTI).
// 140162980 reads definition +118, linked instances +1108/+1110, identifiers +410.
struct ParticleId_YT {U8 Unknown[0x410];I32 Id;};
struct ParticleDef_YT {U8 Unknown[0x1108];ParticleId_YT* First;ParticleId_YT* Second;};
struct ParticleOwner_YT {U8 Unknown[0x118];ParticleDef_YT* Definition;};
struct ParticleCopy_YT {U8 Unknown[0x258];I32 FirstId;I32 SecondId;};
static_assert(offsetof(ParticleId_YT,Id)==0x410);
static_assert(offsetof(ParticleDef_YT,First)==0x1108);
static_assert(offsetof(ParticleDef_YT,Second)==0x1110);
static_assert(offsetof(ParticleOwner_YT,Definition)==0x118);
static_assert(offsetof(ParticleCopy_YT,FirstId)==0x258);
static_assert(offsetof(ParticleCopy_YT,SecondId)==0x25c);
struct EmitterLabel_YT {U8 Unknown[0x1d6];char Filename[0x122];};
static_assert(offsetof(EmitterLabel_YT,Filename)==0x1d6);
struct Mode_YT {void** Vtable;U8 Unknown08[0x10];void* Objects;U8 Unknown20[0x10];void* Session;};
struct PlayerContext_YT {U8 Unknown[0x68];void* Context;};
static_assert(offsetof(Mode_YT,Vtable)==0);
static_assert(offsetof(Mode_YT,Objects)==0x18);
static_assert(offsetof(Mode_YT,Session)==0x30);
static_assert(offsetof(PlayerContext_YT,Context)==0x68);
Mode_YT* Mode_YT_Global(){return *engine::modes::Manager_Field<Mode_YT*,0x38>();}
// alD3dTexture2D constructor writes +78,+80, strings +20,+48.
struct Texture2D_YT {void* Vtable;U8 Unknown08[8];void* SecondaryVtable;U8 Unknown18[8];game_stl::String Name;U8 Unknown40[8];game_stl::String Label;U8 Unknown68[0x10];void* Resource;U8 Loaded;};
static_assert(offsetof(Texture2D_YT,Name)==0x20);
static_assert(offsetof(Texture2D_YT,Label)==0x48);
static_assert(offsetof(Texture2D_YT,Resource)==0x78);
static_assert(offsetof(Texture2D_YT,Loaded)==0x80);
static_assert(offsetof(Texture2D_YT,SecondaryVtable)==0x10);
// Blend-texture grid at +20; each cell is a pointer, colors +d8/+e8.
struct BlendGrid_YT {U8 Unknown00[0x10];I32 Width,Height;U8 Unknown18[8];void** Cells;U8 Unknown28[0xb0];float Color[4];float Shade[4];U8 Unknownf8[0x318];U8 Success;};
static_assert(offsetof(BlendGrid_YT,Width)==0x10);
static_assert(offsetof(BlendGrid_YT,Height)==0x14);
static_assert(offsetof(BlendGrid_YT,Cells)==0x20);
static_assert(offsetof(BlendGrid_YT,Color)==0xd8);
static_assert(offsetof(BlendGrid_YT,Shade)==0xe8);
static_assert(offsetof(BlendGrid_YT,Success)==0x410);
// Particle controller: vector +d0, parent +1f0, suspension bytes +228/+229.
struct ParentFlags_YT {U8 Unknown[0x30];U8 Flags;};
struct ParticleController_YT {U8 Unknown00[0xd0];game_stl::Vector<void*> Children;U8 Unknowne8[0x108];ParentFlags_YT* Parent;U8 Unknown1f8[0x30];U8 Suspended,Pending;U8 Unknown22a[0x7b];U8 Dirty;};
static_assert(offsetof(ParentFlags_YT,Flags)==0x30);
static_assert(offsetof(ParticleController_YT,Children)==0xd0);
static_assert(offsetof(ParticleController_YT,Parent)==0x1f0);
static_assert(offsetof(ParticleController_YT,Suspended)==0x228);
static_assert(offsetof(ParticleController_YT,Pending)==0x229);
static_assert(offsetof(ParticleController_YT,Dirty)==0x2a5);
}
namespace leaf {
void* Combine_Geometry_Thunk_YT(void* objects){return Combine_Geometry_YN(objects);}
REIMPL_REPLACE(0x14013ed40,leaf::Combine_Geometry_Thunk_YT);
void* Create_Mesh_YT(const void* vertices,I32 count,const void* indices,I32 index_count,void* source,U8 bounds){return engine::graphics::Create_General_Mesh(vertices,count,indices,index_count,source,bounds);}
bool Load_And_Append_Emitter_YT(void*,ChunkReaderClass* reader,void* owner){
    void* storage=reimpl::call<void*>(0x140769c58,std::size_t{0x2f8});
    void* emitter=storage?Construct_Emitter_YI(storage):nullptr;
    if(Load_Emitter_YI(emitter,reader)){
        reimpl::original<void(*)(void*,void*)>(0x14014a000)(owner,emitter);
        const char* name=reader->Get_Filename();char* out=static_cast<EmitterLabel_YT*>(emitter)->Filename;
        do{*out++=*name;}while(*name++);return true;
    }
    // Signature from call site 140144554: RCX emitter, EDX=1; slot 2 deleting destructor.
    if(emitter)Slot_YT<void*(*)(void*,U32)>(emitter,2)(emitter,1);
    return false;
}
REIMPL_REPLACE(0x1401444c0,leaf::Load_And_Append_Emitter_YT);
void Update_Buy_Dialog_YT(){
    void* mode=Mode_YT_Global();if(!mode)return;
    // Signature from call site 140037773: RCX mode; AL predicate, slot 30.
    if(Slot_YT<U8(*)(void*)>(mode,30)(mode)!=1)return;
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1){
        if(*reimpl::at<U8>(0x140a62210))return;
        auto* player=static_cast<PlayerContext_YT*>(leaf::Current_Pointer(::players::Primary_Field<void>()));
        if(player){mode=Mode_YT_Global();
            // Signature from call site 1400377b9: RCX mode, EAX kind; slot 28.
            I32 kind=Slot_YT<I32(*)(void*)>(mode,28)(mode);
            Open_Skirmish_Buy_Dialog_YL(player->Context,static_cast<U8>(kind==2),*engine::modes::Manager_Field<U32,0x18>());}
    }else if(!::collision::Session_Has_Owner(Mode_YT_Global()->Session))Show_Reinforcement_Dialog_YF();
}
REIMPL_REPLACE(0x140037760,leaf::Update_Buy_Dialog_YT);
std::uintptr_t Render_Blend_Grid_YT(void* self){return engine::graphics::Bake_Terrain_Renderer_Textures(self);}
REIMPL_REPLACE(0x14018fc60,leaf::Render_Blend_Grid_YT);
void Update_Particle_Suspension_YT(void* self){
    auto* s=static_cast<ParticleController_YT*>(self);auto* parent=s->Parent;if(!parent)return;
    auto count=[&](){return static_cast<std::uint64_t>(s->Children.Last-s->Children.First);};
    if(!s->Suspended){
        if(engine::graphics::Refresh_Renderable_Parent_Flag(parent)||(parent->Flags&0xd)){
            s->Suspended=1;s->Pending=1;
            for(U32 i=0;i<count();++i)leaf::Set_Particle_Transient_Flag(s->Children.First[i],1);
            return;
        }
        if(!s->Suspended)return;
    }
    parent=s->Parent;
    if(engine::graphics::Refresh_Renderable_Parent_Flag(parent)||(parent->Flags&0xd))return;
    for(U32 i=0;i<count();++i){Resize_Particles_YI(s->Children.First[i]);Reset_State_And_Record_Indices_BV(s->Children.First[i]);leaf::Reset_Flag_194_If_Pending(s->Children.First[i]);}
    s->Suspended=0;s->Dirty=1;
    bool pending=s->Pending!=0;if(pending)s->Pending=0;
    for(U32 i=0;i<count();++i){if(pending)Reset_State_And_Record_Indices_BV(s->Children.First[i]);leaf::Clear_Particle_Transient_Flag(s->Children.First[i]);}
}
REIMPL_REPLACE(0x140173c90,leaf::Update_Particle_Suspension_YT);
} // namespace leaf
namespace {
// 140137930: terrain height cell and procedural height-map fields.
struct HeightCell_YT {std::int16_t Height;U8 Texture,Alpha;};
static_assert(sizeof(HeightCell_YT)==4);
static_assert(offsetof(HeightCell_YT,Height)==0);
static_assert(offsetof(HeightCell_YT,Texture)==2);
struct HeightMap_YT {U8 Unknown00[0x10];I32 Width,Height;U8 Unknown18[8];HeightCell_YT* Cells;U8 Unknown28[0x58];U8 Dirty;U8 Unknown81[0x1b];float Spacing;U8 Unknowna0[4];float Scale;U8 Unknowna8[0x38];void* Texture;game_stl::String Name;};
static_assert(offsetof(HeightMap_YT,Width)==0x10);
static_assert(offsetof(HeightMap_YT,Height)==0x14);
static_assert(offsetof(HeightMap_YT,Cells)==0x20);
static_assert(offsetof(HeightMap_YT,Dirty)==0x80);
static_assert(offsetof(HeightMap_YT,Spacing)==0x9c);
static_assert(offsetof(HeightMap_YT,Scale)==0xa4);
static_assert(offsetof(HeightMap_YT,Texture)==0xe0);
static_assert(offsetof(HeightMap_YT,Name)==0xe8);
// 140134b20: material textures, three-vector transforms and micro-chunk scalars.
struct TerrainMaterial_YT {void* Diffuse;game_stl::String DiffuseName;float Translation[3],Rotation[3];float ScaleX,ScaleY,Value48,Value4c;U8 Unknown50[0x30];U8 Enabled,Flag81,Flag82,Unknown83;U32 Mode;void* Bump;game_stl::String BumpName;};
static_assert(offsetof(TerrainMaterial_YT,Diffuse)==0);
static_assert(offsetof(TerrainMaterial_YT,DiffuseName)==8);
static_assert(offsetof(TerrainMaterial_YT,Translation)==0x28);
static_assert(offsetof(TerrainMaterial_YT,Rotation)==0x34);
static_assert(offsetof(TerrainMaterial_YT,ScaleX)==0x40);
static_assert(offsetof(TerrainMaterial_YT,ScaleY)==0x44);
static_assert(offsetof(TerrainMaterial_YT,Value48)==0x48);
static_assert(offsetof(TerrainMaterial_YT,Value4c)==0x4c);
static_assert(offsetof(TerrainMaterial_YT,Enabled)==0x80);
static_assert(offsetof(TerrainMaterial_YT,Flag81)==0x81);
static_assert(offsetof(TerrainMaterial_YT,Flag82)==0x82);
static_assert(offsetof(TerrainMaterial_YT,Mode)==0x84);
static_assert(offsetof(TerrainMaterial_YT,Bump)==0x88);
static_assert(offsetof(TerrainMaterial_YT,BumpName)==0x90);
struct TextureBinding_YT {U8 Unknown00[0x20];U32 Kind;U8 Unknown24[4];game_stl::String Shader,Texture,Secondary;I32 Index;};
struct TextureBindings_YT {U8 Unknown00[0x10];game_stl::Vector<TextureBinding_YT*> Records;U8 Unknown28;U8 Loaded;};
static_assert(offsetof(TextureBinding_YT,Kind)==0x20);
static_assert(offsetof(TextureBinding_YT,Shader)==0x28);
static_assert(offsetof(TextureBinding_YT,Texture)==0x48);
static_assert(offsetof(TextureBinding_YT,Secondary)==0x68);
static_assert(offsetof(TextureBinding_YT,Index)==0x88);
static_assert(offsetof(TextureBindings_YT,Records)==0x10);
static_assert(offsetof(TextureBindings_YT,Loaded)==0x29);
struct ProductionRequest_YT {U8 Unknown00[0x24];I32 Player;U8 Unknown28[0x20];I32 Type,Producer;U32 Argument;U8 Remove;U8 Unknown55[3];I32 Kind,Index;};
struct ProductionPlayer_YT {U8 Unknown00[0x28];game_stl::WString Name;U8 Unknown48[0x358];void* Queue;};
static_assert(offsetof(ProductionRequest_YT,Player)==0x24);
static_assert(offsetof(ProductionRequest_YT,Type)==0x48);
static_assert(offsetof(ProductionRequest_YT,Producer)==0x4c);
static_assert(offsetof(ProductionRequest_YT,Argument)==0x50);
static_assert(offsetof(ProductionRequest_YT,Remove)==0x54);
static_assert(offsetof(ProductionRequest_YT,Kind)==0x58);
static_assert(offsetof(ProductionRequest_YT,Index)==0x5c);
static_assert(offsetof(ProductionPlayer_YT,Name)==0x28);
static_assert(offsetof(ProductionPlayer_YT,Queue)==0x3a0);
}
namespace leaf {
void Generate_Height_Map_YT(void* self){
    auto* s=static_cast<HeightMap_YT*>(self);
    for(I32 y=0;y<s->Height;++y)for(I32 x=0;x<s->Width;++x){
        float spacing=s->Spacing;float py=static_cast<float>(y)*spacing;float px=static_cast<float>(x)*spacing;
        float dy=py-500.0f,dx=px-500.0f;float frequency=(0x1.56f8c4p-5f)/spacing;
        float a=py*frequency;
        float falloff=50.0f-std::sqrt(dy*dy+dx*dx)*(*reimpl::at<float>(0x1408190fc)/spacing);
        if((std::bit_cast<U32>(a)&0x7f800000)>0x1d000000)a=foundation::Sine(a);
        float b=(frequency*1.25f)*px;
        float wave=(std::bit_cast<U32>(b)&0x7f800000)>0x1d000000?foundation::Cosine(b):1.0f;
        float value=((wave*a)*falloff+10.0f)/s->Scale;
        s->Cells[y*s->Width+x].Height=static_cast<std::int16_t>(_mm_cvttss_si32(_mm_set_ss(value)));
        s->Cells[y*s->Width+x].Texture=0;
    }
    s->Name.Size=0;s->Dirty=1;const_cast<char*>(s->Name.c_str())[0]=0;
    leaf::Assign_String_TA(&s->Name,"W_Clouds00",10);
    void* texture=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),s->Name.c_str(),1,1,0);
    AssignRef_YT(s->Texture,texture);
}
REIMPL_REPLACE(0x140137930,leaf::Generate_Height_Map_YT);
U32 Load_Terrain_Material_YT(void* self,ChunkReaderClass* reader){
 return engine::graphics::Load_Terrain_Material(self,*reader,engine::graphics::Terrain_Material_Textures(),engine::graphics::Low_Memory_Mode()!=0);
}
REIMPL_REPLACE(0x140134b20,leaf::Load_Terrain_Material_YT);
void Load_Texture_Bindings_YT(void* self){
    auto* s=static_cast<TextureBindings_YT*>(self);s->Loaded=0;
    engine::graphics::Reset_Shadow_Resources(engine::graphics::Shadow_Resources());
    engine::graphics::Initialize_Shadow_Resources(engine::graphics::Shadow_Resources());
    I32 count=static_cast<I32>(s->Records.Last-s->Records.First);void* manager=*engine::graphics::Asset_Manager_Field<void*>();
    for(I32 i=0;i<count;++i){auto* record=s->Records.First[i];void* texture=Find_Load_Texture_YI(manager,record->Texture.c_str(),1,0,0);void* shader=nullptr;std::unique_ptr<alD3dEffectInstance> shader_owner;
        if(record->Shader.Size){shader=leaf::Create_Named_Effect_Instance(record->Shader.c_str());shader_owner.reset(static_cast<alD3dEffectInstance*>(shader));if(!shader)throw std::runtime_error("Unable to load shadow material shader");
            // Signatures from call sites 140427ecf/140427f0c (RCX shader,RDX name,EAX index),
            // 140427ed7/140427f1c (RCX shader,EDX index,EAX kind), and
            // 140427ef0/140427f57 (RCX shader,EDX index,R8 resource); slots 17,15,23.
            I32 index=Slot_YT<I32(*)(void*,const char*)>(shader,17)(shader,"Texture0");
            if(index!=-1&&Slot_YT<I32(*)(void*,I32)>(shader,15)(shader,index)==6)Slot_YT<void(*)(void*,I32,void*)>(shader,23)(shader,index,texture);
            index=Slot_YT<I32(*)(void*,const char*)>(shader,17)(shader,"Texture1");
            if(index!=-1&&Slot_YT<I32(*)(void*,I32)>(shader,15)(shader,index)==6){void* secondary=Find_Load_Texture_YI(manager,record->Secondary.c_str(),1,0,0);Slot_YT<void(*)(void*,I32,void*)>(shader,23)(shader,index,secondary);}
        }
        record->Index=Append_Ref_Binding_VY(engine::graphics::Shadow_Resources(),texture,record->Kind,shader);shader_owner.release();
    }
    s->Loaded=1;
}
REIMPL_REPLACE(0x140427e20,leaf::Load_Texture_Bindings_YT);
void Process_Tactical_Production_YT(void* self){
    auto* s=static_cast<ProductionRequest_YT*>(self);void* mode=Mode_YT_Global();if(!mode)return;
    // Signature from call sites 14052414c/14052416d: RCX mode, AL predicate; slots 31/30.
    if(Slot_YT<bool(*)(void*)>(mode,31)(mode)){leaf::Process_Construction_Request_YK(self);return;}
    mode=Mode_YT_Global();if(!Slot_YT<bool(*)(void*)>(mode,30)(mode))return;
    auto* player=static_cast<ProductionPlayer_YT*>(::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),s->Player));if(!player)return;
    void* queue=player->Queue;
    if(!queue){game_stl::String name;Construct_Utf8_From_Wide_BV(&name,player->Name.c_str());leaf::Debug_Printf_RZ("Production Event failed - player %s has no build queue.",name.c_str());game_stl::Tidy(&name);return;}
    if(s->Remove==1){if(s->Index<0)return;I32 index=s->Index;I32 count=reimpl::original<I32(*)(void*,I32)>(0x140497510)(queue,s->Kind);if(index<count)leaf::Remove_Production_Item_YB(queue,s->Kind,index,1);return;}
    void* producer=::collision::Find_Object_By_Id(Mode_YT_Global()->Objects,static_cast<std::uint32_t>(s->Producer));
    void* type=foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(),s->Type);
    if(type)Produce_Tactical_Object_YE(queue,type,producer,s->Argument);
}
REIMPL_REPLACE(0x140524130,leaf::Process_Tactical_Production_YT);
} // namespace leaf
namespace {
struct StoryEvent_YT {I32 Kind;U32 Unknown04;game_stl::String Name;U8 Checked;U8 Unknown29[0xb];U32 Frame;};
static_assert(offsetof(StoryEvent_YT,Kind)==0);
static_assert(offsetof(StoryEvent_YT,Name)==8);
static_assert(offsetof(StoryEvent_YT,Checked)==0x28);
static_assert(offsetof(StoryEvent_YT,Frame)==0x34);
// Script signal-list node +10 object; controller +78 vector,+f0 game object.
struct SignalNode_YT {SignalNode_YT* Next;U8 Unknown08[8];void* Object;};
struct SignalController_YT {U8 Unknown00[0x78];game_stl::Vector<void*> Pending;U8 Unknown90[0x60];void* Object;};
struct ScriptTable_YT {U8 Unknown00[0x10];game_stl::Vector<void*> Values;};
struct SignalBehavior_YT {U8 Unknown00[0x68];void* Pending;};
struct SignalObject_YT {U8 Unknown00[0x88];SignalBehavior_YT* Behavior;};
static_assert(offsetof(SignalNode_YT,Next)==0);
static_assert(offsetof(SignalNode_YT,Object)==0x10);
static_assert(offsetof(SignalController_YT,Pending)==0x78);
static_assert(offsetof(SignalController_YT,Object)==0xf0);
static_assert(offsetof(ScriptTable_YT,Values)==0x10);
static_assert(offsetof(SignalBehavior_YT,Pending)==0x68);
static_assert(offsetof(SignalObject_YT,Behavior)==0x88);
}
namespace leaf {
void Handle_Story_Dialog_Event_YT(void* event){
    auto* e=static_cast<StoryEvent_YT*>(event);void* ui=engine::ui::Primary_GUI_Field<void,0>();I32 dialog=engine::ui::Story_Summary().Dialog;
    if(!leaf::Back_Entry_Has_Id(ui,dialog))return;
    switch(e->Kind){
    case 0:Close_Story_Dialog_WS();return;
    case 1:if(e->Name.Size==31&&!std::memcmp(e->Name.c_str(),"IDC_SUMMARY_DIALOG_CLOSE_BUTTON",31))Close_Story_Dialog_WS();return;
    case 2:
        if(!e->Checked)return;
        if(e->Name.Size==19&&!std::memcmp(e->Name.c_str(),"IDC_RADIO_COMPLETED",19))engine::ui::Story_Summary().Active_Filter=0;
        else if(e->Name.Size==16&&!std::memcmp(e->Name.c_str(),"IDC_RADIO_ACTIVE",16))engine::ui::Story_Summary().Active_Filter=1;
        else return;
        Rebuild_Goal_List_UZ();Start_Story_Goal_YM(nullptr,0);return;
    case 12:{
        game_stl::String name;game_stl::Construct_Empty(&name);std::memcpy(name.Buffer,"IDC_GOAL_LIST",14);name.Size=13;
        game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
        U32 selected=leaf::Read_Entry_Wide_Text_BP(ui,dialog,reinterpret_cast<const std::string*>(&name),&text,nullptr,nullptr,nullptr);
        game_stl::Tidy(&name);
        if(selected!=static_cast<U32>(engine::ui::Story_Summary().Selected)){
            engine::ui::Story_Summary().Selected=selected;engine::ui::Story_Summary().Record=Select_Story_Goal_KU(nullptr,0);
            game_stl::Construct_Empty(&name);std::memcpy(name.Buffer,"IDC_STORY_RECAP",16);name.Size=15;
            engine::ui::Story_Summary().Resume_At=0;engine::ui::Story_Summary().Command=0;engine::ui::Story_Summary().Lines=0;
            engine::ui::Clear_Named_Listbox_Rows(ui,engine::ui::Story_Summary().Dialog,reinterpret_cast<const std::string*>(&name),true);game_stl::Tidy(&name);
        }
        Run_Story_Sequence_YE(e->Frame);game_stl::Tidy(&text);return;
    }
    default:return;
    }
}
REIMPL_REPLACE(0x140107bb0,leaf::Handle_Story_Dialog_Event_YT);
bool Consume_Collision_Signal_YT(void* self,void*,void** cursor){
    auto* s=static_cast<SignalController_YT*>(self);
    for(U32 i=0;i<static_cast<std::uint64_t>(s->Pending.Last-s->Pending.First);++i){
        void* candidate=s->Pending.First[i];if(candidate){auto* node=static_cast<SignalNode_YT*>(*cursor);if(::engine::lua::Wrapped_Object_Value<void*>(candidate)==node->Object)return false;}
    }
    void* object=static_cast<SignalNode_YT*>(*cursor)->Object;
    if(object&&GameObject_Has_Active_Locomotion_PF(object))return false;
    void* pending=static_cast<SignalObject_YT*>(s->Object)->Behavior->Pending;if(!pending)return false;
    if(!leaf::Attach_Object_Parallel_Vectors_UC(pending,cursor))return false;
    void* type=leaf::GameObject_Get_Effective_Type_OV(static_cast<SignalNode_YT*>(*cursor)->Object);
    leaf::Append_Type_And_Value_YK(self,type,0xffffffff);
    auto* node=static_cast<SignalNode_YT*>(*cursor);
    void* script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(s->Object));
    void* wrapper=leaf::Wrap_Game_Object_RP(node->Object,script,1);
    void* table=nullptr;
    if(wrapper){auto* t=static_cast<ScriptTable_YT*>(reinterpret_cast<void*>(luascript::Alloc_Lua_Table()));AddRef_YT(wrapper);
        if(t->Values.Last!=t->Values.End){*t->Values.Last=wrapper;AddRef_YT(wrapper);++t->Values.Last;}
        else leaf::Insert_Ref_Vector_TB(&t->Values,t->Values.Last,&wrapper);
        Release_YT(wrapper);table=t;if(t)AddRef_YT(t);
    }
    // Signature from call site 1406e5c03: RCX self, EDX=0,R8 table; result ignored, slot 20.
    Slot_YT<void(*)(void*,U32,void*)>(self,20)(self,0,table);
    // Rule 9: unused volatile pass-through positions following the virtual call are zero.
    leaf::Queue_Sole_Reference_UQ(&table,0,0,0);
    *cursor=static_cast<SignalNode_YT*>(*cursor)->Next;
    if(table)Release_YT(table);return true;
}
REIMPL_REPLACE(0x1406e5aa0,leaf::Consume_Collision_Signal_YT);
} // namespace leaf
namespace {
struct TrailPoint_YT {U8 Unknown00[0xc];U32 Segments;U8 Unknown10[0x1c];};
static_assert(sizeof(TrailPoint_YT)==0x2c);
static_assert(offsetof(TrailPoint_YT,Segments)==0xc);
struct TrailVertex_YT {Vec3_YT Position;U32 Color;float U,V;};
static_assert(sizeof(TrailVertex_YT)==0x18);
static_assert(offsetof(TrailVertex_YT,Position)==0);
static_assert(offsetof(TrailVertex_YT,Color)==0xc);
static_assert(offsetof(TrailVertex_YT,U)==0x10);
static_assert(offsetof(TrailVertex_YT,V)==0x14);
struct Trail_YT {U8 Unknown00[0x20];void* Texture;game_stl::String Name;float Alpha;U8 Unknown4c[0x18];U32 Primitive;float FadeStart,FadeEnd;U8 Unknown70[4];float Time;U8 Unknown78[0x20];game_stl::Vector<TrailPoint_YT> Points;U8 Unknownb0[0x18];float* Times;U8 Unknownd0[0x10];U8* Breaks;U8 Unknowne8[0x10];game_stl::Vector<Vec3_YT> Vertices;};
static_assert(offsetof(Trail_YT,Texture)==0x20);
static_assert(offsetof(Trail_YT,Name)==0x28);
static_assert(offsetof(Trail_YT,Alpha)==0x48);
static_assert(offsetof(Trail_YT,Primitive)==0x64);
static_assert(offsetof(Trail_YT,FadeStart)==0x68);
static_assert(offsetof(Trail_YT,FadeEnd)==0x6c);
static_assert(offsetof(Trail_YT,Time)==0x74);
static_assert(offsetof(Trail_YT,Points)==0x98);
static_assert(offsetof(Trail_YT,Times)==0xc8);
static_assert(offsetof(Trail_YT,Breaks)==0xe0);
static_assert(offsetof(Trail_YT,Vertices)==0xf8);
// alD3dMesh buffer layout, verified by 140187d40; dynamic dword vector +80.
struct DeferredMesh_YT {void* Indices;void* Vertices;};
struct DwordVector_YT {void* Vtable;U32* Data;I32 Count,Capacity;};
struct Mesh_YT {U8 Unknown00[0x20];I32 VertexCount,TriangleCount,VertexType;U32 Format;I32 Stride;U8 Unknown34[0x3c];IDirect3DIndexBuffer9* Indices;IDirect3DVertexBuffer9* Vertices;DwordVector_YT Bones;void* Geometry;U8 Unknowna0[0x68];DeferredMesh_YT* Deferred;};
static_assert(offsetof(DeferredMesh_YT,Indices)==0);
static_assert(offsetof(DeferredMesh_YT,Vertices)==8);
static_assert(offsetof(DwordVector_YT,Data)==8);
static_assert(offsetof(Mesh_YT,VertexCount)==0x20);
static_assert(offsetof(Mesh_YT,TriangleCount)==0x24);
static_assert(offsetof(Mesh_YT,VertexType)==0x28);
static_assert(offsetof(Mesh_YT,Format)==0x2c);
static_assert(offsetof(Mesh_YT,Stride)==0x30);
static_assert(offsetof(Mesh_YT,Indices)==0x70);
static_assert(offsetof(Mesh_YT,Vertices)==0x78);
static_assert(offsetof(Mesh_YT,Bones)==0x80);
static_assert(offsetof(Mesh_YT,Geometry)==0x98);
static_assert(offsetof(Mesh_YT,Deferred)==0x108);
struct TypeChain_YT {U8 Unknown00[8];TypeChain_YT* Next;};
struct VertexOverride_YT {U8 Unknown00[0x94];I32 Type;};
struct MeshSource_YT {U8 Unknown00[0x30];VertexOverride_YT* Override;};
static_assert(offsetof(TypeChain_YT,Next)==8);
static_assert(offsetof(VertexOverride_YT,Type)==0x94);
static_assert(offsetof(MeshSource_YT,Override)==0x30);
void Report_D3D_Error_YT(HRESULT hr){if(hr>=0)return;const char* text=leaf::Error_Code_Name_YG(hr);(*reimpl::at<void(*)(const char*)>(reimpl::Import::KERNEL32_OutputDebugStringA))(text);(*reimpl::at<void(*)(const char*)>(reimpl::Import::KERNEL32_OutputDebugStringA))(reimpl::at<const char>(0x140819c5c));}
}
namespace leaf {
void Render_Trail_YT(void* self){
    auto* s=static_cast<Trail_YT*>(self);auto count=[&](){return s->Points.Last-s->Points.First;};if(static_cast<U32>(count())<=2)return;
    std::uint64_t storage;Add_Int_To_Indexed_Entry_And_Lock(static_cast<I32>((static_cast<U32>(s->Vertices.Last-s->Vertices.First)>>1)*6-6),&storage);
    auto* output=reinterpret_cast<TrailVertex_YT*>(storage);
    float previous=leaf::Ribbon_Point_Opacity_CT(self,0);std::size_t source=0,destination=0;std::uint64_t point=0;
    for(U32 next=1;static_cast<std::uint64_t>(next-1)<static_cast<std::uint64_t>(count()-1);++next){
        float alpha=0;
        if(static_cast<I32>(next)<static_cast<I32>(count())-1&&!s->Breaks[static_cast<I32>(next)]){
            float age=s->Time-s->Times[static_cast<I32>(next)];float fade;
            if(!(age>s->FadeStart))fade=0;
            else if(age>=s->FadeEnd)fade=1;
            else{float t=(age-s->FadeStart)/(s->FadeEnd-s->FadeStart);float squared=t*t;fade=(3.0f-(t+t))*squared;}
            alpha=(1.0f-fade)*s->Alpha;
        }
        U32 old_color=(static_cast<U32>(_mm_cvttss_si32(_mm_set_ss(previous)))<<24)|0xffffff;
        U32 new_color=(static_cast<U32>(_mm_cvttss_si32(_mm_set_ss(alpha)))<<24)|0xffffff;
        for(U32 segment=0;segment<s->Points.First[point].Segments;++segment){
            Vec3_YT a=s->Vertices.First[source],b=s->Vertices.First[source+1],c=s->Vertices.First[source+2],d=s->Vertices.First[source+3];
            auto write=[&](const Vec3_YT& p,U32 color,std::uintptr_t uv){auto& v=output[destination++];v.Position=p;v.Color=color;v.U=*reimpl::at<float>(uv);v.V=*reimpl::at<float>(uv+4);};
            write(a,old_color,0x140a12568);write(b,old_color,0x140a12558);write(c,new_color,0x140a12560);write(c,new_color,0x140a12560);write(d,new_color,0x140a62868);write(b,old_color,0x140a12558);source+=2;
        }
        point=next;previous=alpha;
    }
    if(!s->Texture)AssignRef_YT(s->Texture,Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),s->Name.c_str(),1,1,0));
    reimpl::original<std::uintptr_t(*)(U32,void*,U8,U8)>(0x14013d400)(0,s->Texture,0,0);
    leaf::Bump_Slot_B_Then_Tail_14017fc70(0,s->Primitive,0,0);
}
REIMPL_REPLACE(0x14015b730,leaf::Render_Trail_YT);
bool Load_D3D_Mesh_YT(void* self,ChunkReaderClass* reader,void* source) { return engine::graphics::Load_Mesh_Chunks(self,reader,source); }
} // namespace leaf
namespace {
// Stack at rbp-20 in 140687720: constructor 140440be0 writes through +a8.
struct SpatialState_YT {std::uint64_t Links[3];void* Object;U32 State;Vec3_YT Position,Facing;U8 Unknown3c[0x74];};
static_assert(sizeof(SpatialState_YT)==0xb0);
static_assert(offsetof(SpatialState_YT,State)==0x20);
static_assert(offsetof(SpatialState_YT,Position)==0x24);
static_assert(offsetof(SpatialState_YT,Facing)==0x30);
struct PathResult_YT {U8 Data[0x30];U32 Kind,Id;U8 Unknown38[0x10];};
static_assert(sizeof(PathResult_YT)==0x48);
static_assert(offsetof(PathResult_YT,Kind)==0x30);
static_assert(offsetof(PathResult_YT,Id)==0x34);
struct PathInput_YT {Vec3_YT Start,End;void* Object;U32 Type,Mask;std::uint64_t Zero;float Scale,Radius;U32 Flags;std::uint16_t Enabled;U8 Byte3e,Byte3f;std::uint16_t Zero40;};
static_assert(sizeof(PathInput_YT)==0x48);
static_assert(offsetof(PathInput_YT,Start)==0);
static_assert(offsetof(PathInput_YT,End)==0xc);
static_assert(offsetof(PathInput_YT,Object)==0x18);
static_assert(offsetof(PathInput_YT,Type)==0x20);
static_assert(offsetof(PathInput_YT,Mask)==0x24);
static_assert(offsetof(PathInput_YT,Zero)==0x28);
static_assert(offsetof(PathInput_YT,Scale)==0x30);
static_assert(offsetof(PathInput_YT,Radius)==0x34);
static_assert(offsetof(PathInput_YT,Flags)==0x38);
static_assert(offsetof(PathInput_YT,Enabled)==0x3c);
static_assert(offsetof(PathInput_YT,Byte3e)==0x3e);
static_assert(offsetof(PathInput_YT,Byte3f)==0x3f);
static_assert(offsetof(PathInput_YT,Zero40)==0x40);
struct YieldType_YT {U8 Unknown00[0x1688];U32 Type;U8 Unknown168c[0xc];U32 Mask;};
struct YieldObject_YT {U8 Unknown00[0x50];I32 Id;U8 Unknown54[0x24];Vec3_YT Position;U8 Unknown84[0x214];YieldType_YT* Type;};
struct YieldState_YT {U8 Unknown00[0x38];U32 Id;U8 Unknown3c[0x3c];U32 State,OtherId;};
static_assert(offsetof(YieldType_YT,Type)==0x1688);
static_assert(offsetof(YieldType_YT,Mask)==0x1698);
static_assert(offsetof(YieldObject_YT,Id)==0x50);
static_assert(offsetof(YieldObject_YT,Position)==0x78);
static_assert(offsetof(YieldObject_YT,Type)==0x298);
static_assert(offsetof(YieldState_YT,Id)==0x38);
static_assert(offsetof(YieldState_YT,State)==0x78);
static_assert(offsetof(YieldState_YT,OtherId)==0x7c);
void Register_Singleton_YT(std::uintptr_t descriptor){
    auto* list=&foundation::Singleton_Registry();void* entry=reimpl::at<void>(descriptor);
    if(list->Last!=list->End){*list->Last=entry;++list->Last;}else foundation::Append_Singleton_Holder(entry);
}
}
namespace leaf {
bool Find_Collision_Yield_Path_YT(void* self){
    auto* s=static_cast<YieldState_YT*>(self);
    if(leaf::Check_Pair_Grid_WB(self))return true;
    auto* object=static_cast<YieldObject_YT*>(leaf::Choose_Collision_Yield_Unit_TQ(self));
    if(!object){s->State=4;return true;}
    // Signature from call site 140687785: RCX object, EDX=1; RAX behavior, slot 2.
    void* behavior=Slot_YT<void*(*)(void*,U32)>(object,2)(object,1);
    SpatialState_YT state;leaf::Construct_Spatial_State_KL(&state,object);state.State=2;
    float facing_storage[4];float* facing=leaf::Get_Collision_Facing_LA(self,facing_storage,object);
    state.Facing={facing[0],facing[1],facing[2]};state.Position=object->Position;
    leaf::Collect_Active_Collision_Peers_UR(object,&state);
    leaf::Reset_Movement_Previews_UT(&state);
    reimpl::original<void(*)(void*,void*)>(0x1405c62a0)(&state,object);
    Vec3_YT destination;
    if(!leaf::Find_Ring_Position_NR(engine::modes::Land_Position_Finder(),&state,&destination.X)||
       (destination.X==object->Position.X&&destination.Y==object->Position.Y&&destination.Z==object->Position.Z))s->State=4;
    else{
        PathInput_YT input;input.Start=object->Position;input.End=destination;input.Object=object;input.Type=object->Type->Type;input.Mask=object->Type->Mask;
        input.Zero=0;input.Scale=1;input.Radius=1.5f;input.Flags=0;input.Enabled=1;input.Byte3e=0;input.Byte3f=1;input.Zero40=0;
        PathResult_YT result;leaf::Init_Default_Record(&result);
        bool found=static_cast<U8>(leaf::Refine_Path_Clearance_YO(engine::modes::Land_Pathfinder(),&input,&result))!=0;
        if(found){result.Id=s->Id;result.Kind=4;
            // Signature from call sites 1406879fa (RCX behavior,EDX identifier,AL bool),
            // 140687a0e (RCX behavior,RDX result), 140687a1d (RCX behavior,EDX id).
            // Slots 47,50,41; other registers are volatile from previous calls.
            found=Slot_YT<bool(*)(void*,U32)>(behavior,47)(behavior,s->Id);
            if(found){Slot_YT<void(*)(void*,void*)>(behavior,50)(behavior,&result);Slot_YT<void(*)(void*,U32)>(behavior,41)(behavior,s->Id);s->OtherId=static_cast<U32>(object->Id);s->State=1;}
        }
        if(!found)s->State=4;
        reinterpret_cast<LocomotorSubObject*>(&result)->~LocomotorSubObject();
    }
    leaf::Destroy_Path_Storage_UP(&state);return true;
}
REIMPL_REPLACE(0x140687720,leaf::Find_Collision_Yield_Path_YT);
} // namespace leaf
namespace leaf {
void Rebuild_Terrain_Tile_YT(void* self,void* terrain,I32 tile_x,I32 tile_y,U8 geometry,U8 layers,U8 colors){
    engine::graphics::Rebuild_Terrain_Patch(self,terrain,tile_x,tile_y,geometry,layers,colors);
}
} // namespace leaf
namespace {
// Summary population: faction key std::string +0, display std::wstring +68,
// planet-owning flag +20a8; player faction +68, funds +70, tech +84.
struct SummaryFaction_YT {game_stl::String Name;U8 Unknown20[0x48];game_stl::WString Display;U8 Unknown88[0x2020];U8 PlanetOwner;};
struct SummaryPlayer_YT {U8 Unknown00[0x4c];I32 Id;U8 Unknown50[0x18];SummaryFaction_YT* Faction;float Credits;U8 Unknown74[0x10];U32 Tech;};
struct SummaryPlanet_YT {U8 Unknown00[0x58];I32 Owner;};
struct SummaryObjects_YT {void* Vtable;SummaryPlanet_YT** Objects;I32 Count;};
struct SummaryContext_YT {U8 Unknown00[0x18];void* Objects;U8 Unknown20[0x7c];U32 Era;};
struct FactionNode_YT {FactionNode_YT* Left;FactionNode_YT* Parent;FactionNode_YT* Right;U8 Color,Nil;U8 Unknown1a[6];SummaryFaction_YT* Faction;U32 Count;U8 Unknown2c[4];};
struct FactionTree_YT {FactionNode_YT* Head;std::uint64_t Size;};
struct TreeLocation_YT {FactionNode_YT* Parent;U32 Left;U32 Padding;};
static_assert(offsetof(SummaryFaction_YT,Name)==0);
static_assert(offsetof(SummaryFaction_YT,Display)==0x68);
static_assert(offsetof(SummaryFaction_YT,PlanetOwner)==0x20a8);
static_assert(offsetof(SummaryPlayer_YT,Id)==0x4c);
static_assert(offsetof(SummaryPlayer_YT,Faction)==0x68);
static_assert(offsetof(SummaryPlayer_YT,Credits)==0x70);
static_assert(offsetof(SummaryPlayer_YT,Tech)==0x84);
static_assert(offsetof(SummaryPlanet_YT,Owner)==0x58);
static_assert(offsetof(SummaryObjects_YT,Objects)==8);
static_assert(offsetof(SummaryObjects_YT,Count)==0x10);
static_assert(offsetof(SummaryContext_YT,Objects)==0x18);
static_assert(offsetof(SummaryContext_YT,Era)==0x9c);
static_assert(offsetof(FactionNode_YT,Left)==0);
static_assert(offsetof(FactionNode_YT,Parent)==8);
static_assert(offsetof(FactionNode_YT,Right)==0x10);
static_assert(offsetof(FactionNode_YT,Color)==0x18);
static_assert(offsetof(FactionNode_YT,Nil)==0x19);
static_assert(offsetof(FactionNode_YT,Faction)==0x20);
static_assert(offsetof(FactionNode_YT,Count)==0x28);
static_assert(sizeof(FactionNode_YT)==0x30);
static_assert(offsetof(FactionTree_YT,Head)==0);
static_assert(offsetof(FactionTree_YT,Size)==8);
static_assert(offsetof(TreeLocation_YT,Parent)==0);
static_assert(offsetof(TreeLocation_YT,Left)==8);
// Fleet overview record: counts +110,+120,+130,+140 and four vectors +148.
struct FleetCount_YT {std::uint64_t Count;U8 Unknown08[8];};
struct FleetPair_YT {void* First;void* Second;};
struct FleetOverview_YT {U8 Unknown00[0x110];FleetCount_YT Counts[3];std::uint64_t Count3;game_stl::Vector<FleetPair_YT> Groups[4];};
struct FleetRow_YT {FleetOverview_YT* Record;U8 First;U8 Padding[3];I32 Kind;};
static_assert(sizeof(FleetOverview_YT)==0x1a8);
static_assert(offsetof(FleetOverview_YT,Counts)==0x110);
static_assert(offsetof(FleetOverview_YT,Count3)==0x140);
static_assert(offsetof(FleetOverview_YT,Groups)==0x148);
static_assert(offsetof(FleetCount_YT,Count)==0);
static_assert(sizeof(FleetCount_YT)==0x10);
static_assert(sizeof(FleetPair_YT)==0x10);
static_assert(sizeof(FleetRow_YT)==0x10);
static_assert(offsetof(FleetRow_YT,Record)==0);
static_assert(offsetof(FleetRow_YT,First)==8);
static_assert(offsetof(FleetRow_YT,Kind)==0xc);
I32 Player_Count_YT(){return static_cast<I32>(*::players::Primary_Field<SummaryPlayer_YT**, 0x8>()-*::players::Primary_Field<SummaryPlayer_YT**>());}
SummaryPlayer_YT* Find_Summary_Player_YT(I32 index){return static_cast<SummaryPlayer_YT*>(::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),index));}
void Add_Faction_Planet_YT(FactionTree_YT& tree,SummaryFaction_YT* faction){
    TreeLocation_YT location;location.Parent=tree.Head->Parent;location.Left=0;auto* candidate=tree.Head;auto* node=location.Parent;
    while(!node->Nil){auto& key=node->Faction->Name;auto& search=faction->Name;std::size_t length=key.Size<search.Size?key.Size:search.Size;
        I32 cmp=std::memcmp(key.c_str(),search.c_str(),length);location.Parent=node;
        if(cmp<0||(cmp==0&&key.Size<search.Size)){location.Left=0;node=node->Right;}else{candidate=node;location.Left=1;node=node->Left;}
    }
    if(!candidate->Nil&&!leaf::String_Less_IY(faction,candidate->Faction)){++candidate->Count;return;}
    if(tree.Size==0x555555555555555ull){leaf::Throw_Vector_Too_Long_RZ();__assume(0);}
    auto* inserted=static_cast<FactionNode_YT*>(game_stl::Game_New(0x30));inserted->Faction=faction;inserted->Count=1;inserted->Left=tree.Head;inserted->Parent=tree.Head;inserted->Right=tree.Head;inserted->Color=0;inserted->Nil=0;
    leaf::Insert_Tree_Node_QI(&tree,&location,inserted);
}
FactionNode_YT* Next_Faction_YT(FactionNode_YT* node){
    if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;return node;}
    auto* parent=node->Parent;while(!parent->Nil&&node==parent->Right){node=parent;parent=parent->Parent;}return parent;
}
void Summary_Text_YT(game_stl::WString& text,std::uintptr_t dialog,const char* name,bool fixed){
    game_stl::WString copy;copy.Pointer=nullptr;copy.Size=0;copy.Capacity=7;const wchar_t* chars=text.c_str();
    leaf::Assign_Wide_Text_TC(&copy,chars,std::wcslen(chars));
    game_stl::String control;
    if(fixed){control.Pointer=static_cast<char*>(game_stl::Game_New(0x20));control.Size=19;control.Capacity=31;std::memcpy(control.Pointer,name,20);}
    else{control.Pointer=nullptr;control.Size=0;control.Capacity=15;leaf::Assign_String_TA(&control,name,std::strlen(name));}
    leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(dialog),reinterpret_cast<const std::string*>(&control),&copy);
    game_stl::Tidy(&control);game_stl::Tidy(&copy);
}
const wchar_t* Summary_Localized_YT(std::uintptr_t key){auto* text=static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(key)));return text->c_str();}
void Build_Fleet_Rows_YT(){
    auto* records=reimpl::at<game_stl::Vector<FleetOverview_YT>>(0x140a62538);auto* rows=reimpl::at<game_stl::Vector<FleetRow_YT>>(0x140a62578);rows->Last=rows->First;
    for(U32 i=0;i<static_cast<std::uint64_t>(records->Last-records->First);++i){
        auto* record=records->First+i;FleetRow_YT row;row.Record=record;row.First=1;row.Kind=-1;I32 last_kind=-1;
        auto append=[&](){if(rows->Last==rows->End)leaf::Insert_Words16_SW(rows,rows->Last,&row);else{std::memcpy(rows->Last,&row,sizeof row);++rows->Last;}};
        for(I32 kind=0;kind<4;++kind){auto n=kind==3?record->Count3:record->Counts[kind].Count;
            if(static_cast<std::uint64_t>(record->Groups[kind].Last-record->Groups[kind].First)+n){row.Kind=kind;last_kind=kind;append();row.First=0;}
        }
        if(last_kind==-1)append();
    }
}
void Populate_Summary_YT(void* self,bool fleet){
    if(!self)return;auto* context=static_cast<SummaryContext_YT*>(self);Vec3_YT point={0,0,0};
    auto* objects=static_cast<SummaryObjects_YT*>(leaf::Filter_Objects_KX(context->Objects,3,-1,-1,&point.X,0.0f,INT32_MAX,-1));
    auto* player=static_cast<SummaryPlayer_YT*>(leaf::Current_Pointer(::players::Primary_Field<void>()));I32 player_id=player->Id;
    auto* planets=reimpl::at<game_stl::Vector<SummaryPlanet_YT*>>(0x140a62370);planets->Last=planets->First;
    FactionTree_YT tree;tree.Size=0;tree.Head=static_cast<FactionNode_YT*>(game_stl::Game_New(0x30));tree.Head->Left=tree.Head;tree.Head->Parent=tree.Head;tree.Head->Right=tree.Head;tree.Head->Color=1;tree.Head->Nil=1;
    for(I32 i=0;i<objects->Count;++i){auto* planet=objects->Objects[i];auto* owner=Find_Summary_Player_YT(planet->Owner);auto* faction=owner?owner->Faction:nullptr;
        if(faction->PlanetOwner)Add_Faction_Planet_YT(tree,faction);
        if(planet->Owner==player_id){if(planets->Last==planets->End)leaf::Insert_Qword_Vector_TB(planets,planets->Last,reinterpret_cast<const std::uint64_t*>(&planet));else{*planets->Last=planet;++planets->Last;}}
    }
    game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    leaf::Assign_Wide_Text_TC(&text,L"",0);
    float funds=player->Credits;U32 era=tiny::Get_Dword_Field<0>(&context->Era);
    const wchar_t* localized=Summary_Localized_YT(0x140816500);
    leaf::Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140816518),localized,era);
    std::uintptr_t dialog=fleet?0x140a1222c:0x140a12228;Summary_Text_YT(text,dialog,reimpl::at<const char>(0x140816528),true);
    localized=Summary_Localized_YT(0x140816540);
    leaf::Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140816560),localized,static_cast<double>(funds));
    Summary_Text_YT(text,dialog,reimpl::at<const char>(0x140816570),true);
    I32 row=0;for(auto* node=tree.Head->Left;node!=tree.Head&&row<2;node=Next_Faction_YT(node),++row){
        auto* faction=node->Faction;U32 tech=0;for(I32 i=0;i<Player_Count_YT();++i){auto* p=Find_Summary_Player_YT(i);if(p->Faction==faction){tech=p->Tech;break;}}
        const wchar_t* tech_text=Summary_Localized_YT(0x140816588);const wchar_t* planets_text=Summary_Localized_YT(0x140816598);
        leaf::Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1408165a8),faction->Display.c_str(),planets_text,node->Count,tech_text,tech);
        char name[280];leaf::Format_Narrow_Unbounded_Flagged_IY(name,"IDC_STATIC_SUMMARY%d",row);Summary_Text_YT(text,dialog,name,false);
    }
    auto count=planets->Last-planets->First;I32* scroll=reimpl::at<I32>(fleet?0x140a62570:0x140a62560);I32 page=fleet?10:6;
    if(static_cast<std::uint64_t>(count-*scroll)<static_cast<U32>(page))*scroll=static_cast<I32>(count)-page;if(*scroll<0)*scroll=0;
    leaf::Refresh_Object_Inspection_YN();
    if(fleet){Build_Fleet_Rows_YT();leaf::Update_Fleet_Summary_YK();}else leaf::Update_Income_Summary_YK();
    game_stl::Tidy(&text);
    auto* node=tree.Head->Parent;while(!node->Nil){reimpl::original<void(*)(void*,void*,void*)>(0x14006c2e0)(&tree,&tree,node->Right);auto* next=node->Left;game_stl::Game_Delete(node,0x30);node=next;}game_stl::Game_Delete(tree.Head,0x30);
}
}
namespace leaf {
void Populate_Income_Summary_YT(void* self){Populate_Summary_YT(self,false);}
REIMPL_REPLACE(0x1401104a0,leaf::Populate_Income_Summary_YT);
void Populate_Fleet_Summary_YT(void* self){Populate_Summary_YT(self,true);}
REIMPL_REPLACE(0x140115510,leaf::Populate_Fleet_Summary_YT);
} // namespace leaf
