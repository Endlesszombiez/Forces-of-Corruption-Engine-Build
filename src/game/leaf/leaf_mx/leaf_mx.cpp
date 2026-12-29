#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/movement_status.hpp"
#include "game/ability/black_market_runtime.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/input/keyboard_state.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/lua/script/production_command.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/render/particle_owner_dispatch.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/render/teletype_text.hpp"
#include "game/render/device_state.hpp"
// Indirect-call recovery group mx. Layout evidence is the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_a/float4_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_mx/leaf_api_mx.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_dd/leaf_api_dd.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
#include <d3d9.h>
#include "game/render/frame_tape.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
template<class F> F Slot(void* object, std::size_t index) { return (*static_cast<F* const*>(object))[index]; }
using Ref = std::uint32_t (*)(void*);
using Delete = void* (*)(void*, std::uint32_t);
using ColorCall = std::uintptr_t (*)(void*, const float*);
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
// RefCountClass slots 0/1: 1401f92b0/1401f92c0, self only, uint32 result.
void Release(void* object) { if(object) Slot<Ref>(object,1)(object); }
void AddRef(void* object) { Slot<Ref>(object,0)(object); }
// alParticleGroup: constructor 140170e10 writes its primary table 140819b60.
struct ParticleGroup { void* VTable; std::uint8_t Pad08[0x1e8]; void* Emitter; };
FIELD(ParticleGroup,VTable,0); FIELD(ParticleGroup,Emitter,0x1f0);
// alEmitter: base copy constructor 14013f660; primary/membership/cull subobjects.
struct Emitter {
    void* VTable; std::uint8_t Pad08[8]; MultiLinkedListMember Membership;
    void* CullVTable; std::uint8_t Pad28[9]; std::uint8_t Flags;
    std::uint8_t Pad32[0x92]; std::uint32_t State; void* RenderGroup;
    ParticleGroup* Particles; char Name[0xfe]; char Resource[0x106];
    std::uint32_t Mode; std::uint32_t Value0; std::uint32_t Value1; std::uint32_t Value2;
    std::uint8_t Enabled; std::uint8_t Active; std::uint8_t Pad2ee[2]; std::uint32_t Value3;
};
FIELD(Emitter,VTable,0); FIELD(Emitter,Membership,0x10); FIELD(Emitter,CullVTable,0x20);
FIELD(Emitter,Flags,0x31); FIELD(Emitter,State,0xc4); FIELD(Emitter,RenderGroup,0xc8);
FIELD(Emitter,Particles,0xd0); FIELD(Emitter,Name,0xd8); FIELD(Emitter,Resource,0x1d6);
FIELD(Emitter,Mode,0x2dc); FIELD(Emitter,Value0,0x2e0); FIELD(Emitter,Value1,0x2e4);
FIELD(Emitter,Value2,0x2e8); FIELD(Emitter,Enabled,0x2ec); FIELD(Emitter,Active,0x2ed); FIELD(Emitter,Value3,0x2f0);
// alD3dTransitionEffectLinearWipe: ctor 1401b1b10, textures/effect held by references.
struct Wipe { void* VTable; std::uint8_t Pad08[8]; MultiLinkedListMember Membership;
    std::uint8_t Pad20[0x10]; void* PreviousTexture; void* CurrentTexture; void* Effect; };
FIELD(Wipe,VTable,0); FIELD(Wipe,Membership,0x10); FIELD(Wipe,PreviousTexture,0x30);
FIELD(Wipe,CurrentTexture,0x38); FIELD(Wipe,Effect,0x40);
// TextureRectClass is 0x90 bytes (140260490). DrawTextClass at pushbutton+330.
struct Texture { void* VTable; std::uint8_t Rest[0x88]; };
static_assert(sizeof(Texture)==0x90);
struct Button { std::uint8_t Pad00[0x78]; std::uint8_t Pressed; std::uint8_t Enabled;
    std::uint8_t Pad7a[0x26]; Texture Normal; Texture Selected; Texture Disabled;
    std::uint8_t Pad250[0xe0]; std::uint8_t Text[0xc8]; float Foreground[4]; float Background[4]; };
