#include "core/hook.hpp"
#include "core/import_table.hpp"

#include <windows.h>

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_set>

namespace reimpl {
namespace {

Replacement* g_head = nullptr;
SelfTest* g_selftests = nullptr;
CRITICAL_SECTION g_log_lock;
bool g_log_ready = false;

}  // namespace

std::wstring game_path(const wchar_t* file) {
    wchar_t path[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring result(path, n);
    result.resize(result.find_last_of(L"\\/") + 1);
    return result + file;
}

namespace {

// Jump stubs live within rel32 range of the image so each patched entry
// needs only a 5-byte jmp. Slot layout (32 bytes):
//   +0  F0 48 FF 05 rel32   lock inc qword [counter]
//   +8  FF 25 00000000      jmp qword [rip]
//   +14 dq target
//   +24 dq counter
constexpr std::size_t kSlot = 32;
unsigned char* g_stubs = nullptr;
std::size_t g_stub_used = 0;
std::size_t g_stub_size = 0;

unsigned char* allocate_stub() {
    if (!g_stubs || g_stub_used + kSlot > g_stub_size) {
        SYSTEM_INFO info;
        GetSystemInfo(&info);
        const std::uintptr_t granularity = info.dwAllocationGranularity;
        const std::size_t size = 0x10000;
        for (std::uintptr_t candidate = (image_base() - size) & ~(granularity - 1);
             candidate > image_base() - 0x7ff00000; candidate -= granularity) {
            if (void* p = VirtualAlloc(reinterpret_cast<void*>(candidate), size,
                                       MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE)) {
                g_stubs = static_cast<unsigned char*>(p);
                g_stub_used = 0;
                g_stub_size = size;
                break;
            }
        }
        if (!g_stubs) return nullptr;
    }
    unsigned char* slot = g_stubs + g_stub_used;
    g_stub_used += kSlot;
    return slot;
}

bool patch(Replacement& r) {
    auto* entry = at<unsigned char>(r.va);
    unsigned char* stub = allocate_stub();
    if (!stub) return false;
    const unsigned char code[14] = {0xF0, 0x48, 0xFF, 0x05, 0x10, 0, 0, 0,  // counter at +24
                                    0xFF, 0x25, 0,    0,    0,    0};
    std::memcpy(stub, code, sizeof(code));
    std::memcpy(stub + 14, &r.target, 8);
    std::memset(stub + 22, 0xCC, 2);
    std::memset(stub + 24, 0, 8);
    r.calls = reinterpret_cast<volatile std::uint64_t*>(stub + 24);

    const auto rel = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(stub)) -
                     static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(entry) + 5);
    if (rel < INT32_MIN || rel > INT32_MAX) return false;
    DWORD old;
    if (!VirtualProtect(entry, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    entry[0] = 0xE9;
    const auto rel32 = static_cast<std::int32_t>(rel);
    std::memcpy(entry + 1, &rel32, 4);
    VirtualProtect(entry, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), entry, 5);
    return true;
}

struct Config {
    bool disable_all = false;
    std::unordered_set<std::uintptr_t> disabled;
    std::string selftest;
    int selftest_delay = 30;
    std::string record, replay;
    bool synthetic_input = false;
    bool unattended_offscreen = false;
};

// reimpl.ini beside the executable: "disable_all=1" or "disable=0x140215a30"
// lines; '#' starts a comment. Used to bisect a misbehaving replacement.
// "record=<file>" / "replay=<file>" / "synthetic_input=1": see core/input_record.cpp.
Config read_config() {
    Config config;
    FILE* f = _wfopen(game_path(L"reimpl.ini").c_str(), L"r");
    if (!f) return config;
    char line[256];
    while (std::fgets(line, sizeof line, f)) {
        if (char* hash = std::strchr(line, '#')) *hash = 0;
        if (std::strncmp(line, "disable_all=", 12) == 0)
            config.disable_all = std::atoi(line + 12) != 0;
        else if (std::strncmp(line, "disable=", 8) == 0)
            config.disabled.insert(std::strtoull(line + 8, nullptr, 0));
        else if (std::strncmp(line, "selftest=", 9) == 0)
            config.selftest.assign(line + 9, std::strcspn(line + 9, " \t\r\n"));
        else if (std::strncmp(line, "selftest_delay=", 15) == 0)
            config.selftest_delay = std::atoi(line + 15);
        else if (std::strncmp(line, "record=", 7) == 0)
            config.record.assign(line + 7, std::strcspn(line + 7, "\r\n"));
        else if (std::strncmp(line, "replay=", 7) == 0)
            config.replay.assign(line + 7, std::strcspn(line + 7, "\r\n"));
        else if (std::strncmp(line, "synthetic_input=", 16) == 0)
            config.synthetic_input = std::atoi(line + 16) != 0;
        else if (std::strncmp(line, "unattended_offscreen=", 21) == 0)
            config.unattended_offscreen = std::atoi(line + 21) != 0;
    }
    std::fclose(f);
    return config;
}

bool identity_matches() {
    auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image_base());
    auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(image_base() + dos->e_lfanew);
    if (nt->FileHeader.TimeDateStamp != kExpectedTimeDateStamp) {
        log("refusing to patch: TimeDateStamp %u, expected %u", nt->FileHeader.TimeDateStamp,
            kExpectedTimeDateStamp);
        return false;
    }
    return true;
}

// Decodes an MSVC vcall thunk (mov rax,[rcx]; jmp [rax+disp]) to its vtable
// slot, following incremental-link jump stubs. Returns -1 for anything else,
// i.e. a non-virtual member.
int vcall_slot(const void* code) {
    auto* p = static_cast<const unsigned char*>(code);
    for (int hops = 0; hops < 4 && p[0] == 0xE9; ++hops) {  // jmp rel32
        std::int32_t rel;
        std::memcpy(&rel, p + 1, 4);
        p += 5 + rel;
    }
    if (!(p[0] == 0x48 && p[1] == 0x8B && p[2] == 0x01)) return -1;  // mov rax,[rcx]
    p += 3;
    if (p[0] == 0x48) ++p;  // optional REX.W on the jump
    if (p[0] != 0xFF) return -1;
    switch (p[1]) {
        case 0x20: return 0;          // jmp [rax]
        case 0x60: return p[2] / 8;   // jmp [rax+disp8]
        case 0xA0: {                  // jmp [rax+disp32]
            std::int32_t disp;
            std::memcpy(&disp, p + 2, 4);
            return disp / 8;
        }
        default: return -1;
    }
}

// Every registered virtual method must sit in the same slot of our compiled
// vtable as its original does in the game's vtable; otherwise virtual calls
// made by recovered code reach the wrong function.
bool vtables_match() {
    int checked = 0, bad = 0;
    for (Replacement* r = g_head; r; r = r->next) {
        if (!r->vtable_va || !r->member) continue;
        const int slot = vcall_slot(r->member);
        if (slot < 0) continue;
        ++checked;
        const auto original = at<const std::uintptr_t>(r->vtable_va)[slot];
        const auto expected = reinterpret_cast<std::uintptr_t>(at<void>(r->va));
        if (original != expected) {
            ++bad;
            log("VTABLE MISMATCH %s: compiled slot %d, but original vtable %llx slot %d is %llx, not %llx",
                r->name, slot, static_cast<unsigned long long>(r->vtable_va), slot,
                static_cast<unsigned long long>(original - image_base() + kPreferredBase),
                static_cast<unsigned long long>(r->va));
        }
    }
    log("vtable check: %d virtual methods, %d mismatches", checked, bad);
    return bad == 0;
}

DWORD WINAPI counter_thread(void*) {
    for (;;) {
        Sleep(5000);
        dump_counters();
    }
}

struct SelfTestStart {
    SelfTest* test;
    int delay_seconds;
};

DWORD WINAPI selftest_thread(void* parameter) {
    auto* start = static_cast<SelfTestStart*>(parameter);
    Sleep(static_cast<DWORD>(start->delay_seconds) * 1000);
    log("selftest %s: start", start->test->name);
    start->test->run();
    log("selftest %s: done", start->test->name);
    delete start;
    return 0;
}

}  // namespace

