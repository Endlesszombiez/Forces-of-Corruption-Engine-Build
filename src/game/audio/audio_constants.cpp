#include "game/audio/audio_constants.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>
#include <new>
namespace audio
{
namespace
{
constexpr AudioConstantProperty properties[] = {
    {"Audio_Galactic_3D_Saturation_Distance_Mod", 0x8, 0, 0x30, 0},
    {"Audio_Space_3D_Saturation_Distance_Mod", 0x8, 0, 0x34, 0},
    {"Audio_Land_3D_Saturation_Distance_Mod", 0x8, 0, 0x38, 0},
    {"Audio_Galactic_3D_Rolloff_Distance_Mod", 0x8, 0, 0x3c, 0},
    {"Audio_Space_3D_Rolloff_Distance_Mod", 0x8, 0, 0x40, 0},
    {"Audio_Land_3D_Rolloff_Distance_Mod", 0x8, 0, 0x44, 0},
    {"Audio_Galactic_3D_Listener_Z_Pullback_Dist", 0x8, 0, 0x48, 0},
    {"Audio_Space_3D_Listener_Z_Pullback_Dist", 0x8, 0, 0x4c, 0},
    {"Audio_Land_3D_Listener_Z_Pullback_Dist", 0x8, 0, 0x50, 0},
    {"SFXEvent_Planet_Capture_Bonus_Reward", 0x1f, 0, 0x58, 0},
    {"SFXEvent_GUI_Negative_Feedback", 0x1f, 0, 0x68, 0},
    {"SFXEvent_Planet_Revealed", 0x1f, 0, 0x78, 0},
    {"SFXEvent_MP_Give_Teammate_Credits", 0x1f, 0, 0x88, 0},
    {"Music_Land_Battle_To_Ambient_Peace_Seconds", 0x8, 0, 0x98, 0},
    {"Music_Space_Battle_To_Ambient_Peace_Seconds", 0x8, 0, 0x9c, 0},
    {"Telekinesis_SFXEvent_Loop", 0x1f, 0, 0x118, 0},
    {"Telekinesis_SFXEvent_Damage", 0x1f, 0, 0x128, 0},
    {"Telekinesis_SFXEvent_Slam", 0x1f, 0, 0x138, 0},
    {"MSS_3D_Provider_Name", 0x3f, 0, 0x1a8, 0},
    {"SFXEvent_Command_Bar_Attack", 0x1f, 0, 0x148, 0},
    {"SFXEvent_Command_Bar_Attack_Move", 0x1f, 0, 0x158, 0},
    {"SFXEvent_Command_Bar_Move", 0x1f, 0, 0x168, 0},
    {"SFXEvent_Command_Bar_Waypoint", 0x1f, 0, 0x178, 0},
    {"SFXEvent_Command_Bar_Stop", 0x1f, 0, 0x188, 0},
    {"SFXEvent_Command_Bar_Guard", 0x1f, 0, 0x198, 0},
    {"Delay_Between_Space_Base_Attack_Announcement_Seconds", 0x8, 0, 0x1c0, 0},
    {"Delay_Between_Land_Base_Attack_Announcement_Seconds", 0x8, 0, 0x1c4, 0},
    {"Music_Event_Battle_Load_Screen", 0x21, 0, 0xa0, 0},
    {"Music_Event_Battle_End_Summary_Screen_Win", 0x21, 0, 0xc8, 0},
    {"Music_Event_Battle_End_Summary_Screen_Lose", 0x21, 0, 0xf0, 0},
    {"Default_MSS_DIG_DS_FRAGMENT_CNT", 0x5, 0, 0x1c8, 0},
    {"Default_MSS_DIG_DS_MIX_FRAGMENT_CNT", 0x5, 0, 0x1cc, 0},
    {"Sustained_IO_MSS_DIG_DS_FRAGMENT_CNT", 0x5, 0, 0x1d0, 0},
    {"Sustained_IO_MSS_DIG_DS_MIX_FRAGMENT_CNT", 0x5, 0, 0x1d4, 0},
    {"Test_Disable_Weapon_Fire_SFX", 0x0, 0, 0x1d8, 0},
};
static_assert(std::size(properties) == Audio_Constant_Property_Count);
static_assert(sizeof(AudioConstantProperty) == 0x20 && sizeof(AudioConstantPropertyIndex) == 8);
std::uint32_t Hash(std::string_view name)
{
    std::string text(name);
    foundation::Uppercase(text.data());
    return leaf::crc32_bytes_Entry(text.c_str(),
                                   static_cast<std::uint32_t>(std::strlen(text.c_str())), 0);
}
const auto &Hashes()
{
    static const auto hashes = []
    {
        std::array<std::uint32_t, Audio_Constant_Property_Count> result{};
        for (unsigned i = 0; i < result.size(); ++i)
            result[i] = Hash(properties[i].Name);
        return result;
    }();
    return hashes;
}
void Append_Provider(AudioProviderNames &names, std::string_view text)
{
    // Match strcpy's first-NUL view, with a defined result for a lone quote.
    if (text.size() >= 8192)
        return;
    text = text.substr(0, text.find('\0'));
    if (text.size() < 2 || text.front() != '"' || text.back() != '"')
        return;
    std::string value(text.substr(1, text.size() - 2));
    if (names.ActiveCount >= names.VectorMax)
    {
        const auto capacity = static_cast<unsigned>(names.VectorMax);
        foundation::set_string_vector_capacity(names.Storage(),
                                               capacity + (std::max)(capacity / 10, 10u), 0, 1);
    }
    // Match the existing vector cleanup allocator, including deterministic failure gates.
    leaf::Assign_String_TA(names.Vector + names.ActiveCount, value.data(), value.size());
    ++names.ActiveCount;
}
struct OwnedDocument
{
    engine_xml::Document Value;
    ~OwnedDocument() { engine_xml::Clear(Value); }
};
struct PrimaryOwner
{
    alignas(AudioConstants) unsigned char Storage[sizeof(AudioConstants)]{};
    bool Live = false;
    AudioConstants &Get()
    {
        if (!Live)
        {
            new (Storage) AudioConstants;
            Live = true;
        }
        return *reinterpret_cast<AudioConstants *>(Storage);
    }
    void Destroy()
    {
        if (Live)
        {
            Live = false;
            reinterpret_cast<AudioConstants *>(Storage)->~AudioConstants();
        }
    }
    ~PrimaryOwner() { Destroy(); }
};
PrimaryOwner &Owner()
{
    // Registries must outlive every embedded reference, including automatic exit.
    Sound_References();
    Music_References();
    static PrimaryOwner owner;
    return owner;
}
} // namespace
AudioProviderNames::~AudioProviderNames() { foundation::clear_string_vector(Storage()); }
AudioConstants::AudioConstants() : Timestamp(0) { Reset_Audio_Constants(*this); }
AudioConstants::~AudioConstants() { Reset_Audio_Constants(*this); }
void Reset_Audio_Constants(AudioConstants &self)
{
    self.Enabled = 0;
    for (unsigned i = 0; i < 9; ++i)
        self.Distance[i] = i < 6 ? 1.0f : 0.0f;
    self.MusicTransitions[0] = self.MusicTransitions[1] = 15.0f;
    foundation::clear_string_vector(self.Providers.Storage());
    self.DisableWeaponFireSfx = 0;
    self.ServicePreferences[0] = 96;
    self.ServicePreferences[1] = 8;
    self.ServicePreferences[2] = self.ServicePreferences[3] = 125;
}
AudioConstants &Primary_Audio_Constants() { return Owner().Get(); }
void Initialize_Audio_Constants() { (void)Primary_Audio_Constants(); }
std::string &Audio_Constants_Filename()
{
    static std::string filename = ".\\Data\\XML\\Audio.xml";
    return filename;
}
void Initialize_Audio_Constants_Filename()
{
    Audio_Constants_Filename() = ".\\Data\\XML\\Audio.xml";
}
void Destroy_Audio_Constants_Filename()
{
    std::string empty;
    Audio_Constants_Filename().swap(empty);
}
void Destroy_Primary_Audio_Constants() { Owner().Destroy(); }
float Audio_Listener_Pullback(const AudioConstants &self, unsigned mode, std::uint8_t paused)
{
    return paused == 1 ? 0.0f : self.Distance[6 + mode];
}
const AudioConstantProperty *Audio_Constant_Properties() noexcept { return properties; }
AudioConstantPropertyIndex *Build_Audio_Constant_Property_Index()
{
    auto *result = static_cast<AudioConstantPropertyIndex *>(game_stl::Allocate_Bytes(
        sizeof(AudioConstantPropertyIndex) * Audio_Constant_Property_Count));
    try
    {
        for (unsigned i = 0; i < Audio_Constant_Property_Count; ++i)
            result[i] = {Hashes()[i], i};
        std::sort(result, result + Audio_Constant_Property_Count,
                  [](auto a, auto b) { return a.Hash < b.Hash; });
        return result;
    }
    catch (...)
    {
        game_stl::Deallocate_Bytes(result, sizeof(AudioConstantPropertyIndex) *
                                               Audio_Constant_Property_Count);
        throw;
    }
}
bool Assign_Audio_Constant(AudioConstants &self, std::string_view key, std::string_view value)
{
    if (key.empty())
        return false;
    if (value.empty())
        return true;
    const auto hash = Hash(key);
    const AudioConstantProperty *property = nullptr;
    for (unsigned i = 0; i < Audio_Constant_Property_Count; ++i)
        if (Hashes()[i] == hash)
        {
            property = properties + i;
            break;
        }
    if (!property)
        return false;
    auto *target = reinterpret_cast<unsigned char *>(&self) + property->Offset;
    const std::string text(value);
    switch (property->Kind)
    {
    case 8:
    {
        const float n = static_cast<float>(std::atof(text.c_str()));
        std::memcpy(target, &n, sizeof n);
        break;
    }
    case 5:
    {
        const auto n = foundation::Parse_Integer(text.c_str());
        std::memcpy(target, &n, sizeof n);
        break;
    }
    case 0:
        *target =
            text == "1" || text[0] == 'Y' || text[0] == 'y' || text[0] == 'T' || text[0] == 't';
        break;
    case 0x1f:
        Set_SFX_Reference_Name(target, text);
        break;
    case 0x21:
        *reinterpret_cast<std::string *>(target) = text;
        break;
    case 0x3f:
        Append_Provider(self.Providers, value);
        break;
    }
    return true;
}
void Parse_Audio_Constants(AudioConstants &self, engine_xml::Document &doc)
{
    // Iterative preorder visits exactly the selected subtree without borrowing global depth.
    auto *root = doc.Selected;
    if (!root)
        return;
    auto *node = root;
    for (;;)
    {
        const std::string_view key = node->Name ? node->Name : "",
                               value = node->Text ? node->Text : "";
        if (!value.empty())
        {
            if (value == "TBD")
                Debug_Printf(
                    "Warning: AudioConstantsClass::Parse_Database_Entry() - key %s value is TBD.\n",
                    node->Name);
            else if (!Assign_Audio_Constant(self, key, value))
                Debug_Printf("Warning: AudioConstantsClass::Parse_Database_Entry() - Unprocessed "
                             "entry '%s'.\n",
                             node->Name);
        }
        if (node->Children.ActiveCount)
        {
            node = node->Children.Vector[0];
            continue;
        }
        while (node != root && node->SiblingIndex + 1 >= node->Parent->Children.ActiveCount)
            node = node->Parent;
        if (node == root)
            return;
        node = node->Parent->Children.Vector[node->SiblingIndex + 1];
    }
}
bool Load_Audio_Constants(AudioConstants &self, const std::string &filename)
{
    self.Timestamp = 0;
    Reset_Audio_Constants(self);
    OwnedDocument document;
    if (engine_xml::Load(document.Value, filename, true))
    {
        Debug_Printf("Error - can't open XML file %s\n", filename.c_str());
        Debug_Printf("Error: Can't create database data from file %s\n", filename.c_str());
        return false;
    }
    FileClass file(filename.c_str());
    if (file.Open(0, false))
    {
        self.Timestamp = file.Get_Date_Time();
        file.Close();
    }
    do
    {
        Parse_Audio_Constants(self, document.Value);
    } while (!engine_xml::Next(&document.Value));
    self.Enabled = 1;
    if (&self.Filename != &filename)
        self.Filename = filename;
    return true;
}
void Reload_Audio_Constants(AudioConstants &self)
{
    if (!self.Enabled)
        return;
    FileClass file(self.Filename.c_str());
    if (!file.Open(0, false))
        return;
    const auto timestamp = file.Get_Date_Time();
    file.Close();
    if (timestamp != self.Timestamp)
    {
        Debug_Printf("AudioConstants: reloading %s\n", self.Filename.c_str());
        Load_Audio_Constants(self, self.Filename);
    }
    else
        Debug_Printf("AudioConstants: unchanged %s\n", self.Filename.c_str());
}
} // namespace audio
REIMPL_REPLACE(0x1400187d0, audio::Initialize_Audio_Constants);
REIMPL_REPLACE(0x1400121e0, audio::Initialize_Audio_Constants_Filename);
REIMPL_REPLACE(0x1407e6be0, audio::Destroy_Audio_Constants_Filename);
namespace
{
std::uint64_t Dispatch_Audio_Constants(void *, std::uint64_t key, std::uint64_t value,
                                       std::uint64_t target, std::uint64_t, bool)
{
    return audio::Assign_Audio_Constant(*reinterpret_cast<audio::AudioConstants *>(target),
                                        *reinterpret_cast<const std::string *>(key),
                                        *reinterpret_cast<const std::string *>(value));
}
} // namespace
REIMPL_REPLACE(0x140517d10, Dispatch_Audio_Constants);
