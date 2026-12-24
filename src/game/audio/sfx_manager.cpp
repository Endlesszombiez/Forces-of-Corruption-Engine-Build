#include "sfx_manager.hpp"
#include "sfx_active.hpp"
#include "sfx_database.hpp"
#include "sfx_event_reference.hpp"
#include "lifecycle.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_add/leaf_api_add.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "core/hook.hpp"
namespace audio
{
void Clear_Sound_Manager(SoundManagerStorage &manager, AudioFrameState &frame)
{
    Drain_Active_SFX(manager, frame);
    Clear_SFX_Database_Definitions(manager);
    manager.Name.Size = 0;
    const_cast<char *>(manager.Name.c_str())[0] = 0;
    manager.Enabled = 0;
    manager.Counter = 0;
    manager.Flag = 0;
    manager.Gain = 1;
}
void Reset_Sound_Manager(SoundManagerStorage &manager, AudioFrameState &frame)
{
    Clear_Sound_Manager(manager, frame);
    leaf_ha::Reset_Object_D4CF0(&manager);
}
namespace
{
struct PrimaryStorage;
PrimaryStorage *existing = nullptr;
struct PrimaryStorage
{
    SoundManagerStorage Value{};
    AudioFrameState *Audio = nullptr;
    bool Constructed = false;
    void Destroy()
    {
        if (Constructed)
        {
            Clear_Sound_Manager(Value, *Audio);
            Destroy_Sound_Manager_Storage(&Value);
            Value = {};
            Constructed = false;
        }
    }
    ~PrimaryStorage()
    {
        Destroy();
        existing = nullptr;
    }
};
PrimaryStorage &Storage()
{
    static PrimaryStorage state;
    return state;
}
} // namespace
SoundManagerStorage &Primary_Sound_Manager()
{
    // Establish dependency destruction order before creating the owning static.
    auto &frame = Primary_Audio();
    (void)Sound_References();
    auto &state = Storage();
    existing = &state;
    if (!state.Constructed)
    {
        Initialize_Sound_Manager_Storage(&state.Value);
        state.Audio = &frame;
        state.Constructed = true;
    }
    return state.Value;
}
void Drain_Primary_Sound_Playback(AudioFrameState &frame)
{
    if (existing && existing->Constructed && existing->Audio == &frame)
        Drain_Active_SFX(existing->Value, frame);
}
void Reset_Primary_Sound_Manager()
{
    if (existing && existing->Constructed)
        Reset_Sound_Manager(existing->Value, *existing->Audio);
}
void Destroy_Primary_Sound_Manager()
{
    if (existing)
        existing->Destroy();
}
} // namespace audio
namespace leaf
{
std::int32_t Initialize_Sound_Globals_NK()
{
    (void)audio::Primary_Sound_Manager();
    return 0;
}
void Destroy_Environment_Globals_ADD() { audio::Destroy_Primary_Sound_Manager(); }
void Clear_Sound_Manager_TI(void *self)
{
    audio::Clear_Sound_Manager(*static_cast<audio::SoundManagerStorage *>(self),
                               audio::Primary_Audio());
}
} // namespace leaf
REIMPL_REPLACE(0x140017520, leaf::Initialize_Sound_Globals_NK);
REIMPL_REPLACE(0x1407ef350, leaf::Destroy_Environment_Globals_ADD);
REIMPL_REPLACE(0x1402d7060, leaf::Clear_Sound_Manager_TI);
