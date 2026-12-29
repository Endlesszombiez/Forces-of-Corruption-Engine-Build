#include "game/render/frame_handoff.hpp"
#include "game/lua/script/formation_status.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/lua/script/closure_fixups.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/story/subplot_runtime.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "leaf_api_mo.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kb/leaf_api_kb.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/root_class.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace {
template<class F> F Slot(void* object, std::size_t index) {
    return (*static_cast<F**>(object))[index];
}
// RefCountClass slot 1, Release (1401f92c0); no arguments beyond this.
std::uint32_t Release(void* object) {
    return Slot<std::uint32_t(*)(void*)>(object,1)(object);
}
struct Record28 { std::uint8_t Bytes[0x1c]; };
static_assert(sizeof(Record28)==0x1c);
// alParticles: the three subobject vptrs are installed by 14015e4f0.
struct Particles {
    void* Vtable; std::uint8_t Gap08[8]; void* ListenerVtable;
    std::uint8_t Gap18[8]; void* CullVtable; std::uint8_t Gap28[0xa8];
    game_stl::Vector<std::uint16_t> Indices; std::uint8_t GapE8[0x30];
    void* RenderReference; std::uint8_t Gap120[0xd8];
    game_stl::Vector<void*> Objects; std::uint8_t Gap210[0x60];
    game_stl::Vector<Record28> Records; std::uint8_t Gap288[0x20];
    game_stl::Vector<void*> Scratch;
};
static_assert(offsetof(Particles,Vtable)==0);
static_assert(offsetof(Particles,ListenerVtable)==0x10);
static_assert(offsetof(Particles,CullVtable)==0x20);
static_assert(offsetof(Particles,Indices)==0xd0);
static_assert(offsetof(Particles,RenderReference)==0x118);
static_assert(offsetof(Particles,Objects)==0x1f8);
static_assert(offsetof(Particles,Records)==0x270);
static_assert(offsetof(Particles,Scratch)==0x2a8);
struct RenderWindow { std::uint8_t Gap00[0x30]; IDirect3DSwapChain9* SwapChain; };
static_assert(offsetof(RenderWindow,SwapChain)==0x30);
struct EngineParameter { void* Vtable; const char* Name; };
static_assert(offsetof(EngineParameter,Name)==8);
struct ParameterFactory { const char* Name; void* (*Create)(void*); };
static_assert(sizeof(ParameterFactory)==0x10);
// PacketClass's RefCountClass subobject is installed at +0x60 by 14023bc40.
struct Packet { std::uint8_t Gap00[0x60]; void* ReferenceVtable; };
static_assert(offsetof(Packet,ReferenceVtable)==0x60);
struct PacketNode { PacketNode *Next,*Previous; Packet* Value; };
static_assert(offsetof(PacketNode,Next)==0);
static_assert(offsetof(PacketNode,Previous)==8);
static_assert(offsetof(PacketNode,Value)==0x10);
static_assert(sizeof(PacketNode)==0x18);
struct PacketHandler { std::uint8_t Gap00[0x88]; PacketNode* Head; std::uint64_t Count;
    std::uint8_t Gap98[0x10]; CRITICAL_SECTION Lock; };
static_assert(offsetof(PacketHandler,Head)==0x88);
static_assert(offsetof(PacketHandler,Count)==0x90);
static_assert(offsetof(PacketHandler,Lock)==0xa8);
using Fixup=engine::lua::Closure_Fixup;
static_assert(offsetof(Fixup,Closure)==0);
static_assert(offsetof(Fixup,Index)==8);
static_assert(offsetof(Fixup,Reference)==0x10);
static_assert(offsetof(Fixup,Raw)==0x18);
static_assert(sizeof(Fixup)==0x20);
// LuaExternalFunction: incoming this is its SignalListenerClass at +0x28.
struct ExternalFunction { std::uint8_t Gap00[0x28]; void* ListenerVtable; void* Link;
    void* Script; void* Function; };
