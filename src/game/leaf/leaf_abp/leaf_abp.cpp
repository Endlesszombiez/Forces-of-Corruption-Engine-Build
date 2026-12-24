#include "game/modes/formation_scratch.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/trigonometry.hpp"
// Recovered leaf_abp routines. Descriptive names are used where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abp/leaf_api_abp.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include <intrin.h>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
template<class Fn> Fn Slot_ABP(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
struct Vector3_ABP { float X, Y, Z; };
static_assert(sizeof(Vector3_ABP) == 0xc);
static_assert(offsetof(Vector3_ABP,X)==0); static_assert(offsetof(Vector3_ABP,Y)==4); static_assert(offsetof(Vector3_ABP,Z)==8);
struct Matrix_ABP { float Row[3][4]; };
static_assert(sizeof(Matrix_ABP)==0x30); static_assert(offsetof(Matrix_ABP,Row)==0);
Matrix_ABP Identity_ABP() { return {{{1,0,0,0},{0,1,0,0},{0,0,1,0}}}; }
struct Mode_ABP {
    std::uint8_t Pad00[0x10]; std::int32_t Frame;
    std::uint8_t Pad14[4]; void* Registry;
    std::uint8_t Pad20[0x268]; Vector3_ABP* Player_Angles;
};
static_assert(offsetof(Mode_ABP,Frame)==0x10); static_assert(offsetof(Mode_ABP,Registry)==0x18); static_assert(offsetof(Mode_ABP,Player_Angles)==0x288);
Mode_ABP* Current_Mode_ABP() { return *engine::modes::Manager_Field<Mode_ABP*,0x38>(); }
struct Player_ABP { std::uint8_t Pad00[0x48]; std::int32_t Index, Id; };
static_assert(offsetof(Player_ABP,Index)==0x48); static_assert(offsetof(Player_ABP,Id)==0x4c);
struct Type_Pair_ABP { void* Key; void* Type; };
static_assert(sizeof(Type_Pair_ABP)==0x10); static_assert(offsetof(Type_Pair_ABP,Type)==8);
struct Preview_Type_ABP {
    std::uint8_t Pad00[0x958]; Type_Pair_ABP* Ground_Types;
    std::uint8_t Pad960[0x18]; Type_Pair_ABP* Space_Types; std::int32_t Space_Count;
    std::uint8_t Pad984[0x478]; float Height;
};
static_assert(offsetof(Preview_Type_ABP,Ground_Types)==0x958); static_assert(offsetof(Preview_Type_ABP,Space_Types)==0x978); static_assert(offsetof(Preview_Type_ABP,Space_Count)==0x980); static_assert(offsetof(Preview_Type_ABP,Height)==0xdfc);
struct Preview_Model_ABP { std::uint8_t Pad00[0x40]; float Scale; };
static_assert(offsetof(Preview_Model_ABP,Scale)==0x40);
struct Preview_Shadow_ABP { std::uint8_t Pad00[0xb8]; float Color[4]; };
static_assert(offsetof(Preview_Shadow_ABP,Color)==0xb8);
struct Model_Color_ABP { std::uint8_t Pad00[0x13c]; float Color[4]; };
static_assert(offsetof(Model_Color_ABP,Color)==0x13c);
struct Preview_ABP {
    std::uint8_t Pad00[0x820]; Preview_Type_ABP* Type; Preview_Shadow_ABP* Shadow;
    Preview_Model_ABP** First; Preview_Model_ABP** Last; std::uint8_t Pad840[8]; std::uint8_t Valid;
};
static_assert(offsetof(Preview_ABP,Type)==0x820); static_assert(offsetof(Preview_ABP,Shadow)==0x828); static_assert(offsetof(Preview_ABP,First)==0x830); static_assert(offsetof(Preview_ABP,Last)==0x838); static_assert(offsetof(Preview_ABP,Valid)==0x848);
std::uint64_t Preview_Count_ABP(const Preview_ABP* p) {
    return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(p->Last)-reinterpret_cast<std::intptr_t>(p->First))>>3);
}
float Radians_ABP(float angle) {
    // 0x1408007dc = pi, 7d4 = 2, 7f4 = 360; preserve mul/div/mul order.
    return ((3.1415927410125732f*2.0f)/360.0f)*angle;
}
void Rotate_Y_ABP(Matrix_ABP& m,float angle) {
    const auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000u;
    const float sine=exponent>0x1d000000u?foundation::Sine(angle):angle;
    const float cosine=exponent>0x1d000000u?foundation::Cosine(angle):1.0f;
    for(auto& row:m.Row) {
        const float x=row[0],z=row[2];
        row[0]=x*cosine-z*sine; row[2]=z*cosine+x*sine;
    }
}
void Rotate_X_ABP(Matrix_ABP& m,float angle) {
    const auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000u;
    const float sine=exponent>0x1d000000u?foundation::Sine(angle):angle;
    const float cosine=exponent>0x1d000000u?foundation::Cosine(angle):1.0f;
    for(auto& row:m.Row) {
        const float y=row[1],z=row[2];
        row[1]=y*cosine+z*sine; row[2]=z*cosine-y*sine;
    }
}
void Apply_Preview_Matrix_ABP(Preview_Model_ABP* model,Matrix_ABP& m) {
    const float scale=model->Scale;
    for(auto& row:m.Row) for(std::size_t c=0;c<3;++c) row[c]*=scale;
    // Assignment RULING at 0x140034c6f (also 0x1400350d7): slot 5,
    // signature from call site: RCX=model, RDX=matrix; XMM1 is stored.
    Slot_ABP<void(*)(void*,const float*)>(model,5)(model,&m.Row[0][0]);
}

