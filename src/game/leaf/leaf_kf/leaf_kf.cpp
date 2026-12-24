#include "game/foundation/memory.hpp"
#include "game/camera/effect_parameters.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
// Leaf group kf: small unrecovered routines of the 0x1407d6xxx-0x1407d9xxx range.
// Original names are unknown unless noted; each name describes the behaviour.
// Routines that cannot be reproduced exactly are listed in REPORT.txt, not here.

#include "game/lua/script/blocking_status.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_ke/leaf_api_ke.hpp"
#include "game/render/ref_count.hpp"

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/leaf/leaf_ack/leaf_api_ack.hpp"

namespace {

// Variadic printf-style helper at 0x1400e9400 (stream, format, ...).
using PrintfFn = std::int32_t (*)(void*, const char*, ...);
// sprintf-style formatter at 0x140048ec0 (buffer, format, ...).

// ---- ParameterClass (vtable 0x1408feba0) ----------------------------------------
// Layout written by the constructor 0x1407d8c70 and read by the Print method 0x1407d8d00.
struct ParameterObject {
    void* Vtable;               // +0x00
    std::uint32_t Field_08;     // +0x08 zeroed by the constructor (meaning unknown)
    std::uint8_t Pad_0C[4];
    const char* Name;           // +0x10 printed with %s
    const char* Description;    // +0x18 printed with %s
};
static_assert(sizeof(ParameterObject) == 0x20);
static_assert(offsetof(ParameterObject, Name) == 0x10);
static_assert(offsetof(ParameterObject, Description) == 0x18);

// ---- 0x1407d65b0: prints a header line, then every item of a pointer vector ------
// Items are ParameterClass objects; each is printed through its vtable slot 4 (0x20).
// The result is the rax left by the last call: the last item's result, or the header
// printf count when the vector is empty.
std::int32_t Print_Parameter_List(DynamicVectorClass<void*>* list, void* stream) {
    std::int32_t result = reimpl::original<PrintfFn>(0x1400e9400)(
        stream, reimpl::at<const char>(0x1408fea48));
    // The count is read again on every pass, as the original does.
    for (int index = 0; index < list->ActiveCount; ++index) {
        void* item = list->Vector[index];
        auto print = reinterpret_cast<std::int32_t (*)(void*, void*)>(
            (*static_cast<void***>(item))[4]);
        result = print(item, stream);
    }
    return result;
}
REIMPL_REPLACE(0x1407d65b0, Print_Parameter_List);

// ---- 0x1407d8c70: ParameterClass constructor (callers 1407d9a80, 1407d9ed0) -------
// Original name unknown; the class is ParameterClass from its RTTI.
void* Construct_Parameter(void* self, const char* name, const char* description) {
    auto* object = static_cast<ParameterObject*>(self);
    object->Field_08 = 0;
    *static_cast<void***>(self)=engine::camera::Parameter_Table(engine::camera::Parameter_Kind::Base);
    object->Name = name;
    object->Description = description;
    return self;
}
REIMPL_REPLACE(0x1407d8c70, Construct_Parameter);

// ---- 0x1407d8ca0: sets the RefCountClass base vtable (callers 1407d90f0, 1407d9130) --
void Set_RefCount_Vtable(void* self) {
    engine::camera::Install_Reference_Base(self);
}
REIMPL_REPLACE(0x1407d8ca0, Set_RefCount_Vtable);

// ---- 0x1407d8d00: ParameterClass::Print (vtable slot 4) --------------------------
// Slot 5 gives the parameter's type index (0 Boolean, ...). The table at 0x140a46320
// holds the type names; the line is "|name|type|description|\n" on the stream.
std::int32_t Print_Parameter(void* self, void* stream) {
    void** vtable = *static_cast<void***>(self);
    auto type_index = reinterpret_cast<std::int32_t (*)(void*)>(vtable[5]);
    const std::int32_t type = type_index(self);
    const char* const* type_names = reimpl::at<const char* const>(0x140a46320);
    auto* object = static_cast<ParameterObject*>(self);
    return reimpl::original<PrintfFn>(0x1400e9400)(
        stream, reimpl::at<const char>(0x1408febd0), object->Name, type_names[type],
        object->Description);
}
REIMPL_REPLACE(0x1407d8d00, Print_Parameter);

// ---- BlockingStatus (vtable 0x1408febe8) and its Lua member wrapper (0x1408fec98) -
struct BlockingStatusObject {
    void* Vtable;                 // +0x00
    std::uint8_t Base_08[0x20];   // base-class state, set by the base constructor
    void* Callback_28;            // +0x28 zeroed by the constructor
};
static_assert(offsetof(BlockingStatusObject, Callback_28) == 0x28);
static_assert(sizeof(BlockingStatusObject) == 0x30);

// ---- 0x1407d8d80: BlockingStatus constructor (callers 42) -----------------------
// Registers the Lua methods "IsFinished" and "Result" on the object.
void* Construct_Blocking_Status(void* self) {
    return engine::lua::Construct_Blocking_Status(self);
}

// ---- 0x1407d8fa0: BlockingStatus vtable slot 15 ----------------------------------
// Walks the chunks of |reader| (ChunkReaderClass): for each chunk with id 0 it calls
// 0x14024ab30 (reader, &Callback_28, param_2) and ANDs the results. Returns 0 or 1.
std::uint32_t Walk_Chunks_With_Callback(BlockingStatusObject* self, void* param_2,
                                        ChunkReaderClass* reader) {
    std::uint8_t all = 1;
    bool open = reader->Open_Chunk();
    while (open) {
        if (reader->Cur_Chunk_Id() == 0) {
            const std::uint8_t matched = static_cast<std::uint8_t>(leaf::Load_Lua_Value_VO(reader, &self->Callback_28, param_2));
            all &= matched;
        }
        reader->Close_Chunk();
        open = reader->Open_Chunk();
    }
    return static_cast<std::uint32_t>(all);
}
REIMPL_REPLACE(0x1407d8fa0, Walk_Chunks_With_Callback);

// ---- 0x1407d9020: BlockingStatus vtable slot 14 ----------------------------------
// Begin_Chunk(0) on the writer, a callback on the object's field, then End_Chunk.
// Returns the low byte of the combined flags (al in the original).
std::uint8_t Write_Chunk_With_Callback(BlockingStatusObject* self, void* param_2,
                                       ChunkWriterClass* writer) {
    const std::uint8_t began = writer->Begin_Chunk(0) ? 1 : 0;
    std::uint8_t combined = began & 1;
    combined &= static_cast<std::uint8_t>(leaf::Save_Script_Value_YQ(writer, self->Callback_28, param_2));
    const std::uint8_t ended = writer->End_Chunk() ? 1 : 0;
    return static_cast<std::uint8_t>(ended & combined);
}

// ---- 0x1407d9080: sets a RefCount pointer field at +0x28 (callers 23) ------------
// Releases the old value, stores the new one and AddRefs it. The original returns
// whatever the last virtual call left in rax; no caller uses it, so this is void.
struct RefCountHolder {
    std::uint8_t Pad_00[0x28];
    RefCountClass* Ref_28;      // +0x28
};
static_assert(offsetof(RefCountHolder, Ref_28) == 0x28);

void Set_Ref_Field_28(void* self, RefCountClass* value) {
    auto* holder = static_cast<RefCountHolder*>(self);
    RefCountClass* old = holder->Ref_28;
    if (old == value) {
        return;
    }
    if (old != nullptr) {
        old->Release();
    }
    holder->Ref_28 = value;
    if (value != nullptr) {
        value->AddRef();
    }
}

// ---- 0x1407d90c0: zeroes a 0x28-byte block and returns it (caller 140499560) ------
// Original name unknown.
struct ZeroedBlock40 {
    std::uintptr_t Word_00;
    std::uintptr_t Word_08;
    std::uintptr_t Word_10;
    std::uintptr_t Word_18;
    std::uintptr_t Word_20;
};
static_assert(sizeof(ZeroedBlock40) == 0x28);

void* Zero_Block_40(void* self) {
    auto* block = static_cast<ZeroedBlock40*>(self);
    block->Word_00 = 0;
    block->Word_08 = 0;
    block->Word_10 = 0;
    block->Word_18 = 0;
    block->Word_20 = 0;
    return self;
}
REIMPL_REPLACE(0x1407d90c0, Zero_Block_40);

// ---- 0x1407d8a50 and 0x1407d8b40: sums of 1.9^k-scaled evaluations ---------------
// Both scale the three floats of |point| by the factor (start 1.0, times 1.9 per step),
// evaluate 0x1407d8590 on the scaled point, divide by the factor and sum. The second
// variant sums the absolute values of the evaluations.
float Scaled_Evaluation_Sum(const float* point, std::uint32_t count) {
    if (static_cast<std::int32_t>(count) < 1) {
        return 0.0f;
    }
    float factor = 1.0f;      // [0x1407ffaf8] = 1.0
    float total = 0.0f;
    float x = point[0];
    float y = point[1];
    float z = point[2];
    std::uint32_t remaining = count;
    do {
        x = x * factor;
        y = y * factor;
        z = z * factor;
        float scaled[3] = {x, y, z};
        const float value = static_cast<float>(leaf::Gradient_Noise_ACL(scaled));
        total = total + value / factor;
        factor = factor * 1.9f;  // [0x140869964] = 1.9f
        --remaining;
    } while (remaining != 0);
    return total;
}
REIMPL_REPLACE(0x1407d8a50, Scaled_Evaluation_Sum);

float Scaled_Evaluation_Abs_Sum(const float* point, std::uint32_t count) {
    if (static_cast<std::int32_t>(count) < 1) {
        return 0.0f;
    }
    float factor = 1.0f;      // [0x1407ffaf8] = 1.0
    float total = 0.0f;
    float x = point[0];
    float y = point[1];
    float z = point[2];
    std::uint32_t remaining = count;
    do {
        x = x * factor;
        y = y * factor;
        z = z * factor;
        float scaled[3] = {x, y, z};
        const float value = std::fabs(static_cast<float>(leaf::Gradient_Noise_ACL(scaled)));
        total = total + value / factor;
        factor = factor * 1.9f;  // [0x140869964] = 1.9f
        --remaining;
    } while (remaining != 0);
    return total;
}
REIMPL_REPLACE(0x1407d8b40, Scaled_Evaluation_Abs_Sum);

// ---- CameraEffectClass family (vtables 0x1408fed50, 0x1408fedb8, 0x1408fefa0) ----
// 0x58-byte object: vtable, a dword flag at +8 zeroed, and the CameraEffectClass base
// at +0x10 (0x48 bytes) initialised by 0x1407d6400.
struct CameraEffectObject {
    void* Vtable;               // +0x00
    std::uint32_t Flag_08;      // +0x08 zeroed
    std::uint8_t Pad_0C[4];
    std::uint8_t Base_10[0x48]; // CameraEffectClass base, zeroed then passed to 0x1407d6400
};
static_assert(sizeof(CameraEffectObject) == 0x58);
static_assert(offsetof(CameraEffectObject, Base_10) == 0x10);

// ---- 0x1407d93a0: creates a camera effect of kind 0 (shake) or 1 (anime spiral) ---
// Callers 1402cdc00, 14049fd70, 1404a0140, 1404ab780. Returns null for other kinds
// or when the allocation fails.
void* Create_Camera_Effect(std::int32_t kind) {
    if (kind != 0 && kind != 1) {
        return nullptr;
    }
    void* memory = foundation::Allocate(0x58);
    if (memory == nullptr) {
        return nullptr;
    }
    auto* effect = static_cast<CameraEffectObject*>(memory);
    effect->Flag_08 = 0;
    std::memset(effect->Pad_0C, 0, sizeof(effect->Pad_0C));
    std::memset(effect->Base_10, 0, sizeof(effect->Base_10));
    *static_cast<void***>(memory)=engine::camera::Camera_Effect_Table(engine::camera::Camera_Effect_Kind::Base);
    leaf::Construct_Parameter_Ref_Vector(effect->Base_10);  // 0x1407d6400 (leaf_ke)
    if (kind == 0) {
        *static_cast<void***>(memory)=engine::camera::Camera_Effect_Table(engine::camera::Camera_Effect_Kind::Shake);
        leaf::Initialize_Camera_Shake_Parameters_ACK(memory);            // its slot 6
    } else {
        *static_cast<void***>(memory)=engine::camera::Camera_Effect_Table(engine::camera::Camera_Effect_Kind::Spiral);
        leaf::Initialize_Camera_Spiral_Parameters_ACK(memory);            // its slot 6
    }
    return memory;
}
REIMPL_REPLACE(0x1407d93a0, Create_Camera_Effect);

// ---- CameraEffectTrackerClass (vtable 0x1408fed90), 0x38 bytes ------------------
struct CameraEffectTrackerObject {
    void* Vtable;                 // +0x00
    std::uint32_t Flag_08;        // +0x08 zeroed
    std::uint8_t Pad_0C[4];
    RefCountClass* Target_10;     // +0x10 reference-counted target
    std::uint32_t Param_18;       // +0x18
    std::uint32_t Param_1C;       // +0x1c
    std::uintptr_t Field_20;      // +0x20 zeroed
    std::uintptr_t Field_28;      // +0x28 zeroed
    std::uint32_t Field_30;       // +0x30 zeroed
    std::uint8_t Pad_34[4];
};
static_assert(sizeof(CameraEffectTrackerObject) == 0x38);
static_assert(offsetof(CameraEffectTrackerObject, Target_10) == 0x10);
static_assert(offsetof(CameraEffectTrackerObject, Param_18) == 0x18);
static_assert(offsetof(CameraEffectTrackerObject, Param_1C) == 0x1c);

// Pointer vector of trackers: elements at +8 (end) and +0x10 (capacity).
struct CameraEffectTrackerList {
    std::uint8_t Pad_00[8];
    void** End_08;
    void** Capacity_10;
};
static_assert(offsetof(CameraEffectTrackerList, End_08) == 0x08);
static_assert(offsetof(CameraEffectTrackerList, Capacity_10) == 0x10);

// ---- 0x1407d92c0: creates a tracker, stores it in |list| (callers 4) -------------
// The tracker holds |target| (AddRef'd), two dwords and zeroed fields. The tracker is
// AddRef'd while it is pushed and Released at the end, as the original does. A full
// vector grows through 0x140144900(list, end, &tracker). Returns the final Release count.
std::uint64_t Create_Camera_Effect_Tracker(CameraEffectTrackerList* list, RefCountClass* target,
                                  std::uint32_t first, std::uint32_t second) {
    void* memory = foundation::Allocate(std::size_t{0x38});
    auto* tracker = static_cast<CameraEffectTrackerObject*>(memory);
    void* local = memory;
    if (tracker != nullptr) {
        tracker->Flag_08 = 0;
        *static_cast<void***>(memory)=engine::camera::Camera_Tracker_Table();
        tracker->Target_10 = nullptr;
        tracker->Param_18 = first;
        tracker->Param_1C = second;
        tracker->Field_20 = 0;
        tracker->Field_28 = 0;
        tracker->Field_30 = 0;
        // The stored target was just cleared, so only a non-null target is taken.
        if (target != nullptr) {
            tracker->Target_10 = target;
            target->AddRef();
        }
        reinterpret_cast<RefCountClass*>(memory)->AddRef();
    }
    void** end = list->End_08;
    if (end == list->Capacity_10) {
        leaf::Insert_Ref_Vector_TB(list, end, &local);
    } else {
        *end = local;
        if (local != nullptr) {
            reinterpret_cast<RefCountClass*>(local)->AddRef();
        }
        list->End_08 = end + 1;
    }
    // rax is the final Release's count (callers such as 0x140499c40 tail-forward it);
    // with a failed allocation the original leaves an unrelated value, 0 here.
    if (memory != nullptr) {
        return reinterpret_cast<RefCountClass*>(memory)->Release();
    }
    return 0;
}

// ---- 0x1407d9260: CameraEffectTrackerClass scalar deleting destructor (slot 2) ---
// Releases the target, switches the vtable to RefCountClass and frees the block when
// bit 0 of |flags| is set. Returns |self| as the original does.
void* Destroy_Camera_Effect_Tracker(void* self, std::uint32_t flags) {
    auto* tracker = static_cast<CameraEffectTrackerObject*>(self);
    *static_cast<void***>(self)=engine::camera::Camera_Tracker_Table();
    if (tracker->Target_10 != nullptr) {
        tracker->Target_10->Release();
        tracker->Target_10 = nullptr;
    }
    engine::camera::Install_Reference_Base(self);
    if ((flags & 1) != 0) {
        foundation::Deallocate_Sized(self,std::size_t{0x38});
    }
    return self;
}
REIMPL_REPLACE(0x1407d9260, Destroy_Camera_Effect_Tracker);

// ---- 0x1407d81c0: writes SavedAsserts.txt (caller 1407d6e10) --------------------
// Import slots: DeleteFileA 0x1407fd118, CreateFileA 0x1407fd428, WriteFile 0x1407fd470,
// CloseHandle 0x1407fd1d8. The file gets the count (4 bytes), then one line per record:
// "%d, %s\r\n" formatted with the record's int and text, written without the NUL.
using DeleteFileAFn = std::int32_t (*)(const char*);
using CreateFileAFn = void* (*)(const char*, std::uint32_t, std::uint32_t, void*,
                                std::uint32_t, std::uint32_t, void*);
using WriteFileFn = std::int32_t (*)(void*, const void*, std::uint32_t, std::uint32_t*, void*);
using CloseHandleFn = std::int32_t (*)(void*);

// 0x28-byte record: text as an inline buffer, or a heap pointer when the capacity is
// 0x10 or more; the int at +0x20 is printed before the text.
struct SavedAssertRecord {
    std::uint8_t Text_00[0x10];
    std::uint64_t Length_10;
    std::uint64_t Capacity_18;
    std::int32_t Code_20;
    std::uint8_t Pad_24[4];
};
static_assert(sizeof(SavedAssertRecord) == 0x28);

void Save_Asserts_File() {
    const char* path = *reimpl::at<const char*>(0x140a45ce0);
    (*reimpl::at<DeleteFileAFn>(reimpl::Import::KERNEL32_DeleteFileA))(path);

    std::uint32_t written = 0;
    void* file = (*reimpl::at<CreateFileAFn>(reimpl::Import::KERNEL32_CreateFileA))(
        path, 0x40000000u, 1u, nullptr, 2u, 0x80u, nullptr);
    if (file == reinterpret_cast<void*>(~std::uintptr_t{0})) {
        return;
    }
    // The count is copied once; the loop uses the copy, not the global.
    std::int32_t count = *reimpl::at<std::int32_t>(0x140a45d10);
    (*reimpl::at<WriteFileFn>(reimpl::Import::KERNEL32_WriteFile))(file, &count, 4, &written, nullptr);

    std::array<char, 0x2000> line{};
    for (std::int32_t index = 0; index < count; ++index) {
        SavedAssertRecord* records = *reimpl::at<SavedAssertRecord*>(0x140a45d08);
        const SavedAssertRecord* record = &records[index];
        const char* text = record->Capacity_18 < 0x10
                               ? reinterpret_cast<const char*>(record->Text_00)
                               : *reinterpret_cast<const char* const*>(record->Text_00);
        leaf::Format_Narrow_Unbounded_Flagged_IY(line.data(), "%d, %s\r\n",
                                                record->Code_20, text);
        const std::size_t length = std::strlen(line.data());
        (*reimpl::at<WriteFileFn>(reimpl::Import::KERNEL32_WriteFile))(file, line.data(),
                                                static_cast<std::uint32_t>(length), &written,
                                                nullptr);
    }
    (*reimpl::at<CloseHandleFn>(reimpl::Import::KERNEL32_CloseHandle))(file);
}
REIMPL_REPLACE(0x1407d81c0, Save_Asserts_File);

}  // namespace

