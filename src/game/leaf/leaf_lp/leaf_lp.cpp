#include "game/render/ref_count.hpp"
#include "game/render/blob.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/scene.hpp"
#include "game/render/terrain_decal_loading.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/renderable_mesh.hpp"
#include "game/render/effect_include.hpp"
// Virtual methods in leaf_lp. Method names describe recovered behavior;
// original method names are unknown. Layout evidence is the assigned disassembly;
// class names and primary/secondary vtables were checked with tools/rtti.py.
#include "core/hook.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_lp/leaf_api_lp.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// TransportLandingBehaviorClass -> GameObject -> transport landing state.
struct LandingState {
    std::uint8_t Pad00[0x58];
    void* CurrentObject;
    std::uint8_t Pad60[0x40];
    DynamicVectorClass<void*> Objects;
};
static_assert(offsetof(LandingState, CurrentObject) == 0x58);
static_assert(offsetof(LandingState, Objects) == 0xa0);
struct LandingObject { std::uint8_t Pad00[0xc8]; LandingState* Landing; };
static_assert(offsetof(LandingObject, Landing) == 0xc8);
struct LandingBehavior { std::uint8_t Pad00[0x28]; LandingObject* Object; };
static_assert(offsetof(LandingBehavior, Object) == 0x28);

struct CullNode;
struct CullSector {
    std::uint8_t Pad00[0x18];
    game_stl::Vector<CullNode*> Nodes;
};
static_assert(offsetof(CullSector, Nodes) == 0x18);
struct CullNode {
    void* System;
    std::uint8_t Pad08[8];
    CullNode* Next;
    std::uint8_t Pad18[8];
    CullSector* Sector;
    std::uint32_t Index;
    std::uint8_t Pad2c[0x1c];
};
static_assert(offsetof(CullNode, System) == 0);
static_assert(offsetof(CullNode, Next) == 0x10);
static_assert(offsetof(CullNode, Sector) == 0x20);
static_assert(offsetof(CullNode, Index) == 0x28);
static_assert(sizeof(CullNode) == 0x48);
struct CullObject { std::uint8_t Pad00[8]; CullNode* Head; };
static_assert(offsetof(CullObject, Head) == 8);
// TreeCullClass count of attached cull nodes.
struct TreeCull { std::uint8_t Pad00[0x18]; std::int32_t Count; };
static_assert(offsetof(TreeCull, Count) == 0x18);

// UnitAnimationBlockStatus serializes its animation status dword.
struct AnimationStatus { std::uint8_t Pad00[0x30]; std::uint32_t Status; };
static_assert(offsetof(AnimationStatus, Status) == 0x30);
struct WalkType { std::uint8_t Pad00[0x23fc]; std::int32_t DirectionCount; };
static_assert(offsetof(WalkType, DirectionCount) == 0x23fc);
struct WalkObject { std::uint8_t Pad00[0x298]; WalkType* Type; };
static_assert(offsetof(WalkObject, Type) == 0x298);
// WalkLocomotorBehaviorClass obtains the direction count through its owner.
struct WalkBehavior { std::uint8_t Pad00[0x28]; WalkObject* Object; };
static_assert(offsetof(WalkBehavior, Object) == 0x28);
// WaypointLineSubClass endpoint triples.
struct WaypointLine { std::uint8_t Pad00[0xc8]; float Start[3]; float End[3]; };
static_assert(offsetof(WaypointLine, Start) == 0xc8);
static_assert(offsetof(WaypointLine, End) == 0xd4);

struct Record12 { std::uint32_t Words[3]; };
static_assert(sizeof(Record12) == 12);
// ZoneReachabilityClass: eleven vectors, eleven bit sets, eleven vectors.
struct ZoneReachability {
    std::uint8_t Pad00[0x18];
    game_stl::Vector<void*> PointerVectors[11];
    AnimationBits Bits[11];
    std::uint8_t Pad1d0[0x30];
    game_stl::Vector<Record12> RecordVectors[11];
};
static_assert(offsetof(ZoneReachability, PointerVectors) == 0x18);
static_assert(offsetof(ZoneReachability, Bits) == 0x120);
static_assert(offsetof(ZoneReachability, RecordVectors) == 0x200);
static_assert(sizeof(ZoneReachability) == 0x308);
// alBlob secondary base vtables and the trivial color member at +0x11c.
struct Blob {
    void* Vtable;
    std::uint8_t Pad08[8];
    void* LinkVtable;
    std::uint8_t Pad18[8];
    void* CullVtable;
};
static_assert(offsetof(Blob, Vtable) == 0);
static_assert(offsetof(Blob, LinkVtable) == 0x10);
static_assert(offsetof(Blob, CullVtable) == 0x20);
struct BlobRegistry { void** First; void** Last; };
static_assert(offsetof(BlobRegistry, First) == 0);
static_assert(offsetof(BlobRegistry, Last) == 8);

