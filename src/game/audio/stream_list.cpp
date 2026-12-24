#include "game/audio/stream_playback.hpp"
#include "game/leaf/leaf_ma/leaf_api_ma.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include <bit>
#include "game/audio/stream_list.hpp"
#include "game/audio/timed_streams.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/timing/clock.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstring>
#include <stdexcept>
namespace {
using List=audio::StreamList;using Node=audio::StreamListNode;using Record=audio::ListedStream;
void Close(void* handle){if(handle){const auto& api=audio::Miles_Streams();api.Pause(handle,1);api.Close(handle);}}
void Reset_Queue(List& p){p.QueuedIndex=-1;p.QueuedHandle=nullptr;p.QueuedVolume=0;p.QueuedTarget=0;p.QueuedRate=0;p.QueuedPan=.5f;p.QueuedTime=0;p.QueuedPriority=3;p.QueuedFlags=0;}
void Remove(List& p,Node* n){
    Close(n->Value->Handle);
    n->Prev->Next=n->Next;n->Next->Prev=n->Prev;--p.Size;--p.Count;
    foundation::Deallocate(n->Value);foundation::Deallocate(n);
}
struct Stage {
    Record* Value=nullptr;Node* Link=nullptr;
    ~Stage(){if(Value){Close(Value->Handle);foundation::Deallocate(Value);}foundation::Deallocate(Link);}
};
}
void* leaf::Construct_List_State_LT(void* self){
    auto* head=static_cast<Node*>(foundation::Allocate(sizeof(Node)));
    head->Next=head;head->Prev=head;head->Value=nullptr;
    auto& p=*static_cast<List*>(self);
    p.Owner=nullptr;p.Enabled=0;p.Paused=0;p.Time=0;p.Head=head;p.Size=0;p.Count=0;p.NextId=0;Reset_Queue(p);
    return self;
}
void leaf::Clear_Stream_List(void* self){
    auto& p=*static_cast<List*>(self);
    // Ownership does not depend on the enabled flag after partial startup.
    if(p.Head)while(p.Head->Next!=p.Head)Remove(p,p.Head->Next);
    p.Size=0;p.Count=0;p.Owner=nullptr;p.Enabled=0;p.Paused=0;p.Time=0;
}
void audio::Close_Owned_Queued_Stream(void* self){
    auto& p=*static_cast<List*>(self);Close(p.QueuedHandle);Reset_Queue(p);
}
void audio::Close_Owned_Stream_List(void* self){
    Close_Owned_Queued_Stream(self);leaf::Clear_Stream_List(self);
}
void leaf::Destroy_List_State_LT(void* self){
    auto& p=*static_cast<List*>(self);audio::Close_Owned_Stream_List(self);
    foundation::Deallocate(p.Head);p.Head=nullptr;p.NextId=0;
}
void leaf::Remove_Stream_Record_By_Id(void* self,std::int32_t id){
    auto& p=*static_cast<List*>(self);if(!p.Head)return;
    for(auto* n=p.Head->Next;n!=p.Head;n=n->Next)if(n->Value->Id==id){Remove(p,n);return;}
}
std::int32_t leaf::Open_Prioritized_Stream_NV(void* self,const void* filename,float volume,std::int32_t priority,float fade,float pan){
    auto& p=*static_cast<List*>(self);if(!p.Owner || !p.Enabled || !p.Head || !filename)return -1;
    void* driver=nullptr;std::memcpy(&driver,static_cast<std::uint8_t*>(p.Owner)+0xff0,sizeof driver);if(!driver)return -1;
    Node* victim=nullptr;
    if(static_cast<std::uint32_t>(p.Count)>=1){
        for(auto* n=p.Head->Next;n!=p.Head;n=n->Next)
            if(!victim || n->Value->Priority<victim->Value->Priority ||
               (n->Value->Priority==victim->Value->Priority && n->Value->Time<victim->Value->Time))victim=n;
        if(!victim || victim->Value->Priority<priority)return -1;
    }
    if(p.Size==0xaaaaaaaaaaaaaaaULL)throw std::length_error("stream list too long");
    Stage stage;stage.Value=static_cast<Record*>(foundation::Allocate(sizeof(Record)));
    auto& value=*stage.Value;value={};value.Id=-1;value.Priority=3;value.Pan=.5f;
    const auto* name=static_cast<const game_stl::String*>(filename);
    value.Handle=audio::Miles_Streams().Open(driver,name->c_str(),0);if(!value.Handle)return -1;
    stage.Link=static_cast<Node*>(foundation::Allocate(sizeof(Node)));
    float initial=0;
    if(fade>0)value.Rate=(volume/1000.0f)/fade;
    else{initial=Get_Table_Value_Scaled_Entry(p.Owner,2)*volume;if(!(initial>0))initial=0;value.Volume=volume;}
    Set_Stream_Sample_Volume_Pan(value.Handle,initial,pan);value.Target=volume;value.Pan=pan;
    if(p.Paused==0)audio::Miles_Streams().Start(value.Handle);
    value.Time=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();value.Priority=priority;
    value.Id=static_cast<std::int32_t>(p.NextId);
    // Commit only after every allocation/open succeeds. Failed replacements
    // keep the old stream and do not consume an id.
    if(victim)Remove(p,victim);
    ++p.NextId;if(p.NextId==0xffffffffu)p.NextId=0;
    auto* n=stage.Link;n->Value=stage.Value;n->Next=p.Head;n->Prev=p.Head->Prev;p.Head->Prev=n;n->Prev->Next=n;
    ++p.Size;++p.Count;const auto id=value.Id;stage.Value=nullptr;stage.Link=nullptr;return id;
}
REIMPL_REPLACE(0x14022c3f0,leaf::Construct_List_State_LT);
REIMPL_REPLACE(0x14022c470,leaf::Destroy_List_State_LT);
REIMPL_REPLACE(0x14022c6f0,leaf::Clear_Stream_List);
REIMPL_REPLACE(0x14022cd40,leaf::Remove_Stream_Record_By_Id);
REIMPL_REPLACE(0x14022ca30,leaf::Open_Prioritized_Stream_NV);

