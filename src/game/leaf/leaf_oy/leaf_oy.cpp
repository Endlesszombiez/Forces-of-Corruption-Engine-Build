#include "game/lua/script/movement_status.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/game_callbacks.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/ui/component_tables.hpp"
#include "game/ui/checkbox.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/foundation/memory.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/primitive_effects.hpp"
// Indirect retry group oy. Layouts and dispatch signatures come from the
// assigned disassembly, constructors and Types/virtual_methods.tsv.
#include "game/timing/clock.hpp"
#include "leaf_api_oy.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
template<class F> F Slot(void* object, std::size_t index) {
    return reinterpret_cast<F>((*static_cast<void***>(object))[index]);
}
using Residual = std::uintptr_t (*)(void*);
using Ref = std::uint32_t (*)(void*);
using Delete = void* (*)(void*, std::uint32_t);
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// LineSubClass holder, initialized by 140046350; original holder name unknown.
struct LineHolder { void* Line; void* Scene; void* Model; std::uint8_t Attached; };
FIELD(LineHolder,Line,0); FIELD(LineHolder,Scene,8); FIELD(LineHolder,Model,0x10); FIELD(LineHolder,Attached,0x18);
// alMesh (type record 140a12540): 16-byte material bindings at +f0.
struct MaterialBinding { void* Key; void* Shader; };
static_assert(sizeof(MaterialBinding)==0x10); FIELD(MaterialBinding,Shader,8);
struct Mesh { std::uint8_t Unknown[0xf0]; MaterialBinding* Materials; };
FIELD(Mesh,Materials,0xf0);
// alD3dEffect native ID3DXEffect at +68 (constructor 1401ae0f0).
struct Effect { std::uint8_t Unknown[0x68]; void* Native; };
FIELD(Effect,Native,0x68);
// Embedded TextureRectClass objects, constructor 140260490, size 90.
struct TextureRect { void* VTable; std::uint8_t Unknown[0x88]; };
static_assert(sizeof(TextureRect)==0x90); FIELD(TextureRect,VTable,0);
// GUIGadgetComboboxClass ctor 1401e77b0; child listbox allocated in 1401e8f60.
struct Combo { std::uint8_t Unknown[0x78]; std::uint8_t Active; std::uint8_t Unknown79[0x67]; void* Listbox; std::uint8_t UnknownE8[8]; TextureRect Left,Middle,Right; };
FIELD(Combo,Active,0x78); FIELD(Combo,Listbox,0xe0); FIELD(Combo,Left,0xf0); FIELD(Combo,Middle,0x180); FIELD(Combo,Right,0x210);
// GUIGadgetPushbuttonClass: texture members confirmed by 1401eec40.
struct Pushbutton { std::uint8_t Unknown[0xa0]; TextureRect Left,Middle,Right; std::uint8_t Unknown250[0xe0]; TextureRect Extra; };
FIELD(Pushbutton,Left,0xa0); FIELD(Pushbutton,Middle,0x130); FIELD(Pushbutton,Right,0x1c0); FIELD(Pushbutton,Extra,0x330);
// GUIGadgetCheckboxClass, ctor/update 1401f06f0; DrawTextClass at +130.
struct Checkbox { std::uint8_t Unknown[0x10]; std::uint8_t Name[0x20]; std::uint8_t Unknown30[0x48]; std::uint8_t Active; std::uint8_t Unknown79[7]; std::uint32_t* Dialog; std::uint8_t Unknown88[0x18]; TextureRect Image; std::uint8_t Text[0xc8]; };
FIELD(Checkbox,Name,0x10); FIELD(Checkbox,Active,0x78); FIELD(Checkbox,Dialog,0x80); FIELD(Checkbox,Image,0xa0); FIELD(Checkbox,Text,0x130);
struct OverrideColors { std::uint8_t Unknown[0x2c]; float Primary[4]; float Secondary[4]; };
FIELD(OverrideColors,Primary,0x2c); FIELD(OverrideColors,Secondary,0x3c);
// ThreadClass layout established by constructor and 14022e490.
struct Thread { void* VTable; std::uint8_t Started,Finished; std::uint8_t UnknownA[0xe]; HANDLE Handle; DWORD Id; };
FIELD(Thread,VTable,0); FIELD(Thread,Started,8); FIELD(Thread,Finished,9); FIELD(Thread,Handle,0x18); FIELD(Thread,Id,0x20);
// SceneClass +18 ReferenceListClass<ModelClass>; ModelClass membership +10.
struct Scene { std::uint8_t Unknown[0x18]; std::uint8_t Models[0x40]; };
FIELD(Scene,Models,0x18);
struct Model { std::uint8_t Unknown[0x10]; std::uint8_t Membership[0x10]; std::uint8_t Unknown20[0x28]; void* Renderable; };
FIELD(Model,Membership,0x10); FIELD(Model,Renderable,0x48);
// DrawRectClass ctor 14026c4e0 allocates four FillRectClass edges (140268200).
struct DrawRect { std::uint8_t Unknown[0x50]; void* Top; void* Left; void* Bottom; void* Right; };
FIELD(DrawRect,Top,0x50); FIELD(DrawRect,Left,0x58); FIELD(DrawRect,Bottom,0x60); FIELD(DrawRect,Right,0x68);
// GameModeManagerClass, fields used at 14028ae40.
struct ModeManager { std::uint8_t Unknown[0x18]; std::uint32_t State; std::uint8_t Unknown1C[0x1c]; game::GameModeClass* Active; std::uint8_t Unknown40[8]; game::GameModeClass** Modes; std::int32_t Count; std::uint8_t Unknown54[0x5c]; std::uint8_t Transition; };
FIELD(ModeManager,State,0x18); FIELD(ModeManager,Active,0x38); FIELD(ModeManager,Modes,0x48); FIELD(ModeManager,Count,0x50); FIELD(ModeManager,Transition,0xb0);
// DynamicVectorRefClass<T*>: RTTI 14085b960/1408695d0/1408fea40.
struct RefVector { void* VTable; void** Items; std::int32_t Count; std::uint32_t CapacityFlags; };
FIELD(RefVector,Items,8); FIELD(RefVector,Count,0x10); FIELD(RefVector,CapacityFlags,0x14);
// IconComponentClass ctor 1403492e0; texture members populated by icon updates.
struct Icon { void* VTable; std::uint8_t Unknown8[0x68]; float Color[4]; std::uint8_t Unknown80[0x108]; void* Texture; std::uint8_t Unknown190[0x48]; void* Alternate; std::uint8_t Unknown1E0[0x48]; void* Highlight; };
FIELD(Icon,VTable,0); FIELD(Icon,Color,0x70); FIELD(Icon,Texture,0x188); FIELD(Icon,Alternate,0x1d8); FIELD(Icon,Highlight,0x228);
// 1403dd790 permits index 16: that entry aliases the pending/index bytes.
// Preserve this original edge case with overlapping named views.
struct SceneState { std::uint8_t Unknown[0x80]; std::uint8_t Pending; std::uint8_t Unknown81[3]; std::int32_t Index; };
FIELD(SceneState,Pending,0x80); FIELD(SceneState,Index,0x84);
struct SceneOwner { std::uint8_t Unknown[0x1040]; union { void* Scenes[17]; SceneState State; }; };
FIELD(SceneOwner,Scenes,0x1040); FIELD(SceneOwner,State,0x1040);
// HeroClashManagerClass ctor/list insertion 14056c790.
struct ClashNode { ClashNode* Next; ClashNode* Previous; void* Clash; };
FIELD(ClashNode,Next,0); FIELD(ClashNode,Clash,0x10);
struct ClashManager { void* VTable; ClashNode* Head; };
FIELD(ClashManager,Head,8);
struct ClashObject { std::uint8_t Unknown[0x3b4]; std::uint8_t InClash; };
FIELD(ClashObject,InClash,0x3b4);
// AIBudgetClass::BudgetedCategoryStruct ctor 140610a70, goal vector +68.
struct Category { std::uint8_t Unknown[0x68]; void** Goals; void** GoalsEnd; };
FIELD(Category,Goals,0x68); FIELD(Category,GoalsEnd,0x70);
struct CategoryNode { CategoryNode* Next; CategoryNode* Previous; std::uint64_t Key; Category* Value; };
FIELD(CategoryNode,Next,0); FIELD(CategoryNode,Value,0x18);
struct Budget { std::uint8_t Unknown[0x28]; foundation::IdentityMap Categories; };
FIELD(Budget,Categories,0x28);
// StunnableBehaviorClass: id 38 (140647160); owning GameObject at +28.
struct StunObject { std::uint8_t Unknown[0x3a0]; std::uint8_t Flags; };
FIELD(StunObject,Flags,0x3a0);
struct StunBehavior { std::uint8_t Unknown[0x28]; StunObject* Owner; };
FIELD(StunBehavior,Owner,0x28);
// MovementBlockStatus: script +28, SignalListener +30, wrappers +48/+50.
struct MovementStatus { std::uint8_t Unknown[0x28]; void* Script; std::uint8_t Listener[0x18]; void* Result; void* Destination; };
FIELD(MovementStatus,Script,0x28); FIELD(MovementStatus,Listener,0x30); FIELD(MovementStatus,Result,0x48); FIELD(MovementStatus,Destination,0x50);
// RefCountClass slots 0/1: LineSubClass, ModelClass, alD3dTexture,
// GameObjectWrapper and LuaScriptClass all use 1401f92b0/1401f92c0.
std::uint32_t Release(void* p) { return Slot<Ref>(p,1)(p); }
std::uint32_t AddRef(void* p) { return Slot<Ref>(p,0)(p); }
#undef FIELD
}

