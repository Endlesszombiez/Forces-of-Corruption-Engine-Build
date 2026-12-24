#include "game/modes/terrain_grid.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/statics/static_templates.hpp"
#include "game/application/development_session.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/device_cursor.hpp"
#include "game/render/texture_cache.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// IPC handles and mapped header, as read at 140201c2b and 140201da2.
struct IPC_Block { HANDLE Mapping; HANDLE Mutex; std::uint32_t* View; };
static_assert(offsetof(IPC_Block, Mapping) == 0);
static_assert(offsetof(IPC_Block, Mutex) == 8);
static_assert(offsetof(IPC_Block, View) == 0x10);
}
namespace leaf {
bool Copy_IPC_Mapping_OO(const char* name, void* source, void* destination) {
    if(engine::development::Current().Enabled){return engine::development::Copy_Mapping(name,*static_cast<const engine::development::Mapping*>(source),*static_cast<engine::development::Mapping*>(destination));}
    auto* src = static_cast<IPC_Block*>(source);
    auto* dst = static_cast<IPC_Block*>(destination);
    if (!src->View || dst->View) return false;
    const std::uint32_t size = *src->View;
    if (dst->View) return false;
    dst->Mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, size + 0x18, name);
    if (!dst->Mapping) return false;
    dst->View = static_cast<std::uint32_t*>(MapViewOfFile(dst->Mapping, FILE_MAP_WRITE, 0, 0, 0));
    if (!dst->View) { CloseHandle(dst->Mapping); return false; }
    char mutex_name[512];
    mutex_name[0] = 0;
    const char* suffix = *reimpl::at<const char*>(0x140a14af8);
    const std::size_t bytes = std::strlen(name) + 1 + std::strlen(suffix);
    if (bytes >= sizeof mutex_name) {
        UnmapViewOfFile(dst->View); CloseHandle(dst->Mapping); return false;
    }
    reimpl::original<int (*)(char*, std::size_t, const char*, std::size_t)>(0x140785ee0)(mutex_name, bytes, name, std::strlen(name));
    suffix = *reimpl::at<const char*>(0x140a14af8);
    reimpl::original<int (*)(char*, std::size_t, const char*, std::size_t)>(0x140785df0)(mutex_name, bytes, suffix, std::strlen(suffix));
    dst->Mutex = CreateMutexA(nullptr, FALSE, mutex_name);
    const DWORD error = GetLastError();
    if (!dst->Mutex) { UnmapViewOfFile(dst->View); CloseHandle(dst->Mapping); return false; }
    if (error != ERROR_ALREADY_EXISTS) {
        dst->View[0] = size;
        for (int i = 1; i != 6; ++i) dst->View[i] = 0;
    }
    DWORD wait = WaitForSingleObject(src->Mutex, 0);
    if (wait != WAIT_TIMEOUT && wait != WAIT_FAILED) {
        std::memmove(dst->View, src->View, static_cast<std::uint64_t>(dst->View[0]) + 0x18);
        ReleaseMutex(src->Mutex);
        return true;
    }
    if (dst->View) {
        wait = WaitForSingleObject(dst->Mutex, 0);
        if (wait != WAIT_TIMEOUT && wait != WAIT_FAILED) {
            UnmapViewOfFile(dst->View); CloseHandle(dst->Mapping);
            ReleaseMutex(dst->Mutex); CloseHandle(dst->Mutex);
            dst->Mapping = nullptr; dst->Mutex = INVALID_HANDLE_VALUE; dst->View = nullptr;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140201c10, leaf::Copy_IPC_Mapping_OO);

std::int32_t Set_Device_Icon_Cursor_OO(void* object,void* icon,std::int32_t overlay) {
    return engine::graphics::Set_Device_Icon_Cursor(static_cast<IDirect3DDevice9*>(object),static_cast<HICON>(icon),overlay);
}
} // namespace leaf

#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/chunk/chunk_writer.hpp"
#include <algorithm>
#include <vector>
#include <cmath>
#include <emmintrin.h>
namespace {
// Threat grid: 1406558de, 140655b5c and 14065611f establish the array and dimensions.
struct Threat_Layer_OO { std::int32_t* Values; std::uint8_t Padding[0x10]; };
static_assert(sizeof(Threat_Layer_OO) == 0x18);
static_assert(offsetof(Threat_Layer_OO, Values) == 0);
struct Threat_Grid_OO {
    std::uint8_t Padding00[0x70]; Threat_Layer_OO* Layers;
    std::uint8_t Padding78[0x28]; float OriginX; float OriginY;
    std::uint8_t PaddingA8[8]; std::int32_t Width; std::int32_t Height;
    float CellWidth; float CellHeight;
};
static_assert(offsetof(Threat_Grid_OO, Layers) == 0x70);
static_assert(offsetof(Threat_Grid_OO, OriginX) == 0xa0);
static_assert(offsetof(Threat_Grid_OO, OriginY) == 0xa4);
static_assert(offsetof(Threat_Grid_OO, Width) == 0xb0);
static_assert(offsetof(Threat_Grid_OO, Height) == 0xb4);
static_assert(offsetof(Threat_Grid_OO, CellWidth) == 0xb8);
static_assert(offsetof(Threat_Grid_OO, CellHeight) == 0xbc);
struct Player_Grid_OO { std::uint8_t Padding[0x48]; std::int32_t Layer; std::int32_t Player; };
static_assert(offsetof(Player_Grid_OO, Layer) == 0x48);
static_assert(offsetof(Player_Grid_OO, Player) == 0x4c);
struct Cell_Node_OO { Cell_Node_OO* Next; Cell_Node_OO* Previous; std::uint32_t Cell; };
static_assert(offsetof(Cell_Node_OO, Next) == 0);
static_assert(offsetof(Cell_Node_OO, Cell) == 0x10);
struct Cell_List_OO { void* Proxy; Cell_Node_OO* Head; };
static_assert(offsetof(Cell_List_OO, Head) == 8);
struct Terrain_Cell_OO { std::uint8_t Padding[0x10]; std::uint8_t Flags; std::uint8_t Tail[0xb]; };
static_assert(offsetof(Terrain_Cell_OO, Flags) == 0x10);
static_assert(sizeof(Terrain_Cell_OO) == 0x1c);
struct Terrain_Grid_OO {
    std::int32_t Width; std::int32_t Height; float CellWidth; float CellHeight;
    float OffsetX; float OffsetY; Terrain_Cell_OO* Cells;
};
static_assert(offsetof(Terrain_Grid_OO, Width) == 0);
static_assert(offsetof(Terrain_Grid_OO, Height) == 4);
static_assert(offsetof(Terrain_Grid_OO, CellWidth) == 8);
static_assert(offsetof(Terrain_Grid_OO, CellHeight) == 0xc);
static_assert(offsetof(Terrain_Grid_OO, OffsetX) == 0x10);
static_assert(offsetof(Terrain_Grid_OO, OffsetY) == 0x14);
static_assert(offsetof(Terrain_Grid_OO, Cells) == 0x18);
std::int32_t Truncate_OO(float value) { return _mm_cvttss_si32(_mm_set_ss(value)); }
std::int32_t Mode_Type_OO(game::GameModeClass*& mode) {
    if (!mode) return *engine::modes::Manager_Field<std::int32_t,0x1c>();
    const auto type = static_cast<std::int32_t>(mode->Get_Sub_Mode_Type());
    mode = game::Active_Game_Mode();
    return type;
}
bool Terrain_Allows_OO(const float* point, std::uint8_t mask) {
    auto* grid = reinterpret_cast<Terrain_Grid_OO*>(&engine::modes::Terrain_Grid());
    const auto x = Truncate_OO((point[0] + grid->OffsetX) / grid->CellWidth);
    const auto y = Truncate_OO((point[1] + grid->OffsetY) / grid->CellHeight);
    if (x < 0 || x >= grid->Width || y < 0 || y >= grid->Height) return false;
    const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(y) * grid->Width + x);
    auto* cell = grid->Cells + index;
    return cell && !(cell->Flags & mask);
}
void Cell_Position_OO(Threat_Grid_OO* grid, std::int32_t x, std::int32_t y, float* point) {
    point[2] = 0.0f;
    point[1] = grid->OriginY - (static_cast<float>(y) + 0.5f) * grid->CellHeight;
    point[0] = (static_cast<float>(x) + 0.5f) * grid->CellWidth + grid->OriginX;
}
struct Grid_Bounds_OO { std::int32_t X0, X1, Y0, Y1; };
Grid_Bounds_OO Grid_Bounds(Threat_Grid_OO* grid, const float* rectangle) {
    const auto x0 = std::max(0, Truncate_OO((rectangle[0] - grid->OriginX) / grid->CellWidth));
    const auto x1 = std::min(grid->Width - 1, Truncate_OO(((rectangle[0] - grid->OriginX) + rectangle[2]) / grid->CellWidth));
    const auto y0 = std::max(0, Truncate_OO((grid->OriginY - (rectangle[3] + rectangle[1])) / grid->CellHeight));
    const auto y1 = std::min(grid->Height - 1, Truncate_OO((grid->OriginY - rectangle[1]) / grid->CellHeight));
    return {x0,x1,y0,y1};
}
struct Mode_Frame_OO { std::uint8_t Padding[0x10]; std::int32_t Frame; };
static_assert(offsetof(Mode_Frame_OO, Frame) == 0x10);
float Finish_Threat_Average_OO(float sum, std::uint32_t count) {
    if (static_cast<double>(sum) > 0.0) {
        count *= *engine::simulation::Synchronizer_Field<std::uint32_t,0x20>();
        sum /= static_cast<float>(static_cast<std::int32_t>(count));
    }
    return sum;
}
// GameModeClass slot 65 returns a 24-byte center/half-extent box through rdx.
// Land 1403b8150, Space 1404d77e0 and base/Galactic 14035e390 agree.
void Get_Mode_Bounds_OO(game::GameModeClass* mode, float* box) {
    using Fn = float* (*)(game::GameModeClass*, float*);
    (*reinterpret_cast<Fn* const*>(mode))[65](mode, box);
}
struct Save_Record_OO { std::uint8_t Bytes[0x78]; };
static_assert(sizeof(Save_Record_OO) == 0x78);
struct Saved_Grid_OO {
    std::uint8_t Flag; std::uint8_t Padding01[7]; game::GameModeClass* Mode;
    std::int32_t Value10; std::int32_t Value14; std::uint8_t Padding18[8];
    Save_Record_OO* Records; std::int32_t Count;
};
static_assert(offsetof(Saved_Grid_OO, Flag) == 0);
static_assert(offsetof(Saved_Grid_OO, Mode) == 8);
static_assert(offsetof(Saved_Grid_OO, Value10) == 0x10);
static_assert(offsetof(Saved_Grid_OO, Value14) == 0x14);
static_assert(offsetof(Saved_Grid_OO, Records) == 0x20);
static_assert(offsetof(Saved_Grid_OO, Count) == 0x28);
}
namespace leaf {
float* Least_Threat_In_Rectangle_OO(void* object, float* result, const float* rectangle, std::int32_t limit, void* player_object) {
    auto* grid = static_cast<Threat_Grid_OO*>(object);
    auto* player = static_cast<Player_Grid_OO*>(player_object);
    result[0] = result[1] = result[2] = 1e18f; // bits 0x5d5e0b6b
    const auto bounds = Grid_Bounds(grid, rectangle);
    float box[6]; // original +0x30..+0x48, 24-byte out record
    Get_Mode_Bounds_OO(game::Active_Game_Mode(), box);
    auto* mode = game::Active_Game_Mode();
    for (auto y = bounds.Y0; y <= bounds.Y1; ++y) {
        for (auto x = bounds.X0; x <= bounds.X1; ++x) {
            float point[3]; Cell_Position_OO(grid, x, y, point);
            // COMISS/JA rejects only ordered greater-than, including neither NaN case.
            if (std::fabs(point[0] - box[0]) > box[3] || std::fabs(point[1] - box[1]) > box[4]) continue;
            const bool visible = GameModeClass_Grid_Point_OJ(mode, player->Player, point, 1);
            mode = game::Active_Game_Mode();
            if (!visible) continue;
            if (Mode_Type_OO(mode) == 1 && !Terrain_Allows_OO(point, 0x26)) continue;
            const auto value = grid->Layers[player->Layer].Values[y * grid->Width + x];
            if (value < limit) {
                result[2] = point[2]; result[0] = point[0]; result[1] = point[1]; limit = value;
            }
        }
    }
    return result;
}
REIMPL_REPLACE(0x1406558b0, leaf::Least_Threat_In_Rectangle_OO);
float* Least_Threat_In_Cell_List_OO(void* object, float* result, void* cells, std::int32_t limit, void* player_object) {
    auto* grid = static_cast<Threat_Grid_OO*>(object);
    auto* player = static_cast<Player_Grid_OO*>(player_object);
    auto* list = static_cast<Cell_List_OO*>(cells);
    result[0] = result[1] = result[2] = 1e18f;
    float box[6]; Get_Mode_Bounds_OO(game::Active_Game_Mode(), box);
    auto* mode = game::Active_Game_Mode();
    for (auto* node = list->Head->Next; node != list->Head; node = node->Next) {
        const auto x = static_cast<std::int32_t>(node->Cell & 0xffff);
        const auto y = static_cast<std::int32_t>(node->Cell >> 16);
        float point[3]; Cell_Position_OO(grid, x, y, point);
        if (std::fabs(point[0] - box[0]) > box[3] || std::fabs(point[1] - box[1]) > box[4]) continue;
        const bool visible = GameModeClass_Grid_Point_OJ(mode, player->Player, point, 1);
        mode = game::Active_Game_Mode();
        if (!visible) continue;
        if (Mode_Type_OO(mode) == 1 && !Terrain_Allows_OO(point, 0x26)) continue;
        const auto value = grid->Layers[player->Layer].Values[y * grid->Width + x];
        if (value < limit) { result[2] = point[2]; result[0] = point[0]; result[1] = point[1]; limit = value; }
    }
    return result;
}
REIMPL_REPLACE(0x140655be0, leaf::Least_Threat_In_Cell_List_OO);
float Average_Threat_In_Rectangle_OO(void* object, const float* rectangle, void* player_object) {
    auto* grid = static_cast<Threat_Grid_OO*>(object);
    auto* player = static_cast<Player_Grid_OO*>(player_object);
    const auto bounds = Grid_Bounds(grid, rectangle);
    auto* mode = game::Active_Game_Mode();
    const std::int32_t frame = mode ? reinterpret_cast<Mode_Frame_OO*>(mode)->Frame : 0;
    float sum = 0; std::uint32_t count = 0;
    for (auto y = bounds.Y0; y <= bounds.Y1; ++y) {
        for (auto x = bounds.X0; x <= bounds.X1; ++x) {
            float point[3]; Cell_Position_OO(grid, x, y, point);
            const bool visible = GameModeClass_Grid_Point_OJ(mode, player->Player, point, 1);
            mode = game::Active_Game_Mode();
            if (Mode_Type_OO(mode) == 1 && !Terrain_Allows_OO(point, 0x22)) continue;
            if (visible) {
                const auto value = grid->Layers[player->Layer].Values[y * grid->Width + x];
                sum += static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(frame) - value));
            }
            ++count;
        }
    }
    return Finish_Threat_Average_OO(sum, count);
}
REIMPL_REPLACE(0x140655ed0, leaf::Average_Threat_In_Rectangle_OO);
float Average_Threat_In_Cell_List_OO(void* object, void* cells, void* player_object) {
    auto* grid = static_cast<Threat_Grid_OO*>(object);
    auto* list = static_cast<Cell_List_OO*>(cells);
    auto* player = static_cast<Player_Grid_OO*>(player_object);
    auto* mode = game::Active_Game_Mode();
    const std::int32_t frame = mode ? reinterpret_cast<Mode_Frame_OO*>(mode)->Frame : 0;
    float sum = 0; std::uint32_t count = 0;
    for (auto* node = list->Head->Next; node != list->Head; node = node->Next) {
        const auto x = static_cast<std::int32_t>(node->Cell & 0xffff);
        const auto y = static_cast<std::int32_t>(node->Cell >> 16);
        float point[3]; Cell_Position_OO(grid, x, y, point);
        const bool visible = GameModeClass_Grid_Point_OJ(mode, player->Player, point, 1);
        mode = game::Active_Game_Mode();
        if (Mode_Type_OO(mode) == 1 && !Terrain_Allows_OO(point, 0x22)) continue;
        if (visible) {
            const auto value = grid->Layers[player->Layer].Values[y * grid->Width + x];
            sum += static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(frame) - value));
        }
        ++count;
    }
    return Finish_Threat_Average_OO(sum, count);
}
REIMPL_REPLACE(0x1406561d0, leaf::Average_Threat_In_Cell_List_OO);
// Null path defines AL only; the successful path zero-extends the accumulated byte.
std::uint32_t Save_Grid_Records_OO(void* object, ChunkWriterClass* writer) {
    auto* self = static_cast<Saved_Grid_OO*>(object);
    if (!self->Mode) return 0;
    const auto type = static_cast<std::int32_t>(self->Mode->Get_Sub_Mode_Type());
    const auto count = self->Count;
    bool ok = writer->Begin_Chunk(5);
    ok &= writer->Begin_Micro_Chunk(0); ok &= writer->Write(&self->Flag, 1, nullptr); ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1); ok &= writer->Write(&type, 4, nullptr); ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2); ok &= writer->Write(&self->Value10, 4, nullptr); ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3); ok &= writer->Write(&self->Value14, 4, nullptr); ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(6); ok &= writer->Write(&count, 4, nullptr); ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    for (std::int32_t i = 0; i < self->Count; ++i) {
        ok &= writer->Begin_Chunk(4); ok &= Save_Flags_And_Arrays_OL(self->Records + i, writer); ok &= writer->End_Chunk();
    }
    return static_cast<std::uint32_t>(ok);
}
REIMPL_REPLACE(0x140495720, leaf::Save_Grid_Records_OO);
}

