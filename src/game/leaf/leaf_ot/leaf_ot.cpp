#include "game/config/perception.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/lua_api.hpp"
#include "game/modes/manager.hpp"
#include "game/render/texture_rect.hpp"
// Indirect-call recovery group ot. Original method names are unknown unless RTTI names them.
#include "core/hook.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
// RefCountClass slots 0/1: 1401f92b0 / 1401f92c0 both return a count in EAX.
// TextureClass, TextureRectClass+40, DebugContextStruct, TaskForceDefinitionClass
// and AIBuildTaskClass+30 all use these exact implementations (virtual_methods.tsv).
std::uint32_t Add_Reference(void* object) { return Slot<std::uint32_t(*)(void*)>(object,0)(object); }
std::uint32_t Release_Reference(void* object) { return Slot<std::uint32_t(*)(void*)>(object,1)(object); }
// TextureRectClass (14025ff10 constructs the +40 RefCountClass subobject).
struct TextureRectReference { std::uint8_t Unknown00[0x40]; void* ReferenceVTable; };
static_assert(offsetof(TextureRectReference,ReferenceVTable)==0x40);
// CommandBar's 32-byte overlay record, constructed and populated by 14003ed90.
struct OverlayRecord { void* Target; TextureRectReference* Rectangle; std::uint32_t Countdown; std::uint32_t BlinkCountdown; std::uint8_t Blink; std::uint8_t Unknown19[7]; };
static_assert(offsetof(OverlayRecord,Target)==0);
static_assert(offsetof(OverlayRecord,Rectangle)==8);
static_assert(offsetof(OverlayRecord,Countdown)==0x10);
static_assert(offsetof(OverlayRecord,BlinkCountdown)==0x14);
static_assert(offsetof(OverlayRecord,Blink)==0x18);
static_assert(sizeof(OverlayRecord)==0x20);
// LuaVar's runtime type chain: LuaUserVar slot 4 -> 140245780; LuaScriptClass
// slot 4 -> 140245770. Lua userdata extraction is performed by 1407b9da0.
struct TypeInfo { const void* Name; TypeInfo* Base; };
static_assert(offsetof(TypeInfo,Base)==8);
struct LuaUserValue { void* VTable; std::uint8_t Unknown08[0x10]; void* NativeObject; };
static_assert(offsetof(LuaUserValue,NativeObject)==0x18);
// TextureRectClass, constructor 14025ff10: game string +50, reload flag +70,
// TextureClass from 14025e990 at +78. The string uses MSVC SSO capacity 15.
struct TextureRectReload {
    std::uint8_t Unknown00[0x50];
    union { char InlineName[16]; const char* HeapName; } Name;
    std::uint64_t NameLength, NameCapacity;
    std::uint8_t Reload; std::uint8_t Unknown71[7]; void* Texture;
};
static_assert(offsetof(TextureRectReload,Name)==0x50);
static_assert(offsetof(TextureRectReload,NameLength)==0x60);
static_assert(offsetof(TextureRectReload,NameCapacity)==0x68);
static_assert(offsetof(TextureRectReload,Reload)==0x70);
static_assert(offsetof(TextureRectReload,Texture)==0x78);
struct CommandBarState { std::uint8_t Unknown00[0x20b4]; std::int32_t Selection; std::uintptr_t Context; std::uint8_t Unknown20c0[0x5c]; std::uint32_t Mode; };
static_assert(offsetof(CommandBarState,Selection)==0x20b4);
static_assert(offsetof(CommandBarState,Context)==0x20b8);
static_assert(offsetof(CommandBarState,Mode)==0x211c);
// GameObjectClass and its type/data-pack fields, evidenced by 14039a390,
// 14039a540, 14042d7b0 and shared game_object.hpp.
struct ObjectType { std::uint8_t Unknown00[0xd1]; std::uint8_t Mobile; };
static_assert(offsetof(ObjectType,Mobile)==0xd1);
struct ObjectState { std::uint8_t Unknown00[0x2b3]; std::uint8_t Moving; };
static_assert(offsetof(ObjectState,Moving)==0x2b3);
struct GameObjectView {
    std::uint8_t Unknown00[0x78]; float Position[3];
    std::uint8_t Unknown84[0x24]; ObjectState* State;
    std::uint8_t Unknownb0[0x1e8]; ObjectType* Type;
    std::uint8_t Unknown2a0[0x93]; std::uint8_t LocomotorIndex;
    std::uint8_t Unknown334[7]; std::uint8_t TargetingIndex;
    std::uint8_t Unknown33c[0xc]; std::uint8_t TransportedIndex;
    std::uint8_t Unknown349[0x6b]; std::uint8_t HeroClashEnabled;
};
static_assert(offsetof(GameObjectView,Position)==0x78);
static_assert(offsetof(GameObjectView,State)==0xa8);
static_assert(offsetof(GameObjectView,Type)==0x298);
static_assert(offsetof(GameObjectView,LocomotorIndex)==0x333);
static_assert(offsetof(GameObjectView,TargetingIndex)==0x33b);
static_assert(offsetof(GameObjectView,TransportedIndex)==0x348);
static_assert(offsetof(GameObjectView,HeroClashEnabled)==0x3b4);
// GameModeClass: active global 140b15418, constructors in 14035ad70.
// Slot 28 -> 14017d070/14018ceb0/14018cec0 (EAX 0/1/2, only self).
std::int32_t Mode_Type(void* mode) { return Slot<std::int32_t(*)(void*)>(mode,28)(mode); }
// LightEffectDataPackClass owns the reference at +38. 14038cd10 fills it
// from alTerrainShadowBlob constructor 14012f3e0 (primary slots 0/1
// -> 1401f92b0/1401f92c0); 1403a5630 removes it from the mode scene first.
struct ReferencePack { std::uint8_t Unknown00[0x38]; void* Reference; };
static_assert(offsetof(ReferencePack,Reference)==0x38);
struct ReferenceOwner { std::uint8_t Unknown00[0x1a8]; ReferencePack* Pack; };
static_assert(offsetof(ReferenceOwner,Pack)==0x1a8);
struct ModeReferences { std::uint8_t Unknown00[0x338]; void* References; };
static_assert(offsetof(ModeReferences,References)==0x338);
// LocomotorCommonClass: owner at +28; slot 94 receives the 16-byte local
// rotation result. Implementations: 14001fa90, 1405ade20, 140620710, 14062d400.
struct LocomotorOwner { std::uint8_t Unknown00[0x28]; GameObjectView* Owner; };
static_assert(offsetof(LocomotorOwner,Owner)==0x28);
// AIBuildTaskClass: its RefCountClass subobject is +30 (virtual_methods.tsv).
struct BuildTaskReference { std::uint8_t Unknown00[0x30]; void* ReferenceVTable; };
static_assert(offsetof(BuildTaskReference,ReferenceVTable)==0x30);
struct SpeedValue { std::uint8_t Unknown00[0x58]; float Value; };
static_assert(offsetof(SpeedValue,Value)==0x58);
// TaskForceClass: +e8 is TaskForceDefinitionClass, found by 14066f010 during
// 1405fd470 load. Constructor 14066f5d0 installs vtable 1408b4ad0.
struct TaskForceDefinition { std::uint8_t Unknown00[0xe8]; void* Definition; std::uintptr_t Context; };
static_assert(offsetof(TaskForceDefinition,Definition)==0xe8);
static_assert(offsetof(TaskForceDefinition,Context)==0xf0);
// Perceptual evaluators: exact primary/reference/listener vtable offsets are
// set by the original constructors and these factory bodies.
struct EvaluatorTables { void* Primary; std::uint8_t Unknown08[0x10]; void* Reference; std::uint8_t Unknown20[0x68]; void* Listener; };
static_assert(offsetof(EvaluatorTables,Primary)==0);
static_assert(offsetof(EvaluatorTables,Reference)==0x18);
static_assert(offsetof(EvaluatorTables,Listener)==0x88);
}

