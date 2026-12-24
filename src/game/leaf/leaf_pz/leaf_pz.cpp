#include "game/ai/plan_save.hpp"
#include "game/modes/land_search.hpp"
#include "game/modes/formation_order.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/players/registry_access.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_parser.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/graphics_profiles.hpp"
#include "game/render/terrain_track_definitions.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "leaf_api_pz.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include <cstddef>
#include <cstring>
#include <algorithm>

namespace {
// Original names unknown. Layouts follow the named operations and accesses
// in the assigned routines; only accessed members are represented.
struct ModeRequest {
    std::uint8_t Active; std::uint8_t Padding1[3];
    std::uint32_t Mode;
    DynamicVectorClass<void*> Objects;
    std::int32_t Command;
    std::uint32_t Options;
    float Duration;
};
static_assert(offsetof(ModeRequest, Active)==0);
static_assert(offsetof(ModeRequest, Mode)==4);
static_assert(offsetof(ModeRequest, Objects)==8);
static_assert(offsetof(ModeRequest, Command)==0x20);
static_assert(offsetof(ModeRequest, Options)==0x24);
static_assert(offsetof(ModeRequest, Duration)==0x28);
struct ModeOwner { std::uint8_t Padding[0x928]; ModeRequest Request; };
static_assert(offsetof(ModeOwner, Request)==0x928);
struct ReticleState { std::uint8_t Active; std::uint8_t Padding[3]; std::int32_t Id; };
static_assert(offsetof(ReticleState,Active)==0);
static_assert(offsetof(ReticleState,Id)==4);
struct ObjectToggle { std::uint8_t Padding[0x28]; std::uint8_t Enabled; };
static_assert(offsetof(ObjectToggle,Enabled)==0x28);
struct ModeObject {
    std::uint8_t Padding0[0x50]; std::int32_t Id;
    std::uint8_t Padding54[0x158-0x54]; ObjectToggle* Toggle;
    std::uint8_t Padding160[0x369-0x160]; std::int8_t Player;
};
static_assert(offsetof(ModeObject,Id)==0x50);
static_assert(offsetof(ModeObject,Toggle)==0x158);
static_assert(offsetof(ModeObject,Player)==0x369);
struct Ribbon { std::uint8_t Padding[0x140]; std::uint8_t Enabled; };
static_assert(offsetof(Ribbon,Enabled)==0x140);
struct RibbonLink { void* Unused0; RibbonLink* Next; void* Unused10; void* ObjectMember; };
static_assert(offsetof(RibbonLink,Next)==8);
static_assert(offsetof(RibbonLink,ObjectMember)==0x18);
struct RibbonCollection {
    std::uint8_t Padding0[0x1c8]; RibbonLink* First;
    std::uint8_t Padding1d0[0x18]; std::uint32_t Count;
    std::uint8_t Padding1ec[4]; std::int32_t CachedIndex;
    std::uint8_t Padding1f4[4]; RibbonLink* Cached;
};
static_assert(offsetof(RibbonCollection,First)==0x1c8);
static_assert(offsetof(RibbonCollection,Count)==0x1e8);
static_assert(offsetof(RibbonCollection,CachedIndex)==0x1f0);
static_assert(offsetof(RibbonCollection,Cached)==0x1f8);
struct RibbonOwner { void* Unused; RibbonCollection* Collection; };
static_assert(offsetof(RibbonOwner,Collection)==8);
struct Record84 { std::uint32_t Values[20]; std::uint8_t Flags[3]; std::uint8_t Padding; };
static_assert(sizeof(Record84)==0x54);
static_assert(offsetof(Record84,Values)==0);
static_assert(offsetof(Record84,Flags)==0x50);
struct Record84Vector { void* Vtable; Record84* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Record84Vector,Data)==8);
static_assert(offsetof(Record84Vector,Capacity)==0x14);
void Copy_Record(Record84* destination, const Record84* source) {
    for (int i=0;i<20;++i) destination->Values[i]=source->Values[i];
    for (int i=0;i<3;++i) destination->Flags[i]=source->Flags[i];
}
struct NameIndexes { void* Index[123]; };
static_assert(offsetof(NameIndexes,Index)==0);
struct ObjectManager { std::uint8_t Padding[0x18]; leaf_c::Entry72Owner* Entries; };
static_assert(offsetof(ObjectManager,Entries)==0x18);
struct LinkedObject { std::uint8_t Padding0[0x50]; std::uint32_t Id; std::uint8_t Padding54[0x3a0-0x54]; std::uint8_t Flags; };
static_assert(offsetof(LinkedObject,Id)==0x50);
static_assert(offsetof(LinkedObject,Flags)==0x3a0);
struct ObjectLink { void* Unused; ObjectLink* Next; void* Unused10; void* Member; };
static_assert(offsetof(ObjectLink,Next)==8);
static_assert(offsetof(ObjectLink,Member)==0x18);
struct ObjectEntry { void* Unused; ObjectLink Sentinel; };
static_assert(offsetof(ObjectEntry,Sentinel)==8);
struct IdListOwner { std::uint8_t Padding0[0x24]; std::int32_t Index; std::uint8_t Padding28[8]; DynamicVectorClass<std::uint32_t> Ids; };
static_assert(offsetof(IdListOwner,Index)==0x24);
static_assert(offsetof(IdListOwner,Ids)==0x30);
}

