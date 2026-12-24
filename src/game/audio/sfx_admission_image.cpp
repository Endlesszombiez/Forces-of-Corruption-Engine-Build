#include "game/camera/motion_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/random_state.hpp"
#include "sfx_admission.hpp"
#include "sfx_definition.hpp"
#include "lifecycle.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/players/registry_access.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/timing/clock.hpp"
#include "game/localization/language.hpp"
#include "core/hook.hpp"
namespace audio
{
SFXAdmission Production_SFX_Admission()
{
    SFXAdmission c{Primary_Audio(), *foundation::Free_Random_State_Field<std::uint32_t>()};
    c.SpecialEvent = *audio::Audio_Constants_Field<SFXDefinition *,0x68>();
    c.HasGUICapture = *engine::ui::Primary_GUI_Field<std::uint64_t,0x98>() != 0;
    c.Mode = [](void *)
    {
        return static_cast<std::uint8_t>(
            tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()));
    };
    c.Phase = [](void *) { return *engine::camera::Motion_Field<std::int32_t,0x37c>(); };
    c.GameMode = [](void *) { return *engine::modes::Manager_Field<void *,0x38>(); };
    c.PlayerRestricted = [](void *)
    {
        if (!leaf::Current_Pointer(::players::Primary_Field<void>()))
            return false;
        auto *player = static_cast<const unsigned char *>(
            leaf::Current_Pointer(::players::Primary_Field<void>()));
        return player[0x3c0] == 1;
    };
    c.SpeechControl = [](void *, void *mode, bool secondary)
    {
        using Query = std::uint8_t (*)(void *);
        return reinterpret_cast<Query>((*static_cast<void ***>(mode))[secondary ? 31 : 30])(mode);
    };
    c.ObjectFlags = [](void *, void *object) -> std::uint32_t
    { return static_cast<GameObjectClass *>(object)->Flags3A0; };
    c.GridHidden = [](void *, void *mode, void *object)
    {
        return leaf::Check_Mode_Grid_Points_PC(
            mode, leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()), object, 0);
    };
    c.Time = [](void *) { return engine::timing::Clock_Ticks() - engine::timing::Clock_Origin(); };
    c.Language = [](void *) { return localization::Current_As<std::uint32_t>(); };
    return c;
}
} // namespace audio
namespace leaf
{
std::int32_t Start_SFX_Event_XA(void *self, void *event, std::uint32_t kind, const float *position,
                                void *attached, void *checkPosition, float fade, std::uint8_t force)
{
    auto context = audio::Production_SFX_Admission();
    return audio::Start_SFX_Event(*static_cast<audio::SoundManagerStorage *>(self),
                                  static_cast<audio::SFXDefinition *>(event), kind, position,
                                  attached, checkPosition, fade, force, context);
}
} // namespace leaf
REIMPL_REPLACE(0x1402d5440, leaf::Start_SFX_Event_XA);
