// Leaf group fs: small object factories, a game-string copy and a record copy.
// Original names are unknown for every routine; the names describe what each
// one does. Allocation goes through the game's operator new (0x140769c58), and
// constructors are called through reimpl::call, or through the recovered leaf_u
// constructors where those exist.

#include "core/hook.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"

namespace leaf_fs {
namespace {

// Source object for 0x14013e790: a game string at +0x48.
struct Named_Source {
    std::uint8_t pad_0[0x48];
    statics::GameString name_48;
};
static_assert(offsetof(Named_Source, name_48) == 0x48);

// ---- 0x14013d130 ----------------------------------------------------------
// Original name unknown. Allocates 0x68 bytes, runs the constructor 0x140197f80
// and calls 0x1401981e0 with (object, value, 0x15). The object is the
// constructor's return value (rax), not the allocation. A failed allocation
// passes a null object to the init call, as the original does, and returns null.


// ---- 0x14013dfa0 ----------------------------------------------------------
// Original name unknown. Allocates 0x110 bytes and runs the constructor
// 0x140186730 (its return value is the object; null if the allocation failed).
// Then calls 0x140187d40 with (object, first, second) and returns the object
// when that call returns true, otherwise null.


// ---- 0x14013e010 ----------------------------------------------------------
// Original name unknown. Allocates 0x60 bytes and runs the constructor
// 0x14018b120 (object is its return value, or null if the allocation failed).
// Then calls 0x14018b310 with (object, arg), also when the object is null, and
// returns the object.
// ---- 0x14013e790 ----------------------------------------------------------
// Original name unknown. Copy-constructs the game string at +0x48 of src into
// dst with the game's string copy constructor (0x14001e680) and returns dst.
void* Copy_Name_From_Source_48(void* dst, const Named_Source* src) {
    leaf::Copy_String_Construct(dst, &src->name_48);
    return dst;
}

}  // namespace
}  // namespace leaf_fs


REIMPL_REPLACE(0x14013e790, leaf_fs::Copy_Name_From_Source_48);
