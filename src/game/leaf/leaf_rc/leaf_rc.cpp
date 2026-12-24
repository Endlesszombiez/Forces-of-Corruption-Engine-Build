#include "game/ability/income_stream_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/lua/script/story_plot_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_lifecycle.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/gui_manager.hpp"
#include "game/render/teletype_text.hpp"
#include "game/foundation/integer_parsing.hpp"
// Recovery group rc. Partial layouts follow the named instruction operands.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/foundation/identity_map.hpp"
#include <cstddef>
#include <cstring>

namespace {
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Interface {
    void** Vtable;
};
static_assert(offsetof(Interface, Vtable) == 0x0);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct DisabledFlag {
    std::uint8_t Pad_0[0x3b];
    std::uint8_t Disabled;
};
static_assert(offsetof(DisabledFlag, Disabled) == 0x3b);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct LookupObject {
    std::uint8_t Pad_0[0x298];
    DisabledFlag* State;
};
static_assert(offsetof(LookupObject, State) == 0x298);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct LookupManager {
    std::uint8_t Pad_0[0x18];
    void* Objects;
};
static_assert(offsetof(LookupManager, Objects) == 0x18);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Ability {
    std::uint8_t Pad_0[0x18];
    game_stl::String Name;
    std::uint8_t Pad_38[0x28];
    void* Categories;
    std::uint8_t Pad_68[0x10];
    std::int32_t TypeCount;
    std::uint8_t Pad_7c[0xfc];
    float DamageBonus;
};
static_assert(offsetof(Ability, Name) == 0x18);
static_assert(offsetof(Ability, Categories) == 0x60);
static_assert(offsetof(Ability, TypeCount) == 0x78);
static_assert(offsetof(Ability, DamageBonus) == 0x178);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Connections {
    std::uint8_t Pad_0[0x18];
    Interface* Member;
    void* Storage;
    std::uint8_t Owned;
};
static_assert(offsetof(Connections, Member) == 0x18);
static_assert(offsetof(Connections, Storage) == 0x20);
static_assert(offsetof(Connections, Owned) == 0x28);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Camera {
    void* Vtable;
    std::uint8_t Pad_8[0x10];
    Interface* Reference;
};
static_assert(offsetof(Camera, Vtable) == 0x0);
static_assert(offsetof(Camera, Reference) == 0x18);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct StoryWrapper {
    std::uint8_t Pad_0[0x28];
    std::uint8_t Listener[0x10];
};
static_assert(offsetof(StoryWrapper, Listener) == 0x28);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct EnterEvent {
    std::uint8_t Pad_0[0x360];
    std::uint8_t NamesA[0x18];
    std::uint8_t NamesB[0x18];
    std::uint8_t NamesC[0x18];
};
static_assert(offsetof(EnterEvent, NamesA) == 0x360);
static_assert(offsetof(EnterEvent, NamesB) == 0x378);
static_assert(offsetof(EnterEvent, NamesC) == 0x390);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Evaluator {
    std::uint8_t Pad_0[0x88];
    std::uint8_t Listener[0x10];
    std::uint8_t Pad_98[0x18];
    std::uint8_t Map[0x58];
};
static_assert(offsetof(Evaluator, Listener) == 0x88);
static_assert(offsetof(Evaluator, Map) == 0xb0);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct PointerList {
    std::uint8_t Pad_0[0x8];
    std::uint8_t VectorVtable[8];
    void** Data;
    std::int32_t Count;
};
static_assert(offsetof(PointerList, VectorVtable) == 0x8);
static_assert(offsetof(PointerList, Data) == 0x10);
static_assert(offsetof(PointerList, Count) == 0x18);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct ListOwner {
    std::uint8_t Pad_0[0x120];
    PointerList* List;
};
static_assert(offsetof(ListOwner, List) == 0x120);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct OwnerIndex {
    std::uint8_t Pad_0[0x4];
    std::int32_t Index;
};
static_assert(offsetof(OwnerIndex, Index) == 0x4);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct CreditFlag {
    std::uint8_t Pad_0[0x20a8];
    std::uint8_t CanSiphon;
};
static_assert(offsetof(CreditFlag, CanSiphon) == 0x20a8);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Player {
    std::uint8_t Pad_0[0x68];
    CreditFlag* Data;
};
static_assert(offsetof(Player, Data) == 0x68);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Teletype {
    std::uint8_t Pad_0[0xdc];
    std::uint8_t ColorA[0x10];
    std::uint8_t ColorB[0x10];
    std::uint8_t Pad_fc[0x4];
    game_stl::WString Text;
    std::uint8_t Primitive[0x48];
};
static_assert(offsetof(Teletype, ColorA) == 0xdc);
static_assert(offsetof(Teletype, ColorB) == 0xec);
static_assert(offsetof(Teletype, Text) == 0x100);
static_assert(offsetof(Teletype, Primitive) == 0x120);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Income {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad_10[0x168];
    std::uint64_t Source;
    std::uint32_t Amount;
    std::uint16_t Flags;
    std::uint8_t Enabled;
};
static_assert(offsetof(Income, Vtable) == 0x0);
static_assert(offsetof(Income, SecondaryVtable) == 0x8);
static_assert(offsetof(Income, Source) == 0x178);
static_assert(offsetof(Income, Amount) == 0x180);
static_assert(offsetof(Income, Flags) == 0x184);
static_assert(offsetof(Income, Enabled) == 0x186);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Node {
    Node* Next;
    Node* Prev;
    std::uint64_t Key;
    Interface* Object;
};
static_assert(offsetof(Node, Next) == 0x0);
static_assert(offsetof(Node, Prev) == 0x8);
static_assert(offsetof(Node, Key) == 0x10);
static_assert(offsetof(Node, Object) == 0x18);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct ObjectSet {
    std::uint8_t Pad_0[0x58];
    Node* Head;
};
static_assert(offsetof(ObjectSet, Head) == 0x58);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Mode {
    std::uint8_t Pad_0[0x3a0];
    ObjectSet** Sets;
    std::uint8_t Pad_3a8[0x10];
    std::uint8_t Map[0x58];
};
static_assert(offsetof(Mode, Sets) == 0x3a0);
static_assert(offsetof(Mode, Map) == 0x3b8);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct MapValue {
    std::uint8_t Pad_0[0x14];
    std::uint32_t Value;
};
static_assert(offsetof(MapValue, Value) == 0x14);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct StoryParameters {
    std::uint8_t Pad_0[0x360];
    std::uint32_t Number;
    std::uint32_t NameHash;
};
static_assert(offsetof(StoryParameters, Number) == 0x360);
static_assert(offsetof(StoryParameters, NameHash) == 0x364);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct SteamContext {
    std::uint8_t Pad_0[0x8];
    Interface* User;
    std::uint8_t Pad_10[0x8];
    Interface* Utils;
    Interface* Matchmaking;
    std::uint8_t Pad_28[0x8];
    void* Apps;
};
static_assert(offsetof(SteamContext, User) == 0x8);
static_assert(offsetof(SteamContext, Utils) == 0x18);
static_assert(offsetof(SteamContext, Matchmaking) == 0x20);
static_assert(offsetof(SteamContext, Apps) == 0x30);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct BombingStatus {
    std::uint8_t Pad_0[0x14];
    std::uint32_t SpecialCount;
    std::uint32_t Count;
};
static_assert(offsetof(BombingStatus, SpecialCount) == 0x14);
static_assert(offsetof(BombingStatus, Count) == 0x18);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct BombingObject {
    std::uint8_t Pad_0[0x368];
    std::uint8_t Flags;
};
static_assert(offsetof(BombingObject, Flags) == 0x368);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Clash {
    void* Vtable;
    std::uint8_t Pad_8[0x10];
    std::uint64_t Actor;
    std::uint64_t Target;
    std::uint64_t Animation;
    std::uint64_t State;
    std::uint64_t Timer;
    std::uint32_t Phase;
    std::uint8_t Pad_44[0x4];
    std::uint64_t Handle;
    std::uint8_t Active;
    std::uint8_t Pad_51[0x7];
    std::uint64_t Event;
    std::uint64_t Owner;
    std::uint8_t Pad_68[0x48];
    std::uint64_t Pending;
    std::uint64_t Result;
};
static_assert(offsetof(Clash, Vtable) == 0x0);
static_assert(offsetof(Clash, Actor) == 0x18);
static_assert(offsetof(Clash, Target) == 0x20);
static_assert(offsetof(Clash, Animation) == 0x28);
static_assert(offsetof(Clash, State) == 0x30);
static_assert(offsetof(Clash, Timer) == 0x38);
static_assert(offsetof(Clash, Phase) == 0x40);
static_assert(offsetof(Clash, Handle) == 0x48);
static_assert(offsetof(Clash, Active) == 0x50);
static_assert(offsetof(Clash, Event) == 0x58);
static_assert(offsetof(Clash, Owner) == 0x60);
static_assert(offsetof(Clash, Pending) == 0xb0);
static_assert(offsetof(Clash, Result) == 0xb8);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Record {
    game_stl::WString Text;
    std::uint8_t ColorA[0x10];
    std::uint8_t ColorB[0x10];
    std::uint8_t Pad_40[0x8];
    Interface* Object;
};
static_assert(offsetof(Record, Text) == 0x0);
static_assert(offsetof(Record, ColorA) == 0x20);
static_assert(offsetof(Record, ColorB) == 0x30);
static_assert(offsetof(Record, Object) == 0x48);
static_assert(sizeof(Record)==0x50);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct LobbyResult {
    std::uint64_t Lobby;
    std::uint8_t Pad_8[0x8];
    std::uint32_t Status;
};
static_assert(offsetof(LobbyResult, Lobby) == 0x0);
static_assert(offsetof(LobbyResult, Status) == 0x10);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct LobbyOwner {
    std::uint8_t Pad_0[0x160];
    std::uint64_t RequestedLobby;
    std::uint64_t Lobby;
    std::uint8_t Pad_170[0xe4];
    std::uint32_t State;
    std::uint8_t Pad_258[0xef];
    std::uint8_t Received;
};
static_assert(offsetof(LobbyOwner, RequestedLobby) == 0x160);
static_assert(offsetof(LobbyOwner, Lobby) == 0x168);
static_assert(offsetof(LobbyOwner, State) == 0x254);
static_assert(offsetof(LobbyOwner, Received) == 0x347);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Raster {
    std::uint8_t Active;
    std::uint8_t Pad_1[0x7];
    game_stl::String Name;
    game_stl::String Text;
    std::uint8_t Pad_48[0x20];
    std::uint64_t Handle;
    std::uint64_t Resource;
    std::uint32_t Count;
    std::uint8_t Pad_7c[0x4];
    game_stl::List ListA;
    game_stl::List ListB;
    std::uint8_t Pad_a0[0x1251];
    std::uint8_t Dirty;
    std::uint8_t Pad_12f2[0xe];
    std::uint32_t Index;
    std::uint32_t Flags;
    std::uint8_t Pad_1308[0x60];
    std::uint8_t Ready;
};
static_assert(offsetof(Raster, Active) == 0x0);
static_assert(offsetof(Raster, Name) == 0x8);
static_assert(offsetof(Raster, Text) == 0x28);
static_assert(offsetof(Raster, Handle) == 0x68);
static_assert(offsetof(Raster, Resource) == 0x70);
static_assert(offsetof(Raster, Count) == 0x78);
static_assert(offsetof(Raster, ListA) == 0x80);
static_assert(offsetof(Raster, ListB) == 0x90);
static_assert(offsetof(Raster, Dirty) == 0x12f1);
static_assert(offsetof(Raster, Index) == 0x1300);
static_assert(offsetof(Raster, Flags) == 0x1304);
static_assert(offsetof(Raster, Ready) == 0x1368);
// Original name unknown unless identified by RTTI below; fields evidenced by assigned disassembly.
struct Collision {
    std::uint8_t Pad_0[0x38];
    std::uint8_t MapPrefix[8];
    Node* Head;
    std::uint8_t Pad_48[0x30];
    std::uint8_t Map[0x58];
    std::uint8_t Pad_d0[0x8];
    Interface* Reference;
    std::uint8_t Active;
};
static_assert(offsetof(Collision, MapPrefix) == 0x38);
static_assert(offsetof(Collision, Head) == 0x40);
static_assert(offsetof(Collision, Map) == 0x78);
static_assert(offsetof(Collision, Reference) == 0xd8);
static_assert(offsetof(Collision, Active) == 0xe0);

void Delete(void* self, std::uint32_t flags, std::uint64_t size) {
    if (flags & 1) reimpl::call<void>(0x140769c94, self, size);
}

SteamContext* Context() { return engine::steam::Context_Call<SteamContext*(*)(void*)>(); }
void Warn(Ability* self, char* buffer, std::uintptr_t format) {
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,reimpl::at<const char>(format),self->Name.c_str());
    leaf::Log_Warn_Message_Popup(buffer,0,0); // INDIRECT rule 8: volatile format registers are don't-care.
}
} // namespace
namespace leaf {
bool Is_Lookup_Object_Enabled_RC(void* object, std::uintptr_t unused, std::uintptr_t third, std::uintptr_t fourth) {
    (void)unused;
    if (!object) return false;
    auto* manager=*engine::modes::Manager_Field<LookupManager*,0x38>();
    auto* found=static_cast<LookupObject*>(Pick_Result_Object_QX(manager->Objects,object,third,fourth));
    return found && !found->State->Disabled;
}
REIMPL_REPLACE(0x14003af90, leaf::Is_Lookup_Object_Enabled_RC);

std::uintptr_t CableAttackAbilityClass_Validate_RC(void* self) {
    auto result=Validate_Special_Ability_NT(self); auto* ability=static_cast<Ability*>(self);
    if (!ability->Categories && ability->TypeCount<=0) { engine::abilities::Warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate.",ability->Name.c_str()); return 0; }
    return result;
}
REIMPL_REPLACE(0x1406f3ed0, leaf::CableAttackAbilityClass_Validate_RC);

void* StoryPlotWrapper_Delete_RC(void* self, std::uint32_t flags) {
    return engine::lua::Delete_Story_Plot_Value(self,flags);
}
REIMPL_REPLACE(0x140724350, leaf::StoryPlotWrapper_Delete_RC);

// Entry implemented by game/net/connection_manager.cpp.


void* GalacticCameraClass_Delete_RC(void* self, std::uint32_t flags) {
    auto* camera=static_cast<engine::graphics::Galactic_Camera_State*>(self);camera->Vtable=engine::graphics::Galactic_Camera_Table();
    engine::graphics::Replace_Galactic_Camera_Reference(camera->Camera,nullptr);
    if(flags&1)game_stl::Game_Delete(self,0x68); return self;
}
REIMPL_REPLACE(0x1403c2b80, leaf::GalacticCameraClass_Delete_RC);

void* StoryEventEnterClass_Delete_RC(void* self, std::uint32_t flags) {
    auto* object=static_cast<EnterEvent*>(self);
    Tidy_Vector_Of_Strings_IY(object->NamesC); Tidy_Vector_Of_Strings_IY(object->NamesB); Tidy_Vector_Of_Strings_IY(object->NamesA);
    StoryEventClass_Destroy_PH(self); if(flags&1)game_stl::Game_Delete(self,0x3b0); return self;
}
REIMPL_REPLACE(0x140450e90, leaf::StoryEventEnterClass_Delete_RC);

void* TacticalLocationPerceptualEvaluatorClass_Delete_RC(void* self, std::uint32_t flags) {return engine::ai::Delete_Location_Evaluator(self,flags);}
REIMPL_REPLACE(0x14072c720, leaf::TacticalLocationPerceptualEvaluatorClass_Delete_RC);

std::uintptr_t Remove_Owner_List_Object_RC(void* unused, void* owner, void* target) {
    (void)unused; auto* list=static_cast<ListOwner*>(owner)->List;
    if (!list->Data || list->Count<=0) return reinterpret_cast<std::uintptr_t>(list->Data);
    const std::int64_t count=list->Count;
    for (std::int64_t i=0;i<count;++i) if (list->Data[i]==target) {
        return Erase_Pointer_Vector_BP(list->VectorVtable,static_cast<std::int32_t>(i));
    }
    return reinterpret_cast<std::uintptr_t>(list->Data+count); // RAX advances to the end of the search.
}
REIMPL_REPLACE(0x1405314a0, leaf::Remove_Owner_List_Object_RC);

bool SiphonCreditsAbilityClass_Check_RC(void* self, void* owner, void* entity) {
    if (!Owner_Entity_Field_Check(self,owner,entity)) return false;
    auto* index=static_cast<OwnerIndex*>(Get_Cached_Owner_Value_KR(entity));
    auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index->Index));
    return player && player->Data->CanSiphon!=0;
}
REIMPL_REPLACE(0x14070e8c0, leaf::SiphonCreditsAbilityClass_Check_RC);

