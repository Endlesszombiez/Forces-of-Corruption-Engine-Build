#include "game/behaviors/locomotor_runtime.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/ui/menu_state.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/config/game_constants.hpp"
#include "game/render/scene2d.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_sync.hpp"
#include <mutex>
#include "game/platform/steam_lifecycle.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/font_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/anim/skeleton.hpp"
// Original names unknown unless identified by RTTI; layouts follow the named instruction offsets.
#include "core/hook.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/anim/animation_math.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
template<class F> F Slot(void* p, std::size_t n) { return reinterpret_cast<F>((*static_cast<void***>(p))[n]); }
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct Affine { float Cells[12]; };
static_assert(sizeof(Affine)==0x30);
struct Matrix4 { float Cells[16]; };
static_assert(sizeof(Matrix4)==0x40);
struct Ref { void** Vtable; };
struct ParentRef { std::uint8_t Pad[0xb8]; void* Parent; };
FIELD(ParentRef,Parent,0xb8);
struct RenderNode { std::uint8_t Pad[0x2a0]; void* Transform; };
FIELD(RenderNode,Transform,0x2a0);
struct Mode { void** Vtable; std::uint8_t Pad08[0x10]; void* Objects; std::uint8_t Pad20[0x70]; void* Camera; };
FIELD(Mode,Objects,0x18); FIELD(Mode,Camera,0x90);
struct ObjectList { void* Vtable; void** Data; std::int32_t Count; };
FIELD(ObjectList,Data,8); FIELD(ObjectList,Count,0x10);
struct NameRecord { std::uint8_t Pad[0xf8]; char Name[1]; };
FIELD(NameRecord,Name,0xf8);
struct CameraReward { std::uint8_t Pad[0x40]; float Position[3]; std::uint8_t Pad4c[4]; game_stl::String Name; game_stl::String Offset; };
FIELD(CameraReward,Position,0x40); FIELD(CameraReward,Name,0x50); FIELD(CameraReward,Offset,0x70);
struct TransformObject { void** Vtable; std::uint8_t Pad08[0x29]; std::uint8_t Flags; std::uint8_t Pad32[6]; Affine Base; Affine Relative; };
FIELD(TransformObject,Flags,0x31); FIELD(TransformObject,Base,0x38); FIELD(TransformObject,Relative,0x68);
struct Record30 { std::uint8_t Bytes[0x30]; };
// ModelClass, RTTI 0x140859718; constructor 0x140263760.
struct Model { void* Vtable; std::uint32_t RefCount; std::uint8_t Pad0c[4]; void* SecondaryVtable; void* Owner; std::uint32_t Parameters[8]; std::uint32_t Type; std::uint8_t Pad44[4]; void* Render; void* Context; std::uint32_t Position[3]; std::uint8_t Pad64[4]; void* Field68; void* Field70; std::uint32_t Values78[4]; std::int32_t Index; std::uint8_t Flag; std::uint8_t Pad8d[3]; void* Field90; std::uint32_t Field98; float Extent[3]; std::int64_t Invalid; void* Shared; Record30 Animation[3]; std::uint32_t State; };
FIELD(Model,RefCount,8); FIELD(Model,SecondaryVtable,0x10); FIELD(Model,Owner,0x18); FIELD(Model,Parameters,0x20); FIELD(Model,Type,0x40); FIELD(Model,Render,0x48); FIELD(Model,Context,0x50); FIELD(Model,Position,0x58); FIELD(Model,Field68,0x68); FIELD(Model,Field70,0x70); FIELD(Model,Values78,0x78); FIELD(Model,Index,0x88); FIELD(Model,Flag,0x8c); FIELD(Model,Field90,0x90); FIELD(Model,Field98,0x98); FIELD(Model,Extent,0x9c); FIELD(Model,Invalid,0xa8); FIELD(Model,Shared,0xb0); FIELD(Model,Animation,0xb8); FIELD(Model,State,0x148);
struct FlagOwner { std::uint8_t Pad[0x3e0]; std::uint8_t Flags; };
FIELD(FlagOwner,Flags,0x3e0);
struct CallbackTable { void* Unused[2]; std::uintptr_t Callback; };
FIELD(CallbackTable,Callback,0x10);
struct CallbackNode { std::uint8_t Pad[0x80]; FlagOwner* Owner; void* Parent; std::uint8_t Pad90[8]; CallbackTable* Callbacks; std::uint8_t Pada0[0x20]; std::uint8_t Flags; std::uint8_t Padc1[0x52f]; std::uint32_t Kind; };
FIELD(CallbackNode,Owner,0x80); FIELD(CallbackNode,Parent,0x88); FIELD(CallbackNode,Callbacks,0x98); FIELD(CallbackNode,Flags,0xc0); FIELD(CallbackNode,Kind,0x5f0);
struct Fade { std::uint8_t Enabled; std::uint8_t Pad01; std::uint8_t Active; std::uint8_t Pad03; float Start; float End; std::uint8_t Flags[2]; std::uint8_t Pad0e[0x1a]; void* Lists; std::uint8_t Pad30[8]; void* Primitive; };
FIELD(Fade,Active,2); FIELD(Fade,Start,4); FIELD(Fade,End,8); FIELD(Fade,Flags,0xc); FIELD(Fade,Lists,0x28); FIELD(Fade,Primitive,0x38);
struct StoryEvent { std::uint8_t Pad[0x360]; game_stl::Vector<game_stl::String> Strings; game_stl::String Name; };
FIELD(StoryEvent,Strings,0x360); FIELD(StoryEvent,Name,0x378);
struct SteamContext { void* Client; void* User; std::uint8_t Pad10[0x30]; void* Matchmaking; };
FIELD(SteamContext,User,8); FIELD(SteamContext,Matchmaking,0x40);
struct PlayerRecord { std::uint8_t Pad[0x68]; std::uint64_t SteamId; std::uint8_t Pad70[0x30]; std::uint32_t Id; std::uint8_t Pada4[0x134]; };
FIELD(PlayerRecord,SteamId,0x68); FIELD(PlayerRecord,Id,0xa0); static_assert(sizeof(PlayerRecord)==0x1d8);
struct PlayerOwner { std::uint8_t Pad[0x2d0]; game_stl::Vector<PlayerRecord> Players; };
FIELD(PlayerOwner,Players,0x2d0);
struct BehaviorStorage { void* Primary; void* RefVtable; void* RefState; void* ListenerVtable; void* ListenerState; void* Owner; std::uint64_t State[2]; };
static_assert(sizeof(BehaviorStorage)==0x40); FIELD(BehaviorStorage,RefVtable,8); FIELD(BehaviorStorage,ListenerVtable,0x18);
struct ReachTable { std::uint8_t* Bits; void* Other; };
static_assert(sizeof(ReachTable)==0x10);
struct Reachability { std::uint8_t Pad[0x128]; ReachTable Tables[11]; };
FIELD(Reachability,Tables,0x128);
struct Zone { std::uint8_t Pad[0x150]; std::int32_t Bit; };
FIELD(Zone,Bit,0x150);
struct PersistentNode { PersistentNode* Next; PersistentNode* Prev; };
struct PersistentMap { void* Vtable; PersistentNode* Head; std::uint64_t Count; PersistentNode** FirstBucket; PersistentNode** LastBucket; void* Capacity; std::uint64_t Mask; std::uint64_t Buckets; };
FIELD(PersistentMap,Head,8); FIELD(PersistentMap,Count,0x10); FIELD(PersistentMap,FirstBucket,0x18); FIELD(PersistentMap,LastBucket,0x20); FIELD(PersistentMap,Buckets,0x38);
struct Table { void* Vtable; void* Storage; std::uint8_t Pad10[4]; std::uint32_t Count; };
FIELD(Table,Storage,8); FIELD(Table,Count,0x14);
struct TablesOwner { std::uint8_t Pad[8]; Table* First; std::uint8_t Pad10[0x28]; Table* Second; };
FIELD(TablesOwner,First,8); FIELD(TablesOwner,Second,0x38);
struct StringPair { game_stl::String First; std::uint8_t Pad20[8]; game_stl::String Second; void* Shared; };
FIELD(StringPair,Second,0x28); FIELD(StringPair,Shared,0x48);
struct TypeQuery { std::uint8_t Pad[0x20]; void* Key; };
FIELD(TypeQuery,Key,0x20);
struct LookupOwner { std::uint8_t Pad[0x40]; std::uint8_t Map[0x40]; };
FIELD(LookupOwner,Map,0x40);
struct IdNode { std::uint8_t Pad[0x20]; std::uint32_t* Ids; };
FIELD(IdNode,Ids,0x20);
struct Terrain { std::uint8_t Pad[0x80]; std::uint8_t Dirty; std::uint8_t Pad81[0x57]; void* Child; std::uint8_t Pade0[0x44]; std::uint8_t Refresh; };
FIELD(Terrain,Dirty,0x80); FIELD(Terrain,Child,0xd8); FIELD(Terrain,Refresh,0x124);
struct SharedRecord { std::uint64_t Key; std::uint32_t Values[12]; std::uint8_t Flags[4]; std::uint8_t Pad3c[4]; void* Shared; std::uint8_t Flag48; };
FIELD(SharedRecord,Values,8); FIELD(SharedRecord,Flags,0x38); FIELD(SharedRecord,Shared,0x40); FIELD(SharedRecord,Flag48,0x48);
struct SignalTarget { void** Vtable; std::uint8_t Pad08[0x20]; std::uint8_t Signal[0x10]; std::uint8_t Pad38[0x20]; void* Required; std::uint8_t Pad60[0xc1]; std::uint8_t Disabled; };
FIELD(SignalTarget,Signal,0x28); FIELD(SignalTarget,Required,0x58); FIELD(SignalTarget,Disabled,0x121);
struct SignalOwner { std::uint8_t Pad[0x28]; std::uint8_t Listener[0x10]; SignalTarget* Target; void* Shared; };
FIELD(SignalOwner,Listener,0x28); FIELD(SignalOwner,Target,0x38); FIELD(SignalOwner,Shared,0x40);
struct Context58 { std::uint8_t Pad[0x58]; void* Owner; };
FIELD(Context58,Owner,0x58);
struct Owner40 { std::uint8_t Pad[0x40]; void* Object; };
FIELD(Owner40,Object,0x40);
struct EmbeddedRef { std::uint8_t Pad[0x30]; Ref Shared; };
FIELD(EmbeddedRef,Shared,0x30);
struct References { std::uint8_t Pad[0x32]; std::uint16_t Flags; std::uint8_t Flag; std::uint8_t Pad35[0x26b]; void* Members[4]; std::uint8_t Pad2c0[8]; void** Data; std::int32_t Count; };
FIELD(References,Flags,0x32); FIELD(References,Flag,0x34); FIELD(References,Members,0x2a0); FIELD(References,Data,0x2c8); FIELD(References,Count,0x2d0);
struct MaskRecord { std::int32_t Index; std::uint8_t Pad04[4]; std::uint64_t Fields[9]; std::uint32_t Count; std::uint16_t Flags; };
FIELD(MaskRecord,Fields,8); FIELD(MaskRecord,Count,0x50); FIELD(MaskRecord,Flags,0x54); static_assert(sizeof(MaskRecord)==0x58);
struct MaskObject { std::uint8_t Pad[0x38]; std::uint8_t Signal[0x18]; std::uint32_t Key; std::uint8_t Pad54[0x34c]; std::uint8_t Flags; };
FIELD(MaskObject,Signal,0x38); FIELD(MaskObject,Key,0x50); FIELD(MaskObject,Flags,0x3a0);
struct MaskOwner { std::uint8_t Pad[0x10]; std::uint8_t Map[0x40]; };
FIELD(MaskOwner,Map,0x10);
struct MaskInsert { std::uint32_t Key; std::uint8_t Pad[4]; MaskRecord* Value; };
FIELD(MaskInsert,Value,8);
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad1a[6]; std::uint64_t Handle; };
FIELD(TreeNode,Left,0); FIELD(TreeNode,Parent,8); FIELD(TreeNode,Right,0x10); FIELD(TreeNode,Nil,0x19); FIELD(TreeNode,Handle,0x20);
struct SteamOwner { std::uint8_t Pad[0x10]; TreeNode* Head; std::uint8_t Pad18[0x20]; void* Shared; };
FIELD(SteamOwner,Head,0x10); FIELD(SteamOwner,Shared,0x38);
// alSkeletonConstants, RTTI 0x140819550, 0x90-byte deleting destructor.
struct Skeleton { void* Vtable; std::uint8_t Pad08[0x10]; game_stl::Vector<game_stl::String> Names; game_stl::Vector<std::uint16_t> Indices; game_stl::Vector<std::uint32_t> Values; game_stl::Vector<Affine> Transforms[2]; };
FIELD(Skeleton,Names,0x18); FIELD(Skeleton,Indices,0x30); FIELD(Skeleton,Values,0x48); FIELD(Skeleton,Transforms,0x60); static_assert(sizeof(Skeleton)==0x90);
#undef FIELD
}

