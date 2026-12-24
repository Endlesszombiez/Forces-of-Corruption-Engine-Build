#include "game/vectors/cluster_pointer_vector.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/render/game_scene.hpp"
#include "game/audio/speech_database.hpp"
#include "game/render/terrain_material.hpp"
#include "game/story/event_runtime.hpp"
// Destructors of the DynamicVectorClass<T> instantiations (see
// game/foundation/dynamic_vector_destructors.hpp for the shared body).
// One line per instantiation:
//   REIMPL_DYNAMIC_VECTOR(destructor, scalar deleting destructor, vtable,
//                         element array delete);
#include "game/foundation/dynamic_vector_destructors.hpp"

// DynamicVectorClass<float>
// DynamicVectorClass<ActiveSFXEventClass*___ptr64>
// Active-sound array lifetime is owned by audio/sound_manager_storage.cpp.
// DynamicVectorClass<AmbientSFXEventIntermittentEntryClass>
REIMPL_DYNAMIC_VECTOR(0x140322980, 0x140323010, 0x14085dbe0, 0x140322bf0);
// DynamicVectorClass<AssertStruct>
REIMPL_DYNAMIC_VECTOR(0x1407d7630, 0x1407d6dd0, 0x1408feaa0, 0x140478b80);
// DynamicVectorClass<BandwidthStatsClass::StatsStruct>
REIMPL_DYNAMIC_VECTOR(0x14021eaa0, 0x14021e360, 0x1408533c0, foundation::kTrivialElements);
// DynamicVectorClass<BaseComponentClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1402da630, 0x1402dca30, 0x14085c9f0, foundation::kTrivialElements);
// DynamicVectorClass<BlackMarketItemClass*___ptr64>
// Black Market list ownership lives in resources/black_market_items.cpp.
// DynamicVectorClass<BlackMarketItemClass_const*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x14027e990, 0x14027f210, 0x14085ae00, foundation::kTrivialElements);
// DynamicVectorClass<BlipStruct>
REIMPL_DYNAMIC_VECTOR(0x1402da710, 0x1402dcab0, 0x14085c9c0, foundation::kTrivialElements);
// DynamicVectorClass<BomberStateType>
// Native dispatch and destruction in modes/mode_vectors.cpp.
// DynamicVectorClass<BroadcasterClass::PacketIdentifierStruct>
REIMPL_DYNAMIC_VECTOR(0x140332f60, 0x1403330a0, 0x14085e8a8, foundation::kTrivialElements);
// DynamicVectorClass<CampaignDataClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140104900, 0x1400fa140, 0x140817890, foundation::kTrivialElements);
// DynamicVectorClass<CampaignDataClass::FactionDataOverrideClass<NameReferenceClass>_>
// Native campaign table/lifetime: foundation/campaign_vectors.cpp.
// DynamicVectorClass<CampaignDataClass::FactionDataOverrideClass<unsigned_int>_>
// Native campaign table/lifetime: foundation/campaign_vectors.cpp.
// DynamicVectorClass<CampaignDataClass::StartingForceClass>
// Native campaign table/lifetime: foundation/campaign_vectors.cpp.
// DynamicVectorClass<ComponentQuadStruct*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1402da4e0, 0x1402dc970, 0x14085c990, foundation::kTrivialElements);
// DynamicVectorClass<ComponentTextStruct*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1402da550, 0x1402dc9b0, 0x14085c9a0, foundation::kTrivialElements);
// DynamicVectorClass<ConflictInfoStruct>
REIMPL_DYNAMIC_VECTOR(0x14029a8f0, 0x14029b810, 0x14085b988, 0x14029b5c0);
// DynamicVectorClass<ConnectionClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140208510, 0x140208580, 0x140851fe0, foundation::kTrivialElements);
// DynamicVectorClass<DelayedEventStruct*___ptr64>
// Owned mode-vector tables: game/modes/mode_vectors.cpp.
// DynamicVectorClass<DrawPrimitiveClass*___ptr64>
// DynamicVectorClass<DrawTextClass*___ptr64>
// DynamicVectorClass<FactionClass*___ptr64>
// Owned faction database vector: factions/database_runtime.cpp.
// DynamicVectorClass<FactionClass_const*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140291900, 0x140291a10, 0x14085b408, foundation::kTrivialElements);
// DynamicVectorClass<FactionReferenceClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1404c4410, 0x1404c37f0, 0x140878d30, foundation::kTrivialElements);
// DynamicVectorClass<FleetMember>
// Native pair-vector owner: modes/space_entry_formations.cpp.
// DynamicVectorClass<FrameHistoryClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x14027be50, 0x14027bec0, 0x14085aa20, foundation::kTrivialElements);
// DynamicVectorClass<GUIGadgetClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1401d2d20, 0x1401d2b40, 0x14084ef48, foundation::kTrivialElements);
// DynamicVectorClass<GameEntryStruct>
REIMPL_DYNAMIC_VECTOR(0x14007b1f0, 0x14007bf10, 0x140804140, 0x14007bdf0);
// DynamicVectorClass<GameModeClass*___ptr64>
// Native mode-vector lifetime: game/modes/resources.cpp.
// DynamicVectorClass<GameObjectClusterClass*___ptr64>
// Native one-slot cluster-pointer table and registrations below.
// DynamicVectorClass<GameObjectManagerClass::CreationParamsStruct>
REIMPL_DYNAMIC_VECTOR(0x14029a960, 0x14029b850, 0x14085b998, foundation::kTrivialElements);
// DynamicVectorClass<GameObjectTypeClass*___ptr64>
// DynamicVectorClass<GameObjectTypeClass_const*___ptr64>
// Faction/type pointer-vector lifetime is owned by foundation/type_directory_lifetime.cpp.
// DynamicVectorClass<HardPointDataClass*___ptr64>
// DynamicVectorClass<HardPointType>
// DynamicVectorClass<IDirect3DVertexDeclaration9*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x14017c6b0, 0x14017ba50, 0x14081a4b8, foundation::kTrivialElements);
// DynamicVectorClass<IPAddressClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140208f80, 0x1402085c0, 0x140852008, foundation::kTrivialElements);
// DynamicVectorClass<IPAddressClass>
REIMPL_DYNAMIC_VECTOR(0x140332fd0, 0x140332bf0, 0x14085e898, foundation::kTrivialElements);
// DynamicVectorClass<IStaticPortMapping*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140226220, 0x1402267e0, 0x1408534f0, foundation::kTrivialElements);
// DynamicVectorClass<InGameMessageClass::MessageStruct>
REIMPL_DYNAMIC_VECTOR(0x14004a610, 0x14004a680, 0x140800880, foundation::kTrivialElements);
// DynamicVectorClass<InternetPlayerStruct::ClanStruct>
// Native clan vector destructors: game/net/internet_player.cpp.
// DynamicVectorClass<InternetPlayerStruct>
REIMPL_DYNAMIC_VECTOR(0x14002c410, 0x140027170, 0x140800000, 0x14001f270);
// DynamicVectorClass<LineClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140046500, 0x140046e10, 0x1408004a8, foundation::kTrivialElements);
// DynamicVectorClass<MappedKeyClass>
// DynamicVectorClass<ModelClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140266a20, 0x140266b20, 0x140859978, foundation::kTrivialElements);
// DynamicVectorClass<MultiNameReferenceClass*___ptr64>
// Native registry table/destructor registrations live in name_references.cpp.
// DynamicVectorClass<MusicEventClass_const*___ptr64>
// Music-pointer vector lifetime is owned by game/factions/record_runtime.cpp.
// DynamicVectorClass<MusicEventReferenceClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1404c4480, 0x1404c37b0, 0x140878d20, foundation::kTrivialElements);
// DynamicVectorClass<NATUtilsClass::ThreadTaskType>
REIMPL_DYNAMIC_VECTOR(0x140226300, 0x140226860, 0x140853500, foundation::kTrivialElements);
// DynamicVectorClass<NameReferenceClass*___ptr64>
// Native registry table/destructor registrations live in name_references.cpp.
// DynamicVectorClass<NameReferenceClass>
// DynamicVectorClass<ObjectPersistenceClass::tPersistentUnit>
// Native persistent-unit vector table/destructors are owned by leaf_qp.
// DynamicVectorClass<ObjectUnderConstructionClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140559770, 0x140559910, 0x1408998d0, foundation::kTrivialElements);
// DynamicVectorClass<ObjectiveStruct>
// Owned mode-vector table.
// DynamicVectorClass<PacketClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1400cc990, 0x1400cce90, 0x1408159e8, foundation::kTrivialElements);
// DynamicVectorClass<ParameterClass*___ptr64>
// Native parameter-vector tables/destructors: camera/effect_parameters.cpp.
// DynamicVectorClass<PerceptionGridEntryClass*___ptr64>
// Native table/lifetime: datapack/dp_a/ai_data_pack.cpp.
// DynamicVectorClass<PlanetDisplayStruct>
REIMPL_DYNAMIC_VECTOR(0x1402da780, 0x1402dcaf0, 0x14085c9e0, foundation::kTrivialElements);
// DynamicVectorClass<PlanetaryBombardLightClass*___ptr64>
// Native dispatch and destruction in leaf_az.cpp.
// DynamicVectorClass<PlanetaryDataPackClass::LineLinkStruct>
// Native planetary vector lifetime and registrations: leaf_oa.cpp.
// DynamicVectorClass<PlanetaryDataPackClass::PersistentTacticalBuiltObjectStruct>
// Native planetary vector lifetime and registrations: leaf_oa.cpp.
// DynamicVectorClass<PlanetaryDataPackClass::PersistentUpgradeObjectStruct>
// Native planetary vector lifetime and registrations: leaf_oa.cpp.
// DynamicVectorClass<PlanetaryDataPackClass::TradeRouteLinkEntryClass>
// Native planetary vector lifetime and registrations: leaf_oa.cpp.
// DynamicVectorClass<PlayerBombingRunClass>
// Native dispatch and destruction in modes/mode_vectors.cpp.
// DynamicVectorClass<PlayerClass*___ptr64>
// Native borrowed-player vector lifetime: players/player_lifetime.cpp.
// DynamicVectorClass<PlayerClass::HistoricallyBuiltObjectType>
REIMPL_DYNAMIC_VECTOR(0x14027ea00, 0x14027f250, 0x14085adf0, foundation::kTrivialElements);
// DynamicVectorClass<PlayerPlanetaryBombardClass>
// Native dispatch and destruction in leaf_az.cpp.
// DynamicVectorClass<PositionKeyFrame>
REIMPL_DYNAMIC_VECTOR(0x1404997f0, 0x140499a00, 0x140875b18, foundation::kTrivialElements);
// DynamicVectorClass<QuaternionClass>
REIMPL_DYNAMIC_VECTOR(0x14019eff0, 0x14019f180, 0x14081bdf0, foundation::kTrivialElements);
// DynamicVectorClass<RegistryProfileClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x14021f6d0, 0x14021f690, 0x1408533d8, foundation::kTrivialElements);
// DynamicVectorClass<RtsSceneClass::Environment>
REIMPL_REPLACE(0x140272540,engine::graphics::Clear_Environment_Vector);
REIMPL_REPLACE(0x140272d00,engine::graphics::Delete_Environment_Vector);
// DynamicVectorClass<SFXEventReferenceClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1404c44f0, 0x1404c3730, 0x140878d00, foundation::kTrivialElements);
// DynamicVectorClass<SaveLoadClass::ObjectPointerPairClass>
// SaveLoad object-pointer queues own their native table/destructors in reference_fixups.cpp.
// DynamicVectorClass<SaveLoadManagerClass::SaveGameStruct>
// Native metadata prefix table/lifetime: saves/metadata_storage.cpp.
// DynamicVectorClass<ShakeKeyFrame>
REIMPL_DYNAMIC_VECTOR(0x140499860, 0x140499a40, 0x140875b38, foundation::kTrivialElements);
// DynamicVectorClass<ShipClassType>
REIMPL_REPLACE(0x140445da0,engine::story::Destroy_Win_Battles_Enums);
REIMPL_REPLACE(0x140446140,engine::story::Delete_Win_Battles_Enums);
// DynamicVectorClass<SimpleModifierListClass<tVisibilityLevelType>*___ptr64>
// Native planetary vector lifetime and registrations: leaf_oa.cpp.
// DynamicVectorClass<SpeechEventReferenceClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1404c4560, 0x1404c3770, 0x140878d10, foundation::kTrivialElements);
// DynamicVectorClass<SquadLeaderDataPackClass::LeaderTrailStruct>
// Native trail storage/table/destructor owners live in dp_c/squad_leader_data_pack.cpp.
// DynamicVectorClass<StackStruct>
// Native StackStruct vector table/storage lifetime lives in leaf_oq.cpp.
// DynamicVectorClass<StoryDialogGoal>
REIMPL_DYNAMIC_VECTOR(0x14047d6b0, 0x14047d670, 0x1408739c0, 0x14047d820);
// DynamicVectorClass<StringTextureClass*___ptr64>
// TextRecord registry lifetime is owned by text/text_record.cpp.
// DynamicVectorClass<TextButtonComponentClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1402da6a0, 0x1402dca70, 0x14085c9d0, foundation::kTrivialElements);
// DynamicVectorClass<TextureRectClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140104970, 0x1400fa180, 0x1408178a0, foundation::kTrivialElements);
// DynamicVectorClass<ThreadClass::tThreadDescriptionStruct>
REIMPL_DYNAMIC_VECTOR(0x14022eac0, 0x14022e2a0, 0x140854da0, foundation::kTrivialElements);
// DynamicVectorClass<TooltipClass::ProgressBarClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1403b09d0, 0x1403b0ab0, 0x140866e50, foundation::kTrivialElements);
// DynamicVectorClass<TradeRouteClass_const*___ptr64>
// Native campaign table/lifetime: foundation/campaign_vectors.cpp.
// DynamicVectorClass<TutorialEventStruct*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140445d30, 0x140446100, 0x14086bad8, foundation::kTrivialElements);
// DynamicVectorClass<TutorialTextStruct*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1402da5c0, 0x1402dc9f0, 0x14085ca00, foundation::kTrivialElements);
// DynamicVectorClass<TutorialTextStruct>
REIMPL_DYNAMIC_VECTOR(0x1402da860, 0x1402dcb70, 0x14085c9b0, 0x1402dc850);
// DynamicVectorClass<UIMarkerHeaderData*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1403c5d40, 0x1403c5ef0, 0x1408681c0, foundation::kTrivialElements);
// DynamicVectorClass<UPnPDeviceInfoStruct>
REIMPL_DYNAMIC_VECTOR(0x140226290, 0x140226820, 0x140853510, 0x140226690);
// DynamicVectorClass<ValueKeyFrame>
REIMPL_DYNAMIC_VECTOR(0x1404998d0, 0x140499a80, 0x140875b28, foundation::kTrivialElements);
// DynamicVectorClass<Vector2>
// Native player value vector destructors: game/net/internet_player.cpp.
// DynamicVectorClass<Vector3>
// Owned mode-vector table.
// DynamicVectorClass<VictoryMonitorClass::AwaitingVictoryTestType>
// Native awaiting storage/table: modes/victory_state.cpp.
// DynamicVectorClass<WeatherSFXEventClass>
REIMPL_DYNAMIC_VECTOR(0x1403229f0, 0x140323050, 0x14085dbf0, foundation::kTrivialElements);
// DynamicVectorClass<WeatherSFXEventIntermittentEntryClass>
REIMPL_DYNAMIC_VECTOR(0x140322a60, 0x140323090, 0x14085dbc0, 0x140322d50);
// DynamicVectorClass<WeatherSFXEventLoopEntryClass>
REIMPL_DYNAMIC_VECTOR(0x140322ad0, 0x1403230d0, 0x14085dbd0, 0x140322eb0);
// DynamicVectorClass<WindowsFontClass::tFontCharacterStruct>
// Native glyph-vector lifetime is owned by text/raster_font.cpp.
// DynamicVectorClass<XMLDatabase::XMLAttributeClass>
REIMPL_DYNAMIC_VECTOR(0x1401c0410, 0x1401c0b10, 0x14084ea68, foundation::kTrivialElements);
// DynamicVectorClass<XMLDatabase::XMLNodeClass*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1401c03a0, 0x1401c0ad0, 0x14084ea78, foundation::kTrivialElements);
// DynamicVectorClass<alAnim*___ptr64>
// DynamicVectorClass<alD3dEffect::EffectTex>
// EffectTex vector ownership is implemented in render/effect_records.cpp.
// DynamicVectorClass<alD3dTerrainPatch*___ptr64>

