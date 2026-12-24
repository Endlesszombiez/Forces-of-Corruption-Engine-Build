#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/behaviors/perception_access.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/foundation/string_case.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/teletype_text.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
// leaf_nj: exact recovery of assigned indirect-call routines.
#include "core/hook.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/foundation/root_class.hpp"
#include <windows.h>
#include <d3d9.h>
#include <xmmintrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define NJ_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
// Original names unknown: DXUT-style enumeration records, verified by
// 140179460 and Get_Element_Address_By_Mode (count at +14).
struct EnumArray { std::uint8_t Pad[0x14]; std::uint32_t Count; };
NJ_FIELD(EnumArray, Count, 0x14);
struct Adapter { std::uint32_t Ordinal; std::uint8_t Pad[0x454]; EnumArray* Modes; EnumArray* Devices; };
NJ_FIELD(Adapter, Ordinal, 0); NJ_FIELD(Adapter, Modes, 0x458); NJ_FIELD(Adapter, Devices, 0x460);
struct Device { std::uint32_t AdapterOrdinal; std::uint32_t Type; std::uint8_t Pad[0x130]; EnumArray* Combos; };
NJ_FIELD(Device, Type, 4); NJ_FIELD(Device, Combos, 0x138);
struct Combo { std::uint32_t AdapterOrdinal, DeviceType, AdapterFormat, BackBufferFormat; std::uint8_t Windowed; std::uint8_t Pad[7]; EnumArray* Depth; EnumArray* Samples; std::uint8_t Pad28[0x10]; EnumArray* Intervals; };
NJ_FIELD(Combo, DeviceType, 4); NJ_FIELD(Combo, AdapterFormat, 8); NJ_FIELD(Combo, BackBufferFormat, 0xc); NJ_FIELD(Combo, Windowed, 0x10); NJ_FIELD(Combo, Depth, 0x18); NJ_FIELD(Combo, Samples, 0x20); NJ_FIELD(Combo, Intervals, 0x38);
template<class T> T* Element(EnumArray* array, std::uint32_t index) { return static_cast<T*>(leaf::Get_Element_Address_By_Mode_Entry(array,index)); }

// 140227f20: sixteen 0x40-byte Miles sample channels at +28.
struct AudioChannel { void* Sample; std::uint8_t Active, Pad09, Category2, Pad0b; std::int32_t StartsLeft; std::uint8_t Pad10[8]; float Volume, FadeSeconds, Fade, Pan; std::uint8_t Pad28[8]; std::int32_t ID, Reserved34; void* Buffer; };
static_assert(sizeof(AudioChannel)==0x40);
NJ_FIELD(AudioChannel, Sample, 0); NJ_FIELD(AudioChannel, Active, 8); NJ_FIELD(AudioChannel, Category2, 0xa); NJ_FIELD(AudioChannel, StartsLeft, 0xc); NJ_FIELD(AudioChannel, Volume, 0x18); NJ_FIELD(AudioChannel, FadeSeconds, 0x1c); NJ_FIELD(AudioChannel, Fade, 0x20); NJ_FIELD(AudioChannel, Pan, 0x24); NJ_FIELD(AudioChannel, ID, 0x30); 
struct AudioOwner { void* Mixer; std::uint8_t Pad08[4]; std::int32_t Paused; std::uint32_t LastTime; std::uint8_t Pad14[0x14]; AudioChannel Channels[16]; };
NJ_FIELD(AudioOwner, Mixer, 0); NJ_FIELD(AudioOwner, Paused, 0xc); NJ_FIELD(AudioOwner, LastTime, 0x10); NJ_FIELD(AudioOwner, Channels, 0x28);

