#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Game_Environment {
    game_stl::String Name;game_stl::String Description;game_stl::String Category;
    float Ambient[3];float Background[3];float Intensities[3];float Diffuse[3];
    float Color90[3];float Color9c[3];float LightYaw[3];float LightPitch[3];float Directions[9];
    float FogNear;float FogFar;float FogColor[3];std::uint8_t FogEnabled;std::uint8_t PadF9[3];
    std::uint32_t UnknownFC;std::int32_t Mode;float Color104[3];float Color110[3];std::uint32_t Unknown11c;
    float LayerScale;float LayerYaw;float LayerPitch;float Layer2Scale;float Layer2Yaw;float Layer2Pitch;
    std::uint32_t Value138;float Value13c;float Value140;float Value144;
    game_stl::String Text;std::uint32_t Value168;float Value16c;float Value170;float Value174;game_stl::String Resource;
};
static_assert(sizeof(Game_Environment)==0x198);
struct Environment_Vector {void* Table;Game_Environment* Data;std::int32_t Count;std::uint32_t Flags;};
void Install_Environment_Vector(void*) noexcept;
void Clear_Environment_Vector(void*) noexcept;
void Resize_Environment_Vector(void*,std::uint32_t,std::uint8_t,std::uint8_t);
void Reset_Environment_Vector(void*);
void* Delete_Environment_Vector(void*,std::uint32_t);
// SceneClass is the 0x78 game wrapper, distinct from alScene's render ABI.
struct Game_Scene {
 void** Table;std::uint32_t References,Padding0c;void* Owner;
 void* ModelsTable;MultiLinkedListNode Sentinel;std::uint32_t Count,Enabled;std::int32_t Current;std::uint32_t Padding54;void* Context;
 float NearDistance,FarDistance,Color[3];std::uint8_t Active,Padding75[3];
};
static_assert(sizeof(Game_Scene)==0x78 && offsetof(Game_Scene,Sentinel)==0x20 && offsetof(Game_Scene,Owner)==0x10);
struct Game_Scene_Type {std::uint64_t Reserved;const Game_Scene_Type* Base;};
const Game_Scene_Type* Game_Scene_Descriptor() noexcept;
const Game_Scene_Type* Rts_Scene_Descriptor() noexcept;
void* Construct_Game_Scene(void*);
void* Destroy_Game_Scene(void*);
std::uint32_t Replace_Game_Scene_Owner(void*,void*);
void* Delete_Game_Scene(void*,std::uint32_t);
void* Construct_Simple_Game_Scene(void*);
void* Create_Simple_Game_Scene();
void* Delete_Simple_Game_Scene(void*,std::uint32_t);
std::uintptr_t Set_Simple_Game_Scene_Camera(void*,void*);
void Install_Rts_Scene(void*) noexcept;
void* Live_Rts_Layer(void*) noexcept;
void* Live_Simple_Layer(void*) noexcept;
void* Delete_Rts_Scene(void*,std::uint32_t);
void Set_Game_Scene_Ambient(void* scene,const void* words,std::int32_t index);
void Set_Game_Scene_Light_Color(void* scene,std::int32_t column,const void* words,std::int32_t row);
void Set_Game_Scene_Light_Intensity(void* scene,std::int32_t column,float value,std::int32_t row);
void* Delete_Game_Scene_Models(void*,std::uint32_t);
std::size_t Game_Scene_Owner_Count() noexcept;
}