void Set_Preview_Color_ABP(Preview_Model_ABP* model,bool valid,float brightness) {
    float temporary[4],color[4];
    leaf::Copy_Float4(temporary,engine::config::Game_Constants_Offset<float>(valid?0x116e8:0x116f8));
    leaf::Copy_Float4(color,temporary);
    // Ground previews copy RGB without arithmetic; space previews multiply by 1.5.
    const float r=brightness==1.0f?color[0]:color[0]*brightness;
    const float g=brightness==1.0f?color[1]:color[1]*brightness;
    const float b=brightness==1.0f?color[2]:color[2]*brightness;
    auto* hierarchy=static_cast<Model_Color_ABP*>(game::Get_Hierarchy_Model(model));
    hierarchy->Color[0]=r; hierarchy->Color[1]=g; hierarchy->Color[2]=b; hierarchy->Color[3]=1.0f;

}

// GUI window / GUIGadgetClass layouts: mouse handler 0x1401e34e0.
// GUIGadgetClass family slots verified in virtual_methods.tsv and code:
// slot 4 alpha: 0x1401d14b0 / 0x1401e9800 (RCX,XMM1);
// slot 7 type: 0x1401d6280 / 0x1401e03e0 (EAX);
// slot 14 event: 0x1401ceca0 / 0x1401d6290 (RCX,RDX);
// slot 15 hover update: 0x1401d1da0 / 0x1401e4030 (RCX,
// optional event RDX, ignored return).
struct Child_Window_ABP { std::uint8_t Pad00[0xe8]; std::uint8_t Active; };
static_assert(offsetof(Child_Window_ABP,Active)==0xe8);
struct Gadget_ABP {
    std::uint8_t Pad00[0x44]; float X,Y,Width,Height;
    std::uint8_t Pad54[0x34]; std::int32_t Hover,Old_Hover;
    std::uint8_t Pad90[0x40]; Child_Window_ABP* Child;
};
static_assert(offsetof(Gadget_ABP,X)==0x44); static_assert(offsetof(Gadget_ABP,Y)==0x48); static_assert(offsetof(Gadget_ABP,Width)==0x4c); static_assert(offsetof(Gadget_ABP,Height)==0x50); static_assert(offsetof(Gadget_ABP,Hover)==0x88); static_assert(offsetof(Gadget_ABP,Old_Hover)==0x8c); static_assert(offsetof(Gadget_ABP,Child)==0xd0);
struct Gadget_Node_ABP { Gadget_Node_ABP* Next; Gadget_Node_ABP* Prev; Gadget_ABP* Gadget; };
static_assert(offsetof(Gadget_Node_ABP,Next)==0); static_assert(offsetof(Gadget_Node_ABP,Gadget)==0x10);
struct Alpha_Item_ABP { std::uint8_t Storage[0x90]; };
static_assert(sizeof(Alpha_Item_ABP)==0x90);
struct Window_ABP {
    std::uint8_t Pad00[0xb8]; float X,Y,Width,Height; Gadget_Node_ABP* Head;
    std::uint8_t PadD0[8]; std::int32_t Hover,Old_Hover; std::uint8_t Disabled;
    std::uint8_t PadE1[7]; void(*Callback)(void*);
    std::uint8_t PadF0[0x30]; Alpha_Item_ABP* First; Alpha_Item_ABP* Last;
    std::uint8_t Pad130[8]; float Alpha;
};
static_assert(offsetof(Window_ABP,X)==0xb8); static_assert(offsetof(Window_ABP,Y)==0xbc); static_assert(offsetof(Window_ABP,Width)==0xc0); static_assert(offsetof(Window_ABP,Height)==0xc4); static_assert(offsetof(Window_ABP,Head)==0xc8); static_assert(offsetof(Window_ABP,Hover)==0xd8); static_assert(offsetof(Window_ABP,Old_Hover)==0xdc); static_assert(offsetof(Window_ABP,Disabled)==0xe0); static_assert(offsetof(Window_ABP,Callback)==0xe8); static_assert(offsetof(Window_ABP,First)==0x120); static_assert(offsetof(Window_ABP,Last)==0x128); static_assert(offsetof(Window_ABP,Alpha)==0x138);
#pragma pack(push,4)
// Exact original stack extents: rsp+30..70, rbp-59..-49, rbp-49..+27.
struct Hover_Event_ABP {
    std::uint32_t Kind; float X,Y; std::uint8_t Flag; std::uint8_t Pad0D[3];
    std::uint64_t Key_Value; std::uint32_t Reserved; std::uint8_t Pad1C[4]; game_stl::WString Text;
};
struct Mouse_Event_ABP { std::uint32_t Buttons; float X,Y; std::uint8_t Pad0C[4]; };
struct Callback_Event_ABP {
    std::uint32_t Kind; std::uint8_t Pad04[4]; game_stl::String Name;
    std::uint8_t Flag; std::uint8_t Pad29[3]; std::uint64_t Key_Value;
    std::uint64_t Reserved; std::uint8_t Pad3C[4]; game_stl::WString Text; std::uint64_t Tail[2];
};
#pragma pack(pop)
static_assert(sizeof(Hover_Event_ABP)==0x40); static_assert(offsetof(Hover_Event_ABP,Kind)==0); static_assert(offsetof(Hover_Event_ABP,X)==4); static_assert(offsetof(Hover_Event_ABP,Y)==8); static_assert(offsetof(Hover_Event_ABP,Flag)==0xc); static_assert(offsetof(Hover_Event_ABP,Key_Value)==0x10); static_assert(offsetof(Hover_Event_ABP,Reserved)==0x18); static_assert(offsetof(Hover_Event_ABP,Text)==0x20);
static_assert(sizeof(Mouse_Event_ABP)==0x10); static_assert(offsetof(Mouse_Event_ABP,Buttons)==0); static_assert(offsetof(Mouse_Event_ABP,X)==4); static_assert(offsetof(Mouse_Event_ABP,Y)==8);
static_assert(sizeof(Callback_Event_ABP)==0x70); static_assert(offsetof(Callback_Event_ABP,Kind)==0); static_assert(offsetof(Callback_Event_ABP,Name)==8); static_assert(offsetof(Callback_Event_ABP,Flag)==0x28); static_assert(offsetof(Callback_Event_ABP,Key_Value)==0x2c); static_assert(offsetof(Callback_Event_ABP,Reserved)==0x34); static_assert(offsetof(Callback_Event_ABP,Text)==0x40); static_assert(offsetof(Callback_Event_ABP,Tail)==0x60);
void Send_Hover_ABP(Gadget_ABP* gadget,std::uint32_t kind,float x,float y) {
    Hover_Event_ABP event;
    event.Kind=kind; event.X=x; event.Y=y; event.Flag=0; event.Key_Value=0; event.Reserved=0;
    event.Text.Pointer=nullptr; event.Text.Size=0; event.Text.Capacity=7;
    // signature from call site 0x1401e37df/0x1401e38ab: RCX=gadget,
    // RDX=event. Rule 14: XMM1 was stored to event.Y before the call.
    Slot_ABP<void(*)(void*,void*)>(gadget,14)(gadget,&event);
    event.Kind=0xffffffffu; event.X=0; event.Y=0; event.Flag=0; event.Key_Value=0; event.Reserved=0;
    event.Text.Size=0; const_cast<wchar_t*>(event.Text.c_str())[0]=0;
    if(event.Text.Capacity>=8) game_stl::Deallocate_Bytes(event.Text.Pointer,event.Text.Capacity*2+2);
}

