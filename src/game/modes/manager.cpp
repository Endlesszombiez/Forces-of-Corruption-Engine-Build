#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "manager.hpp"
#include "resources.hpp"
#include "game/config/multiplayer.hpp"
#include "game/signals/generator.hpp"
#include "game/text/mode_fonts.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include <array>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
namespace engine::modes {
namespace {
enum class Phase {Raw,Constructing,Live,Destroying};
constinit Phase phase=Phase::Raw;
constinit bool exit_registered=false;
struct Table {void*(*Delete)(void*,std::uint32_t);};
constinit const Table table{Delete_Manager};
struct Destruction {
 void* Self;bool Delete;Destruction* Previous;
 static thread_local Destruction* Active;
 Destruction(void* self,bool remove):Self(self),Delete(remove),Previous(Active){Active=this;if(Self==Manager_Storage())phase=Phase::Destroying;}
 ~Destruction(){engine::text::Shutdown_Mode_Fonts(Self);Active=Previous;if(Self==Manager_Storage())phase=Phase::Raw;else if(Delete)game_stl::Game_Delete(Self,0x200);}
};
thread_local Destruction* Destruction::Active=nullptr;
void Finish(void* self,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==self){d->Delete|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(self,Finish,remove))return;
 Destruction scope(self,remove);auto* bytes=static_cast<unsigned char*>(self);
 auto store=[&]<class T>(std::size_t offset,T value){std::memcpy(bytes+offset,&value,sizeof(T));};
 store(0x18,UINT64_MAX);store(0x38,std::uint64_t{0});store(0x0,&table);
 store(0x58,std::uint64_t{0});store(0xb0,std::uint16_t{0});store(0x24,std::uint64_t{0});store(0x1e5,std::uint8_t{0});
 store(0xb4,std::uint32_t{0});store(0xa8,std::uint64_t{0});store(0x88,std::uint64_t{0});store(0x90,std::uint64_t{0});
 store(0x20,std::uint32_t{0});store(0x34,std::uint8_t{0});store(0x80,std::uint32_t{1});store(0x30,std::uint32_t{1});
 Destroy_Vote_Resources(bytes+0x180);Destroy_Mode_Request(bytes+0xf0);
 game_stl::Tidy(reinterpret_cast<game_stl::String*>(bytes+0x60));Destroy_Mode_Vector(bytes+0x40);
 // The derived completion runs only once all delivery frames have unwound.
 // Signal0 callbacks may upgrade deletion;scope retains the complete owner.
 engine::signals::Destroy_Owner_Generator(self,const_cast<Table*>(&table),Finish);
}
void AtExit(){Shutdown_Manager();}
}
void Install_Map_Load_Callback() noexcept {Map_Load_Callback()=&leaf::Load_Map_AAP;}
bool Manager_Initialized() noexcept{return phase==Phase::Live;}
void* Construct_Manager(void* self){
 auto* g=static_cast<ModeManagerGlobals*>(self);engine::signals::Construct_Generator(self);g->VTable=const_cast<Table*>(&table);
 // Vote construction initializes its full owned prefix before its sole allocation.
 // All earlier containers are nonallocating and ready for rollback at that point.
    g->TextSize = 0; g->TextCapacity = 15; g->Scale = 1.0f; // .rdata 140802a40 / 1407ffaf8
    Construct_Mode_Vector(&g->ModesVTable);
    g->InvalidHandle = UINT64_MAX; g->State20 = 0; g->State28 = 0;
    g->Enabled = 1; g->Flag34 = 0; g->Pointer38 = nullptr;
    g->ModesPointer = 0; g->ModesCounts = 0; g->State58 = 0; g->TextBuffer = 0;
    g->State80 = 1; g->Pointer88 = 0; g->State90 = 0;
    g->PointerA8 = 0; g->FlagsB0 = 0; g->StateB4 = 0; g->StateB8 = 1;
    engine::config::Snapshot_Multiplayer_Options(g->RenderSelection);
    g->PointerE0 = 0; g->FlagE8 = 0;
    *reinterpret_cast<std::uint64_t*>(g->Text100.Buffer) = 0; g->Text100.Capacity = 15;
    *reinterpret_cast<std::uint64_t*>(g->Text120.Buffer) = 0; g->Text120.Capacity = 15;
    *reinterpret_cast<std::uint64_t*>(g->Text148.Buffer) = 0; g->Text148.Capacity = 15;
    g->FlagF0 = 0; g->InvalidPair = UINT64_MAX; g->Mask = 0x3fffff;
    g->Text100.Size = 0; g->Text120.Size = 0; g->Pointer140 = 0; g->Text148.Size = 0;
    g->Flag168 = 0; g->State16C = 1; g->Flags170 = 0; g->State174 = 0;
    g->Flags178 = 0x100; g->Flag17A = 1;
    try{Construct_Vote_Resources(g->CountedRecords);}catch(...){Destroy_Manager(self);throw;}
    g->Pointer1D0 = 0; g->Flag1D8 = 0; g->State1DC = 0; g->Mask1E0 = 0x1000000;
    g->Flags1E4 = 0; g->State1F0 = 0; g->InvalidPair1F4 = UINT64_MAX; g->State1FC = 0;

 return self;
}
void Destroy_Manager(void* self){Finish(self,false);}
void* Delete_Manager(void* self,std::uint32_t flags){Finish(self,(flags&1)!=0);return self;}
std::int32_t Initialize_Manager(){
 if(phase==Phase::Live)return 0;
 if(phase!=Phase::Raw)throw std::logic_error("Mode manager initialization during lifetime transition");
 phase=Phase::Constructing;try{Construct_Manager(Manager_Storage());}catch(...){phase=Phase::Raw;throw;}
 phase=Phase::Live;
 if(!exit_registered){const auto result=std::atexit(AtExit);if(result){Shutdown_Manager();return result;}exit_registered=true;}
 return 0;
}
void Shutdown_Manager(){if(phase==Phase::Live)Destroy_Manager(Manager_Storage());}
}
std::int32_t leaf::Initialize_Mode_Manager_KO(){return engine::modes::Initialize_Manager();}
void leaf::Destroy_Mode_Manager_QJ(void* self){engine::modes::Destroy_Manager(self);}
REIMPL_REPLACE(0x140016fa0,leaf::Initialize_Mode_Manager_KO);
REIMPL_REPLACE(0x140289750,leaf::Destroy_Mode_Manager_QJ);
REIMPL_REPLACE(0x140289a50,engine::modes::Delete_Manager);
