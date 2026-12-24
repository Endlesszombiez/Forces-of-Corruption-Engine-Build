#include "game/ai/template_system.hpp"
#include "game/statics/msvc_stl.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
#include <cstdint>
namespace {
struct TemplateNodeCW {TemplateNodeCW* Next;TemplateNodeCW* Previous;void* UnwrittenValue;};
struct TemplateSystemCW {void* VTable;std::uint8_t Unknown08[0x30];TemplateNodeCW* Head;std::uint64_t Count,First,Second;};
static_assert(sizeof(TemplateNodeCW)==0x18);
static_assert(offsetof(TemplateSystemCW,Head)==0x38 && offsetof(TemplateSystemCW,Count)==0x40 && offsetof(TemplateSystemCW,First)==0x48 && offsetof(TemplateSystemCW,Second)==0x50);
}
namespace leaf {
void* Construct_AI_Template_System_CW(void* self,void* context) {
    Construct_ServicedAI_Object(self,context);
    auto* system=static_cast<TemplateSystemCW*>(self);
    engine::ai::Install_Template_Table(system);
    system->Head=nullptr;system->Count=0;
    auto* head=static_cast<TemplateNodeCW*>(game_stl::Game_New(std::size_t{0x18}));
    head->Next=head;head->Previous=head;
    system->Head=head;system->First=0;system->Second=0;
    return self;
}
REIMPL_REPLACE(0x1406bb9e0,Construct_AI_Template_System_CW);
}
