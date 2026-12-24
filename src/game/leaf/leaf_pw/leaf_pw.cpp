#include "game/ui/battle_load.hpp"
#include "game/ui/dialog_activity.hpp"
#include <array>
#include <stdexcept>
#include "game/gameobject/behavior_queries.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/lua/cleanup.hpp"
#include "game/render/occlusion_cache.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/render/render_target_state.hpp"
// Recovery group pw. Layouts and call signatures checked against the original image.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "leaf_api_pw.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <bit>
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p,std::size_t n) { return (*static_cast<F**>(p))[n]; }
// RefCountClass slots 0/1, 1401f92b0 / 1401f92c0. Used by the render
// targets, depth buffers, TextureClass and OcclusionRenderPassClass below.
std::uint32_t Add(void* p) { return Slot<std::uint32_t(*)(void*)>(p,0)(p); }
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
void Assign(void*& dst,void* src) { if(dst!=src) { if(dst) Release(dst); dst=src; if(src) Add(src); } }
// GameModeClass and its Land/Space subclasses: slot 28, implementations
// 14018ceb0 / 14018cec0; slots 69/71 return manager pointers.
struct Mode { std::uint8_t Pad[0x338]; void* Terrain; };
FIELD(Mode,Terrain,0x338);
// BehaviorClass owner (constructor 1404c32d0).
struct OwnerBehavior { std::uint8_t Pad[0x28]; GameObjectClass* Owner; };
FIELD(OwnerBehavior,Owner,0x28);
// GameObjectTypeClass speed and garrison/movement fields, read by these bodies.
struct ObjectType { std::uint8_t Pad[0x1b68]; float HeightOffset; std::uint8_t Pad1b6c[0x7f8]; float MoveDistance; std::uint8_t Pad2368[0x28]; std::int32_t* Bones; std::int32_t BoneCount; };
FIELD(ObjectType,HeightOffset,0x1b68); FIELD(ObjectType,MoveDistance,0x2364); FIELD(ObjectType,Bones,0x2390); FIELD(ObjectType,BoneCount,0x2398);
struct Position { float X,Y,Z; }; static_assert(sizeof(Position)==12);
struct CameraTimer { std::int32_t Base,Scaled; };
FIELD(CameraTimer,Base,0); FIELD(CameraTimer,Scaled,4); static_assert(sizeof(CameraTimer)==8);
// CameraTrackClass, field evidence 1404aaae0. Embedded key vector starts at 0.
struct CameraTrack { std::uint8_t Pad0[0x9c]; float TerrainX,TerrainY; std::uint8_t PadA4[4]; Position Start,End; std::uint8_t PadC0[0x8c]; CameraTimer Timer; std::int32_t Frame; std::uint8_t Pad158[8]; Mode* GameMode; std::uint8_t Pad168[0x55]; std::uint8_t Active; std::uint8_t Pad1be[0xb2]; std::int32_t State; };
FIELD(CameraTrack,TerrainX,0x9c); FIELD(CameraTrack,TerrainY,0xa0); FIELD(CameraTrack,Start,0xa8); FIELD(CameraTrack,End,0xb4); FIELD(CameraTrack,Timer,0x14c); FIELD(CameraTrack,Frame,0x154); FIELD(CameraTrack,GameMode,0x160); FIELD(CameraTrack,Active,0x1bd); FIELD(CameraTrack,State,0x270);
// Key occupies [rsp+20,rsp+80), 0x60 bytes; next stack key begins at +80.
struct CameraKey { Position Point; float Rotation[3]; Position Offset; std::int32_t Frame,Kind,ObjectId,UnknownId; std::uint32_t Flags; float Weight; std::uint32_t Rest[4]; std::int32_t Duration; std::uint8_t Enabled,Relative,Flag; std::uint8_t Padding[13]; };
FIELD(CameraKey,Point,0); FIELD(CameraKey,Rotation,0xc); FIELD(CameraKey,Offset,0x18); FIELD(CameraKey,Frame,0x24); FIELD(CameraKey,Kind,0x28); FIELD(CameraKey,ObjectId,0x2c); FIELD(CameraKey,UnknownId,0x30); FIELD(CameraKey,Flags,0x34); FIELD(CameraKey,Weight,0x38); FIELD(CameraKey,Duration,0x4c); FIELD(CameraKey,Enabled,0x50); FIELD(CameraKey,Relative,0x51); FIELD(CameraKey,Flag,0x52); static_assert(sizeof(CameraKey)==0x60);
}
namespace leaf {
float LandTeamContainerLocomotorBehaviorClass_Get_Movement_Factor_PW(void* raw) {
    auto* self=static_cast<OwnerBehavior*>(raw);
    // GameObjectClass / IRootClass slot 2, 140395ac0: (this,int)->interface.
    void* team=self->Owner->Get_Interface(0x16);
    if(!team) return 0.0f;
    const auto count=static_cast<std::uint32_t>(collision::Interface_Member_Count(team));
    if(!count) return 0.0f;
    const float sentinel=(-1.0f);
    float factor=sentinel;
    for(std::uint32_t i=0;i<count;++i) {
        auto* member=static_cast<GameObjectClass*>(collision::Interface_Member_At(team,static_cast<std::int32_t>(i)));
        if(member) {
            float value=Movement_Scaled_Factor_PT(member->Type,self->Owner);
            if(factor==sentinel || factor>value) factor=value;
        }
    }
    if(!(0.0f>=factor)) return factor;
    return collision::Collision_Type_Speed(self->Owner->Type,self->Owner);
}
REIMPL_REPLACE(0x1405ab540,leaf::LandTeamContainerLocomotorBehaviorClass_Get_Movement_Factor_PW);

std::uint32_t Load_Object_Behaviors_PW(void* object,void* input,std::uint8_t nested) {
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t result=1;
    if(nested==1 && reader->Cur_Chunk_Id()!=0x4b7) return result;
    // Saved behavior records are local; object component indices are signed8.
    struct Record { std::uint32_t Hash,Frame,Counter,Pad; std::uint64_t Identity; };
    static_assert(sizeof(Record)==24); FIELD(Record,Hash,0); FIELD(Record,Frame,4); FIELD(Record,Counter,8); FIELD(Record,Identity,16);
    std::array<Record,128> records{};
    std::int32_t count=0;
    if(reader->Open_Chunk()) do {
        if(reader->Cur_Chunk_Id()==0x4b8) {
            if(static_cast<std::size_t>(count)>=records.size())throw std::runtime_error("Too many behavior records in saved object");
            if(reader->Open_Micro_Chunk()) do {
                auto& record=records[count];
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&record.Hash,4,nullptr); break;
                case 1: reader->Read(&record.Frame,4,nullptr); break;
                case 2: reader->Read(&record.Counter,4,nullptr); break;
                case 3: reader->Read(&record.Identity,8,nullptr); break;
                default: break;
                }
                result &= static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
            } while(reader->Open_Micro_Chunk());
            ++count;
        }
        result &= static_cast<std::uint8_t>(reader->Close_Chunk());
    } while(reader->Open_Chunk());
    for(std::int32_t i=0;i<count;++i) {
        auto* behavior=static_cast<BehaviorClass*>(Create_Behavior_By_Hash_MP(records[i].Hash));
        if(behavior) {
            Attach_Behavior_PU(object,behavior,1);
            behavior->NextUpdateFrame=static_cast<std::int32_t>(records[i].Frame);
            // BehaviorClass slot 12 Set_Owner, 14018cfa0 in all subclasses.
            behavior->Set_Owner(static_cast<GameObjectClass*>(object));
            behavior->Counter=static_cast<std::int32_t>(records[i].Counter);
            foundation::register_saved_identity(records[i].Identity,reinterpret_cast<std::uint64_t>(static_cast<SignalListenerClass*>(behavior)));
        }
    }
    return result;
}
REIMPL_REPLACE(0x14039cca0,leaf::Load_Object_Behaviors_PW);

