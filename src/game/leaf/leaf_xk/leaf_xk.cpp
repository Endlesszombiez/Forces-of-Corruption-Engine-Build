#include <algorithm>
#include "game/ui/dialog_activity.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/players/control_source_query.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/modes/fighter_cells.hpp"
namespace leaf {void Empty_Routine_XA();}
#include "game/modes/ability_factories.hpp"
#include <cstdio>
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/modal.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/render/scene2d.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/gui/resource_script.hpp"
#include "game/ui/layout.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/terrain_decal.hpp"
#include "game/render/terrain_decal_projection.hpp"
#include "game/render/transform_state.hpp"
#include "game/gui/component_registry.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/net/packet_pool.hpp"
// Original names unknown; leaf_xk recovery, see REPORT.txt.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xd/leaf_api_xd.hpp"
#include "game/leaf/leaf_xi/leaf_api_xi.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
struct Spatial_Tree_XK { std::uint8_t Pad[0x28]; float CellSize; };
static_assert(offsetof(Spatial_Tree_XK,CellSize)==0x28);
// Terrain shadow: cached width, height, rotation and source position.
#pragma pack(push, 1)
struct Shadow_XK {
    std::uint8_t Pad00[0x20]; void* Source;
    std::uint8_t Pad28[0x98-0x28]; float Size[2]; float Angle; float Position[3];
    std::uint8_t PadB0[0xe4-0xb0]; std::uint8_t Dirty;
    std::uint8_t PadE5[0x148-0xe5]; std::uint32_t SourceId,Counter;
    std::uint8_t Pad150[0x164-0x150]; std::uint64_t Bounds;
};
#pragma pack(pop)
static_assert(offsetof(Shadow_XK,Source)==0x20);
static_assert(offsetof(Shadow_XK,Size)==0x98);
static_assert(offsetof(Shadow_XK,Angle)==0xa0);
static_assert(offsetof(Shadow_XK,Position)==0xa4);
static_assert(offsetof(Shadow_XK,Dirty)==0xe4);
static_assert(offsetof(Shadow_XK,SourceId)==0x148);
static_assert(offsetof(Shadow_XK,Counter)==0x14c);
static_assert(offsetof(Shadow_XK,Bounds)==0x164);
struct Shadow_Source_XK { std::uint8_t Pad[0x2e0]; std::uint32_t Id; };
static_assert(offsetof(Shadow_Source_XK,Id)==0x2e0);
bool Shadow_Writes_Allowed_XK() {
    // IAT 0x1407fd358: GetCurrentThreadId.
    return (*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()!=*engine::threading::Main_Id_Field<std::uint32_t>() || !*engine::graphics::Render_Pass_Active_Field<std::uint8_t>();
}
struct Formation_State_XK {
    std::uint8_t Pad[0xd8]; float Direction[3];
    std::uint8_t Gap[0x2a4-0xe4]; std::uint8_t Placed;
};
static_assert(offsetof(Formation_State_XK,Direction)==0xd8);
static_assert(offsetof(Formation_State_XK,Placed)==0x2a4);
struct Formation_Type_XK { std::uint8_t Pad[0x1684]; std::int32_t Mode; };
static_assert(offsetof(Formation_Type_XK,Mode)==0x1684);
struct Formation_Object_XK {
    std::uint8_t Pad[0xa8]; Formation_State_XK* State;
    std::uint8_t Gap[0x298-0xb0]; Formation_Type_XK* Type;
};
static_assert(offsetof(Formation_Object_XK,State)==0xa8);
static_assert(offsetof(Formation_Object_XK,Type)==0x298);
struct Formation_Behavior_XK { std::uint8_t Pad[0x28]; Formation_Object_XK* Object; };
static_assert(offsetof(Formation_Behavior_XK,Object)==0x28);
}
namespace leaf {
// The fifth stack argument is copied before the tail call; the target reads only rcx.
void Set_Spatial_Cell_Size_XK(void* self,std::uintptr_t,std::uintptr_t,std::uintptr_t,float size) {
    static_cast<Spatial_Tree_XK*>(self)->CellSize=size;
    Rebuild_Spatial_Tree_XA(self);
}
REIMPL_REPLACE(0x14020e530,leaf::Set_Spatial_Cell_Size_XK);
void Reset_Spatial_Cell_Size_XK(void* self) {
    static_cast<Spatial_Tree_XK*>(self)->CellSize=500.0f;
    Rebuild_Spatial_Tree_XA(self);
}
REIMPL_REPLACE(0x14020e5e0,leaf::Reset_Spatial_Cell_Size_XK);
void Set_Shadow_Position_XK(void* self,const float* position) {
    if (!Shadow_Writes_Allowed_XK()) return;
    auto* shadow=static_cast<Shadow_XK*>(self);
    float size[2]={shadow->Size[0],shadow->Size[1]};
    float point[3]={position[0],position[1],position[2]};
    Rebuild_Terrain_Shadow_XD(self,point,shadow->Angle,size);
}
REIMPL_REPLACE(0x14014fad0,leaf::Set_Shadow_Position_XK);
void Attach_Shadow_Source_XK(void* self,void* source) {auto& d=*static_cast<engine::graphics::Terrain_Decal*>(self);const int quality=source&&engine::graphics::Terrain_Decal_Projection_Requires_Quality(d)?engine::graphics::Shader_Quality():1;engine::graphics::Attach_Terrain_Decal_Source(d,source,quality);}
REIMPL_REPLACE(0x14014f060,leaf::Attach_Shadow_Source_XK);
void Show_UPnP_Details_XK() {
    if (*reimpl::at<std::uint8_t>(0x140a6261a)==1 && engine::ui::Find_Visible_Dialog_By_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a122f0))) return;
    game_stl::String name;
    name.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); name.Size=0x17; name.Capacity=0x1f;
    std::memcpy(name.Pointer,"IDD_UPNP_DETAILS_DIALOG",0x17); name.Pointer[0x17]=0;
    *reimpl::at<std::uint32_t>(0x140a122f0)=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&name,reimpl::at<void>(0x140124980),0,1,1.0f,1);
    game_stl::Tidy(&name);
    Populate_UPnP_Details_XI();
    *reimpl::at<std::uint8_t>(0x140a6261a)=1;
}
REIMPL_REPLACE(0x140124830,leaf::Show_UPnP_Details_XK);
bool Orient_Formation_XK(void* self,std::uint8_t move,const float* direction) {
    auto* behavior=static_cast<Formation_Behavior_XK*>(self);
    auto* state=behavior->Object->State;
    if (!state) return false;
    float x=direction[0],y=direction[1],z=0.0f;
    const float length=foundation::Square_Root((y*y+x*x)+0.0f*0.0f);
    if (length>0.0f) { const float scale=1.0f/length; x*=scale; y*=scale; z=scale*0.0f; }
    if ((state->Direction[1]*y+state->Direction[0]*x)+state->Direction[2]*z>0.99f && state->Placed) return false;
    const auto mode=behavior->Object->Type->Mode;
    float point[2]={x,y};
    std::uint8_t result=0;
    if (mode==0) result=static_cast<std::uint8_t>(Place_Formation_Members_WU(self,move,point));
    else if (mode==1) result=Scatter_Formation_Members_XA(self,move,point);
    if (result) { state->Direction[0]=x; state->Direction[1]=y; state->Direction[2]=z; state->Placed=1; }
    return result!=0;
}
REIMPL_REPLACE(0x1405ac120,leaf::Orient_Formation_XK);
}

