#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/ui/render_pointer_vectors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/behaviors/perception_access.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/scene2d.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/ui/modal_state.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/custom_image.hpp"
#include "game/input/ime_reading.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/asset_loading.hpp"
#include "game/render/mesh_support.hpp"
#include "game/render/effect_records.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Indirect-call recovery group pa. Names describe behavior where originals are unknown.
#include "game/players/registry_access.hpp"
#include "leaf_api_pa.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
template<class F> F Slot(void* object, std::size_t slot) {
    return reinterpret_cast<F>((*static_cast<void***>(object))[slot]);
}
using RefFn = std::uint32_t (*)(void*);
using DeleteFn = void* (*)(void*, std::uint32_t);
using WordFn = std::uintptr_t (*)(void*);
// RefCountClass slots 0/1: 1401f92b0/1401f92c0, shared by al* resources.
std::uint32_t Release(void* object) { return Slot<RefFn>(object, 1)(object); }
std::uint32_t AddRef(void* object) { return Slot<RefFn>(object, 0)(object); }
void Heap_Free(void* memory) {
    auto heap = (*reimpl::at<HANDLE (WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
    (*reimpl::at<BOOL (WINAPI*)(HANDLE, DWORD, LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, memory);
}
DWORD Thread_Id() { return (*reimpl::at<DWORD (WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))(); }
bool Suppressed(DWORD id) {
    return id == *engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() != 0;
}
struct VectorHeader { void* VTable; void* Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(VectorHeader, Data, 8); FIELD(VectorHeader, Count, 0x10); FIELD(VectorHeader, Capacity, 0x14);
struct Reticle { void* Object; void* Rectangle; std::uint8_t Unknown10[0x10]; };
static_assert(sizeof(Reticle) == 0x20); FIELD(Reticle, Rectangle, 8);
// Reticles are TextureRectClass objects created by 14003ed90 -> 14025ff10.
struct ReticleOwner { std::uint8_t Unknown[0x868]; VectorHeader Reticles; std::uint8_t Active; std::uint8_t Pad[3]; std::uint32_t Target; };
FIELD(ReticleOwner, Reticles, 0x868); FIELD(ReticleOwner, Active, 0x880); FIELD(ReticleOwner, Target, 0x884);
struct RectangleRef { std::uint8_t Unknown[0x40]; void* RefVTable; };
FIELD(RectangleRef, RefVTable, 0x40);
struct ModeRender { std::uint8_t Unknown[0x18]; void* Systems; };
struct Systems { std::uint8_t Unknown[0x20]; void* Render; };
struct Renderer { std::uint8_t Unknown[0x48]; void* Lists; };
FIELD(ModeRender, Systems, 0x18); FIELD(Systems, Render, 0x20); FIELD(Renderer, Lists, 0x48);
struct GlobalRectangles { void** Items; std::int32_t Count; std::uint32_t Capacity; };
FIELD(GlobalRectangles, Items, 0); FIELD(GlobalRectangles, Count, 8); FIELD(GlobalRectangles, Capacity, 0xc);
// alEmitter collection, populated by 1401432b0 -> 14013b820 (RTTI alEmitter).
struct EmitterOwner { std::uint8_t Unknown[0x38]; VectorHeader Emitters; };
FIELD(EmitterOwner, Emitters, 0x38);
// alRenderableMesh::SubMesh: alD3dMesh and alD3dEffectInstance, 14014c970 -> 14013dfa0/14013e010.
struct SubMesh { void* Mesh; void* Material; };
FIELD(SubMesh, Mesh, 0); FIELD(SubMesh, Material, 8); static_assert(sizeof(SubMesh) == 0x10);
struct Particle { std::uint8_t Unknown[0x118]; void* Membership; };
FIELD(Particle, Membership, 0x118);
struct ParticleGroup { std::uint8_t Unknown[0xd0]; Particle** First; Particle** Last; void* Capacity; std::int32_t Index; };
FIELD(ParticleGroup, First, 0xd0); FIELD(ParticleGroup, Last, 0xd8); FIELD(ParticleGroup, Index, 0xe8);
struct Bounds { float Center[3]; float Extent[3]; };
FIELD(Bounds, Center, 0); FIELD(Bounds, Extent, 0xc); static_assert(sizeof(Bounds) == 0x18);
struct CullNode { void* Owner; void* Unknown08; CullNode* Next; };
FIELD(CullNode, Owner, 0); FIELD(CullNode, Next, 0x10);
struct ParticleFlags { std::uint8_t Unknown[0x30]; std::uint8_t Flags; };
FIELD(ParticleFlags, Flags, 0x30);
// alParticleGroup layout: 140170e10, 140173900 and assigned 1401737b0.
struct ParentGroup {
    std::uint8_t Unknown00[0x28]; CullNode* Nodes; std::uint8_t Flags; std::uint8_t Unknown31[0x67];
    Bounds Box; ParticleFlags* Type; std::uint8_t UnknownB8[0x18]; Particle** First; Particle** Last;
    std::uint8_t UnknownE0[0x110]; void* Parent; std::uint8_t Unknown1F8[0x18]; float Position[3];
    std::uint8_t Unknown21C[0x70]; Bounds CachedBox;
};
FIELD(ParentGroup, Nodes, 0x28); FIELD(ParentGroup, Flags, 0x30); FIELD(ParentGroup, Box, 0x98);
FIELD(ParentGroup, Type, 0xb0); FIELD(ParentGroup, First, 0xd0); FIELD(ParentGroup, Last, 0xd8);
FIELD(ParentGroup, Parent, 0x1f0); FIELD(ParentGroup, Position, 0x210); FIELD(ParentGroup, CachedBox, 0x28c);
struct Parameter { void* Unknown; void* Handle; std::uint32_t Hash; };
FIELD(Parameter, Handle, 8); FIELD(Parameter, Hash, 0x10);
struct EffectBindings { std::uint8_t Unknown[0x30]; void* Effect; Parameter** First; Parameter** Last; std::uint8_t Unknown48[0x10]; std::uint32_t Generation; };
FIELD(EffectBindings, Effect, 0x30); FIELD(EffectBindings, First, 0x38); FIELD(EffectBindings, Last, 0x40); FIELD(EffectBindings, Generation, 0x58);
struct EffectTex { void* Texture; game_stl::String Name; std::uint8_t Unknown[0x10]; };
static_assert(sizeof(EffectTex) == 0x38); FIELD(EffectTex, Texture, 0);
struct Effect {
    std::uint8_t Unknown00[0x70]; std::uint64_t Zero70; std::uint8_t Unknown78[0x2c]; std::uint32_t ZeroA4;
    std::uint64_t ZeroA8; std::uint8_t UnknownB0[8]; std::uint64_t ZeroB8; std::uint64_t Cache[5][3];
    std::uint8_t Unknown138[0x20]; EffectTex* Textures; std::int32_t Count; std::uint32_t Capacity;
};
FIELD(Effect, Zero70, 0x70); FIELD(Effect, ZeroA4, 0xa4); FIELD(Effect, ZeroA8, 0xa8);
FIELD(Effect, ZeroB8, 0xb8); FIELD(Effect, Cache, 0xc0); FIELD(Effect, Textures, 0x158); FIELD(Effect, Count, 0x160); FIELD(Effect, Capacity, 0x164);
struct Color { std::uint32_t Channels[4]; }; static_assert(sizeof(Color) == 0x10);
struct TextureRectangle { std::uint8_t Storage[0x90]; }; static_assert(sizeof(TextureRectangle) == 0x90);
// GUI texture control: TextureRectClass inline +98 and vector +138, built in 1401e9c40.
struct TextureControl { std::uint8_t Unknown[0x98]; std::uint8_t Rectangle[0x78]; void* Texture; std::uint8_t Unknown118[0x10]; Color Tint; TextureRectangle* First; TextureRectangle* Last; };
FIELD(TextureControl, Rectangle, 0x98); FIELD(TextureControl, Texture, 0x110); FIELD(TextureControl, Tint, 0x128);
FIELD(TextureControl, First, 0x138); FIELD(TextureControl, Last, 0x140);
struct ModeEntry { std::uint8_t Unknown[0x18]; void* Object; };
FIELD(ModeEntry, Object, 0x18);
struct ModeOwner { std::uint8_t Unknown[0x1c]; std::int32_t Kind; std::uint8_t Unknown20[0x18]; game::GameModeClass* Mode; std::uint8_t Unknown40[8]; ModeEntry** Items; std::int32_t Count; };
FIELD(ModeOwner, Kind, 0x1c); FIELD(ModeOwner, Mode, 0x38); FIELD(ModeOwner, Items, 0x48); FIELD(ModeOwner, Count, 0x50);
struct Object {
    void* VTable; std::uint8_t Unknown08[0x50]; std::int32_t OwnerId; std::uint8_t Unknown5C[0x1c]; float Position[3];
    std::uint8_t Unknown84[0x214]; void* Type; void* Model; std::uint8_t Unknown2A8[8]; Object* Linked;
    std::uint8_t Unknown2B8[0x7d]; std::uint8_t Valid335; std::uint8_t Valid336; std::uint8_t Unknown337[0xd]; std::uint8_t Obstacle;
    std::uint8_t Unknown345[3]; std::uint8_t Land;
};
FIELD(Object, OwnerId, 0x58); FIELD(Object, Position, 0x78); FIELD(Object, Type, 0x298); FIELD(Object, Model, 0x2a0);
FIELD(Object, Linked, 0x2b0); FIELD(Object, Valid335, 0x335); FIELD(Object, Valid336, 0x336); FIELD(Object, Obstacle, 0x344); FIELD(Object, Land, 0x348);
void* Query(void* object, std::int32_t id) {
    // GameObjectClass / IRootClass slot 2, 140395ac0: (this,int32)->pointer.
    return Slot<void* (*)(void*, std::int32_t)>(object, 2)(object, id);
}
struct OwnerRecord { std::uint8_t Unknown[0xc]; std::int32_t Index; }; FIELD(OwnerRecord, Index, 0xc);
struct RadarInfo { std::uint8_t Unknown[0x200]; void* Membership; }; FIELD(RadarInfo, Membership, 0x200);
struct RadarEntry { void* Model; std::uint32_t Unknown08; std::uint8_t Owned; std::uint8_t Unknown0D[3]; RadarInfo* Object; std::uint8_t Unknown18[8]; };
FIELD(RadarEntry, Model, 0); FIELD(RadarEntry, Owned, 0xc); FIELD(RadarEntry, Object, 0x10); static_assert(sizeof(RadarEntry) == 0x20);
struct RadarOwner { std::uint8_t Unknown[0x138]; void* Scene; std::uint8_t Unknown140[0x380]; RadarEntry** First; RadarEntry** Last; };
FIELD(RadarOwner, Scene, 0x138); FIELD(RadarOwner, First, 0x4c0); FIELD(RadarOwner, Last, 0x4c8);
struct ObjectVector { Object** First; Object** Last; }; FIELD(ObjectVector, First, 0); FIELD(ObjectVector, Last, 8);
// Modal UI animation; +38/+40/+48 are FillRectClass objects (14044ce30).
// Packed dword pairs retain the original unaligned qword stores.
#pragma pack(push, 4)
struct Modal {
    std::uint16_t Flags; std::uint8_t Flag02,Unknown03; std::uint64_t Zero04; std::uint32_t Zero0C;
    std::uint8_t Flag10,Unknown11[3]; std::uint64_t Zero14; std::uint32_t Time;
    std::uint16_t Flags20; std::uint8_t Active,Unknown23[5]; void* Lists; void* Unknown30;
    void* Background; void* FirstRect; void* SecondRect; std::uint64_t Zero50; std::uint32_t Zero58;
    std::uint64_t Zero5C; std::uint32_t Zero64; std::uint16_t Flags68; std::uint8_t Unknown6A[2]; std::int32_t Index;
    std::uint64_t Zero70,Zero78; std::uint32_t Zero80;
};
#pragma pack(pop)
FIELD(Modal, Flags, 0); FIELD(Modal, Flag02, 2); FIELD(Modal, Zero04, 4); FIELD(Modal, Zero0C, 0xc);
FIELD(Modal, Flag10, 0x10); FIELD(Modal, Zero14, 0x14); FIELD(Modal, Time, 0x1c); FIELD(Modal, Flags20, 0x20);
FIELD(Modal, Active, 0x22); FIELD(Modal, Lists, 0x28); FIELD(Modal, Unknown30, 0x30); FIELD(Modal, Background, 0x38);
FIELD(Modal, FirstRect, 0x40); FIELD(Modal, SecondRect, 0x48); FIELD(Modal, Zero50, 0x50); FIELD(Modal, Zero58, 0x58);
FIELD(Modal, Zero5C, 0x5c); FIELD(Modal, Zero64, 0x64); FIELD(Modal, Flags68, 0x68); FIELD(Modal, Index, 0x6c);
FIELD(Modal, Zero70, 0x70); FIELD(Modal, Zero78, 0x78); FIELD(Modal, Zero80, 0x80);
struct GridObject { std::uint8_t Unknown[0x10]; Object* ObjectPtr; }; FIELD(GridObject, ObjectPtr, 0x10);
struct GridNode { void* Unknown; GridNode* Next; void* Unknown10; GridObject* Value; };
FIELD(GridNode, Next, 8); FIELD(GridNode, Value, 0x18);
struct GridCell { void* Unknown; GridNode Sentinel; }; FIELD(GridCell, Sentinel, 8);
struct Grid { std::uint8_t Unknown[0x10]; GridCell** Cells; std::uint8_t Unknown18[0x98]; std::uint32_t Width; };
FIELD(Grid, Cells, 0x10); FIELD(Grid, Width, 0xb0);
struct Player { std::uint8_t Unknown[0x62]; std::uint8_t IgnoreGates; }; FIELD(Player, IgnoreGates, 0x62);
struct BuildTask { std::uint8_t Unknown[0x30]; void* RefVTable; }; FIELD(BuildTask, RefVTable, 0x30);
struct TaskNode { TaskNode* Next; void* Previous; void* Unknown10; BuildTask** First; BuildTask** Last; };
FIELD(TaskNode, Next, 0); FIELD(TaskNode, First, 0x18); FIELD(TaskNode, Last, 0x20);
struct TaskLists { void* Unknown; TaskNode* Head; }; FIELD(TaskLists, Head, 8);
struct TaskOwner { std::uint8_t Unknown[0x40]; TaskLists* Lists; }; FIELD(TaskOwner, Lists, 0x40);
#pragma pack(push, 4)
// ProjectileDataPackClass; +30 SplineClass and +48 alSplineRenderer assigned in 1404cceb0.
struct ProjectilePack {
    void* VTable; std::uint64_t Handle08; std::int32_t Index10; std::uint8_t Unknown14[4];
    std::uint64_t Handle18; std::int32_t Index20; std::uint64_t Values24; std::uint32_t Value2C;
    void* Spline; std::uint32_t Unknown38; std::uint32_t Position[3]; void* Renderer;
    std::uint8_t Active; std::uint8_t Unknown51[7]; std::uint64_t Target;
    std::uint8_t Unknown60[4]; std::uint64_t Values64; std::uint8_t Unknown6C[0x28];
    std::uint64_t Values94,Values9C,ValuesA4; std::uint8_t UnknownAC[4]; void* Link;
};
#pragma pack(pop)
FIELD(ProjectilePack, VTable, 0); FIELD(ProjectilePack, Handle08, 8); FIELD(ProjectilePack, Index10, 0x10);
FIELD(ProjectilePack, Handle18, 0x18); FIELD(ProjectilePack, Index20, 0x20); FIELD(ProjectilePack, Values24, 0x24);
FIELD(ProjectilePack, Value2C, 0x2c); FIELD(ProjectilePack, Spline, 0x30); FIELD(ProjectilePack, Position, 0x3c);
FIELD(ProjectilePack, Renderer, 0x48); FIELD(ProjectilePack, Active, 0x50); FIELD(ProjectilePack, Target, 0x58);
FIELD(ProjectilePack, Values64, 0x64); FIELD(ProjectilePack, Values94, 0x94); FIELD(ProjectilePack, Values9C, 0x9c);
FIELD(ProjectilePack, ValuesA4, 0xa4); FIELD(ProjectilePack, Link, 0xb0);
} // namespace

namespace leaf {
void Clear_Targeting_Reticles_PA(void* self) {
    auto* owner = static_cast<ReticleOwner*>(self);
    if (!owner->Active) return;
    for (std::int32_t i = 0; i < owner->Reticles.Count; ++i) {
        auto* records = static_cast<Reticle*>(owner->Reticles.Data);
        if (records[i].Rectangle) {
            auto* mode = *engine::modes::Manager_Field<ModeRender*,0x38>();
            auto* systems = static_cast<Systems*>(mode->Systems);
            auto* renderer = static_cast<Renderer*>(systems->Render);
            Remove_From_Six_Render_Lists_CE(renderer->Lists, records[i].Rectangle);
            records = static_cast<Reticle*>(owner->Reticles.Data);
            if (records[i].Rectangle) {
                auto* rectangle = static_cast<RectangleRef*>(records[i].Rectangle);
                // TextureRectClass secondary RefCountClass at +40, slot 1, 1401f92c0.
                Release(&rectangle->RefVTable);
                records[i].Rectangle = nullptr;
            }
        }
    }
    Tidy_Targeting_Reticles_OU(&owner->Reticles);
    owner->Active = 0;
    owner->Target = 0x3fffff;
}
REIMPL_REPLACE(0x14003f220, leaf::Clear_Targeting_Reticles_PA);

void Clear_Global_Texture_Rectangles_PA() {
    auto* vector = reinterpret_cast<GlobalRectangles*>(&engine::ui::Minimap_Marker_Vector().Vector);
    void** items = vector->Items;
    std::int32_t count = vector->Count;
    for (std::int32_t i = 0; i < count; ++i) {
        if (items[i]) {
            // TextureRectClass slot 0, 1401cb4a0; producer 1400f1230 -> 14025ff10.
            Slot<DeleteFn>(items[i], 0)(items[i], 1);
            count = vector->Count;
            items = vector->Items;
        }
    }
    if (items) engine::ui::Destroy_Minimap_Marker_Storage();
}
REIMPL_REPLACE(0x1400fca60, leaf::Clear_Global_Texture_Rectangles_PA);

std::uintptr_t Add_Unique_Emitter_PA(void* self, void* emitter) { return engine::graphics::Add_Unique_Asset_Emitter(self,emitter); }

void* Assign_SubMesh_PA(void* self, const void* source) { return engine::graphics::Assign_Submesh(self,source); }

bool alParticleGroup_Clear_PA(void* self, std::uint8_t detach) {
    if (Suppressed(Thread_Id())) return false;
    auto* group = static_cast<ParticleGroup*>(self);
    group->Index = -1;
    if (detach) {
        for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(group->Last - group->First); ++i) {
            Reset_State_And_Record_Indices_BV(group->First[i]);
            auto* particle = group->First[i];
            Attach_Render_Membership_ML(particle->Membership, particle);
        }
    }
    auto* first = group->First;
    auto* last = group->Last;
    for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(last - first); ++i) {
        // alParticleGroup's alRenderable children, slot 1, 1401f92c0.
        if (first[i]) { Release(first[i]); first[i] = nullptr; }
        first = group->First;
        last = group->Last;
    }
    if (first != last) {
        do { if (*first) Release(*first); ++first; } while (first != last);
        first = group->First;
    }
    group->Last = first;
    return true;
}
REIMPL_REPLACE(0x140172a60, leaf::alParticleGroup_Clear_PA);

std::uintptr_t alParticleGroup_Set_Parent_PA(void* self, void* parent) {
    const auto thread = Thread_Id();
    if (Suppressed(thread)) return thread;
    auto* group = static_cast<ParentGroup*>(self);
    group->Parent = parent;
    if (parent) {
        for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(group->Last - group->First); ++i)
            Inner_Mode3_Dispatch(group->First[i]);
    }
    alParticleGroup_Copy_Parent_Transform_OE(self);
    group->CachedBox.Center[0] = group->Position[0];
    group->CachedBox.Center[1] = group->Position[1];
    group->CachedBox.Center[2] = group->Position[2];
    group->Box.Center[0] = group->CachedBox.Center[0];
    group->Box.Center[1] = group->CachedBox.Center[1];
    group->Box.Center[2] = group->CachedBox.Center[2];
    group->Box.Extent[0] = group->CachedBox.Extent[0];
    group->Box.Extent[1] = group->CachedBox.Extent[1];
    group->Flags &= 0xef;
    group->Box.Extent[2] = group->CachedBox.Extent[2];
    std::uintptr_t result = reinterpret_cast<std::uintptr_t>(group->Type);
    if (group->Type && (group->Type->Flags & 0x40)) {
        result = Update_Renderable_Bounds_OW(self, nullptr);
        for (auto* node = group->Nodes; node; node = node->Next) {
            // CullSystemClass / TreeCullClass slot 4, 14020f0a0: (owner,node,bounds), residual RAX.
            using Update = std::uintptr_t (*)(void*, void*, const Bounds*);
            result = Slot<Update>(node->Owner, 4)(node->Owner, node, &group->Box);
        }
    }
    return result;
}
REIMPL_REPLACE(0x1401737b0, leaf::alParticleGroup_Set_Parent_PA);


void alD3dEffect_Clear_PA(void* self) {
    engine::graphics::Clear_Effect_Bindings(self);
}
REIMPL_REPLACE(0x1401b0540, leaf::alD3dEffect_Clear_PA);

std::uint32_t Reset_Extension_Callbacks_PA() {
    return engine::ime::Reset_Shared_Extensions();
}

void Clear_Texture_Control_Tint_PA(void* self) {
    engine::ui::Clear_Custom_Image_Tint(self);
}
REIMPL_REPLACE(0x1401eaf00, leaf::Clear_Texture_Control_Tint_PA);




bool Can_Use_Selection_On_Target_PA(void*, void* source, void* target) {
    auto* object = static_cast<Object*>(source);
    auto* other = static_cast<Object*>(target);
    if (!object || !other || object->Valid336 == 0xff) return false;
    if (object->Linked && object->Linked->Valid335 != 0xff && object->Linked == other) return false;
    void* selection = Query(object, 4);
    if (!selection || !Selection_Matches_Masks_OW(selection, object)) return false;
    if (!static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(other->Type, other))) return false;
    void* player = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->OwnerId);
    if (!player) return false;
    auto* owner = static_cast<OwnerRecord*>(Get_Cached_Owner_Value_KR(other));
    if (Flag_Table_Is_Clear(player, owner->Index)) return false;
    return Any_Contained_Type_Matches_CR(selection, object, other) != true;
}
REIMPL_REPLACE(0x1402e6020, leaf::Can_Use_Selection_On_Target_PA);

