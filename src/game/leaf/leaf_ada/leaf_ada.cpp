#include "game/modes/land_pathfinder.hpp"
#include "game/modes/space_entry_formations.hpp"
#include "game/render/lightning.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/render/draw_primitive_registry.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/property_lists.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/ui/preview_lists.hpp"
#include "game/render/lens_flare_database.hpp"
#include "game/render/weather_system.hpp"
#include "game/lua/script/global_values.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/ai/terrain_effectiveness.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/audio/speech_database.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/render/renderable.hpp"
#include "game/console/storage.hpp"
#include "game/foundation/random_state.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/io/logging.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
// Round 142: original names unknown except where RTTI identifies the class.
#include "core/hook.hpp"
#include "game/leaf/leaf_ada/leaf_api_ada.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_aci/leaf_api_aci.hpp"
#include "game/leaf/leaf_acj/leaf_api_acj.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/anim/animation_bits.hpp"
#include <windows.h>
#include <intrin.h>
#include <cmath>
#include <cstring>
#include <cstddef>
#include <cstdint>

namespace {
struct Point_ADA { float X, Y, Z; };
static_assert(sizeof(Point_ADA) == 12);
struct Point_Node_ADA {
    Point_Node_ADA* Next;
    Point_Node_ADA* Prev;
    Point_ADA Position;
    std::uint32_t Padding;
};
static_assert(sizeof(Point_Node_ADA) == 0x20);
static_assert(offsetof(Point_Node_ADA, Next) == 0);
static_assert(offsetof(Point_Node_ADA, Prev) == 8);
static_assert(offsetof(Point_Node_ADA, Position) == 0x10);
struct Point_List_ADA { Point_Node_ADA* First; Point_Node_ADA* Last; std::uint32_t Count; };
static_assert(offsetof(Point_List_ADA, First) == 0);
static_assert(offsetof(Point_List_ADA, Last) == 8);
static_assert(offsetof(Point_List_ADA, Count) == 0x10);
// alLightningBolt, RTTI 0x1408ffc58. Fields evidenced by 0x1407e1760/03b0/0bf0.
struct Lightning_ADA {
    void* Vtable;
    std::uint8_t Pad08[8];
    void* Vtable10;
    std::uint8_t Pad18[8];
    void* Vtable20;
    std::uint8_t Pad28[8];
    std::uint8_t Flags;
    std::uint8_t Pad31[0x67];
    std::uint8_t Context[0x30];
    std::uint8_t Cable[0x38];
    void* PointsBegin;
    void* PointsEnd;
    std::uint8_t Pad110[0x108];
    Point_ADA Start;
    Point_ADA End;
    std::uint32_t Unknown230;
    float DisplacementScale;
    Point_ADA Displacement;
    std::uint32_t Unknown244;
    float Twist;
    std::uint32_t Unknown24c;
    float RadialScale;
    std::uint8_t Pad254[0x12c];
    game_stl::Vector<Point_Node_ADA> Storage;
    Point_List_ADA Pending;
};
static_assert(offsetof(Lightning_ADA, Vtable) == 0);
static_assert(offsetof(Lightning_ADA, Vtable10) == 0x10);
static_assert(offsetof(Lightning_ADA, Vtable20) == 0x20);
static_assert(offsetof(Lightning_ADA, Flags) == 0x30);
static_assert(offsetof(Lightning_ADA, Context) == 0x98);
static_assert(offsetof(Lightning_ADA, Cable) == 0xc8);
static_assert(offsetof(Lightning_ADA, PointsBegin) == 0x100);
static_assert(offsetof(Lightning_ADA, PointsEnd) == 0x108);
static_assert(offsetof(Lightning_ADA, Start) == 0x218);
static_assert(offsetof(Lightning_ADA, End) == 0x224);
static_assert(offsetof(Lightning_ADA, DisplacementScale) == 0x234);
static_assert(offsetof(Lightning_ADA, Displacement) == 0x238);
static_assert(offsetof(Lightning_ADA, Twist) == 0x248);
static_assert(offsetof(Lightning_ADA, RadialScale) == 0x250);
static_assert(offsetof(Lightning_ADA, Storage) == 0x380);
static_assert(offsetof(Lightning_ADA, Pending) == 0x398);
struct Render_State_ADA { std::uint8_t Pad[0x14]; std::uint32_t Flags; };
static_assert(offsetof(Render_State_ADA, Flags) == 0x14);
// alLightningBoltRenderTask, RTTI 0x1408ffd18; constructor plus stores at 0x1407e0c94.
using Render_Task_ADA = engine::graphics::Lightning_Task;
struct Tree_Node_ADA {
    Tree_Node_ADA* Left;
    Tree_Node_ADA* Parent;
    Tree_Node_ADA* Right;
    std::uint8_t Color, IsNil;
};
static_assert(offsetof(Tree_Node_ADA, Left) == 0);
static_assert(offsetof(Tree_Node_ADA, Parent) == 8);
static_assert(offsetof(Tree_Node_ADA, Right) == 0x10);
static_assert(offsetof(Tree_Node_ADA, IsNil) == 0x19);
// DynamicVectorClass<GameObjectClass*> layout seen at 0x1407f3f90.
#pragma pack(push, 4)
struct Dynamic_Vector_ADA { void* Vtable; void* Data; std::uint32_t Count, CapacityFlags; };
#pragma pack(pop)
static_assert(sizeof(Dynamic_Vector_ADA) == 0x18);
static_assert(offsetof(Dynamic_Vector_ADA, Vtable) == 0);
static_assert(offsetof(Dynamic_Vector_ADA, Data) == 8);
static_assert(offsetof(Dynamic_Vector_ADA, Count) == 0x10);
static_assert(offsetof(Dynamic_Vector_ADA, CapacityFlags) == 0x14);

// Signature from call sites 0x1407f1c2f/1ca8, 0x1407f3ca2 and
// 0x1407ebc83: only rcx is defined; slot 1's result is ignored (rule 6).
void Release_ADA(void* object) {
    (*static_cast<void (***)(void*)>(object))[1](object);
}
template<class T> void Free_Vector_ADA(game_stl::Vector<T>* vector, bool conditional = true) {
    if (conditional && !vector->First) return;
    game_stl::Free_Storage(vector);
}
// Bucket teardown uses the populated bucket end (+8), not storage end (+0x10).
void Free_Buckets_ADA(game_stl::Vector<void*>* vector) {
    const auto bytes = (reinterpret_cast<std::uintptr_t>(vector->Last) - reinterpret_cast<std::uintptr_t>(vector->First)) & ~std::uint64_t{7};
    game_stl::Deallocate_Bytes(vector->First, bytes);
    vector->First = nullptr;
    vector->Last = nullptr;
    vector->End = nullptr;
}
void Append_ADA(Point_List_ADA* list, Point_Node_ADA* node) {
    if (!node) return;
    if (list->Last) list->Last->Next = node;
    node->Prev = list->Last;
    node->Next = nullptr;
    list->Last = node;
    if (!list->First) list->First = node;
    ++list->Count;
}
void Three_Points_ADA(Lightning_ADA* self) {
    Point_ADA point = self->Start;
    leaf::Add_Cable_Point_ACH(self->Cable, &point);
    point.X = (self->End.X + self->Start.X) * 0.5f;
    point.Z = (self->End.Z + self->Start.Z) * 0.5f;
    point.Y = (self->End.Y + self->Start.Y) * 0.5f;
    leaf::Add_Cable_Point_ACH(self->Cable, &point);
    point = self->End;
    leaf::Add_Cable_Point_ACH(self->Cable, &point);
}
}