namespace {
template<class Fn> Fn Slot_XK(void* object,std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
// Vector snapshots used by the virtual method at 0x14045e4b0.
struct Snapshot_XK {
    std::uint8_t Pad00[0x4d]; std::uint8_t Active;
    std::uint8_t Pad4E[0x228-0x4e]; void* Owner;
    std::uint8_t Pad230[0x308-0x230]; float Time;
    std::uint8_t Pad30C[0x338-0x30c]; std::int32_t Count;
    std::uint8_t Pad33C[0x390-0x33c]; std::uint32_t* Destination;
    std::uint8_t Pad398[0x3a8-0x398]; std::uint32_t* First; std::uint32_t* Last;
};
static_assert(offsetof(Snapshot_XK,Active)==0x4d);
static_assert(offsetof(Snapshot_XK,Owner)==0x228);
static_assert(offsetof(Snapshot_XK,Time)==0x308);
static_assert(offsetof(Snapshot_XK,Count)==0x338);
static_assert(offsetof(Snapshot_XK,Destination)==0x390);
static_assert(offsetof(Snapshot_XK,First)==0x3a8);
static_assert(offsetof(Snapshot_XK,Last)==0x3b0);
struct Id_Result_XK { std::uint8_t Pad[0x18]; std::uint32_t Id; };
static_assert(offsetof(Id_Result_XK,Id)==0x18);
struct Id_Links_XK {
    std::uint8_t Pad[8]; void* FirstOwner; std::uint32_t FirstId;
    std::uint8_t Gap14[4]; void* SecondOwner; std::uint32_t SecondId;
    std::uint8_t Gap24[0xa4-0x24]; std::int32_t FirstKey,SecondKey;
};
static_assert(offsetof(Id_Links_XK,FirstOwner)==8);
static_assert(offsetof(Id_Links_XK,FirstId)==0x10);
static_assert(offsetof(Id_Links_XK,SecondOwner)==0x18);
static_assert(offsetof(Id_Links_XK,SecondId)==0x20);
static_assert(offsetof(Id_Links_XK,FirstKey)==0xa4);
static_assert(offsetof(Id_Links_XK,SecondKey)==0xa8);
struct Id_Link_Owner_XK { std::uint8_t Pad[0xe8]; Id_Links_XK* Links; };
static_assert(offsetof(Id_Link_Owner_XK,Links)==0xe8);
// Screen transition controller, fields evidenced by 0x14044bb10/0x14044cc20.
struct Transition_XK {
    std::uint8_t Enabled,Unknown01,Overlay,Unknown03;
    float Duration,Elapsed; std::uint8_t Forward,Animate;
    std::uint8_t Gap0E[0x1c-0xe]; float Height;
    std::uint8_t Running,Unknown21,Prepared; std::uint8_t Gap23[5];
    void* Renderer; void* Context; void* OverlayObject; void* Top; void* Bottom;
    std::uint8_t Gap50[8]; std::uint8_t Paused,Counted,RestoreA,RestoreB;
};
static_assert(offsetof(Transition_XK,Enabled)==0);
static_assert(offsetof(Transition_XK,Overlay)==2);
static_assert(offsetof(Transition_XK,Duration)==4);
static_assert(offsetof(Transition_XK,Elapsed)==8);
static_assert(offsetof(Transition_XK,Forward)==0xc);
static_assert(offsetof(Transition_XK,Animate)==0xd);
static_assert(offsetof(Transition_XK,Height)==0x1c);
static_assert(offsetof(Transition_XK,Running)==0x20);
static_assert(offsetof(Transition_XK,Prepared)==0x22);
static_assert(offsetof(Transition_XK,Renderer)==0x28);
static_assert(offsetof(Transition_XK,Context)==0x30);
static_assert(offsetof(Transition_XK,OverlayObject)==0x38);
static_assert(offsetof(Transition_XK,Top)==0x40);
static_assert(offsetof(Transition_XK,Bottom)==0x48);
static_assert(offsetof(Transition_XK,Paused)==0x58);
static_assert(offsetof(Transition_XK,Counted)==0x59);
static_assert(offsetof(Transition_XK,RestoreA)==0x5a);
static_assert(offsetof(Transition_XK,RestoreB)==0x5b);
void Add_Render_Item_XK(void* owner,void* item) {
 if(!item)return;
 foundation::append_trivial_vector(&static_cast<engine::graphics::Scene2D*>(owner)->Layers[2],item);
 std::memcpy(static_cast<unsigned char*>(item)+0x38,&owner,sizeof(owner));
}
void Set_Quad_XK(void* object,std::size_t slot,float x,float y) {
    // Signature from call sites 0x14044bb52/62/79/8e and 0x14044cc6a..ccac:
    // rcx receiver, xmm1/xmm2 dimensions or coordinates; slots 4 and 2, no return read.
    Slot_XK<void(*)(void*,float,float)>(object,slot)(object,x,y);
}
}
namespace leaf {
std::uint64_t Copy_Snapshot_XK(void* self) {
    auto* object=static_cast<Snapshot_XK*>(self);
    // Shared reset folds the recovered ret-0 callback,including populated timeouts.
    Reset_Story_Trigger_XL(self);
    auto count=static_cast<std::uint64_t>(object->Last-object->First);
    for (std::uint32_t i=0; i<count; ) {
        object->Destination[i]=object->First[i]; ++i;
        count=static_cast<std::uint64_t>(object->Last-object->First);
    }
    return count;
}
REIMPL_REPLACE(0x14045e4b0,leaf::Copy_Snapshot_XK);
void Resolve_Saved_Links_XK(void* self,void* source) {
    // Original01fa90 is the shared RET-only base callback; no state or arguments are consumed.
    (void)self;
    auto* links=static_cast<Id_Link_Owner_XK*>(source)->Links;
    if (links->SecondOwner && links->SecondKey) {
        auto* found=static_cast<Id_Result_XK*>(Find_Listed_Entry_By_Id(links->SecondOwner,links->SecondKey));
        if (found) links->SecondId=found->Id;
    }
    links->SecondKey=0;
    if (links->FirstOwner && links->FirstKey) {
        auto* found=static_cast<Id_Result_XK*>(Find_Listed_Entry_By_Id(links->FirstOwner,links->FirstKey));
        if (found) links->FirstId=found->Id;
    }
    links->FirstKey=0;
}
REIMPL_REPLACE(0x1404cafd0,leaf::Resolve_Saved_Links_XK);
void Prepare_Transition_XK(void* self) {
    auto* o=static_cast<Transition_XK*>(self);
    if (!o->Enabled) return;
    o->Running=1;
    Remove_From_Six_Render_Lists_CE(o->Renderer,o->Top);
    Remove_From_Six_Render_Lists_CE(o->Renderer,o->Bottom);
    o->Prepared=0; o->Height=engine::config::Current_Modal_Configuration().Letterbox_Height;
    Set_Quad_XK(o->Top,4,1.0f,engine::config::Current_Modal_Configuration().Letterbox_Height);
    Set_Quad_XK(o->Bottom,4,1.0f,o->Height);
    Set_Quad_XK(o->Top,2,0.0f,0.0f);
    Set_Quad_XK(o->Bottom,2,0.0f,1.0f-o->Height);
    Add_Render_Item_XK(o->Renderer,o->Top); Add_Render_Item_XK(o->Renderer,o->Bottom);
    o->Prepared=1;
    Set_Modal_Suspension_CA(self,true);
}
REIMPL_REPLACE(0x14044cc20,leaf::Prepare_Transition_XK);
void Render_Transition_XK(void* self,void* context) {
    auto* o=static_cast<Transition_XK*>(self);
    if (!o->Enabled) return;
    if (context) o->Context=context;
    if (o->Prepared) {
        if (o->Top) { Set_Quad_XK(o->Top,4,1.0f,o->Height); Set_Quad_XK(o->Top,2,0.0f,0.0f); }
        if (o->Bottom) { Set_Quad_XK(o->Bottom,4,1.0f,o->Height); Set_Quad_XK(o->Bottom,2,0.0f,1.0f-o->Height); }
        if (o->Renderer) { Add_Render_Item_XK(o->Renderer,o->Top); Add_Render_Item_XK(o->Renderer,o->Bottom); }
    }
    if (o->Overlay && o->OverlayObject) {
        float alpha=1.0f;
        if (o->Animate) { alpha=o->Elapsed/o->Duration; if (!o->Forward) alpha=1.0f-alpha; }
        // ColorClass local occupies rsp+0x30..0x40, ctor takes the alpha stack argument.
        alignas(8) std::uint8_t color[0x10];
        auto fn=Slot_XK<void(*)(void*,void*)>(o->OverlayObject,5);
        void* result=engine::graphics::Color_Set<void*(*)(void*,float,float,float,float)>(color,0.0f,0.0f,0.0f,alpha);
        // Signature from call site 0x14044bc0c: rcx overlay, rdx constructed ColorClass.
        fn(o->OverlayObject,result);

        if (o->Renderer) Add_Render_Item_XK(o->Renderer,o->OverlayObject);
    }
    if (o->Paused) {
        *engine::ui::Command_Bar_Field<std::uint8_t,0x269b>()=2; *engine::ui::Command_Bar_Field<std::uint8_t,0x2699>()=1;
        // Native 14001fa90 is an empty routine.
    }
    if (o->RestoreA) *engine::ui::Command_Bar_Field<std::uint8_t,0xe03>()=0;
    if (o->RestoreB) *engine::ui::Command_Bar_Field<std::uint8_t,0xe00>()=0;
    if (o->Counted) ++*engine::ui::Input_Disable_Count_Field<std::uint32_t>();
}
REIMPL_REPLACE(0x14044bb10,leaf::Render_Transition_XK);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xf/leaf_api_xf.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
namespace {
struct Factory_Node_XK {
    Factory_Node_XK* Next; Factory_Node_XK* Previous; std::uint32_t Key;
    std::uint32_t Pad14; void* Factory;
};
static_assert(offsetof(Factory_Node_XK,Next)==0);
static_assert(offsetof(Factory_Node_XK,Previous)==8);
static_assert(offsetof(Factory_Node_XK,Key)==0x10);
static_assert(offsetof(Factory_Node_XK,Factory)==0x18);
struct Factory_Bucket_XK { Factory_Node_XK* First; Factory_Node_XK* Last; };
static_assert(sizeof(Factory_Bucket_XK)==0x10);
}
namespace leaf {
void* Create_Named_Ability_XK(const void* name,void* context) {
 return engine::modes::Create_Named_Ability(*static_cast<const game_stl::String*>(name),context);
}
REIMPL_REPLACE(0x14068b300,leaf::Create_Named_Ability_XK);
}

#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
namespace {
struct Transform_XK { float Rows[3][4]; };
static_assert(sizeof(Transform_XK)==0x30);
struct Render_Type_XK { std::uint8_t Pad[0x658]; float Scale; };
static_assert(offsetof(Render_Type_XK,Scale)==0x658);
struct Dynamic_Transform_XK { std::uint8_t Pad[0x40]; float Scale; };
static_assert(offsetof(Dynamic_Transform_XK,Scale)==0x40);
struct Listener_XK { void* Object; std::uintptr_t Unknown; Listener_XK* Next; };
static_assert(offsetof(Listener_XK,Object)==0);
static_assert(offsetof(Listener_XK,Next)==0x10);
float Float_From_Bits_XK(std::uint32_t value) { float result; std::memcpy(&result,&value,4); return result; }
}
namespace leaf {
void Update_Object_Transform_XK(void* self,std::uint8_t force) {
    auto* object=static_cast<GameObjectClass*>(self);
    auto* matrix=reinterpret_cast<Transform_XK*>(&object->Unknown248);
    matrix->Rows[0][0]=1.0f; matrix->Rows[0][1]=0.0f;
    matrix->Rows[1][1]=1.0f; matrix->Rows[1][2]=0.0f;
    matrix->Rows[2][2]=1.0f; matrix->Rows[2][3]=0.0f;
    matrix->Rows[0][2]=0.0f; matrix->Rows[0][3]=0.0f; matrix->Rows[1][0]=0.0f;
    matrix->Rows[1][3]=0.0f; matrix->Rows[2][0]=0.0f; matrix->Rows[2][1]=0.0f;
    std::uint32_t angles[3]; std::memcpy(angles,&object->Unknown90,12);
    const float yaw=Float_From_Bits_XK(angles[2]),roll=Float_From_Bits_XK(angles[0]),pitch=Float_From_Bits_XK(angles[1]);
    matrix->Rows[0][3]=object->PositionX; matrix->Rows[1][3]=object->PositionY; matrix->Rows[2][3]=object->PositionZ;
    // Constants checked in .rdata: pi at 0x1408007dc, 2 at 0x1408007d4, 360 at 0x1408007f4.
    const float radians=(3.1415927410125732f*2.0f)/360.0f;
    Rotate_Matrix_Z_BP(matrix,radians*yaw);
    const float angle=radians*pitch;
    std::uint32_t bits; std::memcpy(&bits,&angle,4);
    const float sine=(bits&0x7f800000U)>0x1d000000U?foundation::Sine(angle):angle;
    const float cosine=(bits&0x7f800000U)>0x1d000000U?foundation::Cosine(angle):1.0f;
    for (auto& row:matrix->Rows) {
        const float a=row[0],b=row[2]; row[2]=b*cosine+a*sine; row[0]=a*cosine-b*sine;
    }
    Rotate_Transform_X_BW(matrix,radians*roll);
    Rotate_Matrix_Z_BP(matrix,radians*90.0f);
    if (object->Unknown2A0) {
        if (!object->Unknown2E0) {
            // Signature from call site 0x1403ac766: slot 5, rcx renderable, rdx matrix.
            Slot_XK<void(*)(void*,const void*)>(object->Unknown2A0,5)(object->Unknown2A0,matrix);
        }
        float scale=static_cast<Render_Type_XK*>(object->Type)->Scale;
        if (object->DynamicTransformData) scale=reinterpret_cast<Dynamic_Transform_XK*>(object->DynamicTransformData)->Scale;
        Set_Renderable_Scale_PB(object->Unknown2A0,scale);
        Update_Projected_Position_BZ(object->Unknown2A0,&object->PositionX,radians*yaw,*engine::simulation::Synchronizer_Field<std::int32_t,0x0>(),force);
        if (reinterpret_cast<const std::int8_t*>(object->Unknown330)[5]!=-1) {
            // GameObjectClass slot 2 Get_Behavior; signature from 0x1403ac7d8.
            void* behavior=Slot_XK<void*(*)(void*,std::uint32_t)>(self,2)(self,3);
            // Verified folded RET-only body;argument evaluation above is retained.
            (void)behavior;Empty_Routine_XA();
        }
        void* bounds=GameObject_Get_Bounds_PA(self);
        for (auto* link=reinterpret_cast<Listener_XK*>(object->CullObjectClass::Unknown08); link; link=link->Next) {
            // Signature from call site 0x1403ac80c: slot 4, rcx listener, rdx link, r8 bounds.
            Slot_XK<void(*)(void*,void*,void*)>(link->Object,4)(link->Object,link,bounds);
        }
    }
    object->Flags3A1&=0xfe;
}
REIMPL_REPLACE(0x1403ac530,leaf::Update_Object_Transform_XK);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
namespace {
void Make_Inline_Name_XK(game_stl::String* name,std::uintptr_t address,std::uint64_t length) {
    name->Size=length; name->Capacity=15;
    std::memcpy(name->Buffer,reimpl::at<const char>(address),static_cast<std::size_t>(length)); name->Buffer[length]=0;
}
void Make_Heap_Name_XK(game_stl::String* name,std::uintptr_t address,std::uint64_t length) {
    name->Pointer=static_cast<char*>(game_stl::Game_New(32)); name->Size=length; name->Capacity=31;
    std::memcpy(name->Pointer,reimpl::at<const char>(address),static_cast<std::size_t>(length)); name->Pointer[length]=0;
}
void Assign_Name_XK(game_stl::String* name,std::uintptr_t address,std::uint64_t length) {
    name->Pointer=nullptr; name->Size=0; name->Capacity=15;
    leaf::Assign_String_TA(name,reimpl::at<const char>(address),length);
}
void Chart_Group_XK(game_stl::String* name,std::uint32_t group) {
    engine::ui::Set_Named_Listbox_Visible_Count(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a112a8),name,group);
}
void Chart_Flag_XK(game_stl::String* name,std::uint8_t flag) {
    leaf::Dispatch_Gadget_Flag21_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a112a8),reinterpret_cast<const std::string*>(name),flag);
}
struct Mode_State_XK { std::uint8_t Pad[0xc]; std::int32_t State; };
static_assert(offsetof(Mode_State_XK,State)==0xc);
struct Dialog_Event_XK { std::uint32_t Kind,Pad; game_stl::String Name; };
static_assert(offsetof(Dialog_Event_XK,Kind)==0);
static_assert(offsetof(Dialog_Event_XK,Name)==8);
}
namespace leaf {
void Show_Campaign_Chart_XK() {
    if (*reimpl::at<std::uint8_t>(0x140a61e48)==1) return;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if (!mode) return;
    // Signature from 0x140096449: mode slot 28, rcx only, eax tested.
    if (Slot_XK<std::uint32_t(*)(void*)>(mode,28)(mode)!=0) return;
    game_stl::String name;
    Make_Inline_Name_XK(&name,0x1408056d0,14);
    *reimpl::at<std::uint32_t>(0x140a112a8)=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&name,reimpl::at<void>(0x140096d90),0,1,1.0f,1);
    game_stl::Tidy(&name);
    Make_Heap_Name_XK(&name,0x1407ffb28,23);
    Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a112a8),reinterpret_cast<const std::string*>(&name),0);
    game_stl::Tidy(&name);
    *reimpl::at<std::uint8_t>(0x140a61e48)=1; *engine::ui::Panel_Phase_Field<std::uint32_t>()=1;
    Make_Heap_Name_XK(&name,0x1408056e0,19); Chart_Group_XK(&name,1); game_stl::Tidy(&name);
    Make_Heap_Name_XK(&name,0x1408056f8,20); Chart_Group_XK(&name,1); game_stl::Tidy(&name);
    Make_Heap_Name_XK(&name,0x140805710,19); Chart_Group_XK(&name,1); game_stl::Tidy(&name);
    Make_Heap_Name_XK(&name,0x140805728,24); Chart_Group_XK(&name,1); game_stl::Tidy(&name);
    Make_Heap_Name_XK(&name,0x1408056f8,20); Chart_Flag_XK(&name,1); game_stl::Tidy(&name);
    Make_Heap_Name_XK(&name,0x140805748,17); Chart_Group_XK(&name,2); game_stl::Tidy(&name);
    Assign_Name_XK(&name,0x140805760,18); Chart_Group_XK(&name,2); game_stl::Tidy(&name);
    Assign_Name_XK(&name,0x140805778,17); Chart_Group_XK(&name,2); game_stl::Tidy(&name);
    Assign_Name_XK(&name,0x140805790,14); Chart_Group_XK(&name,2); game_stl::Tidy(&name);
    Assign_Name_XK(&name,0x140805748,17); Chart_Flag_XK(&name,*reimpl::at<std::uint8_t>(0x140a112ac)); game_stl::Tidy(&name);
    Assign_Name_XK(&name,0x140805760,18); Chart_Flag_XK(&name,*reimpl::at<std::uint8_t>(0x140a61e49)); game_stl::Tidy(&name);
    Assign_Name_XK(&name,0x140805778,17); Chart_Flag_XK(&name,*reimpl::at<std::uint8_t>(0x140a61e4a)); game_stl::Tidy(&name);
    Assign_Name_XK(&name,0x140805790,14); Chart_Flag_XK(&name,*reimpl::at<std::uint8_t>(0x140a61e4b)); game_stl::Tidy(&name);
    Refresh_Campaign_Chart_XD();
    mode=*engine::modes::Manager_Field<void*,0x38>();
    if (!static_cast<Mode_State_XK*>(mode)->State && !*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()) {
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=1; *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0;
    }
}
REIMPL_REPLACE(0x140096420,leaf::Show_Campaign_Chart_XK);
void Handle_Auto_Resolve_Dialog_XK(void* event) {
    auto* e=static_cast<Dialog_Event_XK*>(event);
    void* manager=engine::ui::Primary_GUI_Field<void,0>();
    if (e->Kind==0) {
        if (engine::ui::Space_Auto_Resolve().Active) {
            Disable_Entry_By_Id_BP(manager,engine::ui::Space_Auto_Resolve().Dialog,1);
            engine::ui::Space_Auto_Resolve().Dialog=-1; engine::ui::Space_Auto_Resolve().Active=0;
        }
    } else if (e->Kind==1) {
        if (e->Name.Size==19 && !std::memcmp(e->Name.c_str(),"IDC_WITHDRAW_BUTTON",19)) {
            void* memory=game_stl::Game_New(0x48);
            void* value=memory?reimpl::original<void*(*)(void*)>(0x1404aded0)(memory):nullptr;
            reimpl::original<void(*)(void*)>(0x14001fa90)(value);
            Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),value);
        }
    } else if (e->Kind==3) {
        if (e->Name.Size!=25 || std::memcmp(e->Name.c_str(),"IDC_ADVANCED_RESOLVE_INFO",25)) return;
        game_stl::String name; Make_Heap_Name_XK(&name,0x140804708,25);
        const auto flag=!engine::ui::Named_Checkbox_State_Bool(manager,engine::ui::Space_Auto_Resolve().Dialog,&name);
        game_stl::Tidy(&name);
        if (static_cast<std::uint8_t>(flag)==*reimpl::at<std::uint8_t>(0x140a10fec)) return;
        *reimpl::at<std::uint8_t>(0x140a10fec)=flag;
        Disable_Entry_By_Id_BP(manager,engine::ui::Space_Auto_Resolve().Dialog,1);
        engine::ui::Space_Auto_Resolve().Dialog=-1;
        Show_Auto_Resolve_Dialog_VF(1);
        Make_Heap_Name_XK(&name,0x140804708,25);
        Dispatch_Gadget_Flag22_BS(manager,engine::ui::Space_Auto_Resolve().Dialog,reinterpret_cast<const std::string*>(&name),!*reimpl::at<std::uint8_t>(0x140a10fec));
        game_stl::Tidy(&name);
    } else if (e->Kind==12 && reimpl::original<bool(*)(void*)>(0x1404ad350)(reimpl::at<void>(0x140a61f10))) Refresh_Auto_Resolve_Forces_TG();
}
REIMPL_REPLACE(0x1400a8b80,leaf::Handle_Auto_Resolve_Dialog_XK);
}