void* Clear_Radar_Entries_PA(void* self) {
    auto* owner = static_cast<RadarOwner*>(self);
    for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(owner->Last - owner->First); ++i) {
        auto* entry = owner->First[i];
        if(!entry)continue; // a prior partial cleanup may have completed this slot
        if (entry->Model) {
            // alSimpleScene slot 22, 1401b3540; capture vptr before hierarchy lookup.
            auto remove = Slot<std::uintptr_t (*)(void*, void*)>(owner->Scene, 22);
            auto* hierarchy = game::Get_Hierarchy_Model(entry->Model);
            remove(owner->Scene, hierarchy);
        }
        entry = owner->First[i];
        if (entry->Owned && entry->Object && entry->Object->Membership)
            reimpl::original<void (*)(void*, void*)>(0x140532b50)(entry->Object->Membership, nullptr);
        entry = owner->First[i];
        if (entry->Model) { Release(entry->Model); entry->Model = nullptr; }
        entry = owner->First[i];
        if (entry) {
            if (entry->Model) { Release(entry->Model); entry->Model = nullptr; }
            entry->Object = nullptr;
            game_stl::Game_Delete(entry,0x20);
        }
        owner->First[i] = nullptr;
    }
    owner->Last = owner->First;
    return owner->First;
}
REIMPL_REPLACE(0x1403567c0, leaf::Clear_Radar_Entries_PA);