// DynamicVectorClass<alD3dTerrainPatch::DualPass*___ptr64>
// DynamicVectorClass<alD3dTerrainPatch::Pass*___ptr64>
// DynamicVectorClass<alD3dTerrainPatch::Zbounds>
// DynamicVectorClass<alD3dVertexTypeInterface*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x14017c720, 0x14017ba10, 0x14081a4a8, foundation::kTrivialElements);
// DynamicVectorClass<alEmitter*___ptr64>
// DynamicVectorClass<alPrimVertex>
// Tactical controller vertex lifetime: game/camera/tactical_runtime.cpp.
// DynamicVectorClass<alRenderable*___ptr64>
// DynamicVectorClass<alTerrain::Mtl>
REIMPL_REPLACE(0x140138420, engine::graphics::Destroy_Terrain_Material_Vector);
REIMPL_REPLACE(0x140138cd0, engine::graphics::Delete_Terrain_Material_Vector);
// DynamicVectorClass<alTerrain::OcclusionVert>
REIMPL_DYNAMIC_VECTOR(0x140138340, 0x140138c50, 0x140818f28, foundation::kTrivialElements);
// DynamicVectorClass<alTerrain::Shadow_Blob_Bucket>
REIMPL_DYNAMIC_VECTOR(0x140138490, 0x140130b20, 0x140818ec8, 0x140138a30);
// DynamicVectorClass<alTerrain::Vert>
REIMPL_DYNAMIC_VECTOR(0x1401383b0, 0x140138c90, 0x140818f08, foundation::kTrivialElements);
// DynamicVectorClass<alTerrainDecal*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140138260, 0x140138bd0, 0x140818f48, foundation::kTrivialElements);
// DynamicVectorClass<alTerrainShadowBlob*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1401382d0, 0x140138c10, 0x140818f58, foundation::kTrivialElements);
// DynamicVectorClass<bool>
// Native table/lifetime: datapack/dp_a/ai_data_pack.cpp.
// DynamicVectorClass<bool_(__cdecl*)(PacketClass*___ptr64,void*___ptr64)>
REIMPL_DYNAMIC_VECTOR(0x140207170, 0x140207350, 0x140851d20, foundation::kTrivialElements);
// DynamicVectorClass<bool_(__cdecl*)(unsigned_char*___ptr64,int,IPAddressClass*___ptr64,void*___ptr64)>
REIMPL_DYNAMIC_VECTOR(0x140207100, 0x140207310, 0x140851d00, foundation::kTrivialElements);
// DynamicVectorClass<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t>_>_>
REIMPL_DYNAMIC_VECTOR(0x14001e9c0, 0x14001f6b0, 0x1407ff8e0, 0x14001f020);
// DynamicVectorClass<tagPOINT>
REIMPL_DYNAMIC_VECTOR(0x1403b0a40, 0x1403b0af0, 0x140866e40, foundation::kTrivialElements);
// DynamicVectorClass<unsigned___int64>
// DynamicVectorClass<unsigned_char>
REIMPL_DYNAMIC_VECTOR(0x1401381f0, 0x140138b90, 0x140818f18, foundation::kTrivialElements);
// DynamicVectorClass<unsigned_int>
REIMPL_DYNAMIC_VECTOR(0x1400e9320, 0x1400e5200, 0x140816b18, foundation::kTrivialElements);
// DynamicVectorClass<unsigned_long>
REIMPL_DYNAMIC_VECTOR(0x1400a2f70, 0x14009f2e0, 0x140805d78, foundation::kTrivialElements);
// DynamicVectorClass<void*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x1402071e0, 0x140207390, 0x140851d10, foundation::kTrivialElements);
// DynamicVectorClass<void_(__cdecl*)(GameObjectClass*___ptr64)>
// DynamicVectorClass<void_(__cdecl*)(PacketHandlerClass*___ptr64,void*___ptr64,IPAddressClass&___ptr64)>
REIMPL_DYNAMIC_VECTOR(0x140207090, 0x1402072d0, 0x140851d30, foundation::kTrivialElements);
// DynamicVectorClass<void_(__cdecl*)(SpeechEventClass_const*___ptr64)>
REIMPL_REPLACE(0x1403209a0,audio::Destroy_Speech_Callbacks);
REIMPL_REPLACE(0x140320a10,audio::Delete_Speech_Callbacks);
// DynamicVectorClass<void_const*___ptr64>
REIMPL_DYNAMIC_VECTOR(0x140240550, 0x1402405c0, 0x1408559b0, foundation::kTrivialElements);



namespace foundation {
namespace {
void* Delete_Cluster_Pointer_Vector(void* object, std::uint32_t flags) {
    Destroy_Cluster_Pointer_Vector(object);
    if (flags & 1) Deallocate_Sized(object, 0x18);
    return object;
}
using Cluster_Delete = void*(*)(void*, std::uint32_t);
const Cluster_Delete Cluster_Pointer_Table[]{Delete_Cluster_Pointer_Vector};
}
void Install_Cluster_Pointer_Vector_Table(void* object) noexcept {
    static_cast<AnyDynamicVector*>(object)->VTable = const_cast<Cluster_Delete*>(Cluster_Pointer_Table);
}
void Destroy_Cluster_Pointer_Vector(void* object) {
    Install_Cluster_Pointer_Vector_Table(object);
    Free_Dynamic_Vector_Storage(static_cast<AnyDynamicVector*>(object), nullptr);
}
REIMPL_REPLACE(0x14029a880, foundation::Destroy_Cluster_Pointer_Vector);
REIMPL_REPLACE(0x14029b7d0, Delete_Cluster_Pointer_Vector);
}
