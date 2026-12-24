#include "game/lua/script/string_value.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/tactical_data.hpp"
#include "game/modes/manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
// Original names unknown except the RTTI-named TacticalCombatantDataPackClass.
#include "core/hook.hpp"
#include "game/leaf/leaf_qs/leaf_api_qs.hpp"
#include "game/leaf/leaf_ff/leaf_api_ff.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/collision/collision_common.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/lua/lua_bg/leaf_api_lua_bg.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <immintrin.h>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
using Bytes = std::uint8_t;
struct Vec3 { float X, Y, Z; };
static_assert(offsetof(Vec3, X)==0);
static_assert(offsetof(Vec3, Y)==4);
static_assert(offsetof(Vec3, Z)==8);
static_assert(sizeof(Vec3) == 12);
// Layouts below are the fields accessed by these routines, from their disassembly.
struct Pending { std::uint64_t Key; void* Value; };
static_assert(offsetof(Pending, Value) == 8);
static_assert(sizeof(Pending) == 16);
struct PendingOwner { Bytes Pad0[8]; foundation::IdentityMap Map; Pending* Begin; Pending* End; };
static_assert(offsetof(PendingOwner, Map) == 8);
static_assert(offsetof(PendingOwner, Begin) == 0x48);
static_assert(offsetof(PendingOwner, End) == 0x50);
struct TypeLink { void* Type; TypeLink* Next; };
static_assert(offsetof(TypeLink, Next) == 8);
struct ArgumentList { Bytes Pad0[0x10]; void** Begin; void** End; };
static_assert(offsetof(ArgumentList, Begin) == 0x10);
static_assert(offsetof(ArgumentList, End) == 0x18);
struct SignalObject { Bytes Pad0[0x38]; Bytes Signal; Bytes Pad39[0x30f]; std::int8_t Team; };
static_assert(offsetof(SignalObject, Signal) == 0x38);
static_assert(offsetof(SignalObject, Team) == 0x348);
struct Listener { Bytes Pad0[0x28]; Bytes Signal; };
static_assert(offsetof(Listener, Signal) == 0x28);
void Attach(void* source, void* listener, std::int32_t signal) {
    leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),source,listener,signal);
}
void Detach(void* source, void* listener, std::uint32_t signal) {
    leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),source,listener,signal);
}
void* ObjectSignal(void* object) { return object ? &static_cast<SignalObject*>(object)->Signal : nullptr; }
struct SteeringRecord {
    Vec3 Position; Bytes PadC[0x18]; std::uint32_t Dirty; void* Target; std::uint64_t Extra;
};
static_assert(offsetof(SteeringRecord, Dirty)==0x24);
static_assert(offsetof(SteeringRecord, Target)==0x28);
static_assert(offsetof(SteeringRecord, Extra)==0x30);
static_assert(sizeof(SteeringRecord)==0x38);
struct SteeringOwner {
    void** Vtable; Bytes Pad8[8]; void** Begin; void** End; Bytes Pad20[8];
    void** Objects; void** ObjectsEnd; Bytes Pad38[8]; Vec3 Position; Bytes Pad4C[0x18];
    std::uint32_t Dirty; void* Target; std::uint64_t Extra;
};
static_assert(offsetof(SteeringOwner, Begin)==0x10);
static_assert(offsetof(SteeringOwner, End)==0x18);
static_assert(offsetof(SteeringOwner, Objects)==0x28);
static_assert(offsetof(SteeringOwner, ObjectsEnd)==0x30);
static_assert(offsetof(SteeringOwner, Position)==0x40);
static_assert(offsetof(SteeringOwner, Dirty)==0x64);
static_assert(offsetof(SteeringOwner, Target)==0x68);
static_assert(offsetof(SteeringOwner, Extra)==0x70);
struct Record52 { Vec3 Position; Bytes Rest[0x28]; };
static_assert(offsetof(Record52, Position)==0);
static_assert(sizeof(Record52)==0x34);
struct Record52Vector { Record52* Begin; Record52* End; Record52* Capacity; };
static_assert(offsetof(Record52Vector, Begin)==0);
static_assert(offsetof(Record52Vector, End)==8);
struct SteeringMember { Bytes Pad0[0x10]; Bytes Query; };
static_assert(offsetof(SteeringMember, Query)==0x10);
std::uint32_t SteeringCount(void* member) {
    return static_cast<std::uint32_t>(statics::Vector_Size_Divided<0xf8,0x68>(static_cast<Bytes*>(member)));
}
struct TargetType { Bytes Pad0[0x6b]; std::uint8_t Enabled; };
static_assert(offsetof(TargetType, Enabled)==0x6b);
struct CombatTarget {
    Bytes Pad0[0x298]; TargetType* Type; Bytes Pad2A0[0x10]; CombatTarget* Parent;
    Bytes Pad2B8[0x90]; std::int8_t Team; Bytes Pad349[0x57]; std::uint8_t Flags;
    Bytes Pad3A1[6]; std::uint8_t Disabled; Bytes Pad3A8[12]; std::uint8_t Special;
};
static_assert(offsetof(CombatTarget, Type)==0x298);
static_assert(offsetof(CombatTarget, Parent)==0x2b0);
static_assert(offsetof(CombatTarget, Team)==0x348);
static_assert(offsetof(CombatTarget, Flags)==0x3a0);
static_assert(offsetof(CombatTarget, Disabled)==0x3a7);
static_assert(offsetof(CombatTarget, Special)==0x3b4);
struct CombatPack {
    Bytes Pad0[8]; CombatTarget* Target; void* Context; Bytes Pad18[0xdd];
    std::uint8_t Flag; Bytes PadF6[0x52]; void* OtherTarget;
};
static_assert(offsetof(CombatPack, Target)==8);
static_assert(offsetof(CombatPack, Context)==0x10);
static_assert(offsetof(CombatPack, Flag)==0xf5);
static_assert(offsetof(CombatPack, OtherTarget)==0x148);
struct PackOwner { Bytes Pad0[0xf0]; CombatPack* Pack; };
static_assert(offsetof(PackOwner, Pack)==0xf0);
struct CombatBehavior { void** Vtable; Bytes Pad8[0x10]; Bytes Signal[0x10]; PackOwner* Owner; };
static_assert(offsetof(CombatBehavior, Signal)==0x18);
static_assert(offsetof(CombatBehavior, Owner)==0x28);
}