void* TeletypeTextClass_Delete_RC(void* self, std::uint32_t flags) {return engine::graphics::Delete_Teletype_Text(self,flags);}
REIMPL_REPLACE(0x140278360, leaf::TeletypeTextClass_Delete_RC);

void* IncomeStreamAbilityClass_Delete_RC(void* self, std::uint32_t flags) {
    auto* object=static_cast<Income*>(self);
    engine::abilities::Install_Income_Stream_Table(self);
    object->Source=0; object->Amount=0; object->Flags=0; object->Enabled=0;
    game::Destroy_Special_Ability(self); if(flags&1)game_stl::Game_Delete(self,0x188); return self;
}
REIMPL_REPLACE(0x140703840, leaf::IncomeStreamAbilityClass_Delete_RC);




std::uintptr_t Invalidate_Mode_Set_Values_RC(void* self, std::int32_t index) {
    auto* mode=static_cast<Mode*>(self); auto* set=mode->Sets[index];
    std::uintptr_t resultValue=reinterpret_cast<std::uintptr_t>(set->Head);
    for (Node* node=set->Head->Next;node!=set->Head;node=node->Next) {
        void* result[2]; // rsp+0x20 through rsp+0x30 in the original frame.
        auto** inserted=static_cast<MapValue**>(Insert_Unsigned_Default_Dword_NG(mode->Map,result,&node->Key));
        (*inserted)->Value=0xffffffff; resultValue=reinterpret_cast<std::uintptr_t>(inserted);
    }
    return resultValue;
}
REIMPL_REPLACE(0x1403bb3d0, leaf::Invalidate_Mode_Set_Values_RC);