static_assert(offsetof(ExternalFunction,ListenerVtable)==0x28);
static_assert(offsetof(ExternalFunction,Script)==0x38);
static_assert(offsetof(ExternalFunction,Function)==0x40);
// Sort operands: team proxy is an IRootClass, position is three floats.
struct SortObject { std::uint8_t Gap00[0x78]; float Position[3]; std::uint8_t Gap84[0x22c]; IRootClass* Team; };
static_assert(offsetof(SortObject,Position)==0x78);
static_assert(offsetof(SortObject,Team)==0x2b0);
// Configuration object, original name unknown (140445180). Constructors of
// the reference members may mutate neighboring fields: preserve call/store order.
struct Config {
    std::uint8_t Enabled; std::uint8_t Gap01[7]; std::uint64_t Value08;
    game_stl::String Name; float Multipliers[6]; std::uint32_t Zero48,Zero4C,Zero50;
    std::uint8_t Gap54[4]; std::uint8_t Sfx[4][0x10]; float Limits[2];
    std::uint8_t Music[3][0x28]; std::uint8_t MoreSfx[9][0x10];
    foundation::AnyDynamicVector Names; std::uint8_t Gap1C0[8];
    std::int32_t Parameters[4]; std::uint8_t Flag;
};
static_assert(offsetof(Config,Enabled)==0);
static_assert(offsetof(Config,Value08)==8);
static_assert(offsetof(Config,Name)==0x10);
static_assert(offsetof(Config,Multipliers)==0x30);
static_assert(offsetof(Config,Zero48)==0x48);
static_assert(offsetof(Config,Zero4C)==0x4c);
static_assert(offsetof(Config,Zero50)==0x50);
static_assert(offsetof(Config,Sfx)==0x58);
static_assert(offsetof(Config,Limits)==0x98);
static_assert(offsetof(Config,Music)==0xa0);
static_assert(offsetof(Config,MoreSfx)==0x118);
static_assert(offsetof(Config,Names)==0x1a8);
static_assert(offsetof(Config,Parameters)==0x1c8);
static_assert(offsetof(Config,Flag)==0x1d8);
// Per-player tactical visibility grid, original name unknown (1404c1670).
struct Visibility {
    std::uint8_t* Values; std::uint16_t* Counts; std::uint8_t* Pending;
    std::uint8_t Gap18[8]; std::int32_t Size; std::uint8_t Gap24[0x20];
    std::int32_t Timestamp; std::uint8_t Gap48[4]; std::int32_t Decay;
};
static_assert(offsetof(Visibility,Values)==0);
static_assert(offsetof(Visibility,Counts)==8);
static_assert(offsetof(Visibility,Pending)==0x10);
static_assert(offsetof(Visibility,Size)==0x20);
static_assert(offsetof(Visibility,Timestamp)==0x44);
static_assert(offsetof(Visibility,Decay)==0x4c);
struct Formation {
    std::uint8_t Gap00[0x28]; void* Target; void* ListenerVtable; void* ListenerLink;
    game_stl::Vector<std::int32_t> Members; void* Reference;
};
static_assert(offsetof(Formation,Target)==0x28);
static_assert(offsetof(Formation,ListenerVtable)==0x30);
static_assert(offsetof(Formation,Members)==0x40);
static_assert(offsetof(Formation,Reference)==0x58);
struct SignalType { void* ID; SignalType* Parent; };
static_assert(offsetof(SignalType,Parent)==8);
struct MergeResult { void* Vtable; std::int32_t ID; };
static_assert(offsetof(MergeResult,ID)==8);
// TeamTargetingBehaviorClass owner and weapon type (140567b40).
struct TargetingOwner { std::uint8_t Gap00[0x78]; float Position[3]; std::uint8_t Gap84[0x2a0]; std::int32_t WeaponIndex; };
static_assert(offsetof(TargetingOwner,Position)==0x78);
static_assert(offsetof(TargetingOwner,WeaponIndex)==0x324);
struct Targeting { void* Vtable; std::uint8_t Gap08[0x20]; TargetingOwner* Owner; };
static_assert(offsetof(Targeting,Owner)==0x28);
struct Weapon { std::uint8_t Gap00[0x1fe8]; std::int32_t Type; };
static_assert(offsetof(Weapon,Type)==0x1fe8);
// TacticalAIManagerClass +0x38 comes from its slot 4 factory 1405f52e0
// in 1405f55f0: Galactic/Land/SpacePerceptionSystemClass constructors.
struct AIManager { std::uint8_t Gap00[0x38]; void* Perception; };
static_assert(offsetof(AIManager,Perception)==0x38);
struct GoalSystem { std::uint8_t Gap00[0x28]; AIManager* Manager; };
static_assert(offsetof(GoalSystem,Manager)==0x28);
struct GoalObject { void* Vtable; std::uint8_t Gap08[0x2a8]; GoalObject* Parent;
    std::uint8_t Gap2B8[0x7d]; std::uint8_t Type,ParentType; };