// Tactical UI update 0x140305890: map nodes and fading notification list.
struct Component_Node_ABP {
    Component_Node_ABP* Left; Component_Node_ABP* Parent; Component_Node_ABP* Right;
    std::uint8_t Color,Is_Nil; std::uint8_t Pad1A[0xe]; void* Component;
};
static_assert(offsetof(Component_Node_ABP,Left)==0); static_assert(offsetof(Component_Node_ABP,Parent)==8); static_assert(offsetof(Component_Node_ABP,Right)==0x10); static_assert(offsetof(Component_Node_ABP,Is_Nil)==0x19); static_assert(offsetof(Component_Node_ABP,Component)==0x28);
struct Notification_ABP {
    Notification_ABP* Next; Notification_ABP* Prev; game_stl::WString Text;
    std::uint8_t Pad30[0xc]; std::uint32_t Flags; float Offset;
    std::int32_t Start_Frame; void* Component;
};
static_assert(sizeof(Notification_ABP)==0x50); static_assert(offsetof(Notification_ABP,Next)==0); static_assert(offsetof(Notification_ABP,Prev)==8); static_assert(offsetof(Notification_ABP,Text)==0x10); static_assert(offsetof(Notification_ABP,Flags)==0x3c); static_assert(offsetof(Notification_ABP,Offset)==0x40); static_assert(offsetof(Notification_ABP,Start_Frame)==0x44); static_assert(offsetof(Notification_ABP,Component)==0x48);
struct Animation_Entry_ABP { void* Model; std::uint8_t Pad08[0x60]; };
static_assert(sizeof(Animation_Entry_ABP)==0x68); static_assert(offsetof(Animation_Entry_ABP,Model)==0);
struct Tactical_UI_ABP {
    std::uint8_t Pad00[0x640]; Component_Node_ABP* Components;
    std::uint8_t Pad648[0x958]; std::uint8_t Show_Model;
    std::uint8_t PadFA1[7]; void* Model;
    std::uint8_t PadFB0[0x58]; float Width,Height;
    std::uint8_t Pad1010[0x1020]; void* Selection;
    std::uint8_t Pad2038[0x98]; void* Tooltip;
    std::uint8_t Pad20D8[0x44]; std::int32_t State;
    std::uint8_t Pad2120[0x80]; void* Selected; std::uint8_t Pending_Callback;
    std::uint8_t Pad21A9[0x9f]; void* Models[4]; std::uint8_t Animate_Current;
    std::uint8_t Pad2269[3]; std::int32_t Current_Model;
    std::uint8_t Pad2270[8]; void* Extra_Model;
    std::uint8_t Pad2280[8]; Animation_Entry_ABP Animations[10];
    std::uint8_t Animate_All,Clear_Selection; std::uint8_t Pad269A[0x136]; void(*Callback)();
    std::uint8_t Pad27D8[0x320]; Notification_ABP* Notifications; std::uint64_t Notification_Count;
};
static_assert(offsetof(Tactical_UI_ABP,Components)==0x640); static_assert(offsetof(Tactical_UI_ABP,Show_Model)==0xfa0); static_assert(offsetof(Tactical_UI_ABP,Model)==0xfa8); static_assert(offsetof(Tactical_UI_ABP,Width)==0x1008); static_assert(offsetof(Tactical_UI_ABP,Height)==0x100c); static_assert(offsetof(Tactical_UI_ABP,Selection)==0x2030); static_assert(offsetof(Tactical_UI_ABP,Tooltip)==0x20d0); static_assert(offsetof(Tactical_UI_ABP,State)==0x211c); static_assert(offsetof(Tactical_UI_ABP,Selected)==0x21a0); static_assert(offsetof(Tactical_UI_ABP,Pending_Callback)==0x21a8); static_assert(offsetof(Tactical_UI_ABP,Models)==0x2248); static_assert(offsetof(Tactical_UI_ABP,Animate_Current)==0x2268); static_assert(offsetof(Tactical_UI_ABP,Current_Model)==0x226c); static_assert(offsetof(Tactical_UI_ABP,Extra_Model)==0x2278); static_assert(offsetof(Tactical_UI_ABP,Animations)==0x2288); static_assert(offsetof(Tactical_UI_ABP,Animate_All)==0x2698); static_assert(offsetof(Tactical_UI_ABP,Clear_Selection)==0x2699); static_assert(offsetof(Tactical_UI_ABP,Callback)==0x27d0); static_assert(offsetof(Tactical_UI_ABP,Notifications)==0x2af8); static_assert(offsetof(Tactical_UI_ABP,Notification_Count)==0x2b00);
struct Battle_State_ABP { std::uint8_t Pad00[0x44]; std::int32_t State; };
static_assert(offsetof(Battle_State_ABP,State)==0x44);
struct Grid_Owner_ABP { std::uint8_t Pad00[0x190]; std::int32_t Count; std::uint8_t Pad194[4]; void** Grids; };
static_assert(offsetof(Grid_Owner_ABP,Count)==0x190); static_assert(offsetof(Grid_Owner_ABP,Grids)==0x198);
struct Grid_Object_ABP { std::uint8_t Pad00[0x78]; Vector3_ABP Position; std::uint8_t Pad84[0x21c]; void* Bounds; };
static_assert(offsetof(Grid_Object_ABP,Position)==0x78); static_assert(offsetof(Grid_Object_ABP,Bounds)==0x2a0);
struct Bounds_ABP { Vector3_ABP Center; float Radius_A,Radius_B; std::uint8_t Pad14[0xc]; };
static_assert(sizeof(Bounds_ABP)==0x20); static_assert(offsetof(Bounds_ABP,Center)==0); static_assert(offsetof(Bounds_ABP,Radius_A)==0xc); static_assert(offsetof(Bounds_ABP,Radius_B)==0x10);
// CinematicAnimationEventClass, vtable 0x1408b5760 slot 4.
struct Cinematic_Event_ABP { std::uint8_t Pad00[0x24]; std::int32_t Player; };
static_assert(offsetof(Cinematic_Event_ABP,Player)==0x24);
struct Cinematic_Object_ABP { std::uint8_t Pad00[0x18]; std::uint8_t Link; std::uint8_t Pad19[0x387]; std::uint8_t Flags; };
static_assert(offsetof(Cinematic_Object_ABP,Link)==0x18); static_assert(offsetof(Cinematic_Object_ABP,Flags)==0x3a0);
struct Cinematic_Node_ABP { void* Prev; Cinematic_Node_ABP* Next; void* Owner; std::uint8_t* Object_Link; };
static_assert(offsetof(Cinematic_Node_ABP,Next)==8); static_assert(offsetof(Cinematic_Node_ABP,Object_Link)==0x18);
struct Cinematic_List_ABP { std::uint8_t Pad00[8]; Cinematic_Node_ABP Head; };
static_assert(offsetof(Cinematic_List_ABP,Head)==8);
struct Event_Kind_ABP { std::uint8_t Pad00[0xa8]; std::uint32_t Kind; };
static_assert(offsetof(Event_Kind_ABP,Kind)==0xa8);
} // namespace