void* GameObject_Get_Bounds_PA(void* self) {
    auto* object = static_cast<Object*>(self);
    void* path = Query(object, 0x16);
    if (path) return Object_Bounds_Or_Zero_CR(path);
    auto* result = reinterpret_cast<Bounds*>(gameobject::Bounds_Scratch());
    if (object->Model) { ModelClass_World_Bounds_OV(object->Model, result); return result; }
    // .rdata 1408007b4=0.1f, 1408007c0=0.5f; retain rounding order.
    const float x = object->Position[0], y = object->Position[1], z = object->Position[2];
    const float x1 = x + 0.1f, y1 = y + 0.1f, z1 = z + 0.1f;
    result->Extent[0] = std::fabs(x1 - x);
    result->Extent[1] = std::fabs(y1 - y);
    result->Center[2] = (z + z1) * 0.5f;
    result->Extent[2] = std::fabs(z1 - z);
    result->Center[1] = (y + y1) * 0.5f;
    result->Extent[0] *= 0.5f;
    result->Extent[2] *= 0.5f;
    result->Center[0] = (x1 + x) * 0.5f;
    result->Extent[1] *= 0.5f;
    return result;
}
REIMPL_REPLACE(0x1403982b0, leaf::GameObject_Get_Bounds_PA);

float Sum_Object_Footprints_PA(void* self) {
    auto* vector = static_cast<ObjectVector*>(self);
    float sum = 0;
    if (static_cast<std::uint32_t>(vector->Last - vector->First) == 0) return sum;
    std::uint32_t i = 0;
    do {
        auto* object = static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(vector->Last - vector->First) ? vector->First[i] : nullptr;
        void* locomotor = Query(object, 1);
        // LocomotorBehaviorClass slot 70: bool; 14013b7d0 (false), LandTeamContainer 14017dc70 (true).
        if (object->Land != 0xff && !Slot<bool (*)(void*)>(locomotor, 70)(locomotor)) {
            const float radius = (Path_Bounding_Radius_KY(Query(object, 0x16)) * 2.0f) / 20.0f;
            sum += radius * radius;
        } else {
            float width, height;
            collision::Collision_Object_Dimensions(object, &width, &height);
            const auto extra = ::tiny::Get_Float_Field<0x16d4>(object->Type);
            const auto a = ((width * 2.0f) / 20.0f) + extra;
            const auto b = ((height * 2.0f) / 20.0f) + extra;
            sum += a * b;
        }
        ++i;
    } while (i < static_cast<std::uint32_t>(vector->Last - vector->First));
    return sum;
}
REIMPL_REPLACE(0x14041b4a0, leaf::Sum_Object_Footprints_PA);