FIELD(Button,Pressed,0x78); FIELD(Button,Enabled,0x79); FIELD(Button,Normal,0xa0);
FIELD(Button,Selected,0x130); FIELD(Button,Disabled,0x1c0); FIELD(Button,Text,0x330);
FIELD(Button,Foreground,0x3f8); FIELD(Button,Background,0x408);
// TeletypeTextClass: color fields and DrawTextClass/TextureRectClass receivers.
#pragma pack(push, 4)
struct Teletype { std::uint8_t Pad00[0xbc]; float Alpha; void* Text;
    std::uint8_t Padc8[8]; std::uint8_t TeletypeMode; std::uint8_t Padd1[0x1b];
    float Color[4]; std::uint8_t Padfc[0x24]; Texture Rectangle; };
#pragma pack(pop)
FIELD(Teletype,Alpha,0xbc); FIELD(Teletype,Text,0xc0); FIELD(Teletype,TeletypeMode,0xd0);
FIELD(Teletype,Color,0xec); FIELD(Teletype,Rectangle,0x120);
struct ScriptWrapper { std::uint8_t Pad[0x38]; void* Script; };
FIELD(ScriptWrapper,Script,0x38);
struct PlayerWrapper { std::uint8_t Pad[0x28]; void* Player; };
FIELD(PlayerWrapper,Player,0x28);
struct PointerValue { std::uint8_t Pad[0x10]; void* Value; };
FIELD(PointerValue,Value,0x10);
// AILearningSystemDiagnosticsNodeClass, owned AIDiagnosticsClass objects set by 1405866a0.
struct Learning { void* VTable; void* System; void* Plan; void* Goal; void* RecentGoal; void* RecentPlan; void* Survival; };
FIELD(Learning,VTable,0); FIELD(Learning,Plan,0x10); FIELD(Learning,Goal,0x18);
FIELD(Learning,RecentGoal,0x20); FIELD(Learning,RecentPlan,0x28); FIELD(Learning,Survival,0x30);
// BlackMarketAbilityClass: two DynamicVectorClass<float> members, data/count/flags.
struct FloatVector { void* VTable; void* Data; std::uint32_t Count; std::uint32_t CapacityFlags; };
FIELD(FloatVector,VTable,0); FIELD(FloatVector,Data,8); FIELD(FloatVector,Count,0x10); FIELD(FloatVector,CapacityFlags,0x14);
struct BlackMarket { void* VTable; void* ReferenceVTable; std::uint8_t Pad10[0x168]; FloatVector First; FloatVector Second; std::uint64_t ResetValue; };
FIELD(BlackMarket,VTable,0); FIELD(BlackMarket,ReferenceVTable,8); FIELD(BlackMarket,First,0x178);
FIELD(BlackMarket,Second,0x190); FIELD(BlackMarket,ResetValue,0x1a8);
void Clear(FloatVector& vector) {
    void* data=vector.Data;
    if(!data) return;
    if(vector.CapacityFlags&0x80000000u) {
        const auto heap=(*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,data);
    } else reimpl::call<void>(0x140769c94,data);
    vector.CapacityFlags&=0x80000000u; vector.Data=nullptr; vector.Count=0;
}
// GameModeClass retreat coordinator is assigned by 14035e560 from
// 140532b70 (SpaceRetreatCoordinatorClass) or 140534bd0 (LandRetreatCoordinatorClass).
struct Mode { std::uint8_t Pad[0x30]; void* Retreat; };
FIELD(Mode,Retreat,0x30);
// BehaviorClass owner is an IRootClass/GameObjectClass (shared root_class.hpp).
struct Behavior { std::uint8_t Pad[0x28]; void* Owner; };
FIELD(Behavior,Owner,0x28);
struct ObjectType { std::uint8_t Pad[0x1648]; std::uint64_t Categories; };
FIELD(ObjectType,Categories,0x1648);
// Lua block status layouts: pointer ownership is established by 1406960e0,
// 140738ee0/140738f80 and 14073c360/14073c4f0.
struct Production { std::uint8_t Pad[0x28]; void* Script; MultiLinkedListMember Listener;
    void* Player; void* Type; void* Planet; void* Object; void* Budget; };
