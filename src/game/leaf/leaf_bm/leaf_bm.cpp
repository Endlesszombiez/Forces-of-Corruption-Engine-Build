#include "game/ui/command_history.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/terrain_normals.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/display_enumeration.hpp"
#include "game/net/packet_sender.hpp"
#include "leaf_api_bm.hpp"
#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"

namespace leaf {
namespace {
// Partial layouts and recovered function names below: original names unknown,
// except alTerrainShadowBlob (verified RTTI at 0x140818e78/0x140818ea0).
struct GameListSortState {
    std::uint32_t LastRefresh;
    std::int32_t Column;
    std::int32_t PreviousColumn;
    std::uint32_t Reversed;
    std::uint32_t PreviousReversed;
    std::uint32_t View;
};
static_assert(offsetof(GameListSortState, Column) == 4);
static_assert(offsetof(GameListSortState, PreviousColumn) == 8);
static_assert(offsetof(GameListSortState, Reversed) == 0xc);
static_assert(offsetof(GameListSortState, PreviousReversed) == 0x10);
static_assert(offsetof(GameListSortState, View) == 0x14);
static_assert(sizeof(GameListSortState) == 0x18);
struct ModeState {
    std::uint8_t Unknown00[0xc];
    std::int32_t Mode;
};
static_assert(offsetof(ModeState, Mode) == 0xc);
struct HeroChoice { std::uint8_t Unknown[0x68]; };
struct SliceChoice { std::uint64_t Object; std::uint64_t Data; };
static_assert(sizeof(HeroChoice) == 0x68);
static_assert(sizeof(SliceChoice) == 0x10);
template <class T> struct SelectionRange {
    T* First;
    T* Last;
    T* Capacity;
};
static_assert(offsetof(SelectionRange<HeroChoice>, Last) == 8);
static_assert(sizeof(SelectionRange<HeroChoice>) == 0x18);
struct BoneTable {
    std::uint8_t Unknown00[0x30];
    std::int16_t* Parents;
};
static_assert(offsetof(BoneTable, Parents) == 0x30);
struct BoneTableReference { BoneTable* Table; };
struct SubobjectBinding {
    std::int32_t Bone;
    std::uint32_t Unknown04;
    void* Object;
};
static_assert(sizeof(SubobjectBinding) == 0x10);
struct AttachmentList {
    void* Unknown00;
    void* SentinelNext;
    void* SentinelPrevious;
};
static_assert(offsetof(AttachmentList, SentinelPrevious) == 0x10);
struct AttachmentIterator { AttachmentList* List; void* Node; };
static_assert(offsetof(AttachmentIterator, Node) == 8);
static_assert(sizeof(AttachmentIterator) == 0x10);
struct HierarchicalObjectView {
    std::uint8_t Unknown00[0xe8];
    BoneTableReference* Skeleton;
    SubobjectBinding* Subobjects;
    std::uint8_t UnknownF8[0xb8];
    AttachmentList Attachments;
};
static_assert(offsetof(HierarchicalObjectView, Skeleton) == 0xe8);
static_assert(offsetof(HierarchicalObjectView, Subobjects) == 0xf0);
static_assert(offsetof(HierarchicalObjectView, Attachments) == 0x1b0);
struct TerrainShadowBlobView {
    std::uint8_t Unknown00[0xe8];
    void* Vertices;
    void* Indices;
};
static_assert(offsetof(TerrainShadowBlobView, Vertices) == 0xe8);
static_assert(offsetof(TerrainShadowBlobView, Indices) == 0xf0);
struct Vector3 { float X; float Y; float Z; };
struct MatrixRow { float X; float Y; float Z; float Translation; };
struct AffineMatrix { MatrixRow X; MatrixRow Y; MatrixRow Z; };
static_assert(sizeof(Vector3) == 12);
static_assert(sizeof(MatrixRow) == 16);
static_assert(offsetof(MatrixRow, Translation) == 0xc);
static_assert(offsetof(AffineMatrix, Y) == 0x10);
static_assert(offsetof(AffineMatrix, Z) == 0x20);
static_assert(sizeof(AffineMatrix) == 0x30);
struct TerrainGridView {
    std::uint8_t Unknown00[0x10];
    std::int32_t Width;
    std::int32_t Height;
    std::uint8_t Unknown18[0x18];
    DynamicVectorClass<std::uint32_t> Cells;
    std::uint8_t Unknown48[8];
    std::uint8_t* PaletteIndices;
    std::uint8_t Unknown58[0x62];
    std::uint8_t CellStorageEnabled;
};
static_assert(offsetof(TerrainGridView, Width) == 0x10);
static_assert(offsetof(TerrainGridView, Height) == 0x14);
static_assert(offsetof(TerrainGridView, Cells) == 0x30);
static_assert(offsetof(TerrainGridView, PaletteIndices) == 0x50);
static_assert(offsetof(TerrainGridView, CellStorageEnabled) == 0xba);
struct GraphicsAdapterView {
    std::uint8_t Unknown00[0x428];
    std::uint32_t VendorId;
};
static_assert(offsetof(GraphicsAdapterView, VendorId) == 0x428);

void Release_Dialog(std::uintptr_t handle) {
    // 0x1401c1d20 consumes RCX, EDX and R8B only; R9 is not an argument.
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                      *reimpl::at<std::int32_t>(handle), std::uint8_t{1});
}
void Resume_Pending_Entries() {
    auto* mode = *engine::modes::Manager_Field<ModeState*,0x38>();
    if (mode->Mode != 0) return;
    if (*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() == 1) {
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() = 0;
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>() = 0;
    }
    // The call is outside the flag==1 branch in the original.
    Release_Pending_Entries(audio::Primary_Audio_Field<void,0x490>());
}
} // namespace