void Restart_Modal_Rectangles_PA(void* self) {
    auto* modal = static_cast<Modal*>(self);
    if (!(modal->Flags & 0xff)) return;
    modal->Flags20 &= 0xff00;
    Remove_From_Six_Render_Lists_CE(modal->Lists, modal->FirstRect);
    Remove_From_Six_Render_Lists_CE(modal->Lists, modal->SecondRect);
    modal->Active = 0;
    // FillRectClass slots 4/2: 140268350/140268330, (this,float,float), residual RAX.
    using SetPair = std::uintptr_t (*)(void*, float, float);
    Slot<SetPair>(modal->FirstRect, 4)(modal->FirstRect, 1.0f, 0.0f);
    Slot<SetPair>(modal->SecondRect, 4)(modal->SecondRect, 1.0f, 0.0f);
    Slot<SetPair>(modal->FirstRect, 2)(modal->FirstRect, 0.0f, 0.0f);
    Slot<SetPair>(modal->SecondRect, 2)(modal->SecondRect, 0.0f, 1.0f);
    foundation::append_trivial_vector(&static_cast<engine::graphics::Scene2D*>(modal->Lists)->Layers[2],modal->FirstRect);
    std::memcpy(static_cast<unsigned char*>(modal->FirstRect)+0x38,&modal->Lists,sizeof(void*));
    foundation::append_trivial_vector(&static_cast<engine::graphics::Scene2D*>(modal->Lists)->Layers[2],modal->SecondRect);
    std::memcpy(static_cast<unsigned char*>(modal->SecondRect)+0x38,&modal->Lists,sizeof(void*));
    modal->Active = 1;
    Set_Modal_Suspension_CA(self, false);
    modal->Time = 0;
}
REIMPL_REPLACE(0x14044cb60, leaf::Restart_Modal_Rectangles_PA);

