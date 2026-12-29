#include "game/render/draw_profile.hpp"
#include "game/ui/battle_load.hpp"
#include "game/ai/force_evaluator.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/render/mesh_object.hpp"
#include "game/render/mesh_readback.hpp"
// Recovery group pd. Original names unknown except RTTI-named subobjects.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_pd/leaf_api_pd.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/chunk/chunk_writer.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
// Partial layouts follow the named loads/stores in the assigned disassembly.
#pragma pack(push, 1)
struct RenderablePD {
    std::uint8_t Pad_0[0x19c];
    float ProjectedSize;
};
static_assert(offsetof(RenderablePD, ProjectedSize) == 0x19c);
struct MeshPD {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    MultiLinkedListMember Links;
    std::uint8_t Pad_20[0x20];
    game_stl::Vector<std::uint32_t> Indices;
    game_stl::Vector<std::uint32_t> Vertices;
    std::uint8_t Pad_70[0x10];
    std::uint8_t DynamicInts[0x18];
    std::uint8_t Pad_98[0x28];
    std::uint8_t GeometryVectors[0x48];
};
static_assert(offsetof(MeshPD, Vtable) == 0x0);
static_assert(offsetof(MeshPD, Links) == 0x10);
static_assert(offsetof(MeshPD, Indices) == 0x40);
static_assert(offsetof(MeshPD, Vertices) == 0x58);
static_assert(offsetof(MeshPD, DynamicInts) == 0x80);
static_assert(offsetof(MeshPD, GeometryVectors) == 0xc0);
struct RenderNodePD {
    void* Previous;
    RenderNodePD* Next;
    std::uint8_t Pad_10[0x8];
    void* Member;
};
static_assert(offsetof(RenderNodePD, Previous) == 0x0);
static_assert(offsetof(RenderNodePD, Next) == 0x8);
static_assert(offsetof(RenderNodePD, Member) == 0x18);
struct RenderListPD {
    std::uint8_t Pad_0[0x180];
    RenderNodePD* First;
    std::uint8_t Pad_188[0x18];
    std::uint32_t Count;
    std::uint8_t Pad_1a4[0x4];
    std::uint32_t CachedIndex;
    std::uint8_t Pad_1ac[0x4];
    RenderNodePD* CachedNode;
};
static_assert(offsetof(RenderListPD, First) == 0x180);
static_assert(offsetof(RenderListPD, Count) == 0x1a0);
static_assert(offsetof(RenderListPD, CachedIndex) == 0x1a8);
static_assert(offsetof(RenderListPD, CachedNode) == 0x1b0);
struct RenderOwnerPD {
    std::uint8_t Pad_0[0x8];
    RenderListPD* List;
};
static_assert(offsetof(RenderOwnerPD, List) == 0x8);
struct TypePD {
    std::uint8_t Pad_0[0x1e];
    std::uint8_t Special;
    std::uint8_t Pad_1f[0x1629];
    std::uint64_t Categories;
    std::uint8_t Pad_1650[0x8];
    std::uint64_t AlternateCategories;
};
static_assert(offsetof(TypePD, Special) == 0x1e);
static_assert(offsetof(TypePD, Categories) == 0x1648);
static_assert(offsetof(TypePD, AlternateCategories) == 0x1658);
struct ControllerPD {
    std::uint8_t Pad_0[0x58];
    std::uint32_t PlayerId;
};
static_assert(offsetof(ControllerPD, PlayerId) == 0x58);
struct ObjectPD {
    std::uint8_t Pad_0[0x4c];
    std::int32_t Owner;
    std::uint8_t Pad_50[0x12];
    std::uint8_t Disabled;
    std::uint8_t Pad_63[0x15];
    float Position[3];
    std::uint32_t Slot;
    std::uint8_t Pad_88[0x2d8];
    ControllerPD* Controller;
};
static_assert(offsetof(ObjectPD, Owner) == 0x4c);
static_assert(offsetof(ObjectPD, Disabled) == 0x62);
static_assert(offsetof(ObjectPD, Position) == 0x78);
static_assert(offsetof(ObjectPD, Slot) == 0x84);
static_assert(offsetof(ObjectPD, Controller) == 0x360);
struct QueryPD {
    std::uint8_t Pad_0[0x98];
    ObjectPD* Object;
    void* Context;
    std::uint8_t Pad_a8[0x10];
    game_stl::Vector<void*> Values[1];
};
static_assert(offsetof(QueryPD, Object) == 0x98);
static_assert(offsetof(QueryPD, Context) == 0xa0);
static_assert(offsetof(QueryPD, Values) == 0xb8);
struct ContextPD {
    std::uint8_t Pad_0[0x28];
    void* Mode;
    std::uint8_t Pad_30[0x28];
    void* PlayerContext;
};
static_assert(offsetof(ContextPD, Mode) == 0x28);
static_assert(offsetof(ContextPD, PlayerContext) == 0x58);
struct ModePD {
    std::uint8_t Pad_0[0x50];
    void* State;
};
static_assert(offsetof(ModePD, State) == 0x50);
struct StatePD {
    std::uint8_t Pad_0[0x38];
    void* System;
};
static_assert(offsetof(StatePD, System) == 0x38);
struct RegistryPD {
    std::uint8_t Pad_0[0x18];
    void* Records;
    std::uint8_t Pad_20[0x18];
    void* Protection;
};
static_assert(offsetof(RegistryPD, Records) == 0x18);
static_assert(offsetof(RegistryPD, Protection) == 0x38);
struct RingPD {
    std::uint8_t Pad_0[0x8];
    RenderNodePD Sentinel;
};
static_assert(offsetof(RingPD, Sentinel) == 0x8);
struct GridPD {
    std::uint8_t Pad_0[0xa0];
    float Left;
    float Top;
    std::uint8_t Pad_a8[0x8];
    std::int32_t Columns;
    std::int32_t Rows;
    float CellWidth;
    float CellHeight;
    std::uint8_t Pad_c0[0x8];
    std::uint64_t Categories;
};
static_assert(offsetof(GridPD, Left) == 0xa0);
static_assert(offsetof(GridPD, Top) == 0xa4);
static_assert(offsetof(GridPD, Columns) == 0xb0);
static_assert(offsetof(GridPD, Rows) == 0xb4);
static_assert(offsetof(GridPD, CellWidth) == 0xb8);
static_assert(offsetof(GridPD, CellHeight) == 0xbc);
static_assert(offsetof(GridPD, Categories) == 0xc8);
struct SaveNodePD {
    SaveNodePD* Next;
    std::uint8_t Pad_8[0x10];
    void* Object;
};
static_assert(offsetof(SaveNodePD, Next) == 0x0);
static_assert(offsetof(SaveNodePD, Object) == 0x18);
struct SaveRingPD {
    std::uint8_t Pad_0[0x8];
    RenderNodePD Sentinel;
    std::uint8_t Pad_28[0x8];
    std::uint32_t Count;
};
static_assert(offsetof(SaveRingPD, Sentinel) == 0x8);
static_assert(offsetof(SaveRingPD, Count) == 0x30);
struct CollisionOwnerPD {
    std::uint8_t Pad_0[0x40];
    SaveNodePD* Head;
    std::uint8_t Pad_48[0x70];
    std::uint32_t Flags;
    std::uint8_t Pad_bc[0x1c];
    SaveRingPD* Objects;
    std::uint8_t Enabled;
};
static_assert(offsetof(CollisionOwnerPD, Head) == 0x40);
static_assert(offsetof(CollisionOwnerPD, Flags) == 0xb8);
static_assert(offsetof(CollisionOwnerPD, Objects) == 0xd8);
static_assert(offsetof(CollisionOwnerPD, Enabled) == 0xe0);
struct IncomePD {
    std::uint8_t Pad_0[0x10];
    float BaseIncome;
    std::uint8_t Pad_14[0x4];
    std::uint8_t Multiplier[0x20];
    std::uint8_t Addition[0x20];
    std::uint8_t Pad_58[0x28];
    std::int32_t NextUpdate;
    std::uint8_t Pad_84[0x14];
    void* Object;
    DynamicVectorClass<std::uint32_t> Previous;
    DynamicVectorClass<std::uint32_t> Current;
};
static_assert(offsetof(IncomePD, BaseIncome) == 0x10);
static_assert(offsetof(IncomePD, Multiplier) == 0x18);
static_assert(offsetof(IncomePD, Addition) == 0x38);
static_assert(offsetof(IncomePD, NextUpdate) == 0x80);
static_assert(offsetof(IncomePD, Object) == 0x98);
static_assert(offsetof(IncomePD, Previous) == 0xa0);
static_assert(offsetof(IncomePD, Current) == 0xb8);
struct MotionPD {
    DynamicVectorClass<float> Positions;
    DynamicVectorClass<float> Targets;
    DynamicVectorClass<float> Values;
    DynamicVectorClass<float> OtherValues;
    DynamicVectorClass<float> Shakes;
    DynamicVectorClass<float> Offsets;
    std::uint64_t Scratch[6];
    std::uint8_t Pad_c0[0x8c];
    float TimePair[2];
    std::int32_t LastKey;
    std::uint8_t Pad_158[0x8];
    void* Target;
    std::uint8_t Active;
    std::uint8_t Pad_169[0x3];
    float Transform[14];
    std::uint8_t Pad_1a4[0x4];
    float Scale;
    float LimitAndZero[2];
    std::uint8_t Pad_1b4[0x8];
    std::uint16_t Flags;
    std::uint8_t Pad_1be[0x12];
    float Blend;
    float Weight;
    std::uint8_t Pad_1d8[0x8];
    DynamicVectorClass<float> VectorsA;
    DynamicVectorClass<float> VectorsB;
    DynamicVectorClass<float> VectorsC;
    DynamicVectorClass<float> VectorsD;
    DynamicVectorClass<float> ScalarsA;
    DynamicVectorClass<float> ScalarsB;
    std::uint32_t Index;
    std::uint8_t Loop;
    std::uint8_t Pad_275[0x3];
    std::uint64_t Block[5];
    void* Owner;
    std::uint32_t Tick;
    std::uint32_t Duration;
    float Speed;
    float Amplitude;
    float Frequency;
    float Damping;
    float Tail;
    std::uint8_t Pad_2c4[0x4];
    std::uint8_t Camera[0x48];
    void* Resource;
    void* Handle;
    std::uint32_t Counter;
    std::int32_t Invalid;
    std::uint32_t Mode;
    std::uint8_t Ready;
};
static_assert(offsetof(MotionPD, Positions) == 0x0);
static_assert(offsetof(MotionPD, Targets) == 0x18);
static_assert(offsetof(MotionPD, Values) == 0x30);
static_assert(offsetof(MotionPD, OtherValues) == 0x48);
static_assert(offsetof(MotionPD, Shakes) == 0x60);
static_assert(offsetof(MotionPD, Offsets) == 0x78);
static_assert(offsetof(MotionPD, Scratch) == 0x90);
static_assert(offsetof(MotionPD, TimePair) == 0x14c);
static_assert(offsetof(MotionPD, LastKey) == 0x154);
static_assert(offsetof(MotionPD, Target) == 0x160);
static_assert(offsetof(MotionPD, Active) == 0x168);
static_assert(offsetof(MotionPD, Transform) == 0x16c);
static_assert(offsetof(MotionPD, Scale) == 0x1a8);
static_assert(offsetof(MotionPD, LimitAndZero) == 0x1ac);
static_assert(offsetof(MotionPD, Flags) == 0x1bc);
static_assert(offsetof(MotionPD, Blend) == 0x1d0);
static_assert(offsetof(MotionPD, Weight) == 0x1d4);
static_assert(offsetof(MotionPD, VectorsA) == 0x1e0);
static_assert(offsetof(MotionPD, VectorsB) == 0x1f8);
static_assert(offsetof(MotionPD, VectorsC) == 0x210);
static_assert(offsetof(MotionPD, VectorsD) == 0x228);
static_assert(offsetof(MotionPD, ScalarsA) == 0x240);
static_assert(offsetof(MotionPD, ScalarsB) == 0x258);
static_assert(offsetof(MotionPD, Index) == 0x270);
static_assert(offsetof(MotionPD, Loop) == 0x274);
static_assert(offsetof(MotionPD, Block) == 0x278);
static_assert(offsetof(MotionPD, Owner) == 0x2a0);
static_assert(offsetof(MotionPD, Tick) == 0x2a8);
static_assert(offsetof(MotionPD, Duration) == 0x2ac);
static_assert(offsetof(MotionPD, Speed) == 0x2b0);
static_assert(offsetof(MotionPD, Amplitude) == 0x2b4);
static_assert(offsetof(MotionPD, Frequency) == 0x2b8);
static_assert(offsetof(MotionPD, Damping) == 0x2bc);
static_assert(offsetof(MotionPD, Tail) == 0x2c0);
static_assert(offsetof(MotionPD, Camera) == 0x2c8);
static_assert(offsetof(MotionPD, Resource) == 0x310);
static_assert(offsetof(MotionPD, Handle) == 0x318);
static_assert(offsetof(MotionPD, Counter) == 0x320);
static_assert(offsetof(MotionPD, Invalid) == 0x324);
static_assert(offsetof(MotionPD, Mode) == 0x328);
static_assert(offsetof(MotionPD, Ready) == 0x32c);
#pragma pack(pop)

