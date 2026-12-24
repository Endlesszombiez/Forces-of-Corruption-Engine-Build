#include "game/leaf/leaf_hw/ranked_object.hpp"
#include <cstdio>
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/leaf/leaf_ke/image_operations.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/net/broadcaster.hpp"
#include "game/net/primary_network.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/audio/speech_database.hpp"
#include <stdexcept>
#include <memory>
#include <array>
#include "game/text/text_crawl.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include <windows.h>
#include "game/lua/script/member_map.hpp"
#include "game/lua/script/thread_value.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "leaf_api_vu.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include <cstddef>
#include <cstring>
#include <cmath>
#include <intrin.h>

std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
// Original names unknown. These layouts name only fields read by this group.
// Vtable signatures below follow CODEX_INDIRECT rule 6 at the named call sites.
// Smart-pointer retain/release calls define only rcx (vtable registers are scratch).
template<class Fn> Fn Slot_VU(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
void Release_VU(void* p) { if (p) Slot_VU<void(*)(void*)>(p, 1)(p); }
void Retain_VU(void* p) { if (p) Slot_VU<void(*)(void*)>(p, 0)(p); }
// Signature from call sites: rcx receiver, edx interface ID; rax pointer.
void* Interface_VU(void* p, std::uint32_t id) {
    return Slot_VU<void*(*)(void*,std::uint32_t)>(p,2)(p,id);
}
struct Ability_VU { void* Data; std::uint8_t Enabled; std::uint8_t Padding[7]; };
static_assert(sizeof(Ability_VU)==0x10);
static_assert(offsetof(Ability_VU,Data)==0);
static_assert(offsetof(Ability_VU,Enabled)==8);
struct Unit_VU {
    std::uint8_t Padding_0[0x58];
    std::int32_t Owner;
    std::uint8_t Padding_5c[0x54];
    void* Selection;
    std::uint8_t Padding_b8[0x38];
    void* Combatant;
    std::uint8_t Padding_f8[0x8];
    void* SpecialAbility;
    std::uint8_t Padding_108[0x8];
    void* Team;
    std::uint8_t Padding_118[0x60];
    void* Barrage;
    std::uint8_t Padding_180[0x118];
    void* Type;
    void* Parent;
    std::uint8_t Padding_2a8[0x8];
    void* Linked;
    std::uint8_t Padding_2b8[0x7b];
    std::int8_t LocomotorIndex;
    std::uint8_t Padding_334[0x2];
    std::int8_t TransportIndex;
    std::int8_t FleetIndex;
    std::uint8_t Padding_338[0xa];
    std::int8_t Interface16Index;
    std::uint8_t Padding_343[0x5];
    std::int8_t TeamIndex;
    std::uint8_t Padding_349[0x57];
    std::uint8_t Flags;
    std::uint8_t Flags2;
    std::uint8_t Padding_3a2[0x12];
    std::uint8_t Clash;
    std::uint8_t Padding_3b5[0x15];
    std::uint8_t Special3;
    std::uint8_t Padding_3cb[0x5];
    Ability_VU Abilities[77];
};
static_assert(offsetof(Unit_VU, Owner) == 0x58);
static_assert(offsetof(Unit_VU, Selection) == 0xb0);
static_assert(offsetof(Unit_VU, Combatant) == 0xf0);
static_assert(offsetof(Unit_VU, SpecialAbility) == 0x100);
static_assert(offsetof(Unit_VU, Team) == 0x110);
static_assert(offsetof(Unit_VU, Barrage) == 0x178);
static_assert(offsetof(Unit_VU, Type) == 0x298);
static_assert(offsetof(Unit_VU, Parent) == 0x2a0);
static_assert(offsetof(Unit_VU, Linked) == 0x2b0);
static_assert(offsetof(Unit_VU, LocomotorIndex) == 0x333);
static_assert(offsetof(Unit_VU, TransportIndex) == 0x336);
static_assert(offsetof(Unit_VU, FleetIndex) == 0x337);
static_assert(offsetof(Unit_VU, Interface16Index) == 0x342);
static_assert(offsetof(Unit_VU, TeamIndex) == 0x348);
static_assert(offsetof(Unit_VU, Flags) == 0x3a0);
static_assert(offsetof(Unit_VU, Flags2) == 0x3a1);
static_assert(offsetof(Unit_VU, Clash) == 0x3b4);
static_assert(offsetof(Unit_VU, Special3) == 0x3ca);
static_assert(offsetof(Unit_VU, Abilities) == 0x3d0);
struct Unit_Type_VU {
    std::uint8_t Padding_0[0x13];
    std::uint8_t Flag13;
    std::uint8_t Flag14;
    std::uint8_t Padding_15[0xbc];
    std::uint8_t CanMove;
    std::uint8_t Padding_d2[0x158e];
    std::int32_t Priority;
    std::uint8_t Padding_1664[0x1bc];
    game_stl::String Name;
};
static_assert(offsetof(Unit_Type_VU, Flag13) == 0x13);
static_assert(offsetof(Unit_Type_VU, Flag14) == 0x14);
static_assert(offsetof(Unit_Type_VU, CanMove) == 0xd1);
static_assert(offsetof(Unit_Type_VU, Priority) == 0x1660);
static_assert(offsetof(Unit_Type_VU, Name) == 0x1820);
struct Barrage_VU {
    std::uint8_t Padding_0[0xc];
    std::uint8_t Active;
};
static_assert(offsetof(Barrage_VU, Active) == 0xc);
struct Action_Owner_VU {
    std::uint8_t Padding_0[0x211c];
    std::int32_t Mode;
};
static_assert(offsetof(Action_Owner_VU, Mode) == 0x211c);
struct Speech_VU {
    game_stl::String Name;
    std::uint32_t Flags;
    std::uint8_t Padding_24[0x4];
    game_stl::Vector<game_stl::String> First;
    game_stl::Vector<game_stl::String> Second;
    std::uint8_t Chance;
};
static_assert(offsetof(Speech_VU, Name) == 0x0);
static_assert(offsetof(Speech_VU, Flags) == 0x20);
static_assert(offsetof(Speech_VU, First) == 0x28);
static_assert(offsetof(Speech_VU, Second) == 0x40);
static_assert(offsetof(Speech_VU, Chance) == 0x58);
struct Patch_Node_VU {
    std::uint8_t Padding_0[0x1c];
    float Normal[3];
    float Split;
    std::uint8_t Padding_2c[0x4];
    void* Right;
    void* Left;
};
static_assert(offsetof(Patch_Node_VU, Normal) == 0x1c);
static_assert(offsetof(Patch_Node_VU, Split) == 0x28);
static_assert(offsetof(Patch_Node_VU, Right) == 0x30);
static_assert(offsetof(Patch_Node_VU, Left) == 0x38);
struct Selection_VU {
    std::uint8_t Padding_0[0x40];
    game_stl::String Name;
};
static_assert(offsetof(Selection_VU, Name) == 0x40);
struct Name_Owner_VU {
    std::uint8_t Padding_0[0x18b0];
    game_stl::String Name;
};
static_assert(offsetof(Name_Owner_VU, Name) == 0x18b0);

// Private recovered helpers have no public declaration; use their exact ABI.
std::int32_t Member_Count_VU(void* p) { return collision::Interface_Member_Count(p); }
void* Member_At_VU(void* p, std::int32_t i) { return collision::Interface_Member_At(p,i); }
std::int32_t Registry_Interface_VU(std::int32_t i) {
    return engine::ability::Command(engine::ability::Table_As<void>(),i);
}
}
namespace leaf {
// Signature from call sites 0x14039b9a6, 0x14039ba67, 0x14039badc,
// 0x14039babf/0x14039bb90: slot 2 uses rcx/edx; slots 96/38 use rcx only.



bool Has_Restricted_Unit_VU(void* self, void* object) {
    if (static_cast<Action_Owner_VU*>(self)->Mode!=2 || !object) return false;
    auto* unit=static_cast<Unit_VU*>(object);
    if (unit->TeamIndex==-1) {
        void* combat=unit->Combatant;
        if (combat && (Ratio_100_Below_Limit(combat) ||
            ::leaf::Ratio_104_Below_Limit_Entry(combat) ||
            ::leaf::Ratio_110_At_Most_Limit_Entry(combat))) return true;
        return (unit->Flags&0x10)!=0 || (unit->Flags2&0x40)!=0;
    }
    // Signature from call site 0x1402f9b47: rcx object, edx 0x16, slot 2 returns pointer.
    void* team=Interface_VU(object,0x16);
    for (std::int32_t i=0;i<Member_Count_VU(team);++i) {
        void* child=Member_At_VU(team,i);
        if (child && Has_Restricted_Unit_VU(self,child)) return true;
    }
    return false;
}
REIMPL_REPLACE(0x1402f9b10, leaf::Has_Restricted_Unit_VU);

bool Can_Target_Parented_Unit_VU(void* self, void* source, void* target) {
    if (!source || !target) return false;
    auto* a=static_cast<Unit_VU*>(source); auto* b=static_cast<Unit_VU*>(target);
    if (!Relate_Related_Owner_Pair_Entry(target,static_cast<std::uint32_t>(a->Owner),0) ||
        !reimpl::original<bool(*)(void*,void*)>(0x14048e290)(self,target)) return false;
    if (b->LocomotorIndex!=-1) {
        void* locomotor=Interface_VU(target,1);
        // Signature from call site 0x1407105b5: rcx only, AL tested, slot 86.
        if (locomotor && Slot_VU<bool(*)(void*)>(locomotor,86)(locomotor)) return false;
    }
    if ((a->Clash==1 || b->Clash==1) && !GameObject_Shares_Hero_Clash_OT(source,target)) return false;
    if (!Can_Perform_Object_Action_VN(source,0x1e,1,1)) return false;
    if (b->Combatant && ::leaf::Ratio_104_Below_Limit_Entry(b->Combatant)) return false;
    return b->Parent!=nullptr;
}
REIMPL_REPLACE(0x140710540, leaf::Can_Target_Parented_Unit_VU);

void* Construct_Speech_Event_VU(void* self, void* cursor) {
    audio::Construct_Speech_Event(*static_cast<audio::Speech_Event*>(self),cursor);return self;
}
REIMPL_REPLACE(0x14052c950, leaf::Construct_Speech_Event_VU);

void* Split_Patch_Tree_VU(void* self,const std::int32_t* bounds) {
    auto* node=static_cast<Patch_Node_VU*>(self);
    node->Normal[0]=1.0f; node->Normal[1]=0.0f; node->Normal[2]=0.0f;
    const auto delta=static_cast<std::int32_t>(static_cast<std::uint32_t>(bounds[1])-static_cast<std::uint32_t>(bounds[0]));
    const auto middle=static_cast<std::int32_t>(static_cast<std::uint32_t>(bounds[0])+static_cast<std::uint32_t>(delta/2));
    float scale; std::memcpy(&scale,bounds+4,4);
    node->Split=static_cast<float>(middle)*scale;
    std::int32_t left[5]; std::memcpy(left,bounds,sizeof left); left[1]=middle;
    void* child=game_stl::Game_New(0x40);
    if (child) child=Construct_Patch_Tree_VM(child,left);
    node->Left=child;
    std::int32_t right[5]; std::memcpy(right,bounds,sizeof right); right[0]=middle;
    child=game_stl::Game_New(0x40);
    if (child) child=Construct_Patch_Tree_VM(child,right);
    node->Right=child;
    return child; // RAX is the second allocation/constructor result on both paths.
}
REIMPL_REPLACE(0x1401ba2b0, leaf::Split_Patch_Tree_VU);

void* Get_Selection_Or_Localized_Name_VU(void* self,void* object) {
    if (object) {
        auto* selection=static_cast<Selection_VU*>(static_cast<Unit_VU*>(object)->Selection);
        if (selection && selection->Name.Size) return &selection->Name;
    }
    return Find_Localized_Name_UQ(localization::Master_As<void>(),&static_cast<Name_Owner_VU*>(self)->Name,1);
}
REIMPL_REPLACE(0x140371a50, leaf::Get_Selection_Or_Localized_Name_VU);

void Shutdown_Network_Services_VU() {
    if (net::Network_Mode_Initialized()) {
        Shutdown_Broadcaster_SV(engine::net::Broadcaster_Field<void>(0x0));
        Shutdown_Connection_Service_UR();
        Clear_Packet_Pool_PF(net::Primary_Packet_Pool());
        net::Network_Mode_Initialized()=0;
    }
}
REIMPL_REPLACE(0x14002d750, leaf::Shutdown_Network_Services_VU);
} // namespace leaf

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
namespace {
struct Dynamic_VU { void* Vtable; void* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Dynamic_VU)==0x18);
static_assert(offsetof(Dynamic_VU,Data)==8);
static_assert(offsetof(Dynamic_VU,Count)==0x10);
static_assert(offsetof(Dynamic_VU,Capacity)==0x14);
struct Record16_VU { void* Object; std::uint32_t Value; std::uint8_t Flag; std::uint8_t Padding[3]; };
static_assert(sizeof(Record16_VU)==0x10);
struct Record68_VU { std::uint8_t Storage[0x68]; };
static_assert(sizeof(Record68_VU)==0x68);
struct UI_Owner_VU {
    std::uint8_t Padding_0[0x28e8];
    game_stl::Vector<Record16_VU> Records;
    std::uint32_t RecordIndex;
    std::uint32_t RecordID;
    void* RecordOwner;
    game_stl::Vector<Record68_VU> Details;
    std::uint32_t DetailID;
    std::uint8_t Padding_292c[0x4];
    void* DetailOwner;
    Dynamic_VU DetailButtons;
    Dynamic_VU RecordButtons;
};
static_assert(offsetof(UI_Owner_VU,Records)==0x28e8);
static_assert(offsetof(UI_Owner_VU,RecordIndex)==0x2900);
static_assert(offsetof(UI_Owner_VU,RecordID)==0x2904);
static_assert(offsetof(UI_Owner_VU,RecordOwner)==0x2908);
static_assert(offsetof(UI_Owner_VU,Details)==0x2910);
static_assert(offsetof(UI_Owner_VU,DetailID)==0x2928);
static_assert(offsetof(UI_Owner_VU,DetailOwner)==0x2930);
static_assert(offsetof(UI_Owner_VU,DetailButtons)==0x2938);
static_assert(offsetof(UI_Owner_VU,RecordButtons)==0x2950);
struct Crawl_VU {
    void* Vtable;
    std::uint32_t Flags;
    std::uint8_t Padding_c[0x4];
    std::uint8_t Base[0x50];
    std::uint8_t Padding_60[0x8];
    Dynamic_VU Lines;
    game_stl::String Text;
    std::uint8_t Padding_a0[0x10];
    Dynamic_VU OtherLines;
    game_stl::String OtherText;
    std::uint8_t Padding_e8[0x10];
    game_stl::String TextF8;
    game_stl::String Text118;
    game_stl::String Text138;
    game_stl::String Text158;
};
static_assert(offsetof(Crawl_VU,Vtable)==0x0);
static_assert(offsetof(Crawl_VU,Flags)==0x8);
static_assert(offsetof(Crawl_VU,Base)==0x10);
static_assert(offsetof(Crawl_VU,Lines)==0x68);
static_assert(offsetof(Crawl_VU,Text)==0x80);
static_assert(offsetof(Crawl_VU,OtherLines)==0xb0);
static_assert(offsetof(Crawl_VU,OtherText)==0xc8);
// Strings at 0xf8/0x118/0x138/0x158: 1406b62d7..1406b633e clear +0/+0x10 and set +0x18 = 15.
static_assert(offsetof(Crawl_VU,TextF8)==0xf8);
static_assert(offsetof(Crawl_VU,Text118)==0x118);
static_assert(offsetof(Crawl_VU,Text138)==0x138);
static_assert(offsetof(Crawl_VU,Text158)==0x158);
static_assert(sizeof(Crawl_VU)==0x178);
struct Black_Market_VU {
    void* Vtable;
    game_stl::String Name;
    std::uint32_t Flags;
    std::uint8_t Padding_2c[0x4];
    std::uint8_t Faction[0x28];
    std::uint32_t Count;
    std::uint8_t Padding_5c[0x4];
    Dynamic_VU Names;
    Dynamic_VU IDs;
    std::uint32_t Value90;
    std::uint8_t Padding_94[0x4];
    game_stl::String Text98;
    std::uint8_t Padding_b8[0x8];
    game_stl::String TextC0;
    game_stl::String TextE0;
    Dynamic_VU OtherNames;
};
static_assert(offsetof(Black_Market_VU,Vtable)==0x0);
static_assert(offsetof(Black_Market_VU,Name)==0x8);
static_assert(offsetof(Black_Market_VU,Flags)==0x28);
static_assert(offsetof(Black_Market_VU,Faction)==0x30);
static_assert(offsetof(Black_Market_VU,Count)==0x58);
static_assert(offsetof(Black_Market_VU,Names)==0x60);
static_assert(offsetof(Black_Market_VU,IDs)==0x78);
static_assert(offsetof(Black_Market_VU,Value90)==0x90);
static_assert(offsetof(Black_Market_VU,Text98)==0x98);
static_assert(offsetof(Black_Market_VU,TextC0)==0xc0);
static_assert(offsetof(Black_Market_VU,TextE0)==0xe0);
static_assert(offsetof(Black_Market_VU,OtherNames)==0x100);
struct Binding_Node_VU {
    Binding_Node_VU* Next;
    Binding_Node_VU* Previous;
    std::uint32_t Key;
    std::uint8_t Padding_14[0x4];
    void* Value;
};
static_assert(offsetof(Binding_Node_VU,Next)==0x0);
static_assert(offsetof(Binding_Node_VU,Previous)==0x8);
static_assert(offsetof(Binding_Node_VU,Key)==0x10);
static_assert(offsetof(Binding_Node_VU,Value)==0x18);
struct Binding_VU {
    std::uint8_t Padding_0[0x10];
    Binding_Node_VU* Head;
    std::uint64_t Count;
    std::uint8_t Padding_20[0x28];
    double Value;
    std::int32_t Created;
};
static_assert(offsetof(Binding_VU,Head)==0x10);
static_assert(offsetof(Binding_VU,Count)==0x18);
static_assert(offsetof(Binding_VU,Value)==0x48);
static_assert(offsetof(Binding_VU,Created)==0x50);
struct Minimap_Record_VU {
    std::uint8_t Padding_0[0x4];
    float X;
    float Y;
    std::uint8_t Padding_c[0x10];
    float Width;
    float Height;
    std::uint8_t Padding_24[0x30];
};
static_assert(offsetof(Minimap_Record_VU,X)==0x4);
static_assert(offsetof(Minimap_Record_VU,Y)==0x8);
static_assert(offsetof(Minimap_Record_VU,Width)==0x1c);
static_assert(offsetof(Minimap_Record_VU,Height)==0x20);
static_assert(sizeof(Minimap_Record_VU)==0x54);
struct Minimap_VU {
    std::uint8_t Padding_0[0x48];
    Minimap_Record_VU* First;
    Minimap_Record_VU* Last;
    std::uint8_t Padding_58[0x8];
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    std::uint8_t Padding_70[0x18];
    float CenterX;
    float CenterY;
    std::uint8_t Padding_90[0x4];
    float HalfX;
    float HalfY;
    float HalfZ;
    std::uint8_t Padding_a0[0x18];
    void* BaseTexture;
    void* OverlayTexture;
    void* TerrainTexture;
    void* TextureD0;
    std::uint8_t Padding_d8[0x10];
    std::int32_t Width;
    std::int32_t Height;
    std::uint8_t Padding_f0[0x28];
    void* Texture118;
    void* Texture120;
    std::uint8_t Padding_128[0x4];
    std::uint32_t TextureState;
    std::uint8_t Padding_130[0x8];
    float Fill[4];
    float Border[4];
    std::uint8_t Padding_158[0x308];
    void* Heightmap;
    std::uint32_t* Palette;
    std::uint8_t Padding_470[0x44];
    std::uint8_t OverlayDirty;
    std::uint8_t Padding_4b5[0x1];
    std::uint8_t TerrainDirty;
    std::uint8_t Padding_4b7[0x9];
    std::uint8_t Reverse;
};
static_assert(offsetof(Minimap_VU,First)==0x48);
static_assert(offsetof(Minimap_VU,Last)==0x50);
static_assert(offsetof(Minimap_VU,MinX)==0x60);
static_assert(offsetof(Minimap_VU,MinY)==0x64);
static_assert(offsetof(Minimap_VU,MaxX)==0x68);
static_assert(offsetof(Minimap_VU,MaxY)==0x6c);
static_assert(offsetof(Minimap_VU,CenterX)==0x88);
static_assert(offsetof(Minimap_VU,CenterY)==0x8c);
static_assert(offsetof(Minimap_VU,HalfX)==0x94);
static_assert(offsetof(Minimap_VU,HalfY)==0x98);
static_assert(offsetof(Minimap_VU,HalfZ)==0x9c);
static_assert(offsetof(Minimap_VU,BaseTexture)==0xb8);
static_assert(offsetof(Minimap_VU,OverlayTexture)==0xc0);
static_assert(offsetof(Minimap_VU,TerrainTexture)==0xc8);
static_assert(offsetof(Minimap_VU,TextureD0)==0xd0);
static_assert(offsetof(Minimap_VU,Width)==0xe8);
static_assert(offsetof(Minimap_VU,Height)==0xec);
static_assert(offsetof(Minimap_VU,Texture118)==0x118);
static_assert(offsetof(Minimap_VU,Texture120)==0x120);
static_assert(offsetof(Minimap_VU,TextureState)==0x12c);
static_assert(offsetof(Minimap_VU,Fill)==0x138);
static_assert(offsetof(Minimap_VU,Border)==0x148);
static_assert(offsetof(Minimap_VU,Heightmap)==0x460);
static_assert(offsetof(Minimap_VU,Palette)==0x468);
static_assert(offsetof(Minimap_VU,OverlayDirty)==0x4b4);
static_assert(offsetof(Minimap_VU,TerrainDirty)==0x4b6);
static_assert(offsetof(Minimap_VU,Reverse)==0x4c0);
struct Texture_Lock_VU {
    std::uint32_t Pitch;
    std::uint8_t Padding_4[0x4];
    std::uint8_t* Pixels;
};
static_assert(offsetof(Texture_Lock_VU,Pitch)==0x0);
static_assert(offsetof(Texture_Lock_VU,Pixels)==0x8);
struct Height_Cell_VU {
    std::uint8_t Padding_0[0x84];
    std::int32_t Type;
    std::uint8_t Padding_88[0x28];
};
static_assert(offsetof(Height_Cell_VU,Type)==0x84);
static_assert(sizeof(Height_Cell_VU)==0xb0);
struct Heightmap_VU {
    std::uint8_t Padding_0[0xc8];
    Height_Cell_VU* Cells;
};
static_assert(offsetof(Heightmap_VU,Cells)==0xc8);
struct Image_VU {
    std::int32_t Channels;
    std::int32_t Width;
    std::int32_t Height;
    std::uint8_t Padding_c[0x4];
    std::uint8_t* Pixels;
};
static_assert(offsetof(Image_VU,Channels)==0x0);
static_assert(offsetof(Image_VU,Width)==0x4);
static_assert(offsetof(Image_VU,Height)==0x8);
static_assert(offsetof(Image_VU,Pixels)==0x10);
static_assert(sizeof(Image_VU)==0x18);