// alD3dEffectParam<VectorN>: shared metadata followed by N float bit patterns.
template <std::size_t N> struct EffectParam {
    void* Vtable;
    void* Parameter;
    std::uint32_t Type;
    std::uint8_t Pad14[4];
    std::uint32_t Value[N];
};
static_assert(offsetof(EffectParam<2>, Vtable) == 0);
static_assert(offsetof(EffectParam<2>, Parameter) == 8);
static_assert(offsetof(EffectParam<2>, Type) == 0x10);
static_assert(offsetof(EffectParam<2>, Value) == 0x18);
static_assert(offsetof(EffectParam<3>, Value) == 0x18);
static_assert(offsetof(EffectParam<4>, Value) == 0x18);
static_assert(sizeof(EffectParam<2>) == 0x20);
static_assert(sizeof(EffectParam<3>) == 0x28);
static_assert(sizeof(EffectParam<4>) == 0x28);
// alD3dIncludeHandler stores a NUL-terminated include prefix at +8.
// alD3dTexture owns two strings and a MultiLinkedListMember base.
struct D3dTexture {
    std::uint8_t Pad00[0x10];
    MultiLinkedListMember Links;
    game_stl::String Name;
    std::uint8_t Pad40[8];
    game_stl::String Path;
};
static_assert(offsetof(D3dTexture, Links) == 0x10);
static_assert(offsetof(D3dTexture, Name) == 0x20);
static_assert(offsetof(D3dTexture, Path) == 0x48);
struct ParticleDefinition { std::uint8_t Pad00[0x1107]; std::uint8_t DynamicBounds; };
static_assert(offsetof(ParticleDefinition, DynamicBounds) == 0x1107);
// alParticles switches between cached bounds and endpoint-derived bounds.
struct Particles {
    std::uint8_t Pad00[0x118];
    ParticleDefinition* Definition;
    std::uint8_t Pad120[0xa4];
    float Bounds[6];
    float Minimum[3];
    float Maximum[3];
};
static_assert(offsetof(Particles, Definition) == 0x118);
static_assert(offsetof(Particles, Bounds) == 0x1c4);
static_assert(offsetof(Particles, Minimum) == 0x1dc);
static_assert(offsetof(Particles, Maximum) == 0x1e8);
struct RenderMaterial { std::uint8_t Pad00[0x20]; std::uint32_t Mode; };
static_assert(offsetof(RenderMaterial, Mode) == 0x20);
struct MeshEntry { std::uint8_t Pad00[8]; RenderMaterial* Material; };
static_assert(offsetof(MeshEntry, Material) == 8);
static_assert(sizeof(MeshEntry) == 0x10);
// alRenderableMesh mode flag and counted array of material entries.
struct RenderableMesh {
    std::uint8_t Pad00[0x31];
    std::uint8_t Flags;
    std::uint8_t Pad32[0xbe];
    MeshEntry* Entries;
    std::int32_t Count;
};
static_assert(offsetof(RenderableMesh, Flags) == 0x31);
static_assert(offsetof(RenderableMesh, Entries) == 0xf0);
static_assert(offsetof(RenderableMesh, Count) == 0xf8);
// alTerrainDecal's secondary base, attachment, and five owned vectors.
struct TerrainDecal {
    void* Vtable;
    std::uint8_t Pad08[8];
    void* LinkVtable;
    std::uint8_t Pad18[8];
    void* Attachment;
    std::uint8_t Pad28[0x178];
    game_stl::Vector<Record12> VertexVectors[3];
    game_stl::Vector<void*> Pointers;
    game_stl::Vector<std::uint16_t> Indices;
};
static_assert(offsetof(TerrainDecal, Vtable) == 0);
static_assert(offsetof(TerrainDecal, LinkVtable) == 0x10);
static_assert(offsetof(TerrainDecal, Attachment) == 0x20);
static_assert(offsetof(TerrainDecal, VertexVectors) == 0x1a0);
static_assert(offsetof(TerrainDecal, Pointers) == 0x1e8);
static_assert(offsetof(TerrainDecal, Indices) == 0x200);
// std::codecvt<wchar_t,char,_Mbstatet> passes its _Cvtvec at +0x10 to CRT.
struct Codecvt { std::uint8_t Pad00[0x10]; std::uint8_t Conversion[0x20]; };
static_assert(offsetof(Codecvt, Conversion) == 0x10);