void Reset_Game_List_View(std::uint32_t view) {
    auto* state = reimpl::at<GameListSortState>(0x140a61f84);
    state->View = view;
    state->LastRefresh = 0;
    *reimpl::at<std::uint32_t>(0x140a11840) = 0;
}
REIMPL_REPLACE(0x1400c1cc0, Reset_Game_List_View);

void Toggle_Game_List_Sort(std::int32_t column, std::uint32_t dialog) {
    auto* state = reimpl::at<GameListSortState>(0x140a61f84);
    if (column == state->Column) {
        state->Reversed = state->Reversed == 0 ? 1u : 0u;
    } else {
        state->PreviousColumn = state->Column;
        state->PreviousReversed = state->Reversed;
        state->Column = column;
        state->Reversed = 0;
    }
    // The target consumes only ECX, replacing its incoming EDX/R8/R9.
    return leaf::Refresh_Server_List_XU(dialog);
}
REIMPL_REPLACE(0x1400c3650, Toggle_Game_List_Sort);

void Close_Mouse_Pointer_Dialog() {
    if (*reimpl::at<std::uint8_t>(0x140a6200c) == 0) return;
    Release_Dialog(0x140a118ec);
    *reimpl::at<std::int32_t>(0x140a118ec) = -1;
    *reimpl::at<std::uint8_t>(0x140a6200c) = 0;
    *reimpl::at<std::int32_t>(0x140a118f0) = -1;
    void* display = engine::input::Get_Cursor_Manager();
    leaf::Select_Cursor_PO(display, std::int32_t{0}, std::uint8_t{0});
}
REIMPL_REPLACE(0x1400c6fa0, Close_Mouse_Pointer_Dialog);

void Close_Connection_Dialog() {
    if (*reimpl::at<std::uint8_t>(0x140a62010) == 0) return;
    net::Packet_Trace_Flag() = 0;
    Release_Dialog(0x140a118f8);
    *reimpl::at<std::int32_t>(0x140a118f8) = -1;
    *reimpl::at<std::uint8_t>(0x140a62010) = 0;
}
REIMPL_REPLACE(0x1400c7c50, Close_Connection_Dialog);