std::uint32_t Reset_Modal_Rectangles_PA(void* self) {
    auto* modal = static_cast<Modal*>(self);
    if(self==engine::ui::Modal_State())engine::ui::Bind_UI_Modal_Borrower(nullptr,nullptr);
    if (modal->Lists) {
        // FillRectClass slot 0, 1402682c0, scalar deleting destructor.
        if (modal->Background) {
            Remove_From_Six_Render_Lists_CE(modal->Lists, modal->Background);
            if (modal->Background) Slot<DeleteFn>(modal->Background, 0)(modal->Background, 1);
        }
        if (modal->FirstRect) {
            Remove_From_Six_Render_Lists_CE(modal->Lists, modal->FirstRect);
            if (modal->FirstRect) Slot<DeleteFn>(modal->FirstRect, 0)(modal->FirstRect, 1);
        }
        if (modal->SecondRect) {
            Remove_From_Six_Render_Lists_CE(modal->Lists, modal->SecondRect);
            if (modal->SecondRect) Slot<DeleteFn>(modal->SecondRect, 0)(modal->SecondRect, 1);
        }
    }
    modal->Flags = 0x100; modal->Zero04 = 0; modal->Flag02 = 0; modal->Flags20 = 0;
    modal->Zero14 = 0; modal->Active = 0; modal->Flags68 = 0;
    modal->Zero5C = 0; modal->Zero64 = 0; modal->Zero80 = 0; modal->Zero70 = 0; modal->Zero78 = 0;
    modal->Zero50 = 0; modal->Zero58 = 0; modal->Flag10 = 0;
    modal->Lists = nullptr; modal->Unknown30 = nullptr; modal->Background = nullptr;
    modal->FirstRect = nullptr; modal->SecondRect = nullptr; modal->Zero0C = 0; modal->Index = -1;
    return 0;
}
REIMPL_REPLACE(0x14044cfc0, leaf::Reset_Modal_Rectangles_PA);

