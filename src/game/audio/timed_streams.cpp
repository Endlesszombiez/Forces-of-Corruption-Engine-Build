#include "game/audio/timed_streams.hpp"
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace audio {
bool Start_Timed_Entry(void* self, std::uintptr_t owner) {
    auto* entry=static_cast<TimedStreamPair*>(self);
    entry->Owner=owner;
    entry->Enabled=1;
    entry->Flags=0;
    entry->Time=static_cast<std::int32_t>(engine::timing::Clock_Ticks()-engine::timing::Clock_Origin());
    return true;
}
bool Start_Timed_Entry_Clear_28(void* self, std::uintptr_t owner) {
    Start_Timed_Entry(self,owner);
    // The original clears the entire qword +28, including bytes +2d..+2f.
    std::memset(static_cast<std::uint8_t*>(self)+0x28,0,8);
    return true;
}
void Close_Stream_Pair(void* self) {
    auto* pair=static_cast<TimedStreamPair*>(self);
    pair->Owner=0;
    pair->Enabled=0;
    pair->Flags=0;
    pair->Time=0;
    // Resolve lazily: closing an empty pair needs neither Miles nor the image.
    if(pair->First) {
        const auto& api=Miles_Streams();
        api.Pause(pair->First,1);
        api.Close(pair->First);
        pair->First=nullptr;
        pair->FirstState=0;
        pair->FirstFlag=0;
        pair->FirstId=0;
    }
    if(pair->Second) {
        const auto& api=Miles_Streams();
        api.Pause(pair->Second,1);
        api.Close(pair->Second);
        pair->Second=nullptr;
        pair->SecondState=0;
        pair->SecondFlag=0;
        pair->SecondId=0;
    }
}
bool Stream_Id_Is_Playing(const void* self, std::int32_t id) {
    const auto* pair=static_cast<const TimedStreamPair*>(self);
    return pair->FirstId==id && pair->First && Miles_Streams().Status(pair->First)==4;
}
} // namespace audio
REIMPL_REPLACE(0x14022bbe0,audio::Start_Timed_Entry);
REIMPL_REPLACE(0x14022c510,audio::Start_Timed_Entry_Clear_28);
REIMPL_REPLACE(0x14022bdb0,audio::Close_Stream_Pair);
REIMPL_REPLACE(0x14022c370,audio::Stream_Id_Is_Playing);