namespace leaf {
void* Assign_Overlay_Record_OT(void* destination, const void* source) {
    auto* out=static_cast<OverlayRecord*>(destination); auto* in=static_cast<const OverlayRecord*>(source);
    out->Target=in->Target;
    if(out->Rectangle!=in->Rectangle) {
        if(out->Rectangle) Release_Reference(&out->Rectangle->ReferenceVTable);
        out->Rectangle=in->Rectangle;
        if(out->Rectangle) Add_Reference(&out->Rectangle->ReferenceVTable);
    }
    out->Countdown=in->Countdown; out->BlinkCountdown=in->BlinkCountdown; out->Blink=in->Blink;
    return destination;
}
REIMPL_REPLACE(0x140046bd0,leaf::Assign_Overlay_Record_OT);

std::uint32_t Lua_Userdata_Clear_Native_OT(void* state) {
    auto** holder=static_cast<LuaUserValue**>(lua_touserdata(static_cast<lua50::lua_State*>(state),1));
    if(*holder) {
        // LuaVar/LuaUserVar slot 4: runtime type descriptor, e.g. 140245780.
        auto* type=Slot<TypeInfo*(*)(void*)>(*holder,4)(*holder);
        while(type && !engine::lua::Type_Matches(type,0x140a157a0)) type=type->Base;
        if(type) {
            (*holder)->NativeObject=nullptr;
            if(*holder) { Release_Reference(*holder); *holder=nullptr; }
        }
    }
    return 0;
}
REIMPL_REPLACE(0x14024a7f0,leaf::Lua_Userdata_Clear_Native_OT);

void* Copy_Reference_Pointers_OT(void* first, void* last, void* destination) {
    // 140253700 constructs DebugContextStruct values for 140250830; 1406006b0
    // also uses this instantiation for LuaVar-derived values. All use RefCountClass.
    auto** source=static_cast<void**>(first); auto** end=static_cast<void**>(last); auto** out=static_cast<void**>(destination);
    for(;source!=end;++source,++out) {
        if(*out!=*source) {
            if(*out) Release_Reference(*out);
            *out=*source;
            if(*out) Add_Reference(*out);
        }
    }
    return out;
}
REIMPL_REPLACE(0x1402509f0,leaf::Copy_Reference_Pointers_OT);

std::uintptr_t TextureRectClass_Reload_OT(void* object) {
    return engine::graphics::Reload_Texture_Rect(object);
}
REIMPL_REPLACE(0x1402605d0,leaf::TextureRectClass_Reload_OT);

std::uintptr_t CommandBar_Set_Selection_OT(void* object, std::int32_t selection, std::uintptr_t context) {
    auto* self=static_cast<CommandBarState*>(object);
    if(self->Mode-2u>1u) { selection=0; context=0; }
    self->Selection=selection; self->Context=context;
    void* component=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x210));
    if(!component) return 0;
    // BaseComponentClass slot 15: 14034cda0; Shell override 14034cdb0.
    // Both take (this, byte enabled); pass the residual RAX through (rule 5).
    return Slot<std::uintptr_t(*)(void*,std::uint8_t)>(component,15)(component,selection==0?1:0);
}
REIMPL_REPLACE(0x140307860,leaf::CommandBar_Set_Selection_OT);




