#include "game/audio/fixed_bank.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/io/content_root.hpp"
#include "game/io/archive_manager.hpp"
#include "game/localization/language.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/foundation/memory.hpp"
#include "game/timing/clock.hpp"
#include <array>
#include <cstring>
namespace audio {
const char* Fixed_Common_Archive() noexcept {return "Data\\Audio\\SFX\\SFX2D_Non_Localized.meg";}
std::string Fixed_Localized_Archive(std::int32_t language) {
    if(language<0 || language>=localization::Language_Count)return {};
    std::string name="Data\\Audio\\SFX\\SFX2D_English.meg";
    for(char& c:name)if(c>='a'&&c<='z')c-=32;
    const auto& english=localization::Language_Names()[0];
    const auto token=name.find(english);
    if(english.empty() || token==std::string::npos)return {};
    return name.substr(0,token)+localization::Language_Names()[language]+".MEG";
}
void Close_Fixed_Sample_Bank(void* self) {
    auto* bank=static_cast<FixedSampleBank*>(self);
    for(auto& slot:bank->Slots) {
        if(slot.Handle){End_Sample(slot.Handle);Release_Sample(slot.Handle);slot.Handle=nullptr;}
        // The owned buffer can also survive a failed sample setup with no handle.
        foundation::Deallocate(slot.FileData);slot.FileData=nullptr;
        slot.Active=slot.Held=slot.Flag=slot.Paused=0;slot.Id=0;
        std::memset(slot.Parameters,0,sizeof slot.Parameters);
    }
    const std::array ids={bank->Common,bank->Localized,bank->CommonFile,bank->LocalizedFile};
    for(std::size_t i=0;i<ids.size();++i)if(ids[i]!=-1) {
        bool seen=false;for(std::size_t j=0;j<i;++j)if(ids[j]==ids[i])seen=true;
        if(!seen)The_Archive_Manager()->Unmount(ids[i]);
    }
    bank->Common=bank->Localized=bank->CommonFile=bank->LocalizedFile=-1;
    bank->Owner=nullptr;bank->Enabled=0;bank->PauseDepth=0;bank->Time=0;
}
} // namespace audio
namespace {
std::string Full_Path(const std::string& name) {
    auto& root=engine_io::Base_Game_Path();
    std::string path(root.c_str(),static_cast<std::size_t>(root.Size));
    if(!path.empty() && path.back()!='\\' && path.back()!='/')path+='\\';
    return path+name;
}
struct Stage {
    audio::FixedSampleBank Bank;
    bool Published=false;
    ~Stage(){if(!Published)audio::Close_Fixed_Sample_Bank(&Bank);}
};
}
namespace audio {
void Reset_Fixed_Sample_Language(void* self,std::int32_t language) {
    auto& bank=*static_cast<FixedSampleBank*>(self);
    for(std::int32_t i=0;i<16;++i)Clear_Sample_Slot(self,i);
    auto* manager=The_Archive_Manager();
    const auto fullId=bank.LocalizedFile,nameId=bank.Localized;
    if(fullId!=-1)manager->Unmount(fullId);
    bank.LocalizedFile=-1;
    if(nameId!=-1 && nameId!=fullId)manager->Unmount(nameId);
    bank.Localized=-1;
    const auto localized=Fixed_Localized_Archive(language);
    if(localized.empty())return;
    const auto full=Full_Path(localized);
    // Publish each successful mount before the next fallible operation. Failure
    // leaves stopped voices and usable common content, as the original does.
    bank.LocalizedFile=manager->Mount(full,0,0);
    bank.Localized=Normalize_Archive_Path(full)==Normalize_Archive_Path(localized)
        ?bank.LocalizedFile:manager->Mount(localized,0,0);
}
}
namespace leaf {
void Reset_Audio_Language_UX(void* self,std::int32_t language) {
    audio::Reset_Fixed_Sample_Language(self,language);
}
std::uint32_t Initialize_Sound_Samples_UW(void* self,void* owner,std::int32_t language) {
    auto* bank=static_cast<audio::FixedSampleBank*>(self);
    if(!owner || bank->Enabled || bank->Owner)return 0;
    if(bank->Common!=-1 || bank->Localized!=-1 || bank->CommonFile!=-1 || bank->LocalizedFile!=-1)return 0;
    for(const auto& slot:bank->Slots)if(slot.Handle || slot.FileData)return 0;
    auto localized=audio::Fixed_Localized_Archive(language);if(localized.empty())return 0;
    void* driver=nullptr;std::memcpy(&driver,static_cast<std::uint8_t*>(owner)+0xff0,sizeof driver);
    if(!driver)return 0;
    Stage stage;auto& next=stage.Bank;auto* manager=The_Archive_Manager();
    const std::string common=audio::Fixed_Common_Archive();
    const auto commonFull=Full_Path(common),localizedFull=Full_Path(localized);
    next.CommonFile=manager->Mount(commonFull,0,0);if(next.CommonFile==-1)return 0;
    next.Common=Normalize_Archive_Path(commonFull)==Normalize_Archive_Path(common)?next.CommonFile:manager->Mount(common,0,0);
    if(next.Common==-1)return 0;
    next.LocalizedFile=manager->Mount(localizedFull,0,0);if(next.LocalizedFile==-1)return 0;
    next.Localized=Normalize_Archive_Path(localizedFull)==Normalize_Archive_Path(localized)?next.LocalizedFile:manager->Mount(localized,0,0);
    if(next.Localized==-1)return 0;
    for(auto& slot:next.Slots) {slot.Handle=audio::Allocate_Sample(driver);if(!slot.Handle)return 0;audio::Initialize_Sample(slot.Handle);}
    bank->Common=next.Common;bank->Localized=next.Localized;bank->CommonFile=next.CommonFile;bank->LocalizedFile=next.LocalizedFile;
    for(unsigned i=0;i<16;++i)bank->Slots[i].Handle=next.Slots[i].Handle;
    bank->Owner=owner;bank->Enabled=1;bank->PauseDepth=0;bank->Time=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    stage.Published=true;return 1;
}
}
REIMPL_REPLACE(0x140227b90,leaf::Initialize_Sound_Samples_UW);
REIMPL_REPLACE(0x1402280b0,audio::Close_Fixed_Sample_Bank);
REIMPL_REPLACE(0x140228180,leaf::Reset_Audio_Language_UX);
