#include "frame_synchronizer.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include "game/io/logging.hpp"
#include "game/io/random_history.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>
#include <stdexcept>
namespace engine::simulation {
namespace {
alignas(8) std::byte storage[kSynchronizerBytes]{};
bool initialized=false;
void* callback_owner=nullptr;
using Callback=void(*)(void*);
Callback frame_callback=nullptr,metrics_callback=nullptr;
template<class T>T& At(void* self,std::size_t offset){return *reinterpret_cast<T*>(static_cast<std::byte*>(self)+offset);}
History_Vector& Histories(void* self){return *std::launder(reinterpret_cast<History_Vector*>(static_cast<std::byte*>(self)+0xc60));}
RAMFileClass* File(void* self,unsigned i){return std::launder(reinterpret_cast<RAMFileClass*>(static_cast<std::byte*>(self)+0xc90+i*sizeof(RAMFileClass)));}
std::int32_t Signed(std::uint32_t n){return std::bit_cast<std::int32_t>(n);}
void Bind(void* self){callback_owner=self;frame_callback=Apply_Frame_Sync;metrics_callback=Apply_Performance_Metrics;}
void Unbind(void* self){if(callback_owner==self){frame_callback=metrics_callback=nullptr;callback_owner=nullptr;}}
}
std::uint32_t Game_Speed_Frequency(std::int32_t index) {
 constexpr std::uint32_t frequencies[]={10,20,30,45,60};
 if(index<0 || index>=5)throw std::out_of_range("Invalid game speed index");
 return frequencies[index];
}
std::uint32_t Next_Aligned_Frame(void* self) noexcept {
 const auto last=At<std::uint32_t>(self,0),offset=At<std::uint32_t>(self,8),period=At<std::uint32_t>(self,0xc);
 const auto next=last+1u;
 const auto signed_step=std::bit_cast<std::int32_t>(period-1u);
 const auto step=signed_step<1?1u:static_cast<std::uint32_t>(signed_step);
 auto result=offset+step+next;
 if(period)result=(result/period)*period;
 return !offset && result==last?next:result;
}
REIMPL_REPLACE(0x14027cf30,Next_Aligned_Frame);
std::int32_t Snap_Frame(void* self,std::int32_t value,bool enabled){
 if(!enabled)return value;const auto limit=At<std::int32_t>(self,0x30);if(limit<=value || value<At<std::int32_t>(self,0x2c)){const auto step=At<std::int32_t>(self,0xc);if(!step || (value==INT32_MIN && step==-1))throw std::domain_error("Invalid scheduled frame modulus");if(value%step==0)return value;if(!limit || limit<=value){const auto sum=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(step)+static_cast<std::uint32_t>(value));if(sum==INT32_MIN && step==-1)throw std::domain_error("Invalid wrapped scheduled frame modulus");return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(sum)-static_cast<std::uint32_t>(sum%step));}}return limit;
}
void Reset_Frame_History(void* self) noexcept {auto& h=*static_cast<Frame_History*>(self);for(auto& row:h.Frames)row={UINT32_MAX,0,0};h.Latest=UINT32_MAX;/* Estimated is intentionally untouched. */}
void* Construct_Frame_History(void* self) noexcept {Reset_Frame_History(self);return self;}
void Reset_Synchronizer(void* self){
 for(auto offset:{0x00,0x08,0x28,0x38,0xb0a0,0xb0a8})At<std::uint64_t>(self,offset)=0;
 std::memset(static_cast<std::byte*>(self)+0x4c,0,8);
 for(auto offset:{0x30,0x40,0x48,0xc80,0xc88})At<std::uint32_t>(self,offset)=0;
 for(auto offset:{0x10,0xb090,0xb094})At<std::uint32_t>(self,offset)=2;
 At<std::uint64_t>(self,0x18)=30;At<std::uint32_t>(self,0x20)=30;At<float>(self,0x24)=1.0f/30.0f;At<std::uint32_t>(self,0x34)=1;
 At<std::uint64_t>(self,0xb098)=2;At<std::uint8_t>(self,0x14)=0;
 for(auto offset:{0xb0b0,0xb0b2,0xb0b5})At<std::uint16_t>(self,offset)=0;
 Reset_Frame_History(static_cast<std::byte*>(self)+0x54);
 auto& histories=Histories(self);for(int i=0;i<histories.Count();++i)if(histories[i])Reset_Frame_History(histories[i]);
 auto* metrics=At<Player_Metrics*>(self,0xc78);for(int i=0;i<players::kPlayerCapacity;++i)metrics[i]={0,0};
}
void* Construct_Synchronizer(void* self){
 Reset_Frame_History(static_cast<std::byte*>(self)+0x54);
 auto* histories=new(static_cast<std::byte*>(self)+0xc60)History_Vector;
 At<Player_Metrics*>(self,0xc78)=nullptr;unsigned files=0;
 try{
  for(;files<256;++files)new(static_cast<std::byte*>(self)+0xc90+files*sizeof(RAMFileClass))RAMFileClass;
  for(int i=0;i<players::kPlayerCapacity;++i){auto* h=static_cast<Frame_History*>(foundation::Allocate(sizeof(Frame_History)));Construct_Frame_History(h);try{histories->Append(h);}catch(...){foundation::Deallocate(h);throw;}}
  At<Player_Metrics*>(self,0xc78)=static_cast<Player_Metrics*>(foundation::Allocate(players::kPlayerCapacity*sizeof(Player_Metrics)));
  At<std::uint8_t>(self,0xb0b4)=0;At<std::int32_t>(self,0x44)=0;Reset_Synchronizer(self);
 }catch(...){for(int i=0;i<histories->Count();++i)foundation::Deallocate((*histories)[i]);foundation::Deallocate(At<Player_Metrics*>(self,0xc78));At<Player_Metrics*>(self,0xc78)=nullptr;while(files)File(self,--files)->~RAMFileClass();histories->~History_Vector();throw;}
 // Publish only after all owned allocations and reset succeed.
 Bind(self);return self;
}
void Destroy_Synchronizer(void* self) noexcept {
 Unbind(self);auto& histories=Histories(self);for(int i=0;i<histories.Count();++i)foundation::Deallocate(histories[i]);histories.Clear();foundation::Deallocate(At<Player_Metrics*>(self,0xc78));At<Player_Metrics*>(self,0xc78)=nullptr;
 for(unsigned i=256;i;)File(self,--i)->~RAMFileClass();histories.~History_Vector();
}
void Shutdown_Synchronizer() noexcept {if(initialized){initialized=false;Destroy_Synchronizer(storage);}}
int Initialize_Synchronizer(){
 if(initialized)return 0;
 static const bool exit=[] {if(std::atexit(Shutdown_Synchronizer))throw std::runtime_error("Frame synchronizer exit registration failed");return true;}();(void)exit;
 Construct_Synchronizer(storage);initialized=true;return 0;
}
void* Peek_Synchronizer() noexcept{return initialized?storage:nullptr;}
void* Synchronizer_Storage(){Initialize_Synchronizer();return storage;}
void Sample_Render_Frame(void* self,std::int32_t time){
 auto& calls=At<std::uint32_t>(self,4);++calls;auto& start=At<std::uint32_t>(self,0x4c);auto& base=At<std::uint32_t>(self,0x48);const auto now=static_cast<std::uint32_t>(time);
 if(!start){base=At<std::uint32_t>(self,0);start=now;}if(now-start>1000){start=now;At<std::uint32_t>(self,0x40)=calls-base;base=calls;}
}
void Sample_Simulation_Frame(void* self,std::int32_t time){
 auto& frame=At<std::uint32_t>(self,0);++frame;At<std::uint8_t>(self,0x14)=1;auto& start=At<std::uint32_t>(self,0x3c);auto& base=At<std::uint32_t>(self,0x38);const auto now=static_cast<std::uint32_t>(time);
 if(!start){base=frame;start=now;}if(now-start>1000){start=now;At<std::uint32_t>(self,0x1c)=frame-base;base=frame;}
 if(engine::logging::Random_History())engine::logging::Write_File(engine::logging::Random_History_Name(),"Frame %d\n",Signed(frame));
}
void Add_Render_Cost(void* self,std::uint32_t elapsed){auto& seconds=At<float>(self,0xb09c);seconds=static_cast<float>(static_cast<std::int64_t>(elapsed))/1000.0f+seconds;}
std::uint32_t Player_FPS(void* self,std::int32_t player){if(player==leaf::Current_Pointer_Field_4C(players::Primary_Field<void>()))return At<std::uint32_t>(self,0x40);return At<Player_Metrics*>(self,0xc78)[player].FPS;}
void Apply_Performance_Metrics(void* event){const auto id=At<std::int32_t>(event,0x24);if(id>=0 && id<players::kPlayerCapacity && callback_owner){At<Player_Metrics*>(callback_owner,0xc78)[id]={At<std::uint32_t>(event,0x28),At<std::uint32_t>(event,0x2c)};}}
void Apply_Frame_Sync(void* event){
 if(!callback_owner)return;auto* self=callback_owner;const auto a=static_cast<std::int32_t>(At<std::int8_t>(event,0x48));const auto b=static_cast<std::int32_t>(At<std::int8_t>(event,0x49));auto& interval=At<std::int32_t>(self,8);const auto old=interval;interval=a;
 auto& step=At<std::int32_t>(self,0xc);if(a>old){const auto frame=At<std::uint32_t>(self,0);const bool first=!step;At<std::uint32_t>(self,0x2c)=frame+static_cast<std::uint32_t>(old);step=b;const auto next=frame-static_cast<std::uint32_t>(old)+static_cast<std::uint32_t>(a);At<std::uint32_t>(self,0x30)=next;
 if(!first){const auto dividend=Signed(next+2u*static_cast<std::uint32_t>(b));if(!b || (dividend==INT32_MIN && b==-1))throw std::domain_error("Invalid frame synchronization division");At<std::uint32_t>(self,0x30)=static_cast<std::uint32_t>(dividend)-static_cast<std::uint32_t>(dividend%b);}}
 else step=b;
}
void Dispatch_Frame_Sync(void* event){if(auto callback=frame_callback)callback(event);}
void Dispatch_Performance_Metrics(void* event){if(auto callback=metrics_callback)callback(event);}
}