std::uint32_t Set_Camera_Track_Destination_PW(void* raw,float* target,float speed,void* rawObject) {
    auto* self=static_cast<CameraTrack*>(raw);
    if(!self->GameMode) return 0;
    Reset_Camera_Track_PU(self);
    self->Frame=0;
    if(Slot<std::int32_t(*)(void*)>(self->GameMode,28)(self->GameMode)==1 && self->GameMode->Terrain)
        target[2]=Terrain_Bilinear_Height_CE(self->GameMode->Terrain,self->TerrainX,self->TerrainY);
    float dy=target[1]-self->Start.Y,dx=target[0]-self->Start.X,dz=target[2]-self->Start.Z;
    float distance=std::sqrt((dy*dy+dx*dx)+dz*dz);
    Position offset{self->End.X-self->Start.X,self->End.Y-self->Start.Y,self->End.Z-self->Start.Z};
    const auto oldFrame=self->Frame;
    CameraKey key{};
    key.Point=self->Start; key.Frame=oldFrame; key.Kind=1; key.ObjectId=-1; key.UnknownId=-1; key.Weight=0.5f; key.Duration=300; key.Enabled=0; key.Relative=1;
    const auto frames=static_cast<std::int32_t>(distance/speed);
    Insert_Rotation_Key(self,&key);
    key.Point=self->End;
    CameraKey copy=key;
    Insert_Position_Key(self,&copy);
    key.Frame=frames==oldFrame ? frames+1 : frames;
    if(!rawObject) {
        key.Point={target[0],target[1],target[2]};
        Insert_Rotation_Key(self,&key);
        copy=key;
        copy.Point={key.Point.X+offset.X,key.Point.Y+offset.Y,key.Point.Z+offset.Z};
    } else {
        key.ObjectId=static_cast<GameObjectClass*>(rawObject)->Unknown50;
        Insert_Rotation_Key(self,&key);
        copy=key; copy.Offset=offset;
    }
    Insert_Position_Key(self,&copy);
    Set_Registry_Value_And_Scaled(&self->Timer,100000.0f/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));
    self->State=0; self->Active=0;
    return static_cast<std::uint32_t>(self->Timer.Scaled); // EAX retained from 1404ad3a0.
}
REIMPL_REPLACE(0x1404aaae0,leaf::Set_Camera_Track_Destination_PW);
}