namespace leaf {
void Update_Formation_Preview_ABP(void* self,const float* position) {
    auto* preview=static_cast<Preview_ABP*>(self);
    Mode_ABP* mode=Current_Mode_ABP();
    std::int32_t mode_kind;
    if(mode) {
        // signature from call site 0x140034601: RCX=mode, entry RDX=position;
        // EAX is the mode kind. Remaining volatile positions are undefined.
        mode_kind=Slot_ABP<std::int32_t(*)(void*,const float*)>(mode,28)(mode,position);
        mode=Current_Mode_ABP();
    } else mode_kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(mode_kind==1) {
        if(!mode||!preview->Shadow||!preview->Type) return;
        Vector3_ABP point{position[0],position[1],position[2]};
        // The original startup routine 0x140012080 multiplies 6 by 20.
        constexpr float extent=6.0f*20.0f;
        float size[2]{extent,extent};
        Update_Terrain_Shadow_Transform_TM(preview->Shadow,&point.X,0.0f,size,1.0f);
        Set_Byte_2c_Unless_Owner_Thread(preview->Shadow,1);
        engine::modes::Formation_Points<Vector3_ABP> positions;
        engine::modes::Formation_Flags flags;
        auto& bits=flags.Values;
        construct_animation_bits(&bits,0);
        auto* player=static_cast<Player_ABP*>(Current_Pointer(::players::Primary_Field<void>()));
        const auto player_id=player->Id;
        player=static_cast<Player_ABP*>(Current_Pointer(::players::Primary_Field<void>()));
        const Vector3_ABP angles=Current_Mode_ABP()->Player_Angles[player->Index];
        preview->Valid=Build_Formation_Positions_ZE(mode,position,&angles.X,preview->Type,player_id,1,&positions.Values,&bits,0,0,nullptr,0,1);
        const bool population=Has_Population_Headroom_PE(Current_Mode_ABP()->Registry,player_id,preview->Type);
        const float* selected_color=engine::config::Game_Constants_Field<float,0x116f8>();
        if(!population) Fill_Bit_Array_KK(&bits,0);
        else if(preview->Valid) selected_color=engine::config::Game_Constants_Field<float,0x116e8>();
        float color[4]; Copy_Float4(color,selected_color);
        std::memcpy(preview->Shadow->Color,color,sizeof color);
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<Preview_Count_ABP(preview);++i) {
            auto* model=preview->First[i]; if(!model) continue;
            Set_Flag_Pair(model,0);
            if(!positions.Values.First||i>=static_cast<std::uint64_t>(positions.Values.Last-positions.Values.First))break;
            point=positions.Values.First[i];
            float slope_y,slope_x;
            Compute_Ground_Height_And_Slopes_TO(&point.X,&size[0],&slope_y,&slope_x,angles.Z,preview->Type->Ground_Types[static_cast<std::int32_t>(i)].Type);
            point.Z=size[0];
            Matrix_ABP matrix=Identity_ABP();
            matrix.Row[0][3]=point.X; matrix.Row[1][3]=point.Y; matrix.Row[2][3]=size[0];
            Rotate_Matrix_Z_BP(&matrix,Radians_ABP(angles.Z));
            Rotate_Y_ABP(matrix,Radians_ABP(slope_y)); Rotate_X_ABP(matrix,Radians_ABP(slope_x));
            Rotate_Matrix_Z_BP(&matrix,Radians_ABP(90.0f)); Apply_Preview_Matrix_ABP(model,matrix);
            const auto signed_index=static_cast<std::int32_t>(i);
            const bool valid=(bits.Data[static_cast<std::int64_t>(signed_index)>>3]&(1u<<(i&7)))!=0;
            Set_Preview_Color_ABP(model,valid,1.0f);
        }
        return;
    }
    mode_kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(mode) {
        // signature from call site 0x140034d79: RCX=mode; EAX kind.
        mode_kind=Slot_ABP<std::int32_t(*)(void*)>(mode,28)(mode);
        mode=Current_Mode_ABP();
    }
    if(mode_kind!=2||!mode||Preview_Count_ABP(preview)==0) return;
    auto* player=static_cast<Player_ABP*>(Current_Pointer(::players::Primary_Field<void>()));
    const auto player_id=player->Id;
    player=static_cast<Player_ABP*>(Current_Pointer(::players::Primary_Field<void>()));
    const float angle=Current_Mode_ABP()->Player_Angles[player->Index].Z;
    // signature from call site 0x140034e06: RCX=mode, EDX=player,
    // R8=position, R9=type, byte stack args 0/1; AL validity.
    preview->Valid=Slot_ABP<std::uint8_t(*)(void*,std::int32_t,const float*,void*,std::uint8_t,std::uint8_t)>(mode,80)(mode,player_id,position,preview->Type,0,1);
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<Preview_Count_ABP(preview);++i) {
        auto* model=preview->First[i]; if(!model) continue;
        Set_Flag_Pair(model,0);
        auto* type=preview->Type;
        const auto count=type->Space_Count;
        auto* member=count>0?static_cast<Preview_Type_ABP*>(type->Space_Types[static_cast<std::int32_t>(i)].Type):type;
        Vector3_ABP point{position[0],position[1],member->Height};
        if(count>0) {
            Matrix_ABP rotation=Identity_ABP(); Rotate_Matrix_Z_BP(&rotation,Radians_ABP(angle));
            Vector3_ABP offset; auto* value=static_cast<Vector3_ABP*>(Int_Triple_Table_Get(preview->Type,&offset,static_cast<std::int32_t>(i)));
            point.X+=((rotation.Row[0][1]*value->Y+rotation.Row[0][0]*value->X)+rotation.Row[0][2]*value->Z)+rotation.Row[0][3];
            point.Y+=((rotation.Row[1][1]*value->Y+rotation.Row[1][0]*value->X)+rotation.Row[1][2]*value->Z)+rotation.Row[1][3];
            point.Z+=((rotation.Row[2][1]*value->Y+rotation.Row[2][0]*value->X)+rotation.Row[2][2]*value->Z)+rotation.Row[2][3];
        }
        Matrix_ABP matrix=Identity_ABP(); matrix.Row[0][3]=point.X; matrix.Row[1][3]=point.Y; matrix.Row[2][3]=point.Z;
        Rotate_Matrix_Z_BP(&matrix,Radians_ABP(angle)); Rotate_Matrix_Z_BP(&matrix,Radians_ABP(90.0f));
        Apply_Preview_Matrix_ABP(model,matrix); Set_Preview_Color_ABP(model,preview->Valid!=0,1.5f); // 0x1408007d0
    }
}
REIMPL_REPLACE(0x1400345c0,leaf::Update_Formation_Preview_ABP);