namespace leaf {
void Merge_Pending_References_QS(void* self) {
    auto* owner=static_cast<PendingOwner*>(self);
    Pending* begin=owner->Begin;
    Pending* end=owner->End;
    std::int32_t i=0;
    if (static_cast<std::int32_t>(end-begin)>0) {
        do {
            // Original stack local rsp+20..30 is 16 bytes.
            foundation::IdentityInsertResult result;
            Pending* entry=begin+i;
            auto* inserted=static_cast<foundation::IdentityInsertResult*>(Insert_Identity_Zero_QP(&owner->Map,&result,entry));
            auto* node=inserted->node;
            void* value=entry->Value;
            void* old=reinterpret_cast<void*>(node->value);
            if (old!=value) {
                if (old) {
                    // signature from call site 0x1404e51b7: rcx=rdx=old, slot 1, result ignored.
                    Slot<void(*)(void*,void*)>(old,1)(old,old);
                    value=entry->Value;
                    node->value=reinterpret_cast<std::uintptr_t>(value);
                    if (value) {
                        // signature from call site 0x1404e51ca: rcx=value; volatile rdx is undefined.
                        Slot<void(*)(void*)>(value,0)(value);
                    }
                } else {
                    node->value=reinterpret_cast<std::uintptr_t>(value);
                    if (value) {
                        // Same slot 0; along this path rdx is the defined null old value.
                        Slot<void(*)(void*,void*)>(value,0)(value,nullptr);
                    }
                }
            }
            ++i; begin=owner->Begin; end=owner->End;
        } while (i<static_cast<std::int32_t>(end-begin));
    }
    for (auto* p=begin;p!=end;++p) if (p->Value) {
        // signature from call site 0x1404e520c: rcx=member, slot 1, no result read.
        Slot<void(*)(void*)>(p->Value,1)(p->Value);
    }
    owner->End=owner->Begin;
}
REIMPL_REPLACE(0x1404e5140, leaf::Merge_Pending_References_QS);

void* Add_Task_Force_With_Signals_QS(void* self, void* script, void* arguments) {
    auto* args=static_cast<ArgumentList*>(arguments);
    if (((reinterpret_cast<std::uintptr_t>(args->End)-reinterpret_cast<std::uintptr_t>(args->Begin))&~std::uintptr_t{7})==0) return nullptr;
    void* value=*args->Begin;
    void* accepted=nullptr;
    if (value) {
        // signature from call site 0x1406e928b: rcx=value, rdx=script and r8=args are untouched entry parameters.
        Slot<void(*)(void*,void*,void*)>(value,0)(value,script,arguments);
        // signature from call site 0x1406e9293: rcx=value, slot 4 returns the type chain in rax.
        auto* chain=Slot<TypeLink*(*)(void*)>(value,4)(value);
        for (;chain;chain=chain->Next) if (engine::lua::Type_Matches(chain,0x140a43b18)) {
            // signature from call site 0x1406e942b: rcx=value, slot 0; rdx/r8 volatile.
            Slot<void(*)(void*)>(value,0)(value); accepted=value; break;
        }
        // signature from call site 0x1406e92c2: slot 1, rcx=value only.
        Slot<void(*)(void*)>(value,1)(value);
    }
    if (!accepted) return nullptr;
    void* listener=self ? &static_cast<Listener*>(self)->Signal : nullptr;
    auto target=[&]() { return reinterpret_cast<SignalObject*>(tiny::Get_Qword_Field<0x60>(accepted)); };
    Attach(ObjectSignal(target()),listener,0x18);
    Attach(ObjectSignal(target()),listener,0x2a);
    if (target()->Team!=-1) {
        auto* object=target();
        // signature from call site 0x1406e937d: rcx=object, edx=0x16, r8=object vtable (loaded here).
        void* team=Slot<void*(*)(void*,std::uint32_t,void*)>(object,2)(object,0x16,*reinterpret_cast<void**>(object));
        for (std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
            void* member=collision::Interface_Member_At(team,i);
            Attach(ObjectSignal(member),listener,0x2a);
        }
    }
    void* result=TaskForceClass_Add_Force(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaScriptClass*>(script),static_cast<luascript::LuaTable*>(arguments));
    // signature from call site 0x1406e9403: rcx=accepted, rdx=its vtable loaded after the direct call.
    Slot<void(*)(void*,void*)>(accepted,1)(accepted,*static_cast<void**>(accepted));
    return result;
}
REIMPL_REPLACE(0x1406e9240, leaf::Add_Task_Force_With_Signals_QS);

void Handle_Steering_Signal_QS(void* self, void* source, std::int32_t signal, void* replacement) {
    auto* owner=static_cast<SteeringOwner*>(self);
    void* object=source ? static_cast<Bytes*>(source)-offsetof(SignalObject,Signal) : nullptr;
    if (signal==1) {
        if (!object || object==replacement || owner->Target!=object) return;
        owner->Target=replacement;
        for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->End-owner->Begin);++i) {
            void* member=owner->Begin[i];
            if (member && SteeringCount(member)) {
                std::uint32_t j=0;
                do {
                    auto* record=reimpl::original<SteeringRecord*(*)(void*,std::uint32_t)>(0x14041aec0)(member,j);
                    if (record->Target==object) record->Target=replacement;
                    ++j;
                } while (j<SteeringCount(member));
            }
        }
        const std::uint32_t keys[]={0x10,0x1a,1,0x2e};
        for (auto key:keys) Detach(ObjectSignal(object),self,key);
        if (replacement) for (auto key:keys) Attach(ObjectSignal(replacement),self,static_cast<std::int32_t>(key));
    } else if (signal==0x10 || signal==0x1a || signal==0x2e) {
        // signature from call site 0x1404f7832: rcx=self, rdx=object,
        // r8d=the switch remainder (0 for 0x10/0x1a, 0x14 for 0x2e), r9=replacement untouched from entry; slot 4.
        Slot<void(*)(void*,void*,std::uint32_t,void*)>(self,4)(self,object,static_cast<std::uint32_t>(signal==0x2e ? 0x14 : 0),replacement);
        if (object!=owner->Target) return;
        Vec3 position{};
        if (owner->ObjectsEnd-owner->Objects!=0) {
            // rsp+20..30 is the original 16-byte output local.
            float output[4];
            float* result=Clamp_Position_To_Mode_PT(&owner->Position,output,*owner->Objects);
            std::memcpy(&position,result,sizeof(position));
        }
        owner->Target=nullptr; owner->Position=position; owner->Extra=0; owner->Dirty=1;
        for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->End-owner->Begin);++i) {
            void* member=owner->Begin[i];
            if (member && SteeringCount(member)) {
                auto* first=static_cast<SteeringRecord*>(foundation::First_Movement_Order(member));
                float point[4]{}; // original rsp+20..30 output region.
                auto* records=static_cast<Record52Vector*>(tiny::Field_Address<0x68>(member));
                const auto count=static_cast<std::int32_t>(records->End-records->Begin);
                if (!count) Nearest_Eligible_To_Centroid_PZ(&static_cast<SteeringMember*>(member)->Query,point);
                else std::memcpy(point,&reimpl::original<Record52*(*)(void*,std::int32_t)>(0x14054fc40)(records,count-1)->Position,sizeof(Vec3));
                first->Target=nullptr; first->Extra=0; first->Dirty=1; std::memcpy(&first->Position,point,sizeof(Vec3));
            }
        }
    }
}
REIMPL_REPLACE(0x1404f77e0, leaf::Handle_Steering_Signal_QS);