namespace leaf {
// Rule 7: caller 0x140457435 ignores RAX; no vtable/callback pointer entry.
void Position_Story_Camera_RG(void* self) {
    auto* s=static_cast<CameraReward*>(self); float position[3]={0,0,0};
    if (!s->Name.Size) std::memcpy(position,s->Position,12);
    else {
        auto* type=static_cast<NameRecord*>(Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),s->Name.c_str()));
        auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();
        auto* list=static_cast<ObjectList*>(Collect_Objects_Of_Type_BQ(mode->Objects,type,nullptr));
        if (!list->Count) Story_Log_Printf_NL("STORY REWARD - Unable to find object %s\015\012",type->Name);
        else {
            auto* node=static_cast<RenderNode*>(list->Data[0]);
            // signature from call site 0x140461136: RCX receiver, full RAX matrix pointer result; slot 7.
            const auto* matrix=Slot<const Affine*(*)(void*)>(node->Transform,7)(node->Transform);
            position[0]=matrix->Cells[3]; position[1]=matrix->Cells[7]; position[2]=matrix->Cells[11];
        }
    }
    if(s->Offset.Size) {
        auto* buffer=reimpl::original<char*(*)(std::uint64_t)>(0x140769c9c)(s->Offset.Size+1);
        const char* source=s->Offset.c_str(); char* dest=buffer;
        do { *dest++=*source; } while(*source++);
        auto tokenize=foundation::Tokenize;
        auto parse=foundation::Parse_Double;
        const auto* delimiters=reimpl::at<const char>(0x140804260);
        const float x=static_cast<float>(parse(tokenize(buffer,delimiters)));
        const float y=static_cast<float>(parse(tokenize(nullptr,delimiters)));
        const float z=static_cast<float>(parse(tokenize(nullptr,delimiters)));
        reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(buffer,0); // Rule 8: size ignored.
        position[0]+=x; position[1]+=y; position[2]+=z;
    }
    Story_Log_Printf_NL("STORY REWARD - Positioning camera to (%f,%f,%f)\015\012",double(position[0]),double(position[1]),double(position[2]));
    Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),position);
}
REIMPL_REPLACE(0x140461080,leaf::Position_Story_Camera_RG);

