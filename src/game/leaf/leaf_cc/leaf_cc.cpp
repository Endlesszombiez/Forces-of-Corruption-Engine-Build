#include "game/players/deferred_players.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/string_case.hpp"
// Original names unknown. Layouts describe only fields read or written here.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/collision/collision_common.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstring>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"

namespace leaf { std::int32_t Clamped_Count_Gap(void* self); }
namespace {
struct TeamObject {
    std::uint8_t Pad00[0x58];
    std::int32_t OwnerIndex;
    std::uint8_t Pad5c[0xb8-0x5c];
    void* TeamData;
    std::uint8_t Padc0[0x298-0xc0];
    void* Type;
    std::uint8_t Pad2a0[0x336-0x2a0];
    std::uint8_t TeamBehaviorIndex;
    std::uint8_t Pad337[0x3a0-0x337];
    std::uint8_t StateFlags;
};
static_assert(offsetof(TeamObject, OwnerIndex)==0x58);
static_assert(offsetof(TeamObject, TeamData)==0xb8);
static_assert(offsetof(TeamObject, Type)==0x298);
static_assert(offsetof(TeamObject, TeamBehaviorIndex)==0x336);
static_assert(offsetof(TeamObject, StateFlags)==0x3a0);
struct TeamEntries {
    std::uint8_t Pad00[0xc0];
    DynamicVectorClass<TeamObject*> Objects;
    std::uint8_t Padd8[0xf0-0xd8];
    DynamicVectorClass<TeamObject*> Pending;
};
static_assert(offsetof(TeamEntries,Objects)==0xc0);
static_assert(offsetof(TeamEntries,Pending)==0xf0);
struct TeamBehavior {
    std::uint8_t Pad00[0x18];
    std::uint8_t Listener[0x10];
    TeamObject* Owner;
};
static_assert(offsetof(TeamBehavior,Listener)==0x18);
static_assert(offsetof(TeamBehavior,Owner)==0x28);
struct TypeName {
    std::uint8_t Pad00[0xf8];
    std::string Name;
};
static_assert(offsetof(TypeName,Name)==0xf8);
struct StringPairOwner {
    std::uint8_t Pad00[0x268];
    DynamicVectorClass<std::string> Pairs;
};
static_assert(offsetof(StringPairOwner,Pairs)==0x268);
struct Faction {
    std::uint8_t Pad00[0x108];
    std::uint8_t Neutral;
};
static_assert(offsetof(Faction,Neutral)==0x108);
struct FactionHolder {
    std::uint8_t Pad00[0x68];
    Faction* SelectedFaction;
};
static_assert(offsetof(FactionHolder,SelectedFaction)==0x68);
struct FactionSelectionContext {
    std::uint8_t Pad00[0x638];
    FactionHolder* Holder;
};
static_assert(offsetof(FactionSelectionContext,Holder)==0x638);
struct SelectionDialog {
    std::uint8_t Pad00[0x228];
    FactionSelectionContext* Context;
};
static_assert(offsetof(SelectionDialog,Context)==0x228);
// Multiplayer options/configuration layouts are owned by game/config/multiplayer.hpp.
struct ObjectKeyRecord {
    std::uint32_t Value;
    std::uint32_t Untouched04;
    void* Object;
    std::uint64_t Saved;
    std::uint32_t Flags;
};
static_assert(offsetof(ObjectKeyRecord,Object)==8);
static_assert(offsetof(ObjectKeyRecord,Saved)==0x10);
static_assert(offsetof(ObjectKeyRecord,Flags)==0x18);
struct FogAges {
    std::uint8_t* Levels;
    std::uint16_t* Ages;
    std::uint8_t* Gaps;
    std::uint8_t Pad18[8];
    std::int32_t Count;
    std::uint8_t Pad24[0x50-0x24];
    std::uint8_t Dirty;
};
static_assert(offsetof(FogAges,Count)==0x20);
static_assert(offsetof(FogAges,Dirty)==0x50);
struct DwordVector { std::uint32_t* Begin; std::uint32_t* End; std::uint32_t* Capacity; };
static_assert(sizeof(DwordVector)==0x18);
struct Formation {
    std::uint8_t Pad00[0x288];
    std::uint32_t Index;
};
static_assert(offsetof(Formation,Index)==0x288);
struct FormationOwner {
    std::uint8_t Pad00[0x10];
    Formation** Begin;
    Formation** End;
    Formation** Capacity;
};
static_assert(offsetof(FormationOwner,Begin)==0x10);
struct PlayerQuit {
    std::uint8_t Pad00[0x64];
    std::uint8_t Quit;
};
static_assert(offsetof(PlayerQuit,Quit)==0x64);
}
namespace leaf {
void Append_Unteamed_Object_CC(void* self, void* object) {
    auto* owner=static_cast<TeamBehavior*>(self);
    auto* item=static_cast<TeamObject*>(object);
    if(item->TeamBehaviorIndex!=0xff) return;
    auto* data=static_cast<TeamEntries*>(owner->Owner->TeamData);
    auto& pending=data->Pending;
    const auto capacity=static_cast<std::int32_t>(pending.VectorMax);
    if(pending.ActiveCount>=capacity) {
        const auto growth=capacity/10>10?capacity/10:10;
        Resize_Pointer_Vector_BV(&pending,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth),0,1);
    }
    pending.Vector[pending.ActiveCount]=item;
    ++pending.ActiveCount;
    // The target is its SignalGeneratorClass base at +38.
    struct SignalTarget {std::uint8_t Pad00[0x38]; std::uint8_t Signal;};
    static_assert(offsetof(SignalTarget,Signal)==0x38);
    leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),&static_cast<SignalTarget*>(object)->Signal,owner->Listener,std::int32_t{0x10});
    leaf::Forward_To_Child_100_Plus8_Via_14037ce30(owner->Owner,item);
}
REIMPL_REPLACE(0x1403f53a0,Append_Unteamed_Object_CC);