namespace {
// InstantiatedGoalClass (ctor 140691660, vtable 1408b6cd8) inherits RefCountClass.
// Slots 0/1 are 1401f92b0/1401f92c0, both return the 32-bit reference count.
// The comparator 1407220c0 consumes the two by-value smart-pointer references.
void Goal_AddRef_OO(void* goal) {
    if (goal) (*reinterpret_cast<std::uint32_t (** const*)(void*)>(goal))[0](goal);
}
void Goal_Release_OO(void* goal) {
    if (goal) (*reinterpret_cast<std::uint32_t (** const*)(void*)>(goal))[1](goal);
}
void Goal_Assign_OO(void** destination, void* const* source) {
    if (*destination != *source) {
        Goal_Release_OO(*destination);
        void* value = *source; // Reload after Release, as in the original.
        *destination = value;
        Goal_AddRef_OO(value);
    }
}
// Track the last defined RAX for heap paths ending in a refcount call.
void Heap_AddRef_OO(void* goal, std::uintptr_t& result) {
    if (goal) result = (*reinterpret_cast<std::uint32_t (** const*)(void*)>(goal))[0](goal);
}
void Heap_Release_OO(void* goal, std::uintptr_t& result) {
    if (goal) result = (*reinterpret_cast<std::uint32_t (** const*)(void*)>(goal))[1](goal);
}
void Heap_Assign_OO(void** destination, void* const* source, std::uintptr_t& result) {
    if (*destination != *source) {
        Heap_Release_OO(*destination, result);
        void* value = *source;
        *destination = value;
        Heap_AddRef_OO(value, result);
    }
}
bool Goal_Compare_OO(bool (*compare)(void**, void**), void* first, void* second) {
    // Callers establish their own exact AddRef order before using this helper.
    return compare(&first, &second);
}
}
namespace leaf {
void** Insertion_Sort_Goals_OO(void** first, void** last, bool (*compare)(void**, void**)) {
    if (first == last || first + 1 == last) return last;
    for (auto* next = first + 1; next != last; ++next) {
        void* value = *next; Goal_AddRef_OO(value);
        void* head = *first; Goal_AddRef_OO(head);
        Goal_AddRef_OO(value);
        if (Goal_Compare_OO(compare, value, head)) {
            for (auto* hole = next; hole != first; --hole) Goal_Assign_OO(hole, hole - 1);
            Goal_Assign_OO(first, &value);
        } else {
            auto* hole = next;
            for (;;) {
                void* previous = hole[-1]; Goal_AddRef_OO(previous);
                Goal_AddRef_OO(value);
                if (!Goal_Compare_OO(compare, value, previous)) break;
                Goal_Assign_OO(hole, hole - 1);
                --hole;
            }
            Goal_Assign_OO(hole, &value);
        }
        Goal_Release_OO(value);
    }
    return last;
}
REIMPL_REPLACE(0x140720180, leaf::Insertion_Sort_Goals_OO);
std::uintptr_t Adjust_Goal_Heap_OO(void** first, std::int64_t top, std::uint64_t length, void** value, bool (*compare)(void**, void**)) {
    std::uintptr_t result = 0;
    const auto bottom_parent = static_cast<std::int64_t>(length - 1) >> 1;
    auto hole = top;
    while (hole < bottom_parent) {
        auto child = hole * 2 + 2;
        void* left = first[child - 1]; Heap_AddRef_OO(left, result);
        void* right = first[child]; Heap_AddRef_OO(right, result);
        if ((result = Goal_Compare_OO(compare, right, left)) != 0) child = hole * 2 + 1;
        Heap_Assign_OO(first + hole, first + child, result);
        hole = child;
    }
    if (hole == bottom_parent && (length & 1) == 0) {
        Heap_Assign_OO(first + hole, first + length - 1, result);
        hole = static_cast<std::int64_t>(length - 1);
    }
    while (top < hole) {
        const auto parent = (hole - 1) >> 1;
        void* item = *value; Heap_AddRef_OO(item, result);
        void* above = first[parent]; Heap_AddRef_OO(above, result);
        if ((result = Goal_Compare_OO(compare, above, item)) == 0) break;
        Heap_Assign_OO(first + hole, first + parent, result);
        hole = parent;
    }
    Heap_Assign_OO(first + hole, value, result);
    return result;
}
REIMPL_REPLACE(0x140720cf0, leaf::Adjust_Goal_Heap_OO);
std::uintptr_t Make_Goal_Heap_OO(void** first, void** last, bool (*compare)(void**, void**)) {
    std::uintptr_t result = 0;
    const auto length = static_cast<std::uint64_t>(last - first);
    auto parent = (last - first) >> 1;
    while (parent > 0) {
        --parent;
        void* value = first[parent]; Heap_AddRef_OO(value, result);
        result = Adjust_Goal_Heap_OO(first, parent, length, &value, compare);
        Heap_Release_OO(value, result);
    }
    return result;
}
REIMPL_REPLACE(0x140720360, leaf::Make_Goal_Heap_OO);
}

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/gameobject/go_b/go_b.hpp"
namespace {
// Temporary vectors in 140285860/140523950 always start heap-owned; bit 31 never changes.
struct Pointer_Array_OO { void* VTable; void** Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(Pointer_Array_OO, Data) == 8);
static_assert(offsetof(Pointer_Array_OO, Count) == 0x10);
static_assert(offsetof(Pointer_Array_OO, CapacityFlags) == 0x14);
static_assert(sizeof(Pointer_Array_OO) == 0x18);
void Free_Pointer_Array_OO(Pointer_Array_OO& array) {
    if (array.Data) {
        if (array.CapacityFlags & 0x80000000) HeapFree(GetProcessHeap(), 0, array.Data);
        else reimpl::original<void (*)(void*)>(0x140769c94)(array.Data);
    }
}
void Resize_Heap_Array_OO(Pointer_Array_OO& array, std::int32_t capacity) {
    if (!capacity) {
        if (array.Data) { HeapFree(GetProcessHeap(), 0, array.Data); array.Data = nullptr; array.Count = 0; array.CapacityFlags &= 0x80000000; }
        return;
    }
    const auto bytes = static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity)) * 8;
    if (!array.Data) {
        array.Data = static_cast<void**>(HeapAlloc(GetProcessHeap(), 0, bytes)); array.Count = 0;
    } else {
        array.Data = static_cast<void**>(HeapReAlloc(GetProcessHeap(), 0, array.Data, bytes));
    }
}
void Set_Heap_Capacity_OO(Pointer_Array_OO& array, std::int32_t capacity) {
    const auto requested = capacity;
    Resize_Heap_Array_OO(array, capacity);
    if (requested) {
        array.CapacityFlags = (array.CapacityFlags & 0x80000000) | (static_cast<std::uint32_t>(requested) & 0x7fffffff);
        if (array.Count > requested) array.Count = requested;
    }
}
void Append_Heap_Array_OO(Pointer_Array_OO& array, Pointer_Array_OO* source) {
    Set_Heap_Capacity_OO(array, static_cast<std::int32_t>(static_cast<std::uint32_t>(array.Count) + source->Count));
    for (std::int32_t i = 0; i < source->Count; ++i) {
        void** value = source->Data + i;
        const auto capacity = static_cast<std::int32_t>(array.CapacityFlags << 1) >> 1;
        if (array.Count >= capacity) Set_Heap_Capacity_OO(array, capacity + std::max(capacity / 10, 10));
        const auto index = array.Count++;
        array.Data[index] = *value;
    }
}
// GameObject fields used by type requirements and unique parent counting.
struct Requirement_Type_OO { std::uint8_t Padding[0xe4]; std::uint8_t IsUnique; };
static_assert(offsetof(Requirement_Type_OO, IsUnique) == 0xe4);
struct Requirement_Object_OO {
    std::uint8_t Padding00[0x50]; std::int32_t ID; std::uint8_t Padding54[4]; std::int32_t Owner;
    std::uint8_t Padding5c[0x23c]; Requirement_Type_OO* Type;
    std::uint8_t Padding2a0[0x10]; Requirement_Object_OO* Parent;
    std::uint8_t Padding2b8[0x7f]; std::int8_t ParentMarker;
    std::uint8_t Padding338[0x68]; std::uint8_t Flags;
};
static_assert(offsetof(Requirement_Object_OO, ID) == 0x50);
static_assert(offsetof(Requirement_Object_OO, Owner) == 0x58);
static_assert(offsetof(Requirement_Object_OO, Type) == 0x298);
static_assert(offsetof(Requirement_Object_OO, Parent) == 0x2b0);
static_assert(offsetof(Requirement_Object_OO, ParentMarker) == 0x337);
static_assert(offsetof(Requirement_Object_OO, Flags) == 0x3a0);
struct Required_Type_Record_OO { void* Unknown; void* Type; };
static_assert(sizeof(Required_Type_Record_OO) == 0x10);
static_assert(offsetof(Required_Type_Record_OO, Type) == 8);
struct Required_Types_OO { std::uint8_t Padding[0xf78]; Required_Type_Record_OO* Types; std::int32_t Count; };
static_assert(offsetof(Required_Types_OO, Types) == 0xf78);
static_assert(offsetof(Required_Types_OO, Count) == 0xf80);
struct Required_Count_OO { std::uint8_t Padding[0x10]; void** Types; std::int32_t TypeCount; std::uint8_t Padding1c[4]; std::int32_t Required; };
static_assert(offsetof(Required_Count_OO, Types) == 0x10);
static_assert(offsetof(Required_Count_OO, TypeCount) == 0x18);
static_assert(offsetof(Required_Count_OO, Required) == 0x20);
struct Mode_Objects_OO { std::uint8_t Padding[0x18]; void* Objects; };
static_assert(offsetof(Mode_Objects_OO, Objects) == 0x18);
}
namespace leaf {
bool Check_Required_Object_Types_OO(void* /*unused*/, void* object, void* required_object, void** missing) {
    auto* required = static_cast<Required_Types_OO*>(required_object);
    const auto required_count = required->Count;
    if (required_count < 1) return true;
    auto* groups = static_cast<Pointer_Array_OO*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object));
    Pointer_Array_OO all{nullptr,nullptr,0,0x80000000};
    if (groups) {
        for (std::int32_t i = 0; i < groups->Count; ++i) {
            Pointer_Array_OO contained{nullptr,nullptr,0,0x80000000};
            // DynamicVectorClass<GameObjectClass*> vtable from 1402858e2.
            engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);
            Append_Contained_Objects_CF(groups->Data[i], &contained, 0);
            Append_Heap_Array_OO(all, &contained);
            engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);
            Free_Pointer_Array_OO(contained);
        }
    }
    bool success = true;
    for (std::int32_t i = 0; i < required_count; ++i) {
        void* type = required->Types[i].Type;
        if (!type) continue;
        bool found = false;
        for (std::int32_t j = 0; j < all.Count; ++j) {
            auto* item = static_cast<Requirement_Object_OO*>(all.Data[j]);
            if (item && type == item->Type && !(item->Flags & 2)) { found = true; break; }
        }
        if (!found) { if (missing) *missing = type; success = false; break; }
    }
    Free_Pointer_Array_OO(all);
    return success;
}
REIMPL_REPLACE(0x140285860, leaf::Check_Required_Object_Types_OO);
bool Check_Required_Object_Count_OO(void* object, void* player_object, std::int32_t* output) {
    if (!player_object) return false;
    auto* self = static_cast<Required_Count_OO*>(object);
    if (self->TypeCount < 1 || self->Required < 1) return true;
    const auto owner = static_cast<Player_Grid_OO*>(player_object)->Player;
    // Each lookup can reuse the same scratch vector. Copy its entries before
    // querying another type and deduplicate marked parents across all types.
    std::vector<void*> all;
    auto* mode = reinterpret_cast<Mode_Objects_OO*>(game::Active_Game_Mode());
    for (std::int32_t i = 0; i < self->TypeCount; ++i) {
        auto* objects = static_cast<Pointer_Array_OO*>(Collect_Objects_Of_Type_BQ(mode->Objects, self->Types[i], nullptr));
        if (objects && objects->Count > 0)
            all.insert(all.end(), objects->Data, objects->Data + objects->Count);
    }
    std::vector<std::int32_t> parents;
    std::int32_t count = 0;
    for (void* object_ptr : all) {
        auto* item = static_cast<Requirement_Object_OO*>(object_ptr);
        if (!item || item->Owner != owner) continue;
        const auto chain = gameobject::Find_Chain_Object_With_Marker(reinterpret_cast<GameObjectClass*>(item));
        if (!chain && (item->Type->IsUnique == 1 || !item->Parent)) continue;
        auto* parent = item->Parent;
        if (!parent || parent->ParentMarker == -1) { ++count; continue; }
        if (std::find(parents.begin(), parents.end(), parent->ID) == parents.end()) {
            parents.push_back(parent->ID);
            ++count;
        }
    }
    if (output) *output = count;
    return count >= self->Required;
}
REIMPL_REPLACE(0x140523950, leaf::Check_Required_Object_Count_OO);
}