void leaf::Update_Stream_Fades_NI(void* self, std::uint32_t tick) {
    auto* owner=static_cast<audio::StreamList*>(self);
    if (!owner->Paused && owner->Size) {
        for (auto* node=owner->Head->Next; node!=owner->Head; node=node->Next) {
            auto* stream=node->Value;
            if (stream->Rate!=0.0f) {
                auto elapsed=tick-owner->Time;
                if (elapsed<=1) elapsed=1;
                float change=static_cast<float>(static_cast<std::uint64_t>(elapsed))*stream->Rate;
                if (stream->Rate>0.0f) {
                    change=change+stream->Volume;
                    stream->Volume=change<stream->Target ? change : stream->Target;
                } else if (stream->Rate<0.0f) {
                    change=change+stream->Volume;
                    stream->Volume=change>stream->Target ? change : stream->Target;
                }
                if (stream->Volume==stream->Target) stream->Rate=0.0f;
                float volume=Get_Table_Value_Scaled_Entry(owner->Owner,2)*stream->Volume;
                if (!(volume>0.0f)) volume=0.0f;
                Set_Stream_Sample_Volume_Pan(stream->Handle,volume,stream->Pan);
            }
        }
        for (auto* node=owner->Head->Next; node!=owner->Head; node=node->Next) {
            auto* stream=node->Value;
            auto status=audio::Miles_Streams().Status(stream->Handle);
            if (status==2 || status==-1) {
                Remove(*owner,node);
                break;
            }
        }
    }
    owner->Time=tick;
}
REIMPL_REPLACE(0x14022c550, leaf::Update_Stream_Fades_NI);
void leaf::Update_Ambient_Stream_Volumes(void* self,float category,float master) {
    auto& p=*static_cast<audio::StreamList*>(self);
    for(auto* n=p.Head->Next;n!=p.Head;n=n->Next) {
        auto& stream=*n->Value;
        const float volume=(category*stream.Volume)*master;
        Set_Stream_Sample_Volume_Pan(stream.Handle,volume>0 ? volume : 0,stream.Pan);
    }
}
REIMPL_REPLACE(0x14022c990,leaf::Update_Ambient_Stream_Volumes);
bool leaf::Is_Ambient_Stream_Playing(void* self,std::int32_t id) {
    auto& p=*static_cast<audio::StreamList*>(self);
    for(auto* n=p.Head->Next;n!=p.Head;n=n->Next)
        if(n->Value->Id==id)return audio::Miles_Streams().Status(n->Value->Handle)==4;
    return false;
}
REIMPL_REPLACE(0x14022ccf0,leaf::Is_Ambient_Stream_Playing);
void leaf::Close_Queued_Ambient_Stream(void* self) {
    auto& p=*static_cast<audio::StreamList*>(self);
    void* driver=nullptr;
    if(p.Owner)std::memcpy(&driver,static_cast<std::uint8_t*>(p.Owner)+0xff0,sizeof driver);
    if(driver && p.Enabled && p.QueuedHandle)audio::Close_Owned_Queued_Stream(self);
}
REIMPL_REPLACE(0x14022d260,leaf::Close_Queued_Ambient_Stream);
void leaf::Pause_Streams_Nested_CB(void* self) {
    auto& p=*static_cast<audio::StreamList*>(self);
    if(!p.Owner || !p.Enabled)return;
    if(p.Paused>0){p.Paused=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(p.Paused)+1);return;}
    if(p.Paused!=0)return;
    if(p.Size)for(auto* n=p.Head->Next;n!=p.Head;n=n->Next) {
        audio::Miles_Streams().Pause(n->Value->Handle,1);n->Value->Flags=(n->Value->Flags&0xff)|0x100;
    }
    p.Paused=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(p.Paused)+1);
}
REIMPL_REPLACE(0x14022c7b0,leaf::Pause_Streams_Nested_CB);
void leaf::Resume_Streams_After_Pause_BW(void* self) {
    auto& p=*static_cast<audio::StreamList*>(self);
    if(!p.Owner || !p.Enabled)return;
    if(p.Paused>1){--p.Paused;return;}
    if(p.Paused==1) {
        if(p.Size)for(auto* n=p.Head->Next;n!=p.Head;n=n->Next) {
            auto& stream=*n->Value;
            if(!(stream.Flags&0xff))audio::Miles_Streams().Pause(stream.Handle,0);
            stream.Flags&=0xff;
        }
        --p.Paused;
    }
    if(p.Paused<0)p.Paused=0;
}
REIMPL_REPLACE(0x14022c840,leaf::Resume_Streams_After_Pause_BW);

