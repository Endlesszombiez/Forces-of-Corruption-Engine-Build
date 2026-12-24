#include "game/input/ime_candidates.hpp"
#include "game/input/ime_locale.hpp"
#include "game/foundation/memory.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <memory>
#include <new>
namespace engine::ime {
namespace {
struct Context_Lease {
    const Candidate_Api& Api;void* Window;void* Context;
    ~Context_Lease(){Api.Release_Context(Window,Context);}
};
struct Page {
    Reading_Row Rows[10]{};
    std::array<wchar_t,2561> Joined{};
    std::uint32_t Count=0,Selected=UINT32_MAX,Page_Size=0;
    std::int32_t Selection_Start=0,Selection_Length=0;
};
std::uint32_t Word(const std::byte* data,std::size_t offset){std::uint32_t value;std::memcpy(&value,data+offset,4);return value;}
wchar_t Unit(const std::byte* data,std::size_t offset){wchar_t value;std::memcpy(&value,data+offset,2);return value;}
bool Decode(Page& out,const std::byte* data,std::size_t returned,const State_Owner& state,std::uint32_t version){
    constexpr std::size_t header=offsetof(CANDIDATELIST,dwOffset);
    static_assert(header==24 && sizeof(wchar_t)==2);
    if(returned<header)return false;
    const auto size=Word(data,0),count=Word(data,8),selection=Word(data,12),page_start=Word(data,16),page_size=Word(data,20);
    if(size<header || size>returned || count>(size-header)/4)return false;
    const std::size_t table_end=header+std::size_t(count)*4;
    out.Page_Size=std::min(page_size,10u);
    if(!count || !out.Page_Size)return true;
    const auto language=static_cast<std::uint16_t>(reinterpret_cast<std::uintptr_t>(state.Layout));
    const auto primary=language&0x3ff;
    const auto start=primary==0x11?(selection/out.Page_Size)*out.Page_Size:page_start;
    if(start>=count)return true;
    out.Count=std::min(count-start,out.Page_Size);
    if(selection>=start && selection-start<out.Count)out.Selected=selection-start;
    if(primary==0x12 || ((language==0x404 || language==0x804) && !version))out.Selected=UINT32_MAX;
    std::size_t joined=0;
    for(std::uint32_t i=0;i<out.Count;++i){
        const auto offset=Word(data,header+std::size_t(start+i)*4);
        if(offset<table_end || offset%2 || offset>size || size-offset<2)return false;
        auto* row=out.Rows[i];std::size_t used=0;
        row[used++]=static_cast<wchar_t>(L'0'+(i+1)%10);
        if(state.Candidate_Vertical)row[used++]=L' ';
        std::size_t cursor=offset;
        for(;;){
            if(size-cursor<2)return false;
            const auto unit=Unit(data,cursor);cursor+=2;if(!unit)break;
            // Both orientations need two prefix/suffix units plus a terminator.
            if(used>=255-(state.Candidate_Vertical?0u:1u))return false;
            row[used++]=unit;
        }
        if(!state.Candidate_Vertical)row[used++]=L' ';
        row[used]=0;
        if(!state.Candidate_Vertical){
            if(out.Selected==i){out.Selection_Start=static_cast<std::int32_t>(joined);out.Selection_Length=static_cast<std::int32_t>(used);}
            std::memcpy(out.Joined.data()+joined,row,used*sizeof(wchar_t));joined+=used;
            out.Joined[joined++]=L' '; // Preserve the original second separator.
        }
    }
    if(joined)out.Joined[--joined]=0;
    return true;
}
void Publish(State_Owner& state,const Page& page){
    std::memcpy(state.Rows,page.Rows,sizeof page.Rows);
    state.Candidates.Count=page.Count;state.Candidates.Selected=page.Selected;state.Candidates.Page_Size=page.Page_Size;
    state.Candidates.Visible=page.Count?1:0;state.Reading_Visible=0;
    if(!state.Candidate_Vertical){state.Candidates.Selection_Start=page.Selection_Start;state.Candidates.Selection_Length=page.Selection_Length;}
}
}
const Candidate_Api& Windows_Candidate_Api(){static const Candidate_Api api{&Get_Context,&Release_Context,&Candidate_List};return api;}
Candidate_Result Update_Candidates(State_Owner& state,void* window,std::uint32_t chinese_version,const Candidate_Api& api){
    Page page;
    using Block=std::unique_ptr<void,decltype(&foundation::Deallocate)>;
    Block payload(nullptr,&foundation::Deallocate);
    {
        auto* context=api.Get_Context(window);if(!context)return Candidate_Result::Unavailable;
        Context_Lease lease{api,window,context};
        const auto capacity=api.Candidate_List(context,nullptr,0);
        if(capacity){
            if(capacity<offsetof(CANDIDATELIST,dwOffset))return Candidate_Result::Failed;
            try{payload.reset(foundation::Allocate(capacity));}catch(const std::bad_alloc&){return Candidate_Result::Failed;}
            std::memset(payload.get(),0,capacity);
            const auto returned=api.Candidate_List(context,payload.get(),capacity);
            if(returned>capacity)return Candidate_Result::Failed;
            if(returned && !Decode(page,static_cast<const std::byte*>(payload.get()),returned,state,chinese_version))return Candidate_Result::Failed;
        }
    } // Release the borrowed context before text allocation/publication.
    if(!state.Candidate_Vertical && !text::Assign(&state.Candidates.Text,page.Joined.data()))return Candidate_Result::Failed;
    Publish(state,page);return page.Count?Candidate_Result::Updated:Candidate_Result::Empty;
}
Candidate_Result Update_Shared_Candidates(void* window){
    auto& state=Shared_State();const auto language=static_cast<std::uint16_t>(reinterpret_cast<std::uintptr_t>(state.Layout));
    const auto version=language==0x404 || language==0x804?Shared_Chinese_Version(0):0;
    return Update_Candidates(state,window,version);
}
}
