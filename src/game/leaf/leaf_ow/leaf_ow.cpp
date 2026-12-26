#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/modes/space_entry_formations.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_jc/owner_kind_query.hpp"
#include "game/statics/planetary_type.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/config/production.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/render/texture_rect.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/anim/animated_pose.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/memory_usage.hpp"
#include "game/render/device_state.hpp"
// Indirect-call retry group ow. Descriptive names where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/anim/animation_math.hpp"
#include "game/statics/msvc_stl.hpp"
#include <d3d9.h>
#include <emmintrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
// GameObjectClass primary IRootClass slot 2 = 140395ac0, (this,int32)->interface.
void* Interface(void* object, std::int32_t id) {
    return Slot<void* (*)(void*, std::int32_t)>(object, 2)(object, id);
}
// alRenderable type chain: slot 4 = 13b810, mesh 14e0f0, plane 7dffd0.
struct TypeChain { void* Name; TypeChain* Parent; };
FIELD(TypeChain, Parent, 8);
struct RenderChild {
    void* VTable; std::uint8_t Pad08[0x28]; std::uint8_t Flags, Flags31;
    std::uint8_t Pad32[0x92]; std::int32_t Variant;
    std::uint8_t PadC8[0x54]; std::int32_t Lod;
};
FIELD(RenderChild, Flags, 0x30); FIELD(RenderChild, Flags31, 0x31);
FIELD(RenderChild, Variant, 0xc4); FIELD(RenderChild, Lod, 0x11c);
struct RenderChildEntry { std::uint64_t Key; RenderChild* Child; };
static_assert(sizeof(RenderChildEntry) == 0x10); FIELD(RenderChildEntry, Child, 8);
// alHModel: child entries +f0; visibility state +198..1a8 (12e620).
struct RenderModel {
    std::uint8_t Pad00[0xc4]; std::int32_t Variant; std::uint8_t PadC8[0x28];
    game_stl::Vector<RenderChildEntry> Children; std::uint8_t Pad108[0x90];
    std::uint8_t LodEnabled; std::uint8_t Pad199[3]; float ScreenScale, LodScale, LastLod;
    std::int32_t LastVariant;
};
FIELD(RenderModel, Variant, 0xc4); FIELD(RenderModel, Children, 0xf0);
FIELD(RenderModel, LodEnabled, 0x198); FIELD(RenderModel, ScreenScale, 0x19c);
FIELD(RenderModel, LodScale, 0x1a0); FIELD(RenderModel, LastLod, 0x1a4);
FIELD(RenderModel, LastVariant, 0x1a8);
bool Is_Mesh(RenderChild* child) {
    if (!child) return false;
    for (auto* p = Slot<TypeChain* (*)(void*)>(child, 4)(child); p; p = p->Parent)
        if (p == engine::graphics::Mesh_Type<TypeChain>()) return true;
    return false;
}
// alD3dTexture2D fields initialized by 185d30 and 18d520.
struct Texture2D {
    void* VTable; std::uint8_t Pad08[8]; void* MemberVTable;
    std::uint8_t Pad18[0x60]; IDirect3DTexture9* Texture; std::uint8_t Flag;
};
FIELD(Texture2D, VTable, 0); FIELD(Texture2D, MemberVTable, 0x10);
FIELD(Texture2D, Texture, 0x78); FIELD(Texture2D, Flag, 0x80);
struct ContextLink { std::uint8_t Pad00[0x28]; ContextLink* Parent; };
FIELD(ContextLink, Parent, 0x28);
struct CandidateOwner { std::uint8_t Pad00[0x38]; ContextLink* Context; };
FIELD(CandidateOwner, Context, 0x38);
struct ObjectList { void* VTable; void** Items; std::int32_t Count; std::uint32_t Capacity; };
FIELD(ObjectList, Items, 8); FIELD(ObjectList, Count, 0x10); FIELD(ObjectList, Capacity, 0x14);
static_assert(sizeof(ObjectList) == 0x18);
// GameObjectClass: type +298, containing object +2b0, behavior ids +333.
struct Object {
    void* VTable; std::uint8_t Pad08[0x20]; void* CullVTable; std::uint64_t CullData;
    std::uint8_t Pad38[0x20]; std::int32_t Owner; std::uint8_t Pad5C[0x64];
    struct Fleet* FleetData; std::uint8_t PadC8[0x48]; struct Team* TeamData;
    std::uint8_t Pad118[0x180]; void* Type; std::uint8_t Pad2A0[0x10]; Object* Container;
    std::uint8_t Pad2B8[0x7d]; std::int8_t FleetId; std::uint8_t Pad336;
    std::int8_t TransportId; std::uint8_t Pad338[0x10]; std::int8_t TeamId;
};
FIELD(Object, CullVTable, 0x28); FIELD(Object, Owner, 0x58); FIELD(Object, FleetData, 0xc0);
FIELD(Object, TeamData, 0x110); FIELD(Object, Type, 0x298); FIELD(Object, Container, 0x2b0);
FIELD(Object, FleetId, 0x335); FIELD(Object, TransportId, 0x337); FIELD(Object, TeamId, 0x348);
struct Fleet { std::uint8_t Pad00[0x18]; std::int32_t Count; };
FIELD(Fleet, Count, 0x18);
struct Team { std::uint8_t Pad00[0x10]; Object** Items; std::int32_t Count; };
FIELD(Team, Items, 0x10); FIELD(Team, Count, 0x18);
struct Bounds { float Center[3]; float Extent[3]; };
static_assert(sizeof(Bounds) == 0x18);
// GameObjectClass CullObjectClass subobject slot 1 -> 395c00 -> 3982b0, returns bounds.
Bounds* Object_Bounds(Object* object) {
    auto* cull = &object->CullVTable;
    return Slot<Bounds* (*)(void*)>(cull, 1)(cull);
}
struct SquadList { void* VTable; Object** Items; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(SquadList) == 0x18);
FIELD(SquadList, Items, 8); FIELD(SquadList, Count, 0x10);
struct SquadOwner { std::uint8_t Pad00[0x30]; SquadList Lists[1]; };
FIELD(SquadOwner, Lists, 0x30);
// InstantiatedGoalClass, primary RefCountClass slots 0/1 = 1f92b0/1f92c0.
struct GoalNode { GoalNode* Next; GoalNode* Prev; std::int32_t Key; std::uint32_t Pad14; game_stl::Vector<void*>* Goals; };
FIELD(GoalNode, Next, 0); FIELD(GoalNode, Prev, 8); FIELD(GoalNode, Key, 0x10); FIELD(GoalNode, Goals, 0x18);
struct GoalBucket { GoalNode* First; GoalNode* Last; };
static_assert(sizeof(GoalBucket) == 0x10);
struct GoalOwner {
    std::uint8_t Pad00[0x48]; GoalNode* Head; std::uint64_t Size; GoalBucket* Buckets;
    std::uint8_t Pad60[0x10]; std::uint64_t Mask;
};
FIELD(GoalOwner, Head, 0x48); FIELD(GoalOwner, Buckets, 0x58); FIELD(GoalOwner, Mask, 0x70);
// TextureRectClass: RefCountClass subobject +40, name +50, resource +78.
struct TextureRect {
    std::uint8_t Base[0x40]; void* RefVTable; std::uint32_t RefCount; std::uint8_t Pad4C[4];
    game_stl::String Name; std::uint8_t Reload; std::uint8_t Pad71[7]; void* Texture;
    float U0, V0, U1, V1;
};
FIELD(TextureRect, RefVTable, 0x40); FIELD(TextureRect, RefCount, 0x48);
FIELD(TextureRect, Name, 0x50); FIELD(TextureRect, Reload, 0x70); FIELD(TextureRect, Texture, 0x78);
FIELD(TextureRect, U0, 0x80); FIELD(TextureRect, V0, 0x84); FIELD(TextureRect, U1, 0x88); FIELD(TextureRect, V1, 0x8c);
struct InspectTree { void* Head; std::uint64_t Size; };
static_assert(sizeof(InspectTree) == 0x10);
// GUI inspection record, TextureClass created by 10ab40 -> 271bb0.
struct InspectRecord {
    void* Object; game_stl::WString Name; void* Texture; std::uint32_t Values[5]; std::uint8_t Pad44[4];
    game_stl::String Text; std::uint32_t Value68; std::uint8_t Pad6C[4]; game_stl::String Text70;
    std::uint32_t Value90; std::uint8_t Pad94[4]; game_stl::String Text98;
    std::uint32_t ValueB8; std::uint8_t PadBC[4]; game_stl::Vector<void*> Pointers;
    game_stl::Vector<game_stl::String> TextVectors[2]; InspectTree Trees[4];
    game_stl::Vector<std::uint64_t> PairVector;
    game_stl::Vector<InspectTree> TailVectors[3];
};
FIELD(InspectRecord, Object, 0); FIELD(InspectRecord, Name, 8); FIELD(InspectRecord, Texture, 0x28);
FIELD(InspectRecord, Values, 0x30); FIELD(InspectRecord, Text, 0x48); FIELD(InspectRecord, Value68, 0x68);
FIELD(InspectRecord, Text70, 0x70); FIELD(InspectRecord, Value90, 0x90); FIELD(InspectRecord, Text98, 0x98);
FIELD(InspectRecord, ValueB8, 0xb8); FIELD(InspectRecord, Pointers, 0xc0); FIELD(InspectRecord, TextVectors, 0xd8);
FIELD(InspectRecord, Trees, 0x108); FIELD(InspectRecord, PairVector, 0x148); FIELD(InspectRecord, TailVectors, 0x160);
static_assert(sizeof(InspectRecord) == 0x1a8);
template<class T> void Take_Vector(game_stl::Vector<T>& to, game_stl::Vector<T>& from) {
    to.First = from.First; to.Last = from.Last; to.End = from.End;
    from.First = nullptr; from.Last = nullptr; from.End = nullptr;
}
// alRenderable: parent +b0, dirty world bounds bit 0x10, bounds +98.
struct Renderable {
    void* VTable; std::uint8_t Pad08[0x28]; std::uint8_t Flags;
    std::uint8_t Pad31[0x67]; Bounds WorldBounds; void* Parent;
};
FIELD(Renderable, VTable, 0); FIELD(Renderable, Flags, 0x30); FIELD(Renderable, WorldBounds, 0x98); FIELD(Renderable, Parent, 0xb0);
struct SpeedOwner { std::uint8_t Pad00[0x38]; std::int32_t PathId; };
FIELD(SpeedOwner, PathId, 0x38);
struct SpeedObject {
    std::uint8_t Pad00[0xa8]; void* LocomotorData;
    std::uint8_t PadB0[0x1e8]; void* Type;
};
FIELD(SpeedObject, LocomotorData, 0xa8); FIELD(SpeedObject, Type, 0x298);
struct PathPoint { float Position[3]; std::uint8_t Pad0C[0x28]; };
static_assert(sizeof(PathPoint) == 0x34);
struct Path { std::uint8_t Pad00[0x18]; game_stl::Vector<PathPoint> Points; };
FIELD(Path, Points, 0x18);
struct PopulationNode {
    PopulationNode* Next; PopulationNode* Prev; std::uint64_t Unknown;
    MultiLinkedListMember* Member;
};
FIELD(PopulationNode, Next, 0); FIELD(PopulationNode, Prev, 8); FIELD(PopulationNode, Member, 0x18);
struct PopulationEntry { std::uint64_t Unknown; PopulationNode Head; std::uint8_t Pad28[0x20]; };
FIELD(PopulationEntry, Head, 8); static_assert(sizeof(PopulationEntry) == 0x48);
// GameObjectManagerClass: game mode +20, per-player intrusive object lists +c8.
struct PopulationOwner { std::uint8_t Pad00[0x20]; void* Mode; std::uint8_t Pad28[0xa0]; PopulationEntry* Players; };
FIELD(PopulationOwner, Mode, 0x20); FIELD(PopulationOwner, Players, 0xc8);
struct PopulationFaction { std::uint8_t Pad00[0x2ee8]; std::int32_t BasePopulation; };
FIELD(PopulationFaction, BasePopulation, 0x2ee8);
struct PopulationPlayer {
    std::uint8_t Pad00[0x4c]; std::int32_t Index; std::uint8_t Pad50[0x12]; std::uint8_t Special;
    std::uint8_t Pad63[5]; PopulationFaction* Faction;
};
FIELD(PopulationPlayer, Index, 0x4c); FIELD(PopulationPlayer, Special, 0x62); FIELD(PopulationPlayer, Faction, 0x68);
struct PopulationType { std::uint8_t Pad00[0x2120]; std::int32_t Population; };
FIELD(PopulationType, Population, 0x2120);
struct PopulationObject {
    std::uint8_t Pad00[0x298]; PopulationType* Type; std::uint8_t Pad2A0[0x10]; PopulationObject* Container;
    std::uint8_t Pad2B8[0x7d]; std::int8_t FleetId; std::uint8_t Pad336[0x6a]; std::uint8_t Flags;
};
FIELD(PopulationObject, Type, 0x298); FIELD(PopulationObject, Container, 0x2b0);
FIELD(PopulationObject, FleetId, 0x335); FIELD(PopulationObject, Flags, 0x3a0);
PopulationObject* Population_Object(PopulationNode* node) {
    // Intrusive nodes store the MultiLinkedListMember base, not the complete object.
    return static_cast<PopulationObject*>(static_cast<void*>(node->Member ? static_cast<GameObjectClass*>(node->Member) : nullptr));
}
PopulationPlayer* Player_Record(std::int32_t id) {
    return static_cast<PopulationPlayer*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), id));
}
std::int32_t Player_Count() {
    const auto* table = ::players::Primary_Field<game_stl::Vector<void*>>();
    return static_cast<std::int32_t>(table->Last - table->First);
}
float Pixel_Round(float value) {
    // cvttss2si sentinel leaves NaN/overflow unchanged; otherwise floor the shifted value.
    const int integral = _mm_cvttss_si32(_mm_set_ss(value));
    if (integral != INT32_MIN && static_cast<float>(integral) != value)
        return static_cast<float>(integral - (std::signbit(value) ? 1 : 0));
    return value;
}
#undef FIELD
}