static_assert(offsetof(GoalObject,Parent)==0x2b0);
static_assert(offsetof(GoalObject,Type)==0x335);
static_assert(offsetof(GoalObject,ParentType)==0x336);
// TradeRouteLineClass -> render reference from 140046350. Its Scene field
// is populated by 1405c2590 from GameMode slot 32: RtsSceneClass built by
// 140272100, installed at mode+0x328 (1403b8950) / +0x320 (1404b1d60).
struct LineRenderReference { void* Line; void* Scene; void* Model; };
static_assert(offsetof(LineRenderReference,Scene)==8);
static_assert(offsetof(LineRenderReference,Model)==0x10);
struct TradeRouteLine { std::uint8_t Gap00[0x3b0]; LineRenderReference* Render;
    std::uint8_t Gap3B8[0xc]; std::uint8_t Visible; };
static_assert(offsetof(TradeRouteLine,Render)==0x3b0);
static_assert(offsetof(TradeRouteLine,Visible)==0x3c4);
struct OwnerID { std::uint8_t Gap00[0x58]; std::int32_t ID; };
static_assert(offsetof(OwnerID,ID)==0x58);

template<std::uintptr_t Vtable> void Clear_Vector(foundation::AnyDynamicVector* vector) {
    reimpl::use_original_vtable(vector,Vtable);
    void* elements=vector->Vector;
    if (!elements) return;
    if (vector->IsAllocated) {
        using Heap=HANDLE(WINAPI*)(); using Free=BOOL(WINAPI*)(HANDLE,DWORD,LPVOID);
        (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,elements);
    } else reimpl::call<void>(0x140769c94,elements);
    vector->VectorMax=0; vector->Vector=nullptr; vector->ActiveCount=0;
}
template<std::uintptr_t Vtable> void* Delete_Vector(void* object,std::uint32_t flags) {
    auto* vector=static_cast<foundation::AnyDynamicVector*>(object);
    if (!(flags&2)) {
        Clear_Vector<Vtable>(vector);
        if (flags&1) reimpl::call<void>(0x140769c94,object,std::uint64_t{0x18});
        return object;
    }
    auto* cookie=reinterpret_cast<std::uint64_t*>(vector)-1;
    std::uint64_t count=*cookie;
    auto* end=vector+count;
    while(count) { --end; --count; Clear_Vector<Vtable>(end); }
    if (flags&1) reimpl::call<void>(0x140769ca4,cookie,*cookie*0x18+8);
    return cookie;
}
}