std::uintptr_t Set_Combat_Target_QS(void* self, void* target, void* context, std::uint8_t flag, std::uint8_t force) {
    auto* behavior=static_cast<CombatBehavior*>(self);
    if (!behavior->Owner) return 0;
    auto* object=static_cast<CombatTarget*>(target);
    if (object) {
        auto* parent=object->Parent;
        if (parent && parent->Team!=-1) object=parent;
        if (object->Disabled==1 || (object->Flags&0x40) || !object->Type->Enabled) return 0;
        if (object->Special==1) {
            if (force!=1) return 0;
            return static_cast<std::uint32_t>(Current_Pointer_Field_4C(::players::Primary_Field<void>()));
        }
    }
    auto* pack=behavior->Owner->Pack;
    if (!pack) return 0;
    if (pack->Target && pack->Target!=pack->OtherTarget) {
        Detach(ObjectSignal(pack->Target),behavior->Signal,0x28);
        Detach(ObjectSignal(pack->Target),behavior->Signal,1);
    }
    pack->Context=nullptr; pack->Target=object;
    if (!object) {
        // signature from call site 0x1405692f0: rcx=self, edx=zero-extended force; slot 27, rax forwarded.
        return Slot<std::uintptr_t(*)(void*,std::uint32_t)>(self,27)(self,force);
    }
    Attach(ObjectSignal(object),behavior->Signal,0x28);
    Attach(ObjectSignal(object),behavior->Signal,1);
    pack->Context=context; pack->Flag=flag;
    // signature from call site 0x1405692cc: rcx=self, edx=zero-extended force; slot 32.
    Slot<void(*)(void*,std::uint32_t)>(self,32)(self,force);
    // signature from call site 0x1405692dd: rcx=self, edx=1; slot 31, rax forwarded by epilogue (rule 5).
    return Slot<std::uintptr_t(*)(void*,std::uint32_t)>(self,31)(self,1);
}
REIMPL_REPLACE(0x140569160, leaf::Set_Combat_Target_QS);
} // namespace leaf

namespace {
struct CameraValues { Bytes Pad0[0x30]; float Near, Far; Bytes Pad38[4]; float Second, First; };
static_assert(offsetof(CameraValues, Near)==0x30);
static_assert(offsetof(CameraValues, Far)==0x34);
static_assert(offsetof(CameraValues, Second)==0x3c);
static_assert(offsetof(CameraValues, First)==0x40);
struct CameraOwner { Bytes Pad0[0x40]; CameraValues* Camera; };
static_assert(offsetof(CameraOwner, Camera)==0x40);
struct CameraMode { void** Vtable; Bytes Pad8[0x90]; std::uint8_t Enabled; Bytes Pad99[0x18f]; float First, Second; };
static_assert(offsetof(CameraMode, Enabled)==0x98);
static_assert(offsetof(CameraMode, First)==0x228);
static_assert(offsetof(CameraMode, Second)==0x22c);
struct ModeOwner { Bytes Pad0[0x20]; CameraMode* Mode; };
static_assert(offsetof(ModeOwner, Mode)==0x20);
void RefreshCamera(ModeOwner* owner, void* camera, bool updateFlags, std::uintptr_t callAddress) {
    if (!camera) return;
    // signature from call sites 0x1402b6b68/6c94/6dbf: rcx=camera,
    // first call has rdx=vtable, the following two do not; slot 9 returns rax.
    CameraOwner* holder;
    if (callAddress==0x1402b6b68)
        holder=Slot<CameraOwner*(*)(void*,void*)>(camera,9)(camera,*static_cast<void**>(camera));
    else holder=Slot<CameraOwner*(*)(void*)>(camera,9)(camera);
    if (!holder) {
        // signature from call sites 0x1402b6c69/6d93/6eaf: rcx=camera, edx=0; slot 10.
        Slot<void(*)(void*,std::uint32_t)>(camera,10)(camera,0);
    } else {
        float nearValue=10.0f, farValue=10000.0f; // .rdata 0x140805898, 0x1408007fc.
        float first=-1.0f,second=-1.0f;
        if (auto* values=holder->Camera) {
            nearValue=values->Near;farValue=values->Far;
            values->Near=10.0f;values->Far=100000.0f;
            leaf::Dispatch_Box_Layout_By_Mode(values);
            leaf::Update_Camera_Frusta_QP(values);
            if ((values=holder->Camera)!=nullptr) {
                first=values->First;second=values->Second;
                values->First=-1.0f;
                if ((values=holder->Camera)!=nullptr) {
                    values->Second=-1.0f;leaf::Update_Camera_Frusta_QP(values);
                }
            }
        }
        owner->Mode->First=100000.0f;owner->Mode->Second=100000.0f;
        // signature from call sites 0x1402b6c10/6d3b/6e59: rcx=camera, edx=0; slot 10.
        Slot<void(*)(void*,std::uint32_t)>(camera,10)(camera,0);
        leaf_ff::Set_Child_Values_And_Refresh_Entry(holder,nearValue,farValue);
        if (auto* values=holder->Camera) {
            values->First=first;
            if ((values=holder->Camera)!=nullptr) {values->Second=second;leaf::Update_Camera_Frusta_QP(values);}
        }
        owner->Mode->First=first;owner->Mode->Second=second;
    }
    if (updateFlags) leaf::Forward_Float_Pairs_Entry(holder,0,1,1);
}
}
namespace leaf {
void Refresh_Mode_Cameras_QS(void* self) {
    auto* owner=static_cast<ModeOwner*>(self);
    if (!owner->Mode || !owner->Mode->Enabled) return;
    // signature from call site 0x1402b6b05: rcx=mode; slot 33, rax read.
    void* first=Slot<void*(*)(void*)>(owner->Mode,33)(owner->Mode);
    // signature from call site 0x1402b6b15: rcx=mode, rdx=mode vtable; slot 34, rax read.
    void* second=Slot<void*(*)(void*,void*)>(owner->Mode,34)(owner->Mode,owner->Mode->Vtable);
    // signature from call site 0x1402b6b25: rcx=mode, rdx=mode vtable; slot 35, rax read.
    void* third=Slot<void*(*)(void*,void*)>(owner->Mode,35)(owner->Mode,owner->Mode->Vtable);
    // signature from call site 0x1402b6b35: rcx=mode, rdx=mode vtable; slot 32, rax read.
    void* fourth=Slot<void*(*)(void*,void*)>(owner->Mode,32)(owner->Mode,owner->Mode->Vtable);
    RefreshCamera(owner,first,true,0x1402b6b68);
    RefreshCamera(owner,second,false,0x1402b6c94);
    RefreshCamera(owner,third,false,0x1402b6dbf);
    if (fourth) {
        // signature from call site 0x1402b6ef1: rcx=fourth, edx=0; slot 10.
        Slot<void(*)(void*,std::uint32_t)>(fourth,10)(fourth,0);
    }
}
REIMPL_REPLACE(0x1402b6aa0, leaf::Refresh_Mode_Cameras_QS);
}