// Circular-list members have a 0x10 or 0x18-byte prefix before their intrusive base.
void* Render_Object(RenderNodePD* node, std::uintptr_t prefix) {
    return node->Member ? reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(node->Member) - prefix) : nullptr;
}
std::uintptr_t Count_Renderables(void* self, std::uint32_t* result, bool selected) {
    auto* owner = static_cast<RenderOwnerPD*>(self);
    const std::uint32_t count = owner->List->Count;
    std::uintptr_t residual = reinterpret_cast<std::uintptr_t>(owner->List);
    std::uint32_t first[2], second[2], third[2];
    first[0] = second[0] = third[0] = 0; // Eight-byte native stack slots; only low dwords are written.
    result[0] = result[1] = result[2] = 0;
    for (std::uint32_t i = 0; i < count; ++i) {
        auto* list = owner->List;
        if (i == list->CachedIndex + 1) {
            list->CachedIndex = i;
            list->CachedNode = list->CachedNode->Next;
        } else if (i != list->CachedIndex) {
            list->CachedNode = list->First;
            list->CachedIndex = 0;
            for (std::int32_t j = 0; j < static_cast<std::int32_t>(i); ++j) {
                list->CachedNode = list->CachedNode->Next;
                list->CachedIndex = static_cast<std::uint32_t>(j) + 1;
            }
        }
        void* object = Render_Object(list->CachedNode, 0x10);
        const auto flag = tiny::Get_Dword_Field<0x1a8>(object);
        residual = flag;
        if ((flag != 0) == selected) {
            leaf::Update_UV_Animation_NL(object);
            leaf::Spline_Render_Counts_CN(object, first, second, third);
            result[2] += third[0]; result[1] += second[0]; result[0] += first[0];
            residual = first[0];
        }
    }
    return residual;
}
bool Test_Type(TypePD* type, std::int32_t bit) {
    return leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type), bit, -1);
}
void Add_Slot_Values(TypePD* type, std::uint32_t slot, std::uint64_t mask, double* out) {
    const auto count = static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*,std::uint32_t)>(0x140373fd0)(type, slot));
    for (std::int32_t i = 0; i < count; ++i) {
        auto* child = reinterpret_cast<TypePD*>(reimpl::original<std::uint64_t(*)(void*,std::uint32_t,std::int32_t)>(0x140373ee0)(type, slot, i));
        if (child && (mask & child->Categories)) {
            const auto quantity = leaf::Find_Tier_Value_BW(type, slot, child);
            const float value = leaf::Get_Type_Scaled_Value_MC(child);
            *out = static_cast<double>(value * static_cast<float>(static_cast<std::int32_t>(quantity))) + *out;
        }
    }
}
bool Sum_Types(void* self, void* input, double* out, bool alternate) {
    auto* query = static_cast<QueryPD*>(self);
    auto* object = query->Object;
    if (!object) return false;
    auto* registry = static_cast<RegistryPD*>(leaf::Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    auto* ring = static_cast<RingPD*>(leaf::Record72_At_Index_Entry(registry->Records, object->Owner));
    auto* node = ring->Sentinel.Next;
    std::uint64_t mask = UINT64_MAX;
    leaf::Lookup_Lua_Pointer_Bits_NL(input, *engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(), &mask);
    const auto slot = query->Object->Slot;
    *out = 0;
    for (; node != &ring->Sentinel; node = node->Next) {
        void* instance = Render_Object(node, 0x18);
        if (!instance) continue;
        auto* type = static_cast<TypePD*>(leaf::GameObject_Get_Effective_Type_OV(instance));
        if (!type) continue;
        bool include;
        if (!alternate) include = Test_Type(type, 0x5d) && (mask & type->Categories);
        else {
            const auto fallback = engine::ai::Capital_Category_Mask();
            auto categories = type->AlternateCategories;
            if (Test_Type(type, 0x61) || Test_Type(type, 0x5e)) include = (mask & type->Categories) != 0;
            else {
                if (!categories) categories = fallback;
                include = (mask & categories) && (type->Special || Test_Type(type, 0x60));
            }
        }
        if (include) *out = static_cast<double>(leaf::Get_Type_Scaled_Value_MC(type)) + *out;
        Add_Slot_Values(type, slot, mask, out);
    }
    return true;
}
} // namespace

