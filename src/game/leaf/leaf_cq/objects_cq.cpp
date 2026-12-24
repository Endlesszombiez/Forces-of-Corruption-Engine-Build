#include "game/story/planet_events.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/model_hierarchy.hpp"
#include "leaf_api_cq.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/static_templates.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
namespace leaf { std::int32_t Field_Pair_By_Index(void* self,std::int32_t index); } // 0x140373500
namespace {
struct Vector3 { float X,Y,Z; };
struct Point2 { float X,Y; };
struct Matrix3x4 { float Rows[3][4]; };
static_assert(sizeof(Matrix3x4)==0x30);
struct Manager { std::uint8_t Unknown00[0x90]; void* Camera; std::uint8_t Unknown98[8]; std::uint8_t Tutorial[1]; };
static_assert(offsetof(Manager,Camera)==0x90);
static_assert(offsetof(Manager,Tutorial)==0xa0);
struct RenderLink { std::uint8_t Unknown00[0x20]; Manager* Scene; };
static_assert(offsetof(RenderLink,Scene)==0x20);
struct ProjectedObject { std::uint8_t Unknown00[0x2a0]; void* Renderable; std::uint8_t Unknown2a8[0x10]; RenderLink* Link; };
static_assert(offsetof(ProjectedObject,Renderable)==0x2a0);
static_assert(offsetof(ProjectedObject,Link)==0x2b8);
struct BoneMarker { std::uint8_t Unknown00[0x10]; ProjectedObject* Object; std::uint8_t Unknown18[0x14]; std::int32_t Bone; };
static_assert(offsetof(BoneMarker,Object)==0x10);
static_assert(offsetof(BoneMarker,Bone)==0x2c);
struct Child;
struct ChildType { std::uint8_t Unknown00[0x13]; std::uint8_t Ground,Space; };
static_assert(offsetof(ChildType,Ground)==0x13);
static_assert(offsetof(ChildType,Space)==0x14);
struct ChildGroup { std::uint8_t Unknown00[8]; DynamicVectorClass<Child*> Children; };
static_assert(offsetof(ChildGroup,Children)==8);
struct ThirdChildGroup { std::uint8_t Unknown00[0x18]; DynamicVectorClass<Child*> Children; };
static_assert(offsetof(ThirdChildGroup,Children)==0x18);
struct Child {
    std::uint8_t Unknown00[0xc0]; ChildGroup* First; ChildGroup* Second;
    std::uint8_t Unknownd0[0x28]; ThirdChildGroup* Third;
    std::uint8_t Unknown100[0x198]; ChildType* Type;
};
static_assert(offsetof(Child,First)==0xc0);
static_assert(offsetof(Child,Second)==0xc8);
static_assert(offsetof(Child,Third)==0xf8);
static_assert(offsetof(Child,Type)==0x298);
struct ActiveType { std::uint8_t Unknown00[0x4d]; std::uint8_t Active; };
static_assert(offsetof(ActiveType,Active)==0x4d);
struct ActiveChild { std::uint8_t Unknown00[0x20]; ActiveType* Type; float Weight; };
static_assert(offsetof(ActiveChild,Type)==0x20);
static_assert(offsetof(ActiveChild,Weight)==0x28);
struct ChildSelection { std::uint8_t Unknown00[0x2d0]; DynamicVectorClass<ActiveChild*>* Children; };
static_assert(offsetof(ChildSelection,Children)==0x2d0);
struct Zoom { std::uint8_t Unknown00[0x20]; std::uint8_t* Planet; std::uint8_t Unknown28[0x10]; std::uint64_t Time; std::uint8_t Unknown40[4]; std::uint32_t State; };
static_assert(offsetof(Zoom,Planet)==0x20);
static_assert(offsetof(Zoom,Time)==0x38);
static_assert(offsetof(Zoom,State)==0x44);
struct Positioned { std::uint8_t Unknown00[0x78]; Vector3 Position; };
static_assert(offsetof(Positioned,Position)==0x78);
struct ProductionTypePair { std::uintptr_t Unknown00; void* Type; };
static_assert(sizeof(ProductionTypePair)==0x10);
static_assert(offsetof(ProductionTypePair,Type)==8);
struct ProductionType { std::uint8_t Unknown00[0xf20]; ProductionTypePair* Types; std::int32_t Count; };
static_assert(offsetof(ProductionType,Types)==0xf20);
static_assert(offsetof(ProductionType,Count)==0xf28);
struct ProductionEntry { void* Unknown00; ProductionType* Type; };
static_assert(offsetof(ProductionEntry,Type)==8);
struct ProductionCategory { std::uint8_t Unknown00[8]; ProductionEntry** Items; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(ProductionCategory)==0x18);
static_assert(offsetof(ProductionCategory,Items)==8);
static_assert(offsetof(ProductionCategory,Count)==0x10);
struct Production { std::uint8_t Unknown00[8]; ProductionCategory Categories[2]; };
static_assert(offsetof(Production,Categories)==8);
struct Producer { std::uint8_t Unknown00[0xd0]; Production* Queues; };
static_assert(offsetof(Producer,Queues)==0xd0);
struct ProductionBehavior { std::uint8_t Unknown00[0x28]; Producer* Object; };
static_assert(offsetof(ProductionBehavior,Object)==0x28);
std::int32_t Increment(std::int32_t x) { return std::bit_cast<std::int32_t>(std::uint32_t(x)+1U); }
}
namespace leaf {
// Original names unknown. Bone matrix translation projects through the object's camera.
void* Project_Bone_Marker_CQ(void* self,void* output) {
    auto* marker=static_cast<BoneMarker*>(self);
    auto* object=marker->Object;
    auto* result=static_cast<Point2*>(output);
    result->X=0.0f; result->Y=0.0f;
    auto* model=game::Get_Hierarchy_Model(object->Renderable);
    const auto bone=marker->Bone;
    if(bone!=-1) {
        Matrix3x4 transform;
        if(static_cast<std::uint8_t>(leaf::alHModel_Copy_Matrix_NF(model,bone,&transform))==1) {
            Vector3 point{transform.Rows[0][3],transform.Rows[1][3],transform.Rows[2][3]};
            float x,y;
            Project_World_Point_BW(marker->Object->Link->Scene->Camera,&point,&x,&y,nullptr);
            result->X=x; result->Y=y;
        }
    }
    return output;
}
REIMPL_REPLACE(0x140383580,Project_Bone_Marker_CQ);
void* Find_Space_Or_Ground_Descendant_CQ(void* self) {
    auto* object=static_cast<Child*>(self);
    for(auto member:{&Child::First,&Child::Second}) {
        auto* group=object->*member;
        if(group && group->Children.ActiveCount>0) {
            std::int32_t i=0;
            do {
                auto* child=group->Children.Vector[i];
                if(child) {
                    auto* type=child->Type;
                    if(type && (type->Space || type->Ground)) return child;
                    if(auto* found=Find_Space_Or_Ground_Descendant_CQ(child)) return found;
                }
                group=object->*member; i=Increment(i);
            } while(i<group->Children.ActiveCount);
        }
    }
    auto* group=object->Third;
    if(group && group->Children.ActiveCount>0) {
        std::int32_t i=0;
        do {
            auto* child=group->Children.Vector[i];
            if(child) {
                auto* type=child->Type;
                if(type && (type->Space || type->Ground)) return child;
                if(auto* found=Find_Space_Or_Ground_Descendant_CQ(child)) return found;
            }
            group=object->Third; i=Increment(i);
        } while(i<group->Children.ActiveCount);
    }
    return nullptr;
}
REIMPL_REPLACE(0x140394bf0,Find_Space_Or_Ground_Descendant_CQ);
void* Select_Random_Active_Child_CQ(void* self) {
    auto* object=static_cast<ChildSelection*>(self);
    auto* children=object->Children;
    if(!children) return nullptr;
    const auto count=children->ActiveCount;
    if(count<1) return nullptr;
    auto** entries=children->Vector;
    std::uint32_t active=0;
    for(std::int64_t i=0;i<count;++i)
        if(entries[i] && entries[i]->Type->Active==1) ++active;
    if(std::bit_cast<std::int32_t>(active)<1) return nullptr;
    const auto first=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,count-1);
    children=object->Children;
    std::int64_t index=first;
    for(auto remaining=count;remaining>0;--remaining) {
        if(children && index>=0 && std::int32_t(index)<children->ActiveCount) {
            auto* child=children->Vector[index];
            // Native dereferences Type for Active before its redundant null check.
            // The unordered COMISS case accepts NaN weight, as well as positive weight.
            if(child && child->Type->Active==1 && (!child->Type || !(0.0f>=child->Weight))) return child;
        }
        ++index;
        if(index>=count) index=0;
    }
    return nullptr;
}
REIMPL_REPLACE(0x140395190,Select_Random_Active_Child_CQ);
bool Stop_Planet_Zoom_CQ(void* self) {
    auto* zoom=static_cast<Zoom*>(self);
    if(((zoom->State-1U)&0xfffffffdU)!=0) { zoom->State=0; return false; }
    auto* manager=*engine::modes::Manager_Field<Manager*,0x38>();
    engine::story::Tutorial_Planet_Space(manager->Tutorial,reinterpret_cast<unsigned char*>(zoom->Planet));
    { std::string sound("GUI_Zoom"); static_cast<std::uint32_t>(leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,std::uint8_t{0},std::uint32_t{0})); }
    zoom->State=2; zoom->Time=0;
    return true;
}
REIMPL_REPLACE(0x1403c4080,Stop_Planet_Zoom_CQ);
bool Planet_Is_In_Viewport_CQ(void*,void* planet) {
    if((engine::graphics::Galactic_Camera<Zoom>())->State!=0) return true;
    const Vector3 point=static_cast<Positioned*>(planet)->Position;
    Point2 projected{};
    Project_World_Point_BW((*engine::modes::Manager_Field<Manager*,0x38>())->Camera,&point,&projected.X,&projected.Y,nullptr);
    // Native JB branches reject unordered coordinates as well as out-of-range values.
    return projected.X>=0.0f && 1.0f>=projected.X && projected.Y>=0.0f && 0.75f>=projected.Y;
}
REIMPL_REPLACE(0x1403d6b70,Planet_Is_In_Viewport_CQ);
bool Production_Contains_Type_CQ(void* self,void* type) {
    auto* queues=static_cast<ProductionBehavior*>(self)->Object->Queues;
    if(!queues) return false;
    for(auto& category:queues->Categories) {
        const auto count=category.Count;
        auto** entries=category.Items;
        for(std::int64_t i=0;i<count;++i) {
            if(!entries[i]) continue;
            auto* item_type=entries[i]->Type;
            const auto type_count=item_type->Count;
            auto* types=item_type->Types;
            for(std::int64_t j=0;j<type_count;++j) if(types[j].Type==type) return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140401a20,Production_Contains_Type_CQ);
std::int32_t Count_Production_Flag_CQ(void*,void* object,std::int32_t bit) {
    auto* queues=static_cast<Producer*>(object)->Queues;
    std::int32_t result=0;
    for(auto& category:queues->Categories) {
        const auto count=category.Count;
        for(std::int64_t i=0;i<count;++i)
            if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(category.Items[i]->Type),bit,-1)) result=Increment(result);
    }
    return result;
}
REIMPL_REPLACE(0x140401c60,Count_Production_Flag_CQ);
std::int32_t Total_Production_Value_CQ(void* self) {
    auto* queues=static_cast<ProductionBehavior*>(self)->Object->Queues;
    if(!queues) return 0;
    float total=0.0f;
    for(auto& category:queues->Categories)
        for(std::int32_t i=0;i<category.Count;i=Increment(i))
            if(auto* entry=category.Items[i]) total=total+float(Field_Pair_By_Index(entry->Type,0));
    return _mm_cvttss_si32(_mm_set_ss(total+0.5f)); // CVTTSS2SI retains native out-of-range sentinel.
}
REIMPL_REPLACE(0x140401cf0,Total_Production_Value_CQ);
}