std::uint32_t Float_Bits(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}
float Float_From_Bits(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}
float Direction_Sine(float angle) {
    return (Float_Bits(angle) & 0x7f800000u) > 0x1d000000u
        ? foundation::Sine(angle) : angle;
}
float Direction_Cosine(float angle) {
    return (Float_Bits(angle) & 0x7f800000u) > 0x1d000000u
        ? foundation::Cosine(angle) : 1.0f;
}
}

namespace leaf {
void TransportLandingBehaviorClass_Remove_Object_LP(void* self, void* /*context*/, void* object) {
    auto* state = static_cast<LandingBehavior*>(self)->Object->Landing;
    if (state != nullptr && state->CurrentObject == object) state->CurrentObject = nullptr;
    // The original dereferences Landing even if the preceding null test failed.
    const std::int32_t count = state->Objects.ActiveCount;
    if (count <= 0) return;
    void** data = state->Objects.Vector;
    std::int32_t index = 0;
    while (data[index] != object) if (++index >= count) return;
    if (index < 0 || index >= count) return;
    const std::int32_t remaining = count - index - 1;
    if (remaining != 0) {
        if (state->Objects.IsAllocated) {
            std::memmove(data + index, data + index + 1, static_cast<std::size_t>(remaining) * 8);
        } else if (remaining > 0) {
            // index + 1 cannot wrap for an index strictly below signed count.
            for (std::int32_t i = 0; i < remaining; ++i)
                state->Objects.Vector[index + i] = state->Objects.Vector[index + i + 1];
        }
    }
    --state->Objects.ActiveCount;
}
REIMPL_REPLACE(0x140643730, leaf::TransportLandingBehaviorClass_Remove_Object_LP);

void TreeCullClass_Remove_Object_LP(void* self, void* object) {engine::graphics::Remove_Cull_Object(self,object);}

std::uint8_t UnitAnimationBlockStatus_Save_LP(void* self, void* context, void* writer) {
    auto* stream = static_cast<ChunkWriterClass*>(writer);
    std::uint8_t ok = stream->Begin_Chunk(0);
    ok &= Write_Chunk_With_Callback(self, context, writer);
    ok &= static_cast<std::uint8_t>(stream->End_Chunk());
    ok &= static_cast<std::uint8_t>(stream->Begin_Chunk(1));
    ok &= static_cast<std::uint8_t>(stream->Begin_Micro_Chunk(2));
    ok &= static_cast<std::uint8_t>(stream->Write(&static_cast<AnimationStatus*>(self)->Status, 4, nullptr));
    ok &= static_cast<std::uint8_t>(stream->End_Micro_Chunk());
    return static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(stream->End_Chunk()));
}
REIMPL_REPLACE(0x1406ae910, leaf::UnitAnimationBlockStatus_Save_LP);

std::uint32_t UnitAnimationBlockStatus_Load_LP(void* self, void* context, void* reader) {
    auto* stream = static_cast<ChunkReaderClass*>(reader);
    std::uint8_t ok = 1;
    while (stream->Open_Chunk()) {
        const std::uint32_t id = stream->Cur_Chunk_Id();
        if (id == 0) ok &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self, context, reader));
        else if (id == 1) {
            while (stream->Open_Micro_Chunk()) {
                if (stream->Cur_Micro_Chunk_Id() == 2)
                    stream->Read(&static_cast<AnimationStatus*>(self)->Status, 4, nullptr);
                else ok = 0;
                stream->Close_Micro_Chunk();
            }
        } else ok = 0;
        stream->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x1406ae9c0, leaf::UnitAnimationBlockStatus_Load_LP);