namespace leaf {
std::uint32_t Update_Model_Child_Visibility_OW(void* self, std::uint8_t force) {return engine::graphics::Update_Hierarchy_Visibility(self,force);}



bool Linked_Container_Handled_OW(void* self, void* object) {
    auto* owner = static_cast<CandidateOwner*>(self); auto* original = static_cast<Object*>(object);
    if (!Interface(original, 5)) return true;
    auto* parent = original->Container;
    if (!parent || !Interface(parent, 4)) return true;
    parent = parent->Container;
    if (!parent) return true;
    auto* fleet = Interface(parent, 3);
    if (fleet && (!Child_Id_Lookup_Then_Flag_Clear(parent, owner->Context->Parent->Parent->Parent, 1) ||
        Count_Entries_Without_Flag2_Entry(fleet, parent) >= *engine::config::Game_Constants_Field<std::int32_t,0x10c8>() ||
        !(Flag_B9_Or_Linked_2C8_Entry(parent->Type, parent) & 0xff))) return Candidate_Already_Handled_NF(self, object);
    auto* list = static_cast<ObjectList*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(parent));
    if (!list) return true;
    auto* context = owner->Context->Parent->Parent->Parent;
    for (std::int32_t i = 0; i < list->Count; ++i)
        if (list->Items[i] && !Child_Id_Lookup_Then_Flag_Clear(list->Items[i], context, 0)) return Candidate_Already_Handled_NF(self, object);
    return true;
}
REIMPL_REPLACE(0x1406902b0, leaf::Linked_Container_Handled_OW);