namespace {
// Original names unknown: both routines render the planet icon to an alD3dRenderTarget,
// then install a TextureClass in the dialog. All three classes use RefCountClass slots.
void Make_Planet_Icon(void* target,void* depth,std::uint32_t dialogId) {
    const float color[3]={157.0f/255.0f,123.0f/255.0f,49.0f/255.0f};
    leaf::Store_Packed_Rgb_Color_Components(color);
    if(reimpl::original<bool(*)(void*,void*,std::uint32_t,std::uint8_t,std::uint8_t)>(0x14013ce10)(target,depth,1,1,1)) {
        leaf::Render_Secondary_Scenes_NY(); leaf::Render_Primary_Scenes_NY();
        reimpl::original<std::uintptr_t(*)()>(0x14013ce40)();
        void* texture=reimpl::original<void*(*)(void*)>(0x14013d250)(target);
        texture=leaf::Copy_Texture_For_Format_PS(texture,0);
        void* block=reimpl::call<void*>(0x140769c58,std::size_t{0x20});
        void* wrapper=block ? leaf::TextureClass_Construct_OZ(block,texture) : nullptr;
        if(wrapper) Add(wrapper);
        game_stl::String name; game_stl::Construct_Empty(&name);
        std::memcpy(name.Buffer,"IDC_PLANET_ICON",16); name.Size=15;
        float rgba[4];
        engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(rgba,255,255,255,255);
        engine::ui::Set_Named_Custom_Image(engine::ui::Primary_GUI_Field<void,0>(),dialogId,&name,wrapper,rgba,2,1);
         game_stl::Tidy(&name);
        game_stl::Construct_Empty(&name); std::memcpy(name.Buffer,"IDC_PLANET_ICON",16); name.Size=15;
        engine::ui::Clear_Named_Custom_Image_Border_Color(engine::ui::Primary_GUI_Field<void,0>(),dialogId,&name);
        game_stl::Tidy(&name);
        if(wrapper) Release(wrapper);
    }
}
// OcclusionRenderPassClass constructor in 14048a3e0: +10 membership, +28 effect.
struct OcclusionPass { void* VTable; std::int32_t References; std::uint8_t PadC[4]; void* MembershipVTable; void* Membership; std::uint32_t Flags; std::uint8_t Pad24[4]; void* Effect; std::int32_t Mode; std::uint8_t Enabled; std::uint8_t Pad35[3]; };
FIELD(OcclusionPass,VTable,0); FIELD(OcclusionPass,References,8); FIELD(OcclusionPass,MembershipVTable,0x10); FIELD(OcclusionPass,Membership,0x18); FIELD(OcclusionPass,Flags,0x20); FIELD(OcclusionPass,Effect,0x28); FIELD(OcclusionPass,Mode,0x30); FIELD(OcclusionPass,Enabled,0x34); static_assert(sizeof(OcclusionPass)==0x38);
struct PassRecord { float Color[4]; std::int32_t Mode; std::uint8_t Pad14[4]; void* Pass; };
FIELD(PassRecord,Color,0); FIELD(PassRecord,Mode,0x10); FIELD(PassRecord,Pass,0x18); static_assert(sizeof(PassRecord)==0x20);
struct PassVector { void* VTable; PassRecord* Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(PassVector,VTable,0); FIELD(PassVector,Data,8); FIELD(PassVector,Count,0x10); FIELD(PassVector,Capacity,0x14);
}
namespace leaf {
std::uintptr_t Render_Global_Planet_Icon_PW() {
    std::uintptr_t result=0;
    void* target=engine::graphics::Create_Render_Target(512,512);
    Assign(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Render_Target),target);
    void* depth=engine::graphics::Create_Depth_Buffer(512,512);
    Assign(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Depth_Buffer),depth);
    // The global flavor additionally destroys the cached DrawPrimitive after a successful render.
    // Track success via a dedicated body below: the original does not destroy it on failed Begin.
    const float color[3]={157.0f/255.0f,123.0f/255.0f,49.0f/255.0f};
    Store_Packed_Rgb_Color_Components(color);
    if(reimpl::original<bool(*)(void*,void*,std::uint32_t,std::uint8_t,std::uint8_t)>(0x14013ce10)(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Render_Target),*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Depth_Buffer),1,1,1)) {
        Render_Secondary_Scenes_NY(); Render_Primary_Scenes_NY(); reimpl::original<std::uintptr_t(*)()>(0x14013ce40)();
        void* texture=reimpl::original<void*(*)(void*)>(0x14013d250)(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Render_Target));
        texture=Copy_Texture_For_Format_PS(texture,0);
        void* block=reimpl::call<void*>(0x140769c58,std::size_t{0x20});
        void* wrapper=block ? TextureClass_Construct_OZ(block,texture) : nullptr;
        if(wrapper) Add(wrapper);
        game_stl::String name; game_stl::Construct_Empty(&name); std::memcpy(name.Buffer,"IDC_PLANET_ICON",16); name.Size=15;
        float rgba[4]; engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(rgba,255,255,255,255);
        engine::ui::Set_Named_Custom_Image(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Dialog),&name,wrapper,rgba,2,1);
         game_stl::Tidy(&name);
        game_stl::Construct_Empty(&name); std::memcpy(name.Buffer,"IDC_PLANET_ICON",16); name.Size=15;
        engine::ui::Clear_Named_Custom_Image_Border_Color(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Dialog),&name); game_stl::Tidy(&name);
        if(wrapper) Release(wrapper);
        void* cached=*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Preview);
        if(cached) { reimpl::original<void(*)(void*)>(0x140271360)(cached); reimpl::call<void>(0x140769c94,cached,std::size_t{0x20}); }
        *engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Preview)=nullptr;
    }
    if(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Render_Target)) { result=Release(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Render_Target)); *engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Render_Target)=nullptr; }
    if(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Depth_Buffer)) { result=Release(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Depth_Buffer)); *engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Depth_Buffer)=nullptr; }
    return result;
}
REIMPL_REPLACE(0x140092330,leaf::Render_Global_Planet_Icon_PW);
std::uintptr_t Render_Planet_Icon_PW() {
    void* target=engine::graphics::Create_Render_Target(512,512); if(target) Add(target);
    void* depth=engine::graphics::Create_Depth_Buffer(512,512); if(depth) Add(depth);
    Make_Planet_Icon(target,depth,static_cast<std::uint32_t>(engine::ui::Planet_Information().Dialog));
    std::uintptr_t result=0;
    if(target) result=Release(target); if(depth) result=Release(depth);
    return result;
}
REIMPL_REPLACE(0x1400d6120,leaf::Render_Planet_Icon_PW);
void* Get_Occlusion_Render_Pass_PW(const float* color,std::int32_t mode) {
    auto* vector=engine::graphics::Occlusion_Field<PassVector>();
    if(mode==1) for(std::int32_t i=0;i<vector->Count;++i) {
        if(leaf::Color_Equal(vector->Data[i].Color,color) && vector->Data[i].Mode==1) {
            if(vector->Data[i].Pass) return vector->Data[i].Pass;
            break;
        }
    }
    static const char* const names[]={nullptr,"MeshOccludedUnit","RSkinOccludedUnit"};
    void* effect=leaf::Create_Named_Effect_Instance(names[mode]);
    if(effect)Add(effect);
    return engine::lua::With_Reference(effect,[&]()->void* {
    // alD3dEffectInstance slots 14/15/16/20: count 14018ce70, type
    // 14018b730, name 14018b770, Set_Vector 14018b8d0.
    if(Slot<std::int32_t(*)(void*)>(effect,14)(effect)>0) {
        std::int32_t i=0;
        do {
            if(Slot<std::int32_t(*)(void*,std::int32_t)>(effect,15)(effect,i)==3) {
                const char* name=Slot<const char*(*)(void*,std::int32_t)>(effect,16)(effect,i);
                if(_stricmp(name,"COLOR")==0) {
                    float copy[4]; std::memcpy(copy,color,sizeof copy);
                    Slot<std::uintptr_t(*)(void*,std::int32_t,const float*)>(effect,20)(effect,i,copy);
                }
            }
            ++i;
        } while(i<Slot<std::int32_t(*)(void*)>(effect,14)(effect));
    }
    auto* pass=new engine::graphics::Occlusion_Pass;
    pass->AddRef();
    return engine::lua::With_Reference(pass,[&]()->void* {
    pass->Effect=static_cast<RefCountClass*>(effect);if(effect)Add(effect); pass->Mode=1; pass->Flags=0x20;
    PassRecord local;
    ::Float4_Set_One(local.Color);
    std::memcpy(local.Color,color,sizeof local.Color); local.Mode=mode; local.Pass=pass;
    static_cast<OcclusionPass*>(local.Pass)->Enabled=engine::graphics::Occlusion_Enabled();
    const auto capacity=static_cast<std::int32_t>(vector->Capacity<<1)>>1;
    if(vector->Count>=capacity) {
        const auto grow=capacity/10<10 ? 10 : capacity/10;
        leaf::Resize_Pass_Cache_PU(vector,capacity+grow,false,true);
    }
    const auto index=vector->Count++;
    auto& out=vector->Data[index]; std::memcpy(out.Color,local.Color,sizeof out.Color); out.Mode=local.Mode; Assign(out.Pass,local.Pass);


    return pass;
    });
    });
}
REIMPL_REPLACE(0x14048a3e0,leaf::Get_Occlusion_Render_Pass_PW);
}

