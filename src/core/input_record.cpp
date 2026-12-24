#include "game/application/runtime.hpp"
// Input record and replay, for reproducing a manual test.
//
// reimpl.ini "record=<file>" logs everything the game's main thread reads
// from the outside world: input messages (mouse, keyboard) and the polled
// input and clock functions (GetCursorInfo, GetAsyncKeyState, GetKeyState,
// timeGetTime, QueryPerformanceCounter). "replay=<file>" feeds the same
// values back, ignores live input, and keeps SetCursorPos/ClipCursor from
// taking the real cursor, so a recorded session can be rerun unattended
// (and bisected with disable= lines).
//
// All of it goes through the executable's import table, which both original
// and recovered code call through, so patching the slots covers both.
//
// Events are tagged with a tick: the number of times the main loop
// (Run_Game, 0x14005d990, original or recovered) has drained its message
// queue. Loading screens pump messages in their own loops and do not
// advance it, so a slower replay (page heap, a bisection build) stays
// aligned with the recording. Within a tick, polled values are consumed in
// call order; extra calls in the replay fall back to live values (clocks
// continue monotonically from the last replayed value), and recorded calls
// the replay did not make are skipped when the tick ends.
//
// "synthetic_input=1" is for scripted runs (run.ps1 -Skirmish/-Galactic)
// while someone uses the PC: the game sees only input messages that carry
// the synthetic mark (posted by the scripts), its cursor is the position of the
// last such mouse message, polled keys read as up, SetCursorPos and
// ClipCursor do nothing, and the game does not pause in the background. The
// window never activates itself or captures the mouse (ShowWindow and
// SetWindowPos without activation; SetCapture, ReleaseCapture and
// SetForegroundWindow do nothing). run.ps1 also turns the hardware cursor
// off for these runs: Update_Hardware_Cursor_OZ moves the real cursor to the
// game's cursor every frame (IDirect3DDevice9::SetCursorPosition).
// Combine record= with synthetic_input=1 to record only scripted input
// under the same unattended policy. Real mouse and keyboard input never
// reaches it. Replays get the same
// window treatment, and once a replay has finished the game still sees no
// live input (only marked messages) and keeps the last replayed cursor.
#include "core/hook.hpp"

#include <windows.h>
#include <intrin.h>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