std::uintptr_t Bake_Relative_Transform_RG(void* self) {
    auto* s=static_cast<TransformObject*>(self); const auto flags=s->Flags;
    // signature from call site 0x14013fad1: RCX self; RAX is a 0x30-byte affine matrix pointer; slot 12.
    Affine matrix=*Slot<const Affine*(*)(void*)>(self,12)(self);
    if(flags&2) {
        Affine input=s->Relative, inverse;
        Invert_Affine_Matrix_RC(&input,&inverse); input=inverse;
        multiply_resource_transforms(s->Base.Cells,input.Cells,matrix.Cells);
    }
    s->Relative=Affine{{1,0,0,0,0,1,0,0,0,0,1,0}}; s->Flags|=2;
    // signature from call site 0x14013fbe0: RCX self, RDX matrix; slot 11 RAX forwarded (rule 5).
    const auto result=Slot<std::uintptr_t(*)(void*,const Affine*)>(self,11)(self,&matrix);
    s->Flags&=0xfd; return result;
}
REIMPL_REPLACE(0x14013fab0,leaf::Bake_Relative_Transform_RG);


std::uintptr_t Dispatch_Node_Callback_RG(void* self) {
    auto* s=static_cast<CallbackNode*>(self);
    if(s->Kind==4 && (!s->Owner || !(s->Owner->Flags&2))) return reinterpret_cast<std::uintptr_t>(s->Owner);
    if((s->Flags&2) || (s->Parent && leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(s->Parent)))) {
        if(!s->Owner || !(s->Owner->Flags&2)) return reinterpret_cast<std::uintptr_t>(s->Owner);
    }
    if(!s->Callbacks || !s->Callbacks->Callback) return reinterpret_cast<std::uintptr_t>(s->Callbacks);
    const auto callback=s->Callbacks->Callback;
    // signature from call site 0x14034cf87: RCX self, RDX callback itself; tail RAX forwarded (rule 5).
    return reinterpret_cast<std::uintptr_t(*)(void*,std::uintptr_t)>(callback)(self,callback);
}
REIMPL_REPLACE(0x14034cf10,leaf::Dispatch_Node_Callback_RG);