bool First_Eligible_Team_Object_Is_Hostile_CC(void*,void* object) {
    auto* owner=static_cast<TeamObject*>(object);
    auto* data=static_cast<TeamEntries*>(owner->TeamData);
    for(std::int32_t i=0;i<data->Objects.ActiveCount;++i) {
        auto* item=data->Objects.Vector[i];
        if(item==nullptr) return true;
        if((item->StateFlags&2)==0 && static_cast<std::uint8_t>(Get_Object_Gate(item))==0) {
            void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner->OwnerIndex);
            return !leaf::Child_Id_Lookup_Then_Flag_Clear(item,player,std::uint8_t{1});
        }
    }
    return false;
}
REIMPL_REPLACE(0x1403fa370,First_Eligible_Team_Object_Is_Hostile_CC);

void Remove_Object_Mode_Name_Pair_CC(void* self,void* object,std::uint8_t land) {
    if(!object) return;
    auto* owner=static_cast<StringPairOwner*>(self);
    auto* item=static_cast<TeamObject*>(object);
    for(std::int32_t i=0;i<owner->Pairs.ActiveCount;i+=2) {
        const auto* type=static_cast<const TypeName*>(item->Type);
        if(foundation::Compare_Case_Insensitive(type->Name.c_str(),owner->Pairs.Vector[i].c_str())==0 &&
           foundation::Compare_Case_Insensitive(owner->Pairs.Vector[i+1].c_str(),(land?"land":"space"))==0) {
            leaf::Remove_String_Vector_Entry_CG(&owner->Pairs,i+1);
            leaf::Remove_String_Vector_Entry_CG(&owner->Pairs,i);
            return;
        }
    }
}
REIMPL_REPLACE(0x140448cb0,Remove_Object_Mode_Name_Pair_CC);

bool Faction_Selection_Mode_Matches_CC(void* self,void* object,std::uint32_t mode) {
    auto* owner=static_cast<SelectionDialog*>(self);
    auto* selected=owner->Context->Holder->SelectedFaction;
    void* info=static_cast<void*>(leaf::Get_Cached_Owner_Value_KR(object));
    auto* faction=reinterpret_cast<Faction*>(leaf::Owner_Id_Or_First_Flagged_JL((&engine::factions::Primary()),info));
    // Both lookups run even for mode 0 and out-of-range modes.
    switch(mode) {
      case 0:return true;
      case 1:return selected==faction;
      case 2:return faction->Neutral!=0;
      case 3:return faction!=selected && faction->Neutral==0;
      case 4:return faction->Neutral!=0 || faction==selected;
      case 5:return faction->Neutral!=0 || faction!=selected;
      case 6:return faction->Neutral==0;
      default:return false;
    }
}
REIMPL_REPLACE(0x140455ce0,Faction_Selection_Mode_Matches_CC);

// Multiplayer option entry and registration moved to game/config/multiplayer.cpp.