float* WalkLocomotorBehaviorClass_Select_Direction_LP(void* self, float* result, const float* angles, const float* direction) {
    const std::int32_t count = static_cast<WalkBehavior*>(self)->Object->Type->DirectionCount;
    // .rdata: pi (1408007dc), 2 (1408007d4), 360 (1408007f4).
    const float radians = (3.1415927410125732f * 2.0f) / 360.0f;
    if (count == 1) {
        const float angle = radians * angles[2];
        const float sine = Direction_Sine(angle);
        const float cosine = Direction_Cosine(angle);
        result[0] = cosine; result[1] = sine; result[2] = 0.0f;
    } else if (count <= 0) {
        result[0] = direction[0]; result[1] = direction[1]; result[2] = direction[2];
    } else {
        float heading = angles[2];
        float best = -1.0f; // .rdata 14080080c
        float x = direction[0], y = direction[1], z = direction[2];
        const float step = 360.0f / static_cast<float>(count);
        std::uint64_t remaining = static_cast<std::uint32_t>(count);
        do {
            const float angle = radians * heading;
            const float sine = Direction_Sine(angle);
            const float cosine = Direction_Cosine(angle);
            const float dot = direction[0] * cosine + direction[1] * sine;
            if (dot > best) { best = dot; x = cosine; y = sine; z = 0.0f; }
            heading += step;
        } while (--remaining != 0);
        result[0] = x; result[1] = y; result[2] = z;
    }
    return result;
}
REIMPL_REPLACE(0x14061e0f0, leaf::WalkLocomotorBehaviorClass_Select_Direction_LP);

void WaypointLineSubClass_Get_Bounds_LP(void* self, float* bounds) {
    if (bounds == nullptr) return;
    auto* line = static_cast<WaypointLine*>(self);
    const float x = line->Start[0] + line->End[0];
    bounds[0] = x;
    const float y = line->End[1] + line->Start[1];
    bounds[1] = y;
    const float z = line->End[2] + line->Start[2];
    bounds[0] = x * 0.5f; // .rdata 1408007c0
    bounds[1] = y * 0.5f; bounds[2] = z * 0.5f;
    bounds[3] = line->End[0] - line->Start[0];
    const float dy = line->End[1] - line->Start[1];
    bounds[4] = dy;
    bounds[5] = line->End[2] - line->Start[2];
    const float dz = bounds[5];
    bounds[3] = std::fabs(bounds[3]);
    bounds[4] = std::fabs(dy);
    bounds[5] = std::fabs(dz);
    const float hx = bounds[3] * 0.5f;
    const float hy = bounds[4] * 0.5f;
    bounds[3] = hx;
    const float hz = bounds[5] * 0.5f;
    bounds[4] = hy; bounds[5] = hz;
}
REIMPL_REPLACE(0x140428880, leaf::WaypointLineSubClass_Get_Bounds_LP);

void* ZoneReachabilityClass_Delete_LP(void* self, std::uint32_t flags) {
    auto* zone = static_cast<ZoneReachability*>(self);
    for (int i = 10; i >= 0; --i)
        if (zone->RecordVectors[i].First != nullptr) game_stl::Free_Storage(&zone->RecordVectors[i]);
    for (int i = 10; i >= 0; --i) clear_animation_auxiliary_storage(&zone->Bits[i]);
    for (int i = 10; i >= 0; --i)
        if (zone->PointerVectors[i].First != nullptr) game_stl::Free_Storage(&zone->PointerVectors[i]);
    RefCountClass base;
    *static_cast<void**>(self)=*reinterpret_cast<void**>(&base);
    if (flags & 1) game_stl::Game_Delete(self, 0x308);
    return self;
}
REIMPL_REPLACE(0x14073f470, leaf::ZoneReachabilityClass_Delete_LP);

void* alBlob_Delete_LP(void* self, std::uint32_t flags) {
    auto* blob = static_cast<Blob*>(self);
    engine::graphics::Install_Blob_Tables(self);
    auto* registry = engine::graphics::Blob_Queue<BlobRegistry>();
    std::uint32_t index = 0;
    if (registry->Last - registry->First != 0) {
        do { registry->First[index] = nullptr; ++index; }
        while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(registry->Last - registry->First));
    }
    registry->Last = registry->First;
    tiny::Do_Nothing(); // 1401f9440: trivial Color destructor at +0x11c.
    Destroy_Al_Renderable_LK(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x170);
    return self;
}
REIMPL_REPLACE(0x14013b6a0, leaf::alBlob_Delete_LP);