FIELD(Production,Script,0x28); FIELD(Production,Listener,0x30); FIELD(Production,Player,0x40);
FIELD(Production,Type,0x48); FIELD(Production,Planet,0x50); FIELD(Production,Object,0x58); FIELD(Production,Budget,0x60);
struct SpaceMovement { void* VTable; std::uint8_t Pad08[0x20]; void* Script; MultiLinkedListMember Listener;
    std::uint8_t Pad40[8]; void* Target; void* TaskForce; std::uint8_t Pad58[0x18]; void* List0; void* List1; };
FIELD(SpaceMovement,VTable,0); FIELD(SpaceMovement,Script,0x28); FIELD(SpaceMovement,Listener,0x30);
FIELD(SpaceMovement,Target,0x48); FIELD(SpaceMovement,TaskForce,0x50); FIELD(SpaceMovement,List0,0x70); FIELD(SpaceMovement,List1,0x78);
struct LandMovement { void* VTable; std::uint8_t Pad08[0x20]; void* Script; MultiLinkedListMember Listener;
    std::uint8_t Pad40[8]; void* TaskForce; std::uint8_t Pad50[8]; void* List0; void* List1;
    std::uint8_t Pad68[0x10]; void* Target; void* Auxiliary; };
FIELD(LandMovement,VTable,0); FIELD(LandMovement,Script,0x28); FIELD(LandMovement,Listener,0x30);
FIELD(LandMovement,TaskForce,0x48); FIELD(LandMovement,List0,0x58); FIELD(LandMovement,List1,0x60);
FIELD(LandMovement,Target,0x78); FIELD(LandMovement,Auxiliary,0x80);
// Confirmed locomotor slots: common 14042cc20 (57), 14042d090 (51),
// 14017dc70 and team 1406305a0 (68). Each reads only self, returns a predicate.
std::uint32_t All_Member_Predicate(void* self, std::size_t predicate) {
    void* owner=static_cast<Behavior*>(self)->Owner;
    // IRootClass slot 2 Get_Interface(int32); team interface 0x16.
    using Query=void* (*)(void*,std::int32_t);
    void* team=Slot<Query>(owner,2)(owner,0x16);
    if(!team) return 0;
    bool result=false, found=false;
    std::int32_t index=0;
    if(collision::Interface_Member_Count(team)>0) do {
        void* member=collision::Interface_Member_At(team,index);
        if(member) {
            void* locomotor=Slot<Query>(member,2)(member,1);
            if(locomotor && Slot<bool (*)(void*)>(locomotor,68)(locomotor)) {
                if(!found) { found=true; result=Slot<bool (*)(void*)>(locomotor,predicate)(locomotor); }
                else if(result) result=Slot<bool (*)(void*)>(locomotor,predicate)(locomotor);
                else result=false;
            }
        }
        ++index;
    } while(index<collision::Interface_Member_Count(team));
    return result?1u:0u;
}
#undef FIELD
}