namespace reimpl {
namespace {

// Import table slots of StarWarsG.exe.
constexpr Import kPeekMessageA = Import::USER32_PeekMessageA;
constexpr Import kSetCursorPos = Import::USER32_SetCursorPos;
constexpr Import kClipCursor = Import::USER32_ClipCursor;
constexpr Import kGetCursorInfo = Import::USER32_GetCursorInfo;
constexpr Import kGetAsyncKeyState = Import::USER32_GetAsyncKeyState;
constexpr Import kGetKeyState = Import::USER32_GetKeyState;
constexpr Import kTimeGetTime = Import::WINMM_timeGetTime;
constexpr Import kQueryPerformanceCounter = Import::KERNEL32_QueryPerformanceCounter;
constexpr Import kMessageBoxA = Import::USER32_MessageBoxA;
constexpr Import kCreateWindowExA = Import::USER32_CreateWindowExA;
constexpr Import kShowWindow = Import::USER32_ShowWindow;
constexpr Import kMoveWindow = Import::USER32_MoveWindow;
constexpr Import kSetWindowPos = Import::USER32_SetWindowPos;
constexpr Import kSetCapture = Import::USER32_SetCapture;
constexpr Import kReleaseCapture = Import::USER32_ReleaseCapture;
constexpr Import kSetForegroundWindow = Import::USER32_SetForegroundWindow;
constexpr std::uintptr_t kRunGame = 0x14005d990;
constexpr std::uintptr_t kNeverPauseInBackground = 0x140b31208;  // byte, read by Main_Window_Procedure

enum Kind : std::uint16_t {
    kMessage = 1,     // a = message | time << 32, b = wParam, c = lParam, d = client x | y << 32
    kCursorInfo = 2,  // a = return value, b = flags, d = client x | y << 32
    kAsyncKey = 3,    // a = key, b = result
    kKeyState = 4,    // a = key, b = result
    kTime = 5,        // a = timeGetTime
    kCounter = 6,     // a = QueryPerformanceCounter
    kKinds = 7,
};

struct Event {
    std::uint32_t tick;
    std::uint16_t kind;
    std::uint16_t pad;
    std::uint64_t a, b, c, d;
};
static_assert(sizeof(Event) == 40);

constexpr char kMagic[8] = {'F', 'O', 'C', 'R', 'E', 'C', '0', '1'};

enum class Mode { off, record, replay, synthetic };
Mode g_mode = Mode::off;
bool g_record_synthetic = false;  // record only scripted input, with unattended policy
bool g_offscreen = false;
HHOOK g_activation_hook = nullptr;
DWORD g_main = 0;
std::uint32_t g_tick = 0;
std::uintptr_t g_run_game[2] = {};  // original entry, recovered entry

using PeekFn = BOOL(WINAPI*)(LPMSG, HWND, UINT, UINT, UINT);
using SetCursorPosFn = BOOL(WINAPI*)(int, int);
using ClipCursorFn = BOOL(WINAPI*)(const RECT*);
using GetCursorInfoFn = BOOL(WINAPI*)(PCURSORINFO);
using KeyFn = SHORT(WINAPI*)(int);
using TimeFn = DWORD(WINAPI*)();
using CounterFn = BOOL(WINAPI*)(LARGE_INTEGER*);
using MessageBoxFn = decltype(&MessageBoxA);
using CreateWindowFn = decltype(&CreateWindowExA);
using ShowWindowFn = BOOL(WINAPI*)(HWND, int);
using MoveWindowFn = decltype(&MoveWindow);
using SetWindowPosFn = BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);
using SetCaptureFn = HWND(WINAPI*)(HWND);
using ReleaseCaptureFn = BOOL(WINAPI*)();
using SetForegroundWindowFn = BOOL(WINAPI*)(HWND);
PeekFn real_peek;
SetCursorPosFn real_set_cursor_pos;
ClipCursorFn real_clip_cursor;
GetCursorInfoFn real_get_cursor_info;
KeyFn real_async_key, real_key_state;
TimeFn real_time;
CounterFn real_counter;
MessageBoxFn real_message_box;
CreateWindowFn real_create_window;
ShowWindowFn real_show_window;
MoveWindowFn real_move_window;
SetWindowPosFn real_set_window_pos;
SetCaptureFn real_set_capture;
ReleaseCaptureFn real_release_capture;
SetForegroundWindowFn real_set_foreground_window;

// Recording.
FILE* g_out = nullptr;
std::vector<Event> g_pending;

// Replay: messages in order, polled values per kind.
std::vector<Event> g_messages;
std::size_t g_next_message = 0;
std::vector<Event> g_polled[kKinds];
std::size_t g_next_polled[kKinds] = {};
std::uint32_t g_last_tick = 0;
bool g_finished = false;
bool g_diverged = false;
// Clock continuation: last value handed out and the live value at that time.
std::uint64_t g_time_last = 0, g_time_live = 0;
std::uint64_t g_counter_last = 0, g_counter_live = 0;

// Synthetic input: the mark on posted messages (mouse: wParam, an unused MK_
// bit; keys: lParam, a reserved bit) and the last posted cursor position.
constexpr WPARAM kSyntheticMouseMark = 0x4000;
constexpr LPARAM kSyntheticKeyMark = 0x10000000;
POINT g_synthetic_cursor = {};

// Replay: the last replayed cursor (client coordinates) and flags.
POINT g_replay_cursor = {};
DWORD g_replay_cursor_flags = CURSOR_SHOWING;

bool on_main() noexcept { return GetCurrentThreadId() == g_main; }

bool is_input(UINT message) noexcept {
    return (message >= WM_KEYFIRST && message <= WM_KEYLAST) ||
           (message >= WM_MOUSEFIRST && message <= WM_MOUSELAST) || message == WM_INPUT;
}

BOOL CALLBACK find_window(HWND window, LPARAM result) {
    if (!IsWindowVisible(window) || GetWindow(window, GW_OWNER)) return TRUE;
    *reinterpret_cast<HWND*>(result) = window;
    return FALSE;
}

// The game's top-level window (owned by the main thread).
HWND game_window() noexcept {
    static HWND window = nullptr;
    if (!window || !IsWindow(window)) {
        window = nullptr;
        EnumThreadWindows(g_main, find_window, reinterpret_cast<LPARAM>(&window));
    }
    return window;
}

std::uint64_t pack_point(POINT p) noexcept {
    return static_cast<std::uint32_t>(p.x) | static_cast<std::uint64_t>(static_cast<std::uint32_t>(p.y)) << 32;
}

POINT unpack_point(std::uint64_t v) noexcept {
    return POINT{static_cast<LONG>(static_cast<std::int32_t>(v)), static_cast<LONG>(static_cast<std::int32_t>(v >> 32))};
}

// Screen coordinates are stored relative to the game window's client area,
// so a windowed replay may sit anywhere on the screen.
POINT to_client(POINT p) noexcept {
    if (HWND w = game_window()) ScreenToClient(w, &p);
    return p;
}

POINT to_screen(POINT p) noexcept {
    if (HWND w = game_window()) ClientToScreen(w, &p);
    return p;
}

void put(Kind kind, std::uint64_t a, std::uint64_t b = 0, std::uint64_t c = 0, std::uint64_t d = 0) {
    g_pending.push_back(Event{g_tick, kind, 0, a, b, c, d});
}

void flush() noexcept {
    if (!g_out || g_pending.empty()) return;
    std::fwrite(g_pending.data(), sizeof(Event), g_pending.size(), g_out);
    std::fflush(g_out);
    g_pending.clear();
}

void diverge(const char* what, std::uint64_t expected, std::uint64_t actual) {
    if (g_diverged) return;
    g_diverged = true;
    log("replay: first divergence at tick %u: %s expected %llx, got %llx", g_tick, what,
        static_cast<unsigned long long>(expected), static_cast<unsigned long long>(actual));
}

// The next recorded value of a polled kind for the current tick, or null
// when the recording made no further such call in this tick.
const Event* next_polled(Kind kind) noexcept {
    auto& list = g_polled[kind];
    auto& next = g_next_polled[kind];
    while (next < list.size() && list[next].tick < g_tick) ++next;  // the recording made more calls
    if (next < list.size() && list[next].tick == g_tick) return &list[next++];
    return nullptr;
}

// Whether the main-loop function contains this return address. Separated
// (chained) code chunks are followed to their primary function entry.
bool from_main_loop(void* return_address) noexcept {
    DWORD64 base = 0;
    auto* entry = RtlLookupFunctionEntry(reinterpret_cast<DWORD64>(return_address), &base, nullptr);
    for (int hops = 0; entry && hops < 8; ++hops) {
        auto* info = reinterpret_cast<const std::uint8_t*>(base + entry->UnwindData);
        if (!(info[0] >> 3 & UNW_FLAG_CHAININFO)) break;
        const std::uint8_t codes = info[2];
        entry = reinterpret_cast<PRUNTIME_FUNCTION>(const_cast<std::uint8_t*>(info) + 4 + ((codes + 1) & ~1) * 2);
    }
    if (!entry) return false;
    const auto begin = static_cast<std::uintptr_t>(base + entry->BeginAddress);
    return begin == g_run_game[0] || begin == g_run_game[1];
}

void end_tick() {
    ++g_tick;
    if (g_mode == Mode::record) {
        flush();
    } else if (!g_finished && g_tick > g_last_tick) {
        g_finished = true;
        log("replay: finished at tick %u%s", g_tick, g_diverged ? " (diverged earlier)" : "");
    }
}

// Synthetic input: pass marked input (unmarked), drop the rest.
BOOL synthetic_peek(LPMSG message, HWND window, UINT first, UINT last, UINT flags) {
    for (;;) {
        const BOOL got = real_peek(message, window, first, last, flags);
        if (!got || !is_input(message->message)) return got;
        const bool mouse = message->message >= WM_MOUSEFIRST && message->message <= WM_MOUSELAST;
        if (mouse && (message->wParam & kSyntheticMouseMark)) {
            message->wParam &= ~kSyntheticMouseMark;
            if (message->message != WM_MOUSEWHEEL && message->message != WM_MOUSEHWHEEL) {
                g_synthetic_cursor = POINT{static_cast<short>(LOWORD(message->lParam)),
                                           static_cast<short>(HIWORD(message->lParam))};
            }
            message->pt = to_screen(g_synthetic_cursor);
            return got;
        }
        if (!mouse && message->message != WM_INPUT && (message->lParam & kSyntheticKeyMark)) {
            message->lParam &= ~kSyntheticKeyMark;
            return got;
        }
        if (!(flags & PM_REMOVE)) {
            // A peek that leaves real input queued: take it out and look again.
            MSG drop;
            real_peek(&drop, window, message->message, message->message, PM_REMOVE);
        }
    }
}

BOOL WINAPI peek_hook(LPMSG message, HWND window, UINT first, UINT last, UINT flags) {
    if (!on_main()) return real_peek(message, window, first, last, flags);
    // A finished replay keeps live input out too: the run is still unattended.
    if (g_mode == Mode::synthetic || (g_mode == Mode::replay && g_finished))
        return synthetic_peek(message, window, first, last, flags);
    const bool main_loop = from_main_loop(_ReturnAddress());
    if (g_record_synthetic) {
        const BOOL got = synthetic_peek(message, window, first, last, flags);
        if (!got && main_loop) end_tick();
        else if (got && (flags & PM_REMOVE) && is_input(message->message))
            put(kMessage, message->message | static_cast<std::uint64_t>(message->time) << 32, message->wParam,
                static_cast<std::uint64_t>(message->lParam), pack_point(to_client(message->pt)));
        return got;
    }
    if (g_mode == Mode::replay && !g_finished) {
        // Recorded input for this tick first, in the main loop only (loading
        // pumps would otherwise deliver it early).
        if (main_loop && g_next_message < g_messages.size() && g_messages[g_next_message].tick <= g_tick) {
            const Event& e = g_messages[g_next_message];
            if (flags & PM_REMOVE) ++g_next_message;
            *message = MSG{};
            message->hwnd = game_window();
            message->message = static_cast<UINT>(e.a);
            message->time = static_cast<DWORD>(e.a >> 32);
            message->wParam = static_cast<WPARAM>(e.b);
            message->lParam = static_cast<LPARAM>(e.c);
            message->pt = to_screen(unpack_point(e.d));
            return TRUE;
        }
        for (;;) {
            const BOOL got = real_peek(message, window, first, last, flags);
            if (!got) break;
            if (!is_input(message->message)) return got;
            // A non-removing caller must not receive live input either.
            if (!(flags & PM_REMOVE)) {
                MSG drop;
                real_peek(&drop, window, message->message, message->message, PM_REMOVE);
            }
        }
        if (main_loop) end_tick();
        return FALSE;
    }
    const BOOL got = real_peek(message, window, first, last, flags);
    if (!got) {
        if (main_loop) end_tick();
        return got;
    }
    if (g_mode == Mode::record && (flags & PM_REMOVE) && is_input(message->message)) {
        put(kMessage, message->message | static_cast<std::uint64_t>(message->time) << 32, message->wParam,
            static_cast<std::uint64_t>(message->lParam), pack_point(to_client(message->pt)));
    }
    return got;
}

BOOL WINAPI get_cursor_info_hook(PCURSORINFO info) {
    const BOOL result = real_get_cursor_info(info);
    if (!on_main() || g_mode == Mode::off) return result;
    if (g_mode == Mode::synthetic || g_record_synthetic) {
        info->flags = CURSOR_SHOWING;
        info->ptScreenPos = to_screen(g_synthetic_cursor);
        if (g_record_synthetic) put(kCursorInfo, TRUE, info->flags, 0, pack_point(g_synthetic_cursor));
        return TRUE;
    }
    if (g_mode == Mode::record) {
        put(kCursorInfo, static_cast<std::uint64_t>(result), info->flags, 0, pack_point(to_client(info->ptScreenPos)));
        return result;
    }
    if (const Event* e = next_polled(kCursorInfo)) {
        // The cursor handle is live: handles differ between runs.
        g_replay_cursor = unpack_point(e->d);
        g_replay_cursor_flags = static_cast<DWORD>(e->b);
        info->flags = g_replay_cursor_flags;
        info->ptScreenPos = to_screen(g_replay_cursor);
        return static_cast<BOOL>(e->a);
    } else {
        // No recorded call (an extra call, or the replay has finished): the
        // last replayed cursor, never the user's.
        info->flags = g_replay_cursor_flags;
        info->ptScreenPos = to_screen(g_replay_cursor);
        return TRUE;
    }
}

SHORT key_hook(Kind kind, KeyFn real, int key) {
    if (on_main() && (g_mode == Mode::synthetic || g_record_synthetic)) {
        if (g_record_synthetic) put(kind, static_cast<std::uint64_t>(key), 0);
        return 0;  // the user's keys are not the game's
    }
    const SHORT result = on_main() && g_mode == Mode::replay ? 0 : real(key);
    if (!on_main() || g_mode == Mode::off) return result;
    if (g_mode == Mode::record) {
        put(kind, static_cast<std::uint64_t>(key), static_cast<std::uint16_t>(result));
    } else if (const Event* e = next_polled(kind)) {
        if (e->a == static_cast<std::uint64_t>(key)) return static_cast<SHORT>(e->b);
        diverge(kind == kAsyncKey ? "GetAsyncKeyState key" : "GetKeyState key", e->a, static_cast<std::uint64_t>(key));
        return 0;  // no key down: live keys must not leak into a replay
    } else if (g_mode == Mode::replay) {
        return 0;
    }
    return result;
}

SHORT WINAPI async_key_hook(int key) { return key_hook(kAsyncKey, real_async_key, key); }
SHORT WINAPI key_state_hook(int key) { return key_hook(kKeyState, real_key_state, key); }

// Replayed clock: the recorded value, kept monotonic; with no recorded value
// for this call, the last value handed out plus the live time since then.
std::uint64_t replay_clock(Kind kind, std::uint64_t live, std::uint64_t& last, std::uint64_t& live_at_last) {
    std::uint64_t value;
    if (const Event* e = next_polled(kind)) {
        value = e->a > last ? e->a : last;
    } else {
        value = last + (live > live_at_last ? live - live_at_last : 0);
    }
    last = value;
    live_at_last = live;
    return value;
}

DWORD WINAPI time_hook() {
    const DWORD live = real_time();
    if (!on_main() || g_mode == Mode::off || g_mode == Mode::synthetic) return live;
    if (g_mode == Mode::record) {
        put(kTime, live);
        return live;
    }
    return static_cast<DWORD>(replay_clock(kTime, live, g_time_last, g_time_live));
}

BOOL WINAPI counter_hook(LARGE_INTEGER* counter) {
    const BOOL result = real_counter(counter);
    if (!on_main() || g_mode == Mode::off || g_mode == Mode::synthetic) return result;
    const auto live = static_cast<std::uint64_t>(counter->QuadPart);
    if (g_mode == Mode::record) {
        put(kCounter, live);
    } else {
        counter->QuadPart = static_cast<LONGLONG>(replay_clock(kCounter, live, g_counter_last, g_counter_live));
    }
    return result;
}

// A replay (also once finished) or synthetic input owns the cursor; the real
// one stays with the user.
bool owns_cursor() noexcept { return g_mode == Mode::synthetic || g_mode == Mode::replay || g_record_synthetic; }

BOOL WINAPI set_cursor_pos_hook(int x, int y) { return owns_cursor() ? TRUE : real_set_cursor_pos(x, y); }

BOOL WINAPI clip_cursor_hook(const RECT* rect) { return owns_cursor() ? TRUE : real_clip_cursor(rect); }

// Synthetic input and replays: the window never takes focus or the mouse
// from the user, and never raises itself above the user's windows (run.ps1
// keeps it at the bottom of the z-order).
int WINAPI message_box_hook(HWND, LPCSTR text, LPCSTR caption, UINT type) {
    // Startup errors must be logged instead of opening an activating modal UI.
    log("unattended: suppressed dialog [%s] %s", caption ? caption : "", text ? text : "");
    switch (type & MB_TYPEMASK) {
    case MB_OK: return IDOK;
    case MB_YESNO: return IDNO;
    case MB_ABORTRETRYIGNORE: return IDABORT;
    default: return IDCANCEL;
    }
}

LRESULT CALLBACK activation_hook(int code, WPARAM wparam, LPARAM lparam) {
    // A thread CBT hook runs before activation/focus, including requests from
    // D3D and other DLLs whose USER32 calls bypass the executable's IAT.
    if (code == HCBT_ACTIVATE) return 1;
    return CallNextHookEx(g_activation_hook, code, wparam, lparam);
}

void constrain_window_size(DWORD style, DWORD extended, BOOL menu, int& width, int& height) {
    RECT bounds{0, 0, 1280, 720};
    if (!AdjustWindowRectEx(&bounds, style, menu, extended)) return;
    const int maximum_width = bounds.right - bounds.left;
    const int maximum_height = bounds.bottom - bounds.top;
    if (width <= 0 || width > maximum_width) width = maximum_width;
    if (height <= 0 || height > maximum_height) height = maximum_height;
}

HWND WINAPI create_window_hook(DWORD extended, LPCSTR cls, LPCSTR title, DWORD style,
                               int x, int y, int width, int height, HWND parent,
                               HMENU menu, HINSTANCE instance, LPVOID parameter) {
    // Install after DllMain, on the window's thread, before creating any UI.
    if (!g_activation_hook) {
        g_activation_hook = SetWindowsHookExW(WH_CBT, activation_hook, nullptr, GetCurrentThreadId());
        if (!g_activation_hook) {
            log("unattended: cannot block activation (error %lu); refusing to create a window", GetLastError());
            return nullptr;
        }
    }
    // ShowWindow alone does not cover activation during creation or by D3D.
    // Create top-level windows hidden, put them behind other applications,
    // then show without activation. Child controls keep their normal styles.
    if (style & WS_CHILD)
        return real_create_window(extended, cls, title, style, x, y, width, height, parent, menu, instance, parameter);
    constrain_window_size(style, extended, menu != nullptr, width, height);
    const bool visible = (style & WS_VISIBLE) != 0;
    if (g_offscreen) { x = -32000; y = -32000; }
    HWND window = real_create_window((extended | WS_EX_NOACTIVATE) & ~WS_EX_TOPMOST,
                                    cls, title, style & ~WS_VISIBLE, x, y, width, height,
                                    parent, menu, instance, parameter);
    if (window)
        real_set_window_pos(window, HWND_BOTTOM, 0, 0, 0, 0,
                            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | (visible ? SWP_SHOWWINDOW : 0));
    return window;
}

BOOL WINAPI show_window_hook(HWND window, int command) {
    // SW_RESTORE and SW_SHOWDEFAULT can activate too. Never let an unattended
    // show request activate, maximize, or move the window above other apps.
    if (command != SW_HIDE) command = SW_SHOWNOACTIVATE;
    real_set_window_pos(window, HWND_BOTTOM, g_offscreen ? -32000 : 0, g_offscreen ? -32000 : 0, 0, 0,
                        SWP_NOSIZE | SWP_NOACTIVATE | (g_offscreen ? 0 : SWP_NOMOVE));
    return real_show_window(window, command);
}

BOOL WINAPI move_window_hook(HWND window, int x, int y, int width, int height, BOOL repaint) {
    const auto style = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
    if (!(style & WS_CHILD)) {
        constrain_window_size(style, static_cast<DWORD>(GetWindowLongPtrW(window, GWL_EXSTYLE)), GetMenu(window) != nullptr, width, height);
        if (g_offscreen) { x = -32000; y = -32000; }
    }
    return real_move_window(window, x, y, width, height, repaint);
}

BOOL WINAPI set_window_pos_hook(HWND window, HWND after, int x, int y, int width, int height, UINT flags) {
    // NOZORDER would also suppress HWND_NOTOPMOST, leaving a D3D-promoted
    // window on top. Explicitly demote it on every request instead.
    (void)after;
    const auto style = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
    if (!(style & WS_CHILD) && !(flags & SWP_NOSIZE))
        constrain_window_size(style, static_cast<DWORD>(GetWindowLongPtrW(window, GWL_EXSTYLE)), GetMenu(window) != nullptr, width, height);
    if (g_offscreen) { x = -32000; y = -32000; flags &= ~SWP_NOMOVE; }
    return real_set_window_pos(window, HWND_BOTTOM, x, y, width, height, (flags | SWP_NOACTIVATE) & ~SWP_NOZORDER);
}

HWND WINAPI set_capture_hook(HWND) { return nullptr; }
BOOL WINAPI release_capture_hook() { return TRUE; }
BOOL WINAPI set_foreground_window_hook(HWND) { return TRUE; }

template <class Fn>
void hook_import(Import import, Fn hook, Fn& real) {
    auto* slot = at<Fn>(import);
    real = *slot;
    DWORD old;
    VirtualProtect(slot, sizeof(Fn), PAGE_READWRITE, &old);
    *slot = hook;
    VirtualProtect(slot, sizeof(Fn), old, &old);
}

std::wstring input_path(const std::string& file) {
    const std::wstring wide(file.begin(), file.end());
    return std::filesystem::path(wide).is_absolute() ? wide : game_path(wide.c_str());
}

bool load_replay(const std::wstring& path) {
    FILE* f = _wfopen(path.c_str(), L"rb");
    if (!f) return false;
    char magic[sizeof kMagic];
    bool ok = std::fread(magic, 1, sizeof magic, f) == sizeof magic && std::memcmp(magic, kMagic, sizeof magic) == 0;
    Event e;
    std::size_t count = 0;
    while (ok && std::fread(&e, sizeof e, 1, f) == 1) {
        ++count;
        if (e.kind == kMessage) {
            g_messages.push_back(e);
        } else if (e.kind > kMessage && e.kind < kKinds) {
            g_polled[e.kind].push_back(e);
        }
        if (e.tick > g_last_tick) g_last_tick = e.tick;
    }
    std::fclose(f);
    if (ok) log("replay: %zu events, %zu input messages, %u ticks", count, g_messages.size(), g_last_tick);
    return ok;
}

}  // namespace

