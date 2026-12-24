#include "game/render/render_state.hpp"
// Leaf group id: small original routines with no direct callers (callback round,
// see CALLBACK_ROUND.txt). The original names are unknown for all of them; the
// names describe what each routine does. Routines whose callee contracts or
// return values could not be confirmed are listed in REPORT.txt, not written here.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_id/leaf_api_id.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"

namespace {

// ---- 0x140196890 ------------------------------------------------------------
// Original name unknown. Indexed copy from four global tables. Three tables hold
// 12-byte records of three dwords (0x140a70148 for rdx, 0x140a703e8 for r8,
// 0x140a70058 for r9); each present output receives its record. A fourth table
// of dwords (0x140a70550) feeds the optional fifth argument. The returned eax is
// the last dword the original loaded: the fourth table's dword when that output
// is set, otherwise the third dword of the last record copied. When no output is
// set the original returns whatever eax held on entry; this rewrite returns 0.
std::uint32_t Copy_Dword_Triple(std::uint32_t* dst, const std::uint32_t* table, std::int32_t index) {
    const std::uint32_t* src = table + static_cast<std::ptrdiff_t>(index) * 3;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    return src[2];
}

std::uint32_t Copy_Indexed_Triples_And_Dword(std::int32_t index, void* out_a, void* out_b, void* out_c,
                                             std::uint32_t* out_d) {
    std::uint32_t last = 0;
    if (out_a != nullptr) {
        last = Copy_Dword_Triple(static_cast<std::uint32_t*>(out_a), engine::graphics::Lighting_Field<std::uint32_t,0x140a70148>(), index);
    }
    if (out_b != nullptr) {
        last = Copy_Dword_Triple(static_cast<std::uint32_t*>(out_b), engine::graphics::Lighting_Field<std::uint32_t,0x140a703e8>(), index);
    }
    if (out_c != nullptr) {
        last = Copy_Dword_Triple(static_cast<std::uint32_t*>(out_c), engine::graphics::Lighting_Field<std::uint32_t,0x140a70058>(), index);
    }
    if (out_d != nullptr) {
        last = engine::graphics::Lighting_Field<std::uint32_t,0x140a70550>()[index];
        *out_d = last;
    }
    return last;
}
REIMPL_REPLACE(0x140196890, Copy_Indexed_Triples_And_Dword);

// ---- 0x14019ed50 ------------------------------------------------------------
// Original name unknown. Reads the micro chunks of an owner from a chunk reader.
// The owner's std::string at +0 receives a micro chunk with id 4 (Read_String);
// id 5 reads 4 bytes into the dword at +0x20; other ids are skipped. Each micro
// chunk is closed after its id is handled, and the loop continues while another
// micro chunk opens. Returns true in every case (al = 1), including when the
// first micro chunk does not open.
struct Micro_Chunk_Owner_Hv {
    std::string Text_0;
    std::uint32_t Value_20;
};
static_assert(sizeof(std::string) == 0x20);
static_assert(offsetof(Micro_Chunk_Owner_Hv, Value_20) == 0x20);

bool Read_Micro_Chunk_Owner(void* self, ChunkReaderClass* reader) {
    auto* owner = static_cast<Micro_Chunk_Owner_Hv*>(self);
    if (!reader->Open_Micro_Chunk()) {
        return true;
    }
    do {
        switch (reader->Cur_Micro_Chunk_Id()) {
            case 4:
                reader->Read_String(&owner->Text_0, nullptr);
                break;
            case 5:
                reader->Read(&owner->Value_20, 4, nullptr);
                break;
            default:
                break;
        }
        reader->Close_Micro_Chunk();
    } while (reader->Open_Micro_Chunk());
    return true;
}
REIMPL_REPLACE(0x14019ed50, Read_Micro_Chunk_Owner);

// ---- 0x14019edd0 and 0x14019ee50 ---------------------------------------------
// Original names unknown. Two copies of one routine on two Vector3 vectors of
// the same owner: the vector object at +0x28 (data pointer at +0x30) and the one
// at +0x40 (data pointer at +0x48). Count = chunk length / 12. The vector is
// resized to count (set count, copy old), then count * 12 bytes are read into
// its data. The read result is returned as is (bool in al).
struct Vector3_Owner_Hv {
    std::uint8_t Pad_0[0x28];
    std::uint8_t Vector_28[0x8];
    void* Data_30;
    std::uint8_t Pad_38[0x8];
    std::uint8_t Vector_40[0x8];
    void* Data_48;
};
static_assert(offsetof(Vector3_Owner_Hv, Vector_28) == 0x28);
static_assert(offsetof(Vector3_Owner_Hv, Data_30) == 0x30);
static_assert(offsetof(Vector3_Owner_Hv, Vector_40) == 0x40);
static_assert(offsetof(Vector3_Owner_Hv, Data_48) == 0x48);

bool Read_Vector3_Records_A(void* self, ChunkReaderClass* reader) {
    auto* owner = static_cast<Vector3_Owner_Hv*>(self);
    const std::int32_t count = static_cast<std::int32_t>(reader->Cur_Chunk_Length()) / 12;
    leaf::Resize_Vector3_Vector_CE_Entry(&owner->Vector_28, count, true, true);
    return reader->Read(owner->Data_30, count * 12, nullptr);
}
REIMPL_REPLACE(0x14019edd0, Read_Vector3_Records_A);

bool Read_Vector3_Records_B(void* self, ChunkReaderClass* reader) {
    auto* owner = static_cast<Vector3_Owner_Hv*>(self);
    const std::int32_t count = static_cast<std::int32_t>(reader->Cur_Chunk_Length()) / 12;
    leaf::Resize_Vector3_Vector_CE_Entry(&owner->Vector_40, count, true, true);
    return reader->Read(owner->Data_48, count * 12, nullptr);
}
REIMPL_REPLACE(0x14019ee50, Read_Vector3_Records_B);

// ---- 0x1401a0cc0, 0x1401a0d30, 0x1401a0db0 ----------------------------------
// Original names unknown. Each reads the current chunk into one of the 72-byte
// records of the global table at 0x140a705c8 (index = the third argument; the
// first argument is never read). A record holds three 24-byte vector objects,
// each starting with its data pointer: +0 (16-bit items), +0x18 (bytes) and
// +0x30 (16-bit items). The vector is resized through an unrecovered helper,
// then the chunk bytes are read into its data.
struct Chunk_Table_Record_Hv {
    void* Data_0;
    std::uint8_t Rest_8[0x10];
    void* Data_18;
    std::uint8_t Rest_20[0x10];
    void* Data_30;
    std::uint8_t Rest_38[0x10];
};
static_assert(sizeof(Chunk_Table_Record_Hv) == 0x48);
static_assert(offsetof(Chunk_Table_Record_Hv, Data_18) == 0x18);
static_assert(offsetof(Chunk_Table_Record_Hv, Data_30) == 0x30);

Chunk_Table_Record_Hv* Chunk_Table_Record(std::int32_t index) {
    Chunk_Table_Record_Hv* base = *reimpl::at<Chunk_Table_Record_Hv*>(0x140a705c8);
    return &base[index];
}

// 0x1401a0cc0: 16-bit items, count = length / 2, resize through 0x140153b50.
bool Read_Record_Words_At_0(void*, ChunkReaderClass* reader, std::int32_t index) {
    Chunk_Table_Record_Hv* record = Chunk_Table_Record(index);
    const std::int32_t length = static_cast<std::int32_t>(reader->Cur_Chunk_Length());
    const std::int32_t count = length / 2;
    leaf::Resize_Words_TZ(static_cast<void*>(record), std::int64_t{count});
    return reader->Read(record->Data_0, count * 2, nullptr);
}
REIMPL_REPLACE(0x1401a0cc0, Read_Record_Words_At_0);

// 0x1401a0d30: bytes, count = length, resize through 0x14007ced0 (the vector
// object is at +0x18 and its data is read back from there).
bool Read_Record_Bytes_At_18(void*, ChunkReaderClass* reader, std::int32_t index) {
    Chunk_Table_Record_Hv* record = Chunk_Table_Record(index);
    const std::int32_t length = static_cast<std::int32_t>(reader->Cur_Chunk_Length());
    leaf::Resize_Zero_Bytes_UC(static_cast<void*>(&record->Data_18), std::int64_t{length});
    return reader->Read(record->Data_18, length, nullptr);
}
REIMPL_REPLACE(0x1401a0d30, Read_Record_Bytes_At_18);

// 0x1401a0db0: 16-bit items at +0x30, count = length / 2, resize through 0x140170cd0.
bool Read_Record_Words_At_30(void*, ChunkReaderClass* reader, std::int32_t index) {
    Chunk_Table_Record_Hv* record = Chunk_Table_Record(index);
    const std::int32_t length = static_cast<std::int32_t>(reader->Cur_Chunk_Length());
    const std::int32_t count = length / 2;
    leaf::Resize_Zero_Words_UB(static_cast<void*>(&record->Data_30), std::int64_t{count});
    return reader->Read(record->Data_30, count * 2, nullptr);
}
REIMPL_REPLACE(0x1401a0db0, Read_Record_Words_At_30);

// ---- 0x1401a7700 and 0x1401a7840 --------------------------------------------
// Original names unknown; the two routines are identical. Narrow to wide with the
// ANSI code page: MultiByteToWideChar(CP_ACP, 0, src, -1, dst, cch), after which
// dst[cch - 1] is set to zero. Returns E_INVALIDARG (0x80070057) for a null
// pointer or cch < 1 without touching dst, 0 when the conversion produced
// characters and E_FAIL (0x80004005) when it produced none.
using Multi_Byte_To_Wide_Fn = std::int32_t (*)(std::uint32_t, std::uint32_t, const char*, std::int32_t,
                                               wchar_t*, std::int32_t);

std::uint32_t Narrow_To_Wide_Terminated(wchar_t* dst, const char* src, std::int32_t cch) {
    if (dst == nullptr || src == nullptr || cch < 1) {
        return 0x80070057u;
    }
    const std::int32_t converted =
        (*reimpl::at<Multi_Byte_To_Wide_Fn>(reimpl::Import::KERNEL32_MultiByteToWideChar))(0, 0, src, -1, dst, cch);
    dst[cch - 1] = L'\0';
    return converted == 0 ? 0x80004005u : 0u;
}

std::uint32_t Narrow_To_Wide_Terminated_A(wchar_t* dst, const char* src, std::int32_t cch) {
    return Narrow_To_Wide_Terminated(dst, src, cch);
}
REIMPL_REPLACE(0x1401a7700, Narrow_To_Wide_Terminated_A);

std::uint32_t Narrow_To_Wide_Terminated_B(wchar_t* dst, const char* src, std::int32_t cch) {
    return Narrow_To_Wide_Terminated(dst, src, cch);
}
REIMPL_REPLACE(0x1401a7840, Narrow_To_Wide_Terminated_B);

}  // namespace