#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
namespace {
struct Triple_XK { float X,Y,Z; };
static_assert(sizeof(Triple_XK)==12);
struct Forecast_XK {
    std::uint8_t Pad[0x48]; std::uint32_t Flags;
    std::uint8_t Gap[0x5e-0x4c]; std::uint8_t Terminal;
    std::uint8_t Tail[9];
};
static_assert(offsetof(Forecast_XK,Flags)==0x48);
static_assert(offsetof(Forecast_XK,Terminal)==0x5e);
static_assert(sizeof(Forecast_XK)==0x68);
struct Forecast_Group_XK {
    std::uint8_t Pad[0x10]; game_stl::Vector<GameObjectClass*> Objects;
    std::uint8_t Gap28[0xf8-0x28]; game_stl::Vector<Forecast_XK> Forecasts;
    std::uint8_t Gap110[0x1d0-0x110]; std::int32_t Order;
};
static_assert(offsetof(Forecast_Group_XK,Objects)==0x10);
static_assert(offsetof(Forecast_Group_XK,Forecasts)==0xf8);
static_assert(offsetof(Forecast_Group_XK,Order)==0x1d0);
struct Terrain_Mode_XK { std::uint8_t Pad[0x338]; void* Terrain; };
static_assert(offsetof(Terrain_Mode_XK,Terrain)==0x338);
void Append_Triple_XK(game_stl::Vector<Triple_XK>* output,const Triple_XK* point) {
    if (output->Last==output->End) leaf::Insert_Triple_Vector_TB(output,output->Last,point);
    else { output->Last->X=point->X; output->Last->Y=point->Y; output->Last->Z=point->Z; ++output->Last; }
}
struct Path_State_XK { std::uint8_t Pad[0xf8]; game_stl::Vector<Triple_XK> Path; std::uint32_t Index; };
static_assert(offsetof(Path_State_XK,Path)==0xf8);
static_assert(offsetof(Path_State_XK,Index)==0x110);
struct Path_Owner_XK {
    game_stl::Vector<GameObjectClass*> Objects;
    std::uint8_t Gap18[0xb8-0x18]; game_stl::Vector<Triple_XK> Points;
};
static_assert(offsetof(Path_Owner_XK,Objects)==0);
static_assert(offsetof(Path_Owner_XK,Points)==0xb8);
}
namespace leaf {
void Collect_Forecast_Path_XK(void* self,void* result,std::uint8_t* terminal) {
    auto* o=static_cast<Forecast_Group_XK*>(self);
    auto* output=static_cast<game_stl::Vector<Triple_XK>*>(result);
    *terminal=0; Resize_Uninitialized_Triples_SV(output,0);
    const auto count=static_cast<std::uint32_t>(o->Objects.size());
    if (!count || !o->Objects.size() || !o->Objects.First[0]) return;
    auto* source=o->Objects.First[0];
    std::uint32_t steps=static_cast<std::uint32_t>(o->Forecasts.size());
    if (steps<=1 && o->Order==3) return;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    void* terrain=nullptr;
    // Signature from 0x14041ba11: mode slot 28, rcx only; eax compared to 1.
    if (Slot_XK<std::uint32_t(*)(void*)>(mode,28)(mode)==1) {
        terrain=static_cast<Terrain_Mode_XK*>(mode)->Terrain; if (!terrain) return;
    }
    Triple_XK point;
    std::uint32_t terminal_index=0;
    auto append=[&](Forecast_XK* forecast) {
        Clamp_Forecast_Target_XB(forecast,&point.X,source);
        if (terrain) point.Z=Terrain_Bilinear_Height_CE(terrain,point.X,point.Y)+1.0f;
        Append_Triple_XK(output,&point);
    };
    while (steps) {
        --steps;
        auto* forecast=steps<o->Forecasts.size()?o->Forecasts.First+steps:reimpl::at<Forecast_XK>(0x140a28950);
        if (forecast->Flags&4) append(forecast);
        if (forecast->Terminal && !*terminal) { *terminal=1; terminal_index=steps; }
    }
    if (*terminal) append(terminal_index<o->Forecasts.size()?o->Forecasts.First+terminal_index:reimpl::at<Forecast_XK>(0x140a28950));
    float x=0.0f,y=0.0f,z=0.0f;
    // Unrolled original adds in increasing index order; retain that order.
    for (std::uint32_t i=0;i<count;++i) {
        auto* item=i<o->Objects.size()?o->Objects.First[i]:nullptr;
        if (item) { x+=item->PositionX; y+=item->PositionY; z+=item->PositionZ; }
    }
    const float inverse=1.0f/static_cast<float>(count);
    x*=inverse; y*=inverse; z*=inverse; point={x,y,z};
    if (output->size()>1 && *terminal) {
        auto* a=output->Last-2; auto* b=output->Last-1;
        float dy=b->X-a->X,dx=-(b->Y-a->Y),dz=0.0f;
        const float length=foundation::Square_Root((dy*dy+dx*dx)+0.0f*0.0f);
        if (length>0.0f) { const float scale=1.0f/length; dx*=scale; dy=scale*dy; dz=scale*0.0f; }
        const float dot=((y-a->Y)*dy+dx*(x-a->X))+(z-a->Z)*dz;
        const float distance=static_cast<float>(foundation::Absolute(static_cast<double>(dot)));
        if (distance<4.0f) return;
    }
    if (output->Last==output->End) Insert_Triple_Vector_TB(output,output->First,&point);
    else if (output->First==output->Last) { output->Last->X=x; ++output->Last; output->First->Y=y; output->First->Z=z; }
    else {
        auto* last=output->Last; auto* current=last-1;
        last->X=current->X; last->Y=current->Y; last->Z=current->Z; ++output->Last;
        while (current!=output->First) { current->X=current[-1].X; current->Y=current[-1].Y; current->Z=current[-1].Z; --current; }
        output->First->X=x; output->First->Y=y; output->First->Z=z;
    }
}
REIMPL_REPLACE(0x14041b940,leaf::Collect_Forecast_Path_XK);
void Rebuild_Formation_Path_XK(void* self) {
    auto* o=static_cast<Path_Owner_XK*>(self);
    const auto count=static_cast<std::uint32_t>(o->Objects.size());
    for (std::uint64_t i=0;i<count;++i) {
        auto* object=i<o->Objects.size()?o->Objects.First[i]:nullptr;
        if (object && object->LocomotorData) {
            auto* path=reinterpret_cast<Path_State_XK*>(object->LocomotorData);
            Resize_Uninitialized_Triples_SV(&path->Path,0); path->Index=0;
        }
    }
    alignas(8) std::uint8_t local[0x48]; Init_Default_Record(local);
    if (static_cast<std::uint32_t>(o->Points.size())) {
        std::uint32_t i=0;
        do {
            auto* point=i<o->Points.size()?o->Points.First+i:reimpl::at<Triple_XK>(0x140b2f110);
            const float scaled=point->X*0.5f;
            const float first[2]={-scaled,0.0f},second[2]={scaled,scaled},third[2]={1.0f,0.0f},fourth[2]={0.0f,1.0f};
            alignas(8) std::uint8_t frame[0x20];
            Construct_Four_Pairs_BS(frame,first,second,third,fourth);
            Place_Formation_Rows_XA(self,reinterpret_cast<const float*>(frame),1,2);
            ++i;
        } while (i<static_cast<std::uint32_t>(o->Points.size()));
    }
    reinterpret_cast<LocomotorSubObject*>(local)->~LocomotorSubObject();
}
REIMPL_REPLACE(0x14041eab0,leaf::Rebuild_Formation_Path_XK);
}