// Tree node headers are MSVC _Tree links; all fields follow the disassembly.
struct ModifierRecord { float Value; std::uint32_t Expiry; std::uint8_t Pad08[8]; std::uint8_t Key[0x20]; };
static_assert(sizeof(ModifierRecord)==0x30); NJ_FIELD(ModifierRecord, Value, 0); NJ_FIELD(ModifierRecord, Expiry, 4); NJ_FIELD(ModifierRecord, Key, 0x10);
struct ModifierNode { ModifierNode *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; std::uint64_t Key; game_stl::Vector<ModifierRecord> Records; };
NJ_FIELD(ModifierNode, Left, 0); NJ_FIELD(ModifierNode, Parent, 8); NJ_FIELD(ModifierNode, Right, 0x10); NJ_FIELD(ModifierNode, Nil, 0x19); NJ_FIELD(ModifierNode, Records, 0x28);
template<class N> N* Next(N* n) {
    if(!n->Right->Nil) { n=n->Right; while(!n->Left->Nil) n=n->Left; return n; }
    N* parent=n->Parent;
    while(!parent->Nil && n==parent->Right) { n=parent; parent=parent->Parent; }
    return parent;
}
struct ModifierSet { ModifierNode* Head; std::uint64_t Size; float Minimum,Maximum; std::uint8_t HasMinimum,HasMaximum; };
NJ_FIELD(ModifierSet, Head, 0); NJ_FIELD(ModifierSet, Minimum, 0x10); NJ_FIELD(ModifierSet, Maximum, 0x14); NJ_FIELD(ModifierSet, HasMinimum, 0x18); NJ_FIELD(ModifierSet, HasMaximum, 0x19);
struct NamedModifierNode { NamedModifierNode *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; std::uint32_t Hash; std::uint8_t Pad24[4]; ModifierSet Set; };
NJ_FIELD(NamedModifierNode, Left, 0); NJ_FIELD(NamedModifierNode, Parent, 8); NJ_FIELD(NamedModifierNode, Right, 0x10); NJ_FIELD(NamedModifierNode, Nil, 0x19); NJ_FIELD(NamedModifierNode, Hash, 0x20); NJ_FIELD(NamedModifierNode, Set, 0x28);
struct ModifierOwner { std::uint8_t Pad[0x2e0]; NamedModifierNode* Head; };
NJ_FIELD(ModifierOwner, Head, 0x2e0);
struct Interpolator { float Value; std::uint32_t CurrentKey; float Target; std::uint32_t TargetKey; ModifierNode* Head; std::uint64_t Size; float Minimum,Maximum; std::uint8_t HasMinimum,HasMaximum; };
NJ_FIELD(Interpolator, Value, 0); NJ_FIELD(Interpolator, CurrentKey, 4); NJ_FIELD(Interpolator, Target, 8); NJ_FIELD(Interpolator, TargetKey, 0xc); NJ_FIELD(Interpolator, Head, 0x10); NJ_FIELD(Interpolator, Size, 0x18); NJ_FIELD(Interpolator, Minimum, 0x20); NJ_FIELD(Interpolator, Maximum, 0x24); NJ_FIELD(Interpolator, HasMinimum, 0x28); NJ_FIELD(Interpolator, HasMaximum, 0x29);
float Clamp_Modifier(float value,float minimum,float maximum,std::uint8_t hasMinimum,std::uint8_t hasMaximum) {
    if(hasMinimum==1 && minimum>value) value=minimum;
    // comiss maximum,value; ja skips; unordered reaches the != test.
    if(hasMaximum==1 && !(maximum>value) && value!=maximum) value=maximum;
    return value;
}
} // namespace

namespace leaf {
void Add_Story_Text_Rows_NJ(std::int32_t count) {
    if(count<=0) return;
    game_stl::String space{}; space.Buffer[0]=' '; space.Size=1; space.Capacity=15;
    game_stl::WString wide;
    Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&space));
    game_stl::Tidy(&space);
    auto makeName=[] { game_stl::String name{}; std::memcpy(name.Buffer,reimpl::at<void>(0x140818168),14); name.Size=14; name.Capacity=15; return name; };
    for(std::int32_t i=0;i<count;++i) {
        auto name=makeName();
        auto* counter=reimpl::at<std::uint32_t>(0x140a62308); const auto id=*counter; ++*counter;
        Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a121f0),reinterpret_cast<const std::string*>(&name),&wide,id,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tutorial_Text),engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tutorial_Text),0,0,1,0);
        game_stl::Tidy(&name);
    }
    auto name=makeName();
    statics::Dialog_Control_Action<0x1401d1690>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),*reimpl::at<std::int32_t>(0x140a121f0),reinterpret_cast<const std::string*>(&name));
    game_stl::Tidy(&name); game_stl::Tidy(&wide);
}
REIMPL_REPLACE(0x140106bb0, leaf::Add_Story_Text_Rows_NJ);