namespace leaf {
// Win32 dialog procedure: xref is not present; WM_INITDIALOG/WM_LBUTTONDOWN identify ABI.
std::intptr_t Center_Dialog_Procedure_MX(void* window, std::uint32_t message, std::uintptr_t, std::intptr_t parameter) {
    auto hwnd=static_cast<HWND>(window);
    if(message!=0x110) {
        if(message==0x201) (*reimpl::at<decltype(&SendMessageA)>(reimpl::Import::USER32_SendMessageA))(hwnd,0xa1,2,parameter);
        return 0;
    }
    HWND parent=(*reimpl::at<decltype(&GetParent)>(reimpl::Import::USER32_GetParent))(hwnd);
    if(!parent) parent=(*reimpl::at<decltype(&GetDesktopWindow)>(reimpl::Import::USER32_GetDesktopWindow))();
    RECT parentRect, windowRect, available;
    auto getRect=*reimpl::at<decltype(&GetWindowRect)>(reimpl::Import::USER32_GetWindowRect);
    getRect(parent,&parentRect); getRect(hwnd,&windowRect);
    (*reimpl::at<decltype(&CopyRect)>(reimpl::Import::USER32_CopyRect))(&available,&parentRect);
    auto offset=*reimpl::at<decltype(&OffsetRect)>(reimpl::Import::USER32_OffsetRect);
    offset(&windowRect,-windowRect.left,-windowRect.top);
    offset(&available,-available.left,-available.top);
    offset(&available,-windowRect.right,-windowRect.bottom);
    (*reimpl::at<decltype(&SetWindowPos)>(reimpl::Import::USER32_SetWindowPos))(hwnd,nullptr,available.right/2+parentRect.left,available.bottom/2+parentRect.top,0,0,1);
    return 1;
}
REIMPL_REPLACE(0x140065920,leaf::Center_Dialog_Procedure_MX);

std::uintptr_t Resolve_Tactical_Battle_MX() {
    auto mode=[] { return *engine::modes::Manager_Field<Mode*,0x38>(); };
    auto resolver=[] { return *engine::simulation::Auto_Resolve_Field<void*,0x0>(); };
    Mode* current=mode(); if(!current) return 0;
    void* retreat=current->Retreat;
    if(!retreat) return reinterpret_cast<std::uintptr_t>(current);
    // RetreatCoordinator slot 9: space 1405334e0, land 1405354d0;
    // self/player int32 -> integer status, no XMM return.
    using Check=std::uintptr_t (*)(void*,std::int32_t);
    auto check=Slot<Check>(retreat,9);
    auto status=check(retreat,Current_Pointer_Field_4C(::players::Primary_Field<void>()));
    if(static_cast<std::uint32_t>(status)!=0) return status;
    // GameModeClass slot 28: land 14018ceb0, space 14018cec0, galactic 14017d070.
    auto* active=mode(); auto type=Slot<std::uint32_t (*)(void*)>(active,28)(active);
    // AutoResolveClass slots 1/2 (14060d040/14060cf30) and 8 (140609270)
    // read only self. Integer/residual RAX is ignored for initialization.
    using Step=std::uintptr_t (*)(void*);
    void* resolve;
    if(type==2) { resolve=resolver(); Slot<Step>(resolve,1)(resolve); }
    else {
        active=mode(); type=Slot<std::uint32_t (*)(void*)>(active,28)(active);
        if(type!=1) return type;
        resolve=resolver(); Slot<Step>(resolve,2)(resolve);
    }
    resolve=resolver(); Slot<Step>(resolve,8)(resolve);
    resolve=resolver();
    auto* table=*static_cast<void***>(resolve);
    // AutoResolve slot 27, 14060c6e0, int32 player; slot 4, 14060c9e0,
    // (self,int32 player), integer status. Snapshot table spans the getter call.
    auto player=reinterpret_cast<std::int32_t (*)(void*)>(table[27])(resolve);
    resolve=resolver(); status=reinterpret_cast<Check>(table[4])(resolve,player);
    if(static_cast<std::uint32_t>(status)==0) {
        resolve=resolver();
        // AutoResolve slot 6 14060b930: (self,bool), uint32 status.
        status=Slot<std::uint32_t (*)(void*,bool)>(resolve,6)(resolve,true);
        if(static_cast<std::uint32_t>(status)==0x670002) {
            retreat=mode()->Retreat;
            bool handled=false;
            if(retreat) {
                check=Slot<Check>(retreat,9);
                resolve=resolver(); player=Slot<std::int32_t (*)(void*)>(resolve,21)(resolve); // 140047840
                status=check(retreat,player);
                if(static_cast<std::uint32_t>(status)==0) {
                    // Retreat slot 14: space 140533080, land 1405350d0,
                    // (self,int32 player); return discarded.
                    auto start=Slot<std::uintptr_t (*)(void*,std::int32_t)>(retreat,14);
                    resolve=resolver(); player=Slot<std::int32_t (*)(void*)>(resolve,21)(resolve);
                    start(retreat,player); handled=true;
                }
            }
            if(!handled) { resolve=resolver(); Slot<Step>(resolve,9)(resolve); } // 14060cdb0
        }
    }
    resolve=resolver(); return Slot<Step>(resolve,7)(resolve); // AutoResolve 14060b570, residual RAX.
}
REIMPL_REPLACE(0x1400dc8b0,leaf::Resolve_Tactical_Battle_MX);

void* alEmitter_Copy_MX(void* self, const void* source) {
    auto* object=static_cast<Emitter*>(self); auto* from=static_cast<const Emitter*>(source);
    Copy_Construct_Renderable_KJ(self,source);
    engine::graphics::Install_Emitter_Tables(self);
    
    
    object->RenderGroup=nullptr; object->Particles=nullptr;
    // Preserve the original forward byte copies, including possible overlap.
    std::size_t i=0; do { object->Name[i]=from->Name[i]; } while(from->Name[i++]!=0);
    i=0; do { object->Resource[i]=from->Resource[i]; } while(from->Resource[i++]!=0);
    object->Mode=from->Mode; object->Active=from->Active; object->Enabled=from->Enabled;
    object->State=from->State; object->Value3=from->Value3;
    object->Value0=from->Value0; object->Value1=from->Value1; object->Value2=from->Value2;
    object->Flags^=(from->Flags^object->Flags)&0x20;
    if(object->RenderGroup) { Release(object->RenderGroup); object->RenderGroup=nullptr; }
    // alParticleGroup slot 5 Clone, 140171bb0: self only, pointer in rax.
    ParticleGroup* particles;
    try {
        particles=static_cast<ParticleGroup*>(Slot<void* (*)(void*)>(from->Particles,5)(from->Particles));
    } catch(...) {
        // The copied base is complete even when the group clone throws.
        Destroy_Al_Renderable_LK(self);
        throw;
    }
    ParticleGroup* current=object->Particles;
    if(current!=particles) {
        Release(current); object->Particles=particles;
        if(particles) { AddRef(particles); current=object->Particles; }
        else current=nullptr;
    }
    // The original also dereferences null on a failed clone.
    current->Emitter=self;
    return self;
}
REIMPL_REPLACE(0x14013b960,leaf::alEmitter_Copy_MX);
void* alEmitter_Clone_MX(void* self) {
    void* object=foundation::Allocate(0x2f8);
    if(!object) return nullptr;
    try { return alEmitter_Copy_MX(object,self); }
    catch(...) { foundation::Deallocate_Sized(object,0x2f8); throw; }
}
REIMPL_REPLACE(0x14013be90,leaf::alEmitter_Clone_MX);

std::uint32_t Copy_Bink_To_Backbuffer_MX(void* movie) {
    if(!movie) return 0;
    IDirect3DSurface9* surface;
    engine::graphics::frames::Barrier("texture_write");
    // Device slot 18 GetBackBuffer; surface slots 12 GetDesc, 13 LockRect, 14 UnlockRect.
    auto result=(*engine::graphics::Device_Field<IDirect3DDevice9*>())->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&surface);
    if(!surface) return static_cast<std::uint32_t>(result);
    D3DSURFACE_DESC description;
    result=surface->GetDesc(&description); if(result!=0) return static_cast<std::uint32_t>(result);
    D3DLOCKED_RECT locked;
    result=surface->LockRect(&locked,nullptr,0x2000); if(result!=0) return static_cast<std::uint32_t>(result);
    using Copy=std::int32_t (*)(void*,void*,std::int32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t);
    (*reimpl::at<Copy>(reimpl::Import::bink2w64_BinkCopyToBuffer))(movie,locked.pBits,locked.Pitch,description.Height,0,0,5);
    return static_cast<std::uint32_t>(surface->UnlockRect());
}
REIMPL_REPLACE(0x140179000,leaf::Copy_Bink_To_Backbuffer_MX);