std::uint32_t Load_Object_Key_Record_CC(void* self,ChunkReaderClass* reader) {
    if(!reader) return 0;
    auto* record=static_cast<ObjectKeyRecord*>(self);
    bool ok=true;
    while(reader->Open_Chunk()) {
        if(reader->Cur_Chunk_Id()==0) {
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                  case 0:reader->Read(&record->Value,4,nullptr);break;
                  case 1:{
                    std::int32_t id=0;
                    ok &= reader->Read(&id,4,nullptr);
                    record->Object=static_cast<void*>(leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id));
                    break;
                  }
                  case 2:reader->Read(&record->Saved,8,nullptr);break;
                  case 3:reader->Read(&record->Flags,4,nullptr);break;
                  default:break;
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return ok?1u:0u;
}
REIMPL_REPLACE(0x1404ad5b0,Load_Object_Key_Record_CC);

void Advance_Fog_Ages_CC(void* self) {
    auto* fog=static_cast<FogAges*>(self);
    for(std::int32_t i=0;i<fog->Count;++i) {
        if(fog->Ages[i]==0) {
            const auto value=fog->Levels[i];
            if(value<0xef) {
                if(value>=0x10) {fog->Levels[i]=0xff;fog->Gaps[i]=0;}
                else {
                    if(value==0) fog->Levels[i]=0xef;
                    else {
                        const float quotient=static_cast<float>(value)/16.0f;
                        const float reversed=1.0f-quotient;
                        const auto converted=static_cast<std::int32_t>(reversed*16.0f);
                        fog->Levels[i]=static_cast<std::uint8_t>(converted-0x11);
                    }
                    fog->Gaps[i]=static_cast<std::uint8_t>(Clamped_Count_Gap(fog));
                }
            }
        }
        if(fog->Ages[i]<0xffff) ++fog->Ages[i];
    }
    fog->Dirty=1;
}
REIMPL_REPLACE(0x1404c1560,Advance_Fog_Ages_CC);

void Assign_Registered_Owned_Cstr_CC(void* self,const std::string* text) {
    foundation::Assign_Name_Reference_Text(self,text->c_str());
}
REIMPL_REPLACE(0x1404c5360,Assign_Registered_Owned_Cstr_CC);

std::uint32_t Load_Dword_Micro_Vector_CC(ChunkReaderClass* reader,void* vector) {
    auto* values=static_cast<DwordVector*>(vector);
    values->End=values->Begin;
    bool ok=true;
    while(reader->Open_Micro_Chunk()) {
        if(reader->Cur_Micro_Chunk_Id()==3) {
            std::uint32_t value;
            ok &= reader->Read(&value,4,nullptr);
            if(ok) {
                if(values->End==values->Capacity) leaf::Insert_Dword_Reallocate_TA(values,values->End,&value);
                else *values->End++=value;
            }
        }
        reader->Close_Micro_Chunk();
    }
    return ok?1u:0u;
}
REIMPL_REPLACE(0x1404d0d70,Load_Dword_Micro_Vector_CC);

void* Create_Indexed_Formation_CC(void* self) {
    auto* owner=static_cast<FormationOwner*>(self);
    void* storage=game_stl::Game_New(0x290);
    if(!storage) return nullptr;
    Formation* formation;
    try { formation=static_cast<Formation*>(leaf::Construct_Formation_LU(storage)); }
    catch(...) { game_stl::Game_Delete(storage,0x290); throw; }
    auto* next=&engine::modes::Next_Formation_Id();
    const auto index=*next;
    *next=index+1;
    formation->Index=index;
    try {
        if(owner->End==owner->Capacity) leaf::Insert_Qword_SV(&owner->Begin,owner->End,&formation);
        else *owner->End++=formation;
    } catch(...) {
        // Unpublished constructor output has no subscriptions or attachments.
        leaf::Destroy_Formation_QK(static_cast<unsigned char*>(storage)+0x10);
        game_stl::Game_Delete(storage,0x290); throw;
    }
    tiny::Set_Qword_Field<0x220>(formation,reinterpret_cast<std::uint64_t>(owner));
    return formation;
}
REIMPL_REPLACE(0x1404f6fb0,Create_Indexed_Formation_CC);

void Mark_Player_Quit_And_Queue_CC(std::int32_t index) {
    auto* player=static_cast<PlayerQuit*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index));
    player->Quit=1;
    leaf::Send_Player_Quit_Event_ZB(statics::Quit_Handler_Singleton(),player);
    ::players::Append_Deferred_Player(index);
}
REIMPL_REPLACE(0x1404994c0,Mark_Player_Quit_And_Queue_CC);
}
