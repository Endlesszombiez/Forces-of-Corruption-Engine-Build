#include "game/ui/battle_load.hpp"
#include "game/ui/video_options.hpp"
#include "game/camera/ranking_storage.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/maps/catalog.hpp"
#include "game/audio/animation_database.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/commands.hpp"
#include "game/render/terrain_ribbon.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/irradiance.hpp"
#include "game/localization/database.hpp"
// Ready-retry group lk. Descriptive names are used where original names are unknown.
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"

namespace {
#define LK_FIELD(Type, Field, Offset) static_assert(offsetof(Type, Field) == Offset)

// Original names unknown: startup hash tables with a sentinel ring and bucket vector.
struct NodeTable {
    float LoadFactor;
    std::uint8_t Pad04[4];
    game_stl::ListNode* Head;
    std::uint64_t Size;
    game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Mask;
    std::uint64_t BucketCount;
};
LK_FIELD(NodeTable, LoadFactor, 0); LK_FIELD(NodeTable, Head, 8);
LK_FIELD(NodeTable, Size, 0x10); LK_FIELD(NodeTable, Buckets, 0x18);
LK_FIELD(NodeTable, Mask, 0x30); LK_FIELD(NodeTable, BucketCount, 0x38);

struct SmallNodeTable {
    std::uint8_t Active;
    std::uint8_t Pad01[3];
    float LoadFactor;
    game_stl::ListNode* Head;
    std::uint64_t Size;
    game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Mask;
    std::uint64_t BucketCount;
};
LK_FIELD(SmallNodeTable, Active, 0); LK_FIELD(SmallNodeTable, LoadFactor, 4);
LK_FIELD(SmallNodeTable, Head, 8); LK_FIELD(SmallNodeTable, Size, 0x10);
LK_FIELD(SmallNodeTable, Buckets, 0x18); LK_FIELD(SmallNodeTable, Mask, 0x30);
LK_FIELD(SmallNodeTable, BucketCount, 0x38);

struct NameTreeGlobal {
    std::uint8_t Active;
    std::uint8_t Pad01[7];
    game_stl::String Name;
    std::uint64_t State;
    statics::TreeNodeLayout* Head;
    std::uint64_t Size;
};
LK_FIELD(NameTreeGlobal, Active, 0); LK_FIELD(NameTreeGlobal, Name, 8);
LK_FIELD(NameTreeGlobal, State, 0x28); LK_FIELD(NameTreeGlobal, Head, 0x30);
LK_FIELD(NameTreeGlobal, Size, 0x38);

// PlayersCommand RTTI at 0x1407ff988; its pointer vector is destroyed at +0x30.
struct PlayersCommandLayout {
    std::uint8_t Base[0x30];
    std::uint8_t** First;
    std::uint8_t** Last;
    std::uint8_t** End;
};
LK_FIELD(PlayersCommandLayout, First, 0x30); LK_FIELD(PlayersCommandLayout, Last, 0x38);
LK_FIELD(PlayersCommandLayout, End, 0x40);

// std::exception RTTI at 0x1407ff7f8; CRT-owned exception data begins at +8.
struct ExceptionLayout { void* Vtable; std::uint64_t Data[2]; };
LK_FIELD(ExceptionLayout, Vtable, 0); LK_FIELD(ExceptionLayout, Data, 8);

struct RegisteredBlock { void* Vtable; void* Instance; };
LK_FIELD(RegisteredBlock, Instance, 8);

// Name-comparison operands: an MSVC wide string at +0x140.
struct NamedObject { std::uint8_t Pad[0x140]; game_stl::WString Name; };
LK_FIELD(NamedObject, Name, 0x140);

// Constructor 0x1400cc8d0: player description strings and DynamicVectorClass<Vector2>.
struct Vector2Layout { float X, Y; };
struct PlayerDescription {
    game_stl::String Name;
    game_stl::WString Text[4];
    std::int32_t Identifiers[3];
    std::uint32_t ClearedWords[2];
    std::uint16_t ClearedFlags;
    std::uint8_t PadB6[2];
    std::uint64_t State;
    std::uint32_t Count;
    std::uint8_t PadC4[4];
    DynamicVectorClass<Vector2Layout> Points;
    std::uint64_t Extra;
    std::uint32_t ExtraCount;
};
LK_FIELD(PlayerDescription, Name, 0); LK_FIELD(PlayerDescription, Text, 0x20);
LK_FIELD(PlayerDescription, Identifiers, 0xa0); LK_FIELD(PlayerDescription, ClearedWords, 0xac);
LK_FIELD(PlayerDescription, ClearedFlags, 0xb4); LK_FIELD(PlayerDescription, State, 0xb8);
LK_FIELD(PlayerDescription, Count, 0xc0); LK_FIELD(PlayerDescription, Points, 0xc8);
LK_FIELD(PlayerDescription, Extra, 0xe0); LK_FIELD(PlayerDescription, ExtraCount, 0xe8);

// alTerrainShadowBlob RTTI: primary vptr, linked-list base +0x10, color +0xb8,
// and two allocations released at +0xe8 / +0xf0.
struct TerrainShadowBlob {
    void* Vtable;
    std::uint8_t Pad08[8];
    MultiLinkedListMember Links;
    std::uint8_t Pad20[0x98];
    float Color[4];
    std::uint8_t PadC8[0x20];
    void* VertexData;
    void* IndexData;
};
LK_FIELD(TerrainShadowBlob, Vtable, 0); LK_FIELD(TerrainShadowBlob, Links, 0x10);
LK_FIELD(TerrainShadowBlob, Color, 0xb8); LK_FIELD(TerrainShadowBlob, VertexData, 0xe8);
LK_FIELD(TerrainShadowBlob, IndexData, 0xf0);

// alRenderable RTTI at 0x140819428. Two 3x4 affine transforms; bytes
// 0x98..0xaf are deliberately not initialized.
struct Transform48 { float Row[3][4]; };
static_assert(sizeof(Transform48) == 0x30);
LK_FIELD(Transform48, Row, 0);
struct AlRenderable {
    void* Vtable;
    std::uint32_t References;
    std::uint8_t Pad0C[4];
    MultiLinkedListMember Links;
    void* CullVtable;
    void* CullLink;
    std::uint8_t Flags[3];
    std::uint8_t Pad33;
    std::uint32_t State;
    Transform48 Transform;
    Transform48 PreviousTransform;
    std::uint8_t Pad98[0x18];
    void* Attachment;
    void* Owner;
    std::uint32_t Enabled;
    std::int32_t Index;
};
LK_FIELD(AlRenderable, Vtable, 0); LK_FIELD(AlRenderable, References, 8);
LK_FIELD(AlRenderable, Links, 0x10); LK_FIELD(AlRenderable, CullVtable, 0x20);
LK_FIELD(AlRenderable, CullLink, 0x28); LK_FIELD(AlRenderable, Flags, 0x30);
LK_FIELD(AlRenderable, State, 0x34); LK_FIELD(AlRenderable, Transform, 0x38);
LK_FIELD(AlRenderable, PreviousTransform, 0x68); LK_FIELD(AlRenderable, Attachment, 0xb0);
LK_FIELD(AlRenderable, Owner, 0xb8); LK_FIELD(AlRenderable, Enabled, 0xc0);
LK_FIELD(AlRenderable, Index, 0xc4);

// Raw dword records: original names unknown. Each dword is copied in order.
struct Record48 { std::uint32_t Values[12]; };
struct Record44 { std::uint32_t Values[11]; };
static_assert(sizeof(Record48) == 0x30); static_assert(sizeof(Record44) == 0x2c);
LK_FIELD(Record48, Values, 0); LK_FIELD(Record44, Values, 0);
struct Box24 { float Center[3], Extent[3]; };
struct PlaneRecord { std::uint32_t Words[66]; };
static_assert(sizeof(PlaneRecord) == 0x108);
struct RenderBoxOwner {
    std::uint8_t Pad00[0x50];
    void* Geometry;
    std::uint8_t Pad58[0x40];
    Record44* First;
    Record44* Last;
    std::uint8_t PadA8[0x80];
    Box24 Box;
    bool Classified;
};
LK_FIELD(RenderBoxOwner, Geometry, 0x50); LK_FIELD(RenderBoxOwner, First, 0x98);
LK_FIELD(RenderBoxOwner, Last, 0xa0); LK_FIELD(RenderBoxOwner, Box, 0x128);
LK_FIELD(RenderBoxOwner, Classified, 0x140);
struct ViewPlanes { std::uint8_t Pad[0xf4]; PlaneRecord Planes; };
LK_FIELD(ViewPlanes, Planes, 0xf4);

void Release_Block(void* self, std::uint64_t bytes, bool recheck) {
    auto* object = static_cast<RegisteredBlock*>(self);
    if (object->Instance == nullptr) return;
    leaf::Onexit_Table_Remove(self);
    if (!recheck || object->Instance != nullptr) game_stl::Game_Delete(object->Instance, bytes);
    object->Instance = nullptr;
}

void Initialize_Buckets(NodeTable* table, std::uint64_t nodeSize) {
    auto* node = static_cast<game_stl::ListNode*>(game_stl::Game_New(nodeSize));
    node->Next = node;
    node->Prev = node;
    table->Buckets.First = nullptr;
    table->Buckets.Last = nullptr;
    table->Buckets.End = nullptr;
    table->LoadFactor = 1.0f; // 0x1407ffaf8 = 0x3f800000.
    table->Head = node;
    // Size is left alone, exactly as in both startup routines.
    table->Mask = 7;
    table->BucketCount = 8;
    leaf::Assign_Qword_Storage_KO(&table->Buckets, 16, reinterpret_cast<std::uint64_t>(node));
}
} // namespace

