#pragma once
#include <cstdint>
namespace engine::lua {
enum class Game_Command {EvaluatePerception,GiveDesireBonus,NextStarbase,NextGroundbase,WaitGroundbase,WaitStarbase,EvaluateTypeList,FindDeadlyEnemy,PurgeGoals,ApplyMarkup,FindPath,StoryEvent,EvaluateGalactic,IsCampaign,FindNearest,FindObjectType,MostDefended,ProjectRange,Reinforce,Spawn,FindHint,PointCamera,StoryPlot,StoryFlag,RetryDialog,GameMessage,OppositeShield,FadeOn,FadeOff,LetterBoxOn,LetterBoxOff,LetterBoxIn,LetterBoxOut,FadeScreenIn,FadeScreenOut,ScrollCameraTo,CameraToFollow,ZoomCamera,RotateCameraBy,RotateCameraTo,LockControls,SuspendAI,FindAllObjects,FindPlayer,Nebula,IonStorm,AsteroidField,FogOfWar,PlayLightning,AssembleFleet,FindAllHints,StartCinematicCamera,EndCinematicCamera,SetCinematicTargetKey,TransitionCinematicTargetKey,SetCinematicCameraKey,TransitionCinematicCameraKey,TransitionToTacticalCamera,CinematicZoom,CinematicTransport,HideObject,HideSubObject,NearestSpaceField,EnableFog,PromoteSpaceLayer,PlayBinkMovie,StopBinkMovie,PlayMusic,StopAllMusic,ResumeModeMusic,ForceWeather,AddRadarBlip,RemoveRadarBlip,AddPlanetHighlight,RemovePlanetHighlight,ResumeHyperspaceIn,StopAllSpeech,RemoveAllText,AllowLocalizedSFX,MasterVolumeRestore,GetGameMode,SetCinematicEnvironment,SetNewEnvironment,StartCinematicMode,EndCinematicMode,CreateGenericObject,WeatherAudioPause,StartCinematicSpaceRetreat,EndCinematicCleanup,BestLocalThreatCenter,SFXManager,AddObjective,IsMultiplayerMode,CancelFastForward,CurrentTime,GameRandom,SpawnReinforcementPool,SpawnSpecialWeapon,EnableDistanceFog,CreatePosition,GUIVisibility,GUIEnable,GUIText,GUIPlayAnim,GUIStopAnim,GUIColor,GUIBlink,GUIFlash,GUIStopFlash,GUITextColor,GUIButtonIcon,Count};
const void* Game_Command_Type(Game_Command) noexcept;
bool Game_Command_Identity(const void*,std::uintptr_t&) noexcept;
const char* Game_Command_Name(Game_Command) noexcept;
void* Construct_Game_Command(void*,Game_Command);
void* New_Game_Command(Game_Command);
void Publish_Game_Command(void*,Game_Command);
int Stop_All_Speech();
int Remove_All_Text();
int End_Cinematic_Mode();
int Cancel_Fast_Forward();
void* Query_Most_Defended(void*,void*,void*);
void* Query_Next_Base(void*,void*,void*,bool ground);
}