std::uintptr_t Set_Story_Number_Or_Name_RC(void* self, std::int32_t parameter, const void* values) {
    auto* object=static_cast<StoryParameters*>(self);
    if (parameter==0) {
        auto* value=*static_cast<const game_stl::String* const*>(values);
        object->Number=foundation::Parse_Integer(value->c_str());
        return object->Number;
    } else if (parameter==1) {
        auto* value=*static_cast<const game_stl::String* const*>(values);
        if (value->Size) { object->NameHash=leaf_h::Hashed_Name_Value(value->c_str()); return object->NameHash; }
    }
    return 0; // Incoming RAX was not a defined result on the unused-parameter paths (rule 5).
}
REIMPL_REPLACE(0x140464150, leaf::Set_Story_Number_Or_Name_RC);

bool Initialize_Steam_Context_RC() {
    return engine::steam::Initialize_Context();
}
REIMPL_REPLACE(0x14006bd20, leaf::Initialize_Steam_Context_RC);

std::uintptr_t BombingBlockStatus_Remove_RC(void* self, void* target) {
    auto* status=static_cast<BombingStatus*>(self);
    void* listener=reinterpret_cast<std::uintptr_t>(self)==0x30 ? nullptr:self;
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),target,listener,0x10);
    --status->Count;
    // The original deliberately selects literal address 0x3a0 for a null target; preserve its faulting behavior.
    const auto* flags=target ? &static_cast<BombingObject*>(target)->Flags : reinterpret_cast<const std::uint8_t*>(0x3a0);
    if (*flags & 0x40) --status->SpecialCount;
    return reinterpret_cast<std::uintptr_t>(flags);
}
REIMPL_REPLACE(0x14073dab0, leaf::BombingBlockStatus_Remove_RC);

