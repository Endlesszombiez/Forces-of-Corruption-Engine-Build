#include "perception_load_state.hpp"
#include <unordered_map>
#include <stdexcept>
namespace engine::ai {
namespace {
struct Cursor {std::uint32_t Count,Next;};
using Cursor_Map=std::unordered_map<void*,Cursor>;
// Players can outlive this lazily created loader during CRT shutdown. Cleanup
// must neither construct the map nor look up an owner after its destruction.
constinit Cursor_Map* live_cursors=nullptr;
struct Cursor_Storage {
    Cursor_Map Values;
    Cursor_Storage(){live_cursors=&Values;}
    ~Cursor_Storage(){live_cursors=nullptr;}
};
Cursor_Map& Cursors(){static Cursor_Storage storage;return storage.Values;}
}
void Begin_Perception_Records(void* owner,std::uint32_t count){if(count)Cursors().insert_or_assign(owner,Cursor{count,0});else Forget_Perception_Records(owner);}
std::uint32_t Perception_Record_Index(void* owner){auto i=Cursors().find(owner);if(i==Cursors().end()||i->second.Next>=i->second.Count)throw std::runtime_error("Perception record has no corresponding count header");return i->second.Next;}
void Advance_Perception_Record(void* owner){auto i=Cursors().find(owner);if(i==Cursors().end())throw std::runtime_error("Perception record cursor is missing");if(++i->second.Next>=i->second.Count)Cursors().erase(i);}
void Forget_Perception_Records(void* owner) noexcept{
    if(live_cursors)live_cursors->erase(owner);
}
}
