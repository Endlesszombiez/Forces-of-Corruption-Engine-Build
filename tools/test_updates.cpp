// Standalone release checks. Never execute the game or initialize Steam here.
#include "game/application/release_version.hpp"
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

using namespace engine::updates;
constexpr auto current = Version(L"v1.9.12");
static_assert(Version(L"v0.0.1") == 1);
static_assert(Version(L"v65535.65535.65535") == 0xffffffffffffULL);
static_assert(Version(L"v1.10.0") > current && current > Version(L"v1.9.2"));
static_assert(Version(L"v2.0.0") > Version(L"v1.65535.65535"));
static_assert(!Version(L"v1.2") && !Version(L"v1.2.3.4") && !Version(L"v1.2.3-beta"));
static_assert(!Version(L"1.2.3") && !Version(L"v1.2.03") && !Version(L"v1..3"));
static_assert(!Version(L"v65536.0.0") && !Version(L"v0.0.0") && !Version(L"v1.2.3?x"));
static_assert(!Newer_Release(L"https://example.org/releases/tag/v2.0.0", current));
#define RELEASE L"https://github.com/Endlesszombiez/Forces-of-Corruption-Engine-Build/releases/tag/"
static_assert(Newer_Release(RELEASE L"v1.10.0", current) == Version(L"v1.10.0"));
static_assert(!Newer_Release(RELEASE L"v1.9.12", current));
static_assert(!Newer_Release(RELEASE L"v1.8.20", current));
static_assert(!Newer_Release(RELEASE L"v2.0.0/extra", current));

// ICO entries end with a file offset. RT_GROUP_ICON entries instead name
// an RT_ICON resource. Verify the actual pixels for both window icon IDs.
bool Matches_Icon(HMODULE module, int id, const std::vector<char>& icon) {
    const auto group = FindResourceW(module, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(14));
    constexpr unsigned count = 3;
    if (!group || SizeofResource(module, group) != 6 + count * 14 || icon.size() < 6 + count * 16)
        return false;
    auto data = static_cast<const char*>(LockResource(LoadResource(module, group)));
    if (!data || std::memcmp(data, icon.data(), 6) != 0) return false;
    for (unsigned i = 0; i < count; ++i) {
        auto entry = icon.data() + 6 + 16 * i;
        auto embedded = data + 6 + 14 * i;
        if (std::memcmp(entry, embedded, 12) != 0) return false;
        DWORD offset, length;
        WORD resource;
        std::memcpy(&length, entry + 8, sizeof length);
        std::memcpy(&offset, entry + 12, sizeof offset);
        std::memcpy(&resource, embedded + 12, sizeof resource);
        const auto frame = FindResourceW(module, MAKEINTRESOURCEW(resource), MAKEINTRESOURCEW(3));
        if (!frame || !length || offset > icon.size() || length > icon.size() - offset ||
            SizeofResource(module, frame) != length) return false;
        auto pixels = LockResource(LoadResource(module, frame));
        if (!pixels || std::memcmp(pixels, icon.data() + offset, length) != 0) return false;
    }
    return true;
}

int wmain(int argc, wchar_t** argv) {
    if (argc != 2) return 1;
    auto module = LoadLibraryExW(argv[1], nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!module || !FindResourceW(module, MAKEINTRESOURCEW(1), MAKEINTRESOURCEW(16))) return 2;
    std::ifstream file("dependencies/StarWarsG.ico", std::ios::binary);
    const std::vector<char> icon(std::istreambuf_iterator<char>{file}, {});
    for (int id : {131, 132}) {
        if (!Matches_Icon(module, id, icon)) {
            std::fprintf(stderr, "FoC icon missing or mismatched in group %d\n", id);
            return 4;
        }
    }
    for (int id = 40120; id <= 40123; ++id) {
        if (FindResourceW(module, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10))) {
            std::fprintf(stderr, "Private font resource %d in release\n", id);
            return 3;
        }
    }
    FreeLibrary(module);
    std::puts("Version comparisons, icons and release resources passed.");
}