#include "game/events/ev_d/object_lookup_access.hpp"
namespace {
struct Faction_Change_OO {
    std::uint32_t PlanetID; std::int32_t OldOwner; std::int32_t NewOwner;
    std::uint8_t Padding0c[0xc]; std::uint32_t* Units; std::int32_t Count;
};
static_assert(offsetof(Faction_Change_OO, PlanetID) == 0);
static_assert(offsetof(Faction_Change_OO, OldOwner) == 4);
static_assert(offsetof(Faction_Change_OO, NewOwner) == 8);
static_assert(offsetof(Faction_Change_OO, Units) == 0x18);
static_assert(offsetof(Faction_Change_OO, Count) == 0x20);
struct Planet_Status_OO {
    std::uint8_t Padding00[0xc0]; Pointer_Array_OO Fleets;
    std::uint8_t PaddingD8[8]; void** Units; std::int32_t Count;
    std::uint8_t PaddingEc[0x44]; std::int32_t State;
};
static_assert(offsetof(Planet_Status_OO, Fleets) == 0xc0);
static_assert(offsetof(Planet_Status_OO, Units) == 0xe0);
static_assert(offsetof(Planet_Status_OO, Count) == 0xe8);
static_assert(offsetof(Planet_Status_OO, State) == 0x130);
struct Fleet_Status_OO { void* Unknown; Pointer_Array_OO Members; };
static_assert(offsetof(Fleet_Status_OO, Members) == 8);
struct Faction_Object_OO {
    std::uint8_t Padding00[0x58]; std::int32_t Owner; std::uint8_t Padding5c[0x5c];
    Planet_Status_OO* Planet; Fleet_Status_OO* Fleet;
    std::uint8_t PaddingC8[0x26e]; std::int8_t FleetMarker;
    std::uint8_t Padding337[0x69]; std::uint8_t Flags;
};
static_assert(offsetof(Faction_Object_OO, Owner) == 0x58);
static_assert(offsetof(Faction_Object_OO, Planet) == 0xb8);
static_assert(offsetof(Faction_Object_OO, Fleet) == 0xc0);
static_assert(offsetof(Faction_Object_OO, FleetMarker) == 0x336);
static_assert(offsetof(Faction_Object_OO, Flags) == 0x3a0);
void* Combatant_Interface_OO(void* object) {
    // GameObjectClass slot 2, 140395ac0: Query_Interface(self,int32). Interface 19 is CombatantBehaviorClass.
    using Fn = void* (*)(void*, std::int32_t);
    return (*reinterpret_cast<Fn* const*>(object))[2](object, 19);
}
std::uint8_t Combatant_Active_OO(void* behavior) {
    // CombatantBehaviorClass slot 39: 140638430; Base 1402457e0,
    // Squadron 14013b7d0 and Company 1406cc030 all take only self and define AL.
    using Fn = std::uint8_t (*)(void*);
    return (*reinterpret_cast<Fn* const*>(behavior))[39](behavior);
}
void Combatant_Add_OO(void* behavior) {
    // Combatant/Base slots 0: 1404c2ee0 / 14033fb50 (self, uint32 count return).
    using Fn = std::uint32_t (*)(void*);
    (*reinterpret_cast<Fn* const*>(behavior))[0](behavior);
}
void Combatant_Release_OO(void* behavior) {
    // Combatant/Base slots 1: 1404c2f00 / 140340890.
    using Fn = std::uint32_t (*)(void*);
    (*reinterpret_cast<Fn* const*>(behavior))[1](behavior);
}
}
namespace leaf {
bool Has_Active_Force_After_Owner_Change_OO(void* registry, void* change) {
    auto* c = static_cast<Faction_Change_OO*>(change);
    if (!c) return false;
    void* resolver = *engine::simulation::Auto_Resolve_Field<void*,0x0>();
    // AutoResolveClass slot 28 (vtable 1408755b8, ctor 140490de0), 14060c650 returns movzx eax byte +8.
    using ResolveFn = std::uint32_t (*)(void*);
    if ((*reinterpret_cast<ResolveFn* const*>(resolver))[28](resolver)) return true;
    if (c->OldOwner == c->NewOwner) return false;
    auto* planet = static_cast<Faction_Object_OO*>(collision::Find_Object_By_Id(registry, c->PlanetID));
    bool active = false;
    for (std::int32_t i = 0; i < c->Count; ++i) {
        auto* unit = static_cast<Faction_Object_OO*>(collision::Find_Object_By_Id(registry, c->Units[i]));
        if (!unit || (unit->Flags & 2)) continue;
        void* combatant = Combatant_Interface_OO(unit);
        if (!combatant) continue;
        Combatant_Add_OO(combatant);
        const auto state = Combatant_Active_OO(combatant);
        if (state == 1) { active = true; Combatant_Release_OO(combatant); break; }
        Combatant_Release_OO(combatant);
    }
    auto* fleets = static_cast<Pointer_Array_OO*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(planet));
    if (fleets) for (std::int32_t i = 0; i < fleets->Count; ++i) {
        auto* fleet = static_cast<Faction_Object_OO*>(fleets->Data[i]);
        if ((fleet->Flags & 2) || fleet->Owner != c->OldOwner) continue;
        void* combatant = Combatant_Interface_OO(fleet);
        if (combatant) {
            Combatant_Add_OO(combatant);
            if (Combatant_Active_OO(combatant) == 1) {
                active = true; Combatant_Release_OO(combatant); break;
            }
        }
        if (fleet->FleetMarker != -1) {
            Pointer_Array_OO* members = fleet->Fleet ? &fleet->Fleet->Members : nullptr;
            if (members) for (std::int32_t j = 0; j < members->Count; ++j) {
                void* unit = members->Data[j];
                if (!unit) continue;
                void* child = Combatant_Interface_OO(unit);
                if (!child) continue;
                Combatant_Add_OO(child);
                if (Combatant_Active_OO(child) == 1) {
                    active = true; Combatant_Release_OO(child); break;
                }
                Combatant_Release_OO(child);
            }
        }
        if (active) { if (combatant) Combatant_Release_OO(combatant); break; }
        if (combatant) Combatant_Release_OO(combatant);
    }
    auto* status = planet->Planet;
    if (!status->State) {
        for (std::int32_t i = 0; i < status->Count; ++i) {
            auto* unit = static_cast<Faction_Object_OO*>(status->Units[i]);
            if (unit->Flags & 2) continue;
            void* combatant = Combatant_Interface_OO(unit);
            if (!combatant) continue;
            Combatant_Add_OO(combatant);
            if (Combatant_Active_OO(combatant) == 1) {
                if (unit->Owner == c->OldOwner) { Combatant_Release_OO(combatant); return false; }
                Combatant_Release_OO(combatant); return active;
            }
            Combatant_Release_OO(combatant);
        }
        return false;
    }
    return active;
}
REIMPL_REPLACE(0x1402becb0, leaf::Has_Active_Force_After_Owner_Change_OO);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/statics/msvc_stl.hpp"
#include <limits>
namespace {
// alAssetManager, constructor 1401419f0; RTTI vtable 140819530.
// Embedded vector vtables identify alRenderable (+8), alAnim (+20), alEmitter (+38).
struct Asset_Node_OO { Asset_Node_OO* Next; std::uint8_t Padding08[0x28]; void* Asset; };
static_assert(offsetof(Asset_Node_OO, Next) == 0);
static_assert(offsetof(Asset_Node_OO, Asset) == 0x30);
struct Asset_Map_OO { std::uint8_t Padding00[8]; Asset_Node_OO* Head; std::uint8_t Tail10[0x30]; };
static_assert(offsetof(Asset_Map_OO, Head) == 8);
static_assert(sizeof(Asset_Map_OO) == 0x40);
struct Asset_Manager_OO {
    void* VTable; Pointer_Array_OO Renderables; Pointer_Array_OO Animations; Pointer_Array_OO Emitters;
    Asset_Map_OO Textures; game_stl::Vector<void*> References;
    std::uint8_t PaddingA8[0x108]; Pointer_Array_OO Strings;
};
static_assert(offsetof(Asset_Manager_OO, VTable) == 0);
static_assert(offsetof(Asset_Manager_OO, Renderables) == 8);
static_assert(offsetof(Asset_Manager_OO, Animations) == 0x20);
static_assert(offsetof(Asset_Manager_OO, Emitters) == 0x38);
static_assert(offsetof(Asset_Manager_OO, Textures) == 0x50);
static_assert(offsetof(Asset_Manager_OO, References) == 0x90);
static_assert(offsetof(Asset_Manager_OO, Strings) == 0x1b0);
void Release_Asset_Array_OO(Pointer_Array_OO& array) {
    for (std::int32_t i = 0; i < array.Count; ++i) {
        if (array.Data[i]) { Goal_Release_OO(array.Data[i]); array.Data[i] = nullptr; }
        array.Data[i] = nullptr;
    }
}
// AIHintZoneClass ctor 1405a8cc0: +154 is the keep-on-reset flag.
struct Hint_Zone_OO { std::uint8_t Padding[0x154]; std::uint8_t Keep; };
static_assert(offsetof(Hint_Zone_OO, Keep) == 0x154);
struct Land_Hints_OO { std::uint8_t Padding[0x3a0]; game_stl::Vector<void*> Hints; };
static_assert(offsetof(Land_Hints_OO, Hints) == 0x3a0);
struct Reference_Cookie_OO { std::uint64_t Count; };
static_assert(sizeof(Reference_Cookie_OO) == 8);
static_assert(offsetof(Reference_Cookie_OO, Count) == 0);
void Free_Hint_Array_OO(void** data) {
    if (!data) return;
    auto* header = reinterpret_cast<Reference_Cookie_OO*>(data) - 1;
    auto count = header->Count;
    while (count) Goal_Release_OO(data[--count]);
    reimpl::original<void (*)(void*, std::uint64_t)>(0x140769ca4)(header, header->Count * 8 + 8);
}
void** Allocate_Hint_Array_OO(std::int32_t capacity) {
    const auto count = static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
    const auto max = (std::numeric_limits<std::uint64_t>::max)();
    const auto bytes = count > (max - 8) / 8 ? max : count * 8 + 8;
    auto* header = reimpl::original<Reference_Cookie_OO* (*)(std::uint64_t)>(0x140769c9c)(bytes);
    if (!header) return nullptr;
    header->Count = count;
    auto** data = reinterpret_cast<void**>(header + 1);
    std::memset(data, 0, count * 8);
    return data;
}
}
namespace leaf {
void LandModeClass_Reset_Hint_Zones_OO(void* object, std::uint8_t preserve) {
    auto* self = static_cast<Land_Hints_OO*>(object);
    auto& hints = self->Hints;
    auto size = [&]() { return static_cast<std::int32_t>(hints.Last - hints.First); };
    if (!preserve) {
        for (std::int32_t i = 0; i < size(); ++i) {
            reimpl::original<void (*)(void*)>(0x1405a8ef0)(hints.First[i]);
            if (hints.First[i]) { Goal_Release_OO(hints.First[i]); hints.First[i] = nullptr; }
        }
        Release_Reference_Vector_NM(&hints);
        return;
    }
    for (std::int32_t i = 0; i < size(); ++i) reimpl::original<void (*)(void*)>(0x1405a8ef0)(hints.First[i]);
    void** saved = nullptr; std::int32_t count = 0, capacity = 0;
    for (std::int32_t i = 0; i < size(); ++i) {
        void** source = hints.First + i;
        if (static_cast<Hint_Zone_OO*>(*source)->Keep) {
            if (count >= capacity) {
                const auto requested = capacity + std::max(capacity / 10, 10);
                void** grown = Allocate_Hint_Array_OO(requested);
                const auto copied = std::min(requested, capacity);
                for (std::int32_t j = 0; j < copied; ++j) Goal_Assign_OO(grown + j, saved + j);
                Free_Hint_Array_OO(saved);
                saved = grown; capacity = requested; count = std::min(count, requested);
            }
            Goal_Assign_OO(saved + count++, source);
        }
        if (hints.First[i]) { Goal_Release_OO(hints.First[i]); hints.First[i] = nullptr; }
    }
    Release_Reference_Vector_NM(&hints);
    // LandModeClass slot 51, 1403b5a60: (self,AIHintZoneClass*), returns slot-1 count.
    // The RefCountClass slots used above are AIHintZone 1401f92b0/1401f92c0.
    using AddHintFn = std::uint32_t (*)(void*, void*);
    for (std::int32_t i = 0; i < count; ++i) (*reinterpret_cast<AddHintFn* const*>(object))[51](object, saved[i]);
    Free_Hint_Array_OO(saved);
}
REIMPL_REPLACE(0x1403b7540, leaf::LandModeClass_Reset_Hint_Zones_OO);
}