std::uint32_t alD3dIncludeHandler_Open_LP(void* self, std::uintptr_t /*kind*/, const char* name, const void* /*parent*/, void** data, std::uint32_t* bytes) {
    return engine::graphics::Open_Effect_Include(self,0,name,nullptr,data,bytes);
}




void alRenderableMesh_Set_Render_Mode_LP(void* self,std::uint8_t enabled){engine::graphics::Set_Renderable_Mesh_Mode(self,enabled);}

std::uint32_t alScene_Get_Bounds_LP(void* self, float* bounds) {
 return engine::graphics::Scene_Bounds(self,bounds);
}

void* alTerrainDecal_Delete_LP(void* self, std::uint32_t flags) {return engine::graphics::Delete_Terrain_Decal(self,flags);}
REIMPL_REPLACE(0x140152c20, leaf::alTerrainDecal_Delete_LP);

void* alTerrainShadowBlob_Delete_LP(void* self, std::uint32_t flags) {return engine::graphics::Delete_Terrain_Shadow(self,flags);}
// Native implementation registered by terrain_shadow.cpp.

std::uint32_t Codecvt_Wchar_In_LP(void* self, void* /*state*/, const char* first, const char* last, const char** next, wchar_t* output, wchar_t* output_last, wchar_t** output_next) {
    std::uint64_t local_state = 0;
    *next = first; *output_next = output;
    while (*next != last) {
        if (output == output_last) return 1;
        const std::int32_t count = reimpl::call<std::int32_t>(0x140740ccc, output, *next,
            static_cast<std::uint64_t>(last - *next), &local_state, &static_cast<Codecvt*>(self)->Conversion);
        if (count == -2) return 1;
        if (count == -1) return 2;
        *next += count == 0 ? 1 : count;
        ++*output_next;
        output = *output_next;
    }
    return 0;
}
REIMPL_REPLACE(0x1405823e0, leaf::Codecvt_Wchar_In_LP);

std::uint32_t Codecvt_Wchar_Length_LP(void* self, void* state, const char* first, const char* last, std::uint64_t limit) {
    const char* current = first;
    // The original uses the fifth parameter's home slot as a wchar scratch.
    wchar_t converted;
    while (limit != 0 && current != last) {
        const std::int32_t count = reimpl::call<std::int32_t>(0x140740ccc, &converted, current,
            static_cast<std::uint64_t>(last - current), state, &static_cast<Codecvt*>(self)->Conversion);
        if (count < 0) break;
        current += count == 0 ? 1 : static_cast<std::uint32_t>(count);
        --limit;
    }
    const std::int64_t bytes = current - first;
    return bytes > 0x7fffffff ? 0x7fffffffu : static_cast<std::uint32_t>(bytes);
}
REIMPL_REPLACE(0x140582600, leaf::Codecvt_Wchar_Length_LP);

std::uint32_t Codecvt_Wchar_Out_LP(void* self, void* state, const wchar_t* first, const wchar_t* last, const wchar_t** next, char* output, char* output_last, char** output_next) {
    *next = first; *output_next = output;
    while (*next != last && *output_next != output_last) {
        if (output_last - *output_next < 5) {
            const std::uint64_t saved = *static_cast<std::uint64_t*>(state);
            char temporary[8];
            const std::int32_t count = reimpl::call<std::int32_t>(0x140740c50, temporary, **next,
                state, &static_cast<Codecvt*>(self)->Conversion);
            if (count < 0) return 2;
            if (output_last - *output_next < count) {
                *static_cast<std::uint64_t*>(state) = saved;
                return *next != last ? 1u : 0u;
            }
            std::memmove(*output_next, temporary, static_cast<std::size_t>(count));
            ++*next; *output_next += count;
        } else {
            const std::int32_t count = reimpl::call<std::int32_t>(0x140740c50, *output_next, **next,
                state, &static_cast<Codecvt*>(self)->Conversion);
            if (count < 0) return 2;
            ++*next; *output_next += count;
        }
    }
    return *next != last ? 1u : 0u;
}
REIMPL_REPLACE(0x140582820, leaf::Codecvt_Wchar_Out_LP);
}