void* Cursor_Trackball_Quaternion_NJ(void* output,void* window,float radius) {
    CURSORINFO cursor; cursor.cbSize=0x18; cursor.flags=0;
    POINT point{};
    if((*reimpl::at<BOOL(WINAPI*)(PCURSORINFO)>(reimpl::Import::USER32_GetCursorInfo))(&cursor)) point=cursor.ptScreenPos;
    RECT rect;
    (*reimpl::at<BOOL(WINAPI*)(HWND,LPRECT)>(reimpl::Import::USER32_GetClientRect))(static_cast<HWND>(window),&rect);
    (*reimpl::at<BOOL(WINAPI*)(HWND,LPPOINT)>(reimpl::Import::USER32_ScreenToClient))(static_cast<HWND>(window),&point);
    const float px=static_cast<float>(point.x),py=static_cast<float>(point.y);
    const float x=(px+px)/static_cast<float>(rect.right-rect.left)-1.0f;
    const float y=(py+py)/static_cast<float>(rect.bottom-rect.top)-1.0f;
    auto* result=static_cast<float*>(output);
    // ucomiss/jne treats unordered operands as equal on this early path.
    if((x==0.0f || std::isnan(x)) && (y==0.0f || std::isnan(y))) { result[0]=0;result[1]=0;result[2]=0;result[3]=1; return output; }
    const float sum=y*y+x*x; const float distance=std::sqrt(sum); const float square=radius*radius;
    float z;
    if(static_cast<double>(distance)>=static_cast<double>(radius)*0.7071067811865476) z=(0.5f/distance)*square;
    else z=std::sqrt(square-sum);
    const float axis[3]={y*radius,-(x*radius),0};
    const float dz=radius-z;
    float angle=std::sqrt((-y)*(-y)+(-x)*(-x)+dz*dz)*(0.5f/radius);
    angle=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(angle),_mm_set_ss(1.0f)));
    angle=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(angle),_mm_set_ss(-1.0f)));
    angle=reimpl::original<float(*)(float)>(0x1407840f4)(angle); angle+=angle;
    float quaternion[4];
    reimpl::original<void*(*)(void*,const float*,float)>(0x1407a8833)(quaternion,axis,angle);
    std::memcpy(output,quaternion,sizeof quaternion); return output;
}
REIMPL_REPLACE(0x1401aa3f0, leaf::Cursor_Trackball_Quaternion_NJ);

const char* D3D_Format_Name_NJ(std::int32_t format,std::uint8_t includePrefix) {
    std::uintptr_t address;
    switch(format) {
        case 0: address=0x14081c0f0; break;
        case 20: address=0x14081c100; break;
        case 21: address=0x14081c110; break;
        case 22: address=0x14081c120; break;
        case 23: address=0x14081c130; break;
        case 24: address=0x14081c140; break;
        case 25: address=0x14081c150; break;
        case 26: address=0x14081c160; break;
        case 27: address=0x14081c170; break;
        case 28: address=0x14081c180; break;
        case 29: address=0x14081c190; break;
        case 30: address=0x14081c1a0; break;
        case 31: address=0x14081c1b0; break;
        case 32: address=0x14081c1c8; break;
        case 33: address=0x14081c1d8; break;
        case 34: address=0x14081c1e8; break;
        case 35: address=0x14081c1f8; break;
        case 36: address=0x14081c210; break;
        case 40: address=0x14081c228; break;
        case 41: address=0x14081c238; break;
        case 50: address=0x14081c248; break;
        case 51: address=0x14081c258; break;
        case 52: address=0x14081c268; break;
        case 60: address=0x14081c278; break;
        case 61: address=0x14081c288; break;
        case 62: address=0x14081c298; break;
        case 63: address=0x14081c2a8; break;
        case 64: address=0x14081c2b8; break;
        case 67: address=0x14081c2c8; break;
        case 70: address=0x14081c350; break;
        case 71: address=0x14081c368; break;
        case 73: address=0x14081c378; break;
        case 75: address=0x14081c388; break;
        case 77: address=0x14081c398; break;
        case 79: address=0x14081c3a8; break;
        case 80: address=0x14081c3b8; break;
        case 81: address=0x14081c3c8; break;
        case 100: address=0x14081c3d8; break;
        case 101: address=0x14081c3f0; break;
        case 102: address=0x14081c400; break;
        case 110: address=0x14081c410; break;
        case 111: address=0x14081c440; break;
        case 112: address=0x14081c450; break;
        case 113: address=0x14081c460; break;
        case 114: address=0x14081c478; break;
        case 115: address=0x14081c488; break;
        case 116: address=0x14081c498; break;
        case 117: address=0x14081c4b0; break;
        case 0x3154454d: address=0x14081c428; break;
        case 0x31545844: address=0x14081c300; break;
        case 0x32545844: address=0x14081c310; break;
        case 0x33545844: address=0x14081c320; break;
        case 0x32595559: address=0x14081c2f0; break;
        case 0x34545844: address=0x14081c330; break;
        case 0x35545844: address=0x14081c340; break;
        case 0x59565955: address=0x14081c2e0; break;
        default: address=0x14081c4c0; break;
    }
    const char* name=reimpl::at<const char>(address);
    if(!includePrefix && reimpl::original<const char*(*)(const char*,const char*)>(0x140783ff0)(name,reimpl::at<const char>(0x14081c4d0))) {
        const auto length=(*reimpl::at<int(WINAPI*)(LPCSTR)>(reimpl::Import::KERNEL32_lstrlenA))(reimpl::at<const char>(0x14081c4d0));
        return name+length;
    }
    return name;
}
REIMPL_REPLACE(0x1401aaa40, leaf::D3D_Format_Name_NJ);



} // namespace leaf

