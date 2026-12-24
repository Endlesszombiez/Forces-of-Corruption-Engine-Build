#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/datapack/dp_a/ai_data_pack.hpp"

#include <windows.h>
#include <cstring>

#include "game/foundation/dynamic_vector_add.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"

namespace {

// Global object whose +0x10 is the current frame (null before a game runs).
// Random state shared by the behavior scheduling.

std::int32_t current_frame() {
    auto* source = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    return source != nullptr ? *reinterpret_cast<std::int32_t*>(source + 0x10) : 0;
}

template <class T>
void free_storage(DynamicVectorClass<T>& v) {
    foundation::resize_trivial_vector(&v,0,false,false);
}

// These recovered member vectors have one scalar deleting slot each.
using Vector_Delete = void*(*)(void*, std::uint32_t);
void* Delete_Entry_Vector(void* object, std::uint32_t flags);
void* Delete_Bool_Vector(void* object, std::uint32_t flags);
const Vector_Delete Entry_Vector_Table[]{Delete_Entry_Vector};
const Vector_Delete Bool_Vector_Table[]{Delete_Bool_Vector};
void Install_Entry_Vector(DynamicVectorClass<PerceptionGridEntryClass*>& v) { v.VTable = const_cast<Vector_Delete*>(Entry_Vector_Table); }
void Install_Bool_Vector(DynamicVectorClass<bool>& v) { v.VTable = const_cast<Vector_Delete*>(Bool_Vector_Table); }
void Destroy_Entry_Vector(void* object) {
    auto& v = *static_cast<DynamicVectorClass<PerceptionGridEntryClass*>*>(object);
    Install_Entry_Vector(v); free_storage(v);
}
void Destroy_Bool_Vector(void* object) {
    auto& v = *static_cast<DynamicVectorClass<bool>*>(object);
    Install_Bool_Vector(v); free_storage(v);
}
void* Delete_Entry_Vector(void* object, std::uint32_t flags) {
    Destroy_Entry_Vector(object);
    if (flags & 1) foundation::Deallocate_Sized(object, 0x18);
    return object;
}
void* Delete_Bool_Vector(void* object, std::uint32_t flags) {
    Destroy_Bool_Vector(object);
    if (flags & 1) foundation::Deallocate_Sized(object, 0x18);
    return object;
}
REIMPL_REPLACE(0x140550fb0, Destroy_Entry_Vector);
REIMPL_REPLACE(0x1405511e0, Delete_Entry_Vector);
REIMPL_REPLACE(0x140551020, Destroy_Bool_Vector);
REIMPL_REPLACE(0x140551220, Delete_Bool_Vector);

}  // namespace

AIDataPackClass::AIDataPackClass() {
    Entries.Vector = nullptr;
    Entries.ActiveCount = 0;
    Entries.VectorMax = 0;
    Entries.IsAllocated = 0;
    // C++ retains the owned primary Save/Load table.
    Install_Entry_Vector(Entries);
    Install_Bool_Vector(Bools);
    Timer_20 = 0;
    Flag_24 = 0;
    NativeCacheFlags = CacheDirty;
    Triple_28[0] = 0;
    Triple_28[1] = 0;
    Timer_30 = 0;
    Timer_34 = 0;
    Flag_38 = 0;
    Flag_39 = 1;
    Value_4c = 0;
    Bools.Vector = nullptr;
    Bools.ActiveCount = 0;
    Bools.VectorMax = 0;
    Bools.IsAllocated = 0;
    for (auto& b : Block_3c) b = 0;
    // Timers start up to 300 / 150 frames in the past.
    std::int32_t frame = current_frame();
    Timer_20 = foundation::random_integer(engine::simulation::Random_State_Field<>(), 0, 0x12c) - 0x12c + frame;
    frame = current_frame();
    Timer_34 = foundation::random_integer(engine::simulation::Random_State_Field<>(), 0, 0x96) - 0x96 + frame;
}
REIMPL_CONSTRUCTOR(0x140550ed0, AIDataPackClass);

AIDataPackClass::~AIDataPackClass() {
    // C++ retains the owned primary Save/Load table.
    for (int i = 0; i < Entries.ActiveCount; ++i) {
        // Unlinks the entry from the grid, then deletes it.
        leaf::Unlink_Owner_Links_JK(Entries.Vector[i]);
        if (Entries.Vector[i] != nullptr) Entries.Vector[i]->Deleting_Destructor(1);
        Entries.Vector[i] = nullptr;
    }
    // Inlined clear of the entry vector, then the member destructors.
    free_storage(Entries);
    Install_Bool_Vector(Bools);
    free_storage(Bools);
    Install_Entry_Vector(Entries);
    free_storage(Entries);
}
REIMPL_DESTRUCTOR(0x140551090, AIDataPackClass);