namespace leaf {
std::uint32_t Initialize_Begin_Button_PD() {
    game_stl::String name;
    name.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    name.Size = 0x10; name.Capacity = 0x1f;
    std::memcpy(name.Pointer, "IDC_BEGIN_BUTTON", 16);
    name.Pointer[16] = 0;
    Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(), *engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog), reinterpret_cast<const std::string*>(&name), 0);
    game_stl::Tidy(&name);
    *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Displayed_Progress) = *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Base);
    *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress) = 0;
    std::memset(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Targets), 0, 16);
    *engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Smoothed[8]) = 0;
    std::memset(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Targets[4]), 0, 16);
    *engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Targets[8]) = 0;
    std::memset(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Smoothed), 0, 16);
    *engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Ready) = 1;
    std::memset(engine::ui::Battle_Load_Field<void>(engine::ui::Battle_Load().Smoothed[4]), 0, 16);
    return 0;
}
REIMPL_REPLACE(0x14008ef00, leaf::Initialize_Begin_Button_PD);

void Update_Projected_Size_PD(void* self, void** camera) {
    auto* object = static_cast<RenderablePD*>(self);
    if (!engine::graphics::Hierarchy_Options().LOD_Enabled) { object->ProjectedSize = 1; return; }
    void* view = *camera;
    if (!view) return;
    float bounds[6];
    Update_Renderable_Bounds_OW(self, bounds);
    object->ProjectedSize=engine::graphics::Choose_Coverage(true,view,bounds[0],bounds[1],bounds[2],
        bounds[3],bounds[4],bounds[5],*reimpl::at<float>(0x140818e58),[&] {
        // Stack slots for projection outputs are 16 bytes apart, and bounds occupy 24 bytes.
        float point[4], origin[4], x[4], y[4], z[4];
        point[0]=bounds[0]; point[1]=bounds[1]; point[2]=bounds[2];
        Project_Position_CB(view, point, origin);
        point[0]=bounds[3]+bounds[0]; point[1]=bounds[1]; point[2]=bounds[2];
        Project_Position_CB(view, point, x);
        point[0]=bounds[0]; point[1]=bounds[4]+bounds[1]; point[2]=bounds[2];
        Project_Position_CB(view, point, y);
        point[0]=bounds[0]; point[1]=bounds[1]; point[2]=bounds[5]+bounds[2];
        Project_Position_CB(view, point, z);
        const float zx=origin[0]-z[0], zy=origin[1]-z[1];
        const float yx=origin[0]-y[0], yy=origin[1]-y[1];
        const float xx=origin[0]-x[0], xy=origin[1]-x[1];
        __m128 value = _mm_set_ss(zx*zx + zy*zy);
        value = _mm_max_ss(value, _mm_set_ss(yx*yx + yy*yy));
        value = _mm_max_ss(value, _mm_set_ss(xx*xx + xy*xy));
        const float scaled = _mm_cvtss_f32(value) * *reimpl::at<float>(0x140818e58);
        return scaled >= 0 ? _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(scaled), _mm_set_ss(1))) : 0;
    });
}
REIMPL_REPLACE(0x14012dd00, leaf::Update_Projected_Size_PD);