void Update_Window_Mouse_ABP(void* self,std::uint32_t buttons,const float* point) {
    auto* window=static_cast<Window_ABP*>(self);
    const float old_alpha=window->Alpha;
    float alpha=old_alpha+(window->Disabled?-0.2666666805744171f:0.2666666805744171f); // 0x1408502e0/2dc
    if(!(alpha>=0.0f)) alpha=0.0f; else if(!(alpha<1.0f)) alpha=1.0f; // COMISS / MINSS
    window->Alpha=alpha;
    // UCOMISS/JE skips propagation when either operand is unordered.
    if(alpha!=old_alpha && old_alpha==old_alpha) {
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(window->Last-window->First);++i) {
            auto* item=window->First+i;
            // Assignment RULING at 0x1401e35ba: slot 8 takes RCX and XMM1 alpha;
            // EDX is the vector count temporary, not an argument.
            Slot_ABP<void(*)(void*,float)>(item,8)(item,window->Alpha);
        }
        for(auto* n=window->Head->Next;n!=window->Head;n=n->Next) {
            // signature from call site 0x1401e360f: RCX=gadget, XMM1=alpha.
            Slot_ABP<void(*)(void*,float)>(n->Gadget,4)(n->Gadget,window->Alpha);
        }
        alpha=window->Alpha;
    }
    // UCOMISS/JNE accepts unordered too.
    if(alpha!=1.0f && alpha==alpha) return;
    const bool inside=point[0]>=window->X && point[1]>=window->Y && !(point[0]>window->X+window->Width) && !(point[1]>window->Y+window->Height);
    if(inside) {
        if(window->Old_Hover==0) { window->Hover=1; Dispatch_Window_Input_TG(window,0x13,point,0,0); }
    } else if(window->Old_Hover!=0) { window->Hover=0; Dispatch_Window_Input_TG(window,0x14,point,0,0); }
    Gadget_ABP* modal=nullptr;
    for(auto* n=window->Head->Next;n!=window->Head;n=n->Next) {
        auto* g=n->Gadget;
        // signature from call site 0x1401e36e1: RCX=gadget, EAX=type.
        if(g && Slot_ABP<std::int32_t(*)(void*)>(g,7)(g)==9 && g->Child && g->Child->Active) { modal=g; break; }
    }
    if(window->Head->Next!=window->Head) {
        for(auto* n=window->Head->Next;n!=window->Head;n=n->Next) {
            auto* g=n->Gadget;
            const float x=(point[0]-window->X)-g->X,y=(point[1]-window->Y)-g->Y;
            const bool hit=(!modal||g==modal) && x>=0.0f && !(x>g->Width) && y>=0.0f && !(y>g->Height);
            if(hit) { if(g->Old_Hover==0) { g->Hover=1; Send_Hover_ABP(g,0x13,x,y); } }
            else if(g->Old_Hover!=0) { g->Hover=0; Send_Hover_ABP(g,0x14,x,y); }
        }
        for(auto* n=window->Head->Next;n!=window->Head;n=n->Next) {
            auto* g=n->Gadget; Mouse_Event_ABP event;
            event.Buttons=buttons; event.X=(point[0]-window->X)-g->X; event.Y=(point[1]-window->Y)-g->Y;
            // signature from call site 0x1401e397e: RCX=gadget, RDX=event;
            // rule 14: XMM1 was stored to event.X.
            Slot_ABP<void(*)(void*,void*)>(g,15)(g,&event);
            event.Buttons=0; event.X=0; event.Y=0;
        }
    }
    Callback_Event_ABP event;
    event.Kind=0xc; event.Name.Pointer=nullptr; event.Name.Size=0; event.Name.Capacity=0xf;
    event.Flag=0; event.Key_Value=0; event.Reserved=buttons;
    event.Text.Pointer=nullptr; event.Text.Size=0; event.Text.Capacity=7; event.Tail[0]=0; event.Tail[1]=0;
    // signature from call site 0x1401e39d8: RCX=event; callback return ignored.
    window->Callback(&event);
    window->Old_Hover=window->Hover;
    event.Kind=0xffffffffu; event.Name.Size=0; const_cast<char*>(event.Name.c_str())[0]=0;
    event.Flag=0; event.Key_Value=0; event.Reserved=0; event.Tail[0]=0; event.Tail[1]=0;
    event.Text.Size=0; const_cast<wchar_t*>(event.Text.c_str())[0]=0;
    game_stl::Tidy(&event.Text);
    if(event.Name.Capacity>=16) game_stl::Deallocate_Bytes(event.Name.Pointer,event.Name.Capacity+1);
}
REIMPL_REPLACE(0x1401e34e0,leaf::Update_Window_Mouse_ABP);