void Close_Neutralize_Hero_Dialog() {
    if (*reimpl::at<std::uint8_t>(0x140a620a0) == 0) return;
    Release_Dialog(0x140a11b68);
    auto* choices = reimpl::at<SelectionRange<HeroChoice>>(0x140a620b0);
    HeroChoice* const end = choices->Last;
    HeroChoice* current = choices->First;
    *reimpl::at<std::int32_t>(0x140a11b68) = -1;
    *reimpl::at<std::uint8_t>(0x140a620a0) = 0;
    *reimpl::at<std::uint32_t>(0x140a11b6c) = 0x3fffff;
    *reimpl::at<std::uint64_t>(0x140a620a8) = 0;
    if (current != end) {
        do {
            leaf::Destroy_List_Record_KL(current);
            ++current;
        } while (current != end);
        current = choices->First;
    }
    choices->Last = current;
}
REIMPL_REPLACE(0x1400d21a0, Close_Neutralize_Hero_Dialog);

void Close_Data_Chart_Dialog() {
    if (*reimpl::at<std::uint8_t>(0x140a620d0) == 0) return;
    Release_Dialog(0x140a11bbc);
    *reimpl::at<std::int32_t>(0x140a11bbc) = -1;
    foundation::clear_identity_map(&engine::ui::Command_Object_Timestamps());
    *reimpl::at<std::uint8_t>(0x140a620d0) = 0;
    Resume_Pending_Entries();
}
REIMPL_REPLACE(0x1400d6410, Close_Data_Chart_Dialog);

void Close_Skirmish_Settings_Dialog() {
    if (*reimpl::at<std::uint8_t>(0x140a621d0) == 0) return;
    Release_Dialog(0x140a11d60);
    *reimpl::at<std::int32_t>(0x140a11d60) = -1;
    *reimpl::at<std::uint8_t>(0x140a621d0) = 0;
    *reimpl::at<std::uint8_t>(0x140a61f2a) = 1;
}
REIMPL_REPLACE(0x1400eb170, Close_Skirmish_Settings_Dialog);

void Close_Slice_Selection_Dialog() {
    if (*reimpl::at<std::uint8_t>(0x140a62230) == 0) return;
    Release_Dialog(0x140a11f20);
    auto* choices = reimpl::at<SelectionRange<SliceChoice>>(0x140a62240);
    SliceChoice* const end = choices->Last;
    SliceChoice* current = choices->First;
    *reimpl::at<float>(0x140a62234) = 0.0f;
    *reimpl::at<std::int32_t>(0x140a11f20) = -1;
    *reimpl::at<std::uint8_t>(0x140a62230) = 0;
    *reimpl::at<std::uint32_t>(0x140a11f24) = 0x3fffff;
    if (current != end) {
        do {
            leaf::Clear_Qword_Pair_RV(current);
            ++current;
        } while (current != end);
        current = choices->First;
    }
    choices->Last = current;
}
REIMPL_REPLACE(0x1400f5340, Close_Slice_Selection_Dialog);

void Close_Planet_Income_Dialog() {
    if (*reimpl::at<std::uint8_t>(0x140a62558) == 0) return;
    Release_Dialog(0x140a12228);
    *reimpl::at<std::int32_t>(0x140a12228) = -1;
    *reimpl::at<std::uint8_t>(0x140a62558) = 0;
    Resume_Pending_Entries();
}
REIMPL_REPLACE(0x14010fcb0, Close_Planet_Income_Dialog);

void Close_Fleet_Chart_Dialog() {
    if (*reimpl::at<std::uint8_t>(0x140a62568) == 0) return;
    Release_Dialog(0x140a1222c);
    *reimpl::at<std::int32_t>(0x140a1222c) = -1;
    *reimpl::at<std::uint8_t>(0x140a62568) = 0;
    Resume_Pending_Entries();
}
REIMPL_REPLACE(0x140114d70, Close_Fleet_Chart_Dialog);