void Clear_Goal_Type_OW(void* self, std::uint32_t type) {
    auto* owner = static_cast<GoalOwner*>(self);
    const std::uint32_t seed = (type ^ 0xdeadbeef) & 0x7fffffff;
    auto hash = static_cast<std::int32_t>((seed % 0x1f31d) * 0x41a7 - (seed / 0x1f31d) * 0xb14);
    if (hash < 0) hash = static_cast<std::int32_t>(static_cast<std::uint32_t>(hash) + 0x7fffffff);
    auto& bucket = owner->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash)) & owner->Mask];
    auto* node = bucket.Last;
    if (node == owner->Head) return;
    const auto key = static_cast<std::int32_t>(type);
    while (key < node->Key) { if (node == bucket.First) return; node = node->Prev; }
    if (node->Key < key) return;
    if (!node) node = owner->Head;
    if (node == owner->Head || !node->Goals) return;
    auto* goals = node->Goals;
    if (goals->Last == goals->First) return;
    for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(goals->Last - goals->First); ++i) {
        void* goal = goals->First[i]; void* reference = goal;
        if (goal) Slot<std::uint32_t (*)(void*)>(goal, 0)(goal);
        Remove_Instantiated_Goal_OK(self, &reference);
        if (goal) Slot<std::uint32_t (*)(void*)>(goal, 1)(goal);
    }
    auto* first = goals->First; auto* last = goals->Last;
    for (auto* p = first; p != last; ++p) if (*p) Slot<std::uint32_t (*)(void*)>(*p, 1)(*p);
    if (first != last) goals->Last = goals->First;
}
REIMPL_REPLACE(0x1407218c0, leaf::Clear_Goal_Type_OW);