void install_input_record(const std::string& record, const std::string& replay, bool synthetic, bool offscreen) noexcept {
    if (record.empty() && replay.empty() && !synthetic) return;
    g_offscreen = offscreen;
    g_record_synthetic = !record.empty() && synthetic;
    g_main = GetCurrentThreadId();  // DllMain runs on the main thread
    g_run_game[0] = reinterpret_cast<std::uintptr_t>(at<void>(kRunGame));
    for (Replacement* r = replacements(); r; r = r->next) {
        if (r->va != kRunGame) continue;
        auto* p = static_cast<const unsigned char*>(r->target);
        for (int hops = 0; hops < 4 && p[0] == 0xE9; ++hops) {  // incremental-link jump stubs
            std::int32_t rel;
            std::memcpy(&rel, p + 1, 4);
            p += 5 + rel;
        }
        g_run_game[1] = reinterpret_cast<std::uintptr_t>(p);
    }
    if (record.empty() || g_record_synthetic) {
        // The window procedure pauses the game on WM_ACTIVATEAPP(FALSE) unless
        // this flag is set (nothing in the game sets it). Replays and scripted
        // runs sit in the background, so keep them running.
        engine::application::Current().Never_Pause_In_Background = 1;
    }
    if (record.empty() && replay.empty()) {
        g_mode = Mode::synthetic;
        log("synthetic input: only marked messages reach the game");
    }
    const std::wstring path = record.empty() && replay.empty() ? std::wstring() : input_path(record.empty() ? replay : record);
    if (g_mode == Mode::synthetic) {
        // nothing to open
    } else if (!replay.empty()) {
        if (!load_replay(path)) {
            log("replay: cannot read %s; stopping before window creation", replay.c_str());
            TerminateProcess(GetCurrentProcess(), ERROR_OPEN_FAILED);
            return;
        }
        g_mode = Mode::replay;
    } else {
        g_out = _wfopen(path.c_str(), L"wb");
        if (!g_out) {
            log("record: cannot write %s", record.c_str());
            if (g_record_synthetic) TerminateProcess(GetCurrentProcess(), ERROR_OPEN_FAILED);
            return;
        }
        std::fwrite(kMagic, 1, sizeof kMagic, g_out);
        std::fflush(g_out);
        g_pending.reserve(1 << 16);
        g_mode = Mode::record;
        log("record: writing %s%s", record.c_str(), g_record_synthetic ? " (synthetic input only)" : "");
    }
    hook_import(kPeekMessageA, PeekFn{peek_hook}, real_peek);
    hook_import(kGetCursorInfo, GetCursorInfoFn{get_cursor_info_hook}, real_get_cursor_info);
    hook_import(kGetAsyncKeyState, KeyFn{async_key_hook}, real_async_key);
    hook_import(kGetKeyState, KeyFn{key_state_hook}, real_key_state);
    hook_import(kTimeGetTime, TimeFn{time_hook}, real_time);
    hook_import(kQueryPerformanceCounter, CounterFn{counter_hook}, real_counter);
    hook_import(kSetCursorPos, SetCursorPosFn{set_cursor_pos_hook}, real_set_cursor_pos);
    hook_import(kClipCursor, ClipCursorFn{clip_cursor_hook}, real_clip_cursor);
    if (g_mode != Mode::record || g_record_synthetic) {
        log("unattended window policy: offscreen=%d, activation blocked at creation", g_offscreen ? 1 : 0);
        hook_import(kMessageBoxA, MessageBoxFn{message_box_hook}, real_message_box);
        hook_import(kCreateWindowExA, CreateWindowFn{create_window_hook}, real_create_window);
        hook_import(kShowWindow, ShowWindowFn{show_window_hook}, real_show_window);
        hook_import(kMoveWindow, MoveWindowFn{move_window_hook}, real_move_window);
        hook_import(kSetWindowPos, SetWindowPosFn{set_window_pos_hook}, real_set_window_pos);
        hook_import(kSetCapture, SetCaptureFn{set_capture_hook}, real_set_capture);
        hook_import(kReleaseCapture, ReleaseCaptureFn{release_capture_hook}, real_release_capture);
        hook_import(kSetForegroundWindow, SetForegroundWindowFn{set_foreground_window_hook}, real_set_foreground_window);
    }
}

void finish_input_record() noexcept {
    if (g_activation_hook) { UnhookWindowsHookEx(g_activation_hook); g_activation_hook = nullptr; }
    if (g_mode == Mode::record) {
        flush();
        log("record: %u ticks", g_tick);
    }
}

}  // namespace reimpl