namespace leaf {
void Update_Network_Load_Progress_MO() {
    const auto count=Count_Flagged62_And_180(::players::Primary_Field<void>());
    float progress=static_cast<float>(*reimpl::at<std::int32_t>(0x140a62018))/
        static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(count)-1))+0.7f;
    const float previous=*reimpl::at<float>(0x140a62028);
    using Timer=std::uint32_t(WINAPI*)();
    // COMISS/JBE: unordered also selects the reset branch.
    if (!(0.0001f>progress-previous) || !(0.0001f>previous-progress)) {
        *reimpl::at<float>(0x140a62028)=progress;
        *reimpl::at<std::uint32_t>(0x140a6202c)=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    } else if (!*reimpl::at<std::uint32_t>(0x140a6202c)) {
        *reimpl::at<std::uint32_t>(0x140a6202c)=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    } else {
        auto elapsed=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin()-*reimpl::at<std::uint32_t>(0x140a6202c);
        if(elapsed>10000) elapsed=10000;
        const float interval=(1000.0f)*10.0f;
        progress+=static_cast<float>(elapsed)*0.05f/interval;
    }
    game_stl::String key;
    key.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); key.Size=0x14; key.Capacity=0x1f;
    std::memcpy(key.Pointer,"IDC_NAT_PROGRESS_BAR",0x14); key.Pointer[0x14]=0;
    // Recovered in leaf_ge; no header exposes this entry point.
    engine::ui::Set_Named_Progressbar_Progress(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a118f8),&key,progress);
    game_stl::Tidy(&key);
}
REIMPL_REPLACE(0x1400cb1c0,leaf::Update_Network_Load_Progress_MO);


std::uintptr_t Save_Back_Buffer_MO(void* filename) {
    const auto status=engine::graphics::frames::Readback();
    if(FAILED(status))return static_cast<std::uint32_t>(status);
    auto* window=*engine::graphics::Current_Window_Field<RenderWindow*>();
    IDirect3DSurface9* surface=nullptr;
    HRESULT result;
    // IDirect3DSwapChain9 slot 5: GetBackBuffer; device slot 18: GetBackBuffer.
    if(window && window->SwapChain) result=window->SwapChain->GetBackBuffer(0,D3DBACKBUFFER_TYPE_MONO,&surface);
    else result=(*engine::graphics::Device_Field<IDirect3DDevice9*>())->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&surface);
    if(result!=0 || !surface) return static_cast<std::uint32_t>(result);
    auto* name=static_cast<game_stl::String*>(filename);
    using Save=HRESULT(*)(const char*,std::int32_t,IDirect3DSurface9*,const PALETTEENTRY*,const RECT*);
    reimpl::original<Save>(0x1407a87a3)(name->c_str(),2,surface,nullptr,nullptr);
    // IUnknown slot 2: Release.
    return surface->Release();
}
REIMPL_REPLACE(0x140178d40,leaf::Save_Back_Buffer_MO);

void* Create_Engine_Parameter_MO(void* context,void* parameter) {
    return engine::graphics::Create_Engine_Parameter(static_cast<EngineParameter*>(parameter)->Name,context);
}
REIMPL_REPLACE(0x1401b0980,leaf::Create_Engine_Parameter_MO);



void Resolve_Lua_Closure_Fixups_MO() {
    auto* bounds=&engine::lua::Closure_Fixups();
    auto count=[&]() { return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(bounds->Last)-reinterpret_cast<std::intptr_t>(bounds->First))>>5); };
    for(std::int32_t i=0;i<count();++i) {
        Fixup* entry=bounds->First+i;
        void* value=Make_Lua_Closure_Value_LT(entry->Closure,entry->Index);
        if(entry->Reference) {
            void** reference=entry->Reference;
            if(*reference!=value) {
                if(*reference) Release(*reference);
                *reference=value;
                // LuaValue<void(*)(),8>, RefCountClass slot 0 (1401f92b0).
                if(value) Slot<std::uint32_t(*)(void*)>(value,0)(value);
            }
        } else if(entry->Raw) *entry->Raw=value;
    }
    bounds->Last=bounds->First;
}
REIMPL_REPLACE(0x14024a3e0,leaf::Resolve_Lua_Closure_Fixups_MO);