void audio::Pause_Listed_Stream(void* self,std::uint32_t id) {
    auto& p=*static_cast<StreamList*>(self);
    if(!p.Size)return;
    for(auto* n=p.Head->Next;n!=p.Head;n=n->Next)if(static_cast<std::uint32_t>(n->Value->Id)==id) {
        Miles_Streams().Pause(n->Value->Handle,1);n->Value->Flags=(n->Value->Flags&0xff00)|1;return;
    }
}
void leaf::Resume_Stream_By_Id_MA(void* self,std::int32_t id) {
    auto& p=*static_cast<audio::StreamList*>(self);
    if(!p.Size)return;
    for(auto* n=p.Head->Next;n!=p.Head;n=n->Next)if(n->Value->Id==id) {
        if(!(n->Value->Flags&0xff00))audio::Miles_Streams().Pause(n->Value->Handle,0);
        n->Value->Flags&=0xff00;return;
    }
}
void leaf::Close_All_Audio_Streams_OE(void* self) {
    auto& p=*static_cast<audio::StreamList*>(self);
    if(!p.Owner || !p.Enabled)return;
    while(p.Size)Remove(p,p.Head->Next);
}
REIMPL_REPLACE(0x14022ce00,audio::Pause_Listed_Stream);
REIMPL_REPLACE(0x14022ce60,leaf::Resume_Stream_By_Id_MA);
REIMPL_REPLACE(0x14022c8e0,leaf::Close_All_Audio_Streams_OE);