void* Destroy_alD3dMesh_PD(void* self) { return engine::graphics::Destroy_Mesh_Object(self); }
std::uintptr_t Count_Unselected_Renderables_PD(void* self, std::uintptr_t, std::uint32_t* result) { return Count_Renderables(self, result, false); }
REIMPL_REPLACE(0x140190b70, leaf::Count_Unselected_Renderables_PD);
std::uintptr_t Count_Selected_Renderables_PD(void* self, std::uintptr_t, std::uint32_t* result) { return Count_Renderables(self, result, true); }
REIMPL_REPLACE(0x140192260, leaf::Count_Selected_Renderables_PD);

void* Construct_Motion_Curve_PD(void* self) {
    auto* m = static_cast<MotionPD*>(self);
    auto init = [](DynamicVectorClass<float>& v, unsigned kind) {
        engine::camera::Install_Motion_Vector(&v,kind);
        v.Vector = nullptr; v.ActiveCount = 0; v.VectorMax = 0; v.IsAllocated = 0;
    };
    init(m->Positions,0); init(m->Targets,0);
    init(m->Values,1); init(m->OtherValues,1);
    init(m->Shakes,2); init(m->Offsets,0);
    // The vector vptr at +1e0 is installed before the intervening scalar fields.
    engine::camera::Install_Motion_Vector(&m->VectorsA,3);
    for (auto& v : m->Scratch) v=0;
    m->TimePair[0]=m->TimePair[1]=0;
    for (std::size_t i=6;i<14;++i) m->Transform[i]=0;
    m->VectorsA.Vector=nullptr; m->VectorsA.ActiveCount=0; m->VectorsA.VectorMax=0; m->VectorsA.IsAllocated=0;
    m->LastKey=-1; m->Target=nullptr; m->Active=0;
    for (std::size_t i=0;i<6;++i) m->Transform[i]=0;
    m->Scale=1; m->LimitAndZero[0]=0x1.fffffep127f; m->LimitAndZero[1]=0;
    m->Flags=0; m->Blend=0.7f; m->Weight=0.5f;
    init(m->VectorsB,3); init(m->VectorsC,3); init(m->VectorsD,3);
    init(m->ScalarsA,4); init(m->ScalarsB,4);
    m->Index=0; m->Loop=0;
    for(auto& value:m->Block)value=0;
    m->Owner=nullptr; m->Tick=0; m->Duration=150;
    m->Speed=1; m->Amplitude=1; m->Frequency=1; m->Damping=0.25f; m->Tail=0.25f;
    Construct_Camera_BT(m->Camera);
    m->Resource=nullptr; m->Handle=nullptr; m->Counter=0; m->Invalid=-1; m->Mode=0; m->Ready=0;
    m->Speed=10; m->Frequency=20; m->Amplitude=20; m->Damping=0.1f; m->Tail=0; m->Duration=1000;
    Initialize_Motion_Curve_OL(self);
    return self;
}
REIMPL_REPLACE(0x140499560, leaf::Construct_Motion_Curve_PD);

