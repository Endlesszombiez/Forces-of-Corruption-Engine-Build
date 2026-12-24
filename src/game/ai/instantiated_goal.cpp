#include "instantiated_goal.hpp"
#include "diagnostics.hpp"
#include "player_lifetime.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include <cstring>

namespace engine::ai {
namespace {
std::uint32_t Add(void* p) { return static_cast<RefCountClass*>(p)->RefCountClass::AddRef(); }
std::uint32_t Release(void* p) { return static_cast<RefCountClass*>(p)->RefCountClass::Release(); }
void Destroy(void* p) { if (p) leaf::Destroy_Instantiated_Goal_ZC(p, 1); }
bool Listener_Enabled(void*) { return true; }
struct Primary_Table {
    std::uint32_t (*AddRef)(void*);
    std::uint32_t (*Release)(void*);
    void* (*Delete)(void*, unsigned);
    void (*Destroy)(void*);
};
struct Listener_Table {
    void* (*Delete)(void*, unsigned);
    void (*Receive)(void*);
    bool (*Enabled)(void*);
};
struct Diagnostics_Table { void* (*Delete)(void*, unsigned); void* (*Node)(void*); };
struct Node { const void* Table; void* Owner; };
struct Node_Table {
    void* (*Descriptor)(void*);
    void* (*Delete)(void*, unsigned);
    void (*Text)(void*);
    void (*Children)(void*);
    void* (*Name)(void*, void*);
};
static_assert(sizeof(Primary_Table) == 4 * sizeof(void*) && sizeof(Listener_Table) == 3 * sizeof(void*));
static_assert(sizeof(Diagnostics_Table) == 2 * sizeof(void*) && sizeof(Node_Table) == 5 * sizeof(void*) && sizeof(Node) == 0x10);
void* Descriptor(void*) { return Diagnostics_Node_Descriptor(); }
const Primary_Table primary{Add, Release, leaf::Destroy_Instantiated_Goal_ZC, Destroy};
const Listener_Table listener{Delete_Instantiated_Goal_Listener, leaf::Detach_Goal_Registrations_WM, Listener_Enabled};
const Diagnostics_Table diagnostics{Delete_Instantiated_Goal_Diagnostics, New_Instantiated_Goal_Diagnostic};
const Node_Table node_table{Descriptor, Delete_AIPlayer_Diagnostic, leaf::Print_AI_Goal_UW, leaf::Print_Instantiated_Goal_WP, leaf::Format_Goal_Description_TW};
}
void Install_Goal_Reference_Base(void* p) noexcept {
    RefCountClass base;
    std::memcpy(p, &base, sizeof(void*));
}
void Install_Goal_Listener_Base(void* p) noexcept {
    SignalListenerClass base;
    std::memcpy(p, &base, sizeof(void*));
}
void Install_Instantiated_Goal_Tables(void* p) noexcept {
    auto* bytes = static_cast<unsigned char*>(p);
    *reinterpret_cast<const Primary_Table**>(bytes) = &primary;
    *reinterpret_cast<const Listener_Table**>(bytes + 0x10) = &listener;
    *reinterpret_cast<const Diagnostics_Table**>(bytes + 0x20) = &diagnostics;
}
void* Delete_Instantiated_Goal_Listener(void* p, unsigned flags) {
    return leaf::Destroy_Instantiated_Goal_ZC(static_cast<unsigned char*>(p) - 0x10, flags);
}
void* Delete_Instantiated_Goal_Diagnostics(void* p, unsigned flags) {
    return leaf::Destroy_Instantiated_Goal_ZC(static_cast<unsigned char*>(p) - 0x20, flags);
}
void* New_Instantiated_Goal_Diagnostic(void* p) {
    auto* node = static_cast<Node*>(foundation::Allocate(sizeof(Node)));
    if (!node) return nullptr;
    node->Table = &node_table;
    node->Owner = static_cast<unsigned char*>(p) - 0x20;
    return node;
}
}
REIMPL_REPLACE(0x140691820, engine::ai::Delete_Instantiated_Goal_Listener);
REIMPL_REPLACE(0x14069182c, engine::ai::Delete_Instantiated_Goal_Diagnostics);
REIMPL_REPLACE(0x140692700, engine::ai::New_Instantiated_Goal_Diagnostic);
