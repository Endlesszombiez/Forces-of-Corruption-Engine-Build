#include "game/render/lightning.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/io/story_log.hpp"
#include "game/net/internet_player.hpp"
#include "game/ai/property_lists.hpp"
#include "game/collision/moving_query_deque.hpp"
#include "game/ai/adjustment_fallback.hpp"
#include "game/video/playback.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/render/occlusion_cache.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/render/terrain_decal_database.hpp"
#include "game/ai/data_manager.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/lua/script/named_pool.hpp"
#include "game/events/factory.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/effect_cache.hpp"
// Round 142: original names unknown except where RTTI identifies the class.
#include "core/hook.hpp"
#include "game/leaf/leaf_ade/leaf_api_ade.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_aci/leaf_api_aci.hpp"
#include "game/leaf/leaf_acm/leaf_api_acm.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/anim/animation_bits.hpp"
#include <windows.h>
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
struct Point_ADE { float X, Y, Z; };
static_assert(sizeof(Point_ADE) == 12);
FIELD(Point_ADE,X,0); FIELD(Point_ADE,Y,4); FIELD(Point_ADE,Z,8);
// alLightningBolt: RTTI 0x1408ffc58; constructor stores identify these fields.
// Cable settings occupy +0xc8..+0x217 (constructor 0x1407b3300).
struct Lightning_ADE {
    void* Vtable;
    std::uint8_t Pad08[8];
    void* Vtable10;
    std::uint8_t Pad18[8];
    void* Vtable20;
    std::uint8_t Pad28[0xa0];
    std::uint8_t Cable[0x150];
    Point_ADE Start, End;
    float Parameter230, Length;
    Point_ADE Displacement;
    float Parameter244, Twist;
    std::uint32_t Parameter24c;
    float RadialScale;
    std::uint8_t Flag254;
    char Name[0x11b];
    std::uint64_t State370;
    std::uint8_t Pad378[8];
    game_stl::Vector<std::uint8_t> Storage;
    void* PendingFirst;
    void* PendingLast;
    std::uint32_t PendingCount;
};
FIELD(Lightning_ADE,Vtable,0); FIELD(Lightning_ADE,Vtable10,0x10); FIELD(Lightning_ADE,Vtable20,0x20);
FIELD(Lightning_ADE,Cable,0xc8); FIELD(Lightning_ADE,Start,0x218); FIELD(Lightning_ADE,End,0x224);
FIELD(Lightning_ADE,Parameter230,0x230); FIELD(Lightning_ADE,Length,0x234);
FIELD(Lightning_ADE,Displacement,0x238); FIELD(Lightning_ADE,Parameter244,0x244);
FIELD(Lightning_ADE,Twist,0x248); FIELD(Lightning_ADE,Parameter24c,0x24c);
FIELD(Lightning_ADE,RadialScale,0x250); FIELD(Lightning_ADE,Flag254,0x254);
FIELD(Lightning_ADE,Name,0x255); FIELD(Lightning_ADE,State370,0x370); FIELD(Lightning_ADE,Storage,0x380);
FIELD(Lightning_ADE,PendingFirst,0x398); FIELD(Lightning_ADE,PendingLast,0x3a0);
FIELD(Lightning_ADE,PendingCount,0x3a8); static_assert(sizeof(Lightning_ADE)==0x3b0);
void Construct_Lightning_Base_ADE(Lightning_ADE* bolt) {
    leaf::Construct_Al_Renderable_LK(bolt);
    engine::graphics::Install_Lightning_Bolt_Tables(bolt);
    bolt->Name[0] = 0; // Empty inline name until assigned.
    leaf::Construct_Cable_Settings_ACH(bolt->Cable);
}
float Clamp_Displacement_ADE(float value) {
    // COMISS/JB sends unordered below zero; MINSS picks operand two on equality.
    if (!(value >= 0.0f)) return 0.0f;
    const float one=(1.0f);
    return value<one ? value : one;
}
void Update_Lightning_ADE(void* self) {
    // Cross-round 0x1407e1760 reads RCX only; returns residual RAX (rule 15).
    reimpl::original<void (*)(void*)>(0x1407e1760)(self);
}
struct Plane_Vertex_ADE { std::uint64_t Components[3]; };
static_assert(sizeof(Plane_Vertex_ADE)==0x18);
FIELD(Plane_Vertex_ADE,Components,0);
// Map node: links +0/+8/+0x10, nil +0x19, owned value +0x28 (0x1407f1f90).
struct Tree_Node_ADE {
    Tree_Node_ADE* Left;
    Tree_Node_ADE* Parent;
    Tree_Node_ADE* Right;
    std::uint8_t Color, Nil;
    std::uint8_t Pad1a[0xe];
    void* Value;
};
FIELD(Tree_Node_ADE,Left,0); FIELD(Tree_Node_ADE,Parent,8); FIELD(Tree_Node_ADE,Right,0x10);
FIELD(Tree_Node_ADE,Nil,0x19); FIELD(Tree_Node_ADE,Value,0x28);
static_assert(sizeof(Tree_Node_ADE)==0x30);
struct Tree_ADE { Tree_Node_ADE* Head; std::uint64_t Size; };
FIELD(Tree_ADE,Head,0); FIELD(Tree_ADE,Size,8);
void Destroy_Trivial_Tree_ADE(Tree_ADE& tree) {
    auto* node=tree.Head->Parent;
    while(!node->Nil) {
        reimpl::original<void (*)(void*,void*,void*)>(0x14006c2e0)(&tree,&tree,node->Right);
        auto* left=node->Left;
        game_stl::Game_Delete(node,0x30);
        node=left;
    }
    game_stl::Game_Delete(tree.Head,0x30);
}
struct Object_Record_ADE { std::uint8_t Bytes[0xa0]; };
struct Inspection_Record_ADE { std::uint8_t Bytes[0x1a8]; };
static_assert(sizeof(Object_Record_ADE)==0xa0);
static_assert(sizeof(Inspection_Record_ADE)==0x1a8);
// GenericMultiLinkedList sentinel: 0x1407ebaf0 accesses Prev and Object.
struct Membership_ADE { Membership_ADE* Next; Membership_ADE* Prev; void* List; void* Object; };
FIELD(Membership_ADE,Prev,8); FIELD(Membership_ADE,Object,0x18);
struct Reference_List_ADE { void* Vtable; Membership_ADE Sentinel; };
FIELD(Reference_List_ADE,Sentinel,8);
// Thread-local string at TLS +0x10, as accessed in 0x1407ecf00.
struct TLS_ADE { std::uint8_t Pad[0x10]; game_stl::String Text; };
FIELD(TLS_ADE,Text,0x10);
struct List_Node_ADE { List_Node_ADE* Next; List_Node_ADE* Prev; std::uint64_t Value; };
FIELD(List_Node_ADE,Next,0); FIELD(List_Node_ADE,Prev,8); static_assert(sizeof(List_Node_ADE)==0x18);
struct Release_Member_ADE { std::uint8_t Pad[0x40]; void* MemberVtable; };
FIELD(Release_Member_ADE,MemberVtable,0x40);
void Release_ADE(void* object) {
    using Fn=void (*)(void*);
    (*static_cast<Fn**>(object))[1](object);
}
#undef FIELD
}

