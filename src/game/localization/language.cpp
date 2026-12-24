#include "game/localization/language.hpp"
#include "game/io/file_class.hpp"
#include "core/hook.hpp"
#include <Windows.h>
#include <cstring>
namespace localization {
namespace {
constexpr std::array<const char*,Language_Count> names={"ENGLISH","GERMAN","FRENCH","SPANISH","ITALIAN","JAPANESE","KOREAN","CHINESE","RUSSIAN","POLISH","THAI"};
struct Mapping {std::uint32_t Windows;std::int32_t Index;std::uint32_t Region;};
constexpr Mapping mapping[]={
    {1028,7,0},
    {2052,7,0},
    {3076,7,0},
    {4100,7,0},
    {5124,7,0},
    {1033,0,0},
    {2057,0,1},
    {3081,0,0},
    {4105,0,0},
    {5129,0,0},
    {6153,0,1},
    {7177,0,1},
    {8201,0,0},
    {9225,0,0},
    {10249,0,0},
    {11273,0,0},
    {12297,0,1},
    {13321,0,0},
    {1036,2,2},
    {2060,2,2},
    {3084,2,2},
    {4108,2,2},
    {5132,2,2},
    {6156,2,2},
    {1031,1,3},
    {2055,1,3},
    {3079,1,3},
    {4103,1,3},
    {5127,1,3},
    {1040,4,5},
    {2064,4,5},
    {1041,5,7},
    {1042,6,0},
    {2066,6,0},
    {1045,9,8},
    {1049,8,6},
    {1034,3,4},
    {2058,3,4},
    {3082,3,4},
    {4106,3,4},
    {5130,3,4},
    {6154,3,4},
    {7178,3,4},
    {8202,3,4},
    {9226,3,4},
    {10250,3,4},
    {11274,3,4},
    {12298,3,4},
    {13322,3,4},
    {14346,3,4},
    {15370,3,4},
    {16394,3,4},
    {17418,3,4},
    {18442,3,4},
    {19466,3,4},
    {20490,3,4},
    {1054,10,0}
};
std::array<std::string,Language_Count> make_names(){std::array<std::string,Language_Count> result;for(int i=0;i<Language_Count;++i)result[i]=names[i];return result;}
std::array<std::string,Language_Count>& owned_names(){static auto value=make_names();return value;}
std::int32_t current=0;
std::uint32_t region=0;
}
DetectedLanguage Detect(std::uint16_t language) noexcept{
    for(const auto& row:mapping)if(row.Windows==language){
        // Automatic detection preserves the recovered supported-language policy.
        // Explicit selection can still use every language with installed data.
        if((row.Index>=5&&row.Index<=7)||row.Index==10)return {};
        return {row.Index,row.Region};
    }return {};
}
DetectedLanguage Detect_User_Language() noexcept{return Detect(GetUserDefaultLangID());}
std::string* Language_Names(){return owned_names().data();}
void Initialize_Language_Names(){auto next=make_names();owned_names().swap(next);}
void Clear_Language_Names(){std::array<std::string,Language_Count> empty;owned_names().swap(empty);}
std::int32_t& Current_Language() noexcept{return current;}
std::uint32_t& Region_Setting() noexcept{return region;}
TextFiles& Text_Files(){static TextFiles value;return value;}
std::string Localized_Path(const std::string& base,int language){
    if(language<0||language>=Language_Count)return {};
    const auto slash=base.find_last_of("/\\");const auto dot=base.find_last_of('.');
    const auto end=dot!=std::string::npos&&(slash==std::string::npos||dot>slash)?dot:base.size();
    return base.substr(0,end)+"_"+Language_Names()[language]+".DAT";
}
LanguageSelection Select_Master_Text(int requested){
    LanguageSelection result;result.Requested=result.Selected=requested;
    std::array<bool,Language_Count> tried{};
    const auto attempt=[&](int language){
        if(language<0||language>=Language_Count||tried[language])return false;tried[language]=true;
        auto path=Localized_Path(Text_Files().Master,language);FileClass file(path);
        if(!file.Open(FILE_ACCESS_READ,false))return false;
        result.Selected=language;result.Found=true;result.Path=std::move(path);return true;
    };
    if(attempt(requested)||attempt(0))return result;
    for(int language=0;language<Language_Count;++language)if(attempt(language))break;
    return result;
}
}
namespace leaf {
std::int32_t Detect_Language_ST(){const auto result=localization::Detect_User_Language();localization::Region_Setting()=result.Region;return result.Index;}
void Find_Available_Master_Text_Language_TO(){const auto found=localization::Select_Master_Text(localization::Current_Language());if(found.Found)localization::Current_Language()=found.Selected;}
std::int32_t Initialize_Language_Names_TL(){localization::Initialize_Language_Names();return 0;}
void Destroy_Eleven_Strings_ADC(){localization::Clear_Language_Names();}
}
REIMPL_REPLACE(0x140200090,leaf::Detect_Language_ST);
REIMPL_REPLACE(0x140067590,leaf::Find_Available_Master_Text_Language_TO);
REIMPL_REPLACE(0x1400146e0,leaf::Initialize_Language_Names_TL);
REIMPL_REPLACE(0x1407ecce0,leaf::Destroy_Eleven_Strings_ADC);

namespace leaf {
std::int32_t Find_Name_Index_CaseInsensitive(const char* name){
    if(!name)return -1;
    for(int i=0;i<localization::Language_Count;++i)if(_stricmp(name,localization::Language_Names()[i].c_str())==0)return i;
    return -1;
}
}
REIMPL_REPLACE(0x140200180,leaf::Find_Name_Index_CaseInsensitive);