namespace leaf {
void Set_Mode_Request_PZ(void* self, void* source, std::uint32_t options, std::int32_t command, std::uint32_t mode, float duration) {
    auto* owner=static_cast<ModeOwner*>(self);
    if (static_cast<DynamicVectorClass<void*>*>(source)->ActiveCount<=0 || static_cast<std::uint32_t>(command)-1>=0x4c || mode>=7) return;
    Reset_Owned_Buffer(&owner->Request);
    owner->Request.Duration=duration; owner->Request.Active=1;
    Assign_Pointer_Vector_BP(&owner->Request.Objects,source);
    owner->Request.Options=options; owner->Request.Command=command; owner->Request.Mode=mode;
    Release_Object_860_When_State_One(self); Release_Mode_Selection_PT(self); Reset_Mode_Object_Flags_NT();
}
REIMPL_REPLACE(0x140035e40,leaf::Set_Mode_Request_PZ);
void Set_Global_Mode_Request_PZ(void* source, std::uint32_t options, std::int32_t command, std::uint32_t mode, float duration) {
    if (static_cast<DynamicVectorClass<void*>*>(source)->ActiveCount<=0 || static_cast<std::uint32_t>(command)-1>=0x4c || mode>=7) return;
    auto* request=engine::ui::HUD_Field<ModeRequest,0x928>();
    Reset_Owned_Buffer(request); request->Duration=duration; request->Active=1;
    Assign_Pointer_Vector_BP(&request->Objects,source);
    request->Mode=mode; request->Command=command; request->Options=options;
    auto* owner=engine::ui::HUD_Field<void,0x0>();
    Release_Object_860_When_State_One(owner); Release_Mode_Selection_PT(owner); Reset_Mode_Object_Flags_NT();
}
REIMPL_REPLACE(0x140037940,leaf::Set_Global_Mode_Request_PZ);
std::uintptr_t Remove_Global_Mode_Object_PZ(void* object) {
    auto* reticle=engine::ui::HUD_Field<ReticleState,0x880>();
    if (reticle->Active==1 && reticle->Id!=0x3fffff && static_cast<ModeObject*>(object)->Id==reticle->Id) Clear_Targeting_Reticles_PA(engine::ui::HUD_Field<void,0x0>());
    auto erase=[object](DynamicVectorClass<void*>* list) {
        auto** cursor=list->Vector;
        const auto count=list->ActiveCount;
        if (cursor && count>0) for (std::int32_t i=0;i<count;++i) if (cursor[i]==object) { if (i!=-1) Erase_Pointer_Vector_BP(list,i); break; }
    };
    erase(engine::ui::HUD_Field<DynamicVectorClass<void*>,0x40>());
    auto* request=engine::ui::HUD_Field<ModeRequest,0x928>();
    auto** cursor=request->Objects.Vector;
    const auto count=request->Objects.ActiveCount;
    if (cursor && count>0) for (std::int32_t i=0;i<count;++i) if (cursor[i]==object) {
        if (i>=0) {
            if (request->Mode==2 && request->Objects.ActiveCount>0) {
                auto* first=static_cast<ModeObject*>(request->Objects.Vector[0]);
                if (first && first->Player!=-1 && first->Toggle) first->Toggle->Enabled=0;
            }
            Reset_Owned_Buffer(request);
            Release_Object_860_When_State_One(engine::ui::HUD_Field<void,0x0>());
            Release_Mode_Selection_PT(engine::ui::HUD_Field<void,0x0>());
            // A zero flag suppresses the callback, so its unused argument registers are immaterial.
            Invoke_Callback_If_Flagged(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0,0);
            erase(&request->Objects);
        }
        break;
    }
    auto& selected=*engine::ui::HUD_Field<void*,0x960>(); if (selected==object) selected=nullptr;
    auto& target=*engine::ui::HUD_Field<void*,0x890>(); if (target==object) target=nullptr;
    return reinterpret_cast<std::uintptr_t>(target);
}
REIMPL_REPLACE(0x140037d20,leaf::Remove_Global_Mode_Object_PZ);
std::uint32_t Shutdown_Render_Resources_PZ() { Release_Render_Globals_PT(); Shutdown_D3d_Effects_PS(); return 0; }
REIMPL_REPLACE(0x14017a440,leaf::Shutdown_Render_Resources_PZ);
void Emit_Enabled_Ribbons_PZ(void* self, void* argument, const void* position) {
    auto* owner=static_cast<RibbonOwner*>(self);
    const auto count=owner->Collection->Count;
    for (std::uint32_t i=0;i<count;++i) {
        auto* list=owner->Collection;
        const auto index=static_cast<std::int32_t>(i);
        if (index==static_cast<std::int32_t>(static_cast<std::uint32_t>(list->CachedIndex)+1)) { list->CachedIndex=index; list->Cached=list->Cached->Next; }
        else if (index!=list->CachedIndex) {
            auto* node=list->First; list->Cached=node; list->CachedIndex=0;
            for (std::int32_t j=0;j<index;++j) { node=node->Next; list->Cached=node; list->CachedIndex=j+1; }
        }
        void* member=list->Cached->ObjectMember;
        auto* ribbon=member ? reinterpret_cast<Ribbon*>(reinterpret_cast<std::uintptr_t>(member)-0x10) : nullptr;
        if (ribbon->Enabled) Emit_Ribbon_Quads_PV(ribbon,argument,position);
    }
}
REIMPL_REPLACE(0x140191ee0,leaf::Emit_Enabled_Ribbons_PZ);
void Move_Record84_Range_PZ(void* self, std::int32_t destination, std::int32_t source, std::int32_t count) {
    auto* vector=static_cast<Record84Vector*>(self);
    if (!count) return;
    if (vector->Capacity & 0x80000000) { foundation::Move_Bytes(vector->Data+destination,vector->Data+source,static_cast<std::int64_t>(count)*0x54); return; }
    if (source<destination) { for (std::int64_t i=static_cast<std::int64_t>(count)-1;i>=0;--i) Copy_Record(vector->Data+destination+i,vector->Data+source+i); }
    else { for (std::int32_t i=0;i<count;++i) Copy_Record(vector->Data+destination+i,vector->Data+source+i); }
}
REIMPL_REPLACE(0x1404a8980,leaf::Move_Record84_Range_PZ);
void* Collect_Unflagged_Object_Ids_PZ(void* self) {
    auto* owner=static_cast<IdListOwner*>(self);
    auto* manager=*engine::modes::Manager_Field<ObjectManager*,0x38>();
    auto* entry=reinterpret_cast<ObjectEntry*>(leaf_c::Entry72_At(manager->Entries,owner->Index));
    owner->Ids.ActiveCount=0;
    if (entry) for (auto* node=entry->Sentinel.Next;node!=&entry->Sentinel;node=node->Next) {
        auto* object=node->Member ? reinterpret_cast<LinkedObject*>(reinterpret_cast<std::uintptr_t>(node->Member)-0x18) : nullptr;
        if (object && !(object->Flags & 2)) {
            const auto id=object->Id;
            const auto capacity=owner->Ids.VectorMax;
            if (capacity<=owner->Ids.ActiveCount) foundation::set_dword_vector_capacity(&owner->Ids,capacity+std::max(capacity/10,10),0,1);
            owner->Ids.Vector[owner->Ids.ActiveCount]=id; ++owner->Ids.ActiveCount;
        }
    }
    return &owner->Ids;
}
REIMPL_REPLACE(0x140512d50,leaf::Collect_Unflagged_Object_Ids_PZ);
void* Build_Type_Name_Indexes_PZ(void* self) {
    foundation::Construct_Property_Indexes(self);return self;
}
REIMPL_REPLACE(0x140515ee0,leaf::Build_Type_Name_Indexes_PZ);

namespace {
// Original name unknown; members identified by their serialized chunk IDs.
struct SerializedProperties {
    std::uint8_t Padding_0[0x10];
    std::uint32_t Chunk_00_10;
    std::uint32_t Chunk_01_14;
    std::uint32_t Chunk_02_18;
    std::uint32_t Chunk_02_1c;
    std::uint32_t Chunk_02_20;
    std::uint8_t Padding_24[0xc];
    std::uint32_t Chunk_03_30;
    std::uint32_t Chunk_04_34;
    std::uint32_t Chunk_05_38;
    std::uint32_t Chunk_06_3c;
    std::uint32_t Chunk_07_40;
    std::uint32_t Chunk_08_44;
    std::uint32_t Chunk_09_48;
    std::uint32_t Chunk_0a_4c;
    std::uint32_t Chunk_0b_50;
    std::uint32_t Chunk_0c_54;
    std::uint32_t Chunk_0d_58;
    std::uint32_t Chunk_0e_5c;
    std::uint32_t Chunk_0f_60;
    std::uint32_t Chunk_10_64;
    std::uint32_t Chunk_11_68;
    std::uint32_t Chunk_12_6c;
    std::uint32_t Chunk_13_70;
    std::uint32_t Chunk_14_74;
    std::uint32_t Chunk_15_78;
    std::uint32_t Chunk_16_7c;
    std::uint32_t Chunk_16_80;
    std::uint32_t Chunk_16_84;
    std::uint32_t Chunk_28_88;
    std::uint8_t Chunk_17_8c;
    std::uint8_t Padding_8d[0x3];
    std::uint32_t Chunk_18_90;
    std::uint8_t Padding_94[0x4];
    std::uint32_t Chunk_19_98;
    std::uint32_t Chunk_1a_9c;
    std::uint32_t Chunk_29_a0;
    std::uint32_t Chunk_1b_a4;
    std::uint32_t Chunk_22_a8;
    std::uint32_t Chunk_23_ac;
    std::uint32_t Chunk_25_b0;
    std::uint32_t Chunk_24_b4;
    std::uint32_t Chunk_26_b8;
    std::uint32_t Chunk_27_bc[3];
    std::uint8_t Padding_c8[0x30];
    std::uint32_t Chunk_1d_f8;
    std::uint32_t Chunk_1e_fc;
    std::uint32_t Chunk_1f_100;
    std::uint32_t Chunk_20_104;
    std::uint32_t Chunk_21_108;
    std::uint8_t Padding_10c[0x2];
    std::uint8_t Chunk_1c_10e;
};
static_assert(offsetof(SerializedProperties,Chunk_00_10)==0x10);
static_assert(offsetof(SerializedProperties,Chunk_01_14)==0x14);
static_assert(offsetof(SerializedProperties,Chunk_02_18)==0x18);
static_assert(offsetof(SerializedProperties,Chunk_02_1c)==0x1c);
static_assert(offsetof(SerializedProperties,Chunk_02_20)==0x20);
static_assert(offsetof(SerializedProperties,Chunk_03_30)==0x30);
static_assert(offsetof(SerializedProperties,Chunk_04_34)==0x34);
static_assert(offsetof(SerializedProperties,Chunk_05_38)==0x38);
static_assert(offsetof(SerializedProperties,Chunk_06_3c)==0x3c);
static_assert(offsetof(SerializedProperties,Chunk_07_40)==0x40);
static_assert(offsetof(SerializedProperties,Chunk_08_44)==0x44);
static_assert(offsetof(SerializedProperties,Chunk_09_48)==0x48);
static_assert(offsetof(SerializedProperties,Chunk_0a_4c)==0x4c);
static_assert(offsetof(SerializedProperties,Chunk_0b_50)==0x50);
static_assert(offsetof(SerializedProperties,Chunk_0c_54)==0x54);
static_assert(offsetof(SerializedProperties,Chunk_0d_58)==0x58);
static_assert(offsetof(SerializedProperties,Chunk_0e_5c)==0x5c);
static_assert(offsetof(SerializedProperties,Chunk_0f_60)==0x60);
static_assert(offsetof(SerializedProperties,Chunk_10_64)==0x64);
static_assert(offsetof(SerializedProperties,Chunk_11_68)==0x68);
static_assert(offsetof(SerializedProperties,Chunk_12_6c)==0x6c);
static_assert(offsetof(SerializedProperties,Chunk_13_70)==0x70);
static_assert(offsetof(SerializedProperties,Chunk_14_74)==0x74);
static_assert(offsetof(SerializedProperties,Chunk_15_78)==0x78);
static_assert(offsetof(SerializedProperties,Chunk_16_7c)==0x7c);
static_assert(offsetof(SerializedProperties,Chunk_16_80)==0x80);
static_assert(offsetof(SerializedProperties,Chunk_16_84)==0x84);
static_assert(offsetof(SerializedProperties,Chunk_28_88)==0x88);
static_assert(offsetof(SerializedProperties,Chunk_17_8c)==0x8c);
static_assert(offsetof(SerializedProperties,Chunk_18_90)==0x90);
static_assert(offsetof(SerializedProperties,Chunk_19_98)==0x98);
static_assert(offsetof(SerializedProperties,Chunk_1a_9c)==0x9c);
static_assert(offsetof(SerializedProperties,Chunk_29_a0)==0xa0);
static_assert(offsetof(SerializedProperties,Chunk_1b_a4)==0xa4);
static_assert(offsetof(SerializedProperties,Chunk_22_a8)==0xa8);
static_assert(offsetof(SerializedProperties,Chunk_23_ac)==0xac);
static_assert(offsetof(SerializedProperties,Chunk_25_b0)==0xb0);
static_assert(offsetof(SerializedProperties,Chunk_24_b4)==0xb4);
static_assert(offsetof(SerializedProperties,Chunk_26_b8)==0xb8);
static_assert(offsetof(SerializedProperties,Chunk_27_bc)==0xbc);
static_assert(offsetof(SerializedProperties,Chunk_1d_f8)==0xf8);
static_assert(offsetof(SerializedProperties,Chunk_1e_fc)==0xfc);
static_assert(offsetof(SerializedProperties,Chunk_1f_100)==0x100);
static_assert(offsetof(SerializedProperties,Chunk_20_104)==0x104);
static_assert(offsetof(SerializedProperties,Chunk_21_108)==0x108);
static_assert(offsetof(SerializedProperties,Chunk_1c_10e)==0x10e);

}
std::uint8_t Save_Properties_PZ(void* self, ChunkWriterClass* writer) {
    if (!writer) return 0;
    auto* record=static_cast<SerializedProperties*>(self);
    bool ok=true;
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&record->Chunk_00_10,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&record->Chunk_01_14,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&record->Chunk_02_18,4,nullptr);
    ok &= writer->Write(&record->Chunk_02_1c,4,nullptr);
    ok &= writer->Write(&record->Chunk_02_20,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&record->Chunk_03_30,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&record->Chunk_04_34,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&record->Chunk_05_38,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(&record->Chunk_06_3c,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&record->Chunk_07_40,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(8);
    ok &= writer->Write(&record->Chunk_08_44,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(9);
    ok &= writer->Write(&record->Chunk_09_48,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(10);
    ok &= writer->Write(&record->Chunk_0a_4c,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0xb);
    ok &= writer->Write(&record->Chunk_0b_50,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0xc);
    ok &= writer->Write(&record->Chunk_0c_54,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0xd);
    ok &= writer->Write(&record->Chunk_0d_58,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0xe);
    ok &= writer->Write(&record->Chunk_0e_5c,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0xf);
    ok &= writer->Write(&record->Chunk_0f_60,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x10);
    ok &= writer->Write(&record->Chunk_10_64,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x11);
    ok &= writer->Write(&record->Chunk_11_68,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x12);
    ok &= writer->Write(&record->Chunk_12_6c,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x13);
    ok &= writer->Write(&record->Chunk_13_70,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x14);
    ok &= writer->Write(&record->Chunk_14_74,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x15);
    ok &= writer->Write(&record->Chunk_15_78,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x16);
    ok &= writer->Write(&record->Chunk_16_7c,4,nullptr);
    ok &= writer->Write(&record->Chunk_16_80,4,nullptr);
    ok &= writer->Write(&record->Chunk_16_84,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x17);
    ok &= writer->Write(&record->Chunk_17_8c,1,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x28);
    ok &= writer->Write(&record->Chunk_28_88,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x18);
    ok &= writer->Write(&record->Chunk_18_90,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x19);
    ok &= writer->Write(&record->Chunk_19_98,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x1a);
    ok &= writer->Write(&record->Chunk_1a_9c,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x1b);
    ok &= writer->Write(&record->Chunk_1b_a4,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x29);
    ok &= writer->Write(&record->Chunk_29_a0,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x1c);
    ok &= writer->Write(&record->Chunk_1c_10e,1,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x1d);
    ok &= writer->Write(&record->Chunk_1d_f8,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x1e);
    ok &= writer->Write(&record->Chunk_1e_fc,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x1f);
    ok &= writer->Write(&record->Chunk_1f_100,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x20);
    ok &= writer->Write(&record->Chunk_20_104,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x21);
    ok &= writer->Write(&record->Chunk_21_108,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x22);
    ok &= writer->Write(&record->Chunk_22_a8,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x23);
    ok &= writer->Write(&record->Chunk_23_ac,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x24);
    ok &= writer->Write(&record->Chunk_24_b4,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x25);
    ok &= writer->Write(&record->Chunk_25_b0,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x26);
    ok &= writer->Write(&record->Chunk_26_b8,4,nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0x27);
    ok &= writer->Write(&record->Chunk_27_bc,12,nullptr);
    ok &= writer->End_Micro_Chunk();
    return ok;
}
REIMPL_REPLACE(0x1402cfaf0,leaf::Save_Properties_PZ);

namespace {
// Original name unknown; members identified by their serialized chunk IDs.
struct ParticleSaveSource {
    std::uint8_t Padding_0[0x10];
    char Name[0x400];
    std::uint32_t Chunk_14;
    std::uint8_t SaveActive;
    std::uint8_t Padding_415[0x3];
    std::uint32_t Chunk_04;
    std::uint8_t PayloadA[0x48];
    std::uint8_t PayloadB[0x48];
    std::uint8_t PayloadC[0x48];
    std::uint8_t Padding_4f4[0x4];
    std::uint8_t ByteFloatsA[0x50];
    std::uint8_t ByteFloatsB[0x50];
    std::uint8_t ByteFloatsC[0x50];
    std::uint8_t ByteFloatsD[0x50];
    std::uint8_t DwordFloatsA[0xb0];
    std::uint8_t DwordFloatsB[0xb0];
    std::uint8_t DwordFloatsC[0xb0];
    std::uint32_t Chunk_2c[4];
    std::uint8_t Chunk_2d;
    std::uint8_t Padding_859[0x3];
    std::uint32_t Chunk_12;
    std::uint32_t Chunk_13;
    std::uint32_t Chunk_17;
    std::uint8_t Chunk_23;
    std::uint8_t Chunk_48;
    std::uint8_t Padding_86a[0x2];
    std::uint32_t Chunk_05;
    std::uint8_t Padding_870[0x8];
    std::uint32_t Chunk_0f;
    std::uint8_t Chunk_2b;
    std::uint8_t Chunk_2e;
    std::uint8_t Chunk_3b;
    std::uint8_t Chunk_3d;
    std::uint32_t Chunk_3e;
    std::uint32_t Chunk_3f;
    std::uint32_t Chunk_40;
    std::uint32_t Chunk_47;
    std::uint8_t Chunk_41;
    std::uint8_t Padding_891[0x3];
    std::uint32_t Chunk_42;
    std::uint32_t Chunk_2f;
    std::uint32_t Chunk_30;
    std::uint8_t Chunk_07;
    std::uint8_t Padding_8a1[0x3];
    std::uint32_t Chunk_24;
    std::uint32_t Chunk_33;
    std::uint32_t Chunk_32;
    std::uint32_t Chunk_34;
    std::uint32_t Chunk_3c;
    std::uint32_t Chunk_25;
    std::uint32_t Chunk_26;
    std::uint32_t Chunk_2a;
    std::uint32_t Chunk_27;
    std::uint8_t Padding_8c8[0x8];
    char ResourceName[0x408];
    char ExtraName[0x400];
    std::uint32_t Chunk_10;
    std::uint8_t Chunk_43;
    std::uint8_t Padding_10dd[0x3];
    std::uint32_t Chunk_28;
    std::uint8_t Padding_10e4[0x4];
    std::uint32_t Chunk_0a[3];
    std::uint8_t Chunk_35;
    std::uint8_t Padding_10f5[0x3];
    std::uint32_t Chunk_0c;
    std::uint32_t Chunk_09;
    std::uint32_t Chunk_0b;
    std::uint8_t Chunk_31;
    std::uint8_t Chunk_44;
    std::uint8_t Chunk_08;
    std::uint8_t Padding_1107[0x1];
    ParticleSaveSource* RelatedA;
    ParticleSaveSource* RelatedB;
    std::uint8_t Padding_1118[0x240];
    std::uint8_t Chunk_46;
};
static_assert(offsetof(ParticleSaveSource,Name)==0x10);
static_assert(offsetof(ParticleSaveSource,Chunk_14)==0x410);
static_assert(offsetof(ParticleSaveSource,SaveActive)==0x414);
static_assert(offsetof(ParticleSaveSource,Chunk_04)==0x418);
static_assert(offsetof(ParticleSaveSource,PayloadA)==0x41c);
static_assert(offsetof(ParticleSaveSource,PayloadB)==0x464);
static_assert(offsetof(ParticleSaveSource,PayloadC)==0x4ac);
static_assert(offsetof(ParticleSaveSource,ByteFloatsA)==0x4f8);
static_assert(offsetof(ParticleSaveSource,ByteFloatsB)==0x548);
static_assert(offsetof(ParticleSaveSource,ByteFloatsC)==0x598);
static_assert(offsetof(ParticleSaveSource,ByteFloatsD)==0x5e8);
static_assert(offsetof(ParticleSaveSource,DwordFloatsA)==0x638);
static_assert(offsetof(ParticleSaveSource,DwordFloatsB)==0x6e8);
static_assert(offsetof(ParticleSaveSource,DwordFloatsC)==0x798);
static_assert(offsetof(ParticleSaveSource,Chunk_2c)==0x848);
static_assert(offsetof(ParticleSaveSource,Chunk_2d)==0x858);
static_assert(offsetof(ParticleSaveSource,Chunk_12)==0x85c);
static_assert(offsetof(ParticleSaveSource,Chunk_13)==0x860);
static_assert(offsetof(ParticleSaveSource,Chunk_17)==0x864);
static_assert(offsetof(ParticleSaveSource,Chunk_23)==0x868);
static_assert(offsetof(ParticleSaveSource,Chunk_48)==0x869);
static_assert(offsetof(ParticleSaveSource,Chunk_05)==0x86c);
static_assert(offsetof(ParticleSaveSource,Chunk_0f)==0x878);
static_assert(offsetof(ParticleSaveSource,Chunk_2b)==0x87c);
static_assert(offsetof(ParticleSaveSource,Chunk_2e)==0x87d);
static_assert(offsetof(ParticleSaveSource,Chunk_3b)==0x87e);
static_assert(offsetof(ParticleSaveSource,Chunk_3d)==0x87f);
static_assert(offsetof(ParticleSaveSource,Chunk_3e)==0x880);
static_assert(offsetof(ParticleSaveSource,Chunk_3f)==0x884);
static_assert(offsetof(ParticleSaveSource,Chunk_40)==0x888);
static_assert(offsetof(ParticleSaveSource,Chunk_47)==0x88c);
static_assert(offsetof(ParticleSaveSource,Chunk_41)==0x890);
static_assert(offsetof(ParticleSaveSource,Chunk_42)==0x894);
static_assert(offsetof(ParticleSaveSource,Chunk_2f)==0x898);
static_assert(offsetof(ParticleSaveSource,Chunk_30)==0x89c);
static_assert(offsetof(ParticleSaveSource,Chunk_07)==0x8a0);
static_assert(offsetof(ParticleSaveSource,Chunk_24)==0x8a4);
static_assert(offsetof(ParticleSaveSource,Chunk_33)==0x8a8);
static_assert(offsetof(ParticleSaveSource,Chunk_32)==0x8ac);
static_assert(offsetof(ParticleSaveSource,Chunk_34)==0x8b0);
static_assert(offsetof(ParticleSaveSource,Chunk_3c)==0x8b4);
static_assert(offsetof(ParticleSaveSource,Chunk_25)==0x8b8);
static_assert(offsetof(ParticleSaveSource,Chunk_26)==0x8bc);
static_assert(offsetof(ParticleSaveSource,Chunk_2a)==0x8c0);
static_assert(offsetof(ParticleSaveSource,Chunk_27)==0x8c4);
static_assert(offsetof(ParticleSaveSource,ResourceName)==0x8d0);
static_assert(offsetof(ParticleSaveSource,ExtraName)==0xcd8);
static_assert(offsetof(ParticleSaveSource,Chunk_10)==0x10d8);
static_assert(offsetof(ParticleSaveSource,Chunk_43)==0x10dc);
static_assert(offsetof(ParticleSaveSource,Chunk_28)==0x10e0);
static_assert(offsetof(ParticleSaveSource,Chunk_0a)==0x10e8);
static_assert(offsetof(ParticleSaveSource,Chunk_35)==0x10f4);
static_assert(offsetof(ParticleSaveSource,Chunk_0c)==0x10f8);
static_assert(offsetof(ParticleSaveSource,Chunk_09)==0x10fc);
static_assert(offsetof(ParticleSaveSource,Chunk_0b)==0x1100);
static_assert(offsetof(ParticleSaveSource,Chunk_31)==0x1104);
static_assert(offsetof(ParticleSaveSource,Chunk_44)==0x1105);
static_assert(offsetof(ParticleSaveSource,Chunk_08)==0x1106);
static_assert(offsetof(ParticleSaveSource,RelatedA)==0x1108);
static_assert(offsetof(ParticleSaveSource,RelatedB)==0x1110);
static_assert(offsetof(ParticleSaveSource,Chunk_46)==0x1358);
// Original name unknown; members identified by their serialized chunk IDs.
struct ParticleSaveOwner {
    std::uint8_t Padding_0[0x118];
    ParticleSaveSource* Source;
    std::uint8_t Padding_120[0x138];
    std::uint32_t RelatedIdA;
    std::uint32_t RelatedIdB;
};
static_assert(offsetof(ParticleSaveOwner,Source)==0x118);
static_assert(offsetof(ParticleSaveOwner,RelatedIdA)==0x258);
static_assert(offsetof(ParticleSaveOwner,RelatedIdB)==0x25c);
}
bool Save_Particle_Source_PZ(void* self, ChunkWriterClass* writer) {
    auto* owner=static_cast<ParticleSaveOwner*>(self);
    owner->Source->SaveActive=1;
    writer->Begin_Chunk(2);
    writer->Begin_Micro_Chunk(4);
    writer->Write(&owner->Source->Chunk_04,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(5);
    writer->Write(&owner->Source->Chunk_05,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(7);
    writer->Write(&owner->Source->Chunk_07,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x43);
    writer->Write(&owner->Source->Chunk_43,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(8);
    writer->Write(&owner->Source->Chunk_08,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(9);
    writer->Write(&owner->Source->Chunk_09,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(10);
    writer->Write(&owner->Source->Chunk_0a,0xc,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0xc);
    writer->Write(&owner->Source->Chunk_0c,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0xf);
    writer->Write(&owner->Source->Chunk_0f,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x12);
    writer->Write(&owner->Source->Chunk_12,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x13);
    writer->Write(&owner->Source->Chunk_13,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x10);
    writer->Write(&owner->Source->Chunk_10,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x14);
    writer->Write(&owner->Source->Chunk_14,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x15);
    writer->Write(&owner->Source->SaveActive,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x17);
    writer->Write(&owner->Source->Chunk_17,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0xb);
    writer->Write(&owner->Source->Chunk_0b,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x23);
    writer->Write(&owner->Source->Chunk_23,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x24);
    writer->Write(&owner->Source->Chunk_24,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x25);
    writer->Write(&owner->Source->Chunk_25,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x26);
    writer->Write(&owner->Source->Chunk_26,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x27);
    writer->Write(&owner->Source->Chunk_27,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x28);
    writer->Write(&owner->Source->Chunk_28,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x2a);
    writer->Write(&owner->Source->Chunk_2a,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x2b);
    writer->Write(&owner->Source->Chunk_2b,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x2c);
    writer->Write(&owner->Source->Chunk_2c,0x10,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x2d);
    writer->Write(&owner->Source->Chunk_2d,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x2e);
    writer->Write(&owner->Source->Chunk_2e,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x2f);
    writer->Write(&owner->Source->Chunk_2f,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x30);
    writer->Write(&owner->Source->Chunk_30,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x31);
    writer->Write(&owner->Source->Chunk_31,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x32);
    writer->Write(&owner->Source->Chunk_32,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x33);
    writer->Write(&owner->Source->Chunk_33,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x34);
    writer->Write(&owner->Source->Chunk_34,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x35);
    writer->Write(&owner->Source->Chunk_35,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x3b);
    writer->Write(&owner->Source->Chunk_3b,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x3c);
    writer->Write(&owner->Source->Chunk_3c,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x3d);
    writer->Write(&owner->Source->Chunk_3d,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x3e);
    writer->Write(&owner->Source->Chunk_3e,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x3f);
    writer->Write(&owner->Source->Chunk_3f,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x40);
    writer->Write(&owner->Source->Chunk_40,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x41);
    writer->Write(&owner->Source->Chunk_41,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x42);
    writer->Write(&owner->Source->Chunk_42,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x44);
    writer->Write(&owner->Source->Chunk_44,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x46);
    writer->Write(&owner->Source->Chunk_46,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x47);
    writer->Write(&owner->Source->Chunk_47,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x48);
    writer->Write(&owner->Source->Chunk_48,1,nullptr);
    writer->End_Micro_Chunk();
    writer->End_Chunk();
    writer->Begin_Chunk(3); writer->Write_String(owner->Source->ResourceName,nullptr); writer->End_Chunk();
    writer->Begin_Chunk(0x16); writer->Write_String(owner->Source->Name,nullptr); writer->End_Chunk();
    writer->Begin_Chunk(0x29);
    Save_Payload_1100(owner->Source->PayloadA,writer);
    Save_Payload_1100(owner->Source->PayloadC,writer);
    Save_Payload_1100(owner->Source->PayloadB,writer);
    writer->End_Chunk();
    writer->Begin_Chunk(1);
    reimpl::original<bool(*)(void*,void*)>(0x14016fe70)(owner->Source->ByteFloatsA,writer);
    reimpl::original<bool(*)(void*,void*)>(0x14016fe70)(owner->Source->ByteFloatsB,writer);
    reimpl::original<bool(*)(void*,void*)>(0x14016fe70)(owner->Source->ByteFloatsC,writer);
    reimpl::original<bool(*)(void*,void*)>(0x14016fe70)(owner->Source->ByteFloatsD,writer);
    reimpl::original<bool(*)(void*,void*)>(0x14016ffd0)(owner->Source->DwordFloatsA,writer);
    reimpl::original<bool(*)(void*,void*)>(0x14016ffd0)(owner->Source->DwordFloatsB,writer);
    reimpl::original<bool(*)(void*,void*)>(0x14016ffd0)(owner->Source->DwordFloatsC,writer);
    writer->End_Chunk(); writer->Begin_Chunk(0x36);
    auto* related=owner->Source->RelatedA;
    owner->RelatedIdA=related ? related->Chunk_14 : 0xffffffff;
    related=owner->Source->RelatedB;
    owner->RelatedIdB=related ? related->Chunk_14 : 0xffffffff;
    writer->Begin_Micro_Chunk(0x37); writer->Write(&owner->RelatedIdA,4,nullptr); writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x39); writer->Write(&owner->RelatedIdB,4,nullptr); writer->End_Micro_Chunk();
    writer->End_Chunk(); writer->Begin_Chunk(0x45); writer->Write_String(owner->Source->ExtraName,nullptr); writer->End_Chunk();
    owner->Source->SaveActive=1; return false;
}
REIMPL_REPLACE(0x14015ed60,leaf::Save_Particle_Source_PZ);

namespace {
// Position selection state; clamping records have a 0x68-byte stride.
struct PositionedObject { std::uint8_t Padding[0x78]; float Position[3]; };
static_assert(offsetof(PositionedObject,Position)==0x78);
struct ClampRecord { std::uint8_t Padding0[0x24]; std::int32_t Mode; std::uint8_t Padding28[0x40]; };
static_assert(offsetof(ClampRecord,Mode)==0x24);
static_assert(sizeof(ClampRecord)==0x68);
struct PositionSelection { game_stl::Vector<PositionedObject*> Objects; std::uint8_t Padding18[0xe8-0x18]; game_stl::Vector<ClampRecord> Clamps; };
static_assert(offsetof(PositionSelection,Objects)==0);
static_assert(offsetof(PositionSelection,Clamps)==0xe8);
ClampRecord* Last_Clamp(PositionSelection* selection) {
    const auto count=selection->Clamps.Last-selection->Clamps.First;
    return count ? selection->Clamps.First+count-1 : static_cast<ClampRecord*>(foundation::Movement_Command_Fallback());
}
}
void* Nearest_Eligible_To_Centroid_PZ(void* self, float* output) {
    auto* selection=static_cast<PositionSelection*>(self);
    const auto wideCount=selection->Objects.Last-selection->Objects.First;
    const auto count=static_cast<std::uint32_t>(wideCount);
    if (!count) return nullptr;
    if (count==1) {
        auto* object=wideCount ? selection->Objects.First[0] : nullptr;
        for (int j=0;j<3;++j) output[j]=object->Position[j];
        return selection->Objects.Last-selection->Objects.First ? selection->Objects.First[0] : nullptr;
    }
    float sum[3]={0,0,0};
    for (std::uint32_t i=0;i<count;++i) {
        auto* object=i<static_cast<std::uint64_t>(wideCount) ? selection->Objects.First[i] : nullptr;
        for (int j=0;j<3;++j) sum[j]=sum[j]+object->Position[j];
    }
    const float inverse=1.0f/static_cast<float>(count);
    output[2]=sum[2]*inverse; output[1]=sum[1]*inverse; output[0]=sum[0]*inverse;
    float best=-1.0f; void* chosen=nullptr;
    // The stack reserves 0x70 bytes for this result before the saved registers.
    float clamped[28];
    for (std::uint64_t i=0;i<count;++i) {
        auto* object=i<static_cast<std::uint64_t>(selection->Objects.Last-selection->Objects.First) ? selection->Objects.First[i] : nullptr;
        const float x=object->Position[0], y=object->Position[1], z=object->Position[2];
        const float dx=x-output[0],dy=y-output[1],dz=z-output[2];
        const float distance=(dx*dx+dy*dy)+dz*dz;
        if (best<0.0f || distance<best) {
            auto* record=Last_Clamp(selection);
            const auto* point=Clamp_Position_To_Mode_PT(record,clamped,object);
            if (point[0]!=x || point[1]!=y || point[2]!=z || record->Mode==4) { chosen=object; best=distance; }
        }
    }
    if (chosen) return chosen;
    return selection->Objects.Last-selection->Objects.First ? selection->Objects.First[0] : nullptr;
}
REIMPL_REPLACE(0x14041a9b0,leaf::Nearest_Eligible_To_Centroid_PZ);
bool Compare_Projected_Selections_PZ(void* first, void* second) {
    if (!first || !second) return false;
    float temporary[4]; // 0x10-byte stack result, then saved XMM6.
    auto project=[](const float* point) {
        return engine::modes::Formation_Order::Current->Project(point);
    };
    const float a=project(Clamp_Position_To_Mode_PT(foundation::Last_Movement_Command_At_E8(static_cast<std::uint8_t*>(first)),temporary,nullptr));
    const float b=project(Clamp_Position_To_Mode_PT(foundation::Last_Movement_Command_At_E8(static_cast<std::uint8_t*>(second)),temporary,nullptr));
    return a>b;
}
REIMPL_REPLACE(0x14043b110,leaf::Compare_Projected_Selections_PZ);
}

namespace leaf {
namespace {
struct CameraTrack {
    std::uint8_t Padding0[0xa8]; std::uint32_t Rotation[3]; std::uint32_t Position[3];
    std::uint8_t Paddingc0[0x14c-0xc0]; std::uint32_t Time[2]; std::uint32_t ResetTime;
    std::uint8_t Padding158[8]; void* Target;
    std::uint8_t Padding168[0x1bc-0x168]; std::uint8_t Flag1bc; std::uint8_t Flag1bd;
    std::uint8_t Padding1be[0x270-0x1be]; std::uint32_t Counter;
    std::uint8_t Padding274[0x315-0x274]; std::uint8_t Flag315;
};
static_assert(offsetof(CameraTrack,Rotation)==0xa8);
static_assert(offsetof(CameraTrack,Position)==0xb4);
static_assert(offsetof(CameraTrack,Time)==0x14c);
static_assert(offsetof(CameraTrack,ResetTime)==0x154);
static_assert(offsetof(CameraTrack,Target)==0x160);
static_assert(offsetof(CameraTrack,Flag1bc)==0x1bc);
static_assert(offsetof(CameraTrack,Flag1bd)==0x1bd);
static_assert(offsetof(CameraTrack,Counter)==0x270);
static_assert(offsetof(CameraTrack,Flag315)==0x315);
// Two full 0x60-byte stack slots: the insert helpers read 0x54-byte keys.
struct CameraKeySlot { Record84 Key; std::uint8_t Padding54[0xc]; };
static_assert(sizeof(CameraKeySlot)==0x60);
struct MovementPoint { std::uint8_t Padding0[0xc]; float Position[3]; std::int32_t Kind; std::uint8_t Padding1c[4]; ModeObject* Object; };
static_assert(offsetof(MovementPoint,Position)==0xc);
static_assert(offsetof(MovementPoint,Kind)==0x18);
static_assert(offsetof(MovementPoint,Object)==0x20);
struct CollisionPolicy { std::uint8_t Padding0[0x160]; game_stl::Vector<void*> Objects; std::uint8_t Padding178[0x1c]; std::uint8_t Enabled; };
static_assert(offsetof(CollisionPolicy,Objects)==0x160);
static_assert(offsetof(CollisionPolicy,Enabled)==0x194);
struct CollisionQuery { std::uint8_t Padding[0x40]; game_stl::Vector<std::uint32_t>* Ids; };
static_assert(offsetof(CollisionQuery,Ids)==0x40);
struct CollisionOutput { float Cost; std::uint32_t IsObject; std::uint32_t Id; std::uint8_t Blocked; };
static_assert(offsetof(CollisionOutput,Cost)==0);
static_assert(offsetof(CollisionOutput,IsObject)==4);
static_assert(offsetof(CollisionOutput,Id)==8);
static_assert(offsetof(CollisionOutput,Blocked)==0xc);
}
bool Start_Camera_Target_Track_PZ(void* self, void* target, const std::uint32_t* position, const std::uint32_t* rotation) {
    if (!target) return false;
    auto* track=static_cast<CameraTrack*>(self);
    Reset_Camera_Track_PU(self);
    track->Flag1bc=0;
    for (int i=0;i<3;++i) track->Position[i]=position[i];
    track->Rotation[0]=rotation[0]; track->Rotation[1]=rotation[1]; track->Target=target; track->Rotation[2]=rotation[2];
    CameraKeySlot positionKey,rotationKey;
    auto initialize=[](CameraKeySlot& slot,const std::uint32_t* triple) {
        for (int i=0;i<3;++i) slot.Key.Values[i]=triple[i];
        for (int i=3;i<20;++i) slot.Key.Values[i]=0;
        slot.Key.Values[10]=1; slot.Key.Values[11]=0xffffffff; slot.Key.Values[12]=0xffffffff;
        slot.Key.Values[14]=0x3f000000; slot.Key.Values[19]=300;
        for (auto& flag:slot.Key.Flags) flag=0;
    };
    initialize(positionKey,position); initialize(rotationKey,rotation);
    Insert_Position_Key(self,&positionKey.Key); Insert_Rotation_Key(self,&rotationKey.Key);
    Set_Registry_Value_And_Scaled(track->Time,100000.0f/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));
    track->ResetTime=0; track->Counter=0; track->Flag1bd=0; track->Flag315=0;
    return true;
}
REIMPL_REPLACE(0x1404a5d20,leaf::Start_Camera_Target_Track_PZ);
bool Evaluate_Movement_Collision_PZ(void* self, const void* from, const void* to, void* query, std::int32_t check, std::uintptr_t, void* output) {
    auto* policy=static_cast<CollisionPolicy*>(self);
    auto* a=static_cast<const MovementPoint*>(from); auto* b=static_cast<const MovementPoint*>(to);
    auto* result=static_cast<CollisionOutput*>(output);
    const float cost=*engine::config::Game_Constants_Field<float,0x14b4>();
    float direction[3]={b->Position[0]-a->Position[0],b->Position[1]-a->Position[1],b->Position[2]-a->Position[2]};
    Normalize_Vector3_Fast_BP(direction);
    result->IsObject=static_cast<std::uint32_t>(b->Kind)-2<2;
    ModeObject* target=nullptr;
    if (b->Object) { result->Id=b->Object->Id; target=b->Object; }
    auto* source=a->Object;
    if (source==target && source && ((a->Kind==3 && b->Kind==2)||(a->Kind==2 && b->Kind==3))) {
        const auto kind=Classify_Movement_Collision_PU(source,nullptr);
        if (kind<0x21 && ((0x100000114ULL>>kind)&1)) { result->Cost=1.0f; return true; }
    }
    const auto ak=a->Kind,bk=b->Kind;
    if ((static_cast<std::uint32_t>(ak)-7<2 && bk==5)||(static_cast<std::uint32_t>(bk)-7<2 && ak==5)) { result->Cost=1.0f; return true; }
    if (policy->Enabled && policy->Objects.Last-policy->Objects.First!=0 && ((ak==5 && bk==6)||(ak==6 && bk==5))) { result->Cost=cost; return true; }
    if (!check) { result->Cost=1.0f; return true; }
    auto* ids=static_cast<CollisionQuery*>(query)->Ids;
    bool clear=true;
    if (ids->Last-ids->First==0) return true;
    std::uint32_t i=0;
    do {
        auto* manager=*engine::modes::Manager_Field<ObjectManager*,0x38>();
        auto* object=collision::Find_Object_By_Id(manager->Entries,ids->First[i]);
        if (object && object!=(engine::pathfinding::Land_Search::Current ? engine::pathfinding::Query().Object : nullptr) && object!=target && object!=source) clear=false;
        ++i;
    } while (i<static_cast<std::uint64_t>(ids->Last-ids->First));
    if (clear) return true;
    result->Blocked=1; result->Cost=cost; return true;
}
REIMPL_REPLACE(0x14067a3d0,leaf::Evaluate_Movement_Collision_PZ);
}

namespace leaf {
namespace {
struct LocomotorState { std::uint8_t Padding0[0x48]; std::int32_t Kind; std::uint8_t Padding4c[0xec-0x4c]; float Radius; std::uint8_t Paddingf0[0x2a4-0xf0]; std::uint8_t ParentOffset; };
static_assert(offsetof(LocomotorState,Kind)==0x48);
static_assert(offsetof(LocomotorState,Radius)==0xec);
static_assert(offsetof(LocomotorState,ParentOffset)==0x2a4);
struct MovementObject {
    std::uint8_t Padding0[0x78]; float Position[3]; float Rotation[3];
    std::uint8_t Padding90[0x18]; LocomotorState* State;
    std::uint8_t Paddingb0[0x298-0xb0]; void* Type;
    std::uint8_t Padding2a0[0x10]; MovementObject* Parent;
};
static_assert(offsetof(MovementObject,Position)==0x78);
static_assert(offsetof(MovementObject,Rotation)==0x84);
static_assert(offsetof(MovementObject,State)==0xa8);
static_assert(offsetof(MovementObject,Type)==0x298);
static_assert(offsetof(MovementObject,Parent)==0x2b0);
struct MovementOwner { std::uint8_t Padding[0x28]; MovementObject* Object; };
static_assert(offsetof(MovementOwner,Object)==0x28);
}
std::uint32_t Classify_Parent_Offset_Move_PZ(void* self) {
    auto* owner=static_cast<MovementOwner*>(self); auto* object=owner->Object;
    void* type=object->Type; if (!type) return 0;
    auto* state=object->State; if (!state) return 0;
    auto* parent=object->Parent; if (!parent) return 0;
    if (Find_Attached_Target_BQ(parent,nullptr) || !parent->State || !parent->State->ParentOffset) return 0;
    float original[4]={owner->Object->Position[0],owner->Object->Position[1],owner->Object->Position[2]};
    float target[4]={original[0],original[1],original[2]};
    if (!Locomotor_Parent_Offset_Position_OR(self,target)) return 0;
    original[2]=0; target[2]=0;
    float direction[4]; Direction_To_Euler_BV(direction,original,target);
    float rotation[4]={owner->Object->Rotation[0],owner->Object->Rotation[1],owner->Object->Rotation[2]};
    const float dx=target[0]-original[0],dy=target[1]-original[1];
    const float distance=foundation::Square_Root(dx*dx+dy*dy);
    constexpr float threshold=4.0f;
    // COMISS/JBE sends unordered values down the threshold path.
    if (!(threshold>distance)) {
        if (distance>threshold) {
            float difference[16];
            const float angle=::Wrap_Degrees_180(Subtract_Euler_Once_CE(direction,difference,rotation)[2]);
            const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(angle)));
            const float limit=reimpl::original<float(*)(void*)>(0x14062c3d0)(self)*0.5f;
            if (absolute>limit) return 0x29;
        }
        return 0x2a;
    }
    if (state->Kind==0x2a) {
        float radians=(0x1.921fb6p+1f) * (2.0f);
        radians=radians / 360.0f;
        radians=radians*rotation[2];
        std::uint32_t bits; std::memcpy(&bits,&radians,4);
        float sine=radians;
        if ((bits&0x7f800000)>0x1d000000) sine=foundation::Sine(radians);
        const float cosine=(bits&0x7f800000)<=0x1d000000 ? 1.0f : foundation::Cosine(radians);
        const float x=(cosine*state->Radius+original[0])-target[0];
        const float y=(original[1]+sine*state->Radius)-target[1];
        const float projected=foundation::Square_Root(y*y+x*x);
        if (!(projected>distance)) {
            const float factor=Movement_Scaled_Factor_PT(type,owner->Object);
            if (!(factor>state->Radius)) return 0x2a;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x14062bbf0,leaf::Classify_Parent_Offset_Move_PZ);
}

namespace leaf {
namespace {
// Original record name unknown; fields named for the saved payload offsets.
struct SceneRecord {
    game_stl::String Name;
    game_stl::String ResourceName;
    game_stl::String TextureName;
    std::uint32_t Saved_60;
    std::uint32_t Saved_64;
    std::uint32_t Saved_68;
    std::uint32_t Saved_6c;
    std::uint32_t Saved_70;
    std::uint32_t Saved_74;
    float Saved_78;
    float Saved_7c;
    float Saved_80;
    std::uint32_t Saved_84;
    std::uint32_t Saved_88;
    std::uint32_t Saved_8c;
    std::uint32_t Saved_90;
    std::uint32_t Saved_94;
    std::uint32_t Saved_98;
    std::uint32_t Saved_9c;
    std::uint32_t Saved_a0;
    std::uint32_t Saved_a4;
    float Saved_a8;
    float Saved_ac;
    float Saved_b0;
    float Saved_b4;
    float Saved_b8;
    float Saved_bc;
    std::uint8_t Padding_c0[0x24];
    float Saved_e4;
    float Saved_e8;
    std::uint32_t Saved_ec;
    std::uint32_t Saved_f0;
    std::uint32_t Saved_f4;
    std::uint8_t Saved_f8;
    std::uint8_t Padding_f9[0x7];
    std::uint32_t Saved_100;
    std::uint32_t Saved_104;
    std::uint32_t Saved_108;
    std::uint32_t Saved_10c;
    std::uint32_t Saved_110;
    std::uint32_t Saved_114;
    std::uint32_t Saved_118;
    std::uint8_t Padding_11c[0x4];
    float Saved_120;
    float Saved_124;
    float Saved_128;
    float Saved_12c;
    float Saved_130;
    float Saved_134;
    float Saved_138;
    float Saved_13c;
    float Saved_140;
    float Saved_144;
    game_stl::String ExtraName;
    float Saved_168;
    float Saved_16c;
    float Saved_170;
    float Saved_174;
    game_stl::String FinalName;
};
static_assert(offsetof(SceneRecord,Name)==0x0);
static_assert(offsetof(SceneRecord,ResourceName)==0x20);
static_assert(offsetof(SceneRecord,TextureName)==0x40);
static_assert(offsetof(SceneRecord,Saved_60)==0x60);
static_assert(offsetof(SceneRecord,Saved_64)==0x64);
static_assert(offsetof(SceneRecord,Saved_68)==0x68);
static_assert(offsetof(SceneRecord,Saved_6c)==0x6c);
static_assert(offsetof(SceneRecord,Saved_70)==0x70);
static_assert(offsetof(SceneRecord,Saved_74)==0x74);
static_assert(offsetof(SceneRecord,Saved_78)==0x78);
static_assert(offsetof(SceneRecord,Saved_7c)==0x7c);
static_assert(offsetof(SceneRecord,Saved_80)==0x80);
static_assert(offsetof(SceneRecord,Saved_84)==0x84);
static_assert(offsetof(SceneRecord,Saved_88)==0x88);
static_assert(offsetof(SceneRecord,Saved_8c)==0x8c);
static_assert(offsetof(SceneRecord,Saved_90)==0x90);
static_assert(offsetof(SceneRecord,Saved_94)==0x94);
static_assert(offsetof(SceneRecord,Saved_98)==0x98);
static_assert(offsetof(SceneRecord,Saved_9c)==0x9c);
static_assert(offsetof(SceneRecord,Saved_a0)==0xa0);
static_assert(offsetof(SceneRecord,Saved_a4)==0xa4);
static_assert(offsetof(SceneRecord,Saved_a8)==0xa8);
static_assert(offsetof(SceneRecord,Saved_ac)==0xac);
static_assert(offsetof(SceneRecord,Saved_b0)==0xb0);
static_assert(offsetof(SceneRecord,Saved_b4)==0xb4);
static_assert(offsetof(SceneRecord,Saved_b8)==0xb8);
static_assert(offsetof(SceneRecord,Saved_bc)==0xbc);
static_assert(offsetof(SceneRecord,Saved_e4)==0xe4);
static_assert(offsetof(SceneRecord,Saved_e8)==0xe8);
static_assert(offsetof(SceneRecord,Saved_ec)==0xec);
static_assert(offsetof(SceneRecord,Saved_f0)==0xf0);
static_assert(offsetof(SceneRecord,Saved_f4)==0xf4);
static_assert(offsetof(SceneRecord,Saved_f8)==0xf8);
static_assert(offsetof(SceneRecord,Saved_100)==0x100);
static_assert(offsetof(SceneRecord,Saved_104)==0x104);
static_assert(offsetof(SceneRecord,Saved_108)==0x108);
static_assert(offsetof(SceneRecord,Saved_10c)==0x10c);
static_assert(offsetof(SceneRecord,Saved_110)==0x110);
static_assert(offsetof(SceneRecord,Saved_114)==0x114);
static_assert(offsetof(SceneRecord,Saved_118)==0x118);
static_assert(offsetof(SceneRecord,Saved_120)==0x120);
static_assert(offsetof(SceneRecord,Saved_124)==0x124);
static_assert(offsetof(SceneRecord,Saved_128)==0x128);
static_assert(offsetof(SceneRecord,Saved_12c)==0x12c);
static_assert(offsetof(SceneRecord,Saved_130)==0x130);
static_assert(offsetof(SceneRecord,Saved_134)==0x134);
static_assert(offsetof(SceneRecord,Saved_138)==0x138);
static_assert(offsetof(SceneRecord,Saved_13c)==0x13c);
static_assert(offsetof(SceneRecord,Saved_140)==0x140);
static_assert(offsetof(SceneRecord,Saved_144)==0x144);
static_assert(offsetof(SceneRecord,ExtraName)==0x148);
static_assert(offsetof(SceneRecord,Saved_168)==0x168);
static_assert(offsetof(SceneRecord,Saved_16c)==0x16c);
static_assert(offsetof(SceneRecord,Saved_170)==0x170);
static_assert(offsetof(SceneRecord,Saved_174)==0x174);
static_assert(offsetof(SceneRecord,FinalName)==0x178);
static_assert(sizeof(SceneRecord)==0x198);
struct SceneRecordOwner {
    std::uint8_t Padding_0[0x90];
    SceneRecord* Records;
    std::int32_t Count;
    std::uint8_t Padding_9c[0x4];
    std::int32_t Fallback;
};
static_assert(offsetof(SceneRecordOwner,Records)==0x90);
static_assert(offsetof(SceneRecordOwner,Count)==0x98);
static_assert(offsetof(SceneRecordOwner,Fallback)==0xa0);
}
std::uint8_t Save_Scene_Records_PZ(void* self, ChunkWriterClass* writer) {
    auto* owner=static_cast<SceneRecordOwner*>(self);
    SceneRecord* record; const char* text;
    std::int32_t iVar1,iVar141,iVar145;
    std::uint32_t local_58,local_54,local_50[4],local_res20[4];
    float local_res18[4]; std::uint8_t local_res8[8]; bool ok=true;
  iVar1 = owner->Count;
  iVar145 = 0;
  if (0 < iVar1) {
    do {
ok &= writer->Begin_Chunk(6);
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      record=owner->Records+iVar141;
      local_58 = record->Saved_84;
      local_54 = record->Saved_88;
      local_50[0] = record->Saved_8c;
ok &= writer->Begin_Micro_Chunk(0);
ok &= writer->Write(&local_58,4,nullptr);
ok &= writer->Write(&local_54,4,nullptr);
ok &= writer->Write(local_50,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      record=owner->Records+iVar141;
      local_58 = record->Saved_90;
      local_54 = record->Saved_94;
      local_50[0] = record->Saved_98;
ok &= writer->Begin_Micro_Chunk(1);
ok &= writer->Write(&local_58,4,nullptr);
ok &= writer->Write(&local_54,4,nullptr);
ok &= writer->Write(local_50,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      record=owner->Records+iVar141;
      local_58 = record->Saved_9c;
      local_54 = record->Saved_a0;
      local_50[0] = record->Saved_a4;
ok &= writer->Begin_Micro_Chunk(2);
ok &= writer->Write(&local_58,4,nullptr);
ok &= writer->Write(&local_54,4,nullptr);
ok &= writer->Write(local_50,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      record=owner->Records+iVar141;
      local_58 = record->Saved_60;
      local_54 = record->Saved_64;
      local_50[0] = record->Saved_68;
ok &= writer->Begin_Micro_Chunk(3);
ok &= writer->Write(&local_58,4,nullptr);
ok &= writer->Write(&local_54,4,nullptr);
ok &= writer->Write(local_50,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      record=owner->Records+iVar141;
      local_58 = record->Saved_6c;
      local_54 = record->Saved_70;
      local_50[0] = record->Saved_74;
ok &= writer->Begin_Micro_Chunk(4);
ok &= writer->Write(&local_58,4,nullptr);
ok &= writer->Write(&local_54,4,nullptr);
ok &= writer->Write(local_50,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar141].Saved_78;
ok &= writer->Begin_Micro_Chunk(5);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar141].Saved_7c;
ok &= writer->Begin_Micro_Chunk(6);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar141].Saved_80;
ok &= writer->Begin_Micro_Chunk(7);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar141].Saved_a8;
ok &= writer->Begin_Micro_Chunk(8);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar141].Saved_ac;
ok &= writer->Begin_Micro_Chunk(9);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar141].Saved_b0;
ok &= writer->Begin_Micro_Chunk(10);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar141].Saved_b4;
ok &= writer->Begin_Micro_Chunk(0xb);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar141].Saved_b8;
ok &= writer->Begin_Micro_Chunk(0xc);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar141].Saved_bc;
ok &= writer->Begin_Micro_Chunk(0xd);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar141 = iVar145;
      if (iVar145 < 0) {
        iVar141 = owner->Fallback;
      }
      if (iVar141 < owner->Count) {
        local_res20[0] =
             owner->Records[iVar141].Saved_100;
      }
      else {
        local_res20[0] = 0;
      }
      iVar141 = 0;
      if (-1 < iVar145) {
        iVar141 = iVar145;
      }
ok &= writer->Begin_Micro_Chunk(0x13);
ok &= writer->Write(local_res20,4,nullptr);
ok &= writer->End_Micro_Chunk();
ok &= writer->Begin_Micro_Chunk(0x14);
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      text=owner->Records[iVar145].Name.c_str();
ok &= writer->Write_String(text,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res8[0] =
           owner->Records[iVar145].Saved_f8;
ok &= writer->Begin_Micro_Chunk(0x10);
ok &= writer->Write(local_res8,1,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_e4;
ok &= writer->Begin_Micro_Chunk(0x11);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_e8;
ok &= writer->Begin_Micro_Chunk(0x12);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      record=owner->Records+iVar145;
      local_58 = record->Saved_ec;
      local_54 = record->Saved_f0;
      local_50[0] = record->Saved_f4;
ok &= writer->Begin_Micro_Chunk(0xf);
ok &= writer->Write(&local_58,4,nullptr);
ok &= writer->Write(&local_54,4,nullptr);
ok &= writer->Write(local_50,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      record=owner->Records+iVar145;
      local_58 = record->Saved_104;
      local_54 = record->Saved_108;
      local_50[0] = record->Saved_10c;
ok &= writer->Begin_Micro_Chunk(0x15);
ok &= writer->Write(&local_58,4,nullptr);
ok &= writer->Write(&local_54,4,nullptr);
ok &= writer->Write(local_50,4,nullptr);
ok &= writer->End_Micro_Chunk();
ok &= writer->Begin_Micro_Chunk(0x29);
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      text=owner->Records[iVar145].ExtraName.c_str();
ok &= writer->Write_String(text,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      record=owner->Records+iVar145;
      local_58 = record->Saved_110;
      local_54 = record->Saved_114;
      local_50[0] = record->Saved_118;
ok &= writer->Begin_Micro_Chunk(0x17);
ok &= writer->Write(&local_58,4,nullptr);
ok &= writer->Write(&local_54,4,nullptr);
ok &= writer->Write(local_50,4,nullptr);
ok &= writer->End_Micro_Chunk();
ok &= writer->Begin_Micro_Chunk(0x19);
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      text=owner->Records[iVar145].ResourceName.c_str();
ok &= writer->Write_String(text,nullptr);
ok &= writer->End_Micro_Chunk();
ok &= writer->Begin_Micro_Chunk(0x1a);
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      text=owner->Records[iVar145].TextureName.c_str();
ok &= writer->Write_String(text,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_120
      ;
ok &= writer->Begin_Micro_Chunk(0x1b);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_12c;
ok &= writer->Begin_Micro_Chunk(0x1c);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] =
           owner->Records[iVar145].Saved_124 * 57.295776f
      ;
ok &= writer->Begin_Micro_Chunk(0x1d);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] =
           owner->Records[iVar145].Saved_130 * 57.295776f
      ;
ok &= writer->Begin_Micro_Chunk(0x1e);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] =
           owner->Records[iVar145].Saved_128 * 57.295776f
      ;
ok &= writer->Begin_Micro_Chunk(0x1f);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] =
           owner->Records[iVar145].Saved_134 * 57.295776f
      ;
ok &= writer->Begin_Micro_Chunk(0x20);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_138
      ;
ok &= writer->Begin_Micro_Chunk(0x21);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_13c
      ;
ok &= writer->Begin_Micro_Chunk(0x24);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_140
      ;
ok &= writer->Begin_Micro_Chunk(0x23);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_144
      ;
ok &= writer->Begin_Micro_Chunk(0x28);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_168
      ;
ok &= writer->Begin_Micro_Chunk(0x2b);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_16c
      ;
ok &= writer->Begin_Micro_Chunk(0x2c);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_170
      ;
ok &= writer->Begin_Micro_Chunk(0x2d);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      local_res18[0] = owner->Records[iVar145].Saved_174
      ;
ok &= writer->Begin_Micro_Chunk(0x2e);
ok &= writer->Write(local_res18,4,nullptr);
ok &= writer->End_Micro_Chunk();
ok &= writer->Begin_Micro_Chunk(0x2f);
      iVar145 = iVar141;
      if (iVar141 < 0) {
        iVar145 = owner->Fallback;
      }
      text=owner->Records[iVar145].FinalName.c_str();
ok &= writer->Write_String(text,nullptr);
ok &= writer->End_Micro_Chunk();
ok &= writer->End_Chunk();
      iVar145 = iVar141 + 1;
    } while (iVar145 < iVar1);
  }
ok &= writer->Begin_Chunk(5);
ok &= writer->End_Chunk();
  return ok;
}
REIMPL_REPLACE(0x140275830,leaf::Save_Scene_Records_PZ);
}

namespace leaf {
namespace {
// Sort records used by 14016ca50 / 14016cef0; original name unknown.
struct KeyedRecord { std::uint16_t First,Second; std::uint32_t Payload[5]; float Key; };
static_assert(offsetof(KeyedRecord,First)==0);
static_assert(offsetof(KeyedRecord,Second)==2);
static_assert(offsetof(KeyedRecord,Payload)==4);
static_assert(offsetof(KeyedRecord,Key)==0x18);
static_assert(sizeof(KeyedRecord)==0x1c);
struct PartitionBounds { KeyedRecord* First; KeyedRecord* Last; };
static_assert(offsetof(PartitionBounds,First)==0);
static_assert(offsetof(PartitionBounds,Last)==8);
void Exchange_Keyed_Record(KeyedRecord* a,KeyedRecord* b) {
    const auto saved=*a; *a=*b; *b=saved;
}
}
void* Partition_Keyed_Records_PZ(void* output, void* begin, void* end, std::uint8_t) {
    auto* first=static_cast<KeyedRecord*>(begin); auto* last=static_cast<KeyedRecord*>(end);
    auto* middle=first+((last-first)>>1);
    const auto length=last-first-1;
    auto order=[](KeyedRecord* a,KeyedRecord* b,KeyedRecord* c) { reimpl::original<void(*)(void*,void*,void*)>(0x14016ca50)(a,b,c); };
    if (length<0x29) order(first,middle,last-1);
    else {
        const auto step=(length+1)>>3;
        order(first,first+step,first+step*2);
        order(middle-step,middle,middle+step);
        order(last-step*2-1,last-step-1,last-1);
        order(first+step,middle,last-step-1);
    }
    auto* pivotFirst=middle; auto* pivotLast=middle+1;
    while (first<pivotFirst && !(pivotFirst->Key<(pivotFirst-1)->Key) && !((pivotFirst-1)->Key<pivotFirst->Key)) --pivotFirst;
    while (pivotLast<last && !(pivotFirst->Key<pivotLast->Key) && !(pivotLast->Key<pivotFirst->Key)) ++pivotLast;
    auto* right=pivotLast; auto* left=pivotFirst;
    for (;;) {
        for (;right<last;++right) {
            if (pivotFirst->Key>right->Key) continue;
            if (right->Key>pivotFirst->Key) break;
            if (pivotLast!=right) Exchange_Keyed_Record(pivotLast,right);
            ++pivotLast;
        }
        for (;first<left;--left) {
            if ((left-1)->Key>pivotFirst->Key) continue;
            if (pivotFirst->Key>(left-1)->Key) break;
            --pivotFirst;
            if (pivotFirst!=left-1) Exchange_Keyed_Record(pivotFirst,left-1);
        }
        if (left==first) {
            if (right==last) {
                auto* bounds=static_cast<PartitionBounds*>(output); bounds->First=pivotFirst; bounds->Last=pivotLast; return output;
            }
            if (pivotLast!=right) Exchange_Keyed_Record(pivotFirst,pivotLast);
            ++pivotLast; Exchange_Keyed_Record(pivotFirst,right); ++pivotFirst; ++right;
        } else if (right==last) {
            --left; --pivotFirst;
            if (left!=pivotFirst) Exchange_Keyed_Record(left,pivotFirst);
            --pivotLast; Exchange_Keyed_Record(pivotFirst,pivotLast);
        } else { --left; Exchange_Keyed_Record(right,left); ++right; }
    }
}
REIMPL_REPLACE(0x14016cef0,leaf::Partition_Keyed_Records_PZ);
}

namespace leaf {
namespace {
struct SavedGroup { void* Unused; ObjectLink Sentinel; std::uint8_t Padding28[8]; std::uint32_t Id; };
static_assert(offsetof(SavedGroup,Sentinel)==8);
static_assert(offsetof(SavedGroup,Id)==0x30);
struct SavedCollections {
    std::uint8_t Padding0[0x10]; game_stl::Vector<void*> Lists;
    game_stl::Vector<game_stl::Vector<std::uint32_t>> IdLists;
    game_stl::Vector<game_stl::Vector<void*>> NestedLists;
    game_stl::Vector<game_stl::Vector<std::uint32_t>> ExtraIdLists;
    game_stl::Vector<game_stl::Vector<std::uint32_t>> FinalIdLists;
    game_stl::Vector<SavedGroup*> Groups;
    std::uint64_t SavedA,SavedB; std::uint32_t SavedC,SavedD; std::uint64_t SavedE; std::uint32_t SavedF;
    std::uint8_t Paddingc4[4]; std::uint64_t SavedG;
};
static_assert(offsetof(SavedCollections,Lists)==0x10);
static_assert(offsetof(SavedCollections,IdLists)==0x28);
static_assert(offsetof(SavedCollections,NestedLists)==0x40);
static_assert(offsetof(SavedCollections,ExtraIdLists)==0x58);
static_assert(offsetof(SavedCollections,FinalIdLists)==0x70);
static_assert(offsetof(SavedCollections,Groups)==0x88);
static_assert(offsetof(SavedCollections,SavedA)==0xa0);
static_assert(offsetof(SavedCollections,SavedB)==0xa8);
static_assert(offsetof(SavedCollections,SavedC)==0xb0);
static_assert(offsetof(SavedCollections,SavedD)==0xb4);
static_assert(offsetof(SavedCollections,SavedE)==0xb8);
static_assert(offsetof(SavedCollections,SavedF)==0xc0);
static_assert(offsetof(SavedCollections,SavedG)==0xc8);
// Accumulate all calls, including noncanonical byte success values, without
// short circuiting or the bool/integer bitwise-conversion warning.
struct SaveStatus {
    std::uint8_t Value=1;
    template<class T> void Add(T result) { Value &= static_cast<std::uint8_t>(result); }
    void Micro(ChunkWriterClass* writer,std::uint8_t id,const void* source,int size) {
        Add(writer->Begin_Micro_Chunk(id)); Add(writer->Write(source,size,nullptr)); Add(writer->End_Micro_Chunk());
    }
};
}
std::uint8_t Save_Nested_Collections_PZ(void* self,ChunkWriterClass* writer) {
    auto* owner=static_cast<SavedCollections*>(self); SaveStatus ok;
    ok.Add(writer->Begin_Chunk(0));
    std::uint64_t identity=reinterpret_cast<std::uintptr_t>(self);
    ok.Micro(writer,1,&identity,8); foundation::note_saved_identity(identity);
    ok.Micro(writer,3,&owner->SavedA,8); ok.Micro(writer,4,&owner->SavedB,8);
    ok.Micro(writer,5,&owner->SavedC,4); ok.Micro(writer,6,&owner->SavedD,4);
    ok.Micro(writer,7,&owner->SavedE,8); ok.Micro(writer,8,&owner->SavedF,4); ok.Micro(writer,9,&owner->SavedG,8);
    identity=reinterpret_cast<std::uintptr_t>(self);
    ok.Micro(writer,2,&identity,8); foundation::note_saved_identity(identity);
    ok.Add(writer->End_Chunk()); ok.Add(writer->Begin_Chunk(10));
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->Lists.Last-owner->Lists.First);++i) {
        ok.Add(writer->Begin_Chunk(12));
        ok.Add(reimpl::original<std::uint8_t(*)(ChunkWriterClass*,void*,std::uint64_t,std::uint32_t)>(0x1406526e0)(writer,owner->Lists.First[i],0,0));
        ok.Add(writer->End_Chunk());
    }
    ok.Add(writer->End_Chunk());
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->NestedLists.Last-owner->NestedLists.First);++i) {
        ok.Add(writer->Begin_Chunk(11));
        for (std::uint32_t j=0;j<static_cast<std::uint64_t>(owner->NestedLists.First[i].Last-owner->NestedLists.First[i].First);++j) {
            ok.Add(writer->Begin_Chunk(12));
            ok.Add(reimpl::original<std::uint8_t(*)(ChunkWriterClass*,void*,std::uint64_t,std::uint32_t)>(0x1406526e0)(writer,owner->NestedLists.First[i].First[j],0,0));
            ok.Add(writer->End_Chunk());
        }
        ok.Add(writer->End_Chunk());
    }
    auto saveIds=[&](game_stl::Vector<game_stl::Vector<std::uint32_t>>& vectors,std::uint32_t chunk) {
        for (std::uint32_t i=0;i<static_cast<std::uint64_t>(vectors.Last-vectors.First);++i) {
            ok.Add(writer->Begin_Chunk(chunk)); auto* ids=vectors.First+i;
            const auto count=static_cast<std::uint32_t>(ids->Last-ids->First);
            ok.Add(writer->Begin_Chunk(15));
            for (std::uint64_t j=0;j<count;++j) ok.Micro(writer,3,ids->First+j,4);
            ok.Add(writer->End_Chunk()); ok.Add(writer->End_Chunk());
        }
    };
    saveIds(owner->IdLists,13); saveIds(owner->ExtraIdLists,14); saveIds(owner->FinalIdLists,16);
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->Groups.Last-owner->Groups.First);++i) {
        ok.Add(writer->Begin_Chunk(17)); ok.Add(writer->Begin_Chunk(18));
        auto* group=owner->Groups.First[i];
        if (group) {
            auto* node=group->Sentinel.Next;
            // The same qword stack slot formerly held the owner identity.
            identity=(identity&0xffffffff00000000ULL)|group->Id; ok.Micro(writer,6,&identity,4);
            for (;node!=&group->Sentinel;node=node->Next) {
                const std::uintptr_t object=node->Member ? reinterpret_cast<std::uintptr_t>(node->Member)-0x18 : 0;
                reimpl::original<void(*)()>(0x1401fed10)();
                ok.Micro(writer,5,&object,8);
            }
        }
        ok.Add(writer->End_Chunk()); ok.Add(writer->End_Chunk());
    }
    return ok.Value;
}
REIMPL_REPLACE(0x140658f20,leaf::Save_Nested_Collections_PZ);
}