SelfTestRegistrar::SelfTestRegistrar(SelfTest& entry) noexcept {
    entry.next = g_selftests;
    g_selftests = &entry;
}


Registrar::Registrar(Replacement& entry) noexcept {
    entry.next = g_head;
    g_head = &entry;
}

Replacement* replacements() noexcept { return g_head; }

void log(const char* format, ...) noexcept {
    if (!g_log_ready) {
        InitializeCriticalSection(&g_log_lock);
        g_log_ready = true;
    }
    EnterCriticalSection(&g_log_lock);
    if (FILE* f = _wfopen(game_path(L"reimpl.log").c_str(), L"a")) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        std::fprintf(f, "[%02u:%02u:%02u.%03u] ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
        va_list args;
        va_start(args, format);
        std::vfprintf(f, format, args);
        va_end(args);
        std::fputc('\n', f);
        std::fclose(f);
    }
    LeaveCriticalSection(&g_log_lock);
}

void dump_counters() noexcept {
    const std::wstring path = game_path(L"reimpl_counters.tsv");
    const std::wstring temp = path + L".tmp";
    FILE* f = _wfopen(temp.c_str(), L"w");
    if (!f) return;
    std::fprintf(f, "address\tname\tinstalled\tcalls\n");
    for (Replacement* r = g_head; r; r = r->next)
        std::fprintf(f, "%llx\t%s\t%d\t%llu\n", static_cast<unsigned long long>(r->va), r->name,
                     r->calls != nullptr, r->calls ? static_cast<unsigned long long>(*r->calls) : 0ull);
    std::fclose(f);
    MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

void install_all() noexcept {
    log("reimpl loaded; image base %p", reinterpret_cast<void*>(image_base()));
    if (!identity_matches()) return;
    if (!vtables_match()) {
        log("refusing to patch: recovered class layouts disagree with the original vtables");
        return;
    }
    resolve_host_imports();
    const Config config = read_config();
    // Before disable_all, so an all-original run can replay a recording too.
    install_input_record(config.record, config.replay, config.synthetic_input, config.unattended_offscreen);
    if (config.disable_all) {
        log("disable_all set; running original code only");
        return;
    }
    int installed = 0, skipped = 0, failed = 0;
    for (Replacement* r = g_head; r; r = r->next) {
        if (config.disabled.count(r->va)) {
            ++skipped;
            continue;
        }
        if (patch(*r)) {
            ++installed;
        } else {
            ++failed;
            log("FAILED to patch %llx %s", static_cast<unsigned long long>(r->va), r->name);
        }
    }
    log("replacements installed=%d disabled=%d failed=%d", installed, skipped, failed);
    if (HANDLE t = CreateThread(nullptr, 0, counter_thread, nullptr, 0, nullptr)) CloseHandle(t);
    if (!config.selftest.empty()) {
        SelfTest* test = g_selftests;
        while (test && config.selftest != test->name) test = test->next;
        if (!test) {
            log("selftest %s: not found", config.selftest.c_str());
        } else if (HANDLE t = CreateThread(nullptr, 0, selftest_thread,
                                           new SelfTestStart{test, config.selftest_delay}, 0, nullptr)) {
            CloseHandle(t);
        }
    }
}

}  // namespace reimpl
