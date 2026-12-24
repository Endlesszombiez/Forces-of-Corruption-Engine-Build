#pragma once
#include <cstdint>
#include <filesystem>
#include <system_error>
namespace engine::maps {
struct Art_Copy_Report {
    std::uint64_t Copied=0,Unchanged=0,Skipped=0,Failed=0;
    bool Source_Absent=false,Suppressed=false;
    std::error_code First_Error;
    bool Succeeded()const noexcept{return Failed==0;}
};
// Original a61a00 byte: zero-initialized; inferred meaning, no recovered setter.
std::uint8_t& Map_Art_Copy_Disabled() noexcept;
// Equivalent to the recovered nonrecursive xcopy /D /C /F /Y /R /I path:
// copy newer ordinary files, continue after errors, allow read-only overwrite.
// Resolve paths once without changing CWD; development writes use the overlay.
Art_Copy_Report Copy_Art_Directory(const std::filesystem::path& source,const std::filesystem::path& destination);
Art_Copy_Report Prepare_Map_Art();
}