namespace leaf {

std::int32_t Initialize_Global_Name_Tree_LK() {
    return audio::Initialize_Animation_Database();
}
REIMPL_REPLACE(0x140019100, leaf::Initialize_Global_Name_Tree_LK);

std::int32_t Initialize_Global_Small_Node_Table_LK() {
    return engine::camera::Initialize_Camera_Ranking();
}
REIMPL_REPLACE(0x14001a900, leaf::Initialize_Global_Small_Node_Table_LK);

void* Delete_Players_Command_LK(void* self, std::uint32_t flags) {
 return engine::console::Delete_Players_Command(self,flags);
}
REIMPL_REPLACE(0x14001f7a0, leaf::Delete_Players_Command_LK);

void* Delete_Std_Exception_LK(void* self, std::uint32_t flags) {
    auto* object = static_cast<ExceptionLayout*>(self);
    reimpl::use_original_vtable(self, 0x1407ff7f8);
    reimpl::call<void>(0x14076afe4, &object->Data);
    if (flags & 1) game_stl::Game_Delete(self, 0x18);
    return self;
}
REIMPL_REPLACE(0x14001f810, leaf::Delete_Std_Exception_LK);

void Release_Registered_Block16_LK(void* self) { Release_Block(self, 16, true); }
REIMPL_REPLACE(0x140025a50, leaf::Release_Registered_Block16_LK);
void Release_Registered_Byte_Unchecked_LK(void* self) { Release_Block(self, 1, false); }
REIMPL_REPLACE(0x14002dd00, leaf::Release_Registered_Byte_Unchecked_LK);
void Release_Registered_Byte_LK(void* self) { Release_Block(self, 1, true); }
REIMPL_REPLACE(0x14004b1e0, leaf::Release_Registered_Byte_LK);

std::uint32_t Compare_Object_Wide_Names_LK(void*, const void* left, const void* right) {
    const auto& a = static_cast<const NamedObject*>(left)->Name;
    const auto& b = static_cast<const NamedObject*>(right)->Name;
    const wchar_t* bp = b.c_str();
    const wchar_t* ap = a.c_str();
    const auto n = b.Size < a.Size ? b.Size : a.Size;
    for (std::uint64_t i = 0; i != n; ++i) {
        if (ap[i] != bp[i]) return static_cast<std::uint16_t>(ap[i]) < static_cast<std::uint16_t>(bp[i]) ? 1U : 0U;
    }
    return a.Size < b.Size ? 1U : 0U;
}
REIMPL_REPLACE(0x14008c840, leaf::Compare_Object_Wide_Names_LK);

void Set_Load_Progress_LK(float progress) {
    const auto mode = *engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Mode);
    const bool multiplayer = ((mode - 1U) & 0xfffffffcU) == 0 && mode != 3;
    if (*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Has_Map) == 0 && !multiplayer) {
        float value = *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Max) - *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Base);
        value *= progress;
        *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Displayed_Progress) = value + *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Base);
        return;
    }
    *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Targets) = progress;
    if (multiplayer) leaf::Send_Load_Progress_SM(progress);
}
REIMPL_REPLACE(0x14008e8c0, leaf::Set_Load_Progress_LK);