std::uint8_t Save_Collision_Owner_PD(void* self, void* output) {
    auto* owner=static_cast<CollisionOwnerPD*>(self);
    auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t success=static_cast<std::uint8_t>(writer->Begin_Chunk(1)) & 1;
    for (auto* node=owner->Head->Next;node!=owner->Head;node=node->Next)
        if (node->Object) success &= Save_Collision_Record_OQ(node->Object,output);
    success &= static_cast<std::uint8_t>(writer->End_Chunk());
    success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0));
    std::uint64_t saved=reinterpret_cast<std::uint64_t>(self);
    success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2));
    success &= static_cast<std::uint8_t>(writer->Write(&saved,8,nullptr));
    success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(saved);
    success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));
    success &= static_cast<std::uint8_t>(writer->Write(&owner->Flags,4,nullptr));
    success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1));
    success &= static_cast<std::uint8_t>(writer->Write(&owner->Enabled,1,nullptr));
    success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    success &= static_cast<std::uint8_t>(writer->End_Chunk());
    success &= static_cast<std::uint8_t>(writer->Begin_Chunk(2));
    std::uint8_t objects_success=1;
    auto* objects=owner->Objects;
    if (objects) {
        auto* node=objects->Sentinel.Next;
        // The same eight-byte stack slot is reused; only its low dword is replaced.
        saved=(saved & 0xffffffff00000000ull) | objects->Count;
        objects_success=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(6)) & 1;
        objects_success &= static_cast<std::uint8_t>(writer->Write(&saved,4,nullptr));
        objects_success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        for (;node!=&objects->Sentinel;node=node->Next) {
            void* value=Render_Object(node,0x18);
            tiny::Do_Nothing(); // 0x1401fed10 ignores (0,0,value).
            objects_success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(5));
            objects_success &= static_cast<std::uint8_t>(writer->Write(&value,8,nullptr));
            objects_success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        }
    }
    const auto end=static_cast<std::uint8_t>(writer->End_Chunk());
    return end & objects_success & success;
}
REIMPL_REPLACE(0x14050a570, leaf::Save_Collision_Owner_PD);