std::uintptr_t LuaExternalFunction_Disconnect_MO(void* listener) {
    auto* self=reinterpret_cast<ExternalFunction*>(reinterpret_cast<std::uintptr_t>(listener)-offsetof(ExternalFunction,ListenerVtable));
    auto* script=static_cast<ExternalFunction*>(self->Script);
    void* source=script ? &script->ListenerVtable : nullptr;
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),source,self ? listener : nullptr,0x2f);
    Remove_Alternate_Resource_Token_CU(self);
    std::uintptr_t result=0;
    if(self->Script) { result=Release(self->Script); self->Script=nullptr; }
    if(self->Function) { result=Release(self->Function); self->Function=nullptr; }
    return result;
}
REIMPL_REPLACE(0x140259940,leaf::LuaExternalFunction_Disconnect_MO);



bool Compare_Projected_Team_Positions_MO(void* left,void* right) {
    auto* a=static_cast<SortObject*>(left); auto* b=static_cast<SortObject*>(right);
    // IRootClass slot 2, GameObjectClass Get_Interface (140395ac0).
    void* ta=a->Team ? a->Team->Get_Interface(0x16) : nullptr;
    void* tb=b->Team ? b->Team->Get_Interface(0x16) : nullptr;
    float ax,ay,bx,by;
    if(ta && tb && Owner_List_Contains_Pointer(ta,right)) {
        ax=a->Position[0]; ay=a->Position[1]; bx=b->Position[0]; by=b->Position[1];
    } else {
        float position[3];
        if(ta) { auto* p=Average_Contained_Position_CL(ta,position); ax=p[0]; ay=p[1]; }
        else { ax=a->Position[0]; ay=a->Position[1]; }
        if(tb) { auto* p=Average_Contained_Position_CL(tb,position); bx=p[0]; by=p[1]; }
        else { bx=b->Position[0]; by=b->Position[1]; }
    }
    return ax*foundation::Formation_Sort_Direction()[0]+ay*foundation::Formation_Sort_Direction()[1] >
           bx*foundation::Formation_Sort_Direction()[0]+by*foundation::Formation_Sort_Direction()[1];
}
REIMPL_REPLACE(0x1404207d0,leaf::Compare_Projected_Team_Positions_MO);

void* Construct_Configuration_MO(void* object) {
    return new (object) audio::AudioConstants;
}
REIMPL_REPLACE(0x140445180,leaf::Construct_Configuration_MO);

void* StoryEvent_Vector_Deleting_Destroy_MO(void* object,std::uint32_t flags) {
    return engine::story::Delete_Event_Vector(object,flags);
}
REIMPL_REPLACE(0x1404509b0,leaf::StoryEvent_Vector_Deleting_Destroy_MO);

void Decay_Visibility_MO(void* object,std::int32_t timestamp) {
    auto* self=static_cast<Visibility*>(object);
    float rate=*engine::config::Game_Constants_Field<float,0x11cc>();
    auto* mode=game::Active_Game_Mode();
    const auto kind=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind==2) rate=*engine::config::Game_Constants_Field<float,0x11d0>();
    // CVTTSS2SI preserves native out-of-range/NaN behavior.
    const auto decay=_mm_cvttss_si32(_mm_set_ss(238.0f/((static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*rate)/16.0f)));
    static std::uint8_t table[256]{};
    if(self->Decay!=decay) {
        self->Decay=decay;
        for(int i=255;i>=239;--i) table[i]=238;
        for(std::uint32_t i=238;i;i--) {
            const auto delta=static_cast<std::int32_t>(i-static_cast<std::uint32_t>(decay));
            table[i]=delta>=0 ? static_cast<std::uint8_t>(delta) : 0;
        }
        table[0]=0;
    }
    for(std::int32_t i=0;i<self->Size;++i) {
        if(self->Counts[i]) { self->Values[i]=static_cast<std::uint8_t>(~self->Pending[i]); self->Pending[i]=0; }
        else {
            const auto old=self->Values[i]; const auto value=table[old]; self->Values[i]=value;
            if(old && !value && i>=0 && i<self->Size) {
                if(void* grid=*engine::modes::Tactical_Perception_Grid_Field<void*>()) {
                    // TacticalPerceptionGridClass slot 3, 140657bb0.
                    Slot<void(*)(void*,void*,std::int32_t)>(grid,3)(grid,self,i);
                }
            }
        }
    }
    self->Timestamp=timestamp;
}
REIMPL_REPLACE(0x1404c1670,leaf::Decay_Visibility_MO);