namespace {
// DrainLifeAbilityClass +180 controls reference-count cleanup; SpecialAbilityDataPackClass
// four DynamicVectorClass arrays at +1a8/+1c0/+1d8/+1f0 (constructor 14055d530).
struct PointerArray { void* VTable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(PointerArray,VTable,0); FIELD(PointerArray,Data,8); FIELD(PointerArray,Count,0x10); FIELD(PointerArray,Capacity,0x14); static_assert(sizeof(PointerArray)==0x18);
struct AbilityData { std::uint8_t Pad[0x1a8]; PointerArray Effects,Objects; std::uint8_t ValuesA[0x18],ValuesB[0x18]; std::uint8_t Pad208[0x18]; void* Target; std::uint8_t Pending,Active; std::uint8_t Pad22a[2]; std::uint32_t State; };
FIELD(AbilityData,Effects,0x1a8); FIELD(AbilityData,Objects,0x1c0); FIELD(AbilityData,ValuesA,0x1d8); FIELD(AbilityData,ValuesB,0x1f0); FIELD(AbilityData,Target,0x220); FIELD(AbilityData,Pending,0x228); FIELD(AbilityData,Active,0x229); FIELD(AbilityData,State,0x22c);
struct DrainAbility { std::uint8_t Pad[0x180]; float Persistent; }; FIELD(DrainAbility,Persistent,0x180);
struct EatAbility { std::uint8_t Pad[0x178]; float Probability; }; FIELD(EatAbility,Probability,0x178);
}
namespace leaf {
std::uintptr_t DrainLifeAbilityClass_Remove_Target_PW(void* raw,void* rawOwner,void* target) {
    if(!rawOwner || !target) return 0;
    auto* owner=static_cast<GameObjectClass*>(rawOwner);
    auto* data=reinterpret_cast<AbilityData*>(owner->SpecialAbilityData);
    if(!data) return 0;
    const auto originalCount=data->Objects.Count;
    std::uintptr_t result=0;
    for(std::int32_t i=originalCount-1;i>=0;--i) if(data->Objects.Data[i]==target) {
        if(i<data->Objects.Count) {
            const auto remaining=static_cast<std::uint32_t>(data->Objects.Count-i-1);
            if(remaining) {
                if(data->Objects.Capacity&0x80000000u) std::memmove(data->Objects.Data+i,data->Objects.Data+i+1,static_cast<std::size_t>(remaining)*8);
                else for(std::uint32_t j=0;j<remaining;++j) data->Objects.Data[i+j]=data->Objects.Data[i+j+1];
            }
            --data->Objects.Count;
        }
        Erase_Dword_Vector_BP(data->ValuesA,i); Erase_Dword_Vector_BP(data->ValuesB,i);
        if(i<data->Effects.Count) {
            if(data->Effects.Data[i]) {
                reimpl::original<std::uintptr_t(*)(void*)>(0x1407dcd00)(data->Effects.Data[i]);
                void** storage=data->Effects.Data;
                if(storage[i]) { result=Release(storage[i]); storage[i]=nullptr; }
            }
            if(i<data->Effects.Count) { result=Move_Lightning_References_PF(&data->Effects,i,i+1,static_cast<std::uint32_t>(data->Effects.Count-i-1)); --data->Effects.Count; }
        }
    }
    if(static_cast<DrainAbility*>(raw)->Persistent==0.0f) result=Count_Selected_Behaviors_PU(target,0,1);
    // EAX is reloaded with the remaining count even when no tail call is taken.
    result=static_cast<std::uint32_t>(data->Objects.Count);
    if(originalCount!=data->Objects.Count && data->Objects.Count==0 && static_cast<DrainAbility*>(raw)->Persistent==0.0f)
        result=Count_Selected_Behaviors_PU(owner,0,1);
    return result;
}
REIMPL_REPLACE(0x14071af40,leaf::DrainLifeAbilityClass_Remove_Target_PW);
bool EatAttackAbilityClass_Start_Attack_PW(void* raw,void* rawOwner,void* rawTarget) {
    auto* owner=static_cast<GameObjectClass*>(rawOwner); auto* target=static_cast<GameObjectClass*>(rawTarget);
    // EatAttackAbilityClass slot 5: 1406f7ec0, (ability,owner,target)->bool.
    if(!Slot<bool(*)(void*,void*,void*)>(raw,5)(raw,owner,target)) return false;
    void* locomotor=owner->Get_Interface(1);
    // LocomotorBehaviorClass slot 53: 14042cc60; Fleet override 14013b7d0.
    if(locomotor && Slot<bool(*)(void*)>(locomotor,53)(locomotor)) return false;
    auto* data=reinterpret_cast<AbilityData*>(owner->SpecialAbilityData);
    if(!data || data->Active || gameobject::Special_Ability_Accepts(owner)) return false;
    const auto kind=::gameobject::Get_Unknown2A0_Int_Or_Minus_One(owner);
    const auto state= ::gameobject::Object_Animation_State(owner);
    if(kind==5 && state!=2) return false;
    void* team=target->Get_Interface(0x16); bool memberSelected=false;
    if(team) {
        const auto count=collision::Interface_Member_Count(team);
        for(std::int32_t i=0;i<count;++i) {
            auto* member=static_cast<GameObjectClass*>(collision::Interface_Member_At(team,i));
            if(Slot<bool(*)(void*,void*,void*)>(raw,5)(raw,owner,member) && reimpl::original<bool(*)(void*,void*,void*)>(0x1406f8010)(raw,owner,member)) {
                if(count==1 && reimpl::original<bool(*)(void*)>(0x14039b090)(target))
                    ::leaf::Notify_Child_If_Flag_38_Entry(target,target->OwnerIndex);
                target=member; memberSelected=true; break;
            }
        }
    }
    if((static_cast<std::uint16_t>(target->Unknown330[12])&0xff)!=0xff) return false;
    if(!reimpl::original<bool(*)(void*,void*,void*)>(0x1406f8010)(raw,owner,target)) return false;
    if(static_cast<EatAbility*>(raw)->Probability==0.0f) return false;
    if(reimpl::original<float(*)()>(0x1405324d0)()>static_cast<EatAbility*>(raw)->Probability) return false;
    data->Pending=0; data->Active=1; data->Target=target; data->State=1;
    Apply_Named_Object_Effect(raw,owner,target,0,1);
    Count_Selected_Behaviors_PU(owner,1,1);
    if(memberSelected && team) reimpl::original<void(*)(void*,void*)>(0x1404058c0)(team,target);
    return true;
}
REIMPL_REPLACE(0x1406f7c70,leaf::EatAttackAbilityClass_Start_Attack_PW);
}

namespace {
// GarrisonDataPackClass bone index at +30.
struct GarrisonData { std::uint8_t Pad[0x30]; std::int32_t Bone; }; FIELD(GarrisonData,Bone,0x30);
// The matrix out-local spans rsp+30..60; no larger than the original 0x30 bytes.
struct Matrix { float Values[3][4]; }; static_assert(sizeof(Matrix)==0x30);
struct Bounds { float Center[3],Extent[3]; }; static_assert(sizeof(Bounds)==0x18);
// LocomotorDataPackClass animation-key vector pointer at +1f0.
struct LocomotorData { std::uint8_t Pad[0x1f0]; void* Keys; }; FIELD(LocomotorData,Keys,0x1f0);
}
namespace leaf {
bool Get_Garrison_Exit_Position_PW(void* raw,void* rawTarget,float* result,float* origin) {
    if(!rawTarget) return false;
    auto* self=static_cast<OwnerBehavior*>(raw); auto* target=static_cast<GameObjectClass*>(rawTarget);
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 69, Land 1403b8070 / Space 1404d77d0 / Galactic null.
    void* movement=Slot<void*(*)(void*)>(mode,69)(mode);
    if(!movement || !Can_Move_Object_PU(movement,target)) {
        // GarrisonBehavior slot 26: vehicle/hover 140635e80, structure 140636120.
        Slot<void(*)(void*,void*,float*)>(raw,26)(raw,target,result);
        return false;
    }
    auto* owner=self->Owner;
    std::memcpy(origin,&owner->PositionX,12);
    float angle=std::bit_cast<float>(static_cast<std::uint32_t>(owner->Unknown88>>32));
    auto* data=reinterpret_cast<GarrisonData*>(target->GarrisonData);
    if(data && data->Bone!=-1 && static_cast<ObjectType*>(owner->Type)->BoneCount>0) {
        const auto bone=static_cast<ObjectType*>(owner->Type)->Bones[data->Bone];
        void* model=game::Get_Hierarchy_Model(owner->Unknown2A0);
        Matrix matrix;
        if(alHModel_Copy_Matrix_NF(model,bone,&matrix)) {
            origin[0]=matrix.Values[0][3]; origin[2]=matrix.Values[2][3]; origin[1]=matrix.Values[1][3];
            Position euler; Direction_To_Euler_BV(&euler,&self->Owner->PositionX,origin); angle=euler.Z;
        }
    }
    owner=self->Owner;
    float distance=static_cast<ObjectType*>(owner->Type)->MoveDistance;
    if(0.0f>=distance) {
        auto* bounds=static_cast<Bounds*>(GameObject_Get_Bounds_PA(owner));
        distance=std::sqrt((bounds->Extent[0]*bounds->Extent[0]+bounds->Extent[1]*bounds->Extent[1])+bounds->Extent[2]*bounds->Extent[2]);
    }
    float radians=(0x1.921fb6p+1f)* (2.0f);
    radians=radians/360.0f; radians=radians*angle;
    const bool large=(std::bit_cast<std::uint32_t>(radians)&0x7f800000u)>0x1d000000u;
    const float sine=large ? foundation::Sine(radians) : radians;
    const float cosine=large ? foundation::Cosine(radians) : 1.0f;
    const float y=sine*distance+origin[1],z=distance*0.0f+origin[2],x=cosine*distance+origin[0];
    result[1]=y; result[2]=z; result[0]=x;
    return true;
}
REIMPL_REPLACE(0x140444830,leaf::Get_Garrison_Exit_Position_PW);
bool Raise_Predicted_Path_Height_PW(void* raw,std::int32_t frame,float* point,const void* angle,float step) {
    auto* self=static_cast<OwnerBehavior*>(raw); auto* object=self->Owner;
    auto* locomotor=reinterpret_cast<LocomotorData*>(object->LocomotorData);
    if(!locomotor) return false;
    float height=0.0f;
    if(locomotor->Keys) {
        void* key=static_cast<void*>(foundation::Last_Movement_Command(locomotor->Keys));
        Position out; Clamp_Position_To_Mode_PT(key,&out.X,object); height=out.Z; object=self->Owner;
    }
    height+=static_cast<ObjectType*>(object->Type)->HeightOffset;
    auto* mode=static_cast<Mode*>(*engine::modes::Manager_Field<void*,0x38>());
    // GameModeClass slot 71: Land 1403b8080 / Space 1403b8070 / Galactic null.
    void* history=Slot<void*(*)(void*)>(mode,71)(mode);
    if(!history) return false;
    const float floor=::tiny::Get_Float_Field<0x200>(mode->Terrain);
    Position current{point[0],point[1],point[2]}; float direction[2];
    reimpl::original<float*(*)(const void*,float*)>(0x14041c000)(angle,direction);
    bool follow=true;
    for(std::uint32_t i=0;i<60;++i) {
        Position predicted{};
        bool extrapolate=!follow;
        if(follow) {
            const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)+i);
            if(!reimpl::original<bool(*)(void*,std::uint32_t,std::int32_t,void*)>(0x140538830)(history,static_cast<std::uint32_t>(self->Owner->Unknown50),index,&predicted)) extrapolate=true;
            else if(predicted.X==current.X && predicted.Y==current.Y && predicted.Z==current.Z) follow=false;
            else { current=predicted; reimpl::original<bool(*)(void*,std::uint32_t,std::int32_t,float*)>(0x140538510)(history,static_cast<std::uint32_t>(self->Owner->Unknown50),index,direction); }
        }
        if(extrapolate) { current.Z=current.Z+0.0f; current.Y=current.Y+direction[1]*step; current.X=current.X+direction[0]*step; predicted=current; }
        // GameModeClass slot 63: Land 1403b8020 / Space 1404d7780,
        // both fill six floats and return the caller's 0x18-byte out buffer.
        Bounds buffer;
        auto* bounds=Slot<Bounds*(*)(void*,Bounds*)>(mode,63)(mode,&buffer);
        if(!(std::fabs(predicted.X-bounds->Center[0])>bounds->Extent[0]) && !(std::fabs(predicted.Y-bounds->Center[1])>bounds->Extent[1])) {
            object=self->Owner;
            float value=Terrain_Bilinear_Height_CE(mode->Terrain,predicted.X,predicted.Y)+static_cast<ObjectType*>(object->Type)->HeightOffset;
            if(!(value>floor)) value=floor;
            if(value>height) value=(value-height)*(1.0f-static_cast<float>(i)/60.0f)+height;
            if(!(height>value)) height=value;
        } else object=self->Owner;
    }
    height-=point[2];
    const float limit=::leaf::Scaled_Field_3A0_By_Mode(object->Type);
    float change=-limit;
    if(!(change>height)) change=limit<height ? limit : height;
    point[2]=change+point[2];
    const float terrain=Terrain_Bilinear_Height_CE(mode->Terrain,point[0],point[1]);
    float finalHeight=point[2]>terrain ? point[2] : terrain;
    finalHeight=finalHeight>floor ? finalHeight : floor;
    point[2]=finalHeight;
    return true;
}
REIMPL_REPLACE(0x1406404e0,leaf::Raise_Predicted_Path_Height_PW);
}