// Rule 7: callers 0x14044a686, 0x140542229 and 0x14054225d ignore RAX.
void Start_Fade_RG(void* self,float duration) {
    auto* s=static_cast<Fade*>(self); if(!s->Enabled) return;
    Remove_From_Six_Render_Lists_CE(s->Lists,s->Primitive); s->Active=0;
    auto setter=Slot<void(*)(void*,const float*)>(s->Primitive,5); float color[4];
    auto* value=engine::graphics::Color_Constructor<float*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,0,0,0,0);
    // signature from call site 0x14044b354: DrawPrimitiveClass slot 5; RCX primitive, RDX color.
    setter(s->Primitive,value);
    auto& layer=static_cast<engine::graphics::Scene2D*>(s->Lists)->Layers[2];
    foundation::append_trivial_vector(&layer,s->Primitive);
    std::memcpy(static_cast<unsigned char*>(s->Primitive)+0x38,&s->Lists,sizeof(void*));
    s->Start=duration; s->End=duration; s->Active=1; s->Flags[0]=0; s->Flags[1]=1;
}
REIMPL_REPLACE(0x14044b300,leaf::Start_Fade_RG);

void* Delete_Story_Event_RG(void* self,std::uint32_t flags) {
    auto* s=static_cast<StoryEvent*>(self); game_stl::Tidy(&s->Name);
    Tidy_Vector_Of_Strings_IY(&s->Strings); StoryEventClass_Destroy_PH(self);
    if(flags&1) game_stl::Game_Delete(self,0x398);
    return self;
}
REIMPL_REPLACE(0x1404510a0,leaf::Delete_Story_Event_RG);