#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
namespace {
struct GUI_Component_XK { std::uint8_t Pad[0xa8]; std::uint32_t Kind; };
static_assert(offsetof(GUI_Component_XK,Kind)==0xa8);
struct Fleet_Row_XK { void* Object; void* Entries[48]; };
static_assert(sizeof(Fleet_Row_XK)==0x188);
static_assert(offsetof(Fleet_Row_XK,Object)==0);
static_assert(offsetof(Fleet_Row_XK,Entries)==8);
struct Fleet_GUI_XK {
    std::uint8_t Pad[0xde0]; Fleet_Row_XK* Rows;
    std::uint8_t GapDE8[0x2160-0xde8]; GUI_Component_XK* Selected;
    std::uint8_t Gap2168[8]; GUI_Component_XK** Components; std::int32_t Count;
    std::uint8_t Gap217C[0x2699-0x217c]; std::uint8_t Disabled;
    std::uint8_t Gap269A[0x2830-0x269a]; void* CanMove;
    std::uint8_t Gap2838[0x28b0-0x2838]; void* GetPath;
};
static_assert(offsetof(Fleet_GUI_XK,Rows)==0xde0);
static_assert(offsetof(Fleet_GUI_XK,Selected)==0x2160);
static_assert(offsetof(Fleet_GUI_XK,Components)==0x2170);
static_assert(offsetof(Fleet_GUI_XK,Count)==0x2178);
static_assert(offsetof(Fleet_GUI_XK,Disabled)==0x2699);
static_assert(offsetof(Fleet_GUI_XK,CanMove)==0x2830);
static_assert(offsetof(Fleet_GUI_XK,GetPath)==0x28b0);
struct Fleet_Record_XK { std::uint8_t Pad[0x337]; std::int8_t Fleet; };
static_assert(offsetof(Fleet_Record_XK,Fleet)==0x337);
struct Player_Id_XK { std::uint8_t Pad[0xc]; std::int32_t Id; };
static_assert(offsetof(Player_Id_XK,Id)==0xc);
struct Behavior_Owner_XK { std::uint8_t Pad[0x28]; void* Object; };
static_assert(offsetof(Behavior_Owner_XK,Object)==0x28);
std::uint64_t Component_Slot_XK(void* component,std::int32_t slot) { return leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(component),slot); }
bool Fleet_Access_XK(void* object) {
    auto* player=static_cast<Player_Id_XK*>(leaf::Get_Cached_Owner_Value_KR(object));
    return leaf::Flag_Table_Is_Clear(leaf::Current_Pointer(::players::Primary_Field<void>()),player->Id);
}
}
namespace leaf {
bool Can_Combine_Fleet_Components_XK(void* self,void* component) {
    auto* o=static_cast<Fleet_GUI_XK*>(self); auto* candidate=static_cast<GUI_Component_XK*>(component);
    if (o->Disabled) return false;
    if (!o->Selected) return true;
    const auto kind=candidate->Kind;
    const auto candidate_slot=Component_Slot_XK(candidate,0);
    const auto selected_slot=Component_Slot_XK(o->Selected,0);
    const auto candidate_row=static_cast<std::int32_t>(candidate_slot),selected_row=static_cast<std::int32_t>(selected_slot);
    const bool special=reimpl::original<bool(*)(void*)>(0x14034ce40)(o->Selected);
    auto* selected=o->Selected;
    if (special) {
        if (selected->Kind-0x79U>0x67) return selected->Kind-0x60U<10;
        const auto slot=Component_Slot_XK(selected,0);
        if (kind-0x60U>9) return true;
        if (slot && reinterpret_cast<Fleet_Record_XK*>(slot)->Fleet!=-1) return true;
        for (std::int32_t i=0;i<o->Count;++i) {
            auto other=Component_Slot_XK(o->Components[i],0);
            if (other && reinterpret_cast<Fleet_Record_XK*>(other)->Fleet!=-1) return true;
        }
        return false;
    }
    if (selected->Kind==0x1f2) {
        if (kind==0x4d || kind==0x2c2) return true;
        if (((kind-0x1f2U)&0xffffffefU)!=0) return kind==0x206;
        if (candidate_row==selected_row) return true;
        // Signature from call sites 0x14030aa71/ab09: rcx selected, no other
        // defined arguments survive 0x14034ce40. AL is tested.
        if (kind==0x1f2) {
            if (reinterpret_cast<bool(*)(void*)>(o->CanMove)(selected)) return true;
            auto* rows=o->Rows;
            void* from=rows[selected_row].Object; void* to=rows[candidate_row].Object;
            const auto entry=Component_Slot_XK(o->Selected,1);
            void* gate=rows[selected_row].Entries[entry];
            if (!o->GetPath) return false;
            // Signature from 0x14030aacc: rcx is the computed row/entry byte
            // displacement, rax callback scratch; result rax passed as output.
            const auto displacement=static_cast<std::uintptr_t>(static_cast<std::int64_t>(selected_row)*0x188+entry*8);
            void* output=reinterpret_cast<void*(*)(std::uintptr_t)>(o->GetPath)(displacement);
            void* player=Current_Pointer(::players::Primary_Field<void>());
            return Find_Fleet_Path_XA(self,from,to,gate,player,output);
        }
        if (kind!=0x202 || !reinterpret_cast<bool(*)(void*)>(o->CanMove)(selected)) return false;
        auto* rows=o->Rows;
        const auto entry=Component_Slot_XK(o->Selected,1);
        const auto index=entry+static_cast<std::int64_t>(selected_row)*0x31;
        void* object=rows[selected_row].Entries[entry];
        void* behavior=nullptr;
        if (object) {
            // Signature from 0x14030ab58: slot 2, rcx object, edx 4,
            // r8 computed index retained from the address calculation.
            behavior=Slot_XK<void*(*)(void*,std::uint32_t,std::uint64_t)>(object,2)(object,4,index);
        }
        if (Fleet_Access_XK(rows[candidate_row].Object)) return true;
        return behavior && Selection_Matches_Masks_OW(behavior,static_cast<Behavior_Owner_XK*>(behavior)->Object)==1;
    }
    if (selected->Kind!=0x202) return true;
    if (kind==0x1f2) return candidate_row==selected_row;
    if (kind!=0x202) return true;
    if (!Fleet_Access_XK(o->Rows[candidate_row].Object)) return false;
    // Signature from 0x14030abf3: preceding call clobbers the integer
    // argument registers; this callback has no defined arguments and returns AL.
    return reinterpret_cast<bool(*)()>(o->CanMove)();
}
REIMPL_REPLACE(0x14030a900,leaf::Can_Combine_Fleet_Components_XK);
}