namespace {
struct SmallText { void* Data; Bytes Inline[8]; std::uint16_t State; Bytes Pad12[6]; };
static_assert(offsetof(SmallText, Data)==0);
static_assert(offsetof(SmallText, Inline)==8);
static_assert(offsetof(SmallText, State)==0x10);
static_assert(sizeof(SmallText)==0x18);
// TacticalCombatantDataPackClass, RTTI vtable 0x140865db0.
// Packed only because the original writes qwords at the unaligned +0x1c/+0x24.
#pragma pack(push,1)
struct TacticalPack {
    void* Vtable; std::uint64_t ReferenceA, ReferenceB; std::int32_t Id;
    std::uint64_t PositionA, PositionB; std::uint32_t PositionC; Bytes Pad30[0x10];
    std::int64_t Key; Bytes Pad48[0x24]; std::uint32_t Counter; std::uint8_t Flag;
    Bytes Pad71[7]; std::uint64_t StateA, StateB, StateC;
    SmallText Text90, TextA8; Bytes VectorC0[0x18]; SmallText TextD8;
    std::int32_t State; std::uint8_t PadF4; std::uint16_t Flags; std::uint8_t PadF7;
    std::uint64_t ReferenceF8; std::int64_t Key100, Key108, Key110; std::uint32_t Count;
    Bytes Pad11C[0x14]; std::uint16_t Options; Bytes Pad132[6]; void* Settings;
    std::uint8_t Enabled; Bytes Pad141[3]; std::uint32_t Counter144;
    void* Target; std::uint32_t Value; std::int32_t Index; Bytes Pad158[0x10];
    game_stl::String Name; Bytes Pad188[0xc]; std::int32_t OtherIndex;
};
#pragma pack(pop)
#define QS_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
QS_FIELD(TacticalPack,Vtable,0);QS_FIELD(TacticalPack,ReferenceA,8);QS_FIELD(TacticalPack,ReferenceB,0x10);
QS_FIELD(TacticalPack,Id,0x18);QS_FIELD(TacticalPack,PositionA,0x1c);QS_FIELD(TacticalPack,PositionB,0x24);QS_FIELD(TacticalPack,PositionC,0x2c);
QS_FIELD(TacticalPack,Key,0x40);QS_FIELD(TacticalPack,Counter,0x6c);QS_FIELD(TacticalPack,Flag,0x70);
QS_FIELD(TacticalPack,StateA,0x78);QS_FIELD(TacticalPack,StateB,0x80);QS_FIELD(TacticalPack,StateC,0x88);
QS_FIELD(TacticalPack,Text90,0x90);QS_FIELD(TacticalPack,TextA8,0xa8);QS_FIELD(TacticalPack,VectorC0,0xc0);QS_FIELD(TacticalPack,TextD8,0xd8);
QS_FIELD(TacticalPack,State,0xf0);QS_FIELD(TacticalPack,Flags,0xf5);QS_FIELD(TacticalPack,ReferenceF8,0xf8);
QS_FIELD(TacticalPack,Key100,0x100);QS_FIELD(TacticalPack,Key108,0x108);QS_FIELD(TacticalPack,Key110,0x110);QS_FIELD(TacticalPack,Count,0x118);
QS_FIELD(TacticalPack,Options,0x130);QS_FIELD(TacticalPack,Settings,0x138);QS_FIELD(TacticalPack,Enabled,0x140);QS_FIELD(TacticalPack,Counter144,0x144);
QS_FIELD(TacticalPack,Target,0x148);QS_FIELD(TacticalPack,Value,0x150);QS_FIELD(TacticalPack,Index,0x154);QS_FIELD(TacticalPack,Name,0x168);QS_FIELD(TacticalPack,OtherIndex,0x194);
void ResetSmallText(SmallText& text) {
    if (!text.Data) return;
    if (text.Data!=text.Inline) {
        // Original imports: GetProcessHeap 0x1407fd208, HeapFree 0x1407fd210.
        HeapFree(GetProcessHeap(),0,text.Data);
        text.Data=text.Inline;
    }
    text.State=0x200;
}
}
namespace leaf {
void Reset_Tactical_Combatant_QS(void* self) {
    auto* pack=static_cast<TacticalPack*>(self);
    void* settings=pack->Settings;
    gameobject::Install_Tactical_Data_Table(self);
    pack->ReferenceA=0;pack->ReferenceB=0;pack->Flags=0;
    pack->PositionA=0;pack->PositionB=0;pack->PositionC=0;pack->Id=-1;
    pack->Key=-1;pack->State=-1;pack->StateA=0;pack->StateB=0;pack->StateC=0;
    pack->ReferenceF8=0;pack->Key100=-1;pack->Key108=-1;pack->Key110=-1;
    pack->OtherIndex=-1;pack->Count=0;pack->Options=0x101;
    if (settings) {Destroy_Eleven_Trees_QQ(settings);game_stl::Game_Delete(settings,0x160);}
    pack->Settings=nullptr;pack->Name.Size=0;pack->Counter144=0;pack->Enabled=1;
    pack->Counter=0;pack->Flag=0;pack->Target=nullptr;pack->Value=0;pack->Index=-1;
    if (pack->Name.Capacity>=16) pack->Name.Pointer[0]=0;
    else pack->Name.Buffer[0]=0;
    game_stl::Tidy(&pack->Name);
    ResetSmallText(pack->TextD8);
    engine::modes::Destroy_Indices(pack->VectorC0);
    ResetSmallText(pack->TextA8);ResetSmallText(pack->Text90);
}
REIMPL_REPLACE(0x140380750, leaf::Reset_Tactical_Combatant_QS);
}

