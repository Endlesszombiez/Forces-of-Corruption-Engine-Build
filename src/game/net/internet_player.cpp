#include "game/net/internet_player.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "core/hook.hpp"
#include <Windows.h>
namespace engine::net {
namespace {
using Deleting_Function=void*(*)(void*,std::uint32_t) noexcept;
struct Vector_Table {Deleting_Function Delete;};
const Vector_Table clan_table{Delete_Clan_Vector},value_table{Delete_Player_Value_Vector};
template<class T,class Destroy> void* Delete_Record(void* object,std::uint32_t flags,Destroy destroy) noexcept {
    auto* first=static_cast<T*>(object);
    if(flags&2){
        auto* cookie=reinterpret_cast<std::uint64_t*>(first)-1;
        const auto count=*cookie;
        for(auto i=count;i>0;--i)destroy(first+i-1);
        if(flags&1)foundation::Deallocate_Sized(cookie,count*sizeof(T)+8);
        return cookie;
    }
    destroy(first);
    if(flags&1)foundation::Deallocate_Sized(first,sizeof(T));
    return first;
}
template<class T> void Finish_Vector(DynamicVectorClass<T>& vector) noexcept {
    vector.Vector=nullptr;vector.ActiveCount=0;vector.VectorMax=0;
    // Preserve IsAllocated, including its sign-bit representation.
}
}
void* Delete_Clan_Record(void* object,std::uint32_t flags) noexcept {
    return Delete_Record<Clan_Record>(object,flags,[](Clan_Record* record){game_stl::Tidy(&record->Text);});
}
void Destroy_Clan_Vector(void* object) noexcept {
    auto& vector=*static_cast<DynamicVectorClass<Clan_Record>*>(object);
    vector.VTable=const_cast<Vector_Table*>(&clan_table);
    if(!vector.Vector)return;
    // The recovered process-heap branch frees raw storage without element dtors.
    if(vector.IsAllocated)HeapFree(GetProcessHeap(),0,vector.Vector);
    else Delete_Clan_Record(vector.Vector,3);
    Finish_Vector(vector);
}
void Destroy_Player_Value_Vector(void* object) noexcept {
    auto& vector=*static_cast<DynamicVectorClass<Player_Value>*>(object);
    vector.VTable=const_cast<Vector_Table*>(&value_table);
    if(!vector.Vector)return;
    if(vector.IsAllocated)HeapFree(GetProcessHeap(),0,vector.Vector);
    else foundation::Deallocate(vector.Vector);
    Finish_Vector(vector);
}
void* Delete_Clan_Vector(void* object,std::uint32_t flags) noexcept {
    Destroy_Clan_Vector(object);if(flags&1)foundation::Deallocate_Sized(object,0x18);return object;
}
void* Delete_Player_Value_Vector(void* object,std::uint32_t flags) noexcept {
    Destroy_Player_Value_Vector(object);if(flags&1)foundation::Deallocate_Sized(object,0x18);return object;
}
void Initialize_Player_Vectors(void* object) noexcept {
    auto& player = *static_cast<Internet_Player*>(object);
    player.Clans.VTable = const_cast<Vector_Table*>(&clan_table);
    player.Values.VTable = const_cast<Vector_Table*>(&value_table);
}
void Destroy_Internet_Player(void* object) noexcept {
    auto& player=*static_cast<Internet_Player*>(object);
    Destroy_Player_Value_Vector(&player.Values);
    game_stl::Tidy(&player.Text188);game_stl::Tidy(&player.Text168);
    if(player.Records.First)game_stl::Free_Storage(&player.Records);
    Destroy_Clan_Vector(&player.Clans);
    game_stl::Tidy(&player.TextE8);game_stl::Tidy(&player.TextC8);
    game_stl::Tidy(&player.Text40);game_stl::Tidy(&player.Text20);game_stl::Tidy(&player.Name);
}
void* Delete_Internet_Player(void* object,std::uint32_t flags) noexcept {
    return Delete_Record<Internet_Player>(object,flags,Destroy_Internet_Player);
}
void Destroy_Internet_Players(void* object) noexcept {
    auto& vector=*static_cast<Internet_Players*>(object);
    if(!vector.First)return;
    for(auto* p=vector.First;p!=vector.Last;++p)Destroy_Internet_Player(p);
    game_stl::Free_Storage(&vector);
}
}
namespace leaf {
void Destroy_Internet_Player_KO(void* self){engine::net::Destroy_Internet_Player(self);}
void Tidy_Internet_Player_Vector_KU(void* self){engine::net::Destroy_Internet_Players(self);}
void* Delete_Internet_Player_PC(void* self,std::uint32_t flags){return engine::net::Delete_Internet_Player(self,flags);}
void* Destroy_Record28_Vector(void* self,std::uint32_t flags){return engine::net::Delete_Clan_Record(self,flags);}
}
REIMPL_REPLACE(0x14001ece0,leaf::Destroy_Internet_Player_KO);
REIMPL_REPLACE(0x14007b310,leaf::Tidy_Internet_Player_Vector_KU);
REIMPL_REPLACE(0x14001f270,leaf::Delete_Internet_Player_PC);
REIMPL_REPLACE(0x14001f160,leaf::Destroy_Record28_Vector);
REIMPL_REPLACE(0x14001e950,engine::net::Destroy_Clan_Vector);
REIMPL_REPLACE(0x14001f670,engine::net::Delete_Clan_Vector);
REIMPL_REPLACE(0x14001ea30,engine::net::Destroy_Player_Value_Vector);
REIMPL_REPLACE(0x14001f6f0,engine::net::Delete_Player_Value_Vector);