namespace {
// Targeting overlay owner, fields corroborated by 14003f220 / 140047e80.
struct ReticleRecord { void* Bone; void* Rectangle; std::uint64_t Value; std::uint8_t Flag; std::uint8_t Pad19[7]; };
FIELD(ReticleRecord,Bone,0); FIELD(ReticleRecord,Rectangle,8); FIELD(ReticleRecord,Value,0x10); FIELD(ReticleRecord,Flag,0x18); static_assert(sizeof(ReticleRecord)==0x20);
struct ReticleVector { void* VTable; ReticleRecord* Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(ReticleVector,VTable,0); FIELD(ReticleVector,Data,8); FIELD(ReticleVector,Count,0x10); FIELD(ReticleVector,Capacity,0x14);
struct Reticles { std::uint8_t Pad[0x868]; ReticleVector Vector; std::uint8_t Active; std::uint8_t Pad881[3]; std::int32_t ObjectId; };
FIELD(Reticles,Vector,0x868); FIELD(Reticles,Active,0x880); FIELD(Reticles,ObjectId,0x884);
struct BoneType { std::uint8_t Pad[0x4c]; std::uint8_t Visible,HideAtZero; }; FIELD(BoneType,Visible,0x4c); FIELD(BoneType,HideAtZero,0x4d);
struct Bone { std::uint8_t Pad[0x20]; BoneType* Type; float Value; std::uint8_t Pad2c[0x42]; std::uint8_t Disabled; };
FIELD(Bone,Type,0x20); FIELD(Bone,Value,0x28); FIELD(Bone,Disabled,0x6e);
struct BoneArray { std::uint8_t Pad[0x10]; std::int32_t Count; }; FIELD(BoneArray,Count,0x10);
struct RenderContext { std::uint8_t Pad[0x48]; void* List; }; FIELD(RenderContext,List,0x48);
struct RenderHolder { std::uint8_t Pad[0x20]; RenderContext* Context; }; FIELD(RenderHolder,Context,0x20);
// TextureRectClass secondary RefCountClass at +40 (RTTI 14084ed40).
struct Rectangle { std::uint8_t Pad[0x40]; void* References; }; FIELD(Rectangle,References,0x40);
void* Reference_Part(void* p) { return &static_cast<Rectangle*>(p)->References; }
}
namespace leaf {
void Build_Targeting_Reticles_PW(void* raw,void* rawObject) {
    auto* self=static_cast<Reticles*>(raw); auto* object=static_cast<GameObjectClass*>(rawObject);
    if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())==1) return;
    if(self->Active==1) { if(self->ObjectId==object->Unknown50) return; Clear_Targeting_Reticles_PA(self); }
    auto* bones=static_cast<BoneArray*>(object->HardPoints);
    if(!bones || bones->Count==0) return;
    if((static_cast<std::uint16_t>(object->Unknown330[13])>>8)!=0xff && Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),Current_Pointer_Field_4C(::players::Primary_Field<void>()),object,0)==1) return;
    if(leaf::Timeout_Check_Field_2BC_Entry(object) && Relate_Related_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(Current_Pointer_Field_4C(::players::Primary_Field<void>())),0)) return;
    Tidy_Targeting_Reticles_OU(&self->Vector); self->Active=0; self->ObjectId=0x3fffff;
    for(std::int32_t i=0;;++i) {
        bones=static_cast<BoneArray*>(object->HardPoints);
        if(i>=(bones ? bones->Count : 0)) break;
        auto* bone=static_cast<Bone*>(Vector_Element_Or_Null(object,i));
        if(bone->Type->Visible!=1) continue;
        if(bone->Type && bone->Type->HideAtZero==1 && 0.0f>=bone->Value) continue;
        float position[2]; Project_Bone_Marker_CQ(bone,position);
        const bool selected=reimpl::original<bool(*)(void*,std::int32_t)>(0x1402824d0)(Current_Pointer(::players::Primary_Field<void>()),object->OwnerIndex);
        if(selected && bone->Disabled==1) continue;
        const float width=*engine::config::Game_Constants_Offset<float>(selected ? 0x6f8 : 0x6fc);
        const float height=(width*4.0f)/3.0f;
        void* texture=Select_Status_Image_LH(self,object,bone,nullptr,nullptr);
        if(!texture) continue;
        void* block=reimpl::call<void*>(0x140769c58,std::size_t{0x90});
        void* rectangle=block ? Construct_Texture_Rect_OW(block,position[0]-width/2.0f,position[1]-height/2.0f,width,height,texture) : nullptr;
        if(rectangle) Add(Reference_Part(rectangle));
        const float* color;
        if(bone->Disabled==1) color=engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Health_Disabled);
        else {
            const float ratio=Clamp_Field_28_By_Value(bone);
            // COMISS branches take the low-color branch for unordered values too.
            color=engine::graphics::Health_Color_For_Factor(ratio);
        }
        float copy[4]; Copy_Float4(copy,color);
        // TextureRectClass slot 5 Set_Color (14026f7d0), slot 12 layer (1401d1680).
        Slot<void(*)(void*,const float*)>(rectangle,5)(rectangle,copy);
        Slot<void(*)(void*,std::int32_t)>(rectangle,12)(rectangle,2);
        auto* holder=static_cast<RenderHolder*>(object->Mode);
        reimpl::original<void(*)(void*,void*)>(0x14025c080)(holder->Context->List,rectangle);
        void* reference=Reference_Part(rectangle); Add(reference);
        const auto capacity=static_cast<std::int32_t>(self->Vector.Capacity<<1)>>1;
        if(self->Vector.Count>=capacity) Resize_Targeting_Overlays_PR(&self->Vector,capacity+(capacity/10<10 ? 10 : capacity/10),0,1);
        const auto index=self->Vector.Count++; auto& record=self->Vector.Data[index]; record.Bone=bone;
        if(record.Rectangle!=rectangle) { if(record.Rectangle) Release(Reference_Part(record.Rectangle)); record.Rectangle=rectangle; Add(reference); }
        record.Value=0; record.Flag=0; Release(reference);
         Release(reference);
    }
    if(self->Vector.Count>0) { self->Active=1; self->ObjectId=object->Unknown50; }
}
REIMPL_REPLACE(0x14003ed90,leaf::Build_Targeting_Reticles_PW);
}