// Entry points for the routines other groups forward to (see leaf_api_kf.hpp).
namespace leaf {

void* Construct_Blocking_Status(void* self) {
    return ::Construct_Blocking_Status(self);
}
REIMPL_REPLACE(0x1407d8d80, leaf::Construct_Blocking_Status);

std::uint8_t Write_Chunk_With_Callback(void* self, void* param_2, void* writer) {
    return ::Write_Chunk_With_Callback(static_cast<BlockingStatusObject*>(self), param_2,
                                       static_cast<ChunkWriterClass*>(writer));
}
REIMPL_REPLACE(0x1407d9020, leaf::Write_Chunk_With_Callback);

void Set_Ref_Field_28(void* self, void* value) {
    ::Set_Ref_Field_28(self, static_cast<RefCountClass*>(value));
}
REIMPL_REPLACE(0x1407d9080, leaf::Set_Ref_Field_28);

std::uint64_t Create_Camera_Effect_Tracker(void* list, void* target, std::uint32_t first,
                                  std::uint32_t second) {
    return ::Create_Camera_Effect_Tracker(static_cast<CameraEffectTrackerList*>(list),
                                   static_cast<RefCountClass*>(target), first, second);
}
REIMPL_REPLACE(0x1407d92c0, leaf::Create_Camera_Effect_Tracker);

}  // namespace leaf
namespace leaf { std::uint32_t Walk_Chunks_With_Callback_LG_Entry(void* self, void* context, void* reader) { return Walk_Chunks_With_Callback(static_cast<BlockingStatusObject*>(self), context, static_cast<ChunkReaderClass*>(reader)); } } // 0x1407d8fa0
namespace leaf { std::uint32_t Walk_Chunks_With_Callback_LF_Entry(void* self, void* context, void* reader) { return ::Walk_Chunks_With_Callback(static_cast<BlockingStatusObject*>(self), context, static_cast<ChunkReaderClass*>(reader)); } }  // 0x1407d8fa0

namespace leaf {void* Create_Camera_Effect_KF(std::int32_t kind){return ::Create_Camera_Effect(kind);}}

namespace leaf {void* Construct_Parameter_KF(void* self,const char* name,const char* description){return ::Construct_Parameter(self,name,description);}
std::int32_t Print_Parameter_KF(void* self,void* stream){return ::Print_Parameter(self,stream);}}
namespace leaf {void* Destroy_Camera_Effect_Tracker_KF(void* self,std::uint32_t flags){return ::Destroy_Camera_Effect_Tracker(self,flags);}}

namespace leaf {
float Accumulate_Scaled_Gradient_Noise_KF(const float* point, std::uint32_t count) {
    return ::Scaled_Evaluation_Sum(point, count);
}
} // namespace leaf