std::uint32_t Selection_Matches_Masks_OW(void* behavior, void* object) {
    auto* fleet = static_cast<GameObjectClass*>(object);
    if (!fleet || !fleet->FleetData) return 0;
    // The fleet and the galactic UI apply the same raid limits to direct
    // members. The predicate only reads the vector and inspects transport cargo.
    return Selection_Matches_Category_Limits_MJ(behavior, &fleet->FleetData->Objects);
}
REIMPL_REPLACE(0x140432e20, leaf::Selection_Matches_Masks_OW);

float Squad_Bounds_Size_OW(void* self, std::int32_t index, float* output) {
    auto* owner = static_cast<engine::modes::Space_Entry_Formation_State*>(self);
    output[0] = 0; output[1] = 0; output[2] = 0;
    auto& list = owner->Categories[index]; const std::int64_t count = list.ActiveCount;
    for (std::int64_t i = 0; i < count; ++i) {
        auto* object = static_cast<Object*>(list.Vector[i]); float y, x;
        if (object->TeamId == -1) { auto* bounds = Object_Bounds(object); y = bounds->Extent[0]; x = bounds->Extent[1]; }
        else {
            auto* team = object->TeamData;
            Interface(object, 0x16);
            void* behavior = Query_Slot2_Then_Forward(object);
            const std::int64_t members = team->Count;
            float max_y = 0, max_x = 0, min_y = 0, min_x = 0;
            for (std::int32_t j = 0; j < members; ++j) {
                Object* member = j < team->Count ? team->Items[j] : nullptr;
                // Original local buffer spans rsp+20..30, before saved XMM12.
                alignas(16) std::uint8_t local[0x10];
                auto* position = static_cast<float*>(Int_Triple_Table_Get(behavior, local, j));
                const float px = position[0], py = position[1];
                auto* bounds = Object_Bounds(member);
                const float ex = bounds->Extent[1], ey = bounds->Extent[0];
                const float low_y = px - ex, high_y = ex + px;
                const float low_x = py - ey, high_x = ey + py;
                min_y = low_y < min_y ? low_y : min_y; max_y = high_y > max_y ? high_y : max_y;
                min_x = low_x < min_x ? low_x : min_x; max_x = high_x > max_x ? high_x : max_x;
            }
            y = (max_y - min_y) / 2.0f; x = (max_x - min_x) / 2.0f;
        }
        if (y > output[1]) output[1] = y;
        if (x > output[0]) output[0] = x;
    }
    output[0] *= 2.0f; output[1] *= 2.0f; output[2] *= 2.0f;
    return output[2];
}
REIMPL_REPLACE(0x1404fc3d0, leaf::Squad_Bounds_Size_OW);