void Remove_Build_Task_From_Lists_PA(void* self, void* task) {
    auto* owner = static_cast<TaskOwner*>(self);
    auto* match = static_cast<BuildTask*>(task);
    for (auto* node = owner->Lists->Head->Next; node != owner->Lists->Head; node = node->Next) {
        auto* first = node->First;
        auto* end = node->Last;
        while (first != end && *first != match) ++first;
        if (first == end) continue;
        for (auto* scan = first + 1; scan != end; ++scan) {
            auto* value = *scan;
            if (value == match) continue;
            if (*first != value) {
                // AIBuildTaskClass +30 vtable 1408b3ba8, slots 0/1: 1401f92b0/1401f92c0.
                if (*first) { Release(&(*first)->RefVTable); value = *scan; }
                *first = value;
                if (value) AddRef(&value->RefVTable);
            }
            ++first;
        }
        if (first != end) {
            auto* new_end = reimpl::original<BuildTask** (*)(BuildTask**, BuildTask**, BuildTask**)>(0x1404d10f0)(end, node->Last, first);
            auto* last = node->Last;
            for (auto* scan = new_end; scan != last; ++scan) if (*scan) Release(&(*scan)->RefVTable);
            node->Last = new_end;
        }
    }
}
REIMPL_REPLACE(0x1404d4ee0, leaf::Remove_Build_Task_From_Lists_PA);