namespace {
// InstantiatedGoalClass (RTTI 1408b6cd8) RefCountClass slots 0/1:
// 1401f92b0 / 1401f92c0. Caller 140721b60 supplies comparator 1407220c0,
// which consumes both owning temporaries; no release belongs after Compare.
using GoalCompare = bool(*)(void**,void**);
bool Compare_Goals(void** a,void** b,GoalCompare compare) {
    void* second=*b; if(second) Add(second);
    void* first=*a; if(first) Add(first);
    return compare(&first,&second);
}
void Swap_Goals(void** first,void** second) {
    void* saved=*first;
    void* current=nullptr;
    if(saved) { Add(saved); current=*first; }
    void* next=*second;
    if(current!=next) {
        if(current) { Release(current); next=*second; }
        *first=next; if(next) Add(next);
    }
    current=*second;
    if(current!=saved) {
        if(current) Release(current);
        *second=saved;
        if(saved) { Add(saved); Release(saved); }
    } else if(saved) Release(saved);
}
}
namespace leaf {
void*** Partition_Instantiated_Goals_PW(void*** out,void** first,void** last,bool(*compare)(void**,void**)) {
    void** middle=first+(last-first)/2;
    void** low=first; void** high=last-1;
    if(high-first>40) {
        const auto step=(high-first+1)/8;
        reimpl::original<void(*)(void**,void**,void**,GoalCompare)>(0x140720560)(first,first+step,first+2*step,compare);
        reimpl::original<void(*)(void**,void**,void**,GoalCompare)>(0x140720560)(middle-step,middle,middle+step,compare);
        reimpl::original<void(*)(void**,void**,void**,GoalCompare)>(0x140720560)(high-2*step,high-step,high,compare);
        low=first+step; high-=step;
    }
    reimpl::original<void(*)(void**,void**,void**,GoalCompare)>(0x140720560)(low,middle,high,compare);
    void** equalEnd=middle+1;
    while(first<middle) {
        void** previous=middle-1;
        if(Compare_Goals(previous,middle,compare) || Compare_Goals(middle,previous,compare)) break;
        middle=previous;
    }
    while(equalEnd<last) {
        if(Compare_Goals(equalEnd,middle,compare) || Compare_Goals(middle,equalEnd,compare)) break;
        ++equalEnd;
    }
    void** scanHigh=equalEnd; void** scanLow=middle;
    for(;;) {
        for(;scanHigh<last;++scanHigh) {
            if(Compare_Goals(middle,scanHigh,compare)) continue;
            if(Compare_Goals(scanHigh,middle,compare)) break;
            if(equalEnd!=scanHigh) Swap_Goals(equalEnd,scanHigh);
            ++equalEnd;
        }
        for(;first<scanLow;--scanLow) {
            void** previous=scanLow-1;
            if(Compare_Goals(previous,middle,compare)) continue;
            if(Compare_Goals(middle,previous,compare)) break;
            --middle;
            if(middle!=previous) Swap_Goals(middle,previous);
        }
        if(scanLow==first) {
            if(scanHigh==last) { out[0]=middle; out[1]=equalEnd; return out; }
            if(equalEnd!=scanHigh) Swap_Goals(middle,equalEnd);
            Swap_Goals(middle,scanHigh); ++scanHigh; ++equalEnd; ++middle;
        } else {
            --scanLow;
            if(scanHigh==last) {
                --middle; if(scanLow!=middle) Swap_Goals(scanLow,middle);
                --equalEnd; Swap_Goals(middle,equalEnd);
            } else { Swap_Goals(scanHigh,scanLow); ++scanHigh; }
        }
    }
}
REIMPL_REPLACE(0x140720650,leaf::Partition_Instantiated_Goals_PW);
}