namespace {
struct WeightType { Bytes Pad0[0x70]; float Scale; Bytes Pad74[0x404]; std::int32_t Id; };
static_assert(offsetof(WeightType, Scale)==0x70);
static_assert(offsetof(WeightType, Id)==0x478);
struct WeightHolder { Bytes Pad0[0x28]; WeightType* Type; };
static_assert(offsetof(WeightHolder, Type)==0x28);
struct WeightSource { Bytes Pad0[0x28]; WeightHolder* Holder; Bytes Pad30[8]; std::uint64_t Context; };
static_assert(offsetof(WeightSource, Holder)==0x28);
static_assert(offsetof(WeightSource, Context)==0x38);
struct WeightRecord {
    Bytes Pad0[0x30]; void* Evaluator; float Initial; float Weight;
    Bytes Pad40[4]; float Budget; std::uint32_t Other; float BudgetCopy; std::uint32_t OtherCopy;
};
static_assert(offsetof(WeightRecord, Evaluator)==0x30);
static_assert(offsetof(WeightRecord, Initial)==0x38);
static_assert(offsetof(WeightRecord, Weight)==0x3c);
static_assert(offsetof(WeightRecord, Budget)==0x44);
static_assert(offsetof(WeightRecord, Other)==0x48);
static_assert(offsetof(WeightRecord, BudgetCopy)==0x4c);
static_assert(offsetof(WeightRecord, OtherCopy)==0x50);
struct WeightNode { WeightNode* Next; Bytes Pad8[0x10]; WeightRecord* Record; };
static_assert(offsetof(WeightNode, Next)==0);
static_assert(offsetof(WeightNode, Record)==0x18);
struct WeightOwner {
    Bytes Pad0[0x30]; WeightNode* Head; std::uint64_t Count; Bytes Pad40[0x28];
    std::uint32_t Counter; Bytes Pad6C[4]; std::uint32_t Counter2; std::uint8_t Flag;
    Bytes Pad75[3]; WeightSource* Source; std::uint32_t Counter3;
};
static_assert(offsetof(WeightOwner, Head)==0x30);
static_assert(offsetof(WeightOwner, Count)==0x38);
static_assert(offsetof(WeightOwner, Counter)==0x68);
static_assert(offsetof(WeightOwner, Counter2)==0x70);
static_assert(offsetof(WeightOwner, Flag)==0x74);
static_assert(offsetof(WeightOwner, Source)==0x78);
static_assert(offsetof(WeightOwner, Counter3)==0x80);
// Original PerceptionContextClass stack object at rsp+20: 0x58 bytes (the
// constructor 0x1403ef160 writes +0x40/+0x48/+0x50; the original later reuses
// the dead last qword rsp+70 as a spill slot). 0x50 here overran the cookie.
struct alignas(8) PerceptionContext { Bytes Storage[0x58]; };
static_assert(sizeof(PerceptionContext)==0x58);
struct ModifierRecord { float Value; Bytes Pad4[0x2c]; };
static_assert(offsetof(ModifierRecord, Value)==0);
static_assert(sizeof(ModifierRecord)==0x30);
struct ModifierNode {
    ModifierNode* Left; ModifierNode* Parent; ModifierNode* Right;
    std::uint8_t Color; std::uint8_t Nil; Bytes Pad1A[0xe];
    ModifierRecord* Begin; ModifierRecord* End; Bytes Pad38[8];
};
static_assert(offsetof(ModifierNode, Left)==0);
static_assert(offsetof(ModifierNode, Parent)==8);
static_assert(offsetof(ModifierNode, Right)==0x10);
static_assert(offsetof(ModifierNode, Nil)==0x19);
static_assert(offsetof(ModifierNode, Begin)==0x28);
static_assert(offsetof(ModifierNode, End)==0x30);
static_assert(sizeof(ModifierNode)==0x40);
struct ModifierTree { ModifierNode* Head; std::uint64_t Count; float Minimum, Maximum; std::uint8_t HasMinimum, HasMaximum; Bytes Pad1A[6]; };
static_assert(offsetof(ModifierTree, Head)==0);
static_assert(offsetof(ModifierTree, Minimum)==0x10);
static_assert(offsetof(ModifierTree, Maximum)==0x14);
static_assert(offsetof(ModifierTree, HasMinimum)==0x18);
static_assert(offsetof(ModifierTree, HasMaximum)==0x19);
static_assert(sizeof(ModifierTree)==0x20);
struct Settings { ModifierTree Trees[11]; };
static_assert(sizeof(Settings)==0x160);
struct DurationPack { Bytes Pad0[0x24]; std::uint32_t Counter; std::int32_t Duration; };
static_assert(offsetof(DurationPack, Counter)==0x24);
static_assert(offsetof(DurationPack, Duration)==0x28);
struct DurationType { Bytes Pad0[0x4f0]; std::uint32_t Duration; };
static_assert(offsetof(DurationType, Duration)==0x4f0);
struct DurationObject { Bytes Pad0[0xf0]; DurationPack* Pack; Bytes PadF8[8]; void* Active; Bytes Pad108[0x190]; DurationType* Type; };
static_assert(offsetof(DurationObject, Pack)==0xf0);
static_assert(offsetof(DurationObject, Active)==0x100);
static_assert(offsetof(DurationObject, Type)==0x298);
ModifierNode* Next(ModifierNode* n) {
    if (!n->Right->Nil) { n=n->Right; while (!n->Left->Nil) n=n->Left; }
    else { auto* p=n->Parent; while (!p->Nil && n==p->Right) {n=p;p=p->Parent;} n=p; }
    return n;
}
}
namespace leaf {
void Normalize_Plan_Weights_QS(void* self) {
    auto* owner=static_cast<WeightOwner*>(self);
    const float scale=owner->Source->Holder->Type->Scale;
    owner->Counter=0;owner->Counter2=0;owner->Flag=0;owner->Counter3=0;
    PerceptionContext context;
    Construct_Hash_Map_U32_JL(&context,owner->Source->Context);
    auto* type=owner->Source->Holder->Type;
    Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),type->Id);
    if (Owner_Index_Lookup_Field30(owner->Source)) {
        auto* other=static_cast<WeightType*>(Owner_Index_Lookup_Field30(owner->Source));
        Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),other->Id);
    }
    if (auto* other=static_cast<WeightType*>(First_Flagged62_Element_Entry(::players::Primary_Field<void>())))
        Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c5c>(),other->Id);
    float total=0.0f;
    for (auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        if (node->Record->Evaluator) {
            double value=static_cast<double>(node->Record->Weight);
            // PerceptionFunctionClass::Evaluate IAT 0x1407fd668:
            // signature from call site 0x1406138cb, rcx=evaluator, rdx=context, r8=double output.
            engine::ai::Evaluate_Perception(node->Record->Evaluator,&context,&value);
            node->Record->Weight=static_cast<float>(value);
            if (0.0f>node->Record->Weight) node->Record->Weight=0.0f;
            total=total+node->Record->Weight;
        }
    }
    for (auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        float weight;
        if (total==0.0f) {
            auto count=owner->Count;
            float divisor;
            if (static_cast<std::int64_t>(count)<0) {
                divisor=static_cast<float>(static_cast<std::int64_t>((count>>1)|(count&1)));
                divisor=divisor+divisor;
            } else divisor=static_cast<float>(static_cast<std::int64_t>(count));
            weight=1.0f/divisor; // 0x1407ffaf8 is 1.0f.
        } else weight=node->Record->Weight/total;
        node->Record->Weight=weight;
        node->Record->Initial=node->Record->Weight;
        node->Record->Budget=scale*node->Record->Weight;
        node->Record->BudgetCopy=node->Record->Budget;
        node->Record->OtherCopy=node->Record->Other;
    }
    statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<Bytes*>(&context));
}
REIMPL_REPLACE(0x1406137b0, leaf::Normalize_Plan_Weights_QS);