namespace leaf {
void* Construct_Line_Holder_OY(void* self,std::uint32_t kind) {
    auto* h=static_cast<LineHolder*>(self);
    h->Line=nullptr; h->Scene=nullptr; h->Attached=0; h->Model=nullptr;
    void* line=game_stl::Game_New(0x990);
    try {Construct_Line_Sub_NB(line,kind);}
    catch(...) {game_stl::Game_Delete(line,0x990);throw;}
    AddRef(line);h->Line=line;
    return self;
}
REIMPL_REPLACE(0x140046350,leaf::Construct_Line_Holder_OY);

bool Copy_2D_Texture_OY(void* self,void* destination) {
    // alD3dTexture slot 6: 2D 14018d9d0 and cube 140199300, uint32 type.
    if(!self || Slot<std::uint32_t(*)(void*)>(self,6)(self)!=0) return false;
    return alD3dTexture2D_Copy_Pixels_OV(self,destination);
}
REIMPL_REPLACE(0x14013e310,leaf::Copy_2D_Texture_OY);

std::uintptr_t Clone_Material_Shader_OY(void* self,std::int32_t index) {
    auto* mesh=static_cast<Mesh*>(self);
    void* old=mesh->Materials[index].Shader;
    // alShaderInstance slot 5: alD3dEffect 14017d070 (null),
    // alD3dEffectInstance 14018cbf0 (clone), both this-only pointer results.
    void* clone=Slot<void*(*)(void*)>(old,5)(old);
    auto* binding=mesh->Materials+index; // re-read array after the virtual call.
    old=binding->Shader;
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(clone);
    if(old!=clone) {
        if(old) result=Release(old);
        binding->Shader=clone;
        if(clone) result=AddRef(clone);
    }
    return result;
}
REIMPL_REPLACE(0x14014d4a0,leaf::Clone_Material_Shader_OY);



std::int32_t alD3dEffect_Set_Texture_OY(void* self,const char* parameter,void* texture) {
    auto* e=static_cast<Effect*>(self);
    using Set=std::int32_t(*)(void*,const char*,IDirect3DBaseTexture9*);
    void* native=e->Native;
    Set set=Slot<Set>(native,52); // ID3DXBaseEffect slot 52, SetTexture -> HRESULT.
    IDirect3DBaseTexture9* resource=nullptr;
    if(texture) {
        // alD3dTexture slot 7: 14018d9e0/140199310, native D3D texture.
        resource=Slot<IDirect3DBaseTexture9*(*)(void*)>(texture,7)(texture);
        native=e->Native; // original retains the old vtable, re-reads receiver.
    }
    return set(native,parameter,resource);
}
REIMPL_REPLACE(0x1401b0280,leaf::alD3dEffect_Set_Texture_OY);

std::uintptr_t GUIGadgetComboboxClass_Reset_OY(void* self) {
    auto* g=static_cast<Combo*>(self);
    // +e0 from 1401e8f60 -> GUIGadgetListboxClass (1401cad80).
    // Slot 12, 1401ce200, this only, integer residual return ignored.
    if(g->Listbox) Slot<Residual>(g->Listbox,12)(g->Listbox);
    using Color=std::uintptr_t(*)(void*,const float*);
    // TextureRectClass slot 5, 14026f7d0, float4 pointer; no XMM return.
    const auto* color=engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Gadget_Shade);
    Slot<Color>(&g->Left,5)(&g->Left,color);
    Slot<Color>(&g->Middle,5)(&g->Middle,color);
    auto result=Slot<Color>(&g->Right,5)(&g->Right,color);
    g->Active=0; return result;
}
REIMPL_REPLACE(0x1401e8340,leaf::GUIGadgetComboboxClass_Reset_OY);