std::uint32_t Thread_VU() {
    return GetCurrentThreadId();
}
void* Table_Object_VU(std::int32_t id) {
    return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
}
void Hide_VU(void* p,std::uint8_t value) {
    Slot_VU<void(*)(void*,std::uint8_t)>(p,15)(p,value);
}
void Disable_VU(void* p,std::uint8_t value) {
    Slot_VU<void(*)(void*,std::uint8_t)>(p,16)(p,value);
}
void Delete_Button_VU(void* p) {
    if (p) { leaf::Destroy_Text_Button_VM(p); game_stl::Game_Delete(p,0x7e8); }
}
void Print_String_VU(game_stl::String* text) {
    void* manager=engine::ai::Get_Diagnostics_Manager();
    leaf::Append_Console_Line_UT(manager,text);
}
void Print_Constant_VU(std::uintptr_t va,std::uint64_t size,bool heap) {
    game_stl::String text;
    text.Size=size; text.Capacity=heap?31:15;
    if (heap) {
        text.Pointer=static_cast<char*>(game_stl::Game_New(32));
        std::memcpy(text.Pointer,reimpl::at<char>(va),static_cast<std::size_t>(size)); text.Pointer[size]=0;
    } else { std::memcpy(text.Buffer,reimpl::at<char>(va),static_cast<std::size_t>(size)); text.Buffer[size]=0; }
    Print_String_VU(&text);
    game_stl::Tidy(&text);
}
void Print_Number_VU(char* buffer,std::uintptr_t prefix,std::size_t size,double value) {
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",value);
    game_stl::String text; text.Pointer=nullptr; text.Size=size; text.Capacity=15;
    std::memcpy(text.Buffer,reimpl::at<char>(prefix),size); text.Buffer[size]=0;
    const auto length=std::strlen(buffer);
    game_stl::String* result=&text;
    if (length<=15-size) {
        text.Size=size+length; std::memmove(text.Buffer+size,buffer,length); text.Buffer[text.Size]=0;
    } else result=static_cast<game_stl::String*>(leaf::Grow_String_Append_SW(&text,length,0,buffer,length));
    game_stl::String moved=*result;
    game_stl::Construct_Empty(result);
    Print_String_VU(&moved);
    game_stl::Tidy(&moved); game_stl::Tidy(&text);
}
}
namespace leaf {
// Signature from call sites 0x1403d24f4/0x1403d2500: rcx receiver, DL bool, slots 15/16.
void Clear_Record_UI_VU(void* self) {
    auto* p=static_cast<UI_Owner_VU*>(self);
    if (!p->RecordOwner) return;
    void* button=Table_Object_VU(0x33a); if (!button) return;
    Hide_VU(button,1); Disable_VU(button,1);
    for (std::int32_t i=0;i<p->RecordButtons.Count;++i) Delete_Button_VU(static_cast<void**>(p->RecordButtons.Data)[i]);
    p->RecordButtons.Count=0;
    auto* end=p->Records.Last;
    for (auto* r=p->Records.First;r!=end;++r) { r->Object=nullptr; r->Value=0; r->Flag=0; }
    p->Records.Last=p->Records.First;
    p->RecordIndex=0; p->RecordOwner=nullptr; p->RecordID=0x3fffff;
}
REIMPL_REPLACE(0x1403d24b0,leaf::Clear_Record_UI_VU);
// Signature from call sites 0x1403d260f/0x1403d261b: rcx receiver, DL bool, slots 15/16.
void Clear_Detail_UI_VU(void* self) {
    auto* p=static_cast<UI_Owner_VU*>(self);
    if (!p->DetailOwner) return;
    void* button=Table_Object_VU(0x242); if (!button) return;
    Hide_VU(button,1); Disable_VU(button,1);
    for (std::int32_t i=0;i<p->DetailButtons.Count;++i) Delete_Button_VU(static_cast<void**>(p->DetailButtons.Data)[i]);
    p->DetailButtons.Count=0;
    auto* end=p->Details.Last;
    for (auto* r=p->Details.First;r!=end;++r) Destroy_List_Record_KL(r);
    p->Details.Last=p->Details.First; p->DetailOwner=nullptr; p->DetailID=0x3fffff;
}
REIMPL_REPLACE(0x1403d25d0,leaf::Clear_Detail_UI_VU);

void* Construct_Text_Crawl_VU(void* self,void* cursor) {return engine::text::Construct_Crawl_Data(self,nullptr,cursor);}
REIMPL_REPLACE(0x1406b6260,leaf::Construct_Text_Crawl_VU);

void* Construct_Black_Market_Item_VU(void* self,void* cursor) {
    return engine::resources::Construct_Black_Market_Item(self,cursor);
}
REIMPL_REPLACE(0x1405afc00,leaf::Construct_Black_Market_Item_VU);

void Print_Parameter_Bindings_C_VU(void* owner,void* input) {
    auto* p=static_cast<Binding_VU*>(input);
    Print_Constant_VU(0x1408b4100,20,true); Print_Constant_VU(0x1408b4118,20,true);
    if (!p->Count) Print_Constant_VU(0x1408b4130,13,false);
    else for (auto* n=p->Head->Next;n!=p->Head;n=n->Next)
        if (n->Value) reimpl::original<void(*)(std::uintptr_t,std::uint32_t,void*)>(0x14066cda0)(reinterpret_cast<std::uintptr_t>(owner),n->Key,n->Value);
    const auto ticks=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(p->Created));
    Print_Number_VU(reimpl::at<char>(0x140b3a110),0x1408b4140,5,static_cast<double>(static_cast<float>(ticks)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())));
    Print_Number_VU(reimpl::at<char>(0x140b3a110),0x1408b4148,7,p->Value);
    Print_Constant_VU(0x1408b4100,20,true);
}
REIMPL_REPLACE(0x140666080,leaf::Print_Parameter_Bindings_C_VU);
void Print_Parameter_Bindings_A_VU(void* owner,void* input) {
    auto* p=static_cast<Binding_VU*>(input);
    Print_Constant_VU(0x1408b4100,20,true); Print_Constant_VU(0x1408b4118,20,true);
    if (!p->Count) Print_Constant_VU(0x1408b4130,13,false);
    else for (auto* n=p->Head->Next;n!=p->Head;n=n->Next)
        if (n->Value) Print_Script_Value_A_VN(owner,n->Key,n->Value);
    const auto ticks=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(p->Created));
    Print_Number_VU(reimpl::at<char>(0x140b3b028),0x1408b4140,5,static_cast<double>(static_cast<float>(ticks)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())));
    Print_Number_VU(reimpl::at<char>(0x140b3b028),0x1408b4148,7,p->Value);
    Print_Constant_VU(0x1408b4100,20,true);
}
REIMPL_REPLACE(0x14072c780,leaf::Print_Parameter_Bindings_A_VU);
} // namespace leaf