#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/core/debug.hpp"
namespace {
struct Faction_XK { game_stl::String Name; std::uint8_t Pad[0x10a-0x20]; std::uint8_t Playable; };
static_assert(offsetof(Faction_XK,Name)==0);
static_assert(offsetof(Faction_XK,Playable)==0x10a);
struct Side_XK { std::uint8_t Pad[0x62]; std::uint8_t Current; std::uint8_t Gap[5]; Faction_XK* Faction; };
static_assert(offsetof(Side_XK,Current)==0x62);
static_assert(offsetof(Side_XK,Faction)==0x68);
struct Side_List_XK { Side_XK** First; Side_XK** Last; std::uint8_t Gap[0x30-0x10]; std::int32_t Index; };
static_assert(offsetof(Side_List_XK,First)==0);
static_assert(offsetof(Side_List_XK,Last)==8);
static_assert(offsetof(Side_List_XK,Index)==0x30);
struct Side_Registry_XK { Side_XK** First; Side_XK** Last; std::uint8_t Gap[0x20]; Side_XK** Indexed; std::int32_t Count; };
static_assert(offsetof(Side_Registry_XK,First)==0);
static_assert(offsetof(Side_Registry_XK,Last)==8);
static_assert(offsetof(Side_Registry_XK,Indexed)==0x30);
static_assert(offsetof(Side_Registry_XK,Count)==0x38);
struct Object_List_XK { std::uint8_t Pad[8]; void** Items; std::int32_t Count; };
static_assert(offsetof(Object_List_XK,Items)==8);
static_assert(offsetof(Object_List_XK,Count)==0x10);
struct Mode_Manager_XK { std::uint8_t Pad[0x18]; void* Manager; };
static_assert(offsetof(Mode_Manager_XK,Manager)==0x18);
Side_XK* Selected_Side_XK(Side_List_XK* list) {
    const auto count=static_cast<std::int32_t>(list->Last-list->First);
    return list->First!=list->Last && list->Index>=0 && list->Index<count?list->First[list->Index]:nullptr;
}
}
namespace leaf {
void Switch_Player_Side_XK(void* self) {
    if (leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) return;
    auto* list=static_cast<Side_List_XK*>(self);
    list->Index=static_cast<std::int32_t>(static_cast<std::uint32_t>(list->Index)+1);
    auto** first=list->First;
    const auto count=static_cast<std::int32_t>(list->Last-first);
    if (list->Index>=count) list->Index=0;
    auto index=list->Index;
    while (!first[index]->Faction->Playable) {
        index=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+1); list->Index=index;
        if (index>=count) { list->Index=0; index=0; }
    }
    if (!*events::Scheduled_Field<std::uint8_t,0xbe>() && first!=list->Last && index>=0 && index<count && first[index] && ! ::players::Control_Source_Present<bool, void*>(first[index])) {
        Selected_Side_XK(list)->Current=1;
        auto* registry=::players::Primary_Field<Side_Registry_XK>();
        auto** begin=registry->First; auto** end=registry->Last;
        for (std::int32_t i=0;i<static_cast<std::int32_t>(end-begin);++i) {
            if (i<registry->Count) {
                auto* side=registry->Indexed[i];
                if (side && side!=Selected_Side_XK(list)) { side->Current=0; begin=registry->First; end=registry->Last; }
            }
        }
    }
    auto* faction=list->First[list->Index]->Faction;
    Debug_Printf("PlayerListClass::Switch_Sides: Switched to player index %d, faction %s\012",static_cast<std::int64_t>(list->Index),faction->Name.c_str());
    float point[3]={0.0f,0.0f,0.0f};
    auto* mode=*engine::modes::Manager_Field<Mode_Manager_XK*,0x38>();
    auto* objects=static_cast<Object_List_XK*>(Filter_Objects_KX(mode->Manager,0x37,-1,-1,point,0.0f,0x7fffffff,-1));
    if (objects) for (std::int32_t i=0;i<objects->Count;++i) {
        void* object=objects->Items[i];
        // Signature from 0x140298090: GameObjectClass slot 2, rcx object, edx 0x37.
        void* behavior=Slot_XK<void*(*)(void*,std::uint32_t)>(object,2)(object,0x37);
        if (behavior) reimpl::original<void(*)(void*)>(0x14001fa90)(behavior);
    }
}
REIMPL_REPLACE(0x140297e80,leaf::Switch_Player_Side_XK);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
namespace {
struct Action_Map_XK { std::uint8_t Pad[0x340]; void* Head; std::uint64_t Size; };
static_assert(offsetof(Action_Map_XK,Head)==0x340);
struct Action_Node_XK { std::uint8_t Pad[0x18]; void* Value; };
static_assert(offsetof(Action_Node_XK,Value)==0x18);
void* Action_Node_Value_XK(void* self,std::int32_t* key,foundation::UInt32PointerResult* local) {
    auto* o=static_cast<Action_Map_XK*>(self);
    void* out=leaf::Insert_Signed_Zero_QP(&o->Head,local,key);
    return *static_cast<void**>(out);
}
}
namespace leaf {
std::uint32_t Load_Action_Map_XK(void* self,void* input,std::uint8_t merge) {
    auto* reader=static_cast<ChunkReaderClass*>(input);
    if (!merge) {
        void* system=engine::modes::fighter_cells::Get();
        reimpl::original<void(*)(void*)>(0x14001fa90)(system);
        system=engine::modes::fighter_cells::Get();
        Initialize_Object_Grids_TC(system,self);
    }
    std::uint8_t success=1;
    while (reader->Open_Chunk()) {
        const auto kind=reader->Cur_Chunk_Id();
        if (kind==1) {
            std::int32_t key=0;
            while (reader->Open_Chunk()) {
                const auto child=reader->Cur_Chunk_Id();
                if (child==3) {
                    foundation::UInt32PointerResult local;
                    auto* node=static_cast<Action_Node_XK*>(Action_Node_Value_XK(self,&key,&local));
                    void* settings=node->Value;
                    if (!settings) { void* memory=game_stl::Game_New(0x2f8); settings=memory?Construct_Action_Settings_SY(memory):nullptr; }
                    Load_Action_Settings_TW(settings,input);
                    foundation::UInt32PointerResult second;
                    node=static_cast<Action_Node_XK*>(Action_Node_Value_XK(self,&key,&second)); node->Value=settings;
                } else if (child==2) {
                    while (reader->Open_Micro_Chunk()) {
                        if (reader->Cur_Micro_Chunk_Id()!=0) success=0;
                        else reader->Read(&key,4,nullptr);
                        reader->Close_Micro_Chunk();
                    }
                } else success=0;
                reader->Close_Chunk();
            }
        } else if (kind==0) {
            auto* system=engine::modes::fighter_cells::Get();
            Load_Object_Grid_Chunks_UR(system,input);
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x1404d8750,leaf::Load_Action_Map_XK);
}

#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
namespace {
struct GUI_Definition_XK {
    std::uint8_t Loaded; std::uint8_t Pad01[7]; game_stl::String Source,Defines,Textures;
    std::uint64_t SourceTime,TextureTime; std::uint8_t Gap78[8]; game_stl::List Components,Gadgets;
    std::uint8_t GapA0[0x12f0-0xa0]; std::uint8_t UnusedLayout, Sounds;
    std::uint8_t Gap12F2[6]; std::uint64_t Context;
};
static_assert(offsetof(GUI_Definition_XK,Loaded)==0);
static_assert(offsetof(GUI_Definition_XK,Source)==8);
static_assert(offsetof(GUI_Definition_XK,Defines)==0x28);
static_assert(offsetof(GUI_Definition_XK,Textures)==0x48);
static_assert(offsetof(GUI_Definition_XK,SourceTime)==0x68);
static_assert(offsetof(GUI_Definition_XK,TextureTime)==0x70);
static_assert(offsetof(GUI_Definition_XK,Components)==0x80);
static_assert(offsetof(GUI_Definition_XK,Gadgets)==0x90);
static_assert(offsetof(GUI_Definition_XK,Sounds)==0x12f1);
static_assert(offsetof(GUI_Definition_XK,Context)==0x12f8);
struct XML_Parser_XK { void* Selected; void* Root; game_stl::String Filename; void* Buffer; void* Cursor; void* End; std::uint32_t Line,Column; std::uint8_t Flag; };
static_assert(offsetof(XML_Parser_XK,Selected)==0);
static_assert(offsetof(XML_Parser_XK,Root)==8);
static_assert(offsetof(XML_Parser_XK,Filename)==0x10);
static_assert(offsetof(XML_Parser_XK,Buffer)==0x30);
static_assert(sizeof(XML_Parser_XK)==0x58);
void Set_GUI_Filename_XK(game_stl::String* text,const char* value) { leaf::Assign_String_TA(text,value,std::strlen(value)); }
}
namespace leaf {
std::uint32_t Load_GUI_Definition_XK(void* self,const char* source,const char* defines,const char* textures,std::uintptr_t,std::uint64_t context) {
    auto* o=static_cast<GUI_Definition_XK*>(self);
    gui::Initialize_Registries();
    engine::gui::script::Define_Storage names_owner;
    auto& names=names_owner.Value;
    std::uint32_t result=0;
    if (static_cast<std::uint8_t>(Read_Define_List_TM(self,defines,&names))) {
        engine::gui::script::Token_Storage tokens_owner;
        auto& tokens=tokens_owner.Value;
        if (static_cast<std::uint8_t>(Read_GUI_Token_File_UM(self,source,&tokens,&names))) {
            engine::gui::script::Clear(names);
            Clear_Node18_List_JK(&o->Components);
            const bool groups_ok=Parse_Text_List_WQ(self,&tokens,&o->Components);
            if(!groups_ok)std::fprintf(stderr,"GUI startup failed while constructing RC groups: %s\n",source);
            if (groups_ok) {
                engine::gui::script::Clear(tokens);
                Clear_Node18_List_JK(&o->Gadgets);
                // Original frame reserves rsp+0x60..0xc0 for this parser (0x58 used).
                XML_Parser_XK parser;
                parser.Selected=nullptr; parser.Root=nullptr; parser.Filename.Pointer=nullptr;
                parser.Filename.Size=0; parser.Filename.Capacity=15; parser.Buffer=nullptr;
                game_stl::String filename; filename.Pointer=nullptr; filename.Size=0; filename.Capacity=15; Set_GUI_Filename_XK(&filename,textures);
                const auto status=static_cast<std::int32_t>(Parse_Xml_File_WI(&parser,&filename,1));
                if(status<0)std::fprintf(stderr,"GUI startup XML load failed: %s;status=0x%08x;constructed groups=%llu\n",textures,static_cast<unsigned>(status),static_cast<unsigned long long>(o->Components.Size));
                game_stl::Tidy(&filename);
                if (status>=0 && static_cast<std::uint8_t>(Load_Gui_Texture_Definition_WP(self,&parser))) {
                    o->Loaded=1;
                    Set_GUI_Filename_XK(&o->Source,source); Set_GUI_Filename_XK(&o->Defines,defines); Set_GUI_Filename_XK(&o->Textures,textures);
                    FileClass source_file(source);
                    if (source_file.FileClass::Open(0,false)==true) { o->SourceTime=source_file.FileClass::Get_Date_Time(); source_file.FileClass::Close(); }
                    {
                        FileClass texture_file(textures);
                        if (texture_file.FileClass::Open(0,false)==true) { o->TextureTime=texture_file.FileClass::Get_Date_Time(); texture_file.FileClass::Close(); }
                        o->Context=context; result=1; o->Sounds=1; engine::ui::Layout_Mode()=0;
                    }
                }
                if(status>=0 && !result)std::fprintf(stderr,"GUI startup texture configuration failed: %s;constructed groups=%llu\n",textures,static_cast<unsigned long long>(o->Components.Size));
                if (parser.Root) Delete_XML_Node_VN(parser.Root,1);
                if (parser.Buffer) game_stl::Game_Delete(parser.Buffer,0);
                game_stl::Tidy(&parser.Filename);
            }
        }
    }
    return result;
}
REIMPL_REPLACE(0x1401c7bb0,leaf::Load_GUI_Definition_XK);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
namespace {
struct Mutex_XK { void* Handle; const char* Owner; };
static_assert(offsetof(Mutex_XK,Handle)==0);
static_assert(offsetof(Mutex_XK,Owner)==8);
struct LAN_Player_XK {
    game_stl::WString Name,Game;
    std::uint8_t Gap40[0xa0-0x40]; std::int32_t Slot;
    std::uint8_t GapA4[0xb0-0xa4]; std::uint32_t LastTime;
    std::uint8_t GapB4[4]; std::uint32_t State;
    std::uint8_t GapBC[9]; std::uint8_t Active;
    std::uint8_t Tail[0x1d8-0xc6];
};
static_assert(sizeof(LAN_Player_XK)==0x1d8);
static_assert(offsetof(LAN_Player_XK,Name)==0);
static_assert(offsetof(LAN_Player_XK,Game)==0x20);
static_assert(offsetof(LAN_Player_XK,Slot)==0xa0);
static_assert(offsetof(LAN_Player_XK,LastTime)==0xb0);
static_assert(offsetof(LAN_Player_XK,State)==0xb8);
static_assert(offsetof(LAN_Player_XK,Active)==0xc5);
struct LAN_List_XK { std::uint8_t Pad[8]; LAN_Player_XK* Data; std::int32_t Count; };
static_assert(offsetof(LAN_List_XK,Data)==8);
static_assert(offsetof(LAN_List_XK,Count)==0x10);
struct Broadcaster_XK {
    std::uint8_t Pad[0x30]; std::uint32_t State; std::uint8_t Gap34[4]; game_stl::WString Name;
    std::uint8_t Gap58[0xd0-0x58]; LAN_Player_XK* Players; std::int32_t Count;
    std::uint8_t GapDC[0x128-0xdc]; std::uint32_t LastTime; std::uint8_t Gap12C[4];
    Mutex_XK PlayersMutex,PacketsMutex; std::uint8_t Enabled;
    std::uint8_t Gap151[0x160-0x151]; void** Packets; std::int32_t PacketCount; std::uint32_t PacketCapacity;
    std::uint8_t Gap170[0x1f0-0x170]; void (*Removed)(void*);
    std::uint8_t Gap1F8[0x224-0x1f8]; std::uint32_t Timeout;
};
static_assert(offsetof(Broadcaster_XK,State)==0x30);
static_assert(offsetof(Broadcaster_XK,Name)==0x38);
static_assert(offsetof(Broadcaster_XK,Players)==0xd0);
static_assert(offsetof(Broadcaster_XK,Count)==0xd8);
static_assert(offsetof(Broadcaster_XK,LastTime)==0x128);
static_assert(offsetof(Broadcaster_XK,PlayersMutex)==0x130);
static_assert(offsetof(Broadcaster_XK,PacketsMutex)==0x140);
static_assert(offsetof(Broadcaster_XK,Enabled)==0x150);
static_assert(offsetof(Broadcaster_XK,Packets)==0x160);
static_assert(offsetof(Broadcaster_XK,PacketCount)==0x168);
static_assert(offsetof(Broadcaster_XK,PacketCapacity)==0x16c);
static_assert(offsetof(Broadcaster_XK,Removed)==0x1f0);
static_assert(offsetof(Broadcaster_XK,Timeout)==0x224);
void Lock_Broadcaster_XK(Mutex_XK* mutex) {
    if ((*reimpl::at<std::uint32_t(*)(void*,std::uint32_t)>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex->Handle,10000)==0) mutex->Owner=reimpl::at<const char>(0x14085ea48);
    else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",reimpl::at<const char>(0x14085ea48),mutex->Owner?mutex->Owner:"Unknown");
}
void Unlock_Broadcaster_XK(Mutex_XK* mutex) {
    const char* owner=mutex->Owner; mutex->Owner=nullptr;
    if (!(*reimpl::at<std::int32_t(*)(void*)>(reimpl::Import::KERNEL32_ReleaseMutex))(mutex->Handle)) {
        const auto error=(*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner);
    }
}
bool Same_Game_XK(const game_stl::WString& a,const game_stl::WString& b) {
    if (a.Size!=b.Size) return false;
    for (std::uint64_t i=0;i<a.Size;++i) if (a.c_str()[i]!=b.c_str()[i]) return false;
    return true;
}
}
namespace leaf {
void Service_Broadcaster_XK(void* self,std::uint32_t time) {
    auto* o=static_cast<Broadcaster_XK*>(self);
    if (!o->Enabled) return;
    if (time-o->LastTime>1000) { Broadcast_Lobby_Record_UJ(self,time); Broadcast_Network_Setup_UO(self); }
    while (o->PacketCount!=0) {
        Lock_Broadcaster_XK(&o->PacketsMutex);
        void* packet=o->Packets[0];
        if (o->PacketCount>0) {
            const auto remaining=o->PacketCount-1;
            if (remaining) {
                if (o->PacketCapacity&0x80000000U) reimpl::original<void*(*)(void*,const void*,std::size_t)>(0x14076bd80)(o->Packets,o->Packets+1,static_cast<std::size_t>(remaining)*8);
                else for (std::int32_t i=0;i<remaining;++i) o->Packets[i]=o->Packets[i+1];
            }
            --o->PacketCount;
        }
        Unlock_Broadcaster_XK(&o->PacketsMutex);
        Broadcaster_Process_Packet_XI(self,packet);
        net::Return_Packet(net::Primary_Packet_Pool(),packet);
    }
    Lock_Broadcaster_XK(&o->PlayersMutex);
    for (std::int32_t i=o->Count-1;i>=0;--i) {
        auto* base=o->Players;
        const auto last=base[i].LastTime;
        if (last<time && o->Timeout<time-last && Get_Local_Player_Locked_BQ(self)!=base+i) {
            Debug_Printf("BroadcasterClass::Time_Out_Player -- Player: %ls\012",o->Players[i].Name.c_str());
            Remove_LAN_Player_UQ(self,o->Players+i);
        }
    }
    if (o->State==1) {
        game_stl::WString name; Copy_Construct_WString(&name,&o->Name);
        auto* list=static_cast<LAN_List_XK*>(Get_Players_In_Game_VT(self,&name));
        for (std::int32_t i=0;i<list->Count;++i) {
            auto* player=list->Data+i;
            if (player->Active && player->State==2 && Same_Game_XK(o->Name,player->Game) && player->Slot!=-1) Select_Broadcast_Player_Slot_UR(self,player->Slot);
        }
    }
    if (o->State==2) {
        game_stl::WString name; Copy_Construct_WString(&name,&o->Name);
        auto* list=static_cast<LAN_List_XK*>(Get_Players_In_Game_VT(self,&name));
        bool present=false;
        const auto count=list->Count; auto* data=list->Data;
        for (std::int64_t i=0;i<count;++i) if (data[i].State==1 && Same_Game_XK(o->Name,data[i].Game)) { present=true; break; }
        if (!present) {
            Clear_Player_Name_UU(self);
            if (o->Removed) {
                void* player=Get_Local_Player_Locked_BQ(self);
                // Signature from 0x140339fb2: rcx local player; other registers volatile.
                o->Removed(player);
            }
        }
    }
    Unlock_Broadcaster_XK(&o->PlayersMutex);
}
REIMPL_REPLACE(0x140339bc0,leaf::Service_Broadcaster_XK);
}

#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
namespace {
struct Target_Order_XK {
    std::uint8_t Pad[0x24]; std::uint32_t Kind; GameObjectClass* Target; void* Context;
    std::uint8_t Tail[0x68-0x38];
};
static_assert(sizeof(Target_Order_XK)==0x68);
static_assert(offsetof(Target_Order_XK,Kind)==0x24);
static_assert(offsetof(Target_Order_XK,Target)==0x28);
static_assert(offsetof(Target_Order_XK,Context)==0x30);
struct Target_Group_XK {
    std::uint8_t Pad[0x10]; game_stl::Vector<GameObjectClass*> Objects;
    std::uint8_t Gap28[0xf8-0x28]; game_stl::Vector<Target_Order_XK> Orders;
    std::uint8_t Gap110[0x228-0x110]; std::uint32_t State;
};
static_assert(offsetof(Target_Group_XK,Objects)==0x10);
static_assert(offsetof(Target_Group_XK,Orders)==0xf8);
static_assert(offsetof(Target_Group_XK,State)==0x228);
struct Movement_Type_XK {
    std::uint8_t Pad[0xa4]; std::uint8_t Allowed;
    std::uint8_t GapA5[0x169c-0xa5]; std::int32_t Kind;
};
static_assert(offsetof(Movement_Type_XK,Allowed)==0xa4);
static_assert(offsetof(Movement_Type_XK,Kind)==0x169c);
void* Object_Behavior_XK(GameObjectClass* object,std::uint32_t index) {
    // Signature from 0x140424a42/b78/ca1: GameObjectClass slot 2,
    // rcx receiver, edx behavior index; rax tested.
    return Slot_XK<void*(*)(void*,std::uint32_t)>(object,2)(object,index);
}
}
namespace leaf {
void Update_Group_Target_Movement_XK(void* self) {
    auto* o=static_cast<Target_Group_XK*>(self);
    game_stl::Vector<GameObjectClass*> objects{};
    if (o->State!=1 || !static_cast<std::uint32_t>(o->Objects.size())) return;
    auto* order=o->Orders.size()?o->Orders.Last-1:static_cast<Target_Order_XK*>(foundation::Last_Formation_Order_Fallback());
    if (order->Kind!=3 || Has_Mask_Bits_SD(order,2)) return;
    auto* target=order->Target;
    if (!target) return;
    if (leaf::Timeout_Check_Field_2BC_Entry(target)) {
        auto* first=o->Objects.size()?o->Objects.First[0]:nullptr;
        if (!static_cast<Movement_Type_XK*>(first->Type)->Allowed) return;
    }
    auto* first=o->Objects.size()?o->Objects.First[0]:nullptr;
    if (Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),first->OwnerIndex,target,1)) return;
    float point[3]; Clamp_Position_To_Mode_PT(order,point,nullptr);
    for (std::uint32_t i=0;i<static_cast<std::uint32_t>(o->Objects.size());++i) {
        auto* object=i<o->Objects.size()?o->Objects.First[i]:nullptr;
        if (object && object->LocomotorData && Keyed_Record_Find_From_Back(object->LocomotorData,1) && Object_Behavior_XK(object,9)) {
            if (objects.Last==objects.End) {
                auto bits=reinterpret_cast<std::uint64_t>(object); Insert_Qword_Vector_TB(&objects,objects.Last,&bits);
            } else *objects.Last++=object;
        }
    }
    if (objects.First==objects.Last) return;
    auto* storage=objects.First; auto* capacity=objects.End;
    Sort_Pointers_By_Callback_VP(reinterpret_cast<void**>(objects.First),reinterpret_cast<void**>(objects.Last),static_cast<std::int64_t>(objects.size()),+[](const void* a,const void* b){return leaf::Hero_Speed_Less_WT(const_cast<void*>(a),const_cast<void*>(b));});
    std::reverse(objects.First,objects.Last); // 0x140740a0c reverses 8-byte elements.
    auto* end=objects.First;
    do { if (Compare_Hero_Speed_WO(*end,*objects.First)) break; ++end; } while (end!=objects.Last);
    auto* predicted=static_cast<const Triple_XK*>(Predict_Position_RM(target,1.0f));
    const Triple_XK position=*predicted;
    bool stop=false;
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(end-storage);++i) {
        auto* object=storage[i];
        if (!object) continue;
        void* behavior=Object_Behavior_XK(object,9);
        if (!behavior) continue;
        // Signatures from 0x140424b98/bd5: slots 46 and 43, rcx behavior,
        // rdx source position, r8 target, r9 order context; slot 43 also
        // receives the stack pointer to the predicted position. Both return AL.
        if (Slot_XK<bool(*)(void*,const float*,void*,void*)>(behavior,46)(behavior,&object->PositionX,target,order->Context)) { stop=true; break; }
        point[0]=position.X; point[1]=position.Y; point[2]=position.Z;
        if (!Slot_XK<bool(*)(void*,const float*,void*,void*,float*)>(behavior,43)(behavior,&object->PositionX,target,order->Context,point) || !Can_Reach_Terrain_Position_XA(&o->Objects,object,&object->PositionX,&target->PositionX)) { stop=true; break; }
    }
    if (!stop) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from 0x140424c25: mode slot 71, rcx only, rax spatial manager.
        void* spatial=Slot_XK<void*(*)(void*)>(mode,71)(mode);
        if (spatial) {
            game_stl::Vector<std::uint32_t> ids{};
            const auto count=static_cast<std::uint64_t>(end-storage);
            for (std::uint32_t i=0;i<count;++i) {
                auto* object=storage[i]; if (!object) continue;
                const float radius=collision::Collision_Object_Radius(object);
                const auto kind=static_cast<Movement_Type_XK*>(object->Type)->Kind;
                void* behavior=Object_Behavior_XK(object,1); if (!behavior) continue;
                // The 0x20-byte bounds overwrite the dead vector local at rbp-0x31;
                // the original keeps its storage/capacity in nonvolatile registers.
                float shape[8]; Construct_Rotated_Bounds_KR(object,shape);
                if (ids.size()) ids.Last=ids.First;
                Find_Type16_Spatial_Ids_VR(spatial,shape,&ids);
                bool blocked=false;
                for (std::uint32_t j=0;j<ids.size();++j) {
                    auto* current_mode=*engine::modes::Manager_Field<Mode_Manager_XK*,0x38>();
                    auto* other=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(current_mode->Manager,ids.First[j]));
                    if (!other || other==object || reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(object,other)) continue;
                    if (kind!=5 || static_cast<Movement_Type_XK*>(other->Type)->Kind!=5) { blocked=true; break; }
                    const float other_radius=collision::Collision_Object_Radius(other);
                    const float x=other->PositionX-object->PositionX,y=other->PositionY-object->PositionY,z=other->PositionZ-object->PositionZ;
                    const float distance=foundation::Square_Root((x*x+y*y)+z*z);
                    // JBE includes unordered, unlike a C++ <= comparison.
                    if (!(distance>(other_radius+radius)*0.4f)) { blocked=true; break; }
                }
                if (!blocked) {
                    // Signatures from 0x140424dde/de9: slot 49 returns EAX;
                    // slot 39 receives that dword in edx; result ignored.
                    auto* vtable=*static_cast<void***>(behavior);
                    const auto value=reinterpret_cast<std::uint32_t(*)(void*)>(vtable[49])(behavior);
                    reinterpret_cast<void(*)(void*,std::uint32_t)>(vtable[39])(behavior,value);
                }
            }
            if (ids.First) game_stl::Free_Storage(&ids);
        }
    }
    game_stl::Deallocate_Bytes(storage,static_cast<std::uint64_t>(capacity-storage)*8);
}
REIMPL_REPLACE(0x140424890,leaf::Update_Group_Target_Movement_XK);
}