namespace {
// TeletypeTextClass: 140278010 constructs its +120 DrawPrimitiveClass;
// 14025b070 constructs its optional +c0 TextureRectClass.
struct Teletype { std::uint8_t Pad0[0x1c]; float X,Y; std::uint8_t Pad24[0x40]; std::int32_t Height; void* Font; std::uint8_t Pad70[0x50]; void* Background; std::uint8_t Padc8[0x38]; game_stl::WString Text; std::uint8_t Primitive[0x40]; };
NJ_FIELD(Teletype,X,0x1c); NJ_FIELD(Teletype,Y,0x20); NJ_FIELD(Teletype,Height,0x64); NJ_FIELD(Teletype,Font,0x68); NJ_FIELD(Teletype,Background,0xc0); NJ_FIELD(Teletype,Text,0x100); NJ_FIELD(Teletype,Primitive,0x120);
float Pixel_Floor(float value) {
    const auto integer=_mm_cvtt_ss2si(_mm_set_ss(value));
    if(integer!=INT32_MIN && static_cast<float>(integer)!=value) return static_cast<float>(integer-(std::signbit(value)?1:0));
    return value;
}
// TextComponentClass, vtable 140863e70, fields used by slot13.
struct TextFont { std::uint8_t Pad[0x10]; std::int32_t Width; };
NJ_FIELD(TextFont,Width,0x10);
struct TextHost { std::uint8_t Pad[0xc8]; void* Hierarchy; };
NJ_FIELD(TextHost,Hierarchy,0xc8);
struct DrawRecord { void* First; TextFont* Font; float X,Y,Z; std::uint8_t Pad1c[0x28]; std::uint32_t ShadowFlag; std::uint32_t Epoch; std::uint8_t Flag4c; std::uint8_t Pad4d[3]; };
static_assert(sizeof(DrawRecord)==0x50); NJ_FIELD(DrawRecord,Font,8); NJ_FIELD(DrawRecord,X,0x10); NJ_FIELD(DrawRecord,Y,0x14); NJ_FIELD(DrawRecord,Z,0x18); NJ_FIELD(DrawRecord,ShadowFlag,0x44); NJ_FIELD(DrawRecord,Epoch,0x48); NJ_FIELD(DrawRecord,Flag4c,0x4c);
struct TextComponent { std::uint8_t Pad0[0x88]; TextHost* Host; std::uint8_t Pad90[0x10]; std::int32_t Index; std::uint8_t Pada4[8]; float Shadow; std::uint8_t Padb0[0xc]; std::int32_t Layer; std::uint8_t Flags; std::uint8_t Padc1[7]; DrawRecord Draw; DrawRecord ShadowDraw; std::uint8_t Pad168[8]; std::int32_t ShadowLayer; float OffsetX,OffsetY; std::uint8_t Pad17c; std::uint8_t CenterLeft,CenterRight; };
NJ_FIELD(TextComponent,Host,0x88); NJ_FIELD(TextComponent,Index,0xa0); NJ_FIELD(TextComponent,Shadow,0xac); NJ_FIELD(TextComponent,Layer,0xbc); NJ_FIELD(TextComponent,Flags,0xc0); NJ_FIELD(TextComponent,Draw,0xc8); NJ_FIELD(TextComponent,ShadowDraw,0x118); NJ_FIELD(TextComponent,ShadowLayer,0x170); NJ_FIELD(TextComponent,OffsetX,0x174); NJ_FIELD(TextComponent,OffsetY,0x178); NJ_FIELD(TextComponent,CenterLeft,0x17d); NJ_FIELD(TextComponent,CenterRight,0x17e);
struct Matrix { float Values[12]; };
static_assert(sizeof(Matrix)==0x30);
// Append_Indexed_Pointer_CV is declared void in its existing header, but its
// original paths leave mixed residual RAX; rule 5 retains that raw result.
std::uintptr_t Queue_Draw(DrawRecord* draw,std::int32_t layer) { return reimpl::original<std::uintptr_t(*)(void*,void*,std::int32_t)>(0x14030adb0)(engine::ui::Command_Bar_At<void,0x140b27f60>(),draw,layer); }
}
namespace leaf {
std::uintptr_t TeletypeTextClass_Get_Bounds_NJ(void* self,float* left,float* right,float* top,float* bottom) {return engine::graphics::Teletype_Text_Edges(self,left,right,top,bottom);}
REIMPL_REPLACE(0x140278550, leaf::TeletypeTextClass_Get_Bounds_NJ);

std::uintptr_t TextComponentClass_Queue_Draw_NJ(void* self) {
    auto* component=static_cast<TextComponent*>(self);
    const auto flags=component->Flags;
    if(flags&2) return 0;
    auto* host=component->Host;
    if(host && leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(host))) return 0;
    if((flags&4) || !component->Draw.Font || component->Index==-1) return 0;
    auto index=component->Index;
    // TextComponentClass slot42 (140350c70), TextButtonComponentClass
    // override 140350c10: both (self), forwarding to slot41 with own args.
    if(*engine::ui::Command_Bar_At<std::uint32_t,0x140b2a8cc>()!=component->Draw.Epoch) {
        Slot<std::uintptr_t(*)(void*)>(self,42)(self);
        index=component->Index; host=component->Host;
    }
    void* model=game::Get_Hierarchy_Model(host->Hierarchy);
    Matrix matrix;
    alHModel_Copy_Matrix_NF(model,index,&matrix);
    component->Draw.Y=matrix.Values[7]; component->Draw.Z=matrix.Values[11];
    const float x=component->OffsetX+matrix.Values[3];
    component->Draw.X=x; component->Draw.Y=component->OffsetY+component->Draw.Y;
    if(component->CenterLeft) component->Draw.X=static_cast<float>(component->Draw.Font->Width/2)+x;
    else if(component->CenterRight) component->Draw.X=x-static_cast<float>(component->Draw.Font->Width/2);
    component->ShadowLayer=component->Layer;
    auto result=Queue_Draw(&component->Draw,component->Layer);
    if(component->Shadow!=0.0f) {
        // Copy exactly +00..+4c, not the three padding bytes at the end.
        std::memcpy(&component->ShadowDraw,&component->Draw,0x4d);
        // DrawRecord's +44 is the shadow flag in 14034f8f0.
        component->ShadowDraw.ShadowFlag=1;
        result=Queue_Draw(&component->ShadowDraw,component->ShadowLayer);
    }
    return result;
}
REIMPL_REPLACE(0x14034f8f0, leaf::TextComponentClass_Queue_Draw_NJ);

} // namespace leaf
namespace {
// GameObjectClass fields read by the movement/grid routines; primary root
// Get_Interface slot2 is declared in foundation/root_class.hpp.
struct MovementTime { std::uint8_t Pad[0x2ac]; std::uint32_t Frames; };
NJ_FIELD(MovementTime,Frames,0x2ac);
struct Unit { void* VTable; std::uint8_t Pad08[0x50]; std::int32_t OwnerID; std::uint8_t Pad5c[0x4c]; MovementTime* Movement; std::uint8_t Padb0[0x294]; std::uint8_t VisibilityIndex; };
NJ_FIELD(Unit,VTable,0); NJ_FIELD(Unit,OwnerID,0x58); NJ_FIELD(Unit,Movement,0xa8); NJ_FIELD(Unit,VisibilityIndex,0x344);
struct PathRecord { std::uint8_t Pad[0x60]; std::uint8_t Moving; std::uint8_t Tail[7]; };
static_assert(sizeof(PathRecord)==0x68); NJ_FIELD(PathRecord,Moving,0x60);
struct PathOwner { game_stl::Vector<Unit*> Objects; std::uint8_t Pad18[0xd0]; game_stl::Vector<PathRecord> Path; };
NJ_FIELD(PathOwner,Objects,0); NJ_FIELD(PathOwner,Path,0xe8);

// 14047f690 nested string -> vector<object -> vector<tagged allocation>>.
struct Allocation { std::uint32_t Unknown,Kind; void* Buffer; };
static_assert(sizeof(Allocation)==0x10); NJ_FIELD(Allocation,Kind,4); NJ_FIELD(Allocation,Buffer,8);
struct AllocationList { void* Unknown; game_stl::Vector<Allocation*> Items; };
NJ_FIELD(AllocationList,Items,8); static_assert(sizeof(AllocationList)==0x20);
struct NamedAllocations { game_stl::String Name; game_stl::Vector<AllocationList*> Lists; };
NJ_FIELD(NamedAllocations,Name,0); NJ_FIELD(NamedAllocations,Lists,0x20); static_assert(sizeof(NamedAllocations)==0x38);
struct AllocationNode { AllocationNode *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; std::uint64_t Key; NamedAllocations* Value; };
NJ_FIELD(AllocationNode,Left,0); NJ_FIELD(AllocationNode,Parent,8); NJ_FIELD(AllocationNode,Right,0x10); NJ_FIELD(AllocationNode,Nil,0x19); NJ_FIELD(AllocationNode,Value,0x28);

// Grid list sentinels are embedded at +8; iteration follows +8 links and
// reads the payload at +18 (140656856 / 140656903).
struct GridEntry { std::uint8_t Pad0[0x10]; Unit* Object; std::uint8_t Pad18[0x20]; std::int32_t Cell; std::uint8_t Pad3c[0x64]; std::int32_t* PlayerCells; };
NJ_FIELD(GridEntry,Object,0x10); NJ_FIELD(GridEntry,Cell,0x38); NJ_FIELD(GridEntry,PlayerCells,0xa0);
struct GridLink { void* Unused; GridLink* Next; std::uint8_t Pad10[8]; GridEntry* Entry; };
NJ_FIELD(GridLink,Next,8); NJ_FIELD(GridLink,Entry,0x18);
struct GridBucket { std::uint8_t Pad0[8]; GridLink Sentinel; };
NJ_FIELD(GridBucket,Sentinel,8);
struct PlayerGrid { GridBucket** Cells; std::uint8_t Pad[0x10]; };
static_assert(sizeof(PlayerGrid)==0x18); NJ_FIELD(PlayerGrid,Cells,0);
struct Grid { std::uint8_t Pad0[0x10]; GridBucket** Cells; std::uint8_t Pad18[0x28]; PlayerGrid* Players; std::uint8_t Pad48[0x68]; std::uint32_t Width; };
NJ_FIELD(Grid,Cells,0x10); NJ_FIELD(Grid,Players,0x40); NJ_FIELD(Grid,Width,0xb0);
struct Player { std::uint8_t Pad0[0x48]; std::int32_t Index; };
NJ_FIELD(Player,Index,0x48);
struct TypeMask { std::uint8_t Pad0[0x1648]; std::uint64_t Categories; };
NJ_FIELD(TypeMask,Categories,0x1648);
struct PlayerState { std::uint8_t Pad0[0x108]; std::uint8_t Disabled; };
NJ_FIELD(PlayerState,Disabled,0x108);
struct OwnerState { std::uint8_t Pad0[0x68]; PlayerState* State; };
NJ_FIELD(OwnerState,State,0x68);
}
namespace leaf {
float Movement_Path_Distance_NJ(void* self,float speed) {
    auto* owner=static_cast<PathOwner*>(self);
    const auto count=owner->Path.Last-owner->Path.First;
    float desired=0;
    if(static_cast<std::int32_t>(count)!=0 && owner->Path.First[count-1].Moving) desired=*engine::config::Game_Constants_Field<float,0x1554>();
    const auto objectCount=owner->Objects.Last-owner->Objects.First;
    if(static_cast<std::int32_t>(objectCount)==0) return desired* *engine::config::Game_Constants_Field<float,0x155c>();
    if(!objectCount || !owner->Objects.First[0] || !owner->Objects.First[0]->Movement) return 0;
    auto* object=owner->Objects.First[0];
    const float frames=static_cast<float>(object->Movement->Frames);
    // GameObjectClass slot2 (140395ac0), interface1 = locomotor behavior.
    void* locomotor=static_cast<IRootClass*>(static_cast<void*>(object))->Get_Interface(1);
    if(!locomotor) return 0;
    // LocomotorCommonClass slots91/92: 14042c400/14042c4c0;
    // Fleet 14035deb0, LandTeamContainer 1405ab540, SimpleSpace
    // 140624fe0/140625040 all agree: (self) -> float in xmm0.
    const float accel=Slot<float(*)(void*)>(locomotor,91)(locomotor);
    const float decel=Slot<float(*)(void*)>(locomotor,92)(locomotor);
    float result;
    if(desired>speed) {
        const float delta=desired-speed;
        if(frames>delta/accel) result=(desired*desired-speed*speed)/((delta/frames)*2.0f);
        else { const float end=accel*frames+speed; result=(end*end-speed*speed)/(accel*2.0f); }
    } else if(speed>desired) {
        const float delta=speed-desired;
        if(frames>delta/decel) result=(speed*speed-desired*desired)/((delta/frames)*2.0f);
        else { const float end=speed-decel*frames; result=(speed*speed-end*end)/(decel*2.0f); }
    } else result=frames*desired;
    if(*engine::config::Game_Constants_Field<float,0x1554>()* (0x1.99999ap-4f)>result) result=0;
    return result;
}
REIMPL_REPLACE(0x140413100, leaf::Movement_Path_Distance_NJ);

void Clear_Named_Allocations_NJ() {
    engine::story::Clear_Dialog_Cache();
    engine::story::Clear_Dialog_Records();
}
REIMPL_REPLACE(0x14047f690, leaf::Clear_Named_Allocations_NJ);

void Advance_Modified_Interpolator_NJ(void* self,std::int32_t ticks) {
    auto* value=static_cast<Interpolator*>(self);
    const auto now=static_cast<std::uint32_t>(Get_Registry_Value10());
    for(auto* node=value->Head->Left;node!=value->Head;node=Next(node)) {
        auto* record=node->Records.First;
        while(record!=node->Records.Last) {
            if(record->Expiry<now) {
                for(auto* source=record+1;source!=node->Records.Last;++source) *(source-1)=*source;
                Clear_Object_Key_Record(&(node->Records.Last-1)->Key);
                --node->Records.Last;
            } else ++record;
        }
    }
    float factor=1.0f;
    bool any=false;
    if(value->Size) for(auto* n=value->Head->Left;n!=value->Head;n=Next(n)) if(n->Records.First!=n->Records.Last) {any=true;break;}
    if(any) {
        bool first=true;float product=0;
        for(auto* node=value->Head->Left;node!=value->Head;node=Next(node)) {
            if(node->Records.First==node->Records.Last) continue;
            float minimum=node->Records.First->Value;
            for(auto* record=node->Records.First;record!=node->Records.Last;++record) {
                // LessThan<float> slot0 1404ad980: (self, a*, b*) -> bool.
                if(Compare_Float_Descending_SA(nullptr,&record->Value,&minimum)) minimum=record->Value;
            }
            if(first) {factor=minimum;product=minimum;first=false;}
            else {
                // Multiply<float> slot0 1404ad990 -> float.
                factor=Multiply_Pointed_Floats_RW(nullptr,&product,&minimum);product=factor;
            }
        }
        factor=Clamp_Modifier(factor,value->Minimum,value->Maximum,value->HasMinimum,value->HasMaximum);
    }
    factor=factor* *engine::config::Game_Constants_Field<float,0x124>();
    const float denominator=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*factor;
    const float delta=static_cast<float>(ticks)/denominator;
    if(value->CurrentKey==value->TargetKey) {
        if(value->Target>value->Value) {value->Value+=delta;if(value->Value>value->Target)value->Value=value->Target;}
        else if(value->Value>value->Target) {value->Value-=delta;if(value->Target>value->Value)value->Value=value->Target;}
    } else {
        value->Value-=delta;
        // comiss zero,value; jb continues, including unordered.
        if(!std::isnan(value->Value) && value->Value<=0) {value->Value=0;value->CurrentKey=value->TargetKey;}
    }
}
REIMPL_REPLACE(0x1404adab0, leaf::Advance_Modified_Interpolator_NJ);

float Named_Modifier_Sum_NJ(void* self,const void* nameObject) {
    const auto* name=static_cast<const game_stl::String*>(nameObject);
    if(!name->Size)return 0;
    game_stl::String lower;
    Copy_String_Construct(&lower,name);
    char* bytes=lower.Capacity>=16?lower.Pointer:lower.Buffer;
    for(std::uint64_t i=0;i<lower.Size;++i) bytes[i]=static_cast<char>(foundation::Lowercase_Character(static_cast<signed char>(bytes[i])));
    const auto hash=crc32_bytes_Entry(lower.c_str(),static_cast<std::uint32_t>(lower.Size),0);
    auto* head=static_cast<ModifierOwner*>(self)->Head;auto* found=head;auto* node=head->Parent;
    while(!node->Nil) {if(node->Hash<hash)node=node->Right;else {found=node;node=node->Left;}}
    const bool matches=!found->Nil && hash>=found->Hash && found!=head;
    game_stl::Tidy(&lower);
    if(!matches)return 0;
    float sum=0;bool first=true;
    void* greaterTable=engine::modifiers::Float_Greater_Table();void* plusTable=engine::modifiers::Float_Plus_Table();
    auto* set=&found->Set;
    for(auto* n=set->Head->Left;n!=set->Head;n=Next(n)) {
        if(n->Records.First==n->Records.Last)continue;
        float maximum=n->Records.First->Value;
        for(auto* record=n->Records.First;record!=n->Records.Last;++record) {
            // GreaterThan<float> slot0 14033fa70, (self,a*,b*) -> bool;
            // its unordered comparison also returns true.
            if(Slot<bool(*)(void*,const float*,const float*)>(&greaterTable,0)(&greaterTable,&record->Value,&maximum)==1)maximum=record->Value;
        }
        if(first){sum=maximum;first=false;}
        else sum=Slot<float(*)(void*,const float*,const float*)>(&plusTable,0)(&plusTable,&sum,&maximum); // Plus<float> slot0 14027f1f0.
    }
    return Clamp_Modifier(sum,set->Minimum,set->Maximum,set->HasMinimum,set->HasMaximum);
}
REIMPL_REPLACE(0x140527260, leaf::Named_Modifier_Sum_NJ);

float Sum_Cell_Type_Values_NJ(void* self,std::uint32_t x,std::uint32_t y,std::uint64_t categories,void* playerObject,std::uint8_t clear) {
    auto* grid=static_cast<Grid*>(self);auto* player=static_cast<Player*>(playerObject);
    const auto cell=static_cast<std::int32_t>(y*grid->Width+x);
    float total=0;
    auto accumulate=[&](Unit* unit) {
        auto* type=static_cast<TypeMask*>(Query_Slot2_Then_Forward(unit));
        if(!(type->Categories&categories))return;
        auto* owner=static_cast<OwnerState*>(collision::Find_Owner_By_Index(collision::Owner_Manager(),unit->OwnerID));
        if(!owner || (owner->State && owner->State->Disabled))return;
        if(static_cast<std::uint8_t>(Flag_Table_Is_Clear_For_Entry(owner,player))!=clear)return;
        total=total+Get_Type_Scaled_Value_MC(Query_Slot2_Then_Forward(unit));
    };
    auto visible=[&](Unit* unit) {
        // GameObjectClass root slot2 (140395ac0), interface18 = visibility behavior.
        void* behavior=static_cast<IRootClass*>(static_cast<void*>(unit))->Get_Interface(0x12);
        return static_cast<std::uint8_t>(engine::behaviors::Byte_Table_Lookup_Or_One(behavior,player))!=0;
    };
    auto* bucket=grid->Cells[cell];
    for(auto* link=bucket->Sentinel.Next;link!=&bucket->Sentinel;link=link->Next) {
        auto* entry=link->Entry;
        if(entry->Cell!=cell)continue;
        auto* unit=entry->Object;
        if(unit->VisibilityIndex!=0xff && visible(unit))continue;
        accumulate(unit);
    }
    const auto index=player->Index;
    bucket=grid->Players[index].Cells[cell];
    for(auto* link=bucket->Sentinel.Next;link!=&bucket->Sentinel;link=link->Next) {
        auto* entry=link->Entry;
        if(entry->PlayerCells[index]!=cell)continue;
        auto* unit=entry->Object;
        if(unit->VisibilityIndex==0xff || !visible(unit))continue;
        accumulate(unit);
    }
    return total;
}
REIMPL_REPLACE(0x140656800, leaf::Sum_Cell_Type_Values_NJ);
} // namespace leaf