std::uintptr_t GUIGadgetPushbuttonClass_Set_Opacity_OY(void* self,float alpha) {
    engine::ui::Set_Pushbutton_Opacity(self,alpha); return 0;
}
REIMPL_REPLACE(0x1401f00b0,leaf::GUIGadgetPushbuttonClass_Set_Opacity_OY);

std::uintptr_t GUIGadgetCheckboxClass_Reset_OY(void* self){engine::ui::Activate_Checkbox(self);return 0;}
REIMPL_REPLACE(0x1401f0b80,leaf::GUIGadgetCheckboxClass_Reset_OY);



std::uintptr_t Wait_For_Pending_OY(void* self,std::uint32_t timeout) {
    auto now=[] { return engine::timing::Clock_Ticks(); };
    const std::uint32_t start=now()-engine::timing::Clock_Origin();
    // 140226b30 is private in leaf_fp and defines only AL. CODEX_INDIRECT
    // rule 5 permits a uintptr_t carrier for call + return of residual RAX.
    // Keep that raw result on the predicate exit; the timeout exit defines EAX.
    auto pending=reimpl::original<std::uintptr_t(*)(const void*)>(0x140226b30);
    auto result=pending(self);
    while(static_cast<std::uint8_t>(result)!=0) {
        const auto elapsed=(now()-engine::timing::Clock_Origin())-start;
        if(elapsed>=timeout) return elapsed;
        (*reimpl::at<void(WINAPI*)(DWORD)>(reimpl::Import::KERNEL32_Sleep))(5);
        result=pending(self);
    }
    return result;
}
REIMPL_REPLACE(0x140223e40,leaf::Wait_For_Pending_OY);



