#include "storage.hpp"
#include "game/timing/clock.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstdlib>
#include <new>
#include <stdexcept>

namespace engine::console {
State::State(std::int32_t columns,std::int32_t rows) {
    OpenFlags=0; Font=nullptr; FontReady=0;
    Text={nullptr,nullptr,nullptr}; Commands={nullptr,nullptr,nullptr};
    Input.Pointer=nullptr; Input.Size=0; Input.Capacity=7;
    HistoryPosition=0; Editing=0;
    LastTick=std::bit_cast<std::int32_t>(engine::timing::Clock_Elapsed());
    CursorInterval=0; Columns=columns; Rows=rows;
    Lines={nullptr,nullptr,nullptr}; Background=nullptr; Recalled=0;
}
State::~State() {
    OpenFlags=0; Font=nullptr; FontReady=0; Editing=0;
    Columns=0; Rows=0; Background=nullptr;
    if(Lines.First)game_stl::Free_Storage(&Lines);
    engine::text::Clear_Wide_Lines(History.Storage());
    game_stl::Tidy(&Input);
    if(Commands.First)game_stl::Free_Storage(&Commands);
    for(auto* p=Text.Last;p!=Text.First;)game_stl::Tidy(--p);
    if(Text.First)game_stl::Free_Storage(&Text);
}
namespace {
const Holder_Table table{Release_Holder,Delete_Holder};
std::uint64_t generation=0;
void (*lifetime_cleanup)(State&)=nullptr;
void Restore_At_Exit(){Restore_Holder_Table();}
void Ensure_Exit() {
    static const bool registered=[] {
        if(std::atexit(Release)!=0)throw std::runtime_error("console exit registration failed");
        return true;
    }();
    (void)registered;
}
}
Holder& Global_Holder() noexcept {static Holder holder{&table,nullptr};return holder;}
void* Construct(void* memory,std::int32_t columns,std::int32_t rows) {
    return new(memory)State(columns,rows);
}
void Destroy_Storage(void* state) noexcept {static_cast<State*>(state)->~State();}
void* Get() {
    auto& holder=Global_Holder();
    if(!holder.Instance) {
        Ensure_Exit();
        void* memory=foundation::Allocate(sizeof(State));
        try {holder.Instance=static_cast<State*>(Construct(memory,79,20));
            if(++generation==0)++generation;
        }
        catch(...){foundation::Deallocate_Sized(memory,sizeof(State));throw;}
    }
    return holder.Instance;
}
void* Peek() noexcept {return Global_Holder().Instance;}
void Install_Lifetime_Cleanup(void(*cleanup)(State&)) noexcept {lifetime_cleanup=cleanup;}
void Release_Holder(Holder* holder) noexcept {
    if(auto* state=holder->Instance) {
        if(lifetime_cleanup)lifetime_cleanup(*state);
        Destroy_Storage(state);
        foundation::Deallocate_Sized(state,sizeof(State));
        holder->Instance=nullptr;
    }
}
void Release() noexcept {Release_Holder(&Global_Holder());}
Acquisition Acquire_For_Startup() {
    if(Peek())return {};
    auto* state=Get();
    return {state,generation};
}
bool Release_If(Acquisition acquired) noexcept {
    if(!acquired.Instance || Peek()!=acquired.Instance || generation!=acquired.Generation)return false;
    Release();return true;
}
Holder* Delete_Holder(Holder* holder,std::uint32_t flags) noexcept {
    holder->Table=&table;
    // Original deleting holder destructor does not release its instance.
    if(flags&1)foundation::Deallocate_Sized(holder,sizeof(Holder));
    return holder;
}
void* Restore_Holder_Table() noexcept {
    Global_Holder().Table=&table;
    return const_cast<Holder_Table*>(&table);
}
int Initialize_Holder_Exit(){return std::atexit(Restore_At_Exit);}
}  // namespace engine::console
REIMPL_REPLACE(0x14001fb80,engine::console::Get);
REIMPL_REPLACE(0x14001d9c0,engine::console::Release_Holder);
REIMPL_REPLACE(0x14001da10,engine::console::Delete_Holder);
REIMPL_REPLACE(0x140011c70,engine::console::Initialize_Holder_Exit);
REIMPL_REPLACE(0x14007dca0,engine::console::Construct);
REIMPL_REPLACE(0x14007dd80,engine::console::Destroy_Storage);
REIMPL_REPLACE(0x1407e6460,engine::console::Restore_Holder_Table);