namespace leaf {
void* Construct_Lightning_Bolt_ADE(void* self,const float* start,const float* end,float parameter,
                                  const float* displacement,float twist,float radial_scale,float parameter244) {
    auto* bolt=static_cast<Lightning_ADE*>(self);
    Construct_Lightning_Base_ADE(bolt);
    bolt->PendingFirst=nullptr; bolt->PendingLast=nullptr; bolt->PendingCount=0;
    bolt->Start.X=start[0]; bolt->Start.Y=start[1]; bolt->Start.Z=start[2];
    bolt->End.X=end[0]; bolt->End.Y=end[1]; bolt->End.Z=end[2];
    bolt->Parameter230=parameter;
    const float y=start[1]-end[1], z=start[2]-end[2], x=start[0]-end[0];
    bolt->Storage.First=nullptr; bolt->Storage.Last=nullptr; bolt->Storage.End=nullptr;
    bolt->Length=std::sqrt((y*y+x*x)+z*z);
    const float dz=Clamp_Displacement_ADE(displacement[2]);
    const float dy=Clamp_Displacement_ADE(displacement[1]);
    const float dx=Clamp_Displacement_ADE(displacement[0]);
    bolt->Displacement.X=dx; bolt->Parameter244=parameter244; bolt->Displacement.Y=dy;
    bolt->State370=0; bolt->Parameter24c=0; bolt->Flag254=0;
    bolt->Twist=twist; bolt->Displacement.Z=dz; bolt->RadialScale=radial_scale;
    Update_Lightning_ADE(bolt);
    return bolt;
}
REIMPL_REPLACE(0x1407e01f0, leaf::Construct_Lightning_Bolt_ADE);
void* Clone_Lightning_Bolt_ADE(void* self) {
    auto* source=static_cast<Lightning_ADE*>(self);
    auto* bolt=static_cast<Lightning_ADE*>(game_stl::Game_New(0x3b0));
    if(bolt) {
        const float parameter=source->Parameter230;
        const Point_ADE end=source->End, start=source->Start;
        const float dy=source->Displacement.Y, dz=source->Displacement.Z, dx=source->Displacement.X;
        Construct_Lightning_Base_ADE(bolt);
        bolt->Start=start; bolt->End=end;
        bolt->Storage.First=nullptr; bolt->Storage.Last=nullptr; bolt->Storage.End=nullptr;
        bolt->PendingFirst=nullptr; bolt->PendingLast=nullptr; bolt->PendingCount=0;
        const float y=start.Y-end.Y, x=start.X-end.X, z=start.Z-end.Z;
        bolt->Parameter230=parameter; bolt->Length=std::sqrt((y*y+x*x)+z*z);
        const float clamped_z=Clamp_Displacement_ADE(dz), clamped_y=Clamp_Displacement_ADE(dy);
        bolt->Displacement.X=Clamp_Displacement_ADE(dx);
        bolt->Displacement.Y=clamped_y; bolt->Displacement.Z=clamped_z;
        bolt->Parameter244=15.0f; bolt->Twist=0.0f; bolt->State370=0;
        bolt->Parameter24c=0; bolt->RadialScale=0.0f; bolt->Flag254=0;
        Update_Lightning_ADE(bolt);
    }
    // Original still passes address 0xc8 when allocation returns null.
    auto* cable=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(bolt)+offsetof(Lightning_ADE,Cable));
    Assign_Cable_Description_ACM(cable,source->Cable);
    return bolt;
}
REIMPL_REPLACE(0x1407e0510, leaf::Clone_Lightning_Bolt_ADE);
void Resize_Plane_Vertices_ADE(void* self,std::uint64_t count) {
    auto* vector=static_cast<game_stl::Vector<Plane_Vertex_ADE>*>(self);
    const auto size=vector->size();
    if(count<size) vector->Last=vector->First+count;
    else if(count>size) {
        if(count>vector->capacity()) { Grow_Plane_Vertices_ACM(self,count); return; }
        auto* last=vector->Last;
        for(auto remaining=count-size;remaining;--remaining,++last) {
            last->Components[0]=0; last->Components[1]=0; last->Components[2]=0;
        }
        vector->Last=last;
    }
    // Rule 15: only arithmetic temporaries remain in RAX.
}
REIMPL_REPLACE(0x1407e0120, leaf::Resize_Plane_Vertices_ADE);
void Submit_Default_Lightning_Buffers_ADE(void* self,std::uintptr_t unused,std::int32_t buffer,
                                        std::uintptr_t,std::int32_t indices) {
    auto* bolt=static_cast<Lightning_ADE*>(self);
    game_stl::String texture;
    texture.Pointer=static_cast<char*>(game_stl::Game_New(0x20));
    texture.Size=0x15; texture.Capacity=0x1f;
    // Source bytes include a NUL at byte 20; byte 21 also receives NUL.
    std::memcpy(texture.Pointer,"lightning_default.tga",0x15);
    texture.Pointer[0x15]=0;
    Set_Cable_Texture_ACH(bolt->Cable,&texture);
    if(texture.Capacity>=0x10) game_stl::Deallocate_Bytes(texture.Pointer,texture.Capacity+1);
    Submit_Cable_Buffers_ACI(bolt->Cable,unused,buffer,indices); // Rule 15: void tail.
}
REIMPL_REPLACE(0x1407e0dc0, leaf::Submit_Default_Lightning_Buffers_ADE);


