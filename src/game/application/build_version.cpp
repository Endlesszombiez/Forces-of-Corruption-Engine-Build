#include "game/application/build_version.hpp"
#include <array>
#include <bit>
#include <cstdio>
#include <cstring>
#include <stdexcept>
namespace engine::build
{
namespace
{
// Exact shipped fallback record, including reserved author-region bytes.
constexpr std::array<std::uint8_t, 0xb4> Default_Bytes{
    0x7b, 0x30, 0x46, 0x43, 0x30, 0x46, 0x38, 0x42, 0x44, 0x2d, 0x36, 0x44, 0x43, 0x35, 0x2d,
    0x34, 0x38, 0x66, 0x61, 0x2d, 0x42, 0x38, 0x46, 0x42, 0x2d, 0x37, 0x42, 0x37, 0x42, 0x37,
    0x42, 0x38, 0x32, 0x41, 0x46, 0x42, 0x31, 0x7d, 0x20, 0x49, 0x6e, 0x73, 0x65, 0x72, 0x74,
    0x20, 0x76, 0x65, 0x72, 0x73, 0x69, 0x6f, 0x6e, 0x20, 0x6e, 0x75, 0x6d, 0x62, 0x65, 0x72,
    0x20, 0x68, 0x65, 0x72, 0x65, 0x2e, 0x2e, 0x2e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x61, 0x75, 0x74, 0x6f, 0x62, 0x75, 0x69, 0x6c, 0x64,
    0x00, 0x76, 0x6e, 0xd0, 0xfe, 0x19, 0x00, 0x0c, 0x26, 0x6c, 0x6e, 0x08, 0x00, 0x00, 0x00,
    0xe5, 0xa9, 0x6c, 0x6e, 0x1b, 0xaa, 0x6c, 0x6e, 0x83, 0x53, 0x53, 0x3e, 0x08, 0xc1, 0xb8,
    0x01, 0x70, 0x4d, 0x81, 0x77, 0x00, 0x00, 0x00, 0x00, 0x20, 0xb7, 0x56, 0x00, 0xa4, 0xfe,
    0x19, 0x00, 0xff, 0xff, 0xff, 0xff, 0x00, 0xff, 0x19, 0x00, 0x01, 0x00, 0x00, 0x00, 0x79,
    0x00, 0x00, 0x00, 0xc0, 0x1c, 0x0d, 0x00, 0xfa, 0x2c, 0xbc, 0xde, 0x46, 0x16, 0xdb, 0x01,
};
constexpr Record Default = std::bit_cast<Record>(Default_Bytes);
constexpr char Startup_Identifier[] = "952F41D039DB4507A84B40488E76722E 0123456789ABCDEIPA";
static_assert(sizeof(Startup_Identifier) - 1 == 0x33);
} // namespace
const Record &Default_Record() noexcept { return Default; }
State &Current()
{
    static State state;
    return state;
}
const Record &State::Effective_Source() const noexcept { return Source_ ? *Source_ : Default; }
void State::Ensure_Source() noexcept
{
    if (!Source_)
        Source_ = &Default;
}
void State::Bind_Fields() noexcept
{
    const auto &record = Effective_Source();
    Major_ = &record.Major;
    Minor_ = &record.Minor;
    Build_ = &record.Build;
}
std::uint32_t State::Major() noexcept
{
    Bind_Fields();
    return *Major_;
}
std::uint32_t State::Minor() noexcept
{
    Bind_Fields();
    return *Minor_;
}
std::uint32_t State::Build() noexcept
{
    Bind_Fields();
    return *Build_;
}
const char *State::Author() const noexcept { return Effective_Source().Author; }
char *State::Version()
{
    if (!Version_Ready_)
    {
        Version_Ready_ = true;
        const auto build = Build(), minor = Minor(), major = Major();
        sprintf_s(Version_, "%d.%02d.%03d", std::bit_cast<std::int32_t>(major),
                  std::bit_cast<std::int32_t>(minor), std::bit_cast<std::int32_t>(build));
    }
    return Version_;
}
char *State::Timestamp(std::uint8_t time_only, std::uint8_t date_only)
{
    SYSTEMTIME time;
    if (!FileTimeToSystemTime(&Effective_Source().Timestamp, &time))
        return Timestamp_;
    if (time_only)
        sprintf_s(Timestamp_, "%02d:%02d:%02d", int(time.wHour), int(time.wMinute),
                  int(time.wSecond));
    else if (date_only)
        sprintf_s(Timestamp_, "%d-%d-%d", int(time.wMonth), int(time.wDay), int(time.wYear));
    else
        sprintf_s(Timestamp_, "%d-%d-%d - %02d:%02d:%02d", int(time.wMonth), int(time.wDay),
                  int(time.wYear), int(time.wHour), int(time.wMinute), int(time.wSecond));
    return Timestamp_;
}
const char *State::Description()
{
    if (!Description_Ready_)
    {
        // Recovered one-time flag precedes formatting, including allocation failure.
        Description_Ready_ = true;
        const auto *timestamp = Timestamp(0, 0);
        const auto &record = Effective_Source();
        constexpr char format[] = "V%u.%u Build #%u by %s on %s";
        const int count = std::snprintf(nullptr, 0, format, record.Major, record.Minor,
                                        record.Build, record.Author, timestamp);
        if (count < 0)
            throw std::runtime_error("Cannot format build description");
        Description_.resize(static_cast<std::size_t>(count));
        std::snprintf(Description_.data(), Description_.size() + 1, format, record.Major,
                      record.Minor, record.Build, record.Author, timestamp);
    }
    return Description_.c_str();
}
void State::Release_Description() noexcept { std::string{}.swap(Description_); }
void Copy_Startup_Identifier(char (&destination)[0x50]) noexcept
{
    std::memcpy(destination, Startup_Identifier, sizeof(Startup_Identifier) - 1);
}
} // namespace engine::build