void Check_Disconnect_Timeout_LK(std::uint32_t time) {
    if (engine::ui::Dialog_Activity().Disconnect != 0 || engine::ui::Dialog_Activity().Battle_End != 0) return;
    if (time - *engine::simulation::Synchronizer_Field<std::uint32_t,0x50>() > 3000 && *engine::simulation::Synchronizer_Field<std::int32_t,0xc84>() != -1)
        leaf::Show_Disconnect_Dialog_VE();
}
REIMPL_REPLACE(0x14009ba60, leaf::Check_Disconnect_Timeout_LK);

void* Construct_Player_Description_LK(void* self) {
    engine::maps::Construct(*static_cast<engine::maps::Record*>(self));
    return self;
}
REIMPL_REPLACE(0x1400cc8d0, leaf::Construct_Player_Description_LK);

bool Queue_Selected_Speech_LK() {
    const auto index = *reimpl::at<std::int32_t>(0x140a11f2c);
    if (index < 0) return false; // Original RAX is unspecified on this path.
    void* event = Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(), index);
    if (event == nullptr) return false;
    return Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(), event);
}
REIMPL_REPLACE(0x1400f9fa0, leaf::Queue_Selected_Speech_LK);

bool Queue_Selected_Speech_With_Player_LK() {
    const auto index = *reimpl::at<std::int32_t>(0x140a11f2c);
    if (index < 0) return false; // Original RAX is unspecified on this path.
    void* event = Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(), index);
    if (event == nullptr) return false;
    auto& player = localization::Current_As<std::uint32_t>();
    const auto saved = player;
    player = *reimpl::at<std::uint32_t>(0x140a6225c);
    const bool result = Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(), event);
    player = saved;
    return result;
}
REIMPL_REPLACE(0x1400f9fe0, leaf::Queue_Selected_Speech_With_Player_LK);