void Destroy_Static_Inspection_Records_ADE() {
    auto& vector=*reimpl::at<game_stl::Vector<Inspection_Record_ADE>>(0x140a62538);
    if(!vector.First) return;
    auto* last=vector.Last;
    for(auto* item=vector.First;item!=last;++item) Destroy_Inspection_Record_OK(item);
    game_stl::Free_Storage(&vector);
}
REIMPL_REPLACE(0x1407ea9d0, leaf::Destroy_Static_Inspection_Records_ADE);
void Destroy_Static_String_Vector_ADE() {
    auto* vector=reimpl::at<game_stl::Vector<game_stl::String>>(0x140a61f68);
    if(!vector->First) return;
    reimpl::original<void (*)(void*,void*)>(0x140025180)(vector->First,vector->Last);
    game_stl::Free_Storage(vector);
}
REIMPL_REPLACE(0x1407e91d0, leaf::Destroy_Static_String_Vector_ADE);
void Destroy_Static_UI_Strings_ADE() {
    auto* vector=static_cast<game_stl::Vector<game_stl::String>*>(engine::ai::Player_Hint_Names_Vector());
    if(!vector->First) return;
    for(auto* item=vector->First;item!=vector->Last;++item) game_stl::Tidy(item);
    game_stl::Free_Storage(vector);
}
REIMPL_REPLACE(0x1407f3b00, leaf::Destroy_Static_UI_Strings_ADE);
void Destroy_Static_Three_Vectors_ADE() {
    engine::ai::Shutdown_Property_Lists();
}
REIMPL_REPLACE(0x1407f8e40, leaf::Destroy_Static_Three_Vectors_ADE);
void Destroy_Thread_Local_String_ADE() {
    const auto index=*reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto** blocks=reinterpret_cast<TLS_ADE**>(__readgsqword(0x58));
    game_stl::Tidy(&blocks[index]->Text);
}
REIMPL_REPLACE(0x1407ecf00, leaf::Destroy_Thread_Local_String_ADE);
void Destroy_Static_Wide_String_ADE() { game_stl::Tidy(reimpl::at<game_stl::WString>(0x140a11948)); }
REIMPL_REPLACE(0x1407e9690, leaf::Destroy_Static_Wide_String_ADE);
void Destroy_Static_Name_ADE() {engine::graphics::Shutdown_Surface_FX_Database();}
REIMPL_REPLACE(0x1407f1f20, leaf::Destroy_Static_Name_ADE);
void Destroy_Static_UI_Name_ADE() {engine::ai::Shutdown_Player_Adjustment_Dummy();}
REIMPL_REPLACE(0x1407f3300, leaf::Destroy_Static_UI_Name_ADE);
void Destroy_Static_Tree_ADE() { Destroy_Trivial_Tree_ADE(*reimpl::at<Tree_ADE>(0x140a61cd0)); }
REIMPL_REPLACE(0x1407e7fc0, leaf::Destroy_Static_Tree_ADE);
void Destroy_Static_String_Tree_ADE() {
    auto& tree=*reimpl::at<Tree_ADE>(0x140a62608);
    const auto address=reinterpret_cast<std::uintptr_t>(&tree);
    Erase_String_Tree40_VL(address,address,tree.Head->Parent);
    game_stl::Game_Delete(tree.Head,0x40);
}
REIMPL_REPLACE(0x1407eac10, leaf::Destroy_Static_String_Tree_ADE);
void Destroy_Static_String_List_And_Vector_ADE() {
    engine::lua::Destroy_Named_Script_Pool();
}
REIMPL_REPLACE(0x1407ede10, leaf::Destroy_Static_String_List_And_Vector_ADE);
void Destroy_Static_List_Nodes_ADE(){engine::video::Destroy_Credits_List();}
REIMPL_REPLACE(0x1407f17e0, leaf::Destroy_Static_List_Nodes_ADE);
void Destroy_Static_Service_ADE() {
    auto* object=*reimpl::at<void*>(0x140b3b5f8);
    if(!object) return;
    // CFG dispatch slot 0x1407fdcd8 -> jmp RAX (0x1407e2330).
    // Signature from call site 0x1407fc147: RCX only, full RAX result; slot 2.
    using Get=void* (*)(void*);
    auto* service=(*static_cast<Get**>(object))[2](object);
    if(service) {
        // Signature from call site 0x1407fc163: RCX, EDX=1; destructor slot 0.
        using Delete=void* (*)(void*,std::uint32_t);
        (*static_cast<Delete**>(service))[0](service,1);
    }
    // Rule 15: tested/ignored results only.
}
REIMPL_REPLACE(0x1407fc130, leaf::Destroy_Static_Service_ADE);
void Destroy_Static_Animation_Pair_ADE() { engine::ai::Clear_Perception_Reachability_Bits(); }
REIMPL_REPLACE(0x1407f0d30, leaf::Destroy_Static_Animation_Pair_ADE);
void Delete_Static_Optional_Object_ADE() { events::Shutdown_Factories(); }
REIMPL_REPLACE(0x1407f4420, leaf::Delete_Static_Optional_Object_ADE);
void Destroy_Static_Owned_Table_ADE() {
    collision::Shutdown_Moving_Query_Deque();
}
REIMPL_REPLACE(0x1407f8b00, leaf::Destroy_Static_Owned_Table_ADE);
std::uintptr_t Release_Static_Member_ADE(std::uintptr_t,std::uintptr_t,std::uintptr_t,std::uintptr_t){engine::video::Shutdown();return 0;}
REIMPL_REPLACE(0x1407f18d0, leaf::Release_Static_Member_ADE);
// Rule 15: RAX in each table setter is consumed by its store, not a return value.
void Destroy_Static_Galactic_Pathfinder_ADE() { engine::modes::Reset_Galactic_Pathfinder_Holder(); }
REIMPL_REPLACE(0x1407e6920, leaf::Destroy_Static_Galactic_Pathfinder_ADE);
void Destroy_Static_AI_Data_Manager_ADE() {engine::ai::Reset_Data_Manager_Holder();}
REIMPL_REPLACE(0x1407e6ba0, leaf::Destroy_Static_AI_Data_Manager_ADE);