std::uintptr_t GUIGadgetPushbuttonClass_Set_Enabled_MX(void* self,std::uint8_t enabled) {
    engine::ui::Set_Pushbutton_Render_Enabled(self,enabled); return 0;
}
REIMPL_REPLACE(0x1401f0110,leaf::GUIGadgetPushbuttonClass_Set_Enabled_MX);

std::uint8_t Translate_Key_MX(std::uint32_t key,std::int32_t state,void* layout) {
    if(state<0) return 0;
    auto get=GetKeyState;
    if(get(0x10)<0) engine::input::Keyboard_State()[0x10]=0x80;
    else { const auto caps=get(0x14); engine::input::Keyboard_State()[0x10]=(caps&1)?0x80:0; }
    engine::input::Keyboard_State()[0x12]=static_cast<std::uint8_t>((static_cast<std::uint16_t>(get(0x12))>>8)&0x80);
    engine::input::Keyboard_State()[0x11]=static_cast<std::uint8_t>((static_cast<std::uint16_t>(get(0x11))>>8)&0x80);
    const auto scan=MapVirtualKeyA(key&0xff,0);
    WORD output[4]{};
    const auto count=ToAsciiEx(key,scan,engine::input::Keyboard_State(),output,0,static_cast<HKL>(layout));
    return count==1?static_cast<std::uint8_t>(output[0]):0;
}
REIMPL_REPLACE(0x14020e0f0,leaf::Translate_Key_MX);