void Update_Effect_Duration_QS(void* self, void* object, void* target) {
    auto* obj=static_cast<DurationObject*>(object);
    if (!obj->Active) return;
    Apply_Named_Object_Effect(self,object,target,0,0);
    auto* pack=obj->Pack;
    pack->Counter=0;
    const float factor=collision::Object_Behavior_Factor(object,9);
    Settings settings;
    Construct_Eleven_Tree_Settings_LA(&settings);
    Merge_Object_Parameters_MC(object,&settings);
    void* compare=engine::modifiers::Float_Greater_Table(); // GreaterThan<float>.
    void* combine=engine::modifiers::Float_Plus_Table(); // Plus<float>.
    float total=0.0f;
    bool first=true;
    auto& tree=settings.Trees[6]; // rsp+100, original rbp+0, inside rsp+40 settings.
    for (auto* node=tree.Head->Left;node!=tree.Head;node=Next(node)) {
        if (node->Begin!=node->End) {
            float value=node->Begin->Value;
            for (auto* record=node->Begin;record!=node->End;++record) {
                // signature from call site 0x140706e84: rcx=comparator, rdx=record, r8=&value, slot 0 returns al.
                if (Slot<std::uint8_t(*)(void*,const void*,const float*)>(&compare,0)(&compare,record,&value)==1) value=record->Value;
            }
            if (first) {first=false;total=value;}
            else {
                // signature from call site 0x140706ecb: rcx=combiner, rdx=&total, r8=&value; slot 0 returns xmm0.
                total=Slot<float(*)(void*,const float*,const float*)>(&combine,0)(&combine,&total,&value);
            }
        }
    }
    if (tree.HasMinimum==1 && tree.Minimum>total) total=tree.Minimum;
    if (tree.HasMaximum==1 && !(tree.Maximum>total) && (std::isnan(total)||total!=tree.Maximum)) total=tree.Maximum;
    const float scaled=factor*(total+1.0f);
    const float duration=static_cast<float>(obj->Type->Duration)*scaled;
    pack->Duration=static_cast<std::int32_t>(_mm_cvttss_si64(_mm_set_ss(duration)));
    Destroy_Eleven_Trees_QQ(&settings);
}
REIMPL_REPLACE(0x140706d90, leaf::Update_Effect_Duration_QS);
}

namespace {
struct CableController {
    Bytes Pad0[0xd8]; void** Begin; void** End; Bytes PadE8[0x38];
    game_stl::String Name; Bytes Pad140[8]; float Parameter; Bytes Pad14C[4];
    std::uint32_t Value; Bytes Pad154[0x110]; float Speed; Bytes Pad268[1]; std::uint8_t Enabled;
    Bytes Pad26A[0x1e]; std::uint8_t Closed;
};
static_assert(offsetof(CableController, Begin)==0xd8);
static_assert(offsetof(CableController, End)==0xe0);
static_assert(offsetof(CableController, Name)==0x120);
static_assert(offsetof(CableController, Parameter)==0x148);
static_assert(offsetof(CableController, Value)==0x150);
static_assert(offsetof(CableController, Speed)==0x264);
static_assert(offsetof(CableController, Enabled)==0x269);
static_assert(offsetof(CableController, Closed)==0x288);
struct CablePack {
    Bytes Pad0[0x138]; std::uint32_t State; std::int32_t Counter; std::int32_t TargetId;
    Bytes Pad144[4]; CableController* Controller; Bytes Pad150[4]; std::int32_t Side;
};
static_assert(offsetof(CablePack, State)==0x138);
static_assert(offsetof(CablePack, Counter)==0x13c);
static_assert(offsetof(CablePack, TargetId)==0x140);
static_assert(offsetof(CablePack, Controller)==0x148);
static_assert(offsetof(CablePack, Side)==0x154);
struct CableTicket { Bytes Pad0[0x14]; float X, Y; Bytes Pad1C[0x2c]; std::int32_t Type; };
static_assert(offsetof(CableTicket, X)==0x14);
static_assert(offsetof(CableTicket, Y)==0x18);
static_assert(offsetof(CableTicket, Type)==0x48);
struct CableObject {
    void** Vtable; Bytes Pad8[0x70]; Vec3 Position; Bytes Pad84[0x24]; CableTicket* Ticket;
    Bytes PadB0[0x50]; CablePack* Pack;
};
static_assert(offsetof(CableObject, Position)==0x78);
static_assert(offsetof(CableObject, Ticket)==0xa8);
static_assert(offsetof(CableObject, Pack)==0x100);
struct CableBehavior {
    Bytes Pad0[0x18]; game_stl::String Name; Bytes Pad38[0x140]; float First, Second;
    Bytes Pad180[4]; float Delay, Transition; Bytes Pad18C[4]; float PositionParameter;
    Bytes Pad194[4]; float ControllerParameter; Bytes Pad19C[4]; game_stl::String ControllerName;
    std::uint32_t ControllerValue;
};
static_assert(offsetof(CableBehavior, Name)==0x18);
static_assert(offsetof(CableBehavior, First)==0x178);
static_assert(offsetof(CableBehavior, Second)==0x17c);
static_assert(offsetof(CableBehavior, Delay)==0x184);
static_assert(offsetof(CableBehavior, Transition)==0x188);
static_assert(offsetof(CableBehavior, PositionParameter)==0x190);
static_assert(offsetof(CableBehavior, ControllerParameter)==0x198);
static_assert(offsetof(CableBehavior, ControllerName)==0x1a0);
static_assert(offsetof(CableBehavior, ControllerValue)==0x1c0);
struct NameResultEntry { Bytes Pad0[0x10]; std::int32_t Id; };
static_assert(offsetof(NameResultEntry, Id)==0x10);
struct NameResult { NameResultEntry** Entries; std::uint64_t Count; };
static_assert(offsetof(NameResult, Entries)==0);
static_assert(offsetof(NameResult, Count)==8);
struct RegistryHolder { Bytes Pad0[0x18]; void* Registry; };
static_assert(offsetof(RegistryHolder, Registry)==0x18);
CableObject* CableTarget(CablePack* pack, CableBehavior* behavior) {
    if (!pack) return nullptr;
    auto* result=static_cast<NameResult*>(leaf::Find_Crc_Keyed_Entry(pack,*reinterpret_cast<const std::string*>(&behavior->Name)));
    std::int32_t id;
    if (result->Count) id=(*result->Entries)->Id;
    else { id=pack->TargetId; if (id<0) return nullptr; }
    auto* holder=*engine::modes::Manager_Field<RegistryHolder*,0x38>();
    return static_cast<CableObject*>(collision::Find_Object_By_Id(holder->Registry,static_cast<std::uint32_t>(id)));
}
void CableVisible(CableController* c, std::int32_t index, std::uint8_t visible) {
    leaf::Set_Cable_Particle_Fixed_ACH(c,index,visible);
}
std::int32_t CablePosition(CableController* c, const void* position, float parameter) {
    return leaf::Add_Cable_Particle_ACH(c,position,parameter,1);
}
}
namespace leaf {
bool Advance_Cable_State_QS(void* self, void* object) {
    auto* behavior=static_cast<CableBehavior*>(self);
    auto* obj=static_cast<CableObject*>(object);
    auto* pack=obj->Pack;
    if (obj->Ticket && obj->Ticket->Type!=0x26) {
        if (pack) Close_Cable_Lua_Controller_CX(self,pack);
        return true;
    }
    if (!pack || !pack->Controller) return false;
    auto* controller=pack->Controller;
    ++pack->Counter;
    auto* target=CableTarget(obj->Pack,behavior);
    if (!target) {
        CableVisible(controller,0,0);
        controller->Closed=1; controller->Speed=35.0f; // 0x420c0000.
        leaf::al3DCable_Remove_Collision_Body_ACL(controller,0);
        pack->State=6;pack->Counter=-1;
        return true;
    }
    Set_Cable_Collision_PH(self,controller,1,target,0);
    Advance_Path_Position_QR(self,object,target,pack,0);
    const float counter=static_cast<float>(pack->Counter);
    // jbe on comiss also takes the unordered path.
    if (behavior->Delay>counter) {
        const auto last=static_cast<std::int32_t>(controller->End-controller->Begin)-1;
        float point[4]; std::memcpy(point,&obj->Position,sizeof(Vec3)); // rsp+30..40.
        const auto index=CablePosition(controller,point,behavior->PositionParameter);
        if (index!=last && index>1) CableVisible(controller,index-1,0);
    } else if ((behavior->Transition+behavior->Delay)>counter) {
        const auto last=static_cast<std::int32_t>(controller->End-controller->Begin)-1;
        CableVisible(controller,last,1);
        float point[4]; std::memcpy(point,&obj->Position,sizeof(Vec3));
        reimpl::original<void(*)(void*,std::int32_t,const void*)>(0x1407b04c0)(controller,last,point);
        CableVisible(controller,0,1);
    } else {
        CableVisible(controller,static_cast<std::int32_t>(controller->End-controller->Begin)-1,0);
        pack->State=4;pack->Counter=0; // original qword store at +0x138.
        // signature from call site 0x1406f33c5: rcx=object, edx=1; slot 2 returns rax.
        if (void* component=Slot<void*(*)(void*,std::uint32_t)>(object,2)(object,1)) {
            // signature from call site 0x1406f33d3: rcx=component, rdx=its vtable; slot 80, return ignored.
            Slot<void(*)(void*,void*)>(component,80)(component,*static_cast<void**>(component));
        }
    }
    if (pack->Side==-1) {
        const float x=obj->Position.X, y=obj->Position.Y;
        const float endX=x+obj->Ticket->X*100.0f;
        const float endY=y+obj->Ticket->Y*100.0f;
        const float a=(y-endY)*target->Position.X;
        const float b=(target->Position.Y-endY)*x;
        const float c=(target->Position.Y-y)*endX;
        pack->Side=((a-b)+c)<0.0f;
    }
    return false;
}
REIMPL_REPLACE(0x1406f3180, leaf::Advance_Cable_State_QS);

} // namespace leaf

