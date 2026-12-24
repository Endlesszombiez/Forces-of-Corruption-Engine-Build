#include "game/lua/script/user_factories.hpp"
#include "game/ui/control_images.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/behavior_registry.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/terrain_queries.hpp"
#include "game/render/render_features.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
// Recovery group mp. Original names unknown except RTTI class names.
#include "core/hook.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/root_class.hpp"
#include "game/lua/script/lua_script.hpp"
#include <d3d9.h>
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

using luascript::LuaVar;
using luascript::LuaVarTypeInfo;

class GameObjectClass;
std::int32_t Get_Object_Movement_Layer(GameObjectClass*, std::uint8_t);

namespace {
// TextureRectClass: constructor 14025ff10 stores the RefCount vptr at +40.
struct TextureRectMP { std::uint8_t Prefix[0x40]; RefCountClass Ref; std::uint8_t Rest[0x40]; };
static_assert(offsetof(TextureRectMP, Ref)==0x40);
static_assert(sizeof(TextureRectMP)==0x90);
struct RenderEntryMP { std::uintptr_t Key; TextureRectMP* Rectangle; };
static_assert(offsetof(RenderEntryMP, Rectangle)==8);
static_assert(sizeof(RenderEntryMP)==16);
// alTerrain::Render at +d8; alD3dTerrainRender slots 3/4: 14018f490/14018f960.
struct TerrainMP { std::uint8_t Pad[0xd8]; void* Render; };
static_assert(offsetof(TerrainMP, Render)==0xd8);
struct RayMP { float Start[3], End[3], Delta[3], Direction[3], LengthSquared, Length; };
static_assert(offsetof(RayMP,Start)==0);
static_assert(offsetof(RayMP,End)==0xc);
static_assert(offsetof(RayMP,Delta)==0x18);
static_assert(offsetof(RayMP,Direction)==0x24);
static_assert(offsetof(RayMP,LengthSquared)==0x30);
static_assert(offsetof(RayMP,Length)==0x34);
// Window rectangle fields used by 1401788a0.
struct WindowMP { std::uint8_t Pad[0x20]; std::uint32_t Left,Top,Right,Bottom; };
static_assert(offsetof(WindowMP,Left)==0x20);
static_assert(offsetof(WindowMP,Top)==0x24);
static_assert(offsetof(WindowMP,Right)==0x28);
static_assert(offsetof(WindowMP,Bottom)==0x2c);
// DrawLineSegmentClass: 140277ce0, with RefCount subobject at +40.
struct LineMP { void* VTable; float Color[4]; std::uint8_t Pad18[0x18]; std::uint8_t Dirty; std::uint8_t Pad31[0xf]; void* RefVTable; std::uint32_t RefCount; std::uint8_t Pad4c[4]; float Width; float Points[4]; float Normal[2]; };
static_assert(offsetof(LineMP,Color)==8);
static_assert(offsetof(LineMP,Dirty)==0x30);
static_assert(offsetof(LineMP,RefVTable)==0x40);
static_assert(offsetof(LineMP,RefCount)==0x48);
static_assert(offsetof(LineMP,Width)==0x50);
static_assert(offsetof(LineMP,Points)==0x54);
static_assert(offsetof(LineMP,Normal)==0x64);
// GameObjectClass fields used by production/state wrappers, constructor 140388720.
struct PlanetDataMP { std::uint8_t Pad[0x124]; std::int32_t GroundIndex; std::uint8_t Pad128[8]; std::int32_t GroundLevel; std::uint8_t Pad134[8]; std::int32_t SpaceIndex; std::uint8_t Pad140[8]; std::int32_t SpaceLevel; };
static_assert(offsetof(PlanetDataMP,GroundIndex)==0x124);
static_assert(offsetof(PlanetDataMP,GroundLevel)==0x130);
static_assert(offsetof(PlanetDataMP,SpaceIndex)==0x13c);
static_assert(offsetof(PlanetDataMP,SpaceLevel)==0x148);
struct ObjectMP { void* VTable; std::uint8_t Pad8[0x50]; std::int32_t Owner; std::uint8_t Pad5c[0x34]; float Position[3]; std::uint8_t Pad9c[0x1c]; PlanetDataMP* PlanetData; void* FleetData; std::uint8_t Padc8[0x1d0]; void* Type; std::uint8_t Pad2a0[0x10]; ObjectMP* Parent; std::uint8_t Pad2b8[0x7e]; std::uint8_t GroundBase,SpaceBase; };
static_assert(offsetof(ObjectMP,Owner)==0x58);
static_assert(offsetof(ObjectMP,Position)==0x90);
static_assert(offsetof(ObjectMP,PlanetData)==0xb8);
static_assert(offsetof(ObjectMP,FleetData)==0xc0);
static_assert(offsetof(ObjectMP,Type)==0x298);
static_assert(offsetof(ObjectMP,Parent)==0x2b0);
static_assert(offsetof(ObjectMP,GroundBase)==0x336);
static_assert(offsetof(ObjectMP,SpaceBase)==0x337);
void* InterfaceMP(ObjectMP* object, std::int32_t id) {
    // GameObjectClass / IRootClass slot 2: 140395ac0.
    return reinterpret_cast<IRootClass*>(object)->Get_Interface(id);
}
struct FleetBehaviorMP { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(FleetBehaviorMP,Owner)==0x28);
struct BuildStateMP { std::uint8_t Pad[0xc]; std::uint32_t State; std::uint8_t Pad10[0x18]; std::uint8_t Changed; std::uint8_t Pad29[0x3f]; ObjectMP* Object; };
static_assert(offsetof(BuildStateMP,State)==0xc);
static_assert(offsetof(BuildStateMP,Changed)==0x28);
static_assert(offsetof(BuildStateMP,Object)==0x68);
// LuaVar weighted list, 1405f3e60. Slot 5 is Get_Var_Type (14001fc30 et al.).
struct WeightNodeMP { WeightNodeMP* Next; WeightNodeMP* Prev; std::uint32_t Weight; std::uint32_t Pad14; LuaVar* Value; };
static_assert(offsetof(WeightNodeMP,Next)==0);
static_assert(offsetof(WeightNodeMP,Weight)==0x10);
static_assert(offsetof(WeightNodeMP,Value)==0x18);
struct WeightedMP { std::uint8_t Pad[0x10]; WeightNodeMP* Head; };
static_assert(offsetof(WeightedMP,Head)==0x10);
struct LuaSizeMP { std::uint8_t Pad[0x10]; union { double Number; std::uint32_t Integer; void* First; }; void* Last; std::uint32_t StringLength; };
static_assert(offsetof(LuaSizeMP,Number)==0x10);
static_assert(offsetof(LuaSizeMP,Integer)==0x10);
static_assert(offsetof(LuaSizeMP,First)==0x10);
static_assert(offsetof(LuaSizeMP,Last)==0x18);
static_assert(offsetof(LuaSizeMP,StringLength)==0x20);
// Lua user-variable host 1406a1120, +28 getter returns a LuaVar-derived plan.
struct PlanMP { LuaVarTypeInfo const* const* VTable; std::uint8_t Pad8[0xe8]; void* Data; };
static_assert(offsetof(PlanMP,Data)==0xf0);
struct PlanDataMP { std::uint8_t Pad[0x98]; std::uint8_t Enabled; };
static_assert(offsetof(PlanDataMP,Enabled)==0x98);
struct HostMP { std::uint8_t Pad[0x28]; LuaVar* Plan; std::uint8_t Pad30[0x10]; std::uint32_t Value; std::uint8_t Enabled,Flag; std::uint8_t Pad46[0xa]; void* Context; std::uint32_t Position[3]; };
static_assert(offsetof(HostMP,Plan)==0x28);
static_assert(offsetof(HostMP,Value)==0x40);
static_assert(offsetof(HostMP,Enabled)==0x44);
static_assert(offsetof(HostMP,Flag)==0x45);
static_assert(offsetof(HostMP,Context)==0x50);
static_assert(offsetof(HostMP,Position)==0x58);
// Intrusive GameObjectClass membership: embedded at object +18.
struct MembershipMP { void* VTable; std::uint8_t Pad8[0x10]; };
static_assert(sizeof(MembershipMP)==0x18);
struct LinkedObjectMP { std::uint8_t Root[0x18]; MembershipMP Membership; };
static_assert(offsetof(LinkedObjectMP,Membership)==0x18);
struct ListNodeMP { void* Next; ListNodeMP* Prev; void* Unknown10; MembershipMP* Member; };
static_assert(offsetof(ListNodeMP,Prev)==8);
static_assert(offsetof(ListNodeMP,Member)==0x18);
struct ListMP { void* VTable; ListNodeMP Sentinel; std::uint8_t Rest[0x20]; };
static_assert(offsetof(ListMP,Sentinel)==8);
static_assert(sizeof(ListMP)==0x48);
struct ListsOwnerMP { std::uint8_t Pad[0x1c0]; ListMP* Lists; };
static_assert(offsetof(ListsOwnerMP,Lists)==0x1c0);
// Lua factory registry (Register_In_Global_Hash_Map in static_families.cpp).
using LuaFactoryMP = void* (*)(std::uint32_t);
struct FactoryNodeMP { FactoryNodeMP* Next; FactoryNodeMP* Prev; std::int32_t Key; std::uint32_t Pad14; LuaFactoryMP Factory; };
static_assert(offsetof(FactoryNodeMP,Prev)==8);
static_assert(offsetof(FactoryNodeMP,Key)==0x10);
static_assert(offsetof(FactoryNodeMP,Factory)==0x18);
struct BucketMP { FactoryNodeMP* First; FactoryNodeMP* Last; };
struct RegistryMP { std::uint64_t Load; FactoryNodeMP* Head; std::uint64_t Size; BucketMP* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(RegistryMP,Head)==8);
static_assert(offsetof(RegistryMP,Buckets)==0x18);
static_assert(offsetof(RegistryMP,Mask)==0x30);

using BehaviorFactoryMP=void* (*)();
struct BehaviorRegistrationMP { const char* Name; BehaviorFactoryMP Create; std::uint8_t Rest[0x10]; };
static_assert(offsetof(BehaviorRegistrationMP,Name)==0);
static_assert(offsetof(BehaviorRegistrationMP,Create)==8);
static_assert(sizeof(BehaviorRegistrationMP)==0x20);
struct BehaviorMP { void* VTable; RefCountClass Ref; std::uint8_t Pad18[0x20]; std::uint32_t TypeHash; };
static_assert(offsetof(BehaviorMP,Ref)==8);
static_assert(offsetof(BehaviorMP,TypeHash)==0x38);

// AIBuildTaskClass constructor 1406478c0 installs RefCount at +30;
// 1404d2bd0 appends these tasks, and 1406491f0 changes their +d4 count.
struct BuildTaskMP { std::uint8_t Pad[0x30]; RefCountClass Ref; };
static_assert(offsetof(BuildTaskMP,Ref)==0x30);
struct TaskVectorMP { BuildTaskMP** First; BuildTaskMP** Last; BuildTaskMP** End; std::uint64_t Extra; };
static_assert(offsetof(TaskVectorMP,First)==0);
static_assert(offsetof(TaskVectorMP,Last)==8);
static_assert(offsetof(TaskVectorMP,End)==0x10);
static_assert(offsetof(TaskVectorMP,Extra)==0x18);
}
namespace leaf {
std::uintptr_t Clear_Render_Rectangles_MP(){return engine::ui::Clear_Control_Images();}
REIMPL_REPLACE(0x1400fc8d0,leaf::Clear_Render_Rectangles_MP);
std::uint8_t Terrain_Intersect_Segment_MP(void* self,const float* start,const float* end,void* result) { return engine::graphics::Trace_Terrain_Segment(self,start,end,result); }


void* Create_Registered_Lua_Value_MP(std::uint32_t key) {return engine::lua::Create_Registered_User_Value(key);}
REIMPL_REPLACE(0x14024a320,leaf::Create_Registered_Lua_Value_MP);
void* DrawLineSegmentClass_Construct_MP(void* self,float x1,float y1,float x2,float y2,float* color,float width) {
    Construct_DrawPrimitive_Base_Entry(self);
    auto* line=static_cast<LineMP*>(self);
    reimpl::use_original_vtable(line,0x14085a090);
    reimpl::use_original_vtable(&line->RefVTable,0x14085a148);
    line->RefCount=0;
    std::memset(line->Points,0,sizeof(line->Points));std::memset(line->Normal,0,sizeof(line->Normal));
    float localColor[4]; Copy_Float4(localColor,color);
    line->Points[3]=y2;line->Points[0]=x1;line->Points[1]=y1;line->Points[2]=x2;
    line->Dirty=0;line->Width=width;std::memcpy(line->Color,localColor,16);
    // DrawLineSegmentClass slot 9, 140277f30: no args after self, void return.
    using Fn=void (*)(void*);(*static_cast<Fn**>(self))[9](self);
    tiny::Do_Nothing();tiny::Do_Nothing(); // 1401f9440(localColor), then (color).
    return self;
}
REIMPL_REPLACE(0x140277ce0,leaf::DrawLineSegmentClass_Construct_MP);
std::uintptr_t Drain_Player_Object_List_MP(void* self,std::int32_t index) {
    auto* list=&static_cast<ListsOwnerMP*>(self)->Lists[index];
    for(auto* node=list->Sentinel.Prev;node!=&list->Sentinel;node=node->Prev) {
        auto* member=node->Member;
        void* object=nullptr;
        // Member is the GameObjectClass +18 subobject, not the complete object.
        if(member) object=reinterpret_cast<ObjectMP*>(reinterpret_cast<std::uintptr_t>(member)-offsetof(LinkedObjectMP,Membership));
        ::leaf::Notify_Child_If_Flag_38_Entry(object,index);
    }
    auto* object=statics::List_First_Or_Null<0x8,0x18>(reinterpret_cast<std::uint8_t*>(list));
    while(object) {
        void* out;
        auto* member=static_cast<MembershipMP*>(Take_First_Membership(list,&out));
        if(member) {
            auto* base=reinterpret_cast<IRootClass*>(reinterpret_cast<std::uintptr_t>(member)-offsetof(LinkedObjectMP,Membership));
            if(base) base->Release(); // GameObjectClass primary slot 1, 140340890.
        }
        object=statics::List_First_Or_Null<0x8,0x18>(reinterpret_cast<std::uint8_t*>(list));
    }
    return 0;
}
REIMPL_REPLACE(0x1402a6370,leaf::Drain_Player_Object_List_MP);
std::uint32_t Next_Ground_Production_Level_MP(void*,void* raw) {
    auto* object=static_cast<ObjectMP*>(raw);auto* data=object->PlanetData;
    if(object->Owner==-1 || Production_Lists_Have_Type_Flag_CI(InterfaceMP(object,6),object,0x5b)) return 0;
    if(data->GroundIndex==-1) return Capped_Value_92c_Or_Delegate_Entry(object->Type,object)>=1 ? 1U:0U;
    std::int32_t level=data->GroundLevel;
    if(level==5) return 0;
    level=static_cast<std::int32_t>(static_cast<std::uint32_t>(level)+1);
    const auto maximum=static_cast<std::int32_t>(Capped_Value_92c_Or_Delegate_Entry(object->Type,object));
    return level>maximum ? 0U:static_cast<std::uint32_t>(level);
}
REIMPL_REPLACE(0x1403f8b90,leaf::Next_Ground_Production_Level_MP);
std::uint32_t Next_Space_Production_Level_MP(void*,void* raw) {
    auto* object=static_cast<ObjectMP*>(raw);auto* data=object->PlanetData;
    if(object->Owner==-1 || Production_Lists_Have_Type_Flag_CI(InterfaceMP(object,6),object,0x5c)) return 0;
    if(data->SpaceIndex==-1) return static_cast<std::uint32_t>(statics::Field_Of_Object_Or_Own<0x238,0x668>(static_cast<const std::uint8_t*>(object->Type),reinterpret_cast<const std::uint8_t*>(object)))>=1 ? 1U:0U;
    std::int32_t level=data->SpaceLevel;
    if(level==5) return 0;
    level=static_cast<std::int32_t>(static_cast<std::uint32_t>(level)+1);
    const auto maximum=static_cast<std::int32_t>(statics::Field_Of_Object_Or_Own<0x238,0x668>(static_cast<const std::uint8_t*>(object->Type),reinterpret_cast<const std::uint8_t*>(object)));
    return level>maximum ? 0U:static_cast<std::uint32_t>(level);
}
REIMPL_REPLACE(0x1403f8f20,leaf::Next_Space_Production_Level_MP);
void* Refresh_Object_Positions_MP(void* self) {
    auto* v=static_cast<game_stl::Vector<ObjectMP*>*>(self);
    std::uint32_t index=0;
    if(static_cast<std::uint32_t>(v->Last-v->First)) {
        do {
            if(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(v->Last-v->First)) {
                auto* object=v->First[index];
                if(object && Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),1)) {
                    InterfaceMP(object,1); // GameObjectClass slot 2, 140395ac0.
                    Set_Object_Position_Pair(object,object->Position);
                }
            }
            ++index;
        } while(index<static_cast<std::uint32_t>(v->Last-v->First));
    }
    return v->Last;
}
REIMPL_REPLACE(0x14040e700,leaf::Refresh_Object_Positions_MP);
std::uint32_t Sum_Weighted_Lua_Values_MP(void* self) {
    auto* list=static_cast<WeightedMP*>(self);std::uint32_t sum=0;
    for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
        sum+=node->Weight;
        if(!node->Value) continue;
        const auto type=node->Value->Get_Var_Type(); // LuaVar slot 5.
        auto* value=reinterpret_cast<LuaSizeMP*>(node->Value);
        if(type==2) sum+=static_cast<std::uint32_t>((reinterpret_cast<std::uintptr_t>(value->Last)-reinterpret_cast<std::uintptr_t>(value->First))>>3);
        else if(type==4) sum+=static_cast<std::uint32_t>(_mm_cvttsd_si64(_mm_set_sd(value->Number)));
        else if(type==6) sum+=value->StringLength;
        else if(type==10) sum+=value->Integer;
    }
    return sum;
}
REIMPL_REPLACE(0x1405f3e60,leaf::Sum_Weighted_Lua_Values_MP);
std::uintptr_t Select_Production_Build_State_MP(void* self) {
    auto* state=static_cast<BuildStateMP*>(self);auto* object=state->Object;auto* parent=object->Parent;
    if(parent) {
        if(parent->GroundBase!=0xff) {
            auto* fleet=InterfaceMP(parent,4);
            if(fleet) {
                auto count=tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,static_cast<FleetBehaviorMP*>(fleet)->Owner);
                state->Changed=1;state->State=count>1 ? 14:6;return count;
            }
        } else {
            if(object->SpaceBase!=0xff) {state->State=4;state->Changed=1;return reinterpret_cast<std::uintptr_t>(object);}
            const std::uint32_t base=object->GroundBase;state->Changed=1;state->State=base==0xff ? 7:6;return base;
        }
    }
    state->State=7;state->Changed=1;return parent ? 0:reinterpret_cast<std::uintptr_t>(object);
}
REIMPL_REPLACE(0x14064a1f0,leaf::Select_Production_Build_State_MP);
std::uintptr_t Set_Plan_Host_MP(void* self,void* value,std::uint32_t code,std::uint8_t flag,void* context,const std::uint32_t* position) {
    auto* host=static_cast<HostMP*>(self);host->Flag=flag;
    Set_Ref_Field_28(self,value);
    host->Enabled=1;host->Value=code;host->Context=context;
    host->Position[0]=position[0];host->Position[1]=position[1];host->Position[2]=position[2];
    auto* plan=host->Plan;
    if(!plan) return 0;
    auto* info=plan->Get_Type_Info(); // LuaVar slot 4; plan type record 140a441e0.
    while(info && !engine::lua::Type_Matches(info,0x140a441e0)) info=info->Parent;
    if(!info) return 0;
    auto* data=static_cast<PlanDataMP*>(reinterpret_cast<PlanMP*>(plan)->Data);
    const std::uint32_t result=tiny::Get_Byte_Field<0x98>(data);
    host->Enabled=static_cast<std::uint8_t>(result);
    tiny::Set_Byte_Field<0x98>(data,0);
    return result; // Setter preserves EAX from Get_Byte_Field<0x98>.
}
REIMPL_REPLACE(0x1406a1120,leaf::Set_Plan_Host_MP);