std::uint32_t Find_Local_Steam_Player_RG(void* self) {
    auto* s=static_cast<PlayerOwner*>(self);
    auto* context=engine::steam::Context_Call<SteamContext*(*)(void*)>();
    // Original caller home area [rsp+0x30..0x4f], 0x20 bytes for the out record.
    alignas(8) std::uint8_t out[0x20];
    // signature from call site 0x14006ddb2: RCX Steam user, RDX out; slot 2 full RAX pointer result.
    const auto id=*Slot<const std::uint64_t*(*)(void*,void*)>(context->User,2)(context->User,out);
    const auto count=static_cast<std::uint64_t>(s->Players.Last-s->Players.First);
    auto* record=s->Players.First;
    for(std::uint64_t i=0;i<count;++i,++record) if(record->SteamId==id) return record?record->Id:0xffffffffu;
    return 0xffffffffu;
}
REIMPL_REPLACE(0x14006dd90,leaf::Find_Local_Steam_Player_RG);

// Rule 7: no direct callers or stored VA pointers (xref and image data checked); no result contract.
void Clamp_Camera_X_RG() {
    auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();
    std::int32_t kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(mode) {
        // signature from call site 0x14003c8eb: RCX mode; slot 28 EAX compared with 2.
        kind=Slot<std::int32_t(*)(void*)>(mode,28)(mode);
        mode=*engine::modes::Manager_Field<Mode*,0x38>();
    }
    if(kind!=2) return;
    // Stack locals each occupy 0x10 bytes, with a 3-float payload.
    float original[4], adjusted[4];
    reimpl::original<void(*)(void*,float*)>(0x140261a40)(mode->Camera,original);
    std::memcpy(adjusted,original,12);
    if(*engine::config::Game_Constants_Field<float,0x3c>()>original[0]) adjusted[0]=*engine::config::Game_Constants_Field<float,0x3c>();
    if(original[0]>*engine::config::Game_Constants_Field<float,0x40>()) adjusted[0]=*engine::config::Game_Constants_Field<float,0x40>();
    if(adjusted[0]!=original[0]) Translate_Camera_Local_BT((*engine::modes::Manager_Field<Mode*,0x38>())->Camera,adjusted);
}
REIMPL_REPLACE(0x14003c8d0,leaf::Clamp_Camera_X_RG);

void* Construct_Locomotor_Common_RG(void* self) {
    auto* s=static_cast<BehaviorStorage*>(self); std::memset(s,0,sizeof(*s));
    // Direct base constructor, never virtual dispatch. LocomotorCommonClass RTTI 0x140869ea0.
    ::new(self) BehaviorClass();
    behaviors::Install_Locomotor_Dispatch(s,behaviors::LocomotorKind::Common);
    behaviors::Locomotor_Curve_Basis();
    return self;
}
REIMPL_REPLACE(0x14042b9f0,leaf::Construct_Locomotor_Common_RG);