namespace {
struct Texture_Lock_Guard_VU {
 void* Texture;void* Value=nullptr;
 explicit Texture_Lock_Guard_VU(void* p):Texture(p){if(!Texture || !leaf::Lock_2D_Texture_NA(Texture,nullptr,&Value) || !Value)throw std::runtime_error("Radar texture lock failed");}
 void Close(){if(Texture){leaf::Unlock_2D_Texture_MG(Texture);Texture=nullptr;}}
 ~Texture_Lock_Guard_VU(){Close();}
};
void Assign_Texture_VU(void*& destination,void* value) {
    if (destination!=value) { Release_VU(destination); destination=value; Retain_VU(value); }
}
std::int32_t Truncate_VU(float value) { return _mm_cvttss_si32(_mm_set_ss(value)); }
std::uint8_t Color_Byte_VU(float value) { return static_cast<std::uint8_t>(Truncate_VU(value*255.0f)); }
}
namespace leaf {
// Signature from call sites 0x14026c281..0x14026c4a4: texture reference-count
// slots 1 release and 0 retain use rcx only; rdx used for the vtable is scratch.
bool Ensure_Minimap_Textures_VU(void* self,std::int32_t width,std::int32_t height,std::uint8_t force) {
    auto* p=static_cast<Minimap_VU*>(self);
    if (Thread_VU()!=*engine::threading::Main_Id_Field<std::uint32_t>()) return false;
    if (Thread_VU()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return false;
    if (!width || !height) return false;
    if (!force && p->BaseTexture) {
        std::int32_t w,h; Texture_Get_Size_OS(p->BaseTexture,&w,&h);
        if (w==width && h==height) return true;
    }
    struct Textures {std::array<void*,6> Values{};~Textures(){for(auto* v:Values)if(v)Release_VU(v);}} fresh;
    for(auto*& v:fresh.Values){v=Create_Texture2D_For_Format_BY(p->Width,static_cast<std::uint32_t>(p->Height),nullptr,0);if(!v)return false;Retain_VU(v);}
    void** destinations[]={&p->BaseTexture,&p->TerrainTexture,&p->TextureD0,&p->OverlayTexture,&p->Texture118,&p->Texture120};
    for(unsigned i=0;i<6;++i){if(*destinations[i])Release_VU(*destinations[i]);*destinations[i]=fresh.Values[i];fresh.Values[i]=nullptr;}
    p->TextureState=0;
    Update_Minimap_Terrain_VU(self); Update_Minimap_Overlay_VU(self);
    return p->BaseTexture!=nullptr;
}
REIMPL_REPLACE(0x14026c1e0,leaf::Ensure_Minimap_Textures_VU);
void Update_Minimap_Terrain_VU(void* self) {
    auto* p=static_cast<Minimap_VU*>(self);
    if (Thread_VU()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    if (!Ensure_Minimap_Textures_VU(self,p->Width,p->Height,0)) { p->TerrainDirty=1; return; }
    p->TerrainDirty=0;
    Texture_Lock_Guard_VU locked(p->TerrainTexture);void* lock=locked.Value;
    auto* pixels=static_cast<Texture_Lock_VU*>(lock);
    if (!p->Palette) {
        const auto bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(p->Height)*static_cast<std::uint32_t>(p->Width)*4);
        std::memset(pixels->Pixels,0,static_cast<std::size_t>(static_cast<std::int64_t>(bytes)));
        locked.Close(); return;
    }
    const float norm=(p->HalfY*p->HalfY+p->HalfX*p->HalfX)+p->HalfZ*p->HalfZ;
    const bool bounded=norm!=0.0f && !std::isnan(norm); // UCOMISS; JE treats unordered as zero.
    if (!p->Heightmap) {
        const auto color=p->Palette[18];
        for (std::int32_t x=0;x<p->Width;++x) for (std::int32_t y=0;y<p->Height;++y) {
            const auto offset=static_cast<std::uint32_t>(y)*pixels->Pitch+static_cast<std::uint32_t>(x)*4;
            std::memcpy(pixels->Pixels+offset,&color,4);
        }
    } else {
        for (std::int32_t x=0;x<p->Width;++x) for (std::int32_t y=0;y<p->Height;++y) {
            float screen[2]; const float* position=Screen_To_Texture_CK(self,screen,static_cast<float>(x),static_cast<float>(y));
            const float px=position[0],py=position[1]; const float point[3]={px,py,0.0f};
            auto* cell=static_cast<std::uint32_t*>(Heightmap_Cell_At_Position_CB(p->Heightmap,point));
            const auto type=static_cast<Heightmap_VU*>(p->Heightmap)->Cells[(*cell>>16)&255].Type;
            std::uint32_t color=static_cast<std::uint32_t>(type)<=17?p->Palette[type]:0;
            if (bounded && (std::fabs(px-p->CenterX)>p->HalfX || std::fabs(py-p->CenterY)>p->HalfY))
                color=((color&0xffff0000)?0x10000u:0u)|(color>=0x100?0x100u:0u)|(color!=0?1u:0u);
            const auto offset=static_cast<std::uint32_t>(y)*pixels->Pitch+static_cast<std::uint32_t>(x)*4;
            std::memcpy(pixels->Pixels+offset,&color,4);
        }
    }
    locked.Close();
}
REIMPL_REPLACE(0x1402696f0,leaf::Update_Minimap_Terrain_VU);
void Update_Minimap_Overlay_VU(void* self) {
    auto* p=static_cast<Minimap_VU*>(self);
    if (Thread_VU()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    if (!Ensure_Minimap_Textures_VU(self,p->Width,p->Height,0)) { p->OverlayDirty=1; return; }
    p->OverlayDirty=0;
    const auto count=static_cast<std::int32_t>(p->Last-p->First);
    Texture_Lock_Guard_VU locked(p->OverlayTexture);void* lock=locked.Value;
    auto* pixels=static_cast<Texture_Lock_VU*>(lock);
    const auto clearBytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(p->Height)*static_cast<std::uint32_t>(p->Width)*4);
    std::memset(pixels->Pixels,0,static_cast<std::size_t>(static_cast<std::int64_t>(clearBytes)));
    if (count) {
        const auto n=static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(p->Width)*static_cast<std::uint32_t>(p->Height)));
        Image_VU fill; fill.Channels=1; fill.Width=p->Width; fill.Height=p->Height;
        fill.Pixels=static_cast<std::uint8_t*>(game_stl::Game_New(static_cast<std::uint64_t>(n)));
        std::unique_ptr<std::uint8_t,decltype(&foundation::Deallocate)> fill_storage(fill.Pixels,&foundation::Deallocate); std::memset(fill.Pixels,0,static_cast<std::size_t>(n));
        Image_VU edge; edge.Channels=1; edge.Width=p->Width; edge.Height=p->Height;
        edge.Pixels=static_cast<std::uint8_t*>(game_stl::Game_New(static_cast<std::uint64_t>(n)));
        std::unique_ptr<std::uint8_t,decltype(&foundation::Deallocate)> edge_storage(edge.Pixels,&foundation::Deallocate); std::memset(edge.Pixels,0,static_cast<std::size_t>(n));
        Image_VU flipped; flipped.Channels=1; flipped.Width=p->Width; flipped.Height=p->Height;
        flipped.Pixels=static_cast<std::uint8_t*>(game_stl::Game_New(static_cast<std::uint64_t>(n)));
        std::unique_ptr<std::uint8_t,decltype(&foundation::Deallocate)> flipped_storage(flipped.Pixels,&foundation::Deallocate); std::memset(flipped.Pixels,0,static_cast<std::size_t>(n));
        float white[4];
        engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(white,255,255,255,255);
        for (std::int32_t i=0;i<count;++i) {
            auto& r=p->First[i];
            const float rangeY=p->MaxY-p->MinY, rangeX=p->MaxX-p->MinX;
            const float ry=(r.Y-p->MinY)/rangeY;
            float x=(r.X-p->MinX)/rangeX, y=1.0f-ry;
            if (p->Reverse) { x=1.0f-x; y=ry; }
            const float sx=x*static_cast<float>(p->Width),sy=y*static_cast<float>(p->Height);
            float ex=((r.Width+r.X)-p->MinX)/rangeX;
            const float ey0=((r.Height+r.Y)-p->MinY)/rangeY;
            float ey=1.0f-ey0;
            if (p->Reverse) { ex=1.0f-ex; ey=ey0; }
            Rasterize_Ellipse_ACL
                (&fill,sx,sy,std::fabs(ex*static_cast<float>(p->Width)-sx)*0.5f,std::fabs(ey*static_cast<float>(p->Height)-sy)*0.5f,white,0);
        }
        std::memmove(edge.Pixels,fill.Pixels,static_cast<std::size_t>(n));
        std::memmove(flipped.Pixels,fill.Pixels,static_cast<std::size_t>(n));
        Flip_Image_Vertically_KE(&flipped);
        Neighbour_Difference_Mask_KE(&edge,128);
        Neighbour_Difference_Mask_KE(&flipped,128);
        Flip_Image_Vertically_KE(&flipped);
        Image_Bytes_Or_KE(&flipped,&edge,&edge);
        Weighted_Filter_Image_ACH(&edge);
        Weighted_Filter_Image_ACH(&fill);
        auto* output=reinterpret_cast<std::uint32_t*>(pixels->Pixels);
        // 1/255 is 0x14081ab88; 255 is 0x1408054e8, both checked in the image.
        constexpr float reciprocal=0.003921568859368563f;
        for (std::int64_t i=0;i<n;++i) {
            std::uint8_t a=0,r=0,g=0,b=0;
            const auto e=edge.Pixels[i],f=fill.Pixels[i];
            if (e && f) {
                const float t=static_cast<float>(f)*reciprocal,inv=1.0f-t;
                auto blend=[&](std::size_t k) {
                    const auto first=static_cast<std::uint8_t>(Truncate_VU(static_cast<float>(Color_Byte_VU(p->Fill[k]))*t));
                    return static_cast<std::uint8_t>(Truncate_VU(static_cast<float>(first)+static_cast<float>(Color_Byte_VU(p->Border[k]))*inv));
                };
                a=blend(3); r=blend(0); g=blend(1); b=blend(2);
            } else if (f || e) {
                const float* color=f?p->Fill:p->Border;
                const float coverage=static_cast<float>(f?f:e)*reciprocal;
                a=static_cast<std::uint8_t>(Truncate_VU(static_cast<float>(Color_Byte_VU(color[3]))*coverage));
                r=static_cast<std::uint8_t>(Truncate_VU(color[0]*255.0f));
                g=static_cast<std::uint8_t>(Truncate_VU(color[1]*255.0f));
                b=static_cast<std::uint8_t>(Truncate_VU(color[2]*255.0f));
            }
            *output++=(static_cast<std::uint32_t>(a)<<24)|(static_cast<std::uint32_t>(r)<<16)|(static_cast<std::uint32_t>(g)<<8)|b;
        }
        fill_storage.reset(); edge_storage.reset(); flipped_storage.reset();

    }
    locked.Close();
}
REIMPL_REPLACE(0x140268fb0,leaf::Update_Minimap_Overlay_VU);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/chunk/chunk_reader.hpp"
namespace {
void Dispose_Dynamic_VU(Dynamic_VU& v) {
    engine::modes::Install_Vector_Table(&v,engine::modes::Vector_Kind::Object_Pointers);
    if(v.Data) {
        if(v.Capacity&0x80000000u) {
            auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v.Data);
        } else game_stl::Game_Delete(v.Data,0);
        v.Data=nullptr; v.Count=0; v.Capacity&=0x80000000u;
    }
}
struct Special_Event_VU { void* Vtable; std::uint8_t Base[8]; };
static_assert(offsetof(Special_Event_VU,Base)==8);
bool Dispatch_Event_List_VU(void* self,void* object,void* argument,std::uintptr_t names,std::uintptr_t count) {
    for(std::int32_t n=0;n<*engine::config::Game_Constants_Offset<std::int32_t>(count);++n) {
        auto* name=*engine::config::Game_Constants_Offset<game_stl::String*>(names)+n;
        if(!object||!argument) continue;
        auto* u=static_cast<Unit_VU*>(object);
        if(u->TransportIndex!=-1) {
            Dynamic_VU children{};engine::modes::Install_Vector_Table(&children,engine::modes::Vector_Kind::Object_Pointers);
            leaf::Append_Contained_Objects_CF(object,&children,0);
            if(children.Count>1) { Dispose_Dynamic_VU(children); continue; }
            for(std::int32_t i=0;i<children.Count;++i) {
                auto child=static_cast<void**>(children.Data)[i];
                if(child&&leaf::Dispatch_Child_Event_VO(self,child,argument,name)) { Dispose_Dynamic_VU(children); return true; }
            }
            Dispose_Dynamic_VU(children);
        }
        if(u->FleetIndex!=-1) {
            auto* fleet=static_cast<Dynamic_VU*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
            if(fleet) for(std::int32_t i=0;i<fleet->Count;++i) {
                auto child=static_cast<void**>(fleet->Data)[i];
                if(child&&leaf::Dispatch_Child_Event_VO(self,child,argument,name)) return true;
            }
        }
        if(u->SpecialAbility && static_cast<std::uint8_t>(leaf::Dispatch_Named_Event_UP(static_cast<Special_Event_VU*>(u->SpecialAbility)->Base,name->c_str(),argument,0))==1) return true;
    }
    return false;
}
struct Loadable_VU {
    std::uint8_t Base[0x30]; std::uint8_t Identity[0x10]; std::uint8_t Flag;
    std::uint8_t Pad41[7]; void* Lua; std::uint64_t Reference; std::uint32_t Value;
};
static_assert(offsetof(Loadable_VU,Identity)==0x30);
static_assert(offsetof(Loadable_VU,Flag)==0x40);
static_assert(offsetof(Loadable_VU,Lua)==0x48);
static_assert(offsetof(Loadable_VU,Reference)==0x50);
static_assert(offsetof(Loadable_VU,Value)==0x58);
}
namespace leaf {
bool Dispatch_Unexcluded_Events_VU(void* self,void* object,void* argument) {
    if(reimpl::original<bool(*)(void*,void*)>(0x140447110)(engine::tutorial::Field<void>(0x0),argument)) return false;
    return Dispatch_Event_List_VU(self,object,argument,0x1088,0x1090);
}
REIMPL_REPLACE(0x1402e59b0,leaf::Dispatch_Unexcluded_Events_VU);
bool Dispatch_Alternate_Events_VU(void* self,void* object,void* argument) {
    return Dispatch_Event_List_VU(self,object,argument,0x1058,0x1060);
}
REIMPL_REPLACE(0x1402e6d80,leaf::Dispatch_Alternate_Events_VU);
bool Has_Any_Unit_Ability_VU(void* object) {
    auto* u=static_cast<Unit_VU*>(object);
    for(std::int32_t ability=1;ability<=76;++ability) {
        switch(ability) {
        case 1: if(u->Interface16Index!=-1) Interface_VU(object,0x10); break;
        case 10: case 38: case 39: {
            void* found;
            if(!engine::ability::Flag2a(engine::ability::Records(),ability)&&u->TeamIndex!=-1) {
                if(!u->Team) break;
                found=leaf::Scan_Records_From_Index_Entry(Get_First_Node_Link(u->Team),ability);
            } else found=u->Abilities[ability].Data;
            if(found) Registry_Interface_VU(ability);
            break;
        }
        case 47: {
            auto manager=*engine::modes::Manager_Field<void*,0x38>();
            // Signature from call site 0x140398555: rcx manager, edx owner; rax pointer.
            auto player=Slot_VU<void*(*)(void*,std::int32_t)>(manager,68)(manager,u->Owner);
            if(player) Singleton_Gate_Check_Entry(player);
            break;
        }
        default: break;
        }
        if(!engine::ability::Flag2a(engine::ability::Records(),ability)&&u->TeamIndex!=-1) {
            auto team=Interface_VU(object,0x16);
            for(std::int32_t i=0;i<Member_Count_VU(team);++i) {
                auto child=Member_At_VU(team,i);
                if(child&&Has_Unit_Ability_VO(child,ability)) return true;
            }
        } else if(u->Abilities[ability].Data) return true;
    }
    return false;
}
REIMPL_REPLACE(0x140398470,leaf::Has_Any_Unit_Ability_VU);
void Sort_Inspection_By_Key_VU(std::int32_t key) {
    auto& current=*reimpl::at<std::int32_t>(0x140a62364);
    auto& direction=*reimpl::at<std::uint8_t>(0x140a62368);
    const bool reverse=current==key&&direction;
    std::uintptr_t comparator;
    switch(key) {
    case 1: comparator=reverse?0x14010c1d0:0x14010c050; break;
    case 2: comparator=reverse?0x14010c1f0:0x14010c070; break;
    case 3: comparator=reverse?0x14010c200:0x14010c080; break;
    case 4: comparator=reverse?0x14010c210:0x14010c090; break;
    case 5: comparator=reverse?0x14010c220:0x14010c0a0; break;
    case 6: comparator=reverse?0x14010c250:0x14010c0d0; break;
    case 7: comparator=reverse?0x14010c260:0x14010c0e0; break;
    case 8: comparator=reverse?0x14010c2b0:0x14010c130; break;
    case 9: comparator=reverse?0x14010c330:0x14010c1b0; break;
    case 10: comparator=reverse?0x14010c2f0:0x14010c170; break;
    default: return;
    }
    auto first=*reimpl::at<std::uint8_t*>(0x140a62538),last=*reimpl::at<std::uint8_t*>(0x140a62540);
    Sort_Inspection_Records_VM(first,last,(last-first)/0x1a8,reinterpret_cast<bool(*)(void*,void*)>(reimpl::at<void>(comparator)));
    direction=(current==key&&direction)?0:1; current=key;
}
REIMPL_REPLACE(0x14010a250,leaf::Sort_Inspection_By_Key_VU);
std::uint32_t Load_Reference_Object_VU(void* self,void* context,void* input) {
    auto* p=static_cast<Loadable_VU*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t ok=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: ok&=static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self,context,input)); break;
        case 1:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 2: reader->Read(&p->Flag,1,nullptr); break;
                case 3: {
                    std::uint64_t saved=0; ok&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(p->Identity):0); break;
                }
                case 5:
                    ok&=static_cast<std::uint8_t>(reader->Read(&p->Reference,8,nullptr));
                    if(p->Reference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&p->Reference),p->Reference,0,0);
                    break;
                case 6: reader->Read(&p->Value,4,nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 4: ok&=Load_Lua_Value_VO(input,&p->Lua,context); break;
        default: break;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x1406adc60,leaf::Load_Reference_Object_VU);
}

