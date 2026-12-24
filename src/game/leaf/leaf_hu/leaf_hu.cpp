#include "game/render/scene_render_settings.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/display_enumeration.hpp"
// Leaf group hu: small original routines with no direct callers (callback
// round, see CALLBACK_ROUND.txt). Original names are unknown for all of them;
// the names describe what each routine does. Routines whose callees or vtable
// classes could not be confirmed are listed in REPORT.txt, not written here.

#include "core/hook.hpp"

#include <xmmintrin.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"

namespace {

// ---- 0x1401802b0 ------------------------------------------------------------
// Original name unknown (forwarded to by the tiny thunk at 0x14013d690). The
// global pointer at 0x140a6fe68 names a cursor object. It hands out 2-byte
// slots: *out_address = base + index * 2 (base at +0x20, index at +0x34), and
// *out_value = the dword at +0x30 before the update. Then delta (ecx) is added
// to both the dword at +0x30 and the index. rax still holds the base at the ret.

// Returns the old counter (eax at the ret).
std::uint32_t Advance_Stride2_Cursor(std::int32_t delta, void** out_address, std::int32_t* out_value) {
    return engine::graphics::Advance_Primitive_Indices(delta,out_address,out_value);
}

// ---- 0x140180540 ------------------------------------------------------------
// Original name unknown (forwarded to by the tiny thunk at 0x14013d710). Same
// cursor pattern as above on the global pointer at 0x140a6fe78, with 36-byte
// slots: base at +0x28, value at +0x38, index at +0x3c. The index is
// sign-extended before the multiplication (movsxd), so a negative index walks
// backwards.

// Returns the old counter (eax at the ret).
std::uint32_t Advance_Stride36_Cursor(std::int32_t delta, void** out_address, std::int32_t* out_value) {
    return engine::graphics::Advance_Primitive_Vertex_36(delta,out_address,out_value);
}

// ---- 0x140189af0 ------------------------------------------------------------
// Original name unknown. Frees the two heap blocks owned by the object at rcx
// (qword at +0 and +8) with operator delete (0x140769c94); each pointer is
// cleared after its block is freed, and a null pointer is skipped.
struct Owned_Pair_Hu {
    void* First_0;
    void* Second_8;
};
static_assert(offsetof(Owned_Pair_Hu, First_0) == 0x0);
static_assert(offsetof(Owned_Pair_Hu, Second_8) == 0x8);

void Release_Owned_Pair(void* self) {
    auto* pair = static_cast<Owned_Pair_Hu*>(self);
    if (pair->First_0 != nullptr) {
        reimpl::call<void>(0x140769c94, pair->First_0);
        pair->First_0 = nullptr;
    }
    if (pair->Second_8 != nullptr) {
        reimpl::call<void>(0x140769c94, pair->Second_8);
        pair->Second_8 = nullptr;
    }
}
REIMPL_REPLACE(0x140189af0, Release_Owned_Pair);

// ---- Registry writes (import slot 0x1407fd030) -----------------------------
// The import slot takes the arguments of RegSetValueExA: (key, name, reserved
// = 0, type, data, size). The name of the import is an inference from these
// arguments; the call goes through the game's slot with the same registers.
// A nonzero status becomes E_FAIL (0x80004005), zero becomes S_OK.
using Registry_Set_Value_Fn = std::int32_t (*)(void* key, const char* name, std::uint32_t reserved,
                                               std::uint32_t type, const void* data, std::uint32_t size);

// ---- 0x1401a6fe0 ------------------------------------------------------------
// Original name unknown. Writes the NUL-terminated text r8 as a REG_SZ value
// (type 1) with size strlen + 1. A null text returns E_INVALIDARG (0x80070057)
// without calling anything.
std::uint32_t Registry_Set_String_Value(void* key, const char* name, const char* text) {
    if (text == nullptr) {
        return 0x80070057u;
    }
    const auto size = static_cast<std::uint32_t>(std::strlen(text) + 1);
    const std::int32_t status =
        (*reimpl::at<Registry_Set_Value_Fn>(reimpl::Import::ADVAPI32_RegSetValueExA))(key, name, 0, 1, text, size);
    return status != 0 ? 0x80004005u : 0u;
}
REIMPL_REPLACE(0x1401a6fe0, Registry_Set_String_Value);

// ---- 0x1401a7040 and 0x1401a70d0 --------------------------------------------
// Original names unknown; both bodies are identical. Writes the dword r8d as a
// REG_DWORD value (type 4, size 4). The original stores r8d in its own shadow
// slot and passes that address as the data, which is the local copy here.
std::uint32_t Registry_Set_Dword_Value(void* key, const char* name, std::uint32_t value) {
    std::uint32_t data = value;
    const std::int32_t status =
        (*reimpl::at<Registry_Set_Value_Fn>(reimpl::Import::ADVAPI32_RegSetValueExA))(key, name, 0, 4, &data, 4);
    return status != 0 ? 0x80004005u : 0u;
}
REIMPL_REPLACE(0x1401a7040, Registry_Set_Dword_Value);
REIMPL_REPLACE(0x1401a70d0, Registry_Set_Dword_Value);

// ---- 0x140196990 ------------------------------------------------------------
// Original name unknown. Takes a pointer to three floats (x, y, z). Stores them
// into the globals at 0x140a12b30, 0x140a12b34 and 0x140a12b38, then packs the
// colour (scale 255.0, the constant at 0x1408054e8) into the dword at
// 0x140a70050. The packed value is byte0 = z, byte1 = y, byte2 = x and
// byte3 = 0xff. Float-to-int conversion truncates like cvttss2si.
namespace {
std::int32_t Truncate_Float_To_Int(float value) {
    return _mm_cvttss_si32(_mm_set_ss(value));
}
}  // namespace

void Store_Float3_And_Packed_Color(const float* rgb) {
 engine::graphics::Store_Scene_Background(rgb);
}

// ---- 0x14018ad60 ------------------------------------------------------------
// Original name unknown. Calls 0x14018ada0 with the object (rcx) and the
// suffix ".fx" (0x14081b20c). When that returns null, it calls again with the
// suffix ".fxo" (0x14081b210) and returns that result, which is what the
// original's tail jump does. Both results are returned at full width (rax).
void* Lookup_With_Fx_Fallback(void* self) {
    void* first = static_cast<void*>(leaf::Load_Shader_File_VD(reinterpret_cast<const char *>(self), reimpl::at<const char>(0x14081b20c)));
    if (first != nullptr) {
        return first;
    }
    return static_cast<void*>(leaf::Load_Shader_File_VD(reinterpret_cast<const char *>(self), reimpl::at<const char>(0x14081b210)));
}
REIMPL_REPLACE(0x14018ad60, Lookup_With_Fx_Fallback);

}  // namespace
namespace leaf { std::uint32_t Advance_Stride2_Cursor_LI_Entry(std::int32_t delta, void** address, std::int32_t* value) { return Advance_Stride2_Cursor(delta, address, value); } } // 0x1401802b0