namespace leaf {
// Rule 15: only residual rax on every exit.
void Queue_Lightning_Render_ADA(void* object, void* state) {
    auto* self = static_cast<Lightning_ADA*>(object);
    if (engine::graphics::Refresh_Renderable_Parent_Flag(object)) return;
    if ((self->Flags & 0xd) || !(static_cast<Render_State_ADA*>(state)->Flags & 0x100)) return;
    std::uint32_t vertices = 0, indices = 0;
    Get_Cable_Mesh_Counts_ACJ(self->Cable, &vertices, &indices);
    if (!vertices) return;
    Update_Renderable_Bounds_OW(object, nullptr);
    auto* task = static_cast<Render_Task_ADA*>(game_stl::Game_New(0x78));
    if (task) {
        Construct_Render_Task_LL(task, state, object, nullptr, self->Context);
        engine::graphics::Install_Lightning_Task_Table(task);
    }
    task->Base.Pending = static_cast<std::uint64_t>(vertices) << 32;
    task->Base.Status = indices;
    Add_Indexed_Membership_BV(state, task, 8);
}
REIMPL_REPLACE(0x1407e0bf0, leaf::Queue_Lightning_Render_ADA);

void Draw_Lightning_Default_Texture_ADA(void* object, void* camera) {
    auto* self = static_cast<Lightning_ADA*>(object);
    game_stl::String texture;
    texture.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    texture.Size = 0x15;
    texture.Capacity = 0x1f;
    std::memcpy(texture.Pointer, "lightning_default.tga", 0x15);
    texture.Pointer[0x15] = 0;
    Set_Cable_Texture_ACH(self->Cable, &texture);
    game_stl::Tidy(&texture);
    Draw_Cable_ACI(self->Cable, camera); // Rule 15: void tail callee.
}
REIMPL_REPLACE(0x1407e0cf0, leaf::Draw_Lightning_Default_Texture_ADA);

void* Destroy_Lightning_ADA(void* object) {
    auto* self = static_cast<Lightning_ADA*>(object);
    engine::graphics::Install_Lightning_Bolt_Tables(self);
    Free_Vector_ADA(&self->Storage);
    Destroy_Cable_Data_ACJ(self->Cable);
    return Destroy_Al_Renderable_LK(self);
}
REIMPL_REPLACE(0x1407e03b0, leaf::Destroy_Lightning_ADA);

void Update_Lightning_Points_ADA(void* object) {
    auto* self = static_cast<Lightning_ADA*>(object);
    const DWORD thread = (*reimpl::at<DWORD (*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if (thread == *engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    Reset_Cable_Settings_ACH(self->Cable);
    const float epsilon = (0x1.a36e2ep-14f);
    const float magnitude = (self->Displacement.X * self->Displacement.X + self->Displacement.Y * self->Displacement.Y) + self->Displacement.Z * self->Displacement.Z;
    if (!(magnitude > epsilon)) { Three_Points_ADA(self); return; }
    auto* first = static_cast<Point_Node_ADA*>(game_stl::Game_New(0x20));
    if (first) { first->Position = self->Start; first->Next = nullptr; first->Prev = nullptr; }
    auto* last = static_cast<Point_Node_ADA*>(game_stl::Game_New(0x20));
    if (last) { last->Position = self->End; last->Next = nullptr; last->Prev = nullptr; }
    Append_ADA(&self->Pending, first);
    Append_ADA(&self->Pending, last);
    struct Iterator { Point_List_ADA* List; Point_Node_ADA* Node; } iterator{&self->Pending, self->Pending.First};
    static_assert(offsetof(Iterator, List) == 0);
    static_assert(offsetof(Iterator, Node) == 8);
    Point_ADA displacement{self->DisplacementScale * self->Displacement.X, self->DisplacementScale * self->Displacement.Y, self->DisplacementScale * self->Displacement.Z};
    Point_ADA end = self->End, start = self->Start;
    // Round-142 cross-group callee; reads rcx, rdx, r8, r9 and the fifth stack argument.
    reimpl::original<void (*)(void*, Point_ADA*, Point_ADA*, Point_ADA*, Iterator*)>(0x1407e12f0)(self, &start, &end, &displacement, &iterator);
    const float negative_epsilon = (-0x1.a36e2ep-14f);
    const bool transform = !(self->Twist > negative_epsilon && self->Twist < epsilon);
    float inverse[12], matrix[12];
    std::memcpy(inverse, engine::math::Identity_Affine_Data<0>(), sizeof inverse);
    std::memcpy(matrix, engine::math::Identity_Affine_Data<0>(), sizeof matrix);
    if (transform) {
        Look_At_Matrix_CH(matrix, &self->Start.X, &self->End.X, 0.0f);
        Invert_Affine_Matrix_RC(matrix, inverse);
    }
    const float tau = (0x1.921fb6p+2f);
    const float angle_offset = foundation::random_range(foundation::Free_Random_State_Field<std::uint32_t>(), 0.0f, tau);
    const float depth = ((inverse[9] * self->End.Y + inverse[8] * self->End.X) + inverse[10] * self->End.Z) + inverse[11];
    float radial = (0x1.0624dep-10f);
    if (depth >= epsilon || !(depth > negative_epsilon)) radial = 1.0f / std::fabs(depth);
    while (self->Pending.Count != 0) {
        Point_Node_ADA* node = self->Pending.First;
        if (node) {
            Point_Node_ADA* next = node->Next;
            if (next) { next->Prev = nullptr; next = self->Pending.First->Next; }
            self->Pending.First = next;
            if (!next) self->Pending.Last = nullptr;
            node->Next = nullptr;
            node->Prev = nullptr;
            --self->Pending.Count;
        }
        Point_ADA point = node->Position;
        if (transform) {
            const float x = ((point.Y * inverse[1] + point.X * inverse[0]) + point.Z * inverse[2]) + inverse[3];
            const float y = ((point.Y * inverse[5] + point.X * inverse[4]) + point.Z * inverse[6]) + inverse[7];
            const float z = ((point.Y * inverse[9] + point.X * inverse[8]) + point.Z * inverse[10]) + inverse[11];
            const float angle = (z * self->Twist) * tau + angle_offset;
            std::uint32_t bits;
            std::memcpy(&bits, &angle, 4);
            const bool trig = (bits & 0x7f800000) > 0x1d000000;
            const float sine = trig ? foundation::Sine(angle) : angle;
            const float cosine = trig ? foundation::Cosine(angle) : 1.0f;
            const float length = std::sqrt(y * y + x * x);
            float nx = x, ny = y;
            if (length > 0.0f) { const float scale = 1.0f / length; nx = scale * x; ny = scale * y; }
            const float expanded_x = ((nx * self->RadialScale) * std::fabs(z)) * radial + x;
            const float expanded_y = ((ny * self->RadialScale) * std::fabs(z)) * radial + y;
            const float rotated_x = expanded_x * cosine - expanded_y * sine;
            const float rotated_y = expanded_y * cosine + expanded_x * sine;
            point.X = ((matrix[1] * rotated_y + matrix[0] * rotated_x) + matrix[2] * z) + matrix[3];
            point.Y = ((matrix[5] * rotated_y + matrix[4] * rotated_x) + matrix[6] * z) + matrix[7];
            point.Z = ((matrix[9] * rotated_y + matrix[8] * rotated_x) + matrix[10] * z) + matrix[11];
        }
        Add_Cable_Point_ACH(self->Cable, &point);
        if (node) game_stl::Game_Delete(node, 0x20);
    }
    const auto count = static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(self->PointsEnd) - reinterpret_cast<std::intptr_t>(self->PointsBegin)) / 60);
    if (count == 2) { Clear_Cable_Points_ACH(self->Cable); Three_Points_ADA(self); }
    // Rule 15: rax is only a call result or a loop temporary.
}
REIMPL_REPLACE(0x1407e1760, leaf::Update_Lightning_Points_ADA);
} // namespace leaf

#include "game/story/dialog_runtime.hpp"
namespace leaf {
// Global exit callbacks below are void by rule 15 unless they deliberately
// materialize a return value. Global addresses were checked against RIP bytes.
void Destroy_Name_And_Maps_ADA() {
 engine::resources::Destroy_Hardpoints();
}
REIMPL_REPLACE(0x1407f21d0, leaf::Destroy_Name_And_Maps_ADA);

void Destroy_Five_Map_Groups_ADA() {engine::graphics::Shutdown_Weather_System();}
REIMPL_REPLACE(0x1407f1c10, leaf::Destroy_Five_Map_Groups_ADA);

void Destroy_Render_Vectors_ADA() {
    engine::modes::Shutdown_Space_Entry_Formations();
}
REIMPL_REPLACE(0x1407f3f50, leaf::Destroy_Render_Vectors_ADA);

void Destroy_Reference_Vector_ADA() {
    auto* vector = reimpl::at<game_stl::Vector<void*>>(0x140b31b00);
    auto* first = vector->First;
    if (!first) return;
    auto* last = vector->Last;
    if (first != last) {
        do { if (*first) Release_ADA(*first); ++first; } while (first != last);
    }
    Free_Vector_ADA(vector, false);
}
REIMPL_REPLACE(0x1407f3c70, leaf::Destroy_Reference_Vector_ADA);

void Destroy_Two_Pointer_Vectors_ADA() { engine::ai::Clear_Perception_Reachability_Vectors(); }
REIMPL_REPLACE(0x1407f0d70, leaf::Destroy_Two_Pointer_Vectors_ADA);


void Destroy_Draw_Primitive_References_ADA() {engine::graphics::Destroy_Draw_Primitive_Registry();}
REIMPL_REPLACE(0x1407ebc20, leaf::Destroy_Draw_Primitive_References_ADA);

void Destroy_Log_Window_ADA() {
    *reimpl::at<std::uint32_t>(0x140b390a8) = 0;
    engine::logging::Set_Output_Callback(nullptr);
    *reimpl::at<void*>(0x140b39080) = nullptr;
    reimpl::use_original_vtable(reimpl::at<void>(0x140b390a0), 0x140890ba0);
    game_stl::Tidy(reimpl::at<game_stl::String>(0x140b39120));
    Tidy_Vector_Of_Strings_IY(reimpl::at<void>(0x140b39108));
    Destroy_Debug_Tree_Item_OD(reimpl::at<void>(0x140b390a0));
}
REIMPL_REPLACE(0x1407f5030, leaf::Destroy_Log_Window_ADA);

void Destroy_Name_And_Four_Vectors_ADA() {
    engine::story::Destroy_Random_Plot_State(&engine::story::Random_Plot_Generator());
}
REIMPL_REPLACE(0x1407f3410, leaf::Destroy_Name_And_Four_Vectors_ADA);

void Destroy_Thread_String_ADA() {
    struct TLS { std::uint8_t Pad[0x60]; game_stl::String Text; };
    static_assert(offsetof(TLS, Text) == 0x60);
    const auto index = *reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto** blocks = reinterpret_cast<TLS**>(__readgsqword(0x58));
    game_stl::Tidy(&blocks[index]->Text);
}
REIMPL_REPLACE(0x1407ecf80, leaf::Destroy_Thread_String_ADA);

void Destroy_Global_String_Vector_ADA() {
    auto* vector = reimpl::at<game_stl::Vector<game_stl::String>>(0x140a62160);
    if (!vector->First) return;
    reimpl::original<void (*)(void*, void*, void*)>(0x140025180)(vector->First, vector->Last, vector);
    Free_Vector_ADA(vector, false);
}
REIMPL_REPLACE(0x1407e9c10, leaf::Destroy_Global_String_Vector_ADA);

void* Destroy_Integer_Vector_Owner_ADA() {
    Free_Vector_ADA(reimpl::at<game_stl::Vector<std::uint32_t>>(0x140b37278));
    ::engine::modes::Destroy_Indices(reimpl::at<void>(0x140b37260));
    void* vtable = reimpl::at<void>(0x1407ff8b8);
    *reimpl::at<void*>(0x140b37230) = vtable;
    return vtable;
}
REIMPL_REPLACE(0x1407f4800, leaf::Destroy_Integer_Vector_Owner_ADA);

void Destroy_String_Hash_Map_ADA() {
    Free_Buckets_ADA(reimpl::at<game_stl::Vector<void*>>(0x140b09ed8));
    auto** head = reimpl::at<void*>(0x140b09ec8);
    foundation::Free_String_List38(head, *head);
    game_stl::Game_Delete(*head, 0x38);
}
REIMPL_REPLACE(0x1407ee090, leaf::Destroy_String_Hash_Map_ADA);

void Destroy_Facet_Registry_ADA() {
    struct Facet { void** Vtable; };
    struct Entry { Entry* Next; Facet* Value; };
    static_assert(offsetof(Facet, Vtable) == 0);
    static_assert(offsetof(Entry, Next) == 0);
    static_assert(offsetof(Entry, Value) == 8);
    auto** registry = reimpl::at<Entry*>(0x140b3b608);
    while (Entry* entry = *registry) {
        *registry = entry->Next;
        // Signature from call site 0x1407fc0f1: rcx only, rax is the
        // slot-2 target passed through CFG dispatch (0x1407e2330 = jmp rax).
        Facet* facet = reinterpret_cast<Facet* (*)(Facet*)>(entry->Value->Vtable[2])(entry->Value);
        if (facet) {
            // Signature from call site 0x1407fc10a: rcx and edx=1,
            // scalar deleting destructor slot 0; return ignored.
            reinterpret_cast<void* (*)(Facet*, std::uint32_t)>(facet->Vtable[0])(facet, 1);
        }
        game_stl::Game_Delete(entry, 0x10);
    }
}
REIMPL_REPLACE(0x1407fc0d4, leaf::Destroy_Facet_Registry_ADA);

std::uint32_t Destroy_Global_WString_ADA() {
    // xor eax,eax is deliberately retained after deallocation.
    game_stl::Tidy(reimpl::at<game_stl::WString>(0x140a11c10));
    return 0;
}
REIMPL_REPLACE(0x1407e9c90, leaf::Destroy_Global_WString_ADA);



void Destroy_Record_Hash_Map_ADA() {engine::lua::Destroy_Global_Values();}
REIMPL_REPLACE(0x1407ee190, leaf::Destroy_Record_Hash_Map_ADA);
void Destroy_Reference_Hash_Map_ADA(){engine::graphics::Shutdown_Lens_Flares();}
REIMPL_REPLACE(0x1407f2bc0, leaf::Destroy_Reference_Hash_Map_ADA);
void Destroy_Complex_Hash_Map_ADA() {engine::ai::Shutdown_Terrain_Effectiveness();}
REIMPL_REPLACE(0x1407f5c30, leaf::Destroy_Complex_Hash_Map_ADA);

void Destroy_List24_ADA() {engine::ui::Shutdown_Previews(false);}
REIMPL_REPLACE(0x1407eeae0, leaf::Destroy_List24_ADA);

void Destroy_Two_Interpolators_ADA() {
    engine::camera::Destroy_Tactical_Settings(engine::camera::Tactical_Kind::Space);
}
REIMPL_REPLACE(0x1407f2810, leaf::Destroy_Two_Interpolators_ADA);



void Destroy_String_Tree_ADA() {
    auto** tree = reimpl::at<Tree_Node_ADA*>(0x140a61b50);
    Erase_String_Tree48_VL(reinterpret_cast<std::uintptr_t>(tree), reinterpret_cast<std::uintptr_t>(tree), (*tree)->Parent);
    game_stl::Game_Delete(*tree, 0x48);
}
REIMPL_REPLACE(0x1407e7920, leaf::Destroy_String_Tree_ADA);

void Destroy_Two_Auxiliary_Blocks_ADA() {
    auto* blocks = reimpl::at<AnimationBits>(0x140b39510);
    for (int i = 1; i >= 0; --i) clear_animation_auxiliary_storage(&blocks[i]);
}
REIMPL_REPLACE(0x1407f5590, leaf::Destroy_Two_Auxiliary_Blocks_ADA);

void* Destroy_WString_Vector_Owner_ADA() {
    Tidy_WString_Member_Entry(reimpl::at<void>(0x140b381a0));
    ::engine::modes::Destroy_Indices(reimpl::at<void>(0x140b38180));
    void* vtable = reimpl::at<void>(0x1407ff8b8);
    *reimpl::at<void*>(0x140b38150) = vtable;
    return vtable;
}
REIMPL_REPLACE(0x1407f4a90, leaf::Destroy_WString_Vector_Owner_ADA);

void Destroy_Owned_Table_ADA() {
    auto** table = reimpl::at<void*>(0x140b3a4e0);
    reimpl::original<void (*)(void*)>(0x1406b5fb0)(table);
    void* block = *table;
    *table = nullptr;
    game_stl::Game_Delete(block, 0x10);
}
REIMPL_REPLACE(0x1407f8b60, leaf::Destroy_Owned_Table_ADA);

std::uint32_t Reset_Global_State_ADA() {
    *audio::Speech_Conversation_Field<std::uint16_t,0x10>() = 0;
    *audio::Speech_Conversation_Field<std::uint32_t,0x0>() = 0;
    *audio::Speech_Conversation_Field<std::uint64_t,0x8>() = 0;
    *reinterpret_cast<std::int32_t*>(&audio::Speech_Conversation_Phase()) = -1;
    return 0;
}
REIMPL_REPLACE(0x1407ef6a0, leaf::Reset_Global_State_ADA);


} // namespace leaf

namespace leaf {
// RTTI verified vtable restoration; lea rax deliberately returns the table.
void* Restore_Console_Singleton_ADA() {
    return engine::console::Restore_Holder_Table();
}
// Registration is owned by game/console/storage.cpp.
// RTTI verified vtable restoration; lea rax deliberately returns the table.
void* Restore_Scoring_Singleton_ADA() {return engine::ai::Restore_Scoring_Holder();}
REIMPL_REPLACE(0x1407e6bc0, leaf::Restore_Scoring_Singleton_ADA);
// RTTI verified vtable restoration; lea rax deliberately returns the table.
void* Restore_AI_Type_Singleton_ADA() {return engine::ai::Restore_Personality_Holder();}
REIMPL_REPLACE(0x1407eed90, leaf::Restore_AI_Type_Singleton_ADA);
// RTTI verified vtable restoration; lea rax deliberately returns the table.
void* Restore_Pathfinder_Singleton_ADA() {
    return engine::modes::Restore_Land_Pathfinder_Holder();
}
REIMPL_REPLACE(0x1407f08d0, leaf::Restore_Pathfinder_Singleton_ADA);
// RTTI verified vtable restoration; lea rax deliberately returns the table.
void* Restore_First_Marshaller_ADA() {
    return engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::Budget);
}
REIMPL_REPLACE(0x1407f9320, leaf::Restore_First_Marshaller_ADA);
// RTTI verified vtable restoration; lea rax deliberately returns the table.
void* Restore_Second_Marshaller_ADA() {
    return engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::Reinforcement);
}
REIMPL_REPLACE(0x1407f9380, leaf::Restore_Second_Marshaller_ADA);
} // namespace leaf