namespace {
struct SavedRow {
    std::uint32_t X,Y,Z; Bytes PadC[0xc]; std::int32_t* Ids; std::int32_t Count;
    Bytes Pad24[4]; std::uint32_t Value; Bytes Pad2C[4]; game_stl::String Name;
    std::uint8_t Flag; Bytes Pad51[7];
};
QS_FIELD(SavedRow,X,0);QS_FIELD(SavedRow,Y,4);QS_FIELD(SavedRow,Z,8);
QS_FIELD(SavedRow,Ids,0x18);QS_FIELD(SavedRow,Count,0x20);QS_FIELD(SavedRow,Value,0x28);
QS_FIELD(SavedRow,Name,0x30);QS_FIELD(SavedRow,Flag,0x50);static_assert(sizeof(SavedRow)==0x58);
struct SavedReference { Bytes Pad0[0x11c]; std::uint32_t Id; };
QS_FIELD(SavedReference,Id,0x11c);
struct SavedItem {
    std::uint32_t Key; Bytes Pad4[4]; SavedReference* Reference; std::uint32_t Value;
    Vec3 First,Second; std::uint8_t A,B,C; Bytes Pad2F[1];
};
QS_FIELD(SavedItem,Key,0);QS_FIELD(SavedItem,Reference,8);QS_FIELD(SavedItem,Value,0x10);
QS_FIELD(SavedItem,First,0x14);QS_FIELD(SavedItem,Second,0x20);
QS_FIELD(SavedItem,A,0x2c);QS_FIELD(SavedItem,B,0x2d);QS_FIELD(SavedItem,C,0x2e);static_assert(sizeof(SavedItem)==0x30);
struct PersistentNode { Bytes Pad0[0x20]; std::int32_t* Ids; std::int32_t Count; };
QS_FIELD(PersistentNode,Ids,0x20);QS_FIELD(PersistentNode,Count,0x28);
struct SavedOwnerId { Bytes Pad0[0x4c]; std::uint32_t Id; };
QS_FIELD(SavedOwnerId,Id,0x4c);
struct SaveOwner {
    Bytes Pad0[0x20]; void* Mode; Bytes Pad28[0x448]; SavedRow* FirstRows; std::int32_t FirstCount;
    Bytes Pad47C[0xc]; SavedRow* SecondRows; std::int32_t SecondCount; Bytes Pad494[4];
    Bytes FirstMap[0x40], SecondMap[0x40]; std::uint64_t Value518;
    std::uint32_t Value520,Value524; SavedReference* Reference; std::uint32_t Value530;
    Bytes Pad534[4]; std::uint32_t Value538,Value53C; Bytes Pad540[0xb8];
    SavedItem* Items; std::int32_t ItemCount; Bytes Pad604[0x14]; std::uint32_t Value618,Value61C;
};
QS_FIELD(SaveOwner,Mode,0x20);QS_FIELD(SaveOwner,FirstRows,0x470);QS_FIELD(SaveOwner,FirstCount,0x478);
QS_FIELD(SaveOwner,SecondRows,0x488);QS_FIELD(SaveOwner,SecondCount,0x490);QS_FIELD(SaveOwner,FirstMap,0x498);QS_FIELD(SaveOwner,SecondMap,0x4d8);
QS_FIELD(SaveOwner,Value518,0x518);QS_FIELD(SaveOwner,Value520,0x520);QS_FIELD(SaveOwner,Value524,0x524);
QS_FIELD(SaveOwner,Reference,0x528);QS_FIELD(SaveOwner,Value530,0x530);QS_FIELD(SaveOwner,Value538,0x538);QS_FIELD(SaveOwner,Value53C,0x53c);
QS_FIELD(SaveOwner,Items,0x5f8);QS_FIELD(SaveOwner,ItemCount,0x600);QS_FIELD(SaveOwner,Value618,0x618);QS_FIELD(SaveOwner,Value61C,0x61c);
std::int32_t OwnerCount() {
    return static_cast<std::int32_t>((static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>()))>>3);
}
// Keep every writer call, including those after failure (bitwise accumulation).
struct SaveStream {
    ChunkWriterClass* Writer;
    std::uint8_t Good=1;
    void Begin(std::uint32_t id) { Good&=static_cast<std::uint8_t>(Writer->ChunkWriterClass::Begin_Chunk(id)); }
    void End() { Good&=static_cast<std::uint8_t>(Writer->ChunkWriterClass::End_Chunk()); }
    void BeginMicro(std::uint8_t id) { Good&=static_cast<std::uint8_t>(Writer->ChunkWriterClass::Begin_Micro_Chunk(id)); }
    void EndMicro() { Good&=static_cast<std::uint8_t>(Writer->ChunkWriterClass::End_Micro_Chunk()); }
    void Write(const void* data,std::int32_t size) { Good&=static_cast<std::uint8_t>(Writer->ChunkWriterClass::Write(data,size,nullptr)); }
    template<class Address> void Micro(std::uint8_t id, Address address,std::int32_t size) {
        BeginMicro(id);Write(address(),size);EndMicro();
    }
};
void SaveRows(SaveStream& stream, SavedRow*& rows, std::int32_t& count, std::uint32_t chunk,std::uint32_t idsChunk) {
    for (std::int32_t i=0;i<count;++i) {
        stream.Begin(chunk);
        stream.Micro(0,[&] {return &rows[i].X;},4);
        stream.Micro(1,[&] {return &rows[i].Y;},4);
        stream.Micro(2,[&] {return &rows[i].Z;},4);
        stream.BeginMicro(0x12);
        stream.Good&=static_cast<std::uint8_t>(stream.Writer->ChunkWriterClass::Write_String(rows[i].Name.c_str(),nullptr));
        stream.EndMicro();
        stream.Micro(0x1c,[&] {return &rows[i].Flag;},1);
        stream.Micro(0x1f,[&] {return &rows[i].Value;},4);
        stream.End();
        auto* row=rows+i;
        const auto entries=row->Count;
        stream.Begin(idsChunk);
        for (std::int32_t j=0;j<entries;++j) stream.Micro(4,[&] {return row->Ids+j;},4);
        stream.End();
    }
}
PersistentNode* Persistent(Bytes* map,void* result,const void* key) {
    return *static_cast<PersistentNode**>(leaf::Insert_Persistent_Units_QP(map,result,key));
}
void SavePersistent(SaveStream& stream,PersistentNode* node,std::uint32_t chunk) {
    const auto count=node->Count;
    stream.Begin(chunk);
    for (std::int32_t i=0;i<count;++i) stream.Micro(4,[&] {return node->Ids+i;},4);
    stream.End();
}
}
namespace leaf {
std::uint8_t Save_Mode_State_QS(void* self, void* writer) {
    auto* owner=static_cast<SaveOwner*>(self);
    SaveStream stream{static_cast<ChunkWriterClass*>(writer)};
    stream.Begin(0x460);stream.Begin(0x46b);
    void* identity=self;
    stream.Micro(10,[&] {return &identity;},8);
    foundation::note_saved_identity(reinterpret_cast<std::uintptr_t>(identity));
    stream.Micro(0x1b,[&] {return &owner->Value61C;},4);
    stream.Micro(0x1e,[&] {return &owner->Value618;},4);
    stream.End();
    SaveRows(stream,owner->FirstRows,owner->FirstCount,0x463,0x461);
    SaveRows(stream,owner->SecondRows,owner->SecondCount,0x464,0x462);
    // signature from call site 0x1402bbffa: rcx=mode; slot 28, eax is tested.
    if (Slot<std::int32_t(*)(void*)>(owner->Mode,28)(owner->Mode)==0) {
        for (std::int32_t i=0;i<OwnerCount();++i) {
            auto* entry=static_cast<SavedOwnerId*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
            if (!entry) continue;
            std::uint32_t key=entry->Id;
            // Four distinct 16-byte stack results in the original (rsp+20,30,40,50).
            alignas(8) Bytes resultA[16],resultB[16],resultC[16],resultD[16];
            if (Persistent(owner->FirstMap,resultA,&key)->Count!=0 || Persistent(owner->SecondMap,resultB,&key)->Count!=0) {
                stream.Begin(0x491);stream.Begin(0x492);
                stream.Micro(0x20,[&] {return &key;},4);stream.End();
                auto* first=Persistent(owner->FirstMap,resultC,&key);
                SavePersistent(stream,first,0x493);
                auto* second=Persistent(owner->SecondMap,resultD,&key);
                SavePersistent(stream,second,0x494);
                stream.End();
            }
        }
        // Original home-space local is 16 bytes, only its first dword is serialized.
        std::uint32_t reference[4]{};
        if (owner->Reference) reference[0]=owner->Reference->Id;
        stream.Begin(0x469);
        stream.Micro(3,[&] {return &owner->Value518;},8);
        stream.Micro(4,[&] {return &owner->Value538;},4);
        stream.Micro(5,[&] {return &owner->Value53C;},4);
        stream.Micro(6,[&] {return &owner->Value530;},4);
        stream.Micro(7,[&] {return &owner->Value520;},4);
        stream.Micro(8,[&] {return &owner->Value524;},4);
        stream.Micro(9,[&] {return reference;},4);
        stream.End();
    }
    if (owner->ItemCount>0) {
        stream.Begin(0x480);
        for (std::int32_t i=0;i<owner->ItemCount;++i) {
            auto* item=owner->Items+i;
            if (!item->Reference) continue;
            stream.Begin(0x481);
            stream.Micro(0x13,[&] {return &item->Key;},4);
            std::uint32_t id=item->Reference ? item->Reference->Id : 0;
            stream.Micro(0x14,[&] {return &id;},4);
            stream.Micro(0x15,[&] {return &item->Value;},4);
            stream.BeginMicro(0x16);stream.Write(&item->First.X,4);stream.Write(&item->First.Y,4);stream.Write(&item->First.Z,4);stream.EndMicro();
            stream.BeginMicro(0x17);stream.Write(&item->Second.X,4);stream.Write(&item->Second.Y,4);stream.Write(&item->Second.Z,4);stream.EndMicro();
            stream.Micro(0x18,[&] {return &item->A;},1);
            stream.Micro(0x19,[&] {return &item->B;},1);
            stream.Micro(0x1a,[&] {return &item->C;},1);
            stream.End();
        }
        stream.End();
    }
    stream.End();
    return stream.Good;
}
REIMPL_REPLACE(0x1402bba70, leaf::Save_Mode_State_QS);
}
