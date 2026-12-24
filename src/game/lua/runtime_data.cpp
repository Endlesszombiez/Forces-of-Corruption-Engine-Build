#include "game/lua/lua50.hpp"
namespace lua50 {
// Verified original nil value is sixteen zero bytes. Keep one stable identity
// across every API/table/VM translation unit without owning original image data.
const TObject* nilobject() {
    static const TObject nil{};
    return &nil;
}
const char* type_name(int type) {
    static constexpr const char* names[] = {"nil", "boolean", "userdata", "number", "string", "table", "function", "userdata", "thread"};
    if (type == LUA_TNONE) return "no value";
    return names[type];
}
}
