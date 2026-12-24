#include "game/text/mutable_text.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/graphics_profiles.hpp"
#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
#include "game/net/bit_stream.hpp"
#include "game/statics/static_templates.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
namespace leaf {
namespace {
std::int32_t Add(std::int32_t a,std::int32_t b) { return std::bit_cast<std::int32_t>(std::uint32_t(a)+std::uint32_t(b)); }
std::int32_t Sub(std::int32_t a,std::int32_t b) { return std::bit_cast<std::int32_t>(std::uint32_t(a)-std::uint32_t(b)); }
struct RefObject { void (**Vtable)(); };
void Invoke(RefObject* object,std::size_t slot) { reinterpret_cast<void(*)(void*)>(object->Vtable[slot])(object); }
struct ReferenceRecord { RefObject* Object; std::uint32_t Values[6]; std::uint8_t Flag,Padding[3]; std::uint32_t Tail[3]; };
static_assert(offsetof(ReferenceRecord,Flag)==0x20 && offsetof(ReferenceRecord,Tail)==0x24 && sizeof(ReferenceRecord)==0x30);
struct HardwareOptions { std::int32_t Quality,Adapter; std::uint8_t Gap[0x24-8]; std::int32_t Width,Height,HighResolution; };
static_assert(offsetof(HardwareOptions,Width)==0x24);
struct BitWriter { std::uint8_t Gap0[0x10]; std::int32_t Position; std::uint8_t Gap14[0x48-0x14]; std::int32_t Limit; };
static_assert(offsetof(BitWriter,Position)==0x10 && offsetof(BitWriter,Limit)==0x48);
struct XmlCursor { std::uint8_t Gap0[0x10]; std::string Filename; std::uint8_t Gap30[8]; const std::uint8_t* Cursor; const std::uint8_t* End; std::int32_t Line,Column; };
static_assert(offsetof(XmlCursor,Cursor)==0x38 && offsetof(XmlCursor,Line)==0x48);
struct UnlockEntry { void* Resource; std::uint8_t Active,External; std::uint8_t GapA[0x3c-0xa]; std::uint8_t Dirty; std::uint8_t Tail[0x50-0x3d]; };
static_assert(sizeof(UnlockEntry)==0x50 && offsetof(UnlockEntry,Dirty)==0x3c);
struct UnlockOwner { std::uint8_t Gap0[0xc]; std::int32_t Depth; std::uint8_t Gap10[4]; std::int32_t Count; std::uint8_t Gap18[8]; UnlockEntry Entries[1]; };
static_assert(offsetof(UnlockOwner,Entries)==0x20);
struct ListView { std::uint8_t Gap0[0x98]; std::int32_t First,Visible; std::uint8_t GapA0[8]; std::int32_t** Items; std::uint8_t GapB0[0x10]; std::uint8_t ScrollEnabled,Selected; std::uint8_t GapC2[2]; std::int32_t SelectedIndex; std::uint8_t Enabled; std::uint8_t GapC9[15]; RefObject* Scrollbar; std::uint8_t Updating; std::uint8_t GapE1[0x198-0xe1]; std::int32_t Count; };
static_assert(offsetof(ListView,First)==0x98 && offsetof(ListView,Items)==0xa8 && offsetof(ListView,Scrollbar)==0xd8 && offsetof(ListView,Count)==0x198);
struct HookText { std::uint8_t Gap0[0x18]; std::uint8_t Gate; std::uint8_t Gap19[7]; void* Context; };
static_assert(offsetof(HookText,Context)==0x20);
}
// Native unordered comparisons accept NaNs. Normalize sequentially into (-180,180].
bool Euler_Angles_Within_CU(const float* first,const float* second,float tolerance) {
    float values[3]={first[0]-second[0],first[1]-second[1],first[2]-second[2]};
    if(tolerance>=90.0f) tolerance=0.01f;
    for(float angle:values) {
        while(angle>180.0f) angle-=360.0f;
        while(angle<=-180.0f) angle+=360.0f;
        float magnitude=std::bit_cast<float>(std::bit_cast<std::uint32_t>(angle)&0x7fffffffU);
        if(magnitude>tolerance) return false;
    }
    return true;
}
REIMPL_REPLACE(0x14020ae40,Euler_Angles_Within_CU);
// Three 80-byte records have only the first 74 bytes initialized; retain padding.
void* Initialize_Three_Empty_Records_CU(void* self) {return engine::graphics::Initialize_Cull_Node_Bank(self);}
void* Assign_Referenced_Record_CU(void* self,const void* source) {
    auto* out=static_cast<ReferenceRecord*>(self); const auto* in=static_cast<const ReferenceRecord*>(source);
    auto* object=in->Object;
    if(out->Object!=object) {
        if(out->Object) { Invoke(out->Object,1); object=in->Object; }
        out->Object=object; if(object) Invoke(object,0);
    }
    for(std::size_t i=0;i<6;++i) out->Values[i]=in->Values[i];
    out->Flag=in->Flag;
    for(std::size_t i=0;i<3;++i) out->Tail[i]=in->Tail[i];
    return self;
}
REIMPL_REPLACE(0x140263c40,Assign_Referenced_Record_CU);
bool Write_Length_Byte_String_CU(void* self,const char* text) {
    if(!text) return false;
    std::uint64_t length=0;while(text[length]) ++length;
    auto* writer=static_cast<BitWriter*>(self);
    const auto required=std::bit_cast<std::int32_t>(std::uint32_t(length)*8U+8U);
    if(required>Sub(writer->Limit,writer->Position)) return false;
    if(!static_cast<BitStreamClass*>(self)->Write_Bits(std::uint32_t(length)&255U,8)) return false;
    if(std::bit_cast<std::int32_t>(std::uint32_t(length))>0)
        for(std::uint32_t remaining=std::uint32_t(length);remaining;--remaining)
            static_cast<BitStreamClass*>(self)->Write_Bits(static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<signed char>(*text++))),8);
    return true;
}
REIMPL_REPLACE(0x140204c90,Write_Length_Byte_String_CU);
bool Skip_Xml_Whitespace_CU(void* self) {
    auto* state=static_cast<XmlCursor*>(self); auto* cursor=state->Cursor; auto* end=state->End;
    for(;;) {
        const auto ch=*cursor;
        if(ch>32 || ((0x100002600ULL>>ch)&1U)==0) break;
        end=state->End;
        if(reinterpret_cast<std::uintptr_t>(cursor)>=reinterpret_cast<std::uintptr_t>(end)) goto fail;
        if(ch==10) { state->Line=Add(state->Line,1);state->Column=0; }
        else state->Column=Add(state->Column,1);
        state->Cursor=++cursor;
    }
    if(reinterpret_cast<std::uintptr_t>(cursor)<reinterpret_cast<std::uintptr_t>(end)) return true;
fail:
    leaf::Debug_Printf_RZ("xml parse error: file %s, line %d, col %d - unexpected end of file.\n",state->Filename.c_str(),state->Line,state->Column);
    return false;
}
REIMPL_REPLACE(0x14023ae00,Skip_Xml_Whitespace_CU);

