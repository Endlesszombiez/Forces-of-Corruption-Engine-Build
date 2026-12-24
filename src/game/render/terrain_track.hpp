#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace engine::graphics {
class Terrain_Source;class Terrain_Spline;struct Cubic_Point;
void* Construct_Terrain_Track(void*);void Destroy_Terrain_Track(void*);
void* Delete_Terrain_Track(void*,std::uint32_t);void* Delete_Terrain_Track_Secondary(void*,std::uint32_t);
void Reset_Terrain_Track(Terrain_Spline&);void Default_Terrain_Track(Terrain_Spline&);
// Edits stage controls,widths,samples,mesh and collision before publication.
// Rejected selection/frozen edits leave the owner untouched;allocation/input
// errors throw with the same guarantee. Widths always follow their control.
void Append_Terrain_Track_Point(Terrain_Spline&,const Cubic_Point&);
bool Remove_Selected_Terrain_Track_Point(Terrain_Spline&);
bool Set_Selected_Terrain_Track_Point(Terrain_Spline&,const Cubic_Point&);
bool Set_Selected_Terrain_Track_Width(Terrain_Spline&,float);
// Add delta to every control width,then rebuild all derived data atomically.
// Negative deltas are allowed while every resulting width remains nonnegative.
void Advance_Terrain_Track_Widths(Terrain_Spline&,float delta);
bool Clear_Terrain_Track_Points(Terrain_Spline&);
bool Select_Nearest_Terrain_Track_Point(Terrain_Spline&,const Cubic_Point&);
Cubic_Point Selected_Terrain_Track_Point(const Terrain_Spline&)noexcept;
float Selected_Terrain_Track_Width(const Terrain_Spline&)noexcept;
void Resample_Terrain_Track(Terrain_Spline&);void Build_Terrain_Track_Mesh(Terrain_Spline&);
void Set_Terrain_Track_Source(Terrain_Spline&,void*);
// Opens/closes child100; stage all ownership and geometry before publishing.
bool Load_Terrain_Track(Terrain_Spline&,ChunkReaderClass&);
// Inside open container9; append transactionally to the source track membership.
bool Load_Terrain_Tracks(Terrain_Source&,ChunkReaderClass&);
}