float Sum_Grid_Rectangle_PD(void* self, const float* rectangle, std::uint64_t categories, void* player, std::uint8_t clear) {
    auto* grid=static_cast<GridPD*>(self);
    if (!(grid->Categories & categories)) return 0;
    auto truncate=[](float v) { return _mm_cvtt_ss2si(_mm_set_ss(v)); };
    const auto first_x_raw=truncate((rectangle[0]-grid->Left)/grid->CellWidth);
    const auto first_x=first_x_raw>0?first_x_raw:0;
    auto last_x=grid->Columns-1;
    const auto end_x=truncate(((rectangle[0]-grid->Left)+rectangle[2])/grid->CellWidth);
    if (end_x<last_x) last_x=end_x;
    const auto start_y=truncate((grid->Top-(rectangle[3]+rectangle[1]))/grid->CellHeight);
    auto last_y=grid->Rows-1;
    const auto end_y=truncate((grid->Top-rectangle[1])/grid->CellHeight);
    if (end_y<last_y) last_y=end_y;
    float sum=0;
    for (auto y=start_y>0?start_y:0;y<=last_y;++y)
        for (auto x=first_x;x<=last_x;++x)
            sum+=Sum_Cell_Type_Values_NJ(self,static_cast<std::uint32_t>(x),static_cast<std::uint32_t>(y),categories,player,clear);
    return sum;
}
REIMPL_REPLACE(0x1406565e0, leaf::Sum_Grid_Rectangle_PD);
bool Sum_Matching_Type_Values_PD(void* self, void* input, double* result) { return Sum_Types(self,input,result,false); }
REIMPL_REPLACE(0x1406682c0, leaf::Sum_Matching_Type_Values_PD);
bool Sum_Alternate_Type_Values_PD(void* self, void* input, double* result) { return Sum_Types(self,input,result,true); }
REIMPL_REPLACE(0x14066b1c0, leaf::Sum_Alternate_Type_Values_PD);