std::uint32_t LuaScriptWrapper_Equals_MX(void* self,void* other) {
    auto* var=static_cast<luascript::LuaVar*>(other);
    void* script=nullptr;
    if(luascript::Is_Kind_Of(var,0x140a15740)) { AddRef(other); script=other; }
    bool equal;
    // LuaVar slots 4/0/1: type records, AddRef, Release (shared lua_script.hpp).
    if(luascript::Is_Kind_Of(var,0x140a15918)) {
        AddRef(other); equal=static_cast<ScriptWrapper*>(other)->Script==static_cast<ScriptWrapper*>(self)->Script;
        Release(other);
    } else {
        if(!script) return 0;
        equal=script==static_cast<ScriptWrapper*>(self)->Script;
    }
    Release(script); return equal?1u:0u;
}
REIMPL_REPLACE(0x1402585f0,leaf::LuaScriptWrapper_Equals_MX);

std::uintptr_t TeletypeTextClass_Set_Color_MX(void* self,const float* color) {return engine::graphics::Set_Teletype_Text_Bottom(self,color);}
REIMPL_REPLACE(0x140278ad0,leaf::TeletypeTextClass_Set_Color_MX);

void* AILearningSystemDiagnosticsNodeClass_Delete_MX(void* self,std::uint32_t flags) {
    auto* object=static_cast<Learning*>(self); reimpl::use_original_vtable(self,0x1408a26a8);
    // AIDiagnosticsClass slot 0 scalar deleting destructor, 1405f65a0.
    void* child=object->Plan;
    if(child) Slot<Delete>(child,0)(child,1);
    child=object->Goal; object->Plan=nullptr;
    if(child) Slot<Delete>(child,0)(child,1);
    child=object->RecentGoal; object->Goal=nullptr;
    if(child) Slot<Delete>(child,0)(child,1);
    child=object->RecentPlan; object->RecentGoal=nullptr;
    if(child) Slot<Delete>(child,0)(child,1);
    child=object->Survival; object->RecentPlan=nullptr;
    if(child) Slot<Delete>(child,0)(child,1);
    object->Survival=nullptr;
    reimpl::use_original_vtable(self,0x1408736f8);
    if(flags&1) reimpl::call<void>(0x140769c94,self,std::size_t{0x38}); return self;
}
REIMPL_REPLACE(0x1405865d0,leaf::AILearningSystemDiagnosticsNodeClass_Delete_MX);