bool GameObject_Shares_Hero_Clash_OT(void* object, void* other) {
    if(!other || !static_cast<GameObjectView*>(object)->HeroClashEnabled || !static_cast<GameObjectView*>(other)->HeroClashEnabled) return false;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 66 -> Land 1403b7f30, others 14017d070; self -> pointer.
    void* manager=Slot<void*(*)(void*)>(mode,66)(mode);
    if(!manager) return false;
    void* clash=HeroClashManager_Find_Object_NS(manager,object);
    // HeroClashInterface slot 3: ActionDriven 1406ab490, Melee 1406ac920;
    // both (this, GameObjectClass*) -> AL boolean.
    return clash && Slot<bool(*)(void*,void*)>(clash,3)(clash,other);
}
REIMPL_REPLACE(0x14039a540,leaf::GameObject_Shares_Hero_Clash_OT);

std::uintptr_t GameObject_Remove_Mode_Reference_OT(void* object) {
    auto* self=static_cast<ReferenceOwner*>(object);
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    std::int32_t kind;
    if(mode) { kind=Mode_Type(mode); mode=*engine::modes::Manager_Field<void*,0x38>(); }
    else kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind!=1) return static_cast<std::uint32_t>(kind);
    auto* pack=self->Pack;
    if(!pack) return 0;
    if(!pack->Reference) return reinterpret_cast<std::uintptr_t>(pack);
    std::uintptr_t result=Remove_Reference_NT(static_cast<ModeReferences*>(mode)->References,pack->Reference);
    pack=self->Pack;
    if(pack->Reference) { result=Release_Reference(pack->Reference); pack->Reference=nullptr; }
    return result;
}
REIMPL_REPLACE(0x1403a5630,leaf::GameObject_Remove_Mode_Reference_OT);

std::uintptr_t LocomotorCommonClass_Face_Object_OT(void* object, void* target) {
    auto* self=static_cast<LocomotorOwner*>(object); auto* other=static_cast<GameObjectView*>(target);
    if(!self->Owner || !other) return 0;
    if(other->TransportedIndex!=0xff && self->Owner->TargetingIndex!=0xff) {
        void* transport=Slot<void*(*)(void*,std::int32_t)>(self->Owner,2)(self->Owner,9);
        if(transport) { void* resolved=Resolve_Transport_Target_NY(transport,other); if(resolved) other=static_cast<GameObjectView*>(resolved); }
    }
    // Original local spans rsp+20..+30: retain all 16 bytes for the callee.
    float rotation[4];
    Direction_To_Euler_BV(rotation,self->Owner->Position,other->Position);
    // LocomotorCommonClass slot 94: 14001fa90 / 1405ade20 / 140620710 /
    // 14062d400 accept (this, rotation pointer). RAX is passed through (rule 5).
    return Slot<std::uintptr_t(*)(void*,const void*)>(object,94)(object,rotation);
}
REIMPL_REPLACE(0x14042d7b0,leaf::LocomotorCommonClass_Face_Object_OT);