std::uintptr_t ProjectileDataPackClass_Reset_PA(void* self) {
    auto* pack = static_cast<ProjectilePack*>(self);
    pack->Index20 = -1; pack->Handle18 = 0;
    leaf::Install_Projectile_Data_Table(pack);
    auto result = reinterpret_cast<std::uintptr_t>(leaf::Projectile_Data_Table());
    pack->Values9C = 0; pack->ValuesA4 = 0; pack->Target = 0x3fffff;
    pack->Handle08 = 0; pack->Index10 = -1; pack->Values94 = 0;
    // SplineClass / alSplineRenderer primary slot 1: 1401f92c0, uint32 Release.
    if (pack->Spline) { result = Release(pack->Spline); pack->Spline = nullptr; }
    pack->Position[0] = 0xdd5e0b6b; pack->Position[1] = 0xdd5e0b6b; pack->Position[2] = 0xdd5e0b6b;
    if (pack->Renderer) { result = Release(pack->Renderer); pack->Renderer = nullptr; }
    pack->Active = 0; pack->Values64 = 0; pack->Values24 = 0; pack->Value2C = 0; pack->Link = nullptr;
    // The original repeats these releases after clearing other members.
    if (pack->Renderer) result = Release(pack->Renderer);
    if (pack->Spline) result = Release(pack->Spline);
    return result;
}
REIMPL_REPLACE(0x14055b570, leaf::ProjectileDataPackClass_Reset_PA);

bool Grid_Cell_Has_Disallowed_Obstacle_PA(void* self, std::int32_t x, std::int32_t y, void* player) {
    auto* policy = static_cast<Player*>(player);
    if (!policy->IgnoreGates) {
        auto* mode = game::Active_Game_Mode();
        auto kind = mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
        mode = game::Active_Game_Mode();
        if (kind == 2 && !engine::config::AI_Uses_Fog_Of_War(2)) return true;
        kind = mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
        if (kind == 1 && !engine::config::AI_Uses_Fog_Of_War(1)) return true;
    }
    auto* grid = static_cast<Grid*>(self);
    const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(y) * grid->Width + static_cast<std::uint32_t>(x));
    auto* sentinel = &grid->Cells[index]->Sentinel;
    for (auto* node = sentinel->Next; node != sentinel; node = node->Next) {
        auto* object = node->Value->ObjectPtr;
        if (object->Obstacle != 0xff) {
            auto* obstacle = Query(object, 0x12);
            const auto allowed = engine::behaviors::Byte_Table_Lookup_Or_One(obstacle, player);
            if (static_cast<std::uint8_t>(allowed) == 0) return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140656fe0, leaf::Grid_Cell_Has_Disallowed_Obstacle_PA);
} // namespace leaf