std::uintptr_t SceneClass_Add_Model_OY(void* self,void* model) {
    auto* scene=static_cast<Scene*>(self); auto* m=static_cast<Model*>(model);
    if(Attach_Intrusive_Membership_BP(scene->Models,m?m->Membership:nullptr,1)) AddRef(m);
    // SceneClass slot 15, RtsSceneClass 1402734b0 -> alSimpleScene.
    void* renderer=Slot<void*(*)(void*)>(self,15)(self);
    auto add=Slot<std::uintptr_t(*)(void*,void*)>(renderer,21);
    void* renderable=static_cast<Model*>(model)->Renderable;
    // alSimpleScene slot 21, 1401b34a0, this/alRenderable*, residual RAX.
    return add(renderer,renderable);
}
REIMPL_REPLACE(0x140266c80,leaf::SceneClass_Add_Model_OY);

std::uintptr_t SceneClass_Remove_Model_OY(void* self,void* model) {
    if(!model) return 0;
    void* renderer=Slot<void*(*)(void*)>(self,15)(self);
    auto remove=Slot<std::uintptr_t(*)(void*,void*)>(renderer,22);
    void* renderable=static_cast<Model*>(model)->Renderable;
    // SceneClass slot 15 1402734b0, alSimpleScene slot 22 1401b3540.
    remove(renderer,renderable);
    void* removed=Detach_Intrusive_Membership_BP(static_cast<Scene*>(self)->Models,static_cast<Model*>(model)->Membership);
    return removed?Release(model):0;
}
REIMPL_REPLACE(0x140267c10,leaf::SceneClass_Remove_Model_OY);

std::uintptr_t DrawRectClass_Queue_OY(void* self) {
    auto* r=static_cast<DrawRect*>(self);
    // FillRectClass slot 11, 14026f3c0: this only, residual integer RAX.
    Slot<Residual>(r->Top,11)(r->Top); Slot<Residual>(r->Left,11)(r->Left);
    Slot<Residual>(r->Bottom,11)(r->Bottom); return Slot<Residual>(r->Right,11)(r->Right);
}
REIMPL_REPLACE(0x14026c960,leaf::DrawRectClass_Queue_OY);