void* Construct_Texture_Rect_OW(void* self, float x, float y, float width, float height, void* resource) {
    return engine::graphics::Construct_Texture_Rect_Resource(self,x,y,width,height,resource);
}
REIMPL_REPLACE(0x14025ff10, leaf::Construct_Texture_Rect_OW);

void* Move_Inspect_Record_OW(void* self, void* source) {
    auto* to = static_cast<InspectRecord*>(self); auto* from = static_cast<InspectRecord*>(source);
    to->Object = from->Object;
    if (&to->Name != &from->Name) {
        game_stl::Tidy(&to->Name);
        std::memcpy(to->Name.Buffer, from->Name.Buffer, sizeof to->Name.Buffer);
        to->Name.Size = from->Name.Size; to->Name.Capacity = from->Name.Capacity;
        from->Name.Size = 0; from->Name.Capacity = 7; from->Name.Buffer[0] = 0;
    }
    // TextureClass primary slots 0/1 = 1f92b0/1f92c0, uint32 AddRef/Release.
    if (to->Texture != from->Texture) {
        if (to->Texture) Slot<std::uint32_t (*)(void*)>(to->Texture, 1)(to->Texture);
        to->Texture = from->Texture;
        if (to->Texture) Slot<std::uint32_t (*)(void*)>(to->Texture, 0)(to->Texture);
    }
    for (std::size_t i = 0; i < 5; ++i) to->Values[i] = from->Values[i];
    Move_Assign_String_KX_Entry(&to->Text, &from->Text); to->Value68 = from->Value68;
    Move_Assign_String_KX_Entry(&to->Text70, &from->Text70); to->Value90 = from->Value90;
    Move_Assign_String_KX_Entry(&to->Text98, &from->Text98); to->ValueB8 = from->ValueB8;
    if (&to->Pointers != &from->Pointers) {
        if (to->Pointers.First) game_stl::Free_Storage(&to->Pointers);
        Take_Vector(to->Pointers, from->Pointers);
    }
    for (std::size_t i = 0; i < 2; ++i) if (&to->TextVectors[i] != &from->TextVectors[i]) {
        Tidy_Vector_Of_Strings_IY(&to->TextVectors[i]); Take_Vector(to->TextVectors[i], from->TextVectors[i]);
    }
    for (std::size_t i = 0; i < 4; ++i) if (&to->Trees[i] != &from->Trees[i]) {
        reimpl::original<void (*)(void*)>(0x14010f4e0)(&to->Trees[i]);
        std::swap(to->Trees[i].Head, from->Trees[i].Head); std::swap(to->Trees[i].Size, from->Trees[i].Size);
    }
    Move_Pair_Vector_CK(&to->PairVector, &from->PairVector);
    for (std::size_t i = 0; i < 3; ++i) if (&to->TailVectors[i] != &from->TailVectors[i]) {
        if (to->TailVectors[i].First) game_stl::Free_Storage(&to->TailVectors[i]);
        Take_Vector(to->TailVectors[i], from->TailVectors[i]);
    }
    return self;
}
REIMPL_REPLACE(0x14010f070, leaf::Move_Inspect_Record_OW);