void* MeleeHeroClashClass_Delete_RC(void* self, std::uint32_t flags) {
    auto* object=static_cast<Clash*>(self); reimpl::use_original_vtable(self,0x1408bd9f0); // RTTI MeleeHeroClashClass.
    object->Actor=0; object->Target=0; object->Animation=0; object->State=0; object->Timer=0; object->Phase=0;
    object->Handle=0; object->Active=0; object->Event=0; object->Owner=0; object->Result=0; object->Pending=0;
    Clear_HeroClashInterface(self); Delete(self,flags,0xc0); return self;
}
REIMPL_REPLACE(0x1406ab9b0, leaf::MeleeHeroClashClass_Delete_RC);

std::uintptr_t Destroy_Owned_Record_Range_RC(void* first, void* last) {
    if (first==last) return 0; // No defined incoming RAX result on the empty path.
    for (auto* record=static_cast<Record*>(first); record!=last; ++record) {
        if (auto* object=record->Object) {
            // signature from call site 0x1401c9da0: RCX=object, EDX=1, slot 0 deleting destructor.
            reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[0])(object,1);
        }
        record->Object=nullptr;   Tidy_WString_Member_Entry(&record->Text);
    }
    return reinterpret_cast<std::uintptr_t>(last); // LEA RAX of the next record at 0x1401c9dc4.
}
REIMPL_REPLACE(0x1401c9d70, leaf::Destroy_Owned_Record_Range_RC);