#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace {
struct Name_Options_VU { std::uint8_t Base[0x21c4]; std::uint8_t Flags; };
static_assert(offsetof(Name_Options_VU,Flags)==0x21c4);
struct Fleet_Interface_VU { std::uint8_t Base[0x28]; void* Members; };
static_assert(offsetof(Fleet_Interface_VU,Members)==0x28);
struct Filter_Owner_VU { std::uint8_t Base[0x3d]; std::uint8_t Enabled; };
static_assert(offsetof(Filter_Owner_VU,Enabled)==0x3d);
struct Hash_Map_VU {
    std::uint32_t Proxy; float MaximumLoad; void* Head; std::uint64_t Size;
    void* Buckets; void* BucketLast; void* BucketEnd; std::uint64_t Mask; std::uint64_t BucketCount;
};
static_assert(sizeof(Hash_Map_VU)==0x40);
static_assert(offsetof(Hash_Map_VU,MaximumLoad)==4);
static_assert(offsetof(Hash_Map_VU,Head)==8);
static_assert(offsetof(Hash_Map_VU,Size)==0x10);
static_assert(offsetof(Hash_Map_VU,Buckets)==0x18);
static_assert(offsetof(Hash_Map_VU,Mask)==0x30);
static_assert(offsetof(Hash_Map_VU,BucketCount)==0x38);
struct Enum_Registry_VU { std::uint64_t Base; Hash_Map_VU IDs; Hash_Map_VU Names; std::uint64_t Maximum; };
static_assert(offsetof(Enum_Registry_VU,IDs)==8);
static_assert(offsetof(Enum_Registry_VU,Names)==0x48);
static_assert(offsetof(Enum_Registry_VU,Maximum)==0x88);
struct ID_Node_VU { ID_Node_VU* Next; ID_Node_VU* Previous; std::int32_t ID; };
static_assert(offsetof(ID_Node_VU,Next)==0);
static_assert(offsetof(ID_Node_VU,Previous)==8);
static_assert(offsetof(ID_Node_VU,ID)==0x10);
struct ID_Bucket_VU { ID_Node_VU* First; ID_Node_VU* Last; };
struct Lookup_VU { void* Position; void* Found; };
static_assert(sizeof(Lookup_VU)==16);
struct Named_ID_VU { game_stl::String Name; std::int32_t ID; std::uint32_t Padding; };
struct ID_Name_VU { std::int32_t ID; std::uint32_t Padding; game_stl::String Name; };
static_assert(offsetof(Named_ID_VU,ID)==0x20);
static_assert(offsetof(ID_Name_VU,Name)==8);
std::uint64_t Reduce_Hash_VU(std::uint32_t value) {
    value&=0x7fffffffu;
    std::int32_t hash=static_cast<std::int32_t>((value%127773u)*16807u-(value/127773u)*2836u);
    if(hash<0) hash+=0x7fffffff;
    return static_cast<std::uint64_t>(hash);
}
void Copy_String_VU(game_stl::String& to,const game_stl::String& from) {
    leaf::Copy_String_Construct(&to,&from);
}
}
namespace leaf {
void Select_Unit_Type_Name_VU(void* self,void* input,void* output,std::uint8_t fleetOnly) {
    auto* units=static_cast<Dynamic_VU*>(input); auto* out=static_cast<game_stl::String*>(output);
    Unit_Type_VU* primary=nullptr; Unit_Type_VU* best=nullptr;
    std::int32_t priority=999; float score=-1.0f;
    auto prioritize=[&](Unit_Type_VU* t) { if(!primary||t->Priority<priority) { primary=t; priority=t->Priority; } };
    for(std::int32_t i=0;i<units->Count;++i) {
        auto* u=static_cast<Unit_VU*>(static_cast<void**>(units->Data)[i]);
        if(!u||(u->Flags&2)) continue;
        auto* type=static_cast<Unit_Type_VU*>(Tail_To_1403973b0_If_Nonnull(self,u));
        auto* base=static_cast<Unit_Type_VU*>(u->Type);
        void* related=nullptr;
        if(Find_Selectable_In_Hierarchy_VM(u,&related)) {
            if(related) type=static_cast<Unit_Type_VU*>(static_cast<Unit_VU*>(related)->Type);
            prioritize(type);
        } else if(base->Flag14) {
            game_stl::String text; Copy_String_VU(text,base->Name);
            const auto length=text.Size; game_stl::Tidy(&text);
            if(length) type=base;
        }
        if(fleetOnly&&u->FleetIndex==-1) continue;
        if(type->Flag14||type->Flag13) {
            prioritize(type);
            const float candidate=Get_Modified_Speed_RJ(type,u);
            if(!best||score<=candidate) { best=type; score=candidate; }
        } else if(u->FleetIndex!=-1) {
            // Signature from call site 0x1403d1719: rcx unit, edx interface ID 5; rax pointer.
            auto* fleet=static_cast<Fleet_Interface_VU*>(Interface_VU(u,5));
            for(std::int32_t j=0;j<static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc8,0x18>(fleet,fleet->Members));++j) {
                auto* child=static_cast<Unit_VU*>(leaf::Pointer_Element_At_C8_Entry(fleet,u,static_cast<std::uint32_t>(j)));
                auto* childType=static_cast<Unit_Type_VU*>(child->Type);
                const float candidate=Get_Modified_Speed_RJ(childType,child);
                if(!best||score<candidate) { best=childType; score=candidate; }
            }
        } else if(!fleetOnly) {
            auto* candidateType=u->TransportIndex==-1?base:type;
            const float candidate=Get_Modified_Speed_RJ(candidateType,u);
            if(!best||score<candidate) { best=candidateType; score=candidate; }
        }
    }
    auto* chosen=(static_cast<Name_Options_VU*>(self)->Flags&8)?(primary?primary:best):(best?best:primary);
    if(!chosen) { out->Size=0; const_cast<char*>(out->c_str())[0]=0; return; }
    game_stl::String text; Copy_String_VU(text,chosen->Name);
    leaf::Assign_String_TA(out,text.c_str(),text.Size);
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1403d15b0,leaf::Select_Unit_Type_Name_VU);
bool Filter_And_Dispatch_References_VU(void* self,void* input,std::uint8_t force,void** owned) {
    const float fraction=*engine::config::Game_Constants_Field<float,0x1590>();
    if(!static_cast<Filter_Owner_VU*>(self)->Enabled) { Release_VU(*owned); *owned=nullptr; return false; }
    auto* refs=static_cast<game_stl::Vector<void*>*>(input);
    std::int32_t eligible=0;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(refs->Last-refs->First);++i) {
        void* ref=refs->First[i];
        // Signature from call site 0x14060ab57: rcx reference; rax unit pointer.
        auto* unit=Slot_VU<Unit_VU*(*)(void*)>(ref,46)(ref);
        if(unit->FleetIndex!=-1) ++eligible;
    }
    const std::int32_t desired=force?0:(eligible==1?0:Truncate_VU((1.0f-fraction)*static_cast<float>(eligible)+0.5f));
    std::int32_t removed=0; bool changed=false;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(refs->Last-refs->First)&&removed<desired;++i) {
        void* ref=refs->First[i];
        // Signature from call site 0x14060abf7: rcx reference; rax unit pointer.
        auto* unit=Slot_VU<Unit_VU*(*)(void*)>(ref,46)(ref);
        if(unit->FleetIndex!=-1&&Find_Selectable_In_Hierarchy_VM(unit,nullptr)) {
            ++removed;
            auto* last=refs->Last;
            for(auto* dest=refs->First+i;dest+1!=last;++dest) {
                Release_VU(*dest); *dest=dest[1]; Retain_VU(*dest);
            }
            last=refs->Last; Release_VU(last[-1]); last[-1]=nullptr; --refs->Last;
            --i; changed=true;
        }
    }
    for(std::int32_t i=0;i<static_cast<std::int32_t>(refs->Last-refs->First);++i) {
        void* ref=refs->First[i];
        // Signature from call site 0x14060ace7: rcx reference; rax unit pointer.
        auto* unit=Slot_VU<Unit_VU*(*)(void*)>(ref,46)(ref);
        if(unit->FleetIndex!=-1) {
            if(removed<desired&&!force) changed=true;
            else {
                Append_Object_Records_TW(self,unit); ref=refs->First[i];
                // Signature from call site 0x14060ad2a: rcx reference, edx 1, xmm2 float, r9 owned pointer.
                Slot_VU<void(*)(void*,std::uint32_t,float,void*)>(ref,36)(ref,1,(0x1.bc16d6p+59f),*owned);
            }
            ++removed;
        }
    }
    Release_VU(*owned); *owned=nullptr; return changed;
}
REIMPL_REPLACE(0x14060aac0,leaf::Filter_And_Dispatch_References_VU);
bool Register_Enum_Name_VU(void* self,std::int32_t id,const void* input) {
    auto* p=static_cast<Enum_Registry_VU*>(self); auto* name=static_cast<const game_stl::String*>(input);
    auto* normalized=static_cast<game_stl::String*>(Uppercase_Thread_String_UB(Trim_Text_TLS_UT(name->c_str())));
    const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&p->Names),reinterpret_cast<const std::string*>(normalized)));
    Lookup_VU found;
    Find_String_Hash_Position_KO(&p->Names,&found,normalized,hash);
    if((found.Found?found.Found:p->Names.Head)!=p->Names.Head) {
        Debug_Printf_RZ("ERROR: enum entry (%s) already exists!\012",name->c_str()); return false;
    }
    auto& bucket=static_cast<ID_Bucket_VU*>(p->IDs.Buckets)[Reduce_Hash_VU(static_cast<std::uint32_t>(id)^0xdeadbeefu)&p->IDs.Mask];
    auto* candidate=bucket.Last;
    if(candidate!=p->IDs.Head) {
        while(id<candidate->ID) {
            if(candidate==bucket.First) goto insert;
            candidate=candidate->Previous;
        }
        if(candidate->ID>=id&&candidate&&candidate!=p->IDs.Head) return false;
    }