bool Zone_Is_Reachable_RG(void* self,void* object,std::int32_t category,std::uint8_t prepared) {
    if(static_cast<std::uint32_t>(category)-6>4) return false;
    Zone* zone;
    // signature from call site 0x14073f8f2: RCX object; slot 8 RAX nullable zone pointer.
    if(!prepared) {
        reimpl::original<void(*)(void*,std::int32_t)>(0x140740430)(self,category);
        zone=Slot<Zone*(*)(void*)>(object,8)(object); // Other arguments are volatile after direct call.
    } else {
        // RDX object, R8D category and R9B prepared are untouched entry parameters on this path.
        zone=Slot<Zone*(*)(void*,void*,std::int32_t,std::uint8_t)>(object,8)(object,object,category,prepared);
    }
    if(!zone) return false;
    auto* s=static_cast<Reachability*>(self); const std::int64_t bit=zone->Bit;
    return (s->Tables[category].Bits[bit>>3] & (1u<<(bit&7)))!=0;
}
REIMPL_REPLACE(0x14073f8c0,leaf::Zone_Is_Reachable_RG);

void* Clear_Persistent_Units_RG(void* self) {
    auto* s=static_cast<PersistentMap*>(self); if(!s->Count) return nullptr; // Rule 5: incoming RAX is don't-care.
    auto* head=s->Head;
    if((s->Buckets>>3)>s->Count) return Erase_Persistent_Unit_Range_NP(self,head->Next,head);
    Destroy_Persistent_Unit_Nodes_OE(&s->Head,head);
    s->Head->Next=s->Head; s->Head->Prev=s->Head; s->Count=0;
    auto* first=s->FirstBucket; const auto begin=reinterpret_cast<std::uintptr_t>(first), end=reinterpret_cast<std::uintptr_t>(s->LastBucket);
    const auto count=begin>end?0:((end-begin+7)>>3);
    void* result=s->Head;
    for(std::uint64_t i=0;i<count;++i) { result=s->Head; first[i]=s->Head; }
    return result;
}
REIMPL_REPLACE(0x1404f3290,leaf::Clear_Persistent_Units_RG);



void Destroy_String_Pair_RG(void* self) {
    auto* s=static_cast<StringPair*>(self);
    if(s->Shared) {
        // signature from call site 0x140355855: RCX reference; slot 1, no other defined arguments.
        Slot<void(*)(void*)>(s->Shared,1)(s->Shared); s->Shared=nullptr;
    }
    game_stl::Tidy(&s->Second); game_stl::Tidy(&s->First);
}
REIMPL_REPLACE(0x140355840,leaf::Destroy_String_Pair_RG);

void* Resolve_Indexed_Object_Type_RG(void* self,std::int32_t index,std::uint32_t key) {
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) return Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<std::uint32_t>(index));
    if(index==-1) return nullptr;
    auto* owner=static_cast<LookupOwner*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>()));
    if(!owner) return nullptr;
    // Original [rsp+0x20..0x2f] result and [rsp+0x58] key home slot.
    void* result[2];
    auto* found=static_cast<IdNode**>(Insert_Persistent_Units_QP(owner->Map,result,&key));
    const auto id=(*found)->Ids[index]; if(id==0x3fffff) return nullptr;
    void* object=reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),static_cast<TypeQuery*>(self)->Key,id);
    return GameObject_Get_Effective_Type_OV(object);
}
REIMPL_REPLACE(0x1402acfb0,leaf::Resolve_Indexed_Object_Type_RG);

// Rule 7: callers 0x1403b905d/921d, 0x1403b9e9a, 0x1403bb81b/bb09/bc14 ignore RAX;
// image pointer scan finds no vtable/callback entry for this address.
void Update_Terrain_Region_RG(void* self,std::int32_t x0,std::int32_t x1,std::int32_t y0,std::int32_t y1,std::uint8_t reset,std::uint8_t first,std::uint8_t second) {
    auto* s=static_cast<Terrain*>(self); if(!s->Child) return;
    if(reset) {
        Rebuild_Terrain_Normal_Indices_BY(self,x0,y0,x1,y1); s->Dirty=1;
        if(s->Refresh) { s->Refresh=0; reimpl::original<void(*)(void*,std::uint8_t,std::uint8_t,std::uint8_t)>(0x140133ce0)(self,reset,first,second); return; }
    }
    // signature from call site 0x140133cb0: RCX child; EDX/R8D/R9D rectangle, stack y1 and three bytes; slot 4.
    Slot<void(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t)>(s->Child,4)(s->Child,x0,x1,y0,y1,reset,first,second);
}
REIMPL_REPLACE(0x140133bf0,leaf::Update_Terrain_Region_RG);

