#include <cmath>
#include "game/render/player_palette.hpp"
#include "game/render/cubic_spline.hpp"
#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ao/leaf_api_ao.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <xmmintrin.h>
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
namespace {
struct ColorSource {std::uint8_t Gap0[0x20];float First[4],Second[4];};
struct ColorEntry {std::uint8_t Gap0[0x98];ColorSource* Colors;};
struct ColorNode {std::uint8_t Gap0[0x18];ColorEntry* Entry;};
struct ColorOwner {std::uint8_t Gap0[0xa8];void* Begin;void* End;std::uint8_t GapB8[0x1a8-0xb8];std::uint8_t Map[8];ColorNode* Head;};
static_assert(offsetof(ColorOwner,Map)==0x1a8 && offsetof(ColorOwner,Head)==0x1b0);
float* LookupColor(ColorOwner* owner,float* result,std::uint32_t id,bool second) {
    const auto bytes=reinterpret_cast<std::uintptr_t>(owner->End)-reinterpret_cast<std::uintptr_t>(owner->Begin);
    if(bytes&~std::uintptr_t{7}) {
        ColorNode* node;static_cast<void*>(leaf::Find_Node_By_Dword_Key_JK(owner->Map,reinterpret_cast<void**>(&node),&id));
        if(node!=owner->Head && node->Entry) return leaf::Copy_Float4(result,second?node->Entry->Colors->Second:node->Entry->Colors->First);
    }
    float temporary[4];leaf::Copy_Float4(temporary,engine::graphics::Palette_Color(1));leaf::Copy_Float4(result,temporary);return result;
}
struct DialogEntry {std::int32_t ID;std::uint8_t Gap4[0xe0-4];std::uint8_t Removed;};
struct DialogNode {DialogNode* Next;DialogNode* Previous;DialogEntry* Entry;};
struct DialogOwner {std::uint8_t Gap0[0x90];DialogNode* Head;std::uint64_t Count;};
static_assert(offsetof(DialogOwner,Count)==0x98 && offsetof(DialogEntry,Removed)==0xe0);
struct Projection {std::uint8_t Gap0[0x30];std::uint32_t Near,Far;std::uint8_t Gap38[0xc];std::int32_t Orthographic;float FieldOfView,Aspect;float Left,Right,Bottom,Top;};
struct ProjectionOwner {std::uint8_t Gap0[0x40];Projection* Settings;};
static_assert(offsetof(Projection,Orthographic)==0x44 && offsetof(Projection,Left)==0x50);
struct Cubic {float Constant,Linear,Quadratic,CubicTerm;};
struct Curve {std::uint8_t Gap0[0x28];Cubic* X;void* EndX;void* CapacityX;Cubic* Y;void* EndY;void* CapacityY;Cubic* Z;};
static_assert(offsetof(Curve,Y)==0x40 && offsetof(Curve,Z)==0x58);
__declspec(noinline) float Mul(float a,float b) {return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float Add(float a,float b) {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
float Derivative(const Cubic& c,float t) {return Add(Mul(Add(Mul(Mul(c.CubicTerm,3.0f),t),Mul(c.Quadratic,2.0f)),t),c.Linear);}
}
namespace leaf {
float* Lookup_Second_Color_CU(void* self,float* result,std::uint32_t id) {return LookupColor(static_cast<ColorOwner*>(self),result,id,true);}
REIMPL_REPLACE(0x1401ce800,Lookup_Second_Color_CU);
float* Lookup_First_Color_CU(void* self,float* result,std::uint32_t id) {return LookupColor(static_cast<ColorOwner*>(self),result,id,false);}
REIMPL_REPLACE(0x1401ceb80,Lookup_First_Color_CU);
void Dispatch_Named_Dialog_Entry_CU(void* self,std::int32_t id,const std::string* name,void* value,std::uint32_t a5,void* a6,void* a7,std::uint32_t a8,std::uint8_t a9,std::uint8_t a10,std::uintptr_t a11) {
    auto* owner=static_cast<DialogOwner*>(self);if(!owner->Count) return;
    auto* head=owner->Head;auto* node=head->Next;
    while(node!=head) {
        auto* entry=node->Entry;
        if(!entry->Removed && entry->ID==id) {
            if(entry) if(auto* target=Find_Entry_By_Name(entry,name)) Forward_Nine_To_1401cb500(reinterpret_cast<std::uintptr_t>(target),value,a5,a6,a7,a8,a9,a10,a11);
            return;
        }
        node=node->Next;
    }
}
REIMPL_REPLACE(0x1401c3d10,Dispatch_Named_Dialog_Entry_CU);
void Query_Projection_Extents_CU(void* self,float* left,float* right,float* top,float* bottom,std::uint32_t* nearValue,std::uint32_t* farValue) {
    auto* settings=static_cast<ProjectionOwner*>(self)->Settings;
    if(nearValue) *nearValue=settings->Near;
    if(farValue) *farValue=settings->Far;
    if(settings->Orthographic==0) {
        const float width=std::tan(settings->FieldOfView);const float height=width/settings->Aspect;
        if(left) *left=Mul(width,-0.5f);
        if(right) *right=Mul(width,0.5f);
        if(top) *top=Mul(height,0.5f);
        if(bottom) *bottom=Mul(height,-0.5f);
    } else {
        if(left) *left=settings->Left;
        if(right) *right=settings->Right;
        if(bottom) *bottom=settings->Bottom;
        if(top) *top=settings->Top;
    }
}
REIMPL_REPLACE(0x140261900,Query_Projection_Extents_CU);
// X/Y/Z derivatives share the signed global segment index and float arithmetic.
float Cubic_Curve_Speed_CU(void* self,float time) {return engine::graphics::Cubic_Spline_Speed(*static_cast<engine::graphics::Cubic_Spline*>(self),engine::graphics::Current_Cubic_Spline_Segment(),time);}
REIMPL_REPLACE(0x1402310d0,Cubic_Curve_Speed_CU);
}

namespace engine::ui {
void Add_Named_Listbox_Text_Row(void* manager,std::uint32_t id,const void* name,void* text,std::uint32_t row,void* foreground,void* background,std::uint32_t data,std::uint8_t select,std::uint8_t update,std::uintptr_t image) {
    leaf::Dispatch_Named_Dialog_Entry_CU(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),text,row,foreground,background,data,select,update,image);
}
}