void Update_Player_Income_PD(void* self, std::int32_t tick) {
    auto* income=static_cast<IncomePD*>(self);
    if (!income->Object || static_cast<std::uint8_t>(Byte_30_Of_Ptr_1F0_Or_Zero(*engine::modes::Manager_Field<void*,0x38>()))==1) return;
    Remove_Expired_Key_Records_KS(income->Multiplier);
    Remove_Expired_Key_Records_KS(income->Addition);
    void* greater=engine::modifiers::Float_Greater_Table();
    void* plus=engine::modifiers::Float_Plus_Table();
    const float multiplier=Reduce_Float_Modifiers_OV(income->Multiplier,&plus,&greater)+1.0f;
    void* greater2=engine::modifiers::Float_Greater_Table();
    void* plus2=engine::modifiers::Float_Plus_Table();
    const float addition=Reduce_Float_Modifiers_OV(income->Addition,&plus2,&greater2);
    const float amount=multiplier*income->BaseIncome+addition;
    const float period=reimpl::original<float(*)(void*)>(0x140694b30)(self);
    Add_Player_Credits_By_Mode_NZ(self,(amount/period)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));
    if (tick<income->NextUpdate) return;
    auto& previous=income->Previous; auto& current=income->Current;
    foundation::free_dynamic_vector_storage(&previous);
    previous.VectorMax=current.VectorMax;
    previous.IsAllocated=current.IsAllocated;
    if (previous.VectorMax!=0) {
        Resize_Dword_Vector_CE(&previous,previous.VectorMax,false,true);
        for (std::int32_t i=0;i<current.ActiveCount;++i) previous.Vector[i]=current.Vector[i];
        previous.ActiveCount=current.ActiveCount;
    }
    auto table_count=[]() { return static_cast<std::int32_t>(static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); };
    for (std::int32_t i=0;i<table_count();++i) current.Vector[i]=0;
    const auto interval=Round_Float_To_Int(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*period);
    income->NextUpdate=static_cast<std::int32_t>(static_cast<std::uint32_t>(interval)+static_cast<std::uint32_t>(tick));
}
REIMPL_REPLACE(0x1406951a0, leaf::Update_Player_Income_PD);