void Destroy_Static_Refcount_ADE() { reimpl::use_original_vtable(reimpl::at<void>(0x140b36e28),0x1407ff8b8); }
REIMPL_REPLACE(0x1407f46d0, leaf::Destroy_Static_Refcount_ADE);
void Destroy_Static_Marshaller_A_ADE() { engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::Plan); }
REIMPL_REPLACE(0x1407f9360, leaf::Destroy_Static_Marshaller_A_ADE);
void Destroy_Static_Marshaller_B_ADE() { engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::TechTree); }
REIMPL_REPLACE(0x1407f93b0, leaf::Destroy_Static_Marshaller_B_ADE);
void Destroy_Static_Pass_Records_ADE() {
    engine::graphics::Shutdown_Occlusion_Cache();
}
REIMPL_REPLACE(0x1407f2fe0, leaf::Destroy_Static_Pass_Records_ADE);
void Destroy_Static_Camera_System_ADE() {
    engine::camera::Shutdown_Motion_System();
}
REIMPL_REPLACE(0x1407ef240, leaf::Destroy_Static_Camera_System_ADE);
void Destroy_Static_Owned_Record_Map_ADE(){engine::graphics::Shutdown_Terrain_Decal_Database();}
REIMPL_REPLACE(0x1407f1f90, leaf::Destroy_Static_Owned_Record_Map_ADE);
void Destroy_Static_Two_Map_Owner_ADE() {
    engine::resources::Destroy_Trade_Routes();
}
REIMPL_REPLACE(0x1407f20d0, leaf::Destroy_Static_Two_Map_Owner_ADE);
void Destroy_Static_Text_Resources_ADE() {
    auto** block=reimpl::at<void*>(0x140a17470);
    if(*block) {
        game_stl::Game_Delete(*block,0); // Rule 8: sized delete ignores leftover RDX.
        *block=nullptr;
    }
    static_cast<void(*)(void*)>(&::engine::net::Destroy_Player_Value_Vector)(reimpl::at<void>(0x140a17458));
    Tidy_WString_Member_Entry(reimpl::at<void>(0x140a17410));
    Tidy_WString_Member_Entry(reimpl::at<void>(0x140a173f0));
    Tidy_WString_Member_Entry(reimpl::at<void>(0x140a173d0));
    Tidy_WString_Member_Entry(reimpl::at<void>(0x140a173b0));
    game_stl::Tidy(reimpl::at<game_stl::String>(0x140a17390));
}
REIMPL_REPLACE(0x1407efb70, leaf::Destroy_Static_Text_Resources_ADE);
void Destroy_Static_Effect_Resources_ADE(){engine::factions::Destroy_Database(engine::factions::Primary());}
REIMPL_REPLACE(0x1407ef8e0, leaf::Destroy_Static_Effect_Resources_ADE);
void Destroy_Static_Log_Window_ADE() {
    engine::event_log::Shutdown();
}
REIMPL_REPLACE(0x1407f4f90, leaf::Destroy_Static_Log_Window_ADE);
} // namespace leaf