void Update_Tactical_Components_ABP(void* self,float elapsed) {
    auto* ui=static_cast<Tactical_UI_ABP*>(self);
    const float width=static_cast<float>(Read_First_Of_Zeroed_Pair());
    const float height=static_cast<float>(Read_Second_Of_Zeroed_Pair());
    if(width!=ui->Width||height!=ui->Height) Refresh_Tactical_Viewport_ZN(ui,0);
    if((*engine::camera::Motion_Field<std::uint8_t,0x34a>()) && ui->Pending_Callback && ui->Callback) {
        // signature from call site 0x140305908: no argument registers are
        // defined after the preceding call, and no return value is consumed.
        ui->Callback(); ui->Pending_Callback=0;
    }
    if(ui->Clear_Selection) { Select_Component_UC(ui,nullptr,0,0); ui->Selected=nullptr; ui->Selection=nullptr; }
    if(ui->State==0||ui->Clear_Selection) return;
    for(auto* n=ui->Components->Left;n!=ui->Components;) {
        void* component=n->Component;
        // signature from call site 0x14030597a: RCX=component, XMM1=elapsed.
        Slot_ABP<void(*)(void*,float)>(component,12)(component,elapsed);
        if(!n->Right->Is_Nil) { n=n->Right; while(!n->Left->Is_Nil) n=n->Left; }
        else { auto* parent=n->Parent; while(!parent->Is_Nil && n==parent->Right) { n=parent; parent=parent->Parent; } n=parent; }
    }
    if(ui->Animate_Current) Update_Model_Animations_RS(ui->Models[ui->Current_Model],elapsed,0);
    if(ui->Animate_All) for(auto& entry:ui->Animations) Update_Model_Animations_RS(entry.Model,elapsed,0);
    if(ui->Show_Model&&ui->Model) Update_Model_Animations_RS(ui->Model,elapsed,0);
    if(ui->Extra_Model) Update_Model_Animations_RS(ui->Extra_Model,elapsed,0);
    if(ui->Tooltip && ((engine::graphics::Galactic_Camera<Battle_State_ABP>())->State!=3 || ui->State!=1 || leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(ui->Tooltip),0)==0)) {
        void* tooltip=ui->Tooltip;
        if(tooltip) { BaseComponent_Destroy_SF(tooltip); game_stl::Game_Delete(tooltip,0xc8); }
        ui->Tooltip=nullptr; ui->Selected=nullptr;
    }
    const auto* mode=Current_Mode_ABP(); const auto frame=mode?mode->Frame:0;
    for(auto* n=ui->Notifications->Next;n!=ui->Notifications;) {
        void* component=n->Component;
        bool remove=component==nullptr;
        if(component) {
            const auto age=static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)-static_cast<std::uint32_t>(n->Start_Frame));
            if(age>60) { Destroy_Text_Button_VM(component); game_stl::Game_Delete(component,0x7e8); n->Component=nullptr; remove=true; }
            else {
                n->Flags=0;
                const auto fade=age>30?age-30:0;
                n->Offset=(static_cast<float>(age)/60.0f)*-70.0f; // 0x140804fb8 / 0x14085d6a8
                const float alpha=(1.0f-static_cast<float>(fade)/30.0f)*255.0f; // 0x14085acb4 / 0x1408054e8
                // Assignment RULING at 0x140305bdc: slot 4 takes RCX and EDX;
                // XMM1 was consumed by CVTTSS2SI at 0x140305bd8.
                Slot_ABP<void(*)(void*,std::int32_t)>(component,4)(component,_mm_cvttss_si32(_mm_set_ss(alpha)));
            }
        }
        if(remove) {
            auto* next=n->Next; n->Prev->Next=next; n->Next->Prev=n->Prev; --ui->Notification_Count;
            Tidy_WString_Member_Entry(&n->Text); game_stl::Game_Delete(n,0x50); n=next;
        } else n=n->Next;
    }
}
REIMPL_REPLACE(0x140305890,leaf::Update_Tactical_Components_ABP);