void* Copy_Shared_Record_RG(void* self,const void* source) {
    auto* s=static_cast<SharedRecord*>(self); const auto* from=static_cast<const SharedRecord*>(source);
    s->Key=from->Key; for(int i=0;i<12;++i) s->Values[i]=from->Values[i];
    for(int i=0;i<4;++i) s->Flags[i]=from->Flags[i];
    s->Shared=from->Shared;
    // signature from call site 0x1403492ba: RCX retained pointer, RDX source remains defined from entry; slot 0.
    if(s->Shared) Slot<void(*)(void*,const void*)>(s->Shared,0)(s->Shared,source);
    s->Flag48=from->Flag48; return self;
}
REIMPL_REPLACE(0x140349230,leaf::Copy_Shared_Record_RG);

std::uintptr_t Set_Signal_Target_RG(void* self,void* target,void* shared) {
    auto* s=static_cast<SignalOwner*>(self); auto* t=static_cast<SignalTarget*>(target);
    if(!t || !t->Required || t->Disabled) return 0;
    bool called=false;
    if(s->Target!=t) {
        // signature from call site 0x1402594e2: RCX old reference; RDX target, R8 shared entry parameters; slot 1.
        if(s->Target) { Slot<void(*)(void*,void*,void*)>(s->Target,1)(s->Target,target,shared); called=true; }
        s->Target=t;
        // signature from call site 0x1402594ef: RCX target, slot 0; RDX/R8 retain entry values if no release.
        if(!called) Slot<void(*)(void*,void*,void*)>(t,0)(t,target,shared);
        else Slot<void(*)(void*)>(t,0)(t);
        called=true;
    }
    if(s->Shared!=shared) {
        // signature from call site 0x140259502: RCX old shared; slot 1, RDX/R8 retained only before first call.
        if(s->Shared) {
            if(!called) Slot<void(*)(void*,void*,void*)>(s->Shared,1)(s->Shared,target,shared);
            else Slot<void(*)(void*)>(s->Shared,1)(s->Shared);
            called=true;
        }
        s->Shared=shared;
        // signature from call site 0x140259514: RCX new shared; slot 0, RDX/R8 retained only before first call.
        if(shared) {
            if(!called) Slot<void(*)(void*,void*,void*)>(shared,0)(shared,target,shared);
            else Slot<void(*)(void*)>(shared,0)(shared);
        }
    }
    auto* current=s->Target;
    return Attach_Signal_If_Present_QP(statics::Signal_Generator(),current?current->Signal:nullptr,s->Listener,0x2f);
}
REIMPL_REPLACE(0x1402594a0,leaf::Set_Signal_Target_RG);

bool Count_Valid_Targets_RG(void*,void* context,double* output) {
    *output=0;
    auto* owner=static_cast<Owner40*>(static_cast<Context58*>(context)->Owner);
    // signature from call site 0x14066e2e3: RCX receiver, RDX context and R8 output from entry; slot 8 RAX vector.
    auto* list=Slot<game_stl::Vector<void*>*(*)(void*,void*,double*)>(owner->Object,8)(owner->Object,context,output);
    auto** data=list->First;
    if(list->Last!=data) {
        const double increment=(1.0);
        std::uint32_t index=0;
        do {
            void* element=data[index];
            // signature from call site 0x14066e317: RCX element, RDX loaded vector begin; slot 6 RAX pointer.
            void* target=Slot<void*(*)(void*,void**)>(element,6)(element,data);
            if(target) {
                element=list->First[index];
                // signature from call site 0x14066e329: RCX reloaded element, other registers volatile; slot 6.
                target=Slot<void*(*)(void*)>(element,6)(element);
                if(Target_Field_2f4_Not_Minus_One(target)) *output+=increment;
            }
            data=list->First; ++index;
        } while(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(list->Last-data));
    }
    return true;
}
REIMPL_REPLACE(0x14066e2c0,leaf::Count_Valid_Targets_RG);

void* Reset_Reference_Vector_RG(void* self,void* buffer,std::uint64_t count,std::uint64_t capacity) {
    auto* s=static_cast<game_stl::Vector<EmbeddedRef*>*>(self);
    if(s->First) {
        auto* end=s->Last; bool called=false;
        for(auto* p=s->First;p!=end;++p) if(*p) {
            void* ref=&(*p)->Shared;
            // signature from call site 0x1404d6585: RCX embedded reference; slot 1 result ignored.
            // Until the first call, RDX buffer, R8 count, R9 capacity retain entry values.
            if(!called) Slot<void(*)(void*,void*,std::uint64_t,std::uint64_t)>(ref,1)(ref,buffer,count,capacity);
            else Slot<void(*)(void*)>(ref,1)(ref);
            called=true;
        }
        game_stl::Deallocate_Bytes(s->First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(s->End)-reinterpret_cast<std::uintptr_t>(s->First))&~std::uint64_t{7});
    }
    auto* first=static_cast<EmbeddedRef**>(buffer); s->First=first; s->Last=first+count; s->End=first+capacity; return s->End;
}
REIMPL_REPLACE(0x1404d6540,leaf::Reset_Reference_Vector_RG);