insert:
    Named_ID_VU named;game_stl::Construct_Empty(&named.Name);
    ID_Name_VU numbered;game_stl::Construct_Empty(&numbered.Name);
    struct Cleanup{game_stl::String* First;game_stl::String* Second;~Cleanup(){game_stl::Tidy(Second);game_stl::Tidy(First);}} cleanup{&named.Name,&numbered.Name};
    Copy_String_VU(named.Name,*normalized);named.ID=id;numbered.ID=id;Copy_String_VU(numbered.Name,*name);
    struct InsertedName{void* Node;std::uint8_t Inserted;std::uint8_t Padding[7];} inserted{};
    Insert_Copied_String_Dword_QK(&p->Names,&inserted,&named);
    try{Insert_Integer_String_QK(&p->IDs,&found,&numbered);}
    catch(...){if(inserted.Inserted)foundation::Rollback_UInt_Enum_Name(*reinterpret_cast<foundation::UInt_Enum*>(p),inserted.Node,hash);throw;}
    const auto unsignedID=static_cast<std::uint64_t>(static_cast<std::int64_t>(id));
    if(p->Maximum<unsignedID) p->Maximum=unsignedID;
    return true;
}
REIMPL_REPLACE(0x140341ce0,leaf::Register_Enum_Name_VU);
}