namespace leaf {
namespace {
struct NamedSavedRecord { std::uint32_t Id; std::uint8_t Padding[4]; game_stl::String Name; game_stl::String Value; };
static_assert(offsetof(NamedSavedRecord,Id)==0);
static_assert(offsetof(NamedSavedRecord,Name)==8);
static_assert(offsetof(NamedSavedRecord,Value)==0x28);
struct TextPair { game_stl::String Text; std::uint32_t First,Second; };
static_assert(offsetof(TextPair,Text)==0);
static_assert(offsetof(TextPair,First)==0x20);
static_assert(offsetof(TextPair,Second)==0x24);
static_assert(sizeof(TextPair)==0x28);
struct SavedConfiguration {
    std::uint8_t Padding_0[0x10];
    DynamicVectorClass<NamedSavedRecord*> NamesA;
    DynamicVectorClass<NamedSavedRecord*> NamesB;
    std::uint8_t Saved_40;
    std::uint8_t Saved_41;
    std::uint8_t Saved_42;
    std::uint8_t Padding_43[0x1];
    std::uint32_t Saved_44[3];
    std::uint32_t Saved_50[3];
    std::uint32_t Saved_5c[3];
    std::uint32_t Saved_68;
    std::uint32_t Saved_6c;
    std::uint8_t Saved_70;
    std::uint8_t Saved_71;
    std::uint8_t Saved_72;
    std::uint8_t Padding_73[0x1];
    std::uint32_t Saved_74;
    std::uint8_t Padding_78[0x18];
    DynamicVectorClass<std::uint32_t> IdsA;
    DynamicVectorClass<std::uint32_t> IdsB;
    DynamicVectorClass<game_stl::String*> Strings;
    std::uint64_t Saved_d8;
    game_stl::String Text16;
    game_stl::String Text17;
    std::uint8_t Saved_120;
    std::uint8_t Padding_121[0x7];
    game_stl::String Text19;
    std::uint32_t Saved_148;
    std::uint8_t Padding_14c[0x4];
    game_stl::String Text1a;
    std::uint8_t Saved_170;
    std::uint8_t Padding_171[0x7];
    TextPair Pairs[2];
    std::uint32_t Saved_1c8;
    std::uint32_t Saved_1cc;
    std::uint8_t Saved_1d0;
    std::uint8_t Padding_1d1[0x3];
    std::uint32_t Saved_1d4;
    std::uint32_t Saved_1d8;
    std::uint32_t Saved_1dc;
    std::uint8_t Saved_1e0;
    std::uint8_t Padding_1e1[0x13];
    std::uint8_t Saved_1f4;
    std::uint8_t Saved_1f5;
    std::uint8_t Padding_1f6[0x2];
    game_stl::String Text1b;
    std::uint8_t Padding_218[0x10];
    std::uint64_t Saved_228;
    std::uint64_t Saved_230;
    std::uint64_t Saved_238;
    std::uint64_t Saved_240;
    std::uint64_t Saved_248;
    std::uint64_t Saved_250;
    std::uint64_t Saved_258;
    std::uint8_t Padding_260[0x8];
    DynamicVectorClass<game_stl::String> Names;
    DynamicVectorClass<void*> Pointers_280;
    std::uint8_t Saved_298;
    std::uint8_t Saved_299;
    std::uint8_t Saved_29a;
    std::uint8_t Saved_29b;
    std::uint8_t Saved_29c;
    std::uint8_t Saved_29d;
    std::uint8_t Saved_29e;
    std::uint8_t Padding_29f[0x1];
    DynamicVectorClass<void*> Pointers_2a0;
    DynamicVectorClass<void*> Pointers_2b8;
    DynamicVectorClass<void*> Pointers_2d0;
    DynamicVectorClass<void*> Pointers_2e8;
    DynamicVectorClass<void*> Pointers_300;
};
static_assert(offsetof(SavedConfiguration,NamesA)==0x10);
static_assert(offsetof(SavedConfiguration,NamesB)==0x28);
static_assert(offsetof(SavedConfiguration,Saved_40)==0x40);
static_assert(offsetof(SavedConfiguration,Saved_41)==0x41);
static_assert(offsetof(SavedConfiguration,Saved_42)==0x42);
static_assert(offsetof(SavedConfiguration,Saved_44)==0x44);
static_assert(offsetof(SavedConfiguration,Saved_50)==0x50);
static_assert(offsetof(SavedConfiguration,Saved_5c)==0x5c);
static_assert(offsetof(SavedConfiguration,Saved_68)==0x68);
static_assert(offsetof(SavedConfiguration,Saved_6c)==0x6c);
static_assert(offsetof(SavedConfiguration,Saved_70)==0x70);
static_assert(offsetof(SavedConfiguration,Saved_71)==0x71);
static_assert(offsetof(SavedConfiguration,Saved_72)==0x72);
static_assert(offsetof(SavedConfiguration,Saved_74)==0x74);
static_assert(offsetof(SavedConfiguration,IdsA)==0x90);
static_assert(offsetof(SavedConfiguration,IdsB)==0xa8);
static_assert(offsetof(SavedConfiguration,Strings)==0xc0);
static_assert(offsetof(SavedConfiguration,Saved_d8)==0xd8);
static_assert(offsetof(SavedConfiguration,Text16)==0xe0);
static_assert(offsetof(SavedConfiguration,Text17)==0x100);
static_assert(offsetof(SavedConfiguration,Saved_120)==0x120);
static_assert(offsetof(SavedConfiguration,Text19)==0x128);
static_assert(offsetof(SavedConfiguration,Saved_148)==0x148);
static_assert(offsetof(SavedConfiguration,Text1a)==0x150);
static_assert(offsetof(SavedConfiguration,Saved_170)==0x170);
static_assert(offsetof(SavedConfiguration,Pairs)==0x178);
static_assert(offsetof(SavedConfiguration,Saved_1c8)==0x1c8);
static_assert(offsetof(SavedConfiguration,Saved_1cc)==0x1cc);
static_assert(offsetof(SavedConfiguration,Saved_1d0)==0x1d0);
static_assert(offsetof(SavedConfiguration,Saved_1d4)==0x1d4);
static_assert(offsetof(SavedConfiguration,Saved_1d8)==0x1d8);
static_assert(offsetof(SavedConfiguration,Saved_1dc)==0x1dc);
static_assert(offsetof(SavedConfiguration,Saved_1e0)==0x1e0);
static_assert(offsetof(SavedConfiguration,Saved_1f4)==0x1f4);
static_assert(offsetof(SavedConfiguration,Saved_1f5)==0x1f5);
static_assert(offsetof(SavedConfiguration,Text1b)==0x1f8);
static_assert(offsetof(SavedConfiguration,Saved_228)==0x228);
static_assert(offsetof(SavedConfiguration,Saved_230)==0x230);
static_assert(offsetof(SavedConfiguration,Saved_238)==0x238);
static_assert(offsetof(SavedConfiguration,Saved_240)==0x240);
static_assert(offsetof(SavedConfiguration,Saved_248)==0x248);
static_assert(offsetof(SavedConfiguration,Saved_250)==0x250);
static_assert(offsetof(SavedConfiguration,Saved_258)==0x258);
static_assert(offsetof(SavedConfiguration,Names)==0x268);
static_assert(offsetof(SavedConfiguration,Pointers_280)==0x280);
static_assert(offsetof(SavedConfiguration,Saved_298)==0x298);
static_assert(offsetof(SavedConfiguration,Saved_299)==0x299);
static_assert(offsetof(SavedConfiguration,Saved_29a)==0x29a);
static_assert(offsetof(SavedConfiguration,Saved_29b)==0x29b);
static_assert(offsetof(SavedConfiguration,Saved_29c)==0x29c);
static_assert(offsetof(SavedConfiguration,Saved_29d)==0x29d);
static_assert(offsetof(SavedConfiguration,Saved_29e)==0x29e);
static_assert(offsetof(SavedConfiguration,Pointers_2a0)==0x2a0);
static_assert(offsetof(SavedConfiguration,Pointers_2b8)==0x2b8);
static_assert(offsetof(SavedConfiguration,Pointers_2d0)==0x2d0);
static_assert(offsetof(SavedConfiguration,Pointers_2e8)==0x2e8);
static_assert(offsetof(SavedConfiguration,Pointers_300)==0x300);
}
std::uint8_t Save_Configuration_PZ(void* self,ChunkWriterClass* writer) {
    auto* owner=static_cast<SavedConfiguration*>(self); SaveStatus ok;
    ok.Add(writer->Begin_Chunk(0x1c));
    ok.Micro(writer,0,&owner->Saved_40,1);
    ok.Micro(writer,1,&owner->Saved_42,1);
    ok.Micro(writer,2,&owner->Saved_44,12);
    ok.Micro(writer,3,&owner->Saved_50,12);
    ok.Micro(writer,4,&owner->Saved_5c,12);
    ok.Micro(writer,5,&owner->Saved_68,4);
    ok.Micro(writer,6,&owner->Saved_6c,4);
    ok.Micro(writer,7,&owner->Saved_70,1);
    ok.Micro(writer,8,&owner->Saved_71,1);
    ok.Micro(writer,9,&owner->Saved_41,1);
    ok.Micro(writer,10,&owner->Saved_74,4);
    ok.Micro(writer,0xb,&owner->Saved_120,1);
    ok.Micro(writer,0xc,&owner->Saved_148,4);
    ok.Micro(writer,0xd,&owner->Saved_170,1);
    ok.Micro(writer,0xe,&owner->Saved_1c8,4);
    ok.Micro(writer,0xf,&owner->Saved_1cc,4);
    ok.Micro(writer,0x10,&owner->Saved_1d0,1);
    ok.Micro(writer,0x11,&owner->Saved_1d4,4);
    ok.Micro(writer,0x12,&owner->Saved_1d8,4);
    ok.Micro(writer,0x13,&owner->Saved_1dc,4);
    ok.Micro(writer,0x18,&owner->Saved_d8,8);
    ok.Add(writer->Begin_Micro_Chunk(0x16)); ok.Add(writer->Write_String(owner->Text16.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0x17)); ok.Add(writer->Write_String(owner->Text17.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0x19)); ok.Add(writer->Write_String(owner->Text19.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0x1a)); ok.Add(writer->Write_String(owner->Text1a.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0x1b)); ok.Add(writer->Write_String(owner->Text1b.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
    ok.Micro(writer,0x27,&owner->Saved_1e0,1);
    ok.Micro(writer,0x28,&owner->Saved_1f5,1);
    ok.Micro(writer,0x29,&owner->Saved_228,8);
    ok.Micro(writer,0x2a,&owner->Saved_230,8);
    ok.Micro(writer,0x2b,&owner->Saved_238,8);
    ok.Micro(writer,0x2c,&owner->Saved_298,1);
    ok.Micro(writer,0x2d,&owner->Saved_72,1);
    ok.Micro(writer,0x2e,&owner->Saved_1f4,1);
    ok.Micro(writer,0x30,&owner->Saved_299,1);
    ok.Micro(writer,0x31,&owner->Saved_240,8);
    ok.Micro(writer,0x32,&owner->Saved_248,8);
    ok.Micro(writer,0x33,&owner->Saved_250,8);
    ok.Micro(writer,0x34,&owner->Saved_258,8);
    ok.Micro(writer,0x35,&owner->Saved_250,8);
    ok.Micro(writer,0x36,&owner->Saved_29a,1);
    ok.Micro(writer,0x3b,&owner->Saved_29b,1);
    ok.Micro(writer,0x3c,&owner->Saved_29c,1);
    ok.Micro(writer,0x3f,&owner->Saved_29d,1);
    ok.Micro(writer,0x40,&owner->Saved_29e,1);
    auto named=[&](DynamicVectorClass<NamedSavedRecord*>& list,std::uint8_t idChunk) {
        for (std::int32_t i=0;i<list.ActiveCount;++i) {
            ok.Micro(writer,idChunk,&list.Vector[i]->Id,4);
            ok.Add(writer->Begin_Micro_Chunk(idChunk+1)); ok.Add(writer->Write_String(list.Vector[i]->Name.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
            ok.Add(writer->Begin_Micro_Chunk(idChunk+2)); ok.Add(writer->Write_String(list.Vector[i]->Value.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
        }
    };
    named(owner->NamesA,0x1d); named(owner->NamesB,0x20);
    for (std::int32_t i=0;i<owner->Strings.ActiveCount;++i) {
        ok.Add(writer->Begin_Micro_Chunk(0x23)); ok.Add(writer->Write_String(owner->Strings.Vector[i]->c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
    }
    for (auto& pair:owner->Pairs) {
        ok.Add(writer->Begin_Micro_Chunk(0x25)); ok.Add(writer->Write_String(pair.Text.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
        ok.Micro(writer,0x24,&pair.First,4); ok.Micro(writer,0x26,&pair.Second,4);
    }
    ok.Add(writer->End_Chunk()); ok.Add(writer->Begin_Chunk(2));
    { const auto count=owner->Pointers_2a0.ActiveCount; ok.Add(writer->Begin_Chunk(0x37));
       for (std::int32_t i=0;i<count;++i) ok.Micro(writer,4,owner->Pointers_2a0.Vector+i,8);
       ok.Add(writer->End_Chunk()); }
    { const auto count=owner->Pointers_2b8.ActiveCount; ok.Add(writer->Begin_Chunk(0x38));
       for (std::int32_t i=0;i<count;++i) ok.Micro(writer,4,owner->Pointers_2b8.Vector+i,8);
       ok.Add(writer->End_Chunk()); }
    { const auto count=owner->Pointers_2d0.ActiveCount; ok.Add(writer->Begin_Chunk(0x39));
       for (std::int32_t i=0;i<count;++i) ok.Micro(writer,4,owner->Pointers_2d0.Vector+i,8);
       ok.Add(writer->End_Chunk()); }
    { const auto count=owner->Pointers_2e8.ActiveCount; ok.Add(writer->Begin_Chunk(0x3a));
       for (std::int32_t i=0;i<count;++i) ok.Micro(writer,4,owner->Pointers_2e8.Vector+i,8);
       ok.Add(writer->End_Chunk()); }
    { const auto count=owner->Pointers_300.ActiveCount; ok.Add(writer->Begin_Chunk(0x3d));
       for (std::int32_t i=0;i<count;++i) ok.Micro(writer,4,owner->Pointers_300.Vector+i,8);
       ok.Add(writer->End_Chunk()); }
    { const auto count=owner->Pointers_280.ActiveCount; ok.Add(writer->Begin_Chunk(0x3e));
       for (std::int32_t i=0;i<count;++i) ok.Micro(writer,4,owner->Pointers_280.Vector+i,8);
       ok.Add(writer->End_Chunk()); }
    ok.Add(writer->End_Chunk()); ok.Add(writer->Begin_Chunk(0x2f));
    const auto count=owner->Names.ActiveCount; ok.Micro(writer,0,&count,4);
    for (std::int32_t i=0;i<count;++i) {
        ok.Add(writer->Begin_Micro_Chunk(static_cast<std::uint8_t>(i+1))); ok.Add(writer->Write_String(owner->Names.Vector[i].c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
    }
    ok.Add(writer->End_Chunk());
    { const auto n=owner->IdsA.ActiveCount; ok.Add(writer->Begin_Chunk(0x14)); for (std::int32_t i=0;i<n;++i) ok.Micro(writer,4,owner->IdsA.Vector+i,4); ok.Add(writer->End_Chunk()); }
    { const auto n=owner->IdsB.ActiveCount; ok.Add(writer->Begin_Chunk(0x15)); for (std::int32_t i=0;i<n;++i) ok.Micro(writer,4,owner->IdsB.Vector+i,4); ok.Add(writer->End_Chunk()); }
    return ok.Value;
}
REIMPL_REPLACE(0x140448ed0,leaf::Save_Configuration_PZ);
}

namespace leaf {
namespace {
struct IdentifiedObject { std::uint8_t Padding[0x11c]; std::uint32_t Id; };
static_assert(offsetof(IdentifiedObject,Id)==0x11c);
struct NamedType40 { std::uint8_t Padding[0x40]; game_stl::String Name; };
static_assert(offsetof(NamedType40,Name)==0x40);
struct NamedType28 { std::uint8_t Padding[0x28]; game_stl::String Name; };
static_assert(offsetof(NamedType28,Name)==0x28);
struct SavedRecord80 {
    NamedType28* Type; std::uint8_t Padding8[8]; game_stl::Vector<std::uint32_t> Ids;
    std::uint32_t Value; std::uint8_t Padding2c[0x14]; std::uint64_t Pointer;
    std::uint32_t Flags,Extra;
};
static_assert(offsetof(SavedRecord80,Type)==0);
static_assert(offsetof(SavedRecord80,Ids)==0x10);
static_assert(offsetof(SavedRecord80,Value)==0x28);
static_assert(offsetof(SavedRecord80,Pointer)==0x40);
static_assert(offsetof(SavedRecord80,Flags)==0x48);
static_assert(offsetof(SavedRecord80,Extra)==0x4c);
static_assert(sizeof(SavedRecord80)==0x50);
struct SavedObjectState {
    std::uint8_t Padding_0[0x20];
    std::uint64_t Saved_20;
    std::uint64_t Saved_28;
    std::uint32_t Saved_30;
    std::uint32_t Saved_34;
    std::uint32_t Saved_38;
    std::uint32_t Saved_3c;
    std::uint32_t Saved_40;
    std::uint32_t Saved_44;
    std::uint32_t Saved_48;
    std::uint8_t Saved_4c;
    std::uint8_t Saved_4d;
    std::uint8_t Saved_4e;
    std::uint8_t Padding_4f[0x1];
    NamedType40* Type;
    game_stl::Vector<IdentifiedObject*> ObjectsA;
    game_stl::Vector<std::uint32_t> IdsA;
    game_stl::Vector<IdentifiedObject*> ExtraTypes;
    game_stl::Vector<std::int32_t> ExtraCategories;
    game_stl::Vector<std::uint32_t> IdsB;
    game_stl::Vector<IdentifiedObject*> ObjectsB;
    game_stl::Vector<SavedRecord80> Records;
    std::uint8_t Saved_100;
    std::uint8_t Padding_101[0x3];
    std::uint32_t Saved_104;
    game_stl::Vector<void*> PointersA;
    game_stl::Vector<std::uint32_t> IdsC;
    game_stl::Vector<IdentifiedObject*> ObjectsC;
    game_stl::Vector<void*> PointersB;
    game_stl::Vector<std::uint32_t> IdsD;
    game_stl::Vector<void*> PointersC;
    std::uint32_t Saved_198;
    std::int32_t Environment;
    std::uint8_t Saved_1a0;
    std::uint8_t Saved_1a1;
    std::uint8_t Padding_1a2[0x2];
    std::uint32_t Saved_1a4;
    std::uint32_t Saved_1a8;
};
static_assert(offsetof(SavedObjectState,Saved_20)==0x20);
static_assert(offsetof(SavedObjectState,Saved_28)==0x28);
static_assert(offsetof(SavedObjectState,Saved_30)==0x30);
static_assert(offsetof(SavedObjectState,Saved_34)==0x34);
static_assert(offsetof(SavedObjectState,Saved_38)==0x38);
static_assert(offsetof(SavedObjectState,Saved_3c)==0x3c);
static_assert(offsetof(SavedObjectState,Saved_40)==0x40);
static_assert(offsetof(SavedObjectState,Saved_44)==0x44);
static_assert(offsetof(SavedObjectState,Saved_48)==0x48);
static_assert(offsetof(SavedObjectState,Saved_4c)==0x4c);
static_assert(offsetof(SavedObjectState,Saved_4d)==0x4d);
static_assert(offsetof(SavedObjectState,Saved_4e)==0x4e);
static_assert(offsetof(SavedObjectState,Type)==0x50);
static_assert(offsetof(SavedObjectState,ObjectsA)==0x58);
static_assert(offsetof(SavedObjectState,IdsA)==0x70);
static_assert(offsetof(SavedObjectState,ExtraTypes)==0x88);
static_assert(offsetof(SavedObjectState,ExtraCategories)==0xa0);
static_assert(offsetof(SavedObjectState,Environment)==0x19c);
static_assert(offsetof(SavedObjectState,IdsB)==0xb8);
static_assert(offsetof(SavedObjectState,ObjectsB)==0xd0);
static_assert(offsetof(SavedObjectState,Records)==0xe8);
static_assert(offsetof(SavedObjectState,Saved_100)==0x100);
static_assert(offsetof(SavedObjectState,Saved_104)==0x104);
static_assert(offsetof(SavedObjectState,PointersA)==0x108);
static_assert(offsetof(SavedObjectState,IdsC)==0x120);
static_assert(offsetof(SavedObjectState,ObjectsC)==0x138);
static_assert(offsetof(SavedObjectState,PointersB)==0x150);
static_assert(offsetof(SavedObjectState,IdsD)==0x168);
static_assert(offsetof(SavedObjectState,PointersC)==0x180);
static_assert(offsetof(SavedObjectState,Saved_198)==0x198);
static_assert(offsetof(SavedObjectState,Saved_1a0)==0x1a0);
static_assert(offsetof(SavedObjectState,Saved_1a1)==0x1a1);
static_assert(offsetof(SavedObjectState,Saved_1a4)==0x1a4);
static_assert(offsetof(SavedObjectState,Saved_1a8)==0x1a8);
}
std::uint8_t Save_Object_State_PZ(void* self,ChunkWriterClass* writer) {
    auto* owner=static_cast<SavedObjectState*>(self); SaveStatus ok;
    const std::uint32_t count=static_cast<std::uint32_t>(owner->Records.Last-owner->Records.First);
    ok.Add(writer->Begin_Chunk(0));
    std::uint64_t identity=reinterpret_cast<std::uintptr_t>(self);
    ok.Micro(writer,0xe,&identity,8); foundation::note_saved_identity(identity);
    ok.Micro(writer,1,&owner->Saved_20,8);
    ok.Micro(writer,2,&owner->Saved_28,8);
    ok.Micro(writer,3,&owner->Saved_30,4);
    ok.Micro(writer,4,&owner->Saved_34,4);
    ok.Micro(writer,5,&owner->Saved_38,4);
    ok.Micro(writer,0x1a,&owner->Saved_3c,4);
    ok.Micro(writer,6,&owner->Saved_40,4);
    ok.Micro(writer,7,&owner->Saved_44,4);
    ok.Micro(writer,8,&owner->Saved_48,4);
    ok.Micro(writer,9,&owner->Saved_4c,1);
    ok.Micro(writer,10,&owner->Saved_4e,1);
    ok.Add(writer->Begin_Micro_Chunk(0xc)); ok.Add(writer->Write_String(owner->Type->Name.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
    ok.Micro(writer,0x10,&owner->Saved_100,1);
    ok.Micro(writer,0x1b,&owner->Saved_104,4);
    ok.Micro(writer,0x11,&count,4);
    ok.Micro(writer,0x18,&owner->Saved_198,4);
    ok.Micro(writer,0x1f,&owner->Saved_4d,1);
    ok.Micro(writer,0x20,&owner->Saved_1a1,1);
    ok.Micro(writer,0x21,&owner->Saved_1a0,1);
    ok.Micro(writer,0x22,&owner->Saved_1a4,4);
    ok.Micro(writer,0x25,&owner->Saved_1a8,4);
    auto objects=[&](game_stl::Vector<IdentifiedObject*>& list,std::uint8_t chunk) {
        for (std::int32_t i=0;i<static_cast<std::int32_t>(list.Last-list.First);++i) {
            const auto* object=list.First[i]; const std::uint32_t id=object ? object->Id : 0;
            ok.Micro(writer,chunk,&id,4);
        }
    };
    objects(owner->ObjectsA,0xb); objects(owner->ObjectsB,0xd);
    for (std::int32_t i=0;i<static_cast<std::int32_t>(owner->Records.Last-owner->Records.First);++i) {
        ok.Add(writer->Begin_Micro_Chunk(0x12));
        ok.Add(writer->Write_String(owner->Records.First[i].Type->Name.c_str(),nullptr)); ok.Add(writer->End_Micro_Chunk());
        for (std::int32_t j=0;j<static_cast<std::int32_t>(owner->Records.First[i].Ids.Last-owner->Records.First[i].Ids.First);++j) ok.Micro(writer,0x13,owner->Records.First[i].Ids.First+j,4);
        ok.Micro(writer,0x14,&owner->Records.First[i].Value,4);
        ok.Micro(writer,0x1c,&owner->Records.First[i].Pointer,8);
        ok.Micro(writer,0x26,&owner->Records.First[i].Flags,4);
        ok.Micro(writer,0x27,&owner->Records.First[i].Extra,4);
    }
    objects(owner->ObjectsC,0x23); ok.Add(writer->End_Chunk());
    ok.Add(Save_Pointer_Range_CR(writer,&owner->PointersA,0x15,nullptr,0));
    ok.Add(Save_Pointer_Range_CR(writer,&owner->PointersC,0x17,nullptr,0));
    auto ids=[&](game_stl::Vector<std::uint32_t>& list,std::uint32_t chunk) {
        const auto count=static_cast<std::uint32_t>(list.Last-list.First);
        ok.Add(writer->Begin_Chunk(chunk));
        for (std::uint64_t i=0;i<count;++i) ok.Micro(writer,3,list.First+i,4);
        ok.Add(writer->End_Chunk());
    };
    ids(owner->IdsD,0x16); ids(owner->IdsA,0x19); ids(owner->IdsB,0x1e); ids(owner->IdsC,0x1d);
    ok.Add(Save_Pointer_Range_CR(writer,&owner->PointersB,0x24,nullptr,0));
    using namespace engine::ai::plan_save;
    const auto extras = owner->ExtraTypes.size();
    if (extras != owner->ExtraCategories.size() || extras > (0x7fffffffu-sizeof(Header))/sizeof(Contribution))
        return 0;
    if (extras || owner->Environment != -1) {
        const Header header{Version, owner->Environment, static_cast<std::uint32_t>(extras)};
        ok.Add(writer->Begin_Chunk(Chunk));
        ok.Add(writer->Write(&header, sizeof(header), nullptr));
        for (std::uint32_t i = 0; i < extras; ++i) {
            const auto* type = owner->ExtraTypes.First[i];
            const Contribution entry{type ? type->Id : 0, owner->ExtraCategories.First[i]};
            ok.Add(writer->Write(&entry, sizeof(entry), nullptr));
        }
        ok.Add(writer->End_Chunk());
    }
    return ok.Value;
}
REIMPL_REPLACE(0x1406c32f0,leaf::Save_Object_State_PZ);
}

namespace leaf {
namespace {
struct SelectionNode { SelectionNode* Next; SelectionNode* Previous; std::uint64_t Key; game_stl::Vector<void*> Objects; };
static_assert(offsetof(SelectionNode,Next)==0);
static_assert(offsetof(SelectionNode,Previous)==8);
static_assert(offsetof(SelectionNode,Key)==0x10);
static_assert(offsetof(SelectionNode,Objects)==0x18);
struct PositionTriple { std::uint32_t Coordinates[3]; };
static_assert(sizeof(PositionTriple)==0xc);
struct SelectionRecord12 { std::uint32_t First,Second; std::uint8_t Enabled; std::uint8_t Padding[3]; };
static_assert(offsetof(SelectionRecord12,First)==0);
static_assert(offsetof(SelectionRecord12,Second)==4);
static_assert(offsetof(SelectionRecord12,Enabled)==8);
static_assert(sizeof(SelectionRecord12)==0xc);
struct SavedSelection {
    game_stl::Vector<void*> Objects;
    std::uint8_t Padding_18[0x8];
    SelectionNode* Head;
    std::uint8_t Padding_28[0x30];
    LocomotorSubObject Path;
    game_stl::Vector<PositionTriple> Triples;
    game_stl::Vector<SelectionRecord12> Records;
    game_stl::Vector<std::uint32_t> Ids;
    game_stl::Vector<ClampRecord> Clamps;
    std::uint8_t Padding_100[0xc0];
    std::uint32_t Saved_1c0;
    std::uint32_t Saved_1c4;
    std::uint32_t Saved_1c8;
    std::uint32_t Saved_1cc;
    std::uint8_t Padding_1d0[0x30];
    std::uint32_t Saved_200;
    std::uint32_t Saved_204;
    std::uint32_t Saved_208;
    std::uint32_t Saved_20c;
    std::uint64_t Saved_210;
    std::uint32_t Saved_218;
    std::uint8_t Padding_21c[0x4];
    LocomotorElement* Element;
    std::uint32_t Saved_228;
    std::uint32_t Saved_22c;
    std::uint8_t Saved_230;
    std::uint8_t Padding_231[0x3];
    std::uint32_t Saved_234;
    std::uint32_t Saved_238;
    std::uint32_t Saved_23c;
    std::uint32_t Saved_240;
    std::uint8_t Padding_244[0x4];
    std::uint64_t Saved_248;
};
static_assert(offsetof(SavedSelection,Objects)==0x0);
static_assert(offsetof(SavedSelection,Head)==0x20);
static_assert(offsetof(SavedSelection,Path)==0x58);
static_assert(offsetof(SavedSelection,Triples)==0xa0);
static_assert(offsetof(SavedSelection,Records)==0xb8);
static_assert(offsetof(SavedSelection,Ids)==0xd0);
static_assert(offsetof(SavedSelection,Clamps)==0xe8);
static_assert(offsetof(SavedSelection,Saved_1c0)==0x1c0);
static_assert(offsetof(SavedSelection,Saved_1c4)==0x1c4);
static_assert(offsetof(SavedSelection,Saved_1c8)==0x1c8);
static_assert(offsetof(SavedSelection,Saved_1cc)==0x1cc);
static_assert(offsetof(SavedSelection,Saved_200)==0x200);
static_assert(offsetof(SavedSelection,Saved_204)==0x204);
static_assert(offsetof(SavedSelection,Saved_208)==0x208);
static_assert(offsetof(SavedSelection,Saved_20c)==0x20c);
static_assert(offsetof(SavedSelection,Saved_210)==0x210);
static_assert(offsetof(SavedSelection,Saved_218)==0x218);
static_assert(offsetof(SavedSelection,Element)==0x220);
static_assert(offsetof(SavedSelection,Saved_228)==0x228);
static_assert(offsetof(SavedSelection,Saved_22c)==0x22c);
static_assert(offsetof(SavedSelection,Saved_230)==0x230);
static_assert(offsetof(SavedSelection,Saved_234)==0x234);
static_assert(offsetof(SavedSelection,Saved_238)==0x238);
static_assert(offsetof(SavedSelection,Saved_23c)==0x23c);
static_assert(offsetof(SavedSelection,Saved_240)==0x240);
static_assert(offsetof(SavedSelection,Saved_248)==0x248);
}
std::uint8_t Save_Selection_PZ(void* self,ChunkWriterClass* writer) {
    auto* owner=static_cast<SavedSelection*>(self); SaveStatus ok;
    const auto clampCount=static_cast<std::uint32_t>(owner->Clamps.Last-owner->Clamps.First);
    ok.Add(writer->Begin_Chunk(0));
    ok.Add(writer->Begin_Micro_Chunk(0));
    ok.Add(writer->Write(&owner->Saved_1c4,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(1));
    ok.Add(writer->Write(&owner->Saved_1c0,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(3));
    ok.Add(writer->Write(&owner->Saved_210,8,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0xd));
    ok.Add(writer->Write(&owner->Saved_248,8,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(6));
    ok.Add(writer->Write(&clampCount,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(7));
    ok.Add(writer->Write(&owner->Saved_228,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(8));
    ok.Add(writer->Write(&owner->Saved_230,1,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(9));
    ok.Add(writer->Write(&owner->Saved_234,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(10));
    ok.Add(writer->Write(&owner->Saved_238,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0xb));
    ok.Add(writer->Write(&owner->Saved_23c,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0xc));
    ok.Add(writer->Write(&owner->Saved_240,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0xe));
    ok.Add(writer->Write(&owner->Saved_1c8,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0xf));
    ok.Add(writer->Write(&owner->Saved_1cc,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0x10));
    ok.Add(writer->Write(&owner->Saved_200,4,nullptr));
    ok.Add(writer->Write(&owner->Saved_204,4,nullptr));
    ok.Add(writer->Write(&owner->Saved_208,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0x11));
    ok.Add(writer->Write(&owner->Saved_20c,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0x12));
    ok.Add(writer->Write(&owner->Saved_218,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->Begin_Micro_Chunk(0x13));
    ok.Add(writer->Write(&owner->Saved_22c,4,nullptr));
    ok.Add(writer->End_Micro_Chunk());
    ok.Add(writer->End_Chunk()); ok.Add(writer->Begin_Chunk(2)); ok.Add(owner->Path.Save(writer)); ok.Add(writer->End_Chunk());
    { const auto count=static_cast<std::uint32_t>(owner->Objects.Last-owner->Objects.First);
      ok.Add(writer->Begin_Chunk(1)); for (std::uint64_t i=0;i<count;++i) ok.Micro(writer,3,owner->Objects.First+i,8); ok.Add(writer->End_Chunk()); }
    { const auto count=static_cast<std::uint32_t>(owner->Ids.Last-owner->Ids.First);
      ok.Add(writer->Begin_Chunk(3)); for (std::uint64_t i=0;i<count;++i) ok.Micro(writer,3,owner->Ids.First+i,4); ok.Add(writer->End_Chunk()); }
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->Records.Last-owner->Records.First);++i) {
        ok.Add(writer->Begin_Chunk(4)); auto* record=owner->Records.First+i;
        ok.Micro(writer,0,&record->First,4); ok.Micro(writer,1,&record->Enabled,1); ok.Micro(writer,2,&record->Second,4); ok.Add(writer->End_Chunk());
    }
    ok.Add(writer->Begin_Chunk(5));
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->Triples.Last-owner->Triples.First);++i) {
        ok.Add(writer->Begin_Micro_Chunk(2));
        for (int j=0;j<3;++j) ok.Add(writer->Write(&owner->Triples.First[i].Coordinates[j],4,nullptr));
        ok.Add(writer->End_Micro_Chunk());
    }
    ok.Add(writer->End_Chunk());
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->Clamps.Last-owner->Clamps.First);++i) {
        ok.Add(writer->Begin_Chunk(6)); ok.Add(Save_Fixed_Record_PI(owner->Clamps.First+i,writer)); ok.Add(writer->End_Chunk());
    }
    ok.Add(writer->Begin_Chunk(7));
    for (auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        const auto key=static_cast<std::uint32_t>(node->Key);
        ok.Add(writer->Begin_Chunk(8)); ok.Add(writer->Begin_Chunk(9)); ok.Micro(writer,4,&key,4); ok.Add(writer->End_Chunk());
        const auto count=static_cast<std::uint32_t>(node->Objects.Last-node->Objects.First);
        ok.Add(writer->Begin_Chunk(10));
        for (std::uint64_t i=0;i<count;++i) {
            if (node->Objects.First[i]) reimpl::original<void(*)()>(0x1401fed10)();
            ok.Micro(writer,3,node->Objects.First+i,8);
        }
        ok.Add(writer->End_Chunk()); ok.Add(writer->End_Chunk());
    }
    ok.Add(writer->End_Chunk());
    if (owner->Element) { ok.Add(writer->Begin_Chunk(11)); ok.Add(owner->Element->Save(writer)); ok.Add(writer->End_Chunk()); }
    return ok.Value;
}
REIMPL_REPLACE(0x140422200,leaf::Save_Selection_PZ);
}

namespace leaf {
namespace {
struct ObjectValue { IdentifiedObject* Object; std::uint32_t Value; std::uint8_t Paddingc[4]; };
static_assert(offsetof(ObjectValue,Object)==0);
static_assert(offsetof(ObjectValue,Value)==8);
static_assert(sizeof(ObjectValue)==0x10);
struct AlternateIdObject { std::uint8_t Padding[0xb8]; std::uint32_t Id; };
static_assert(offsetof(AlternateIdObject,Id)==0xb8);
struct Words20 { std::uint32_t Words[5]; };
static_assert(offsetof(Words20,Words)==0);
static_assert(sizeof(Words20)==0x14);
struct TimedTreeNode {
    TimedTreeNode* Left; TimedTreeNode* Parent; TimedTreeNode* Right;
    std::uint8_t Color,Nil; std::uint8_t Padding1a[6]; std::uint32_t Key;
    std::uint8_t Padding24[4]; void* First; void* Last; void* End;
};
static_assert(offsetof(TimedTreeNode,Left)==0);
static_assert(offsetof(TimedTreeNode,Parent)==8);
static_assert(offsetof(TimedTreeNode,Right)==0x10);
static_assert(offsetof(TimedTreeNode,Nil)==0x19);
static_assert(offsetof(TimedTreeNode,First)==0x28);
static_assert(offsetof(TimedTreeNode,Last)==0x30);
struct TimedTree { TimedTreeNode* Head; std::uint64_t Size; };
static_assert(offsetof(TimedTree,Head)==0);
static_assert(offsetof(TimedTree,Size)==8);
struct TimedMapListNode { TimedMapListNode* Next; TimedMapListNode* Previous; IdentifiedObject* Object; TimedTree Map; };
static_assert(offsetof(TimedMapListNode,Next)==0);
static_assert(offsetof(TimedMapListNode,Object)==0x10);
static_assert(offsetof(TimedMapListNode,Map)==0x18);
struct TimedListNode { TimedListNode* Next; TimedListNode* Previous; std::uint32_t Words[4]; std::uint8_t TimedType; };
static_assert(offsetof(TimedListNode,Next)==0);
static_assert(offsetof(TimedListNode,Words)==0x10);
static_assert(offsetof(TimedListNode,TimedType)==0x20);
struct TimedTypePayload { std::uint32_t Kind; std::uint8_t Padding4[4]; void* Type; float Interval[2]; std::uint32_t Value; };
static_assert(offsetof(TimedTypePayload,Kind)==0);
static_assert(offsetof(TimedTypePayload,Type)==8);
static_assert(offsetof(TimedTypePayload,Interval)==0x10);
static_assert(offsetof(TimedTypePayload,Value)==0x18);
struct TimedTypeNode { TimedTypeNode* Next; TimedTypeNode* Previous; std::uint8_t Flag; std::uint8_t Padding11[3]; std::uint32_t First,Second; std::uint8_t Padding1c[4]; TimedTypePayload Payload; };
static_assert(offsetof(TimedTypeNode,Next)==0);
static_assert(offsetof(TimedTypeNode,Flag)==0x10);
static_assert(offsetof(TimedTypeNode,First)==0x14);
static_assert(offsetof(TimedTypeNode,Second)==0x18);
static_assert(offsetof(TimedTypeNode,Payload)==0x20);
TimedTreeNode* Next_Timed_Node(TimedTreeNode* node) {
    if (!node->Right->Nil) { node=node->Right; while (!node->Left->Nil) node=node->Left; }
    else { auto* parent=node->Parent; while (!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    return node;
}
struct SavedManagerState {
    std::uint8_t Padding_0[0x28];
    game_stl::WString Name;
    std::uint32_t Saved_48;
    std::uint32_t Saved_4c;
    std::uint32_t Saved_50;
    std::uint32_t Saved_54;
    std::uint8_t Padding_58[0x8];
    std::uint8_t Saved_60;
    std::uint8_t Saved_61;
    std::uint8_t Saved_62;
    std::uint8_t Padding_63[0x5];
    game_stl::String* TypeName;
    std::uint32_t Saved_70;
    std::uint32_t Saved_74;
    std::uint32_t Saved_78;
    std::uint32_t Saved_7c;
    std::uint32_t Saved_80;
    std::uint32_t Saved_84;
    std::uint32_t Saved_88;
    std::uint8_t Padding_8c[0x4];
    DynamicVectorClass<std::uint32_t> Masks[10];
    std::uint8_t Saved_180;
    std::uint8_t Saved_181;
    std::uint8_t Padding_182[0x2];
    std::uint8_t Saved_184;
    std::uint8_t Padding_185[0x3];
    IdentifiedObject* Object;
    DynamicVectorClass<ObjectValue> ObjectValues;
    DynamicVectorClass<IdentifiedObject*> ObjectsA;
    DynamicVectorClass<IdentifiedObject*> ObjectsB;
    DynamicVectorClass<IdentifiedObject*> ObjectsC;
    std::uint8_t Padding_1f0[0x8];
    TimedMapListNode* MapsA;
    std::uint8_t Padding_200[0x38];
    TimedMapListNode* MapsB;
    std::uint8_t Padding_240[0x30];
    TimedListNode* TimedRecords;
    std::uint8_t Padding_278[0x18];
    DynamicVectorClass<IdentifiedObject*> ObjectsD;
    DynamicVectorClass<IdentifiedObject*> ObjectsE;
    DynamicVectorClass<IdentifiedObject*> ObjectsF;
    DynamicVectorClass<IdentifiedObject*> ObjectsG;
    std::uint32_t Time[2];
    std::uint8_t Saved_2f8;
    std::uint8_t Padding_2f9[0x7];
    DynamicVectorClass<IdentifiedObject*> ObjectsH;
    DynamicVectorClass<IdentifiedObject*> ObjectsI;
    DynamicVectorClass<std::uint32_t> Keys;
    DynamicVectorClass<IdentifiedObject*> KeyObjects;
    void* Manager;
    std::uint32_t Saved_368;
    std::uint8_t Padding_36c[0x4];
    std::uint32_t* GlobalIds;
    std::uint8_t NamedRecords[0x20];
    std::uint8_t Padding_398[0x4];
    std::uint8_t Saved_39c;
    std::uint8_t Padding_39d[0x3];
    void* Plan;
    std::uint8_t Padding_3a8[0x18];
    std::uint8_t Saved_3c0;
    std::uint8_t Padding_3c1[0x7];
    game_stl::Vector<Words20> Words;
    std::uint32_t Saved_3e0[3];
    std::uint32_t Saved_3ec[3];
    std::uint8_t Saved_3f8[3];
    std::uint8_t Padding_3fb[0x1];
    std::uint32_t Saved_3fc;
    std::uint8_t Saved_400;
    std::uint8_t Padding_401[0x3];
    std::uint32_t Saved_404;
    std::uint8_t Padding_408[0x8];
    TimedTypeNode* TimedTypes;
    std::uint64_t TimedTypeCount;
    std::uint8_t Padding_420[0x10];
    DynamicVectorClass<AlternateIdObject*> AlternateObjects;
    std::uint8_t Saved_448;
    std::uint8_t Saved_449;
    std::uint8_t Padding_44a[0x2];
    std::uint32_t Saved_44c;
    std::uint32_t Saved_450;
    std::uint32_t Saved_454;
    std::uint32_t Saved_458[8];
    std::uint8_t Padding_478[0x4];
    std::uint32_t Saved_47c;
    std::uint32_t Saved_480;
};
static_assert(offsetof(SavedManagerState,Name)==0x28);
static_assert(offsetof(SavedManagerState,Saved_48)==0x48);
static_assert(offsetof(SavedManagerState,Saved_4c)==0x4c);
static_assert(offsetof(SavedManagerState,Saved_50)==0x50);
static_assert(offsetof(SavedManagerState,Saved_54)==0x54);
static_assert(offsetof(SavedManagerState,Saved_60)==0x60);
static_assert(offsetof(SavedManagerState,Saved_61)==0x61);
static_assert(offsetof(SavedManagerState,Saved_62)==0x62);
static_assert(offsetof(SavedManagerState,TypeName)==0x68);
static_assert(offsetof(SavedManagerState,Saved_70)==0x70);
static_assert(offsetof(SavedManagerState,Saved_74)==0x74);
static_assert(offsetof(SavedManagerState,Saved_78)==0x78);
static_assert(offsetof(SavedManagerState,Saved_7c)==0x7c);
static_assert(offsetof(SavedManagerState,Saved_80)==0x80);
static_assert(offsetof(SavedManagerState,Saved_84)==0x84);
static_assert(offsetof(SavedManagerState,Saved_88)==0x88);
static_assert(offsetof(SavedManagerState,Masks)==0x90);
static_assert(offsetof(SavedManagerState,Saved_180)==0x180);
static_assert(offsetof(SavedManagerState,Saved_181)==0x181);
static_assert(offsetof(SavedManagerState,Saved_184)==0x184);
static_assert(offsetof(SavedManagerState,Object)==0x188);
static_assert(offsetof(SavedManagerState,ObjectValues)==0x190);
static_assert(offsetof(SavedManagerState,ObjectsA)==0x1a8);
static_assert(offsetof(SavedManagerState,ObjectsB)==0x1c0);
static_assert(offsetof(SavedManagerState,ObjectsC)==0x1d8);
static_assert(offsetof(SavedManagerState,MapsA)==0x1f8);
static_assert(offsetof(SavedManagerState,MapsB)==0x238);
static_assert(offsetof(SavedManagerState,TimedRecords)==0x270);
static_assert(offsetof(SavedManagerState,ObjectsD)==0x290);
static_assert(offsetof(SavedManagerState,ObjectsE)==0x2a8);
static_assert(offsetof(SavedManagerState,ObjectsF)==0x2c0);
static_assert(offsetof(SavedManagerState,ObjectsG)==0x2d8);
static_assert(offsetof(SavedManagerState,Time)==0x2f0);
static_assert(offsetof(SavedManagerState,Saved_2f8)==0x2f8);
static_assert(offsetof(SavedManagerState,ObjectsH)==0x300);
static_assert(offsetof(SavedManagerState,ObjectsI)==0x318);
static_assert(offsetof(SavedManagerState,Keys)==0x330);
static_assert(offsetof(SavedManagerState,KeyObjects)==0x348);
static_assert(offsetof(SavedManagerState,Manager)==0x360);
static_assert(offsetof(SavedManagerState,Saved_368)==0x368);
static_assert(offsetof(SavedManagerState,GlobalIds)==0x370);
static_assert(offsetof(SavedManagerState,NamedRecords)==0x378);
static_assert(offsetof(SavedManagerState,Saved_39c)==0x39c);
static_assert(offsetof(SavedManagerState,Plan)==0x3a0);
static_assert(offsetof(SavedManagerState,Saved_3c0)==0x3c0);
static_assert(offsetof(SavedManagerState,Words)==0x3c8);
static_assert(offsetof(SavedManagerState,Saved_3e0)==0x3e0);
static_assert(offsetof(SavedManagerState,Saved_3ec)==0x3ec);
static_assert(offsetof(SavedManagerState,Saved_3f8)==0x3f8);
static_assert(offsetof(SavedManagerState,Saved_3fc)==0x3fc);
static_assert(offsetof(SavedManagerState,Saved_400)==0x400);
static_assert(offsetof(SavedManagerState,Saved_404)==0x404);
static_assert(offsetof(SavedManagerState,TimedTypes)==0x410);
static_assert(offsetof(SavedManagerState,TimedTypeCount)==0x418);
static_assert(offsetof(SavedManagerState,AlternateObjects)==0x430);
static_assert(offsetof(SavedManagerState,Saved_448)==0x448);
static_assert(offsetof(SavedManagerState,Saved_449)==0x449);
static_assert(offsetof(SavedManagerState,Saved_44c)==0x44c);
static_assert(offsetof(SavedManagerState,Saved_450)==0x450);
static_assert(offsetof(SavedManagerState,Saved_454)==0x454);
static_assert(offsetof(SavedManagerState,Saved_458)==0x458);
static_assert(offsetof(SavedManagerState,Saved_47c)==0x47c);
static_assert(offsetof(SavedManagerState,Saved_480)==0x480);
}
bool Save_Manager_State_PZ(void* self,ChunkWriterClass* writer,std::uint8_t flag) {
    auto* owner=static_cast<SavedManagerState*>(self); SaveStatus ignored;
    // Each identity is one 255-byte micro chunk including its terminator.
    // Reject before touching the rest of the player's simulation state.
    if(!owner || !owner->TypeName || owner->Name.Size>126 || owner->TypeName->Size>254)return false;
    const float span=Pair_Span_Over_Global_Divisor(owner->Time);
    writer->Begin_Chunk(0);
    writer->Begin_Micro_Chunk(0);
    const bool wrote_name=writer->Write_WString(owner->Name.c_str(),nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(1);
    writer->Write(&owner->Saved_48,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(2);
    writer->Write(&owner->Saved_4c,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(3);
    writer->Write(&owner->Saved_50,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x42);
    writer->Write(&owner->Saved_54,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(4);
    writer->Write(&owner->Saved_60,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(5);
    writer->Write(&owner->Saved_61,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(6);
    const bool wrote_faction=writer->Write_String(owner->TypeName->c_str(),nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(7);
    writer->Write(&owner->Saved_70,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x2c);
    writer->Write(&owner->Saved_74,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x1f);
    writer->Write(&owner->Saved_78,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x20);
    writer->Write(&owner->Saved_7c,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x21);
    writer->Write(&owner->Saved_80,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(9);
    writer->Write(&owner->Saved_84,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(8);
    writer->Write(&owner->Saved_368,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x13);
    writer->Write(&owner->Saved_181,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x15);
    writer->Write(&owner->Saved_180,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x16);
    writer->Write(&owner->Saved_62,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x1b);
    writer->Write(&owner->Saved_184,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x1c);
    writer->Write(&owner->Saved_39c,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0xb);
    writer->Write(&owner->Saved_88,4,nullptr);
    writer->End_Micro_Chunk();
    const std::uint32_t objectId=owner->Object ? owner->Object->Id : 0;
    writer->Begin_Micro_Chunk(0x14);
    writer->Write(&objectId,4,nullptr);
    writer->End_Micro_Chunk();
    const std::uint64_t identity=reinterpret_cast<std::uintptr_t>(self);
    writer->Begin_Micro_Chunk(10);
    writer->Write(&identity,8,nullptr);
    writer->End_Micro_Chunk();
    foundation::note_saved_identity(reinterpret_cast<std::uintptr_t>(self));
    writer->Begin_Micro_Chunk(0x1e);
    writer->Write(&span,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x1d);
    writer->Write(&owner->Saved_2f8,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x33);
    writer->Write(&owner->Saved_3e0,12,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x34);
    writer->Write(&owner->Saved_3ec,12,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x35);
    writer->Write(&owner->Saved_3f8,3,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x36);
    writer->Write(&owner->Saved_3fc,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x39);
    writer->Write(&owner->Saved_400,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x3a);
    writer->Write(&owner->Saved_3c0,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x3b);
    writer->Write(&owner->Saved_404,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x40);
    writer->Write(&owner->Saved_44c,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x41);
    writer->Write(&owner->Saved_450,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x43);
    writer->Write(&owner->Saved_448,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x44);
    writer->Write(&owner->Saved_449,1,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x45);
    writer->Write(&owner->Saved_454,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x46);
    const std::uint32_t eight=8; writer->Write(&eight,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x47);
    writer->Write(&owner->Saved_458,32,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x48);
    writer->Write(&owner->Saved_47c,4,nullptr);
    writer->End_Micro_Chunk();
    writer->Begin_Micro_Chunk(0x49);
    writer->Write(&owner->Saved_480,4,nullptr);
    writer->End_Micro_Chunk();
    writer->End_Chunk();
    if (owner->Manager) { writer->Begin_Chunk(1); Save_Manager_OF(owner->Manager,writer,flag); writer->End_Chunk(); }
    writer->Begin_Chunk(2);
    { const auto count=owner->ObjectValues.ActiveCount; ignored.Micro(writer,0xc,&count,4);
      for (std::int32_t i=0;i<count;++i) {
          const auto id=owner->ObjectValues.Vector[i].Object->Id; ignored.Micro(writer,0xd,&id,4);
          const auto value=owner->ObjectValues.Vector[i].Value; ignored.Micro(writer,0xe,&value,4);
      } }
    writer->End_Chunk(); writer->Begin_Chunk(3);
    { const auto count=owner->ObjectsA.ActiveCount; ignored.Micro(writer,0xf,&count,4);
      for (std::int32_t i=0;i<count;++i) if (auto* object=owner->ObjectsA.Vector[i]) { const auto id=object->Id; ignored.Micro(writer,0x10,&id,4); } }
    writer->End_Chunk(); writer->Begin_Chunk(0x15);
    { const auto count=owner->AlternateObjects.ActiveCount; ignored.Micro(writer,0x3c,&count,4);
      for (std::int32_t i=0;i<count;++i) { const auto id=owner->AlternateObjects.Vector[i]->Id; ignored.Micro(writer,0x3d,&id,4); } }
    writer->End_Chunk();
    auto counted=[&](DynamicVectorClass<IdentifiedObject*>& list,std::uint32_t chunk,std::uint8_t countId,std::uint8_t idChunk) {
        writer->Begin_Chunk(chunk); const auto count=list.ActiveCount; ignored.Micro(writer,countId,&count,4);
        for (std::int32_t i=0;i<count;++i) { const auto id=list.Vector[i]->Id; ignored.Micro(writer,idChunk,&id,4); }
        writer->End_Chunk();
    };
    counted(owner->ObjectsC,0x14,0x37,0x38); counted(owner->ObjectsB,4,0x11,0x12); counted(owner->ObjectsD,6,0x19,0x1a);
    writer->Begin_Chunk(5);
    { const auto count=::players::kPlayerCapacity; ignored.Micro(writer,0x17,&count,4);
      for (std::int32_t i=0;i<count;++i) { const auto value=owner->GlobalIds[i]; ignored.Micro(writer,0x18,&value,4); } }
    writer->End_Chunk(); writer->Begin_Chunk(7); Save_Named_Records_KZ(owner->NamedRecords,writer); writer->End_Chunk();
    if (owner->Plan) { writer->Begin_Chunk(8); Save_Plan_Collections_OL(owner->Plan,writer); writer->End_Chunk(); }
    auto ids=[&](DynamicVectorClass<IdentifiedObject*>& list,std::uint32_t chunk,std::uint8_t idChunk) {
        writer->Begin_Chunk(chunk);
        for (std::int32_t i=0;i<list.ActiveCount;++i) { const auto* object=list.Vector[i]; const std::uint32_t id=object ? object->Id : 0; ignored.Micro(writer,idChunk,&id,4); }
        writer->End_Chunk();
    };
    ids(owner->ObjectsE,0x22,0x23); ids(owner->ObjectsF,0x24,0x25); ids(owner->ObjectsG,0x26,0x27);
    auto maps=[&](TimedMapListNode*& head,std::uint32_t chunk,std::uint8_t idChunk) {
        for (auto* node=head->Next;node!=head;node=node->Next) {
            if (!node->Object || !node->Map.Size) continue;
            for (auto* item=node->Map.Head->Left;item!=node->Map.Head;item=Next_Timed_Node(item)) {
                if (item->First==item->Last) continue;
                writer->Begin_Chunk(chunk); writer->Begin_Chunk(chunk+1);
                const auto id=node->Object->Id; ignored.Micro(writer,idChunk,&id,4); writer->End_Chunk();
                writer->Begin_Chunk(chunk+2); Save_Timed_Record_Map_KX(&node->Map,writer); writer->End_Chunk(); writer->End_Chunk(); break;
            }
        }
    };
    maps(owner->MapsA,9,0x28); maps(owner->MapsB,0xc,0x29);
    ids(owner->ObjectsH,0xf,0x2a); ids(owner->ObjectsI,0x10,0x2b);
    writer->Begin_Chunk(0x11);
    { const auto count=static_cast<std::int32_t>(owner->Words.Last-owner->Words.First); ignored.Micro(writer,0x2d,&count,4);
      for (std::int32_t i=0;i<count;++i) { auto* record=owner->Words.First+i; for (int j=0;j<5;++j) { const auto value=record->Words[j]; ignored.Micro(writer,static_cast<std::uint8_t>(0x2e+j),&value,4); } } }
    writer->End_Chunk();
    if (owner->TimedTypeCount) {
        writer->Begin_Chunk(0x12);
        if (writer) {
            writer->Begin_Chunk(0);
            for (auto* node=owner->TimedTypes->Next;node!=owner->TimedTypes;node=node->Next) {
                writer->Begin_Chunk(1); writer->Begin_Chunk(0);
                ignored.Micro(writer,0,&node->Flag,1); ignored.Micro(writer,1,&node->First,4); ignored.Micro(writer,2,&node->Second,4);
                writer->End_Chunk(); writer->Begin_Chunk(1); Save_Timed_Type_CA(&node->Payload,writer); writer->End_Chunk(); writer->End_Chunk();
            }
            writer->End_Chunk();
        }
        writer->End_Chunk();
    }
    writer->Begin_Chunk(0x13);
    for (std::uint8_t i=0;i<10;++i) {
        const auto count=std::min(owner->Masks[i].ActiveCount,0x3f);
        if (count) { writer->Begin_Micro_Chunk(i); writer->Write(owner->Masks[i].Vector,count*4,nullptr); writer->End_Micro_Chunk(); }
    }
    writer->End_Chunk(); writer->Begin_Chunk(0x16);
    for (std::int32_t i=0;i<owner->Keys.ActiveCount;++i) {
        writer->Begin_Micro_Chunk(0x3e); writer->Write(owner->Keys.Vector+i,4,nullptr); writer->End_Micro_Chunk();
        const auto* object=owner->KeyObjects.Vector[i]; const std::uint32_t id=object ? object->Id : 0; ignored.Micro(writer,0x3f,&id,4);
    }
    writer->End_Chunk(); writer->Begin_Chunk(0x17);
    if (writer) {
        writer->Begin_Chunk(0);
        for (auto* node=owner->TimedRecords->Next;node!=owner->TimedRecords;node=node->Next) {
            writer->Begin_Chunk(1); Save_Timed_Record_CO(node->Words,writer); writer->End_Chunk();
        }
        writer->End_Chunk();
    }
    writer->End_Chunk(); return wrote_name && wrote_faction;
}
REIMPL_REPLACE(0x140286760,leaf::Save_Manager_State_PZ);
}