void Release_All_References_RG(void* self) {
    auto* s=static_cast<References*>(self);
    // signature from call sites 0x140378a03/1c/35/4e: RCX reference; slot 1 result ignored.
    for(auto& member:s->Members) if(member) { Slot<void(*)(void*)>(member,1)(member); member=nullptr; }
    for(std::int32_t i=0;i<s->Count;++i) {
        auto** data=s->Data;
        // signature from call site 0x140378a83: RCX reference; slot 1 result ignored.
        if(data[i]) { Slot<void(*)(void*)>(data[i],1)(data[i]); data[i]=nullptr; }
    }
    s->Flags=0; s->Flag=0;
}
REIMPL_REPLACE(0x1403789e0,leaf::Release_All_References_RG);

void* Ensure_Object_Mask_RG(void* self,void* object,std::uint8_t* created) {
    *created=0; auto* target=static_cast<MaskObject*>(object);
    if(!target || (target->Flags&2)) return nullptr;
    if(void* existing=Find_Int_Keyed_Value_By_Object_JM(self,object)) return existing;
    *created=1; auto* record=static_cast<MaskRecord*>(game_stl::Game_New(0x58));
    if(record) { record->Index=-1; for(auto& field:record->Fields) field=0; record->Count=0; record->Flags=0; }
    MaskInsert value{target->Key,{},record}; void* result[2];
    Insert_Integer_Pointer_QJ(static_cast<MaskOwner*>(self)->Map,result,&value);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),target->Signal,self,0x10);
    return record;
}
REIMPL_REPLACE(0x140538370,leaf::Ensure_Object_Mask_RG);

std::uintptr_t Release_Steam_State_RG(void* self) {
    return static_cast<engine::steam::Steam_Socket*>(self)->Release_State();
}
REIMPL_REPLACE(0x14006b850,leaf::Release_Steam_State_RG);

void* Delete_Skeleton_Constants_RG(void* self,std::uint32_t flags) {
    return engine::animation::Delete_Skeleton_Constants(self,flags);
}
// Registration moved to anim/skeleton.cpp.


// Rule 7: callers 0x14006245a/6254d, 0x140065a44, 0x1400bdada and
// 0x1400c6590 call sites ignore RAX; no vtable/callback pointer entry.
void Clear_Global_Render_State_RG(std::uint8_t defer) {
    if(!engine::ui::Main_Menu_Active()) return;
    Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Main_Menu_Dialog_Id(),defer);
    engine::ui::Main_Menu_Dialog_Id()=-1;
    // signature from call sites 0x1400c64a2/d7,0x1400c6532/67: RCX object, EDX deleting flag 1; slot 0.
    auto remove=[](void** object,void* scene) {
        if(*object) {
            Remove_From_Six_Render_Lists_CE(scene,*object);
            if(*object) Slot<void*(*)(void*,std::uint32_t)>(*object,0)(*object,1);
            *object=nullptr;
        }
    };
    remove(&engine::ui::Main_Menu_Resources().Primitive_A,engine::ui::Primary_UI_Scene()); remove(&engine::ui::Main_Menu_Resources().Primitive_B,engine::ui::Primary_UI_Scene());
    for(auto** object:{&engine::ui::Main_Menu_Resources().Raster_A,&engine::ui::Main_Menu_Resources().Raster_B}) {
        if(*object) { Release_Cached_Raster_QJ(engine::text::Font_Manager(),*object); *object=nullptr; }
    }
    auto** object=&engine::application::Current().Menu_Version_Text;
    if(*object) { Slot<void*(*)(void*,std::uint32_t)>(*object,0)(*object,1); *object=nullptr; }
    remove(&engine::ui::Main_Menu_Fade().Primitive,engine::ui::Overlay_UI_Scene());
    reimpl::original<void(*)()>(0x14009da90)();
    engine::ui::Main_Menu_Active()=0;
}
REIMPL_REPLACE(0x1400c6440,leaf::Clear_Global_Render_State_RG);
}
