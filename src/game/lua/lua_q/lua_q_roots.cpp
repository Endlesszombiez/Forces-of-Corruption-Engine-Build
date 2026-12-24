// Petroglyph save-game writer, part 2: the root protos. DumpRootProtos (0x1407c0c10)
// lists every registered Proto in a root list kept in three image globals, marks
// the protos that are children of other registered protos (MarkChildProtos,
// 0x1407c26f0), writes the number of unmarked roots and then each of them. The
// list is freed afterwards and G->petroglyph_68 is set, so the roots are written
// once per state.
//
// The root list is the petroglyph globals 0x140a45890 (capacity, int),
// 0x140b3cd68 (count, int) and 0x140b3cd70 (array of 16-byte RootEntry records).
// They are writable image data, read and written at run time.

#include "leaf_api_lua_q.hpp"

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"
#include "game/lua/lua_e/leaf_api_lua_e.hpp"
#include "game/lua/lua_q/lua_q_common.hpp"

#include <cstdint>
#include "game/lua/lua_api.hpp"

using namespace lua50;
using lua_q::DumpBlock;
using lua_q::DumpState;

namespace {

// One root list record: the Proto and its visited flag (set once the proto is found
// as a child of another registered proto).
struct RootEntry {
    Proto* proto;
    int visited;
};
static_assert(sizeof(RootEntry) == 0x10 && offsetof(RootEntry, visited) == 0x8);

// Shared only by this writer and its recursive marker; no original-image data.
struct Root_List {int Capacity=0,Count=0;RootEntry* Array=nullptr;};
Root_List roots;
int& root_capacity() {return roots.Capacity;}
int& root_count() {return roots.Count;}
RootEntry*& root_array() {return roots.Array;}

}  // namespace

namespace leaf {

// Marks, among the root list, the protos that are children of f (f->p, f->sizep).
// A child found in the list with a clear flag is flagged and marked in turn.
// Petroglyph addition, original name unknown. The DumpState is only passed on.
void MarkChildProtos(Proto* f, DumpState* D) {
    for (int i = 0; i < f->sizep; ++i) {
        Proto* child = f->p[i];
        for (int k = 0; k < root_count(); ++k) {
            RootEntry& entry = root_array()[k];
            if (entry.proto == child) {
                if (entry.visited == 0) {
                    entry.visited = 1;
                    MarkChildProtos(entry.proto, D);
                }
                break;
            }
        }
    }
}

// Writes the registered protos that are not children of another one, each with
// DumpFunction (no parent source). The first save of a state writes the count of
// those roots (4 bytes) and sets G->petroglyph_68; later saves of the same state
// write a zero count only.
void DumpRootProtos(DumpState* D) {
    lua_State* L = D->L;
    global_State* g = G(L);
    if (g->petroglyph_68 != 0) {
        int zero = 0;
        DumpBlock(D, &zero, 4);
        return;
    }
    root_capacity() = 0x10;
    root_count() = 0;
    root_array() = static_cast<RootEntry*>(leaf::luaM_realloc(L, nullptr, 0, 0x100));
    for (int i = 0; i < g->nprotos; ++i) {
        Proto* p = g->protos[i];
        if (p != nullptr) {
            if (root_capacity() < root_count() + 1) {
                root_array() = static_cast<RootEntry*>(
                    leaf::luaM_growaux_(L, root_array(), &root_capacity(), 0x10, 0x7ffffffd, "Root Proto size overflow"));
            }
            int slot = root_count();
            root_count() = slot + 1;
            root_array()[slot].proto = p;
            root_array()[slot].visited = 0;
        }
    }
    for (int i = 0; i < g->nprotos; ++i) {
        Proto* p = g->protos[i];
        if (p != nullptr) {
            MarkChildProtos(p, D);
        }
    }
    int unmarked = 0;
    for (int i = 0; i < root_count(); ++i) {
        if (root_array()[i].visited == 0) {
            ++unmarked;
        }
    }
    DumpBlock(D, &unmarked, 4);
    for (int i = 0; i < root_count(); ++i) {
        if (root_array()[i].visited == 0) {
            DumpFunction(root_array()[i].proto, nullptr, D);
        }
    }
    leaf::luaM_realloc(L, root_array(), static_cast<lu_mem>(root_capacity() << 4), 0);
    root_array()=nullptr;root_capacity()=root_count()=0;
    g->petroglyph_68 = 1;
}

}  // namespace leaf

REIMPL_REPLACE(0x1407c26f0, leaf::MarkChildProtos);
REIMPL_REPLACE(0x1407c0c10, leaf::DumpRootProtos);
