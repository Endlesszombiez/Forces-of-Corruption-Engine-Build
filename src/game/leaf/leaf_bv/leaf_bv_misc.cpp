#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "core/hook.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_api.hpp"
#include <windows.h>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <new>
#include <string>
#include <vector>
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
namespace leaf {
namespace {
// Partial layouts; original names unknown.
struct MembershipIndexBV { std::uint8_t Contents[0x48]; };
struct MembershipOwnerBV { std::uint8_t Prefix[0x6c2e8]; MembershipIndexBV Lists[1]; };
static_assert(sizeof(MembershipIndexBV)==0x48 && offsetof(MembershipOwnerBV,Lists)==0x6c2e8);
struct AnimationRecordBV {
    std::uint8_t Prefix[0x3c];float Time;std::uint32_t State;
    std::uint8_t Gap44[0x18];std::uint16_t FirstIndex,SecondIndex;std::uint8_t Tail[0x10];
};
static_assert(sizeof(AnimationRecordBV)==0x70);
static_assert(offsetof(AnimationRecordBV,Time)==0x3c && offsetof(AnimationRecordBV,FirstIndex)==0x5c);
struct AnimationStateBV {
    std::uint8_t Prefix[0xc8];AnimationRecordBV* Records;std::vector<std::uint16_t> Indices;
    std::uint8_t GapE8[0x10];std::uint32_t StateF8;
    std::uint8_t GapFC[0x10];std::uint32_t State10C;
    std::uint8_t Gap110[0x10];float Time120;std::uint32_t State124;
    std::uint8_t Gap128[0x6c];std::uint8_t Flag194;
    std::uint8_t Gap195[0x28];std::uint8_t Flag1BD;
    std::uint8_t Gap1BE[0x1e];std::uint32_t Minimum[3],Maximum[3];std::int32_t RecordCount;
    std::uint8_t Gap1F8[0x70];std::uint8_t Suppressed;
    std::uint8_t Gap269[0x27];std::uint8_t Flag290;
};
static_assert(offsetof(AnimationStateBV,Records)==0xc8 && offsetof(AnimationStateBV,Indices)==0xd0);
static_assert(offsetof(AnimationStateBV,StateF8)==0xf8 && offsetof(AnimationStateBV,State10C)==0x10c);
static_assert(offsetof(AnimationStateBV,Time120)==0x120 && offsetof(AnimationStateBV,State124)==0x124);
static_assert(offsetof(AnimationStateBV,Flag194)==0x194 && offsetof(AnimationStateBV,Flag1BD)==0x1bd);
static_assert(offsetof(AnimationStateBV,Minimum)==0x1dc && offsetof(AnimationStateBV,Maximum)==0x1e8);
static_assert(offsetof(AnimationStateBV,RecordCount)==0x1f4 && offsetof(AnimationStateBV,Suppressed)==0x268 && offsetof(AnimationStateBV,Flag290)==0x290);

}
void* Construct_Utf8_From_Wide_BV(void* result,const wchar_t* text){
    if(!text){::new(result)std::string();return result;}
    std::size_t length=0;while(text[length])++length;
    using Convert=int(WINAPI*)(UINT,DWORD,LPCWCH,int,LPSTR,int,LPCCH,LPBOOL);
    const auto convert=*reimpl::at<Convert>(reimpl::Import::KERNEL32_WideCharToMultiByte);
    const int count=convert(CP_UTF8,0,text,static_cast<int>(length),nullptr,0,nullptr,nullptr);
    auto* out=::new(result)std::string(static_cast<std::size_t>(count),'\0');
    if(count)convert(CP_UTF8,0,text,static_cast<int>(length),out->data(),count,nullptr,nullptr);
    return result;
}
REIMPL_REPLACE(0x140200710,Construct_Utf8_From_Wide_BV);
bool Add_Indexed_Membership_BV(void* object,void* target,std::int32_t index){
    auto* self=static_cast<MembershipOwnerBV*>(object);
    return Prepend_Intrusive_Membership_BS(&self->Lists[index],target,1);
}
REIMPL_REPLACE(0x140149490,Add_Indexed_Membership_BV);
void Add_Unique_Reference_Notification_BV(std::uint64_t destination,std::uint64_t saved,std::uint64_t context,std::uint64_t auxiliary,std::uint32_t flags){
    foundation::add_unique_reference_notification(destination,saved,context,auxiliary,flags);
}
REIMPL_REPLACE(0x1401fe5f0,Add_Unique_Reference_Notification_BV);
namespace {
struct SelectionDataBV { std::uint8_t Prefix[0x28];std::uint8_t Enabled; };
struct SelectionObjectBV { std::uint8_t Prefix[0x158];SelectionDataBV* Data;std::uint8_t Gap160[0x209];std::uint8_t OwnerKind; };
struct SelectionBufferBV { std::uint32_t Unknown;std::int32_t Kind;void* Unknown8;SelectionObjectBV** Objects;std::int32_t Count; };
struct SelectionOwnerBV { std::uint8_t Prefix[0x928];SelectionBufferBV Selection; };
static_assert(offsetof(SelectionDataBV,Enabled)==0x28);
static_assert(offsetof(SelectionObjectBV,Data)==0x158 && offsetof(SelectionObjectBV,OwnerKind)==0x369);
static_assert(offsetof(SelectionOwnerBV,Selection)==0x928);
static_assert(offsetof(SelectionBufferBV,Kind)==4 && offsetof(SelectionBufferBV,Objects)==0x10 && offsetof(SelectionBufferBV,Count)==0x18);
}
void Clear_Selection_And_Release_Objects_BV(void* object){
    auto* self=static_cast<SelectionOwnerBV*>(object);
    if(self->Selection.Kind==2 && self->Selection.Count>0){
        auto* selected=self->Selection.Objects[0];
        if(selected && selected->OwnerKind!=0xff && selected->Data)selected->Data->Enabled=0;
    }
    Reset_Owned_Buffer(&self->Selection);
    Release_Object_860_When_State_One(object);
    leaf::Release_Mode_Selection_PT(object);
    Invoke_Callback_If_Flagged(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0,0);
}
REIMPL_REPLACE(0x140036140,Clear_Selection_And_Release_Objects_BV);

}
