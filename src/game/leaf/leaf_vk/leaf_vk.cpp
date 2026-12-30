#include <algorithm>
#include "game/ui/listbox.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/player_palette.hpp"
#include "game/localization/database.hpp"
// Leaf VK. Original names unknown; layouts follow the assigned disassembly.
#include "core/hook.hpp"
#include "game/leaf/leaf_vk/leaf_api_vk.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
#include <string>
namespace {
template<class F> F Slot_VK(void* object,std::size_t index) { return (*reinterpret_cast<F* const*>(object))[index]; }
using String=game_stl::String;
using WString=game_stl::WString;
const std::string* Key_VK(const String& value) { return reinterpret_cast<const std::string*>(&value); }
// Inline literal constructors preserve the game's allocation and capacity.
String Literal_VK(std::uintptr_t va,std::size_t length,std::size_t capacity) {
    String result{}; result.Size=length; result.Capacity=capacity;
    char* data=result.Buffer;
    if(capacity>=16) { result.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1)); data=result.Pointer; }
    std::memcpy(data,reimpl::at<const char>(va),length); data[length]=0; return result;
}
struct Join_Context_VK { std::uint32_t Unknown; std::int32_t Dialog; std::uint32_t NextLine; };
static_assert(offsetof(Join_Context_VK,Dialog)==4);
static_assert(offsetof(Join_Context_VK,NextLine)==8);
// GUIGadgetListboxClass: embedded TextureRectClass in each row (+8),
// text cells of stride 0x50, and the listbox fields used by clear/update.
struct Cell_VK { std::uint8_t Pad[0x48]; void* Text; };
static_assert(offsetof(Cell_VK,Text)==0x48);
static_assert(sizeof(Cell_VK)==0x50);
struct Row_VK { std::uint8_t Pad[8]; std::uint8_t Icon[0x90]; game_stl::Vector<Cell_VK> Cells; };
static_assert(offsetof(Row_VK,Icon)==8);
static_assert(offsetof(Row_VK,Cells)==0x98);
static_assert(sizeof(Row_VK)==0xb0);
struct Listbox_VK {
    std::uint8_t Pad00[0x98]; std::int32_t FirstVisible; std::int32_t VisibleCount;
    std::uint8_t PadA0[8]; game_stl::Vector<Row_VK*> Rows;
    std::uint8_t Active; std::uint8_t SelectedEnabled; std::uint8_t PadC2[2]; std::int32_t Selected;
    std::uint8_t PadC8[0x10]; void* Scrollbar; std::uint8_t UpdatingScrollbar;
    std::uint8_t PadE1[0xa7]; std::uint8_t WaitForText; std::uint8_t Pad189[7];
    std::uint8_t Revealing; std::uint8_t Pad191[3]; std::int32_t Interval;
    std::int32_t Count; std::uint32_t Ticks; std::uint8_t Pad1A0[8]; foundation::IdentityMap Identities;
};
static_assert(offsetof(Listbox_VK,FirstVisible)==0x98);
static_assert(offsetof(Listbox_VK,VisibleCount)==0x9c);
static_assert(offsetof(Listbox_VK,Rows)==0xa8);
static_assert(offsetof(Listbox_VK,Active)==0xc0);
static_assert(offsetof(Listbox_VK,SelectedEnabled)==0xc1);
static_assert(offsetof(Listbox_VK,Selected)==0xc4);
static_assert(offsetof(Listbox_VK,Scrollbar)==0xd8);
static_assert(offsetof(Listbox_VK,UpdatingScrollbar)==0xe0);
static_assert(offsetof(Listbox_VK,WaitForText)==0x188);
static_assert(offsetof(Listbox_VK,Revealing)==0x190);
static_assert(offsetof(Listbox_VK,Interval)==0x194);
static_assert(offsetof(Listbox_VK,Count)==0x198);
static_assert(offsetof(Listbox_VK,Ticks)==0x19c);
static_assert(offsetof(Listbox_VK,Identities)==0x1a8);
// PlanetAITargetLocationClass owner, as accessed by 1404e28e0.
struct Target_Owner_VK { std::uint8_t Pad[0xd0]; game_stl::Vector<void*> Targets; std::uint32_t ValueE8; std::uint32_t ValueEC; };
static_assert(offsetof(Target_Owner_VK,Targets)==0xd0);
static_assert(offsetof(Target_Owner_VK,ValueE8)==0xe8);
static_assert(offsetof(Target_Owner_VK,ValueEC)==0xec);
}
namespace leaf {
void Report_Join_Failure_VK(void* self,std::int32_t reason) {
    auto* context=static_cast<Join_Context_VK*>(self);
    float color[4]; Copy_Float4(color,static_cast<const float*>(engine::graphics::Palette_Color(10)));
    if(reason>=1 && reason<=4) {
        auto name=Literal_VK(0x1407ffd10,0x16,0x1f);
        const auto line=context->NextLine++;
        const std::uintptr_t keys[]={0x1407fff30,0x1407fff48,0x1407fff58,0x1407fff70};
        void* text=Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(keys[reason-1]));
        Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),context->Dialog,Key_VK(name),text,line,color,color,0,0,1,0);
        game_stl::Tidy(&name);
        if(reason==4) {
            WString right{},center{},left{},caption{};
            right.Capacity=center.Capacity=left.Capacity=caption.Capacity=7;
            Assign_Wide_Text_TC(&right,L"",0);
            Assign_Wide_Text_TC(&center,L"",0);
            Assign_Wide_Text_TC(&left,L"TEXT_BUTTON_OK",14);
            Assign_Wide_Text_TC(&caption,L"TEXT_BAD_PASSWORD",17);
            Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x1400270c0)),&caption,&left,&center,&right,nullptr,nullptr,nullptr,nullptr,0);
            game_stl::Tidy(&caption); game_stl::Tidy(&left); game_stl::Tidy(&center); game_stl::Tidy(&right);
        }
    }

}
REIMPL_REPLACE(0x140026a50,leaf::Report_Join_Failure_VK);

