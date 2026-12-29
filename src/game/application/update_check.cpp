#include "update_check.hpp"
#include "release_version.hpp"
#include <windows.h>
#include <winhttp.h>
#include <shellapi.h>
#include <objbase.h>
#include <atomic>
#include <cwchar>
#include <memory>

namespace engine::updates {
namespace {
constexpr auto Current = Version(FOC_VERSION_TAG);
static_assert(Current || std::wstring_view(FOC_VERSION_TAG) == L"v0.0.0");
constinit std::atomic<std::uint64_t> available{0};
using Handle = std::unique_ptr<void, decltype(&WinHttpCloseHandle)>;

// Workers borrow no game state. Exit never joins a pending DNS or HTTP call.
void CALLBACK Check(PTP_CALLBACK_INSTANCE, void*) noexcept {
    Handle session(WinHttpOpen(L"EngineFork-FoC", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        nullptr, nullptr, 0), WinHttpCloseHandle);
    if (!session || !WinHttpSetTimeouts(session.get(), 2500, 2500, 2500, 3500)) return;
    Handle connection(WinHttpConnect(session.get(), L"github.com", INTERNET_DEFAULT_HTTPS_PORT, 0),
        WinHttpCloseHandle);
    if (!connection) return;
    Handle request(WinHttpOpenRequest(connection.get(), L"HEAD",
        L"/Endlesszombiez/Forces-of-Corruption-Engine-Build/releases/latest",
        nullptr, nullptr, nullptr, WINHTTP_FLAG_SECURE), WinHttpCloseHandle);
    // GitHub redirects /latest to the published tag. Never follow the redirect,
    // send credentials or download a release body.
    DWORD disabled = WINHTTP_DISABLE_REDIRECTS | WINHTTP_DISABLE_COOKIES | WINHTTP_DISABLE_AUTHENTICATION;
    if (!request || !WinHttpSetOption(request.get(), WINHTTP_OPTION_DISABLE_FEATURE, &disabled, sizeof disabled)
        || !WinHttpSendRequest(request.get(), nullptr, 0, nullptr, 0, 0, 0)
        || !WinHttpReceiveResponse(request.get(), nullptr)) return;
    DWORD status = 0, size = sizeof status;
    if (!WinHttpQueryHeaders(request.get(), WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        nullptr, &status, &size, nullptr) || status != 302) return;
    wchar_t location[192]{};
    size = sizeof location;
    if (WinHttpQueryHeaders(request.get(), WINHTTP_QUERY_LOCATION, nullptr, location, &size, nullptr))
        available.store(Newer_Release({location, size / sizeof(wchar_t)}, Current), std::memory_order_relaxed);
}

void CALLBACK Browse(PTP_CALLBACK_INSTANCE, void*) noexcept {
    const auto v = Available();
    if (!v) return;
    wchar_t url[192];
    swprintf_s(url, L"%lsv%u.%u.%u", Release_Base, unsigned(v >> 32), unsigned(v >> 16 & 65535), unsigned(v & 65535));
    const auto com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    ShellExecuteW(nullptr, L"open", url, nullptr, nullptr, SW_SHOWNORMAL);
    if (SUCCEEDED(com)) CoUninitialize();
}
}

void Start_Check() noexcept { TrySubmitThreadpoolCallback(Check, nullptr, nullptr); }
std::uint64_t Available() noexcept { return available.load(std::memory_order_relaxed); }
void Open_Release() noexcept { TrySubmitThreadpoolCallback(Browse, nullptr, nullptr); }
}