namespace {
struct Lua_Node_VU { Lua_Node_VU* Next; Lua_Node_VU* Previous; game_stl::String Key; void* Value; };
static_assert(sizeof(Lua_Node_VU)==0x38);
static_assert(offsetof(Lua_Node_VU,Next)==0);
static_assert(offsetof(Lua_Node_VU,Previous)==8);
static_assert(offsetof(Lua_Node_VU,Key)==0x10);
static_assert(offsetof(Lua_Node_VU,Value)==0x30);
struct Lua_Bucket_VU { Lua_Node_VU* First; Lua_Node_VU* Last; };
struct Lua_Map_Owner_VU { std::uint8_t Base[0x28]; game_stl::Vector<Hash_Map_VU> Maps; };
static_assert(offsetof(Lua_Map_Owner_VU,Maps)==0x28);
struct UI_Record_VU {
    void* Object; std::uint8_t Pad8[0x18]; void* LeadingButtons[3]; std::uint8_t Pad38[0x10];
    void* Text48; void* Text50; void* Special58; void* Group60[5]; void* Button88;
    void* Special90; void* Group98[9]; void* ButtonE0; void* MainButtons[12];
    void* Text148[2]; void* TailButtons[3]; void* Text170; void* Button178; std::uint64_t Tail;
};
static_assert(sizeof(UI_Record_VU)==0x188);
static_assert(offsetof(UI_Record_VU,Object)==0);
static_assert(offsetof(UI_Record_VU,LeadingButtons)==0x20);
static_assert(offsetof(UI_Record_VU,Text48)==0x48);
static_assert(offsetof(UI_Record_VU,Text50)==0x50);
static_assert(offsetof(UI_Record_VU,Special58)==0x58);
static_assert(offsetof(UI_Record_VU,Group60)==0x60);
static_assert(offsetof(UI_Record_VU,Button88)==0x88);
static_assert(offsetof(UI_Record_VU,Special90)==0x90);
static_assert(offsetof(UI_Record_VU,Group98)==0x98);
static_assert(offsetof(UI_Record_VU,ButtonE0)==0xe0);
static_assert(offsetof(UI_Record_VU,MainButtons)==0xe8);
static_assert(offsetof(UI_Record_VU,Text148)==0x148);
static_assert(offsetof(UI_Record_VU,TailButtons)==0x158);
static_assert(offsetof(UI_Record_VU,Text170)==0x170);
static_assert(offsetof(UI_Record_VU,Button178)==0x178);
struct UI_Record_Owner_VU {
    std::uint8_t Base[0xde0]; UI_Record_VU* Data; std::int32_t Count; std::uint32_t Capacity;
    void* Selected; std::uint8_t PadDF8[0x1b8]; std::uint32_t Active;
};
static_assert(offsetof(UI_Record_Owner_VU,Data)==0xde0);
static_assert(offsetof(UI_Record_Owner_VU,Count)==0xde8);
static_assert(offsetof(UI_Record_Owner_VU,Capacity)==0xdec);
static_assert(offsetof(UI_Record_Owner_VU,Selected)==0xdf0);
static_assert(offsetof(UI_Record_Owner_VU,Active)==0xfb0);
struct UI_Special_Reference_VU { void* Pointer; std::uint8_t Padding[0x48]; };
struct UI_Special_VU {
    std::uint8_t Base[0xc8]; std::uint8_t ReferencesC8[0x18]; std::uint8_t ReferencesE0[0x58];
    UI_Special_Reference_VU References[6];
};
static_assert(offsetof(UI_Special_VU,ReferencesC8)==0xc8);
static_assert(offsetof(UI_Special_VU,ReferencesE0)==0xe0);
static_assert(offsetof(UI_Special_VU,References)==0x138);
void Delete_Ordinary_Button_VU(void* p) {
    if(p) { leaf::ButtonComponent_Destroy_PS(p); game_stl::Game_Delete(p,0x600); }
}
void Delete_Special_Button_VU(void* object) {
    if(!object) return;
    auto* p=static_cast<UI_Special_VU*>(object);
    // Signature from call sites 0x1403cee05/0x1403cee17/0x1403cee43 and following: rcx smart pointer only, release slot 1.
    for(std::int32_t i=5;i>=0;--i) Release_VU(p->References[i].Pointer);
    leaf::Tidy_Reference_Records_RH(p->ReferencesE0); leaf::Tidy_Reference_Records_RH(p->ReferencesC8);
    leaf::BaseComponent_Destroy_SF(p); game_stl::Game_Delete(p,0x300);
}
}
namespace leaf {
std::uint32_t Load_Lua_Map_Vector_VU(void* self,void* context,void* input) {
    auto& maps=static_cast<Lua_Map_Owner_VU*>(self)->Maps;
    auto* reader=static_cast<ChunkReaderClass*>(input);
    auto tidy=[](Hash_Map_VU* p) { engine::lua::Tidy_Member_Map(p); };
    for(auto* map=maps.First;map!=maps.Last;++map) tidy(map);
    maps.Last=maps.First;
    std::int32_t requested=0; std::int64_t index=-1; Lua_Node_VU* current=nullptr; std::uint8_t ok=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: {
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==1) reader->Read(&requested,4,nullptr);
                reader->Close_Micro_Chunk();
            }
            const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));
            const auto size=static_cast<std::uint64_t>(maps.Last-maps.First);
            if(count<size) {
                auto* last=maps.First+count; for(auto* map=last;map!=maps.Last;++map) tidy(map); maps.Last=last;
            } else if(size<count) {
                if(static_cast<std::uint64_t>(maps.End-maps.First)<count) Grow_Lua_Map_Vector_SR(&maps,count);
                else {
                    auto* last=maps.Last;
                    last=static_cast<Hash_Map_VU*>(engine::lua::Construct_Thread_Maps(last,count-size));
                    maps.Last=last;
                }
            }
            break;
        }
        case 2: {
            game_stl::String text{}; text.Capacity=15; ++index;
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==3) reader->Read_String(reinterpret_cast<std::string*>(&text),nullptr);
                auto* map=maps.First+index;
                std::uint32_t hash32=0x84222325;
                for(std::uint64_t i=0;i<text.Size;++i) hash32=(hash32^static_cast<std::uint8_t>(text.c_str()[i]))*0x1b3u;
                const auto hash=Reduce_Hash_VU(hash32);
                Lookup_VU lookup; Find_String_Hash_Position_KO(map,&lookup,&text,hash);
                auto* node=static_cast<Lua_Node_VU*>(lookup.Found);
                if(!node) {
                    if(map->Size==0x492492492492492ull) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x140800768));
                    node=static_cast<Lua_Node_VU*>(game_stl::Game_New(0x38));
                    Copy_String_VU(node->Key,text); node->Value=nullptr;
                    const float load=static_cast<float>(map->Size+1)/static_cast<float>(map->BucketCount);
                    if(load>map->MaximumLoad) { Grow_String_Table_NB(map); Find_String_Hash_Position_KO(map,&lookup,&node->Key,hash); }
                    auto* position=static_cast<Lua_Node_VU*>(lookup.Position); auto* previous=position->Previous;
                    ++map->Size; node->Next=position; node->Previous=previous; previous->Next=node; position->Previous=node;
                    auto& bucket=static_cast<Lua_Bucket_VU*>(map->Buckets)[map->Mask&hash];
                    if(bucket.First==map->Head) { bucket.First=node; bucket.Last=node; }
                    else if(bucket.First==position) bucket.First=node;
                    else if(bucket.Last==previous) bucket.Last=node;
                }
                // Signature from call site 0x140256202: slot 1 releases rcx Lua reference.
                if(node->Value) { Release_VU(node->Value); node->Value=nullptr; }
                reader->Close_Micro_Chunk();
            }
            current=static_cast<Lua_Node_VU*>(maps.First[index].Head)->Next;
            game_stl::Tidy(&text); break;
        }
        case 4: {
            auto* next=current->Next; ok&=Load_Lua_Value_VO(input,&current->Value,context); current=next; break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x140255f40,leaf::Load_Lua_Map_Vector_VU);