void* FormationBlockStatus_Deleting_Destroy_MO(void* object,std::uint32_t flags) {
    return engine::lua::Delete_Formation_Status(object,flags);
}
REIMPL_REPLACE(0x140511f10,leaf::FormationBlockStatus_Deleting_Destroy_MO);

std::uintptr_t FormationBlockStatus_Receive_Signal_MO(void* listener,void*,std::int32_t signal,void* data) {
    auto* self=reinterpret_cast<Formation*>(reinterpret_cast<std::uintptr_t>(listener)-offsetof(Formation,ListenerVtable));
    bool valid=false;
    if(data) {
        // SignalDataClass slot 0 returns its type descriptor; FleetMergeResult
        // 1402acf60 and its parent descriptors identify the payload.
        for(auto* type=Slot<SignalType*(*)(void*)>(data,0)(data);type;type=type->Parent)
            if(type==events::Fleet_Result_Type()) { valid=true; break; }
    }
    std::uintptr_t result=0;
    if(signal==7 && valid) {
        auto* end=self->Members.Last;
        for(auto* p=self->Members.First;p!=end;++p) if(*p==static_cast<MergeResult*>(data)->ID) {
            void* moved=std::memmove(p,p+1,static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(end)-reinterpret_cast<std::uintptr_t>(p+1)));
            --self->Members.Last; return reinterpret_cast<std::uintptr_t>(moved);
        }
    } else if(signal==0x10) {
        if(self->Members.Last!=self->Members.First) self->Members.Last=self->Members.First;
        if(self->Reference) { result=Release(self->Reference); self->Reference=nullptr; }
    }
    return result;
}
REIMPL_REPLACE(0x1405123e0,leaf::FormationBlockStatus_Receive_Signal_MO);

std::uintptr_t TeamTargetingBehaviorClass_In_Range_MO(void* object,void* target,void* hardpoint) {
    if(!target) return 0;
    auto* self=static_cast<Targeting*>(object);
    // TeamTargetingBehaviorClass slot 42, 14062ecc0: (this,int32)->weapon.
    void* weapon=Slot<void*(*)(void*,std::int32_t)>(object,42)(object,self->Owner->WeaponIndex);
    if(weapon && static_cast<Weapon*>(weapon)->Type==3) {
        float from[3]={self->Owner->Position[0],self->Owner->Position[1],self->Owner->Position[2]};
        float angle=0,speed=0,position[3];
        float* to=gameobject::Get_Position_With_Type_Offset(static_cast<GameObjectClass*>(target),position);
        return Solve_Projectile_Launch_CG(weapon,from,to,&angle,&speed);
    }
    float offset[3]={0,0,0};
    // TeamTargetingBehaviorClass slot 43, 1405673b0; integer/pointer rax.
    return Slot<std::uintptr_t(*)(void*,const float*,void*,void*,float*)>(object,43)(object,self->Owner->Position,target,hardpoint,offset);
}
REIMPL_REPLACE(0x140567b40,leaf::TeamTargetingBehaviorClass_In_Range_MO);


