#include "game/platform/lobby_storage.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace engine::steam {
namespace {
void Copy_Fields(Lobby_Descriptor& d,const Lobby_Descriptor& s) noexcept {
    d.Lobby=s.Lobby;d.Owner=s.Owner;
    std::memcpy(d.Fields,s.Fields,sizeof d.Fields);d.Flag=s.Flag;
}
void Take_String(game_stl::String& d,game_stl::String& s) noexcept {
    std::memcpy(&d,&s,sizeof d);game_stl::Construct_Empty(&s);
}

}
void Initialize_Descriptor(Lobby_Descriptor& value) noexcept {
    value.Lobby=value.Owner=0;
    for(auto& text:value.Text)game_stl::Construct_Empty(&text);
    const std::uint32_t fields[7]={0,0,0,0,9,0,0xffffffffu};
    std::memcpy(value.Fields,fields,sizeof fields);value.Flag=0;
}
void Destroy_Descriptor(Lobby_Descriptor& value) noexcept {for(int i=4;i>=0;--i)game_stl::Tidy(&value.Text[i]);}
void Copy_Construct_Descriptor(Lobby_Descriptor& dest,const Lobby_Descriptor& source) {
    // Construct each string separately so an exception never leaves hidden owners.
    unsigned completed=0;
    try{
        for(;completed<5;++completed)leaf::Copy_String_Construct(&dest.Text[completed],&source.Text[completed]);
    }catch(...){while(completed)game_stl::Tidy(&dest.Text[--completed]);throw;}
    Copy_Fields(dest,source);
}
void Move_Assign_Descriptor(Lobby_Descriptor& dest,Lobby_Descriptor& source) noexcept {
    if(&dest==&source)return;
    for(unsigned i=0;i<5;++i){game_stl::Tidy(&dest.Text[i]);Take_String(dest.Text[i],source.Text[i]);}
    Copy_Fields(dest,source);
}
Lobby_Descriptor* Move_Construct_Descriptors(Lobby_Descriptor* first,Lobby_Descriptor* last,Lobby_Descriptor* out) noexcept {
    for(;first!=last;++first,++out){for(unsigned i=0;i<5;++i)Take_String(out->Text[i],first->Text[i]);Copy_Fields(*out,*first);}
    return out;
}
void Clear_Descriptors(Lobby_Descriptors& values) noexcept {
    for(auto* p=values.First;p!=values.Last;++p)Destroy_Descriptor(*p);
    values.Last=values.First;
}
void Destroy_Descriptors(void* object) noexcept {
    auto& values=*static_cast<Lobby_Descriptors*>(object);if(!values.First)return;
    Clear_Descriptors(values);game_stl::Free_Storage(&values);
}
Lobby_Descriptor* Insert_Descriptor(Lobby_Descriptors& values,Lobby_Descriptor* position,const Lobby_Descriptor& source) {
    const auto size=values.First?values.size():0,old_capacity=values.First?values.capacity():0;
    constexpr auto maximum=std::uint64_t{0x13b13b13b13b13b};
    if(size==maximum)throw std::length_error("Lobby descriptor vector too long");
    const auto index=values.First?static_cast<std::uint64_t>(position-values.First):0;
    const auto capacity=(std::max)(size+1,old_capacity>maximum-(old_capacity>>1)?maximum:old_capacity+(old_capacity>>1));
    auto* storage=static_cast<Lobby_Descriptor*>(game_stl::Allocate_Bytes(capacity*sizeof(Lobby_Descriptor)));
    auto* inserted=storage+index;
    try{Copy_Construct_Descriptor(*inserted,source);}catch(...){game_stl::Deallocate_Bytes(storage,capacity*sizeof(Lobby_Descriptor));throw;}
    // Copy the aliasable source BEFORE changing any old record. Moves cannot fail.
    if(values.First){
        Move_Construct_Descriptors(values.First,position,storage);
        Move_Construct_Descriptors(position,values.Last,inserted+1);
        Destroy_Descriptors(&values);
    }
    values={storage,storage+size+1,storage+capacity};return inserted;
}
void Append_Descriptor(Lobby_Descriptors& values,const Lobby_Descriptor& source) {
    if(values.Last==values.End){Insert_Descriptor(values,values.Last,source);return;}
    Copy_Construct_Descriptor(*values.Last,source);++values.Last;
}
void Grow_Deque_Map(void* object,std::uint64_t requested) {
    // Map prefix is also used by other recovered deque element types.
    struct Map_View {void* Proxy;void** Map;std::uint64_t Capacity,Offset;};
    auto& deque=*static_cast<Map_View*>(object);
    auto capacity=deque.Capacity?deque.Capacity:1;
    constexpr auto maximum=std::uint64_t{0x492492492492492};
    while(capacity-deque.Capacity<requested || capacity<8){
        if(capacity>maximum-capacity)throw std::length_error("Deque too long");capacity*=2;
    }
    auto** map=static_cast<void**>(game_stl::Allocate_Bytes(capacity*8));
    std::memset(map,0,capacity*8);
    // Valid growth callers have normalized offset. Preserve every spare node too.
    for(std::uint64_t i=0;i<deque.Capacity;++i){const auto at=i<deque.Offset?i+deque.Capacity:i;map[at&(capacity-1)]=deque.Map[i];}
    if(deque.Map)game_stl::Deallocate_Bytes(deque.Map,deque.Capacity*8);
    deque.Map=map;deque.Capacity=capacity;
}
void Append_Message(Message_Queue& queue,const Lobby_Message& source) {
    if(queue.Capacity<=queue.Size+1)Grow_Deque_Map(&queue,1);
    queue.Offset&=queue.Capacity-1;
    const auto slot=(queue.Size+queue.Offset)&(queue.Capacity-1);
    auto* stored=queue.Map[slot];bool fresh=false;
    if(!stored){stored=static_cast<Lobby_Message*>(game_stl::Game_New(sizeof(Lobby_Message)));fresh=true;}
    try{leaf::Copy_String_Construct(&stored->Text,&source.Text);}
    catch(...){if(fresh)game_stl::Game_Delete(stored,sizeof(Lobby_Message));throw;}
    stored->Kind=source.Kind;stored->Value=source.Value;stored->Identity=source.Identity;
    queue.Map[slot]=stored;++queue.Size;
}
void Pop_Message_Front(Message_Queue& queue) noexcept {
    if(!queue.Size)return;
    game_stl::Tidy(&queue.Map[queue.Offset&(queue.Capacity-1)]->Text);
    --queue.Size;if(!queue.Size)queue.Offset=0;else ++queue.Offset;
}
void Clear_Messages(void* object) noexcept {
    auto& queue=*static_cast<Message_Queue*>(object);
    while(queue.Size){game_stl::Tidy(&queue.Map[(queue.Offset+queue.Size-1)&(queue.Capacity-1)]->Text);--queue.Size;if(!queue.Size)queue.Offset=0;}
    for(auto i=queue.Capacity;i>0;--i)if(queue.Map[i-1])game_stl::Game_Delete(queue.Map[i-1],sizeof(Lobby_Message));
    if(queue.Map)game_stl::Deallocate_Bytes(queue.Map,queue.Capacity*8);
    queue.Map=nullptr;queue.Capacity=0;
}
}
namespace leaf {
void Copy_Construct_Text_Record_D0(void*,void* dest,const void* source){engine::steam::Copy_Construct_Descriptor(*static_cast<engine::steam::Lobby_Descriptor*>(dest),*static_cast<const engine::steam::Lobby_Descriptor*>(source));}
void* Insert_Text_Record208_SL(void* self,void* position,const void* value){return engine::steam::Insert_Descriptor(*static_cast<engine::steam::Lobby_Descriptors*>(self),static_cast<engine::steam::Lobby_Descriptor*>(position),*static_cast<const engine::steam::Lobby_Descriptor*>(value));}
void* Move_Five_Text_Records_KO(void* first,void* last,void* out){return engine::steam::Move_Construct_Descriptors(static_cast<engine::steam::Lobby_Descriptor*>(first),static_cast<engine::steam::Lobby_Descriptor*>(last),static_cast<engine::steam::Lobby_Descriptor*>(out));}
void* Move_Lobby_Session_Descriptor_CW(void* self,void* source){engine::steam::Move_Assign_Descriptor(*static_cast<engine::steam::Lobby_Descriptor*>(self),*static_cast<engine::steam::Lobby_Descriptor*>(source));return self;}
void Grow_Deque_Map_SR(void* self,std::uint64_t requested){engine::steam::Grow_Deque_Map(self,requested);}
void Clear_Ring_LH(void* self){engine::steam::Clear_Messages(self);}
std::uint64_t Enqueue_Named_Record_TB(void* self,const void* value){const auto& message=*static_cast<const engine::steam::Lobby_Message*>(value);engine::steam::Append_Message(*reinterpret_cast<engine::steam::Message_Queue*>(static_cast<std::uint8_t*>(self)+0x2e8),message);return message.Identity;}
}
REIMPL_REPLACE(0x14007a5c0,leaf::Copy_Construct_Text_Record_D0);
REIMPL_REPLACE(0x1400799f0,leaf::Insert_Text_Record208_SL);
REIMPL_REPLACE(0x14007a3b0,leaf::Move_Five_Text_Records_KO);
REIMPL_REPLACE(0x14007bd10,leaf::Move_Lobby_Session_Descriptor_CW);
REIMPL_REPLACE(0x14007b3d0,engine::steam::Destroy_Descriptors);
REIMPL_REPLACE(0x14007c6b0,leaf::Grow_Deque_Map_SR);
REIMPL_REPLACE(0x14007c950,leaf::Clear_Ring_LH);
REIMPL_REPLACE(0x1400711f0,leaf::Enqueue_Named_Record_TB);