void* Copy_Build_Task_Pointers_OT(void* first, void* last, void* destination) {
    // 14064aec0 passes its AIBuildTaskClass to caller 1404d4ee0.
    auto** source=static_cast<BuildTaskReference**>(first); auto** end=static_cast<BuildTaskReference**>(last); auto** out=static_cast<BuildTaskReference**>(destination);
    for(;source!=end;++source,++out) {
        if(*out!=*source) {
            if(*out) Release_Reference(&(*out)->ReferenceVTable);
            *out=*source;
            if(*out) Add_Reference(&(*out)->ReferenceVTable);
        }
    }
    return out;
}
REIMPL_REPLACE(0x1404d10f0,leaf::Copy_Build_Task_Pointers_OT);

float Get_Mode_Scaled_Value_OT(void* object) {
    float value=static_cast<SpeedValue*>(object)->Value;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(mode) {
        if(Mode_Type(mode)==1) return value * engine::config::Current_Perception_Configuration().Object_Max_Health_Multiplier_Land;
        mode=*engine::modes::Manager_Field<void*,0x38>();
        const auto kind=mode?Mode_Type(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(kind==2) value=value * engine::config::Current_Perception_Configuration().Object_Max_Health_Multiplier_Space;
    }
    return value;
}
REIMPL_REPLACE(0x140540070,leaf::Get_Mode_Scaled_Value_OT);

std::uintptr_t Object_Targeting_Query_OT(void* object, void* other, std::uintptr_t context) {
    if(!object || !other) return 0;
    void* transport=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,9);
    if(!transport) return 0;
    // Interface ID 9 is TargetingBehaviorClass (slot 3 -> 14062ed50).
    // TargetingBehaviorClass and TeamTargetingBehaviorClass slot 44 both map
    // to 140567b40: (self, target, context), returning the call's RAX (rule 5).
    return Slot<std::uintptr_t(*)(void*,void*,std::uintptr_t)>(transport,44)(transport,other,context);
}
REIMPL_REPLACE(0x140567350,leaf::Object_Targeting_Query_OT);

std::uintptr_t TaskForceClass_Set_Definition_OT(void* object, void* definition, std::uintptr_t context) {
    auto* self=static_cast<TaskForceDefinition*>(object); std::uintptr_t result=0;
    if(self->Definition!=definition) {
        if(self->Definition) result=Release_Reference(self->Definition);
        self->Definition=definition;
        if(definition) result=Add_Reference(definition);
    }
    self->Context=context;
    return result;
}
REIMPL_REPLACE(0x1405fd2c0,leaf::TaskForceClass_Set_Definition_OT);

void* Create_Space_Location_Evaluator_OT() {return engine::ai::New_Space_Location_Evaluator();}
REIMPL_REPLACE(0x1406d1d00,leaf::Create_Space_Location_Evaluator_OT);

void* Create_Space_Ship_Evaluator_OT(void* owner, void* target) {
    if(!owner || !target) return nullptr;
    void* object=game_stl::Game_New(0x1f0);
    if(object) {
        // The constructor forwards r8/r9 through static templates, but the actual
        // chain 7320d0 -> 730580 -> 6d7e50 -> 64c900 reads only self and owner.
        object=Construct_Space_Ship_Evaluator_KN(object,owner,0,0);
    }
    // SpaceShipPerceptualEvaluatorClass slots 8/9 -> 1406d2990/1406d3220.
    // Slot 8 takes self; slot 9 forwards (self, target) to 140731f80.
    Slot<std::uintptr_t(*)(void*)>(object,8)(object);
    Slot<std::uintptr_t(*)(void*,void*)>(object,9)(object,target);
    return object;
}
REIMPL_REPLACE(0x1406d27f0,leaf::Create_Space_Ship_Evaluator_OT);

void* Create_Space_Game_Evaluator_OT() {
    void* object=game_stl::Game_New(0x88);
    if(object) {
        game::Construct_Perceptual_Evaluator(object);
        engine::ai::Install_Space_Game_Evaluator_Tables(object);
    }
    // SpaceGamePerceptualEvaluatorClass slot 8 -> 140738010, self only.
    Slot<bool(*)(void*)>(object,8)(object);
    return object;
}
REIMPL_REPLACE(0x1406d3690,leaf::Create_Space_Game_Evaluator_OT);
}