void AIDataPackClass::Invalidate_Firepower_Cache() noexcept {
    NativeCacheFlags = CacheDirty | (NativeCacheFlags & CacheRefreshing);
    if (NativeCacheFlags & CacheRefreshing) NativeCacheFlags |= CacheInvalidatedDuringRefresh;
}
bool AIDataPackClass::Firepower_Cache_Valid() const noexcept {
    return NativeCacheFlags == CacheValid;
}
bool AIDataPackClass::Firepower_Cache_Matches(const float* matrix) const noexcept {
    if (!Firepower_Cache_Valid()) return false;
    float cached[12];
    std::memcpy(cached, Block_68, 16);
    std::memcpy(cached + 4, Block_78, 16);
    std::memcpy(cached + 8, Block_88, 16);
    for (int i = 0; i < 12; ++i) if (cached[i] != matrix[i]) return false;
    return true;
}
AIDataPackClass::FirepowerRefresh::FirepowerRefresh(AIDataPackClass& pack) noexcept
    : Pack(pack), Active(!(pack.NativeCacheFlags & CacheRefreshing)) {
    if (Active) Pack.NativeCacheFlags = CacheDirty | CacheRefreshing;
}
AIDataPackClass::FirepowerRefresh::~FirepowerRefresh() {
    if (Active) Pack.NativeCacheFlags = CacheDirty;
}
void AIDataPackClass::FirepowerRefresh::Commit(const float* matrix) noexcept {
    if (!Active) return;
    if (Pack.NativeCacheFlags & CacheInvalidatedDuringRefresh) {
        Pack.NativeCacheFlags = CacheDirty;
    } else {
        std::memcpy(Pack.Block_68, matrix, 16);
        std::memcpy(Pack.Block_78, matrix + 4, 16);
        std::memcpy(Pack.Block_88, matrix + 8, 16);
        Pack.NativeCacheFlags = CacheValid;
    }
    Active = false;
}

bool AIDataPackClass::Save_Fields(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Timer_20, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Flag_24, 1, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(Triple_28, 0xc, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Timer_34, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(0xf);
    ok &= writer->Write(&Flag_39, 1, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Flag_38, 1, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(Block_3c, 0x10, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Value_4c, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    if (Firepower_Cache_Valid()) {
        ok &= writer->Begin_Micro_Chunk(0xb);
        ok &= writer->Write(Block_68, 0x10, nullptr);
        ok &= writer->Write(Block_78, 0x10, nullptr);
        ok &= writer->Write(Block_88, 0x10, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140551900, AIDataPackClass, Save_Fields);

bool AIDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = Save_Fields(writer);
    // The bool count is read before the chunk begins.
    const int bool_count = Bools.ActiveCount;
    bool bools_ok = writer->Begin_Chunk(0xc);
    for (int i = 0; i < bool_count; ++i) {
        bools_ok &= writer->Begin_Micro_Chunk(4);
        bools_ok &= writer->Write(&Bools.Vector[i], 1, nullptr);
        bools_ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk() & bools_ok;
    bool entries_ok = writer->Begin_Chunk(0xd);
    for (int i = 0; i < Entries.ActiveCount; ++i) {
        entries_ok &= writer->Begin_Chunk(0xe);
        entries_ok &= static_cast<bool>(leaf::Save_Motion_Collections_OL(Entries.Vector[i], writer));
        entries_ok &= writer->End_Chunk();
    }
    return writer->End_Chunk() & entries_ok & ok;
}
REIMPL_METHOD(0x1405517d0, AIDataPackClass, Save);

bool AIDataPackClass::Load_Entries(ChunkReaderClass* reader) {
    bool ok = true;
    // The old entries are not deleted; only the array is released.
    free_storage(Entries);
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0xe) {
            void* memory = reimpl::call<void*>(0x140769c58, std::size_t{0xb8});
            auto* entry = memory != nullptr
                ? static_cast<PerceptionGridEntryClass*>(leaf::Construct_Perception_Grid_Entry_UA(memory))
                : nullptr;
            ok &= static_cast<bool>(leaf::Load_Nested_State_UG(entry, reader));
            foundation::dynamic_vector_add_inline(&Entries, entry);
        } else {
            ok = false;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140551540, AIDataPackClass, Load_Entries);

bool AIDataPackClass::Load(ChunkReaderClass* reader) {
    // Loaded transforms cannot validate current threats, including partial/missing B.
    Invalidate_Firepower_Cache();
    bool ok = true;
    while (reader->Open_Chunk()) {
        const std::uint32_t id = reader->Cur_Chunk_Id();
        if (id == 0) {
            bool fields_ok = true;
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 1: reader->Read(&Timer_20, 4, nullptr); break;
                case 2: reader->Read(&Flag_24, 1, nullptr); break;
                case 3: reader->Read(Triple_28, 0xc, nullptr); break;
                case 4: reader->Read(&Flag_38, 1, nullptr); break;
                case 5: reader->Read(&Timer_34, 4, nullptr); break;
                case 6: reader->Read(Block_3c, 0x10, nullptr); break;
                case 7: reader->Read(&Value_4c, 4, nullptr); break;
                case 0xb:
                    fields_ok &= reader->Read(Block_68, 0x10, nullptr);
                    fields_ok &= reader->Read(Block_78, 0x10, nullptr);
                    fields_ok &= reader->Read(Block_88, 0x10, nullptr);
                    break;
                case 0xf: reader->Read(&Flag_39, 1, nullptr); break;
                default: fields_ok = false; break;
                }
                reader->Close_Micro_Chunk();
            }
            ok &= fields_ok;
        } else if (id == 0xc) {
            bool bools_ok = true;
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 4) {
                    bool value;
                    bools_ok &= reader->Read(&value, 1, nullptr);
                    if (bools_ok) {
                        // Out-of-line DynamicVectorClass<bool>::Resize(capacity, set_count,
                        // copy_old), the bool variant of set_dword_vector_capacity.
                        if (Bools.ActiveCount >= Bools.VectorMax) {
                            const int max = Bools.VectorMax;
                            const int step = max / 10 < 10 ? 10 : max / 10;
                            leaf::Resize_Bool_Vector_PO(&Bools, static_cast<std::uint32_t>(max + step), char{0}, char{1});
                        }
                        Bools.Vector[Bools.ActiveCount] = value;
                        ++Bools.ActiveCount;
                    }
                }
                reader->Close_Micro_Chunk();
            }
            ok &= bools_ok;
        } else if (id == 0xd) {
            ok &= Load_Entries(reader);
        } else {
            ok = false;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140551260, AIDataPackClass, Load);
