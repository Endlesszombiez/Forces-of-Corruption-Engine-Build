#include "game/audio/stream_pool.hpp"
#include "game/io/archive_manager.hpp"
#include "game/io/content_root.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_mb/leaf_api_mb.hpp"
#include "game/timing/clock.hpp"
#include <cstring>
#include <string>
namespace audio {
const char* Sample_Pool_Archive() noexcept{return "Data\\Audio\\SFX\\SFX3D_Non_Localized.Meg";}
void Close_Sample_Pool(void* self) {
    auto* pool=static_cast<StreamSamplePool*>(self);
    // Live voices borrow cache buffers. Release handles/references first;
    // cached bytes and map storage survive an ordinary shutdown/restart.
    leaf::Release_All_Samples_KP(pool);
    std::int32_t ids[2];std::memcpy(ids,&pool->Index,sizeof ids);
    if(ids[0]!=-1)The_Archive_Manager()->Unmount(ids[0]);
    if(ids[1]!=-1&&ids[1]!=ids[0])The_Archive_Manager()->Unmount(ids[1]);
    leaf::Reset_Record_Blocks_KW(pool);
}
}
namespace {
struct Stage {
    audio::StreamSamplePool Pool{};
    bool Published=false;
    Stage(){Pool.Index=-1;}
    ~Stage(){if(!Published)audio::Close_Sample_Pool(&Pool);}
};
}
namespace leaf {
std::uint32_t Initialize_Sample_Pool_UY(void* self,void* sound) {
    auto* pool=static_cast<audio::StreamSamplePool*>(self);
    if(!sound || pool->Owner || pool->Enabled || pool->Count || pool->Index!=-1)return 0;
    if(!pool->Cache.Names.Head || !pool->Cache.Identities.Head)return 0;
    for(const auto& slot:pool->Slots)if(slot.Handle || slot.DataKey)return 0;
    void* driver=nullptr;std::memcpy(&driver,static_cast<std::uint8_t*>(sound)+0xff8,sizeof driver);
    if(!driver)return 0;
    const std::string local=audio::Sample_Pool_Archive();
    const auto& root=engine_io::Base_Game_Path();std::string full(root.c_str(),static_cast<std::size_t>(root.Size));
    if(!full.empty() && full.back()!='\\' && full.back()!='/')full+='\\';
    full+=local;
    Stage stage;auto* manager=The_Archive_Manager();
    const auto baseId=manager->Mount(full,0,0);if(baseId==-1)return 0;
    std::int32_t ids[2]={-1,baseId};std::memcpy(&stage.Pool.Index,ids,sizeof ids);
    ids[0]=Normalize_Archive_Path(full)==Normalize_Archive_Path(local)?baseId:manager->Mount(local,0,0);
    std::memcpy(&stage.Pool.Index,ids,sizeof ids);if(ids[0]==-1)return 0;
    stage.Pool.Owner=sound;
    // The recovered allocator accepts any nonzero number of voices, up to32.
    if(!Allocate_Sample_Pool_MB(&stage.Pool))return 0;
    for(unsigned i=0;i<32;++i)pool->Slots[i].Handle=stage.Pool.Slots[i].Handle;
    pool->Count=stage.Pool.Count;pool->Owner=sound;pool->Enabled=1;pool->PauseDepth=0;
    pool->LastTime=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();pool->Index=stage.Pool.Index;
    stage.Published=true;return 1;
}
void Clear_Sound_Slots_UF(void* self){audio::Close_Sample_Pool(self);}
}
REIMPL_REPLACE(0x1402299a0,leaf::Initialize_Sample_Pool_UY);
REIMPL_REPLACE(0x140229c30,leaf::Clear_Sound_Slots_UF);