std::uintptr_t Steam_Lobby_Join_Result_RC(void* self, void* incoming, std::uint8_t failed) {
    auto* owner=static_cast<LobbyOwner*>(self); auto* result=static_cast<LobbyResult*>(incoming);
    if (owner->State==5 && result->Status==1 && !failed) {
        owner->Received=1; owner->RequestedLobby=result->Lobby;
        auto* matchmaking=Context()->Matchmaking;
        std::uint64_t buffer; // original result local is rsp+0x30..0x38 (8 bytes).
        // signature from call site 0x140072c41: RCX=interface, RDX=&buffer, R8=lobby; RAX points to qword result, slot 35.
        auto* joined=reinterpret_cast<const std::uint64_t*(*)(void*,std::uint64_t*,std::uint64_t)>(matchmaking->Vtable[35])(matchmaking,&buffer,result->Lobby);
        owner->Lobby=*joined; owner->State=6; return reinterpret_cast<std::uintptr_t>(joined);
    } else owner->State=2;
    return 0; // The failure path leaves incoming RAX untouched (rule 5).
}
REIMPL_REPLACE(0x140072bf0, leaf::Steam_Lobby_Join_Result_RC);

std::uintptr_t Validate_Damage_Bonus_RC(void* self) {
    auto result=Validate_Special_Ability_NT(self); auto* ability=static_cast<Ability*>(self); auto warn=[&](const char* format){engine::abilities::Warn(format,ability->Name.c_str());};
    if (!ability->Categories && ability->TypeCount<=0) { warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't affect any units at all."); result=0; }
    if (ability->DamageBonus<0.0f) { warn("Error: (%s) Damage_Bonus_Percentage cannot be less than zero."); result=0; ability->DamageBonus=0.0f; }
    return result;
}
REIMPL_REPLACE(0x1406fb740, leaf::Validate_Damage_Bonus_RC);

void Reset_Raster_State_RC(void* self) {
    engine::ui::Reset_GUI_Manager(self);
}
REIMPL_REPLACE(0x1401c7ae0, leaf::Reset_Raster_State_RC);

std::uintptr_t Clear_Collision_System_RC(void* self) {
    auto* object=static_cast<Collision*>(self); Clear_Collision_Attachments_PN(self);
    for (auto* node=object->Head->Next;node!=object->Head;node=node->Next) {
        if (auto* value=node->Object) {
            // signature from call site 0x140506f31: RCX=value, EDX=1, slot 0 deleting destructor.
            reinterpret_cast<void*(*)(void*,std::uint32_t)>(value->Vtable[0])(value,1);
        }
    }
    foundation::clear_identity_map(reinterpret_cast<foundation::IdentityMap*>(object->MapPrefix));
    reimpl::original<void(*)(void*)>(0x14050b200)(object->Map);
    std::uintptr_t result=0;
    if (auto* reference=object->Reference) {
        // signature from call site 0x140506f62: RCX=reference, EDX=1, slot 1; RAX passes through subsequent stores and RET (rule 5).
        result=reinterpret_cast<std::uintptr_t(*)(void*,std::uint32_t)>(reference->Vtable[1])(reference,1);
    }
    object->Active=0; object->Reference=nullptr; return result;
}
REIMPL_REPLACE(0x140506f00, leaf::Clear_Collision_System_RC);

} // namespace leaf