void Destroy_UI_Records_VU(void* self) {
    auto* p=static_cast<UI_Record_Owner_VU*>(self);
    for(std::int32_t i=0;i<p->Count;++i) {
        auto& r=p->Data[i];
        Delete_Button_VU(r.Text48); Delete_Button_VU(r.Text50);
        Delete_Special_Button_VU(r.Special90); Delete_Ordinary_Button_VU(r.ButtonE0);
        Delete_Special_Button_VU(r.Special58); Delete_Ordinary_Button_VU(r.Button88);
        for(auto button:r.MainButtons) Delete_Ordinary_Button_VU(button);
        for(auto button:r.TailButtons) Delete_Ordinary_Button_VU(button);
        Delete_Button_VU(r.Text170); Delete_Ordinary_Button_VU(r.Button178);
        for(auto button:r.LeadingButtons) Delete_Ordinary_Button_VU(button);
        for(auto button:r.Text148) Delete_Button_VU(button);
        for(auto button:r.Group60) Delete_Ordinary_Button_VU(button);
        for(auto button:r.Group98) Delete_Ordinary_Button_VU(button);
        r.Object=nullptr;
    }
    if(p->Data) {
        if(p->Capacity&0x80000000u) {
            HeapFree(GetProcessHeap(),0,p->Data);
        } else game_stl::Game_Delete(p->Data,0);
        p->Capacity&=0x80000000u; p->Data=nullptr; p->Count=0;
    }
    p->Active=0; p->Selected=nullptr;
}
REIMPL_REPLACE(0x1403ced60,leaf::Destroy_UI_Records_VU);
}