bool Is_Tactical_Mode_Ready_OY(void* self) {
    auto* m=static_cast<ModeManager*>(self);
    if(m->Count && m->Active && (((m->State-1U)&0xfffffffcU)!=0 || m->State==3)) {
        // GameModeClass slot 28: Galactic/Land/Space 14017d070/14018ceb0/14018cec0.
        if(m->Modes[static_cast<std::int64_t>(m->Count)-1]->Get_Sub_Mode_Type()==game::SubGameModeType::Galactic) return false;
    }
    // GameModeClass slot 30: 14013b7d0 / 14017dc70, bool in AL.
    return m->Active && m->Active->Is_Tactical() && !m->Transition && m->State==0;
}
REIMPL_REPLACE(0x14028ae40,leaf::Is_Tactical_Mode_Ready_OY);

void DynamicVectorRefClass_Clear_OY(void* self) {
    auto* v=static_cast<RefVector*>(self);
    // GameObjectClass/GameObjectTypeClass/ParameterClass all RootClass slot 1,
    // reference-count release with this only; return ignored.
    for(std::int32_t i=0;i<v->Count;++i) Release(v->Items[i]);
    void* storage=v->Items;
    if(storage) {
        if(v->CapacityFlags&0x80000000U) {
            auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,storage);
        } else foundation::Deallocate(storage);
        v->CapacityFlags&=0x80000000U; v->Items=nullptr; v->Count=0;
    }
}
REIMPL_REPLACE(0x14029c770,leaf::DynamicVectorRefClass_Clear_OY);

std::uintptr_t IconComponentClass_Destroy_OY(void* self) {
    auto* icon=static_cast<Icon*>(self);
    engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::Icon);
    // alTexture / RefCountClass slot 1, 1401f92c0 (icon texture at +188,
    // same 50-byte texture descriptor at +1d8/+228; ctor 1403492e0).
    if(icon->Highlight){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(icon->Highlight));icon->Highlight=nullptr;}
    if(icon->Alternate){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(icon->Alternate));icon->Alternate=nullptr;}
    if(icon->Texture){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(icon->Texture));icon->Texture=nullptr;}
    engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::Base);

    return leaf::BaseComponent_Destroy_SF(self);
}
REIMPL_REPLACE(0x14034aed0,leaf::IconComponentClass_Destroy_OY);

std::uintptr_t Set_Behavior_Enabled_OY(void* self,std::int32_t id,std::uint8_t enabled) {
    // GameObjectClass slot 2, 140395ac0: (this,int32 interface id)->pointer.
    void* behavior=Slot<void*(*)(void*,std::int32_t)>(self,2)(self,id);
    if(!behavior) return 0;
    // BehaviorClass slots 23/24, 1404c30a0/b0 and overrides
    // 14058f6a0/600,14062b190/100,140630950/840,140630fb0/fa0,
    // 14054ac30. All this-only, heterogeneous/residual integer RAX.
    return Slot<Residual>(behavior,enabled?23:24)(behavior);
}
REIMPL_REPLACE(0x140393570,leaf::Set_Behavior_Enabled_OY);

std::uintptr_t Attach_Pending_Scene_OY(void* self) {
    auto* owner=static_cast<SceneOwner*>(self);
    if(!owner->State.Pending || static_cast<std::uint32_t>(owner->State.Index)>16) return 0;
    auto* mode=game::Active_Game_Mode(); if(!mode) return 0;
    if(mode->Get_Sub_Mode_Type()!=game::SubGameModeType::Galactic) return 0;
    // GameModeClass slot 32, Galactic 1404b2070 / Land,Space 1403b81a0:
    // this only, SceneClass*. SceneClass slot 6, 140267c10.
    void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
    Slot<std::uintptr_t(*)(void*,void*)>(scene,6)(scene,owner->Scenes[owner->State.Index]);
    Set_Flag_Pair(owner->Scenes[owner->State.Index],1);
    void* model=owner->Scenes[owner->State.Index];
    // 140264670 preserves its +48 load in RAX; its recovered C++ entry is void.
    auto result=reinterpret_cast<std::uintptr_t>(static_cast<Model*>(model)->Renderable);
    leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(model)),0);
    owner->State.Pending=0; return result;
}
REIMPL_REPLACE(0x1403dd790,leaf::Attach_Pending_Scene_OY);

