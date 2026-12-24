#include "game/render/terrain_patch.hpp"
#include "game/render/terrain_tree.hpp"
#include "game/render/mesh_snapshot.hpp"
#include "game/render/render_state.hpp"
#include "leaf_api_bi.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ao/leaf_api_ao.hpp"
#include <windows.h>
#include <bit>
#include <cstddef>
#include <cstring>
#include <string>
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"

namespace {
// Partial recovered layouts; original names unknown.
struct LockedImage {
    std::uint8_t reserved00[0x80];
    std::uint8_t locked;
    std::uint8_t reserved81[7];
    std::uint32_t pitch;
    std::uint8_t reserved8c[4];
    std::uint8_t* pixels;
};
static_assert(offsetof(LockedImage, locked) == 0x80);
static_assert(offsetof(LockedImage, pitch) == 0x88);
static_assert(offsetof(LockedImage, pixels) == 0x90);
struct QuantizedTree {
    float minimum[3];
    float maximum[3];
    void* nodes;
    std::uint8_t reserved20[0x28];
    void* vertices;
    std::uint32_t stride;
    std::uint8_t reserved54[4];
    void* triangles;
};
static_assert(offsetof(QuantizedTree, maximum) == 0xc);
static_assert(offsetof(QuantizedTree, nodes) == 0x18);
static_assert(offsetof(QuantizedTree, vertices) == 0x48);
static_assert(offsetof(QuantizedTree, stride) == 0x50);
static_assert(offsetof(QuantizedTree, triangles) == 0x58);
struct BoundsTreeNode {
    void* parent;
    std::uint32_t index;
    std::uint8_t reserved0c[0x34];
    BoundsTreeNode* left;
    BoundsTreeNode* right;
};
static_assert(offsetof(BoundsTreeNode, index) == 8);
static_assert(offsetof(BoundsTreeNode, left) == 0x40);
static_assert(offsetof(BoundsTreeNode, right) == 0x48);
static_assert(sizeof(BoundsTreeNode) == 0x50);
struct VertexRange {
    void* buffer;
    std::uint32_t reserved08;
    std::uint32_t first;
    std::uint32_t count;
};
static_assert(offsetof(VertexRange, first) == 0xc);
static_assert(offsetof(VertexRange, count) == 0x10);
struct VertexSnapshot {
    std::uint32_t count;
    std::uint8_t reserved04[4];
    void* positions;
    void* normals;
    void* texcoords;
    void* flags;
};
static_assert(offsetof(VertexSnapshot, positions) == 8);
static_assert(offsetof(VertexSnapshot, normals) == 0x10);
static_assert(offsetof(VertexSnapshot, texcoords) == 0x18);
static_assert(offsetof(VertexSnapshot, flags) == 0x20);
static_assert(sizeof(VertexSnapshot) == 0x28);
struct TerrainTreeNode {
    std::uint32_t index;
    std::uint8_t reserved04[0x2c];
    TerrainTreeNode* left;
    TerrainTreeNode* right;
};
static_assert(offsetof(TerrainTreeNode, left) == 0x30);
static_assert(offsetof(TerrainTreeNode, right) == 0x38);
static_assert(sizeof(TerrainTreeNode) == 0x40);
struct TerrainTree {
    std::uint32_t count;
    std::uint8_t reserved04[4];
    TerrainTreeNode* root;
};
static_assert(offsetof(TerrainTree, root) == 8);
static_assert(sizeof(TerrainTree) == 0x10);
struct TerrainWaterPatch {
    std::uint32_t rectangle[4];
    float height;
    std::uint32_t vertex_count;
    std::uint32_t triangle_count;
    std::uint32_t vertex_format;
    std::uint32_t vertex_stride;
    std::uint8_t reserved24[4];
    void* vertices;
    void* indices;
};
static_assert(offsetof(TerrainWaterPatch, height) == 0x10);
static_assert(offsetof(TerrainWaterPatch, vertex_stride) == 0x20);
static_assert(offsetof(TerrainWaterPatch, vertices) == 0x28);
static_assert(offsetof(TerrainWaterPatch, indices) == 0x30);
static_assert(sizeof(TerrainWaterPatch) == 0x38);
struct DialogEntry {
    std::int32_t id;
    std::uint8_t reserved04[0xdc];
    std::uint8_t excluded;
};
struct DialogLink { DialogLink* next; DialogLink* previous; DialogEntry* entry; };
struct DialogOwner {
    std::uint8_t reserved00[0x90];
    DialogLink* sentinel;
    std::uint64_t count;
};
struct DialogKind {
    std::uint8_t reserved00[0x30];
    std::uint32_t kind;
};
static_assert(offsetof(DialogKind, kind) == 0x30);
struct ControlFlag {
    std::uint8_t reserved00[0x138];
    std::uint8_t flag;
};
static_assert(offsetof(DialogEntry, excluded) == 0xe0);
static_assert(offsetof(DialogLink, entry) == 0x10);
static_assert(offsetof(DialogOwner, sentinel) == 0x90);
static_assert(offsetof(DialogOwner, count) == 0x98);
static_assert(offsetof(ControlFlag, flag) == 0x138);
}
namespace leaf {
// Original names unknown. Address arithmetic below indexes pixel storage,
// with the original wrapping 32-bit row/column arithmetic (then zero extension).
void Write_Locked_Pixel(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t pixel) {
    auto* image = static_cast<LockedImage*>(self);
    if (image->locked) {
        const std::uint32_t offset = y * image->pitch + x * 4u;
        std::memcpy(image->pixels + offset, &pixel, sizeof(pixel));
    }
}
REIMPL_REPLACE(0x14018dd30, Write_Locked_Pixel);
void Read_Locked_Pixel(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t* pixel) {
    auto* image = static_cast<LockedImage*>(self);
    if (image->locked) {
        const std::uint32_t offset = y * image->pitch + x * 4u;
        std::uint32_t value;
        std::memcpy(&value, image->pixels + offset, sizeof(value));
        *pixel = value;
    }
}
REIMPL_REPLACE(0x14018dd60, Read_Locked_Pixel);


std::uint8_t Query_Quantized_Tree(void* self, void* vertices, std::uint32_t stride, void* triangles, void* query) {
    auto* tree = static_cast<QuantizedTree*>(self);
    tree->stride = stride;
    tree->triangles = triangles;
    tree->vertices = vertices;
    const auto result = static_cast<std::uint8_t>(leaf::Intersect_Quantized_Tree_VL(self, tree->nodes, static_cast<const float*>(self), tree->maximum, query));
    tree->vertices = nullptr;
    tree->stride = 0;
    tree->triangles = nullptr;
    return result;
}
REIMPL_REPLACE(0x1401a26f0, Query_Quantized_Tree);
void Number_Bounds_Tree(void* self, std::uint32_t* next) {
    auto* node = static_cast<BoundsTreeNode*>(self);
    for (;;) {
        if (!node->parent) { node->index = *next; ++*next; }
        if (!node->left) return;
        node->left->index = *next;
        ++*next;
        node->right->index = *next;
        ++*next;
        Number_Bounds_Tree(node->left, next);
        node = node->right;
    }
}
REIMPL_REPLACE(0x1401a4150, Number_Bounds_Tree);
std::uint32_t Count_Bounds_Tree(void* self) {
    const auto* node = static_cast<BoundsTreeNode*>(self);
    std::uint32_t count = 1;
    if (node->left) count = Count_Bounds_Tree(node->left) + 1u;
    if (node->right) return Count_Bounds_Tree(node->right) + count;
    return count;
}
REIMPL_REPLACE(0x1401a46f0, Count_Bounds_Tree);
bool Write_Vector3_Micro_Chunk(void* writer, std::uint8_t id, const void* vector) {
    auto* chunk = static_cast<ChunkWriterClass*>(writer);
    const auto* components = static_cast<const std::uint32_t*>(vector);
    bool result = chunk->Begin_Micro_Chunk(id);
    result &= chunk->Write(components, 4, nullptr);
    result &= chunk->Write(components + 1, 4, nullptr);
    result &= chunk->Write(components + 2, 4, nullptr);
    result &= chunk->End_Micro_Chunk();
    return result;
}
REIMPL_REPLACE(0x1401a4a70, Write_Vector3_Micro_Chunk);

void* Init_Vertex_Snapshot(void* self) {return engine::graphics::Initialize_Mesh_Snapshot(self);}
void* Init_Terrain_Tree(void* self) {
    return engine::graphics::Initialize_Terrain_Tree(self);
}
void Number_Terrain_Tree(void* self, std::uint32_t* next) {
    engine::graphics::Number_Terrain_Tree_Nodes(self,next);
}
void* Delete_Terrain_Tree(void* self, std::uint32_t flags) {
    return engine::graphics::Delete_Terrain_Tree_Node(self,flags);
}
void* Init_Terrain_Water_Patch(void* self) {
    return engine::graphics::Initialize_Terrain_Water_Pass(self);
}
void Show_Last_System_Error() {
    const DWORD error = (*reimpl::at<decltype(&GetLastError)>(reimpl::Import::KERNEL32_GetLastError))();
    char* message;
    (*reimpl::at<decltype(&FormatMessageA)>(reimpl::Import::KERNEL32_FormatMessageA))(0x1100, nullptr, error, 0x400, reinterpret_cast<char*>(&message), 0, nullptr);
    char text[256];
    (*reimpl::at<decltype(&wsprintfA)>(reimpl::Import::USER32_wsprintfA))(text, "failed with error %d: %s", error, message);
    (*reimpl::at<decltype(&MessageBoxA)>(reimpl::Import::USER32_MessageBoxA))(nullptr, text, "Error", 0);
    (*reimpl::at<decltype(&LocalFree)>(reimpl::Import::KERNEL32_LocalFree))(message);
}
REIMPL_REPLACE(0x1401bdcb0, Show_Last_System_Error);
void Set_Named_Control_Flag_138(void* self, std::int32_t id, const void* name, std::uint8_t flag) {
    auto* owner = static_cast<DialogOwner*>(self);
    if (!owner->count) return;
    for (auto* link = owner->sentinel->next; link != owner->sentinel; link = link->next) {
        auto* entry = link->entry;
        if (entry->excluded || entry->id != id) continue;
        if (entry) {
            auto* control = static_cast<ControlFlag*>(Find_Entry_By_Name(entry, static_cast<const std::string*>(name)));
            if (control) control->flag = flag;
        }
        return;
    }
}
REIMPL_REPLACE(0x1401c2690, Set_Named_Control_Flag_138);
// Both direct callers ignore RAX; the underlying 1401cb500 is a void GUI
// mutation with cleanup tails. Unlike the trampoline itself this guarded
// wrapper does not promise an integer result (its early exits preserve RAX).
void Dispatch_Dialog_Nine(void*, void* dialog, void* value, std::uint32_t index,
                          void* a5, void* a6, std::uint32_t a7,
                          std::uint8_t a8, std::uint8_t a9, std::uintptr_t a10) {
    if (dialog && static_cast<DialogKind*>(dialog)->kind == 0xb)
        Forward_Nine_To_1401cb500(reinterpret_cast<std::uintptr_t>(dialog), value,
                                index, a5, a6, a7, a8, a9, a10);
}
REIMPL_REPLACE(0x1401c3e70, Dispatch_Dialog_Nine);

}