float Path_Adjusted_Speed_OW(void* self, void* object) {
    auto* owner = static_cast<SpeedOwner*>(self); auto* obj = static_cast<SpeedObject*>(object);
    if (!obj || !obj->Type) return 0;
    float result = collision::Collision_Type_Speed(obj->Type, object);
    void* locomotor = Interface(object, 1);
    // LocomotorBehaviorClass slot 56: base 42cbd0, infantry 62c980 (reads
    // path id), flying 63c290, jetpack 640ff0, bomber 645ba0; all boolean AL.
    if (!locomotor || !Slot<std::uint8_t (*)(void*, std::int32_t)>(locomotor, 56)(locomotor, owner->PathId) || !obj->LocomotorData) return result;
    auto* path = reimpl::original<Path* (*)(void*, std::int32_t)>(0x140556780)(obj->LocomotorData, owner->PathId);
    if (!path) return result;
    const auto count = static_cast<std::uint32_t>(path->Points.Last - path->Points.First);
    if (count < 2) return result;
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 69: LandMode 3b8070, SpaceMode 4d77d0, Galactic null.
    void* system = Slot<void* (*)(void*)>(mode, 69)(mode);
    if (!system) return result;
    void* coordinator = gameobject::Locomotor_Formation(system, object);
    if (!coordinator) return result;
    const float speed = ::tiny::Get_Float_Field<0x21c>(coordinator);
    if (speed <= 0.0f) return result; // COMISS jae exits for ordered <= only.
    const float length = Compute_Path_Length_BU(&path->Points);
    auto* last = static_cast<float*>(Get_Entry_Clamped(&path->Points, count - 1));
    auto* first = static_cast<float*>(Get_Entry_Clamped(&path->Points, 0));
    const float dx = first[0] - last[0], dy = first[1] - last[1], dz = first[2] - last[2];
    const float distance = foundation::Square_Root((dx * dx + dy * dy) + dz * dz);
    const float adjusted = (length / distance) * speed;
    return result < adjusted ? result : adjusted; // MINSS second operand for NaN/equal.
}
REIMPL_REPLACE(0x1405c69f0, leaf::Path_Adjusted_Speed_OW);

