#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
namespace {
// Original type names unknown: multiplayer lobby records use a 472-byte stride.
struct LobbyRecordCW {std::uint8_t Gap0[0x68];std::uint64_t Identity;std::uint8_t Gap70[0x20];std::int32_t Color,Value,Key;std::uint8_t Gap9c[0x13c];};
static_assert(sizeof(LobbyRecordCW)==0x1d8 && offsetof(LobbyRecordCW,Value)==0x94 && offsetof(LobbyRecordCW,Key)==0x98);
struct LobbyOwnerCW {std::uint8_t Gap0[0x224];std::uint32_t Total;std::uint8_t Gap228[0x90];LobbyRecordCW* OtherBegin;LobbyRecordCW* OtherEnd;std::uint8_t Gap2c8[8];LobbyRecordCW* Begin;LobbyRecordCW* End;std::uint8_t Gap2e0[0x64];std::uint8_t Enabled,Unwritten345,Dirty;};
static_assert(offsetof(LobbyOwnerCW,Begin)==0x2d0 && offsetof(LobbyOwnerCW,End)==0x2d8 && offsetof(LobbyOwnerCW,Enabled)==0x344);
static_assert(offsetof(LobbyRecordCW,Identity)==0x68 && offsetof(LobbyRecordCW,Color)==0x90);
static_assert(offsetof(LobbyOwnerCW,Total)==0x224 && offsetof(LobbyOwnerCW,OtherBegin)==0x2b8 && offsetof(LobbyOwnerCW,OtherEnd)==0x2c0 && offsetof(LobbyOwnerCW,Dirty)==0x346);
std::int64_t CountSpanCW(const LobbyRecordCW* begin,const LobbyRecordCW* end) {return std::bit_cast<std::int64_t>(std::uintptr_t(end)-std::uintptr_t(begin))/0x1d8;}
void MarkLobbyDirtyCW(LobbyOwnerCW* owner) {
    if(owner->Enabled) {owner->Dirty=1;owner->Total=std::uint32_t(CountSpanCW(owner->Begin,owner->End))+std::uint32_t(CountSpanCW(owner->OtherBegin,owner->OtherEnd));}
}
struct LobbyCollectionCW {void* Vtable;LobbyRecordCW* Data;std::int32_t Count;};
static_assert(offsetof(LobbyCollectionCW,Data)==8 && offsetof(LobbyCollectionCW,Count)==0x10);
std::int32_t RecordCountCW(const LobbyOwnerCW* owner) {
    const auto bytes=std::bit_cast<std::int64_t>(std::uintptr_t(owner->End)-std::uintptr_t(owner->Begin));
    return std::bit_cast<std::int32_t>(std::uint32_t(bytes/0x1d8));
}
}
namespace leaf {
std::uint32_t Clamp_Lobby_Record_Keys_CW(void* self,std::int32_t limit) {
    auto* owner=static_cast<LobbyOwnerCW*>(self);bool changed=false;
    if(!owner->Enabled)return 0;
    auto* begin=owner->Begin;std::uint64_t offset=0;std::uint32_t index=0;
    if(RecordCountCW(owner)>0) do {
        auto* record=begin+offset;
        if(record->Key>=limit) {record->Key=std::bit_cast<std::int32_t>(std::uint32_t(limit)-1U);changed=true;}
        begin=owner->Begin;++offset;++index;
    }while(std::bit_cast<std::int32_t>(index)<RecordCountCW(owner));
    if(changed)Update_Sum_Of_Spans_Div_472(self);
    return changed?1U:0U;
}
REIMPL_REPLACE(0x14006e450,Clamp_Lobby_Record_Keys_CW);
std::int32_t Query_Common_Lobby_Record_Value_CW(std::int32_t key,const void* first,const void* second) {
    std::int32_t result=-1;
    for(const auto* collection:{static_cast<const LobbyCollectionCW*>(first),static_cast<const LobbyCollectionCW*>(second)}) {
        const auto count=std::int64_t(collection->Count);auto* record=collection->Data;
        for(std::int64_t index=0;index<count;++index,++record) if(record->Key==key) {
            // A stored -1 remains the unset sentinel, as in the native routine.
            if(result==-1)result=record->Value;
            else if(result!=record->Value)return -1;
        }
    }
    return result;
}
REIMPL_REPLACE(0x140102320,Query_Common_Lobby_Record_Value_CW);

void Set_Lobby_Record_Color_CW(void* self,std::uint64_t identity,std::int32_t requested) {
    auto* owner=static_cast<LobbyOwnerCW*>(self);if(!owner->Enabled)return;
    const auto count=std::uint64_t(CountSpanCW(owner->Begin,owner->End));
    auto* current=owner->Begin;LobbyRecordCW* found=nullptr;
    for(std::uint64_t remaining=count;remaining;--remaining,++current)if(current->Identity==identity)found=current;
    if(found && found->Color!=requested) {
        std::int64_t exchangedRecord;std::int32_t exchangedColor;
        found->Color=leaf::Kind_Slot_Lookup(self,requested,std::int32_t(count),std::int32_t{-1},reinterpret_cast<void**>(&exchangedRecord),&exchangedColor);
    }
    MarkLobbyDirtyCW(owner);
}
REIMPL_REPLACE(0x140078840,Set_Lobby_Record_Color_CW);
void Set_Lobby_Record_Key_CW(void* self,std::uint64_t identity,std::int32_t requested) {
    auto* owner=static_cast<LobbyOwnerCW*>(self);if(!owner->Enabled)return;
    const auto count=std::uint64_t(CountSpanCW(owner->Begin,owner->End));
    auto* current=owner->Begin;LobbyRecordCW* found=nullptr;
    for(std::uint64_t remaining=count;remaining;--remaining,++current)if(current->Identity==identity)found=current;
    if(found && found->Key!=requested) {
        found->Key=requested;
        // The native inlines Clamp_Lobby_Record_Keys; the recovered helper has
        // the same reloads, key wrapping and conditional aggregate callback.
        Clamp_Lobby_Record_Keys_CW(self,*reimpl::at<std::int32_t>(0x140a62290));
    }
    MarkLobbyDirtyCW(owner);
}
REIMPL_REPLACE(0x140078970,Set_Lobby_Record_Key_CW);
}