std::uint32_t PlayerWrapper_Equals_MX(void* self,void* other) {
    auto* var=static_cast<luascript::LuaVar*>(other);
    // LuaVar slots 4/0/1; LuaPointer and PlayerWrapper type records in lua_script.hpp.
    if(luascript::Is_Kind_Of(var,0x140a44260)) {
        AddRef(other); const bool equal=static_cast<PlayerWrapper*>(other)->Player==static_cast<PlayerWrapper*>(self)->Player;
        Release(other); return equal?1u:0u;
    }
    if(luascript::Is_Kind_Of(var,0x140a15800)) {
        AddRef(other); const bool equal=static_cast<PointerValue*>(other)->Value==static_cast<PlayerWrapper*>(self)->Player;
        Release(other); return equal?1u:0u;
    }
    return 0;
}
REIMPL_REPLACE(0x140602400,leaf::PlayerWrapper_Equals_MX);

void* BlackMarketAbilityClass_Delete_MX(void* self,std::uint32_t flags) {
    auto* object=static_cast<BlackMarket*>(self);
    engine::abilities::Install_Black_Market_Table(self);
    foundation::free_dynamic_vector_storage(&object->First);
    foundation::free_dynamic_vector_storage(&object->Second);object->ResetValue=0x3f800000;
    gameobject::Destroy_Type_Vector(&object->Second,gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(&object->First,gameobject::Type_Vector_Kind::Floats);
    game::Destroy_Special_Ability(self);
    if(flags&1)game_stl::Game_Delete(self,0x1b0);return self;
}
REIMPL_REPLACE(0x14061a2d0,leaf::BlackMarketAbilityClass_Delete_MX);

std::uint32_t TeamLocomotorBehaviorClass_All_Slot57_MX(void* self) { return All_Member_Predicate(self,57); }
REIMPL_REPLACE(0x14062fb90,leaf::TeamLocomotorBehaviorClass_All_Slot57_MX);
std::uint32_t TeamLocomotorBehaviorClass_All_Slot51_MX(void* self) { return All_Member_Predicate(self,51); }
REIMPL_REPLACE(0x140630060,leaf::TeamLocomotorBehaviorClass_All_Slot51_MX);
std::uintptr_t TeamLocomotorBehaviorClass_Clear_Queued_MX(void* self,std::int32_t force) {
    leaf_dd::LocomotorCommonClass_Clear_Queued_If_Marker_Matches(self,force);
    // LocomotorCommonClass slot 46, 14042cba0: (self,int32), predicate in al.
    auto result=Slot<std::uintptr_t (*)(void*,std::int32_t)>(self,46)(self,force);
    if(!(result&0xff)) return result;
    void* owner=static_cast<Behavior*>(self)->Owner;
    using Query=void* (*)(void*,std::int32_t);
    void* team=Slot<Query>(owner,2)(owner,0x16); if(!team) return 0;
    std::int32_t index=0, count=collision::Interface_Member_Count(team);
    if(count>0) do {
        void* member=collision::Interface_Member_At(team,index);
        if(member) {
            void* locomotor=Slot<Query>(member,2)(member,1);
            if(locomotor && Slot<bool (*)(void*)>(locomotor,68)(locomotor)) {
                // Locomotor slot 39: common 14042cfc0 / fighter 1405cb4f0,
                // (self,int32). Its return is discarded here.
                Slot<std::uintptr_t (*)(void*,std::int32_t)>(locomotor,39)(locomotor,0);
            }
        }
        ++index; count=collision::Interface_Member_Count(team);
    } while(index<count);
    return static_cast<std::uint32_t>(count);
}
REIMPL_REPLACE(0x14062ffa0,leaf::TeamLocomotorBehaviorClass_Clear_Queued_MX);

std::uint32_t CombatantBehaviorClass_Apply_Rate_MX(void* self,void* target,float duration) {
    if(!target) return 0x80004003u;
    // CombatantBehaviorClass slots 26/38/29/36: 140638b00 (predicate),
    // 140638770 (float), 140638930 (type pointer), 140638e70 (self,int,float,source).
    if(!Slot<bool (*)(void*)>(target,26)(target)) return 1;
    float base=Slot<float (*)(void*)>(self,38)(self); if(base==0.0f) return 1;
    auto* targetType=Slot<ObjectType* (*)(void*)>(target,29)(target);
    void* sourceType=Slot<void* (*)(void*)>(self,29)(self);
    float weight=1.0f;
    if(sourceType && targetType) {
        weight=0.0f; const auto categories=targetType->Categories;
        for(std::uint32_t bit=0;bit<64;++bit) {
            const auto mask=std::uint64_t{1}<<bit;
            if(categories&mask) {
                const float candidate=static_cast<float>(Maximum_Matching_Weight_KT(sourceType,nullptr,mask));
                // COMISS/JA takes the assignment for unordered operands.
                if(!(weight>candidate)) weight=candidate;
            }
        }
        if(!(weight>1.0f)) weight=1.0f; // MAXSS selects 1 for NaN.
    }
    const float rate=(weight*base)*(1.0f/duration);
    if(!(0.0f>=rate)) { // original COMISS/JAE also applies a NaN rate.
        Slot<void (*)(void*,std::int32_t,float,void*)>(target,36)(target,1,rate,self); return 0;
    }
    return 1;
}
REIMPL_REPLACE(0x140638590,leaf::CombatantBehaviorClass_Apply_Rate_MX);

void* ProductionBlockStatus_Delete_MX(void* self,std::uint32_t flags) {return engine::lua::Delete_Production_Status(self,flags);}
REIMPL_REPLACE(0x140696710,leaf::ProductionBlockStatus_Delete_MX);

void* SpaceMovementBlockStatus_Delete_MX(void* self,std::uint32_t flags) {
    return engine::lua::Delete_Space_Movement_Status(self,flags);
}
REIMPL_REPLACE(0x1407388e0,leaf::SpaceMovementBlockStatus_Delete_MX);
void* LandMovementBlockStatus_Delete_MX(void* self,std::uint32_t flags) {
    auto* object=static_cast<LandMovement*>(self);
    engine::lua::Install_Land_Movement_Status_Tables(self);
    // Owned MultiLinkedListClass<GameObjectClass> lists (140739200): slot 1, 14029b8e0, deleting destructor.
    if(object->List1) Slot<Delete>(object->List1,1)(object->List1,1);
    if(object->List0) Slot<Delete>(object->List0,1)(object->List0,1);
    Release(object->Auxiliary); Release(object->Target); Release(object->TaskForce);
    engine::lua::Install_Script_Proxy_Listener_Base(&object->Listener);
    object->Listener.MultiLinkedListMember::Unlink_All(); Release(object->Script); Destroy_Lua_User_Var_LT(self);
    if(flags&1) reimpl::call<void>(0x140769c94,self,std::size_t{0x90}); return self;
}
REIMPL_REPLACE(0x14073bb70,leaf::LandMovementBlockStatus_Delete_MX);
} // namespace leaf