std::uintptr_t TradeRouteLine_Set_Visible_MO(void* object,std::uint8_t visible) {
    auto* self=static_cast<TradeRouteLine*>(object);
    std::uintptr_t result=0;
    if(visible) {
        if(!self->Visible) {
            auto* ref=self->Render;
            if(ref->Model && ref->Scene) {
                // RtsSceneClass inherits SceneClass slot 5, 140266c80,
                // Add_Model(this,ModelClass*); tail call leaves integer rax.
                result=Slot<std::uintptr_t(*)(void*,void*)>(ref->Scene,5)(ref->Scene,ref->Model);
                self->Visible=1;
            } else self->Visible=0;
            return result;
        }
    } else if(self->Visible) {
        auto* ref=self->Render;
        if(ref->Model && ref->Scene) {
            // SceneClass slot 6, 140267c10: Remove_Model(this,ModelClass*).
            // Returns 0 or Release's uint32 rax (CODEX_INDIRECT rule 5).
            result=Slot<std::uintptr_t(*)(void*,void*)>(ref->Scene,6)(ref->Scene,ref->Model);
        }
        self->Visible=0;
        return result;
    }
    self->Visible=visible;
    return 0;
}
REIMPL_REPLACE(0x1405c30f0,leaf::TradeRouteLine_Set_Visible_MO);

void* GalacticGoalSystemClass_Find_Object_MO(void* object,void* target) {
    auto* input=static_cast<GoalObject*>(target);
    GoalObject* selected=input->Parent;
    if(!selected || (selected->Type==0xff && selected->ParentType==0xff)) {
        if(input->Type==0xff) return nullptr;
        selected=input;
    } else if(selected->Type==0xff) selected=selected->Parent;
    if(!selected) return nullptr;
    void* perception=static_cast<GoalSystem*>(object)->Manager->Perception;
    // AIPerceptionSystemClass slot 8. Galactic 1404e1e00 returns this+0xd0;
    // Land/Space 1406b9130 returns this+0xe0; neither reads extra arguments.
    void*** table=Slot<void***(*)(void*)>(perception,8)(perception);
    // GameObjectClass primary IRootClass slot 2: Get_Interface(3).
    void* data=Slot<void*(*)(void*,std::int32_t)>(selected,2)(selected,3);
    if(!data) return nullptr;
    const auto index=gameobject::Planetary_Index(data);
    return (*table)[index];
}
REIMPL_REPLACE(0x1406b8590,leaf::GalacticGoalSystemClass_Find_Object_MO);

std::uint8_t HeroProtectionAbilityClass_Apply_MO(void* self,void* source,void* target,void* first_owner,void* second_owner) {
    if(!source || !target || source==target) return 0;
    void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<OwnerID*>(source)->ID);
    if(!owner) return 0;
    std::uint8_t result=0;
    // HeroProtectionAbilityClass slots 31 (140703600) and 30 (140703140)
    // both consume (this,source,target); the caller combines only their AL.
    using Apply=std::uintptr_t(*)(void*,void*,void*);
    if(owner==first_owner || !first_owner) result=static_cast<std::uint8_t>(Slot<Apply>(self,31)(self,source,target));
    if(owner==second_owner) result|=static_cast<std::uint8_t>(Slot<Apply>(self,30)(self,source,target));
    return result;
}
REIMPL_REPLACE(0x140703550,leaf::HeroProtectionAbilityClass_Apply_MO);

std::uint8_t SiphonCreditsAbilityClass_Remove_MO(void* self,void* source,void* target) {
    // SiphonCreditsAbilityClass slot 5 (14070e8c0) reads incoming r8!
    if(!Slot<bool(*)(void*,void*,void*)>(self,5)(self,source,target)) return 0;
    // GameObjectClass / IRootClass slot 2, Get_Interface(3).
    void* data=static_cast<IRootClass*>(target)->Get_Interface(3);
    if(!data) return 0;
    const auto owner=reimpl::original<std::int32_t(*)(void*)>(0x1403f94c0)(data);
    const bool matches=owner==static_cast<OwnerID*>(source)->ID;
    if(matches) reimpl::original<void(*)(void*)>(0x1403ff1f0)(data);
    Remove_Named_Object_Effect(self,source,target,0);
    return static_cast<std::uint8_t>(matches);
}
REIMPL_REPLACE(0x14070e940,leaf::SiphonCreditsAbilityClass_Remove_MO);
}
