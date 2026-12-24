#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/random_state.hpp"
#include "core/hook.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/ui/dialog_query.hpp"
#include "lifecycle.hpp"
#include "sfx_runtime.hpp"
#include "sfx_order.hpp"
#include <cstdlib>
#include <cstring>
namespace audio
{
SFXRuntime Production_SFX_Runtime()
{
    SFXRuntime c{Primary_Audio(), *foundation::Free_Random_State_Field<std::uint32_t>()};
    c.Dialogs = engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
    c.SuppressSpatial = *engine::modes::Manager_Field<std::uint8_t,0x1e4>() == 1;
    c.ObjectPosition = [](void *, void *object, float *output)
    {
        float scratch[3];
        auto *actual = gameobject::Get_Position_With_Type_Offset(
            static_cast<GameObjectClass *>(object), scratch);
        std::memcpy(output, actual, 12);
    };
    c.Visibility = [](void *, const ActiveSFX &a)
    { return leaf::Effect_Visibility_QD(nullptr, const_cast<ActiveSFX *>(&a)); };
    c.Localize = [](void *, game_stl::String &text, std::uint32_t language)
    {
        auto *value = leaf::Localize_Audio_Suffix_CN(const_cast<char *>(text.c_str()),
                                                     static_cast<std::int32_t>(language));
        leaf::Assign_String_TA(&text, value, std::strlen(value));
    };
    c.StartChain = [](void *, SoundManagerStorage &m, SFXDefinition &d, void *attached)
    {
        if (attached)
            leaf::Play_Object_SFX_XJ(&m, &d, attached, 0, 0);
        else
            leaf::Start_SFX_Event_XA(&m, &d, 0, nullptr, nullptr, nullptr, 0, 0);
    };
    c.SortSpatial = [](void *, void **items, std::size_t count)
    {
        Sort_Spatial_SFX(items, count);
    };
    return c;
}
} // namespace audio
