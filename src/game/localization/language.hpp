#pragma once
#include <array>
#include <cstdint>
#include <string>
namespace localization {
constexpr int Language_Count=11;
struct DetectedLanguage {std::int32_t Index=0;std::uint32_t Region=0;};
DetectedLanguage Detect(std::uint16_t windows_language) noexcept;
DetectedLanguage Detect_User_Language() noexcept;
std::string* Language_Names();
void Initialize_Language_Names();
void Clear_Language_Names();
std::int32_t& Current_Language() noexcept;
std::uint32_t& Region_Setting() noexcept;
template<class T>T& Current_As() noexcept{static_assert(sizeof(T)==4);return reinterpret_cast<T&>(Current_Language());}
template<class T>T& Region_As() noexcept{static_assert(sizeof(T)==4);return reinterpret_cast<T&>(Region_Setting());}
template<class T>T* Names_As(){static_assert(sizeof(T)==sizeof(std::string));return reinterpret_cast<T*>(Language_Names());}
struct TextFiles {std::string Master=".\\Data\\Text\\MasterTextFile.txt",Credits=".\\Data\\Text\\CreditsText.txt";};
TextFiles& Text_Files();
std::string Localized_Path(const std::string& base,int language);
struct LanguageSelection {int Requested=0,Selected=0;bool Found=false;std::string Path;};
LanguageSelection Select_Master_Text(int requested);
}
