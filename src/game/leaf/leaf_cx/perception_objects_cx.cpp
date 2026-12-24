#include "game/ai/perceptual_wrappers.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/singletons.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
namespace {
struct FogTreeHeaderCX {FogTreeHeaderCX* Left;FogTreeHeaderCX* Parent;FogTreeHeaderCX* Right;std::uint16_t ColorNil;};
struct FoggedForceCX {void* Primary;std::uint8_t Gap8[0x10];void* Secondary;std::uint8_t Gap20[0x68];std::uint32_t Words[4];std::uint32_t Kind,Unused;FogTreeHeaderCX* Head;std::uint64_t Size;void* Listener;std::uint64_t FieldB8;std::uint8_t Flag;std::uint8_t GapC1[7];std::uint64_t FieldC8;std::uint32_t Code;std::uint8_t GapD4[4];void* Object;};
struct LocationListNodeCX {LocationListNodeCX* Next;LocationListNodeCX* Previous;std::uint64_t Data;};
struct LocationOwnerCX {std::uint8_t Gap0[0x88];void* Listener;std::uint8_t Gap90[0x28];LocationListNodeCX* Head;std::uint8_t GapC0[8];void* Begin;void* End;void* Capacity;};
static_assert(offsetof(FoggedForceCX,Words)==0x88 && offsetof(FoggedForceCX,Head)==0xa0 && offsetof(FoggedForceCX,Listener)==0xb0 && offsetof(FoggedForceCX,Code)==0xd0 && offsetof(FoggedForceCX,Object)==0xd8 && sizeof(FoggedForceCX)==0xe0);
static_assert(offsetof(LocationOwnerCX,Head)==0xb8 && offsetof(LocationOwnerCX,Begin)==0xc8 && offsetof(LocationOwnerCX,End)==0xd0);
static_assert(sizeof(LocationListNodeCX)==0x18 && offsetof(FogTreeHeaderCX,ColorNil)==0x18);
}
namespace leaf {
void* Construct_Fogged_Planet_Force_Evaluator_CX(void* self,void* object,std::uint32_t code,void* source,const std::uint32_t* words,std::uint32_t kind) {
    std::array<std::uint32_t,4> cached;std::memcpy(cached.data(),words,16);
    game::Construct_Perceptual_Evaluator(self);auto* view=static_cast<FoggedForceCX*>(self);
    view->Primary=reimpl::at<void>(0x1408c1520);view->Secondary=reimpl::at<void>(0x1408c1570);view->Unused=0;view->Kind=kind;std::memcpy(view->Words,cached.data(),16);view->Head=nullptr;view->Size=0;
    auto* head=reimpl::call<FogTreeHeaderCX*>(0x140769c58,std::uint64_t{0x80});head->Left=head;head->Parent=head;head->Right=head;head->ColorNil=0x101;view->Head=head;
    view->Primary=reimpl::at<void>(0x1408c1608);view->Secondary=reimpl::at<void>(0x1408c1670);view->Listener=reimpl::at<void>(0x1408c1688);view->FieldB8=0;view->Flag=0;view->FieldC8=0;view->Code=code;view->Object=object;
    auto* manager=statics::Signal_Generator();leaf::Attach_Signal_If_Present_QP(manager,source,&view->Listener,std::int32_t{0xe});return self;
}
REIMPL_REPLACE(0x1406d83c0,Construct_Fogged_Planet_Force_Evaluator_CX);
void Destroy_Space_Location_Evaluator_CX(void* self) {engine::ai::Destroy_Location_Evaluator_Contents(self);}
REIMPL_REPLACE(0x1406d1b60,Destroy_Space_Location_Evaluator_CX);
}
