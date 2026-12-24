#pragma once
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <string>
namespace engine::build
{
struct Record
{
    char Marker[0x60];
    char Author[0x40];
    std::uint32_t Major, Minor, Build;
    FILETIME Timestamp;
};
static_assert(offsetof(Record, Author) == 0x60);
static_assert(offsetof(Record, Major) == 0xa0);
static_assert(offsetof(Record, Timestamp) == 0xac);
static_assert(sizeof(Record) == 0xb4);
const Record &Default_Record() noexcept;
class State
{
  public:
    // Borrowed source contract: caller keeps the complete record alive. Null
    // selects native fallback data. Changing source does not invalidate caches.
    void Set_Source(const Record *source) noexcept { Source_ = source; }
    const Record *Source() const noexcept { return Source_; }
    const Record &Effective_Source() const noexcept;
    void Ensure_Source() noexcept;
    void Bind_Fields() noexcept;
    std::uint32_t Major() noexcept;
    std::uint32_t Minor() noexcept;
    std::uint32_t Build() noexcept;
    const char *Author() const noexcept;
    char *Version();
    char *Timestamp(std::uint8_t time_only, std::uint8_t date_only);
    const char *Description();
    void Release_Description() noexcept;

  private:
    const Record *Source_ = nullptr;
    const std::uint32_t *Major_ = nullptr, *Minor_ = nullptr, *Build_ = nullptr;
    char Version_[0x80]{};
    char Timestamp_[0x100]{};
    std::string Description_;
    bool Version_Ready_ = false, Description_Ready_ = false;
};
State &Current();
// Exact original startup copy:51 bytes, with no appended NUL or tail writes.
void Copy_Startup_Identifier(char (&destination)[0x50]) noexcept;
} // namespace engine::build