std::uint64_t Set_Global_Target_Byte_LK(std::uint8_t value) {
    void* target = *reimpl::at<void*>(0x140a622f0);
    if (target == nullptr) return value;
    return Clear_Target_Flag_LK_Entry(target, static_cast<float>(value), 1, 0.0f, 1.0f);
}
REIMPL_REPLACE(0x140105f90, leaf::Set_Global_Target_Byte_LK);

void Set_Dialog_Mode_Flags_LK(std::uint32_t mode) {
    if (mode == 1 || mode == 3) {
        engine::ui::Video_Options().Revert_Requested = mode == 3 ? 1 : 0;
        engine::ui::Video_Options().Confirm_Pending = 0;
    }
}
REIMPL_REPLACE(0x14012acf0, leaf::Set_Dialog_Mode_Flags_LK);

void Close_Dialog_On_Zero_LK(const std::int32_t* value) {
    if (*value == 0 && *reimpl::at<std::uint8_t>(0x140a62648) != 0) {
        Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a12368), 1);
        *reimpl::at<std::int32_t>(0x140a12368) = -1;
        *reimpl::at<std::uint8_t>(0x140a62648) = 0;
    }
}
REIMPL_REPLACE(0x14012b030, leaf::Close_Dialog_On_Zero_LK);

void* Destroy_Terrain_Shadow_Blob_LK(void* self) {return engine::graphics::Destroy_Terrain_Shadow(self);}
// Native implementation registered by terrain_shadow.cpp.

float Get_Global_Render_Value_LK(float* result) {
    const float value = engine::graphics::Shadow_Distance();
    if (result != nullptr) *result = value;
    return value;
}
REIMPL_REPLACE(0x14013d8f0, leaf::Get_Global_Render_Value_LK);

void* Copy_Records48_LK(const void* first, const void* last, void* destination) {
    auto* src = static_cast<const Record48*>(first);
    const auto* end = static_cast<const Record48*>(last);
    auto* dst = static_cast<Record48*>(destination);
    for (; src != end; ++src, ++dst)
        for (unsigned i = 0; i != 12; ++i) dst->Values[i] = src->Values[i];
    return dst;
}
REIMPL_REPLACE(0x140148230, leaf::Copy_Records48_LK);

bool Classify_Render_Box_LK(void* self, const void* const* view) {return engine::graphics::Terrain_Ribbon_Visible(self,**reinterpret_cast<const engine::graphics::Camera_Geometry* const*>(view));}
REIMPL_REPLACE(0x1401598c0, leaf::Classify_Render_Box_LK);

const void* Copy_Records44_LK(void*, const void* first, const void* last, void* destination) {
    auto* src = static_cast<const Record44*>(first);
    const auto* end = static_cast<const Record44*>(last);
    auto* dst = static_cast<Record44*>(destination);
    for (; src != end; ++src, ++dst)
        for (unsigned i = 0; i != 11; ++i) dst->Values[i] = src->Values[i];
    return src; // Nonempty path returns the source end; empty path originally leaves RAX unspecified.
}
REIMPL_REPLACE(0x14015d5d0, leaf::Copy_Records44_LK);
} // namespace leaf