void* Create_Behavior_By_Hash_MP(std::uint32_t hash) {
    auto* entries=foundation::Behavior_Registrations().data();
    for(std::size_t i=0;i<117;++i) {
        const auto* name=entries[i].Name;
        if(!name) continue;
        std::size_t length=0;while(name[length]) ++length;
        if(crc32_bytes_Entry(name,static_cast<std::uint32_t>(length),0)!=hash) continue;
        // Fixed registry callbacks: no parameters, pointer return. Examples:
        // 1404c21b0 inline construction; 1404c2b90 tails to ctor 140647380.
        auto* object=static_cast<BehaviorMP*>(foundation::Create_Registered_Behavior(entries[i]));
        object->Ref.RefCountClass::AddRef(); // Direct base call 1401f92b0.
        object->TypeHash=hash;
        return object;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1404c3610,leaf::Create_Behavior_By_Hash_MP);

void* Copy_Build_Task_Vector_MP(void* self,void* source) {
    auto* dest=static_cast<TaskVectorMP*>(self);auto* src=static_cast<TaskVectorMP*>(source);
    dest->First=nullptr;dest->Last=nullptr;dest->End=nullptr;
    auto* first=src->First;auto* last=src->Last;
    if(first!=last) {
        auto count=last-first;
        auto* target=static_cast<BuildTaskMP**>(Allocate_Count_Qwords_IY(self,static_cast<std::uint64_t>(count)));
        dest->First=target;dest->Last=target;dest->End=target+count;
        do {
            auto* task=*first;*target=task;
            if(task) task->Ref.AddRef(); // AIBuildTaskClass +30 slot 0, 1401f92b0.
            ++target;++first;
        } while(first!=last);
        dest->Last=target;
    }
    dest->Extra=src->Extra;
    return self;
}
REIMPL_REPLACE(0x1404d2570,leaf::Copy_Build_Task_Vector_MP);
}
