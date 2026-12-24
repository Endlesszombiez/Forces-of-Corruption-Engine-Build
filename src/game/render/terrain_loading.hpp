#pragma once

class ChunkReaderClass;
namespace engine::graphics {
class Terrain_Source;class Texture_Cache;struct Effect_Load_Options;
enum class Terrain_Load_Dispatch {Automatic,Immediate,Deferred};
// Reads an open101 terrain section in serialized order. Like the original,
// successful children publish incrementally. On false/exception the caller must
// keep drawing paused until a successful reload/completion. No callbacks queued.
bool Read_Terrain_Section(Terrain_Source&,ChunkReaderClass&,Texture_Cache&,const Effect_Load_Options&,bool low_memory);
// Renderer thread: rebuild normals/renderer,reattach decals,then bake all patches.
// Effects policy is explicit; this path does not consult image settings.
bool Complete_Terrain_Load(Terrain_Source&,const Effect_Load_Options&);
// Retry completion after a failed queue allocation without reparsing/appending data.
bool Schedule_Terrain_Load_Completion(Terrain_Source&,const Effect_Load_Options&,Terrain_Load_Dispatch=Terrain_Load_Dispatch::Automatic);
// Deferred completion retains the source until execution/discard. Caller must
// hold a reference while submitting and serialize loading against draws/edits.
// The diagnostic context in options remains caller-owned until completion.
bool Load_Terrain_Section(Terrain_Source&,ChunkReaderClass&,Texture_Cache&,const Effect_Load_Options&,bool low_memory,Terrain_Load_Dispatch=Terrain_Load_Dispatch::Automatic);
// Legacy adapters retain the unresolved shared-quality ownership boundary.
bool Load_Terrain_Section_With_Shared_Quality(void*,ChunkReaderClass&);
void Complete_Terrain_Load_With_Shared_Quality(void*);
}