#include "game/gameobject/go_c/go_c.hpp"
namespace {
struct Population_Manager_VU { std::uint8_t Base[0x10]; std::int32_t Frame; std::uint32_t Padding; void* Objects; };
static_assert(offsetof(Population_Manager_VU,Frame)==0x10);
static_assert(offsetof(Population_Manager_VU,Objects)==0x18);
struct Population_Objects_VU { std::uint8_t Base[0x68]; std::int32_t Count; };
static_assert(offsetof(Population_Objects_VU,Count)==0x68);
struct Population_Item_VU { Unit_Type_VU* Type; std::uint32_t Start; std::int32_t End; };
static_assert(sizeof(Population_Item_VU)==16);
static_assert(offsetof(Population_Item_VU,Type)==0);
static_assert(offsetof(Population_Item_VU,Start)==8);
static_assert(offsetof(Population_Item_VU,End)==12);
struct Population_Node_VU {
    Population_Node_VU* Next; Population_Node_VU* Previous; std::int32_t End; std::uint32_t Start;
    Unit_Type_VU* Type; std::int32_t Owner;
};
static_assert(offsetof(Population_Node_VU,Next)==0);
static_assert(offsetof(Population_Node_VU,End)==0x10);
static_assert(offsetof(Population_Node_VU,Start)==0x14);
static_assert(offsetof(Population_Node_VU,Type)==0x18);
static_assert(offsetof(Population_Node_VU,Owner)==0x20);
struct Population_List_VU { std::uint8_t Base[0x240]; Population_Node_VU* Head; };
static_assert(offsetof(Population_List_VU,Head)==0x240);
struct Population_Object_VU { std::uint8_t Base[0xb8]; Population_List_VU* Queue; };
static_assert(offsetof(Population_Object_VU,Queue)==0xb8);
struct Population_UI_VU {
    std::uint8_t Base[0x2770]; game_stl::Vector<void*> FirstFlags; game_stl::Vector<void*> SecondFlags;
    std::uint8_t Pad27A0[0x294]; std::uint8_t Hidden;
};
static_assert(offsetof(Population_UI_VU,FirstFlags)==0x2770);
static_assert(offsetof(Population_UI_VU,SecondFlags)==0x2788);
static_assert(offsetof(Population_UI_VU,Hidden)==0x2a34);
struct Population_Button_VU { std::uint8_t Base[0xa8]; std::int32_t ID; };
static_assert(offsetof(Population_Button_VU,ID)==0xa8);
Population_Manager_VU* Population_Manager_Ptr_VU() { return *engine::modes::Manager_Field<Population_Manager_VU*,0x38>(); }
void Append_Population_VU(game_stl::Vector<Population_Item_VU>& entries,const Population_Item_VU& value) {
    if(entries.Last==entries.End) leaf::Insert_Words16_SW(&entries,entries.Last,&value);
    else *entries.Last++=value;
}
}
namespace leaf {
void Populate_Type_Buttons_VU(void* self) {
    // Signature from call sites 0x14031162f/0x140311651 and the hide loops:
    // slot 15 takes rcx button and DL hide flag, with no result consumed.
    auto* p=static_cast<Population_UI_VU*>(self);
    game_stl::Vector<Population_Item_VU> entries{};
    const auto owner=leaf_c::Current_Pointer_Field_4C(::players::Primary_Field<leaf_c::PointerList>());
    const auto count=static_cast<Population_Objects_VU*>(Population_Manager_Ptr_VU()->Objects)->Count;
    for(std::int32_t i=0;i<count;++i) {
        auto* object=static_cast<Unit_VU*>(Cached_List_Element_At_Entry(Population_Manager_Ptr_VU()->Objects,i));
        if(object->Owner!=owner||!object->Linked) continue;
        auto* type=static_cast<Unit_Type_VU*>(object->Type);
        bool eligible=false;
        if(type&&type->Flag13) {
            game_stl::String name; Copy_String_VU(name,type->Name); eligible=name.Size!=0; game_stl::Tidy(&name);
        }
        if(!eligible) continue;
        bool duplicate=false;
        for(auto* e=entries.First;e!=entries.Last;++e) if(e->Type==type) { duplicate=true; break; }
        if(duplicate) continue;
        if(!object->Linked||!gameobject::Has_Type_Flags_13_14(static_cast<GameObjectClass*>(object->Linked))) Append_Population_VU(entries,{type,0,0});
    }
    // Original local at rbp-0x49 has 16 bytes, with its first 12 zeroed for the query.
    float point[4]={0,0,0,0};
    auto* objects=static_cast<Dynamic_VU*>(Filter_Objects_KX(Population_Manager_Ptr_VU()->Objects,3,-1,-1,point,0.0f,0x7fffffff,-1));
    for(std::int32_t i=0;i<objects->Count;++i) {
        auto* object=static_cast<Population_Object_VU*>(static_cast<void**>(objects->Data)[i]);
        auto* queue=object->Queue;
        if(!queue) continue;
        for(auto* n=queue->Head->Next;n!=queue->Head;n=n->Next) {
            if(n->Type->Flag13&&n->Owner==owner) Append_Population_VU(entries,{n->Type,n->Start,n->End});
        }
    }
    for(std::int32_t id=0x289;id<0x294;++id) Hide_VU(Table_Object_VU(id),1);
    for(std::int32_t id=0x2a0;id<0x2ab;++id) Hide_VU(Table_Object_VU(id),1);
    void* selector=Table_Object_VU(0x27d);
    auto clear=[&](std::int32_t first,std::int32_t last,void** flags) {
        for(std::int32_t id=first;id<last;++id) {
            void* button=Table_Object_VU(id); Hide_VU(button,1); Set_Pointer_Slot_RX(button,nullptr,1); Set_Flag_Pair(flags[id-first],1);
        }
    };
    auto size=static_cast<std::int32_t>(entries.Last-entries.First);
    if(size<1||p->Hidden) {
        Hide_VU(selector,1); clear(0x27e,0x289,p->FirstFlags.First); clear(0x295,0x2a0,p->SecondFlags.First);
    } else {
        Hide_VU(selector,0);
        // Signature from call site 0x1403116b0: rcx selector, edx selected index.
        Slot_VU<void(*)(void*,std::int32_t)>(selector,96)(selector,(size>6?6:size)-1);
        Sort_Records16_VO(entries.First,entries.Last,entries.Last-entries.First,Compare_Ranked_Type_Records);
        auto* manager=Population_Manager_Ptr_VU(); const auto frame=manager?manager->Frame:0;
        std::int32_t id=0x27e;
        for(auto* e=entries.First;e!=entries.Last&&id<=0x288;++e,++id) {
            auto* type=e->Type; const auto start=e->Start; const auto end=e->End;
            reimpl::original<void*(*)(void*,void*)>(0x1402a87a0)(Population_Manager_Ptr_VU()->Objects,type);
            void* button=Table_Object_VU(id); Hide_VU(button,0); Set_Pointer_Slot_RX(button,type,0);
            auto apply=Slot_VU<void(*)(void*,void*)>(button,22);
            auto value=reimpl::original<void*(*)(void*,std::uint32_t)>(0x14034be00)(button,0);
            // Signature from call site 0x140311762: rcx button, rdx returned value.
            apply(button,value);
            float progress=0.0f;
            if(end==0) progress=1.0f;
            else if(end>=frame) {
                const float ratio=static_cast<float>(static_cast<std::uint32_t>(frame)-start)/static_cast<float>(static_cast<std::uint32_t>(end)-start);
                if(!(0.0f>ratio)) progress=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f),_mm_set_ss(ratio)));
            }
            // Signature from call site 0x1403117af: rcx button, xmm1 progress, r8d zero.
            Slot_VU<void(*)(void*,float,std::uint32_t)>(button,30)(button,progress,0);
            game_stl::String text; Copy_String_VU(text,type->Name);
            if(text.Size) {
                // Signature from call site 0x1403117e6: rcx button, rdx text, r8d zero.
                Slot_VU<void(*)(void*,const char*,std::uint32_t)>(button,20)(button,text.c_str(),0);
            }
            const auto buttonID=static_cast<Population_Button_VU*>(button)->ID;
            Set_Flag_Pair(p->FirstFlags.First[buttonID-0x27e],1); game_stl::Tidy(&text);
        }
        for(;id<0x289;++id) {
            void* button=Table_Object_VU(id); Hide_VU(button,1); Set_Pointer_Slot_RX(button,nullptr,1); Set_Flag_Pair(p->FirstFlags.First[id-0x27e],1);
        }
        clear(0x295,0x2a0,p->SecondFlags.First);
        static bool reported=false;
        if(!reported) {
            reported=true;
            std::fprintf(stderr,"Fork campaign type buttons populated: entries=%d frame=%u\n",size,static_cast<unsigned>(frame));
            std::fflush(stderr);
        }
    }
    if(entries.First) game_stl::Deallocate_Bytes(entries.First,static_cast<std::uint64_t>(entries.End-entries.First)*16);
}
REIMPL_REPLACE(0x140311380,leaf::Populate_Type_Buttons_VU);
}