bool Average_Category_Values_PD(void* self, void* input, double* result) {
    auto* query=static_cast<QueryPD*>(self);
    *result=0;
    if (!query->Object) return false;
    std::uint32_t index[2];
    if (!Lookup_Lua_Dword_NL(input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c6c>(),index)) return false;
    auto* vector=&query->Values[static_cast<std::int32_t>(index[0])];
    const auto count=static_cast<std::uint32_t>((reinterpret_cast<std::intptr_t>(vector->Last)-reinterpret_cast<std::intptr_t>(vector->First))>>3);
    if (count) {
        for (std::uint64_t i=0;i<count;++i) {
            vector=&query->Values[static_cast<std::int32_t>(index[0])];
            *result=static_cast<double>(Clamp_Field_28_By_Value(vector->First[i]))+*result;
        }
        *result/=static_cast<double>(count);
    }
    return true;
}
REIMPL_REPLACE(0x1406d28b0, leaf::Average_Category_Values_PD);

bool Query_Position_Protection_PD(void* self, void* input, double* result) {
    auto* query=static_cast<QueryPD*>(self);
    if (!query->Object) return false;
    auto* registry=static_cast<RegistryPD*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1));
    if (!registry) return false;
    if (registry->Protection) {
        auto* context=static_cast<ContextPD*>(input);
        auto* player=static_cast<ObjectPD*>(static_cast<ModePD*>(context->PlayerContext)->State);
        if (player && Position_Is_Outside_Protection_OR(registry->Protection,player->Owner,query->Object->Position)) {
            *result=1; return true;
        }
    }
    *result=0; return true;
}
REIMPL_REPLACE(0x1406d72c0, leaf::Query_Position_Protection_PD);

bool Query_Controller_Player_PD(void* self, void* input, double* result) {
    auto* query=static_cast<QueryPD*>(self);
    if (!query->Object) return false;
    if (!tiny::Qword_Field_Nonzero<0x360>(query->Object) || query->Object->Disabled) { *result=0; return true; }
    auto* controller=query->Object->Controller;
    if (!controller) return false;
    std::uint32_t player[2]; player[0]=UINT32_MAX;
    if (!Lookup_Lua_Dword_NL(input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43f88>(),player)) return false;
    *result=controller->PlayerId==player[0]?1.0:0.0;
    return true;
}
REIMPL_REPLACE(0x1406e0620, leaf::Query_Controller_Player_PD);

bool Count_Objects_In_Radius_PD(void* self, void* input, double* result) {
    auto* query=static_cast<QueryPD*>(self);
    if (!query->Object) return false;
    auto* context=static_cast<ContextPD*>(query->Context);
    auto* mode=static_cast<ModePD*>(context->Mode);
    void* system=static_cast<StatePD*>(mode->State)->System;
    std::uint64_t radius_bits=0;
    if (!Lookup_Lua_Number_Bits_NL(input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43f1c>(),&radius_bits)) return false;
    double radius; std::memcpy(&radius,&radius_bits,8);
    const auto count=reimpl::original<std::int32_t(*)(void*,const float*,float)>(0x1404d3770)(system,query->Object->Position,static_cast<float>(radius));
    *result=static_cast<double>(count);
    return true;
}
REIMPL_REPLACE(0x140733870, leaf::Count_Objects_In_Radius_PD);
} // namespace leaf

namespace engine::ai {
bool Galactic_Player_Callback_6682c0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Sum_Matching_Type_Values_PD(p,in,const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66b1c0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Sum_Alternate_Type_Values_PD(p,in,const_cast<double*>(out)))!=0;}
}