void Mark_Object_Grid_Circle_ABP(void* self,std::int32_t index,void* object,float radius) {
    if(!object) return;
    auto* owner=static_cast<Grid_Owner_ABP*>(self);
    // signature from call site 0x14036565c: RCX=self, entry EDX=index,
    // R8=object, XMM3=radius remain defined; AL is tested.
    if(!Slot_ABP<bool(*)(void*,std::int32_t,void*,float)>(self,72)(self,index,object,radius)) return;
    void** grids=owner->Grids;
    if(!grids||index<0||index>=owner->Count||!grids[index]) return;
    auto* source=static_cast<Grid_Object_ABP*>(object); Vector3_ABP point=source->Position;
    float result_radius=10.0f; // 0x140805898
    if(source->Bounds) {
        Bounds_ABP bounds; // rsp+30..50: preserve the whole 0x20-byte output.
        // Assignment RULING at 0x1403656dc: signature from call site,
        // slot 11 takes RCX=receiver and RDX=out only; XMM2=10 is hoisted.
        Slot_ABP<void(*)(void*,void*)>(source->Bounds,11)(source->Bounds,&bounds);
        point.X+=bounds.Center.X; point.Y+=bounds.Center.Y; point.Z+=bounds.Center.Z;
        result_radius=bounds.Radius_A>bounds.Radius_B?bounds.Radius_A:bounds.Radius_B; // MAXSS, second operand on unordered/equal
        grids=owner->Grids;
    }
    if(radius!=0.0f) result_radius=radius;
    Mark_Grid_Circle_TZ(grids[index],&point.X,result_radius);
}
REIMPL_REPLACE(0x140365630,leaf::Mark_Object_Grid_Circle_ABP);

