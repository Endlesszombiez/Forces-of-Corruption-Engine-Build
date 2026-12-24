#include "game/collision/collision_common.hpp"
#include "game/production/construction_record.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/difficulty_manager.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/type_directory_lifetime.hpp"
#include "game/leaf/leaf_adb/leaf_api_adb.hpp"
#include <cstdlib>
#include "game/signals/runtime.hpp"
#include "game/ui/frame_control.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/terrain_renderer_updates.hpp"
#include "game/render/window_state.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Indirect-call recovery group ma. Descriptive method names where original names are unknown.
#include "core/hook.hpp"
#include "game/leaf/leaf_ma/leaf_api_ma.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_fy/leaf_api_fy.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_gg/leaf_api_gg.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/foundation/root_class.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

float Wrap_Degrees_180(float);
float* Float4_Set(float*, float, float, float, float);
float* Float4_From_Bytes(float*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
namespace leaf { void Get_Transform_Translation_Entry(void* owner, float* out); }  // 0x140261a40
namespace {
#define MA_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// These already registered routines have no usable public entry (some use
// anonymous layout types). Resolve their patched entry with the exact ABI;
// no owner files may be edited in this assignment. See REPORT exports section.
template<std::uintptr_t VA, class R, class... A> R Recovered_Entry(A... a) {
    return reimpl::original<R (*)(A...)>(VA)(a...);
}
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
// Render list owner: records contain an associated object +118 with id/flag +410/+414.
struct RenderRecordState { std::uint8_t Pad[0x410]; std::int32_t Id; std::uint8_t Enabled; };
MA_FIELD(RenderRecordState,Id,0x410); MA_FIELD(RenderRecordState,Enabled,0x414);
struct RenderRecord { std::uint8_t Pad[0x118]; RenderRecordState* State; };
MA_FIELD(RenderRecord,State,0x118);
struct RenderOwner { std::uint8_t Pad[0xd0]; RenderRecord **First,**Last; };
MA_FIELD(RenderOwner,First,0xd0); MA_FIELD(RenderOwner,Last,0xd8);
// Window swap-chain map, created by 140176bd0 via IDirect3DDevice9::CreateAdditionalSwapChain.
struct WindowNode { WindowNode *Left,*Parent,*Right; std::uint8_t Color,Nil,Pad1a[6]; std::uintptr_t Window; std::uint8_t Pad28[0x30]; IDirect3DSwapChain9* Chain; };
MA_FIELD(WindowNode,Left,0); MA_FIELD(WindowNode,Parent,8); MA_FIELD(WindowNode,Right,0x10); MA_FIELD(WindowNode,Nil,0x19); MA_FIELD(WindowNode,Window,0x20); MA_FIELD(WindowNode,Chain,0x58);
// alD3dTerrainRender, RTTI 14081b610; grid counts from slot 5/6.
struct Terrain { void* Vtable; void* Map; std::int32_t Width,Height; };
MA_FIELD(Terrain,Vtable,0); MA_FIELD(Terrain,Width,0x10); MA_FIELD(Terrain,Height,0x14);
// Direct3D9 adapter capability request, 1401a9450.
struct Adapter { IDirect3D9* D3D; };
MA_FIELD(Adapter,D3D,0);
struct SampleRequest { UINT AdapterIndex; D3DDEVTYPE DeviceType; std::uint32_t Pad08; D3DFORMAT Format; std::uint8_t Windowed,Pad11[0xf]; void* Samples; void* Qualities; };
MA_FIELD(SampleRequest,AdapterIndex,0); MA_FIELD(SampleRequest,DeviceType,4); MA_FIELD(SampleRequest,Format,0xc); MA_FIELD(SampleRequest,Windowed,0x10); MA_FIELD(SampleRequest,Samples,0x20); MA_FIELD(SampleRequest,Qualities,0x28);
// TextureRectClass objects are constructed by 140260490, stride 0x90 (editbox/frame vectors).
struct TextureRect { void* Vtable; std::uint8_t Rest[0x88]; };
MA_FIELD(TextureRect,Vtable,0); static_assert(sizeof(TextureRect)==0x90);
struct Editbox { std::uint8_t Pad00[0x78]; std::uint8_t Visible,Pad79[0xe7]; TextureRect *First,*Last; };
MA_FIELD(Editbox,Visible,0x78); MA_FIELD(Editbox,First,0x160); MA_FIELD(Editbox,Last,0x168);
struct Frame { std::uint8_t Pad00[0x78]; std::uint8_t Visible,Pad79[0x1f]; TextureRect *First,*Last; };
MA_FIELD(Frame,Visible,0x78); MA_FIELD(Frame,First,0x98); MA_FIELD(Frame,Last,0xa0);
// Miles stream list, matching neighboring pause/resume routines.
struct Stream { std::int32_t Id; std::uint8_t Pad04[4]; void* Handle; std::uint8_t Pad10[0x18]; std::uint8_t Paused,Disabled; };
MA_FIELD(Stream,Id,0); MA_FIELD(Stream,Handle,8); MA_FIELD(Stream,Paused,0x28); MA_FIELD(Stream,Disabled,0x29);
struct StreamNode { StreamNode *Next,*Prev; Stream* Value; };
MA_FIELD(StreamNode,Next,0); MA_FIELD(StreamNode,Value,0x10);
struct StreamOwner { std::uint8_t Pad00[0x18]; StreamNode* Head; std::uint64_t Count; };
MA_FIELD(StreamOwner,Head,0x18); MA_FIELD(StreamOwner,Count,0x20);
// ButtonComponentClass, RTTI 140863b60, slot 16 writes these flags/state.
struct ButtonStyle { std::uint8_t Pad[0x3e6]; std::uint8_t Flags; };
MA_FIELD(ButtonStyle,Flags,0x3e6);
struct Button { void* Vtable; std::uint8_t Pad08[0x78]; ButtonStyle* Style; std::uint8_t Pad88[0x38]; std::uint8_t Flags,Padc1[0x1c3]; std::uint8_t Options,Pad285[0x36b]; std::int32_t State; };
MA_FIELD(Button,Vtable,0); MA_FIELD(Button,Style,0x80); MA_FIELD(Button,Flags,0xc0); MA_FIELD(Button,Options,0x284); MA_FIELD(Button,State,0x5f0);
// SignalDataClass type descriptor: slot 0 returns a descriptor, base at +8.
struct SignalType { void* Name; SignalType* Base; };
MA_FIELD(SignalType,Base,8);
struct ChangedObject { std::uint8_t Pad[0x181]; std::uint8_t Dirty; };
MA_FIELD(ChangedObject,Dirty,0x181);
struct PlanetSignal { void* Vtable; std::uint8_t Pad08[0x10]; ChangedObject *First,*Second; };
MA_FIELD(PlanetSignal,Vtable,0); MA_FIELD(PlanetSignal,First,0x18); MA_FIELD(PlanetSignal,Second,0x20);
struct PlanetBehavior { std::uint8_t BeforeListener[0x18]; std::uint8_t Listener[0x10]; };
MA_FIELD(PlanetBehavior,Listener,0x18);
struct SignalObject { std::uint8_t BeforeGenerator[0x38]; std::uint8_t Generator[0x10]; };
MA_FIELD(SignalObject,Generator,0x38);
// DifficultyAdjustmentManagerClass hash nodes and string at +48.
struct DifficultyNode { DifficultyNode *Next,*Prev; std::uint8_t Pad10[0x20]; void* Object; };
MA_FIELD(DifficultyNode,Next,0); MA_FIELD(DifficultyNode,Object,0x30);
struct Difficulty { void* Vtable; std::uint64_t HashState; DifficultyNode* Head; std::uint8_t Pad18[0x30]; game_stl::String Name; std::uint64_t Cache; };
MA_FIELD(Difficulty,Vtable,0); MA_FIELD(Difficulty,HashState,8); MA_FIELD(Difficulty,Head,0x10); MA_FIELD(Difficulty,Name,0x48); MA_FIELD(Difficulty,Cache,0x68);
struct CameraMode { void* Vtable; std::uint8_t Pad08[0x88]; void* Camera; };
MA_FIELD(CameraMode,Vtable,0); MA_FIELD(CameraMode,Camera,0x90);
// GameObjectWrapper listener subobject at +28, wrapped GameObject +60.
struct Wrapper { std::uint8_t Pad00[0x28]; std::uint8_t Listener[0x38]; IRootClass* Object; };
MA_FIELD(Wrapper,Listener,0x28); MA_FIELD(Wrapper,Object,0x60);
struct Type { std::uint8_t Pad00[0xc48]; std::int32_t EntryCount; };
MA_FIELD(Type,EntryCount,0xc48);
struct Object { std::uint8_t Pad00[0x5c]; float Health; std::uint8_t Pad60[0x18]; float Position[3],Angles[3]; std::uint8_t Pad90[0x208]; Type* ObjectType; };
MA_FIELD(Object,Health,0x5c); MA_FIELD(Object,Position,0x78); MA_FIELD(Object,Angles,0x84); MA_FIELD(Object,ObjectType,0x298);
struct Locomotor { void* Vtable; std::uint8_t Pad08[0x20]; Object* Owner; };
MA_FIELD(Locomotor,Vtable,0); MA_FIELD(Locomotor,Owner,0x28);
struct PlanetEvaluator { std::uint8_t Pad00[0x98]; IRootClass* Planet; };
MA_FIELD(PlanetEvaluator,Planet,0x98);
struct AbsorbType { std::uint8_t Pad00[0x474]; float HealthFactor; std::uint8_t Pad478[0x1b70]; std::uint32_t Kind; };
MA_FIELD(AbsorbType,HealthFactor,0x474); MA_FIELD(AbsorbType,Kind,0x1fe8);
struct Absorb { void* Vtable; std::uint8_t Pad08[0x168]; void** Objects; float Chance,Scale,Add; };
MA_FIELD(Absorb,Vtable,0); MA_FIELD(Absorb,Objects,0x170); MA_FIELD(Absorb,Chance,0x178); MA_FIELD(Absorb,Scale,0x17c); MA_FIELD(Absorb,Add,0x180);
struct Player { std::uint8_t Pad00[0x50]; std::int32_t Id; };
MA_FIELD(Player,Id,0x50);
struct MarshalSource { std::uint8_t Pad00[0x58]; game::AITargetLocationClass* Target; };
MA_FIELD(MarshalSource,Target,0x58);
struct MarshalContext { std::uint8_t Pad00[0x20]; MarshalSource* Source; std::uint8_t Pad28[0xa8]; void** Types; std::uint8_t Padd8[0xc4]; std::int32_t Key; };
MA_FIELD(MarshalContext,Source,0x20); MA_FIELD(MarshalContext,Types,0xd0); MA_FIELD(MarshalContext,Key,0x19c);
} // namespace

namespace leaf {
std::int32_t Initialize_Type_Registry_MA() {
    foundation::Initialize_Type_Directory();
    return 0;
}
REIMPL_REPLACE(0x140018290,leaf::Initialize_Type_Registry_MA);
void Set_Render_Record_Enabled_MA(void* self,std::int32_t id,std::uint8_t enabled) {
    using Thread=DWORD (WINAPI*)();
    if((*reimpl::at<Thread>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    auto* s=static_cast<RenderOwner*>(self); auto** first=s->First;
    auto count=static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(s->Last)-reinterpret_cast<std::intptr_t>(first))>>3);
    for(std::uint32_t i=0;std::uint64_t(i)<count;++i) { auto* state=first[i]->State; if(state->Id==id) {state->Enabled=enabled; return;} }
}
REIMPL_REPLACE(0x140172f60,leaf::Set_Render_Record_Enabled_MA);

void alD3dTerrainRender_Update_All_MA(void* self,std::uint8_t a,std::uint8_t b,std::uint8_t c) {
    engine::graphics::Update_All_Terrain_Renderer_Patches(self,a,b,c);
}
REIMPL_REPLACE(0x14018fad0,leaf::alD3dTerrainRender_Update_All_MA);
void Enumerate_Multisample_Modes_MA(void* self,void* request) {
    auto* s=static_cast<Adapter*>(self); auto* r=static_cast<SampleRequest*>(request);
    for(std::uint32_t sample=0;sample!=17;++sample) {
        DWORD quality;
        if(SUCCEEDED(s->D3D->CheckDeviceMultiSampleType(r->AdapterIndex,r->DeviceType,r->Format,r->Windowed,static_cast<D3DMULTISAMPLE_TYPE>(sample),&quality))) {
            Append_Raw_Array_Element_BY(r->Samples,reinterpret_cast<std::uintptr_t>(&sample));
            Append_Raw_Array_Element_BY(r->Qualities,reinterpret_cast<std::uintptr_t>(&quality));
        }
    }
}
REIMPL_REPLACE(0x1401a9450,leaf::Enumerate_Multisample_Modes_MA);
void GUIGadgetEditboxClass_Hide_MA(void* self) {
    auto* s=static_cast<Editbox*>(self);
    if(s->Last-s->First) {std::uint32_t i=0;do {
        auto* rect=s->First+i;
        // TextureRectClass slot 5, 14026f7d0 (also inherited by FillRectClass).
        Slot<std::uintptr_t (*)(void*,const void*)>(rect,5)(rect,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Gadget_Shade));
        ++i;
    }while(std::uint64_t(i)<static_cast<std::uint64_t>(s->Last-s->First));}
    s->Visible=0;
}
REIMPL_REPLACE(0x1401e5180,leaf::GUIGadgetEditboxClass_Hide_MA);
void GUIGadgetFrameClass_Set_Visible_MA(void* self,std::uint8_t visible) {
    engine::ui::Set_Frame_Control_Visible(self,visible);
}
REIMPL_REPLACE(0x1401f91d0,leaf::GUIGadgetFrameClass_Set_Visible_MA);


void ButtonComponentClass_Set_Disabled_MA(void* self,std::uint8_t disabled) {
    auto* s=static_cast<Button*>(self);
    if(disabled==1){s->Flags|=4;s->State=4;}else{if(s->State==4)s->State=1;s->Flags&=0xfb;}
    if((s->Options&8)||!s->Style||!(s->Style->Flags&1))return;
    const auto level=disabled==1?128:255;float color[4];Float4_From_Bytes(color,level,level,level,255);
    // ButtonComponentClass slot 2, 140351750, consumes a float[4].
    Slot<void (*)(void*,const float*)>(self,2)(self,color);
    tiny::Do_Nothing();
}
REIMPL_REPLACE(0x14034b7e0,leaf::ButtonComponentClass_Set_Disabled_MA);
std::uintptr_t PlanetaryBehaviorClass_Receive_Signal_MA(void* self,void* generator,std::int32_t signal,void* data) {
    if(signal==0x10) {
        auto* base=reinterpret_cast<PlanetBehavior*>(reinterpret_cast<std::uintptr_t>(self)-offsetof(PlanetBehavior,Listener));
        auto* object=generator?reinterpret_cast<SignalObject*>(reinterpret_cast<std::uintptr_t>(generator)-offsetof(SignalObject,Generator)):nullptr;
        return Recovered_Entry<0x1403fd9e0,std::uintptr_t>(base,object);
    }
    if(signal==0x28) return Recovered_Entry<0x1404c30c0,std::uintptr_t>(self,generator,signal,data);
    // 1403fcd69 copies the generator into rax for the fall-through ret.
    if(signal!=0xe||!data)return reinterpret_cast<std::uintptr_t>(generator);
    // SignalDataClass slot 0 returns its custom RTTI descriptor; checked
    // 1402acf90, 1402acfa0 and 140397520 (no additional parameters).
    const void* type=Slot<const void* (*)(void*)>(data,0)(data);
    if(!type)return 0;
    while(type!=engine::production::Ownership_Change_Type()){std::memcpy(&type,static_cast<const std::uint8_t*>(type)+8,sizeof type);if(!type)return 0;}
    auto* s=static_cast<PlanetSignal*>(data);
    if(s->First)s->First->Dirty=1;if(s->Second)s->Second->Dirty=1;
    return reinterpret_cast<std::uintptr_t>(s->Second);
}
REIMPL_REPLACE(0x1403fcd60,leaf::PlanetaryBehaviorClass_Receive_Signal_MA);
void* DifficultyAdjustmentManagerClass_Delete_MA(void* self,std::uint32_t flags) { return engine::ai::Delete_Difficulty_Registry(self,flags); }
REIMPL_REPLACE(0x140484ce0,leaf::DifficultyAdjustmentManagerClass_Delete_MA);
void GalacticModeClass_Get_Camera_Vectors_MA(void* self,float* point,float* origin,float* direction) {
    auto* s=static_cast<CameraMode*>(self);auto* camera=s->Camera;
    if(!camera){point[0]=point[1]=point[2]=0;origin[0]=origin[1]=0;origin[2]=1;direction[0]=0;direction[1]=1;direction[2]=0;return;}
    if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())==1) {
        float local[3];leaf::Get_Transform_Translation_Entry(camera,local);point[0]=local[0];point[2]=local[2];point[1]=local[1];
    } else {
        // GalacticModeClass slot 42, 1404b2020; land/space 1403b7ff0/1404d7750 also return xmm0 float.
        float depth=Slot<float (*)(void*)>(self,42)(self);
        Recovered_Entry<0x140261710,void>(camera,depth,point);
    }
    leaf::Get_Camera_Origin_And_Direction_Entry(camera,origin,direction);
}
REIMPL_REPLACE(0x1404b1600,leaf::GalacticModeClass_Get_Camera_Vectors_MA);
void GameObjectWrapper_Receive_Destroy_MA(void* self,void*,std::int32_t signal) {
    if(signal!=0x10)return;
    auto* s=reinterpret_cast<Wrapper*>(reinterpret_cast<std::uintptr_t>(self)-offsetof(Wrapper,Listener));
    void* listener=reinterpret_cast<std::uintptr_t>(s)?self:nullptr;
    for(auto event:{0x10,0xa,0xb}) {
        auto* object=s->Object;void* generator=object?static_cast<void*>(&static_cast<SignalObject*>(static_cast<void*>(object))->Generator):nullptr;
        void* manager=engine::signals::Get_Dispatcher();
        Find_Dword_Key_Or_Return_Self_JZ(manager,generator,listener,event);
    }
    engine::lua::Remove_Game_Object_Wrapper_Token(s);
    if(s->Object){s->Object->Release();s->Object=nullptr;} // GameObjectClass/IRootClass slot 1.
}
REIMPL_REPLACE(0x14057f1b0,leaf::GameObjectWrapper_Receive_Destroy_MA);
// Shared translation of the two angle-step routines; each owner reload is retained.
std::uintptr_t Turn_Locomotor_MA(void* self,const float* desired,bool infantry) {
    auto* s=static_cast<Locomotor*>(self);float limit=Scaled_Field_38C_By_Mode(s->Owner->ObjectType);
    if(infantry&&Recovered_Entry<0x14039a5b0,bool>(s->Owner))limit*=*engine::config::Game_Constants_Field<float,0x150c>();
    float current[3];std::memcpy(current,s->Owner->Angles,sizeof current);float delta[3];
    Subtract_Euler_Once_CE(desired,delta,current);float angle=Wrap_Degrees_180(delta[2]);float step=0;
    if(angle!=0) {if(angle>0)step=limit<angle?limit:angle;else {const float negative=-limit;step=negative>angle?negative:angle;}}
    float offset[3]={0,0,step},result[3];Angle_Vec3_Add_Entry(s->Owner->Angles,result,offset);Set_Object_Position_Pair(s->Owner,result);
    // WalkLocomotorBehaviorClass / LandTeamInfantryLocomotorBehaviorClass slot 95,
    // shared 14042d6a0 (self, position); it finishes in 1403a8f90, residual rax.
    return Slot<std::uintptr_t (*)(void*,const float*)>(self,95)(self,s->Owner->Position);
}
std::uintptr_t WalkLocomotorBehaviorClass_Turn_MA(void* self,const float* desired){return Turn_Locomotor_MA(self,desired,false);}
REIMPL_REPLACE(0x140620710,leaf::WalkLocomotorBehaviorClass_Turn_MA);
std::uintptr_t LandTeamInfantryLocomotorBehaviorClass_Turn_MA(void* self,const float* desired){return Turn_Locomotor_MA(self,desired,true);}
REIMPL_REPLACE(0x14062d400,leaf::LandTeamInfantryLocomotorBehaviorClass_Turn_MA);
void* TeamTargetingBehaviorClass_Find_Type_Entry_MA(void* self,std::int32_t index) {
    auto* s=static_cast<Locomotor*>(self);auto* object=reinterpret_cast<IRootClass*>(s->Owner);if(!object)return nullptr;
    void* team=object->Get_Interface(0x16);if(!team)return nullptr; // GameObjectClass slot 2.
    const auto count=collision::Interface_Member_Count(team);
    for(std::int32_t i=0;i<count;++i) {auto* member=static_cast<Object*>(collision::Interface_Member_At(team,i));if(member&&index<member->ObjectType->EntryCount)return Entry_Value_At_Or_Null(member->ObjectType,index);}
    return nullptr;
}
REIMPL_REPLACE(0x14062ecc0,leaf::TeamTargetingBehaviorClass_Find_Type_Entry_MA);
bool Evaluate_Planet_Table_Ratio_MA(void* self,void*,double* result) {
    auto* s=static_cast<PlanetEvaluator*>(self);void* behavior=s->Planet->Get_Interface(3);if(!behavior)return false;
    const auto total=Recovered_Entry<0x1403f95f0,std::int32_t>(behavior,s->Planet);
    *result=total?static_cast<double>(Count_Table_Items_Matching_Owner(behavior,s->Planet))/static_cast<double>(total):0.0;return true;
}
REIMPL_REPLACE(0x14065ae20,leaf::Evaluate_Planet_Table_Ratio_MA);
bool AbsorbBlasterAbilityClass_Apply_MA(void* self,void* recipient,void* source) {
    auto* s=static_cast<Absorb*>(self);auto* target=static_cast<Object*>(recipient);auto* projectile=static_cast<Object*>(source);
    // AbsorbBlasterAbilityClass slot 5, 1406ee950 reads both object arguments.
    if(!Slot<bool (*)(void*,void*,void*)>(self,5)(self,recipient,source)||!s->Objects||!*s->Objects)return false;
    if(!Recovered_Entry<0x14048e290,bool>(self,*s->Objects))return false;
    auto* type=reinterpret_cast<AbsorbType*>(projectile->ObjectType);
    if(((type->Kind-1u)&0xfffffffdu)==0)return false;
    if(!(s->Chance>Recovered_Entry<0x1405324d0,float>()))return false;
    const float before=target->Health;
    const float scaled=type->HealthFactor*s->Scale;
    Set_Object_Health_Clamped(target,(before+scaled)+s->Add);
    if(target->Health>before)Apply_Effect_To_Two_Objects_CG(self,recipient,source);
    return true;
}
REIMPL_REPLACE(0x1406ee840,leaf::AbsorbBlasterAbilityClass_Apply_MA);
void IncomeStreamAbilityClass_Refresh_Player_MA(void* self,void* player) {
    if(!player)return;auto* mode=game::Active_Game_Mode();if(!mode)return;
    // GameModeClass slot 40 is shared by galactic/land/space: 140047940 -> pointer +298.
    void* table=Slot<void* (*)(void*)>(mode,40)(mode);if(!table)return;
    game_stl::Vector<void*> entries;
    Collect_List_Entries_By_ID_CS(table,&entries,static_cast<Player*>(player)->Id);
    auto** end=entries.Last;
    for(auto** p=entries.First;p!=end;++p)if(*p){
        Recovered_Entry<0x1406950e0,void>(*p);Reset_Dword_Vectors_From_Table_JN(*p);
        Record_Related_Playable_Players_CP(self,player,*p);end=entries.Last;
    }
    if(entries.First)game_stl::Deallocate_Bytes(entries.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(entries.End)-reinterpret_cast<std::uintptr_t>(entries.First))&~std::uint64_t{7});
}
REIMPL_REPLACE(0x140703ae0,leaf::IncomeStreamAbilityClass_Refresh_Player_MA);
float TerrainTypeInstantiationMarshallerClass_Evaluate_MA(void*,std::int32_t index,void* context) {
    auto* s=static_cast<MarshalContext*>(context);void* type=s->Types[index];
    if(s->Source&&s->Source->Target) {
        // AITargetLocationClass slot 6: planet/unit 1406021a0, region 14017d070.
        auto* object=static_cast<Object*>(static_cast<void*>(s->Source->Target->Get_Target_Object()));
        if(object&&Flags_Mask_Test_Or_Call_810(object->ObjectType,type)==1)return (0x1.bc16d6p+59f);
    }
    if(s->Key==-1)return 0;
    return static_cast<float>(Nested_Type_Weight_KT(type,s->Key));
}
REIMPL_REPLACE(0x140727c40,leaf::TerrainTypeInstantiationMarshallerClass_Evaluate_MA);
} // namespace leaf

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65ae20(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Planet_Table_Ratio_MA(self,context,const_cast<double*>(output)))!=0;}
}