void Dispatch_Story_Dialog_OY(void* value,std::uint32_t number) {
    // Recovered 14047e2c0 and both installed callbacks are void. Only the
    // query's low byte is observed; incidental original RAX is not a result.
    auto query=*engine::ui::Game_Callback_Field<std::uint32_t(*)()>(0x140b311e0);
    if(query && static_cast<std::uint8_t>(query())==0) {
        leaf::Clear_Entries_Delete_V_Entry(engine::ui::Command_Bar_At<void,0x140b27f60>());
        auto callback=*engine::ui::Game_Callback_Field<void(*)(void*,void*,const char*,std::int32_t)>(0x140b311d8);
        if(callback)callback(engine::story::Dialog_Cache_As<void>(),&engine::story::Dialog_Table(),static_cast<const char*>(value),static_cast<std::int32_t>(number));
        return;
    }
    auto fallback=*engine::ui::Game_Callback_Field<void(*)()>(0x140b311e8);
    if(fallback)fallback();
}
REIMPL_REPLACE(0x14047e2c0,leaf::Dispatch_Story_Dialog_OY);

std::uintptr_t HeroClashManagerClass_Remove_Object_OY(void* self,void* object) {
    if(!static_cast<ClashObject*>(object)->InClash) return 0;
    auto* manager=static_cast<ClashManager*>(self);
    auto* node=manager->Head->Next;
    while(node!=manager->Head) {
        void* clash=node->Clash;
        // HeroClashInterface slot 3: ActionDriven 1406ab490 / Melee
        // 1406ac920, (this,GameObject*) -> bool. Slot 5: 1406ab4d0 /
        // 1406ac940, same parameters, heterogeneous/residual integer RAX.
        if(clash && Slot<bool(*)(void*,void*)>(clash,3)(clash,object))
            return Slot<std::uintptr_t(*)(void*,void*)>(clash,5)(clash,object);
        node=node->Next;
    }
    return 0;
}
REIMPL_REPLACE(0x14056c4c0,leaf::HeroClashManagerClass_Remove_Object_OY);

std::uintptr_t AIBudgetClass_Clear_Categories_OY(void* self) {
    auto* budget=static_cast<Budget*>(self);
    for(auto* node=reinterpret_cast<CategoryNode*>(budget->Categories.sentinel->next);node!=reinterpret_cast<CategoryNode*>(budget->Categories.sentinel);node=node->Next) {
        auto* category=node->Value;
        for(auto** goal=category->Goals;goal!=category->GoalsEnd;++goal) {
            // BudgetedGoalStruct slot 0, 140610ce0, (this,delete flags)->this.
            if(*goal) Slot<Delete>(*goal,0)(*goal,1);
            category=node->Value;
        }
        // BudgetedCategoryStruct slot 0, 140610c50, same deleting ABI.
        if(category) Slot<Delete>(category,0)(category,1);
    }
    // Every nonempty path in 1400db9f0 returns the sentinel in RAX;
    // the empty path leaves incoming RAX unspecified (indirect brief rule 5).
    const bool had_entries=budget->Categories.count!=0;
    foundation::clear_identity_map(&budget->Categories);
    return had_entries?reinterpret_cast<std::uintptr_t>(budget->Categories.sentinel):0;
}
REIMPL_REPLACE(0x140615680,leaf::AIBudgetClass_Clear_Categories_OY);

std::uintptr_t StunnableBehaviorClass_Clear_Flag_OY(void* self) {
    auto* b=static_cast<StunBehavior*>(self);
    const auto flags=b->Owner->Flags;
    if(!(flags&0x10)) return flags;
    b->Owner->Flags=flags&0xef;
    auto* ids=reimpl::at<std::int32_t>(0x1408b38f0);
    for(std::size_t i=0;i<4;++i) {
        // GameObjectClass slot 2, 140395ac0, then BehaviorClass slot 23
        // 1404c30a0 (and this-only overrides listed above).
        void* behavior=Slot<void*(*)(void*,std::int32_t)>(b->Owner,2)(b->Owner,ids[i]);
        if(behavior) Slot<Residual>(behavior,23)(behavior);
    }
    // StunnableBehaviorClass slot 24, 1404c30b0: this only, uint32 counter.
    return Slot<std::uint32_t(*)(void*)>(self,24)(self);
}
REIMPL_REPLACE(0x140647170,leaf::StunnableBehaviorClass_Clear_Flag_OY);

void* MovementBlockStatus_Delete_OY(void* self,std::uint32_t flags) {
    return engine::lua::Delete_Movement_Status(self,flags);
}
REIMPL_REPLACE(0x1406aeb70,leaf::MovementBlockStatus_Delete_OY);
} // namespace leaf
