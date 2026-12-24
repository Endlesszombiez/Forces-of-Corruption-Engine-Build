#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
#include <cstddef>

namespace engine::camera {
// Native facade over the existing GN clamped camera-endpoint provider.
void Clamped_Point_At_Depth(void* camera,float depth,float* out);
enum class Tactical_Kind { Space, Land, Unlocked };
struct Interpolation_Point { float Position,Value,Derivative; };
struct Cubic_Interpolator {
    const void* Table;
    std::uint8_t Ready;
    std::uint8_t Padding[7];
    game_stl::Vector<Interpolation_Point> Points;
};
static_assert(sizeof(Cubic_Interpolator)==0x28);
struct Tactical_Options {
    float PitchDefault,PitchMin,PitchMax,PitchPerMouse,PitchPerZoom,NearPitch,NearFraction;
    float YawDefault,YawMin,YawMax,YawPerMouse;
    float FovDefault,FovMin,FovMax,FovPerMouse,FovSmooth;
    float DistanceDefault,DistanceMin,DistanceMax,DistancePerMouse,DistanceSmooth;
    std::uint8_t UseSplines,Padding55[3];
    Cubic_Interpolator PitchCurve,DistanceCurve;
    float SplineSmooth; std::int32_t SplineSteps;
    float OverviewDistance,OverviewPitch,OverviewFov; std::int32_t OverviewClicks;
    float OverviewClickTime,OverviewDistance2,OverviewPitch2,OverviewFov2;
    std::uint8_t FollowsTerrain,Paddingd1[3];
    float HeightUpSmooth,HeightDownSmooth,MinHeight,NearClip,FarClip,FadeBegin,FadeEnd;
    float MarginX,MarginUpper,MarginLower; std::uint32_t Tail;
};
static_assert(sizeof(Tactical_Options)==0x100);
static_assert(offsetof(Tactical_Options,PitchCurve)==0x58 && offsetof(Tactical_Options,DistanceCurve)==0x80);
static_assert(offsetof(Tactical_Options,FollowsTerrain)==0xd0 && offsetof(Tactical_Options,MarginX)==0xf0);
Tactical_Options* Tactical_Settings(Tactical_Kind) noexcept;
template<class T> T* Tactical_Settings_As(Tactical_Kind kind) noexcept {return reinterpret_cast<T*>(Tactical_Settings(kind));}
struct Tactical_Database_Status {game_stl::String Filename;std::uint8_t Loaded;std::uint8_t Padding[3];std::uint32_t Generation;};
Tactical_Database_Status& Tactical_Database() noexcept;
std::int32_t Initialize_Tactical_Database() noexcept;
void Shutdown_Tactical_Database() noexcept;
std::uint8_t Tactical_Database_Loaded() noexcept;
bool Load_Tactical_Database(const char*);
std::uint64_t Reload_Tactical_Database();
void Parse_Tactical_Properties(void*,void*);
void Destroy_Tactical_Settings(Tactical_Kind) noexcept;
void Install_Cubic_Interpolator_Table(void*) noexcept;
void* Delete_Cubic_Interpolator(void*,std::uint32_t);
// Factory returns a controller with one owned reference. Initializers may borrow
// the candidate but must not publish or transfer that reference.
using Controller_Initializer=void(*)(void*,void*);
void* Create_Tactical_Controller();
void* Replace_Tactical_Controller(void* previous,Controller_Initializer=nullptr,void* context=nullptr);
void Install_Tactical_Controller(void*) noexcept;
void Install_Tactical_Vertices(void*) noexcept;
void Destroy_Tactical_Vertices(void*) noexcept;
void* Delete_Tactical_Vertices(void*,std::uint32_t);
void* Delete_Tactical_Controller(void*,std::uint32_t);
}
