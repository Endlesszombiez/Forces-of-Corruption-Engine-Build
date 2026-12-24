#include "victory_state.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
namespace engine::modes {
namespace {void* awaiting_table[]={reinterpret_cast<void*>(&Delete_Victory_Awaiting)};}
namespace {
// Former score handoff at 0x140a10d88. The two callers run on the game thread.
struct Campaign_Result {
    Victory_State* Source = nullptr;
    Victory_Record Record{};
    void Clear() noexcept {
        Source = nullptr;
        foundation::Destroy_String_Records(&Record.Names);
        Record = {};
    }
    ~Campaign_Result() { Clear(); }
};
Campaign_Result& Result() {
    static Campaign_Result result;
    return result;
}
}

Victory_Record* Capture_Campaign_Result(void* raw) {
    // This is the same admission check as the frame loop. An unfinished
    // countdown or a deferred story reward cannot supply a winner.
    if (!raw || !leaf::Counts_Clear_And_Flag20_Set_R(raw)) return nullptr;
    auto* state = static_cast<Victory_State*>(raw);
    auto& result = Result();
    result.Source = nullptr;
    static_assert(offsetof(Victory_State, Id) + sizeof(Victory_Record) == offsetof(Victory_State, Field58));
    leaf::Copy_String_Record_UT(&result.Record, &state->Id);
    result.Source = state;
    return &result.Record;
}

Victory_Record* Pending_Campaign_Result() noexcept {
    auto& result = Result();
    return result.Source ? &result.Record : nullptr;
}

void Install_Victory_Awaiting(void* p) noexcept{static_cast<DynamicVectorClass<std::uint64_t>*>(p)->VTable=awaiting_table;}
void Destroy_Victory_Awaiting(void* p) noexcept{Install_Victory_Awaiting(p);foundation::Free_Dynamic_Vector_Storage(static_cast<foundation::AnyDynamicVector*>(p),nullptr);}
void* Delete_Victory_Awaiting(void* p,std::uint32_t flags) noexcept{Destroy_Victory_Awaiting(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
void Destroy_Victory_Records(void* p) noexcept{
 auto& records=*static_cast<game_stl::Vector<Victory_Record>*>(p);
 if(records.First){for(auto* r=records.First;r!=records.Last;++r)foundation::Destroy_String_Records(&r->Names);game_stl::Free_Storage(&records);}
}
void* Construct_Victory_State(void* raw,void* owner,std::uint32_t kind) noexcept{
 auto& s=*static_cast<Victory_State*>(raw);s.Owner=owner;s.Records={};s.Enabled=0;s.State=0;s.Id=-1;s.Target=nullptr;s.Count=0;s.Flags3c=0;
 s.Names={};s.Field58=kind;s.Field5c=0;Install_Victory_Awaiting(&s.Awaiting);s.Awaiting.Vector=nullptr;s.Awaiting.ActiveCount=0;s.Awaiting.VectorMax=0;s.Awaiting.IsAllocated=0;s.Flags78=0;s.Flag7a=0;return raw;
}
void* Create_Victory_State(void* owner,std::uint32_t kind){auto* raw=foundation::Allocate(0x80);return Construct_Victory_State(raw,owner,kind);}
void* Replace_Victory_State(void* previous,void* owner,std::uint32_t kind){auto* next=Create_Victory_State(owner,kind);if(previous)Delete_Victory_State(previous,1);return next;}
void Destroy_Victory_State(void* raw) noexcept{
 if(Result().Source==raw)Result().Clear();
 auto& s=*static_cast<Victory_State*>(raw);s.Owner=nullptr;
 Destroy_Victory_Records(&s.Records);s.Enabled=0;s.State=0;s.Id=-1;s.Target=nullptr;s.Count=0;s.Flags3c&=0xff00;
 foundation::Destroy_String_Records(&s.Names);s.Field58=s.Field5c=0;Destroy_Victory_Awaiting(&s.Awaiting);
}
void* Delete_Victory_State(void* raw,std::uint32_t flags) noexcept{Destroy_Victory_State(raw);if(flags&1)foundation::Deallocate_Sized(raw,0x80);return raw;}
}
REIMPL_REPLACE(0x1403419c0,engine::modes::Destroy_Victory_Awaiting);
REIMPL_REPLACE(0x140341ca0,engine::modes::Delete_Victory_Awaiting);
REIMPL_REPLACE(0x140341a30,engine::modes::Destroy_Victory_Records);
