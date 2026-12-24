#include "game/input/ime_state.hpp"
#include "game/input/ime_state_access.hpp"
#include "game/input/ime_locale.hpp"
#include "core/hook.hpp"
#include <cwchar>
#include <algorithm>
namespace engine::ime {
static_assert(offsetof(Composition_Input,Attributes)==8 && sizeof(Composition_Input)==0x108);
static_assert(offsetof(Candidate_State,Selection_Start)==0x28 && offsetof(Candidate_State,Count)==0x30 &&
              offsetof(Candidate_State,Visible)==0x40 && offsetof(Candidate_State,Bounds)==0x44);
static_assert(offsetof(Composition_State,X)==0x28 && offsetof(Composition_State,Y)==0x2c);
State_Owner::State_Owner() {
    Initialize_Candidates();
    try {Initialize_Composition();}catch(...) {Destroy_Candidates();throw;}
}
State_Owner::~State_Owner() {Shutdown();}
void State_Owner::Initialize_Candidates() {
    if(!candidates_live_) {text::Construct(&Candidates.Text,1);candidates_live_=true;}
}
void State_Owner::Initialize_Composition() {
    if(!composition_live_) {text::Construct(&Composition.Text,1);composition_live_=true;}
}
void State_Owner::Destroy_Candidates() {
    if(candidates_live_) {text::Destroy(&Candidates.Text);Candidates.Text={};candidates_live_=false;}
}
void State_Owner::Destroy_Composition() {
    if(composition_live_) {text::Destroy(&Composition.Text);Composition.Text={};composition_live_=false;}
}
void State_Owner::Shutdown() {
    Release_Reading_Module(Reading_Module,Reading_String,Show_Reading_Window);
    Destroy_Composition();Destroy_Candidates();
    // The window and captured context are borrowed, never destroyed here.
    Window=nullptr;Borrowed_Context=nullptr;
}
State_Owner& Shared_State() {static State_Owner owner;return owner;}
namespace {void Refresh() {Refresh_Shared_Locale();}}
State_View Dispatch_View(State_Owner& s) {
    return {s.Enabled,s.Korean,s.Chinese,s.Status,s.Layout,s.Input.Cursor,s.Input.Attributes,
            s.Composition.Text,s.Reading_Module,s.Reading_String,s.Show_Reading_Window,&Refresh};
}
Reading_View Reading_State_View(State_Owner& s) {
    return {s.Layout,s.Reading_Visible,s.Reading_Horizontal,s.Candidates.Count,s.Candidates.Selected,
            s.Candidates.Page_Size,s.Candidates.Joined_Error,s.Rows,s.Joined};
}
std::int32_t Initialize_Shared_Candidates() {Shared_State().Initialize_Candidates();return 0;}
std::int32_t Initialize_Shared_Composition() {Shared_State().Initialize_Composition();return 0;}
void Destroy_Shared_Candidates() {Shared_State().Destroy_Candidates();}
void Destroy_Shared_Composition() {Shared_State().Destroy_Composition();}
void Publish_Composition_Reading(State_Owner& s,Reading_Mapping mapping) {
    const auto length=std::wcslen(s.Composition.Text.Text);
    if(!length){s.Candidates.Count=0;s.Reading_Visible=0;return;}
    s.Candidates.Count=4;s.Candidates.Selected=UINT32_MAX;
    for(std::size_t i=0;i<4;++i){s.Rows[i][0]=i<length?s.Composition.Text.Text[i]:0;s.Rows[i][1]=0;}
    s.Candidates.Page_Size=10;
    // A short composition can own fewer than eight bytes: clear through its Buffer.
    text::Assign(&s.Composition.Text,L"");s.Reading_Visible=1;
    mapping(s.Layout,0,s.Reading_Horizontal);
    if(s.Reading_Horizontal){
        s.Candidates.Joined_Error=-1;std::size_t used=0;
        for(std::size_t i=0;i<4;++i)if(s.Rows[i][0])s.Joined[used++]=s.Rows[i][0];
        s.Joined[used]=0;
    }
}
void Set_Composition_Cursor(State_Owner& state,std::int32_t cursor) {
    state.Input.Cursor=static_cast<std::uint32_t>(std::clamp(cursor,0,state.Composition.Text.Length));
}
bool Read_Clauses(State_Owner& state,void* context,Composition_Query query) {
    const auto bytes=query(context,GCS_COMPCLAUSE,state.Clauses,256*sizeof(std::uint32_t));
    if(bytes<0 || bytes>1024 || bytes%4!=0)return false;
    state.Clauses[static_cast<std::size_t>(bytes)/sizeof(std::uint32_t)]=0;return true;
}
std::uint32_t Shared_Language() {return static_cast<std::uint16_t>(reinterpret_cast<std::uintptr_t>(Shared_State().Layout));}
void Set_Shared_Window(void* window) {Shared_State().Window=window;}
}
REIMPL_REPLACE(0x140013d00,engine::ime::Initialize_Shared_Candidates);
REIMPL_REPLACE(0x140013d30,engine::ime::Initialize_Shared_Composition);
REIMPL_REPLACE(0x1407ec150,engine::ime::Destroy_Shared_Candidates);
REIMPL_REPLACE(0x1407ec160,engine::ime::Destroy_Shared_Composition);
REIMPL_REPLACE(0x1401d4160,engine::ime::Set_Shared_Window);
