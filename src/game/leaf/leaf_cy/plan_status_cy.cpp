#include "game/lua/script/space_ambush_status.hpp"
#include "game/lua/script/free_store_movement_status.hpp"
#include "game/ai/property_lists.hpp"
#include "game/ai/plan_reference_list.hpp"
#include "game/lua/script/story_event_wrapper.hpp"
#include "game/lua/script/story_plot_wrapper.hpp"
#include "leaf_api_cy.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
namespace {
struct BlockingBase { void* PrimaryVTable; std::uint8_t Unknown08[0x28]; void* SecondaryVTable; };
static_assert(sizeof(BlockingBase)==0x38);
static_assert(offsetof(BlockingBase,SecondaryVTable)==0x30);
struct MovementBlock { BlockingBase Base; void* Script; std::uint16_t Flags; std::uint8_t Unknown42[6]; void* Fleet; void* Destination; void* Player; std::uint32_t RouteFlags; };
static_assert(offsetof(MovementBlock,Script)==0x38);
static_assert(offsetof(MovementBlock,Flags)==0x40);
static_assert(offsetof(MovementBlock,Fleet)==0x48);
static_assert(offsetof(MovementBlock,RouteFlags)==0x60);
struct AmbushBlock { BlockingBase Base; void* Script; std::uint32_t State; std::uint16_t Flags; std::uint16_t Unknown46; void* Target; std::int32_t Owner; std::uint32_t AmbushState; float Delay; std::uint32_t Unknown5c; void* FirstResult; void* SecondResult; };
static_assert(offsetof(AmbushBlock,State)==0x40);
static_assert(offsetof(AmbushBlock,Flags)==0x44);
static_assert(offsetof(AmbushBlock,Target)==0x48);
static_assert(offsetof(AmbushBlock,Owner)==0x50);
static_assert(offsetof(AmbushBlock,AmbushState)==0x54);
static_assert(offsetof(AmbushBlock,Delay)==0x58);
static_assert(offsetof(AmbushBlock,FirstResult)==0x60);
static_assert(offsetof(AmbushBlock,SecondResult)==0x68);
struct ListAnchor { ListAnchor* Next; ListAnchor* Previous; void* Object; };
struct PlanList { void* VTable; ListAnchor Head; void* Cursor; std::uint64_t Reserved; std::uint32_t Count; std::uint32_t Revision; std::int32_t EventID; std::uint32_t Unknown3c; void* EventSource; void* Owner; };
static_assert(offsetof(PlanList,Head)==8);
static_assert(offsetof(PlanList,Cursor)==0x20);
static_assert(offsetof(PlanList,Count)==0x30);
static_assert(offsetof(PlanList,Revision)==0x34);
static_assert(offsetof(PlanList,EventID)==0x38);
static_assert(offsetof(PlanList,EventSource)==0x40);
static_assert(offsetof(PlanList,Owner)==0x48);
struct StoryWrapper { std::uint8_t Unknown00[0x20]; std::uint32_t TypeID; std::uint8_t Unknown24[0x14]; void* Story; void* Script; };
static_assert(sizeof(StoryWrapper)==0x48);
static_assert(offsetof(StoryWrapper,TypeID)==0x20);
static_assert(offsetof(StoryWrapper,Story)==0x38);
static_assert(offsetof(StoryWrapper,Script)==0x40);
struct Marshaller { void* VTable; };
struct ContrastRecord { void* Target; std::uint8_t Unknown08[0x40]; std::uint32_t Count; float Total; };
static_assert(sizeof(ContrastRecord)==0x50);
static_assert(offsetof(ContrastRecord,Count)==0x48);
static_assert(offsetof(ContrastRecord,Total)==0x4c);
struct ContrastOwner { std::uint8_t Unknown00[0xe8]; ContrastRecord* Begin; ContrastRecord* End; };
static_assert(offsetof(ContrastOwner,Begin)==0xe8);
static_assert(offsetof(ContrastOwner,End)==0xf0);
std::uint64_t ContrastCount(const ContrastOwner* owner) {
    const auto bytes=std::uintptr_t(owner->End)-std::uintptr_t(owner->Begin);
    return std::uint64_t(std::bit_cast<std::int64_t>(bytes)/80);
}
__declspec(noinline) float AddContrast(float first,float second) { return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(first),_mm_set_ss(second))); }
struct CellHash { float LoadFactor; float MaxLoadFactor; void* Head; std::uint64_t Count; void* Buckets; void* BucketEnd; void* BucketCapacity; std::uint64_t Mask; std::uint64_t BucketCount; };
static_assert(sizeof(CellHash)==0x40);
struct VisibleCells { std::uint8_t Unknown00[0xb0]; CellHash Cells; };
static_assert(offsetof(VisibleCells,Cells)==0xb0);
struct CellValue { std::uint32_t Key; std::uint8_t Marked; };
struct InsertResult { void* Node; std::uint8_t Inserted; };
static_assert(offsetof(InsertResult,Inserted)==8);
}
namespace leaf {
void* Construct_Free_Store_Movement_Status_CY(void* self) {
    return engine::lua::Construct_Free_Store_Movement_Status(self);
}
REIMPL_REPLACE(0x14071f630,Construct_Free_Store_Movement_Status_CY);
void* Construct_Space_Ambush_Status_CY(void* self) {return engine::lua::Construct_Space_Ambush_Status(self);}
REIMPL_REPLACE(0x140739f90,Construct_Space_Ambush_Status_CY);
void* Construct_Plan_Reference_List_CY(void* self,void* owner) {
    auto* list=static_cast<PlanList*>(self);
    list->Revision=1; list->Count=0;
    list->Head.Previous=nullptr; list->Head.Object=nullptr; list->Cursor=nullptr;
    list->Head.Previous=&list->Head; list->Reserved=0; list->Head.Next=&list->Head;
    engine::ai::Install_Plan_Reference_List_Table(list);
    list->EventID=-999; list->EventSource=nullptr;
    list->Cursor=nullptr; list->Head.Object=nullptr; list->Owner=owner;
    return self;
}
REIMPL_REPLACE(0x1407258c0,Construct_Plan_Reference_List_CY);
void* Construct_Contrast_Marshaller_CY(void* self) {
    static_cast<Marshaller*>(self)->VTable=const_cast<void*>(engine::ai::Contrast_Marshaller_Table());
    engine::ai::Contrast_Marshaller_Instance_Storage()=self;
    return self;
}
REIMPL_REPLACE(0x14072aa50,Construct_Contrast_Marshaller_CY);
void* Create_Story_Plot_Wrapper_CY(void* plot,void* script) {
    return engine::lua::New_Story_Plot_Value(plot,script);
}
REIMPL_REPLACE(0x1407243c0,Create_Story_Plot_Wrapper_CY);
void* Create_Story_Event_Wrapper_CY(void* event,void* script) {
    return engine::lua::New_Story_Event_Value(event,script);
}
REIMPL_REPLACE(0x14073e590,Create_Story_Event_Wrapper_CY);
void Add_Matching_Contrast_Statistics_CY(void*,void* self,void* source,void* target) {
    if(!self || !source || !target) return;
    auto* owner=static_cast<ContrastOwner*>(self);
    if(!ContrastCount(owner)) return;
    std::uint32_t index=0;
    do {
        if(owner->Begin[index].Target==target) {
            ++owner->Begin[index].Count;
            // The record pointer is captured after Count changes, before the
            // callback. A callback replacing Begin does not redirect this write.
            auto* captured=owner->Begin;
            const float value=static_cast<float>(leaf::Get_Type_Scaled_Value_MC(source));
            captured[index].Total=AddContrast(value,captured[index].Total);
        }
        ++index;
    } while(std::uint64_t(index)<ContrastCount(owner));
}
REIMPL_REPLACE(0x140729f60,Add_Matching_Contrast_Statistics_CY);
std::uint32_t Mark_Visible_Cell_CY(void* self,std::uint32_t x,std::uint32_t y) {
    CellValue value{(y<<16)+x,1}; // ADD, not OR: high bits and carries are retained.
    InsertResult result;
    static_cast<void*>(leaf::Insert_Unsigned_Byte_MV(&static_cast<VisibleCells*>(self)->Cells,&result,&value));
    return result.Inserted;
}
REIMPL_REPLACE(0x14072cd00,Mark_Visible_Cell_CY);
}