std::int32_t Count_Player_Population_OW(void* self, std::int32_t player_id) {
    auto* owner = static_cast<PopulationOwner*>(self);
    if (!owner->Mode) return 0;
    auto* player = Player_Record(player_id);
    if (!player) return 0;
    // GameModeClass slot 28: Galactic 17d070, Land 18ceb0, Space 18cec0.
    if (!Slot<std::int32_t (*)(void*)>(owner->Mode, 28)(owner->Mode) && !player->Special && !engine::config::Current_Production_Configuration().AI_Uses_Pop_Cap) return 0;
    std::uint32_t population = static_cast<std::uint32_t>(player->Faction->BasePopulation);
    auto* head = &owner->Players[player_id].Head;
    for (auto* node = head->Prev; node != head; node = node->Prev) {
        auto* object = Population_Object(node);
        if (!object || (object->Flags & 0x42)) continue;
        bool allowed = true;
        if (!player->Special) {
            for (auto* current = object; current; current = current->Container) {
                if (current->FleetId == -1) continue;
                if (void* fleet = Interface(current, 3)) {
                    if (!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(fleet), current)) allowed = false;
                }
                break;
            }
        }
        if (!allowed) continue;
        population += static_cast<std::uint32_t>(object->Type->Population);
        if (object->FleetId != -1) if (void* fleet = Interface(object, 3)) {
            auto* type = static_cast<PopulationType*>(tiny::Planetary_Type_Through_Object(fleet, object));
            if (type) population += static_cast<std::uint32_t>(type->Population);
        }
    }
    if (Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
        for (std::int32_t i = 0; i < Player_Count(); ++i) {
            auto* ally = Player_Record(i);
            if (!ally || ally->Index == player_id || !Flag_Table_Is_Clear(ally, player_id)) continue;
            auto* ally_head = &owner->Players[ally->Index].Head;
            for (auto* node = ally_head->Prev; node != ally_head; node = node->Prev) {
                auto* object = Population_Object(node);
                if (object && !(object->Flags & 0x42)) population += static_cast<std::uint32_t>(object->Type->Population);
            }
        }
    }
    return static_cast<std::int32_t>(population);
}
REIMPL_REPLACE(0x1402ac700, leaf::Count_Player_Population_OW);

float Update_Skeleton_Transforms_OW(void* self,std::uintptr_t unused,const float* root) {
    return engine::animation::Evaluate_Static_Skeleton(self,unused,root);
}
}