void Select_List_Item_By_ID_CU(void* self,std::int32_t id) {
    auto* view=static_cast<ListView*>(self);
    if(!view->Enabled || id==-1) return;
    const auto count=view->Count;auto** items=view->Items;
    for(std::int32_t i=0;i<count;i=Add(i,1)) {
        if(*items[i]!=id) continue;
        const auto visible=view->Visible;
        view->Selected=1;view->SelectedIndex=i;view->First=i;
        if(Add(visible,i)>=count) { auto first=Sub(count,visible);view->First=first>0?first:0; }
        leaf::Update_List_Row_Rendering_VD(self);leaf::Refresh_Listbox_Scrollbar_OU(self);return;
    }
}
REIMPL_REPLACE(0x1401d1370,Select_List_Item_By_ID_CU);
void Reset_List_Scroll_CU(void* self) {
    auto* view=static_cast<ListView*>(self);view->First=0;
    auto* bar=view->Scrollbar;
    if(bar && view->ScrollEnabled) {
        reinterpret_cast<void(*)(void*,std::uint8_t)>(bar->Vtable[10])(bar,1);
        bar=view->Scrollbar;Invoke(bar,view->Visible<view->Count?11:12);
        const auto first=view->First;const auto count=view->Count;float amount=0.0f;
        if(first!=0 && count!=0) {
            const auto maximum=Sub(count,view->Visible);
            if(first>=maximum) amount=1.0f;
            else { const float ratio=float(first)/float(maximum);if(ratio>0.0f) amount=ratio<1.0f?ratio:1.0f; }
        }
        view->Updating=1;leaf::GUIGadgetVScrollbarClass_Set_Position_MT(view->Scrollbar,amount);view->Updating=0;
    }
    leaf::Update_List_Row_Rendering_VD(self);
}
REIMPL_REPLACE(0x1401d1690,Reset_List_Scroll_CU);
void Find_Next_Text_Boundary_CU(void* self,std::int32_t position,std::int32_t* result) {
    engine::text::Next_Boundary(self,position,result);
}
}
