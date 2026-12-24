#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/statics/singletons.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <bit>
#include <vector>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
namespace {
class ReferenceCP {
public:
    virtual void Add_Ref()=0;
    virtual void Release()=0;
};
struct SignalSourceCP { std::uint8_t Pad0[0x38];std::uint8_t Signal; };
struct SignalCounterCP {
    std::uint8_t Pad0[0x30];std::uint8_t Listener;
    std::uint8_t Pad31[0x40-0x31];std::int32_t Count;
};
struct CompletionOwnerCP {
    std::uint8_t Pad0[0x30];std::uint8_t Listener;
    std::uint8_t Pad31[0x40-0x31];std::vector<std::int32_t> IDs;
    ReferenceCP* Reference;
};
struct CompletionObjectCP { std::uint8_t Pad0[0x50];std::int32_t ID; };
struct RetainedTargetCP {
    std::uint8_t Pad0[0x28];std::uint8_t Listener;
    std::uint8_t Pad29[0x120-0x29];ReferenceCP* Target;
};
static_assert(offsetof(SignalSourceCP,Signal)==0x38);
static_assert(offsetof(SignalCounterCP,Listener)==0x30);
static_assert(offsetof(SignalCounterCP,Count)==0x40);
static_assert(offsetof(CompletionOwnerCP,Listener)==0x30);
static_assert(offsetof(CompletionOwnerCP,IDs)==0x40);
static_assert(offsetof(CompletionOwnerCP,Reference)==0x58);
static_assert(offsetof(CompletionObjectCP,ID)==0x50);
static_assert(offsetof(RetainedTargetCP,Listener)==0x28);
static_assert(offsetof(RetainedTargetCP,Target)==0x120);
void* Signal_Node_CP(void* object) {
    return object ? &static_cast<SignalSourceCP*>(object)->Signal : nullptr;
}
void Register_Signal_CP(void* source,void* listener,std::int32_t signal) {
    auto* manager=statics::Signal_Generator();
    leaf::Attach_Signal_If_Present_QP(manager,source,listener,signal);
}
}
namespace leaf {
// Original names unknown. Each registration queries the singleton anew because
// preceding signal callbacks may mutate its state.
void Register_Object_Triple_Signals_CP(void* object, void* source) {
    auto* self=static_cast<SignalCounterCP*>(object);
    self->Count=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(self->Count)+1u);
    auto* node=Signal_Node_CP(source);
    Register_Signal_CP(node,&self->Listener,0x29);
    Register_Signal_CP(node,&self->Listener,0xb);
    Register_Signal_CP(node,&self->Listener,0x10);
}
REIMPL_REPLACE(0x1406ae570, Register_Object_Triple_Signals_CP);
void Change_Target_And_Register_Signal_CP(void* object, void* reference, void* sender, std::int32_t signal) {
    leaf::Set_Ref_Field_28(object,reference);
    void* listener=object ? &static_cast<SignalCounterCP*>(object)->Listener : nullptr;
    Register_Signal_CP(sender,listener,signal);
}
REIMPL_REPLACE(0x1406afe00, Change_Target_And_Register_Signal_CP);
void Register_Object_Completion_CP(void* object, void* source, std::uint8_t alternate) {
    auto* self=static_cast<CompletionOwnerCP*>(object);
    void* listener=object ? &self->Listener : nullptr;
    Register_Signal_CP(Signal_Node_CP(source),listener,alternate?8:5);
    // Native code reads both the source ID and vector after the callback.
    self->IDs.push_back(static_cast<CompletionObjectCP*>(source)->ID);
}
REIMPL_REPLACE(0x14072bfe0, Register_Object_Completion_CP);
void Change_Completion_Reference_CP(void* object, void* reference, void* target) {
    leaf::Set_Ref_Field_28(object,reference);
    auto* self=static_cast<CompletionOwnerCP*>(object);
    auto* retained=static_cast<ReferenceCP*>(target);
    if (self->Reference!=retained) {
        if (self->Reference) self->Reference->Release();
        self->Reference=retained;
        if (!retained) return;
        retained->Add_Ref();
    } else if (!retained) return;
    void* listener=object ? &self->Listener : nullptr;
    auto* source=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x60>(retained));
    Register_Signal_CP(Signal_Node_CP(source),listener,0x10);
}
REIMPL_REPLACE(0x14072c090, Change_Completion_Reference_CP);
void Retain_First_Target_And_Register_CP(void* object, void* target) {
    auto* self=static_cast<RetainedTargetCP*>(object);
    if (self->Target || !target) return;
    self->Target=static_cast<ReferenceCP*>(target);
    self->Target->Add_Ref();
    auto* source=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x60>(self->Target));
    Register_Signal_CP(Signal_Node_CP(source),&self->Listener,0x1b);
    source=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x60>(self->Target));
    Register_Signal_CP(Signal_Node_CP(source),&self->Listener,0x10);
}
REIMPL_REPLACE(0x1406d05c0, Retain_First_Target_And_Register_CP);
}
