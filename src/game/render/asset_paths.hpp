#pragma once
#include <string>
namespace engine::graphics {
// Ordered renderer search prefixes; append preserves caller-supplied separators.
// Configuration and searches serialize against clear/append.
void Add_Asset_Search_Path(const char* path);
void Clear_Asset_Search_Paths() noexcept;
std::string Asset_Basename(const char* path);
std::string Texture_DDS_Path(const char* name);
// Try path first, then each prefix plus the part after the last backslash in
// original. On failure path retains the last candidate and name is unchanged.
bool Resolve_Asset_Path(const char* original,std::string& path,std::string& name);
}
