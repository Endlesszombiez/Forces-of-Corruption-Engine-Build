#pragma once
#include "game/io/archive_manager.hpp"
#include <windows.h>
#include <string_view>
#include <span>

namespace engine_io {
// Search results are snapshots: later mount/unmount operations cannot invalidate
// the cursor. Results follow file-open precedence and omit dot entries.
void* Find_First(ArchiveManagerClass&, const char* pattern, WIN32_FIND_DATAA*);
// Explicit roots let native middleware retain its own initialized root list.
void* Find_First_With_Roots(ArchiveManagerClass&, const char*, WIN32_FIND_DATAA*,
                            std::span<const std::string> priority, std::span<const std::string> fallback);
bool Find_Next(ArchiveManagerClass*, void* search, WIN32_FIND_DATAA*);
bool Close_Search(void*, void* search);
void* Destroy_Search(void* search, std::uint64_t flags);
bool Wildcard_Match(std::string_view pattern, std::string_view filename) noexcept;

enum class ManifestState { Loaded, Missing, Invalid };
enum class MountState { Mounted, AlreadyMounted, Unavailable, RolledBack };
struct MountResult {
    std::string Path;
    MountState State = MountState::Unavailable;
    std::int32_t Id = -1;
};
struct ManifestResult {
    std::string Path;
    ManifestState State = ManifestState::Missing;
    std::string Error;
    std::vector<MountResult> Entries;
};
// Parse completely before mounting. An allocation exception rolls back this
// call's mounts; missing/unavailable archives are reported independently.
ManifestResult Load_Manifest(ArchiveManagerClass&, const std::string& root,
                             const std::string& manifest = "Data\\MegaFiles.xml",
                             std::uint32_t mode = 0);
struct ContentResult {
    bool Success = false;
    std::vector<ManifestResult> Manifests;
    std::vector<MountResult> Patches;
};
// Base manifest + Patch/Patch2/64Patch, then local manifest + the same patches.
// Missing optional archives are recorded. Malformed manifests roll back all new
// mounts. Existing mounts are never cleared by this operation.
ContentResult Initialize_Content(ArchiveManagerClass&, const std::string& base_root,
                                 const std::string& local_root = "");
std::string Join_Content_Path(const std::string& root, const std::string& name);
namespace detail {
std::wstring Wide_Path(const std::string&);
std::string Utf8_Path(const std::wstring&);
}
}
