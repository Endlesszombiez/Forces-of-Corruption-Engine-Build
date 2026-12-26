#include "verbose_log.hpp"
#include "game/application/development_session.hpp"
#include "game/profile/enhancements.hpp"
#include <cstdarg>
#include <cstdio>

namespace engine::verbose {
namespace {
// Retain one append-only handle until process exit, even across Off/On. This
// also lets crash handlers and late writers use it without a game mutex.
HANDLE file = INVALID_HANDLE_VALUE;

struct Preserve_Errors {
    DWORD Win = GetLastError();
    int C = errno;
    unsigned long Dos = 0;
    Preserve_Errors() noexcept { _get_doserrno(&Dos); }
    ~Preserve_Errors() { _set_doserrno(Dos); errno = C; SetLastError(Win); }
};

bool Open() {
    const auto directory = development::Current().Root / "logs";
    SYSTEMTIME t;
    GetSystemTime(&t);
    for (unsigned i = 0; i < 100; ++i) {
        wchar_t name[96];
        swprintf_s(name, L"verbose-%04u%02u%02uT%02u%02u%02u.%03uZ-%lu-%02u.log",
            t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds,
            GetCurrentProcessId(), i);
        file = CreateFileW((directory / name).c_str(), FILE_APPEND_DATA, FILE_SHARE_READ,
                           nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file != INVALID_HANDLE_VALUE) return true;
        if (GetLastError() != ERROR_FILE_EXISTS) break;
    }
    return false;
}
}

void Configure() noexcept {
    Preserve_Errors restore;
    if (!enhancements::Enabled(enhancements::Feature::Verbose_Logging)) {
        if (Enabled()) {
            Log("session", "logging disabled");
            active.store(false, std::memory_order_release);
        }
        return;
    }
    if (file == INVALID_HANDLE_VALUE) {
        try {
            if (!Open()) {
                OutputDebugStringA("EngineFork could not create the verbose log.\n");
                return;
            }
        } catch (...) {
            OutputDebugStringA("EngineFork could not prepare the verbose log path.\n");
            return;
        }
    }
    active.store(true, std::memory_order_release);
    Log("session", "settings applied pid=%lu installed=%d background=%d UI scale preference=%d%%",
        GetCurrentProcessId(), development::Current().Installed, development::Background(),
        enhancements::Applied().ScalePercent);
    for (const auto& entry : enhancements::Catalog)
        if (entry.Available) Log("settings", "%s=%d", entry.Key, enhancements::Enabled(entry.Id));
}

void Debug_Event(const char* function, unsigned line, const char* pattern) noexcept {
    // Bound bursts from per-object diagnostics independently on each thread.
    static thread_local ULONGLONG until = 0;
    static thread_local unsigned count = 0;
    static thread_local unsigned repeats = 0;
    static thread_local char last[384]{};
    Preserve_Errors restore;
    const auto now = GetTickCount64();
    if (now >= until) {
        until = now + 1000;
        count = 0;
        last[0] = 0;
    }
    if (count > 200) return;
    // Strip the MSVC argument list. It can be longer than the message.
    const char* end = std::strchr(function, '(');
    const int length = int(end ? end - function : std::strlen(function));
    char event[1536];
    const int size = std::snprintf(event, sizeof event, "%.*s L%u | %s", length, function, line, pattern);
    if (size < 0) return;
    if (size_t(size) < sizeof last && !std::strcmp(event, last)) {
        // Sample a long run at powers of two so the last event before a
        // crash remains identifiable without writing one line per object.
        ++repeats;
        if (repeats & (repeats - 1)) return;
    } else {
        repeats = 1;
        if (size_t(size) < sizeof last) std::memcpy(last, event, size + 1);
        else last[0] = 0;
    }
    if (++count == 201) Log("debug", "event limit reached for this second");
    else if (repeats > 1) Log("debug", "x%u %s", repeats, event);
    else Log("debug", "%s", event);
}

void Log(const char* channel, const char* format, ...) noexcept {
    if (!Enabled()) return;
    Preserve_Errors restore;
    SYSTEMTIME t;
    GetSystemTime(&t);
    char line[2048];
    const int prefix = std::snprintf(line, sizeof line, "%02u:%02u:%02u.%03uZ [%lu] [%s] ",
        t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, GetCurrentThreadId(), channel);
    if (prefix < 0 || prefix >= 256) return;
    va_list args;
    va_start(args, format);
    const int length = std::vsnprintf(line + prefix, sizeof line - prefix - 2, format, args);
    va_end(args);
    if (length < 0) return;
    size_t end = prefix + static_cast<size_t>(length);
    if (end >= sizeof line - 2) {
        end = sizeof line - 3;
        std::memcpy(line + end - 11, "[truncated]", 11);
    }
    while (end > size_t(prefix) && (line[end-1] == '\r' || line[end-1] == '\n')) --end;
    if (end == size_t(prefix)) return;
    for (size_t i = prefix; i < end; ++i)
        if (line[i] == '\r' || line[i] == '\n') line[i] = ' ';
    line[end++] = '\r';
    line[end++] = '\n';
    // One OS-cached write per record. No file opens, heap queues, engine I/O
    // callbacks or synchronous disk flushes in the log path.
    DWORD written;
    if (!WriteFile(file, line, DWORD(end), &written, nullptr) || written != end) {
        active.store(false, std::memory_order_release);
        OutputDebugStringA("EngineFork verbose log write failed. Logging suspended.\n");
    }
}
}