// The callers 1401cb360 and 1401e94d0 ignore RAX; the forwarding
// wrappers 1401c40b0/1401c4120 have no defined result contract either.
void Clear_Listbox_Rows_VK(void* self,std::uint8_t refresh) {
    auto* list=static_cast<Listbox_VK*>(self);
    engine::ui::Destroy_Listbox_Rows(self);
    foundation::clear_identity_map(&list->Identities);
    list->FirstVisible=0; list->SelectedEnabled=0; list->Selected=-1; list->Count=0;
    if(refresh==1) Update_List_Row_Rendering_VD(self);
    if(list->Scrollbar && list->Active) {
        // signature from call site 1401cdf80: rcx=scrollbar, dl=1, result unused.
        Slot_VK<void(*)(void*,std::uint8_t)>(list->Scrollbar,10)(list->Scrollbar,1);
        // signature from call sites 1401cdf9b/1401cdfa0: rcx=scrollbar;
        // rdx is only vtable scratch, no other argument is defined after the call.
        Slot_VK<void(*)(void*)>(list->Scrollbar,list->Count<=list->VisibleCount ? 12 : 11)(list->Scrollbar);
        float position=0.0f;
        if(list->FirstVisible && list->Count) {
            const auto remaining=static_cast<std::int32_t>(static_cast<std::uint32_t>(list->Count)-static_cast<std::uint32_t>(list->VisibleCount));
            position=list->FirstVisible>=remaining ? 1.0f : static_cast<float>(list->FirstVisible)/static_cast<float>(remaining);
        }
        // MAXSS/MINSS select their second operand for unordered comparisons.
        if(!(position>0.0f)) position=0.0f;
        const float one=(1.0f);
        if(!(position<one)) position=one;
        const auto previous=list->UpdatingScrollbar;list->UpdatingScrollbar=1;try{GUIGadgetVScrollbarClass_Set_Position_MT(list->Scrollbar,position);}catch(...){list->UpdatingScrollbar=previous;throw;}list->UpdatingScrollbar=previous;
    }
}
REIMPL_REPLACE(0x1401cdd60,leaf::Clear_Listbox_Rows_VK);