bool Is_Subobject_In_Bone_Chain(void* self, std::int32_t subobject, std::int32_t bone) {
    auto* object = static_cast<HierarchicalObjectView*>(self);
    std::int32_t current = object->Subobjects[subobject].Bone;
    while (current != 0) {
        if (current == bone) return true;
        current = object->Skeleton->Table->Parents[current];
    }
    return false;
}
REIMPL_REPLACE(0x14012dae0, Is_Subobject_In_Bone_Chain);

void* Get_Attachment_List_Iterator(void* self, void* out) {
    auto* object = static_cast<HierarchicalObjectView*>(self);
    auto* iterator = static_cast<AttachmentIterator*>(out);
    iterator->List = &object->Attachments;
    // Reload after the first output store: the original permits aliasing.
    iterator->Node = object->Attachments.SentinelPrevious;
    return out;
}
REIMPL_REPLACE(0x14012dc40, Get_Attachment_List_Iterator);

void Free_Terrain_Shadow_Geometry(void* self) {static_cast<engine::graphics::Terrain_Shadow_Blob*>(self)->Free_Geometry();}
// Native implementation registered by terrain_shadow.cpp.

void Translate_Affine_Matrix(void* self, const void* translation) {
    auto* matrix = static_cast<AffineMatrix*>(self);
    const auto* vector = static_cast<const Vector3*>(translation);
    const float y = vector->Y;
    const float x = vector->X;
    const float z = vector->Z;
    // Pair additions exactly as the scalar SSE instructions; no reassociation.
    const float tx = (y * matrix->X.Y + x * matrix->X.X) + (z * matrix->X.Z + matrix->X.Translation);
    const float ty = (x * matrix->Y.X + y * matrix->Y.Y) + (z * matrix->Y.Z + matrix->Y.Translation);
    const float tz = (x * matrix->Z.X + y * matrix->Z.Y) + (z * matrix->Z.Z + matrix->Z.Translation);
    matrix->X.Translation = tx;
    matrix->Z.Translation = tz;
    matrix->Y.Translation = ty;
}
REIMPL_REPLACE(0x140130a80, Translate_Affine_Matrix);

void Set_Terrain_Cell_Storage_Enabled(void* self, std::uint8_t enabled) {
    auto* terrain = static_cast<TerrainGridView*>(self);
    terrain->CellStorageEnabled = enabled;
    if (enabled != 0) {
        const std::uint32_t count = static_cast<std::uint32_t>(terrain->Height) * static_cast<std::uint32_t>(terrain->Width);
        return foundation::set_dword_vector_capacity(&terrain->Cells, count, 1, 1);
    }
    return leaf::Reallocate_Dword_Vector_Empty_OA(&terrain->Cells);
}
REIMPL_REPLACE(0x140133aa0, Set_Terrain_Cell_Storage_Enabled);

void Get_Terrain_Palette_Vector(void* self, std::int32_t x, std::int32_t y, void* out) {engine::graphics::Terrain_Palette_Normal(self,x,y,out);}

void Get_Terrain_Patch_Bounds(void* self, std::int32_t x, std::int32_t y,
                              std::int32_t* left, std::int32_t* right,
                              std::int32_t* top, std::int32_t* bottom) {
    (void)self;
    std::uint32_t horizontal = static_cast<std::uint32_t>(x) * 31u;
    if (left != nullptr) *left = static_cast<std::int32_t>(horizontal);
    if (right != nullptr) {
        horizontal += 31u;
        *right = static_cast<std::int32_t>(horizontal);
    }
    const std::uint32_t vertical = static_cast<std::uint32_t>(y) * 31u;
    if (top != nullptr) *top = static_cast<std::int32_t>(vertical);
    if (bottom != nullptr) *bottom = static_cast<std::int32_t>(vertical + 31u);
}
REIMPL_REPLACE(0x140136150, Get_Terrain_Patch_Bounds);

std::uint32_t Get_Graphics_Vendor_Id() {
    auto* adapter = static_cast<GraphicsAdapterView*>(engine::graphics::Device_Info_Field<void,0x130>());
    return adapter != nullptr ? adapter->VendorId : 0u;
}
REIMPL_REPLACE(0x14013f2b0, Get_Graphics_Vendor_Id);
} // namespace leaf