void Apply_Cinematic_Animation_ABP(void* self) {
    // Rule 15: every return is residual RAX; the animation setter is void.
    const auto player=static_cast<Cinematic_Event_ABP*>(self)->Player;
    auto* entry=leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(Current_Mode_ABP()->Registry),player);
    if(!entry) return;
    auto* list=reinterpret_cast<Cinematic_List_ABP*>(entry);
    for(auto* n=list->Head.Next;n!=&list->Head;n=n->Next) {
        if(n->Object_Link) {
            auto* object=reinterpret_cast<Cinematic_Object_ABP*>(n->Object_Link - offsetof(Cinematic_Object_ABP,Link));
            if(!(object->Flags&2)) reimpl::original<void(*)(void*)>(0x14038de00)(object);
        }
    }
}
REIMPL_REPLACE(0x1406899f0,leaf::Apply_Cinematic_Animation_ABP);

void Register_Link_For_Event_Pair_ABP(void* first,void* second) {
    // Rule 15 / assignment ruling: EAX is only the range-compare temporary;
    // the tail target 0x1403cf500 is void (callback table at 0x140a23e38).
    if(static_cast<Event_Kind_ABP*>(second)->Kind-0x32fu<10u && static_cast<Event_Kind_ABP*>(first)->Kind-0x2cbu<20u)
        reimpl::original<void(*)(void*,void*)>(0x1403cf500)(engine::ui::Command_Bar_At<void,0x140b27f60>(),second);
}
REIMPL_REPLACE(0x140347a80,leaf::Register_Link_For_Event_Pair_ABP);
extern "C" void* Owned_Named_Method_140347a80() noexcept {return reinterpret_cast<void*>(&leaf::Register_Link_For_Event_Pair_ABP);}

void Reset_Retreat_State_ABP(void* self) {
    // Rule 15 / assignment ruling: RetreatCoordinatorClass slot 4 is a void
    // thunk to the recovered reset at 0x1403409f0.
    Reset_State_Storage_PG(self);
}
REIMPL_REPLACE(0x140340f20,leaf::Reset_Retreat_State_ABP);
} // namespace leaf