void Advance_Listbox_Reveal_VK(void* self) {
    auto* list=static_cast<Listbox_VK*>(self);
    Save_Current_Dword_SD(self);
    if(!list->Revealing) return;
    const auto count=list->Rows.Last-list->Rows.First;
    auto index=list->Count;
    if(index==static_cast<std::int32_t>(count)) return;
    const auto interval=list->Interval;
    if(interval<=0 && list->WaitForText) {
        if(index!=0) {
            void* text=list->Rows.First[index-1]->Cells.First->Text;
            // signature from call site 1401d1e09: rcx=text, rdx=sign-extended
            // row index, unchanged since 1401d1dc9; AL is tested.
            if(!Slot_VK<bool(*)(void*,std::int64_t)>(text,26)(text,index)) return;
        }
        index=list->Count;
    } else {
        --list->Ticks;
        if(list->Ticks) return;
        list->Ticks=static_cast<std::uint32_t>(interval);
    }
    list->Count=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+1);
    if(static_cast<std::uint32_t>(list->VisibleCount)+static_cast<std::uint32_t>(list->FirstVisible)==static_cast<std::uint32_t>(index))
        list->FirstVisible=static_cast<std::int32_t>(static_cast<std::uint32_t>(list->FirstVisible)+1);
    Update_List_Row_Rendering_VD(self);
    Refresh_Listbox_Scrollbar_OU(self);
}
REIMPL_REPLACE(0x1401d1da0,leaf::Advance_Listbox_Reveal_VK);

std::uint32_t Load_Planet_Targets_VK(void* self,void* input) {
    auto* owner=static_cast<Target_Owner_VK*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    if(reader->Cur_Chunk_Id()!=0x20000) return Load_Evaluator_System_Chunk_VB(self,input)&1;
    const auto first_loaded = owner->Targets.size();
    std::uint8_t success=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0x20000: {
            void* memory=game_stl::Game_New(0x38); if(!memory) return 0;
            void* target=reimpl::original<void*(*)(void*,std::uintptr_t)>(0x140665470)(memory,reinterpret_cast<std::uintptr_t>(self));
            if(!target) return 0;
            // Retain the wrapper through load and insertion, including failures.
            Slot_VK<void(*)(void*)>(target,0)(target);
            struct Pending_Target {
                void* Value;
                ~Pending_Target(){ Slot_VK<void(*)(void*)>(Value,1)(Value); }
            } pending{target};
            // signature from call site 1404e29f4: rcx=target, rdx=reader;
            // r8 only contains the vtable used for this call. AL is tested.
            if(!Slot_VK<bool(*)(void*,void*)>(target,12)(target,input)) return 0;
            // signature from call sites 1404e2a07/22: rcx=target; other
            // volatile registers are undefined or vtable scratch. Result ignored.
            void* value=target;
            if(owner->Targets.Last!=owner->Targets.End) {
                *owner->Targets.Last=target;
                Slot_VK<void(*)(void*)>(target,0)(target); ++owner->Targets.Last;
            } else Insert_Reference_SV(&owner->Targets,owner->Targets.Last,&value);
            break;
        }
        case 0x20001: success &= static_cast<std::uint8_t>(Load_Named_Value_Maps_UN(input)); break;
        case 0x20006:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&owner->ValueE8,4,nullptr); break;
                case 1: reader->Read(&owner->ValueEC,4,nullptr); break;
                default: success=0; break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        default: success=0; break;
        }
        reader->Close_Chunk();
    }
    // GalacticPerceptionSystemClass_Save_QN writes targets from last to first.
    // The AI resumes with an index into the original order. Restore only the
    // newly appended references, after insertions can no longer move storage.
    if (success && owner->Targets.size() > first_loaded + 1)
        std::reverse(owner->Targets.First + first_loaded, owner->Targets.Last);
    return success&1;
}
REIMPL_REPLACE(0x1404e28e0,leaf::Load_Planet_Targets_VK);
}
