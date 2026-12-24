#include "dialog_query.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::ui {
namespace {struct DialogListView {std::uint8_t Padding[0x90];void* Head;std::uint64_t Count;};
static_assert(offsetof(DialogListView,Count)==0x98);}
bool Has_Dialogs(const void* manager) noexcept {return static_cast<const DialogListView*>(manager)->Count!=0;}
}
REIMPL_REPLACE(0x1401c3c40,engine::ui::Has_Dialogs);
